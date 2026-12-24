/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */
#ifndef REBREW_SERVERDE
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void* gv_FindSlotEntryFiltered(void* argument, void* record, void* prev, void* filter, int mask);
#endif
#ifdef REBREW_GOLD
extern unsigned char* lpGebaeudeINST;
#endif

/* ADDRESS: GOLDTL 0x004f4650 */
/* ADDRESS: GOLDDETL 0x004e0710 */
/* ADDRESS: GOLD 0x004f2540 */
/* ADDRESS: GOLDDE 0x004f2540 */
int gv_FindEntityGraveyardSlot(int entity, unsigned char** out1, void** out2)
{
	unsigned char* rec;
	void* slot;
	int i;

	*out1 = 0;
	*out2 = 0;
	rec = lpGebaeudeINST;
	for (i = 0; i < 256; i++, rec += 0xa9) {
		if (rec[0] != 0 && ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[rec[0]].category == 0x1d) {
			slot = gv_FindSlotEntryFiltered((void*) entity, rec, 0, (void*) gv_MatchEntityGraveyardSlot, 0xff);
			if (slot != 0) {
				*out1 = rec;
				*out2 = slot;
				return 1;
			}
		}
	}
	return 0;
}
