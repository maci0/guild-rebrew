unsigned short gm_RandomMod(int);

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x00562550 */
/* ADDRESS: GOLDDE 0x00573f20 */
void he_InitEvent09e(char* o)
{
	*(int*) (o + 0x70) = 0;
	*(pos14_7f4c00*) (o + 0x44) = gm_GameTime;
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 0x18, 0, 0);
	*(short*) (o + 0x56) = 6;
	*(int*) (o + 0x58) = gm_RandomMod(0x10) + 5;
}
