#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern unsigned char* lpGebaeudeINST;
extern unsigned char* lpGebaeudePROT;
extern char gm_ActiveTownIndex;

int __cdecl gm_GetEntityTableEntry(int);
int __cdecl gm_GetSeasonTreasury(int, signed char);
int __cdecl he_StartHandlungSearch(int, int, int);
int __cdecl he_fn_Handlung(void);
int __cdecl gm_GetOppositeStatIndex(int);
int __cdecl gm_MapBuildingCatToGuildSlot(int);
unsigned short __cdecl gm_RandomMod(int);
int __cdecl gm_GetRangeStatId(int, int);
int __cdecl gm_JobToBuildingType(int);
int __cdecl ai_PrepareBuildSite(int, int, int, int*, int*, int);
int __cdecl gm_GetTypeProductValue(int);

/* ADDRESS: GOLDTL 0x0049f000 */
/* ADDRESS: GOLDDE 0x0048da30 */
unsigned int __cdecl ai_StartChangeProfession(int a0, char* a1, int a2, int* a3, int* a4)
{
#if defined(REBREW_GOLDDE)
#define gm_ActiveTownIndex (*(char*) 0x71d095)
#define lpGebaeudeINST (*(unsigned char**) 0x8b6134)
#define lpGebaeudePROT (*(unsigned char**) 0x8100f0)
#endif
	int v8;
	int v15[6];
	int v14[6];
	int v12[17];
	int v13[17];
	int v7;
	int v9;
	int v10;
	int i;
	int limit;
	unsigned char* p;

	v7 = gm_GetEntityTableEntry((int) a1);
	if (a1[2] != 5) {
		return 0;
	}
	if (*(int*) (a1 + 0x194) < 4) {
		return 0;
	}
	if (v7 == 0) {
		return 0;
	}
	v8 = gm_GetSeasonTreasury((int) a1, gm_ActiveTownIndex);
	if (v8 / 0x20 < 5000) {
		return 0;
	}
	v9 = he_StartHandlungSearch(1, 0, 0x24);
	while (v9 != 0) {
		if (*(int*) (v9 + 0xac) == *(int*) (a1 + 4)) {
			return 0;
		}
		v9 = he_fn_Handlung();
	}
	gm_GetOppositeStatIndex(*(unsigned char*) (a1 + 0x164));
	memset(&v12[1], 0, 0x3c);
	i = 0;
	p = (unsigned char*) (v7 + 0x75);
	do {
		*(int*) ((char*) v13 + i + 4) = gm_GetOppositeStatIndex(*p);
		i += 4;
		p++;
	} while (i < 0x3c);
	i = 0;
	do {
		if (*(unsigned char*) (i + lpGebaeudeINST) != 0) {
			p = (unsigned char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[lpGebaeudeINST[i]];
			v12[gm_MapBuildingCatToGuildSlot(((BUILDING_PROTOTYPE*)p)->category)]++;
		}
		i += 0xa9;
	} while (i < 0xa900);
	limit = (int) (unsigned short) gm_RandomMod(4) + 1;
	v10 = gm_RandomMod(0x10) & 0xffff;
	v7 = 0x10;
	do {
		if (v10 != 0 && v13[v10] == 0 && v12[v10] < limit) {
			if (v10 == -1) {
				return 0;
			}
			v7 = gm_GetRangeStatId(v10, 1);
			v10 = gm_JobToBuildingType(v7);
			if (v10 == 0) {
				return 0;
			}
			v15[1] = v10;
			*(unsigned char*) v15 = 5;
			v15[2] = 1;
			*(unsigned char*) v14 = 0;
			v14[1] = 0;
			v14[2] = 0;
			v9 = ai_PrepareBuildSite(a0, (int) a1, a2, v15, v14, 1);
			if (v9 == 0) {
				return 0;
			}
			if (v8 < gm_GetTypeProductValue(v15[1])) {
				return 0;
			}
			memcpy(a3, v15, 0x18);
			a3[4] = v7;
			memcpy(a4, v14, 0x18);
			return 0x34;
		}
		v10 = (v10 + 1) % 0x10;
		v7--;
	} while (v7 != 0);
	return 0;
#if defined(REBREW_GOLDDE)
#undef gm_ActiveTownIndex
#undef lpGebaeudeINST
#undef lpGebaeudePROT
#endif
}
