#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(pos14_7f4c00*, int, int, int);
unsigned short gm_RandomMod(int);

/* ADDRESS: GOLD 0x0055e9d0 */
/* ADDRESS: GOLDDE 0x00561470 */
void he_StartCaptiveReleaseOffer(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 1, gm_RandomMod(0x1e) - 0x14, 0);
}
