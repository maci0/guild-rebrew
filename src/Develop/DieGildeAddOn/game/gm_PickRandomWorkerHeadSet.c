/* clang-format off */
#include "Develop/DieGildeAddOn/game/head_set.h"
/* clang-format on */

/* SIZE 0x44 */

unsigned short gm_RandomMod(unsigned short n);

HEAD_SET* gm_PickRandomWorkerHeadSet(void)
{
	switch (gm_RandomMod(4)) {
	case 0:
		return &gm_WorkerMaleHeadSets[gm_RandomMod(0x19)];
	case 1:
		return &gm_WorkerFemaleHeadSets[gm_RandomMod(5)];
	case 2:
		return &gm_MaleHeadSets[gm_RandomMod(0x46)];
	case 3:
		return &gm_FemaleHeadSets[gm_RandomMod(0x46)];
	}
	return 0;
}
unsigned char _dpad_693224[4] = {
	0x00,
	0x00,
	0x00,
	0x00,
};
