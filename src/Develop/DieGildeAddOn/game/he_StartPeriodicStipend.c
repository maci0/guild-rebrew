#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLD 0x005491f0 */
/* ADDRESS: GOLDDETL 0x00537600 */
/* ADDRESS: GOLDDE 0x00549040 */
void he_StartPeriodicStipend(char* u)
{
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 5, 0);
}
