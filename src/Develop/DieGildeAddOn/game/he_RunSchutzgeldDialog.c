#include "Develop/DieGildeAddOn/game/building_record.h"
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

extern short gm_GameTimeTailWord;
extern int g_100f884;
extern int d2_DialogButtonAction;
extern int nt_ClientSocket;

int __cdecl he_StartHandlungSearch(int, ...);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
void __cdecl d2_CloseActionPopup(int a);
void __cdecl he_FreeAction(int a);
int __cdecl gm_CompareGameTime(void* sel, int* out);
void __cdecl d2_CreateActionPopupSlot(int a, int b, int c, char* caption, int d);
int __cdecl main_GetLanguage(void);
int __cdecl gm_AddTime(int* sel, int a, int b, int c);
void __cdecl cm_SendSetHE(int a, int b);
void __cdecl cm_RequestChangeBits(int a, int b, int c, int d, int e);
void __cdecl d3snd_QueueSound(int a, int b, char* name, int c, int d);

/* ADDRESS: GOLDTL 0x00553110 */
/* ADDRESS: GOLDDE 0x005394c0 */
void __cdecl he_RunSchutzgeldDialog(int dlg, int a1, int a2)
{
	BUILDING_RECORD* msg;
	int actor;
	int n;

	msg = 0;
	actor = he_StartHandlungSearch(1, 1, *(int*) (dlg + 0xac));
	if (actor != 0)
		msg = gm_StartFilteredEntitySearch(1, 1, *(int*) (actor + 0xb0));
	if (*(int*) (dlg + 0x70) == -2 || *(int*) (dlg + 0x70) == -1
	    || actor == 0 || msg == 0) {
		if (*(int*) (dlg + 0x74) != 0)
			d2_CloseActionPopup(dlg);
		he_FreeAction(dlg);
	}
	switch (*(int*) (dlg + 0x70)) {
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
		if (g_100f884 != *(int*) (*(int*) (dlg + 0x74) + 8))
			return;
		if (d2_DialogButtonAction == -1)
			return;
		t = *(Pos14*) &gm_GameTime;
		if (nt_ClientSocket == -1) {
			t.b0 = 6;
			t.b1c0 = 0;
		}
		if (d2_DialogButtonAction == 2) {
			*(int*) (dlg + 0x70) = 3;
			*(Pos14*) (actor + 0x52) = t;
			*(int*) (actor + 0xb8) = 1;
			cm_SendSetHE(3, actor);
			cm_RequestChangeBits(msg->entity_id.s32, 0x5a, 2, 0x100, 0);
			cm_RequestTransferCurrencyNoKill(
			    *(int*) (*(unsigned short*) (actor + 8) * 0x21c
			    + (int) &gm_EntityIdField),
			    *(int*) (msg->slot_index.u16 * 0x21c
			    + (int) &gm_EntityIdField), 0, *(int*) (actor + 0xb4));
			if (*(int*) (actor + 0xbc) != -1) {
				msg = gm_StartFilteredEntitySearch(1, 1, *(int*) (actor + 0xbc));
				msg->f_4d = msg->f_4d
				    + *(int*) (actor + 0xb4);
			}
		} else if (d2_DialogButtonAction == 1) {
			*(int*) (dlg + 0x70) = 3;
			*(Pos14*) (actor + 0x52) = t;
			*(int*) (actor + 0xb8) = 0;
			cm_SendSetHE(3, actor);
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
		io_AppendText((void*) 0x1a8c,
		    (void*) (unsigned int) *(unsigned short*) (actor + 8),
		    (void*) *(int*) (actor + 0xb4), (void*) msg);
		break;
	case 1:
		io_AppendText((void*) 0x1a8c,
		    (void*) (unsigned int) *(unsigned short*) (actor + 8),
		    (void*) msg, (void*) *(int*) (actor + 0xb4));
		break;
	}
	*(Pos14*) (dlg + 0x44) = *(Pos14*) &gm_GameTime;
	*(Pos14*) (dlg + 0x52) = *(Pos14*) &gm_GameTime;
	gm_AddTime((int*) (dlg + 0x52), 3, 0, 0);
	d3snd_QueueSound(-7, 0, "_NACHRICHTEN_HS_34", 0, 0);
	*(int*) (dlg + 0x70) = *(int*) (dlg + 0x70) + 1;
}
