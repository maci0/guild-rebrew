unsigned short gm_RandomMod(int);

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */

void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x00558710 */
/* ADDRESS: GOLDDE 0x0056a100 */
void he_StartSuchen(char* o)
{
	*(pos14_7f4c00*) (o + 0x52) = *(pos14_7f4c00*) (o + 0x44);
	*(pos14_7f4c00*) (o + 0x60) = *(pos14_7f4c00*) (o + 0x44);
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 4, gm_RandomMod(0x3c), 0);
}
