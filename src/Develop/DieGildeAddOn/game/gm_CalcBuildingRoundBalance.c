#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#pragma intrinsic(memset)
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* SIZE 0x54 */
typedef struct {
	char pad0[0xc];
	int f0c;
	int armor[2];
	int weapon[6];
	int f30;
	int f34;
	int f38;
	int f3c;
	int f40;
	int f44;
	int f48;
	int f4c;
	int f50;
} BUILDING_BALANCE_INFO;

extern char* lpGebaeudePROT;
extern unsigned char gm_ActiveTownIndex;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

float __cdecl gm_GetTypeWageBase(unsigned char* p, int k, int a, int b);
void* __cdecl ahm_GetWorkshopOwner(unsigned char* e);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, int, int);
int __cdecl gm_SumQueryEntryValues(int, unsigned char b);

/* ADDRESS: GOLD 0x00508db0 */
/* ADDRESS: GOLDTL 0x0050c1b0 */
/* ADDRESS: GOLDDE 0x004f6f50 */
int __cdecl gm_CalcBuildingRoundBalance(BUILDING_RECORD* bld, int ownerIdx, char* out)
{
	unsigned char* row;
	int slot;
	int k;
	ENTITY_RECORD* ent;
	OBJECT_INSTANCE* entry;
	int var;
	int total;
	int sum;
	int found;
	int i;
	int val;

	total = 0;
	var = 0;
	sum = 0;
	memset(out, 0, 0x54);
	row = (unsigned char*)
	    ((char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned int) bld->type.u8]);
	if (ownerIdx != bld->slot_index.u16) {
		goto tail;
	}
	slot = (int) &((ENTITY_RECORD*) gm_EntitySlotTable)[ownerIdx];
	if (*row == 0x1e) {
		if (ahm_GetWorkshopOwner((unsigned char *) bld) != 0) {
			val = ahm_CalcWorkshopOutputScore((char*) bld);
			*(int*) (out + 0x18) = val;
			total = val;
		}
		goto finalize;
	}
	for (k = 0; k < 0x300; k++) {
		ent = &((ENTITY_RECORD*) gm_EntitySlotTable)[k];
		if (ent->unk_16c != (char*) bld) {
			continue;
		}
		found = 0;
		for (i = 0; i < 6; i++) {
			if (row[i + 0x223] != 0 && row[i + 0x223] == ent->unk_164 &&
			    ent->entity_state != 0x14) {
				val = (int) (gm_GetTypeWageBase((unsigned char*) slot, bld->type.u8, i, -1) *
					     ((double) bld->f_3d * 0.01));
				*(int*) (out + 0x18 + i * 4) += val;
				total += val;
				found = 1;
			}
		}
		for (i = 0; i < 2; i++) {
			if (row[i + 0x22f] != 0 && row[i + 0x22f] == ent->unk_165[0] &&
			    ent->entity_state != 0x14) {
				val = (int) (gm_GetTypeWageBase((unsigned char*) slot, bld->type.u8, -1, i) *
					     ((double) bld->f_3d * 0.01));
				*(int*) (out + 0x10 + i * 4) += val;
				total += val;
				found = 1;
			}
		}
		if (found == 0 && ent->entity_state != 0x14) {
			val = (int) (gm_GetTypeWageBase((unsigned char*) slot, bld->type.u8, -1, 0) *
				     ((double) bld->f_3d * 0.01));
			*(int*) (out + 0x10) += val;
			total += val;
		}
	}
finalize:
	*(int*) (out + 0xc) = total;
	*(int*) (out + 0x48) = bld->f_4d;
	sum += total;
	if (*row == 5) {
		*(int*) (out + 0x28) = bld->f_55;
		var = bld->f_55;
	}
	if (*row == 7) {
		entry = gm_QueryEntities(bld->f_5d.s32, 2, 6, 0, 0xe8);
		if (entry != 0) {
			val = gm_SumQueryEntryValues(entry->children, gm_ActiveTownIndex);
			*(int*) (out + 0x30) += val;
			var += *(int*) (out + 0x30);
		}
		entry = gm_QueryEntities(bld->f_5d.s32, 2, 6, 0, 0xf0);
		if (entry != 0) {
			val = gm_SumQueryEntryValues(entry->children, gm_ActiveTownIndex);
			*(int*) (out + 0x3c) += val;
			var += *(int*) (out + 0x3c);
		}
		*(int*) (out + 0x34) += bld->f_65.s32;
		*(int*) (out + 0x38) += bld->f_69.s32;
		var += *(int*) (out + 0x34) + *(int*) (out + 0x38);
	} else if (*row == 0x16) {
		val = bld->f_6d;
		*(int*) (out + 0x4c) = val;
		var += val;
	}
tail:
	*(int*) (out + 0x40) = sum;
	*(int*) (out + 0x44) = var;
	*(int*) (out + 0x50) = var - sum;
	if (sum == 0 && var == 0) {
		return 0;
	}
	return 1;
}
