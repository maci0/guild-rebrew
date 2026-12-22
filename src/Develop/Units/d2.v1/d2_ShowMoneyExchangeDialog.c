#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* Dialog pump at 0x005a59d0. */

typedef struct {
	int icon_control_id;
	int pad4[2];
	int currency_id;
	int pad10[1];
	int selected_units;
	int available_units;
} EXCHANGE_INVENTORY_ROW;

extern char* d2_CurrentWindow;
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_win.h"
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_window_view.h"
#endif
extern char str_empty[];
extern char str_locations_geldleihe_Wechsel[];
extern char str_kredit[];
extern int d2_ExchSameCurrencyText;
extern int d2_ExchSuccessText;
extern int d2_ExchTooltipText;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char* txt_TextEntries[];

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_GetWindowListItem(int, int, int);
void d2_SetForm(int, int);
void d2_DrawPanelFrame(int, int, int);
#if defined(REBREW_GOLD)
#else
#endif
void d2_SetOverlayAnimation(int, int);
void d2_SetMouseTooltip(char*);
int io_AppendText(char*, ...);
void io_FormatTextBuffer(char*, int, ...);
int d2_ShowStatusBanner(char*);
int d2_PopulateInventoryGrid(int, void*, int, int, int);
int d2_FindSelectedListRow(void*);
int d2_CountActiveListRows(void*);
int d2_SetLabelText(int, char*);
int d2_SetSlotVisibility(int, int);
int cm_GetCommandStatus(int);
int cm_SendLogAction(char*);
int cm_SendTraceEnd(char*);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void cm_BeginPacketFieldDelta(int, int);
void cm_AppendPacketFieldDelta(int, int, int, int);
int cm_RequestChangeAttribute(int);
int d2_GetControlValue(int);
int main_RunFrameLoop(void*, int);
void d3_EndCameraAndUiMode(void);
char* itoa(int, char*, int);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x58a6e0: addresses read from its body (D18) */
#define ADDR_8680B4 0x810154
#else
#define ADDR_8680B4 0x8680b4
#endif
#define ADDR_7F4E18 ((int) (gm_EntitySlotTable + 0x178))
#if defined(REBREW_GOLD)
#define EXCH_FRAME d2_DrawWindowFrame
#define EXCH_VISIBLE d2_ApplyElementEnabled
#define EXCH_CLEAR d2_ResetSelectedControl
#define EXCH_FORM "locations\\geldleihe\\geldleihe_Wechsel"
#define EXCH_EMPTY ""
#define EXCH_TOOLTIP (*(char**) ((char*) txt_TextEntries + 0x63dc))
#define EXCH_SAME_CURRENCY (*(char**) ((char*) txt_TextEntries + 0x63f0))
#define EXCH_SUCCESS (*(char**) ((char*) txt_TextEntries + 0x63f8))
#define EXCH_LOG "kredit"
#define EXCH_REGIONS 0x7e3f94
#define EXCH_PLAYER_ID (((ENTITY_SLOT*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id.s32)
#define EXCH_PLAYER_LIST (((ENTITY_SLOT*) gm_EntitySlotTable)[gm_LocalPlayerSlot].linked_list_head)
#define EXCH_HOVER (*(char*) d2_HoverTextBuffer)
#include "Develop/Units/d2.v1/gold_window.h"
#define EXCH_CONTROLS (*(D2_CONTROL_GOLD**) &d2_Controls)
#define EXCH_X(id) (EXCH_CONTROLS[id].x)
#define EXCH_Y(id) (EXCH_CONTROLS[id].y)
#define EXCH_HEIGHT(id) (EXCH_CONTROLS[id].height)
#define EXCH_FONT(id) (EXCH_CONTROLS[id].font)
#define EXCH_VALUE54(id) (*(int*) &EXCH_CONTROLS[id].unk_044[0])
#define EXCH_WINDOW_X (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->x)
#define EXCH_WINDOW_Y (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->y)
#define EXCH_MARGIN(offset) (((GOLD_GUI_WINDOW*) ((char*) d2_Windows + offset_or_control_id))->margin[(offset) / 4])
#else
#define EXCH_FRAME d2_DrawPanelFrame
#define EXCH_VISIBLE d2_SetSlotVisibility
#define EXCH_CLEAR d2_ClearSelectedControl
#define EXCH_FORM str_locations_geldleihe_Wechsel
#define EXCH_EMPTY str_empty
#define EXCH_TOOLTIP d2_ExchTooltipText
#define EXCH_SAME_CURRENCY d2_ExchSameCurrencyText
#define EXCH_SUCCESS d2_ExchSuccessText
#define EXCH_LOG str_kredit
#define EXCH_REGIONS ADDR_8680B4
#define EXCH_PLAYER_ID (*(int*) (gm_LocalPlayerSlot * 0x21c + gm_EntityIdField))
#define EXCH_PLAYER_LIST (*(int*) (gm_LocalPlayerSlot * 0x21c + ADDR_7F4E18))
#define EXCH_HOVER (d2_HoverTextBuffer[0])
#define EXCH_X(id) (((D2_CONTROL_TL*) d2_Controls)[id].x)
#define EXCH_Y(id) (((D2_CONTROL_TL*) d2_Controls)[id].y)
#define EXCH_HEIGHT(id) (((D2_CONTROL_TL*) d2_Controls)[id].height)
#define EXCH_FONT(id) (((D2_CONTROL_TL*) d2_Controls)[id].font)
#define EXCH_VALUE54(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_054)
#define EXCH_WINDOW_X (*(int*) (d2_CurrentWindow + 4))
#define EXCH_WINDOW_Y (*(int*) (d2_CurrentWindow + 8))
#define EXCH_MARGIN(offset) (*(int*) &((D2_WIN*) d2_Windows)[d2_CurrentWindowId].pad3a8[offset])
#endif
/* ADDRESS: GOLD 0x0059c850 */
/* ADDRESS: GOLDTL 0x005a59d0 */
/* ADDRESS: GOLDDETL 0x0058a6e0 */
/* ADDRESS: GOLDDE 0x0059c700 */
void d2_ShowMoneyExchangeDialog(BUILDING_RECORD* exchange_building)
{
	int offset_or_control_id;
	int exchange_units, counterpart_currency, source_currency, selected_units, trace_command_id, exchange_image_id,
		dialogId;
	int converted_amount;
	int bank_scroll_down, bank_scroll_up, player_scroll_up, player_scroll_down, exchange_image_control;
	int bank_row_count_label, player_row_count_label;
	int bank_row_count_or_reset_offset, row_count_or_counterpart_index, exchange_amount, source_row_index,
		source_inventory, active_row_index;
	EXCHANGE_INVENTORY_ROW bank_rows[16];
	EXCHANGE_INVENTORY_ROW player_rows[16];
	char buf[256];
	float value, fee, factor;

	offset_or_control_id = 0;
	source_inventory = offset_or_control_id;
	do {
		*(int*) ((char*) bank_rows + offset_or_control_id) = -1;
		*(int*) ((char*) bank_rows + offset_or_control_id + 0xc) = 0;
		*(int*) ((char*) player_rows + offset_or_control_id) = -1;
		*(int*) ((char*) player_rows + offset_or_control_id + 0xc) = 0;
		offset_or_control_id += 0x1c;
	} while (offset_or_control_id < 0x1c0);
	dialogId = d2_LoadForm(0, 0, EXCH_FORM);
	d2_CenterDialogWindows(dialogId);
	player_scroll_up = d2_GetWindowListItem(dialogId, 0, 2);
	player_scroll_down = d2_GetWindowListItem(dialogId, 0, 3);
	bank_scroll_up = d2_GetWindowListItem(dialogId, 0, 1);
	bank_scroll_down = d2_GetWindowListItem(dialogId, 0, 0);
	offset_or_control_id = d2_GetWindowListItem(dialogId, 0, 4);
	exchange_image_control = offset_or_control_id;
	d2_SetForm(dialogId, 0);
	EXCH_FRAME(d2_CurrentWindowId, 0x73b, 0x73f);
	d2_SetForm(dialogId, 0);
	bank_row_count_label = d2_ShowTxt(
		(EXCH_X(bank_scroll_up) - EXCH_WINDOW_X) + 2,
		(EXCH_HEIGHT(bank_scroll_up) - EXCH_WINDOW_Y) + 2 + EXCH_Y(bank_scroll_up),
		EXCH_EMPTY,
		d2_CurrentWindowId
	);
	player_row_count_label = d2_ShowTxt(
		(EXCH_X(player_scroll_up) - EXCH_WINDOW_X) + 2,
		(EXCH_HEIGHT(player_scroll_up) - EXCH_WINDOW_Y) + 2 + EXCH_Y(player_scroll_up),
		EXCH_EMPTY,
		d2_CurrentWindowId
	);
	EXCH_FONT(bank_row_count_label) = 0x54;
	EXCH_FONT(player_row_count_label) = 0x54;
	EXCH_VALUE54(exchange_image_control) = 1;
	d2_SetForm(dialogId, 0);

#if defined(REBREW_GOLD)
	offset_or_control_id = d2_CurrentWindowId * 964;
#endif
	EXCH_MARGIN(0) = 0xe;
	EXCH_MARGIN(4) = 0x18;
	EXCH_MARGIN(8) = 0xe;
	EXCH_MARGIN(12) = 0xe;
	d2_SetForm(dialogId, 1);
	io_AppendText((char*) (0x18f5));
	d2_SetForm(dialogId, 2);
	io_AppendText(
		(char*) (0x18f6),
		exchange_building->f_69.s32,
		*(unsigned short*) (gm_ActiveTownIndex * 0x2f4 + EXCH_REGIONS) * 2 + 0x9a8,
		exchange_building->f_6d
	);
	d2_SetMouseTooltip(EXCH_TOOLTIP);
	d2_SetOverlayAnimation(0, 0);
	active_row_index = -1;
	do {
		if (io_RightButtonReleased) {
			if (CountDisplayCounters()) {
				EXCH_CLEAR();
				for (bank_row_count_or_reset_offset = 0; bank_row_count_or_reset_offset < 0x1c0;
					 bank_row_count_or_reset_offset += 0x1c) {
					if (*(int*) ((char*) bank_rows + bank_row_count_or_reset_offset) != -1) {
						d2_SetElementValue(*(int*) ((char*) bank_rows + bank_row_count_or_reset_offset), 0, 0, 0);
					}
					if (*(int*) ((char*) player_rows + bank_row_count_or_reset_offset) != -1) {
						d2_SetElementValue(*(int*) ((char*) player_rows + bank_row_count_or_reset_offset), 0, 0, 0);
					}
				}
			}
			else {
				d2_DialogCloseRequested = 1;
			}
		}
		ResetDisplayCounters();
		if (source_inventory != 2) {
			active_row_index =
				d2_PopulateInventoryGrid(exchange_building->object_list_head.s32, bank_rows, dialogId, 5, 1);
			if (active_row_index != -1) {
				if (!EXCH_HOVER || !source_inventory) {
					io_FormatTextBuffer(
						buf,
						0x18fa,
						bank_rows[active_row_index].selected_units,
						bank_rows[active_row_index].currency_id * 2 + 0x9a8
					);
					d2_SetMouseTooltip(buf);
				}
				source_inventory = 1;
				exchange_image_id = 0x4f8;
				source_row_index = active_row_index;
				goto label_image_done;
			}
		}
		active_row_index = d2_PopulateInventoryGrid(EXCH_PLAYER_LIST, player_rows, dialogId, 4, 1);
		if (active_row_index == -1) {
			source_row_index = active_row_index;
			source_inventory = 0;
			d2_SetMouseTooltip(EXCH_TOOLTIP);
			d2_SetElementImage(exchange_image_control, 0x4f7);
			goto label_counts;
		}
		if (!EXCH_HOVER || !source_inventory) {
			io_FormatTextBuffer(
				buf,
				0x18f8,
				player_rows[active_row_index].selected_units,
				player_rows[active_row_index].currency_id * 2 + 0x9a8
			);
			d2_SetMouseTooltip(buf);
		}
		exchange_image_id = 0x4f9;
		source_row_index = active_row_index;
		source_inventory = 2;
	label_image_done:
		d2_SetElementImage(exchange_image_control, exchange_image_id);
	label_counts:
		bank_row_count_or_reset_offset = d2_CountActiveListRows(bank_rows);
		row_count_or_counterpart_index = d2_CountActiveListRows(player_rows);
		if (bank_row_count_or_reset_offset <= 4) {
			EXCH_VISIBLE(bank_scroll_up, 0);
			EXCH_VISIBLE(bank_scroll_down, 0);
			EXCH_VISIBLE(bank_row_count_label, 0);
		}
		else {
			EXCH_VISIBLE(bank_scroll_up, 1);
			EXCH_VISIBLE(bank_scroll_down, 1);
			EXCH_VISIBLE(bank_row_count_label, 1);
			itoa(bank_row_count_or_reset_offset, buf, 10);
			d2_SetLabelText(bank_row_count_label, buf);
		}
		if (row_count_or_counterpart_index <= 4) {
			EXCH_VISIBLE(player_scroll_up, 0);
			EXCH_VISIBLE(player_scroll_down, 0);
			EXCH_VISIBLE(player_row_count_label, 0);
		}
		else {
			EXCH_VISIBLE(player_scroll_up, 1);
			EXCH_VISIBLE(player_scroll_down, 1);
			EXCH_VISIBLE(player_row_count_label, 1);
			itoa(row_count_or_counterpart_index, buf, 10);
			d2_SetLabelText(player_row_count_label, buf);
		}
		if (d2_DialogButtonAction == 3 || d2_DialogButtonAction == 4) {
			if (d2_CurrentElementId == player_scroll_up) {
				d2_SetForm(dialogId, 4);
				d2_ScrollWindow(0, -0x4c, d2_CurrentWindowId);
			}
			else if (d2_CurrentElementId == player_scroll_down) {
				d2_SetForm(dialogId, 4);
				d2_ScrollWindow(0, 0x4c, d2_CurrentWindowId);
			}
			else if (d2_CurrentElementId == bank_scroll_up) {
				d2_SetForm(dialogId, 5);
				d2_ScrollWindow(0, -0x4c, d2_CurrentWindowId);
			}
			else if (d2_CurrentElementId == bank_scroll_down) {
				d2_SetForm(dialogId, 5);
				d2_ScrollWindow(0, 0x4c, d2_CurrentWindowId);
			}
		}
		if (source_inventory == 1) {
			row_count_or_counterpart_index = d2_FindSelectedListRow(player_rows);
			if (row_count_or_counterpart_index != -1) {
				counterpart_currency = player_rows[row_count_or_counterpart_index].currency_id;
				source_currency = bank_rows[source_row_index].currency_id;
				if (counterpart_currency == source_currency) {
					d2_SetMouseTooltip(EXCH_SAME_CURRENCY);
				}
				else {
					selected_units = bank_rows[source_row_index].selected_units;
					factor = (exchange_building->f_6d * 0.01);
					value = gm_TradeUnitsToAmount(selected_units, source_currency);
					if (gm_LocalPlayerSlot != exchange_building->slot_index.u16) {
						fee = value * factor;
						converted_amount = gm_TradeUnitsToAmount(1, source_currency);
						if (!((float) converted_amount < fee)) {
							fee = gm_TradeUnitsToAmount(1, source_currency);
						}
					}
					else {
						fee = 0.0f;
					}
					converted_amount = gm_TradeUnitsToAmount(
						player_rows[row_count_or_counterpart_index].available_units,
						counterpart_currency
					);
					if ((float) converted_amount < value) {
						io_FormatTextBuffer(buf, 0x18fd, counterpart_currency * 2 + 0x9a8);
						d2_SetMouseTooltip(buf);
					}
					else {
						exchange_amount = value;
						converted_amount = gm_TradeUnitsToAmount(selected_units, source_currency);
						cm_SendLogAction(EXCH_LOG);
						cm_SendSellObjekt(
							-1,
							EXCH_PLAYER_ID,
							counterpart_currency,
							exchange_amount,
							gm_ActiveTownIndex,
							0
						);
						cm_SendSellObjekt(
							EXCH_PLAYER_ID,
							-1,
							source_currency,
							(converted_amount - fee),
							gm_ActiveTownIndex,
							0
						);
						cm_SendSellObjekt(
							-1,
							exchange_building->entity_id.s32,
							source_currency,
							converted_amount,
							gm_ActiveTownIndex,
							0
						);
						cm_SendSellObjekt(
							exchange_building->entity_id.s32,
							-1,
							counterpart_currency,
							(converted_amount + fee),
							gm_ActiveTownIndex,
							0
						);
						trace_command_id = cm_SendTraceEnd(EXCH_LOG);
						while (!cm_GetCommandStatus(trace_command_id)) {
							main_RunFrameLoop(0, 0x677c7);
						}
						d2_PopulateInventoryGrid(EXCH_PLAYER_LIST, player_rows, dialogId, 4, 1);
						d2_PopulateInventoryGrid(exchange_building->object_list_head.s32, bank_rows, dialogId, 5, 1);
						d2_ShowStatusBanner(EXCH_SUCCESS);
						EXCH_CLEAR();
						for (bank_row_count_or_reset_offset = 0; bank_row_count_or_reset_offset < 0x1c0;
							 bank_row_count_or_reset_offset += 0x1c) {
							if (*(int*) ((char*) bank_rows + bank_row_count_or_reset_offset) != -1) {
								d2_SetElementValue(
									*(int*) ((char*) bank_rows + bank_row_count_or_reset_offset),
									0,
									0,
									0
								);
							}
							if (*(int*) ((char*) player_rows + bank_row_count_or_reset_offset) != -1) {
								d2_SetElementValue(
									*(int*) ((char*) player_rows + bank_row_count_or_reset_offset),
									0,
									0,
									0
								);
							}
						}
					}
				}
			}
		}
		else if (source_inventory == 2) {
			row_count_or_counterpart_index = d2_FindSelectedListRow(bank_rows);
			if (row_count_or_counterpart_index != -1) {
				counterpart_currency = bank_rows[row_count_or_counterpart_index].currency_id;
				source_currency = player_rows[source_row_index].currency_id;
				if (source_currency == counterpart_currency) {
					d2_ShowStatusBanner(EXCH_SAME_CURRENCY);
				}
				else {
					selected_units = player_rows[source_row_index].selected_units;
					exchange_units = bank_rows[row_count_or_counterpart_index].available_units < selected_units
										 ? bank_rows[row_count_or_counterpart_index].available_units
										 : selected_units;
					value = gm_TradeUnitsToAmount(exchange_units, counterpart_currency);
					if (gm_LocalPlayerSlot != exchange_building->slot_index.u16) {
						fee = ((exchange_building->f_6d * 0.01) * value);
						converted_amount = gm_TradeUnitsToAmount(1, source_currency);
						if (!((float) converted_amount < fee)) {
							fee = gm_TradeUnitsToAmount(1, source_currency);
						}
					}
					else {
						fee = 0.0f;
					}
					converted_amount =
						gm_TradeUnitsToAmount(player_rows[source_row_index].available_units, source_currency);
					if (!((float) converted_amount < value)) {
						gm_TradeUnitsToAmount(exchange_units, source_currency);
						cm_SendLogAction(EXCH_LOG);
						exchange_amount = value;
						cm_SendSellObjekt(-1, EXCH_PLAYER_ID, source_currency, exchange_amount, gm_ActiveTownIndex, 0);
						converted_amount = (value - fee);
						cm_SendSellObjekt(
							EXCH_PLAYER_ID,
							-1,
							counterpart_currency,
							converted_amount,
							gm_ActiveTownIndex,
							0
						);
						cm_SendSellObjekt(
							-1,
							exchange_building->entity_id.s32,
							counterpart_currency,
							converted_amount,
							gm_ActiveTownIndex,
							0
						);
						cm_SendSellObjekt(
							exchange_building->entity_id.s32,
							-1,
							source_currency,
							exchange_amount,
							gm_ActiveTownIndex,
							0
						);
						trace_command_id = cm_SendTraceEnd(EXCH_LOG);
						while (!cm_GetCommandStatus(trace_command_id)) {
							main_RunFrameLoop(0, 0x677c7);
						}
						d2_PopulateInventoryGrid(EXCH_PLAYER_LIST, player_rows, dialogId, 4, 1);
						d2_PopulateInventoryGrid(exchange_building->object_list_head.s32, bank_rows, dialogId, 5, 1);
						d2_ShowStatusBanner(EXCH_SUCCESS);
						EXCH_CLEAR();
						for (bank_row_count_or_reset_offset = 0; bank_row_count_or_reset_offset < 0x1c0;
							 bank_row_count_or_reset_offset += 0x1c) {
							if (*(int*) ((char*) bank_rows + bank_row_count_or_reset_offset) != -1) {
								d2_SetElementValue(
									*(int*) ((char*) bank_rows + bank_row_count_or_reset_offset),
									0,
									0,
									0
								);
							}
							if (*(int*) ((char*) player_rows + bank_row_count_or_reset_offset) != -1) {
								d2_SetElementValue(
									*(int*) ((char*) player_rows + bank_row_count_or_reset_offset),
									0,
									0,
									0
								);
							}
						}
					}
					else {
						io_FormatTextBuffer(buf, 0x18fd, counterpart_currency * 2 + 0x9a8);
						d2_ShowStatusBanner(buf);
					}
				}
			}
		}
	} while (main_RunFrameLoop(d2_ShowMoneyExchangeDialog, 0x677c7));
	ResetDisplayCounters();
	d2_DestroyForm(dialogId);
	d3_EndCameraAndUiMode();
}
