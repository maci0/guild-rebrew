/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);
int cm_SendSetHE(int, char*);
void he_FreeAction(char*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void gm_ModifyHealth(int, int);
void gm_TryRecordCrime(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x0055e730 */
/* ADDRESS: GOLDDE 0x00570130 */
void he_StartHauchDesVerfalls(char* e)
{
	char buf[0x400];
	ENTITY_SLOT* p;
	HE_ACTION_RECORD* o;

	if ((e[0x78] & 4) != 0) {
		return;
	}
	p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
	for (o = he_StartHandlungSearch(1, 0, 0x89); o != 0; o = he_fn_Handlung()) {
		if (((char*) o) != e && o->house == ((HE_ACTION_RECORD*) e)->house &&
			o->f_b0 == ((HE_ACTION_RECORD*) e)->f_b0) {
			if (p != 0) {
				io_FormatTextBuffer(buf, 0x40a2, p->entity_index.u16);
				he_PostEntityMessage(
					(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house])->entity_id,
					-1,
					buf,
					0,
					0x5fa,
					0
				);
			}
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			he_FreeAction(e);
			return;
		}
	}
	if (gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b4.s32) == 0) {
		he_FreeAction(e);
		return;
	}
	((HE_ACTION_RECORD*) e)->f_bc = 0;
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 1, 0);
	gm_ModifyHealth(
		(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house])->entity_id,
		-((HE_ACTION_RECORD*) e)->f_b8
	);
	((HE_ACTION_RECORD*) e)->action_state = 0;
	gm_TryRecordCrime(
		0x1b,
		1,
		(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house])->entity_id,
		p != 0 ? p->entity_id.s32 : -1,
		p != 0 && p->current_building.p != 0 ? *(int*) (p->current_building.p + 1) : -1
	);
}
