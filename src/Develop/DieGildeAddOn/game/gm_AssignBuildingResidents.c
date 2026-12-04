#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/gv_slot_entry.h"
void __cdecl gv_IsGraveSlotFree();
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include <string.h>
extern char* lpGebaeudePROT;
extern int gm_NextEntityId;
extern int gm_GameTime;
extern char* g_14a62d8[];
extern char* g_14a5dbc[];
extern char* gm_FemaleNames[];

int __cdecl gm_RandomMod(int n);
GV_SLOT_ENTRY* __cdecl FindSlotEntryFiltered(int mode, void* table, int flags, void* filter, int extra);
char* __cdecl gm_FindOrAllocHeadSet(int gender, int age);

/* ADDRESS: GOLDTL 0x004f1ad0 */
/* ADDRESS: GOLDDE 0x004ddb90 */
int __cdecl gm_AssignBuildingResidents(BUILDING_RECORD* building, int count)
{
	GV_SLOT_ENTRY* hit;
	char* tbl;
	int i;
	int j;
	int idx;

	idx = (unsigned char) building->type.c;
	tbl = (char *)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[idx];
	if (*tbl != 0x1d) {
		return 0;
	}
	if ((unsigned char) tbl[0x247] < 1 || (unsigned char) tbl[0x247] > 3) {
		return 0;
	}
	i = 0;



	for (; i < count; i++) {
		hit = FindSlotEntryFiltered(0, building, 0, (void*) gv_IsGraveSlotFree, 0);
		if (hit == 0) {
			return i;
		}
		*(int*) hit->f_10.p = gm_NextEntityId;
		gm_NextEntityId = gm_NextEntityId + 1;
		hit->f_4 = *(int*) hit->f_10.p;
		hit->f_8.u16 = 0x7fff;
		hit->f_a.u16 = (unsigned short) (gm_GameTime + 5);
		hit->f_c = 0xff;
		for (j = 0; j < 5; j++) {
			*((char*) hit->f_10.p + j + 0x24) =
			    (char) ((float) (gm_RandomMod(8) & 0xffff) * 21.0f
				+ 42.0f);
		}
		*(int*) (hit->f_10.p + 0x2c) = (gm_RandomMod(9) & 0xffff) + 1;
		*(int*) (hit->f_10.p + 0x30) = (gm_RandomMod(2) & 0xffff) + 1;
		*(int*) (hit->f_10.p + 0x34) = (gm_RandomMod(0x5e) & 0xffff) + 1;
		*(int*) (hit->f_10.p + 0x40) =
		    gm_GameTime - (gm_RandomMod(4) & 0xffff) - 1;
		*(int*) (hit->f_10.p + 0x38) = gm_RandomMod(2) & 0xffff;
		strncpy(hit->f_10.p + 0x14,
		    g_14a62d8[gm_RandomMod(0x95) & 0xffff], 0xf);
		tbl = gm_FindOrAllocHeadSet(*(int*) (hit->f_10.p + 0x38),
		    *(int*) (hit->f_10.p + 0x34));
		*(int*) (hit->f_10.p + 0x3c) = 0xff;
		idx = gm_RandomMod(4) & 0xffff;
		j = 4;
		while (j != 0) {
			if (*(int*) (tbl + idx * 4 + 0x34) != 0xff) {
				*(int*) (hit->f_10.p + 0x3c) =
				    *(int*) (tbl + idx * 4 + 0x34) + 0x639;
				break;
			}
			j--;
			idx = (idx + 1) % 4;
		}
		if (*(int*) (hit->f_10.p + 0x38) == 0) {
			strncpy(hit->f_10.p + 4,
			    g_14a5dbc[gm_RandomMod(0xbf) & 0xffff], 0xf);
		} else {
			strncpy(hit->f_10.p + 4,
			    gm_FemaleNames[gm_RandomMod(0x70) & 0xffff], 0xf);
		}
	}
	return i;
}
