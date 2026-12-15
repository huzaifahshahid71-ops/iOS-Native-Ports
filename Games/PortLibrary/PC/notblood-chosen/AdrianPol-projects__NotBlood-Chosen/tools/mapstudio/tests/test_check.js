// Map Studio checker tests: node tests/test_check.js
// The estate must check clean; a map with known mistakes must report each one; fix() must repair a damaged map.
'use strict';
const assert = require('assert');
const fs = require('fs');
const path = require('path');
const S = require('../lib/studio.js');

const ex = (n) => S.parseScript(S.example(n), n);
const warn = (res, re) => res.check.problems.some((p) => p.level !== 'note' && re.test(p.at + ' ' + p.message));

// ---- the examples check clean ------------------------------------------------------------------
for (const n of ['estate', 'demo']) {
  const res = S.build(ex(n));
  assert.ok(res.ok, `${n} is not ok:\n${S.reportText(res)}`);
  const bad = res.check.problems.filter((p) => p.level !== 'note');
  if (n === 'estate') assert.deepStrictEqual(bad, [], `estate has problems:\n${S.reportText(res)}`);
  // the same map without the script's names and windows: still clean
  const bare = S.K.check(S.MF.parseMap(S.MF.writeMap(res.map)), { mode: res.compiler.mode }).problems.filter((p) => p.level !== 'note' && !/secret/.test(p.message));
  if (n === 'estate') assert.deepStrictEqual(bare, [], 'estate as a bare .MAP has problems:\n' + S.K.text({ problems: bare }));
}

// ---- a map with mistakes -----------------------------------------------------------------------
const broken = {
  name: 'broken', mode: 'single',
  rooms: [
    { id: 'start', rect: [0, 0, 3072, 3072], things: [{ thing: 'player start', spot: 'center' }] },
    { id: 'vault', size: [2048, 2048], east_of: 'start', gap: 128, things: [{ thing: 'skull key' }] },
    { id: 'island', size: [2048, 2048], south_of: 'start', gap: 512, things: [{ thing: 'doctors bag' }] },
    { id: 'pit', rect: [512, 512, 1536, 1536], in: 'start', sink: 2048 },
  ],
  connections: [{ id: 'd1', type: 'door', between: ['start', 'vault'], key: 'skull' }],
};
const res = S.build(broken);
const txt = S.reportText(res);
assert.ok(warn(res, /vault.*key/i), 'the key behind its own door is not reported:\n' + txt);
assert.ok(warn(res, /island.*can't get here/i), 'the room with no way in is not reported:\n' + txt);
assert.ok(warn(res, /doctors bag/i), 'the pickup nobody can reach is not reported:\n' + txt);
assert.ok(warn(res, /pit.*can't get back out/i), 'the pit trap is not reported:\n' + txt);

// ---- fix() repairs a damaged map ---------------------------------------------------------------
const good = S.build(ex('demo')).map;
const dmg = S.MF.parseMap(S.MF.writeMap(good));
const red = dmg.walls.findIndex((w) => w.nextwall >= 0);
const other = dmg.walls[red].nextwall;
dmg.walls[red].nextwall = -1; dmg.walls[red].nextsector = -1;
dmg.sprites[0].sectnum = (dmg.sprites[0].sectnum + 1) % dmg.sectors.length;
const before = S.V.structure(dmg, { strict: true }).filter((p) => p.level === 'error').length;
assert.ok(before > 0, 'the damage was not noticed');
const { fixed } = S.K.fix(dmg);
assert.ok(fixed.length >= 2, 'fix did nothing: ' + fixed.join('; '));
assert.strictEqual(dmg.walls[red].nextwall, other, 'the wall link was not put back');
assert.deepStrictEqual(S.V.structure(dmg, { strict: true }).filter((p) => p.level === 'error'), [], 'still broken after fix');

// ---- monsters always carry an x-sprite (the game stops without one); a map without them is caught and fixed ----
{
  const r = S.C.compile({ mode: 'single', rooms: [{ id: 'a', rect: [0, 0, 4096, 4096], things: [{ thing: 'player start', spot: 'west' }, { thing: 'axe zombie', spot: 'east' }, { thing: 'hell hound', count: 2 }] }] });
  const dudes = r.map.sprites.filter((q) => q.statnum === 6);
  assert.strictEqual(dudes.length, 3);
  assert.ok(dudes.every((q) => q.ext && q.extra > 0), 'every monster has an x-sprite');
  const back = S.MF.parseMap(S.MF.writeMap(r.map));
  assert.ok(back.sprites.filter((q) => q.statnum === 6).every((q) => q.ext), 'and keeps it in the file');
  for (const q of back.sprites) if (q.statnum === 6) { q.ext = null; q.extra = -1; }
  assert.ok(S.V.structure(back).some((p) => /without an x-sprite/.test(p.message)), 'a monster without one is an error');
  assert.ok(S.K.fix(back).fixed.some((f) => /x-sprite/.test(f)));
  assert.ok(!S.V.structure(back).some((p) => /without an x-sprite/.test(p.message)), 'fix() gives it one');
}

// ---- the command line --------------------------------------------------------------------------
const { execFileSync } = require('child_process');
const OUT = process.env.MS_OUT || path.join(require('os').tmpdir(), 'mapstudio-test');
fs.mkdirSync(OUT, { recursive: true });
const cli = path.join(__dirname, '..', 'bin', 'msmap.js');
const script = path.join(OUT, 'cli_estate.json');
fs.writeFileSync(script, S.example('estate'));
const out = execFileSync('node', [cli, 'build', script, '-o', path.join(OUT, 'CLI.MAP'), '--json']).toString();
const j = JSON.parse(out);
assert.ok(j.ok && j.errors.length === 0 && fs.existsSync(path.join(OUT, 'CLI.MAP')), 'msmap build failed');
const bad = path.join(OUT, 'cli_bad.json');
fs.writeFileSync(bad, '{"rooms": [{"id": "a", "rect": [0,0,1024,1024]},]}');
let code = 0, err = '';
try { execFileSync('node', [cli, 'build', bad], { stdio: 'pipe' }); } catch (e) { code = e.status; err = e.stderr.toString(); }
assert.strictEqual(code, 1); assert.ok(/comma before/.test(err), 'no hint for the trailing comma: ' + err);
assert.ok(/tower/.test(execFileSync('node', [cli, 'templates', 'tower']).toString()));
assert.ok(/brick_red/.test(execFileSync('node', [cli, 'textures', 'red', 'brick']).toString()));

console.log('check ok: examples clean, 4 mistakes found, fix repairs, command line works');

// ---- every whole map in the guide builds without errors or warnings --------------------------------
{
  const md = fs.readFileSync(path.join(__dirname, '..', 'AGENTS.md'), 'utf8');
  let k = 0;
  for (const m of md.matchAll(/```json\n([\s\S]*?)```/g)) {
    let j; try { j = JSON.parse(m[1]); } catch (e) { continue; }
    if (!j.rooms) continue;
    const r = S.build(j);
    const bad = [].concat(r.report.errors, r.report.warnings, r.check ? r.check.problems.filter((p) => p.level !== 'note') : []);
    assert.ok(r.ok && !bad.length, `guide example ${k} has problems:\n${S.reportText(r)}`);
    k++;
  }
  assert.ok(k >= 5, 'the guide lost its examples');
  console.log(`guide ok: ${k} examples build clean`);
}

// ---- the MCP server answers over stdio ----------------------------------------------------------------
{
  const { spawnSync } = require('child_process');
  const msgs = [
    { jsonrpc: '2.0', id: 1, method: 'initialize', params: { protocolVersion: '2025-06-18', capabilities: {}, clientInfo: { name: 'test', version: '1' } } },
    { jsonrpc: '2.0', method: 'notifications/initialized' },
    { jsonrpc: '2.0', id: 2, method: 'tools/list' },
    { jsonrpc: '2.0', id: 3, method: 'tools/call', params: { name: 'build_map', arguments: { script: ex('demo') } } },
    { jsonrpc: '2.0', id: 4, method: 'tools/call', params: { name: 'build_map', arguments: { script: '{"rooms": [}' } } },
  ];
  const r = spawnSync('node', [path.join(__dirname, '..', 'bin', 'msmap-mcp.js')], { input: msgs.map((m) => JSON.stringify(m)).join('\n') + '\n' });
  const res = r.stdout.toString().trim().split('\n').map((l) => JSON.parse(l));
  assert.strictEqual(res.length, 4, 'one answer per request (none for the notification)');
  assert.strictEqual(res[0].result.serverInfo.name, 'blood-map-studio');
  assert.ok(res[1].result.tools.length >= 10);
  assert.strictEqual(JSON.parse(res[2].result.content[0].text).ok, true);
  assert.ok(res[3].result.isError && /not valid JSON/.test(res[3].result.content[0].text));
  console.log('mcp ok: ' + res[1].result.tools.length + ' tools');
}

// ---- Blood's own maps (in notblood.pk3): the checker runs on every one and finds no errors in them ------
{
  const pk3 = path.join(__dirname, '..', '..', '..', 'notblood.pk3');
  let dir = null;
  try { dir = fs.mkdtempSync(path.join(require('os').tmpdir(), 'bloodmaps-')); execFileSync('unzip', ['-q', '-j', '-o', pk3, 'validatedemos/*.MAP', 'validatedemos/*.map', '-d', dir], { stdio: 'ignore' }); } catch (e) { dir = null; }
  const maps = dir ? fs.readdirSync(dir).filter((f) => /\.map$/i.test(f)) : [];
  if (!maps.length) console.log('Blood maps skipped: no notblood.pk3 or unzip');
  else {
    for (const f of maps) {
      const res = S.checkFile(path.join(dir, f));
      const errs = res.check.problems.filter((p) => p.level === 'error');
      assert.deepStrictEqual(errs, [], `${f}: the game plays it, but the checker calls these errors`);
    }
    console.log(`Blood maps ok: ${maps.length} of Blood's maps check without errors`);
  }
}

// ---- sounds by words (data/blood_map_sounds.json): the right IDs land in the right fields -------------------
{
  const r = S.C.compile({ mode: 'single', rooms: [
    { id: 'a', rect: [0, 0, 4096, 4096], ambient: 'rain', things: [{ thing: 'player start' }, { sound: 'thunder', id: 'boom' }, { thing: 'player sound', sound: 3009 }] },
    { id: 'b', size: [2048, 2048], east_of: 'a', gap: 128, ambient: { sound: 'crickets', volume: 300, near: 2000, far: 1000 } }],
    doors: [{ id: 'd', between: ['a', 'b'], sound: { start: 'creaking door', stop: 'door shut' } }],
    switches: [{ id: 's', room: 'a', wall: 'north', sound: 'latch' }], links: [{ when: 's', do: 'on', target: 'boom' }] });
  assert.ok(r.ok, r.report.text());
  const sp = (t) => r.map.sprites.filter((q) => q.type === t);
  const amb = sp(710);
  assert.deepStrictEqual(amb.map((q) => q.ext.data3).sort((x, y) => x - y), [11, 27], 'rain is RAIN2 (27), crickets AMB11 (11)');
  assert.ok(amb.every((q) => q.ext.state === 1 && q.ext.data1 < q.ext.data2 && q.ext.data4 <= 127 && q.statnum === 12), 'ambience is on, its near is less than its far, volume at most 127');
  assert.ok(r.report.warnings.some((w) => /ambience reaches/.test(w.message)), 'far before near is reported');
  assert.strictEqual(sp(708)[0].ext.data2, 254, 'thunder is THUNDER1 (254)');
  assert.strictEqual(sp(711)[0].ext.data1, 3009);
  const door = sp(709)[0].ext;
  assert.ok(S.SND.get(door.data1).category.includes('MOVING') || S.SND.get(door.data1).description.match(/creak/i), 'a creaking start sound');
  assert.ok(/STOP/.test(S.SND.get(door.data2).category), 'a stop sound');
  assert.strictEqual(sp(20)[0].ext.data1, 203, 'latch is QLATCH2 (203)');
  const bad = S.C.compile({ mode: 'single', rooms: [{ id: 'a', rect: [0, 0, 4096, 4096], ambient: 'zzzz', things: [{ thing: 'player start' }, { sound: 154 }] }] });
  assert.ok(bad.report.errors.some((e) => /no sound matches "zzzz"/.test(e.message)), 'an unknown sound is an error');
  assert.ok(bad.report.warnings.some((e) => /no audio/.test(e.message)), 'a sound without audio is a warning');
  assert.ok(/RAIN2/.test(execFileSync('node', [cli, 'sounds', 'rain', '--kind', 'ambient']).toString()));
  console.log('sounds ok: words become the right sound IDs in ambience, doors, switches and sound things');
}

// ---- standing decorations touch the floor; floating ones are found and put down ------------------------------
{
  const names = ['headstone', 'headstone 2', 'headstone 3', 'tombstone', 'wooden barrel', 'chair', 'urn', 'pine tree', 'angel statue'];
  const r = S.C.compile({ mode: 'single', rooms: [{ id: 'a', rect: [0, 0, 12288, 4096], things: [{ thing: 'player start' }].concat(names.map((n, i) => ({ thing: n, at: [800 + i * 1200, 2048] }))) }] });
  assert.ok(r.ok, r.report.text());
  assert.ok(!r.check, 'compile only');
  const res = S.K.check(r.map, { mode: 'single', strict: true });
  assert.ok(!res.problems.some((p) => /float/.test(p.message)), 'nothing floats: ' + res.problems.map((p) => p.message).join('; '));
  const m = S.MF.parseMap(S.MF.writeMap(r.map));
  const tomb = m.sprites.find((q) => q.picnum === 1159);
  tomb.z -= 600 * 16;
  assert.ok(S.K.check(m, { mode: 'single' }).problems.some((p) => /tombstone \(sprite \d+, 600 up\)/.test(p.message)), 'a raised tombstone is noticed');
  assert.ok(S.K.fix(m).fixed.some((f) => /floating decorations put on the floor/.test(f)));
  assert.ok(!S.K.check(m, { mode: 'single' }).problems.some((p) => /float/.test(p.message)), 'and put back down');
  console.log('ground ok: decorations stand on the floor, floating ones are found and put down');
}

// ---- the MCP server over HTTP (what the relay runs at /mcp): no file paths, download links, the token ---------
{
  const { spawn } = require('child_process');
  const port = 20000 + Math.floor(Math.random() * 20000);
  const env = Object.assign({}, process.env, { MSMAP_MCP_TOKEN: 'sekrit' });
  const srv = spawn('node', [path.join(__dirname, '..', 'bin', 'msmap-mcp.js'), '--http', String(port)], { env, stdio: ['ignore', 'ignore', 'pipe'] });
  const run = async () => {
    await new Promise((res) => srv.stderr.once('data', res));
    const call = async (body, token = 'sekrit') => {
      const r = await fetch(`http://127.0.0.1:${port}/mcp`, { method: 'POST', headers: Object.assign({ 'Content-Type': 'application/json', 'X-Forwarded-Proto': 'https', 'X-Forwarded-Host': 'maps.test' }, token ? { Authorization: 'Bearer ' + token } : {}), body: JSON.stringify(body) });
      return { status: r.status, json: r.status === 200 ? await r.json() : null };
    };
    assert.strictEqual((await call({ jsonrpc: '2.0', id: 1, method: 'tools/list' }, null)).status, 401, 'the token is needed');
    const list = (await call({ jsonrpc: '2.0', id: 1, method: 'tools/list' })).json.result.tools;
    assert.ok(list.every((t) => !/path/.test(Object.keys(t.inputSchema.properties).join(' '))), 'no file paths over HTTP');
    const b = JSON.parse((await call({ jsonrpc: '2.0', id: 2, method: 'tools/call', params: { name: 'build_map', arguments: { script: ex('demo') } } })).json.result.content[0].text);
    assert.ok(b.ok && /^https:\/\/maps\.test\/mcp\/files\/[\w-]+\/DEMO\.MAP$/.test(b.download), 'a download link: ' + b.download);
    const bytes = new Uint8Array(await (await fetch(b.download.replace('https://maps.test', `http://127.0.0.1:${port}`))).arrayBuffer());
    const m = S.MF.parseMap(bytes);
    assert.ok(m.sectors.length > 5 && m.crcOk, 'the link gives the map');
    const c = JSON.parse((await call({ jsonrpc: '2.0', id: 3, method: 'tools/call', params: { name: 'check_map', arguments: { map_base64: Buffer.from(bytes).toString('base64') } } })).json.result.content[0].text);
    assert.ok(c.ok, 'check_map takes the map as base64');
    const bad = (await call({ jsonrpc: '2.0', id: 4, method: 'tools/call', params: { name: 'build_map', arguments: { script_path: '/etc/passwd' } } })).json.result;
    assert.ok(bad.isError, 'script_path is not read over HTTP');
    assert.strictEqual((await call({ jsonrpc: '2.0', method: 'notifications/initialized' })).status, 202);
  };
  run().then(() => { srv.kill(); console.log('mcp http ok: token, no file paths, build with a download link, check from base64'); })
    .catch((e) => { srv.kill(); console.error(e); process.exit(1); });
}
