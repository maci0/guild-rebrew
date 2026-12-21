/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLD 0x0056d070 */
/* ADDRESS: GOLDTL 0x00575470 */
/* ADDRESS: GOLDDETL 0x0055b3d0 */
/* ADDRESS: GOLDDE 0x0056cdd0 */
void he_StartMissionCheck(char* o)
{
	*(pos14_7f4c00*) (o + 0x52) = *(pos14_7f4c00*) (o + 0x44);
	*(int*) (o + 0x70) = 0;
	*(pos14_7f4c00*) (o + 0x60) = *(pos14_7f4c00*) (o + 0x44);
	*(int*) (o + 0xac) = -1;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 0xa, 0);
}
