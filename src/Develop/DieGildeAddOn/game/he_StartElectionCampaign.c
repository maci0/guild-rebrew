#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(void* clock, int arg2, int arg3, int arg4);
int gm_RandomMod(int range);

/* ADDRESS: GOLD 0x00541cc0 */
/* ADDRESS: GOLDTL 0x00549b90 */
/* ADDRESS: GOLDDETL 0x00530070 */
/* ADDRESS: GOLDDE 0x00541a80 */
void he_StartElectionCampaign(char* p)
{
	if (((HE_ACTION_RECORD*) p)->flags.u8 & 4) {
		return;
	}
	*(pos14_7f4c00*) (p + 0x52) = gm_GameTime;
	gm_AddTime(p + 0x52, 1, 0, 0);
	*(pos14_7f4c00*) (p + 0xb0) = gm_GameTime;
	gm_AddTime(p + 0xb0, 0x18, 0, 0);
	*(int*) (p + 0xb6) = 0;
	((HE_ACTION_RECORD*) p)->f_b4.s16 = (gm_RandomMod(4) + 0x13);
	((HE_ACTION_RECORD*) p)->f_c0 = 1;
	((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(0, (unsigned char*) p);
}
