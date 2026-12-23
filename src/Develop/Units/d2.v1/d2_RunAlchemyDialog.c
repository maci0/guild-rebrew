/* Preserve the source order of the translation unit includes. */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
#include "Develop/Units/d3/d3_object.h"
#include <string.h>
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* txt_TextEntries[];
/* clang-format on */
extern int d2_RadioGroupItems[1];
extern int d2_WindowMetricsView[1];
#if defined(REBREW_GOLD)
extern char d2_Windows[];
#endif
#ifdef REBREW_GOLD
#endif

typedef struct {
	int key;
	char name[0x30];
	int head[4];
} HEAD_SET;
HEAD_SET* gm_FindOrAllocHeadSet(int, int);
void* d2_LoadForm(int, int, void*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(void*);
void d2_SetForm(void*, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_CreateRadioGroup(int n, ...);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
int io_FormatTextBuffer(char*, int, ...);
void d2_SetElementFont(int, int);
void d2_CreateButtonRow(int, int, void*, int, int, int);
void d2_SetElementEnabled(int, int);
int main_RunFrameLoop(int, int);
void d2_DestroyForm(void*);
int d2_DispatchAlchemyOrder(char*, ALCHEMY_DRAW_SLOT*, int);
void d2_ShowGreenMessageBox(void*, char*, int);

extern char str_Locations_Domizil_Alchemistry1[];
#define ADDR_67D370 ((int) &d2_CurrentElementId)
#define ADDR_679060 ((int) str_fmt_s)
#define ADDR_68B3F8 ((int) str_s_s)
#define ADDR_6A9380 ((int) str_Locations_Domizil_Alchemistry1)
#define ADDR_868060 ((int) gm_TownTable)
void d2_RunAlchemyDialog(int, int);
#define ADDR_5848B0 ((int) d2_RunAlchemyDialog)
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x56a570: paired native operands (D18) */
#define ADDR_14B5404 ((int) txt_TextEntries + 0x100e4)
#define ADDR_14B5428 ((int) txt_TextEntries + 0x10108)
#define ADDR_14B542C ((int) txt_TextEntries + 0x1010c)
#define ADDR_14B58E8 ((int) txt_TextEntries + 0x105c8)
#define ADDR_14B58EC ((int) txt_TextEntries + 0x105cc)
#define ADDR_14B58F0 ((int) txt_TextEntries + 0x105d0)
#define ADDR_14B58F4 ((int) txt_TextEntries + 0x105d4)
#define ADDR_14B5908 ((int) txt_TextEntries + 0x105e8)
#define ADDR_14B596C ((int) txt_TextEntries + 0x1064c)
#else
#define ADDR_14B5404 ((int) txt_TextEntries + 0x100e4)
#define ADDR_14B5428 ((int) txt_TextEntries + 0x10108)
#define ADDR_14B542C ((int) txt_TextEntries + 0x1010c)
#define ADDR_14B58E8 ((int) txt_TextEntries + 0x105c8)
#define ADDR_14B58EC ((int) txt_TextEntries + 0x105cc)
#define ADDR_14B58F0 ((int) txt_TextEntries + 0x105d0)
#define ADDR_14B58F4 ((int) txt_TextEntries + 0x105d4)
#define ADDR_14B5908 ((int) txt_TextEntries + 0x105e8)
#define ADDR_14B596C ((int) txt_TextEntries + 0x1064c)
#endif
#if defined(REBREW_GOLD)
/* Gold passes 16-bit coordinates; its records are 8 bytes shorter and keep 16-bit sizes. */
#define ALCHEMY_SHOW_TXT ((int (*)(short, short, char*, int)) d2_ShowTxt)
#define ALCHEMY_SHOW_TXT_INT ((int (*)(int, int, char*, int)) d2_ShowTxt)
#define ALCHEMY_ROW_Y row
#define ALCHEMY_ROW_Y2 (row + 2)
#define ALCHEMY_CTL_WIDTH(id) *(short*) ((unsigned int) d2_Controls + (id) * 0x2ec + 0x14)
#define ALCHEMY_CTL_5C(id) *(int*) ((unsigned int) d2_Controls + (id) * 0x2ec + 0x4c)
#define ALCHEMY_CTL_6C(id) *(int*) ((unsigned int) d2_Controls + (id) * 0x2ec + 0x5c)
#define ALCHEMY_LIST_WIDTH *(short*) ((int) d2_Windows + 8 + dlg.list_window * 0x3c4)
#else
#define ALCHEMY_SHOW_TXT d2_ShowTxt
#define ALCHEMY_SHOW_TXT_INT d2_ShowTxt
#define ALCHEMY_ROW_Y (i * 0x64 + 0x18)
#define ALCHEMY_ROW_Y2 (i * 0x64 + 0x1a)
#define ALCHEMY_CTL_WIDTH(id) *(int*) ((unsigned int) d2_Controls + (id) * 0x2f4 + 0x18)
#define ALCHEMY_CTL_5C(id) *(int*) ((unsigned int) d2_Controls + (id) * 0x2f4 + 0x5c)
#define ALCHEMY_CTL_6C(id) *(int*) ((unsigned int) d2_Controls + (id) * 0x2f4 + 0x6c)
#define ALCHEMY_LIST_WIDTH d2_WindowMetricsView[midx]
#endif
/* ADDRESS: GOLD 0x0057c1c0 */
/* ADDRESS: GOLDTL 0x5848b0 */
/* ADDRESS: GOLDDETL 0x0056a570 */
/* ADDRESS: GOLDDE 0x0057bf00 */
void d2_RunAlchemyDialog(char* a0)
{
	char msg[1024];
	char buf[256];
	int val[3];
	struct {
		void* form;
		int unused_04;
		int list_window;
		int unused_0c;
		int button_window;
		int unused_14;
		int unused_18;
		int group;
		int item[3];
	} dlg;
	ALCHEMY_DRAW_SLOT* rec[3];
	HEAD_SET* heads;
	int count;
	int i;
	int off;
	int y;
	int id;
#if defined(REBREW_GOLD)
	int row;
#else
	int midx;
#endif
	int confirm;
	int cancel;
	void* r;
	ALCHEMY_DRAW_SLOT* rp;

	count = 0;
	rec[0] = 0;
	rec[1] = 0;
	rec[2] = 0;
	heads = gm_FindOrAllocHeadSet(0, 0x52);
	for (i = 0; i < 3; i++) {
		r = ahm_GetDrawSlot(i);
		if (((ALCHEMY_DRAW_SLOT*) r)->is_active != 0) {
			rec[count] = r;
			val[count] = ahm_CalcRecipeScore(r);
			count++;
		}
	}
	if (count == 0) {
		io_FormatTextBuffer(msg, 0x404a, gm_ActiveTownIndex * 0x2f4 + ADDR_868060);
		d2_ShowGreenMessageBox(*(void**) ADDR_14B5404, msg, 0);
		d3_EndCameraAndUiMode();
		return;
	}
	dlg.form = d2_LoadForm(0, 0, (void*) ADDR_6A9380);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg.form);
	d2_SetForm(dlg.form, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg.form, 1);
	d2_SetForm(dlg.form, 2);
	dlg.list_window = d2_CurrentWindowId;
	d2_SetForm(dlg.form, 3);
	dlg.button_window = d2_CurrentWindowId;
	d2_SetForm(dlg.form, 1);
	io_AppendText((char*) (0x4039));
	d2_SetForm(dlg.form, 2);
	dlg.group = d2_CreateRadioGroup(0);
	for (i = 0, off = 0; i < count; i++, off += 4) {
#if defined(REBREW_GOLD)
		row = i * 0x64 + 0x18;
#endif
		*(int*) ((char*) dlg.item + off) = d2_AddElementToWindow(5, ALCHEMY_ROW_Y, 0x6c7, dlg.list_window);
		*(int*) ((char*) dlg.item + off) =
			d2_AddElementToWindow(7, ALCHEMY_ROW_Y2, heads->head[i % 2] + 0x639, dlg.list_window);
		ALCHEMY_CTL_5C(*(int*) ((char*) dlg.item + off)) = 1;
		d2_AddToRadioGroup(dlg.group, *(int*) ((char*) dlg.item + off));
		rp = *(ALCHEMY_DRAW_SLOT**) ((char*) rec + off);
		io_FormatTextBuffer(
			buf,
			ADDR_68B3F8,
			*(unsigned int*) (ADDR_14B5908 + rp->screen_y * 4),
			*(unsigned int*) (ADDR_14B596C + rp->screen_x * 4)
		);
		id = ALCHEMY_SHOW_TXT_INT(0, i * 0x64 + 1, buf, dlg.list_window);
#ifndef REBREW_GOLD
		midx = dlg.list_window * 0xF3;
#endif
		ALCHEMY_CTL_WIDTH(id) = ALCHEMY_LIST_WIDTH;
		ALCHEMY_CTL_6C(id) = 1;
		d2_SetElementFont(id, 0x54);
		io_FormatTextBuffer(buf, ADDR_679060, *(unsigned int*) ADDR_14B58E8);
		y = i * 0x64 + 0x17;
		id = ALCHEMY_SHOW_TXT(0x50, y, buf, dlg.list_window);
		ALCHEMY_CTL_WIDTH(id) = ALCHEMY_LIST_WIDTH - 0x50;
		d2_SetElementFont(id, 0x54);
		d2_DrawSegmentedBar(0x8c, y,(unsigned char) rp->player_prototype.essence_0, 0x4df);
		io_FormatTextBuffer(buf, ADDR_679060, *(unsigned int*) ADDR_14B58EC);
		y += 0xd;
		id = ALCHEMY_SHOW_TXT(0x50, y, buf, dlg.list_window);
		ALCHEMY_CTL_WIDTH(id) = ALCHEMY_LIST_WIDTH - 0x50;
		d2_SetElementFont(id, 0x54);
		d2_DrawSegmentedBar(0x8c, y,(unsigned char) rp->player_prototype.essence_1, 0x4df);
		io_FormatTextBuffer(buf, ADDR_679060, *(unsigned int*) ADDR_14B58F0);
		y += 0xd;
		id = ALCHEMY_SHOW_TXT(0x50, y, buf, dlg.list_window);
		ALCHEMY_CTL_WIDTH(id) = ALCHEMY_LIST_WIDTH - 0x50;
		d2_SetElementFont(id, 0x54);
		d2_DrawSegmentedBar(0x8c, y, (unsigned char) rp->player_prototype.essence_2, 0x4df);
		io_FormatTextBuffer(buf, ADDR_679060, *(unsigned int*) ADDR_14B58F4);
		y += 0xd;
		id = ALCHEMY_SHOW_TXT(0x50, y, buf, dlg.list_window);
		ALCHEMY_CTL_WIDTH(id) = ALCHEMY_LIST_WIDTH - 0x50;
		d2_SetElementFont(id, 0x54);
		d2_DrawSegmentedBar(0x8c, y,(unsigned char) rp->player_prototype.essence_3, 0x4df);
		io_FormatTextBuffer(buf, 0x403f, (unsigned char) rp->player_prototype.alchemist_kind);
		y = i * 0x64 + 0x16;
		id = ALCHEMY_SHOW_TXT(0xfa, y, buf, dlg.list_window);
		ALCHEMY_CTL_WIDTH(id) = ALCHEMY_LIST_WIDTH - 0xfa;
		io_FormatTextBuffer(buf, 0x4040, ahm_CalcRecipeScore(rp));
		y += 0xd;
		id = ALCHEMY_SHOW_TXT(0xfa, y, buf, dlg.list_window);
		ALCHEMY_CTL_WIDTH(id) = ALCHEMY_LIST_WIDTH - 0xfa;
		io_FormatTextBuffer(buf, 0x4041, rp->player_prototype.recipe_object_id * 2 + 0x9a8);
		y += 0xd;
		id = ALCHEMY_SHOW_TXT(0xfa, y, buf, dlg.list_window);
		ALCHEMY_CTL_WIDTH(id) = ALCHEMY_LIST_WIDTH - 0xfa;
	}
	d2_SetForm(dlg.form, 3);
	{
		int buttons[2];

		d2_CreateButtonRow(dlg.button_window, 0, buttons, 2, *(int*) ADDR_14B5428, *(int*) ADDR_14B542C);
		confirm = buttons[0];
		cancel = buttons[1];
	}
	d2_DialogButtonAction = -1;
	do {
		d2_SetElementEnabled(confirm, d2_RadioGroupItems[dlg.group * 0x23] != -1 && i != 0);
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == confirm) {
				for (id = 0; id < 3; id++) {
					if (d2_RadioGroupItems[dlg.group * 0x23] == id) {
						if (d2_DispatchAlchemyOrder(a0, rec[id], val[id])) {
							d2_DialogCloseRequested = 1;
						}
					}
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_RunAlchemyDialog, 0x677c7));
	d2_ClearRadioGroup(dlg.group);
	d2_DestroyForm(dlg.form);
	d3_EndCameraAndUiMode();
}
