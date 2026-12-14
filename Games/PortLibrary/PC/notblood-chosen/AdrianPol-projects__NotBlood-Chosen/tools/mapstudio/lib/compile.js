// Map Studio compiler: a map script (plain JSON: rooms, doors, things, switches, links) -> a Blood map.
//
//   const { map, report } = MSCompile.compile(script)
//   MapFile.writeMap(map) -> the .MAP bytes
//
// Sizes are Build units (a door is 1024 wide and 2048 tall in Blood's own maps; Caleb is 384 wide and
// 1082 tall). x grows east, y grows south. Heights grow up and start at 0.
// Rooms that touch are open to each other. Leave a gap between rooms to have a wall; a door, opening or
// window fills the gap. A room inside another room (platform, pit, pillar, pool, building) is painted on top.
// The report says what went wrong in plain words, where, and how to fix it.
(function (root) {
  'use strict';
  const NODE = typeof module !== 'undefined' && module.exports;
  const G = NODE ? require('./geometry.js') : root.MSGeometry;
  const B = NODE ? require('./blood.js') : root.MSBlood;
  const T = NODE ? require('./textures.js') : root.MSTextures;
  const TI = NODE ? require('./tileinfo.js') : root.MSTileInfo;
  const tpl = () => (NODE ? require('./templates.js') : root.MSTemplates);
  const SND = NODE ? require('./sounds.js') : root.MSSounds;

  const Z = 16;
  const VERSION = '1.0';
  const DIRS = { e: [1, 0], east: [1, 0], w: [-1, 0], west: [-1, 0], n: [0, -1], north: [0, -1], s: [0, 1], south: [0, 1],
    ne: [1, -1], northeast: [1, -1], nw: [-1, -1], northwest: [-1, -1], se: [1, 1], southeast: [1, 1], sw: [-1, 1], southwest: [-1, 1] };
  const ANG = { east: 0, e: 0, southeast: 256, se: 256, south: 512, s: 512, southwest: 768, sw: 768, west: 1024, w: 1024, northwest: 1280, nw: 1280, north: 1536, n: 1536, northeast: 1792, ne: 1792 };
  const LIGHTS = { flicker: [7, -8, 10], torch: [7, -12, 10], candle: [6, -6, 0], strobe: [10, -24, 20], pulse: [5, -32, 20], blink: [1, -24, 10], fire: [8, -16, 10], storm: [9, -30, 10], search: [11, -32, 10] };

  // ---- the report -------------------------------------------------------------------------------------
  function Report() {
    this.errors = []; this.warnings = []; this.notes = [];
  }
  Report.prototype.add = function (level, at, msg, hint) {
    const m = { level, at: at || '', message: msg };
    if (hint) m.hint = hint;
    (level === 'error' ? this.errors : level === 'warning' ? this.warnings : this.notes).push(m);
    return m;
  };
  Report.prototype.text = function () {
    const line = (m) => `${m.level.toUpperCase()}${m.at ? ' [' + m.at + ']' : ''}: ${m.message}${m.hint ? '\n    fix: ' + m.hint : ''}`;
    return this.errors.concat(this.warnings, this.notes).map(line).join('\n');
  };

  class Fail extends Error {}

  // ---- reading values ---------------------------------------------------------------------------------
  const arr = (v) => (v == null ? [] : Array.isArray(v) ? v : [v]);
  const lower = (s) => String(s == null ? '' : s).trim().toLowerCase();
  const isNum = (v) => typeof v === 'number' ? isFinite(v) : (typeof v === 'string' && /^\s*-?\d+(\.\d+)?\s*$/.test(v));
  const toNum = (v) => (typeof v === 'number' ? v : parseFloat(v));
  const isPoint = (p) => Array.isArray(p) && p.length >= 2 && isNum(p[0]) && isNum(p[1]);
  const pick = (o, ...names) => { if (!o) return undefined; for (const n of names) if (o[n] !== undefined) return o[n]; return undefined; };
  const clamp = (v, a, b) => Math.max(a, Math.min(b, v));
  const angOf = (dx, dy) => (Math.round(Math.atan2(dy, dx) / (Math.PI * 2) * 2048) + 2048) & 2047;

  class Compiler {
    constructor(script, opts) {
      this.opts = opts || {};
      this.report = new Report();
      this.script = script;
      this.rooms = []; this.byId = new Map(); this.conns = []; this.things = []; this.links = [];
      this.order = 0;
      this.extraSprites = [];
      this.pendingConns = []; this.pendingThings = []; this.pendingSwitches = []; this.pendingLinks = [];
    }
    err(at, msg, hint) { this.report.add('error', at, msg, hint); }
    warn(at, msg, hint) { this.report.add('warning', at, msg, hint); }
    note(at, msg, hint) { this.report.add('note', at, msg, hint); }
    num(v, at, what, def) {
      if (v === undefined || v === null || v === '') return def;
      if (!isNum(v)) { this.err(at, `${what} should be a number, not ${JSON.stringify(v)}`); return def; }
      return Math.round(toNum(v));
    }
    tex(v, at, what, def) {
      if (v === undefined || v === null || v === '') return def;
      const t = T.tile(v);
      if (t === null) {
        const s = T.search(String(v).replace(/_/g, ' ')).slice(0, 4).map((e) => e.name);
        this.err(at, `unknown texture ${JSON.stringify(v)} for ${what}`, s.length ? 'did you mean ' + s.join(', ') + '?' : 'use a name from the texture list (msmap textures) or a tile number');
        return def;
      }
      if (T.SEETHROUGH && T.SEETHROUGH.has(t) && /floor|ceiling|walls|door$|pillar|edges|outside|step/.test(what)) {
        this.warn(at, `the texture ${JSON.stringify(v)} (tile ${t}) has see-through holes; on ${what} they show as magenta in the game`, 'pick a solid one (msmap textures ...); see-through ones are for bars, fences and windows');
      }
      return t;
    }
    // a sound: an ID, a name from the sound list ("SLABMOVE"), or words ("rain", "stone door") picked among
    // sounds of that kind (ambient, moving, stop, switch, effect, voice); 0 for none
    sound(v, at, what, kind) {
      if (v === undefined || v === null || v === '' || v === false || lower(v) === 'none') return 0;
      let r = SND.pick(v, kind);
      if (r.id === null && kind) r = SND.pick(v, kind === 'voice' ? null : 'effect');
      if (r.id === null) r = SND.pick(v, null);
      if (r.id === null) { this.err(at, `no sound matches ${JSON.stringify(v)} for ${what}`, (r.suggestions && r.suggestions.length ? 'like ' + r.suggestions.map((q) => `"${q.name}" (${q.description})`).join(', ') + '; ' : '') + 'msmap sounds WORDS finds them'); return 0; }
      if (r.warning) this.warn(at, `${what}: ${r.warning}`, 'pick another (msmap sounds)');
      else if (!r.sound && r.id > 0) this.note(at, `${what}: sound ${r.id} is not in the sound list (a weapon, monster or footstep sound?)`);
      return r.id;
    }
    // an ambient sound sprite (asound.cpp ambProcess): data3 the sound, full volume (data4, at most 127) within
    // data1 of it, fading to nothing at data2 (data1 must be less than data2 or the game ignores it); it only
    // plays while on, so it starts on unless "off": true (then a link turns it on)
    ambientExt(sound, o, at, room) {
      const id = this.sound(sound, at, 'the ambience', 'ambient');
      if (!id) return {};
      const b = room && room.box ? room.box : null;
      const span = b ? Math.hypot(b[2] - b[0], b[3] - b[1]) / 2 : 4096;
      const near = Math.round(this.num(o.near, at, 'near', Math.min(1024, span / 2)));
      let far = Math.round(this.num(o.far !== undefined ? o.far : o.radius, at, 'far', Math.max(span + 1024, 3072)));
      if (far <= near) { this.warn(at, `the ambience reaches ${far} but is full volume up to ${near}; the game ignores that, so it was made ${near + 1024}`); far = near + 1024; }
      const ext = { data1: near, data2: far, data3: id, data4: clamp(Math.round(this.num(o.volume, at, 'volume', 100)), 1, 127) };
      if (!o.off) ext.state = 1;
      return ext;
    }
    register(obj, id, at) {
      if (id === undefined || id === null || id === '') return;
      id = String(id);
      if (this.byId.has(id)) { this.err(at, `the id "${id}" is used twice`, 'give every room, door, thing and switch its own id'); return; }
      this.byId.set(id, obj);
    }

    // ---- 1. reading the script ------------------------------------------------------------------------
    read() {
      const s = this.script;
      if (!s || typeof s !== 'object' || Array.isArray(s)) throw new Fail('the map script must be a JSON object like {"rooms": [...]}');
      const mode = lower(s.mode || 'bloodbath');
      this.mode = /^(bb|dm|deathmatch|bloodbath|multi|mp|teams?)$/.test(mode) ? 'bloodbath' : /^(coop|co-op|cooperative)$/.test(mode) ? 'coop' : /^(single|sp|singleplayer|campaign)$/.test(mode) ? 'single' : null;
      if (!this.mode) { this.err('mode', `unknown mode "${s.mode}"`, 'use "bloodbath", "single" or "coop"'); this.mode = 'bloodbath'; }
      this.themeName = s.theme || 'castle';
      this.theme = T.theme(this.themeName);
      if (!this.theme) { this.err('theme', `unknown theme "${s.theme}"`, 'themes: ' + Object.keys(T.THEMES).join(', ')); this.theme = T.THEMES.castle; }
      this.light = this.num(s.light, 'light', 'light', 0);
      this.skyTile = this.tex(s.sky, 'sky', 'the sky', T.tile(this.theme.sky));
      this.skyHeight = this.num(pick(s, 'sky_height', 'skyHeight'), 'sky_height', 'sky_height', null);
      this.defaultHeight = this.num(pick(s, 'room_height', 'height'), 'room_height', 'room_height', 2048);

      // templates are expanded while laying out: one placed next to a room waits until that room has a place
      this.pendingUses = [];
      arr(s.use).concat(arr(s.templates)).forEach((u, i) => {
        const at = `use[${i}]`;
        if (!u || typeof u !== 'object') { this.err(at, 'each "use" entry should be an object like {"template": "tower", "at": [0, 0]}'); return; }
        const name = pick(u, 'template', 'use', 'name');
        if (!tpl()) { this.err(at, 'templates are not loaded'); return; }
        if (!tpl().get(name)) { this.err(at, `unknown template "${name}"`, `did you mean ${B.suggest(String(name), tpl().names(), 4).join(', ')}? (msmap templates lists them)`); return; }
        const id = u.id != null ? String(u.id) : `${lower(name).replace(/[^a-z0-9]+/g, '_')}${i + 1}`;
        this.pendingUses.push({ u, at: `${at} (${name} "${id}")`, name, id });
      });
      arr(s.rooms).forEach((r, i) => this.readRoom(r, `rooms[${i}]`, null));
      []
        .concat(arr(s.connections).map((c, i) => [c, `connections[${i}]`, null]))
        .concat(arr(s.doors).map((c, i) => [c, `doors[${i}]`, 'door']))
        .concat(arr(s.openings).map((c, i) => [c, `openings[${i}]`, 'opening']))
        .concat(arr(s.windows).map((c, i) => [c, `windows[${i}]`, 'window']))
        .concat(arr(s.corridors).map((c, i) => [c, `corridors[${i}]`, 'corridor']))
        .forEach(([c, at, type]) => this.pendingConns.push([c, at, type]));
      for (const k of ['things', 'items', 'weapons', 'ammo', 'monsters', 'enemies', 'decorations', 'lights', 'starts', 'sounds']) arr(s[k]).forEach((t, i) => this.pendingThings.push([t, `${k}[${i}]`]));
      arr(s.switches).forEach((t, i) => this.pendingSwitches.push([t, `switches[${i}]`]));
      arr(s.links).forEach((l, i) => this.pendingLinks.push([l, `links[${i}]`]));
      this.startSpec = s.start;
    }
    // a template's anchor: where its north-west corner goes; null while it depends on a room without a place
    anchorOf(use, size) {
      const u = use.u, at = use.at;
      if (isPoint(u.at)) return [Math.round(toNum(u.at[0])), Math.round(toNum(u.at[1]))];
      if (isPoint(u.center)) return [Math.round(toNum(u.center[0]) - size[0] / 2), Math.round(toNum(u.center[1]) - size[1] / 2)];
      for (const k of ['east_of', 'west_of', 'north_of', 'south_of']) {
        if (u[k] === undefined) continue;
        const o = this.byId.get(String(u[k]));
        if (!o && this.isPendingUse(u[k])) return null;
        if (!o || o.kind !== 'room') { this.err(at, `"${k}": "${u[k]}" is not a room`, this.hintId(u[k])); return false; }
        if (!o.poly) return null;
        const b = G.polyBox(o.poly), gap = this.num(u.gap, at, 'gap', 128), dir = k.split('_')[0];
        const al = u.align === undefined ? 'center' : u.align;
        const along = (lo, hi, len) => {
          if (isNum(al)) return lo + Math.round(toNum(al));
          const a = lower(al);
          if (['start', 'north', 'west', 'top', 'left'].includes(a)) return lo;
          if (['end', 'south', 'east', 'bottom', 'right'].includes(a)) return hi - len;
          return Math.round((lo + hi) / 2 - len / 2);
        };
        let x, y;
        if (dir === 'east') { x = b[2] + gap; y = along(b[1], b[3], size[1]); }
        if (dir === 'west') { x = b[0] - gap - size[0]; y = along(b[1], b[3], size[1]); }
        if (dir === 'south') { y = b[3] + gap; x = along(b[0], b[2], size[0]); }
        if (dir === 'north') { y = b[1] - gap - size[1]; x = along(b[0], b[2], size[0]); }
        if (isPoint(u.offset)) { x += Math.round(toNum(u.offset[0])); y += Math.round(toNum(u.offset[1])); }
        return [x, y];
      }
      if (u.in !== undefined) {
        const o = this.byId.get(String(u.in));
        if (!o && this.isPendingUse(u.in)) return null;
        if (!o || o.kind !== 'room') { this.err(at, `"in": "${u.in}" is not a room`, this.hintId(u.in)); return false; }
        if (!o.poly) return null;
        const b = G.polyBox(o.poly), m = this.num(u.margin, at, 'margin', 256);
        const d = DIRS[lower(u.place || u.spot || 'center')] || [0, 0];
        const cx = d[0] < 0 ? b[0] + m + size[0] / 2 : d[0] > 0 ? b[2] - m - size[0] / 2 : (b[0] + b[2]) / 2;
        const cy = d[1] < 0 ? b[1] + m + size[1] / 2 : d[1] > 0 ? b[3] - m - size[1] / 2 : (b[1] + b[3]) / 2;
        const off = isPoint(u.offset) ? [toNum(u.offset[0]), toNum(u.offset[1])] : [0, 0];
        return [Math.round(cx - size[0] / 2 + off[0]), Math.round(cy - size[1] / 2 + off[1])];
      }
      this.err(at, `template "${use.name}" has no place`, 'give it "at": [x, y] (its north-west corner), "center": [x, y], "in": "room", or "east_of": "room"');
      return false;
    }
    // a template not laid out yet: things placed by it wait for it
    isPendingUse(id) { return this.pendingUses.some((p) => p.id === String(id) && !p.done); }
    expandUse(use) {
      const T2 = tpl(), u = use.u;
      let size;
      try { size = T2.size(use.name, u); } catch (e) { this.err(use.at, e.message, e.hint); return true; }
      const anchor = T2.get(use.name).free ? [0, 0] : this.anchorOf(use, size);
      if (anchor === null) return false;
      if (anchor === false) return true;
      let out;
      try { out = T2.expand(use.name, Object.assign({}, u), { id: use.id, anchor, theme: this.theme, themeName: this.themeName, mode: this.mode }); }
      catch (e) { this.err(use.at, e.message, e.hint); return true; }
      // the template's own outline is a room too, so other rooms and doors can refer to the template by its id
      const at = use.at;
      const parent = u.in !== undefined ? String(u.in) : undefined;
      for (const r of arr(out.rooms)) this.readRoom(Object.assign({}, r, parent && r.in === undefined ? { in: parent } : {}), at, null);
      for (const c of arr(out.connections)) this.pendingConns.push([c, at, null]);
      for (const t of arr(out.things)) this.pendingThings.push([t, at]);
      for (const t of arr(out.switches)) this.pendingSwitches.push([t, at]);
      for (const l of arr(out.links)) this.pendingLinks.push([l, at]);
      if (out.note) this.note(at, out.note);
      this.templateBoxes = this.templateBoxes || {};
      this.templateBoxes[use.id] = [anchor[0], anchor[1], anchor[0] + out.size[0], anchor[1] + out.size[1]];
      return true;
    }

    readRoom(r, at, parent) {
      if (!r || typeof r !== 'object') { this.err(at, 'a room should be an object like {"id": "hall", "rect": [0, 0, 2048, 2048]}'); return null; }
      const room = { kind: 'room', src: r, at, id: r.id != null ? String(r.id) : null, parentRef: pick(r, 'in', 'inside_of', 'parent'), parent: parent || null, order: this.order++ };
      if (room.id) this.register(room, room.id, at); else room.id = `#${this.rooms.length}`;
      this.rooms.push(room);
      for (const k of ['inside', 'children', 'parts']) arr(r[k]).forEach((c, i) => {
        if (c && typeof c === 'object') { const ch = this.readRoom(Object.assign({}, c, { in: undefined }), `${at}.${k}[${i}]`, room); if (ch) ch.parentRef = null; }
      });
      for (const k of ['things', 'items', 'monsters', 'decorations']) arr(r[k]).forEach((t, i) => (this.inlineThings = this.inlineThings || []).push([Object.assign({ room: room.id }, t), `${at}.${k}[${i}]`]));
      arr(r.switches).forEach((t, i) => (this.inlineSwitches = this.inlineSwitches || []).push([Object.assign({ room: room.id }, t), `${at}.switches[${i}]`]));
      return room;
    }

    readConn(c, at, type) {
      if (!c || typeof c !== 'object') { this.err(at, 'a door or opening should be an object like {"type": "door", "between": ["hall", "yard"]}'); return; }
      const conn = { kind: 'conn', src: c, at, id: c.id != null ? String(c.id) : null, type: lower(c.type || type || 'door'), order: this.order++ };
      const T0 = conn.type;
      const known = { door: 'door', opening: 'opening', doorway: 'opening', arch: 'opening', archway: 'opening', passage: 'opening', gap: 'opening', hole: 'opening',
        window: 'window', bars: 'window', 'secret door': 'secret', secret: 'secret', 'secret_door': 'secret', corridor: 'corridor', hall: 'corridor', hallway: 'corridor', tunnel: 'corridor', gate: 'door' };
      conn.type = known[T0];
      if (!conn.type) { this.err(at, `unknown connection type "${c.type}"`, 'use door, opening, window, secret door or corridor'); return; }
      if (conn.id) this.register(conn, conn.id, at); else conn.id = `#c${this.conns.length}`;
      this.conns.push(conn);
    }

    // ---- 2. where every room is -----------------------------------------------------------------------
    layout() {
      for (const room of this.rooms) {
        if (room.parentRef) {
          const p = this.byId.get(String(room.parentRef));
          if (!p || p.kind !== 'room') this.err(room.at, `"in": "${room.parentRef}" is not a room`, this.hintId(room.parentRef)); else room.parent = p;
        }
      }
      // loops in "in"
      for (const room of this.rooms) { let p = room.parent, n = 0; while (p && n++ < 100) p = p.parent; if (n >= 100) { this.err(room.at, 'rooms are inside each other in a circle'); room.parent = null; } }
      let left = this.rooms.slice(), guard = 0;
      while ((left.length || this.pendingUses.length) && guard++ < 10000) {
        const next = [];
        for (const room of left) if (!this.place(room)) next.push(room);
        const n0 = this.rooms.length, u0 = this.pendingUses.length;
        this.pendingUses = this.pendingUses.filter((use) => !this.expandUse(use));
        // rooms a template just made
        for (const room of this.rooms.slice(n0)) {
          if (room.parentRef) { const p = this.byId.get(String(room.parentRef)); if (p && p.kind === 'room') room.parent = p; }
          next.push(room);
        }
        if (next.length === left.length && this.pendingUses.length === u0 && this.rooms.length === n0) break;
        left = next;
      }
      for (const use of this.pendingUses) this.err(use.at, `can't work out where template "${use.id}" goes`, 'the room it is placed next to or inside has no place itself');
      for (const room of left) {
        const r = room.src, ref = pick(r, 'east_of', 'west_of', 'north_of', 'south_of', 'next_to');
        this.err(room.at, `can't work out where room "${room.id}" goes`, ref ? `"${ref}" has no place itself, or is not a room` : 'give it "rect": [x1, y1, x2, y2], or "at": [x, y] with "size": [w, h]');
        room.poly = null;
      }
      this.rooms = this.rooms.filter((r) => r.poly);
      for (const room of this.rooms) {
        room.box = G.polyBox(room.polys ? [].concat(...room.polys) : room.poly);
        let d = 0, p = room.parent; while (p) { d++; p = p.parent; } room.depth = d;
      }
      // rooms inside other rooms without saying so: the smallest top-level room around them is the parent
      for (const room of this.rooms) {
        if (room.parent) continue;
        const c = G.polyCentroid(room.poly);
        let best = null;
        for (const o of this.rooms) {
          if (o === room || o.parent === room) continue;
          const b = o.box, rb = room.box;
          if (rb[0] < b[0] || rb[1] < b[1] || rb[2] > b[2] || rb[3] > b[3]) continue;
          if ((b[2] - b[0]) * (b[3] - b[1]) <= (rb[2] - rb[0]) * (rb[3] - rb[1])) continue;
          if (!room.poly.every((p) => G.pointInPoly(p[0], p[1], o.poly) || this.onEdge(p, o.poly)) || !G.pointInPoly(c[0], c[1], o.poly)) continue;
          if (!best || (b[2] - b[0]) * (b[3] - b[1]) < (best.box[2] - best.box[0]) * (best.box[3] - best.box[1])) best = o;
        }
        if (best) { room.parent = best; room.autoParent = true; }
      }
      for (const room of this.rooms) { let d = 0, p = room.parent; while (p) { d++; p = p.parent; } room.depth = d; }
    }
    onEdge(p, poly) {
      for (let i = 0; i < poly.length; i++) {
        const a = poly[i], b = poly[(i + 1) % poly.length];
        if (G.orient(a[0], a[1], b[0], b[1], p[0], p[1]) === 0 && Math.min(a[0], b[0]) <= p[0] && p[0] <= Math.max(a[0], b[0]) && Math.min(a[1], b[1]) <= p[1] && p[1] <= Math.max(a[1], b[1])) return true;
      }
      return false;
    }
    hintId(id) {
      const ids = [...this.byId.keys()];
      if (!ids.length) return 'nothing has an id yet';
      return 'ids in this map: ' + B.suggest(String(id), ids, 5).join(', ');
    }
    size(r, at) {
      const s = pick(r, 'size');
      if (s === undefined) {
        const w = pick(r, 'width', 'w'), h = pick(r, 'depth', 'length', 'h', 'height_y');
        if (w !== undefined && h !== undefined) return [this.num(w, at, 'width', 0), this.num(h, at, 'depth', 0)];
        return null;
      }
      if (isNum(s)) return [this.num(s, at, 'size'), this.num(s, at, 'size')];
      if (!isPoint(s)) { this.err(at, '"size" should be [width, depth]'); return null; }
      return [Math.round(toNum(s[0])), Math.round(toNum(s[1]))];
    }
    // works out room.poly; false if it depends on a room not placed yet
    place(room) {
      const r = room.src, at = room.at;
      let poly = null;
      const sz = this.size(r, at);
      if (r.rects !== undefined) {
        // one room made of several rectangles (hedges of a maze, an L-shaped hall)
        if (!Array.isArray(r.rects) || !r.rects.length || !r.rects.every((q) => Array.isArray(q) && q.length === 4 && q.every(isNum))) { this.err(at, '"rects" should be a list of [x1, y1, x2, y2]'); room.poly = null; return true; }
        room.polys = r.rects.map((q) => G.rectPoly(...q.map((v) => Math.round(toNum(v)))));
        poly = room.polys[0];
      } else if (r.rect !== undefined) {
        if (!Array.isArray(r.rect) || r.rect.length !== 4 || !r.rect.every(isNum)) { this.err(at, '"rect" should be [x1, y1, x2, y2]'); room.poly = null; return true; }
        const [a, b, c, d] = r.rect.map((v) => Math.round(toNum(v)));
        poly = G.rectPoly(a, b, c, d);
      } else if (r.poly !== undefined || r.points !== undefined) {
        const p = pick(r, 'poly', 'points');
        if (!Array.isArray(p) || p.length < 3 || !p.every(isPoint)) { this.err(at, '"poly" should be a list of at least 3 [x, y] corners'); room.poly = null; return true; }
        poly = p.map((q) => [Math.round(toNum(q[0])), Math.round(toNum(q[1]))]);
        if (G.area2(poly) === 0) { this.err(at, 'the corners of "poly" are all in a line'); room.poly = null; return true; }
      } else if (r.circle !== undefined || r.round) {
        const c = r.circle || {};
        let cx, cy, rad;
        if (isPoint(c.center || c.at)) { const p = c.center || c.at; cx = toNum(p[0]); cy = toNum(p[1]); rad = this.num(c.radius, at, 'radius', 1024); }
        else if (isPoint(r.center) && (isNum(c.radius) || isNum(r.radius))) { cx = toNum(r.center[0]); cy = toNum(r.center[1]); rad = this.num(c.radius != null ? c.radius : r.radius, at, 'radius'); }
        else if (sz && (isPoint(r.at) || isPoint(r.center))) {
          const p = r.center || [toNum(r.at[0]) + sz[0] / 2, toNum(r.at[1]) + sz[1] / 2];
          cx = toNum(p[0]); cy = toNum(p[1]); rad = Math.min(sz[0], sz[1]) / 2;
        } else { this.err(at, 'a round room needs "circle": {"center": [x, y], "radius": r}'); room.poly = null; return true; }
        poly = G.circlePoly(cx, cy, rad, this.num(c.sides || r.sides, at, 'sides', undefined));
      } else if (sz && isPoint(r.center)) {
        const cx = toNum(r.center[0]), cy = toNum(r.center[1]);
        poly = G.rectPoly(Math.round(cx - sz[0] / 2), Math.round(cy - sz[1] / 2), Math.round(cx - sz[0] / 2) + sz[0], Math.round(cy - sz[1] / 2) + sz[1]);
      } else if (sz && isPoint(r.at)) {
        const x = Math.round(toNum(r.at[0])), y = Math.round(toNum(r.at[1]));
        poly = G.rectPoly(x, y, x + sz[0], y + sz[1]);
      } else if (sz) {
        // next to another room
        let rel = null, dir = null;
        for (const k of ['east_of', 'west_of', 'north_of', 'south_of']) if (r[k] !== undefined) { rel = String(r[k]); dir = k.split('_')[0]; }
        if (!rel && r.in !== undefined && room.parent === null && this.byId.get(String(r.in))) { room.parent = this.byId.get(String(r.in)); }
        if (!rel && (room.parent || r.in !== undefined)) {
          const p = room.parent || this.byId.get(String(r.in));
          if (!p || !p.poly) return false;
          const b = G.polyBox(p.poly), m = this.num(r.margin, at, 'margin', 0);
          const where = lower(r.place || r.spot || r.align || 'center');
          const d = DIRS[where] || [0, 0];
          const cx = d[0] < 0 ? b[0] + m + sz[0] / 2 : d[0] > 0 ? b[2] - m - sz[0] / 2 : (b[0] + b[2]) / 2;
          const cy = d[1] < 0 ? b[1] + m + sz[1] / 2 : d[1] > 0 ? b[3] - m - sz[1] / 2 : (b[1] + b[3]) / 2;
          const off = isPoint(r.offset) ? [toNum(r.offset[0]), toNum(r.offset[1])] : [0, 0];
          const x = Math.round(cx - sz[0] / 2 + off[0]), y = Math.round(cy - sz[1] / 2 + off[1]);
          poly = G.rectPoly(x, y, x + sz[0], y + sz[1]);
        } else if (rel) {
          const o = this.byId.get(rel);
          if (!o || o.kind !== 'room') { this.err(at, `"${dir}_of": "${rel}" is not a room`, this.hintId(rel)); room.poly = null; return true; }
          if (!o.poly) return false;
          const b = G.polyBox(o.poly), gap = this.num(r.gap, at, 'gap', 128);
          const al = r.align === undefined ? 'center' : r.align;
          const along = (lo, hi, len) => {
            if (isNum(al)) return lo + Math.round(toNum(al));
            const a = lower(al);
            if (a === 'start' || a === 'north' || a === 'west' || a === 'top' || a === 'left') return lo;
            if (a === 'end' || a === 'south' || a === 'east' || a === 'bottom' || a === 'right') return hi - len;
            return Math.round((lo + hi) / 2 - len / 2);
          };
          let x, y;
          if (dir === 'east') { x = b[2] + gap; y = along(b[1], b[3], sz[1]); }
          if (dir === 'west') { x = b[0] - gap - sz[0]; y = along(b[1], b[3], sz[1]); }
          if (dir === 'south') { y = b[3] + gap; x = along(b[0], b[2], sz[0]); }
          if (dir === 'north') { y = b[1] - gap - sz[1]; x = along(b[0], b[2], sz[0]); }
          if (isPoint(r.offset)) { x += Math.round(toNum(r.offset[0])); y += Math.round(toNum(r.offset[1])); }
          poly = G.rectPoly(x, y, x + sz[0], y + sz[1]);
        } else {
          this.err(at, `room "${room.id}" has a size but no place`, 'add "at": [x, y] (its north-west corner), "center": [x, y], or "east_of": "other room"');
          room.poly = null; return true;
        }
      } else {
        this.err(at, `room "${room.id}" has no shape`, 'give it "rect": [x1, y1, x2, y2], or "at": [x, y] and "size": [width, depth]');
        room.poly = null; return true;
      }
      const b = room.polys ? G.polyBox([].concat(...room.polys)) : G.polyBox(poly);
      if (b[2] - b[0] < 16 || b[3] - b[1] < 16) { this.err(at, `room "${room.id}" is thinner than 16 units`, 'rooms need room for Caleb: at least 512 across'); room.poly = null; return true; }
      room.poly = poly;
      return true;
    }

    // ---- 3. what every room is ---------------------------------------------------------------------------
    props() {
      for (const room of this.rooms.slice().sort((a, b) => a.depth - b.depth)) this.roomProps(room);
    }
    roomProps(room) {
      const r = room.src, at = room.at, p = room.parent;
      const th = r.theme ? T.theme(r.theme) : null;
      if (r.theme && !th) this.err(at, `unknown theme "${r.theme}"`, 'themes: ' + Object.keys(T.THEMES).join(', '));
      room.themeObj = th || (p ? p.themeObj : this.theme);
      const tt = (k) => T.tile(room.themeObj[k]);
      room.solid = !!(r.solid || r.rock || lower(r.type) === 'solid' || lower(r.type) === 'pillar' || lower(r.type) === 'wall');
      // a room inside an outdoor room is outdoors too, unless it is a building (it has walls, a roof or a height)
      const building = !!(r.walls || r.roof || r.height !== undefined || r.ceiling !== undefined || r.indoor);
      room.sky = r.sky !== undefined ? !!r.sky : r.outdoor !== undefined ? !!r.outdoor : (p && !building ? p.sky : false);
      // heights: absolute "floor"/"ceiling", or relative to the room it's in: "raise", "sink"
      const pf = p ? p.floor : 0;
      let floor = this.num(r.floor, at, 'floor', null);
      if (floor === null) {
        const raise = this.num(pick(r, 'raise', 'raised', 'up'), at, 'raise', 0), sink = this.num(pick(r, 'sink', 'lower', 'down', 'sunk'), at, 'sink', 0);
        floor = pf + raise - sink;
      }
      room.floor = floor;
      let ceil = this.num(pick(r, 'ceiling', 'ceil'), at, 'ceiling', null);
      const height = this.num(pick(r, 'height', 'tall'), at, 'height', null);
      if (ceil === null && height !== null) ceil = floor + height;
      if (ceil === null) {
        if (p && !room.solid) {
          const drop = this.num(pick(r, 'ceiling_drop', 'lower_ceiling'), at, 'ceiling_drop', 0);
          ceil = Math.max(p.ceil - drop, floor + 64);
          if (r.floor === undefined && r.raise === undefined && r.sink === undefined && p.ceil - floor < 64) ceil = floor + this.defaultHeight;
        } else ceil = floor + this.defaultHeight;
      }
      room.ceil = ceil;
      if (!room.solid && !room.sky && ceil - floor < 0) this.err(at, `room "${room.id}" has its ceiling below its floor`, 'make "ceiling" higher than "floor", or give "height"');
      room.light = this.num(pick(r, 'light', 'shade'), at, 'light', p ? p.light : this.light);
      room.visibility = this.num(r.visibility, at, 'visibility', 0);
      const texObj = r.tex || r.textures || {};
      room.tex = {
        wall: this.tex(pick(texObj, 'wall', 'walls') ?? pick(r, 'wall', 'wall_tex', 'wallTex', 'wallPic'), at, 'the walls', p && !th ? p.tex.wall : tt('wall')),
        floor: this.tex(pick(texObj, 'floor') ?? pick(r, 'floor_tex', 'floorTex', 'floorPic', 'ground'), at, 'the floor', room.sky && !p ? tt('ground') : p && !th ? p.tex.floor : tt('floor')),
        ceiling: this.tex(pick(texObj, 'ceiling', 'ceil') ?? pick(r, 'ceiling_tex', 'ceilTex', 'ceilPic'), at, 'the ceiling', p && !th ? p.tex.ceiling : tt('ceiling')),
        edge: this.tex(pick(texObj, 'edge', 'side', 'sides', 'step') ?? pick(r, 'edge_tex', 'side_tex', 'step_tex'), at, 'the edges', tt('lift')),
        outside: this.tex(pick(texObj, 'outside', 'facade', 'exterior') ?? pick(r, 'outside_tex', 'facade'), at, 'the outside walls', r.walls && room.themeObj.outside ? T.tile(room.themeObj.outside) : null),
      };
      if (room.tex.floor === null) room.tex.floor = tt('floor');
      room.solidTex = room.solid ? this.tex(pick(texObj, 'wall') ?? pick(r, 'wall', 'wall_tex', 'tex'), at, 'the pillar', p ? p.tex.wall : tt('wall')) : null;
      // lighting effect
      const fl = r.flicker !== undefined ? r.flicker : r.lighting;
      if (fl) {
        const k = typeof fl === 'string' ? lower(fl) : fl === true ? 'flicker' : lower(fl.type || 'flicker');
        if (!LIGHTS[k]) this.err(at, `unknown light effect "${k}"`, 'use ' + Object.keys(LIGHTS).join(', '));
        else {
          const L = LIGHTS[k];
          room.flicker = { wave: L[0], amp: typeof fl === 'object' && fl.strength != null ? -Math.abs(this.num(fl.strength, at, 'strength', 8)) : L[1], freq: typeof fl === 'object' && fl.speed != null ? this.num(fl.speed, at, 'speed', 10) : L[2] };
        }
      }
      // slopes: {"floor": {"dir": "east", "rise": 512}}
      room.slope = {};
      const sl = r.slope || r.ramp;
      if (sl) {
        const one = (s, which) => {
          if (!s) return;
          const d = DIRS[lower(s.dir || s.up || s.toward || s.direction || 'east')];
          if (!d) { this.err(at, `slope direction "${s.dir}" should be north, south, east or west (or ne, nw, se, sw)`); return; }
          const rise = this.num(pick(s, 'rise', 'height', 'by'), at, 'rise', null);
          if (rise === null) { this.err(at, 'a slope needs "rise": how much higher the far end is'); return; }
          room.slope[which] = { dir: d, rise };
        };
        if (sl.floor || sl.ceiling) { one(sl.floor, 'floor'); one(sl.ceiling, 'ceiling'); } else one(sl, 'floor');
      }
      // moving: lifts, doors, crushers
      const mv = r.lift || r.move || r.elevator || r.platform;
      if (mv) this.readMove(room, mv === true ? {} : mv, r.lift || r.elevator ? 'lift' : 'move');
      // liquid, damage
      const liq = r.liquid || r.water || r.lava;
      if (liq) {
        const kind = r.lava ? 'lava' : r.water ? 'water' : lower(typeof liq === 'string' ? liq : liq.type || 'water');
        room.liquid = { kind, depth: this.num(pick(r, 'depth', 'water_depth') ?? (typeof liq === 'object' ? liq.depth : undefined), at, 'depth', kind === 'water' ? 1024 : 0) };
        if (!['water', 'lava', 'blood', 'slime', 'goo', 'sludge'].includes(kind)) this.err(at, `unknown liquid "${kind}"`, 'use water, lava, blood or slime');
        const lt = { water: 'water', lava: 'lava', blood: 'blood', slime: 'sludge', goo: 'sludge', sludge: 'sludge' }[kind];
        if (lt && !r.floor_tex && !(texObj && texObj.floor)) room.tex.floor = T.tile(lt);
        if (kind === 'lava' && r.damage === undefined) room.damage = { type: 1, amount: 0 };
      }
      if (r.damage !== undefined && r.damage !== false) {
        const d = r.damage;
        const type = typeof d === 'object' ? B.DAMAGE[lower(d.type || 'burn')] : B.DAMAGE.burn;
        if (type === undefined) this.err(at, `unknown damage type "${d.type}"`, 'use ' + Object.keys(B.DAMAGE).join(', '));
        room.damage = { type: type || 1, amount: typeof d === 'object' ? this.num(d.amount, at, 'damage amount', 0) : isNum(d) ? Math.round(toNum(d)) : 0 };
      }
      room.underwater = !!r.underwater;
      room.secret = !!r.secret;
      if (r.exit) room.exit = lower(r.exit) === 'secret' ? 5 : 4;
      if (r.teleport || r.teleporter) room.teleport = r.teleport || r.teleporter;
      room.ambient = r.ambient || r.ambience || null;
      room.raw = r.raw || null;
      room.prio = room.depth * 10000 + room.order;
    }
    readMove(room, mv, kind) {
      const at = room.at;
      const m = { kind, src: mv };
      const to = this.num(pick(mv, 'to', 'top', 'up', 'floor_to', 'rise_to'), at, 'lift "to"', null);
      const by = this.num(pick(mv, 'by', 'rise', 'height'), at, 'lift "by"', null);
      const ceilTo = this.num(pick(mv, 'ceiling_to', 'ceil_to'), at, 'ceiling_to', null);
      if (to === null && by === null && ceilTo === null) { this.err(at, `the lift in "${room.id}" needs "to": the height its floor rises to`, 'like "lift": {"to": 1024}'); return; }
      m.floorTo = to !== null ? to : by !== null ? room.floor + by : null;
      m.ceilTo = ceilTo;
      m.speed = clamp(Math.round((pick(mv, 'speed', 'time', 'seconds') != null ? toNum(pick(mv, 'speed', 'time', 'seconds')) : kind === 'lift' ? 2 : 1) * 10), 0, 4095);
      const wait = pick(mv, 'wait', 'return_after', 'close_after', 'stay');
      m.wait = clamp(Math.round((wait != null && isNum(wait) ? toNum(wait) : kind === 'lift' ? 3 : 0) * 10), 0, 4095);
      m.back = pick(mv, 'return', 'auto_return', 'come_back') !== undefined ? !!pick(mv, 'return', 'auto_return', 'come_back') : m.wait > 0;
      const use = pick(mv, 'use', 'press', 'player');
      m.use = use === undefined ? true : !!use;
      m.start = lower(mv.start || 'down') === 'up' || mv.start === true || lower(mv.start) === 'on' ? 1 : 0;
      m.crush = !!mv.crush;
      m.sound = mv.sound === undefined ? (kind === 'lift' ? 'lift' : 'stone') : mv.sound;
      m.key = B.keyNumber(mv.key);
      if (m.key === null) { this.err(at, `unknown key "${mv.key}"`, 'keys: ' + Object.keys(B.KEYS).join(', ')); m.key = 0; }
      m.locked = !!mv.locked;
      room.move = m;
    }

    // ---- 4. doors, openings, windows and corridors become little rooms -----------------------------------
    connect() {
      for (const [c, at, type] of this.pendingConns) this.readConn(c, at, type);
      for (const c of this.conns) this.connect1(c);
    }
    roomRef(id, at, what) {
      const o = this.byId.get(String(id));
      if (!o || o.kind !== 'room' || !o.poly) { this.err(at, `${what} "${id}" is not a room`, this.hintId(id)); return null; }
      return o;
    }
    connect1(c) {
      const s = c.src, at = c.at;
      const btw = pick(s, 'between', 'rooms', 'connects', 'from_to');
      let A, Bm;
      if (Array.isArray(btw) && btw.length === 2) { A = this.roomRef(btw[0], at, 'between'); Bm = this.roomRef(btw[1], at, 'between'); }
      else if (s.from !== undefined && s.to !== undefined) { A = this.roomRef(s.from, at, 'from'); Bm = this.roomRef(s.to, at, 'to'); }
      else { this.err(at, `${c.type} "${c.id}" needs "between": ["room1", "room2"]`); return; }
      if (!A || !Bm) return;
      if (A === Bm) { this.err(at, `${c.type} "${c.id}" connects "${A.id}" with itself`); return; }
      c.A = A; c.B = Bm;
      if (c.type === 'corridor') return this.corridor(c);
      const width = this.num(pick(s, 'width', 'wide'), at, 'width', c.type === 'window' ? 512 : 1024);
      // the gap between the rooms: which side, how wide, where they overlap
      let g = this.gapBetween(A, Bm, s, at, c);
      if (!g) return;
      // where along the overlap
      let span0 = g.lo, span1 = g.hi;
      const margin = 32;
      let w = width;
      if (span1 - span0 < w + 2 * margin) {
        if (s.width === undefined && span1 - span0 - 2 * margin >= 512) w = span1 - span0 - 2 * margin;
        else if (span1 - span0 < w) { this.err(at, `${c.type} "${c.id}" is ${w} wide but "${A.id}" and "${Bm.id}" only face each other along ${span1 - span0} units`, `make the ${c.type} narrower ("width": ${Math.max(256, span1 - span0 - 2 * margin)}) or line the rooms up better`); return; }
      }
      let mid = (span0 + span1) / 2;
      if (isPoint(s.at)) mid = g.axis === 'x' ? toNum(s.at[1]) : toNum(s.at[0]);
      else if (isNum(s.offset)) mid += toNum(s.offset);
      else if (s.align !== undefined) { const a = lower(s.align); if (a === 'start' || a === 'north' || a === 'west') mid = span0 + margin + w / 2; if (a === 'end' || a === 'south' || a === 'east') mid = span1 - margin - w / 2; }
      let p0 = Math.round(mid - w / 2), p1 = p0 + w;
      if (p0 < span0 || p1 > span1) { this.warn(at, `${c.type} "${c.id}" didn't fit where asked; it was moved to fit`); p0 = clamp(p0, span0, span1 - w); p1 = p0 + w; }
      c.span = [p0, p1];
      // heights
      const fA = this.floorAtEdge(A, Bm), fB = this.floorAtEdge(Bm, A);
      const lowCeil = Math.min(A.sky ? Infinity : A.ceil, Bm.sky ? Infinity : Bm.ceil);
      const floor = Math.max(fA, fB);
      if (Math.abs(fA - fB) > B.PLAYER.stepMax && c.type !== 'window') this.warn(at, `the floors of "${A.id}" (${fA}) and "${Bm.id}" (${fB}) differ by ${Math.abs(fA - fB)}; Caleb steps up at most ${B.PLAYER.stepMax}`, `add stairs, a ramp or a lift (or let him jump: up to ${B.PLAYER.jump} is an easy jump)`);
      let height = this.num(pick(s, 'height', 'tall'), at, 'height', null);
      const room = (props) => this.newPiece(c, props);
      const piece = (from, to, props) => room(Object.assign({ poly: this.gapRect(g, from, to, p0, p1) }, props));
      const tex = (v, what, def) => this.tex(v, at, what, def);
      const theme = A.sky && !Bm.sky ? Bm.themeObj : A.themeObj;
      const jamb = tex(pick(s, 'jamb', 'frame', 'sides'), 'the door frame', T.tile(theme.jamb));
      if (c.type === 'opening') {
        if (height === null) height = Math.min(lowCeil - floor, 2048);
        if (floor + height > lowCeil) height = lowCeil - floor;
        piece(g.a, g.b, { floor, ceil: floor + height, tex: { wall: jamb, floor: A.tex.floor, ceiling: tex(s.ceiling_tex, 'the ceiling', T.tile(theme.trim)), edge: T.tile(theme.trim) }, light: A.light, piece: 'opening' });
        return;
      }
      if (c.type === 'window') {
        const sill = this.num(pick(s, 'sill', 'bottom', 'from'), at, 'sill', 768);
        if (height === null) height = this.num(s.size, at, 'size', 768);
        const top = Math.min(floor + sill + height, lowCeil - 16);
        const bars = s.bars === true ? T.tile('bars_seethrough') : s.bars ? tex(s.bars, 'the bars', null) : null;
        piece(g.a, g.b, { floor: floor + sill, ceil: top, tex: { wall: jamb, floor: T.tile(theme.trim), ceiling: T.tile(theme.trim), edge: A.tex.wall }, light: A.light, piece: 'window', bars });
        return;
      }
      // door or secret door: frame | door | frame
      if (height === null) height = Math.min(lowCeil - floor, 2048);
      if (floor + height > lowCeil) { this.warn(at, `door "${c.id}" is taller than the rooms; it was made ${lowCeil - floor} tall`); height = lowCeil - floor; }
      if (height < B.PLAYER.minHeight) this.warn(at, `door "${c.id}" is only ${height} tall; Caleb is ${B.PLAYER.height}`, 'make it at least 1280 tall');
      if (w < B.PLAYER.doorWidth) this.warn(at, `door "${c.id}" is only ${w} wide; Caleb needs ${B.PLAYER.radius * 2} and doors under 512 are hard to get through`, 'make it 512 or wider (Blood uses 1024)');
      const secret = c.type === 'secret';
      const doorTex = tex(pick(s, 'tex', 'texture', 'look', 'picture'), 'the door', secret ? (A.sky ? Bm.tex.wall : A.tex.wall) : T.tile(theme.door));
      const needA = (A.sky || A.ceil > floor + height), needB = (Bm.sky || Bm.ceil > floor + height);
      const gap = g.b - g.a;
      let dd, fa = 0, fb = 0;
      if (gap >= 48 && (needA || needB)) {
        dd = clamp(Math.round(gap / (needA && needB ? 3 : 2)), 16, 64);
        const rest = gap - dd;
        fa = needA ? (needB ? Math.floor(rest / 2) : rest) : 0;
        fb = rest - fa;
      } else dd = gap;
      const frame = { floor, ceil: floor + height, tex: { wall: jamb, floor: A.tex.floor, ceiling: T.tile(theme.trim), edge: T.tile(theme.trim) }, light: A.light, piece: 'frame' };
      if (fa > 0) piece(g.a, g.a + fa, Object.assign({}, frame));
      if (fb > 0) piece(g.b - fb, g.b, Object.assign({}, frame, { light: Bm.light, tex: Object.assign({}, frame.tex, { floor: Bm.tex.floor }) }));
      const key = B.keyNumber(s.key);
      if (key === null) this.err(at, `unknown key "${s.key}"`, 'keys: ' + Object.keys(B.KEYS).join(', '));
      const closeAfter = pick(s, 'close_after', 'closes_after', 'auto_close', 'wait');
      const d = piece(g.a + fa, g.a + fa + dd, {
        floor, ceil: floor + height, tex: { wall: jamb, floor: A.tex.floor, ceiling: tex(s.bottom_tex, 'the door bottom', T.tile(theme.trim)), edge: jamb },
        light: Math.round((A.light + Bm.light) / 2), piece: 'door', doorTex,
        move: {
          kind: 'door', ceilClosed: floor, ceilOpen: floor + height, speed: clamp(Math.round((s.speed != null ? toNum(s.speed) : 1) * 10), 0, 4095),
          wait: clamp(Math.round((closeAfter != null && isNum(closeAfter) ? toNum(closeAfter) : 0) * 10), 0, 4095),
          use: s.use === undefined ? true : !!s.use, key: key || 0, locked: !!s.locked, start: s.open || lower(s.start) === 'open' ? 1 : 0,
          sound: s.sound === undefined ? (secret ? 'stone' : 'stone door') : s.sound, crush: !!s.crush,
        },
      });
      d.move.back = d.move.wait > 0;
      c.door = d;
      c.target = d;
    }
    // the gap between two rooms, measured on their boxes (or one room's side, for a room inside another)
    gapBetween(A, Bm, s, at, c) {
      const a = A.box, b = Bm.box;
      const depth = this.num(pick(s, 'depth', 'thickness'), at, 'depth', null);
      let g = null;
      if (a[2] <= b[0]) g = { axis: 'x', dir: 1, a: a[2], b: b[0], lo: Math.max(a[1], b[1]), hi: Math.min(a[3], b[3]) };
      else if (b[2] <= a[0]) g = { axis: 'x', dir: -1, a: b[2], b: a[0], lo: Math.max(a[1], b[1]), hi: Math.min(a[3], b[3]), swap: true };
      else if (a[3] <= b[1]) g = { axis: 'y', dir: 1, a: a[3], b: b[1], lo: Math.max(a[0], b[0]), hi: Math.min(a[2], b[2]) };
      else if (b[3] <= a[1]) g = { axis: 'y', dir: -1, a: b[3], b: a[1], lo: Math.max(a[0], b[0]), hi: Math.min(a[2], b[2]), swap: true };
      if (!g) {
        // one inside the other: a building in a yard. The door goes through the inner room's wall.
        const inner = Bm.parent === A || this.isInside(Bm, A) ? Bm : A.parent === Bm || this.isInside(A, Bm) ? A : null;
        if (!inner) { this.err(at, `"${A.id}" and "${Bm.id}" overlap, so there is no wall between them for ${c.type} "${c.id}"`, 'move them apart (a gap of 64 to 512 makes a wall) or let them touch'); return null; }
        const outer = inner === A ? Bm : A, ib = inner.box;
        const side = lower(pick(s, 'side', 'wall', 'facing') || 'south');
        const th = depth !== null ? depth : (inner.src.walls != null ? this.num(inner.src.walls, at, 'walls', 128) : 128);
        const dd = DIRS[side];
        if (!dd || (dd[0] && dd[1])) { this.err(at, `"side": "${side}" should be north, south, east or west`); return null; }
        if (dd[0] > 0) g = { axis: 'x', a: ib[2], b: ib[2] + th, lo: ib[1], hi: ib[3] };
        if (dd[0] < 0) g = { axis: 'x', a: ib[0] - th, b: ib[0], lo: ib[1], hi: ib[3] };
        if (dd[1] > 0) g = { axis: 'y', a: ib[3], b: ib[3] + th, lo: ib[0], hi: ib[2] };
        if (dd[1] < 0) g = { axis: 'y', a: ib[1] - th, b: ib[1], lo: ib[0], hi: ib[2] };
        if (!inner.src.walls) this.warn(at, `"${inner.id}" sits inside "${outer.id}" with no "walls", so it is already open on every side`, `give "${inner.id}" "walls": 128 to close it in, then the ${c.type} cuts through that wall`);
        g.nested = true;
        return g;
      }
      if (g.hi - g.lo <= 0) { this.err(at, `"${A.id}" and "${Bm.id}" don't face each other, so ${c.type} "${c.id}" has nowhere to go`, 'line them up, or use a "corridor" connection which can turn a corner'); return null; }
      const gap = g.b - g.a;
      if (gap > 2048) { this.err(at, `"${A.id}" and "${Bm.id}" are ${gap} apart; a ${c.type} spans at most 2048`, `move them closer, or use {"type": "corridor", "between": ["${A.id}", "${Bm.id}"]}`); return null; }
      if (gap < 16) {
        // rooms touch: cut the door into both
        const d = depth !== null ? depth : c.type === 'door' || c.type === 'secret' ? 192 : 64;
        const m = (g.a + g.b) / 2;
        g.a = Math.round(m - d / 2); g.b = g.a + d; g.carved = true;
      }
      return g;
    }
    isInside(inner, outer) { const a = inner.box, b = outer.box; return a[0] >= b[0] && a[1] >= b[1] && a[2] <= b[2] && a[3] <= b[3]; }
    gapRect(g, from, to, p0, p1) { return g.axis === 'x' ? G.rectPoly(from, p0, to, p1) : G.rectPoly(p0, from, p1, to); }
    // the floor of room r on its side facing room o (stairs and ramps are higher at one end)
    floorAtEdge(r, o) {
      const up = r.stairs ? { dir: r.stairs.dir, rise: r.stairs.rise } : r.slope && r.slope.floor ? r.slope.floor : null;
      if (!up || !o || !o.box) return r.floor;
      const a = r.box, b = o.box;
      const dx = (b[0] + b[2]) / 2 - (a[0] + a[2]) / 2, dy = (b[1] + b[3]) / 2 - (a[1] + a[3]) / 2;
      const toward = Math.abs(dx) > Math.abs(dy) ? [Math.sign(dx), 0] : [0, Math.sign(dy)];
      const dot = toward[0] * up.dir[0] + toward[1] * up.dir[1];
      return dot > 0.5 ? r.floor + up.rise : r.floor;
    }
    newPiece(c, props) {
      const p = Object.assign({ kind: 'room', id: `${c.id}~${(c.pieces = c.pieces || []).length}`, conn: c, at: c.at, src: {}, parent: null, depth: 50, order: this.order++, sky: false, solid: false,
        light: 0, visibility: 0, slope: {}, themeObj: c.A.themeObj }, props);
      p.prio = 500000 + p.order;
      p.box = G.polyBox(p.poly);
      c.pieces.push(p);
      this.rooms.push(p);
      return p;
    }
    corridor(c) {
      const s = c.src, at = c.at, A = c.A, Bm = c.B;
      const w = this.num(pick(s, 'width', 'wide'), at, 'width', 768);
      const a = A.box, b = Bm.box;
      const fA = A.floor, fB = Bm.floor;
      const theme = A.themeObj;
      const height = this.num(pick(s, 'height', 'tall'), at, 'height', Math.min(this.defaultHeight, (A.sky ? 1e9 : A.ceil - fA), (Bm.sky ? 1e9 : Bm.ceil - fB)));
      const props = (poly, floor, extra) => Object.assign({ poly, floor, ceil: floor + height, tex: { wall: this.tex(s.wall || s.wall_tex, at, 'the corridor walls', A.tex.wall), floor: this.tex(s.floor_tex, at, 'the corridor floor', A.sky ? T.tile(theme.floor) : A.tex.floor), ceiling: this.tex(s.ceiling_tex, at, 'the corridor ceiling', A.sky ? T.tile(theme.ceiling) : A.tex.ceiling), edge: T.tile(theme.trim) }, light: this.num(s.light, at, 'light', A.light), piece: 'corridor' }, extra);
      const ramp = (dir, rise) => (rise ? { slope: { floor: { dir, rise } } } : {});
      // straight when they face each other with room for the width
      const ox0 = Math.max(a[0], b[0]), ox1 = Math.min(a[2], b[2]), oy0 = Math.max(a[1], b[1]), oy1 = Math.min(a[3], b[3]);
      const lo = Math.min(fA, fB);
      if (ox1 - ox0 >= w && (a[3] <= b[1] || b[3] <= a[1])) {
        const x = Math.round((ox0 + ox1) / 2 - w / 2), top = a[3] <= b[1] ? A : Bm, bot = top === A ? Bm : A;
        const y0 = top.box[3], y1 = bot.box[1];
        this.newPiece(c, props(G.rectPoly(x, y0, x + w, y1), lo, ramp(top.floor < bot.floor ? 'south' : 'north', Math.abs(fA - fB))));
        return;
      }
      if (oy1 - oy0 >= w && (a[2] <= b[0] || b[2] <= a[0])) {
        const y = Math.round((oy0 + oy1) / 2 - w / 2), left = a[2] <= b[0] ? A : Bm, right = left === A ? Bm : A;
        const x0 = left.box[2], x1 = right.box[0];
        this.newPiece(c, props(G.rectPoly(x0, y, x1, y + w), lo, ramp(left.floor < right.floor ? 'east' : 'west', Math.abs(fA - fB))));
        return;
      }
      // an L: out of A along x, then along y into B (or the other way round)
      const ac = [(a[0] + a[2]) / 2, (a[1] + a[3]) / 2], bc = [(b[0] + b[2]) / 2, (b[1] + b[3]) / 2];
      const tryL = (P, Q) => {
        // leave P sideways (east or west) at its middle, turn, enter Q from north or south
        const pb = P.box, qb = Q.box, pc = [(pb[0] + pb[2]) / 2, (pb[1] + pb[3]) / 2], qc = [(qb[0] + qb[2]) / 2, (qb[1] + qb[3]) / 2];
        const east = qc[0] > pc[0];
        const y = Math.round(clamp(pc[1], pb[1] + w / 2, pb[3] - w / 2) - w / 2);
        const x = Math.round(clamp(qc[0], qb[0] + w / 2, qb[2] - w / 2) - w / 2);
        const south = qc[1] > pc[1];
        if (east ? x < pb[2] : x + w > pb[0]) return null;
        if (south ? y + w > qb[1] : y < qb[3]) return null;
        const leg1 = east ? G.rectPoly(pb[2], y, x + w, y + w) : G.rectPoly(x, y, pb[0], y + w);
        const leg2 = south ? G.rectPoly(x, y + w, x + w, qb[1]) : G.rectPoly(x, qb[3], x + w, y);
        return [leg1, leg2, south ? 'south' : 'north'];
      };
      const L = tryL(A, Bm) || tryL(Bm, A);
      if (!L) { this.err(at, `corridor "${c.id}" can't find a way from "${A.id}" to "${Bm.id}"`, 'place the rooms further apart, or use two corridors through a room between them'); return; }
      const P = tryL(A, Bm) ? A : Bm;
      const Q = P === A ? Bm : A;
      this.newPiece(c, props(L[0], P.floor));
      this.newPiece(c, props(L[1], P.floor, ramp(Q.floor > P.floor ? L[2] : (L[2] === 'south' ? 'north' : 'south'), Math.abs(fA - fB))));
      if (fA !== fB) { const last = c.pieces[c.pieces.length - 1]; last.floor = Math.min(fA, fB); last.ceil = last.floor + height; }
      void ac; void bc;
    }

    // ---- 4b. stairs: a room cut in steps ("stairs": {"dir": "east", "rise": 768}) ------------------------------
    stairs() {
      for (const room of this.rooms.slice()) {
        const st = room.src && (room.src.stairs || room.src.steps);
        if (!st || room.solid) continue;
        const at = room.at;
        const spec = st === true ? {} : typeof st === 'string' ? { dir: st } : st;
        const d = DIRS[lower(spec.dir || spec.up || spec.toward || 'north')];
        if (!d || (d[0] && d[1])) { this.err(at, `stairs "dir" should be north, south, east or west (the way you walk going up)`); continue; }
        const rise = this.num(pick(spec, 'rise', 'height', 'up', 'by'), at, 'stairs rise', null);
        if (rise === null) { this.err(at, 'stairs need "rise": how much higher the top step is than the floor'); continue; }
        const b = room.box, len = d[0] ? b[2] - b[0] : b[3] - b[1];
        let n = this.num(pick(spec, 'count', 'steps', 'n'), at, 'steps', Math.max(1, Math.ceil(Math.abs(rise) / 192)));
        n = clamp(n, 1, 64);
        if (len / n < 128) { this.warn(at, `the ${n} steps of "${room.id}" are only ${Math.round(len / n)} deep`, 'make the room longer or use fewer steps'); }
        if (Math.abs(rise) / n > B.PLAYER.stepMax) this.warn(at, `each step of "${room.id}" is ${Math.round(Math.abs(rise) / n)} high; Caleb steps up at most ${B.PLAYER.stepMax}`, `use at least ${Math.ceil(Math.abs(rise) / 256)} steps`);
        room.stairs = { dir: d, rise, n };
        for (let i = 0; i < n; i++) {
          // step 0 is at the low end; the last step is "rise" above the floor
          const a = Math.round(len * i / n), z = Math.round(len * (i + 1) / n);
          let poly;
          if (d[0] > 0) poly = G.rectPoly(b[0] + a, b[1], b[0] + z, b[3]);
          if (d[0] < 0) poly = G.rectPoly(b[2] - z, b[1], b[2] - a, b[3]);
          if (d[1] > 0) poly = G.rectPoly(b[0], b[1] + a, b[2], b[1] + z);
          if (d[1] < 0) poly = G.rectPoly(b[0], b[3] - z, b[2], b[3] - a);
          const floor = room.floor + Math.round(rise * (i + 1) / n);
          const step = Object.assign({}, room, { id: `${room.id}~step${i + 1}`, src: {}, poly, box: G.polyBox(poly), parent: room, depth: room.depth + 0.5, order: this.order++,
            floor, ceil: room.sky ? room.ceil : Math.max(room.ceil, floor + 64), stepOf: room, move: null, secret: false, exit: null, teleport: null, ambient: null, slope: {} });
          step.tex = Object.assign({}, room.tex, { edge: pick(spec, 'edge', 'side') !== undefined ? this.tex(pick(spec, 'edge', 'side'), at, 'the step edges', room.tex.edge) : T.tile(room.themeObj.trim) });
          step.prio = room.prio + 1 + i * 0.001;
          this.rooms.push(step);
        }
        if (room.ceil - (room.floor + rise) < B.PLAYER.minHeight && !room.sky) this.warn(at, `at the top of the stairs in "${room.id}" there are only ${room.ceil - room.floor - rise} units to the ceiling`, 'make the room taller');
      }
    }

    // ---- 5. walls around buildings ("walls": 128) ---------------------------------------------------------
    rings() {
      for (const room of this.rooms.slice()) {
        const t = room.src && room.src.walls;
        if (!t || room.solid) continue;
        const th = this.num(t, room.at, 'walls', 128);
        const b = room.box;
        const parts = [G.rectPoly(b[0] - th, b[1] - th, b[2] + th, b[1]), G.rectPoly(b[0] - th, b[3], b[2] + th, b[3] + th), G.rectPoly(b[0] - th, b[1], b[0], b[3]), G.rectPoly(b[2], b[1], b[2] + th, b[3])];
        const isRect = room.poly.length === 4;
        if (!isRect) this.warn(room.at, '"walls" around a room that is not a rectangle follow its bounding box');
        const tex = this.tex(pick(room.src, 'outside', 'outside_tex', 'facade'), room.at, 'the outside walls', room.tex.outside || room.tex.wall);
        parts.forEach((poly, i) => {
          const ring = { kind: 'room', id: `${room.id}~wall${i}`, at: room.at, src: {}, poly, box: G.polyBox(poly), solid: true, solidTex: tex, ringOf: room, parent: room.parent, depth: room.depth, order: this.order++, slope: {}, tex: room.tex, light: room.light };
          ring.prio = room.prio - 0.5;
          this.rooms.push(ring);
        });
        room.outsideTex = tex;
      }
    }

    // ---- 6. sectors and walls ------------------------------------------------------------------------------
    geometry() {
      this.regionRooms = this.rooms.filter((r) => r.poly);
      const regions = [];
      this.regionOwner = [];
      for (const r of this.regionRooms) for (const poly of r.polys || [r.poly]) { regions.push({ poly, owner: r, prio: r.prio, solid: r.solid }); this.regionOwner.push(r); }
      const res = G.buildSectors(regions);
      for (const n of res.notes) this.warn('', 'geometry: ' + n);
      this.geo = res;
      for (const r of this.rooms) r.sectors = [];
      res.sectors.forEach((s, i) => s.owner.sectors.push(i));
      // a staircase is its steps
      for (const r of this.rooms) if (r.stepOf) r.stepOf.sectors.push(...r.sectors);
      for (const r of this.rooms) {
        if (!r.solid && r.poly && !r.sectors.length && !r.stairs) {
          if (r.conn) this.warn(r.at, `part of "${r.conn.id}" was covered by other rooms and is gone`);
          else this.warn(r.at, `room "${r.id}" is completely covered by other rooms`, 'rooms listed later, and rooms inside rooms, are painted on top');
        }
        if (!r.solid && r.sectors.length > 1 && !r.conn && !r.stairs && !r.polys) this.note(r.at, `room "${r.id}" was cut into ${r.sectors.length} separate pieces by other rooms`);
      }
      if (res.sectors.length > 4096) this.err('', `the map has ${res.sectors.length} sectors; Blood allows 4096 (1024 in the original game)`);
      else if (res.sectors.length > 1024) this.warn('', `the map has ${res.sectors.length} sectors; the original Blood allows 1024, NotBlood and other modern ports 4096`);
      if (res.walls.length > 16384) this.err('', `the map has ${res.walls.length} walls; the limit is 16384`);
      else if (res.walls.length > 8192) this.warn('', `the map has ${res.walls.length} walls; the original Blood allows 8192`);
      // sectors whose floor slopes need their first wall across the slope
      res.sectors.forEach((sec, i) => {
        const o = sec.owner;
        const sl = o.slope && (o.slope.floor || o.slope.ceiling);
        if (sl) this.rotateForSlope(i, sl.dir);
      });
    }
    rotateForSlope(si, dir) {
      const res = this.geo, sec = res.sectors[si];
      // the outer loop is the first loop
      let end = sec.wallptr;
      while (res.walls[end].point2 !== sec.wallptr) end++;
      const n = end - sec.wallptr + 1;
      // the first wall must face up the slope (its inside normal along "dir"); of those, the one furthest back
      let best = 0, bs = -Infinity;
      const dl = Math.hypot(dir[0], dir[1]);
      for (let k = 0; k < n; k++) {
        const w = res.walls[sec.wallptr + k], w2 = res.walls[w.point2];
        const dx = w2.x - w.x, dy = w2.y - w.y, len = Math.hypot(dx, dy);
        const facing = (-dy * dir[0] + dx * dir[1]) / len / dl;
        const back = -((w.x + w2.x) * dir[0] + (w.y + w2.y) * dir[1]) / 2 / dl;
        const score = Math.round(facing * 1000) * 1e9 + back + len * 1e-6;
        if (score > bs) { bs = score; best = k; }
      }
      sec.slopeFacing = bs / 1e12;
      if (!best) return;
      // rotate the loop by "best"
      const old = res.walls.slice(sec.wallptr, sec.wallptr + n);
      const map = new Map();
      for (let k = 0; k < n; k++) map.set(sec.wallptr + ((k + best) % n), sec.wallptr + k);
      for (let k = 0; k < n; k++) res.walls[sec.wallptr + k] = old[(k + best) % n];
      for (let k = 0; k < n; k++) res.walls[sec.wallptr + k].point2 = k + 1 < n ? sec.wallptr + k + 1 : sec.wallptr;
      for (const w of res.walls) if (map.has(w.nextwall)) w.nextwall = map.get(w.nextwall);
    }

    // heights for every sector; the sky is above everything
    heights() {
      // a lift under a ceiling that would rise into it: lift the ceiling to fit Caleb on top
      for (const r of this.rooms) if (r.move && r.move.floorTo != null && !r.sky && !r.solid && r.move.floorTo + B.PLAYER.comfyHeight > r.ceil && r.move.ceilTo == null && !r.move.crush) {
        this.note(r.at, `the lift "${r.id}" rises to ${r.move.floorTo}, above its ceiling (${r.ceil}); the ceiling was raised to ${r.move.floorTo + B.PLAYER.comfyHeight}`);
        r.ceil = r.move.floorTo + B.PLAYER.comfyHeight;
      }
      let top = -Infinity;
      for (const r of this.rooms) if (!r.solid && r.poly) {
        top = Math.max(top, r.floor + 1024);
        if (!r.sky) top = Math.max(top, r.ceil);
        if (r.move && r.move.floorTo !== null && r.move.floorTo !== undefined) top = Math.max(top, r.move.floorTo + 1024);
      }
      if (this.skyHeight === null) this.skyHeight = Math.ceil((top + 1024) / 512) * 512;
      for (const r of this.rooms) if (r.sky) r.ceil = this.skyHeight;
      // pieces of doors next to the sky: the frame top is at the door's top already
    }

    // ---- 7. the map structures ----------------------------------------------------------------------------
    build() {
      const res = this.geo, MAP = { sectors: [], walls: [], sprites: [] };
      this.map = MAP;
      const shade = (v) => clamp(v | 0, -128, 127);
      res.sectors.forEach((s, i) => {
        const o = s.owner;
        const sec = {
          wallptr: s.wallptr, wallnum: s.wallnum, ceilingz: -o.ceil * Z, floorz: -o.floor * Z, ceilingstat: o.sky ? 1 : 0, floorstat: 0,
          ceilingpicnum: o.sky ? this.skyTile : o.tex.ceiling, ceilingheinum: 0, ceilingshade: shade(o.light), ceilingpal: 0, ceilingxpanning: 0, ceilingypanning: 0,
          floorpicnum: o.tex.floor, floorheinum: 0, floorshade: shade(o.light), floorpal: 0, floorxpanning: 0, floorypanning: 0,
          visibility: clamp(o.visibility | 0, 0, 255), fogpal: 0, type: 0, hitag: 0, extra: -1, owner: o,
        };
        if (o.underwater) sec.floorpal = sec.ceilingpal = 1;
        MAP.sectors.push(sec);
      });
      // slopes
      res.sectors.forEach((s, i) => {
        const o = s.owner, sec = MAP.sectors[i];
        for (const which of ['floor', 'ceiling']) {
          const sl = o.slope && o.slope[which];
          if (!sl) continue;
          const w = res.walls[s.wallptr], w2 = res.walls[w.point2];
          const dx = w2.x - w.x, dy = w2.y - w.y, len = Math.hypot(dx, dy);
          // how far the far side of the sector is from the first wall, along the slope
          let run = 0;
          for (let k = s.wallptr; k < s.wallptr + s.wallnum; k++) { const p = res.walls[k]; run = Math.max(run, (dx * (p.y - w.y) - dy * (p.x - w.x)) / len); }
          if (run <= 0) continue;
          const hein = Math.round(-sl.rise * Z * 256 / run);
          if (Math.abs(hein) > 32767) { this.err(o.at, `the slope in "${o.id}" is too steep`); continue; }
          sec[which + 'heinum'] = hein; sec[which + 'stat'] |= 2;
          if (s.slopeFacing !== undefined && s.slopeFacing < 0.95 && !o._slopeWarned) { o._slopeWarned = true; this.warn(o.at, `the slope in "${o.id}" can't point exactly that way: Build slopes always rise straight away from one wall, and no wall of "${o.id}" lies across that direction`, 'slope a rectangle north, south, east or west'); }
          if (Math.abs(sl.rise) / run > 1.2 && which === 'floor') this.warn(o.at, `the ramp in "${o.id}" is steeper than 50 degrees; Caleb slides down steep slopes`);
        }
      });
      // walls
      res.walls.forEach((w, i) => {
        MAP.walls.push({ x: w.x, y: w.y, point2: w.point2, nextwall: w.nextwall, nextsector: w.nextsector, cstat: 0, picnum: 0, overpicnum: 0,
          shade: 0, pal: 0, xrepeat: 8, yrepeat: 8, xpanning: 0, ypanning: 0, type: 0, hitag: 0, extra: -1, src: w });
      });
      MAP.walls.forEach((w, i) => this.wallLook(i));
      this.alignWalls();
    }
    // the picture on a wall, from the room it belongs to and what is behind it
    wallLook(i) {
      const MAP = this.map, w = MAP.walls[i], src = w.src, S = src.owner, sec = MAP.sectors[src.sector];
      w.shade = sec.floorshade;
      if (w.nextsector < 0) {
        // solid: the rock or pillar painted there decides, else the room's own wall
        const other = src.otherRegion >= 0 ? null : null; void other;
        const rock = this.rockAt(src);
        // the inside of a building's own walls looks like its room; the outside like its facade
        let pic = rock && rock.solidTex != null && rock.ringOf !== S ? rock.solidTex : S.tex.wall;
        if (S.piece === 'door' || S.piece === 'frame' || S.piece === 'opening' || S.piece === 'window') pic = S.tex.wall;
        w.picnum = pic;
        if (S.sky) w.cstat |= 4; // outdoor walls stand on the ground: picture aligned to the floor
        return;
      }
      const O = MAP.sectors[w.nextsector].owner;
      // what shows: the upper part when O's ceiling is lower; the lower part when O's floor is higher
      const Omove = O.move, Smove = S.move;
      const oFloorHi = Math.max(O.floor, Omove && Omove.floorTo != null ? Omove.floorTo : -Infinity);
      const sFloorLo = Math.min(S.floor, Smove && Smove.floorTo != null ? Smove.floorTo : Infinity);
      const lowerShows = oFloorHi > sFloorLo;
      const oCeilLo = Omove && Omove.kind === 'door' ? Omove.ceilClosed : O.ceil;
      const upperShows = !(S.sky && O.sky) && oCeilLo < (S.sky ? this.skyHeight : S.ceil);
      let upper, lower;
      // upper part: a door face, the outside of a building, or the wall around an opening
      if (O.piece === 'door') upper = O.doorTex;
      else if (S.piece === 'door' || S.piece === 'frame' || S.piece === 'opening' || S.piece === 'window' || S.piece === 'corridor') upper = O.outsideTex || (O.conn ? S.tex.wall : O.tex.wall);
      else if (O.conn) upper = S.sky ? (O.conn.A === S ? O.conn.B.outsideTex || O.conn.B.tex.wall : O.conn.A.outsideTex || O.conn.A.tex.wall) : S.tex.wall;
      else if (S.sky && !O.sky) upper = O.outsideTex || O.tex.wall;
      else if (O.parent === S || O.depth > S.depth) upper = S.tex.wall; // a lower ceiling inside this room
      else upper = O.outsideTex || S.tex.wall;
      // lower part: the side of a step, platform, lift or sill
      if (O.piece === 'window') lower = S.sky && O.conn ? (O.conn.A === S ? O.conn.B.outsideTex || O.conn.B.tex.wall : O.conn.A.outsideTex || O.conn.A.tex.wall) : S.tex.wall;
      else if (O.move && O.move.kind !== 'door') lower = O.tex.edge;
      else if (O.piece) lower = O.tex.edge;
      else if (O.parent === S || O.depth > S.depth) lower = O.tex.edge;
      else lower = O.tex.edge;
      if (upperShows && lowerShows && upper !== lower) {
        w.picnum = upper;
        // the lower part takes the far wall's picture (bit 2), if nothing shows on the far side
        const nw = MAP.walls[w.nextwall];
        nw._lowerFor = lower;
        w.cstat |= 2;
        w._swap = true;
      } else w.picnum = upperShows ? upper : lowerShows ? lower : S.tex.wall;
      if (O.piece === 'door' && upperShows) w._doorFace = O;
      // windows with bars: a see-through, blocking wall in the middle
      if ((S.piece === 'window' && S.bars) || (O.piece === 'window' && O.bars)) {
        const bars = S.piece === 'window' ? S.bars : O.bars;
        if (S.piece === 'window') { w.overpicnum = bars; w.cstat |= 16 | 1 | 64; }
      }
    }
    rockAt(src) {
      // the solid region on the far side of a wall: walls know the region index on their right
      const ri = src.otherRegion;
      if (ri === undefined || ri < 0) return null;
      return this.regionOwner[ri] || null;
    }
    alignWalls() {
      const MAP = this.map;
      for (let i = 0; i < MAP.walls.length; i++) {
        const w = MAP.walls[i];
        if (w._lowerFor != null && !(w.nextsector >= 0 && this.farSideShows(i))) w.picnum = w._lowerFor;
        else if (w._lowerFor != null) { MAP.walls[w.nextwall].cstat &= ~2; }
      }
      // repeats: 1 pixel per 16 units like Blood's maps; pictures carry on from one wall to the next
      const ti = (pic) => TI.info(pic) || { w: 64, h: 64 };
      for (const sec of MAP.sectors) {
        let run = 0;
        for (let k = sec.wallptr; k < sec.wallptr + sec.wallnum; k++) {
          const w = MAP.walls[k], w2 = MAP.walls[w.point2];
          const len = Math.hypot(w2.x - w.x, w2.y - w.y);
          const t = ti(w.picnum);
          if (w._doorFace) {
            // the door picture fits the door: once across, once up its height
            const d = w._doorFace, h = d.move.ceilOpen - d.move.ceilClosed;
            w.xrepeat = clamp(Math.round(t.w / 8), 1, 255);
            w.yrepeat = clamp(Math.round(t.h * 128 / Math.max(h, 1)), 1, 255);
            w.xpanning = 0; w.ypanning = 0;
            run = 0;
            continue;
          }
          w.xrepeat = clamp(Math.round(len / 128), 1, 255);
          w.yrepeat = 8;
          w.xpanning = Math.round(run / 16) % t.w & 255;
          run = w.point2 === k + 1 ? run + len : 0;
        }
      }
    }
    farSideShows(i) {
      // does anything of wall i show from its own side? (then it can't lend its picture to the other side)
      const MAP = this.map, w = MAP.walls[i];
      if (w.nextsector < 0) return true;
      const S = MAP.sectors[w.src.sector].owner, O = MAP.sectors[w.nextsector].owner;
      const oFloorHi = Math.max(O.floor, O.move && O.move.floorTo != null ? O.move.floorTo : -Infinity);
      const sFloorLo = Math.min(S.floor, S.move && S.move.floorTo != null ? S.move.floorTo : Infinity);
      const oCeilLo = O.move && O.move.kind === 'door' ? O.move.ceilClosed : O.ceil;
      return oFloorHi > sFloorLo || (!(S.sky && O.sky) && oCeilLo < (S.sky ? this.skyHeight : S.ceil));
    }

    // ---- 8. x-structures: moving sectors, lights, damage, secrets, exits, teleporters ------------------------
    sectorExtras() {
      const MAP = this.map;
      MAP.sectors.forEach((sec, i) => {
        const o = sec.owner;
        const x = () => (sec.ext = sec.ext || {});
        if (o.move) {
          const m = o.move, e = x();
          sec.type = 600;
          if (m.kind === 'door') {
            const closed = -m.ceilClosed * Z, open = -m.ceilOpen * Z;
            sec.ceilingz = m.start ? open : closed;
            Object.assign(e, { offCeilZ: closed, onCeilZ: open, offFloorZ: sec.floorz, onFloorZ: sec.floorz, busyTimeA: m.speed, busyTimeB: m.speed,
              waitTimeA: m.wait, reTriggerA: m.back ? 1 : 0, interruptable: 1, Wallpush: m.use ? 1 : 0, Key: m.key, locked: m.locked ? 1 : 0, state: m.start, Crush: m.crush ? 1 : 0 });
          } else {
            const down = -o.floor * Z, up = m.floorTo != null ? -m.floorTo * Z : down;
            const cdown = sec.ceilingz, cup = m.ceilTo != null ? -m.ceilTo * Z : cdown;
            sec.floorz = m.start ? up : down;
            sec.ceilingz = m.start ? cup : cdown;
            Object.assign(e, { offFloorZ: down, onFloorZ: up, offCeilZ: cdown, onCeilZ: cup, busyTimeA: m.speed, busyTimeB: m.speed, waitTimeA: m.wait, waitTimeB: m.wait,
              reTriggerA: m.back && !m.start ? 1 : 0, reTriggerB: m.back && m.start ? 1 : 0, interruptable: 0, Push: m.use ? 1 : 0, Wallpush: m.use ? 1 : 0, Key: m.key,
              locked: m.locked ? 1 : 0, state: m.start, Crush: m.crush ? 1 : 0, busyWaveA: 1, busyWaveB: 1 });
            if (m.floorTo != null && m.floorTo < o.floor) Object.assign(e, { offFloorZ: down, onFloorZ: up });
          }
          // the sound of it moving
          // a preset ("stone door"), four sounds [starts opening, done opening, starts closing, done closing]
          // (triggers.cpp SectorStartSound/SectorEndSound), {"start": ..., "stop": ...}, or words for the moving sound
          const snd = m.sound;
          if (snd && snd !== 'none' && !m._sounded) {
            let four = null;
            if (Array.isArray(snd)) four = [0, 1, 2, 3].map((k) => this.sound(snd[k], o.at, 'the moving sound', k % 2 ? 'stop' : 'moving'));
            else if (typeof snd === 'object') { const a = this.sound(snd.start || snd.open || snd.moving, o.at, 'the moving sound', 'moving'), b = this.sound(snd.stop || snd.end, o.at, 'the stopping sound', 'stop'); four = [a, b, this.sound(snd.close || snd.start_back, o.at, 'the closing sound', 'moving') || a, this.sound(snd.stop_back || snd.end_back, o.at, 'the stopping sound', 'stop') || b]; }
            else if (B.SOUNDS[lower(snd)]) four = B.SOUNDS[lower(snd)].slice();
            else { const a = this.sound(snd, o.at, 'the moving sound', 'moving'); if (a) four = [a, 0, a, 0]; }
            if (four) this.addSprite({ type: 709, stat: 0, cstat: 32896, tile: 2520, sector: i, x: this.sectorCenter(i), z: sec.floorz, ext: { data1: four[0], data2: four[1], data3: four[2], data4: four[3] } });
            m._sounded = true;
          }
        }
        if (o.flicker) Object.assign(x(), { wave: o.flicker.wave, amplitude: o.flicker.amp, freq: o.flicker.freq, shadeAlways: 1, shadeFloor: 1, shadeCeiling: 1, shadeWalls: 1 });
        if (o.damage) Object.assign(x(), { damageType: o.damage.type + 1, data: o.damage.amount || 0 });
        if (o.underwater || (o.liquid && o.liquid.under)) Object.assign(x(), { Underwater: 1 });
        if (o.secret) Object.assign(x(), { Enter: 1, triggerOn: 1, triggerOnce: 1, txID: 2, command: 64 });
        if (o.exit) Object.assign(x(), { Enter: 1, triggerOn: 1, triggerOnce: 1, txID: o.exit, command: 1 });
        if (o.raw) {
          if (o.raw.sector) Object.assign(sec, o.raw.sector);
          if (o.raw.xsector || o.raw.x) Object.assign(x(), o.raw.xsector || o.raw.x);
        }
      });
      this.secretCount = MAP.sectors.filter((s) => s.ext && s.ext.txID === 2).length;
      // a room cut in pieces is one secret
      const secretRooms = new Set(MAP.sectors.filter((s) => s.ext && s.ext.txID === 2).map((s) => s.owner));
      for (const r of secretRooms) r.sectors.slice(1).forEach((si) => { const e = MAP.sectors[si].ext; e.txID = 0; e.Enter = 0; e.triggerOn = 0; });
      this.secretCount = secretRooms.size;
    }
    sectorCenter(si) {
      const res = this.geo, s = res.sectors[si];
      const pts = [];
      let k = s.wallptr;
      do { pts.push([res.walls[k].x, res.walls[k].y]); k = res.walls[k].point2; } while (k !== s.wallptr && pts.length < 10000);
      let c = G.polyCentroid(pts);
      if (!this.inSector(si, c[0], c[1])) {
        // a point inside: the middle of the first wall, nudged inwards
        const w = res.walls[s.wallptr], w2 = res.walls[w.point2], dx = w2.x - w.x, dy = w2.y - w.y, l = Math.hypot(dx, dy);
        c = [(w.x + w2.x) / 2 - dy / l * 8, (w.y + w2.y) / 2 + dx / l * 8];
      }
      return [Math.round(c[0]), Math.round(c[1])];
    }
    loops(si) {
      const res = this.geo, s = res.sectors[si], out = [];
      let cur = [];
      for (let k = s.wallptr; k < s.wallptr + s.wallnum; k++) { cur.push([res.walls[k].x, res.walls[k].y]); if (res.walls[k].point2 < k) { out.push(cur); cur = []; } }
      return out;
    }
    inSector(si, x, y) {
      let inside = false;
      for (const l of this.loops(si)) if (G.pointInPoly(x, y, l)) inside = !inside;
      return inside;
    }
    sectorAt(x, y, prefer) {
      if (prefer && prefer.sectors) for (const si of prefer.sectors) if (this.inSector(si, x, y)) return si;
      const res = this.geo;
      for (let si = 0; si < res.sectors.length; si++) if (this.inSector(si, x, y)) return si;
      return -1;
    }
    floorZ(si, x, y) { return this.slopeZ(si, x, y, 'floor'); }
    slopeZ(si, x, y, which) {
      const sec = this.map.sectors[si], z = sec[which + 'z'];
      if (!(sec[which + 'stat'] & 2)) return z;
      const w = this.map.walls[sec.wallptr], w2 = this.map.walls[w.point2];
      const dx = w2.x - w.x, dy = w2.y - w.y, len = Math.hypot(dx, dy);
      return z + sec[which + 'heinum'] * ((dx * (y - w.y) - dy * (x - w.x)) / len) / 256;
    }
    addSprite(o) {
      const sp = {
        x: Math.round(o.x[0]), y: Math.round(o.x[1]), z: Math.round(o.z), cstat: o.cstat | 0, picnum: o.tile | 0, shade: o.shade | 0, pal: o.pal | 0, clipdist: o.clipdist || 32, blend: 0,
        xrepeat: o.xr || 64, yrepeat: o.yr || 64, xoffset: 0, yoffset: 0, sectnum: o.sector, statnum: o.stat | 0, ang: (o.ang | 0) & 2047, owner: -1,
        xvel: 0, yvel: 0, zvel: 0, type: o.type | 0, flags: o.flags | 0, extra: -1, ext: o.ext === false ? null : Object.assign({}, o.ext || {}), src: o.src || null,
      };
      if (o.noext) sp.ext = null;
      this.map.sprites.push(sp);
      return sp;
    }

    // ---- 9. things, starts and switches --------------------------------------------------------------------
    placeThings() {
      for (const [t, at] of this.pendingThings.concat(this.inlineThings || [])) this.thing(t, at);
      for (const [t, at] of this.pendingSwitches.concat(this.inlineSwitches || [])) this.switch1(t, at);
    }
    // where a thing goes: "at": [x, y], or "room" with "spot"/"offset"
    spot(t, at, what) {
      let room = null;
      const rid = pick(t, 'room', 'in', 'inside');
      if (rid !== undefined) {
        room = this.byId.get(String(rid));
        if (!room || room.kind !== 'room') { this.err(at, `${what}: "room": "${rid}" is not a room`, this.hintId(rid)); return null; }
        if (!room.sectors || !room.sectors.length) { this.err(at, `${what}: room "${rid}" has no floor left`); return null; }
      }
      let p;
      if (isPoint(t.at)) p = [toNum(t.at[0]), toNum(t.at[1])];
      else if (room) {
        const b = room.box, m = Math.min(256, (b[2] - b[0]) / 4, (b[3] - b[1]) / 4);
        const sp = lower(t.spot || t.place || t.where || 'center');
        const d = DIRS[sp];
        if (sp === 'center' || sp === 'middle' || d) {
          const c = sp === 'center' || sp === 'middle' ? G.polyCentroid(room.poly) : null;
          p = c || [d[0] < 0 ? b[0] + m : d[0] > 0 ? b[2] - m : (b[0] + b[2]) / 2, d[1] < 0 ? b[1] + m : d[1] > 0 ? b[3] - m : (b[1] + b[3]) / 2];
        } else if (sp === 'random') {
          const h = this.hash(at);
          p = [b[0] + m + (h % 1000) / 1000 * (b[2] - b[0] - 2 * m), b[1] + m + ((h >> 10) % 1000) / 1000 * (b[3] - b[1] - 2 * m)];
        } else { this.err(at, `${what}: unknown spot "${t.spot}"`, 'use center, north, south, east, west, ne, nw, se, sw or random'); return null; }
        if (isPoint(t.offset)) { p[0] += toNum(t.offset[0]); p[1] += toNum(t.offset[1]); }
      } else { this.err(at, `${what} has no place`, 'give it "at": [x, y], or "room": "id"'); return null; }
      p = [Math.round(p[0]), Math.round(p[1])];
      let si = this.sectorAt(p[0], p[1], room);
      // a spot in a room that lands on something inside it (a block, a hedge, a pillar): move to the nearest
      // place on the room's own floor, unless the thing was given an exact "at"
      const own = (q) => room && room.sectors && room.sectors.includes(q);
      if (room && !isPoint(t.at) && !own(si)) {
        let best = null;
        for (let r = 64; r <= 4096 && !best; r += 64) for (let a = 0; a < 16 && !best; a++) {
          const q = [Math.round(p[0] + Math.cos(a * Math.PI / 8) * r), Math.round(p[1] + Math.sin(a * Math.PI / 8) * r)];
          const s2 = this.sectorAt(q[0], q[1], room);
          // keep a little away from the edge so the thing isn't half in a wall
          if (own(s2) && [[96, 0], [-96, 0], [0, 96], [0, -96]].every(([dx, dy]) => own(this.sectorAt(q[0] + dx, q[1] + dy, room)))) best = [q, s2];
        }
        if (best) { p = best[0]; si = best[1]; }
      }
      if (si < 0) {
        this.err(at, `${what} at [${p}] is inside a wall`, room ? `"${room.id}" spans x ${room.box[0]}..${room.box[2]}, y ${room.box[1]}..${room.box[3]}` : 'put it inside a room');
        return null;
      }
      return { p, si, room: room || this.map.sectors[si].owner };
    }
    hash(s) { let h = 2166136261; for (const ch of String(s)) { h ^= ch.charCodeAt(0); h = Math.imul(h, 16777619); } return h >>> 0; }
    bottomOffset(tile, yr) {
      const t = TI.info(tile);
      if (!t) return 0;
      const center = Math.floor(t.h / 2) + t.yofs;
      return (yr << 2) * (t.h - center);
    }
    thing(t, at) {
      if (typeof t === 'string') t = { thing: t };
      if (!t || typeof t !== 'object') { this.err(at, 'a thing should be an object like {"thing": "shotgun", "room": "hall"}'); return; }
      let name = pick(t, 'thing', 'item', 'monster', 'enemy', 'weapon', 'ammo', 'decoration', 'decor', 'light', 'start', 'name', 'kind', 'what');
      if (name === undefined && t.sound !== undefined) name = 'sound effect';
      let def = null;
      if (isNum(t.type) && name === undefined) def = B.thing(Math.round(toNum(t.type))) || { type: Math.round(toNum(t.type)), name: 'type ' + t.type, stat: this.num(t.statnum, at, 'statnum', 0), cstat: 0, tile: this.num(t.tile, at, 'tile', 0), xr: 64, yr: 64, x: true, group: 'Raw' };
      else if (name !== undefined && pick(t, 'start') !== undefined && name === t.start && typeof t.start === 'boolean') def = B.thing(this.mode === 'bloodbath' ? 'bloodbath start' : 'player start');
      else def = B.thing(name);
      if (!def && t.tile !== undefined) def = { type: 0, name: 'decoration', stat: 0, cstat: 0, tile: this.num(t.tile, at, 'tile', 0), xr: 64, yr: 64, x: false, decor: true, group: 'Decoration' };
      if (!def) { this.err(at, `unknown thing "${name}"`, `did you mean ${B.suggest(String(name)).join(', ')}? (msmap things lists them all)`); return; }
      const count = clamp(this.num(t.count, at, 'count', 1), 1, 64);
      for (let k = 0; k < count; k++) {
        const t2 = count > 1 ? Object.assign({}, t, { at: undefined }) : t;
        const pos = this.spot(t2, at, `${def.name}`);
        if (!pos) return;
        if (count > 1) {
          // a small cluster around the spot
          const r = 160 * Math.ceil(Math.sqrt(k)), a = k * 2.399963;
          const base = isPoint(t.at) ? [toNum(t.at[0]), toNum(t.at[1])] : pos.p;
          const p2 = [Math.round(base[0] + (k ? Math.cos(a) * r : 0)), Math.round(base[1] + (k ? Math.sin(a) * r : 0))];
          const si2 = this.sectorAt(p2[0], p2[1], pos.room);
          if (si2 >= 0) { pos.p = p2; pos.si = si2; }
        }
        this.thing1(t, at, def, pos, k);
      }
    }
    thing1(t, at, def, pos, k) {
      const MAP = this.map;
      const xr = this.num(pick(t, 'xrepeat', 'scale', 'size'), at, 'scale', def.xr), yr = this.num(pick(t, 'yrepeat', 'scale', 'size'), at, 'scale', def.yr);
      const tile = this.num(t.tile, at, 'tile', def.tile);
      let cstat = def.cstat;
      if (t.block !== undefined) cstat = t.block ? cstat | 1 : cstat & ~1;
      if (t.invisible) cstat |= 32768;
      const floorz = this.floorZ(pos.si, pos.p[0], pos.p[1]);
      const ceilz = this.slopeZ(pos.si, pos.p[0], pos.p[1], 'ceiling');
      let z = floorz - this.bottomOffset(tile, yr);
      const hgt = this.num(pick(t, 'height', 'z', 'above_floor'), at, 'height', null);
      if (hgt !== null) z = floorz - hgt * Z;
      if (lower(t.on) === 'ceiling' || t.hang) z = ceilz + (yr << 2) * ((TI.info(tile) || { h: 0 }).h);
      if (def.start) z = floorz;
      // facing
      let ang = 0;
      if (t.angle !== undefined) ang = this.num(t.angle, at, 'angle', 0);
      else if (t.facing !== undefined || t.face !== undefined) {
        const f = lower(t.facing !== undefined ? t.facing : t.face);
        if (ANG[f] !== undefined) ang = ANG[f];
        else if (f === 'center' || f === 'room' || f === 'middle') { const c = G.polyCentroid(pos.room.poly || [[0, 0]]); ang = angOf(c[0] - pos.p[0], c[1] - pos.p[1]); }
        else this.err(at, `"facing": "${f}" should be north, south, east, west (or ne, nw, se, sw, center)`);
      } else if (def.dude || def.start || def.voxel) {
        // monsters, starts and 3D (voxel) decorations face the middle of their room unless told otherwise
        const c = pos.room.poly ? G.polyCentroid(pos.room.poly) : pos.p;
        if (Math.hypot(c[0] - pos.p[0], c[1] - pos.p[1]) > 64) ang = angOf(c[0] - pos.p[0], c[1] - pos.p[1]);
      }
      let ext = def.x === false && !t.id ? null : {};
      if (ext) {
        if (def.item) { ext.respawn = { never: 1, always: 2, permanent: 3 }[lower(t.respawn)] || 0; }
        if (def.dude) {
          if (t.ambush) ext.dudeAmbush = 1;
          if (t.deaf) ext.dudeDeaf = 1;
          if (t.guard || t.stay) ext.dudeGuard = 1;
          if (t.health !== undefined) ext.health = clamp(this.num(t.health, at, 'health', 0), 0, 4095);
        }
        for (const [k2, v] of Object.entries(t.data || {})) ext['data' + k2.replace(/^data/, '')] = this.num(v, at, 'data', 0);
        // a spawner makes a monster when triggered
        // sound things (triggers.cpp, asound.cpp): what they play
        if (def.type === 708) { ext.data2 = this.sound(t.sound, at, 'the sound effect', 'effect'); if (t.every !== undefined) { ext.busyTime = clamp(Math.round(this.num(t.every, at, 'every', 1) * 10), 1, 4095); ext.state = 1; } }
        if (def.type === 711) ext.data1 = this.sound(t.sound, at, 'the player sound', 'voice');
        if (def.type === 709) { const f = Array.isArray(t.sound) ? t.sound : [t.sound, t.stop, t.sound, t.stop]; [0, 1, 2, 3].forEach((k) => { ext['data' + (k + 1)] = this.sound(f[k], at, 'the sector sound', k % 2 ? 'stop' : 'moving'); }); }
        if (def.type === 710) Object.assign(ext, this.ambientExt(t.sound, t, at, pos.room));
        if (def.type === 18) {
          const what = pick(t, 'spawns', 'makes', 'monster_type', 'dude');
          const md = what !== undefined ? B.thing(what) : B.thing('cultist');
          if (!md || !md.dude) this.err(at, `"spawns": "${what}" is not a monster`, 'like "spawns": "axe zombie"'); else ext.data1 = md.type;
        }
        for (const k2 of ['data1', 'data2', 'data3', 'data4']) if (t[k2] !== undefined) ext[k2] = this.num(t[k2], at, k2, 0);
        // where it appears
        const only = arr(t.only).map(lower);
        if (only.length) { ext.lS = only.includes('single') ? 0 : 1; ext.lB = only.includes('bloodbath') ? 0 : 1; ext.lC = only.includes('coop') ? 0 : 1; ext.lT = only.includes('teams') || only.includes('bloodbath') ? 0 : 1; }
        if (t.skill !== undefined) { const s = clamp(this.num(t.skill, at, 'skill', 1), 1, 5); let bits = 0; for (let q = 0; q < s - 1; q++) bits |= 1 << q; ext.lSkill = bits; }
      }
      const sp = this.addSprite({ type: def.type, stat: def.stat, cstat, tile, xr, yr, pal: this.num(t.pal, at, 'pal', def.pal || 0), sector: pos.si, x: pos.p, z, ang, ext: ext || false, shade: this.num(t.shade, at, 'shade', def.dude || def.item ? -8 : 0), src: { def, t, at } });
      if (def.decor && (cstat & 16)) this.mountOnWall(sp, pos, t, at);
      if (def.start) sp._start = def.start;
      if (t.raw) { Object.assign(sp, t.raw.sprite || {}); if (t.raw.xsprite || t.raw.x) Object.assign(sp.ext = sp.ext || {}, t.raw.xsprite || t.raw.x); }
      if (t.id && k === 0) { this.register({ kind: 'thing', sprite: sp, def, at }, t.id, at); }
      if (t.when_dead || t.on_death || t.on_pickup) {
        const ev = t.on_pickup ? 'pickup' : 'death';
        const l = t.when_dead || t.on_death || t.on_pickup;
        (this.inlineLinks = this.inlineLinks || []).push([Object.assign({ when: { [ev]: sp } }, l), at]);
      }
      return sp;
    }
    // the wall nearest to a point, and the direction into the room
    nearestWall(si, p, side) {
      const MAP = this.map, res = this.geo;
      let best = null, bd = Infinity;
      const owner = MAP.sectors[si].owner;
      const secs = owner.sectors && owner.sectors.length ? owner.sectors : [si];
      for (const s of secs) {
        const sec = res.sectors[s];
        for (let k = sec.wallptr; k < sec.wallptr + sec.wallnum; k++) {
          const w = MAP.walls[k], w2 = MAP.walls[w.point2];
          if (w.nextsector >= 0) {
            // walls with a step up behind them still make a wall to hang things on
            const O = MAP.sectors[w.nextsector].owner;
            if (!(O.floor > owner.floor + 256 || (O.ceil < owner.ceil - 256 && !O.sky))) continue;
          }
          const dx = w2.x - w.x, dy = w2.y - w.y, l2 = dx * dx + dy * dy;
          if (!l2) continue;
          // into the room is to the right of the wall's direction on screen: (-dy, dx) rotated -> (dy, -dx)? walls run clockwise, inside on the right
          const nx = -dy / Math.sqrt(l2), ny = dx / Math.sqrt(l2);
          if (side) { const d = DIRS[side]; if (d && nx * d[0] + ny * d[1] > -0.7) continue; }
          let u = ((p[0] - w.x) * dx + (p[1] - w.y) * dy) / l2;
          u = clamp(u, 0.05, 0.95);
          const q = [w.x + u * dx, w.y + u * dy];
          const d = Math.hypot(q[0] - p[0], q[1] - p[1]);
          if (d < bd) { bd = d; best = { wall: k, q, n: [nx, ny], len: Math.sqrt(l2), sector: s }; }
        }
      }
      return best;
    }
    mountOnWall(sp, pos, t, at, side) {
      const nw = this.nearestWall(pos.si, pos.p, side || (t && t.wall ? lower(t.wall) : null));
      if (!nw) { this.warn(at, 'no wall to hang this on nearby'); return; }
      sp.x = Math.round(nw.q[0] + nw.n[0] * 4); sp.y = Math.round(nw.q[1] + nw.n[1] * 4);
      sp.ang = angOf(nw.n[0], nw.n[1]);
      sp.sectnum = nw.sector;
    }
    switch1(t, at) {
      if (!t || typeof t !== 'object') { this.err(at, 'a switch should be an object like {"id": "s1", "room": "hall", "wall": "north"}'); return; }
      const kind = lower(t.kind || t.type || 'switch');
      const kinds = { switch: 20, toggle: 20, lever: 20, button: 20, 'push button': 20, once: 21, 'one way': 21, oneway: 21, 'one-way': 21 };
      if (!(kind in kinds)) { this.err(at, `unknown switch kind "${kind}"`, 'use switch (flips each press), button (presses, then pops back), or once'); return; }
      const look = lower(t.look || t.style || (kind === 'button' ? 'button' : 'lever'));
      const pic = t.tile !== undefined ? this.num(t.tile, at, 'tile', 1070) : B.SWITCH_LOOKS[look];
      if (pic === undefined) { this.err(at, `unknown switch look "${look}"`, 'looks: ' + Object.keys(B.SWITCH_LOOKS).join(', ')); return; }
      const pos = this.spot(Object.assign({}, t, { spot: t.spot || (t.wall && !t.at ? lower(t.wall) : t.spot) }), at, 'switch');
      if (!pos) return;
      // centred on Caleb's eye: the game's use is a straight line from the eye (a lower switch can't be pressed)
      const h = this.num(pick(t, 'height', 'z'), at, 'height', B.PLAYER.eye);
      const floorz = this.floorZ(pos.si, pos.p[0], pos.p[1]);
      const click = t.sound !== undefined ? this.sound(t.sound, at, 'the switch', 'switch') : 203;
      const ext = { Push: 1, data1: click, data2: t.sound_off !== undefined ? this.sound(t.sound_off, at, 'the switch', 'switch') : click };
      if (kind === 'button' || kind === 'push button') { ext.waitTime = 10; ext.restState = 0; }
      if (kinds[kind] === 21 || t.once) ext.triggerOnce = 1;
      const key = B.keyNumber(t.key);
      if (key === null) this.err(at, `unknown key "${t.key}"`, 'keys: ' + Object.keys(B.KEYS).join(', ')); else if (key) ext.key = key;
      if (t.locked) ext.locked = 1;
      const xr = this.num(t.scale, at, 'scale', 40);
      const sp = this.addSprite({ type: kinds[kind], stat: 0, cstat: 16 + 64 + 128 + 256, tile: pic, xr, yr: xr, sector: pos.si, x: pos.p, z: floorz - h * Z, ext, src: { switch: true, kind, t, at } });
      if (!t.free) this.mountOnWall(sp, pos, t, at, t.wall ? lower(t.wall) : null);
      sp._switch = kind;
      if (t.id) this.register({ kind: 'thing', sprite: sp, def: { switch: true, name: 'switch' }, at, switchKind: kind }, t.id, at);
      else this.warn(at, 'this switch has no "id", so no link can use it');
      const targets = pick(t, 'opens', 'targets', 'target', 'controls', 'triggers', 'does');
      if (targets !== undefined) (this.inlineLinks = this.inlineLinks || []).push([{ when: { press: sp }, do: t.action || t.command || (kind === 'switch' || kind === 'lever' || kind === 'toggle' ? 'toggle' : 'open'), target: targets }, at]);
    }
    starts() {
      const MAP = this.map;
      let sp1 = MAP.sprites.filter((s) => s._start === 'single'), bb = MAP.sprites.filter((s) => s._start === 'bloodbath');
      // a start can also be given as "start": {"room": ...} or [x, y]
      if (this.startSpec !== undefined && !sp1.length) {
        const st = isPoint(this.startSpec) ? { at: this.startSpec } : typeof this.startSpec === 'string' ? { room: this.startSpec } : this.startSpec;
        const sp = this.thing1(st, 'start', B.thing('player start'), this.spot(st, 'start', 'the start') || null, 0);
        if (sp) sp1 = [sp];
      }
      bb.forEach((s, i) => { s.ext.data1 = i & 7; s.picnum = 2522 + (i & 7); });
      sp1.forEach((s, i) => { s.ext.data1 = i & 7; s.picnum = 2522 + (i & 7); });
      if (!sp1.length && bb.length) {
        const s = bb[0];
        const c = this.addSprite({ type: 1, stat: 0, cstat: 128, tile: 2522, sector: s.sectnum, x: [s.x, s.y], z: s.z, ang: s.ang, ext: { data1: 0 } });
        sp1 = [c];
        this.note('', 'no single-player start given; one was put on the first bloodbath start');
      }
      if (!sp1.length && !bb.length) {
        // somewhere: the middle of the first big room
        const r = this.rooms.find((q) => !q.solid && !q.conn && q.sectors && q.sectors.length);
        if (!r) { this.err('', 'the map has no rooms'); return; }
        const si = r.sectors[0], c = this.sectorCenter(si);
        sp1 = [this.addSprite({ type: 1, stat: 0, cstat: 128, tile: 2522, sector: si, x: c, z: this.floorZ(si, c[0], c[1]), ext: { data1: 0 } })];
        this.warn('', `no player start: Caleb starts in the middle of "${r.id}"`, 'add {"thing": "player start", "room": "..."} (and "bloodbath start"s for multiplayer)');
      }
      if (this.mode === 'bloodbath' && bb.length < 8) this.warn('', `a bloodbath map wants 8 bloodbath starts; this one has ${bb.length}`, 'add {"thing": "bloodbath start", "room": "...", "count": 1} in different rooms');
      const s = sp1[0];
      this.startSprite = s;
    }

    // ---- 10. links: what makes what happen --------------------------------------------------------------------
    readLinks() {
      const all = this.pendingLinks.concat(this.inlineLinks || []);
      this.edges = [];
      for (const [l, at] of all) this.link1(l, at);
      // doors and lifts "opened_by"
      for (const r of this.rooms) {
        const by = r.src && pick(r.src, 'opened_by', 'triggered_by', 'called_by');
        if (by !== undefined) this.link1({ when: by, do: r.move && r.move.kind === 'lift' ? 'toggle' : 'open', target: r.id }, r.at);
      }
      for (const c of this.conns) {
        const by = pick(c.src, 'opened_by', 'triggered_by');
        if (by !== undefined && c.door) this.link1({ when: by, do: 'open', target: c.id }, c.at);
      }
    }
    // the source of a link: an object and an event
    source(when, at) {
      if (when && typeof when === 'object' && !Array.isArray(when)) {
        const k = Object.keys(when)[0], v = when[k];
        const ev = lower(k);
        if (v && v.picnum !== undefined) return { kind: 'sprite', sprite: v, event: ev === 'press' ? 'press' : ev === 'pickup' ? 'pickup' : 'death' };
        return this.source(`${ev} ${Array.isArray(v) ? v.join(',') : v}`, at);
      }
      const s = lower(when);
      let m;
      if (!s) { this.err(at, 'a link needs "when"'); return null; }
      if (/^(level )?start(s)?$|^(at|on) (level )?start$|^begin/.test(s)) return { kind: 'channel', channel: 7, event: 'start' };
      if ((m = /^every\s+([\d.]+)\s*(s|sec|secs|seconds?)?$/.exec(s))) return { kind: 'timer', period: toNum(m[1]), event: 'timer' };
      if ((m = /^(?:all of|all)\s+(.+?)\s+(?:die|dead|are dead|killed|are killed)$/.exec(s)) || (m = /^(?:kill|killed|dead|death of) all\s+(.+)$/.exec(s))) {
        const ids = m[1].split(/[\s,]+(?:and\s+)?/).filter(Boolean);
        const dudes = [];
        for (const id of ids) { const o = this.byId.get(id); if (!o || o.kind !== 'thing' || !o.def.dude) { this.err(at, `"${id}" is not a monster with an id`, this.hintId(id)); return null; } dudes.push(o.sprite); }
        // the same group of monsters in two links is one combination switch with two outputs
        const key = dudes.map((d) => this.map.sprites.indexOf(d)).sort((x, y) => x - y).join(',');
        this.combos = this.combos || new Map();
        if (!this.combos.has(key)) this.combos.set(key, { kind: 'combo', dudes, event: 'all dead' });
        return this.combos.get(key);
      }
      const pats = [
        [/^(?:enter|entering|enters|walk into|go into)\s+(\S+)$|^(\S+)\s+(?:entered|is entered)$/, 'enter'],
        [/^(?:leave|leaving|exit|exiting|walk out of)\s+(\S+)$|^(\S+)\s+(?:left|exited)$/, 'leave'],
        [/^(?:press|pressing|use|using|push|pull|flip|activate)\s+(\S+)$|^(\S+)\s+(?:pressed|used|pushed|pulled|flipped|activated|switched)$/, 'press'],
        [/^(?:kill|killing)\s+(\S+)$|^(\S+)\s+(?:dies|died|is killed|killed|dead|death)$/, 'death'],
        [/^(?:pick up|pickup|take|grab|get)\s+(\S+)$|^(\S+)\s+(?:picked up|taken|collected|is picked up)$/, 'pickup'],
        [/^(?:shoot|hit)\s+(\S+)$|^(\S+)\s+(?:shot|hit)$/, 'shoot'],
        [/^(\S+)\s+(?:opens|opened|is open|goes up|went up|is up|starts|on)$/, 'on'],
        [/^(\S+)\s+(?:closes|closed|is closed|goes down|went down|is down|stops|off)$/, 'off'],
        [/^(\S+)\s+(?:sees|sees player|spots|spotted)$|^(?:seen by)\s+(\S+)$/, 'sight'],
        [/^(?:near|close to|approach)\s+(\S+)$|^(\S+)\s+(?:near|approached)$/, 'proximity'],
      ];
      for (const [re, ev] of pats) {
        m = re.exec(s);
        if (!m) continue;
        const id = m[1] || m[2];
        return this.sourceObject(id, ev, at, when);
      }
      // just an id: what it usually does
      const o = this.findId(when);
      if (o) {
        const ev = o.kind === 'thing' ? (o.def.switch ? 'press' : o.def.dude ? 'death' : o.def.item ? 'pickup' : 'press') : o.kind === 'room' ? 'enter' : 'on';
        return this.sourceObject(String(when).trim(), ev, at, when);
      }
      this.err(at, `can't read "when": ${JSON.stringify(when)}`, 'examples: "s1" (a switch id), "press s1", "enter hall", "boss dies", "pick up key1", "door1 opens", "level start", "every 5 seconds", "all of m1 m2 m3 die"');
      return null;
    }
    findId(id) { return this.byId.get(String(id).trim()) || this.byId.get(String(id).trim().toLowerCase()) || null; }
    sourceObject(id, ev, at, raw) {
      const o = this.findId(id);
      if (!o) { this.err(at, `"when": ${JSON.stringify(raw)}: nothing has the id "${id}"`, this.hintId(id)); return null; }
      if (o.kind === 'room') {
        if (ev === 'enter' || ev === 'leave') return { kind: 'room', room: o, event: ev };
        if ((ev === 'on' || ev === 'off') && o.move) return { kind: 'room', room: o, event: ev };
        this.err(at, `room "${id}" can only start a link when someone enters or leaves it` + (o.move ? ', or when it goes up or down' : ''));
        return null;
      }
      if (o.kind === 'conn') {
        if (!o.door) { this.err(at, `"${id}" is not a door`); return null; }
        if (ev === 'on' || ev === 'off' || ev === 'press') return { kind: 'room', room: o.door, event: ev === 'press' ? 'on' : ev };
        if (ev === 'enter' || ev === 'leave') return { kind: 'room', room: o.door, event: ev };
        this.err(at, `door "${id}" can start a link when it opens or closes`); return null;
      }
      const sp = o.sprite;
      if (ev === 'press' && !o.def.switch) { if (o.def.dude || o.def.item) { /* pressing use on things works for any x-sprite */ } }
      if (ev === 'death' && !o.def.dude) { this.err(at, `"${id}" is not a monster, so it can't die`); return null; }
      if (ev === 'pickup' && !o.def.item) { this.err(at, `"${id}" can't be picked up`); return null; }
      return { kind: 'sprite', sprite: sp, event: ev, def: o.def };
    }
    // the target of a link and the command it gets
    targetOf(id, action, at) {
      const a = lower(action || 'on');
      // special places to send to
      if (['exit', 'end level', 'end', 'finish', 'level exit', 'win'].includes(a)) return { kind: 'channel', channel: 4, cmd: 1 };
      if (['secret exit', 'end level secret'].includes(a)) return { kind: 'channel', channel: 5, cmd: 1 };
      if (['secret', 'count secret', 'found secret'].includes(a)) return { kind: 'channel', channel: 2, cmd: 64 };
      if (id === undefined || id === null) { this.err(at, `"do": "${action}" needs a "target"`); return null; }
      const o = this.findId(id);
      if (!o) { this.err(at, `"target": nothing has the id "${id}"`, this.hintId(id)); return null; }
      let cmd = B.command(a);
      if (a === 'explode' || a === 'blow up' || a === 'detonate') cmd = 3;
      if (a === 'fire' || a === 'shoot' || a === 'play' || a === 'once') cmd = 21;
      if (a === 'spawn' || a === 'wake' || a === 'activate' || a === 'quake' || a === 'shake') cmd = 1;
      if (cmd === null) { this.err(at, `unknown action "${action}"`, 'use open, close, toggle, lock, unlock, on, off, spawn, wake, explode, fire, exit, secret, or a number like "number 3"'); return null; }
      if (o.kind === 'room') {
        if (!o.sectors || !o.sectors.length) return null;
        if (!o.move && !o.teleport && ![0, 1, 3, 6, 7, 8].includes(cmd)) this.warn(at, `"${id}" doesn't move; "${action}" may do nothing`);
        return { kind: 'room', room: o, cmd };
      }
      if (o.kind === 'conn') {
        if (!o.door) { this.err(at, `"${id}" is ${o.type === 'opening' ? 'an opening' : 'a ' + o.type}, which can't be opened or closed`, 'make it "type": "door"'); return null; }
        return { kind: 'room', room: o.door, cmd };
      }
      return { kind: 'sprite', sprite: o.sprite, cmd, def: o.def };
    }
    link1(l, at) {
      if (!l || typeof l !== 'object') { this.err(at, 'a link should be like {"when": "s1", "do": "open", "target": "door1"}'); return; }
      const src = this.source(pick(l, 'when', 'on', 'if', 'from', 'source'), at);
      const action = pick(l, 'do', 'action', 'command', 'then');
      const tgts = arr(pick(l, 'target', 'targets', 'to', 'what'));
      const once = !!l.once;
      if (!src) return;
      const list = tgts.length ? tgts : [undefined];
      for (const id of list) {
        const t = this.targetOf(id, action, at);
        if (!t) continue;
        const delay = pick(l, 'delay', 'after');
        this.edges.push({ src, tgt: t, cmd: t.cmd, at, once, delay: delay != null ? this.num(delay, at, 'delay', 0) : 0 });
      }
    }
    // turn the links into channels, tx/rx ids, commands and relays
    wire() {
      const edges = this.edges || [];
      let next = B.FIRST_USER_CHANNEL;
      const fresh = () => { if (next > B.LAST_CHANNEL) { this.err('', 'out of channels (1023)'); return B.LAST_CHANNEL; } return next++; };
      // the object behind a source or target
      const objKey = (o) => o.kind === 'room' ? o.room : o.kind === 'sprite' ? o.sprite : o.kind === 'channel' ? 'ch' + o.channel : o;
      // 1. targets: group those hit by exactly the same links
      const tgtLinks = new Map();
      edges.forEach((e, i) => { const k = objKey(e.tgt); if (!tgtLinks.has(k)) tgtLinks.set(k, { t: e.tgt, links: [] }); tgtLinks.get(k).links.push(i); });
      const groups = new Map();
      for (const [k, v] of tgtLinks) {
        const sig = v.links.join(',');
        if (!groups.has(sig)) groups.set(sig, { objs: [], channel: null });
        groups.get(sig).objs.push(v.t);
        v.group = groups.get(sig);
      }
      for (const g of groups.values()) {
        const fixed = g.objs.find((o) => o.kind === 'channel');
        g.channel = fixed ? fixed.channel : fresh();
        for (const o of g.objs) if (o.kind !== 'channel') this.setRx(o, g.channel);
      }
      // 2. per source object: what it must send, when
      const bySrc = new Map();
      edges.forEach((e, i) => {
        const k = e.src.kind === 'timer' ? e.src : e.src.kind === 'combo' ? e.src : objKey(e.src);
        if (!bySrc.has(k)) bySrc.set(k, { src: e.src, out: [] });
        const ch = tgtLinks.get(objKey(e.tgt)).group.channel;
        bySrc.get(k).out.push({ ch, cmd: e.cmd, when: this.whenOf(e.src), once: e.once, delay: e.delay, at: e.at });
      });
      for (const { src, out } of bySrc.values()) this.wireSource(src, out, fresh);
      this.channelsUsed = next - B.FIRST_USER_CHANNEL;
    }
    whenOf(src) { return src.event === 'off' || src.event === 'death' || src.event === 'leave' ? 'off' : src.event === 'on' ? 'on' : 'any'; }
    setRx(o, ch) {
      if (o.kind === 'room') for (const si of o.room.sectors) { const s = this.map.sectors[si]; s.ext = s.ext || {}; s.ext.rxID = ch; }
      else if (o.kind === 'sprite') { const sp = o.sprite; sp.ext = sp.ext || {}; sp.ext.rxID = ch; }
    }
    xOf(src) {
      if (src.kind === 'room') return src.room.sectors.map((si) => { const s = this.map.sectors[si]; return (s.ext = s.ext || {}); });
      if (src.kind === 'sprite') { const sp = src.sprite; return [(sp.ext = sp.ext || {})]; }
      return [];
    }
    relay(sector, pos, ext) {
      const p = pos || this.sectorCenter(sector);
      return this.addSprite({ type: 20, stat: 0, cstat: 32768, tile: 0, xr: 8, yr: 8, sector, x: p, z: this.map.sectors[sector].floorz, ext });
    }
    wireSource(src, out, fresh) {
      // merge identical deliveries
      const uniq = [];
      for (const o of out) { const u = uniq.find((q) => q.ch === o.ch && q.cmd === o.cmd && q.delay === o.delay); if (u) { if (u.when !== o.when) u.when = 'any'; u.once = u.once && o.once; } else uniq.push(Object.assign({}, o)); }
      const home = src.kind === 'room' ? src.room.sectors[0] : src.kind === 'sprite' ? src.sprite.sectnum : this.startSprite ? this.startSprite.sectnum : 0;
      const flags = (when) => ({ triggerOn: when === 'off' ? 0 : 1, triggerOff: when === 'on' ? 0 : 1 });
      const needRelay = uniq.length > 1 || uniq.some((u) => u.delay > 0) || src.kind === 'channel' || src.kind === 'timer' || src.kind === 'combo';
      // the object that fires: switch, monster, item, room, door
      const fire = (txID, command, when, once) => {
        for (const x of this.xOf(src)) {
          x.txID = txID; x.command = command;
          Object.assign(x, flags(when));
          if (once) x.triggerOnce = 1;
          if (src.kind === 'room') {
            if (src.event === 'enter') x.Enter = 1;
            if (src.event === 'leave') x.Exit = 1;
          }
          if (src.kind === 'sprite') {
            if (src.event === 'pickup') { x.Pickup = 1; x.triggerOn = 1; }
            if (src.event === 'shoot') x.Impact = 1;
            if (src.event === 'sight') x.Sight = 1;
            if (src.event === 'proximity') x.Proximity = 1;
            if (src.event === 'press') { x.Push = 1; if (src.sprite._switch === 'button' || src.sprite._switch === 'push button') { x.triggerOff = 0; } }
            if (src.event === 'death') { x.triggerOn = 0; x.triggerOff = 1; }
          }
        }
      };
      if (src.kind === 'timer') {
        const per = clamp(Math.round(src.period * 10), 1, 4095);
        const t = this.addSprite({ type: 700, stat: 0, cstat: 32768, tile: 0, sector: home, x: this.sectorCenter(home), z: this.map.sectors[home].floorz, ext: { state: 1, restState: 0, busyTime: per } });
        src = { kind: 'sprite', sprite: t, event: 'timer' };
        if (uniq.length === 1 && !uniq[0].delay) { const u = uniq[0]; Object.assign(t.ext, { txID: u.ch, command: u.cmd, triggerOn: 1, triggerOff: 1 }); return; }
        const X = fresh();
        Object.assign(t.ext, { txID: X, command: 3, triggerOn: 1, triggerOff: 1 });
        for (const u of uniq) this.relay(home, null, { rxID: X, txID: u.ch, command: u.cmd, triggerOn: 1, triggerOff: 1, waitTime: 0, busyTime: u.delay * 10 });
        return;
      }
      if (src.kind === 'combo') {
        // a counting switch: each death adds one; when all are dead it fires
        const n = src.dudes.length, X = fresh();
        for (const d of src.dudes) { d.ext = d.ext || {}; if (d.ext.txID) this.warn('', 'a monster in "all ... die" already starts another link; only one works'); Object.assign(d.ext, { txID: X, command: 1, triggerOn: 0, triggerOff: 1 }); }
        const c = this.addSprite({ type: 22, stat: 0, cstat: 32768, tile: 0, xr: 8, yr: 8, sector: src.dudes[0].sectnum, x: [src.dudes[0].x, src.dudes[0].y], z: src.dudes[0].z, ext: { rxID: X, data1: 0, data2: n, data3: n + 1, data4: 0 } });
        if (uniq.length === 1 && !uniq[0].delay) { Object.assign(c.ext, { txID: uniq[0].ch, command: uniq[0].cmd, triggerOn: 1, triggerOff: 0 }); return; }
        const Y = fresh();
        Object.assign(c.ext, { txID: Y, command: 1, triggerOn: 1, triggerOff: 0 });
        for (const u of uniq) this.relay(c.sectnum, [c.x, c.y], { rxID: Y, txID: u.ch, command: u.cmd, triggerOn: 1, triggerOff: 0 });
        return;
      }
      if (src.kind === 'channel') {
        // level start: relays listen on channel 7
        for (const u of uniq) this.relay(home, null, { rxID: src.channel, txID: u.ch, command: u.cmd, triggerOn: 1, triggerOff: 0, triggerOnce: 1 });
        return;
      }
      for (const x of this.xOf(src)) if (x.txID && x.txID !== 2 && x.txID !== 4 && x.txID !== 5) { this.warn(uniq[0].at, 'this object already sends something; links were merged'); break; }
      if (!needRelay) { const u = uniq[0]; fire(u.ch, u.cmd, u.when, u.once); return; }
      // several deliveries: the object sends its state on a new channel, relays pass it on
      const X = fresh();
      const anyOn = uniq.some((u) => u.when !== 'off'), anyOff = uniq.some((u) => u.when !== 'on');
      fire(X, 2, anyOn && anyOff ? 'any' : anyOn ? 'on' : 'off', uniq.every((u) => u.once));
      const pos = src.kind === 'sprite' ? [src.sprite.x, src.sprite.y] : null;
      const sec = src.kind === 'sprite' ? src.sprite.sectnum : home;
      for (const u of uniq) {
        const f = flags(u.when);
        this.relay(sec, pos, { rxID: X, txID: u.ch, command: u.cmd, triggerOn: f.triggerOn, triggerOff: f.triggerOff, waitTime: 0, Decoupled: 0, busyTime: u.delay * 10 });
      }
    }

    // ---- 11. teleporters, ambience, secrets total, header -------------------------------------------------------
    specials() {
      const MAP = this.map;
      for (const r of this.rooms) {
        if (!r.teleport || !r.sectors || !r.sectors.length) continue;
        const tp = r.teleport, at = r.at;
        const spec = typeof tp === 'string' ? { to: tp } : isPoint(tp) ? { at: tp } : tp;
        const dest = isPoint(spec.at) ? { at: spec.at } : { room: spec.to || spec.room, spot: spec.spot, offset: spec.offset };
        const pos = this.spot(dest, at, 'the teleport destination');
        if (!pos) continue;
        const ang = spec.facing !== undefined ? (ANG[lower(spec.facing)] || 0) : 0;
        const m = this.addSprite({ type: 8, stat: 10, cstat: 32896, tile: 2319, sector: pos.si, x: pos.p, z: this.floorZ(pos.si, pos.p[0], pos.p[1]), ang, ext: false });
        m._marker = true;
        for (const si of r.sectors) {
          const s = MAP.sectors[si];
          s.type = 604; s.ext = s.ext || {};
          Object.assign(s.ext, { Enter: 1, _marker0: m });
        }
      }
      for (const r of this.rooms) {
        if (!r.ambient || !r.sectors || !r.sectors.length) continue;
        const spec = typeof r.ambient === 'object' && !Array.isArray(r.ambient) ? r.ambient : { sound: r.ambient };
        const ext = this.ambientExt(spec.sound, spec, r.at, r);
        if (!ext.data3) continue;
        const si = r.sectors[0], c = G.polyCentroid(r.poly) || this.sectorCenter(si);
        const sec = this.sectorAt(Math.round(c[0]), Math.round(c[1]), r) >= 0 ? this.sectorAt(Math.round(c[0]), Math.round(c[1]), r) : si;
        this.addSprite({ type: 710, stat: 12, cstat: 32896, tile: 2521, sector: sec, x: sec === si && !r.sectors.includes(sec) ? this.sectorCenter(si) : [Math.round(c[0]), Math.round(c[1])], z: MAP.sectors[sec].floorz - 512 * Z, ext });
      }
      if (this.secretCount) {
        const s = this.startSprite;
        this.addSprite({ type: 0, stat: 0, cstat: 32768, tile: 0, xr: 16, yr: 16, sector: s.sectnum, x: [s.x, s.y], z: s.z, ext: { rxID: 7, txID: 1, command: 64 + Math.min(this.secretCount, 191), triggerOn: 1 } });
      }
    }
    finish() {
      const MAP = this.map;
      // sprites in sector order is not needed; markers: their index goes into the sector
      MAP.sprites.forEach((sp, i) => { sp._index = i; });
      for (const s of MAP.sectors) if (s.ext && s.ext._marker0) { s.ext.marker0 = s.ext._marker0._index; delete s.ext._marker0; }
      const st = this.startSprite;
      const header = { startX: st ? st.x : 0, startY: st ? st.y : 0, startZ: st ? st.z : 0, startAng: st ? st.ang : 0, startSector: st ? st.sectnum : 0,
        skyBits: 4, visibility: this.num(this.script.visibility, 'visibility', 'visibility', 800), songId: 0x7474614d, parallaxType: 2, mapRev: 1, numSectors: 0, numWalls: 0, numSprites: 0 };
      const header2 = new Array(128).fill(0);
      'NotBlood Map Studio'.split('').forEach((ch, i) => { header2[i] = ch.charCodeAt(0); });
      const clean = (o) => { const c = {}; for (const k of Object.keys(o)) if (k[0] !== '_' && k !== 'src' && k !== 'owner') c[k] = o[k]; return c; };
      const out = {
        version: 0x700, encrypted: true, header, header2, xsize: { sprite: 56, wall: 24, sector: 60 }, skyOffsets: Array.from({ length: 16 }, (_, i) => i),
        sectors: MAP.sectors.map(clean), walls: MAP.walls.map(clean), sprites: MAP.sprites.map(clean), crcOk: true, trailing: null,
      };
      // x-structure indices
      let n = 0;
      // sectors and walls only need one when something is set; things made with one keep it even when it is
      // empty (Blood stops on a monster without one: actor.cpp asserts every dude has an x-sprite)
      for (const list of [out.sectors, out.walls, out.sprites]) { n = 0; for (const o of list) { if (o.ext && (Object.keys(o.ext).length || list === out.sprites)) o.extra = ++n; else { o.ext = null; o.extra = -1; } } }
      // the sprites: the x-structure is needed by things that do anything
      for (const list of [out.sectors, out.walls, out.sprites]) list.forEach((o, i) => { if (o.ext) o.ext.reference = i; });
      if (out.sprites.length > 16384) this.err('', `the map has ${out.sprites.length} sprites; the limit is 16384`);
      if (out.sprites.filter((s) => s.ext).length > 2048) this.warn('', 'more than 2048 sprites have x-structures; the original Blood allows 2048');
      if (out.sectors.some((s) => Math.abs(s.floorz) > 2e9)) this.err('', 'heights are out of range');
      for (const w of out.walls) if (Math.abs(w.x) > 131072 || Math.abs(w.y) > 131072) { this.warn('', 'some corners are more than 131072 units from 0,0; Blood may draw them badly'); break; }
      this.out = out;
    }

    run() {
      try {
        this.read();
        this.layout();
        this.props();
        this.stairs();
        this.rings();
        this.connect();
        if (this.report.errors.length && !this.opts.keepGoing) return;
        this.heights();
        this.geometry();
        if (!this.geo.sectors.length) { this.err('', 'the map has no rooms', 'add rooms: {"rooms": [{"id": "hall", "rect": [0, 0, 4096, 4096]}]}'); return; }
        this.build();
        this.sectorExtras();
        this.placeThings();
        this.starts();
        this.readLinks();
        this.wire();
        this.specials();
        this.finish();
      } catch (e) {
        if (e instanceof Fail) this.err('', e.message);
        else { this.err('', 'internal error: ' + e.message); if (this.opts.debug) throw e; }
      }
    }
    // what an agent needs to know after building
    summary() {
      const out = this.out;
      const rooms = {};
      for (const r of this.rooms) {
        if (r.conn || r.solid || !r.sectors) continue;
        rooms[r.id] = { box: r.box, floor: r.floor, ceiling: r.sky ? 'sky' : r.ceil, sectors: r.sectors.slice() };
      }
      const doors = {};
      for (const c of this.conns) if (c.pieces) doors[c.id] = { type: c.type, between: [c.A.id, c.B.id], sectors: [].concat(...c.pieces.map((p) => p.sectors || [])) };
      // a name for every sector, for messages ("hall", "door d1", "window w1")
      const names = {};
      for (const r of this.rooms) if (r.sectors && !r.conn && !r.solid) for (const si of r.sectors) if (!names[si] || r.stepOf) names[si] = r.stepOf ? r.stepOf.id : r.id;
      for (const [id, d] of Object.entries(doors)) for (const si of d.sectors) names[si] = `${d.type} ${id}`;
      const windows = [].concat(...Object.values(doors).filter((d) => d.type === 'window').map((d) => d.sectors));
      return {
        sectors: out ? out.sectors.length : 0, walls: out ? out.walls.length : 0, sprites: out ? out.sprites.length : 0,
        secrets: this.secretCount || 0, channels: this.channelsUsed || 0, skyHeight: this.skyHeight, rooms, doors, names, windows,
        start: this.startSprite ? [this.startSprite.x, this.startSprite.y] : null,
      };
    }
  }

  function compile(script, opts) {
    const c = new Compiler(script, opts);
    c.run();
    const ok = !c.report.errors.length && !!c.out;
    return { ok, map: ok ? c.out : null, partial: c.out || null, report: c.report, summary: c.summary(), compiler: c };
  }

  const api = { compile, Compiler, VERSION, Report };
  if (NODE) module.exports = api;
  else root.MSCompile = api;
})(typeof window !== 'undefined' ? window : this);
