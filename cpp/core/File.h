#pragma once

#include <stdio.h>

enum class FileState {
	NONE,
	LOADING,
	READY,
	ERROR,
};

class BaseFile {
public:
	FileState state;
	unsigned char* data;
	int size;
	int bytesRead;
	float progress;

	BaseFile(const char* path);

	void load();
	void unload();

protected:
	const char* path;

	void updateProgress();
};

#if defined(__EMSCRIPTEN__)

class File : public BaseFile {
public:
	File(const char* path);

	void load();
	void loop();
};

#elif defined(ARDUINO)

class File : public BaseFile {
public:
	File(const char* path);

	void load();
	void loop();
};

#else

class File : public BaseFile {
public:
	File(const char* path);

	void load();
	void loop();

private:
	FILE* handle;
};

#endif
