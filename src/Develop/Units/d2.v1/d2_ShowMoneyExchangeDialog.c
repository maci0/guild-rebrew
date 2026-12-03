#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* Dialog pump at 0x005a59d0. */

typedef struct {
	int sel;
	int pad4[2];
	int val;
	int pad10[1];
	int x14;
	int x18;
} Lrow;

extern int d2_CurrentWindowId;
extern char* d2_CurrentWindow;
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_win.h"
extern char d2_Windows[];
extern char str_empty[];
extern char g_6aac84[];
extern char g_6aac7c[];
extern char g_6aacac[];
extern int g_14ab710;
extern int g_14ab718;
extern int g_14ab6fc;
extern int io_RightButtonReleased;
extern char d2_HoverTextBuffer;
extern int d2_DialogButtonAction;
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
extern unsigned char gm_ActiveTownIndex;
extern int d2_CurrentElementId;
extern double dbl_0_01;
extern char gm_EntityIdField[];

void __cdecl ResetDisplayCounters(void);
int __cdecl CountDisplayCounters(void);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
int __cdecl d2_GetWindowListItem(int, int, int);
void __cdecl d2_SetForm(int, int);
void __cdecl d2_DrawPanelFrame(int, int, int);
#if defined(REBREW_GOLD)
int __cdecl d2_ShowTxt(short, short, char*, int);
#else
int __cdecl d2_ShowTxt(int, int, char*, int);
#endif
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_SetMouseTooltip(char*);
int __cdecl io_AppendText(char*, ...);
void __cdecl io_FormatTextBuffer(char*, int, ...);
int __cdecl d2_ShowStatusBanner(char*);
int __cdecl d2_PopulateInventoryGrid(int, void*, int, int, int);
int __cdecl d2_FindSelectedListRow(void*);
int __cdecl d2_CountActiveListRows(void*);
int __cdecl d2_SetLabelText(int, char*);
void __cdecl d2_ScrollWindow(int, int, int);
int __cdecl d2_SetSlotVisibility(int, int);
void __cdecl d2_SetElementImage(int, int);
void __cdecl d2_SetElementValue(int, ...);
void __cdecl d2_ClearSelectedControl(void);
int __cdecl gm_TradeUnitsToAmount(int, int);
int __cdecl cm_GetCommandStatus(int);
int __cdecl cm_SendLogAction(char*);
int __cdecl cm_SendTraceEnd(char*);
int __cdecl cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void __cdecl cm_BeginPacketFieldDelta(int, int);
void __cdecl cm_AppendPacketFieldDelta(int, int, int, int);
int __cdecl cm_RequestChangeAttribute(int);
int __cdecl d2_GetControlValue(int);
int __cdecl main_RunFrameLoop(void*, int);
int __cdecl d3_EndCameraAndUiMode(void);
char* __cdecl itoa(int, char*, int);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x58a6e0: addresses read from its body (D18) */
#define ADDR_8680B4 0x8c8d00
#else
#define ADDR_8680B4 0x8680b4
#endif
#if defined(REBREW_GOLD)
void __cdecl d2_DrawWindowFrame(int, int, int);
void __cdecl d2_ApplyElementEnabled(int, int);
void __cdecl d2_ResetSelectedControl(void);
#define EXCH_FRAME d2_DrawWindowFrame
#define EXCH_VISIBLE d2_ApplyElementEnabled
#define EXCH_CLEAR d2_ResetSelectedControl
#define EXCH_FORM ((char*)0x62bb44)
#define EXCH_EMPTY ((char*)0x631090)
#define EXCH_TOOLTIP (*(char**)0x144059c)
#define EXCH_SAME_CURRENCY (*(char**)0x14405b0)
#define EXCH_SUCCESS (*(char**)0x14405b8)
#define EXCH_LOG ((char*)0x62bb3c)
#define EXCH_REGIONS 0x7e3f94
#define EXCH_PLAYER_ID (((ENTITY_SLOT*)0x770b80)[gm_LocalPlayerSlot].entity_id.s32)
#define EXCH_PLAYER_LIST (((ENTITY_SLOT*)0x770b80)[gm_LocalPlayerSlot].linked_list_head)
#define EXCH_HOVER (*(char*)0xf8aae0)
#include "Develop/Units/d2.v1/gold_window.h"
#define EXCH_CONTROLS (*(D2_CONTROL_GOLD**)0xf8f080)
#define EXCH_X(id) (EXCH_CONTROLS[id].x)
#define EXCH_Y(id) (EXCH_CONTROLS[id].y)
#define EXCH_HEIGHT(id) (EXCH_CONTROLS[id].height)
#define EXCH_FONT(id) (EXCH_CONTROLS[id].font)
#define EXCH_VALUE54(id) (*(int*)&EXCH_CONTROLS[id].unk_044[0])
#define EXCH_WINDOW_X (((GOLD_GUI_WINDOW*)d2_CurrentWindow)->x)
#define EXCH_WINDOW_Y (((GOLD_GUI_WINDOW*)d2_CurrentWindow)->y)
#define EXCH_MARGIN(offset) (((GOLD_GUI_WINDOW*)((char*)0xf8f120 + v7))->margin[(offset) / 4])
#else
#define EXCH_FRAME d2_DrawPanelFrame
#define EXCH_VISIBLE d2_SetSlotVisibility
#define EXCH_CLEAR d2_ClearSelectedControl
#define EXCH_FORM g_6aac84
#define EXCH_EMPTY str_empty
#define EXCH_TOOLTIP g_14ab6fc
#define EXCH_SAME_CURRENCY g_14ab710
#define EXCH_SUCCESS g_14ab718
#define EXCH_LOG g_6aac7c
#define EXCH_REGIONS ADDR_8680B4
#define EXCH_PLAYER_ID (*(int*)(gm_LocalPlayerSlot * 0x21c + gm_EntityIdField))
#define EXCH_PLAYER_LIST (*(int*)(gm_LocalPlayerSlot * 0x21c + 0x7f4e18))
#define EXCH_HOVER d2_HoverTextBuffer
#define EXCH_X(id) (((D2_CONTROL_TL*)d2_Controls)[id].x)
#define EXCH_Y(id) (((D2_CONTROL_TL*)d2_Controls)[id].y)
#define EXCH_HEIGHT(id) (((D2_CONTROL_TL*)d2_Controls)[id].height)
#define EXCH_FONT(id) (((D2_CONTROL_TL*)d2_Controls)[id].font)
#define EXCH_VALUE54(id) (((D2_CONTROL_TL*)d2_Controls)[id].value_054)
#define EXCH_WINDOW_X (*(int*)(d2_CurrentWindow + 4))
#define EXCH_WINDOW_Y (*(int*)(d2_CurrentWindow + 8))
#define EXCH_MARGIN(offset) (*(int*)&((D2_WIN*)d2_Windows)[d2_CurrentWindowId].pad3a8[offset])
#endif
/* ADDRESS: GOLD 0x0059c850 */
/* ADDRESS: GOLDTL 0x005a59d0 */
/* ADDRESS: GOLDDE 0x0058a6e0 */
int __cdecl d2_ShowMoneyExchangeDialog(char* a0)
{
	int v1, v2, v3, v4, v5, v6, v7, dialogId;
	int v17, v18, v19;
	int e0, e1, e2, e3, e4;
	int h1, h2;
	int v15, v16, v28, v29, v30, v31;
	Lrow ownRows[16];
	Lrow globRows[16];
	char buf[256];
	float value, fee, factor;

	v7 = 0;
	v31 = 0;
	do {
		*(int*)((char*)ownRows + v7) = -1;
		*(int*)((char*)ownRows + v7 + 0xc) = 0;
		*(int*)((char*)globRows + v7) = -1;
		*(int*)((char*)globRows + v7 + 0xc) = 0;
		v7 += 0x1c;
	} while (v7 < 0x1c0);
	dialogId = d2_LoadForm(0, 0, EXCH_FORM);
	d2_CenterDialogWindows(dialogId);
	e2 = d2_GetWindowListItem(dialogId, 0, 2);
	e3 = d2_GetWindowListItem(dialogId, 0, 3);
	e1 = d2_GetWindowListItem(dialogId, 0, 1);
	e0 = d2_GetWindowListItem(dialogId, 0, 0);
	e4 = d2_GetWindowListItem(dialogId, 0, 4);
	d2_SetForm(dialogId, 0);
	EXCH_FRAME(d2_CurrentWindowId, 0x73b, 0x73f);
	d2_SetForm(dialogId, 0);
	h1 = d2_ShowTxt((EXCH_X(e1) - EXCH_WINDOW_X) + 2,
		(EXCH_HEIGHT(e1) - EXCH_WINDOW_Y) + 2
			+ EXCH_Y(e1),
		EXCH_EMPTY, d2_CurrentWindowId);
	h2 = d2_ShowTxt((EXCH_X(e2) - EXCH_WINDOW_X) + 2,
		(EXCH_HEIGHT(e2) - EXCH_WINDOW_Y) + 2
			+ EXCH_Y(e2),
		EXCH_EMPTY, d2_CurrentWindowId);
	EXCH_FONT(h1) = 0x54;
	EXCH_FONT(h2) = 0x54;
	EXCH_VALUE54(e4) = 1;
	d2_SetForm(dialogId, 0);
	
#if defined(REBREW_GOLD)
    v7 = d2_CurrentWindowId * 964;
#endif
    EXCH_MARGIN(0) = 0xe;
	EXCH_MARGIN(4) = 0x18;
	EXCH_MARGIN(8) = 0xe;
	EXCH_MARGIN(12) = 0xe;
	d2_SetForm(dialogId, 1);
	io_AppendText((char*) (0x18f5));
	d2_SetForm(dialogId, 2);
	io_AppendText((char*) (0x18f6), ((BUILDING_RECORD*)a0)->f_69.s32,
		*(unsigned short*)(gm_ActiveTownIndex * 0x2f4 + EXCH_REGIONS) * 2 + 0x9a8, ((BUILDING_RECORD*)a0)->f_6d);
	d2_SetMouseTooltip(EXCH_TOOLTIP);
	d2_SetOverlayAnimation(0, 0);
	v29 = -1;
	do {
		if (io_RightButtonReleased) {
			if (CountDisplayCounters()) {
				EXCH_CLEAR();
				for (v15 = 0; v15 < 0x1c0; v15 += 0x1c) {
					if (*(int*)((char*)ownRows + v15) != -1)
						d2_SetElementValue(*(int*)((char*)ownRows + v15), 0, 0, 0);
					if (*(int*)((char*)globRows + v15) != -1)
						d2_SetElementValue(*(int*)((char*)globRows + v15), 0, 0, 0);
				}
			} else {
				d2_DialogCloseRequested = 1;
			}
		}
		ResetDisplayCounters();
		if (v31 != 2) {
			v29 = d2_PopulateInventoryGrid(((BUILDING_RECORD*)a0)->f_5d.s32, ownRows, dialogId, 5, 1);
			if (v29 != -1) {
				if (!EXCH_HOVER || !v31) {
					io_FormatTextBuffer(buf, 0x18fa, ownRows[v29].x14, ownRows[v29].val * 2 + 0x9a8);
					d2_SetMouseTooltip(buf);
				}
				v31 = 1;
				v30 = v29;
				d2_SetElementImage(e4, 0x4f8);
				goto label_image_done;
			}
		}
		v29 = d2_PopulateInventoryGrid(EXCH_PLAYER_LIST, globRows, dialogId, 4, 1);
		if (v29 == -1) {
			v30 = -1;
			v31 = 0;
			d2_SetMouseTooltip(EXCH_TOOLTIP);
			d2_SetElementImage(e4, 0x4f7);
		} else {
			if (!EXCH_HOVER || !v31) {
				io_FormatTextBuffer(buf, 0x18f8, globRows[v29].x14, globRows[v29].val * 2 + 0x9a8);
				d2_SetMouseTooltip(buf);
			}
			v31 = 2;
			v30 = v29;
			d2_SetElementImage(e4, 0x4f9);
		}
	label_image_done:
		v15 = d2_CountActiveListRows(ownRows);
		v16 = d2_CountActiveListRows(globRows);
		if (!(v15 > 4)) {
			EXCH_VISIBLE(e1, 0);
			EXCH_VISIBLE(e0, 0);
			EXCH_VISIBLE(h1, 0);
		} else {
			EXCH_VISIBLE(e1, 1);
			EXCH_VISIBLE(e0, 1);
			EXCH_VISIBLE(h1, 1);
			itoa(v15, buf, 10);
			d2_SetLabelText(h1, buf);
		}
		if (!(v16 > 4)) {
			EXCH_VISIBLE(e2, 0);
			EXCH_VISIBLE(e3, 0);
			EXCH_VISIBLE(h2, 0);
		} else {
			EXCH_VISIBLE(e2, 1);
			EXCH_VISIBLE(e3, 1);
			EXCH_VISIBLE(h2, 1);
			itoa(v16, buf, 10);
			d2_SetLabelText(h2, buf);
		}
		if (d2_DialogButtonAction == 3 || d2_DialogButtonAction == 4) {
			if (d2_CurrentElementId == e2) {
				d2_SetForm(dialogId, 4);
				d2_ScrollWindow(0, -0x4c, d2_CurrentWindowId);
			} else if (d2_CurrentElementId == e3) {
				d2_SetForm(dialogId, 4);
				d2_ScrollWindow(0, 0x4c, d2_CurrentWindowId);
			} else if (d2_CurrentElementId == e1) {
				d2_SetForm(dialogId, 5);
				d2_ScrollWindow(0, -0x4c, d2_CurrentWindowId);
			} else if (d2_CurrentElementId == e0) {
				d2_SetForm(dialogId, 5);
				d2_ScrollWindow(0, 0x4c, d2_CurrentWindowId);
			}
		}
		if (v31 == 1) {
			v16 = d2_FindSelectedListRow(globRows);
			if (v16 != -1) {
				v2 = globRows[v16].val;
				v3 = ownRows[v30].val;
				if (v2 != v3) {
					v4 = ownRows[v30].x14;
					factor = (((BUILDING_RECORD*)a0)->f_6d * 0.01);
					value = gm_TradeUnitsToAmount(v4, v3);
					if (gm_LocalPlayerSlot != ((BUILDING_RECORD*)a0)->slot_index.u16) {
						fee = value * factor;
						v17 = gm_TradeUnitsToAmount(1, v3);
						if (!((float) v17 < fee)) fee = gm_TradeUnitsToAmount(1, v3);
					} else fee = 0.0f;
					v17 = gm_TradeUnitsToAmount(globRows[v16].x18, v2);
					if ((float) v17 < value) {
						io_FormatTextBuffer(buf, 0x18fd, v2 * 2 + 0x9a8);
						d2_SetMouseTooltip(buf);
					} else {
						v28 = value;
						v17 = gm_TradeUnitsToAmount(v4, v3);
						cm_SendLogAction(EXCH_LOG);
						cm_SendSellObjekt(-1, EXCH_PLAYER_ID, v2, v28, gm_ActiveTownIndex, 0);
						cm_SendSellObjekt(EXCH_PLAYER_ID, -1, v3, (v17 - fee), gm_ActiveTownIndex, 0);
						cm_SendSellObjekt(-1, ((BUILDING_RECORD*)a0)->entity_id.s32, v3, v17, gm_ActiveTownIndex, 0);
						cm_SendSellObjekt(((BUILDING_RECORD*)a0)->entity_id.s32, -1, v2, (v17 + fee), gm_ActiveTownIndex, 0);
						v5 = cm_SendTraceEnd(EXCH_LOG);
						while (!cm_GetCommandStatus(v5)) main_RunFrameLoop(0, 0x677c7);
						d2_PopulateInventoryGrid(EXCH_PLAYER_LIST, globRows, dialogId, 4, 1);
						d2_PopulateInventoryGrid(((BUILDING_RECORD*)a0)->f_5d.s32, ownRows, dialogId, 5, 1);
						d2_ShowStatusBanner(EXCH_SUCCESS);
						EXCH_CLEAR();
						for (v15 = 0; v15 < 0x1c0; v15 += 0x1c) {
							if (*(int*)((char*)ownRows + v15) != -1) d2_SetElementValue(*(int*)((char*)ownRows + v15), 0, 0, 0);
							if (*(int*)((char*)globRows + v15) != -1) d2_SetElementValue(*(int*)((char*)globRows + v15), 0, 0, 0);
						}
					}
				} else d2_SetMouseTooltip(EXCH_SAME_CURRENCY);
			}
		} else if (v31 == 2) {
			v16 = d2_FindSelectedListRow(ownRows);
			if (v16 != -1) {
				v2 = ownRows[v16].val;
				v3 = globRows[v30].val;
				if (v3 != v2) {
					v4 = globRows[v30].x14;
					v1 = ownRows[v16].x18 < v4 ? ownRows[v16].x18 : v4;
					value = gm_TradeUnitsToAmount(v1, v2);
					if (gm_LocalPlayerSlot != ((BUILDING_RECORD*)a0)->slot_index.u16) {
						fee = (((BUILDING_RECORD*)a0)->f_6d * 0.01 * value);
						v17 = gm_TradeUnitsToAmount(1, v3);
						if (!((float) v17 < fee)) fee = gm_TradeUnitsToAmount(1, v3);
					} else fee = 0.0f;
					v17 = gm_TradeUnitsToAmount(globRows[v30].x18, v3);
					if (!((float) v17 < value)) {
						gm_TradeUnitsToAmount(v1, v3);
						cm_SendLogAction(EXCH_LOG);
						v28 = value;
						cm_SendSellObjekt(-1, EXCH_PLAYER_ID, v3, v28, gm_ActiveTownIndex, 0);
						v17 = (value - fee);
						cm_SendSellObjekt(EXCH_PLAYER_ID, -1, v2, v17, gm_ActiveTownIndex, 0);
						cm_SendSellObjekt(-1, ((BUILDING_RECORD*)a0)->entity_id.s32, v2, v17, gm_ActiveTownIndex, 0);
						cm_SendSellObjekt(((BUILDING_RECORD*)a0)->entity_id.s32, -1, v3, v28, gm_ActiveTownIndex, 0);
						v5 = cm_SendTraceEnd(EXCH_LOG);
						while (!cm_GetCommandStatus(v5)) main_RunFrameLoop(0, 0x677c7);
						d2_PopulateInventoryGrid(EXCH_PLAYER_LIST, globRows, dialogId, 4, 1);
						d2_PopulateInventoryGrid(((BUILDING_RECORD*)a0)->f_5d.s32, ownRows, dialogId, 5, 1);
						d2_ShowStatusBanner(EXCH_SUCCESS);
						EXCH_CLEAR();
						for (v15 = 0; v15 < 0x1c0; v15 += 0x1c) {
							if (*(int*)((char*)ownRows + v15) != -1) d2_SetElementValue(*(int*)((char*)ownRows + v15), 0, 0, 0);
							if (*(int*)((char*)globRows + v15) != -1) d2_SetElementValue(*(int*)((char*)globRows + v15), 0, 0, 0);
						}
					} else {
						io_FormatTextBuffer(buf, 0x18fd, v2 * 2 + 0x9a8);
						d2_ShowStatusBanner(buf);
					}
				} else d2_ShowStatusBanner(EXCH_SAME_CURRENCY);
			}
		}
	} while (main_RunFrameLoop(d2_ShowMoneyExchangeDialog, 0x677c7));
	ResetDisplayCounters();
	d2_DestroyForm(dialogId);
	return d3_EndCameraAndUiMode();
}
