/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
typedef D2_ITEM_BUTTON Btn;
/* SIZE 0x8 */

/* clang-format off */
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
/* SIZE 0x3c4 */

extern int d2_InventoryPanelWindowId;
#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#endif
#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#endif
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */
extern D2_ITEM_BUTTON d2_InventoryItemButtons[6];
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_TutorialAllowsFlag(int);
void d2_DispatchTutorialInput(int, int, int, int);
int d2_LoadForm(short, short, char*);
void d2_SetForm(int, int);
void d2_SetOverlayAnimation(int, int);
void d2_OpenEntityQuickSlots(int, int, int, unsigned short, int);
int main_RunFrameLoop(void*, int);
unsigned int d2_UpdateActiveItemSlots(void);

int gm_LookupSpecialObject(int);
void d2_SetFormVisibility(int, int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

int d2_ShowModalMessageBox(int, int);
int d2_GetControlValue(int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDE 0x005bac10 */
void d2_ShowInventoryPanel(void)
{
	int dlg;
	int i;

	if (d2_InventoryPanelWindowId != -1) {
		return;
	}
	if (d2_TutorialAllowsFlag(0x1000) == 0) {
		return;
	}
	d2_DispatchTutorialInput(0x14, 0, 0, 0);
	dlg = d2_LoadForm(d2_ViewportWidth - 0x158, d2_ScreenHeight - 0x108, "panel\\inventory_2");
	d2_SetForm(dlg, 0);
	d2_Windows[d2_CurrentWindowId].margin[0] = 0x18;
	d2_Windows[d2_CurrentWindowId].margin[1] = 0x18;
	d2_Windows[d2_CurrentWindowId].margin[2] = 0x18;
	d2_Windows[d2_CurrentWindowId].margin[3] = 0x18;
	d2_SetForm(dlg, 0);
	d2_SetOverlayAnimation(0, 0);
	d2_OpenEntityQuickSlots(d2_CurrentWindowId, 0, 0, gm_LocalPlayerSlot, 0x1f3b);
	if (main_RunFrameLoop((void*) d2_ShowInventoryPanel, 0x657c7) != 0) {
		do {
			d2_UpdateActiveItemSlots();
			if (d2_DialogButtonAction != -1 || CountDisplayCounters() != 0) {
				for (i = 0; i < 6; i++) {
					if (d2_InventoryItemButtons[i].item != 0 && d2_CurrentElementId == d2_InventoryItemButtons[i].btn) {
						if (gm_LookupSpecialObject(*(unsigned short*) d2_InventoryItemButtons[i].item) != 0) {
							d2_SetFormVisibility(dlg, 0);
							d2_ConfirmUseObjekt((unsigned short*) d2_InventoryItemButtons[i].item);
							d2_SetElementValue(d2_InventoryItemButtons[i].btn, 0, 0x3e7, 0);
							ResetDisplayCounters();
							d2_SetFormVisibility(dlg, 1);
						}
						else {
							d2_ShowModalMessageBox((int) txt_TextEntries[4071], 0);
						}
					}
				}
			}
			if (io_RightButtonReleased != 0) {
				if (CountDisplayCounters() != 0) {
					for (i = 0; i < 6; i++) {
						if (d2_InventoryItemButtons[i].item != 0 &&
							d2_GetControlValue(d2_InventoryItemButtons[i].btn) != 0) {
							d2_SetElementValue(d2_InventoryItemButtons[i].btn, 0, 0x3e7, 0);
						}
					}
					ResetDisplayCounters();
				}
				else {
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((void*) d2_ShowInventoryPanel, 0x657c7) != 0);
	}
	d2_CloseInventoryPanel();
	d2_DestroyForm(dlg);
	d2_DispatchTutorialInput(0x14, 0, 1, 0);
}
