


#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_6995bc[];

/* ADDRESS: GOLDDE 0x004f6780 */
int gm_AmountToUnits(int a, unsigned char k)
{
	return ((float) a / g_6995bc[*(unsigned short*) (gm_TownRegionTable + k * 0x2f4)] + 0.5);
}
