// node walk_checks.js: rides a few lifts, jumps out of a window, climbs stairs and opens a door in
// BBESTATE with the map maker's walkthrough (view3d.js), which uses player sizes close to Blood's
global.window = global;
global.MapCore = require('../../tools/mapeditor/mapcore.js');
global.MapFile = require('../../tools/mapeditor/mapfile.js');
global.MapGeo = require('../../tools/mapeditor/mapgeo.js');
require('../../tools/mapeditor/view3d.js');
const fs = require('fs');
const M = global.MapCore, F = global.MapFile, V = global.View3D, G = global.MapGeo;
const prj = M.upgradeProject(JSON.parse(fs.readFileSync(__dirname + '/BBESTATE.json', 'utf8')));
const base = F.parseMap(M.exportMap(prj, false));
let failed = 0;
function setup(x, y, angDeg) {
  const map = F.parseMap(M.exportMap(prj, false));
  const s = G.sectorAt(map, x, y, -1);
  const z = -map.sectors[s].floorz / 16;
  const w = V.Walker(map, { at: { x, y, z, sector: s, ang: angDeg * Math.PI / 180 } });
  const t = V.Triggers(map, { say: () => {} }); t.start();
  return { map, w, t };
}
function walk(e, frames, fwd, jump) {
  for (let i = 0; i < frames; i++) {
    const was = e.w.st.sector;
    e.t.tick(16); e.w.step(fwd === undefined ? 1 : fwd, 0, true, jump && i % 20 === 0, 1);
    if (e.w.st.sector !== was) e.t.moved(was, e.w.st.sector);
  }
  return e.w.st;
}
function use(e) {
  const ray = e.w.useRay(), map = e.map;
  if (ray.wall >= 0) { const n = map.walls[ray.wall].nextsector; if (n >= 0 && map.sectors[n].ext && map.sectors[n].ext.Wallpush) return e.t.trigger({ kind: 'sector', i: n }, 40); }
  const s = e.w.st.sector;
  if (s >= 0 && map.sectors[s].ext && map.sectors[s].ext.Push) return e.t.trigger({ kind: 'sector', i: s }, 40);
  return false;
}
const check = (ok, what, st) => { if (!ok) failed++; console.log((ok ? 'ok   ' : 'FAIL ') + what + ' (at ' + Math.round(st.x) + ',' + Math.round(st.y) + ' z ' + Math.round(st.z) + ')'); };
const ride = (e, nx) => { walk(e, nx); use(e); walk(e, 200, 0); };

// 1. west garden tower: walk onto the lift, ride up, step onto the top
let e = setup(-6400, 0, 180);
walk(e, 18); use(e); walk(e, 200, 0);
check(Math.abs(e.w.st.z - 1536) < 2, 'west garden tower lift goes up to 1536', e.w.st);
walk(e, 30);
check(e.w.st.x < -8192 && Math.abs(e.w.st.z - 1536) < 2, 'stepped off onto the tower top', e.w.st);
walk(e, 140);
check(e.w.st.x < -9216 && Math.abs(e.w.st.z) < 2, 'jumped/fell off the tower back into the garden', e.w.st);

// 2. NW house: jump out of the west window
e = setup(-7424, -5632, 180);
walk(e, 120, 1, true);
check(e.w.st.x < -9216, 'jumps out of the NW house west window', e.w.st);
// and back in through it
e = setup(-9984, -5632, 0);
walk(e, 120, 1, true);
check(e.w.st.x > -8704, 'jumps in through the window', e.w.st);

// 3. manor west stairs: from the foot of the stairs up to the landing, then out onto the balcony
e = setup(-7168, -13568, 90);
walk(e, 55);
check(Math.abs(e.w.st.z - 1280) < 2 && e.w.st.y > -10752, 'climbs the manor stairs to 1280', e.w.st);
e = setup(-7168, -8960, 0);
walk(e, 60);
check(e.w.st.x > -6144 && Math.abs(e.w.st.z - 1280) < 2, 'landing -> balcony', e.w.st);

// 4. great hall lift up to the gallery
e = setup(0, -12288, 90);
walk(e, 60); use(e); walk(e, 200, 0); walk(e, 40);
check(e.w.st.y > -10752 && Math.abs(e.w.st.z - 1280) < 2, 'hall lift to the gallery', e.w.st);

// 5. foyer door to the garden
e = setup(-8960, -9600, 90);
walk(e, 40); use(e); walk(e, 60, 0); walk(e, 80);
check(e.w.st.y > -8192, 'opens the foyer door and walks into the garden', e.w.st);

// 6. graveyard pit: walk in down the stairs, ride the east lift out
e = setup(0, 10752, 90);
walk(e, 45);
check(Math.abs(e.w.st.z + 1024) < 2 || Math.abs(e.w.st.z + 768) < 2, 'down the pit stairs', e.w.st);
e = setup(2816, 13824, 0);
walk(e, 10); use(e); walk(e, 200, 0); walk(e, 60);
check(e.w.st.x > 4096 && Math.abs(e.w.st.z + 256) < 2, 'pit lift back up to the graveyard', e.w.st);

// 7. watchtower lift (2048)
e = setup(15360, 0, 0);
walk(e, 25); use(e); walk(e, 220, 0); walk(e, 30);
check(e.w.st.x > 17408 && Math.abs(e.w.st.z - 2048) < 2, 'watchtower top', e.w.st);

// 8. terrace stairs
e = setup(21504, 6000, 270);
walk(e, 120);
check(Math.abs(e.w.st.z - 1024) < 2, 'terrace stairs up to 1024', e.w.st);

// 9. storehouse crates: jump onto the low crate then the high one
e = setup(14848, -9216, 270);
for (let i = 0; i < 200 && e.w.st.y > -10752; i++) walk(e, 1, 1, i % 20 === 0);
walk(e, 40, 0);
check(Math.abs(e.w.st.z - 320) < 2, 'jumps onto a crate', e.w.st);
e.w.st.ang = 0;
for (let i = 0; i < 200 && e.w.st.x < 15616; i++) walk(e, 1, 1, i % 20 === 0);
walk(e, 40, 0);
check(Math.abs(e.w.st.z - 640) < 2, 'and onto the high crate', e.w.st);

// 10. chapel side gallery lift
e = setup(-13312, -3584, 270);
walk(e, 60); use(e); walk(e, 200, 0); e.w.st.ang = Math.PI; walk(e, 40);
check(e.w.st.x < -13824 && Math.abs(e.w.st.z - 1024) < 2, 'chapel gallery lift', e.w.st);

console.log(failed ? failed + ' FAILED' : 'all walk checks passed');
process.exit(failed ? 1 : 0);
