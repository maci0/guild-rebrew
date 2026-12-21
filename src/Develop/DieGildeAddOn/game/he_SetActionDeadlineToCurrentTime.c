#include "Develop/DieGildeAddOn/game/game_data.h"
extern int gm_GameTimeHour;
/* ADDRESS: GOLD 0x0055ce60 */
/* he_SetActionDeadlineToCurrentTime: copy 0x770ae0 block into a+0x52. */

/* ADDRESS: GOLDDE 0x00541a50 */
void he_SetActionDeadlineToCurrentTime(char* a)
{
	a += 0x52;
	*(int*) a = gm_CurrentYear;
	*(int*) (a + 4) = gm_GameTimeHour;
	*(int*) (a + 8) = gm_GameTimeSliceDword;
	*(short*) (a + 0xc) = gm_GameTimeTailWord;
}
