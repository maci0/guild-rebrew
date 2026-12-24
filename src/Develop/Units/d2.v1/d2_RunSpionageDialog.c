#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_win_view_tl.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/Units/d3/d3_object.h"
extern int io_RightButtonReleased;
#include "Develop/Units/d2.v1/client_dialog_state.h"

#include <stdarg.h>
#include <string.h>
extern char* txt_TextEntries[];

HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
void io_FormatTextBuffer(char*, int, ...);
int d2_ShowModalMessageBox(char*, int);
int cm_SendSetHE(char, unsigned char*);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
void d2_SetElementFont(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
void d2_SetValueGaugeStepLabels(int slot, int labelCount, int label1, int label2, int label3);
int d2_MeasureTextWidth(char* s, int font);
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId);
int d2_GetControlValue(int);
int gm_CalcPersonWealth(unsigned short);
int io_AppendText(char*, ...);
int gm_CheckEntityStock(void*, int, unsigned char);
void cm_SendLogAction(char*);
void cm_SendTraceEnd(char*);
void cm_SendCopyEntityData(void*);

/* Stands above d2_RunSpionageDialog because MSVC 6 allocates its registers as native does only when it has seen that
 * the button ids do not escape here. Native has this function far away (GOLDTL 0x00533a60 against 0x005bf580), so the
 * shared file is not evidence of an original one. */
/* ADDRESS: GOLDTL 0x00533a60 */
/* ADDRESS: GOLDDETL 0x0051c350 */
/* ADDRESS: GOLDDE 0x0052e350 */
void d2_CreateButtonRow(int windowId, int y, int* outIds, int labelCount, ...)
{
#ifdef REBREW_GOLD
	GuiWin* winp;
#else
	D2_WIN* winp;
#endif
	va_list ap;
	char buf[32][64];
	char* src;
	int maxw;
	int i;
	int w;
	int step;
	int start;

#ifdef REBREW_GOLD
	winp = &((GuiWin*) d2_Windows)[windowId];
#else
	winp = &((D2_WIN*) d2_Windows)[windowId];
#endif
	maxw = 0;
	va_start(ap, labelCount);
	for (i = 0; i < labelCount; i++) {
		src = va_arg(ap, char*);
		strcpy(buf[i], src);
#ifdef REBREW_GOLD
		w = d2_MeasureTextWidth(src, winp->font) + 0x20;
#else
		w = d2_MeasureTextWidth(src, ((D2_WIN_VIEW_TL*) winp)->default_font_id) + 0x20;
#endif
		if (w > maxw) {
			maxw = w;
		}
	}
	va_end(ap);
	start = winp->width / (labelCount + 1);
	if (maxw > start) {
		step = maxw + 8;
		if (step * labelCount > winp->width) {
			start = (step * labelCount - winp->width) / 2 + step / 2;
		}
		else {
			start = (winp->width - step * labelCount) / 2 + step / 2;
		}
	}
	else {
		step = start;
	}
	for (i = 0; i < labelCount; i++) {
		w = d2_AddWindowTextButton(start + step * i - maxw / 2, y, 0xbf, (int) buf[i], windowId);
		outIds[i] = w;
#ifdef REBREW_GOLD
		d2_Controls[w].font = 0x53;
#else
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[w].font)) = 0x53;
#endif
		d2_SetElementWidth(w, maxw);
	}
}

/* ADDRESS: GOLDTL 0x005bf580 */
/* ADDRESS: GOLD 0x005b3c20 */
/* ADDRESS: GOLDDE 0x005b3ad0 */
/* ADDRESS: GOLDDETL 0x005a19c0 */
int d2_RunSpionageDialog(char* rec)
{
	char* p;
	HE_ACTION_RECORD* q;
	char* h;
	int tries;
	int sel[2];
	int ret;
	int row;
	unsigned char pkt[0xf8];
	char buf[0x400];
	int row2;
	int v;
	int w1;
	int w2;
	int n;
	int ea;
	float f;
	float f2;

	ret = 0;
	tries = 0;
	q = he_StartHandlungSearch(2, 2, gm_LocalPlayerSlot, 0, 0x18);
	p = rec;
	if (q != 0) {
		while (q != 0) {
			if (q->f_c4.s32 == *(int*) (p + 4)) {
				io_FormatTextBuffer(buf, 0x42c1, *(unsigned short*) p);
				if (d2_ShowModalMessageBox(buf, 0x101) != 0) {
					*(pos14_7f4c00*) (((char*) q) + 0x52) = gm_GameTime;
					q->pending_command_id = cm_SendSetHE(-1, (unsigned char*) q);
				}
				return 0;
			}
			tries++;
			q = he_fn_Handlung();
		}
		if (tries >= 5) {
			io_FormatTextBuffer(buf, 0x42c0, 5);
			d2_ShowModalMessageBox(buf, 0x104);
			return 0;
		}
	}
	h = (char*) d2_LoadForm(0, 0, "locations\\wohnsitz\\spy");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows((int) h);
	d2_SetForm((int) h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm((int) h, 2);
	row = d2_ShowTxt(0, 3, txt_TextEntries[0x42be], d2_CurrentWindowId);
#if defined(REBREW_GOLD)
	((D2_CONTROL_GOLD*) d2_Controls)[row].value_05c = 1;
	((D2_CONTROL_GOLD*) d2_Controls)[row].width = d2_Windows[d2_CurrentWindowId].width;
#else
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[row].value_06c)) = 1;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[row].width)) = ((D2_WIN*) d2_Windows)[d2_CurrentWindowId].width;
#endif
	d2_SetElementFont(row, 0x54);
	row2 = d2_AddWindowValueGauge(0x57, 0x14, 0xc8, 0, 0x64, 0x7b, 0x82, d2_CurrentWindowId);
	d2_SetElementValue(row2, 0, 2, 0, 1);
	d2_SetValueGaugeStepLabels(
		row2,
		3,
		(int) txt_TextEntries[0x42bb],
		(int) txt_TextEntries[0x42bc],
		(int) txt_TextEntries[0x42bd]
	);
	d2_SetForm((int) h, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, sel, 2, (int) txt_TextEntries[0x42b9], (int) txt_TextEntries[0x42ba]);
	while (main_RunFrameLoop((void*) d2_RunSpionageDialog, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0 || *(unsigned short*) p == 0xffff) {
			d2_DialogCloseRequested = 1;
		}
		else {
			v = d2_GetControlValue(row2);
			f = (float) v * 0.33f + 1.0f;
			w1 = gm_CalcPersonWealth(
				*(unsigned short*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]))
			);
			f2 = (float) w1 * 0.005f;
			w2 = gm_CalcPersonWealth(*(unsigned short*) p);
			n = ((float) w2 * 0.005f + f2);
			n = ((float) n * f);
			d2_SetForm((int) h, 1);
			io_AppendText(str_dollar_C);
			io_AppendText((char*) (0x42b8), n, *(unsigned short*) p);
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == sel[0] &&
					gm_CheckEntityStock(
						((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
						n,
						gm_ActiveTownIndex
					) != 0) {
					pkt[4] = 0x18;
					((HE_MESSAGE_HEADER*) pkt)->f_8.s32 =
						*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
					((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = -1;
					pkt[0x36] = 2;
					*(int*) (pkt + 0x70) = *(int*) (p + 4);
					ea = *(int*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].ptr_170;
					*(int*) (pkt + 0x58) = ea != 0 ? *(int*) (ea + 1) : -1;
					*(int*) (pkt + 0x90) = n;
					cm_SendLogAction("spionage");
					*(int*) (pkt + 0x94) = d2_GetControlValue(row2);
					cm_SendCopyEntityData(pkt);
					cm_SendTraceEnd("spionage");
					io_FormatTextBuffer(buf, 0x42bf, *(unsigned short*) p);
					d2_ShowModalMessageBox(buf, 0x100);
					d2_DialogCloseRequested = 1;
					ret = 1;
				}
				else if (d2_CurrentElementId == sel[1]) {
					d2_DialogCloseRequested = 1;
				}
			}
		}
	}
	d2_DestroyForm((int) h);
	d3_EndCameraAndUiMode();
	return ret;
}
