// The app in a real browser: node tests/test_app.js (needs Playwright; skipped without it)
// Loads app/index.html, draws a room, adds a door, a monster, a switch and a link with the tools, moves a
// room, undoes, places a template, opens the 3D view and the walk, and fails on any page error.
'use strict';
const assert = require('assert');
const http = require('http');
const fs = require('fs');
const path = require('path');
let chromium;
try { ({ chromium } = require('playwright')); } catch (e) { console.log('app test skipped: no Playwright'); process.exit(0); }

const ROOT = path.join(__dirname, '..', '..'); // tools/
const TYPES = { '.html': 'text/html', '.js': 'text/javascript', '.json': 'application/json', '.css': 'text/css' };
const server = http.createServer((q, s) => {
  const f = path.join(ROOT, decodeURIComponent(q.url.split('?')[0]));
  if (!f.startsWith(ROOT) || !fs.existsSync(f) || fs.statSync(f).isDirectory()) { s.writeHead(404); s.end(); return; }
  s.writeHead(200, { 'Content-Type': TYPES[path.extname(f)] || 'application/octet-stream' }); fs.createReadStream(f).pipe(s);
});

(async () => {
  await new Promise((r) => server.listen(0, '127.0.0.1', r));
  const url = `http://127.0.0.1:${server.address().port}/mapstudio/app/index.html`;
  const b = await chromium.launch({ args: ['--use-gl=swiftshader', '--enable-webgl', '--ignore-gpu-blocklist'] });
  const errs = [];
  try {
    const p = await b.newPage({ viewport: { width: 1400, height: 900 } });
    p.on('pageerror', (e) => errs.push(e.message));
    p.on('console', (m) => { if (m.type() === 'error') errs.push(m.text()); });
    await p.goto(url);
    await p.evaluate(() => localStorage.clear());
    await p.goto(url + '?example=demo');
    await p.waitForFunction(() => window.MapStudio && MapStudio.st.map);
    const box = await p.locator('#cv').boundingBox();
    const at = async (x, y) => { const [sx, sy] = await p.evaluate(([x, y]) => MapStudio.toScreen(x, y), [x, y]); return [box.x + sx, box.y + sy]; };
    const click = async (x, y) => { const [a, c] = await at(x, y); await p.mouse.click(a, c); };
    const drag = async (from, to) => { const a = await at(...from), c = await at(...to); await p.mouse.move(...a); await p.mouse.down(); await p.mouse.move((a[0] + c[0]) / 2, (a[1] + c[1]) / 2, { steps: 3 }); await p.mouse.move(...c, { steps: 3 }); await p.mouse.up(); };
    const script = () => p.evaluate(() => MapStudio.st.script);
    const status = () => p.evaluate(() => document.getElementById('status').textContent);
    const boxOf = (id) => p.evaluate((id) => { const o = MapStudio.st.res.compiler.byId.get(id); return (o.door || o).box; }, id);
    assert.strictEqual(await status(), 'OK');

    // select and move the hall, then undo
    await click(500, 500);
    assert.strictEqual((await p.evaluate(() => MapStudio.st.sel)).at, 'rooms[0]');
    await drag([500, 500], [1012, 500]);
    assert.deepStrictEqual((await script()).rooms[0].rect, [512, 0, 4608, 3072]);
    await p.keyboard.press('Control+z');
    assert.deepStrictEqual((await script()).rooms[0].rect, [0, 0, 4096, 3072]);

    // a new room east of "top", touching it
    const top = await boxOf('top');
    await p.evaluate(() => { MapStudio.st.view.scale *= 0.6; MapStudio.st.view.x += 3000; });
    await p.keyboard.press('r');
    await drag([top[2], top[1]], [top[2] + 4096, top[1] + 2048]);
    let s = await script();
    const nr = s.rooms[s.rooms.length - 1];
    assert.deepStrictEqual(nr.rect, [top[2], top[1], top[2] + 4096, top[1] + 2048]);
    nr.id === 'room1' || assert.fail('new room id ' + nr.id);
    // a door between them
    await p.keyboard.press('d');
    await click(top[2] - 512, top[1] + 1024);
    await click(top[2] + 2048, top[1] + 1024);
    s = await script();
    assert.deepStrictEqual(s.connections[s.connections.length - 1].between, ['top', 'room1']);
    // a monster and a switch, then link the monster's death to the new door
    await p.keyboard.press('t');
    await p.evaluate(() => { MapStudio.st.arg.thing = 'hell hound'; });
    await click(top[2] + 3000, top[1] + 1000);
    await p.keyboard.press('s');
    await click(top[2] + 300, top[1] + 1600);
    await p.keyboard.press('l');
    await click(top[2] + 3000, top[1] + 1000);
    const door = await boxOf('door1');
    await click((door[0] + door[2]) / 2, (door[1] + door[3]) / 2);
    s = await script();
    assert.deepStrictEqual(s.links[s.links.length - 1], { when: 'hound1 dies', do: 'open', target: 'door1' });
    assert.ok(s.switches.some((w) => w.room === 'room1'), 'the switch is in room1');
    // a tower dropped on the hut goes into the yard around it (it doesn't fit in the hut)
    await p.keyboard.press('p');
    await p.evaluate(() => { MapStudio.st.arg.template = 'tower'; });
    const hut = await boxOf('hut');
    await click((hut[0] + hut[2]) / 2, (hut[1] + hut[3]) / 2);
    s = await script();
    assert.strictEqual(s.use[s.use.length - 1].in, 'yard');
    assert.ok(!/error/.test(await status()), 'no errors after all that: ' + await status());
    // rename a room: references follow
    await p.evaluate(() => MapStudio.rename('room1', 'annex'));
    s = await script();
    assert.ok(s.connections.some((c) => c.between.includes('annex')) && s.things.some((t) => t.room === 'annex'));

    // 3D and the walk open and draw
    await p.keyboard.press('Escape');
    await p.evaluate(() => MapStudio.open3d());
    await p.waitForTimeout(500);
    assert.ok(await p.locator('#overlay.open canvas').count() === 1);
    await p.evaluate(() => document.querySelector('#overlay [data-m=close]').click());
    await p.evaluate(() => MapStudio.openWalk());
    await p.waitForTimeout(500);
    await p.keyboard.down('KeyW'); await p.waitForTimeout(400); await p.keyboard.up('KeyW');
    await p.keyboard.press('KeyM');
    assert.ok(/Monsters: off/.test(await p.locator('#overlay .v3d-top').textContent()));
    await p.evaluate(() => document.querySelector('#overlay [data-m=close]').click());

    // the raw editor: split a room along a diagonal, join it back, align its textures
    p.on('dialog', (d) => d.accept());
    await p.evaluate(() => MapStudio.load({ mode: 'single', rooms: [{ id: 'a', rect: [0, 0, 8192, 4096], things: [{ thing: 'player start', spot: 'west' }] }] }));
    await p.click('#bRaw'); await p.waitForTimeout(300);
    const fcv = await p.locator('#feCv').boundingBox();
    const ftap = async (x, y) => { const [sx, sy] = await p.evaluate(([x, y]) => FullEditor.toScreen(x, y), [x, y]); await p.mouse.click(fcv.x + sx, fcv.y + sy); await p.waitForTimeout(500); };
    const secs = () => p.evaluate(() => FullEditor.current().sectors.length);
    await ftap(1000, 3000); await p.click('#feSplitS'); await ftap(0, 0); await ftap(8192, 4096);
    assert.strictEqual(await secs(), 2, 'split');
    await ftap(1000, 3000); await p.click('#feJoin'); await ftap(7000, 500);
    assert.strictEqual(await secs(), 1, 'joined back');
    await ftap(1000, 3000); await p.click('#feAlign');
    assert.strictEqual(await p.evaluate(() => FullEditor.current().walls.map((w) => w.xrepeat).join(',')), '64,32,64,32');
    await p.evaluate(() => FullEditor.close());

    // the Blood folder the browser game keeps (IndexedDB "/notblood", Emscripten's IDBFS) is read without picking
    const fromGame = await p.evaluate(async () => {
      const art = new Uint8Array(16 + 8 + 4), dv = new DataView(art.buffer);
      dv.setInt32(0, 1, true); dv.setInt32(4, 1, true); dv.setInt32(8, 7, true); dv.setInt32(12, 7, true); dv.setInt16(16, 2, true); dv.setInt16(18, 2, true);
      art.set([1, 2, 3, 4], 24);
      await new Promise((res, rej) => { const rq = indexedDB.open('/notblood', 21); rq.onupgradeneeded = () => rq.result.createObjectStore('FILE_DATA'); rq.onsuccess = () => { const t = rq.result.transaction('FILE_DATA', 'readwrite'); t.objectStore('FILE_DATA').put({ timestamp: new Date(), mode: 33206, contents: art }, '/notblood/TILES000.ART'); t.oncomplete = () => { rq.result.close(); res(); }; t.onerror = rej; }; rq.onerror = rej; });
      const files = await GameFiles.fromBrowserGame();
      await GameFiles.loadFromBrowserGame();
      return { names: files.map((f) => f.name), tile7: !!GameFiles.tile(7) };
    });
    assert.deepStrictEqual(fromGame, { names: ['TILES000.ART'], tile7: true }, 'the browser game\'s files are used');

    // the one-file build loads too
    const one = path.join(__dirname, '..', 'dist', 'MapStudio.html');
    if (fs.existsSync(one)) {
      const q = await b.newPage();
      q.on('pageerror', (e) => errs.push('one-file: ' + e.message));
      await q.goto('file://' + one + '?example=estate');
      await q.waitForFunction(() => window.MapStudio && MapStudio.st.map);
      assert.strictEqual(await q.evaluate(() => document.getElementById('status').textContent), 'OK');
    }
    assert.deepStrictEqual(errs, [], 'page errors');
    console.log('app ok: tools, undo, links, templates, rename, 3D, walk and the raw editor work in the browser');
  } finally { await b.close(); server.close(); }
})().catch((e) => { console.error(e); server.close(); process.exit(1); });
