#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* gm_LookupEntityRecordById(int id);
void gm_AddTime(pos14_7f4c00*, int, int, int);
char* he_StartHandlungSearch(int, int, int);
char* he_fn_Handlung(void);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);
int cm_RequestUpdateStraftatState(int, int, int, int);
int cm_SendSetHE(int, char*);

/* ADDRESS: GOLD 0x00542ba0 */
/* ADDRESS: GOLDTL 0x0054aa70 */
/* ADDRESS: GOLDDETL 0x00530f50 */
/* ADDRESS: GOLDDE 0x00542960 */
void he_StartCourtTrial(char* action)
{
	ENTITY_SLOT* accused;
	char buf[0x100];
	ENTITY_SLOT* accuser;
	char* existing;
	pos14_7f4c00* stamp;

	accused = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	accuser = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	stamp = (pos14_7f4c00*) (action + 0xc5);
	*stamp = gm_GameTime;
	gm_AddTime(stamp, 0x18, 0, 0);
	*(short*) (action + 0xc9) = 0xa;
	*(int*) (action + 0xcb) = 0;
	*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
	if ((action[0x78] & 2) == 0) {
		return;
	}
	for (existing = he_StartHandlungSearch(1, 0, 0x2c); existing != 0; existing = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) existing)->serial == ((HE_ACTION_RECORD*) action)->serial) {
			continue;
		}
		if (existing[0xc4] != action[0xc4]) {
			continue;
		}
		if (((HE_ACTION_RECORD*) existing)->f_ac.s32 == ((HE_ACTION_RECORD*) action)->f_ac.s32) {
			io_FormatTextBuffer(buf, 0x1bbe, accuser->entity_index.u16, accused->entity_index.u16);
			he_PostEntityMessage(accuser->entity_id.s32, accuser->entity_id.s32, buf, 0, 0x5f5, 0);
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
			return;
		}
		if (*(int*) (action + 0xc5) > *(int*) (existing + 0xc5)) {
			continue;
		}
		*stamp = *(pos14_7f4c00*) (existing + 0xc5);
		gm_AddTime(stamp, 0x18, 0, 0);
		*(short*) (action + 0xc9) = 0xa;
		*(int*) (action + 0xcb) = 0;
	}
	((HE_ACTION_RECORD*) action)->f_d4 = cm_RequestUpdateStraftatState(
		((HE_ACTION_RECORD*) action)->f_ac.s32,
		((HE_ACTION_RECORD*) action)->f_b0,
		((HE_ACTION_RECORD*) action)->serial,
		1
	);
	((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(0, action);
}
