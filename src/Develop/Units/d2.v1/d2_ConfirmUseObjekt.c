/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

typedef struct Req {
	unsigned short* s;
	int id;
	int arg;
	int dir;
	int pad;
} Req;
/* SIZE 0x14 */

typedef struct Rec {
	char pad0[0x10];
	int mask;
	char pad14[4];
	unsigned short price;
} Rec;

typedef struct Btn {
	int btn;
	unsigned short* item;
} Btn;
/* SIZE 8 */

typedef struct Ent {
	char pad0[0x1ec];
	int mask;
	char pad1f0[0x21c - 0x1f0];
} Ent;
/* SIZE 0x21c */

typedef struct Player {
	int pad0;
	int handle;
} Player;

extern int d2_DialogButtonAction;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern int io_RightButtonReleased;
extern unsigned char gm_ClientModeFlags;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/client_types.h"
/* clang-format on */
extern D2_ITEM_BUTTON d2_InventoryItemButtons[6];
extern char* d2_InventoryPanelEntity;
extern unsigned char gm_ActiveTownIndex;

Rec* gm_LookupSpecialObjectRecord(int key, int* out);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
char* gm_LookupSpecialObject(int);
int io_AppendText(char*, ...);
void d2_SetOverlayAnimation(int, int);
void d2_ResetUiInputAndBounds(void);
void io_FormatTextBuffer(char*, int, ...);
void d2_SetFormVisibility(int, int);
int d2_ShowModalMessageBox(char*, int);
int d2_GetControlValue(int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

#ifdef REBREW_GOLD
#define USEOBJ_CONFIRM_ACTION 0
#else
#define USEOBJ_CONFIRM_ACTION 2
#endif

/* ADDRESS: GOLDDETL 0x005a87c0 */
int d2_ConfirmUseObjekt(unsigned short* item)
{
	Req r = {0};
	int tmp;
	char text[0x400];
	Rec* rec;
	int dlg;
	int buy;
	int id;
	int i;

	buy = 0;
	rec = gm_LookupSpecialObjectRecord(*item, &tmp);
	if (rec != 0) {
		dlg = d2_LoadForm(0, 0, "panel\\useobj");
		d2_CenterDialogWindows(dlg);
		d2_SetForm(dlg, 1);
		if ((rec->mask & ((Ent*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])->mask) == 0 &&
			gm_LookupSpecialObject(id = *item) != 0) {
			io_AppendText((char*) (0xfe3), id * 2 + 0x9a8, rec->price, id * 2 + 0x9a8);
		}
		else {
			io_AppendText((char*) (0xfe4), *item * 2 + 0x9a8);
		}
		d2_SetOverlayAnimation(0, 0);
		d2_ResetUiInputAndBounds();
		d2_DialogButtonAction = -1;
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
				buy = 0;
			}
			if (d2_DialogButtonAction != -1) {
				if (d2_DialogButtonAction == USEOBJ_CONFIRM_ACTION) {
					buy = 1;
					d2_DialogCloseRequested = 1;
				}
				else if (d2_DialogButtonAction == 1 && ((*(char*) &gm_ClientModeFlags) & 0x80) == 0) {
					io_FormatTextBuffer(text, 0xfe6, *item * 2 + 0x9a8, *item * 2 + 0x9a8);
					d2_SetFormVisibility(dlg, 0);
					if (d2_ShowModalMessageBox(text, 1) != 0) {
						for (i = 0; i < 6; i++) {
							if (((Btn*) d2_InventoryItemButtons)[i].item != 0 &&
								(id = d2_GetControlValue(((Btn*) d2_InventoryItemButtons)[i].btn)) != 0) {
								cm_SendSellObjekt(
									-1,
									((Player*) d2_InventoryPanelEntity)->handle,
									*((Btn*) d2_InventoryItemButtons)[i].item,
									id,
									gm_ActiveTownIndex,
									0
								);
								d2_SetElementValue(((Btn*) d2_InventoryItemButtons)[i].btn, 0, 0x3e7, 0);
							}
						}
						ResetDisplayCounters();
					}
					d2_SetFormVisibility(dlg, 1);
					buy = 0;
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop(d2_ConfirmUseObjekt, 0x677c7) != 0);
		d2_DestroyForm(dlg);
		if (buy == 0) {
			return 0;
		}
		r.s = item;
		r.id = -1;
		r.arg = -1;
		r.dir = 0;
		r.pad = 0;
		gm_UseSpecialObject(((Ent*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]), (struct Cmd*) &r);
	}
	return r.dir;
}
