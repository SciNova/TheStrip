// Renders every part's .3mf (from generate_3mf.py) to a transparent
// PNG, using a real Three.js/WebGL render so the part's actual
// embedded color shows up (unlike OpenSCAD's own CLI png export, which
// drops it entirely). Must run on a real Linux box, not a proot
// container: headless Chromium's GPU readback reliably crashes under
// proot's ptrace-based syscall interception (confirmed by direct
// testing - WebGL context lost the instant anything actually draws).
// Run via snapshot_vps.py, not directly.
import { chromium } from 'playwright';
import http from 'http';
import fs from 'fs';
import path from 'path';

const HERE = path.dirname(new URL(import.meta.url).pathname);
const PARTS = process.argv.slice(2);

const CONTENT_TYPES = { '.html': 'text/html', '.js': 'text/javascript', '.3mf': 'model/3mf' };

const server = http.createServer((req, res) => {
	const filePath = path.join(HERE, decodeURIComponent(req.url.split('?')[0]));
	fs.readFile(filePath, (err, data) => {
		if (err) { res.writeHead(404); res.end(); return; }
		res.writeHead(200, { 'Content-Type': CONTENT_TYPES[path.extname(filePath)] || 'application/octet-stream' });
		res.end(data);
	});
});

await new Promise((resolve) => server.listen(0, resolve));
const PORT = server.address().port;

const browser = await chromium.launch({ args: ['--no-sandbox'] });

for (const part of PARTS) {
	const page = await browser.newPage({ viewport: { width: 1600, height: 1200 } });
	page.on('console', (msg) => console.log(`PAGE[${part}]:`, msg.text()));

	await page.goto(`http://localhost:${PORT}/render_png.html?file=${encodeURIComponent(`${part}.3mf`)}`);
	await page.waitForFunction(() => window.__rendered === true || window.__error, { timeout: 15000 });

	const err = await page.evaluate(() => window.__error);
	if (err) {
		console.error(`LOAD ERROR [${part}]:`, err);
	} else {
		await page.locator('#c').screenshot({ path: path.join(HERE, `${part}.png`), omitBackground: true });
		console.log('OK:', part);
	}
	await page.close();
}

await browser.close();
server.close();
