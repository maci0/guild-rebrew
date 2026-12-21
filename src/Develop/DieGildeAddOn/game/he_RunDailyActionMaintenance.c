/* he_RunDailyActionMaintenance -- run the six subsystem resets, then the final pass. */

#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x00541240 */
/* ADDRESS: GOLDTL 0x005490a0 */
/* ADDRESS: GOLDDETL 0x0052f600 */
/* ADDRESS: GOLDDE 0x00540fe0 */
void he_RunDailyActionMaintenance(void)
{
	he_EnsureCityBuilding0x2bActions();
	he_EnsureCityAction0x86And0xa2();
	he_TriggerLeaseOffer();
	he_ClearDunkleEcke();
	he_PruneStammtischSeats();
	gm_RolloverBuilding0x16Stats();
	he_EnsureAhmAction0x98();
}
