#include "Develop/DieGildeAddOn/auxillary/plant.h"
#include "Develop/DieGildeAddOn/game/plant_info.h"
#include "Develop/Units/d3/d3_object.h"

typedef struct PLANT_SLOT {
	int slot_id;
	char pad4[4];
	unsigned char map_x;
	unsigned char map_y;
	unsigned short id;
	unsigned char footprint_width;
	char state;
	char pad_e[2];
	int owner;
	void* object;
} PLANT_SLOT;

/* ADDRESS: GOLD 0x004bc7c0 */
/* ADDRESS: GOLDTL 0x004bcda0 */
/* ADDRESS: GOLDDETL 0x004aac20 */
/* ADDRESS: GOLDDE 0x004bc7c0 */
char* plt_SetPlantMapSlot(void* tab, unsigned int map_x, unsigned int map_y, int id, unsigned int mode)
{
	PLANT_SLOT* table;
	PLANT_SLOT* slot;
	char* info;
	char* cursor;
	int i;

	info = plt_FindPlantInfo(id);
	table = tab;
	i = 0;
	if (table != 0) {
		for (slot = table; i < 0x40; i++, slot++) {
			if ((unsigned int) slot->map_x != map_x) {
				continue;
			}
			if ((unsigned int) slot->map_y != map_y) {
				continue;
			}
			if (slot->state == (char) 0xff) {
				continue;
			}
			goto selected;
		}
		{
			i = 0;
			cursor = (char*) table + 13;
			do {
				if (*cursor == (char) 0xff) {
					break;
				}
				i++;
				cursor += sizeof(PLANT_SLOT);
				if (i >= 0x40) {
					return 0;
				}
			} while (i < 0x40);
			table[i].slot_id = plt_NextPlantSlotId;
			plt_NextPlantSlotId += 1;
		}
	selected:
		slot = &table[i];
		slot->id = id;
		if (mode == 0) {
			slot->owner = -1;
			if (id != 0) {
				slot->state = 1;
			}
			else {
				slot->state = 0xff;
				if (slot->object != 0) {
					d3_DestroyObject(slot->object);
					slot->object = 0;
				}
			}
		}
		else {
			if (slot->object != 0) {
				d3_DestroyObject(slot->object);
				slot->object = 0;
			}
			init_SetPflanzenMap((char*) slot, mode);
		}
		slot->map_x = map_x;
		slot->map_y = map_y;
		if (info != 0) {
			slot->footprint_width = ((PLANT_INFO_VIEW*) info)->footprint_width.u8;
			return (char*) slot;
		}
		slot->footprint_width = 0;
		i = (int) slot;
	}
	return (char*) i;
}
