/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
void gm_AddTime(pos14_7f4c00*, int, int, int);

extern pos14_7f4c00 gm_GameTime;

/* ADDRESS: GOLD 0x00549140 */
/* ADDRESS: GOLDTL 0x00551160 */
/* ADDRESS: GOLDDETL 0x00537550 */
/* ADDRESS: GOLDDE 0x00548ef0 */
void he_ScheduleDelayedAction(char* o)
{
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 0x60, 0, 0);
}
