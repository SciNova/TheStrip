#include "sd.h"

#include <dirent.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>

SD sd;

static const struct {
	const char *extension;
	MimeType mimetype;
} extensions[] = {
	{".mp3", MIME_TYPE_MP3},
	{".mod", MIME_TYPE_MOD},
	{".s3m", MIME_TYPE_S3M},
	{".wav", MIME_TYPE_WAV},
	{".json", MIME_TYPE_JSON},
	{".abc", MIME_TYPE_ABC},
	{".mid", MIME_TYPE_MID},
};

static MimeType mimetype_from_name(const char *name) {
	const char *dot = strrchr(name, '.');
	if (dot == NULL) {
		return MIME_TYPE_UNKNOWN;
	}
	for (size_t i = 0; i < sizeof(extensions) / sizeof(extensions[0]); i++) {
		if (strcasecmp(dot, extensions[i].extension) == 0) {
			return extensions[i].mimetype;
		}
	}
	return MIME_TYPE_UNKNOWN;
}

static int path_is_valid(const char *path) {
	if (path == NULL || path[0] == '\0' || path[0] == '/') {
		return 0;
	}
	const char *start = path;
	for (;;) {
		const char *end = strchr(start, '/');
		size_t length = end ? (size_t)(end - start) : strlen(start);
		if (length == 2 && start[0] == '.' && start[1] == '.') {
			return 0;
		}
		if (end == NULL) {
			break;
		}
		start = end + 1;
	}
	return 1;
}

void sd_init() {
	sd.available = true;
	sd.status = SD_STATUS_NONE;
}

void sd_loop() {
}

void sd_list(char *path, File *buf, uint16_t offset, uint16_t count) {
	sd.status = SD_STATUS_NONE;
	if (!sd.available) {
		sd.status = SD_STATUS_NOTAVAILABLE;
		return;
	}

	int is_root = path == NULL || path[0] == '\0';
	if (!is_root && (!path_is_valid(path) || strlen(path) >= sizeof(buf->path))) {
		sd.status = SD_STATUS_INVALIDPATH;
		return;
	}
	const char *folder = is_root ? "." : path;

	DIR *dir = opendir(folder);
	if (dir == NULL) {
		if (errno == ENOENT) {
			sd.status = SD_STATUS_NOTFOUND;
		} else if (errno == ENOTDIR) {
			sd.status = SD_STATUS_NOTAFOLDER;
		} else {
			sd.status = SD_STATUS_READERROR;
		}
		return;
	}

	uint16_t skipped = 0;
	uint16_t filled = 0;
	struct dirent *entry;
	while (filled < count && (entry = readdir(dir)) != NULL) {
		if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
			continue;
		}
		if (strlen(entry->d_name) >= sizeof(buf->name)) {
			continue;
		}
		if (skipped < offset) {
			skipped++;
			continue;
		}

		File *f = &buf[filled];
		memset(f, 0, sizeof(File));
		strcpy(f->path, is_root ? "" : path);
		strcpy(f->name, entry->d_name);

		char full[PATH_MAX];
		snprintf(full, sizeof(full), "%s/%s", folder, entry->d_name);
		struct stat info;
		if (stat(full, &info) != 0) {
			f->mimetype = MIME_TYPE_UNKNOWN;
		} else if (S_ISDIR(info.st_mode)) {
			f->mimetype = MIME_TYPE_FOLDER;
		} else {
			f->size = (uint32_t)info.st_size;
			f->mimetype = mimetype_from_name(entry->d_name);
		}
		filled++;
	}
	closedir(dir);

	for (uint16_t i = filled; i < count; i++) {
		memset(&buf[i], 0, sizeof(File));
	}
	sd.status = SD_STATUS_OK;
}

void sd_make_folder(char *path) {
	sd.status = SD_STATUS_NONE;
	if (!sd.available) {
		sd.status = SD_STATUS_NOTAVAILABLE;
		return;
	}
	if (!path_is_valid(path)) {
		sd.status = SD_STATUS_INVALIDPATH;
		return;
	}
	if (mkdir(path, 0755) == 0) {
		sd.status = SD_STATUS_OK;
		return;
	}
	if (errno == EEXIST) {
		struct stat info;
		if (stat(path, &info) == 0 && S_ISDIR(info.st_mode)) {
			sd.status = SD_STATUS_OK;
		} else {
			sd.status = SD_STATUS_EXISTS;
		}
	} else if (errno == ENOENT) {
		sd.status = SD_STATUS_NOTFOUND;
	} else if (errno == ENOTDIR) {
		sd.status = SD_STATUS_NOTAFOLDER;
	} else {
		sd.status = SD_STATUS_WRITEERROR;
	}
}

void sd_rename(char *oldpath, char *newpath) {
	sd.status = SD_STATUS_NONE;
	if (!sd.available) {
		sd.status = SD_STATUS_NOTAVAILABLE;
		return;
	}
	if (!path_is_valid(oldpath) || !path_is_valid(newpath)) {
		sd.status = SD_STATUS_INVALIDPATH;
		return;
	}
	if (strcmp(oldpath, newpath) == 0) {
		sd.status = SD_STATUS_OK;
		return;
	}
	struct stat info;
	if (stat(oldpath, &info) != 0) {
		if (errno == ENOENT) {
			sd.status = SD_STATUS_NOTFOUND;
		} else if (errno == ENOTDIR) {
			sd.status = SD_STATUS_NOTAFOLDER;
		} else {
			sd.status = SD_STATUS_READERROR;
		}
		return;
	}
	if (stat(newpath, &info) == 0) {
		sd.status = SD_STATUS_EXISTS;
		return;
	}
	if (rename(oldpath, newpath) == 0) {
		sd.status = SD_STATUS_OK;
	} else if (errno == ENOENT) {
		sd.status = SD_STATUS_NOTFOUND;
	} else if (errno == ENOTDIR) {
		sd.status = SD_STATUS_NOTAFOLDER;
	} else {
		sd.status = SD_STATUS_WRITEERROR;
	}
}

void sd_remove(char *path) {
	sd.status = SD_STATUS_NONE;
	if (!sd.available) {
		sd.status = SD_STATUS_NOTAVAILABLE;
		return;
	}
	if (!path_is_valid(path)) {
		sd.status = SD_STATUS_INVALIDPATH;
		return;
	}
	struct stat info;
	if (stat(path, &info) != 0) {
		if (errno == ENOENT) {
			sd.status = SD_STATUS_NOTFOUND;
		} else if (errno == ENOTDIR) {
			sd.status = SD_STATUS_NOTAFOLDER;
		} else {
			sd.status = SD_STATUS_READERROR;
		}
		return;
	}
	if (S_ISDIR(info.st_mode)) {
		if (rmdir(path) == 0) {
			sd.status = SD_STATUS_OK;
		} else if (errno == ENOTEMPTY || errno == EEXIST) {
			sd.status = SD_STATUS_NOTEMPTY;
		} else {
			sd.status = SD_STATUS_WRITEERROR;
		}
		return;
	}
	if (unlink(path) == 0) {
		sd.status = SD_STATUS_OK;
	} else {
		sd.status = SD_STATUS_WRITEERROR;
	}
}
