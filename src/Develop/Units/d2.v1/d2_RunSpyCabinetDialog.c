#include <string.h>
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
#define d2_Controls g_00f8f080
#endif

typedef struct F8 {
	int mask;
	int b;
} F8;

struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	pos14_7f4c00 when;
	unsigned char code;
	char pad37[0x21];
	int f58;
	int f5c;
	int f60;
	int f64;
	int f68;
	int f6c;
	char pad70[0x88];
};

extern int d2_CurrentWindowId;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
extern int io_RightButtonReleased;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned char g_slot_table[2];
extern char gm_EntityIdField[];

void* __cdecl d2_OpenTargetPicker(void*, char*, int, int);
int __cdecl amt_GetRoleLevel(int);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
void __cdecl d2_InitWindowBounds(int);
void __cdecl d2_SetElementFont(int, int);
int __cdecl d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
void __cdecl d2_SetValueGaugeStepLabels(int, int, ...);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl d2_GetControlValue(int);
int __cdecl d2_CheckActionBlocker(char*, int);
int __cdecl he_HasNoActiveAssassinAction(void*);
void __cdecl gm_ModifyHealth(int, int);
int __cdecl ai_FindEntityInFavorRange(unsigned short*, int, F8, int, float, int*);
int __cdecl cm_SendCopyEntityData(void*);
int __cdecl cm_GetCommandStatus(int);
int __cdecl main_RunFrameLoop(void*, int);
int __cdecl d3snd_PlaySoundEffect(int, int, char*, int);
void __cdecl d2_DestroyForm(int);
void __cdecl d3_EndCameraAndUiMode(void);

/* Builds the stock-trade dialog for the selected building, pumps the dialog
 * message loop and hands the scene back to the shared frame function. */
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x56ff10: addresses read from its body (D18) */
#define ADDR_6A9514 0x6536b8
#define ADDR_1015F4C 0xfbb3ac
#define ADDR_6811B0 0x62b800
#else
#define ADDR_6A9514 0x6a9514
#define ADDR_1015F4C 0x1015f4c
#define ADDR_6811B0 0x6811b0
#endif
/* ADDRESS: GOLDTL 0x0058a250 */
/* ADDRESS: GOLDDE 0x0056ff10 */
void __cdecl d2_RunSpyCabinetDialog(int a0)
{
	int ids[3];
	int q[20];
	struct msg req;
	char* targetEntity;
	int dlg;
	int elem;
	int confirmButton;
	int cancelButton;
	int v16;
	int sel;
	int id;
	int i;
	int n; int cost;
	F8 f; char *linkedObject;

	for (i = 0; i < 20; i++) {
		q[i] = 0;
	}
	for (i = 7; i < 15; i++) {
		q[i] = -1;
	}
	q[0] = 1;
	q[1] = 0x400;
	q[4] = 6;
	targetEntity = (char*) d2_OpenTargetPicker(q, (char*) *(int*) 0x14b5310, 0, 0);
	if (targetEntity == 0) {
		d3_EndCameraAndUiMode();
		return;
	}
	n = amt_GetRoleLevel(*(unsigned char*) (targetEntity + 0x166)) / 3 + 2;
	ids[0] = n + 3;
	ids[1] = n + 5;
	ids[2] = n + 8;
	dlg = d2_LoadForm(0, 0, (char*) ADDR_6A9514);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	elem = d2_ShowTxt(0, 3, (char*) *(int*) 0x14b531c, d2_CurrentWindowId);
	*(int*) (elem * 0x2f4 + (int) d2_Controls + 0x6c) = 1;
	*(int*) (elem * 0x2f4 + (int) d2_Controls + 0x18) = *(int*) (d2_CurrentWindowId * 0x3cc + ADDR_1015F4C);
	d2_SetElementFont(elem, 0x54);
	elem = d2_AddWindowValueGauge(0x57, 0x14, 0xc8, 0, 0x64, 0x7b, 2, d2_CurrentWindowId);
	d2_SetElementValue(elem, 0, 2, 0, 1);
	d2_SetValueGaugeStepLabels(elem, 3, *(int*) 0x14b5320, *(int*) 0x14b5324, *(int*) 0x14b5328);
	d2_SetForm(dlg, 3);
	v16 = io_AppendText((char*) (0x4003));
	confirmButton = d2_GetWindowListItem(dlg, 3, v16);
	cancelButton = d2_GetWindowListItem(dlg, 3, v16 + 1);
	d2_DialogButtonAction = -1;
	do {
		sel = d2_GetControlValue(elem);
		v16 = sel;
		d2_SetForm(dlg, 1);
		io_AppendText((char*) (ADDR_6811B0));
		io_AppendText((char*) (0x3ffd), 0x3ffb, *(unsigned short*) targetEntity, n);
		cost = ids[sel]; io_AppendText((char*) (0x3ffe), cost);
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		} else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == confirmButton) {
				if (d2_CheckActionBlocker(g_slot_table + gm_LocalPlayerSlot * 0x21c, cost) == 1 && he_HasNoActiveAssassinAction((void*) a0) != 0) {
					gm_ModifyHealth(*(int*) (g_slot_table + gm_LocalPlayerSlot * 0x21c + 4), -cost);
					memset(&req, 0, sizeof(req));
					req.kind = 0x99;
					req.code = 2;
					req.f64 = -1;
					req.f68 = 1;
					req.owner = *(int*) (*(unsigned short*) (a0 + 0x27) * 0x21c + (int) gm_EntityIdField);
					req.when = gm_GameTime;
					req.target = *(int*) (a0 + 1);
					req.f5c = *(int*) (a0 + 1);
					linkedObject = *(char**) (targetEntity + 0x170);
					req.f60 = *(int*) (targetEntity + 4);
					req.f6c = v16;
					if (linkedObject != 0) {
						req.f58 = *(int*) (linkedObject + 1);
					} else if (*(int*) (targetEntity + 0x16c) != 0) {
						req.f58 = *(int*) (*(int*) (targetEntity + 0x16c) + 1);
					} else {
						v16 = -1;
						f.mask = 0x7b4c4a0;
						f.b = 0;
						ai_FindEntityInFavorRange((unsigned short*) (g_slot_table + gm_LocalPlayerSlot * 0x21c), 0, f, 0, 100.0f, &v16);
						req.f58 = v16;
					}
					id = cm_SendCopyEntityData(&req);
					while (id != -1 && cm_GetCommandStatus(id) == 0) {
						main_RunFrameLoop(0, 0x20007);
					}
					d3snd_PlaySoundEffect(-7, 0, (char*) 0x6a9508, 0);
					d2_DialogCloseRequested = 1;
				}
			} else if (d2_CurrentElementId == cancelButton) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunSpyCabinetDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
