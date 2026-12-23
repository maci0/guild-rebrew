#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
char* gm_LookupEntityRecordById(int);
int he_HasNoActiveAction0x9a(int, char*);
void gm_AddTime(void*, int, int, int);

/* ADDRESS: GOLDTL 0x005776a0 */
/* ADDRESS: GOLDDETL 0x0055d5d0 */
/* ADDRESS: GOLD 0x0056f260 */
/* ADDRESS: GOLDDE 0x0056efc0 */
int he_StartAction0x9a(unsigned char* e)
{
	int r;

	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	if (he_HasNoActiveAction0x9a(
			((HE_ACTION_RECORD*) e)->f_ac.s32,
			gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0)
		) != 0) {
		gm_AddTime(e + 0x52, 0x18, 0, 0);
		cm_SendSetHE(0, e);
	}
	r = cm_SendSetHE(-1, e);
	((HE_ACTION_RECORD*) e)->pending_command_id = r;
	return r;
}
