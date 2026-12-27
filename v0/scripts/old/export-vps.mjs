import { execFileSync } from 'child_process';
import os from 'os';
import path from 'path';
import { fileURLToPath } from 'url';

const ROOT_DIR = path.dirname(path.dirname(fileURLToPath(import.meta.url)));
const HOST = 'root@reubeninstitute.duckdns.org';
const REMOTE_DIR = '/root/TheStrip-export';

const [TITLE, DURATION] = process.argv.slice(2);

execFileSync('rsync', ['-a', '--delete', `${ROOT_DIR}/`, `${HOST}:${REMOTE_DIR}/`], { stdio: 'inherit' });

execFileSync('ssh', [HOST,
	`cd ${REMOTE_DIR}/video && ` +
	`node export.mjs '${TITLE}' frames '${DURATION}' && ` +
	`node export.mjs '${TITLE}' audio '${DURATION}' && ` +
	`node assembly.mjs '${TITLE}' && ` +
	`python3 caption.py '${TITLE}'`,
], { stdio: 'inherit' });

execFileSync('scp', [`${HOST}:${REMOTE_DIR}/build/${TITLE}.mp4`, path.join(ROOT_DIR, 'build', `${TITLE}.mp4`)], { stdio: 'inherit' });

execFileSync('cp', [path.join(ROOT_DIR, 'build', `${TITLE}.mp4`), path.join(os.homedir(), 'sdcard')], { stdio: 'inherit' });
