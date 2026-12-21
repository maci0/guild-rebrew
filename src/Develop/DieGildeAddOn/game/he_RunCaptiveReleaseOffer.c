#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char gm_GameTime[];
extern char str_Berufe_Messagebox_Meisterpruefung[];
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_CompareGameTime(void* first_time, int second_time);
void d2_CreateActionPopupSlot(int, int, int, int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_CloseActionPopup(int);
void he_FreeAction(int);
void io_FormatTextBuffer(char*, int, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);
void cm_RequestCopyEntityData(int, int, int, int);
/* ADDRESS: GOLD 0x0055ea20 */
/* ADDRESS: GOLDDE 0x0055e730 */
void he_RunCaptiveReleaseOffer(int action)
{
	char buf[256];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	int entityId;

	int state;
	int selection;

	a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	if (!a || !b) {
		he_FreeAction(action);
		return;
	}
	if (b->entity_state.c != 6 && b->entity_state.c != 7) {
		if (gm_CompareGameTime((char*) action + 0x52, (int) &gm_GameTime) > 0) {
			return;
		}
		((HE_ACTION_RECORD*) action)->action_state = 2;
	}
	state = ((HE_ACTION_RECORD*) action)->action_state;
	switch (state) {
	case 0:
		d2_CreateActionPopupSlot(action, 0, 0, (int) &str_Berufe_Messagebox_Meisterpruefung, 0x5ec);
		d2_SetForm(*(int*) (*(int*) (action + 0x74) + 8), 0);
		entityId = a->entity_index.u16;
		io_AppendText((char*) (0x19b2), entityId, ((HE_ACTION_RECORD*) action)->f_b4.s32, entityId, entityId);
		((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
		return;
	case 1:
		if (he_ActivePromptActorId != *(int*) (*(int*) (action + 0x74) + 8)) {
			return;
		}
		selection = *&d2_DialogButtonAction;
		if (selection == -1) {
			return;
		}
		if (selection == 0) {
			io_FormatTextBuffer(buf, 0x19b3, b->entity_index.u16);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, 0);
			cm_SendBlockCharacter(a->entity_id.s32, -(unsigned int) a->f_1b1.u8, 0);
		}
		else if (selection == 1) {
			io_FormatTextBuffer(buf, 0x19b4, b->entity_index.u16, ((HE_ACTION_RECORD*) action)->f_b4.s32);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, 0);
		}
		d2_CloseActionPopup(action);
		he_FreeAction(action);
		return;
	case -1:
	case -2:
		d2_CloseActionPopup(action);
		he_FreeAction(action);
		return;
	case 2:

		if (gm_RollFavorRatioCheck(
				a->entity_index.u16,
				b->entity_index.u16,
				((HE_ACTION_RECORD*) action)->f_b4.s32,
				a->f_1b1.u8 * 16000
			)) {
			io_FormatTextBuffer(buf, 0x19b3, b->entity_index.u16);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, 0);
			cm_SendBlockCharacter(a->entity_id.s32, -(unsigned int) a->f_1b1.u8, 0);
		}
		else {
			io_FormatTextBuffer(buf, 0x19b4, b->entity_index.u16, ((HE_ACTION_RECORD*) action)->f_b4.s32);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, 0);
			cm_RequestCopyEntityData(a->entity_id.s32, b->entity_id.s32, 10, 1);
		}
		he_FreeAction(action);
		return;
	}
	return;
}
#else
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char gm_GameTime[];
extern char str_Berufe_Messagebox_Meisterpruefung[];
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_CompareGameTime(void* first_time, int second_time);
void d2_CreateActionPopupSlot(int, int, int, int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_CloseActionPopup(int);
void he_FreeAction(int);
void io_FormatTextBuffer(char*, int, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);
void cm_RequestCopyEntityData(int, int, int, int);

/* ADDRESS: GOLD 0x0055ea20 */
/* ADDRESS: GOLDTL 0x00566d00 */
/* ADDRESS: GOLDDETL 0x0054cd40 */
void he_RunCaptiveReleaseOffer(int action)
{
	char buf[256];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	int entityId;

	int state;
	int selection;

	a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	if (!a || !b) {
		he_FreeAction(action);
		return;
	}
	if (b->entity_state.c != 6 && b->entity_state.c != 7) {
		if (gm_CompareGameTime((char*) action + 0x52, (int) &gm_GameTime) > 0) {
			return;
		}
		((HE_ACTION_RECORD*) action)->action_state = 2;
	}
	state = ((HE_ACTION_RECORD*) action)->action_state;
	switch (state) {
	case 0:
		d2_CreateActionPopupSlot(action, 0, 0, (int) &str_Berufe_Messagebox_Meisterpruefung, 0x5ec);
		d2_SetForm(*(int*) (*(int*) (action + 0x74) + 8), 0);
		entityId = a->entity_index.u16;
		io_AppendText((char*) (0x19b2), entityId, ((HE_ACTION_RECORD*) action)->f_b4.s32, entityId, entityId);
		((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
		return;
	case 1:
		if (he_ActivePromptActorId != *(int*) (*(int*) (action + 0x74) + 8)) {
			return;
		}
		selection = *&d2_DialogButtonAction;
		if (selection == -1) {
			return;
		}
#if defined(REBREW_GOLD)
		if (selection == 0) {
#else
		if (selection == 2) {
#endif
			io_FormatTextBuffer(buf, 0x19b3, b->entity_index.u16);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, 0);
			cm_SendBlockCharacter(a->entity_id.s32, -(unsigned int) a->f_1b1.u8, 0);
		}
		else if (selection == 1) {
			io_FormatTextBuffer(buf, 0x19b4, b->entity_index.u16, ((HE_ACTION_RECORD*) action)->f_b4.s32);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, 0);
		}
		d2_CloseActionPopup(action);
		he_FreeAction(action);
		return;
	case -1:
	case -2:
		d2_CloseActionPopup(action);
		he_FreeAction(action);
		return;
	case 2:

		if (gm_RollFavorRatioCheck(
				a->entity_index.u16,
				b->entity_index.u16,
				((HE_ACTION_RECORD*) action)->f_b4.s32,
				a->f_1b1.u8 * 16000
			)) {
			io_FormatTextBuffer(buf, 0x19b3, b->entity_index.u16);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, 0);
			cm_SendBlockCharacter(a->entity_id.s32, -(unsigned int) a->f_1b1.u8, 0);
		}
		else {
			io_FormatTextBuffer(buf, 0x19b4, b->entity_index.u16, ((HE_ACTION_RECORD*) action)->f_b4.s32);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, 0);
			cm_RequestCopyEntityData(a->entity_id.s32, b->entity_id.s32, 10, 1);
		}
		he_FreeAction(action);
		return;
	}
	return;
}
#endif
