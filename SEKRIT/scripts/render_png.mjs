// Renders one .3mf to one transparent PNG.
//
// Usage: node render_png.mjs <input.3mf> <output.png>
//
// Draws the model in render_png.html (next to this script) with
// Three.js/WebGL in headless Chromium, so the part's embedded color shows
// up (OpenSCAD's own CLI png export drops it). Needs a real Linux box with
// a working GPU readback - headless Chromium's WebGL crashes under proot.
// Uses the playwright already installed next to this script.
import { chromium } from 'playwright';
import http from 'http';
import fs from 'fs';
import path from 'path';

const HERE = path.dirname(new URL(import.meta.url).pathname);
const [INPUT, OUTPUT] = process.argv.slice(2);
if (!INPUT || !OUTPUT) {
	console.error('usage: node render_png.mjs <input.3mf> <output.png>');
	process.exit(1);
}

// The page itself comes from this script's folder; the model is always
// served as /model.3mf, whatever the input file is called.
const server = http.createServer((req, res) => {
	const url = decodeURIComponent(req.url.split('?')[0]);
	const file = url === '/model.3mf' ? INPUT : path.join(HERE, url);
	const type = url === '/model.3mf' ? 'model/3mf' : url.endsWith('.html') ? 'text/html' : 'application/octet-stream';
	fs.readFile(file, (err, data) => {
		if (err) { res.writeHead(404); res.end(); return; }
		res.writeHead(200, { 'Content-Type': type });
		res.end(data);
	});
});

await new Promise((resolve) => server.listen(0, resolve));
const PORT = server.address().port;

const browser = await chromium.launch({ args: ['--no-sandbox'] });
const page = await browser.newPage({ viewport: { width: 1600, height: 1200 } });
page.on('console', (msg) => console.log('PAGE:', msg.text()));

await page.goto(`http://localhost:${PORT}/render_png.html?file=model.3mf`);
await page.waitForFunction(() => window.__rendered === true || window.__error, { timeout: 15000 });

const err = await page.evaluate(() => window.__error);
if (err) {
	console.error('LOAD ERROR:', err);
	process.exitCode = 1;
} else {
	await page.locator('#c').screenshot({ path: OUTPUT, omitBackground: true });
}

await browser.close();
server.close();
