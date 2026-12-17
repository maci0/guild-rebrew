#include "Develop/DieGildeAddOn/game/game_data.h"

int _strnicmp(const char* a, const char* b, int n);

/* ADDRESS: GOLDTL 0x00449b60 */
/* ADDRESS: GOLDDETL 0x00440240 */
char* d3_FindCachedModel(const char* name)
{
	char* p;

	for (p = d3_ModelListHead; p != d3_ModelListSentinel; p = *(char**) (p + 0x1f8)) {
		if (_strnicmp(name, p, 0x3f) == 0) {
			return p;
		}
	}
	return 0;
}
