#include "Develop/DieGildeAddOn/game/building_record.h"
BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);

/* ADDRESS: GOLD 0x00576b60 */
/* ADDRESS: GOLDTL 0x0057f100 */
/* ADDRESS: GOLDDETL 0x00564ed0 */
/* ADDRESS: GOLDDE 0x005768a0 */
void d2_InitTutCh2RathausStep(void* mode)
{
	BUILDING_RECORD* r;

	if (mode == 0) {
		r = gm_StartFilteredEntitySearch(1, 5, 0xf);
		if (r != 0) {
			r->interior_object_id = 0x10e;
		}
	}
}
