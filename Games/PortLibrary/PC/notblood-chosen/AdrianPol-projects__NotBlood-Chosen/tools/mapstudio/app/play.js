// Blood Map Studio: the walk, made a little game. Wraps the 3D view (../../mapeditor/view3d.js):
// monsters wake up, chase and fight (they can be turned off), Caleb shoots, gets hurt, picks up health,
// dies and starts again. Without the game's tiles everything is drawn as coloured stand-ins the size of
// the real thing. Killing a monster sends its link, like in the game ("when the boss dies, open the gate").
(function (root) {
  'use strict';
  const Z = 16;
  const V3 = () => root.View3D, GEO = () => root.MapGeo, TI = () => root.MSTileInfo, BP = () => root.MSBlood.PLAYER;

  // Caleb as measured in the game (lib/blood.js); the walker's jump is tuned so he gets onto a 1440 ledge
  function tunePlayer() {
    const P = V3().PLAYER, M = BP();
    Object.assign(P, { radius: M.radius, height: M.height, eye: M.eye, step: M.stepMax });
    // feet reach (jumpMax - stepMax) at the top of the jump; apex = (j*16)^2 / (2 * gravity * 16)
    P.jump = Math.sqrt((M.jumpMax - M.stepMax) * 2 * P.gravity / 16);
  }

  // monsters: health (as in Blood's DUDEINFO, rounded), speed (units per 1/60 s), how they fight
  const DUDES = {
    201: { hp: 40, speed: 12, ranged: 1, dmg: 6 }, 202: { hp: 40, speed: 12, ranged: 1, dmg: 9 }, 247: { hp: 40, speed: 12, ranged: 1, dmg: 8 }, 248: { hp: 40, speed: 12, ranged: 1, dmg: 12 },
    249: { hp: 40, speed: 12, ranged: 1, dmg: 9 }, 230: { hp: 40, speed: 0, ranged: 1, dmg: 6 }, 246: { hp: 40, speed: 0, ranged: 1, dmg: 9 },
    203: { hp: 60, speed: 9, dmg: 12 }, 205: { hp: 60, speed: 9, dmg: 12 }, 244: { hp: 60, speed: 9, dmg: 12, ambush: 1 }, 204: { hp: 160, speed: 7, ranged: 1, dmg: 10, range: 3500 },
    206: { hp: 110, speed: 16, dmg: 14 }, 207: { hp: 200, speed: 14, dmg: 18 }, 208: { hp: 100, speed: 0, dmg: 0 }, 209: { hp: 200, speed: 0, dmg: 0 },
    210: { hp: 100, speed: 15, dmg: 14 }, 211: { hp: 80, speed: 22, dmg: 12 }, 212: { hp: 10, speed: 14, dmg: 4 }, 213: { hp: 10, speed: 18, dmg: 4 }, 214: { hp: 20, speed: 18, dmg: 6 },
    215: { hp: 60, speed: 18, dmg: 10 }, 216: { hp: 300, speed: 10, dmg: 20 }, 217: { hp: 120, speed: 12, dmg: 14 }, 218: { hp: 30, speed: 14, dmg: 6 }, 219: { hp: 10, speed: 20, dmg: 3 },
    220: { hp: 10, speed: 16, dmg: 3 }, 221: { hp: 60, speed: 0, ranged: 1, dmg: 6 }, 222: { hp: 60, speed: 0, dmg: 10 }, 223: { hp: 60, speed: 0, ranged: 1, dmg: 10 }, 224: { hp: 60, speed: 0, dmg: 14 },
    227: { hp: 600, speed: 14, ranged: 1, dmg: 20 }, 228: { hp: 300, speed: 14, ranged: 1, dmg: 15 }, 229: { hp: 1600, speed: 8, ranged: 1, dmg: 25 }, 245: { hp: 20, speed: 8, dmg: 0 },
    250: { hp: 10, speed: 14, dmg: 3 }, 251: { hp: 200, speed: 16, dmg: 18 },
  };
  const isDude = (sp) => sp.type >= 200 && sp.type < 255 && sp.statnum !== 10;
  // their animations (BLOOD.RFF's SEQ files): the first one of each monster (dude.cpp's seqStartID), then
  // +0 standing, +1 dying, and the walk the AI uses when it chases (ai*.cpp)
  const SEQ_START = { 201: 4096, 202: 11520, 203: 4352, 204: 4608, 205: 4352, 206: 4864, 207: 5120, 208: 11008, 209: 11264, 210: 5376, 211: 5632, 212: 5888, 213: 6144, 214: 6400, 215: 6656,
    216: 6912, 217: 7168, 218: 7424, 219: 7680, 220: 7936, 221: 8192, 222: 8448, 223: 8704, 224: 8960, 227: 9728, 228: 9984, 229: 10240, 230: 4096, 244: 4352, 245: 12544, 246: 11520,
    247: 12800, 248: 13056, 249: 13312, 250: 13568, 251: 10752 };
  const SEQ_WALK = { 201: 9, 202: 9, 247: 9, 248: 9, 249: 9, 230: 14, 246: 14, 203: 8, 205: 8, 244: 8, 204: 8, 211: 8, 212: 6, 213: 7, 214: 7, 215: 7, 216: 7, 217: 9, 219: 6, 220: 7,
    221: 6, 222: 6, 223: 6, 224: 6, 227: 7, 228: 7, 229: 8, 245: 6, 250: 6, 251: 8 };
  const SEQ_IDLE = { 230: 17, 246: 17 };
  const TICKS = 120; // Blood's clock: 120 ticks a second

  // coloured stand-ins without the game's tiles: [r, g, b, width, height]
  function marker(sp) {
    const t = sp.type, ti = TI() && TI().info(sp.picnum);
    let w = ti ? ti.w * sp.xrepeat / 4 : 256, h = ti ? ti.h * sp.yrepeat / 4 : 256;
    if (!(w > 8)) w = 256; if (!(h > 8)) h = 256;
    w = Math.min(w, 2048); h = Math.min(h, 4096);
    if (isDude(sp)) return [0.85, 0.16, 0.12, Math.max(w, 280), Math.max(h, 700)];
    if (t >= 40 && t <= 50) return [1, 0.55, 0.1, Math.max(w, 200), Math.max(h, 120)];   // weapons
    if (t >= 60 && t <= 81) return [0.95, 0.85, 0.2, Math.max(w, 140), Math.max(h, 100)]; // ammo
    if (t >= 100 && t <= 106) return [1, 0.82, 0.2, 140, 160];                           // keys
    if (t >= 107 && t <= 111) return [0.25, 0.9, 0.35, 180, 160];                        // health
    if (t >= 139 && t <= 144) return [0.3, 0.55, 1, 220, 200];                           // armor
    if (t >= 112 && t <= 136) return [0.75, 0.4, 1, 160, 160];                           // power-ups
    if (t >= 20 && t <= 23) return [0.7, 0.7, 0.7, 120, 120];                            // switches
    if (t >= 400 && t < 460) return [1, 0.35, 0.2, w, h];                                // hazards, traps
    if (t === 0 && h > 1200) return [0.2, 0.45, 0.2, Math.min(w, h * 0.45), h];          // trees and tall things
    if (t === 0 || t === 30 || t === 32) return [0.55, 0.42, 0.3, w, h];                 // decorations, torches
    return null;
  }

  function open(map, overlay, opts) {
    opts = opts || {};
    tunePlayer();
    const hidden = new Set();
    const hasSky = map.sectors.some((s) => s.ceilingstat & 1);
    const dudes = [];
    map.sprites.forEach((sp, i) => {
      if (!isDude(sp)) return;
      const d = DUDES[sp.type] || { hp: 60, speed: 12, dmg: 8 };
      const fl = sp.sectnum >= 0 ? GEO().slopeZ(map, sp.sectnum, sp.x, sp.y, false) : sp.z;
      dudes.push({ i, sp, info: d, hp: (sp.ext && sp.ext.health) || d.hp, awake: false, cool: 0, dz: sp.z - fl, ambush: !!(d.ambush || (sp.ext && sp.ext.dudeAmbush)), deaf: !!(sp.ext && sp.ext.dudeDeaf), walker: null, seenAt: 0 });
    });
    let monsters = opts.monsters !== false;
    const applyMonsters = () => { for (const d of dudes) { if (!monsters || (d.dead && !seqOf(d, 1))) hidden.add(d.i); else hidden.delete(d.i); } };
    const GF = () => root.GameFiles;
    const animated = () => !!(GF() && GF().ready() && GF().seq);
    function seqOf(d, off) { if (!animated() || SEQ_START[d.sp.type] === undefined) return null; const q = GF().seq(SEQ_START[d.sp.type] + off); return q && q.frames.length ? q : null; }
    // each monster plays standing, walking or dying; the frame's tile, size and flags go on the sprite
    function animate() {
      if (!animated()) return;
      const t = performance.now();
      for (const d of dudes) {
        const want = d.dead ? 1 : d.moving ? (SEQ_WALK[d.sp.type] || 0) : (SEQ_IDLE[d.sp.type] || 0);
        if (!d.anim || d.anim.off !== want) { const q = seqOf(d, want) || seqOf(d, 0); d.anim = q ? { off: want, q, t0: t } : null; }
        if (!d.anim) continue;
        const q = d.anim.q, n = q.frames.length;
        let fi = Math.floor(((t - d.anim.t0) / 1000) * TICKS / q.ticksPerFrame);
        fi = d.dead ? Math.min(fi, n - 1) : fi % n;
        const f = q.frames[fi];
        d.sp.picnum = f.tile;
        if (f.xrepeat) d.sp.xrepeat = f.xrepeat;
        if (f.yrepeat) d.sp.yrepeat = f.yrepeat;
        d.sp.cstat = (d.sp.cstat & ~(4 | 8)) | (f.xflip ? 4 : 0) | (f.yflip ? 8 : 0);
      }
    }
    // the weapon in Caleb's hands (BLOOD.RFF's QAV files): the shotgun, still (52) and firing both barrels (55),
    // drawn on a 320x200 screen the way the game's rotatesprite does (tile centre, picanm offsets, z = size)
    const QAV_IDLE = 52, QAV_FIRE = 55;
    const tileCanvas = new Map();
    function tileCv(n) {
      if (tileCanvas.has(n)) return tileCanvas.get(n);
      const img = GF().tileImage(n), c = img ? document.createElement('canvas') : null;
      if (c) { c.width = img.width; c.height = img.height; c.getContext('2d').putImageData(img, 0, 0); }
      tileCanvas.set(n, c);
      return c;
    }
    let wCv = null, firing = 0, bob = 0;
    function drawWeapon(dt) {
      if (!animated() || !GF().qav(QAV_IDLE)) return;
      if (!wCv) { wCv = document.createElement('canvas'); wCv.className = 'weapon'; wCv.style.cssText = 'position:absolute;inset:0;width:100%;height:100%;pointer-events:none;image-rendering:pixelated'; overlay.insertBefore(wCv, overlay.querySelector('.hud')); }
      const Wd = overlay.clientWidth, Hd = overlay.clientHeight;
      if (wCv.width !== Wd || wCv.height !== Hd) { wCv.width = Wd; wCv.height = Hd; }
      const g = wCv.getContext('2d');
      g.clearRect(0, 0, Wd, Hd);
      if (api.mode !== 'walk' || game.dead) return;
      g.imageSmoothingEnabled = false;
      const t = performance.now();
      let q = GF().qav(QAV_IDLE), ticks = 0;
      if (firing) { const f = GF().qav(QAV_FIRE); ticks = ((t - firing) / 1000) * TICKS; if (f && ticks < f.duration) q = f; else firing = 0; }
      const fr = q.frames[Math.min(q.frames.length - 1, Math.floor(ticks / q.ticksPerFrame))];
      // a little sway while walking
      const moving = Math.hypot(W.st.x - (bob.x || 0), W.st.y - (bob.y || 0)) > 1;
      bob = { x: W.st.x, y: W.st.y, p: (bob.p || 0) + (moving ? dt / 140 : 0) };
      const sx = Math.sin(bob.p) * 4, sy = Math.abs(Math.cos(bob.p)) * 4;
      const sc = Hd / 200, ox = (Wd - 320 * sc) / 2;
      for (const tl of fr.tiles) {
        const info = GF().tile(tl.picnum), c = tileCv(tl.picnum);
        if (!info || !c) continue;
        const z = (tl.z || 65536) / 65536, pa = info.picanm | 0;
        let xo = 0, yo = 0;
        if (!(tl.stat & 16)) { xo = ((pa << 16) >> 24) + (info.w >> 1); yo = ((pa << 8) >> 24) + (info.h >> 1); }
        const x = 160 + sx + tl.x - xo * z, y = 220 + sy + tl.y - yo * z;
        g.globalAlpha = tl.stat & 1 ? (tl.stat & 32 ? 0.33 : 0.66) : 1;
        g.save();
        g.translate(ox + x * sc, y * sc);
        if (tl.stat & 4) { g.translate(0, info.h * z * sc); g.scale(1, -1); }
        g.drawImage(c, 0, 0, info.w * z * sc, info.h * z * sc);
        g.restore();
      }
      g.globalAlpha = 1;
    }
    applyMonsters();
    const game = { hp: 100, kills: 0, fireCool: 0, dead: false, start: null, healthSeen: new Set() };

    const api = V3().open(map, overlay, {
      walk: opts.walk, at: opts.at, hidden, markers: marker, pointerLock: true, dollhouse: opts.dollhouse || 'back',
      clear: (m) => (m === 'walk' ? (hasSky ? [0.13, 0.15, 0.22] : [0.05, 0.03, 0.035]) : [0.1, 0.07, 0.08]),
      help: (m, textured) => (m === 'walk'
        ? 'WASD move · mouse: click, then look (Esc frees it) · click or Ctrl: shoot · E use · Space jump · Shift run · M monsters' + (opts.onEdit ? ' · look at a floor, ceiling or wall: PgUp/PgDn raise or lower, [ ] texture, T what it is' : '')
        : 'Drag to turn, scroll or pinch to zoom. Walls facing you are left out so you see in; Walk shows everything.') + (textured ? '' : ' · No Blood files yet: play the game at /play/ once in this browser, or use Game files (top right), for the real textures.'),
      spriteFilter: (sp) => sp.statnum !== 10 || isDude(sp),
      onFire: () => fire(),
      onKey: (e, a) => {
        if (e.code === 'KeyM') { setMonsters(!monsters); return true; }
        if ((e.code === 'ControlLeft' || e.code === 'ControlRight' || e.code === 'KeyF') && a.mode === 'walk') { fire(); return true; }
        if (e.code === 'Escape' && document.pointerLockElement !== a.canvas) { a.close(); return true; }
        if (game.dead && (e.code === 'KeyE' || e.code === 'Space' || e.code === 'Enter')) { respawn(); return true; }
        // editing in 3D (the page decides what it changes): the surface looked at in the room Caleb stands in
        const act = { PageUp: 'up', PageDown: 'down', BracketLeft: 'prevtex', BracketRight: 'nexttex', KeyT: 'tell' }[e.code];
        if (act && opts.onEdit && a.mode === 'walk') {
          const st = a.walker.st;
          const surface = st.pitch < -0.35 ? 'floor' : st.pitch > 0.35 ? 'ceiling' : 'wall';
          const r = opts.onEdit({ action: act, surface, sector: st.sector, fine: e.shiftKey, at: { x: st.x, y: st.y, z: st.z, ang: st.ang, sector: st.sector, pitch: st.pitch } }, a);
          if (typeof r === 'string') a.message(r);
          return true;
        }
        return false;
      },
      onFrame: (a, dt) => frame(a, dt),
      onState: (o, state) => stateSound(o, state),
      onMove: (sector, phase, to) => sectorSound(sector, phase, to),
      onClose: (st) => { stopSounds(); if (opts.onClose) opts.onClose(st); },
    });
    // the game's own bits on top of the view
    const top = overlay.querySelector('.v3d-top');
    const mb = document.createElement('button');
    const setLabel = () => { mb.textContent = 'Monsters: ' + (monsters ? 'on' : 'off'); mb.classList.toggle('on', monsters); };
    mb.onclick = () => setMonsters(!monsters);
    top.insertBefore(mb, top.querySelector('[data-m=close]'));
    setLabel();
    const add = (cls, html) => { const el = document.createElement('div'); el.className = cls; if (html) el.innerHTML = html; overlay.appendChild(el); return el; };
    const hud = add('hud', '<span class="hp"></span><span class="kills"></span>');
    add('cross');
    const hurt = add('hurt'), flash = add('flash');
    const fireBtn = document.createElement('button');
    fireBtn.className = 'v3d-run'; fireBtn.style.right = '272px'; fireBtn.textContent = 'Fire';
    fireBtn.addEventListener('pointerdown', (e) => { e.preventDefault(); fire(); });
    overlay.appendChild(fireBtn);
    const hpEl = hud.querySelector('.hp'), killEl = hud.querySelector('.kills');
    function setMonsters(on) { monsters = on; applyMonsters(); setLabel(); api.message('Monsters ' + (on ? 'on' : 'off')); if (opts.onMonsters) opts.onMonsters(on); }
    const W = api.walker;
    game.start = { x: W.st.x, y: W.st.y, z: W.st.z, ang: W.st.ang, sector: W.st.sector };

    // can a see b? steps along the line, every point must be in a sector, between its floor and ceiling
    function sees(ax, ay, az, sa, bx, by, bz) {
      const d = Math.hypot(bx - ax, by - ay), n = Math.max(1, Math.ceil(d / 256));
      let s = sa;
      for (let k = 1; k < n; k++) {
        const t = k / n, x = ax + (bx - ax) * t, y = ay + (by - ay) * t, z = az + (bz - az) * t;
        s = GEO().sectorAt(map, x, y, s);
        if (s < 0) return false;
        const f = -GEO().slopeZ(map, s, x, y, false) / Z, c = -GEO().slopeZ(map, s, x, y, true) / Z;
        if (z < f || (z > c && !(map.sectors[s].ceilingstat & 1))) return false;
      }
      return true;
    }
    function hurtMe(n) {
      if (game.dead || n <= 0) return;
      game.hp -= n;
      hurt.classList.add('on'); setTimeout(() => hurt.classList.remove('on'), 120);
      if (game.hp <= 0) { game.hp = 0; game.dead = true; api.message('You died. Press E to try again.'); }
    }
    function respawn() {
      Object.assign(W.st, { x: game.start.x, y: game.start.y, z: game.start.z, ang: game.start.ang, sector: game.start.sector, vz: 0, pitch: 0 });
      game.hp = 100; game.dead = false;
      for (const d of dudes) if (!d.dead) d.awake = false;
    }
    function kill(d) {
      d.dead = true; game.kills++;
      d.anim = null;
      // with the game's animations the body falls and stays; without them it goes
      if (!seqOf(d, 1)) hidden.add(d.i);
      // the game sends a dying monster's link (the compiler makes deaths send on "off")
      const x = d.sp.ext;
      if (x) { if (!x.state) x.state = 1; api.triggers.operate({ kind: 'sprite', i: d.i }, 0); }
    }
    function fire() {
      if (api.mode !== 'walk' || game.dead || game.fireCool > 0) return;
      game.fireCool = 450;
      playAt(412, null, null, false);
      if (animated() && GF().qav(QAV_FIRE)) { firing = performance.now(); game.fireCool = Math.max(450, GF().qav(QAV_FIRE).duration / TICKS * 1000); }
      else { flash.classList.add('on'); setTimeout(() => flash.classList.remove('on'), 60); }
      if (!monsters) return;
      const st = W.st, eye = W.eye();
      // the noise wakes monsters that aren't deaf: near ones always, farther ones if they can see Caleb
      for (const d of dudes) {
        if (d.dead || d.awake || d.deaf) continue;
        const dist = Math.hypot(d.sp.x - st.x, d.sp.y - st.y);
        if (dist < 5000 || (dist < 16000 && sees(d.sp.x, d.sp.y, -d.sp.z / Z + 500, d.sp.sectnum, eye[0], eye[2], eye[1]))) d.awake = true;
      }
      let best = null, bd = 16000;
      for (const d of dudes) {
        if (d.dead) continue;
        const dx = d.sp.x - st.x, dy = d.sp.y - st.y, dist = Math.hypot(dx, dy);
        if (dist > bd) continue;
        const off = Math.abs(((Math.atan2(dy, dx) - st.ang + Math.PI * 3) % (Math.PI * 2)) - Math.PI);
        if (off > Math.atan2(260, dist) + 0.02) continue;
        const mz = -d.sp.z / Z + 400;
        const aim = eye[1] + Math.tan(st.pitch) * dist;
        if (Math.abs(aim - mz) > 700 + dist * 0.05) continue;
        if (!sees(eye[0], eye[2], eye[1], st.sector, d.sp.x, d.sp.y, mz)) continue;
        best = d; bd = dist;
      }
      if (!best) return;
      best.awake = true;
      best.hp -= bd < 1500 ? 60 : bd < 4000 ? 40 : 25;
      if (best.hp <= 0) { kill(best); api.message(best.sp.ext && best.sp.ext.txID ? 'Killed (and that set something off)' : 'Killed'); }
    }
    // ---- sounds (with SOUNDS.RFF loaded): ambience as asound.cpp mixes it, door and lift sounds as
    // triggers.cpp plays them (start opening data1, done data2, start closing data3, done data4), sound
    // generators (data2), player sounds (data1), switch clicks (data1 on, data2 off), the shotgun (412)
    const AU = () => root.MSAudio;
    const sounding = () => !!(AU() && AU().ready());
    const playing = new Set();
    function stopSounds() { for (const h of playing) h.stop(); playing.clear(); for (const c of ambient.values()) if (c.h) c.h.stop(); ambient.clear(); }
    function hear(x, y) {
      const st = W.st, d = Math.hypot(x - st.x, y - st.y);
      const a = Math.atan2(y - st.y, x - st.x) - st.ang;
      return { vol: Math.max(0, Math.min(1, 1 - d / 12000)), pan: Math.sin(a) * 0.8 };
    }
    function playAt(id, x, y, loop, key) {
      if (!id || !sounding()) return null;
      const h0 = key && keyed.get(key);
      if (h0) { h0.stop(); playing.delete(h0); }
      const e = x == null ? { vol: 1, pan: 0 } : hear(x, y);
      const h = AU().play(id, { volume: e.vol, pan: e.pan, loop });
      if (h) { playing.add(h); h.x = x; h.y = y; if (key) keyed.set(key, h); }
      return h;
    }
    const keyed = new Map();
    const soundSprite = (sector) => map.sprites.find((q) => q.type === 709 && q.sectnum === sector && q.ext);
    function sectorSound(sector, phase, to) {
      const sp = soundSprite(sector);
      if (!sp) return;
      const x = sp.ext, id = phase === 'start' ? (to ? x.data1 : x.data3) : (to ? x.data2 : x.data4);
      // the stop sound takes the moving one's place (same channel in the game); a moving sound loops
      if (phase === 'end') { const h = keyed.get('sec' + sector); if (h) { h.stop(); playing.delete(h); keyed.delete('sec' + sector); } }
      if (id) playAt(id, sp.x, sp.y, phase === 'start', phase === 'start' ? 'sec' + sector : null);
    }
    function stateSound(o, state) {
      if (o.kind !== 'sprite') return;
      const sp = map.sprites[o.i], x = sp.ext || {};
      if (sp.type === 708 && state) playAt(x.data2, sp.x, sp.y, false);
      else if (sp.type === 711 && state) playAt(x.data1, null, null, false);
      else if ((sp.type === 20 || sp.type === 21) && !(sp.cstat & 32768)) playAt(state ? x.data1 : x.data2, sp.x, sp.y, false);
    }
    const ambient = new Map(); // sound id -> { h }
    function updateSounds() {
      if (!sounding()) return;
      const st = W.st, z = st.z + V3().PLAYER.eye;
      // ambience: each sprite adds data4 (of 127) at data1 or nearer, fading to 0 at data2; one channel a sound
      const sum = new Map();
      for (const sp of map.sprites) {
        if (sp.type !== 710 || !sp.ext || !sp.ext.state || !(sp.ext.data1 < sp.ext.data2)) continue;
        const x = sp.ext, d = Math.hypot(sp.x - st.x, sp.y - st.y, (-sp.z / Z - z) / 4);
        const vs = Math.min(127, x.data4 || 0) / 127, t = Math.max(0, Math.min(vs, vs * (x.data2 - d) / (x.data2 - x.data1)));
        sum.set(x.data3, (sum.get(x.data3) || 0) + t);
      }
      for (const [id, v] of sum) {
        let c = ambient.get(id);
        if (!c) { c = { h: AU().play(id, { volume: 0, loop: 'whole' }) }; ambient.set(id, c); }
        if (c.h) c.h.set(Math.min(1, v) * 0.8, 0);
      }
      for (const h of playing) { if (h.done) playing.delete(h); else if (h.x != null) { const e = hear(h.x, h.y); h.set(e.vol, e.pan); } }
    }
    function frame(a, dt) {
      updateSounds();
      game.fireCool = Math.max(0, game.fireCool - dt);
      const st = W.st;
      // health pickups heal (the view hides picked-up things)
      for (const i of hidden) {
        if (game.healthSeen.has(i)) continue;
        const sp = map.sprites[i];
        if (sp.type >= 107 && sp.type <= 111) { game.healthSeen.add(i); game.hp = Math.min(sp.type === 107 ? 200 : 100, game.hp + ({ 107: 100, 108: 20, 109: 25, 110: 100, 111: 30 }[sp.type] || 20)); }
        else if (sp.type < 200) game.healthSeen.add(i);
      }
      // damage floors
      const sec = map.sectors[st.sector];
      if (sec && sec.ext && sec.ext.damageType !== undefined && sec.type === 618 && st.z <= W.floorAt(st.sector, st.x, st.y) + 8) { game.burn = (game.burn || 0) + dt; if (game.burn > 500) { game.burn = 0; hurtMe(Math.max(2, (sec.ext.data || 10) >> 1)); } }
      hpEl.textContent = '♥ ' + Math.max(0, Math.round(game.hp));
      const alive = dudes.filter((d) => !d.dead).length;
      killEl.textContent = monsters && dudes.length ? 'kills ' + game.kills + '/' + dudes.length : '';
      animate();
      drawWeapon(dt);
      if (!monsters || game.dead) return;
      const eye = W.eye();
      for (const d of dudes) {
        if (d.dead) continue;
        const sp = d.sp, dx = st.x - sp.x, dy = st.y - sp.y, dist = Math.hypot(dx, dy);
        const mz = -sp.z / Z + 500;
        d.cool = Math.max(0, d.cool - dt);
        // waking: sees Caleb (ambushers only up close)
        if (!d.awake && dist < (d.ambush ? 2500 : 14000) && (now() - d.seenAt > 250)) { d.seenAt = now(); if (sees(sp.x, sp.y, mz, sp.sectnum, eye[0], eye[2], eye[1])) d.awake = true; }
        if (!d.awake) continue;
        const info = d.info;
        const range = info.ranged ? (info.range || 7000) : 700;
        const ang = Math.atan2(dy, dx);
        sp.ang = Math.round(((ang / (Math.PI * 2)) * 2048 + 2048) & 2047);
        // move: walkers that keep to Blood's steps and walls
        const want = info.ranged ? (dist > range * 0.6 ? 1 : 0) : (dist > 520 ? 1 : 0);
        d.moving = !!(info.speed && want);
        if (info.speed && want) {
          if (!d.walker) {
            const s = sp.sectnum;
            d.walker = V3().Walker(map, { at: { x: sp.x, y: sp.y, z: -GEO().slopeZ(map, s, sp.x, sp.y, false) / Z, ang, sector: s } });
          }
          const w = d.walker;
          w.st.ang = ang;
          const save = V3().PLAYER.speed;
          V3().PLAYER.speed = info.speed;
          w.step(1, 0, false, false, dt / (1000 / 60));
          V3().PLAYER.speed = save;
          if (w.st.sector >= 0) {
            sp.x = Math.round(w.st.x); sp.y = Math.round(w.st.y); sp.sectnum = w.st.sector;
            sp.z = Math.round(GEO().slopeZ(map, w.st.sector, sp.x, sp.y, false) + d.dz);
          }
        }
        // attack
        if (d.cool <= 0 && info.dmg && dist < range && Math.abs(st.z - (-sp.z / Z)) < 1400) {
          d.cool = info.ranged ? 1400 + Math.random() * 800 : 900;
          if (!info.ranged || (sees(sp.x, sp.y, mz, sp.sectnum, eye[0], eye[2], eye[1]) && Math.random() < 0.65)) hurtMe(info.dmg);
        }
      }
      void alive;
    }
    const now = () => performance.now();
    root.Play.current = api; // for tests and pages driving it
    return Object.assign(api, { setMonsters, game, dudes, sounds: () => ({ ambient: [...ambient.keys()], playing: [...playing].filter((h) => !h.done).length, keyed: [...keyed.keys()] }) });
  }

  root.Play = { open, marker, DUDES, tunePlayer };
})(typeof window !== 'undefined' ? window : this);
