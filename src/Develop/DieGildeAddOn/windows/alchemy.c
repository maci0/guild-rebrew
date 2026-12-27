/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Units/units_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d3/d3_object.h"
#include <string.h>
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"
/* clang-format on */

#if defined(REBREW_GOLD)
/* Gold passes 16-bit coordinates; its records are 8 bytes shorter and keep 16-bit sizes. */
#define ALCHEMY_SHOW_TXT ((int (*)(short, short, char*, int)) d2_ShowTxt)
#define ALCHEMY_SHOW_TXT_INT ((int (*)(int, int, char*, int)) d2_ShowTxt)
#define ALCHEMY_ROW_Y row
#define ALCHEMY_ROW_Y2 (row + 2)
#define ALCHEMY_CTL_WIDTH(id) *(short*) ((unsigned int) d2_GuiElementTable + (id) * 0x2ec + 0x14)
#define ALCHEMY_CTL_5C(id) *(int*) ((unsigned int) d2_GuiElementTable + (id) * 0x2ec + 0x4c)
#define ALCHEMY_CTL_6C(id) *(int*) ((unsigned int) d2_GuiElementTable + (id) * 0x2ec + 0x5c)
#define ALCHEMY_LIST_WIDTH *(short*) ((int) ((Win_1015f40*) d2_FramePool.d2_Windows) + 8 + dlg.list_window * 0x3c4)
#else
#define ALCHEMY_SHOW_TXT d2_ShowTxt
#define ALCHEMY_SHOW_TXT_INT d2_ShowTxt
#define ALCHEMY_ROW_Y (i * 0x64 + 0x18)
#define ALCHEMY_ROW_Y2 (i * 0x64 + 0x1a)
#define ALCHEMY_CTL_WIDTH(id) *(int*) ((unsigned int) d2_GuiElementTable + (id) * 0x2f4 + 0x18)
#define ALCHEMY_CTL_5C(id) *(int*) ((unsigned int) d2_GuiElementTable + (id) * 0x2f4 + 0x5c)
#define ALCHEMY_CTL_6C(id) *(int*) ((unsigned int) d2_GuiElementTable + (id) * 0x2f4 + 0x6c)
#define ALCHEMY_LIST_WIDTH ((int*) ((char*) d2_FramePool.d2_Windows + 0xc))[midx]
#endif

#if defined(REBREW_GOLD)
#define WINDOW_WIDTH(windows, index) (((D2_WIN*) (windows))[(index)].width)
#else
#define WINDOW_WIDTH(windows, index) (((Screen*) (windows))[(index)].xc)
#define D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog D2_CONTROL_TL
#endif

#if defined(REBREW_GOLD)
#define MAIN_WINDOW_WIDTH (*window_width)
#else
#define MAIN_WINDOW_WIDTH (((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[ids[1]].width)
#endif

typedef struct {
	int key;
	char name[0x30];
	int head[4];
} HEAD_SET;

typedef unsigned char u8;

typedef unsigned short u16;

struct BUILDING_RECORD;

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x18];
	int x18;
	char pad1c[0x40];
	int x5c;
	char pad60[0xc];
	int x6c;
	char pad70[0x280];
	int x2f0;
} Ctl;

/* SIZE 0x3cc */
typedef struct {
	char pad0[0xc];
	int xc;
	char pad10[0x3cc - 0x10];
} Screen;

/* Workshop recipe slots: twelve header bytes, then six object/progress pairs. */
typedef struct {
	int object_id;
	float progress;
} AlchemyRecordEntry;

typedef struct {
	int header[3];
	AlchemyRecordEntry entries[6];
} AlchemyRecords;

#if defined(REBREW_GOLD)
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x4c - 0x16];
	int value_05c;
	char pad50[0x5c - 0x50];
	int value_06c;
	char pad60[0x2e8 - 0x60];
	void* associated_object;
} D2_CONTROL_TL;

typedef struct D2_WIN {
	char pad00[0x08];
	short width;
	char pad0a[0x3c4 - 0x0a];
} D2_WIN;

#endif
/* SIZE 0xf8 */
typedef struct {
	int h0;
	unsigned char kind;
	char p5[3];
	int owner;
	int entity;
	char p10[0x18];
	pos14_7f4c00 timestamp;

	unsigned char flag;
	char p37[0x21];
	int v58;
	int v5c;
	char p60[8];
	int v68;
	char p6c[0x8c];
} Msg;

/* SIZE 0xf8 */
typedef struct {
	int h0;
	unsigned char kind;
	char p5[3];
	int owner;
	int entity;
	char p10[0x18];
	pos14_7f4c00 timestamp;

	unsigned char flag;
	char p37[0x21];
	int v58;
	int v5c;
	int v60;
	int v64;
	int v68;
	char p6c[0x8c];
} Msg_d2_SendAlchemyResearch;

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x18];
	int x18;
	char pad1c[0x6c - 0x1c];
	int x6c;
	char pad70[0x2f4 - 0x70];
} Ctl_d2_RunAlchemistryWorkshopDialog;

#if defined(REBREW_GOLD)
typedef struct D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog {
	char pad00[0x14];
	short width;
	char pad16[0x5c - 0x16];
	int value_06c;
	char pad60[0x2ec - 0x60];
} D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog;

#endif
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
	int who;
	int other;
	char pad60[8];
	int delay;
	char pad6c[0x8c];
};

HEAD_SET* gm_FindOrAllocHeadSet(int, int);
void* d2_LoadForm(int, int, void*);
void d2_SetOverlayAnimation(int, int);
void d2_SetForm(void*, int);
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
int main_RunFrameLoop(int, int);
int d2_DispatchAlchemyOrder(char*, ALCHEMY_DRAW_SLOT*, int);
void d2_ShowGreenMessageBox(void*, char*, int);
void* ahm_GetWorkshopOwner(struct BUILDING_RECORD* building);
int gm_CheckEntityStock(void* tbl, int amount, char item_id);
int d2_ShowModalMessageBox(void* buf, int a2);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
extern char* d2_CurrentWindow;
void d2_UpdateRadioGroup(int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);

#if defined(REBREW_GOLD)
#endif
unsigned short gm_RandomMod(int);
void cm_SendCopyEntityData(Msg*);
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, char* text, int windowId);
int d2_GetWindowListItem(int, int, int);
void d2_SetFormVisibility(int, int);
int gm_AmountToUnits(int, unsigned char);
int d2_GetControlValue(int);
int gm_ConvertUnitsToAmount(int, unsigned char);
void ahm_SendSetFloatValue(char*, float);

#if defined(REBREW_GOLD)
#endif
/* ADDRESS: GOLD 0x0057c1c0 */
/* ADDRESS: GOLDTL 0x5848b0 */
/* ADDRESS: GOLDDETL 0x0056a570 */
/* ADDRESS: GOLDDE 0x0057bf00 */
void d2_RunAlchemyDialog(char* building)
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
		io_FormatTextBuffer(msg, 0x404a, gm_ActiveTownIndex * 0x2f4 + ((int) gm_TownBaseBlock.gm_TownTable));
		d2_ShowGreenMessageBox(*(void**) ((int) txt_TextTable.txt_TextEntries + 0x100e4), msg, 0);
		d3_EndCameraAndUiMode();
		return;
	}
	dlg.form = d2_LoadForm(0, 0, (void*) ((int) "Locations\\Domizil\\Alchemistry1"));
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows((int) dlg.form);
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
			((int) "%s %s"),
			*(unsigned int*) (((int) txt_TextTable.txt_TextEntries + 0x105e8) + rp->screen_y * 4),
			*(unsigned int*) (((int) txt_TextTable.txt_TextEntries + 0x1064c) + rp->screen_x * 4)
		);
		id = ALCHEMY_SHOW_TXT_INT(0, i * 0x64 + 1, buf, dlg.list_window);
#ifndef REBREW_GOLD
		midx = dlg.list_window * 0xF3;
#endif
		ALCHEMY_CTL_WIDTH(id) = ALCHEMY_LIST_WIDTH;
		ALCHEMY_CTL_6C(id) = 1;
		d2_SetElementFont(id, 0x54);
		io_FormatTextBuffer(buf, ((int) str_fmt_s), *(unsigned int*) ((int) txt_TextTable.txt_TextEntries + 0x105c8));
		y = i * 0x64 + 0x17;
		id = ALCHEMY_SHOW_TXT(0x50, y, buf, dlg.list_window);
		ALCHEMY_CTL_WIDTH(id) = ALCHEMY_LIST_WIDTH - 0x50;
		d2_SetElementFont(id, 0x54);
		d2_DrawSegmentedBar(0x8c, y, (unsigned char) rp->player_prototype.essence_0, 0x4df);
		io_FormatTextBuffer(buf, ((int) str_fmt_s), *(unsigned int*) ((int) txt_TextTable.txt_TextEntries + 0x105cc));
		y += 0xd;
		id = ALCHEMY_SHOW_TXT(0x50, y, buf, dlg.list_window);
		ALCHEMY_CTL_WIDTH(id) = ALCHEMY_LIST_WIDTH - 0x50;
		d2_SetElementFont(id, 0x54);
		d2_DrawSegmentedBar(0x8c, y, (unsigned char) rp->player_prototype.essence_1, 0x4df);
		io_FormatTextBuffer(buf, ((int) str_fmt_s), *(unsigned int*) ((int) txt_TextTable.txt_TextEntries + 0x105d0));
		y += 0xd;
		id = ALCHEMY_SHOW_TXT(0x50, y, buf, dlg.list_window);
		ALCHEMY_CTL_WIDTH(id) = ALCHEMY_LIST_WIDTH - 0x50;
		d2_SetElementFont(id, 0x54);
		d2_DrawSegmentedBar(0x8c, y, (unsigned char) rp->player_prototype.essence_2, 0x4df);
		io_FormatTextBuffer(buf, ((int) str_fmt_s), *(unsigned int*) ((int) txt_TextTable.txt_TextEntries + 0x105d4));
		y += 0xd;
		id = ALCHEMY_SHOW_TXT(0x50, y, buf, dlg.list_window);
		ALCHEMY_CTL_WIDTH(id) = ALCHEMY_LIST_WIDTH - 0x50;
		d2_SetElementFont(id, 0x54);
		d2_DrawSegmentedBar(0x8c, y, (unsigned char) rp->player_prototype.essence_3, 0x4df);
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

		d2_CreateButtonRow(
			dlg.button_window,
			0,
			buttons,
			2,
			*(int*) ((int) txt_TextTable.txt_TextEntries + 0x10108),
			*(int*) ((int) txt_TextTable.txt_TextEntries + 0x1010c)
		);
		confirm = buttons[0];
		cancel = buttons[1];
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		d2_SetElementEnabled(
			confirm,
			((int*) ((char*) &d2_FramePool.d2_RadioGroups + 0x8))[dlg.group * 0x23] != -1 && i != 0
		);
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == confirm) {
				for (id = 0; id < 3; id++) {
					if (((int*) ((char*) &d2_FramePool.d2_RadioGroups + 0x8))[dlg.group * 0x23] == id) {
						if (d2_DispatchAlchemyOrder(building, rec[id], val[id])) {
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
	d2_DestroyForm((int) dlg.form);
	d3_EndCameraAndUiMode();
}
#if defined(REBREW_GOLD)
#endif

/* ADDRESS: GOLDTL 0x00584f00 */
/* ADDRESS: GOLDDETL 0x0056abc0 */
/* ADDRESS: GOLD 0x0057c820 */
/* ADDRESS: GOLDDE 0x0057c560 */
int d2_DispatchAlchemyOrder(char* building, ALCHEMY_DRAW_SLOT* order, int cost)
{
	char buf[0x200];
	int r;
	void* h;

	h = ahm_GetWorkshopOwner((struct BUILDING_RECORD*) building);
	if (gm_CheckEntityStock(
			(void*) (540 * gm_LocalPlayerSlot + (int) ((char*) spiel_ActorSlots.gm_EntitySlotTable)),
			cost,
			gm_ActiveTownIndex
		) != 0) {
		if (h != 0) {
			d2_ShowModalMessageBox((void*) *(int*) ((int) txt_TextTable.txt_TextEntries + 0x10120), 0x100);
		}
		else {
			io_FormatTextBuffer(
				buf,
				0x4044,
				*(int*) (((int) txt_TextTable.txt_TextEntries + 0x105e8) + order->screen_y * 4),
				*(int*) (((int) txt_TextTable.txt_TextEntries + 0x1064c) + order->screen_x * 4)
			);
			if (d2_ShowModalMessageBox(buf, 1) != 0) {
				r = ahm_DispatchAlchemistCommand(building, order);
				while (r != -1 && cm_GetCommandStatus(r) == 0) {
					main_RunFrameLoop(0, 0x20007);
				}
				if (cm_GetCommandStatus(r) == 1) {
					ahm_ClearDrawSlot(order);
					cm_RequestMoveCredits(
						-1,
						*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + 540 * gm_LocalPlayerSlot),
						gm_ActiveTownIndex,
						cost
					);
					return 1;
				}
			}
		}
	}
	return 0;
}

#if defined(REBREW_GOLD)
#define d2_AddElementToWindow ((int (*)(int, int, int, int)) d2_AddElementToWindow)
#endif
/* ADDRESS: GOLD 0x0057c950 */
/* ADDRESS: GOLDTL 0x00585030 */
/* ADDRESS: GOLDDETL 0x0056acf0 */
/* ADDRESS: GOLDDE 0x0057c690 */
void d2_ShowAlchemyFormulaBook(int alchemyObjectArg)
{
	char* e;
	char* data;
	AlchemyRecords* records;
	/* 0: form, 1: window, 2 and 3: buttons, 4: radio group, 5..10: recipes */
	int ids[11];
	int two[2];
	int owner;
	char buf[2][0x100];
	AlchemyRecordEntry* src;
	int stamp;
	int prev;
	int sel;
	float frac;
	int count;
	int i;
	int dlg;
	int txt;
	int id;
	int* p;

	e = (char*) alchemyObjectArg;
	data = ahm_GetWorkshopOwner((struct BUILDING_RECORD*) alchemyObjectArg);
	records = *(AlchemyRecords**) (e + 0x65);
	prev = he_GetActionProgress(e, &owner, &frac, 0);
	stamp = gm_GameTicks;
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	ids[0] = (int) d2_LoadForm(0, 0, "Locations\\Domizil\\Alchemistry2");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(ids[0]);
	d2_SetForm((void*) ids[0], 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm((void*) ids[0], 2);
	ids[1] = d2_CurrentWindowId;
	d2_SetForm((void*) ids[0], 1);
	io_AppendText((char*) (0x404f));
	if (data == 0) {
		d2_SetForm((void*) ids[0], 2);
		io_AppendText((char*) (0x4051), 0x182);
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((int) d2_ShowAlchemyFormulaBook, 0x677c7) != 0);
		d2_DestroyForm(ids[0]);
		return;
	}
	d2_SetForm((void*) ids[0], 3);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		two,
		2,
		(int) txt_TextTable.txt_TextEntries[16467],
		(int) txt_TextTable.txt_TextEntries[16468]
	);
	ids[2] = two[0];
	ids[3] = two[1];
	d2_SetForm((void*) ids[0], 2);
	io_AppendText(str_dollar_C);
	ids[4] = d2_CreateRadioGroup(0);
	count = 0;
	src = records->entries;
	p = &ids[5];
	for (i = 0; i < 6; i++, src++) {
		if (src->object_id != 0) {
			int x;
			int y;

			x = (count & 1) * 0xf0 + 10;
			y = (count / 2) * 0x50 + 10;
			id = d2_AddElementToWindow(x, y, src->object_id + 0xdf, ids[1]);
			*p = id;
			((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_05c = 1;
			((D2_CONTROL_TL*) d2_GuiElementTable)[id].associated_object =
				&((OBJECT_PROTOTYPE*) lpObjektePROT)[src->object_id];
			d2_AddToRadioGroup(ids[4], id);
			io_FormatTextBuffer(buf[0], (int) str_fmt_s, src->object_id * 2 + 0x9a8);
			id = d2_ShowTxt(x + 0x3c, y + 5, buf[0], ids[1]);
			((D2_CONTROL_TL*) d2_GuiElementTable)[id].width =
				WINDOW_WIDTH(((D2_WIN*) d2_FramePool.d2_Windows), ids[1]) / 2 - 10;
			d2_SetElementFont(id, 0x54);
			d2_DrawSegmentedBar(x + 0x3c, y + 0x19, src->progress * 252.0f, 0x4df);
			count++;
			p++;
		}
	}
	do {
		sel = he_GetActionProgress(e, &owner, &frac, 0);
		d2_SetForm((void*) ids[0], 4);
		io_AppendText(str_dollar_C);
		if (sel != 0) {
			dlg = d2_AddWindowValueGauge(
				(WINDOW_WIDTH(d2_CurrentWindow, 0) - 0x12c) / 2,
				0x12,
				0x12c,
				0,
				0x64,
				0x75,
				0x42,
				d2_CurrentWindowId
			);
			if (sel == 1) {
				io_FormatTextBuffer(buf[0], 0x404b);
			}
			else if (sel == 2) {
				io_FormatTextBuffer(buf[0], 0x404c, owner * 2 + 0x9a8);
			}
			else if (sel == 3) {
				io_FormatTextBuffer(buf[0], 0x404d, owner + 0x4172);
			}
			txt = d2_ShowTxt(0, 0, buf[0], d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_GuiElementTable)[txt].width = WINDOW_WIDTH(d2_CurrentWindow, 0);
			((D2_CONTROL_TL*) d2_GuiElementTable)[txt].value_06c = 1;
			d2_SetElementFont(txt, 0x54);
			d2_SetElementValue(dlg, 0, 0x64, (int) (frac * 100.0f));
		}
		p = &((List8c_102cbc8*) ((int*) ((char*) &d2_FramePool.d2_RadioGroups + 0x8)))[ids[4]].n;
		d2_SetElementEnabled(
			ids[3],
			((List8c_102cbc8*) ((int*) ((char*) &d2_FramePool.d2_RadioGroups + 0x8)))[ids[4]].n != -1 && count != 0 &&
				sel == 0
		);
		d2_SetElementEnabled(ids[2], sel == 0);
		if (sel != prev || gm_GameTicks > (unsigned int) (stamp + 0x32)) {
			two[0] = *p;
			stamp = gm_GameTicks;
			prev = sel;
			d2_ClearRadioGroup(ids[4]);
			d2_SetForm((void*) ids[0], 2);
			io_AppendText(str_dollar_C);
			ids[4] = d2_CreateRadioGroup(0);
			count = 0;
			src = records->entries;
			p = &ids[5];
			for (i = 0; i < 6; i++, src++) {
				if (src->object_id != 0) {
					int x;
					int y;
					int id;

					x = (count & 1) * 0xf0 + 10;
					y = (count / 2) * 0x50 + 10;
					id = d2_AddElementToWindow(x, y, src->object_id + 0xdf, ids[1]);
					*p = id;
					((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_05c = 1;
					((D2_CONTROL_TL*) d2_GuiElementTable)[id].associated_object =
						&((OBJECT_PROTOTYPE*) lpObjektePROT)[src->object_id];
					d2_AddToRadioGroup(ids[4], id);
					io_FormatTextBuffer(buf[1], (int) str_fmt_s, src->object_id * 2 + 0x9a8);
					id = d2_ShowTxt(x + 0x3c, y + 5, buf[1], ids[1]);
					((D2_CONTROL_TL*) d2_GuiElementTable)[id].width =
						WINDOW_WIDTH(((D2_WIN*) d2_FramePool.d2_Windows), ids[1]) / 2 - 10;
					d2_SetElementFont(id, 0x54);
					d2_DrawSegmentedBar(x + 0x3c, y + 0x19, src->progress * 252.0f, 0x4df);
					count++;
					p++;
				}
			}
			((List8c_102cbc8*) ((int*) ((char*) &d2_FramePool.d2_RadioGroups + 0x8)))[ids[4]].n = two[0];
			p = &((List8c_102cbc8*) ((int*) ((char*) &d2_FramePool.d2_RadioGroups + 0x8)))[ids[4]].n;
			d2_UpdateRadioGroup(ids[4]);
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ids[3]) {
				for (i = 0; i < 6; i++) {
					if (*p != i) {
						continue;
					}
					if (ahm_PickRandomUnknownRecipe((int) data) != 0) {
						he_SendEvent096(e, (int*) records, i);
					}
					else {
						d2_ShowModalMessageBox((void*) txt_TextTable.txt_TextEntries[16816], 0);
					}
				}
			}
			else if (d2_CurrentElementId == ids[2]) {
				d2_SendAlchemyResearch(e, (int*) records);
			}
		}
	} while (main_RunFrameLoop((int) d2_ShowAlchemyFormulaBook, 0x677c7) != 0);
	d2_ClearRadioGroup(ids[4]);
	d2_DestroyForm(ids[0]);
	d3_EndCameraAndUiMode();
}
#if defined(REBREW_GOLD)
#undef d2_AddElementToWindow
#endif

/* ADDRESS: GOLDDETL 0x0056b420 */
/* ADDRESS: GOLDDE 0x0057cde0 */
int he_SendEvent096(char* e, int* list, int idx)
{
	int x;
	int y;
	Msg msg;

	if (he_GetActionProgress(e, &x, (float*) &y, 0) != 0) {
		return 0;
	}
	memset(&msg, 0, sizeof(msg));
	msg.kind = 0x96;
	msg.owner =
		((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[*(unsigned short*) (e + 0x27)].entity_id;
	msg.entity = *(int*) (e + 1);
	msg.timestamp.a = (*(int*) &gm_ClockTimestampNow);
	msg.timestamp.b = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	msg.timestamp.c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	msg.timestamp.d = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	msg.flag = 1;
	msg.v5c = list[idx * 2 + 3];
	msg.v58 = list[0];
	msg.v68 = gm_RandomMod(0x5a0) + 1000;
	cm_SendCopyEntityData((Msg*) &msg);
	return 1;
}

/* ADDRESS: GOLDDETL 0x0056b510 */
/* ADDRESS: GOLDDE 0x0057ced0 */
int d2_SendAlchemyResearch(char* e, int* list)
{
	int x;
	int y;
	Msg_d2_SendAlchemyResearch msg;

	if (he_GetActionProgress(e, &x, (float*) &y, 0) != 0) {
		return 0;
	}
	memset(&msg, 0, sizeof(msg));
	msg.kind = 0x95;
	msg.owner = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + *(unsigned short*) (e + 0x27) * 540 + 4);
	msg.entity = *(int*) (e + 1);
	msg.timestamp.a = (*(int*) &gm_ClockTimestampNow);
	msg.timestamp.b = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	msg.timestamp.c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	msg.timestamp.d = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	msg.flag = 1;
	msg.v58 = *list;
	msg.v64 = *list;
	cm_SendCopyEntityData((Msg*) &msg);
	return 1;
}

#if defined(REBREW_GOLD)
#define d2_AddElementToWindow ((int (*)(int, int, int, int)) d2_AddElementToWindow)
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

	workshop_owner = ahm_GetWorkshopOwner((struct BUILDING_RECORD*) e);
	workshop = *(int**) (e + 0x65);
	progress.initial_kind = he_GetActionProgress(e, &progress.owner, &progress.fraction, 0);
	progress.initial_tick = gm_GameTicks;
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	memset(ids, -1, 0x24);
	ids[0] = (int) d2_LoadForm(0, 0, "Locations\\Domizil\\Alchemistry3");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(ids[0]);
	d2_SetForm((void*) ids[0], 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm((void*) ids[0], 2);
	ids[1] = d2_CurrentWindowId;
	d2_SetForm((void*) ids[0], 1);
	io_AppendText((char*) (0x4039));
	if (workshop_owner == 0) {
		d2_SetForm((void*) ids[0], 2);
		io_AppendText((char*) (0x4051), 0x182);
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((int) d2_ShowAlchemyFormulaBook, 0x677c7) != 0);
		d2_DestroyForm(ids[0]);
		return;
	}
	d2_SetForm((void*) ids[0], 2);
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
	io_FormatTextBuffer(label, (int) "%s %s", workshop_owner + 0x30, workshop_owner + 0x40);
	text_id = d2_ShowTxt(0, 0, label, ids[1]);
#ifdef REBREW_GOLD
	window_width = &((D2_WIN*) d2_FramePool.d2_Windows)[ids[1]].width;
	control_offset = text_id * sizeof(D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog);
	((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) ((char*) d2_GuiElementTable + control_offset))->width =
		MAIN_WINDOW_WIDTH;
	((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) ((char*) d2_GuiElementTable + control_offset))->value_06c = 1;
#else
	((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[text_id].width = MAIN_WINDOW_WIDTH;
	((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[text_id].value_06c = 1;
#endif
	d2_SetElementFont(text_id, 0x53);
	io_FormatTextBuffer(label, 0x403f, *(unsigned short*) (workshop_owner + 0xa));
	text_id = d2_ShowTxt(0x12c, 0x64, label, ids[1]);
	d2_SetElementFont(text_id, 0x53);
	((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[text_id].value_06c = 1;
	((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[text_id].width = 0xc8;
	io_FormatTextBuffer(label, 0x4040, ahm_CalcWorkshopOutputScore(e));
	text_id = d2_ShowTxt(0x12c, 0x82, label, ids[1]);
	d2_SetElementFont(text_id, 0x53);
#ifdef REBREW_GOLD
	control_offset = text_id * sizeof(D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog);
	((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) ((char*) d2_GuiElementTable + control_offset))->value_06c = 1;
	((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) ((char*) d2_GuiElementTable + control_offset))->width = 0xc8;
#else
	((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[text_id].value_06c = 1;
	((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[text_id].width = 0xc8;
#endif
	io_FormatTextBuffer(label, (int) "%s", txt_TextTable.txt_TextEntries[0x4172]);
	ids[4] = d2_AddWindowTextButton(0x14a, 0xbe, 0xc5, txt_TextTable.txt_TextEntries[0x42f9], ids[1]);
	d2_SetElementWidth(ids[4], MAIN_WINDOW_WIDTH / 3 - 0x14);
	d2_SetElementFont(ids[4], 0x54);
	io_FormatTextBuffer(label, (int) "%s", txt_TextTable.txt_TextEntries[0x4172]);
	ids[5] = d2_AddWindowTextButton(10, 0x64, 0xc5, label, ids[1]);
	d2_SetElementWidth(ids[5], MAIN_WINDOW_WIDTH / 3 - 0x14);
	d2_SetElementFont(ids[5], 0x54);
	d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0x68, *((unsigned char*) workshop + 8), 0x4df);
	io_FormatTextBuffer(label, (int) "%s", txt_TextTable.txt_TextEntries[0x4173]);
	ids[6] = d2_AddWindowTextButton(10, 0x82, 0xc5, label, ids[1]);
	d2_SetElementWidth(ids[6], MAIN_WINDOW_WIDTH / 3 - 0x14);
	d2_SetElementFont(ids[6], 0x54);
	d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0x86, *((unsigned char*) workshop + 9), 0x4df);
	io_FormatTextBuffer(label, (int) "%s", txt_TextTable.txt_TextEntries[0x4174]);
	ids[7] = d2_AddWindowTextButton(10, 0xa0, 0xc5, label, ids[1]);
	d2_SetElementWidth(ids[7], MAIN_WINDOW_WIDTH / 3 - 0x14);
	d2_SetElementFont(ids[7], 0x54);
	d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0xa4, *((unsigned char*) workshop + 10), 0x4df);
	io_FormatTextBuffer(label, (int) "%s", txt_TextTable.txt_TextEntries[0x4175]);
	ids[8] = d2_AddWindowTextButton(10, 0xbe, 0xc5, label, ids[1]);
	d2_SetElementWidth(ids[8], MAIN_WINDOW_WIDTH / 3 - 0x14);
	d2_SetElementFont(ids[8], 0x54);
	d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0xc2, *((unsigned char*) workshop + 11), 0x4df);
	d2_SetForm((void*) ids[0], 3);
	ids[3] = d2_GetWindowListItem(ids[0], 3, io_AppendText((char*) (0x4049)));
	do {
		action_kind = he_GetActionProgress(e, &progress.owner, &progress.fraction, 0);
		d2_SetForm((void*) ids[0], 4);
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
				io_FormatTextBuffer(progress_text, 0x404b);
			}
			else if (action_kind == 2) {
				io_FormatTextBuffer(progress_text, 0x404c, progress.owner * 2 + 0x9a8);
			}
			else if (action_kind == 3) {
				io_FormatTextBuffer(progress_text, 0x404d, progress.owner + 0x4172);
			}
			text_id = d2_ShowTxt(0, 0, progress_text, d2_CurrentWindowId);
#ifdef REBREW_GOLD
			((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[text_id].width =
				((D2_WIN*) d2_CurrentWindow)->width;
			((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[text_id].value_06c = 1;
#else
			control_offset = text_id * sizeof(D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog);
			((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) ((char*) d2_GuiElementTable + control_offset))->width =
				((D2_WIN*) d2_CurrentWindow)->width;
			((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) ((char*) d2_GuiElementTable + control_offset))
				->value_06c = 1;
#endif
			d2_SetElementFont(text_id, 0x54);
			d2_SetElementValue(*gauge_id, 0, 0x64, (int) (progress.fraction * 100.0f));
		}
		if (action_kind != progress.initial_kind || gm_GameTicks > (unsigned int) (progress.initial_tick + 0x32)) {
			workshop_owner = ahm_GetWorkshopOwner((struct BUILDING_RECORD*) e);
			if (workshop_owner == 0) {
				d2_DialogCloseRequested = 1;
				main_RunFrameLoop((int) d2_RunAlchemistryWorkshopDialog, 0x20007);
				d2_DestroyForm(ids[0]);
				return;
			}
			d2_SetForm((void*) ids[0], 2);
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
			io_FormatTextBuffer(label, (int) "%s %s", workshop_owner + 0x30, workshop_owner + 0x40);
#if defined(REBREW_GOLD)
			text_id = d2_ShowTxt(0, 0, label, ids[1]);
			((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[text_id].width = MAIN_WINDOW_WIDTH;
			((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[text_id].value_06c = 1;
			d2_SetElementFont(text_id, 0x53);
#else
			ids[9] = d2_ShowTxt(0, 0, label, ids[1]);
			((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[ids[9]].width = MAIN_WINDOW_WIDTH;
			((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[ids[9]].value_06c = 1;
			d2_SetElementFont(ids[9], 0x53);
#endif
			io_FormatTextBuffer(label, 0x403f, *(unsigned short*) (workshop_owner + 0xa));
			text_id = d2_ShowTxt(0x12c, 0x64, label, ids[1]);
			d2_SetElementFont(text_id, 0x53);
			((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[text_id].value_06c = 1;
			((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[text_id].width = 0xc8;
			io_FormatTextBuffer(label, 0x4040, ahm_CalcWorkshopOutputScore(e));
			text_id = d2_ShowTxt(0x12c, 0x82, label, ids[1]);
			d2_SetElementFont(text_id, 0x53);
			((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[text_id].value_06c = 1;
			((D2_CONTROL_TL_d2_RunAlchemistryWorkshopDialog*) d2_GuiElementTable)[text_id].width = 0xc8;
			io_FormatTextBuffer(label, (int) "%s", txt_TextTable.txt_TextEntries[0x4172]);
			ids[4] = d2_AddWindowTextButton(0x14a, 0xbe, 0xc5, txt_TextTable.txt_TextEntries[0x42f9], ids[1]);
			d2_SetElementWidth(ids[4], MAIN_WINDOW_WIDTH / 3 - 0x14);
			d2_SetElementFont(ids[4], 0x54);
			io_FormatTextBuffer(label, (int) "%s", txt_TextTable.txt_TextEntries[0x4172]);
			ids[5] = d2_AddWindowTextButton(10, 0x64, 0xc5, label, ids[1]);
			d2_SetElementWidth(ids[5], MAIN_WINDOW_WIDTH / 3 - 0x14);
			d2_SetElementFont(ids[5], 0x54);
			d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0x68, *((unsigned char*) workshop + 8), 0x4df);
			io_FormatTextBuffer(label, (int) "%s", txt_TextTable.txt_TextEntries[0x4173]);
			ids[6] = d2_AddWindowTextButton(10, 0x82, 0xc5, label, ids[1]);
			d2_SetElementWidth(ids[6], MAIN_WINDOW_WIDTH / 3 - 0x14);
			d2_SetElementFont(ids[6], 0x54);
			d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0x86, *((unsigned char*) workshop + 9), 0x4df);
			io_FormatTextBuffer(label, (int) "%s", txt_TextTable.txt_TextEntries[0x4174]);
			ids[7] = d2_AddWindowTextButton(10, 0xa0, 0xc5, label, ids[1]);
			d2_SetElementWidth(ids[7], MAIN_WINDOW_WIDTH / 3 - 0x14);
			d2_SetElementFont(ids[7], 0x54);
			d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0xa4, *((unsigned char*) workshop + 10), 0x4df);
			io_FormatTextBuffer(label, (int) "%s", txt_TextTable.txt_TextEntries[0x4175]);
			ids[8] = d2_AddWindowTextButton(10, 0xbe, 0xc5, label, ids[1]);
			d2_SetElementWidth(ids[8], MAIN_WINDOW_WIDTH / 3 - 0x14);
			d2_SetElementFont(ids[8], 0x54);
			d2_DrawSegmentedBar(MAIN_WINDOW_WIDTH / 3 + 0xa, 0xc2, *((unsigned char*) workshop + 11), 0x4df);
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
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
	} while (main_RunFrameLoop((int) d2_RunAlchemistryWorkshopDialog, 0x677c7) != 0);
	d2_DestroyForm(ids[0]);
	d3_EndCameraAndUiMode();
}
#if defined(REBREW_GOLD)
#undef d2_AddElementToWindow
#endif

/* ADDRESS: GOLDDETL 0x0056c2b0 */
/* ADDRESS: GOLDDE 0x0057dc50 */
int d2_RunDomizilSkillConfirmDialog(char* entity, int* who, int kind)
{
	int item_idx;
	int yes;
	int no;
	int unused_b;
	struct msg msg;
	int dlg;
	int ok;

	ok = 1;
	if (he_GetActionProgress(entity, &item_idx, (float*) &unused_b, 0) != 0) {
		ok = 0;
	}
	if (kind == 3) {
		ok = 0;
	}
	dlg = (int) d2_LoadForm(0, 0, "Locations\\Domizil\\skill");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm((void*) dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm((void*) dlg, 1);
	io_AppendText((char*) (0x4045), kind + 0x4172);
	io_AppendText((char*) (kind + 0x4176));
	if (ok) {
		io_AppendText((char*) (0x4046), 0x182);
	}
	d2_SetForm((void*) dlg, 2);
	item_idx = io_AppendText((char*) (0x4047));
	yes = d2_GetWindowListItem(dlg, 2, item_idx);
	no = d2_GetWindowListItem(dlg, 2, item_idx + 1);
	d2_SetElementEnabled(yes, ok);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == yes) {
				memset(&msg, 0, sizeof(msg));
				msg.kind = 0x97;
				msg.code = 1;
				msg.owner =
					((ENTITY_RECORD_VIEW*) ((char*) (&spiel_ActorSlots
														  .gm_EntitySlotTable)))[*(unsigned short*) (entity + 0x27)]
						.entity_id;
				msg.target = *(int*) (entity + 1);
				msg.when = gm_ClockTimestampNow;
				msg.who = *who;
				msg.delay = gm_RandomMod(0x5a0) + 1000;
				msg.other = kind;
				cm_SendCopyEntityData((Msg*) &msg);
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == no) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_RunDomizilSkillConfirmDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return 1;
}

/* ADDRESS: GOLDDETL 0x0056c4c0 */
/* ADDRESS: GOLDDE 0x0057de60 */
int d2_RunDomizilSkillDialog(char* e, int* unused)
{
	int r;
	int ok;
	int c;
	int n;
	float f;
	int cancel;
	int tenth;
	char* p;
	int h;
	int line;
	int s;

	r = 0;
	n = ahm_CalcWorkshopOutputScore(e);
	tenth = n / 10;
	p = ahm_GetWorkshopOwner((struct BUILDING_RECORD*) e);
	if (p == 0) {
		return 0;
	}
	f = ahm_GetEssenceValue(p, 3);
	h = (int) d2_LoadForm(0, 0, "Locations\\Domizil\\skill");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm((void*) h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm((void*) h, 1);
	line = d2_GetWindowListItem(h, 1, io_AppendText((char*) (0x403a), 0x182, gm_ActiveTownIndex));
	d2_SetElementValue(
		line,
		gm_AmountToUnits(tenth, gm_ActiveTownIndex),
		gm_AmountToUnits(n, gm_ActiveTownIndex),
		gm_AmountToUnits(tenth, gm_ActiveTownIndex)
	);
	d2_SetForm((void*) h, 2);
	s = io_AppendText((char*) (0x403b));
	ok = d2_GetWindowListItem(h, 2, s);
	cancel = d2_GetWindowListItem(h, 2, s + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		p = ahm_GetWorkshopOwner((struct BUILDING_RECORD*) e);
		if (p == 0) {
			d2_DialogCloseRequested = 1;
			main_RunFrameLoop((int) d2_RunDomizilSkillDialog, 0x20007);
			d2_DestroyForm(h);
			return 0;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				c = gm_ConvertUnitsToAmount(d2_GetControlValue(line), gm_ActiveTownIndex);
				if (gm_CheckEntityStock(
						((ENTITY_RECORD*) &(
							(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[gm_LocalPlayerSlot]),
						c,
						gm_ActiveTownIndex
					) != 0) {
					ahm_SendSetFloatValue(p, (float) c / n * f * 0.75f);
					r = 1;
					d2_DialogCloseRequested = 1;
					cm_RequestMoveCredits(
						*(int*) (p + 4),
						(&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot])
							->entity_id,
						gm_ActiveTownIndex,
						c
					);
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_RunDomizilSkillDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
	return r;
}

/* ADDRESS: GOLDDETL 0x0056c740 */
/* ADDRESS: GOLDDE 0x0057e0e0 */
int d2_ConfirmFireAlchemist(char* a, int* unused)
{
	int result;
	int h;
	int s;
	int b1;
	int b2;
	char* p;

	result = 0;
	if (ahm_GetWorkshopOwner((struct BUILDING_RECORD*) a) == 0) {
		return 0;
	}
	h = (int) d2_LoadForm(0, 0, "Locations\\Domizil\\skill");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm((void*) h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm((void*) h, 1);
	io_AppendText((char*) (0x403d), 0x182);
	d2_SetForm((void*) h, 2);
	s = io_AppendText((char*) (0x403e));
	b1 = d2_GetWindowListItem(h, 2, s);
	b2 = d2_GetWindowListItem(h, 2, s + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		p = ahm_GetWorkshopOwner((struct BUILDING_RECORD*) a);
		if (p == 0) {
			d2_DialogCloseRequested = 1;
			main_RunFrameLoop((int) d2_ConfirmFireAlchemist, 0x20007);
			d2_DestroyForm(h);
			return 0;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == b1) {
				result = 1;
				he_CancelErforschenActions(a);
				ahm_SendFireCommand(p);
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == b2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_ConfirmFireAlchemist, 0x677c7) != 0);
	d2_DestroyForm(h);
	return result;
}
