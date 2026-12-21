/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

HE_ACTION_RECORD* he_StartHandlungSearch(int, ...);
HE_ACTION_RECORD* he_fn_Handlung(void);
void io_FormatTextBuffer(char*, int, ...);
int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
int cm_SendSetHE(int, char*);
void he_FreeAction(char*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void gm_ModifyHealth(int, int);

/* ADDRESS: GOLDDETL 0x0055e250 */
/* ADDRESS: GOLDDE 0x0056fc50 */
void he_StartAction0x88(char* u)
{
	char text[0x400];
	HE_ACTION_RECORD* o;

	if (u[0x78] & 4) {
		return;
	}
	for (o = he_StartHandlungSearch(1, 0, 0x88); o != 0; o = he_fn_Handlung()) {
		if (((char*) o) != u && o->house == ((HE_ACTION_RECORD*) u)->house &&
			o->f_b0 == ((HE_ACTION_RECORD*) u)->f_b0) {
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
			io_FormatTextBuffer(text, 0x4096, ((HE_ACTION_RECORD*) u)->f_b0);
			he_PostEntityMessage(
				(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house])->entity_id,
				-1,
				text,
				0,
				0x5fa,
				0
			);
			return;
		}
	}
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
	if (((HE_ACTION_RECORD*) u)->f_b4.s32 == -1) {
		((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
		return;
	}
	((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(0, u);
	gm_ModifyHealth(
		(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house])->entity_id,
		-((HE_ACTION_RECORD*) u)->f_b8
	);
}
