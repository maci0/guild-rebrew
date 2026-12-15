#include <string.h>

char* sbs_FindSet(int id);

/* ADDRESS: GOLDTL 0x00423c50 */
char* sbs_FindSetSample(int id, const char* name)
{
	char* r;
	char* e;

	r = 0;
	e = sbs_FindSet(id);
	if (e != 0) {
		for (r = *(char**) (e + 0x38); r != 0; r = *(char**) (r + 0x104)) {
			if (strcmp(r, name) == 0) {
				break;
			}
		}
	}
	return r;
}
