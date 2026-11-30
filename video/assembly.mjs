import { execFileSync } from 'child_process';
import { fileURLToPath } from 'url';
import path from 'path';

const BUILD_DIR = path.join(path.dirname(path.dirname(fileURLToPath(import.meta.url))), 'build');
const TITLE = process.argv[2];
const OUTPUT = `${TITLE}.mp4`;

execFileSync('ffmpeg', [
	'-y',
	'-framerate', '30',
	'-i', 'frame-%04d.png',
	'-i', 'audio.wav',
	'-c:v', 'libx264',
	'-pix_fmt', 'yuv420p',
	'-c:a', 'aac',
	'-shortest',
	OUTPUT,
], { cwd: BUILD_DIR, stdio: 'inherit' });
