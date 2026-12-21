#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
int cm_SendSetHE(int, char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void gm_TryRecordCrime(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x00561ae0 */
/* ADDRESS: GOLDDE 0x005734b0 */
void he_StartAction0x9d(char* o)
{
	ENTITY_SLOT* x;
	int id;

	((HE_ACTION_RECORD*) o)->action_state = 0;
	if (o[0x78] & 4) {
		return;
	}
	*(pos14_7f4c00*) (o + 0x44) = gm_GameTime;
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	x = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->f_b0);
	if (x == 0) {
		((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(-1, o);
		return;
	}
	if (x->current_building.p != 0) {
		id = *(int*) (x->current_building.p + 1);
	}
	else {
		id = -1;
	}
	gm_TryRecordCrime(0x1c, 1, ((HE_ACTION_RECORD*) o)->owner, x->entity_id.s32, id);
	((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(0, o);
}
