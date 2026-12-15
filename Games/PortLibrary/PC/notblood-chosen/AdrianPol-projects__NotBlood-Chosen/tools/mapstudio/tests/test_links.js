// Links as the walk plays them: node tests/test_links.js
// Compiles scripts and runs their channels through the 3D walk's trigger simulation (../mapeditor/view3d.js):
// a switch opens a far door, a delayed link, all of a group dying opens a gate, entering a room moves a lift,
// a timer, level start. Checks that what the compiler wires is what the walk (and Blood) does.
'use strict';
const assert = require('assert');
global.window = global;
global.MapFile = require('../../mapeditor/mapfile.js');
global.MapGeo = require('../../mapeditor/mapgeo.js');
require('../../mapeditor/view3d.js');
const C = require('../lib/compile.js');
const MF = global.MapFile, V3 = global.View3D;

function setup(script) {
  const r = C.compile(script);
  if (!r.ok) throw new Error(r.report.text());
  const map = MF.parseMap(MF.writeMap(r.map));
  const says = [];
  const t = V3.Triggers(map, { say: (s) => says.push(s) });
  t.start();
  const c = r.compiler;
  const sprite = (id) => c.map.sprites.indexOf(c.byId.get(id).sprite);
  const sectors = (id) => { const o = c.byId.get(id); return (o.door || o).sectors; };
  const open = (id) => sectors(id).every((s) => (map.sectors[s].ext._busy || 0) >= 1);
  const run = (ms) => { for (let k = 0; k < ms; k += 50) t.tick(50); };
  return { r, map, t, says, sprite, sectors, open, run };
}
const room = (id, x, extra) => Object.assign({ id, rect: [x, 0, x + 3072, 3072] }, extra);
let n = 0;

// a button opens a door two rooms away; the door can't be opened by hand
{
  const m = setup({ mode: 'single', rooms: [room('a', 0, { things: [{ thing: 'player start' }] }), room('b', 3072), room('c', 6272)],
    openings: [{ between: ['a', 'b'] }], doors: [{ id: 'far', between: ['b', 'c'], use: false }],
    switches: [{ id: 'btn', room: 'a', wall: 'north', kind: 'button' }], links: [{ when: 'btn', do: 'open', target: 'far' }] });
  assert.ok(!m.open('far'), 'the door starts closed');
  m.t.trigger({ kind: 'sprite', i: m.sprite('btn') }, 30);
  m.run(3000);
  assert.ok(m.open('far'), 'the button opened the far door');
  n++;
}
// one switch, two things, one of them a second later
{
  const m = setup({ mode: 'single', rooms: [room('a', 0, { things: [{ thing: 'player start' }] }), room('b', 3072), room('c', 6272)],
    doors: [{ id: 'd1', between: ['a', 'b'], use: false }, { id: 'd2', between: ['b', 'c'], use: false }],
    switches: [{ id: 's1', room: 'a', wall: 'west' }],
    links: [{ when: 's1', do: 'open', target: 'd1' }, { when: 's1', do: 'open', target: 'd2', delay: 2 }] });
  m.t.trigger({ kind: 'sprite', i: m.sprite('s1') }, 30);
  m.run(1500);
  assert.ok(m.open('d1') && !m.open('d2'), 'd1 opens at once, d2 not yet');
  m.run(2500);
  assert.ok(m.open('d2'), 'd2 opens after its delay');
  n++;
}
// the gate opens when the last of three monsters dies, not before
{
  const m = setup({ mode: 'single', rooms: [room('a', 0, { things: [{ thing: 'player start', spot: 'west' }, { thing: 'axe zombie', id: 'z1', spot: 'ne' }, { thing: 'axe zombie', id: 'z2', spot: 'se' }, { thing: 'hell hound', id: 'h1', spot: 'east' }] }), room('b', 3200)],
    doors: [{ id: 'gate', between: ['a', 'b'], locked: true }],
    links: [{ when: 'all of z1 z2 h1 die', do: 'unlock', target: 'gate' }, { when: 'all of z1 z2 h1 die', do: 'open', target: 'gate' }] });
  const die = (id) => { const i = m.sprite(id), x = m.map.sprites[i].ext; if (!x.state) x.state = 1; m.t.operate({ kind: 'sprite', i }, 0); m.run(200); };
  die('z1'); die('h1');
  m.run(3000);
  assert.ok(!m.open('gate'), 'two of three dead: still shut');
  die('z2');
  m.run(3000);
  assert.ok(m.open('gate'), 'all dead: the gate opened (and was unlocked)');
  n++;
}
// walking into a room sends a lift up; a timer toggles a door; level start opens another
{
  const m = setup({ mode: 'single', rooms: [room('a', 0, { things: [{ thing: 'player start' }] }), room('b', 3072, { inside: [{ id: 'lift1', rect: [4096, 1024, 5120, 2048], lift: { to: 1024, use: false, wait: 0 } }] }), room('c', 6272), room('d', 9472)],
    openings: [{ between: ['a', 'b'] }], doors: [{ id: 'blink', between: ['b', 'c'], use: false }, { id: 'welcome', between: ['c', 'd'], use: false }],
    links: [{ when: 'enter b', do: 'on', target: 'lift1' }, { when: 'every 3 seconds', do: 'toggle', target: 'blink' }, { when: 'level start', do: 'open', target: 'welcome' }] });
  m.run(1500);
  assert.ok(m.open('welcome'), 'level start opened "welcome"');
  const bs = m.sectors('b')[0];
  m.t.moved(m.sectors('a')[0], bs);
  m.run(4000);
  assert.ok(m.open('lift1'), 'entering b sent the lift up');
  const states = [];
  for (let k = 0; k < 4; k++) { m.run(3000); states.push(m.open('blink')); }
  assert.ok(states.includes(true) && states.includes(false), 'the timer keeps toggling the door: ' + states);
  n++;
}
console.log(`links ok: ${n} cases play in the walk as wired`);
