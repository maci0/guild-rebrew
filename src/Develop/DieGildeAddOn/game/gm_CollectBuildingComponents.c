/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */
int gm_QueryEntities(int container_id, int arg_count, ...);

/* ADDRESS: GOLDTL 0x0050be50 */
int gm_CollectBuildingComponents(unsigned char* building, void** out)
{
	int slot_offset = 0x23;
	int mask;
	unsigned short* slot;
	unsigned char* base;
	void* store;
	int n;
	int i;

	n = 0;
	base = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[building[0]];

	for (i = 0; i < 0x40; i++) {
		slot = (unsigned short*) (base + slot_offset) + i;
		if (*slot == 0) {
			break;
		}
		mask = *slot & 0x7fff;
		store = (void*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, mask);
		if (store != 0) {
			out[n++] = store;
		}
	}
	return n;
}
