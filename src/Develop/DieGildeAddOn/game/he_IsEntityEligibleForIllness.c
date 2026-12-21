#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDETL 0x0053d1e0 */
/* ADDRESS: GOLDDE 0x0054eb80 */
int he_IsEntityEligibleForIllness(unsigned short* e)
{
	if (*e == 0xffff) {
		return 0;
	}
	if (((char*) e)[8] == 0) {
		return 0;
	}
	if (((unsigned char*) e)[2] >= 10) {
		return 0;
	}
	if (gm_IsEntityHomeInLocalShard(e)) {
		return 1;
	}
	return gm_IsLocalSimEntity((char*) e) != 0;
}
