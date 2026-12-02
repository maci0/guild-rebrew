/* "Locations\zigeuner\blutrache" blood-revenge dialog.
 *
 * Opens the dialog through d2_LoadForm, installs the two range timers
 * (d2_AddWindowValueGauge), fills the two choice ids with d2_CreateButtonRow, then runs the
 * modal frame loop: each pass refreshes the local 0xe-byte UI time stamp from
 * the selected house entity at +0x52 (or from g_7f4c00 when no entity is
 * selected), drives the entity's progress ratio through the 0x500d20
 * stamps and fcn_00472380, updates the markup text through io_AppendText,
 * and on focus id 0 pays out through d2_CheckActionBlocker/gm_ModifyHealth before filling
 * the 0xf8-byte panel record for cm_SendCopyEntityData.
 *
 * The stored row extent (1961 bytes) is wrong: this body ends at 0x5e635f
 * (add esp,0x128; jmp 0x532ef0, 1215 bytes). Bytes 0x5e6360-0x5e664f are a
 * separate dialog callback (frame 0x458, own ret) that the inventory has not
 * split out, so the row cannot be byte-exact until the extent is repaired. */
#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"

#include "Develop/DieGildeAddOn/game/game_timestamp.h"










/* 0xf8-byte dialog panel record handed to cm_SendCopyEntityData. */
typedef struct {
	int f0;                     /* 0x00 */
	unsigned char b4;           /* 0x04 */
	char pad5[3];
	int f8;                     /* 0x08 */
	int fc;                     /* 0x0c */
	char pad10[0x18];           /* 0x10 */
	pos14_7f4c00 pos;           /* 0x28 */
	unsigned char b36;          /* 0x36 */
	char pad37[0x21];           /* 0x37 */
	int sel;                    /* 0x58 */
	char pad5c[0x9c];           /* 0x5c */
} Panel;                        /* SIZE 0xf8 */

/* 0x21c-byte house record indexed by g_774970. */
typedef struct {
	int f0;                     /* 0x00 */
	int f4;                     /* 0x04 */
	char pad8[0x180];
	unsigned char b188;         /* 0x188 */
	char pad189[0x93];
} House;                        /* SIZE 0x21c */

extern char s_6ad434[];
extern char s_6811b0[];
extern int d2_CurrentWindowId;
extern char* d2_CurrentWindow;
extern volatile int gm_GameTicks;
extern int g_14b5af8;
extern int g_14b5afc;
extern pos14_7f4c00 gm_GameTime;
extern char gm_EntitySlotTable[];
extern int io_RightButtonReleased;
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
extern float flt_1_0;
extern float flt_100_0;

void __cdecl gm_AddTime(void*, int, int, int);
int __cdecl gm_RandomMod(int);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
void __cdecl d2_InitWindowBounds(int);
int __cdecl d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
#include "d2_gui.h"
int __cdecl gm_GetBuildingOptionCount(char*);
void __cdecl d2_CreateButtonRow(int, int, int*, int, int, int);
int __cdecl he_HasActiveAction0xa0(char*);
int __cdecl gm_GetElapsedMinutes(void*, void*);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetControlValue(int);
void __cdecl d2_SetElementEnabled(int, int);
void __cdecl d2_SetSlotVisibility(int, int);
int __cdecl d2_CheckActionBlocker(void*, int);
void __cdecl gm_ModifyHealth(int, int);
void __cdecl cm_SendCopyEntityData(void*);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);
void __cdecl d3_EndCameraAndUiMode(void);

/* ADDRESS: GOLDTL 0x005e5ea0 */
/* ADDRESS: GOLDDE 0x005c7160 */
void __cdecl d2_ShowBlutracheDialog(char* participant)
{
	GAME_TIMESTAMP st;
	int timer2;
	int stage = 2;
	int idx = 0;
	int timer1;
	int ids[2];
	int n;
	unsigned int last = 0;
	int value;
	Panel msg;
	char* entity;
	int dlg;

	st = *(GAME_TIMESTAMP*) &gm_GameTime;
	gm_AddTime(&st, 0x18, 0, 0);
	st.hour = (unsigned short) (gm_RandomMod(stage) + 0x15);
	*(int*) ((char*) &st + 6) = 0;

	dlg = d2_LoadForm(0, 0, s_6ad434);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, stage);
#ifdef REBREW_GOLD
	timer1 = d2_AddWindowValueGauge((*(short*) (d2_CurrentWindow + 8) - 300) / 2, 10, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
#else
	timer1 = d2_AddWindowValueGauge((*(int*) (d2_CurrentWindow + 0xc) - 300) / 2, 10, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
#endif
	d2_SetElementValue(timer1, 0, 100, 0);
	d2_SetForm(dlg, 2);
	timer2 = d2_AddWindowValueGauge(0x57, 7, 200, 0, 100, 0x7b, 2, d2_CurrentWindowId);
	gm_GetBuildingOptionCount(participant);
	d2_SetElementValue(timer2, 0, gm_GetBuildingOptionCount(participant) - 1, 0, 1);
	d2_SetForm(dlg, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, ids, stage, g_14b5af8, g_14b5afc);

	for (;;) {
		if ((unsigned int) gm_GameTicks > last + 0x8c || d2_GetControlValue(timer2) != idx) {
			last = gm_GameTicks;
			entity = (char*) he_HasActiveAction0xa0(participant);
			if (entity != 0) {
				st = *(GAME_TIMESTAMP*) (entity + 0x52);
				st.hour += *(int*) (entity + 0x70) ? 0 : 2;
				value = gm_GetElapsedMinutes(entity + 0x44, (void*) ((int) &gm_GameTime));
				n = gm_GetElapsedMinutes(entity + 0x44, &st);
				d2_SetElementValue(timer1, 0, 100,
					(int) ((((float) value / n < 1.0f) ? ((float) value / n) : 1.0f) * 100.0f));
			}
			else {
				st = *(GAME_TIMESTAMP*) &gm_GameTime;
				gm_AddTime(&st, 0x18, 0, 0);
				st.hour = (unsigned short) (gm_RandomMod(2) + 0x15);
				*(int*) ((char*) &st + 6) = 0;
				d2_SetElementValue(timer1, 0, 100, 0);
			}
			d2_SetForm(dlg, 1);
			io_AppendText((char*) ((int) s_6811b0));
			if (entity != 0) {
				if (*(int*) (entity + 0x70) == 0) {
					io_AppendText((char*) (0x41f8), 0x41f4, *(int*) (entity + 0xac) + 0x41fb, &st);
				}
				else {
					io_AppendText((char*) (0x41f9), 0x41f4);
				}
			}
			else {
				idx = d2_GetControlValue(timer2);
				if (idx < 4) {
					stage = 2;
				}
				else {
					stage = (idx >= 7) + 3;
				}
				io_AppendText((char*) (0x41f5), 0x41f4, stage, idx + 0x41fb, &st);
			}
			d2_SetElementEnabled(ids[0], entity == 0);
			d2_SetElementEnabled(ids[1], entity == 0);
			d2_SetForm(dlg, 2);
			d2_SetSlotVisibility(timer1, entity != 0);
			d2_SetSlotVisibility(timer2, entity == 0);
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ids[0]) {
				if (d2_CheckActionBlocker(((House*) gm_EntitySlotTable) + gm_LocalPlayerSlot, stage) == 1) {
					gm_ModifyHealth(((House*) gm_EntitySlotTable)[gm_LocalPlayerSlot].f4, -stage);
					memset(&msg, 0, sizeof(msg));
					msg.b4 = 0xa0;
					msg.b36 = 2;
					msg.f8 = ((House*) gm_EntitySlotTable)[gm_LocalPlayerSlot].f4;
					msg.fc = *(int*) (participant + 1);
					msg.pos = gm_GameTime;
					msg.sel = idx;
					cm_SendCopyEntityData(&msg);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == ids[1]) {
				d2_DialogCloseRequested = 1;
			}
		}
		if (main_RunFrameLoop((void*) d2_ShowBlutracheDialog, 0x677c7) == 0) {
			break;
		}
	}
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
