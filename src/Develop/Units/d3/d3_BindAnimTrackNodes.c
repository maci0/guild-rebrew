/* clang-format off */
#include <string.h>
/* clang-format on */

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
	rec = child + 0x494;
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
				for (node = *(char**) (obj + 0x200); node != 0; node = *(char**) (node + 0x1f4)) {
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
