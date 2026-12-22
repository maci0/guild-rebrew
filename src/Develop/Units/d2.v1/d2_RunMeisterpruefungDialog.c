#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;

extern char* d2_CurrentWindow;

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_SetForm(int, int);
void d2_DestroyForm(int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);
float gm_CalcActionCompletionTime(int, int*);
void d2_InitWindowBounds(int);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);
void gm_ModifyHealth(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
void gm_AddTime(void*, int, int, int);
void cm_SendCopyEntityData(char*);
void io_FormatTextBuffer(char*, int, int);
int d2_ShowModalMessageBox(char*, int);
void d3_EndCameraAndUiMode(void);
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
int d2_AddWindowValueGauge(
	int x,
	int y,
	int barLength,
	int value,
	int maxValue,
	int resourceId,
	int flags,
	int windowId
);
#define MEISTER_WINDOW_WIDTH (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->width)
#define MEISTER_WINDOW_HEIGHT (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->height)
#define MEISTER_ADD_GAUGE d2_AddWindowValueGauge
#define MEISTER_CONFIRM_ACTION 0
#else
#define MEISTER_WINDOW_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#define MEISTER_WINDOW_HEIGHT (*(int*) (d2_CurrentWindow + 0x10))
#define MEISTER_ADD_GAUGE d2_AddWindowValueGauge
#define MEISTER_CONFIRM_ACTION 2
#endif

/* ADDRESS: GOLD 0x005970d0 */
/* ADDRESS: GOLDTL 0x005a02b0 */
/* ADDRESS: GOLDDETL 0x00585130 */
/* ADDRESS: GOLDDE 0x00596ff0 */
void d2_RunMeisterpruefungDialog(void)
{
	float grade;
	int info[4];
	char msg[0xf8];
	char text[0x100];
	ENTITY_SLOT* slot;
	int h;
	int n;
	int mode;
	int d;
	int base;
	int r;

	slot = ((ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot]);
	n = gm_GetOppositeStatIndex(slot->occupation_code.u8) + 1;
	h = d2_LoadForm(0, 0, "locations\\wohnsitz\\meisterpruefung");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_ResetUiInputAndBounds();
	grade = gm_CalcActionCompletionTime(gm_LocalPlayerSlot, info);
	r = (int) he_StartHandlungSearch(2, 2, gm_LocalPlayerSlot, 0, 0x26);
	if (r == 0 && grade >= 1.0 && n <= 6) {
		base = slot->gender.c != 0 ? 0x18f : 0x130;
		gm_MapEntityStatRange(slot->occupation_code.u8);
		d2_SetForm(h, 1);
		io_AppendText((char*) (0x15bb));
		d2_SetForm(h, 2);
		io_AppendText((char*) (0x15bf), slot->entity_index.u16, 4, base + slot->occupation_code.u8 - 1);
		if (n % 2 != 0) {
			io_AppendText((char*) (0x15c0));
		}
		d2_SetForm(h, 3);
		io_AppendText((char*) (0x15c1));
	}
	else if (r != 0) {
		d2_SetForm(h, 1);
		io_AppendText((char*) (0x15bb));
		d2_SetForm(h, 2);
		if (slot->gender.c != 0) {
			base = 0x18f;
		}
		else {
			base = 0x130;
		}
		io_AppendText((char*) (0x15bd), slot->entity_index.u16, base + slot->occupation_code.u8 - 1);
	}
	else {
		if (n >= 7) {
			d2_SetForm(h, 1);
			io_AppendText((char*) (0x15bb));
			d2_SetForm(h, 2);
			io_AppendText((char*) (0x15be), slot->entity_index.u16);
		}
		else {
			d2_SetForm(h, 1);
			io_AppendText((char*) (0x15bb));
			d2_SetForm(h, 2);
			io_AppendText((char*) (0x15bc), slot->entity_index.u16, info);
			d = MEISTER_ADD_GAUGE(
				0x1c,
				MEISTER_WINDOW_HEIGHT - 0x3c,
				MEISTER_WINDOW_WIDTH - 0x40,
				0,
				0x64,
				0x83,
				0x42,
				d2_CurrentWindowId
			);
			d2_SetElementValue(d, 0, 0x64, (int) (grade * 100.0f));
		}
	}
	while (main_RunFrameLoop((void*) d2_RunMeisterpruefungDialog, 0x677c7) != 0) {
		if ((mode = d2_DialogButtonAction) != -1 && grade >= 1.0) {
			if (mode == MEISTER_CONFIRM_ACTION) {
				if (slot->f_194.s32 < 4) {
					io_FormatTextBuffer(text, 0x74, 4);
					d2_ShowModalMessageBox(text, 4);
				}
				else {
					gm_ModifyHealth(slot->entity_id.s32, -4);
					memset(msg, 0, sizeof(msg));
					((HE_MESSAGE_HEADER*) msg)->f_8.s32 = slot->entity_id.s32;
					msg[4] = 0x26;
					((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
					msg[0x36] = 9;
					*(int*) (msg + 0x58) = slot->entity_id.s32;
					*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
					gm_AddTime(msg + 0x28, 2, 0, 0);
					cm_SendCopyEntityData(msg);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (mode == 1) {
				d2_DialogCloseRequested = 1;
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
	d3_EndCameraAndUiMode();
}
