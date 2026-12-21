unsigned short gm_RandomMod(int);

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x00563950 */
/* ADDRESS: GOLDDE 0x00575320 */
void he_InitEvent0a4(char* o)
{
	*(pos14_7f4c00*) (o + 0x44) = gm_GameTime;
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	*(int*) (o + 0x70) = 0;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), gm_RandomMod(0x20), 0, 0);
}
