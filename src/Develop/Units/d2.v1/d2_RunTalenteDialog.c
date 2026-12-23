/*
 * Draw the tooltip of record broadcast slot a2 (0..4) at the house of
 * g_774970.
 */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"

#include <string.h>
typedef pos14_7f4c00 Tbebe;

/* Message packet handed to cm_SendCopyEntityData. Field names unknown, so the layout
 * keeps raw offsets. */
typedef struct {
	int f0;
	unsigned char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x26];
	unsigned char b36;
	char pad37[0x23];
	unsigned char b5a;
	char pad5b[0x9d];
} MsgBebe;
/* SIZE 0xf8 */

struct s_1015f4c {
	int x;
	int y;
	char pad[0x384];
	int idx;
	char pad2[0xc];
	int w;
	int h;
	int c;
	int d;
	char pad3[0x20];
};

#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_window.h"
#define TALENTE_WINDOW_WIDTH d2_Windows[d2_CurrentWindowId].width
#else
extern s_1015f4c d2_WindowMetricsView[];
#define TALENTE_WINDOW_WIDTH ((struct s_1015f4c*) d2_WindowMetricsView)[d2_CurrentWindowId].x
#endif

char* he_StartHandlungSearch(int a, int b, int c, int d, int e);
int gm_CheckPrivilege(int index, char* a2, int a3);
int d2_LoadForm(D2_COORD a, D2_COORD b, char* name);
void d2_CenterDialogWindows(int h);
void d2_DestroyForm(int h);
void d2_SetForm(int h, int a);
void d2_SetOverlayAnimation(int a, int b);
int io_AppendText(char*, ...);
int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int id, int layer);
void d2_InitWindowBounds(int i);
int main_RunFrameLoop(void* handler_fn, int flags);
void d2_DispatchTutorialInput(int a, int b, int c, int d);
void gm_AddTime(Tbebe*, int, int, int);
int gm_GetElapsedMinutes(void*, void*);
void cm_SendCopyEntityData(MsgBebe* msg);

/* ADDRESS: GOLDTL 0x005bebe0 */
/* ADDRESS: GOLD 0x005b3280 */
/* ADDRESS: GOLDDE 0x005b3130 */
/* ADDRESS: GOLDDETL 0x005a1020 */
void d2_RunTalenteDialog(int a0, int a1, int broadcastSlot)
{
	int big[0x88];
	MsgBebe msg;
	int yoff[5] = {0x25e, 0x264, 0x26a, 0x270, 0x276};
	int found;
	int ids[5];
	int flag;
	unsigned char color;
	char* slot;
	int miss;
	float f;
	int h;
	int x;

	slot = he_StartHandlungSearch(2, 2, gm_LocalPlayerSlot, 0, 0x60);
	flag = 0;
	memset(big, 0, sizeof(big));
	ids[0] = 0x3a;
	ids[1] = 0x1a;
	ids[2] = 0x17;
	ids[3] = 0x18;
	ids[4] = 0x19;
	big[0] = 1;
	if (broadcastSlot >= 5) {
		return;
	}
	miss = (gm_CheckPrivilege(
				ids[broadcastSlot],
				((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
				(int) big
			) &
			2) != 0
			   ? -1
			   : 0;
	color =
		*(unsigned char*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 0x80 + broadcastSlot);
	if (color < 0x2a) {
		color = 1;
	}
	else if (color < 0x54) {
		color = 2;
	}
	else if (color < 0x7e) {
		color = 4;
	}
	else if (color < 0xa8) {
		color = 6;
	}
	else if (color < 0xd2) {
		color = 9;
	}
	else {
		color = 12;
	}
	color = color + miss;
	h = d2_LoadForm(0, 0, "Special\\Talente");
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	d2_SetOverlayAnimation(0, 0);
	io_AppendText((char*) (0x16af), broadcastSlot + 0x16b7);
	io_AppendText((char*) (broadcastSlot + 0x16c3));
	d2_SetForm(h, 2);
	x = TALENTE_WINDOW_WIDTH;
	f = (float) *(unsigned char*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 0x80 +
								   broadcastSlot) *
		flt_inv_42;
	if (!(f < flt_5_0)) {
		f = flt_5_0;
	}
	found = d2_AddElementToWindow(x / 2 - 0x18, 4, ((float) yoff[broadcastSlot] + f), d2_CurrentWindowId);
	d2_DrawSegmentedBar(
		x / 2 - 0x23,
		0x3c,
		*(unsigned char*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 0x80 + broadcastSlot),
		0x4df
	);
	d2_SetForm(h, 3);
	if (slot != 0) {
		io_AppendText((char*) (0x16b3), ((HE_ACTION_RECORD*) slot)->f_ac.u8[2] + 0x16b7, broadcastSlot + 0x16b7);
	}
	else if (
		*(unsigned char*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 0x80 +
						   broadcastSlot) >= 0xfc
	) {
		io_AppendText((char*) (0x16b2));
	}
	else if (*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 0x194) >= (int) color) {
		if (miss == 0) {
			switch (main_GetLanguage()) {
			case 0:
				io_AppendText((char*) (0x16b1), color, broadcastSlot + 0x16b7);
				break;
			case 1:
				io_AppendText((char*) (0x16b1), color, broadcastSlot + 0x16b7);
				break;
			}
		}
		else {
			switch (main_GetLanguage()) {
			case 0:
				io_AppendText(
					(char*) (0x16b0),
					(*(unsigned char*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 9) != 0
						 ? 0x27b
						 : 0x253) +
						*(unsigned char*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) +
										   0x169),
					color,
					broadcastSlot + 0x16b7
				);
				break;
			case 1:
				io_AppendText(
					(char*) (0x16b0),
					(*(unsigned char*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 9) != 0
						 ? 0x27b
						 : 0x253) +
						*(unsigned char*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) +
										   0x169),
					broadcastSlot + 0x16b7,
					color
				);
				break;
			}
		}
		flag = 1;
	}
	else {
		io_AppendText((char*) (0x16b4), color, broadcastSlot + 0x16b7);
	}
	do {
		if (slot != 0 && found != -1) {
			Tbebe t;
			float dur;

			t = *(Tbebe*) (slot + 0x44);
			gm_AddTime(&t, 5, 0, 0);
			dur = gm_GetElapsedMinutes(slot + 0x44, slot + 0x52);
			*(float*) (((char*) &((D2_GUI_CONTROL*) d2_Controls)[found].value_1f4)) =
				(float) gm_GetElapsedMinutes(slot + 0x44, &gm_GameTime) / dur;
		}
		if (io_RightButtonReleased != 0 && tp_d2_SelectedControl == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == D2_ACTION_CONFIRM) {
			if (flag) {
				cm_RequestModifyHealth(
					*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 4),
					-color
				);
				msg.b36 = 1;
				msg.b4 = 0x60;
				msg.b5a = broadcastSlot;
				msg.f8 = *(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 4);
				msg.fc = *(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 4);
				cm_SendCopyEntityData(&msg);
				d2_DispatchTutorialInput(0x2c, 0, 0, broadcastSlot);
				d2_DialogCloseRequested = 1;
			}
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunTalenteDialog, 0x677c7) != 0);
	d3_EndCameraAndUiMode();
	d2_DestroyForm(h);
}
