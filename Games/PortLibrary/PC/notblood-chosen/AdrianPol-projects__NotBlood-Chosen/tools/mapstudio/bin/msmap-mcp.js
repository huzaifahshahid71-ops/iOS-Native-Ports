#!/usr/bin/env node
// Map Studio as an MCP server. No dependencies.
//   stdio (local):  node msmap-mcp.js            newline-delimited JSON-RPC 2.0 on stdin/stdout
//   HTTP (a server): node msmap-mcp.js --http 8091 [--host 127.0.0.1]
//     MCP's Streamable HTTP transport without streams: POST /mcp with JSON-RPC, a JSON answer. Over HTTP the
//     tools never touch the server's files: scripts and maps come in the request, and the built .MAP and its
//     picture are kept in memory for two hours behind download links (/mcp/files/...). MSMAP_MCP_TOKEN, if
//     set, is needed as "Authorization: Bearer <token>" (or ?key=<token>).
'use strict';
const fs = require('fs');
const path = require('path');
const S = require('../lib/studio.js');

const VERSION = '1.0.0';
const str = (d) => ({ type: 'string', description: d });
const SCRIPT = { description: 'the map script: a JSON object (or the same as text). Read the "guide" tool first.', anyOf: [{ type: 'object' }, { type: 'string' }] };

const TOOLS = [
  { name: 'guide', description: 'The full guide to writing Blood map scripts: sizes, rooms, doors, things, switches, links, templates, recipes. Read this first.', inputSchema: { type: 'object', properties: {} } },
  { name: 'build_map', description: 'Compile a map script into a Blood .MAP and check it. Returns ok, errors, warnings (each with where and how to fix), and a summary. Fix every error and warning, then build again.',
    inputSchema: { type: 'object', properties: { script: SCRIPT, out_path: str('where to write the .MAP (optional)'), svg_path: str('where to write a top-view picture, .svg (optional)'), script_path: str('a script file to build instead of "script"') } } },
  { name: 'check_map', description: 'Check a .MAP file (or a script file): structure, places Caleb can\'t reach, keys behind their own doors, traps, low ceilings, bloodbath starts.',
    inputSchema: { type: 'object', properties: { path: str('a .MAP or .json file'), mode: str('bloodbath, single or coop (optional)') }, required: ['path'] } },
  { name: 'fix_map', description: 'Repair a .MAP: joined walls, sprites in the wrong sector or under the floor, x-structure references, the secret count, moving sectors not at their start.',
    inputSchema: { type: 'object', properties: { path: str('the .MAP to fix'), out_path: str('where to write the fixed map (default: NAME_FIXED.MAP)') }, required: ['path'] } },
  { name: 'list_templates', description: 'List the templates (whole houses, towers, gardens, arenas, lifts, secret rooms ...) you can place with "use". Words filter the list.',
    inputSchema: { type: 'object', properties: { query: str('words to look for, like "building" or "high ground" (optional)') } } },
  { name: 'describe_template', description: 'One template: what it is, its options with defaults, the ids of its rooms and doors, how to place it.',
    inputSchema: { type: 'object', properties: { name: str('template name, like "tower"') }, required: ['name'] } },
  { name: 'list_textures', description: 'Find textures by words: "red brick", "wood floor", "grass", "metal door", "sky". Gives the name to use in a script and the tile number.',
    inputSchema: { type: 'object', properties: { query: str('words, like "stone wall" (empty lists all, about 400)') } } },
  { name: 'list_things', description: 'Find things to place: weapons, ammo, keys, health, armor, power-ups, monsters, traps, decorations, lights, starts.',
    inputSchema: { type: 'object', properties: { query: str('words, like "shotgun", "monster", "tree" (optional)') } } },
  { name: 'list_sounds', description: 'Find Blood sounds by words ("rain", "stone door", "thunder", "creaking door") for a room\'s "ambient", a door\'s or lift\'s "sound", a switch\'s "sound", or a sound thing. Gives the ID and name to use (words work in scripts too).',
    inputSchema: { type: 'object', properties: { query: str('words, a name or an ID'), kind: str('ambient, moving, stop, switch, effect or voice (optional)') } } },
  { name: 'list_themes', description: 'The themes (castle, manor, brick, church, crypt, cave, industrial, hell, garden, snow, warehouse, tomb) and the textures they use.', inputSchema: { type: 'object', properties: {} } },
  { name: 'example', description: 'A whole example map script to start from. Without a name, lists the examples.',
    inputSchema: { type: 'object', properties: { name: str('example name, like "estate" (optional)') } } },
  { name: 'render_topview', description: 'Write a picture of the map from above (.svg): floors shaded by height, walls, things, arrows for links. Returns the file path.',
    inputSchema: { type: 'object', properties: { script: SCRIPT, path: str('a .MAP or script file to draw instead of "script"'), svg_path: str('where to write the .svg') }, required: ['svg_path'] } },
];

// over HTTP: what each tool takes instead of file paths
const MAPB64 = str('the .MAP file as base64 (or give "script" to build one)');
const REMOTE_TOOLS = TOOLS.map((t) => {
  const o = JSON.parse(JSON.stringify(t)), p = o.inputSchema.properties;
  for (const k of ['out_path', 'svg_path', 'script_path', 'path']) delete p[k];
  delete o.inputSchema.required;
  if (o.name === 'build_map') { o.description = 'Compile a map script into a Blood .MAP and check it. Returns ok, errors, warnings (each with where and how to fix), a summary, and download links for the .MAP and a picture from above (kept two hours). Fix every error and warning, then build again.'; p.include_map = { type: 'boolean', description: 'also return the .MAP as base64' }; }
  if (o.name === 'check_map' || o.name === 'fix_map') { p.map_base64 = MAPB64; if (o.name === 'check_map') p.script = SCRIPT; }
  if (o.name === 'fix_map') o.description += ' Returns a download link for the fixed map.';
  if (o.name === 'render_topview') { p.map_base64 = MAPB64; o.description = 'A picture of the map from above (.svg): floors shaded by height, walls, things, arrows for links. Returns a link to it.'; }
  return o;
});
const store = new Map(); // id -> { name, type, data, until }
function keep(name, type, data, base) {
  const now = Date.now();
  for (const [k, v] of store) if (v.until < now) store.delete(k);
  while (store.size >= 200) store.delete(store.keys().next().value);
  const id = require('crypto').randomBytes(9).toString('base64url');
  store.set(id, { name, type, data: Buffer.from(data), until: now + 2 * 3600 * 1000 });
  return `${base}/mcp/files/${id}/${encodeURIComponent(name)}`;
}
const mapOf64 = (a) => { if (!a.map_base64) throw new Error('give "map_base64" (the .MAP as base64)'); return S.MF.parseMap(new Uint8Array(Buffer.from(a.map_base64, 'base64'))); };
const fileName = (script) => (String((script && script.name) || 'MAP').replace(/[^\w-]+/g, '_').toUpperCase().slice(0, 8) || 'MAP');
function remoteCalls(base) {
  return Object.assign({}, CALLS, {
    build_map(a) {
      const script = scriptOf(a);
      const res = S.build(script, {});
      const j = S.asJson(res);
      if (j.summary) delete j.summary.rooms;
      if (res.map) {
        const bytes = S.MF.writeMap(res.map), name = fileName(script) + '.MAP';
        j.download = keep(name, 'application/octet-stream', bytes, base);
        j.topview = keep(fileName(script) + '.svg', 'image/svg+xml', S.TV.svg(res.map, { labels: res.summary.rooms, width: 1600 }), base);
        if (a.include_map) j.map_base64 = Buffer.from(bytes).toString('base64');
      }
      j.next = res.ok ? (j.warnings.length ? 'It builds. Fix the warnings you did not mean, then build again.' : 'Done: no errors or warnings. Download the .MAP from "download".') : 'Fix the errors (each says where and how), then build again.';
      return json(j);
    },
    check_map(a) {
      if (a.script !== undefined) return json(S.asJson(S.build(scriptOf(a), {})));
      const map = mapOf64(a);
      const mode = a.mode || (map.sprites.filter((q) => q.type === 2).length >= 2 ? 'bloodbath' : 'single');
      const check = S.K.check(map, { mode });
      return json(S.asJson({ ok: !check.problems.some((q) => q.level === 'error'), check, summary: { sectors: map.sectors.length, walls: map.walls.length, sprites: map.sprites.length }, files: [] }));
    },
    fix_map(a) {
      const map = mapOf64(a);
      const { fixed } = S.K.fix(map);
      return json({ fixed, download: keep('FIXED.MAP', 'application/octet-stream', S.MF.writeMap(map), base) });
    },
    render_topview(a) {
      let map, labels;
      if (a.map_base64) map = mapOf64(a);
      else { const r = S.C.compile(scriptOf(a), { keepGoing: true }); map = r.map || r.partial; labels = r.summary && r.summary.rooms; if (!map) throw new Error('the script did not make a map:\n' + r.report.text()); }
      return json({ topview: keep('TOPVIEW.svg', 'image/svg+xml', S.TV.svg(map, { labels, width: 1600 }), base) });
    },
  });
}

function scriptOf(a) {
  if (a.script_path) return S.parseScript(fs.readFileSync(a.script_path, 'utf8'), a.script_path);
  if (a.script === undefined) throw new Error('give "script" (the map script) or "script_path"');
  return typeof a.script === 'string' ? S.parseScript(a.script, 'the script') : a.script;
}
const text = (t) => ({ content: [{ type: 'text', text: t }] });
const json = (o) => text(JSON.stringify(o, null, 1));

const CALLS = {
  guide: () => text(S.guide()),
  build_map(a) {
    const res = S.build(scriptOf(a), { out: a.out_path, svg: a.svg_path });
    const j = S.asJson(res);
    if (j.summary) delete j.summary.rooms; // long; the ids are in the script already
    j.next = res.ok ? (j.warnings.length ? 'It builds. Fix the warnings you did not mean, then build again.' : 'Done: no errors or warnings.') : 'Fix the errors (each says where and how), then build again.';
    return json(j);
  },
  check_map(a) { const res = S.checkFile(a.path, { mode: a.mode }); return json(S.asJson(res)); },
  fix_map(a) {
    const map = S.readMapFile(a.path);
    const { fixed } = S.K.fix(map);
    const out = a.out_path || a.path.replace(/(\.map)?$/i, '_FIXED.MAP');
    fs.writeFileSync(out, S.MF.writeMap(map));
    return json({ fixed, wrote: out });
  },
  list_templates: (a) => json(S.templates(a.query).map((t) => ({ name: t.name, also: t.aliases, group: t.group, what: t.desc }))),
  describe_template(a) {
    const t = S.TP.get(a.name);
    if (!t) throw new Error(`no template "${a.name}"; list_templates lists them`);
    return text(S.templateText(S.TP.list().find((x) => x.name === t.name)));
  },
  list_textures: (a) => json(S.textures(a.query).map((t) => ({ name: t.name, tile: t.tile, kind: t.cat, looks: t.desc }))),
  list_things: (a) => json(S.things(a.query)),
  list_themes: () => json(S.T.THEMES),
  list_sounds: (a) => json(S.sounds(a.query, a.kind).slice(0, 60)),
  example: (a) => (a.name ? text(S.example(a.name)) : json(S.examples())),
  render_topview(a) {
    let map, labels;
    if (a.path && !/\.json$/i.test(a.path)) map = S.readMapFile(a.path);
    else {
      const r = S.C.compile(a.path ? S.parseScript(fs.readFileSync(a.path, 'utf8'), a.path) : scriptOf(a), { keepGoing: true });
      map = r.map || r.partial; labels = r.summary && r.summary.rooms;
      if (!map) throw new Error('the script did not make a map:\n' + r.report.text());
    }
    fs.writeFileSync(a.svg_path, S.TV.svg(map, { labels, width: 1600 }));
    return json({ wrote: path.resolve(a.svg_path) });
  },
};

function handle(msg, remote) {
  const { id, method, params } = msg;
  const calls = remote ? remote.calls : CALLS;
  switch (method) {
    case 'initialize':
      return { protocolVersion: (params && params.protocolVersion) || '2025-06-18', capabilities: { tools: {} }, serverInfo: { name: 'blood-map-studio', version: VERSION },
        instructions: 'Blood map maker. Call "guide" first. Then write a map script, call build_map, fix what it reports, repeat until ok with no warnings.' };
    case 'ping': return {};
    case 'tools/list': return { tools: remote ? REMOTE_TOOLS : TOOLS };
    case 'tools/call': {
      const fn = calls[params && params.name];
      if (!fn) throw Object.assign(new Error(`unknown tool ${params && params.name}`), { code: -32602 });
      try { return fn((params && params.arguments) || {}); } catch (e) { return { content: [{ type: 'text', text: 'Error: ' + e.message }], isError: true }; }
    }
    default:
      if (id === undefined) return undefined; // a notification
      throw Object.assign(new Error(`method not found: ${method}`), { code: -32601 });
  }
}

// ---- HTTP -------------------------------------------------------------------------------------------------
function serveHttp(port, host) {
  const http = require('http'), crypto = require('crypto');
  const token = (process.env.MSMAP_MCP_TOKEN || '').trim();
  const allowed = (req, url) => {
    if (!token) return true;
    const got = (/^Bearer\s+(.+)$/i.exec(req.headers.authorization || '') || [])[1] || url.searchParams.get('key') || '';
    return got.length === token.length && crypto.timingSafeEqual(Buffer.from(got), Buffer.from(token));
  };
  const server = http.createServer((req, res) => {
    const url = new URL(req.url, 'http://x');
    const send = (code, body, type, extra) => { res.writeHead(code, Object.assign({ 'Content-Type': type || 'application/json', 'Cache-Control': 'no-store' }, extra || {})); res.end(body); };
    const proto = String(req.headers['x-forwarded-proto'] || 'http').split(',')[0].trim(), hostName = String(req.headers['x-forwarded-host'] || req.headers.host || 'localhost').split(',')[0].trim();
    const base = `${proto}://${hostName}`;
    const fm = /^\/mcp\/files\/([\w-]+)\/[^/]+$/.exec(url.pathname);
    if (fm && req.method === 'GET') {
      const f = store.get(fm[1]);
      if (!f || f.until < Date.now()) return send(404, 'gone (files are kept two hours)', 'text/plain');
      return send(200, f.data, f.type, { 'Content-Disposition': (f.type.startsWith('image/') ? 'inline' : 'attachment') + `; filename="${f.name}"` });
    }
    if (url.pathname !== '/mcp' && url.pathname !== '/mcp/') return send(404, 'not found', 'text/plain');
    if (req.method === 'GET') return send(405, 'POST MCP messages here (Streamable HTTP, JSON answers, no streams)', 'text/plain', { Allow: 'POST' });
    if (req.method === 'DELETE') return send(200, '');
    if (req.method !== 'POST') return send(405, '', 'text/plain', { Allow: 'POST' });
    if (!allowed(req, url)) return send(401, JSON.stringify({ jsonrpc: '2.0', id: null, error: { code: -32001, message: 'this server needs its token: Authorization: Bearer <token>' } }), 'application/json', { 'WWW-Authenticate': 'Bearer' });
    const parts = []; let size = 0, tooBig = false;
    req.on('data', (c) => { size += c.length; if (size > 4 * 1024 * 1024) { tooBig = true; req.destroy(); } else parts.push(c); });
    req.on('end', () => {
      if (tooBig) return send(413, '', 'text/plain');
      let msg;
      try { msg = JSON.parse(Buffer.concat(parts).toString('utf8')); } catch (e) { return send(400, JSON.stringify({ jsonrpc: '2.0', id: null, error: { code: -32700, message: 'parse error' } })); }
      const remote = { calls: remoteCalls(base) };
      const out = [];
      for (const m of Array.isArray(msg) ? msg : [msg]) {
        try { const result = handle(m, remote); if (m.id !== undefined && result !== undefined) out.push({ jsonrpc: '2.0', id: m.id, result }); }
        catch (e) { if (m.id !== undefined) out.push({ jsonrpc: '2.0', id: m.id, error: { code: e.code || -32603, message: e.message } }); }
      }
      if (!out.length) return send(202, '');
      send(200, JSON.stringify(Array.isArray(msg) ? out : out[0]));
    });
  });
  server.listen(port, host, () => console.error(`msmap MCP over HTTP on http://${host}:${port}/mcp${token ? ' (token needed)' : ''}`));
  return server;
}
const argv = process.argv.slice(2), hi = argv.indexOf('--http');
if (hi >= 0) {
  const hostI = argv.indexOf('--host');
  serveHttp(+argv[hi + 1] || 8091, hostI >= 0 ? argv[hostI + 1] : '127.0.0.1');
} else startStdio();

function send(o) { process.stdout.write(JSON.stringify(o) + '\n'); }
function startStdio() {
let buf = '';
process.stdin.setEncoding('utf8');
process.stdin.on('data', (chunk) => {
  buf += chunk;
  let nl;
  while ((nl = buf.indexOf('\n')) >= 0) {
    const line = buf.slice(0, nl).trim();
    buf = buf.slice(nl + 1);
    if (!line) continue;
    let msg;
    try { msg = JSON.parse(line); } catch (e) { send({ jsonrpc: '2.0', id: null, error: { code: -32700, message: 'parse error' } }); continue; }
    for (const m of Array.isArray(msg) ? msg : [msg]) {
      try {
        const result = handle(m);
        if (m.id !== undefined && result !== undefined) send({ jsonrpc: '2.0', id: m.id, result });
      } catch (e) {
        if (m.id !== undefined) send({ jsonrpc: '2.0', id: m.id, error: { code: e.code || -32603, message: e.message } });
      }
    }
  }
});
process.stdin.on('end', () => process.exit(0));
}
