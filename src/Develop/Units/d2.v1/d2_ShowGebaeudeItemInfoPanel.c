/* SIZE 0x3cc */
/* clang-format off */
#include "Develop/Units/d2.v1/d2_window_view.h"
/* clang-format on */

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x5c];
	int f5c;
	char pad60[0x2f4 - 0x60];
} Ent;

extern int d2_InfoPanelFormId;
#ifndef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#endif
extern char str_panel_infopanel_gebaeude[];
extern char str_Z_s_A_gt_s_lt_A_s[];
extern char str_Z_s_A_s[];
extern char str_Z_s_2[];
extern char* d2_VisitedBuilding;
extern unsigned char* d2_InteriorBuilding;
extern int d2_CurrentWindowId;
/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

extern char* lpObjektePROT;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
extern int g_14ad0d8;
extern int g_14ad0dc;
extern int d2_InfoPanelPickerBtnId;
extern int d2_InfoPanelTopButtonId;

#if defined(REBREW_GOLD)
int d2_LoadForm(short a, short b, char* s);
#else
int d2_LoadForm(int a, int b, char* s);
#endif
void d2_SetForm(int h, int mode);
int io_AppendText(char*, ...);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short x, short y, int kind, int owner);
#else
int d2_AddElementToWindow(int x, int y, int kind, int owner);
#endif
unsigned short* gm_ResolveParentEntity(unsigned short* e);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);

#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/d2.v1/gold_window.h"
/* clang-format on */
#define ITEM_INFO_SCREEN_WIDTH d2_ViewportWidth
#define ITEM_INFO_WINDOW_WIDTH (((GOLD_GUI_WINDOW*) 0xf8f120)[d2_CurrentWindowId].width)
#define ITEM_INFO_CONTROL_VALUE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].value_04c)
#else
#define ITEM_INFO_SCREEN_WIDTH d2_ViewportWidth
#define ITEM_INFO_WINDOW_WIDTH (((D2_WIN*) d2_Windows)[d2_CurrentWindowId].width)
#define ITEM_INFO_CONTROL_VALUE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_05c)
#endif

/* ADDRESS: GOLDDETL 0x00516be0 */
void d2_ShowGebaeudeItemInfoPanel(unsigned short* item)
{
	unsigned char* store;
	unsigned short* parent;
	char* rec;
	int id;
	int fl;

	store = 0;
	if (d2_InfoPanelFormId != -1) {
		return;
	}
	if (*item >= 0x92 && *item <= 0x97) {
		return;
	}
	if (*item == 0x2db) {
		return;
	}
	d2_InfoPanelFormId = d2_LoadForm(ITEM_INFO_SCREEN_WIDTH - 0x68, 0x106, str_panel_infopanel_gebaeude);
	d2_SetForm(d2_InfoPanelFormId, 1);
	if (((unsigned char*) d2_VisitedBuilding) != 0 || d2_InteriorBuilding != 0) {
		store =
			((unsigned char*) d2_VisitedBuilding) != 0 ? ((unsigned char*) d2_VisitedBuilding) : d2_InteriorBuilding;
	}
	if (store != 0) {
		if (store[5] != 0) {
			io_AppendText(str_Z_s_A_gt_s_lt_A_s, *store * 14 + 0x48e, store + 5, *item * 2 + 0x9a8);
		}
		else {
			io_AppendText(str_Z_s_A_s, *store * 14 + 0x48e, *item * 2 + 0x9a8);
		}
	}
	else {
		io_AppendText(str_Z_s_2, *item * 2 + 0x9a8);
	}
	d2_SetForm(d2_InfoPanelFormId, 0);
	id = d2_AddElementToWindow(((ITEM_INFO_WINDOW_WIDTH - 0x30) >> 1) - 1, 0x48, *item + 0xdf, d2_CurrentWindowId);
	ITEM_INFO_CONTROL_VALUE(id) = 1;
	rec = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*item];
	if (store != 0 && (*rec == 2 || *rec == 6)) {
		parent = gm_ResolveParentEntity(item);
		fl = ((int (*)(int id, unsigned char* store, int a, int b))
				  gm_GetEntityUiFlags)(gm_LocalPlayerSlot, store, 0, 0);
		if (*parent != gm_LocalPlayerSlot && !(fl & 0x10)) {
			d2_InfoPanelPickerBtnId = d2_CreateWindowTextButton(0, 0xa6, g_14ad0dc);
		}
		else {
			if (gm_CollectBuildingSubObjects(store, item, 0)) {
				d2_InfoPanelTopButtonId = d2_CreateWindowTextButton(0, 0x8c, g_14ad0d8);
			}
			d2_InfoPanelPickerBtnId = d2_CreateWindowTextButton(0, 0xa6, g_14ad0dc);
		}
	}
}
