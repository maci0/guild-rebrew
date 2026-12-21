#include "Develop/DieGildeAddOn/game/he_action_record.h"
int cm_SendSetHE(int, char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x005397d0 */
/* ADDRESS: GOLDDE 0x0054b170 */
void he_InitSchutzgeld(char* o)
{
	((HE_ACTION_RECORD*) o)->pending_command_id = -1;
	if ((o[0x78] & 4) == 0) {
		((HE_ACTION_RECORD*) o)->f_b8 = -1;
		*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) o)->action_state = 1;
		((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(1, o);
	}
}
