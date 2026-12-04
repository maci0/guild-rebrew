#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char g_7f4c00[];
extern char g_6a5a10[];
extern int d2_DialogButtonAction;
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_CompareGameTime(void*, int);
void __cdecl d2_CreateActionPopupSlot(int, int, int, int, int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_CloseActionPopup(int);
void __cdecl he_FreeAction(int);
void __cdecl io_FormatTextBuffer(char*, int, int, ...);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, int);
void __cdecl cm_SendBlockCharacter(int, int, int);
int __cdecl gm_RollFavorRatioCheck(int, int, int, int);
void __cdecl cm_RequestCopyEntityData(int, int, int, int);

/* ADDRESS: GOLDTL 0x00566d00 */
/* ADDRESS: GOLDDE 0x0054cd40 */
void __cdecl he_RunCaptiveReleaseOffer(int action)
{
	char buf[256];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	int entityId;


	int state;
	int selection;

	a = gm_LookupEntityRecordById(*(int*) (action + 0xac));
	b = gm_LookupEntityRecordById(*(int*) (action + 0xb0));
	if (!a || !b) {
		he_FreeAction(action);
		return;
	}
	if (b->entity_state.c != 6 && b->entity_state.c != 7) {
		if (gm_CompareGameTime((char*) action + 0x52, (int) &g_7f4c00) > 0) {
			return;
		}
		*(int*) (action + 0x70) = 2;
	}
	state = *(int*) (action + 0x70);
	switch (state) {
	case 0:
		d2_CreateActionPopupSlot(action, 0, 0, (int) &g_6a5a10, 0x5ec);
		d2_SetForm(*(int*) (*(int*) (action + 0x74) + 8), 0);
		entityId = a->entity_index.u16;
		io_AppendText((char*) (0x19b2), entityId, *(int*) (action + 0xb4), entityId, entityId);
		*(int*) (action + 0x70) = *(int*) (action + 0x70) + 1;
		return;
	case 1:
		if (*(int*) ((int) &d2_DialogButtonAction + 0x6a8) != *(int*) (*(int*) (action + 0x74) + 8)) {
			return;
		}
		selection = *(int*) &d2_DialogButtonAction;
		if (selection == -1) {
			return;
		}
		if (selection == 2) {
			io_FormatTextBuffer(buf, 0x19b3, b->entity_index.u16);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, 0);
			cm_SendBlockCharacter(a->entity_id.s32, -(unsigned int) a->f_1b1.u8, 0);
		} else if (selection == 1) {
			io_FormatTextBuffer(buf, 0x19b4, b->entity_index.u16, *(int*) (action + 0xb4));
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



		if (gm_RollFavorRatioCheck(a->entity_index.u16, b->entity_index.u16, *(int*) (action + 0xb4), a->f_1b1.u8 * 16000)) {
			io_FormatTextBuffer(buf, 0x19b3, b->entity_index.u16);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, 0);
			cm_SendBlockCharacter(a->entity_id.s32, -(unsigned int) a->f_1b1.u8, 0);
		} else {
			io_FormatTextBuffer(buf, 0x19b4, b->entity_index.u16, *(int*) (action + 0xb4));
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, 0);
			cm_RequestCopyEntityData(a->entity_id.s32, b->entity_id.s32, 10, 1);
		}
		he_FreeAction(action);
		return;
	}
	return;
}
