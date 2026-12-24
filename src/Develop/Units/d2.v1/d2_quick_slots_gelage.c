/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37[0x21];
	int x58;
	char pad5c[0x9c];
} Packet;

typedef struct {
	int x0;
	int x4;
	char pad8[0x214];
} Player;

/* clang-format off */
#include "Develop/Units/d2.v1/d2_win.h"
/* clang-format on */
#ifdef REBREW_GOLD
typedef struct D2_WIN {
	char pad00[0x3a0];
	char pad3a8[0x3c4 - 0x3a0];
} D2_WIN;
#endif

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Win_1015f40 d2_Windows[0x60];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern char s_6ac738[];
extern char s_6ac730[];

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int gm_AccumulateTyped2(Player*);
int gm_AmountToUnits(int, char);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
int d2_GetControlValue(int);
int gm_ConvertUnitsToAmount(int, char);
void cm_SendLogAction(char*);
void cm_RequestMoveCredits(int, int, char, int);
int cm_SendCopyEntityData(Packet*);
void cm_SendTraceEnd(char*);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
typedef struct {
	int id;
	int v;
} Pair;

extern D2_ITEM_BUTTON d2_InventoryItemButtons[6];
extern char* d2_InventoryPanelEntity;
extern char* d2_CurrentWindow;
extern int g_10161cc[];

int d2_CreateChildWindow(int, int, int, int, int, int);
int d2_AddElementToWindow(int, int, int, int);

/* ADDRESS: GOLDTL 0x006abb00 */
int d2_InventoryPanelWindowId = 0xffffffff;

/* ADDRESS: GOLD 0x005ba080 */
/* ADDRESS: GOLDTL 0x005c5b10 */
/* ADDRESS: GOLDDETL 0x005a7d90 */
/* ADDRESS: GOLDDE 0x005b9f30 */
void d2_RunGelageDialog(char* a)
{
/* GOLD's window record is 8 bytes shorter ahead of the four margins, and
 * its accept button reports action 0 instead of 2. */
#ifdef REBREW_GOLD
#define GELAGE_ACCEPT_ACTION 0
#define GELAGE_CENTER_FORM d2_CenterDialogWindows
#define GELAGE_FREE_FORM d2_DestroyForm
	typedef struct {
		char pad00[0x398];
		char pad3a8[0x3c4 - 0x398];
	} GELAGE_WIN;
#else
#define GELAGE_ACCEPT_ACTION 2
#define GELAGE_CENTER_FORM d2_CenterDialogWindows
#define GELAGE_FREE_FORM d2_DestroyForm
	typedef D2_WIN GELAGE_WIN;
#endif
	int btn2;
	Packet pkt;
	int dlg;
	int s;
	int sl;
	int v;

	dlg = d2_LoadForm(0, 0, "special\\gelage");
	GELAGE_CENTER_FORM(dlg);
	d2_SetForm(dlg, 0);
	*(int*) &((GELAGE_WIN*) d2_Windows)[d2_CurrentWindowId].pad3a8[0] = 0xe;
	*(int*) &((GELAGE_WIN*) d2_Windows)[d2_CurrentWindowId].pad3a8[4] = 0xe;
	*(int*) &((GELAGE_WIN*) d2_Windows)[d2_CurrentWindowId].pad3a8[8] = 0xe;
	*(int*) &((GELAGE_WIN*) d2_Windows)[d2_CurrentWindowId].pad3a8[12] = 0xe;
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x19a9));
	d2_SetForm(dlg, 2);
	s = io_AppendText((char*) (0x19aa), gm_ActiveTownIndex);
	sl = d2_GetWindowListItem(dlg, 2, s);
	btn2 = d2_GetWindowListItem(dlg, 2, s + 1);
	v = gm_AmountToUnits(gm_AccumulateTyped2(&((Player*) gm_EntitySlotTable)[gm_LocalPlayerSlot]), gm_ActiveTownIndex) >
				1000
			? 1000
			: gm_AmountToUnits(
				  gm_AccumulateTyped2(&((Player*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
				  gm_ActiveTownIndex
			  );
	d2_SetElementValue(sl, 0x64, v, 0x64);
	if (main_RunFrameLoop((void*) d2_RunGelageDialog, 0x677c7) != 0) {
		do {
			if (d2_DialogButtonAction == GELAGE_ACCEPT_ACTION) {
				if (btn2 != -1 && d2_CurrentElementId == btn2) {
					v = gm_ConvertUnitsToAmount(d2_GetControlValue(sl), gm_ActiveTownIndex);
					memset(&pkt, 0, sizeof(pkt));
					pkt.type = 0x38;
					pkt.x8 = ((Player*) gm_EntitySlotTable)[gm_LocalPlayerSlot].x4;
					pkt.xc = *(int*) (a + 1);
					pkt.name = (*&gm_GameTime);
					pkt.x36 = 1;
					pkt.x58 = v;
					cm_SendLogAction("party");
					cm_RequestMoveCredits(
						-1,
						((Player*) gm_EntitySlotTable)[gm_LocalPlayerSlot].x4,
						gm_ActiveTownIndex,
						v
					);
					cm_SendCopyEntityData(&pkt);
					cm_SendTraceEnd("party");
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d2_RunGelageDialog, 0x677c7) != 0);
	}
	d3_EndCameraAndUiMode();
	GELAGE_FREE_FORM(dlg);
}

#ifndef REBREW_GOLD /* d2_OpenEntityQuickSlots.c has the Gold version */
/* ADDRESS: GOLDTL 0x005c5da0 */
/* ADDRESS: GOLDDETL 0x005a8020 */
void d2_OpenEntityQuickSlots(int layer, int x, int y, unsigned short who, int text)
{
	int i;

	if (d2_InventoryPanelWindowId == -1) {
		for (i = 0; i < 6; i++) {
			((Pair*) d2_InventoryItemButtons)[i].id = -1;
			((Pair*) d2_InventoryItemButtons)[i].v = 0;
		}
		d2_InventoryPanelEntity = gm_EntitySlotTable + who * 540;
		d2_InventoryPanelWindowId = d2_CreateChildWindow(x, y, 0xcd, 0xc4, 0x10, layer);
		d2_AddElementToWindow(0, 0, 0x587, d2_InventoryPanelWindowId);
		d2_CreateChildWindow(0, 0x2c, *(int*) (d2_CurrentWindow + 0xc), 0x1e, 0x110, d2_CurrentWindowId);
		g_10161cc[d2_CurrentWindowId * 243] = 0x54;
		io_AppendText((char*) (text));
	}
}
#endif
