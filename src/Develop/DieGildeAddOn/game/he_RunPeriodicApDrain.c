#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/Units/vfs/txt_text_ids.h"

void he_FreeAction(char*);
void he_RegisterApEvent(int, char*, int, int);
void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLD 0x005492d0 */
/* ADDRESS: GOLDTL 0x00551330 */
/* ADDRESS: GOLDDETL 0x005376e0 */
/* ADDRESS: GOLDDE 0x00549080 */
void he_RunPeriodicApDrain(char* e)
{
	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case -2:
	case -1:
		he_FreeAction(e);
		break;
	case 0:
		he_RegisterApEvent(
			((HE_ACTION_RECORD*) e)->house,
			txt_TextEntries[8400],
			-((HE_ACTION_RECORD*) e)->f_ac.s32,
			0
		);
		if (--((HE_ACTION_RECORD*) e)->f_b0 == 0) {
			he_FreeAction(e);
			break;
		}
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0x18, 0, 0);
		break;
	}
}
