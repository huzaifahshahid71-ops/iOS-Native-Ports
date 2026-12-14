// node build_map.js: checks BBESTATE.json with the map maker's own checks and writes BBESTATE.MAP
const fs = require('fs'), path = require('path');
const M = require('../../tools/mapeditor/mapcore.js');
const F = require('../../tools/mapeditor/mapfile.js');
const prj = M.upgradeProject(JSON.parse(fs.readFileSync(path.join(__dirname, 'BBESTATE.json'), 'utf8')));
const probs = M.checkProject(prj);
probs.forEach((p) => console.log(p.level.toUpperCase() + ': ' + p.text));
console.log('sectors/walls/sprites:', JSON.stringify(M.buildMap(prj, true)));
const bytes = M.exportMap(prj, false);
const out = path.join(__dirname, M.mapFileName(prj.name));
fs.writeFileSync(out, bytes);
const back = F.parseMap(bytes);
console.log('wrote', out, bytes.length, 'bytes; read back:', back.sectors.length, 'sectors', back.walls.length, 'walls', back.sprites.length, 'sprites');
