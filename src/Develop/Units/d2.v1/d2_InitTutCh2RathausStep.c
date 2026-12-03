#include "Develop/DieGildeAddOn/game/building_record.h"
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int a, int b, int c);

/* ADDRESS: GOLDTL 0x0057f100 */
/* ADDRESS: GOLDDE 0x00564ed0 */
void __cdecl d2_InitTutCh2RathausStep(void* mode)
{
	BUILDING_RECORD* r;

	if (mode == 0) {
		r = gm_StartFilteredEntitySearch(1, 5, 0xf);
		if (r != 0) {
			r->f_29 = 0x10e;
		}
	}
}
