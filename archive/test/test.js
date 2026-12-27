import * as fs from 'node:fs';
import { sys } from './sys.js';
import { audio } from './audio.js';

fs.mkdirSync('build/root', { recursive: true });
for (let i = 0; i < 2; i++) {
	const s = audio.samples[i];
	fs.writeFileSync('build/root/node' + i + '.raw', Buffer.from(s.data.buffer, s.data.byteOffset, s.size));
}
