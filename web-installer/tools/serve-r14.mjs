import http from 'node:http';
import { readFile, stat } from 'node:fs/promises';
import path from 'node:path';
const [directory, port = '4174'] = process.argv.slice(2), root = path.resolve(directory);
if (!/^dist-r14-[a-z0-9-]+$/.test(directory || '')) throw Error('Explicit R14 root required');
const types = { '.html': 'text/html; charset=utf-8', '.js': 'text/javascript; charset=utf-8', '.css': 'text/css; charset=utf-8', '.json': 'application/json', '.webp': 'image/webp', '.png': 'image/png', '.jpg': 'image/jpeg', '.svg': 'image/svg+xml', '.zip': 'application/zip' };
http.createServer(async (req, res) => {
  try {
    let file = path.resolve(root, '.' + decodeURIComponent(new URL(req.url, 'http://localhost').pathname));
    if (!file.startsWith(root + '/') && file !== root) throw Error('Path');
    if ((await stat(file)).isDirectory()) file = path.join(file, 'index.html');
    const bytes = await readFile(file);
    res.writeHead(200, { 'content-type': types[path.extname(file)] || 'application/octet-stream', 'content-length': bytes.length, 'cache-control': 'no-store' }); res.end(bytes);
  } catch { res.writeHead(404); res.end('Not found'); }
}).listen(Number(port), '127.0.0.1', () => console.log('R14 preview: http://127.0.0.1:' + port));
