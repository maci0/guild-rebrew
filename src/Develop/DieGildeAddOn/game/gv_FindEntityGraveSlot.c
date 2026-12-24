/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */
#ifndef REBREW_SERVERDE
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void* gv_FindSlotEntryFiltered(void* argument, void* record, void* prev, void* filter, int mask);
int gm_SameEntityId(int* wanted, int* entry);
#endif
#ifdef REBREW_GOLD
extern unsigned char* lpGebaeudeINST;
#endif

/* ADDRESS: GOLDTL 0x004f46e0 */
/* ADDRESS: GOLDDETL 0x004e07a0 */
/* ADDRESS: GOLD 0x004f25d0 */
/* ADDRESS: GOLDDE 0x004f25d0 */
int gv_FindEntityGraveSlot(int entity, unsigned char** out_building, void** out_slot)
{
	unsigned char* rec;
	void* r;
	int i;

	*out_building = 0;
	*out_slot = 0;
	rec = lpGebaeudeINST;
	for (i = 0; i < 256; i++, rec += 0xa9) {
		if (rec[0] != 0 && ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[rec[0]].category == 0x1d) {
			r = gv_FindSlotEntryFiltered((void*) entity, rec, 0, (void*) gm_SameEntityId, 0xff);
			if (r != 0) {
				*out_building = rec;
				*out_slot = r;
				return 1;
			}
		}
	}
	return 0;
}
