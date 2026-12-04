#include "Develop/DieGildeAddOn/auxillary/plant.h"
#include "Develop/Units/d3/d3_object.h"

#include "Develop/DieGildeAddOn/game/plant_info.h"
extern int plt_NextPlantSlotId;

typedef struct PLANT_SLOT {
	int counter;
	char pad4[4];
	unsigned char a;
	unsigned char b;
	unsigned short id;
	unsigned char d;
	char state;
	char pad_e[2];
	int owner;
	void* object;
} PLANT_SLOT;

void __cdecl init_SetPflanzenMap(PLANT_SLOT* slot, int mode);

/* ADDRESS: GOLDTL 0x004bcda0 */
/* ADDRESS: GOLDDE 0x004aac20 */
char* __cdecl plt_SetPlantMapSlot(void* tab, unsigned int a2, unsigned int a3, int id, unsigned int mode)
{
	PLANT_SLOT* table;
	PLANT_SLOT* slot;
	char* info; unsigned char* cursor;
	int i;

	info = plt_FindPlantInfo(id);
	table = tab;
	if (table == 0) {
		return 0;
	}
	for (i = 0, slot = table; i < 0x40; i++, slot++) {
		if ((unsigned int) slot->a != a2) {
			continue;
		}
		if ((unsigned int) slot->b != a3) {
			continue;
		}
		if (slot->state == (char) 0xff) {
			continue;
		}
		goto selected;
	}
	{
		for (i = 0, cursor = (unsigned char*) table + 13; i < 0x40; i++, cursor += sizeof(PLANT_SLOT)) {
			if (*cursor == 0xff) {
				goto available;
			}
		}
		return 0;
available:
		table[i].counter = plt_NextPlantSlotId;
		plt_NextPlantSlotId += 1;

	}
selected:
	slot = &table[i];
	slot->id = id;
	if (mode == 0) {
		slot->owner = -1;
		if (id != 0) {
			slot->state = 1;
		} else {
			slot->state = 0xff;
			if (slot->object != 0) {
				d3_DestroyObject(slot->object);
				slot->object = 0;
			}
		}
	} else {
		if (slot->object != 0) {
			d3_DestroyObject(slot->object);
			slot->object = 0;
		}
		init_SetPflanzenMap(slot, mode);
	}
	slot->a = a2;
	slot->b = a3;
	if (info != 0) {
		slot->d = ((PLANT_INFO_VIEW*) info)->f_42.u8;
	} else {
		slot->d = 0;
	}
	return (char*) slot;
}
