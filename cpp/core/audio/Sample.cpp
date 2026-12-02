#include "Sample.h"
#include <stdint.h>
#include <stdlib.h>

Sample::Sample(const char* path) : file(path) {
	data = nullptr;
	length = 0;
}

void Sample::load() {
	file.load();
}

void Sample::unload() {
	file.unload();
	free(data);
	data = nullptr;
	length = 0;
}

void Sample::loop() {
	file.loop();
	if (file.state == FileState::READY && data == nullptr) {
		decode();
	}
}

void Sample::decode() {
	unsigned char* bytes = file.data;
	int byteLength = file.size;

	int offset = 12;
	int numChannels = 1;
	int bitsPerSample = 16;
	int dataOffset = 0;
	int dataLength = 0;

	while (offset < byteLength) {
		uint32_t size = bytes[offset + 4] | (bytes[offset + 5] << 8) | (bytes[offset + 6] << 16) | (bytes[offset + 7] << 24);

		if (bytes[offset] == 'f' && bytes[offset + 1] == 'm' && bytes[offset + 2] == 't' && bytes[offset + 3] == ' ') {
			numChannels = bytes[offset + 10] | (bytes[offset + 11] << 8);
			bitsPerSample = bytes[offset + 22] | (bytes[offset + 23] << 8);
		} else if (bytes[offset] == 'd' && bytes[offset + 1] == 'a' && bytes[offset + 2] == 't' && bytes[offset + 3] == 'a') {
			dataOffset = offset + 8;
			dataLength = size;
		}
		offset += 8 + size + (size % 2);
	}

	int frameCount = dataLength / (numChannels * (bitsPerSample / 8));
	data = (float*)malloc(frameCount * sizeof(float));
	length = frameCount;
	for (int i = 0; i < frameCount; i++) {
		int sampleOffset = dataOffset + i * numChannels * (bitsPerSample / 8);
		int16_t sample = (int16_t)(bytes[sampleOffset] | (bytes[sampleOffset + 1] << 8));
		data[i] = sample / 32768.0;
	}
}
