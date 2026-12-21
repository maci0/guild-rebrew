/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
#endif

int gm_MapBuildingCatToGuildSlot(int);

/* ADDRESS: GOLDDETL 0x00576090 */
/* ADDRESS: GOLDDE 0x00587b70 */
int gm_GetBuildingUiFlags(unsigned short* who, unsigned char* p, short* cmd)
{
	unsigned char* t;
	int lvl;
	int flags;
	int i;

	t = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*p];
	lvl = gm_CheckStatLevel(*who, gm_MapBuildingCatToGuildSlot((((BUILDING_PROTOTYPE*) t)->category)));
	flags = 0x81;
	if (*(unsigned short*) (p + 0x25) == *who) {
		flags |= 0x103c;
	}
	if (cmd != 0 && (*cmd == 0x211 || *cmd == 0x205)) {
		flags &= ~1;
	}
	if (*(unsigned short*) (p + 0x27) == *who) {
		flags |= 0x4461;
		for (i = 0; i < 6; i++) {
			if (((BUILDING_PROTOTYPE*) t)->worker_kind[i] == 0) {
				break;
			}
			if (lvl == ((BUILDING_PROTOTYPE*) t)->worker_kind[i]) {
				flags |= 0x2200;
				break;
			}
		}
	}
	if (cmd != 0 && *cmd == 0x21b) {
		flags |= 0x5000;
	}
	if (gm_AllEntitiesControllable != 0) {
		flags = -1;
	}
	return flags;
}
