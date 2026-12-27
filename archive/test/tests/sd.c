#include "sd.h"

#include <stdio.h>
#include <string.h>

static void test_not_available() {
	File entries[4];

	sd.available = false;

	sd_list("", entries, 0, 4);
	if (sd.status == SD_STATUS_NOTAVAILABLE) {
		printf("ok   list returns NOTAVAILABLE\n");
	} else {
		printf("FAIL list returns NOTAVAILABLE\n");
	}

	sd_make_folder("a");
	if (sd.status == SD_STATUS_NOTAVAILABLE) {
		printf("ok   make_folder returns NOTAVAILABLE\n");
	} else {
		printf("FAIL make_folder returns NOTAVAILABLE\n");
	}

	sd_rename("a", "b");
	if (sd.status == SD_STATUS_NOTAVAILABLE) {
		printf("ok   rename returns NOTAVAILABLE\n");
	} else {
		printf("FAIL rename returns NOTAVAILABLE\n");
	}

	sd_remove("a");
	if (sd.status == SD_STATUS_NOTAVAILABLE) {
		printf("ok   remove returns NOTAVAILABLE\n");
	} else {
		printf("FAIL remove returns NOTAVAILABLE\n");
	}

	sd.available = true;
}

static void test_root_is_empty() {
	File entries[4];

	sd_list("", entries, 0, 4);
	if (sd.status == SD_STATUS_OK) {
		printf("ok   list root returns OK\n");
	} else {
		printf("FAIL list root returns OK\n");
	}

	if (entries[0].name[0] == '\0') {
		printf("ok   root is empty\n");
	} else {
		printf("FAIL root is empty\n");
	}
}

static void test_make_and_remove_folder() {
	File entries[4];

	sd_make_folder("a");
	if (sd.status == SD_STATUS_OK) {
		printf("ok   make_folder a returns OK\n");
	} else {
		printf("FAIL make_folder a returns OK\n");
	}

	sd_list("", entries, 0, 4);
	if (sd.status == SD_STATUS_OK) {
		printf("ok   list root returns OK\n");
	} else {
		printf("FAIL list root returns OK\n");
	}

	if (strcmp(entries[0].name, "a") == 0) {
		printf("ok   first entry is named a\n");
	} else {
		printf("FAIL first entry is named a\n");
	}

	if (entries[0].mimetype == MIME_TYPE_FOLDER) {
		printf("ok   first entry is a folder\n");
	} else {
		printf("FAIL first entry is a folder\n");
	}

	if (entries[1].name[0] == '\0') {
		printf("ok   there is no second entry\n");
	} else {
		printf("FAIL there is no second entry\n");
	}

	sd_remove("a");
	if (sd.status == SD_STATUS_OK) {
		printf("ok   remove a returns OK\n");
	} else {
		printf("FAIL remove a returns OK\n");
	}

	sd_list("", entries, 0, 4);
	if (sd.status == SD_STATUS_OK) {
		printf("ok   list root returns OK\n");
	} else {
		printf("FAIL list root returns OK\n");
	}

	if (entries[0].name[0] == '\0') {
		printf("ok   root is empty again\n");
	} else {
		printf("FAIL root is empty again\n");
	}
}

int main() {
	sd_init();

	test_not_available();
	test_root_is_empty();
	test_make_and_remove_folder();

	return 0;
}
