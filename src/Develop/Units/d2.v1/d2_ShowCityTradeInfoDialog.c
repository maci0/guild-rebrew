#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_win_view_tl.h"
#ifdef REBREW_GOLD
extern char d2_Forms[];
#define TRADE_FORM_WINDOW d2_Forms[0xc]
#define TRADE_WINDOW_ALPHA 0x394
#define TRADE_WINDOW_MARGINS 0x398
#else
extern char g_103814c[];
#define TRADE_FORM_WINDOW g_103814c
#define TRADE_WINDOW_ALPHA 0x3a4
#define TRADE_WINDOW_MARGINS 0x3a8
#endif
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char d2_Windows[];
#include "Develop/DieGildeAddOn/game/season_slots.h"

char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
void d3_AnimateCameraToNode(int, int);
int main_RunFrameLoop(void*, int);
int d2_LoadForm(D2_COORD, D2_COORD, char*);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_SetBackgroundTexture(const char* name, int win);
char* gm_QueryEntities(int, ...);
char* gm_FindSlotById(int, int);
unsigned short* gm_NextEntityQueryMatch(void);
int sprintf(char*, const char*, ...);

#if defined(REBREW_GOLD)
int d2_AddTradeGoodPriceTile(int x, int y, int layer, int itemId, int a5);
#define d2_DrawPricedItemSlot d2_AddTradeGoodPriceTile
#endif

/* ADDRESS: GOLDTL 0x005a31b0 */
/* ADDRESS: GOLD 0x00599fd0 */
/* ADDRESS: GOLDDE 0x00599ef0 */
/* ADDRESS: GOLDDETL 0x00588030 */
void d2_ShowCityTradeInfoDialog(char* building)
{
	char name[260];
	int win;
	OBJECT_INSTANCE* win2;
	unsigned short* it;
	char* slot;
	int p;
	int k;
	int idx;
	int n;
	unsigned int flag;
	int object;
	double dt;
	char* windowData;

	flag = 0;
	windowData = 0;
	if (building[0] != 'G') {
		return;
	}
	p = (int) d3_FindSceneObject(0, 0x100, 0, "dummy_Kartentisch_RECHTS_UNTEN");
	if (p != 0) {
		d3_AnimateCameraToNode(p, d3_CameraAnimDuration);
	}
	object = (int) d3_FindSceneObject(0, 0x40, 0, "ob_KARTENTISCH");
	idx = -1;
	k = -1;
	if (main_RunFrameLoop((void*) d2_ShowCityTradeInfoDialog, 0x677c7)) {
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			if (k != 1) {
				if (idx != -1) {
					d2_DestroyForm(idx);
				}
				idx = d2_LoadForm(0, 0, "Handel\\Handel_Stadtinfo");
				d2_CenterDialogWindows(idx);
				d2_SetForm(idx, 0);
				win = d2_CurrentWindowId * D2_WINDOW_SIZE;
				*(int*) (win + ((int) &d2_Windows + TRADE_WINDOW_MARGINS)) = 0x18;
				*(int*) (win + ((int) &d2_Windows + TRADE_WINDOW_MARGINS + 4)) = 0x18;
				*(int*) (win + ((int) &d2_Windows + TRADE_WINDOW_MARGINS + 8)) = 0x1c;
				*(int*) (win + ((int) &d2_Windows + TRADE_WINDOW_MARGINS + 12)) = 0xb;
				d2_SetForm(idx, 1);
				io_AppendText((char*) 0x1a11);
				d2_SetForm(idx, 5);
				io_AppendText(
					(char*) 0x1a14,
					*(int*) (building + 0x65) * 0x2f4 + gm_TownTable,
					gm_SeasonTable[*(int*) (building + 0x65)].unk_00
				);
				windowData = d2_Windows + *(int*) (idx * D2_FORM_SIZE + (int) &TRADE_FORM_WINDOW) * D2_WINDOW_SIZE;
				sprintf(
					name,
					"Wappen128_ns_Stadt_%s",
					(char*) (*(int*) (building + 0x65) * 0x2f4 + (int) gm_TownTable)
				);
				d2_SetBackgroundTexture(name, *(int*) windowData);
				*(int*) (windowData + TRADE_WINDOW_ALPHA) = 0;
				flag = gm_GameTicks;
				slot = gm_QueryEntities(*(int*) (building + 0x5d), 2, 0, 0x1db, 6);
				if (slot == 0) {
					return;
				}
				win2 = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 0, 0x1dc, 6);
				if (win2 == 0) {
					return;
				}
				n = 0;
				d2_SetForm(idx, 3);
				io_AppendText((char*) 0x1a12);
				it = (unsigned short*) gm_QueryEntities(((OBJECT_INSTANCE*) slot)->children, 1, 5);
				while (it != 0) {
					p = (int) gm_FindSlotById(*(int*) (building + 0x65), *it);
					if (p != 0 && *(int*) (p + 4) != 0) {
						d2_DrawPricedItemSlot(
							(n % 4) * 0x3c + 0xe,
							(n / 4) * 0x50 + 0x1e,
							d2_CurrentWindowId,
							*it,
							*(int*) (building + 0x65)
						);
						n++;
					}
					it = gm_NextEntityQueryMatch();
				}
				n = 0;
				d2_SetForm(idx, 4);
				io_AppendText((char*) 0x1a13);
				it = (unsigned short*) gm_QueryEntities(win2->children, 1, 5);
				while (it != 0) {
					p = (int) gm_FindSlotById(*(int*) (building + 0x65), *it);
					if (p != 0 && *(int*) (p + 4) != 0) {
						d2_DrawPricedItemSlot(
							(n % 4) * 0x3c + 0xe,
							(n / 4) * 0x50 + 0x1e,
							d2_CurrentWindowId,
							*it,
							*(int*) (building + 0x65)
						);
						n++;
					}
					it = gm_NextEntityQueryMatch();
				}
				k = 1;
			}
			dt = (double) ((unsigned int) gm_GameTicks - flag) * (1.0 / 650.0);
			if (!(dt < 0.35)) {
				dt = 0.35;
			}
			*(float*) (windowData + TRADE_WINDOW_ALPHA) = dt;
		} while (main_RunFrameLoop((void*) d2_ShowCityTradeInfoDialog, 0x677c7));
		if (idx != -1) {
			d2_DestroyForm(idx);
		}
	}
	if (object != 0) {
		d3_AnimateCameraToNode(object, d3_CameraAnimDuration);
	}
}
