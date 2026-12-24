#include "Develop/DieGildeAddOn/game/game_data.h"

int _strnicmp(const char* a, const char* b, int n);

/* Offset of the link to the next model */
#ifdef REBREW_GOLD
#define MODEL_NEXT 0x1fc
#else
#define MODEL_NEXT 0x1f8
#endif

/* ADDRESS: GOLDTL 0x00449b60 */
/* ADDRESS: GOLDDETL 0x00440240 */
/* ADDRESS: GOLD 0x0044c5d0 */
/* ADDRESS: GOLDDE 0x0044c5d0 */
char* d3_FindCachedModel(const char* name)
{
	char* p;

	for (p = d3_ModelListHead; p != d3_ModelListSentinel; p = *(char**) (p + MODEL_NEXT)) {
		if (_strnicmp(name, p, 0x3f) == 0) {
			return p;
		}
	}
	return 0;
}
