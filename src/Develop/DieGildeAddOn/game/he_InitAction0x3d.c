/* SIZE 0xe */

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

/* ADDRESS: GOLDDETL 0x0054f740 */
/* ADDRESS: GOLDDE 0x00561130 */
void he_InitAction0x3d(char* action)
{
	*(pos14_7f4c00*) (action + 0x52) = (*&gm_GameTime);
	*(pos14_7f4c00*) (action + 0xb4) = (*&gm_GameTime);
}
