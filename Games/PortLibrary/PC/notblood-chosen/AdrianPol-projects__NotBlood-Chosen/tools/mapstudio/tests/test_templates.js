// Every template compiles on its own (in a big yard, facing each way) into a well-formed map.
'use strict';
const assert = require('assert');
const fs = require('fs');
const path = require('path');
const C = require('../lib/compile.js');
const V = require('../lib/validate.js');
const TP = require('../lib/templates.js');
const MF = require('../../mapeditor/mapfile.js');
const OUT = process.env.MS_OUT || path.join(require('os').tmpdir(), 'mapstudio-test');
fs.mkdirSync(OUT, { recursive: true });

const FREE = {
  teleporters: { from: 'yard', to: 'room2' }, ambush: { room: 'room2', monsters: ['axe zombie', 'cultist'] },
  'bloodbath starts': { rooms: ['yard', 'room2'] }, weapons: { rooms: ['yard', 'room2'] }, 'switch door': { room: 'room2', door: 'gate' },
};
let n = 0;
for (const t of TP.list()) {
  for (const facing of ['south', 'east', 'north', 'west']) {
    if (t.free && facing !== 'south') continue;
    const use = Object.assign({ template: t.name, id: 'T', facing }, t.free ? FREE[t.name] : { in: 'yard' });
    if (t.name === 'secret room' || t.name === 'exit') { delete use.in; use.east_of = 'room2'; }
    const script = { mode: 'bloodbath', rooms: [{ id: 'yard', rect: [0, 0, 20480, 20480], sky: true }, { id: 'room2', size: [4096, 4096], east_of: 'yard', gap: 128 }],
      doors: [{ id: 'gate', between: ['yard', 'room2'] }], use: [use], things: [{ thing: 'player start', room: 'yard', spot: 'sw' }] };
    const r = C.compile(script, { debug: true });
    const name = `${t.name} facing ${facing}`;
    assert.ok(r.ok, `${name}:\n${r.report.text()}`);
    const errs = V.structure(r.map, { strict: true }).filter((p) => p.level === 'error');
    assert.deepStrictEqual(errs, [], name);
    const odd = r.report.warnings.filter((w) => /covered|geometry|didn't fit|can't step/.test(w.message));
    assert.deepStrictEqual(odd.map((w) => w.message), [], name);
    if (facing === 'south') fs.writeFileSync(path.join(OUT, 'tpl_' + t.name.replace(/\W+/g, '_') + '.MAP'), MF.writeMap(r.map));
    n++;
  }
}
console.log(`templates ok: ${TP.list().length} templates, ${n} builds`);
