import * as fs from 'node:fs';
import { sys } from './sys.js';

export const SDStatus = Object.freeze({
	NONE: 'NONE',
	OK: 'OK',
	NOTFOUND: 'NOTFOUND',
	NOTAFOLDER: 'NOTAFOLDER',
	ISAFOLDER: 'ISAFOLDER',
	NOTEMPTY: 'NOTEMPTY',
	EXISTS: 'EXISTS',
	INVALIDPATH: 'INVALIDPATH',
	NOTAVAILABLE: 'NOTAVAILABLE',
	READERROR: 'READERROR',
	WRITEERROR: 'WRITEERROR',
	TIMEOUT: 'TIMEOUT',
	FULL: 'FULL',
	NOTSUPPORTED: 'NOTSUPPORTED',
	READONLY: 'READONLY',
});

export const MimeType = Object.freeze({
	NONE: 'NONE',
	FOLDER: 'FOLDER',
	MP3: 'MP3',
	MOD: 'MOD',
	S3M: 'S3M',
	WAV: 'WAV',
	JSON: 'JSON',
	ABC: 'ABC',
	MID: 'MID',
	UNKNOWN: 'UNKNOWN',
});

export class File {
	constructor() {
		this.path = '';
		this.name = '';
		this.size = 0;
		this.mimetype = MimeType.NONE;
	}
}

const extensions = [
	['.mp3', MimeType.MP3],
	['.mod', MimeType.MOD],
	['.s3m', MimeType.S3M],
	['.wav', MimeType.WAV],
	['.json', MimeType.JSON],
	['.abc', MimeType.ABC],
	['.mid', MimeType.MID],
];

function mimetype_from_name(name) {
	const dot = name.lastIndexOf('.');
	if (dot === -1) {
		return MimeType.UNKNOWN;
	}
	const extension = name.slice(dot).toLowerCase();
	for (const [candidate, mimetype] of extensions) {
		if (extension === candidate) {
			return mimetype;
		}
	}
	return MimeType.UNKNOWN;
}

function path_is_valid(path) {
	if (path === null || path === undefined || path === '' || path[0] === '/') {
		return false;
	}
	for (const part of path.split('/')) {
		if (part === '..') {
			return false;
		}
	}
	return true;
}

export class SD {
	constructor() {
		this.available = true;
		this.status = SDStatus.NONE;
		this.file = new File();
	}

	static loop() {
	}

	static list(path, buf, offset, count) {
		sys.sd.status = SDStatus.NONE;
		if (!sys.sd.available) {
			sys.sd.status = SDStatus.NOTAVAILABLE;
			return;
		}

		const is_root = path === null || path === undefined || path === '';
		if (!is_root && (!path_is_valid(path) || path.length >= 32)) {
			sys.sd.status = SDStatus.INVALIDPATH;
			return;
		}
		const folder = is_root ? '.' : path;

		let names;
		try {
			names = fs.readdirSync(folder);
		} catch (e) {
			if (e.code === 'ENOENT') {
				sys.sd.status = SDStatus.NOTFOUND;
			} else if (e.code === 'ENOTDIR') {
				sys.sd.status = SDStatus.NOTAFOLDER;
			} else {
				sys.sd.status = SDStatus.READERROR;
			}
			return;
		}

		let skipped = 0;
		let filled = 0;
		for (const name of names) {
			if (filled >= count) {
				break;
			}
			if (name.length >= 32) {
				continue;
			}
			if (skipped < offset) {
				skipped++;
				continue;
			}

			const f = new File();
			f.path = is_root ? '' : path;
			f.name = name;

			try {
				const info = fs.statSync(folder + '/' + name);
				if (info.isDirectory()) {
					f.mimetype = MimeType.FOLDER;
				} else {
					f.size = info.size;
					f.mimetype = mimetype_from_name(name);
				}
			} catch (e) {
				f.mimetype = MimeType.UNKNOWN;
			}
			buf[filled] = f;
			filled++;
		}

		for (let i = filled; i < count; i++) {
			buf[i] = new File();
		}
		sys.sd.status = SDStatus.OK;
	}

	static make_folder(path) {
		sys.sd.status = SDStatus.NONE;
		if (!sys.sd.available) {
			sys.sd.status = SDStatus.NOTAVAILABLE;
			return;
		}
		if (!path_is_valid(path)) {
			sys.sd.status = SDStatus.INVALIDPATH;
			return;
		}
		try {
			fs.mkdirSync(path, 0o755);
			sys.sd.status = SDStatus.OK;
		} catch (e) {
			if (e.code === 'EEXIST') {
				try {
					if (fs.statSync(path).isDirectory()) {
						sys.sd.status = SDStatus.OK;
					} else {
						sys.sd.status = SDStatus.EXISTS;
					}
				} catch (e2) {
					sys.sd.status = SDStatus.EXISTS;
				}
			} else if (e.code === 'ENOENT') {
				sys.sd.status = SDStatus.NOTFOUND;
			} else if (e.code === 'ENOTDIR') {
				sys.sd.status = SDStatus.NOTAFOLDER;
			} else {
				sys.sd.status = SDStatus.WRITEERROR;
			}
		}
	}

	static rename(oldpath, newpath) {
		sys.sd.status = SDStatus.NONE;
		if (!sys.sd.available) {
			sys.sd.status = SDStatus.NOTAVAILABLE;
			return;
		}
		if (!path_is_valid(oldpath) || !path_is_valid(newpath)) {
			sys.sd.status = SDStatus.INVALIDPATH;
			return;
		}
		if (oldpath === newpath) {
			sys.sd.status = SDStatus.OK;
			return;
		}
		try {
			fs.statSync(oldpath);
		} catch (e) {
			if (e.code === 'ENOENT') {
				sys.sd.status = SDStatus.NOTFOUND;
			} else if (e.code === 'ENOTDIR') {
				sys.sd.status = SDStatus.NOTAFOLDER;
			} else {
				sys.sd.status = SDStatus.READERROR;
			}
			return;
		}
		let exists = true;
		try {
			fs.statSync(newpath);
		} catch (e) {
			exists = false;
		}
		if (exists) {
			sys.sd.status = SDStatus.EXISTS;
			return;
		}
		try {
			fs.renameSync(oldpath, newpath);
			sys.sd.status = SDStatus.OK;
		} catch (e) {
			if (e.code === 'ENOENT') {
				sys.sd.status = SDStatus.NOTFOUND;
			} else if (e.code === 'ENOTDIR') {
				sys.sd.status = SDStatus.NOTAFOLDER;
			} else {
				sys.sd.status = SDStatus.WRITEERROR;
			}
		}
	}

	static remove(path) {
		sys.sd.status = SDStatus.NONE;
		if (!sys.sd.available) {
			sys.sd.status = SDStatus.NOTAVAILABLE;
			return;
		}
		if (!path_is_valid(path)) {
			sys.sd.status = SDStatus.INVALIDPATH;
			return;
		}
		let info;
		try {
			info = fs.statSync(path);
		} catch (e) {
			if (e.code === 'ENOENT') {
				sys.sd.status = SDStatus.NOTFOUND;
			} else if (e.code === 'ENOTDIR') {
				sys.sd.status = SDStatus.NOTAFOLDER;
			} else {
				sys.sd.status = SDStatus.READERROR;
			}
			return;
		}
		if (info.isDirectory()) {
			try {
				fs.rmdirSync(path);
				sys.sd.status = SDStatus.OK;
			} catch (e) {
				if (e.code === 'ENOTEMPTY' || e.code === 'EEXIST') {
					sys.sd.status = SDStatus.NOTEMPTY;
				} else {
					sys.sd.status = SDStatus.WRITEERROR;
				}
			}
			return;
		}
		try {
			fs.unlinkSync(path);
			sys.sd.status = SDStatus.OK;
		} catch (e) {
			sys.sd.status = SDStatus.WRITEERROR;
		}
	}
}
