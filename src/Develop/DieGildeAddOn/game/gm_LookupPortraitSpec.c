#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

extern unsigned char gm_EntityOccupationCode[];
extern char gm_WorkerMaleHeadSets[];
extern char gm_WorkerFemaleHeadSets[];
extern char gm_SpyHeadSets[];
extern char gm_FemaleHeadSets[];
extern char gm_MaleHeadSets[];
int gm_RandomMod(unsigned short);
void gm_ResolveHeadIconSlots(void*);

typedef struct {
	int id;
	char name[0x30];
	int value[4];
} CHARACTER_PORTRAIT_SPEC;

/* ADDRESS: GOLD 0x004fb390 */
CHARACTER_PORTRAIT_SPEC* gm_LookupPortraitSpec(unsigned int player)
{
	CHARACTER_PORTRAIT_SPEC* table;
	register CHARACTER_PORTRAIT_SPEC* current;
	register int i;
	register int value;
	register char* name;
	register char* src;
	CHARACTER_PORTRAIT_SPEC* result;
	unsigned int off;

	table = 0;
	i = 0;
	off = player * 0x21c;
	if (!gm_EntityOccupationCode[off] &&
		(float) *(unsigned short*) (gm_EntityAgeField + off) < *(float*) (gm_EntityAgeLimitField + off)) {
		result = (CHARACTER_PORTRAIT_SPEC*) 0x611888;
		if (gm_EntitySlotTable[off + 9]) {
			result = (CHARACTER_PORTRAIT_SPEC*) 0x6118d0;
		}
		return result;
	}
	name = (char*) (gm_EntitySlotTable + off + 0x1f4);
	if (*name && (value = *(int*) (gm_EntitySlotTable + off + 0x18c)) != -1) {
		i = (*(int*) 0x6f1bb0 + 1) % 8;
		*(int*) 0x6f1bb0 = i;
		src = name;
		current = (CHARACTER_PORTRAIT_SPEC*) ((char*) (0x91ac44 + i * 0x44) - name);
		do {
			((char*) current)[(unsigned int) src] = *src;
		} while (*src++);
		value -= 0x639;
		*(int*) (0x91ac74 + i * 0x44) = value;
		*(int*) (0x91ac78 + i * 0x44) = value;
		*(int*) (0x91ac7c + i * 0x44) = value;
		*(int*) (0x91ac80 + i * 0x44) = value;
		return (CHARACTER_PORTRAIT_SPEC*) (0x91ac40 + i * 0x44);
	}
	if ((gm_EntitySlotTable[off + 2] - 0x11) == 0) {
		return &((CHARACTER_PORTRAIT_SPEC*) gm_SpyHeadSets)[(unsigned short) gm_RandomMod(3)];
	}
	if (gm_EntityOccupationCode[off]) {
		if (gm_EntitySlotTable[off + 9] == 0) {
			table = (CHARACTER_PORTRAIT_SPEC*) gm_MaleHeadSets;
		}
		else if (gm_EntitySlotTable[off + 9] == 1) {
			table = (CHARACTER_PORTRAIT_SPEC*) gm_FemaleHeadSets;
		}
		current = table;
		do {
			if (!current->id) {
				return table + i;
			}
			if (current->id == gm_EntityOccupationCode[off]) {
				current = table + i;
				gm_ResolveHeadIconSlots(current);
				return current;
			}
			i++;
			current++;
		} while (i < 0x5f);
		return table + i;
	}
	if (*(unsigned char*) (gm_EntitySlotTable + off + 0x165)) {
		if (gm_EntitySlotTable[off + 9] == 0) {
			table = (CHARACTER_PORTRAIT_SPEC*) gm_WorkerMaleHeadSets;
		}
		else if (gm_EntitySlotTable[off + 9] == 1) {
			table = (CHARACTER_PORTRAIT_SPEC*) gm_WorkerFemaleHeadSets;
		}
		current = table;
		do {
			if (!current->id) {
				if (i < 0x23) {
					return table + i;
				}
				break;
			}
			if (current->id == *(unsigned char*) (gm_EntitySlotTable + off + 0x165)) {
				current = table + i;
				gm_ResolveHeadIconSlots(current);
				return current;
			}
			i++;
			current++;
		} while (i < 0x23);
	}
	if (gm_EntitySlotTable[off + 9] == 0) {
		table = (CHARACTER_PORTRAIT_SPEC*) gm_WorkerMaleHeadSets;
	}
	else if (gm_EntitySlotTable[off + 9] == 1) {
		table = (CHARACTER_PORTRAIT_SPEC*) gm_WorkerFemaleHeadSets;
	}
	return table;
}
