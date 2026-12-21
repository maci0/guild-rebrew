#include "Develop/DieGildeAddOn/game/game_data.h"
/* ADDRESS: GOLDTL 0x0042a070 */
/* ADDRESS: GOLDDETL 0x00424a00 */
/* ADDRESS: GOLDDE 0x0042b710 */
void evt_ResetCurrentContextId(void)
{
	evt_ActiveContextId = -1;
}
