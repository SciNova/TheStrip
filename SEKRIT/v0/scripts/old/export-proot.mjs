import { execFileSync } from 'child_process';
import os from 'os';
import path from 'path';
import { fileURLToPath } from 'url';

const ROOT_DIR = path.dirname(path.dirname(fileURLToPath(import.meta.url)));
const [TITLE, DURATION] = process.argv.slice(2);

execFileSync('python3', [
	`${os.homedir()}/DevLab/DevLab.py`,
	'DEBIAN-13',
	'login',
	`cd /host/STRIP/TheStrip/video && ` +
	`node export.mjs '${TITLE}' frames '${DURATION}' && ` +
	`node export.mjs '${TITLE}' audio '${DURATION}' && ` +
	`node assembly.mjs '${TITLE}' && ` +
	`python3 caption.py '${TITLE}'`,
], { stdio: 'inherit' });

execFileSync('cp', [path.join(ROOT_DIR, 'build', `${TITLE}.mp4`), path.join(os.homedir(), 'sdcard')], { stdio: 'inherit' });
