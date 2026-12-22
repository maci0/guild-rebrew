#include "Develop/DieGildeAddOn/game/building_record.h"
#if defined(REBREW_SERVERDE)
unsigned short* gm_QueryEntities(int container, int arg_count, int first_arg, ...);
#else
extern char* gm_CityEntity;

int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
unsigned char* gv_FindSlotEntryFiltered(int a, char* e, unsigned char* prev, void* filter, int mask);
int gm_IsSlotEntryValid(void);
#endif

/* ADDRESS: GOLDDETL 0x004e0470 */
/* ADDRESS: GOLDDE 0x004f22a0 */
unsigned char* gv_FindLowestCostSlot(BUILDING_RECORD* building, unsigned char lim)
{
	unsigned char* best;
	unsigned char* entry;

	best = 0;
	if (building->slot_index.u16 == 0xffff || building->slot_index.u16 == *((unsigned short*) gm_CityEntity)) {
		return 0;
	}
	if (!gm_QueryEntities(building->object_list_head.s32, 2, 4, 0x1f8, 6)) {
		return 0;
	}
	entry = gv_FindSlotEntryFiltered(0, (char*) building, best, (void*) gm_IsSlotEntryValid, 0xff);
	while (entry != 0) {
		if (entry[0xc] < lim && (best == 0 || entry[0xc] < best[0xc])) {
			best = entry;
		}
		entry = gv_FindSlotEntryFiltered(0, (char*) building, entry, (void*) gm_IsSlotEntryValid, 0xff);
	}
	return best;
}
