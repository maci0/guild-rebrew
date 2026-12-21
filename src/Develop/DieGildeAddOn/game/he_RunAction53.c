/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	unsigned char level;
	char pad9[0x213];
};

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/entity_record.h"

char* gm_LookupEntityRecordById(int);
int cm_GetCommandStatus(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int cm_SendSetHE(int, char*);
int gm_HasActiveSpecialObject(char*, int);
#include "Develop/DieGildeAddOn/game/spiel.h"
void cm_RequestCopyEntityData(int, int, int, int);
int gm_CompareGameTime(char* first_time, pos14_7f4c00* second_time);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x005329a0 */
/* ADDRESS: GOLDDE 0x00544330 */
void he_RunAction53(char* e)
{
	char* a;
	char* b;
	int mult;
	int i;
	int idx;
	int v;
	float f;

	a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_bc);
	b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->owner);
	mult = 1;
	if (((HE_ACTION_RECORD*) e)->action_state == -1 || ((HE_ACTION_RECORD*) e)->action_state == -2) {
		he_FreeAction(e);
		return;
	}
	if ((e[0x78] & 4) != 0) {
		return;
	}
	if (((HE_ACTION_RECORD*) e)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) e)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) e)->pending_command_id = -1;
	if (a == 0) {
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 1, 0);
		cm_SendSetHE(-1, e);
		return;
	}
	if (b != 0) {
		mult = (gm_HasActiveSpecialObject(b, 0x2c5) != 0) + 1;
	}
	idx = ((HE_ACTION_RECORD*) e)->f_c4.s32;
	i = 0;
	while (((HE_ACTION_RECORD*) e)->f_cc.s32 != 0 && i < 16) {
		if ((((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx].entity_index) != 0xffff &&
			(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx].entity_id) != ((HE_ACTION_RECORD*) e)->f_bc &&
			(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx].entity_type) < 10 &&
			(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx].health) > 0) {
			f = -gm_BlendWeights(
				((HE_ACTION_RECORD*) e)->f_d0.f32,
				gm_GetEntitySkill((char*) ((struct house*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx]), 4)
			);
			v = (int) (f * 10.0f + 1.0f) * mult;
			cm_RequestCopyEntityData(
				((HE_ACTION_RECORD*) e)->f_bc,
				(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx].entity_id),
				v,
				1
			);
		}
		i++;
		((HE_ACTION_RECORD*) e)->f_cc.s32 = ((HE_ACTION_RECORD*) e)->f_cc.s32 - 1;
		idx = (((HE_ACTION_RECORD*) e)->f_c8.s32 + idx) % 768;
	}
	((HE_ACTION_RECORD*) e)->f_c4.s32 = idx;
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	if (gm_CompareGameTime(e + 0xac, &gm_GameTime) == 1) {
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 1, 0, 0);
		return;
	}
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 1, 0);
	((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
}
