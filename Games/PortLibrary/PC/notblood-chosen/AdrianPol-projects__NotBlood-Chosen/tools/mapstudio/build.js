#!/usr/bin/env node
// Builds the app: app/examples.js from examples/*.json, and the one-file dist/MapStudio.html (every script
// put inside, so it opens from a download with nothing else). node build.js [--check]
'use strict';
const fs = require('fs');
const path = require('path');
const here = __dirname;
const ex = {};
for (const f of fs.readdirSync(path.join(here, 'examples')).filter((f) => f.endsWith('.json')).sort()) ex[f.replace(/\.json$/, '')] = JSON.parse(fs.readFileSync(path.join(here, 'examples', f), 'utf8'));
const exJs = '// made by build.js from examples/*.json\nwindow.MSExamples = ' + JSON.stringify(ex) + ';\n';
const exFile = path.join(here, 'app', 'examples.js');
if (process.argv.includes('--check')) {
  if (!fs.existsSync(exFile) || fs.readFileSync(exFile, 'utf8') !== exJs) { console.error('app/examples.js is out of date: run node build.js'); process.exit(1); }
  console.log('app/examples.js is up to date');
  process.exit(0);
}
fs.writeFileSync(exFile, exJs);
let html = fs.readFileSync(path.join(here, 'app', 'index.html'), 'utf8');
html = html.replace(/<script src="([^"]+)"><\/script>/g, (m, src) => {
  const js = fs.readFileSync(path.join(here, 'app', src), 'utf8');
  return '<script>\n' + js.replace(/<\/script/gi, '<\\/script') + '\n</script>';
});
fs.mkdirSync(path.join(here, 'dist'), { recursive: true });
const out = path.join(here, 'dist', 'MapStudio.html');
fs.writeFileSync(out, html);
// the relay runs the MCP server for agents at /mcp: the files it needs, in the same layout under server/mcp
const mcpRoot = path.join(here, '..', '..', 'server', 'mcp');
if (fs.existsSync(path.join(here, '..', '..', 'server'))) {
  fs.rmSync(mcpRoot, { recursive: true, force: true });
  const copy = (from, to) => { fs.mkdirSync(path.dirname(to), { recursive: true }); fs.copyFileSync(from, to); };
  copy(path.join(here, 'bin', 'msmap-mcp.js'), path.join(mcpRoot, 'mapstudio', 'bin', 'msmap-mcp.js'));
  copy(path.join(here, 'AGENTS.md'), path.join(mcpRoot, 'mapstudio', 'AGENTS.md'));
  for (const f of fs.readdirSync(path.join(here, 'lib'))) if (f.endsWith('.js')) copy(path.join(here, 'lib', f), path.join(mcpRoot, 'mapstudio', 'lib', f));
  for (const f of fs.readdirSync(path.join(here, 'examples'))) if (f.endsWith('.json')) copy(path.join(here, 'examples', f), path.join(mcpRoot, 'mapstudio', 'examples', f));
  for (const f of ['mapfile.js', 'blooddata.js']) copy(path.join(here, '..', 'mapeditor', f), path.join(mcpRoot, 'mapeditor', f));
  fs.writeFileSync(path.join(mcpRoot, 'README.md'), '# Made by tools/mapstudio/build.js: the Map Studio MCP server the relay runs at /mcp. Don\'t edit here.\n');
}
// the relay serves it at /mapstudio
const relay = path.join(here, '..', '..', 'server', 'static', 'mapstudio.html');
if (fs.existsSync(path.dirname(relay))) fs.writeFileSync(relay, html);
console.log(`wrote app/examples.js, server/static/mapstudio.html, server/mcp/ and ${path.relative(process.cwd(), out)} (${Math.round(html.length / 1024)} KB)`);
