#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void he_FreeAction(char*);
void cm_RequestChangeBits(int, int, int, int, int);
void cm_RequestCopyEntityData(int, int, int, int);
void gm_AddTime(void*, int, int, int);
int cm_SendSetHE(int, char*);
int cm_GetCommandStatus(int);
void io_FormatTextBuffer(char*, int, ...);
void he_RegisterApEvent(int, char*, int, int);

/* ADDRESS: GOLD 0x0054eae0 */
/* ADDRESS: GOLDTL 0x00556b40 */
/* ADDRESS: GOLDDETL 0x0053cef0 */
/* ADDRESS: GOLDDE 0x0054e890 */
void he_RunAction0x6f(char* e)
{
	char buf[0x200];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	int r;

	a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
	b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
	if (((HE_ACTION_RECORD*) e)->action_state == -1) {
		he_FreeAction(e);
		return;
	}
	if (((HE_ACTION_RECORD*) e)->action_state == -2) {
		if ((e[0x78] & 4) != 0) {
			he_FreeAction(e);
			return;
		}
		if (a != 0) {
			cm_RequestChangeBits(a->entity_id.s32, 0x1c8, 4, 0, 0x800000);
			if (b != 0) {
				cm_RequestCopyEntityData(
					b->entity_id.s32,
					a->entity_id.s32,
					(-8 - ((HE_ACTION_RECORD*) e)->f_b4.s32) * 5,
					1
				);
			}
		}
		he_FreeAction(e);
		return;
	}
	if ((e[0x78] & 4) != 0) {
		return;
	}
	if (a == 0) {
		gm_AddTime(e + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
		return;
	}
	if (((HE_ACTION_RECORD*) e)->action_state == 2) {
		r = cm_GetCommandStatus(((HE_ACTION_RECORD*) e)->pending_command_id);
		if (r == 0) {
			return;
		}
		if (r == 1) {
			gm_AddTime(e + 0x52, 0, 2, 0);
			cm_SendSetHE(0, e);
			return;
		}
		if (r == 2) {
			gm_AddTime(e + 0x52, 0, 2, 0);
			cm_SendSetHE(-1, e);
		}
		return;
	}
	if (b != 0 && b->health.c != 0) {
		if (((HE_ACTION_RECORD*) e)->action_state == 1) {
			cm_RequestChangeBits(a->entity_id.s32, 0x1c8, 4, 0, 0x800000);
			cm_RequestCopyEntityData(
				b->entity_id.s32,
				a->entity_id.s32,
				(-2 - ((HE_ACTION_RECORD*) e)->f_b4.s32) * 5,
				1
			);
			gm_AddTime(e + 0x52, 0, 2, 0);
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			return;
		}
		if (((HE_ACTION_RECORD*) e)->action_state == 3) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			cm_SendSetHE(0, e);
			return;
		}
		if (a->gender.c == 1) {
			io_FormatTextBuffer(buf, 0xb4, a->entity_index.u16);
		}
		else {
			io_FormatTextBuffer(buf, 0xb5, a->entity_index.u16);
		}
		he_RegisterApEvent(((HE_ACTION_RECORD*) e)->house, buf, -((HE_ACTION_RECORD*) e)->f_b8, 0);
		(((HE_ACTION_RECORD*) e)->f_b4.s32)++;
		gm_AddTime(e + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, e);
		return;
	}
	cm_RequestChangeBits(a->entity_id.s32, 0x1c8, 4, 0, 0x800000);
	gm_AddTime(e + 0x52, 0, 2, 0);
	((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
}
