// SPDX-License-Identifier: Apache-2.0
// A standalone candidate directory. Never overlays the existing public root.
import { build } from 'esbuild';
import { readFile, writeFile, mkdir, readdir, cp } from 'node:fs/promises';
import { execFileSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import path from 'node:path';
import { verifyReleaseInputs } from './verify-release.mjs';
import { PINS } from '../src/pins.js';
const out = process.argv[2];
if (!/^dist-r14-[a-z0-9-]+$/.test(out || '')) throw Error('Explicit new R14 output directory required');
await verifyReleaseInputs({ verifyDesignBrief: false });
let sourceCommit;
try { sourceCommit = JSON.parse(await readFile('SOURCE_IDENTITY.json', 'utf8')).sourceCommit; }
catch (e) {
  if (e.code !== 'ENOENT') throw e;
  execFileSync('git', ['diff', '--exit-code', 'HEAD', '--', 'src', 'tools', 'tests', 'public', 'docs/r14', 'one-click.html']);
  sourceCommit = execFileSync('git', ['rev-parse', 'HEAD'], { encoding: 'utf8' }).trim();
}
if (!/^[a-f0-9]{40}$/.test(sourceCommit)) throw Error('Source identity');
await mkdir(out);
const put = async (name, bytes) => { await mkdir(path.dirname(path.join(out, name)), { recursive: true }); await writeFile(path.join(out, name), bytes); };
const hash = b => createHash('sha256').update(b).digest('hex');
const version = 'R14-candidate-' + sourceCommit.slice(0, 12);
const tfShare = JSON.parse(await readFile('public/tf-download.json', 'utf8'));
const tfUrl = new URL(tfShare.url);
if (tfUrl.protocol !== 'https:' || tfUrl.hostname !== 'pan.baidu.com' || !/^[a-zA-Z0-9]{4}$/.test(tfShare.code)) throw Error('Invalid TF share');
const escapeHtml = s => s.replaceAll('&', '&amp;').replaceAll('"', '&quot;').replaceAll('<', '&lt;');
await put('index.html', (await readFile('one-click.html', 'utf8')).replaceAll('{{TF_URL}}', escapeHtml(tfUrl.href)).replaceAll('{{TF_CODE}}', tfShare.code)
  .replace('assets/one-click.js"', 'assets/one-click.js?v=' + sourceCommit.slice(0, 12) + '"')
  .replace('assets/one-click.css"', 'assets/one-click.css?v=' + sourceCommit.slice(0, 12) + '"'));
await put('assets/one-click.css', await readFile('public/one-click.css'));
await put('assets/waveshare-hardware.webp', await readFile('public/r14-assets/waveshare-hardware.webp'));
await put('assets/tf-download-qr.png', await readFile('public/r14-assets/tf-download-qr.png'));
for (const name of Object.keys({ ...PINS.files, ...PINS.documents })) await put('firmware/' + name, await readFile('public/firmware/' + name));
for (const name of ['LICENSE', 'NOTICE', 'LICENSES', 'Notices', 'docs']) await cp('public/' + name, out + '/' + name, { recursive: true });
await build({ bundle: true, entryPoints: ['src/one-click-main.js'], outfile: out + '/assets/one-click.js',
  format: 'esm', target: ['chrome120'], legalComments: 'inline', sourcemap: true,
  define: { __R14_BUILD__: JSON.stringify(version), __R14_SOURCE__: JSON.stringify(sourceCommit) } });
execFileSync('python3', ['tools/package-r12-source.py', out + '/sources/Draftor_Web_R14_source.zip', sourceCommit], { stdio: 'inherit' });
await put('BUILD.json', JSON.stringify({ schema: 'draftor-one-click-candidate/1', version, sourceCommit,
  baseSourceCommit: 'be3ca2c906e576d97abfadc881ab117ebf0a60de', realUsbAvailable: true, simulation: false,
  release: PINS.version, appSha256: PINS.files['app.bin'].sha256,
  successRequires: ['independent write verification', 'successful serial close'],
  progress: { download: 'actual received decoded bytes', write: 'ROM-acknowledged payload bytes / sum of image bytes; excludes padding' },
  windowsPhysicalDevice: 'PENDING', productionReplacement: 'BLOCKED_UNTIL_WINDOWS_ACCEPTANCE',
  tfShare,
  macPhysicalDevice: 'PENDING_USER_OPERATED_ACCEPTANCE',
  windowsCardScreenshot: 'CLEARLY_LABELLED_DIRECTORY_DIAGRAM_UNTIL_REAL_SCREENSHOT',
  buttonPhoto: { source: 'https://docs.waveshare.com/ESP32-S3-RLCD-4.2#hardware-overview', boot: 4, pwr: 5, key: 6, photoVisuallyChecked: true },
}, null, 2) + '\n');
const rows = [];
async function walk(prefix = '') {
  for (const entry of await readdir(path.join(out, prefix), { withFileTypes: true })) {
    const name = path.posix.join(prefix, entry.name);
    if (entry.isDirectory()) await walk(name);
    else if (entry.isFile()) rows.push(hash(await readFile(path.join(out, name))) + '  ' + name);
    else throw Error('Unexpected output entry');
  }
}
await walk(); rows.sort(); await put('SITE_SHA256SUMS', rows.join('\n') + '\n');
console.log(JSON.stringify({ out, version, files: rows.length + 1 }));
