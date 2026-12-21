/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
void gm_AddTime(pos14_7f4c00*, int, int, int);

extern pos14_7f4c00 gm_GameTime;

/* ADDRESS: GOLD 0x00574320 */
/* ADDRESS: GOLDTL 0x0057c860 */
/* ADDRESS: GOLDDETL 0x00562690 */
/* ADDRESS: GOLDDE 0x00574060 */
void he_ScheduleZigeunerActionExpiry(char* o)
{
	*(int*) (o + 0x70) = -1;
	*(pos14_7f4c00*) (o + 0x44) = gm_GameTime;
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 0x18, 0, 0);
}
