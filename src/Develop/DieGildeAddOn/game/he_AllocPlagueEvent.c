#include "Develop/DieGildeAddOn/game/he_action_record.h"
int cm_SendSetHE(int, char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

char* he_StartHandlungSearch(int, int, int, ...);
char* he_fn_Handlung(void);

/* ADDRESS: GOLDDETL 0x005385d0 */
/* ADDRESS: GOLDDE 0x00549f70 */
void he_AllocPlagueEvent(char* o)
{
	char* p;

	if (o[0x78] & 4) {
		return;
	}
	for (p = he_StartHandlungSearch(1, 0, 0x59); p != 0; p = he_fn_Handlung()) {
		if (p != o) {
			*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(-1, o);
			return;
		}
	}
	((HE_ACTION_RECORD*) o)->action_state = 5;
	*(pos14_7f4c00*) (o + 0x52) = *(pos14_7f4c00*) (o + 0x44);
	((HE_ACTION_RECORD*) o)->pending_command_id = -1;
	cm_SendSetHE(5, o);
}
