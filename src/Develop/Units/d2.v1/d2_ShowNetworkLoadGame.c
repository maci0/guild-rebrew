#include "Develop/Units/d2.v1/d2_window_scrollbar.h"

#include <stdio.h>
#include <string.h>

/* SIZE 0x210 */
typedef struct {
	char pad0[9];
	char name[0x80];
	char text[0x187];
} Rec;

/* SIZE 0x220 */
typedef struct {
	char id;
	char pad1[3];
	int h;
	int window_id;
	int padc;
	Rec rec;
} Slot;

/* SIZE 0x7c */
typedef struct {
	int f0;
	char name[0x78];
} Msg;

/* SIZE 0x3cc */
#include "Develop/Units/d2.v1/d2_win.h"

/* SIZE 0x2f4 */
#if !defined(REBREW_GOLD)
typedef struct {
	char pad0[0x10];
	int f10;
	int f14;
	char pad18[0x28];
	D2_WIN* f40;
	char pad44[0x2b0];
} Ctl;
#endif

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern char str_menu_loadgame_new[];
extern char str_gamedata_network[];
extern char str_Gamedata_network_s_SAV[];
extern int vfs_RootDir;
extern char* g_14ac64c;
extern char* g_14ac604;
#include "Develop/Units/d2.v1/client_dialog_state.h"

int d2_LoadForm(int, int, char*);
void d2_PositionFormWindows(int, int);
void d2_CenterForm(int, int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
#include "Develop/Units/d2.v1/d2_form_window.h"
void d2_PopulateSaveSlotList(int, int, void*, void*, char*, int);
void d2_SetElementEnabled(int, int);
int main_RunFrameLoop(void*, int);
typedef struct VFS_FILE VFS_FILE;
typedef struct VFS_DIR VFS_DIR;
VFS_FILE* vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);
void d2_SetSlotVisibility(int, int);
int d2_EditSlotTextInput(int, int, char*);
void d2_ShowStatusBanner(char*);
int cm_RequestSysMessage(int, Msg*);
void d2_DestroyForm(int);
#include "Develop/Units/d2.v1/d2_gui.h"
/* Gold native window/control/string operands verified at 0x005d4a70. */
#if defined(REBREW_GOLD)
#define NETWORK_SAVE_WINDOW_STATE(id) (*(int*) ((char*) d2_Windows + 0x250 + (id) * 0x3c4))
#define NETWORK_SAVE_HOVER_PARENT (d2_Controls[((GuiWin*) d2_Windows)[d2_HoveredWindow].id].parent)
#define NETWORK_SAVE_WINDOW(id) (&((GuiWin*) d2_Windows)[id])
#define NETWORK_SAVE_CONTROL_X(id) (d2_Controls[id].x)
#define NETWORK_SAVE_CONTROL_Y(id) (d2_Controls[id].y)
void d2_FreeWindowSlot(int);
void d2_ApplyElementEnabled(int, int);
#define d2_DestroyForm d2_FreeWindowSlot
#define d2_SetSlotVisibility d2_ApplyElementEnabled
#else
#define NETWORK_SAVE_WINDOW_STATE(id) (*(int*) &((D2_WIN*) d2_Windows)[id].pad3c[0x224])
#define NETWORK_SAVE_HOVER_PARENT                                                                                      \
	((D2_WIN*) ((D2_CONTROL_TL*) d2_Controls)[((D2_WIN*) d2_Windows)[d2_HoveredWindow].slot].parent)
#define NETWORK_SAVE_WINDOW(id) (&((D2_WIN*) d2_Windows)[id])
#define NETWORK_SAVE_CONTROL_X(id) (((D2_CONTROL_TL*) d2_Controls)[id].x)
#define NETWORK_SAVE_CONTROL_Y(id) (((D2_CONTROL_TL*) d2_Controls)[id].y)
#endif

#if defined(REBREW_GOLD)
#define g_14ac64c (*(char**) 0x14414ec)
#endif

/* ADDRESS: GOLDDETL 0x005c24f0 */
int d2_ShowNetworkLoadGame(const char* preview)
{
	int i;
	int form_id;
	int slot_list_window;
	int wait;
	int up_button_id;
	int down_button_id;
	int count_label_id;
	int st;
	Msg m;
	char tmp[0x104];
	Slot slots[16];
	Rec recs[32];
	int flag;

	(void) preview;

	wait = main_LoopFlags;
	form_id = d2_LoadForm(0, 0, str_menu_loadgame_new);
	d2_PositionFormWindows(form_id, 1);
	d2_CenterForm(form_id, 2);
	d2_SetForm(form_id, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(0, 2);
	io_AppendText((char*) (0x1c58));
	d2_SetForm(0, 0);
	D2_WINDOW_SCROLLBAR(
		0x214,
		0x168,
		d2_CurrentWindowId,
		D2_GET_FORM_WINDOW(form_id, 1),
		0x82,
		&down_button_id,
		&up_button_id,
		&count_label_id
	);
	d2_PopulateSaveSlotList(form_id, 1, slots, recs, str_gamedata_network, 1);
	d2_SetElementEnabled(slots[0].h, 0);
	slot_list_window = D2_GET_FORM_WINDOW(form_id, 1);
	while (main_RunFrameLoop((void*) d2_ShowNetworkLoadGame, wait) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed != 0 && NETWORK_SAVE_WINDOW_STATE(slot_list_window) == 0) {
			for (i = 2; i < 16; i++) {
				if (d2_CurrentElementId != slots[i].h && d2_HoveredWindow != slots[i].window_id) {
					if (d2_HoveredWindow == -1) {
						continue;
					}
					if (NETWORK_SAVE_HOVER_PARENT != NETWORK_SAVE_WINDOW(slots[i].window_id)) {
						continue;
					}
				}
				flag = 0;
				sprintf(tmp, str_Gamedata_network_s_SAV, slots[i].rec.name);
				if (vfs_LookupPath(tmp, (VFS_DIR*) vfs_RootDir, (VFS_DIR**) &st)) {
					flag = 1;
				}
				d2_SetSlotVisibility(slots[i].h, 0);
				if (!d2_EditSlotTextInput(
						NETWORK_SAVE_CONTROL_X(slots[i].h),
						NETWORK_SAVE_CONTROL_Y(slots[i].h),
						slots[i].rec.text
					)) {
					d2_SetSlotVisibility(slots[i].h, 1);
					break;
				}
				if (!flag || d2_ConfirmTextIdMessageBox((int) g_14ac64c, 0x101)) {
					if (!ls_CanSaveGame()) {
						d2_ShowStatusBanner(g_14ac604);
					}
					else {
						memset(&m, 0, sizeof(m));
						m.f0 = i;
						strcpy(m.name, slots[i].rec.text);
						cm_RequestSysMessage(0xf, &m);
					}
					d2_DialogCloseRequested = 1;
				}
				d2_SetSlotVisibility(slots[i].h, 1);
			}
		}
	}
	d2_DestroyForm(form_id);
	return 0;
}
