#include "../platform/host/sd.h"

#include <assert.h>
#include <string.h>

int main() {
	File entries[4];

	// when the card is not available, every operation reports NOTAVAILABLE and nothing else runs
	sd_init();
	sd.available = false;
	sd_list("", entries, 0, 4);
	assert(sd.status == SD_STATUS_NOTAVAILABLE);
	sd_make_folder("a");
	assert(sd.status == SD_STATUS_NOTAVAILABLE);
	sd_rename("a", "b");
	assert(sd.status == SD_STATUS_NOTAVAILABLE);
	sd_remove("a");
	assert(sd.status == SD_STATUS_NOTAVAILABLE);
	sd.available = true;

	// every check below runs inside its own folder, cleared of any leftovers from a previous run:
	// SDROOT can't be expected to be empty
	sd_remove("strip-sd-test/a");
	sd_remove("strip-sd-test");
	sd_make_folder("strip-sd-test");
	assert(sd.status == SD_STATUS_OK);

	// listing a freshly made folder returns OK with no entries
	sd_list("strip-sd-test", entries, 0, 4);
	assert(sd.status == SD_STATUS_OK);
	assert(entries[0].name[0] == '\0');

	// a folder created inside it shows up as the only entry, then disappears once removed
	sd_make_folder("strip-sd-test/a");
	assert(sd.status == SD_STATUS_OK);
	sd_list("strip-sd-test", entries, 0, 4);
	assert(sd.status == SD_STATUS_OK);
	assert(strcmp(entries[0].name, "a") == 0);
	assert(entries[0].mimetype == MIME_TYPE_FOLDER);
	assert(entries[1].name[0] == '\0');
	sd_remove("strip-sd-test/a");
	assert(sd.status == SD_STATUS_OK);
	sd_list("strip-sd-test", entries, 0, 4);
	assert(sd.status == SD_STATUS_OK);
	assert(entries[0].name[0] == '\0');

	// the test folder itself is removed, leaving the card as it was found
	sd_remove("strip-sd-test");
	assert(sd.status == SD_STATUS_OK);

	return 0;
}
