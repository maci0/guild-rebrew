/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int gm_MapBuildingCatToGuildSlot(int k);
/* clang-format on */

#ifdef REBREW_GOLD
#define VA_507910 ((int) gm_MapBuildingCatToGuildSlot)
#else
#define VA_507910 ((int) gm_MapBuildingCatToGuildSlot)
#endif

/* ADDRESS: GOLD 0x005048e0 */
/* ADDRESS: GOLDTL 0x00507910 */
/* ADDRESS: GOLDDETL 0x004f2ab0 */
/* ADDRESS: GOLDDE 0x005048e0 */
int gm_MapBuildingCatToGuildSlot(int k)
{
	switch (k) {
	case 4:
		return 0xb;
	case 5:
		return 9;
	case 7:
		return 7;
	case 8:
		return 6;
	case 9:
		return 8;
	case 14:
		return 5;
	case 16:
		return 0xc;
	case 18:
		return 1;
	case 19:
		return 0xa;
	case 20:
		return 2;
	case 21:
		return 3;
	case 22:
		return 4;
	case 29:
		return 0xd;
	case 31:
		return 0xe;
	case 32:
		return 0xf;
	}
	return 0;
}

/* SIZE 0x24d */
typedef struct {
	unsigned char type;
	char pad1[0x24c];
} Ent;

/* Lives in this file because it must see gm_MapBuildingCatToGuildSlot above it: msvc6 then
 * knows the callee leaves edx alone and keeps k there across the call. */
/* ADDRESS: GOLD 0x0050cd40 */
/* ADDRESS: GOLDTL 0x005101e0 */
/* ADDRESS: GOLDDETL 0x004faeb0 */
/* ADDRESS: GOLDDE 0x0050cd40 */
float gm_GetHireWage(unsigned char* p, int k, int a, int b)
{
	int c;

	c = gm_MapBuildingCatToGuildSlot(((BUILDING_PROTOTYPE*) lpGebaeudePROT)[k].category);
	if (c != 10 && c != 11 && c != 12) {
		return gm_GetTypeWageBase(p, k, a, b) * 3.0f;
	}
	return gm_GetTypeWageBase(p, k, a, b) * 9.0f;
}
