#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

int ai_CollectMatchingBuildings(unsigned short*, int, int, int, float, float, int, int*);
void gm_AddTime(void*, int, int, int);
void he_FreeAction(char*);

/* ADDRESS: GOLDTL 0x00578e10 */
/* ADDRESS: GOLDDETL 0x0055ece0 */
/* ADDRESS: GOLDDE 0x005706e0 */
void he_StartDeathPact(char* action)
{
	int count;
	unsigned short* actor;

	if (((HE_ACTION_RECORD*) action)->flags.u8 & 4) {
		return;
	}
	actor = (unsigned short*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house];
	count = ai_CollectMatchingBuildings(actor, 5, 4, 0, 0.0f, 0.0f, 5, (int*) (action + 0xb4));
	if (count == 0) {
		he_FreeAction(action);
		return;
	}
	if (count < 5) {
		((int*) (action + 0xb4))[count] = 0;
	}
	((HE_ACTION_RECORD*) action)->f_b0 = 0;
	*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
	gm_AddTime(action + 0x52, 0, 1, 0);
	((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(0, (unsigned char*) action);
}
