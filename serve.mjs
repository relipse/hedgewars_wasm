// Serves a folder on this computer only, with the headers threads need. node serve.mjs <folder> [port]
import http from 'node:http'; import fs from 'node:fs'; import path from 'node:path';
const T = { '.html':'text/html', '.js':'text/javascript', '.mjs':'text/javascript', '.wasm':'application/wasm', '.png':'image/png', '.json':'application/json', '.css':'text/css' };
export const serve = (root, port = 0, isolate = true) => new Promise(ok => { const s = http.createServer((q, r) => {
  let p = path.normalize(decodeURIComponent(q.url.split('?')[0])); if (p.endsWith('/')) p += 'index.html'; const f = path.join(root, p);
  if (!f.startsWith(root)) return r.writeHead(403).end();
  fs.stat(f, (e, st) => { if (e || !st.isFile()) return r.writeHead(404).end();
    r.writeHead(200, { 'Content-Type': T[path.extname(f)] || 'application/octet-stream', 'Content-Length': st.size, ...(isolate ? { 'Cross-Origin-Opener-Policy':'same-origin','Cross-Origin-Embedder-Policy':'require-corp','Cross-Origin-Resource-Policy':'same-origin' } : {}) }); fs.createReadStream(f).pipe(r); }); });
  s.listen(port, '127.0.0.1', () => ok({ s, base: `http://127.0.0.1:${s.address().port}/` })); });
if (process.argv[1]?.endsWith('serve.mjs')) serve(path.resolve(process.argv[2]), +process.argv[3] || 8000).then(x => console.log(x.base));
