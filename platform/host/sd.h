#ifndef SD_H
#define SD_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
	SD_STATUS_NONE,
	SD_STATUS_OK,
	SD_STATUS_NOTFOUND,
	SD_STATUS_NOTAFOLDER,
	SD_STATUS_ISAFOLDER,
	SD_STATUS_NOTEMPTY,
	SD_STATUS_EXISTS,
	SD_STATUS_INVALIDPATH,
	SD_STATUS_NOTAVAILABLE,
	SD_STATUS_READERROR,
	SD_STATUS_WRITEERROR,
	SD_STATUS_TIMEOUT,
	SD_STATUS_FULL,
	SD_STATUS_NOTSUPPORTED,
	SD_STATUS_READONLY,
} SDStatus;

typedef enum {
	MIME_TYPE_NONE,
	MIME_TYPE_FOLDER,
	MIME_TYPE_MP3,
	MIME_TYPE_MOD,
	MIME_TYPE_S3M,
	MIME_TYPE_WAV,
	MIME_TYPE_JSON,
	MIME_TYPE_ABC,
	MIME_TYPE_MID,
	MIME_TYPE_UNKNOWN,
} MimeType;

typedef struct {
	char path[32];
	char name[32];
	uint32_t size;
	MimeType mimetype;
} File;

typedef struct {
	bool available;
	SDStatus status;
	File file;
} SD;

extern SD sd;

void sd_init();
void sd_loop();

void sd_list(char *path, File *buf, uint16_t offset, uint16_t count);
void sd_make_folder(char *path);
void sd_rename(char *oldpath, char *newpath);
void sd_remove(char *path);

void sd_stat(char *path);
uint16_t sd_read(uint8_t *buf, uint32_t offset, uint16_t size);
uint16_t sd_write(uint8_t *buf, uint32_t offset, uint16_t size);
void sd_resize(uint32_t size);

#endif
