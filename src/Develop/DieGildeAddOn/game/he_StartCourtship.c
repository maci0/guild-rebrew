#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestChangeAttribute(void);
int cm_SendSetHE(int, char*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);

/* ADDRESS: GOLDTL 0x0054c800 */
/* ADDRESS: GOLDDETL 0x00532ca0 */
/* ADDRESS: GOLDDE 0x00544630 */
/* ADDRESS: GOLD 0x00544880 */
void he_StartCourtship(char* e)
{
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	HE_ACTION_RECORD* f;

	((HE_ACTION_RECORD*) e)->action_state = 0;
	if ((e[0x78] & 2) == 0) {
		return;
	}
	a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
	b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
	if (a == 0 || b == 0 || a->gender.c == b->gender.c) {
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
		return;
	}
	if (a->spouse_entity_id != -1) {
		int v = -1;

		cm_BeginPacketFieldDelta((char*) a, a->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, &v);
		cm_RequestChangeAttribute();
	}
	if (b->spouse_entity_id != -1) {
		int v = -1;

		cm_BeginPacketFieldDelta((char*) b, b->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, &v);
		cm_RequestChangeAttribute();
	}
	f = he_StartHandlungSearch(1, 0, 0x41);
	for (; f != 0; f = he_fn_Handlung()) {
		if (f->f_b0 == a->entity_id.s32) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			return;
		}
	}
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0x18, 0, 0);
	((HE_ACTION_RECORD*) e)->f_58 = 0;
	((HE_ACTION_RECORD*) e)->action_state = 0;
	e[0xb8] = 0;
	((HE_ACTION_RECORD*) e)->f_56.s16 = 8;
	e[0xb9] = gm_CalcWerbungSteps(((HE_ACTION_RECORD*) e)->f_ac.s32, ((HE_ACTION_RECORD*) e)->f_b0);
	e[0xba] = 0;
	he_RollTripletEventScores(e, (unsigned short*) a, (unsigned short*) b);
	e[0xbb] = 0;
	((HE_ACTION_RECORD*) e)->pending_command_id = -1;
	cm_SendSetHE(0, e);
}
