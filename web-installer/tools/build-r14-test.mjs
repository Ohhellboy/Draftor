import { build } from 'esbuild';
import { cp, writeFile, readFile } from 'node:fs/promises';
import path from 'node:path';
const [source, out] = process.argv.slice(2);
if (!/^dist-r14-(dev|candidate)[a-z0-9-]*$/.test(source) || !/^dist-r14-software[a-z0-9-]*$/.test(out)) throw Error('Explicit test roots');
await cp(source, out, { recursive: true, errorOnExist: true, force: false });
await writeFile(out + '/TEST_ONLY_DO_NOT_DEPLOY.txt', 'Synthetic serial fixture, no real USB.\n');
await build({ entryPoints: ['tests/r14-browser-port.mjs'], bundle: true, format: 'iife', outfile: out + '/assets/test-port.js',
  target: ['chrome120'], loader: { '.bin': 'binary' },
  alias: { 'node:assert/strict': path.resolve('tests/browser-assert.mjs'), 'node:crypto': path.resolve('tests/browser-crypto.mjs') } });
const html = (await readFile(out + '/index.html', 'utf8')).replace('<script type="module"', '<script src="assets/test-port.js"></script>\n  <script type="module"');
await writeFile(out + '/index.html', html);
