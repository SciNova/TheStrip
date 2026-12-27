import { execFileSync } from 'child_process';
import { fileURLToPath } from 'url';
import path from 'path';

const ROOT_DIR = path.dirname(path.dirname(fileURLToPath(import.meta.url)));
const TITLE = process.argv[2];
const BUILD_DIR = path.join(ROOT_DIR, 'var', 'video', TITLE); // per-title frame-*.png / audio.wav
const OUTPUT = path.join(ROOT_DIR, 'var', 'video', `${TITLE}.mp4`); // final output stays flat, already unique per title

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
