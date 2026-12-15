// node tests/test_geometry.js
const G = require('../lib/geometry.js');
const assert = require('assert');
let n = 0;
function check(name, regions, expect) {
  const r = G.buildSectors(regions);
  // every wall link must be mutual and geometric
  r.walls.forEach((w, i) => {
    assert.strictEqual(r.walls[w.point2].sector, w.sector, name + ': point2 stays in the sector');
    if (w.nextwall >= 0) {
      const o = r.walls[w.nextwall];
      assert.strictEqual(o.nextwall, i, name + ': nextwall is mutual');
      assert.strictEqual(o.x, r.walls[w.point2].x); assert.strictEqual(o.y, r.walls[w.point2].y);
      assert.strictEqual(r.walls[o.point2].x, w.x); assert.strictEqual(r.walls[o.point2].y, w.y);
    }
  });
  r.sectors.forEach((s) => { // outer loop first and clockwise (positive), holes negative
    const loops = []; let cur = [];
    for (let i = s.wallptr; i < s.wallptr + s.wallnum; i++) { cur.push([r.walls[i].x, r.walls[i].y]); if (r.walls[i].point2 < i) { loops.push(cur); cur = []; } }
    loops.forEach((l, k) => assert.ok(k === 0 ? G.area2(l) > 0 : G.area2(l) < 0, name + ': loop direction'));
  });
  if (expect) expect(r);
  n++;
  return r;
}
// two rooms touching along a partial edge
check('touching', [
  { poly: G.rectPoly(0, 0, 1024, 1024), owner: 'a', prio: 0 },
  { poly: G.rectPoly(1024, 256, 2048, 768), owner: 'b', prio: 0 },
], (r) => { assert.strictEqual(r.sectors.length, 2); assert.strictEqual(r.walls.filter((w) => w.nextwall >= 0).length, 2); assert.strictEqual(r.walls.length, 10); });
// pillar inside a room: one sector with a hole
check('pillar', [
  { poly: G.rectPoly(0, 0, 2048, 2048), owner: 'a', prio: 0 },
  { poly: G.rectPoly(768, 768, 1280, 1280), owner: 'p', prio: 1, solid: true },
], (r) => { assert.strictEqual(r.sectors.length, 1); assert.strictEqual(r.sectors[0].loops, 2); assert.strictEqual(r.walls.length, 8); });
// platform touching the outer wall (notch) and a door carved across two rooms
check('notch+door', [
  { poly: G.rectPoly(0, 0, 2048, 2048), owner: 'a', prio: 0 },
  { poly: G.rectPoly(2048, 0, 4096, 2048), owner: 'b', prio: 0 },
  { poly: G.rectPoly(0, 0, 512, 2048), owner: 'ledge', prio: 1 },
  { poly: G.rectPoly(2016, 768, 2080, 1280), owner: 'door', prio: 5 },
], (r) => {
  assert.strictEqual(r.sectors.length, 4);
  const door = r.sectors.find((s) => s.owner === 'door');
  const dw = r.walls.slice(door.wallptr, door.wallptr + door.wallnum);
  assert.strictEqual(dw.length, 6); assert.strictEqual(dw.filter((w) => w.nextsector >= 0).length, 6);
  // a and b only touch through the door now, plus they still touch above and below it
  const a = r.sectors.find((s) => s.owner === 'a');
  assert.strictEqual(r.walls.slice(a.wallptr, a.wallptr + a.wallnum).filter((w) => w.other === 'b').length, 2);
});
// a circle room inside a big room, and two separate pieces of one owner
check('circle', [
  { poly: G.rectPoly(-4096, -4096, 4096, 4096), owner: 'yard', prio: 0 },
  { poly: G.circlePoly(0, 0, 1500, 16), owner: 'tower', prio: 1 },
  { poly: G.circlePoly(0, 0, 1200, 16), owner: 'inside', prio: 2 },
  { poly: G.rectPoly(-1600, -128, -1100, 128), owner: 'inside', prio: 3 },
], (r) => { assert.strictEqual(r.sectors.filter((s) => s.owner === 'inside').length, 1); assert.strictEqual(r.sectors.length, 3); });
// solid wall splitting a room into two pieces
check('split', [
  { poly: G.rectPoly(0, 0, 4096, 1024), owner: 'a', prio: 0 },
  { poly: G.rectPoly(2000, -100, 2100, 1100), owner: 'w', prio: 1, solid: true },
], (r) => { assert.strictEqual(r.sectors.length, 2); assert.ok(r.walls.every((w) => w.nextwall < 0)); });
// speed: 60x60 grid of rooms
const many = [];
for (let i = 0; i < 60; i++) for (let j = 0; j < 60; j++) many.push({ poly: G.rectPoly(i * 1024, j * 1024, i * 1024 + 1024, j * 1024 + 1024), owner: i * 100 + j, prio: 0 });
const t0 = Date.now();
check('grid', many, (r) => assert.strictEqual(r.sectors.length, 3600));
console.log('geometry ok', n, 'cases; 3600 rooms in', Date.now() - t0, 'ms');
