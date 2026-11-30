import { execFileSync } from 'child_process';
import os from 'os';

const args = process.argv.slice(2).map((arg) => `'${arg}'`).join(' ');

execFileSync('python3', [
	`${os.homedir()}/DevLab/DevLab.py`,
	'DEBIAN-13',
	'login',
	`cd /host/STRIP/TheStrip/video && node export.mjs ${args}`,
], { stdio: 'inherit' });
