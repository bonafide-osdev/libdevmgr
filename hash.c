// A hashing function for device driver names.
// It's only a checksum at the moment, which is terrible...
// better check when generating the list of drivers that there are
// no collisions

#include "devmgr/devmgr.h"
#include "diag.h"
#include "types.h"

// This is worth more than a TODO :-)
static bool mentioned_the_disgusting_implementation = false;
static void check_disgusting(void) {
#define WARNING \
	"Warning: devmgr/hash.c only uses a stupid checksum!\n"
	if (!mentioned_the_disgusting_implementation) {
		dprintf(WARNING);
		mentioned_the_disgusting_implementation = true;
	}
}

hash_t hash_str(hash_t old, const char * s) {
	assert(sizeof(u32) == sizeof(unsigned long));

	check_disgusting();

	// Try to group characters into blocks of 4
	int left;
	u32 part;

	while (*s) {
		left = 4;
		part = 0;

		while (*s && left > 0) {
			part = part * 256 + *s;
			left--;
			s++;
		}

		old += part;
	}

	return old;
}

hash_t hash_int(hash_t old, unsigned long u) {
	check_disgusting();
	return old + u;
}

