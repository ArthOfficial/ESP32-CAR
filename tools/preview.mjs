// No build step or dependencies: serve the exact page embedded in the sketch.
import {createServer} from 'node:http';
import {readFileSync} from 'node:fs';
const source = new URL('../ESP32Car/Dashboard.h', import.meta.url);
const port = Number(process.env.PORT || 8080);
const host = process.env.HOST || '127.0.0.1';
createServer((req, res) => {
  if (req.url.split('?')[0] !== '/') { res.writeHead(404).end('Not found'); return; }
  const html = readFileSync(source,'utf8').split('R"ROVERHTML(')[1].split(')ROVERHTML";')[0];
  res.writeHead(200, {'Content-Type':'text/html; charset=utf-8','Cache-Control':'no-store'}).end(html);
}).listen(port,host,()=>console.log(`Offline layout preview (no simulated readings): http://${host}:${port}/`));
