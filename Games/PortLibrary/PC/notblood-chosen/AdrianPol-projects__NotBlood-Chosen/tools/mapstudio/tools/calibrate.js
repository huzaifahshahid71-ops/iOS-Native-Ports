#!/usr/bin/env node
// Measures in the real game how high Caleb can step and jump (Linux, see gametest.js for what it needs).
// For each height it builds a room with a ledge that is a secret; walking or jumping onto it shows
// "You found a secret" / "A secret is revealed" in the game's log.
//
//   node calibrate.js --game ~/blood walk 384 448 496 504 512
//   node calibrate.js --game ~/blood jump 1152 1408 1440 1472
//
// Measured with NotBlood (default settings): walking up 496 works, 504 doesn't; one jump while pressed
// against the ledge gets onto 1440, not 1472. lib/blood.js PLAYER uses these numbers.
'use strict';
const fs = require('fs');
const os = require('os');
const path = require('path');
const C = require('../lib/compile.js');
const MF = require('../../mapeditor/mapfile.js');
const G = require('./gametest.js');

async function main(argv) {
  let game = null;
  const rest = [];
  for (let i = 0; i < argv.length; i++) if (argv[i] === '--game') game = argv[++i]; else rest.push(argv[i]);
  const [mode, ...hs] = rest;
  if (!game || !/^(walk|jump)$/.test(mode || '') || !hs.length) throw new Error('usage: calibrate.js --game DIR walk|jump HEIGHT...');
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mscal-'));
  const results = [];
  for (const h of hs.map(Number)) {
    const r = C.compile({ mode: 'single', rooms: [
      { id: 'a', rect: [0, 0, 2048, 4096], height: 4096, things: [{ thing: 'player start', at: [1024, 1700], facing: 'north' }] },
      { id: 'ledge', rect: [0, 0, 2048, 1024], in: 'a', raise: h, secret: true }] });
    const file = path.join(dir, 'CAL.MAP');
    fs.writeFileSync(file, MF.writeMap(r.map));
    const act = mode === 'walk' ? 'wait 2000; hold w 3000; wait 300' : 'wait 2000; down w; wait 1500; press space; wait 1800; up w; wait 300';
    const res = await G.run(G.parseArgs([file, '--game', game, '--out', dir, '--nomonsters', '--do', act]));
    const ok = /found a secret|secret is revealed/i.test(res.log);
    results.push({ mode, height: h, ok });
    console.log(`${mode} ${h}: ${ok ? 'got up' : 'could not'}`);
  }
  fs.rmSync(dir, { recursive: true, force: true });
  return results;
}
if (require.main === module) main(process.argv.slice(2)).catch((e) => { console.error(e.message); process.exit(2); });
module.exports = { main };
