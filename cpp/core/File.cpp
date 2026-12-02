#include "File.h"
#include <stdlib.h>

BaseFile::BaseFile(const char* path) {
	this->path = path;
	state = FileState::NONE;
	data = nullptr;
	size = 0;
	bytesRead = 0;
	progress = 0.0;
}

void BaseFile::load() {
	state = FileState::LOADING;
	size = 0;
	bytesRead = 0;
	progress = 0.0;
}

void BaseFile::unload() {
	free(data);
	data = nullptr;
	size = 0;
	bytesRead = 0;
	progress = 0.0;
	state = FileState::NONE;
}

void BaseFile::updateProgress() {
	progress = size > 0 ? (float)bytesRead / size : 0.0;
}

#if defined(__EMSCRIPTEN__)

#include <emscripten.h>
#include <stdint.h>

EM_JS(void, fileStartLoad, (int id, const char* path), {
	const url = UTF8ToString(path);
	if (!Module.fileLoads) Module.fileLoads = {};
	Module.fileLoads[id] = { done: false, error: false, size: 0, loaded: 0, bytes: null };

	const xhr = new XMLHttpRequest();
	xhr.open('GET', url, true);
	xhr.responseType = 'arraybuffer';
	xhr.onprogress = function(e) {
		Module.fileLoads[id].size = e.total;
		Module.fileLoads[id].loaded = e.loaded;
	};
	xhr.onload = function() {
		const l = Module.fileLoads[id];
		if (xhr.status === 200) {
			l.bytes = new Uint8Array(xhr.response);
			l.size = l.bytes.length;
			l.loaded = l.size;
			l.done = true;
		} else {
			l.error = true;
			l.done = true;
		}
	};
	xhr.onerror = function() {
		Module.fileLoads[id].error = true;
		Module.fileLoads[id].done = true;
	};
	xhr.send(null);
});

EM_JS(int, fileCheckLoad, (int id, int* outSize, int* outLoaded, int* outError), {
	const l = Module.fileLoads[id];
	setValue(outSize, l.size, 'i32');
	setValue(outLoaded, l.loaded, 'i32');
	setValue(outError, l.error ? 1 : 0, 'i32');
	return (l.done && !l.error && l.bytes) ? 1 : 0;
});

EM_JS(void, fileCopyData, (int id, unsigned char* dest), {
	const l = Module.fileLoads[id];
	HEAPU8.set(l.bytes, dest);
	delete Module.fileLoads[id];
});

File::File(const char* path) : BaseFile(path) {}

void File::load() {
	BaseFile::load();
	fileStartLoad((int)(intptr_t)this, path);
}

void File::loop() {
	if (state != FileState::LOADING) {
		return;
	}

	int outSize, outLoaded, outError;
	int ready = fileCheckLoad((int)(intptr_t)this, &outSize, &outLoaded, &outError);
	size = outSize;
	bytesRead = outLoaded;
	updateProgress();
	if (outError) {
		state = FileState::ERROR;
		return;
	}
	if (ready) {
		data = (unsigned char*)malloc(size);
		fileCopyData((int)(intptr_t)this, data);
		state = FileState::READY;
	}
}

#elif defined(ARDUINO)

File::File(const char* path) : BaseFile(path) {}

void File::load() {}

void File::loop() {}

#else

File::File(const char* path) : BaseFile(path) {}

void File::load() {
	BaseFile::load();
	handle = fopen(path, "rb");
	if (!handle) {
		state = FileState::ERROR;
		return;
	}
	fseek(handle, 0, SEEK_END);
	size = ftell(handle);
	fseek(handle, 0, SEEK_SET);
	data = (unsigned char*)malloc(size);
}

void File::loop() {
	if (state != FileState::LOADING) {
		return;
	}

	if (bytesRead >= size) {
		fclose(handle);
		state = FileState::READY;
		return;
	}
	int chunk = 4096;
	if (chunk > size - bytesRead) {
		chunk = size - bytesRead;
	}
	int n = fread(data + bytesRead, 1, chunk, handle);
	bytesRead += n;
	updateProgress();
	if (bytesRead >= size) {
		fclose(handle);
		state = FileState::READY;
	}
}

#endif
