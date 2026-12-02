#pragma once

#include "../File.h"

class Sample {
public:
	File file;
	float* data;
	int length;

	Sample(const char* path);

	void load();
	void unload();
	void loop();
	void decode();
};
