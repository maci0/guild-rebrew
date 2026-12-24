/* clang-format off */
#include <string.h>
/* clang-format on */

/* Edition offsets verified against native track binding bodies. */
#if defined(REBREW_GOLD)
#define BIND_TRACK_RECORD_OFFSET 0x188
#define BIND_CHILD_LIST_OFFSET 0x1fc
#define BIND_SIBLING_LINK_OFFSET 0x1f0
#else
#define BIND_TRACK_RECORD_OFFSET 0x494
#define BIND_CHILD_LIST_OFFSET 0x200
#define BIND_SIBLING_LINK_OFFSET 0x1f4
#endif

/* ADDRESS: GOLDDE 0x004319e0 */
/* ADDRESS: GOLDTL 0x004315c0 */
/* ADDRESS: GOLDDETL 0x0042acd0 */
char d3_BindAnimTrackNodes(char* obj)
{
	char* child;
	char* rec;
	char* elem;
	char* node;
	char* ent;
	int n;
	int i;
	int j;

	n = 0;
	if (obj == 0) {
		return 0;
	}
	child = *(char**) (obj + 0x1ec);
	if (child == 0) {
		return 0;
	}
	rec = child + BIND_TRACK_RECORD_OFFSET;
	for (j = 0; j < 3; j++) {
		elem = *(char**) (rec - 0x10);
		if (elem != 0) {
			*(int*) rec = -1;
			n = 0;
			i = 0;
			ent = elem + 0x40;
			do {
				if (i >= *(int*) (elem + 0x144)) {
					break;
				}
				for (node = *(char**) (obj + BIND_CHILD_LIST_OFFSET); node != 0;
					 node = *(char**) (node + BIND_SIBLING_LINK_OFFSET)) {
					if (strcmp((char*) (*(int*) (node + 0x1ec) + 0xb4), ent) == 0) {
						*(n + rec) = i;
						n++;
					}
				}
				i++;
				ent += 0x40;
			} while (n < 4);
		}
		rec += 0x7c;
	}
	return 0;
}
