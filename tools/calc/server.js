const http = require('node:http');
const fs = require('node:fs');
const path = require('node:path');

const ui = path.join(__dirname, 'upstream/src');
const engine = path.dirname(require.resolve('@smogon/calc'));
const types = {
  '.html': 'text/html', '.js': 'text/javascript', '.css': 'text/css',
  '.json': 'application/json', '.png': 'image/png', '.gif': 'image/gif',
};

function page(html) {
  // Match upstream's wrapper assembly, without loading its analytics.
  const content = html.match(/<!-- START WRAPPER -->[\s\S]*?<!-- END WRAPPER -->/)[0];
  return fs.readFileSync(path.join(ui, 'shared.template.html'), 'utf8')
    .replace('[content]', () => content)
    .replace(/<!-- Global site tag[\s\S]*?<\/script>\s*<script>[\s\S]*?<\/script>/,
      '<script>function gtag() {}</script>')
    .replaceAll('Pok&eacute;mon Damage Calculator', 'Elastic Emerald Damage Calculator')
    .replace('for="gen9">S/V', 'for="gen9">Elastic')
    .replace('<div class="credits">', '<div class="credits">Elastic uses local game data with Smogon Gen 9 mechanics and sets. Custom effects may differ.<br>');
}

function patches({species, moves}) {
  const dex = {}, attacks = {}, abilities = new Set();
  for (const [name, {baseStats, ...info}] of Object.entries(species)) {
    const {hp, atk, def, spa, spd, spe} = baseStats;
    dex[name] = {...info, bs: {hp, at: atk, df: def, sa: spa, sd: spd, sp: spe}};
    for (const ability of info.abilities) abilities.add(ability);
  }
  for (const [name, {basePower, category, type}] of Object.entries(moves)) {
    attacks[name] = {bp: basePower, category, type: type === 'Mystery' ? '???' : type};
  }
  return {SPECIES: dex, MOVES: attacks, ABILITIES: [...abilities]};
}

function browserModule(source, table, patch) {
  // As in upstream's build, all browser modules share one exports object.
  source = source.replace(/^exports.* = void 0;$/gm, '');
  if (!patch) return source;
  // Apply overrides before Smogon indexes the raw UI records for battle calculations.
  const marker = `var ${table}_BY_ID = [];`;
  if (!source.includes(marker)) throw Error(`Missing Smogon index for ${table}`);
  const apply = table === 'ABILITIES'
    ? 'for (const ability of patch) if (!db.includes(ability)) db.push(ability);'
    : 'for (const name in patch) db[name] = Object.assign({}, db[name], patch[name]);';
  return source.replace(marker, () =>
    `(function(db, patch) { ${apply} })(exports.${table}[9], ${JSON.stringify(patch)});\n${marker}`);
}

function assetsFor(data) {
  const assets = new Map();
  const tables = patches(data);
  function add(url, file, body) {
    assets.set(url, [types[path.extname(file)], body ?? fs.readFileSync(file)]);
  }
  for (const name of fs.readdirSync(ui, {recursive: true})) {
    const file = path.join(ui, name);
    const url = '/' + name.split(path.sep).join('/');
    if (!types[path.extname(file)] || name === 'shared.template.html') continue;
    if (!name.endsWith('.html')) {
      add(url, file);
      continue;
    }
    const html = page(fs.readFileSync(file, 'utf8'));
    add(url, file, html);
    for (const [, module] of html.matchAll(/src="\.\/(calc\/[\w/]+\.js)/g)) {
      if (assets.has('/' + module)) continue;
      const script = path.join(engine, module.slice(5));
      const key = path.basename(script, '.js').toUpperCase();
      add('/' + module, script, browserModule(fs.readFileSync(script, 'utf8'), key, tables[key]));
    }
  }
  assets.set('/', assets.get('/index.html'));
  return assets;
}

if (require.main === module) {
  const assets = assetsFor(require('./data')());
  const port = Number(process.env.PORT || 8080);
  http.createServer((req, res) => {
    const asset = assets.get(req.url.split('?')[0]);
    if (!asset) return res.writeHead(404).end();
    res.writeHead(200, {'Content-Type': asset[0], 'Cache-Control': 'no-store'});
    res.end(asset[1]);
  }).listen(port, '127.0.0.1', () => console.log(`http://127.0.0.1:${port}`));
}

module.exports = assetsFor;
