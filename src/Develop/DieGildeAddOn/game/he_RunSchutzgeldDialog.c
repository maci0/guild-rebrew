#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/net/net.h"
extern char gm_EntityIdField[];
#include "Develop/Units/d2.v1/client_dialog_helpers.h"

/* Protection money message box. State 0 opens the dialog and seeds the
 * message ids, state 1 waits for the player choice and pushes the answer
 * into the pending message, the cleanup states close the dialog again. */

#pragma pack(push, 2)
typedef struct {
	int a;
	short b0;
	int b1c0;
	short c1;
	short d;
} Pos14;
#pragma pack(pop)

extern int he_ActivePromptActorId;
extern int d2_DialogButtonAction;

HE_ACTION_RECORD* he_StartHandlungSearch(int, ...);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
void d2_CloseActionPopup(int a);
void he_FreeAction(int a);
int gm_CompareGameTime(void* first_time, int* second_time);
void d2_CreateActionPopupSlot(int a, int b, int c, char* caption, int d);
int main_GetLanguage(void);
int gm_AddTime(int* sel, int a, int b, int c);
void cm_SendSetHE(int a, int b);
void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);
void d3snd_QueueSound(int a, int b, char* name, int c, int d);

#if defined(REBREW_GOLD)
#define SCHUTZGELD_ACCEPT_ACTION 0
#else
#define SCHUTZGELD_ACCEPT_ACTION 2
#endif

/* ADDRESS: GOLDTL 0x00553110 */
/* ADDRESS: GOLDDETL 0x005394c0 */
/* ADDRESS: GOLD 0x0054b0b0 */
/* ADDRESS: GOLDDE 0x0054ae60 */
void he_RunSchutzgeldDialog(int dlg, int a1, int a2)
{
	BUILDING_RECORD* msg;
	HE_ACTION_RECORD* actor;
	int n;

	msg = 0;
	actor = he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) dlg)->f_ac.s32);
	if (actor != 0) {
		msg = gm_StartFilteredEntitySearch(1, 1, actor->f_b0);
	}
	if (((HE_ACTION_RECORD*) dlg)->action_state == -2 || ((HE_ACTION_RECORD*) dlg)->action_state == -1 || actor == 0 ||
		msg == 0) {
		if (*(int*) (dlg + 0x74) != 0) {
			d2_CloseActionPopup(dlg);
		}
		he_FreeAction(dlg);
	}
	switch (((HE_ACTION_RECORD*) dlg)->action_state) {
	case 0:
		goto open;
	case 1:
		break;
	default:
		return;
	}
	{
		Pos14 t;

		n = gm_CompareGameTime(&gm_GameTime, (int*) (dlg + 0x52));
		if (n > 0) {
			d2_CloseActionPopup(dlg);
			he_FreeAction(dlg);
			return;
		}
		if (he_ActivePromptActorId != *(int*) (*(int*) (dlg + 0x74) + 8)) {
			return;
		}
		if (d2_DialogButtonAction == -1) {
			return;
		}
		t = *(Pos14*) &gm_GameTime;
		if (nt_ClientSocket == -1) {
			t.b0 = 6;
			t.b1c0 = 0;
		}
		if (d2_DialogButtonAction == SCHUTZGELD_ACCEPT_ACTION) {
			((HE_ACTION_RECORD*) dlg)->action_state = 3;
			*(Pos14*) (((int) actor) + 0x52) = t;
			actor->f_b8 = 1;
			cm_SendSetHE(3, (int) actor);
			cm_RequestChangeBits(msg->entity_id.s32, 0x5a, 2, 0x100, 0);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (actor->house * 0x21c + (int) &gm_EntityIdField),
				*(int*) (msg->slot_index.u16 * 0x21c + (int) &gm_EntityIdField),
				0,
				actor->f_b4.s32
			);
			if (actor->f_bc != -1) {
				msg = gm_StartFilteredEntitySearch(1, 1, actor->f_bc);
				msg->round_activity_value = msg->round_activity_value + actor->f_b4.s32;
			}
		}
		else if (d2_DialogButtonAction == 1) {
			((HE_ACTION_RECORD*) dlg)->action_state = 3;
			*(Pos14*) (((int) actor) + 0x52) = t;
			actor->f_b8 = 0;
			cm_SendSetHE(3, (int) actor);
		}
		d2_CloseActionPopup(dlg);
		he_FreeAction(dlg);
		return;
	}
open:
	d2_CreateActionPopupSlot(dlg, 0, 0, "Berufe\\Messagebox_SCHUTZGELD", 0x5f3);
	if (*(int*) (dlg + 0x74) == 0) {
		he_FreeAction(dlg);
		return;
	}
	d2_SetForm(*(int*) (*(int*) (dlg + 0x74) + 8), 0);
	switch (main_GetLanguage()) {
	case 0:
		io_AppendText((void*) 0x1a8c, (void*) (unsigned int) actor->house, (void*) actor->f_b4.s32, (void*) msg);
		break;
	case 1:
		io_AppendText((void*) 0x1a8c, (void*) (unsigned int) actor->house, (void*) msg, (void*) actor->f_b4.s32);
		break;
	}
	*(Pos14*) (dlg + 0x44) = *(Pos14*) &gm_GameTime;
	*(Pos14*) (dlg + 0x52) = *(Pos14*) &gm_GameTime;
	gm_AddTime((int*) (dlg + 0x52), 3, 0, 0);
	d3snd_QueueSound(-7, 0, "_NACHRICHTEN_HS_34", 0, 0);
	((HE_ACTION_RECORD*) dlg)->action_state = ((HE_ACTION_RECORD*) dlg)->action_state + 1;
}
