#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"

extern int gm_CollectEntityCarts(int owner_entity, int out);
extern int io_FormatTextBuffer(char* output, char* format_selector, ...);
extern int d2_ShowModalMessageBox(char* text, int flags);
extern int d2_LoadForm(int x, int y, char* form_name);
extern void d2_CenterDialogWindows(int form_id);
extern void d2_SetForm(int form_id, int window_index);
int io_AppendText(char*, ...);
extern int d2_GetWindowListItem(int form_id, int window_index, int item_index);
extern void d2_DrawPanelFrame(int window_id, int page, int icon);
int d2_CreateRadioGroup(int n, ...);
extern int d2_SelectRadioGroup(int group_id, int sel);

extern int main_RunFrameLoop(void* handler_fn, int flags);
extern void d2_DestroyForm(int form_id);
extern int d2_ClearRadioGroup(int group_id);
extern float eval_ObjektPreis2Credits(int object_type, int price_percentage);
extern int gm_CheckEntityStock(char* entity, int amount, unsigned char item_id);
extern void d2_SetControlText(int control_id, char* text);
extern void d2_CenterElement(int slot);
extern void cm_RequestTransferCurrencyNoKill(
	int destination_entity_id,
	int source_entity_id,
	char slot_kind,
	int amount
);
extern int gm_GetEntityTableEntry(int entity);
extern int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);
extern int d2_RadioGroupItems[1];

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x59c180: addresses read from its body (D18) */
#define NEW_CART_FORM_NAME_ADDRESS "Handel\\Handel_Transport_neuer_Karren"
#elif defined(REBREW_GOLD)
#define NEW_CART_FORM_NAME_ADDRESS "Handel\\Handel_Transport_neuer_Karren"
#else
#define NEW_CART_FORM_NAME_ADDRESS "Handel\\Handel_Transport_neuer_Karren"
#endif
/* ADDRESS: GOLDTL 0x005b9980 */
/* ADDRESS: GOLDDETL 0x0059c180 */
/* ADDRESS: GOLDDE 0x005ae240 */
void d2_ShowNewCartDialog(int sourceObj)
{
	int choiceIndex;
	int confirmButton;
	int groupId;
	volatile int groupOffset;
	int optionButtons[3];
	char messageBuf[512];
	char confirmBuf[1024];
	int form_id;
	int option_index;
	int priceValue;
	ENTITY_TABLE_ENTRY* player_entry;

	choiceIndex &= 0;
	if (gm_CollectEntityCarts(sourceObj, 0) >= 3) {
		io_FormatTextBuffer(messageBuf, (char*) 0xf1, 3);
		d2_ShowModalMessageBox(messageBuf, 0);
		return;
	}
	form_id = d2_LoadForm(0, 0, (char*) NEW_CART_FORM_NAME_ADDRESS);
	d2_CenterDialogWindows(form_id);
	d2_SetForm(form_id, 2);
	io_AppendText((char*) (0xd8));
	optionButtons[0] = d2_GetWindowListItem(form_id, 1, 0);
	optionButtons[1] = d2_GetWindowListItem(form_id, 1, 1);
	optionButtons[2] = d2_GetWindowListItem(form_id, 1, 2);
	d2_SetForm(form_id, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70b, 0x741);
	d2_SetForm(form_id, 3);
	confirmButton = d2_GetWindowListItem(form_id, 3, io_AppendText((char*) (0xdb)));
	groupId = d2_CreateRadioGroup(3, optionButtons[0], optionButtons[1], optionButtons[2]);
	d2_SelectRadioGroup(groupId, 0);
	groupOffset = 35 * groupId;
	do {
		if (d2_DialogButtonAction >= 0x5e2 && d2_DialogButtonAction <= 0x5e4) {
			for (option_index = 0; option_index < 3; option_index++) {
				if (d2_CurrentElementId == optionButtons[option_index]) {
					choiceIndex = option_index;
				}
			}
		}
		else if (
			d2_DialogButtonAction ==
#if defined(REBREW_GOLD)
			0
#else
			2
#endif
		) {
			if (d2_CurrentElementId == confirmButton) {
				priceValue = eval_ObjektPreis2Credits(choiceIndex + 0x134, 100);
				if (gm_CheckEntityStock(
						(gm_LocalPlayerSlot * 0x21c + gm_EntitySlotTable),
						priceValue,
						(priceValue & 0xffffff00) | gm_ActiveTownIndex
					)) {
					switch (main_GetLanguage()) {
					case 1:
						io_FormatTextBuffer(confirmBuf, (char*) 0xd9, choiceIndex * 2 + 0xc10, priceValue);
						break;
					case 0:
						io_FormatTextBuffer(confirmBuf, (char*) 0xd9, priceValue, choiceIndex * 2 + 0xc10);
						break;
					}
					if (d2_ShowModalMessageBox(confirmBuf, 0x101)) {
						cm_RequestTransferCurrencyNoKill(
							-1,
							*(int*) (gm_LocalPlayerSlot * 0x21c + gm_EntityIdField),
							gm_ActiveTownIndex,
							priceValue
						);
						player_entry = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(
							gm_LocalPlayerSlot * 0x21c + (int) gm_EntitySlotTable
						);
						if (player_entry != 0) {
							player_entry->f_50 = player_entry->f_50 + priceValue;
						}
						cm_SendSellObjekt(*(int*) (sourceObj + 1), -1, choiceIndex + 0x134, 1, gm_ActiveTownIndex, 0);
						d2_DialogCloseRequested = 1;
					}
				}
			}
		}
		if (*(int*) ((int) d2_RadioGroupItems + groupOffset * 4) != -1) {
			io_FormatTextBuffer(
				messageBuf,
				(char*) 0xda,
				choiceIndex * 2 + 0xc10,
				(int) eval_ObjektPreis2Credits(choiceIndex + 0x134, 100)
			);
			d2_SetControlText(confirmButton, messageBuf);
			d2_CenterElement(confirmButton);
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowNewCartDialog, 0x677c7) != 0);
	d2_DestroyForm(form_id);
	d2_ClearRadioGroup(groupId);
}
