#!/usr/bin/env node
// msmap: make Blood maps from a JSON map script, check them, look at them. Run "msmap help".
'use strict';
const fs = require('fs');
const path = require('path');
const S = require('../lib/studio.js');

const HELP = `msmap: Blood maps from a JSON map script (see AGENTS.md)

  msmap build SCRIPT.json [-o OUT.MAP] [--svg TOP.svg] [--json]
        compile the script, check it, write the map (default: next to the script, NAME.MAP)
  msmap check FILE [--json] [--mode bloodbath|single]
        check a script or a .MAP: structure, places Caleb can't reach, traps, keys, starts
  msmap fix IN.MAP [-o OUT.MAP]      repair joined walls, sprite sectors, references, secret count
  msmap view FILE -o TOP.svg [--width 1600]
        a picture from above (floors by height, walls, things, link arrows)
  msmap new [EXAMPLE] [-o SCRIPT.json]   start from an example (msmap new lists them)
  msmap templates [WORDS]            list templates, or show one: msmap templates tower
  msmap textures [WORDS]             find textures by name or look: msmap textures red brick
  msmap things [WORDS]               find things you can place: msmap things shotgun
  msmap sounds [WORDS] [--kind K]    find sounds: msmap sounds rain --kind ambient
        kinds: ambient (room ambience), moving / stop (doors, lifts), switch, effect, voice
  msmap themes                       the themes and what they use
  msmap guide                        the full guide for writing map scripts
  msmap shoot MAP --game DIR [--at x,y,angle] [--do "wait 500; shot view"] [--out DIR]
        screenshots from the real game (Linux; needs a built notblood, Xvfb, ImageMagick, xdotool)

Exit code: 0 when the map is fine, 1 when there are errors, 2 when the command was wrong.`;

function args(argv) {
  const o = { _: [] };
  for (let i = 0; i < argv.length; i++) {
    const a = argv[i];
    if (a === '-o' || a === '--out') o.out = argv[++i];
    else if (a.startsWith('--')) { const k = a.slice(2); if (['json', 'keep-going', 'nomonsters'].includes(k)) o[k] = true; else o[k] = argv[++i]; }
    else o._.push(a);
  }
  return o;
}
const fail = (msg) => { console.error('msmap: ' + msg); process.exit(2); };

async function main() {
  const [cmd, ...rest] = process.argv.slice(2);
  const o = args(rest);
  const file = o._[0];
  switch (cmd) {
    case 'build': {
      if (!file) fail('build needs a script: msmap build my_map.json');
      const script = S.parseScript(fs.readFileSync(file, 'utf8'), file);
      const out = o.out || path.join(path.dirname(file), (String(script.name || path.basename(file, '.json')).replace(/[^\w-]+/g, '_').toUpperCase().slice(0, 8) || 'MAP') + '.MAP');
      const res = S.build(script, { out, svg: o.svg, keepGoing: o['keep-going'] });
      console.log(o.json ? JSON.stringify(S.asJson(res), null, 1) : S.reportText(res));
      process.exitCode = res.ok ? 0 : 1;
      break;
    }
    case 'check': {
      if (!file) fail('check needs a file');
      const res = S.checkFile(file, { mode: o.mode });
      if (o.json) console.log(JSON.stringify(S.asJson(res), null, 1));
      else console.log(S.reportText(res));
      process.exitCode = res.ok && !(res.check && res.check.problems.some((p) => p.level === "error")) ? 0 : 1;
      break;
    }
    case 'fix': {
      if (!file) fail('fix needs a .MAP');
      const map = S.readMapFile(file);
      const { fixed } = S.K.fix(map);
      const out = o.out || file.replace(/(\.map)?$/i, '_FIXED.MAP');
      fs.writeFileSync(out, S.MF.writeMap(map));
      console.log((fixed.length ? fixed.map((f) => 'fixed: ' + f).join('\n') : 'nothing needed fixing') + `\nwrote ${out}`);
      break;
    }
    case 'view': {
      if (!file || !o.out) fail('view needs a file and -o TOP.svg');
      let map, labels;
      if (/\.json$/i.test(file)) { const r = S.C.compile(S.parseScript(fs.readFileSync(file, 'utf8'), file), { keepGoing: true }); map = r.map || r.partial; labels = r.summary.rooms; if (!map) fail(r.report.text()); }
      else map = S.readMapFile(file);
      fs.writeFileSync(o.out, S.TV.svg(map, { labels, width: +o.width || 1600 }));
      console.log(`wrote ${o.out}`);
      break;
    }
    case 'new': {
      if (!file) { console.log('examples: ' + S.examples().join(', ') + '\n  msmap new estate -o my_map.json'); break; }
      if (!S.examples().includes(file)) fail(`no example "${file}"; examples: ${S.examples().join(', ')}`);
      const text = S.example(file);
      if (o.out) { fs.writeFileSync(o.out, text); console.log(`wrote ${o.out}`); } else process.stdout.write(text);
      break;
    }
    case 'templates': {
      const q = o._.join(' ');
      const one = q && S.TP.get(q);
      if (one) { console.log(S.templateText(S.TP.list().find((t) => t.name === one.name))); break; }
      const list = S.templates(q);
      if (o.json) { console.log(JSON.stringify(list, null, 1)); break; }
      let g = '';
      for (const t of list) { if (t.group !== g) { g = t.group; console.log(`\n${g}:`); } console.log(`  ${t.name.padEnd(17)} ${t.desc}`); }
      console.log('\nmsmap templates NAME shows its options');
      break;
    }
    case 'textures': {
      const list = S.textures(o._.join(' '));
      if (o.json) { console.log(JSON.stringify(list, null, 1)); break; }
      if (!list.length) console.log('nothing found; try fewer words (stone, brick, wood, floor, earth, grass, metal, flesh, liquid, door, window, decoration, sky)');
      for (const t of list) console.log(`  ${t.name.padEnd(22)} ${String(t.tile).padStart(5)}  ${t.cat.padEnd(10)} ${t.desc}`);
      break;
    }
    case 'sounds': {
      const list = S.sounds(o._.join(' '), o.kind);
      if (o.json) { console.log(JSON.stringify(list, null, 1)); break; }
      if (!list.length) console.log('nothing found; try fewer words, or another --kind');
      for (const t of list.slice(0, o._.length ? 60 : 1000)) console.log(`  ${String(t.id).padStart(5)}  ${t.name.padEnd(9)} ${t.loops ? 'loops ' : '      '}${t.description}${t.transcript ? ' "' + t.transcript + '"' : ''}  [${t.category}]`);
      break;
    }
    case 'things': {
      const list = S.things(o._.join(' '));
      if (o.json) { console.log(JSON.stringify(list, null, 1)); break; }
      let g = '';
      for (const t of list.slice().sort((a, b) => a.group.localeCompare(b.group))) { if (t.group !== g) { g = t.group; console.log(`\n${g}:`); } console.log(`  ${t.name.padEnd(24)} ${t.also.length ? '(also: ' + t.also.join(', ') + ')' : ''}`); }
      break;
    }
    case 'themes': {
      for (const [n, t] of Object.entries(S.T.THEMES)) if (n !== 'default') console.log(`  ${n.padEnd(11)} ${Object.entries(t).map(([k, v]) => `${k}=${v}`).join(' ')}`);
      break;
    }
    case 'guide': process.stdout.write(S.guide()); break;
    case 'shoot': {
      if (!file) fail('shoot needs a .MAP');
      const G = require('../tools/gametest.js');
      const extra = [];
      for (const k of ['game', 'at', 'do', 'binary', 'skill']) if (o[k] !== undefined) extra.push('--' + k, o[k]);
      if (o.nomonsters) extra.push('--nomonsters');
      extra.push('--out', o.out || '.');
      const r = await G.run(G.parseArgs([file, ...extra]));
      for (const s of r.shots) console.log('screenshot: ' + s);
      for (const e of r.errors) console.log('game error: ' + e);
      process.exitCode = r.errors.length ? 1 : 0;
      break;
    }
    case undefined: case 'help': case '--help': case '-h': console.log(HELP); break;
    default: fail(`unknown command "${cmd}"\n\n${HELP}`);
  }
}
main().catch((e) => { console.error('msmap: ' + e.message); process.exit(e.message.includes('not valid JSON') ? 1 : 2); });
