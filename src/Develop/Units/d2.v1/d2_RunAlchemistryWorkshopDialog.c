/* SIZE 0x3cc */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/txt_text_entries.h"
typedef struct {
	char pad0[0xc];
	int xc;
	char pad10[0x3cc - 0x10];
} Screen;

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x18];
	int x18;
	char pad1c[0x6c - 0x1c];
	int x6c;
	char pad70[0x2f4 - 0x70];
} Ctl;

extern char* d2_CurrentWindow;
#include "Develop/Units/d2.v1/client_dialog_state.h"

char str_fmt_s[] = "%s";

#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/client_types.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x5c - 0x16];
	int value_06c;
	char pad60[0x2ec - 0x60];
} D2_CONTROL_TL;
typedef struct D2_WIN {
	char pad00[0x08];
	short width;
	char pad0a[0x3c4 - 0x0a];
} D2_WIN;
#endif
#include "Develop/DieGildeAddOn/game/spiel.h"

void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

void* ahm_GetWorkshopOwner(unsigned char*);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_AddElementToWindow(int, int, int, int);
void io_FormatTextBuffer(char*, char*, ...);
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, char* text, int windowId);
int d2_GetWindowListItem(int, int, int);
void d2_SetFormVisibility(int, int);
int main_RunFrameLoop(void*, int);

#ifdef REBREW_GOLD
void d2_SetElementFont(int id, int value);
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
#else
void d2_SetElementFont(int, int);
void d2_DestroyForm(int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
void d2_CenterDialogWindows(int);
void d2_InitWindowBounds(int);
#endif

#ifdef REBREW_GOLD
#define MAIN_WINDOW_WIDTH (*window_width)
#else
#define MAIN_WINDOW_WIDTH (((D2_WIN*) d2_Windows)[ids[1]].width)
#endif

/* ADDRESS: GOLD 0x0057d250 */
/* ADDRESS: GOLDTL 0x00585910 */
/* ADDRESS: GOLDDETL 0x0056b5d0 */
/* ADDRESS: GOLDDE 0x0057cf90 */
void d2_RunAlchemistryWorkshopDialog(char* e)
{
	/* The two editions keep progress and control IDs in different stack slots. */
	struct {
		int owner;
		float fraction;
#ifdef REBREW_GOLD
		int gauge_id;
		int initial_kind;
		int initial_tick;
#else
		int initial_tick;
		int initial_kind;
#endif
	} progress;
	char progress_text[0x100];
	char label[0x100];
	int text_id;
	int control_offset;
#ifdef REBREW_GOLD
	int ids[9];
	short* window_width;
	int* gauge_id = &progress.gauge_id;
#else
	int ids[10];
	int* gauge_id = &ids[9];
#endif
	int* skill_button;
	int action_kind;
	int skill_index;
	char* workshop_owner;
	int* workshop;

	workshop_owner = ahm_GetWorkshopOwner((unsigned char*) e);
	workshop = *(int**) (e + 0x65);
	progress.initial_kind = he_GetActionProgress(e, &progress.owner, &progress.fraction, 0);
	progress.initial_tick = gm_GameTicks;
	d2_DialogButtonAction = -1;
	memset(ids, -1, 0x24);
	ids[0] = d2_LoadForm(0, 0, "Locations\\Domizil\\Alchemistry3");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(ids[0]);
	d2_SetForm(ids[0], 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(ids[0], 2);
	ids[1] = d2_CurrentWindowId;
	d2_SetForm(ids[0], 1);
	io_AppendText((char*) (0x4039));
	if (workshop_owner == 0) {
		d2_SetForm(ids[0], 2);
		io_AppendText((char*) (0x4051), 0x182);
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d2_ShowAlchemyFormulaBook, 0x677c7) != 0);
		d2_DestroyForm(ids[0]);
		return;
	}
	d2_SetForm(ids[0], 2);
	d2_AddElementToWindow(((D2_WIN*) d2_CurrentWindow)->width / 2 - 0x18, 0x1e, 0x6c7, ids[1]);
	d2_AddElementToWindow(
		((D2_WIN*) d2_CurrentWindow)->width / 2 - 0x16,
		0x20,
		*(int*) (workshop_owner + 0x18c),
		ids[1]
	);
	ids[2] = d2_AddWindowValueGauge(
		(((D2_WIN*) d2_CurrentWindow)->width - 0x32) / 2,
		0x55,
		0x32,
		0,
		0x64,
		0x75,
		0x42,
		d2_CurrentWindowId
	);
	d2_SetElementValue(ids[2], 0, 0x64, (int) (*(float*) (workshop + 1) * 100.0f));
	io_FormatTextBuffer(label, "%s %s", workshop_owner + 0x30, workshop_owner + 0x40);
	text_id = d2_ShowTxt(0, 0, label, ids[1]);
#ifdef REBREW_GOLD
	window_width = &((D2_WIN*) d2_Windows)[ids[1]].width;
	control_offset = text_id * sizeof(D2_CONTROL_TL);
	((D2_CONTROL_TL*) ((char*) d2_Controls + control_offset))->width = MAIN_WINDOW_WIDTH;
	((D2_CONTROL_TL*) ((char*) d2_Controls + control_offset))->value_06c = 1;
#else
	((D2_CONTROL_TL*) d2_Controls)[text_id].width = MAIN_WINDOW_WIDTH;
	((D2_CONTROL_TL*) d2_Controls)[text_id].value_06c = 1;
#endif
	d2_SetElementFont(text_id, 0x53);
	io_FormatTextBuffer(label, (char*) 0x403f, *(unsigned short*) (workshop_owner + 0xa));
	text_id = d2_ShowTxt(0x12c, 0x64, label, ids[1]);
	d2_SetElementFont(text_id, 0x53);
	((D2_CONTROL_TL*) d2_Controls)[text_id].value_06c = 1;
	((D2_CONTROL_TL*) d2_Controls)[text_id].width = 0xc8;
	io_FormatTextBuffer(label, (char*) 0x4040, ahm_CalcWorkshopOutputScore(e));
	text_id = d2_ShowTxt(0x12c, 0x82, label, ids[1]);
	d2_SetElementFont(text_id, 0x53);
#ifdef REBREW_GOLD
	control_offset = text_id * sizeof(D2_CONTROL_TL);
	((D2_CONTROL_TL*) ((char*) d2_Controls + control_offset))->value_06c = 1;
	((D2_CONTROL_TL*) ((char*) d2_Controls + control_offset))->width = 0xc8;
#else
	((D2_CONTROL_TL*) d2_Controls)[text_id].value_06c = 1;
	((D2_CONTROL_TL*) d2_Controls)[text_id].width = 0xc8;
#endif
	io_FormatTextBuffer(label, "%s", txt_TextEntries[0x4172]);
	ids[4] = d2_AddWindowTextButton(0x14a, 0xbe, 0xc5, txt_TextEntries[0x42f9], ids[1]);
	d2_SetElementWidth(ids[4], MAIN_WINDOW_WIDTH / 3 - 0x14);
	d2_SetElementFont(ids[4], 0x54);
	io_FormatTextBuffer(label, "%s", txt_TextEntries[0x4172]);
	ids[5] = d2_AddWindowTextButton(10, 0x64, 0xc5, label, ids[1]);
	d2_SetElementWidth(ids[5], MAIN_WINDOW_WIDTH / 3 - 0x14);
	d2_SetElementFont(ids[5], 0x54);
	d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0x68, *((unsigned char*) workshop + 8), 0x4df);
	io_FormatTextBuffer(label, "%s", txt_TextEntries[0x4173]);
	ids[6] = d2_AddWindowTextButton(10, 0x82, 0xc5, label, ids[1]);
	d2_SetElementWidth(ids[6], MAIN_WINDOW_WIDTH / 3 - 0x14);
	d2_SetElementFont(ids[6], 0x54);
	d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0x86, *((unsigned char*) workshop + 9), 0x4df);
	io_FormatTextBuffer(label, "%s", txt_TextEntries[0x4174]);
	ids[7] = d2_AddWindowTextButton(10, 0xa0, 0xc5, label, ids[1]);
	d2_SetElementWidth(ids[7], MAIN_WINDOW_WIDTH / 3 - 0x14);
	d2_SetElementFont(ids[7], 0x54);
	d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0xa4, *((unsigned char*) workshop + 10), 0x4df);
	io_FormatTextBuffer(label, "%s", txt_TextEntries[0x4175]);
	ids[8] = d2_AddWindowTextButton(10, 0xbe, 0xc5, label, ids[1]);
	d2_SetElementWidth(ids[8], MAIN_WINDOW_WIDTH / 3 - 0x14);
	d2_SetElementFont(ids[8], 0x54);
	d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0xc2, *((unsigned char*) workshop + 11), 0x4df);
	d2_SetForm(ids[0], 3);
	ids[3] = d2_GetWindowListItem(ids[0], 3, io_AppendText((char*) (0x4049)));
	do {
		action_kind = he_GetActionProgress(e, &progress.owner, &progress.fraction, 0);
		d2_SetForm(ids[0], 4);
		io_AppendText(str_dollar_C);
		if (action_kind != 0) {

			*gauge_id = d2_AddWindowValueGauge(
				(((D2_WIN*) d2_CurrentWindow)->width - 0x12c) / 2,
				0x12,
				0x12c,
				0,
				0x64,
				0x75,
				0x42,
				d2_CurrentWindowId
			);
			if (action_kind == 1) {
				io_FormatTextBuffer(progress_text, (char*) 0x404b);
			}
			else if (action_kind == 2) {
				io_FormatTextBuffer(progress_text, (char*) 0x404c, progress.owner * 2 + 0x9a8);
			}
			else if (action_kind == 3) {
				io_FormatTextBuffer(progress_text, (char*) 0x404d, progress.owner + 0x4172);
			}
			text_id = d2_ShowTxt(0, 0, progress_text, d2_CurrentWindowId);
#ifdef REBREW_GOLD
			((D2_CONTROL_TL*) d2_Controls)[text_id].width = ((D2_WIN*) d2_CurrentWindow)->width;
			((D2_CONTROL_TL*) d2_Controls)[text_id].value_06c = 1;
#else
			control_offset = text_id * sizeof(D2_CONTROL_TL);
			((D2_CONTROL_TL*) ((char*) d2_Controls + control_offset))->width = ((D2_WIN*) d2_CurrentWindow)->width;
			((D2_CONTROL_TL*) ((char*) d2_Controls + control_offset))->value_06c = 1;
#endif
			d2_SetElementFont(text_id, 0x54);
			d2_SetElementValue(*gauge_id, 0, 0x64, (int) (progress.fraction * 100.0f));
		}
		if (action_kind != progress.initial_kind || gm_GameTicks > (unsigned int) (progress.initial_tick + 0x32)) {
			workshop_owner = ahm_GetWorkshopOwner((unsigned char*) e);
			if (workshop_owner == 0) {
				d2_DialogCloseRequested = 1;
				main_RunFrameLoop((void*) d2_RunAlchemistryWorkshopDialog, 0x20007);
				d2_DestroyForm(ids[0]);
				return;
			}
			d2_SetForm(ids[0], 2);
			io_AppendText(str_dollar_C);
			d2_AddElementToWindow(((D2_WIN*) d2_CurrentWindow)->width / 2 - 0x18, 0x1e, 0x6c7, ids[1]);
			d2_AddElementToWindow(
				((D2_WIN*) d2_CurrentWindow)->width / 2 - 0x16,
				0x20,
				*(int*) (workshop_owner + 0x18c),
				ids[1]
			);
			ids[2] = d2_AddWindowValueGauge(
				(((D2_WIN*) d2_CurrentWindow)->width - 0x32) / 2,
				0x55,
				0x32,
				0,
				0x64,
				0x75,
				0x42,
				d2_CurrentWindowId
			);
			d2_SetElementValue(ids[2], 0, 0x64, (int) (*(float*) (workshop + 1) * 100.0f));
			io_FormatTextBuffer(label, "%s %s", workshop_owner + 0x30, workshop_owner + 0x40);
#if defined(REBREW_GOLD)
			text_id = d2_ShowTxt(0, 0, label, ids[1]);
			((D2_CONTROL_TL*) d2_Controls)[text_id].width = MAIN_WINDOW_WIDTH;
			((D2_CONTROL_TL*) d2_Controls)[text_id].value_06c = 1;
			d2_SetElementFont(text_id, 0x53);
#else
			ids[9] = d2_ShowTxt(0, 0, label, ids[1]);
			((D2_CONTROL_TL*) d2_Controls)[ids[9]].width = MAIN_WINDOW_WIDTH;
			((D2_CONTROL_TL*) d2_Controls)[ids[9]].value_06c = 1;
			d2_SetElementFont(ids[9], 0x53);
#endif
			io_FormatTextBuffer(label, (char*) 0x403f, *(unsigned short*) (workshop_owner + 0xa));
			text_id = d2_ShowTxt(0x12c, 0x64, label, ids[1]);
			d2_SetElementFont(text_id, 0x53);
			((D2_CONTROL_TL*) d2_Controls)[text_id].value_06c = 1;
			((D2_CONTROL_TL*) d2_Controls)[text_id].width = 0xc8;
			io_FormatTextBuffer(label, (char*) 0x4040, ahm_CalcWorkshopOutputScore(e));
			text_id = d2_ShowTxt(0x12c, 0x82, label, ids[1]);
			d2_SetElementFont(text_id, 0x53);
			((D2_CONTROL_TL*) d2_Controls)[text_id].value_06c = 1;
			((D2_CONTROL_TL*) d2_Controls)[text_id].width = 0xc8;
			io_FormatTextBuffer(label, "%s", txt_TextEntries[0x4172]);
			ids[4] = d2_AddWindowTextButton(0x14a, 0xbe, 0xc5, txt_TextEntries[0x42f9], ids[1]);
			d2_SetElementWidth(ids[4], MAIN_WINDOW_WIDTH / 3 - 0x14);
			d2_SetElementFont(ids[4], 0x54);
			io_FormatTextBuffer(label, "%s", txt_TextEntries[0x4172]);
			ids[5] = d2_AddWindowTextButton(10, 0x64, 0xc5, label, ids[1]);
			d2_SetElementWidth(ids[5], MAIN_WINDOW_WIDTH / 3 - 0x14);
			d2_SetElementFont(ids[5], 0x54);
			d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0x68, *((unsigned char*) workshop + 8), 0x4df);
			io_FormatTextBuffer(label, "%s", txt_TextEntries[0x4173]);
			ids[6] = d2_AddWindowTextButton(10, 0x82, 0xc5, label, ids[1]);
			d2_SetElementWidth(ids[6], MAIN_WINDOW_WIDTH / 3 - 0x14);
			d2_SetElementFont(ids[6], 0x54);
			d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0x86, *((unsigned char*) workshop + 9), 0x4df);
			io_FormatTextBuffer(label, "%s", txt_TextEntries[0x4174]);
			ids[7] = d2_AddWindowTextButton(10, 0xa0, 0xc5, label, ids[1]);
			d2_SetElementWidth(ids[7], MAIN_WINDOW_WIDTH / 3 - 0x14);
			d2_SetElementFont(ids[7], 0x54);
			d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0xa4, *((unsigned char*) workshop + 10), 0x4df);
			io_FormatTextBuffer(label, "%s", txt_TextEntries[0x4175]);
			ids[8] = d2_AddWindowTextButton(10, 0xbe, 0xc5, label, ids[1]);
			d2_SetElementWidth(ids[8], MAIN_WINDOW_WIDTH / 3 - 0x14);
			d2_SetElementFont(ids[8], 0x54);
			d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0xc2, *((unsigned char*) workshop + 11), 0x4df);
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			for (skill_index = 0, skill_button = &ids[5]; skill_index < 4; skill_index++, skill_button++) {
				if (*skill_button == d2_CurrentElementId) {
					d2_SetFormVisibility(ids[0], 0);
					d2_RunDomizilSkillConfirmDialog(e, workshop, skill_index);
					d2_SetFormVisibility(ids[0], 1);
					d2_CurrentElementId = -1;
				}
			}
			if (d2_CurrentElementId == ids[4]) {
				d2_SetFormVisibility(ids[0], 0);
				d2_RunDomizilSkillDialog(e, workshop);
				d2_SetFormVisibility(ids[0], 1);
			}
			else if (d2_CurrentElementId == ids[3]) {
				d2_SetFormVisibility(ids[0], 0);
				if (d2_ConfirmFireAlchemist(e, workshop) != 0) {
					d2_DialogCloseRequested = 1;
				}
				d2_SetFormVisibility(ids[0], 1);
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunAlchemistryWorkshopDialog, 0x677c7) != 0);
	d2_DestroyForm(ids[0]);
	d3_EndCameraAndUiMode();
}
