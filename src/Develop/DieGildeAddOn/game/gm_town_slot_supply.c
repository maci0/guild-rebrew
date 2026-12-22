/* clang-format off */
#include "Develop/DieGildeAddOn/game/season_slots.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
/* clang-format on */
#pragma pack(push, 1)
typedef struct {
	char kind;
	char pad[0x40];
} SEASON_SLOT_KIND_HDR;
#pragma pack(pop)
/* SIZE 0x41 */

/* clang-format off */
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern double dbl_0_0025;
extern double dbl_0_0005;

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00502450 */
/* ADDRESS: GOLDDETL 0x004eda90 */
int gm_CalcTownSlotTargetStock(int a, int b)
{
	unsigned short w;
	OBJECT_PROTOTYPE* o;

	w = gm_SeasonTable[a].slots[b].objekt_id;
	o = &((OBJECT_PROTOTYPE*) lpObjektePROT)[w];
	if ((*(char*) &o->kind) == 0x17 || (*(char*) &o->kind) == 0x25) {
		return 0;
	}
	if (a == 0) {
		return (gm_CityPopulation * gm_SeasonTable[0].slots[b].unk_08 * dbl_0_0025 + 0.5);
	}
	return (gm_SeasonTable[a].unk_00 * gm_SeasonTable[a].slots[b].unk_08 * dbl_0_0005);
}
#endif

unsigned char* gm_StartFilteredEntitySearch(int, ...);
unsigned char* gm_FindNextFilteredEntity(void);

/* ADDRESS: GOLDTL 0x005024e0 */
/* ADDRESS: GOLDDETL 0x004edb20 */
/* ADDRESS: GOLDDE 0x004ff950 */
int gm_CalcTownSlotProductionSupply(int a, int b)
{
	char* c;
	int sum;
	int j;
	unsigned char* e;

	sum = 0;
	c = (char*) &gm_SeasonTable[a].slots[b].objekt_id;
	if (c[0x40] == 0) {
		return 0;
	}
	for (j = 0; j < 4; j++) {
		if (c[0x40 + j * 8] != 0) {
			for (e = gm_StartFilteredEntitySearch(1, 5, *(unsigned char*) (c + 0x40 + j * 8)); e != 0;
				 e = gm_FindNextFilteredEntity()) {
				sum = (sum + *(float*) (c + 0x44 + j * 8));
			}
		}
	}
	sum = (sum * 0.5);
	if (*(float*) (c + 0x24) != flt_0_0) {
		sum = (*(float*) (c + 0x24) / *(float*) (c + 0x20) * sum);
	}
	return sum;
}
