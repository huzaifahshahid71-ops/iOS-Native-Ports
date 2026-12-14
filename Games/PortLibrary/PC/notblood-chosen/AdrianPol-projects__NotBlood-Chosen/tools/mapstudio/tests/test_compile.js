// Map Studio compiler tests: node tests/test_compile.js
// Compiles example scripts, checks the structure, writes the .MAP, reads it back and checks it again.
'use strict';
const assert = require('assert');
const fs = require('fs');
const path = require('path');
const { execFileSync } = require('child_process');
const C = require('../lib/compile.js');
const V = require('../lib/validate.js');
const MF = require('../../mapeditor/mapfile.js');

const ROOT = path.join(__dirname, '..');
const OUT = process.env.MS_OUT || path.join(require('os').tmpdir(), 'mapstudio-test');
fs.mkdirSync(OUT, { recursive: true });
let n = 0;

function build(script, name, opts) {
  const r = C.compile(script, Object.assign({ debug: true }, opts));
  if (!r.ok) throw new Error(`${name} didn't compile:\n${r.report.text()}`);
  const probs = V.structure(r.map, { mode: r.compiler.mode, strict: true }).filter((p) => p.level === 'error');
  assert.deepStrictEqual(probs, [], `${name}: structure problems`);
  const bytes = MF.writeMap(r.map);
  const back = MF.parseMap(bytes);
  assert.strictEqual(back.sectors.length, r.map.sectors.length);
  assert.strictEqual(back.walls.length, r.map.walls.length);
  assert.strictEqual(back.sprites.length, r.map.sprites.length);
  assert.ok(back.crcOk, 'crc');
  assert.deepStrictEqual(V.structure(back, { mode: r.compiler.mode, strict: true }).filter((p) => p.level === 'error'), [], `${name}: problems after reading it back`);
  // the same bytes again
  assert.ok(Buffer.from(MF.writeMap(back)).equals(Buffer.from(bytes)), `${name}: writing it again changes it`);
  const file = path.join(OUT, name + '.MAP');
  fs.writeFileSync(file, bytes);
  n++;
  return { r, back, file };
}
const roomOf = (r, id) => r.compiler.byId.get(id);
const secOf = (r, id) => r.map.sectors[roomOf(r, id).sectors[0]];
const spriteById = (r, id) => r.compiler.byId.get(id).sprite;

// ---- the demo: doors, keys, lifts, switches, links, secrets, exits, buildings in a yard ----------------
{
  const { r, back, file } = build(JSON.parse(fs.readFileSync(path.join(ROOT, 'examples/demo.json'), 'utf8')), 'demo');
  const m = r.map;
  // the door with a skull key
  const d1 = r.compiler.byId.get('d1').door;
  const ds = m.sectors[d1.sectors[0]];
  assert.strictEqual(ds.type, 600);
  assert.strictEqual(ds.ext.Key, 1);
  assert.strictEqual(ds.ceilingz, ds.floorz, 'a closed door has its ceiling on its floor');
  assert.strictEqual(ds.ext.onCeilZ, ds.floorz - 2048 * 16);
  assert.strictEqual(ds.ext.Wallpush, 1);
  // the gate opens only from the switch
  const gate = m.sectors[r.compiler.byId.get('gate').door.sectors[0]];
  const s1 = spriteById(r, 's1');
  assert.strictEqual(gate.ext.Wallpush, 0);
  assert.ok(gate.ext.rxID >= 100);
  assert.strictEqual(s1.ext.txID, gate.ext.rxID);
  assert.strictEqual(s1.ext.command, 1);
  assert.strictEqual(s1.type, 20);
  assert.strictEqual(s1.cstat & 16, 16, 'switch is flat on the wall');
  // the boss dying moves the lift
  const boss = spriteById(r, 'boss'), lift = secOf(r, 'lift1');
  assert.strictEqual(boss.ext.txID, lift.ext.rxID);
  assert.strictEqual(boss.ext.triggerOff, 1);
  assert.strictEqual(lift.ext.onFloorZ, -1024 * 16);
  // secret and its counter
  const ramp = secOf(r, 'ramp');
  assert.deepStrictEqual([ramp.ext.txID, ramp.ext.command, ramp.ext.Enter, ramp.ext.triggerOnce], [2, 64, 1, 1]);
  assert.ok(m.sprites.some((s) => s.ext && s.ext.rxID === 7 && s.ext.txID === 1 && s.ext.command === 65));
  // the ramp's floor rises 512 to the east
  const rs = r.compiler.byId.get('ramp').sectors[0];
  const zW = V.slopeZ(m, rs, 6272, 1500, 'floor'), zE = V.slopeZ(m, rs, 7296, 1500, 'floor');
  assert.ok(Math.abs(zW - 0) < 32 && Math.abs(zE + 512 * 16) < 32, `ramp heights ${zW} ${zE}`);
  // exit
  assert.strictEqual(secOf(r, 'top').ext.txID, 4);
  // the hut has a roof, the yard has the sky
  assert.strictEqual(secOf(r, 'yard').ceilingstat & 1, 1);
  assert.strictEqual(secOf(r, 'hut').ceilingstat & 1, 0);
  // inside walls of the hut are its own wall texture, not the facade
  const T = require('../lib/textures.js');
  const hut = secOf(r, 'hut');
  assert.ok(m.walls.slice(hut.wallptr, hut.wallptr + hut.wallnum).every((w) => w.nextsector >= 0 || w.picnum === T.tile('wood_panel')));
  // the server's own map check accepts it
  try {
    const out = execFileSync('python3', ['-I', '-c', `import sys; sys.path.insert(0, ${JSON.stringify(path.join(ROOT, '../../server'))}); from mapcheck import check_map; print(check_map(open(sys.argv[1],'rb').read()))`, file]).toString().trim();
    assert.ok(/sectors/.test(out), out);
  } catch (e) { if (!/ENOENT/.test(e.message)) throw e; }
  void back;
}

// ---- errors come back in plain words ---------------------------------------------------------------
{
  const bad = C.compile({ rooms: [{ id: 'a', rect: [0, 0, 2048, 2048] }, { id: 'b', size: [1024, 1024], east_of: 'nope' }], doors: [{ between: ['a', 'c'] }], things: [{ thing: 'shotgunn', room: 'a' }] });
  assert.ok(!bad.ok);
  const t = bad.report.text();
  assert.ok(/"east_of": "nope" is not a room/.test(t), t);
  assert.ok(/"c" is not a room/.test(t), t);
  const bad2 = C.compile({ rooms: [{ id: 'a', rect: [0, 0, 2048, 2048], things: [{ thing: 'shotgunn' }] }] });
  assert.ok(/unknown thing "shotgunn"/.test(bad2.report.text()) && /shotgun/.test(bad2.report.text()), bad2.report.text());
  const bad3 = C.compile({ rooms: [{ id: 'a', rect: [0, 0, 2048, 2048], wall: 'stoen' }] });
  assert.ok(/unknown texture "stoen"/.test(bad3.report.text()), bad3.report.text());
  const bad4 = C.compile({ rooms: [{ id: 'a', rect: [0, 0, 2048, 2048] }, { id: 'b', rect: [6000, 0, 8048, 2048] }], doors: [{ between: ['a', 'b'] }] });
  assert.ok(/corridor/.test(bad4.report.text()), bad4.report.text());
  n++;
}

// ---- a minimal map: one room ------------------------------------------------------------------------------
{
  const { r } = build({ mode: 'single', rooms: [{ id: 'a', rect: [0, 0, 2048, 2048] }] }, 'one');
  assert.strictEqual(r.map.sectors.length, 1);
  assert.strictEqual(r.map.sprites.filter((s) => s.type === 1).length, 1);
}

// ---- corridors: straight and L-shaped, with a ramp when floors differ ---------------------------------------
{
  const { r } = build({ mode: 'single', rooms: [
    { id: 'a', rect: [0, 0, 2048, 2048] }, { id: 'b', rect: [4096, 0, 6144, 2048], floor: 256 }, { id: 'c', rect: [8192, 4096, 10240, 6144] }],
  corridors: [{ between: ['a', 'b'] }, { between: ['b', 'c'] }] }, 'corridors');
  assert.ok(r.compiler.byId.size >= 3);
  const pieces = r.compiler.conns.map((c) => c.pieces.length);
  assert.deepStrictEqual(pieces, [1, 2]);
}

// ---- links: one switch, many targets; timers; level start; all monsters dead -------------------------------------
{
  const { r } = build({ mode: 'single', rooms: [
    { id: 'a', rect: [0, 0, 4096, 4096] },
    { id: 'l1', rect: [512, 512, 1024, 1024], in: 'a', lift: { to: 512, use: false } },
    { id: 'l2', rect: [2048, 512, 2560, 1024], in: 'a', lift: { to: 512, use: false } },
    { id: 'b', size: [2048, 2048], east_of: 'a', gap: 128 }],
  doors: [{ id: 'd', between: ['a', 'b'], use: false }],
  things: [{ id: 'm1', thing: 'cultist', room: 'b', spot: 'ne' }, { id: 'm2', thing: 'cultist', room: 'b', spot: 'se' }],
  switches: [{ id: 's', room: 'a', wall: 'west' }],
  links: [
    { when: 's', do: 'toggle', target: ['l1', 'l2'] },
    { when: 's', do: 'open', target: 'd' },
    { when: 'every 5 seconds', do: 'toggle', target: 'l2' },
    { when: 'all of m1 m2 die', do: 'open', target: 'd' },
    { when: 'level start', do: 'on', target: 'l1' },
  ] }, 'links');
  const m = r.map;
  const s = spriteById(r, 's');
  // the switch drives two groups: it sends its state to a relay channel
  assert.strictEqual(s.ext.command, 2, 'switch sends its state to relays');
  const relays = m.sprites.filter((q) => q.type === 20 && q.ext && q.ext.rxID === s.ext.txID);
  assert.strictEqual(relays.length, 3, "l1, l2 and the door each have their own channel");
  const l1 = secOf(r, 'l1'), l2 = secOf(r, 'l2');
  assert.notStrictEqual(l1.ext.rxID, l2.ext.rxID, 'l1 and l2 are hit by different links, so they get different channels');
  assert.ok(m.sprites.some((q) => q.type === 700 && q.ext.busyTime === 50 && q.ext.txID === l2.ext.rxID));
  const combo = m.sprites.find((q) => q.type === 22);
  assert.ok(combo && combo.ext.data2 === 2 && combo.ext.data3 === 3);
  assert.strictEqual(spriteById(r, 'm1').ext.txID, combo.ext.rxID);
  assert.ok(m.sprites.some((q) => q.ext && q.ext.rxID === 7 && q.ext.txID === l1.ext.rxID));
  // every channel someone sends on has a listener
  assert.deepStrictEqual(V.structure(m).filter((p) => /channel/.test(p.message)), []);
}

// ---- bloodbath: 8 starts, no warning ----------------------------------------------------------------------
{
  const { r } = build({ mode: 'bloodbath', rooms: [{ id: 'a', rect: [0, 0, 8192, 8192], sky: true }], things: [{ thing: 'bloodbath start', room: 'a', count: 8 }] }, 'bb');
  assert.strictEqual(r.map.sprites.filter((s) => s.type === 2).length, 8);
  assert.deepStrictEqual(r.map.sprites.filter((s) => s.type === 2).map((s) => s.ext.data1), [0, 1, 2, 3, 4, 5, 6, 7]);
  assert.ok(!r.report.warnings.some((w) => /bloodbath starts/.test(w.message)));
}

console.log(`compile ok: ${n} cases (maps in ${OUT})`);
