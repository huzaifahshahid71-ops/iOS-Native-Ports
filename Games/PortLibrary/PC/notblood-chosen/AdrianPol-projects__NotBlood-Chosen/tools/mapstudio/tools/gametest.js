#!/usr/bin/env node
// Map Studio: test a map in the real game (Linux). Runs NotBlood on a virtual screen (Xvfb), loads the map,
// optionally moves Caleb to a spot, presses keys, and takes screenshots. Needs: a built notblood, your Blood
// files (BLOOD.RFF, TILES*.ART, ...), Xvfb, ImageMagick's "import", and xdotool for keys.
//
//   node gametest.js MAP.MAP --game ~/blood [--at x,y,angle] [--do "wait 500; shot a; hold w 800; press e; wait 1500; shot b"]
//        [--out DIR] [--binary path/to/notblood] [--skill 1-5] [--nomonsters]
//
// Actions (--do, separated by ";"):
//   wait MS          do nothing for MS milliseconds
//   shot NAME        save a screenshot as NAME.png in --out
//   press KEY        tap a key (w a s d e space ctrl left right up down, or any X key name)
//   hold KEY MS      hold a key down for MS milliseconds (hold w 1000 walks forward for a second)
//   down KEY / up KEY  press a key and keep it down / let it go (to walk and jump at once)
//   turn DEGREES     turn on the spot (positive = right); about, not exact
// Keys in NotBlood's defaults: W/S walk, A/D strafe, E use (open doors, press switches), Space jump, Ctrl crouch.
'use strict';
const fs = require('fs');
const os = require('os');
const path = require('path');
const { spawn, execFileSync } = require('child_process');
const MF = require('../../mapeditor/mapfile.js');
const V = require('../lib/validate.js');

const KEYS = { w: 'w', a: 'a', s: 's', d: 'd', e: 'e', space: 'space', jump: 'space', use: 'e', ctrl: 'Control_L', crouch: 'Control_L', left: 'Left', right: 'Right', up: 'Up', down: 'Down', shift: 'Shift_L', enter: 'Return', esc: 'Escape', tab: 'Tab' };

function parseArgs(argv) {
  const o = { do: 'wait 1000; shot view', out: '.', skill: 2 };
  const rest = [];
  for (let i = 0; i < argv.length; i++) {
    const a = argv[i];
    if (a === '--game') o.game = argv[++i];
    else if (a === '--at') o.at = argv[++i];
    else if (a === '--do') o.do = argv[++i];
    else if (a === '--out') o.out = argv[++i];
    else if (a === '--binary') o.binary = argv[++i];
    else if (a === '--skill') o.skill = +argv[++i];
    else if (a === '--nomonsters') o.nomonsters = true;
    else if (a === '--timeout') o.timeout = +argv[++i];
    else rest.push(a);
  }
  o.map = rest[0];
  return o;
}
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));

// move the single-player start (and the map's start) to x, y, facing angle (Build angle 0..2047, 0 = east)
function moveStart(map, x, y, ang) {
  let si = -1;
  for (let i = 0; i < map.sectors.length; i++) if (V.inSector(map, i, x, y)) { si = i; break; }
  if (si < 0) throw new Error(`[${x}, ${y}] is not inside any sector`);
  const z = Math.round(V.slopeZ(map, si, x, y, 'floor'));
  let st = map.sprites.find((s) => s.type === 1 && (!s.ext || !s.ext.data1));
  if (!st) throw new Error('the map has no player start to move');
  Object.assign(st, { x, y, z, ang: ang & 2047, sectnum: si });
  Object.assign(map.header, { startX: x, startY: y, startZ: z, startAng: ang & 2047, startSector: si });
  return si;
}

function findBinary(o) {
  const cands = [o.binary, process.env.NOTBLOOD, path.join(__dirname, '../../../notblood')].filter(Boolean);
  for (const c of cands) if (fs.existsSync(c)) return path.resolve(c);
  throw new Error('no notblood binary: build it (make blood) or pass --binary');
}

async function run(o) {
  if (!o.map) throw new Error('usage: gametest.js MAP.MAP --game DIR [--at x,y,angle] [--do "..."]');
  if (!o.game) throw new Error('--game: the folder with your Blood files (BLOOD.RFF, TILES000.ART, ...)');
  const bin = findBinary(o);
  const map = MF.parseMap(new Uint8Array(fs.readFileSync(o.map)));
  if (o.at) {
    const [x, y, a] = o.at.split(',').map(Number);
    moveStart(map, Math.round(x), Math.round(y), Math.round(a || 0));
  }
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'msgame-'));
  fs.writeFileSync(path.join(dir, 'TEST.MAP'), MF.writeMap(map));
  fs.mkdirSync(o.out, { recursive: true });
  // a virtual screen of our own
  let xvfb = null, display = process.env.MS_DISPLAY;
  if (!display) {
    const n = 90 + Math.floor(Math.random() * 400);
    display = ':' + n;
    xvfb = spawn('Xvfb', [display, '-screen', '0', '1024x768x24'], { stdio: 'ignore' });
    await sleep(800);
  }
  const env = Object.assign({}, process.env, { DISPLAY: display, SDL_AUDIODRIVER: 'dummy' });
  // paths starting with / would be read as switches, so they go after "="
  const args = ['-nosetup', `-j=${path.resolve(o.game)}`, '-map', 'TEST.MAP', '-quick', '-skill', String(o.skill)];
  if (o.nomonsters) args.push('-nodudes', '0');
  const game = spawn(bin, args, { cwd: dir, env });
  let log = '', loaded = false, exited = null;
  const onData = (d) => { log += d.toString(); if (/This map/.test(log)) loaded = true; };
  game.stdout.on('data', onData); game.stderr.on('data', onData);
  game.on('exit', (code, sig) => { exited = { code, sig }; });
  const result = { shots: [], errors: [], log: '' };
  const t0 = Date.now();
  try {
    while (!loaded && !exited && Date.now() - t0 < (o.timeout || 30000)) await sleep(100);
    if (!loaded) throw new Error(exited ? `the game stopped while loading (exit ${exited.code})` : 'the game took too long to load the map');
    await sleep(1500);
    const x = (args2) => execFileSync('xdotool', args2, { env });
    for (const step of o.do.split(';').map((s) => s.trim()).filter(Boolean)) {
      if (exited) throw new Error(`the game stopped (exit ${exited.code}) before "${step}"`);
      const [cmd, a, b] = step.split(/\s+/);
      const key = (k) => KEYS[String(k).toLowerCase()] || k;
      if (cmd === 'wait') await sleep(+a);
      else if (cmd === 'shot') {
        const f = path.join(o.out, (a || 'shot') + '.png');
        execFileSync('import', ['-window', 'root', f], { env });
        result.shots.push(f);
      } else if (cmd === 'press') { x(['keydown', key(a)]); await sleep(120); x(['keyup', key(a)]); }
      else if (cmd === 'hold') { x(['keydown', key(a)]); await sleep(+b); x(['keyup', key(a)]); }
      else if (cmd === 'down') x(['keydown', key(a)]);
      else if (cmd === 'up') x(['keyup', key(a)]);
      else if (cmd === 'turn') { const k = +a < 0 ? 'Left' : 'Right'; x(['keydown', k]); await sleep(Math.abs(+a) * 4.4); x(['keyup', k]); }
      else throw new Error(`unknown action "${step}"`);
    }
  } finally {
    if (!exited) game.kill('SIGKILL');
    if (xvfb) xvfb.kill('SIGKILL');
    result.log = log;
    result.errors = log.split('\n').filter((l) => /ERROR\|/.test(l) && !/sound|Audio|ALSA/i.test(l));
    fs.rmSync(dir, { recursive: true, force: true });
  }
  return result;
}

if (require.main === module) {
  run(parseArgs(process.argv.slice(2))).then((r) => {
    for (const s of r.shots) console.log('screenshot:', s);
    for (const e of r.errors) console.log('game error:', e);
    process.exit(r.errors.length ? 1 : 0);
  }).catch((e) => { console.error('gametest:', e.message); process.exit(2); });
}
module.exports = { run, moveStart, parseArgs };
