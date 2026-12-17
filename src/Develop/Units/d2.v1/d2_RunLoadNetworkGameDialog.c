#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern char gm_InWorldHud;
#endif
#include <string.h>

/* SIZE 0x220 */
typedef struct {
	int f0;
	int id;
	int slot;
	unsigned char used;
	char padd[0xc];
	char name[0x207];
} SaveItem;

#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
extern int g_14ac644;

int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
#include "Develop/Units/d2.v1/d2_form_window.h"
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"
void d2_PopulateSaveSlotList(int, int, void*, void*, char*, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* Gold hover/window accesses and state views verified at 0x005d4400. */
#if defined(REBREW_GOLD)
#define NETWORK_MENU_HOVER_PARENT ((char*) d2_Controls[((GuiWin*) 0xf8f120)[d2_HoveredWindow].id].parent)
#define NETWORK_MENU_WINDOW(slot) ((char*) &((GuiWin*) 0xf8f120)[slot])
#define io_LeftButtonPressed (*(int*) 0x1467398)
#define g_14ac644 (*(int*) 0x14414e4)
#define ls_NetworkSavePath ((char*) 0x75e360)
#else
#define NETWORK_MENU_HOVER_PARENT                                                                                      \
	(*(char**) (&((D2_CONTROL_TL*) d2_Controls)[((D2_WIN*) d2_Windows)[d2_HoveredWindow].slot].parent))
#define NETWORK_MENU_WINDOW(slot) ((char*) &((D2_WIN*) d2_Windows)[slot])
#endif

/* ADDRESS: GOLDDETL 0x005c1e90 */
int d2_RunLoadNetworkGameDialog(void)
{
	int result;
	int style;
	int h;
	int count_label_id;
	int down_button_id;
	int up_button_id;
	SaveItem items[16];
	char buf[0x4200];
	int i;

	result = 0;
	style = main_LoopFlags;
	h = d2_LoadForm(0, 0, "menu\\loadgame_new");
	d2_PositionFormWindows(h, 1);
	d2_CenterForm(h, 2);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(0, 2);
	io_AppendText((char*) (0x1c57));
	d2_SetForm(0, 0);
	D2_WINDOW_SCROLLBAR(
		0x214,
		0x168,
		d2_CurrentWindowId,
		D2_GET_FORM_WINDOW(h, 1),
		0x82,
		&down_button_id,
		&up_button_id,
		&count_label_id
	);
	d2_PopulateSaveSlotList(h, 1, items, buf, "gamedata/network", 1);
	while (main_RunFrameLoop(d2_RunLoadNetworkGameDialog, style) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed != 0) {
			for (i = 0; i < 16; i++) {
				if (items[i].used != 0 && items[i].slot != -1 &&
					(d2_CurrentElementId == items[i].id || d2_HoveredWindow == items[i].slot ||
					 (d2_HoveredWindow != -1 && NETWORK_MENU_HOVER_PARENT == NETWORK_MENU_WINDOW(items[i].slot)))) {
					goto found;
				}
			}
			continue;
		found:
			if (gm_InWorldHud == 0 || d2_ConfirmTextIdMessageBox(g_14ac644, 0x101) != 0) {
				strcpy(ls_NetworkSavePath, items[i].name);
				d2_DialogCloseRequested = 1;
				result = 1;
			}
		}
	}
	d2_DestroyForm(h);
	return result;
}
