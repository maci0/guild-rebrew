#include "Develop/client_types.h"

extern pos14_7f4c00 gm_GameTime;

/* ADDRESS: GOLDTL 0x00570550 */
/* ADDRESS: GOLDDETL 0x00556510 */
/* ADDRESS: GOLDDE 0x00567f00 */
/* ADDRESS: GOLD 0x005681a0 */
void he_StartTradeCartRoutes(char* p)
{
	*(pos14_7f4c00*) (p + 0x52) = gm_GameTime;
	*(int*) (p + 0x84) = -1;
	*(short*) (p + 0x56) = 6;
	*(int*) (p + 0x58) = 0;
}
