/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/control_kinds.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/Units/d2.v1/d2_entered_building.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/DieGildeAddOn/game/gm_slot_table_kind.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include <math.h>
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
#include "Develop/Units/d3/client_scene_transform.h"
#include <stdio.h>
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/DieGildeAddOn/game/hourly_weather.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/sky_presets.h"
#include "Develop/Units/d3/d3_gold_scene_visit.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
#include <stdlib.h>
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/DieGildeAddOn/game/client_game_tables.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/script_flags.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/DieGildeAddOn/game/game_player.h" /* NOLINT(readability-duplicate-include): Native compilation needs gm_LocalPlayerSlot. */
#include "Develop/Units/vfs/vfs.h"
#include "Develop/Units/d2.v1/d2_win_view_tl.h"
#include <stdarg.h>
#include "Develop/Units/d2.v1/d2_capacity.h"
#include "Develop/Units/dd_vesa/dd_vesa.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_04.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_06.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/sonnenstrahlen.h"
#include "Develop/Units/net/net.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/Units/Msx/msx.h"
/* clang-format on */
typedef struct H75_D2_CONTROL_TL {
	char pad00[0x1d0];
	int flags_1d0;
	char pad1d4[0x2f4 - 0x1d4];
} H75_D2_CONTROL_TL;

typedef struct H97_D2_CONTROL_TL {
	int value_000;
#ifdef REBREW_GOLD
	char pad04[0x2ec - 0x04];
#else
	char pad04[0x2f4 - 0x04];
#endif
} H97_D2_CONTROL_TL;

#if defined(REBREW_GOLD)
typedef struct H105_D2_WIN {
	char pad00[0x08];
	short width;
	char pad0a[0x3c4 - 0x0a];
} H105_D2_WIN;
#else
typedef struct H105_D2_WIN {
	char pad00[0x0c];
	int width;
	char pad10[0x3cc - 0x10];
} H105_D2_WIN;
#endif

#if defined(REBREW_GOLD)
typedef struct H105_D2_CONTROL_TL {
	char pad00[0x74];
	short font;
	char pad76[0x2ec - 0x76];
} H105_D2_CONTROL_TL;
#else
typedef struct H105_D2_CONTROL_TL {
	char pad00[0x84];
	int font;
	char pad88[0x2f4 - 0x88];
} H105_D2_CONTROL_TL;
#endif

typedef struct H106_D2_CONTROL_TL {
	char pad00[0x20];
	int kind;
	char pad24[0x24];
	int value_048;
	char pad4c[0x04];
	void* value_050;
	char pad54[0x2f4 - 0x54];
} H106_D2_CONTROL_TL;

typedef struct {
	char pad0[0x27c];
	int id;
#ifdef REBREW_GOLD
	char pad280[0x3c4 - 0x280];
#else
	char pad280[0x3cc - 0x280];
#endif
} HUD_WINDOW;

/* hud.c unified forward declarations */
extern void d2_SetElementValue(int, ...);
extern void* gm_StartFilteredEntitySearch(int, ...);
extern void evt_RequestScriptExit(void*, ...);
/* removed dup: extern int d2_GetControlValue(int, ...); */
extern float gm_RandomFloat01(void);
extern char* sv_HoveredCharacter;
extern char* d2_SelectFont(int);
extern void d2_DrawWordWrappedText(int, ...);
extern unsigned char* d2_InteriorBuilding;
extern char* sv_SelectedBuilding;
extern char* sv_HoveredObjekt;
extern char* d2_VisitedBuilding;
extern int main_LoopFlags;
extern char* d2_CurrentWindow;
extern int main_FrameHandlerStack[];
extern char* tp_d2_GroundplanSurface;
extern void* sb_PlayVoice(void*, const char*, int, int, int, int, int);
extern int cm_RequestSysMessage(int, ...);
extern unsigned short gm_RandomMod(int);

/* removed conflicting: extern void d2_SetForm(int, int); */
extern void* gm_QueryEntities(int, ...);
extern void* gm_NextEntityQueryMatch(void);
extern char* he_StartHandlungSearch(int, ...);
extern char* evt_FindScriptById(int);
extern char* evt_LoadGfxScript(const char*);
extern int evt_CallScriptFunction(void*, ...);
extern void* vfs_RootDir;

/* --- main_SampleFrameCounter.c --- */

/* ADDRESS: GOLDTL 0x00525e90 */
/* ADDRESS: GOLDDETL 0x0050f150 */
/* ADDRESS: GOLDDE 0x00520ec0 */
void main_SampleFrameCounter(void)
{
	float f;

	f = main_FrameCounter;
	main_FrameCounter = 0;
	main_FrameRate = f;
}

/* --- main_InitFrameProfile.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDDETL 0x0050f170 */
void main_InitFrameProfile(void)
{
	tb_OpenFunction(main_SampleFrameCounter, 0x47);
	memset(sv_EntityGreyTintFlags, 0, 0x300);
	memset(d3_ActiveBombs, 0, 0x100);
}
#endif

/* --- main_CloseFrameRateTimer.c --- */
void main_SampleFrameCounter();
/* removed dup: int tb_CloseFunction(void* callback); */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00520f40 */
/* ADDRESS: GOLDDE 0x00520f10 */
void main_CloseFrameRateTimer(void)
{
	tb_CloseFunction((void*) main_SampleFrameCounter);
}
#else
/* ADDRESS: GOLDTL 0x00525ee0 */
/* ADDRESS: GOLDDETL 0x0050f1a0 */
void main_CloseFrameRateTimer(void)
{
	tb_CloseFunction((void*) main_SampleFrameCounter);
}
#endif

/* --- d2_ResetUiInputAndBounds.c --- */

extern char str_empty[];

void d2_SetOverlayAnimation(int a, int b);
void d2_ShowStatusBanner(char* text);
void d2_SetMouseTooltip(char* text);

/* ADDRESS: GOLD 0x00520f50 */
/* ADDRESS: GOLDDETL 0x0050f1b0 */
/* ADDRESS: GOLDDE 0x00520f20 */
void d2_ResetUiInputAndBounds(void)
{
	d2_SetOverlayAnimation(0, 0);
	ResetDisplayCounters();
	io_ClearInputState();
	d2_ShowStatusBanner(str_empty);
	d2_SetMouseTooltip(str_empty);
	CursorOsBypass = 1;
	io_MouseLeftBound = 0;
	io_MouseTopBound = 0;
	io_MouseRightBound = d2_ViewportWidth - 8;
	io_MouseBottomBound = d2_ScreenHeight;
}

/* --- d2_CheckActionBlocker.c --- */
/* removed conflicting: void io_FormatTextBuffer(void*, int, ...); */
/* removed dup: int d2_ShowModalMessageBox(void*, int); */

/* ADDRESS: GOLDDETL 0x0050f220 */
/* ADDRESS: GOLDDE 0x00520f90 */
int d2_CheckActionBlocker(void* obj, int value)
{
	char buf[0x80];

	if (*(int*) ((char*) obj + 0x194) < value && value != 0) {
		io_FormatTextBuffer(buf, 0x74, value);
		d2_ShowModalMessageBox(buf, 0);
		return 0;
	}
	return 1;
}

/* --- d2_CheckOwnerBlocked.c --- */
void* gm_FindBuildingOwner(void*);

/* ADDRESS: GOLDDETL 0x0050f270 */
/* ADDRESS: GOLDDE 0x00520fe0 */
int d2_CheckOwnerBlocked(void* entity)
{
	char buf[0x100];
	void* p;

	p = gm_FindBuildingOwner(entity);
	if (p != 0 && (((ENTITY_SLOT*) p)->f_1b4.u8 & 1)) {
		io_FormatTextBuffer(buf, 0x78, ((ENTITY_SLOT*) p)->entity_index.u16);
		d2_ShowModalMessageBox(buf, 0x100);
		return 1;
	}
	return 0;
}

/* --- gm_CheckEntityStock.c --- */
int gm_QueryEntitySum(int, int);

/* ADDRESS: GOLDDETL 0x0050f2d0 */
/* ADDRESS: GOLDDE 0x00521040 */
int gm_CheckEntityStock(void* entity, int amount, int item_id)
{
	char buf[0x40];

	if (gm_QueryEntitySum(*(int*) ((char*) entity + 0x178), item_id) < amount && amount != 0) {
		io_FormatTextBuffer(buf, 0x75, (unsigned char) item_id);
		d2_ShowModalMessageBox(buf, 0);
		return 0;
	}
	return 1;
}

/* --- d2_CheckFundsAndNotify.c --- */
/* removed conflicting: void io_FormatTextBuffer(char*, int, int); */
/* removed dup: void d2_ShowModalMessageBox(char*, int); */

/* ADDRESS: GOLDDETL 0x0050f330 */
/* ADDRESS: GOLDDE 0x005210a0 */
int d2_CheckFundsAndNotify(short* container, int account_id, int lim, int player_idx)
{
	char buf[0x200];

	if (gm_QueryEntitySum(account_id, player_idx) < lim && lim != 0) {
		if (container != 0 && *container == 0x142) {
			io_FormatTextBuffer(buf, 0x76, (unsigned char) player_idx);
		}
		else if (container != 0 && *container == 0x115) {
			io_FormatTextBuffer(buf, 0x77, (unsigned char) player_idx);
		}
		else {
			io_FormatTextBuffer(buf, 0x75, (unsigned char) player_idx);
		}
		d2_ShowModalMessageBox(buf, 4);
		return 0;
	}
	return 1;
}

/* --- d2_ShowModalMessageBox.c --- */
typedef struct H8_Ctl {
	char pad0[0x20];
	int f20;
	char pad24[0x2d0];
} H8_Ctl;
/* SIZE 0x2f4 */

/* SIZE 0x30 */

extern char d2_ModalMsgBoxActiveLock;
/* removed dup: extern char* d2_CurrentWindow; */

/* removed conflicting: int d2_LoadForm(D2_COORD, D2_COORD, char*); */
/* removed conflicting void d2_SetForm(int, int); */
void d2_CenterDialogWindows(int);
int d2_CreateRadioGroup(int);
void d2_AddToRadioGroup(int, int);
void d2_SelectRadioGroup(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
/* removed conflicting: int main_RunFrameLoop(void*, int); */
void d2_UpdateRadioGroup(int);
void d2_BringFormToFront(int);
void d2_DestroyForm(int);
/* ADDRESS: GOLDTL 0x00526120 */
/* ADDRESS: GOLD 0x00521180 */
/* ADDRESS: GOLDDE 0x00521150 */
/* ADDRESS: GOLDDETL 0x0050f3e0 */
int d2_ShowModalMessageBox(char* text, int flags)
{
	int wait;
	int result;
	unsigned int start;
	int timer;
#if !defined(REBREW_GOLD)
	int bar;
#endif
	int dlg;
	int list;
	int screen;
	int i;
	int id;

	start = (*(unsigned int*) &gm_GameTicks);
	timer = -1;
	result = 0;
	if (d2_ModalMsgBoxActiveLock != 0) {
		return 0;
	}
	wait = main_LoopFlags & ~0x38;
	if (flags & 2) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_Autosize");
	}
	else if (flags & 0x10) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_BIG");
	}
	else if (flags & 0x20) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_VERY_BIG");
	}
	else if (flags & 0x100) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_NONE_PERGA");
		d2_SetForm(dlg, 1);
	}
	else {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox");
	}
	if (flags & 8) {
		wait = 0x717c6;
	}
	io_AppendText(text);
	screen = d2_CurrentWindowId;
	d2_CenterDialogWindows(dlg);
	d2_ModalMsgBoxActiveLock = 1;
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < ((D2_GUI_WINDOW*) d2_CurrentWindow)->control_count; i++) {
		id = ((D2_GUI_WINDOW*) d2_CurrentWindow)->control_ids[i];
		if (((D2_GUI_CONTROL*) d2_Controls)[id].kind != d2_CONTROL_WINDOW) {
			d2_AddToRadioGroup(list, id);
		}
	}
	d2_SelectRadioGroup(list, 0);
	d2_SetForm(dlg, 0);
#if defined(REBREW_GOLD)
	if (flags & 0x80) {
		timer = d2_AddWindowValueGauge(
			0x1c,
			((D2_GUI_WINDOW*) d2_CurrentWindow)->height - 0x18,
			((D2_GUI_WINDOW*) d2_CurrentWindow)->width - 0x40,
			0,
			0x1f4,
			0x83,
			0x42,
			d2_CurrentWindowId
		);
	}
#else
	bar = flags & 0x80;
	if (bar) {
		timer = d2_AddWindowValueGauge(
			0x1c,
			((D2_GUI_WINDOW*) d2_CurrentWindow)->height - 0x18,
			((D2_GUI_WINDOW*) d2_CurrentWindow)->width - 0x40,
			0,
			0x1f4,
			0x83,
			0x42,
			d2_CurrentWindowId
		);
	}
#endif
	while (main_RunFrameLoop((int) d2_ShowModalMessageBox, wait) != 0) {
		d2_UpdateRadioGroup(list);
		if (flags & 0x40) {
			d2_BringFormToFront(dlg);
		}
		if (d2_DialogButtonAction == D2_ACTION_CONFIRM && d2_HoveredWindow == screen) {
			result = ((int*) d2_RadioGroupItems)[list * 35] + 1;
			d2_DialogCloseRequested = 1;
		}
		else if ((d2_DialogButtonAction == 1 && d2_HoveredWindow == screen) || io_LastKeyScancode == 1) {
			result = 0;
			d2_DialogCloseRequested = 1;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
#if defined(REBREW_GOLD)
		if ((flags & 0x80) && timer != -1) {
#else
		if (bar && timer != -1) {
#endif
			d2_SetElementValue(timer, 0, 0x1f4, (int) ((*(unsigned int*) &gm_GameTicks) - start));
		}
		if ((flags & 4) && (*(unsigned int*) &gm_GameTicks) > start + 0x1f4) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_ModalMsgBoxActiveLock = 0;
	d2_ClearRadioGroup(list);
	d2_DestroyForm(dlg);
	return result;
}

/* --- d2_ShowGreenMessageBox.c --- */
/* SIZE 0x30 */

typedef struct {
	char pad0[0x20];
	int kind;
	char pad24[0x2d0];
} Obj2f4;
/* SIZE 0x2f4 */

typedef List8c_102cbc8 List8c;
/* SIZE 0x8c */

extern char d2_GreenMsgBoxActiveLock;
/* removed dup: extern char* d2_CurrentWindow; */
extern List8c_102cbc8 d2_RadioGroupItems[];

/* removed conflicting: int d2_LoadForm(D2_COORD, D2_COORD, char*); */
/* removed conflicting void d2_SetForm(int, int); */
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
void d2_CenterDialogWindows(int);
int d2_CreateRadioGroup(int);
void d2_AddToRadioGroup(int, int);
void d2_SelectRadioGroup(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
/* removed conflicting: int main_RunFrameLoop(void*, int); */
void d2_UpdateRadioGroup(int);
void d2_BringFormToFront(int);
void d2_DestroyForm(int);

/* ADDRESS: GOLD 0x00521440 */
/* ADDRESS: GOLDDE 0x00521410 */
/* ADDRESS: GOLDDETL 0x0050f690 */
int d2_ShowGreenMessageBox(char* title, char* text, unsigned int flags)
{
	int mode;
	int h;
	int result;
	unsigned int start;
	int id;
	int f80;
	int list;
	int i;
	int k;

	start = (*(unsigned int*) &gm_GameTicks);
	id = -1;
	result = 0;
	if (d2_GreenMsgBoxActiveLock != 0) {
		return 0;
	}
	mode = main_LoopFlags & ~0x38;
	h = d2_LoadForm(0, 0, "misc\\MessageBoxGreen");
	if (flags & 8) {
		mode = 0x717c6;
	}
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	if (title != 0) {
		io_AppendText(title);
	}
	d2_SetForm(h, 2);
	io_AppendText(text);
	d2_CenterDialogWindows(h);
	d2_GreenMsgBoxActiveLock = 1;
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < ((D2_GUI_WINDOW*) d2_CurrentWindow)->control_count; i++) {
		k = ((D2_GUI_WINDOW*) d2_CurrentWindow)->control_ids[i];
		if (((D2_GUI_CONTROL*) d2_Controls)[k].kind != d2_CONTROL_WINDOW) {
			d2_AddToRadioGroup(list, k);
		}
	}
	d2_SelectRadioGroup(list, 0);
	d2_SetForm(h, 0);
	f80 = flags & 0x80;
	if (f80) {
		id = d2_AddWindowValueGauge(
			0x1c,
			((D2_GUI_WINDOW*) d2_CurrentWindow)->height - 0x18,
			((D2_GUI_WINDOW*) d2_CurrentWindow)->width - 0x40,
			0,
			500,
			0x83,
			0x42,
			d2_CurrentWindowId
		);
	}
	while (main_RunFrameLoop((int) d2_ShowGreenMessageBox, mode) != 0) {
		d2_UpdateRadioGroup(list);
		if (flags & 0x40) {
			d2_BringFormToFront(h);
		}
		if (d2_DialogButtonAction != D2_ACTION_CONFIRM) {
			if (d2_DialogButtonAction == 1 || io_LastKeyScancode == 1) {
				d2_DialogCloseRequested = 1;
				result = 0;
			}
		}
		else {
			d2_DialogCloseRequested = 1;
			result = d2_RadioGroupItems[list].n + 1;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (f80 && id != -1) {
			d2_SetElementValue(id, 0, 500, (int) ((*(unsigned int*) &gm_GameTicks) - start));
		}
		if ((flags & 4) && (*(unsigned int*) &gm_GameTicks) > start + 500) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_GreenMsgBoxActiveLock = 0;
	d2_ClearRadioGroup(list);
	d2_DestroyForm(h);
	return result;
}

/* --- d2_RunMessageBox.c --- */
#if defined(REBREW_GOLD)
typedef struct H09_GuiWin {
	char pad00[0x4];
	short x;
	short y;
	short width;
	short height;
	char pad0c[0x18 - 0xc];
	int* list;
	short count;
	char pad1e[0x28 - 0x1e];
	int f28;
	char pad2c[0x248 - 0x2c];
	short scroll;
	char pad24a[0x264 - 0x24a];
	int f264;
	char pad268[0x26c - 0x268];
	int id;
	char pad270[0x27c - 0x270];
	short font;
	char pad27e[0x280 - 0x27e];
	int active;
	char pad284[0x3a8 - 0x284];
	int f3a8;
	int f3ac;
	char pad3b0[0x3c4 - 0x3b0];
} H09_GuiWin;

typedef struct H09_GuiEnt {
	int id;
	char pad04[0x8 - 0x4];
	int f08;
	char* data;
	short x;
	short y;
	short w;
	short f16;
	int kind;
	short f1c;
	short f1e;
	short f20;
	short f22;
	short f24;
	char pad26[0x28 - 0x26];
	int f28;
	int f2c;
	H09_GuiWin* parent;
	char pad34[0x3c - 0x34];
	int hidden;
	int f40;
	char pad44[0x48 - 0x44];
	int dirty;
	int f4c;
	char pad50[0x74 - 0x50];
	short font;
	char pad76[0x78 - 0x76];
	int bild_offset;
	char* buf;
	union {
		char text[0x1c0 - 0x80];
		struct {
			char copy[0x40];
			int len;
		} edit;
		struct {
			int f80;
			int f84;
			unsigned char f88;
			char pad89[0x90 - 0x89];
			int f90;
		} num;
	} u;
	int flags;
	char pad1c4[0x1e0 - 0x1c4];
	int target;
	char pad1e4[0x2ec - 0x1e4];
} H09_GuiEnt;

extern char d2_RunMsgBoxActiveLock;
/* removed dup: extern char* d2_CurrentWindow; */
/* removed dup: extern H09_GuiEnt* d2_Controls; */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"

int d2_LoadForm(short x, short y, char* name);
int io_AppendText(char* format_selector, ...);
void d2_CenterDialogWindows(int k);
/* removed dup: int d2_CreateRadioGroup(int n, ...); */
void d2_AddToRadioGroup(int g, int id);
void d2_SelectRadioGroup(int g, int sel);
/* removed conflicting int d2_SetForm(int k, int i); */
int d2_AddWindowValueGauge(
	int x,
	int y,
	int barLength,
	int value,
	int maxValue,
	int resourceId,
	int flags,
	int windowId
);
/* removed conflicting: int main_RunFrameLoop(int handler_fn, unsigned int flags); */
void d2_UpdateRadioGroup(int groupIndex);
void d2_BringFormToFront(int k);
/* removed conflicting: void d2_SetElementValue(int id, ...); */
void d2_ClearRadioGroup(int i);
void d2_DestroyForm(int index);

/* Modal message box: flags pick the layout, 0x80 adds a progress slider,
 * 0x40 brings the form forward each frame, 4 closes after 500 ticks. */
/* ADDRESS: GOLD 0x005216d0 */
/* ADDRESS: GOLDDE 0x005216a0 */
int d2_RunMessageBox(int parent, int flags)
{
	int style;
	int n;
	int h;
	unsigned int saved;
	int dlg;
	int list;
	int i;
	int id;

	saved = gm_GameTicks;
	h = -1;
	n = 0;
	if (d2_RunMsgBoxActiveLock != 0) {
		return 0;
	}
	style = main_LoopFlags & ~0x38;
	if (flags & 2) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_Autosize");
	}
	else if (flags & 0x10) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_BIG");
	}
	else if (flags & 0x20) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_VERY_BIG");
	}
	else {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox");
	}
	if (flags & 8) {
		style = 0x717c6;
	}
	io_AppendText((char*) (parent));
	d2_CenterDialogWindows(dlg);
	d2_RunMsgBoxActiveLock = 1;
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < ((H09_GuiWin*) d2_CurrentWindow)->count; i++) {
		id = ((H09_GuiWin*) d2_CurrentWindow)->list[i];
		if (d2_Controls[id].kind != 0x40) {
			d2_AddToRadioGroup(list, id);
		}
	}
	d2_SelectRadioGroup(list, 0);
	d2_SetForm(dlg, 0);
	if (flags & 0x80) {
		h = d2_AddWindowValueGauge(
			0x1c,
			((H09_GuiWin*) d2_CurrentWindow)->height - 0x20,
			((H09_GuiWin*) d2_CurrentWindow)->width - 0x40,
			0,
			0x1f4,
			0x83,
			0x42,
			d2_CurrentWindowId
		);
	}
	while (main_RunFrameLoop((int) d2_RunMessageBox, style) != 0) {
		d2_UpdateRadioGroup(list);
		if (flags & 0x40) {
			d2_BringFormToFront(dlg);
		}
		if (d2_DialogButtonAction != 0) {
			if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
				n = 0;
			}
		}
		else {
			d2_DialogCloseRequested = 1;
			n = 1;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if ((flags & 0x80) && h != -1) {
			d2_SetElementValue(h, 0, 0x1f4, gm_GameTicks - saved);
		}
		if (flags & 4) {
			if ((unsigned int) gm_GameTicks > saved + 0x1f4u) {
				d2_DialogCloseRequested = 1;
			}
		}
	}
	d2_RunMsgBoxActiveLock = 0;
	d2_ClearRadioGroup(list);
	d2_DestroyForm(dlg);
	return n;
}
#else
typedef struct H10_Ctl {
	char pad0[0x20];
	int f20;
	char pad24[0x2d0];
} H10_Ctl;
/* SIZE 0x2f4 */

typedef struct Screen {
	char pad0[0xc];
	int xc;
	int x10;
	char pad14[0x14];
	int* ids;
	int count;
} Screen;
/* SIZE 0x30 */

extern char d2_RunMsgBoxActiveLock;
/* Screen* d2_CurrentWindow */
/* removed dup extern char* d2_Controls; */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"

/* removed conflicting: int d2_LoadForm(int, int, char*); */
/* removed conflicting void d2_SetForm(int, int); */
int io_AppendText(char*, ...);
void d2_CenterDialogWindows(int);
/* removed dup: int d2_CreateRadioGroup(int n, ...); */
void d2_AddToRadioGroup(int, int);
void d2_SelectRadioGroup(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
/* removed conflicting: int main_RunFrameLoop(void*, int); */
void d2_UpdateRadioGroup(int);
void d2_BringFormToFront(int);
/* removed conflicting: void d2_SetElementValue(int, int, int, int); */
void d2_ClearRadioGroup(int);
void d2_DestroyForm(int);

/* Modal message box: flags pick the layout (2, 0x10, 0x20), 8 the wait
 * value, 0x80 a progress bar, 4 closes after 0x1f4 ticks of g_6b7fac,
 * 0x40 calls d2_BringFormToFront each frame. Returns the 1/0 close code. */
/* ADDRESS: GOLDTL 0x00526660 */
/* ADDRESS: GOLDDETL 0x0050f920 */
int d2_RunMessageBox(int parent, int flags)
{
	int style;
	int n;
	int h;
	unsigned int saved;
	int dlg;
	int list;
	int i;
	int id;

	saved = gm_GameTicks;
	h = -1;
	n = 0;
	if (d2_RunMsgBoxActiveLock != 0) {
		return 0;
	}
	style = main_LoopFlags & ~0x38;
	if (flags & 2) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_Autosize");
	}
	else if (flags & 0x10) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_BIG");
	}
	else if (flags & 0x20) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_VERY_BIG");
	}
	else {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox");
	}
	if (flags & 8) {
		style = 0x717c6;
	}
	io_AppendText((char*) (parent));
	d2_CenterDialogWindows(dlg);
	d2_RunMsgBoxActiveLock = 1;
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < ((Screen*) d2_CurrentWindow)->count; i++) {
		id = ((Screen*) d2_CurrentWindow)->ids[i];
		if (*(int*) (d2_Controls + id * 756 + 0x20) != 0x40) {
			d2_AddToRadioGroup(list, id);
		}
	}
	d2_SelectRadioGroup(list, 0);
	d2_SetForm(dlg, 0);
	if (flags & 0x80) {
		h = d2_AddWindowValueGauge(
			0x1c,
			((Screen*) d2_CurrentWindow)->x10 - 0x20,
			((Screen*) d2_CurrentWindow)->xc - 0x40,
			0,
			0x1f4,
			0x83,
			0x42,
			d2_CurrentWindowId
		);
	}
	while (main_RunFrameLoop((int) d2_RunMessageBox, style) != 0) {
		d2_UpdateRadioGroup(list);
		if (flags & 0x40) {
			d2_BringFormToFront(dlg);
		}
		if (d2_DialogButtonAction != 2) {
			if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
				n = 0;
			}
		}
		else {
			d2_DialogCloseRequested = 1;
			n = 1;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if ((flags & 0x80) && h != -1) {
			d2_SetElementValue(h, 0, 0x1f4, gm_GameTicks - saved);
		}
		if (flags & 4) {
			if ((unsigned int) gm_GameTicks > saved + 0x1f4u) {
				d2_DialogCloseRequested = 1;
			}
		}
	}
	d2_RunMsgBoxActiveLock = 0;
	d2_ClearRadioGroup(list);
	d2_DestroyForm(dlg);
	return n;
}
#endif

/* --- d2_OpenMessageBox.c --- */

/* removed dup: int d2_LoadForm(int, int, const char*); */
void d2_CenterDialogWindows(int);
int io_AppendText(char*, ...);
/* removed conflicting: void main_RunFrameLoop(int, int); */

/* ADDRESS: GOLDDETL 0x0050fb80 */
/* ADDRESS: GOLDDE 0x00521900 */
int d2_OpenMessageBox(int a, char flags)
{
	int h;

	if (flags & 0x10) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_BIG");
	}
	else if (flags & 0x20) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_VERY_BIG");
	}
	else {
		h = d2_LoadForm(0, 0, "misc\\Messagebox");
	}
	d2_CenterDialogWindows(h);
	io_AppendText((char*) (a));
	main_RunFrameLoop(0, main_LoopFlags);
	return h;
}

/* --- d2_EnterBuildingObjekt.c --- */

/* removed dup: extern char* lpGebaeudePROT; */

/* SIZE 0x24d: building prototype row of lpGebaeudePROT */
typedef struct {
	unsigned char type;
	char rest[0x24c];
} BUILDING_PROTO_VIEW;
/* removed conflicting: extern char* d2_InteriorBuilding; */
/* removed dup: extern char gm_EntityBlockedField[]; */

/* Scene context record; the T&L build has no unk_3dc. */
typedef struct {
	char unk_000[0x3d5];
	char needs_load; /* 0x3d5 */
	char unk_3d6[6];
#if defined(REBREW_GOLD)
	char unk_3dc[4];
#endif
} SCENE_CONTEXT_VIEW;
extern char d3_Universes[];

/* removed conflicting char* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2); */
int gm_CheckEntityType(void* p);
int gm_IsWarehouse(void* p);
int init_EnsureObjektSceneContext(void* p);
void init_LoadObjektScene(int objectTypeIndex);
void main_ExitToFrameHandler(void* p);

void d2_RunWorldHudLoop(void);
#define ENTER_BUILDING_HUD ((void*) d2_RunWorldHudLoop)

/* ADDRESS: GOLDTL 0x00526920 */
/* ADDRESS: GOLD 0x00521990 */
/* ADDRESS: GOLDDETL 0x0050fbe0 */
/* ADDRESS: GOLDDE 0x00521960 */
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText)
{
	char* hit;
	char* old;
	int saved;
	BUILDING_PROTO_VIEW* row;
	int n;

	hit = 0;
	if (d2_InsideBuildingActive != 0) {
		return;
	}
#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLDDE)
	/* The German clients have no main_LoopFlags test here. */
	if ((main_LoopFlags & 0x10000) != 0) {
		return;
	}
#endif
	if (gm_LocalPlayerSlot != 0xffff && gm_EntityBlockedField[(int) gm_LocalPlayerSlot * 540] != 0) {
		row = &((BUILDING_PROTO_VIEW*) lpGebaeudePROT)[(unsigned char) *buildingRecord];
		if (row->type != 6 && (row->type != 4 || *(int*) (buildingRecord + 0x65) !=
													 *(int*) (gm_EntityIdField + (int) gm_LocalPlayerSlot * 540))) {
			return;
		}
	}
	if (d2_VisitedBuilding != 0) {
		hit = d2_VisitedBuilding;
	}
	else if (d2_InteriorBuilding != 0) {
		hit = d2_InteriorBuilding;
	}
	d2_EnteredBuilding.entity = buildingRecord;
	d2_EnteredBuilding.objekt = (char*) gm_QueryEntities(*(int*) (buildingRecord + 0x5d), 1, 1, objektId);
	if (*buildingRecord == 0x47) {
		d2_EnteredBuilding.objekt = (char*) gm_QueryEntities(*(int*) (buildingRecord + 0x5d), 1, 0, 0xfd);
	}
	strcpy(d2_EnteredBuilding.name, entryText);
	d2_InsideBuildingActive = 1;
	if (d2_EnteredBuilding.objekt != 0 && *(unsigned short*) d2_EnteredBuilding.objekt != 0) {
		if (d2_EnteredBuilding.objekt != sv_SelectedBuilding) {
			if (buildingRecord == hit) {
				if (gm_CheckEntityType(hit) != 0) {
					*(unsigned short*) (buildingRecord + 0x29) = *(unsigned short*) d2_EnteredBuilding.objekt;
					if (sv_SelectedBuilding != 0) {
						d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth + 1;
						return;
					}
					d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth;
					return;
				}
			}
			old = sv_SelectedBuilding;
			saved = d2_SceneOverlayModalCount;
			*(unsigned short*) (buildingRecord + 0x29) = *(unsigned short*) d2_EnteredBuilding.objekt;
			if (gm_CheckEntityType(buildingRecord) == 0 && gm_IsWarehouse(buildingRecord) == 0) {
				sv_SelectedBuilding = d2_EnteredBuilding.objekt;
				d2_InsideBuildingActive = 0;
				d2_SceneOverlayModalCount = 0;
				n = init_EnsureObjektSceneContext(d2_EnteredBuilding.objekt);
				if (((SCENE_CONTEXT_VIEW*) d3_Universes)[n].needs_load != 0) {
					init_LoadObjektScene(*(unsigned short*) d2_EnteredBuilding.objekt);
				}
				sv_SelectedBuilding = old;
				d2_InsideBuildingActive = 1;
				d2_SceneOverlayModalCount = saved;
			}
			main_ExitToFrameHandler(ENTER_BUILDING_HUD);
			return;
		}
		if (main_FrameLoopDepth > main_BaseFrameLoopDepth) {
			d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth;
			return;
		}
		d2_InsideBuildingActive = 0;
		return;
	}
	if (((hit == buildingRecord)) && ((d2_InteriorBuilding == 0))) {
		d2_InsideBuildingActive = 0;
		return;
	}
	main_ExitToFrameHandler(ENTER_BUILDING_HUD);
}
D2_ENTERED_BUILDING d2_EnteredBuilding;

/* --- d2_UpdateMouseCursorOffset.c --- */
extern int d2_CursorHotspotOffsetX;
extern int d2_CursorHotspotOffsetY;

#if defined(REBREW_GOLD)
int d2_DrawMouseCursor(int, int);
#endif

/* ADDRESS: GOLDTL 0x00526b70 */
/* ADDRESS: GOLDDETL 0x0050fe20 */
/* ADDRESS: GOLDDE 0x00521ba0 */
void d2_UpdateMouseCursorOffset(void)
{
	int hotspot_x_offset;
	int hotspot_y_offset;

	hotspot_x_offset = 0;
	hotspot_y_offset = 0;
	if (d2_CursorStateId == 1) { /* NOLINT(bugprone-branch-clone): preserve native cursor state branch order. */
		hotspot_y_offset = -0x30;
	}
	else if (d2_CursorStateId == 3) { /* NOLINT(bugprone-branch-clone): preserve native cursor state branch order. */
		hotspot_x_offset = -0x28;
	}
	else if (d2_CursorStateId == 6) {
		hotspot_x_offset = -0x28;
	}
	else if (d2_CursorStateId == 8) {
		hotspot_x_offset = -0x28;
		hotspot_y_offset = -0x30;
	}
	else if (d2_CursorStateId == 7) {
		hotspot_y_offset = -0x30;
	}
#if defined(REBREW_GOLD)
	d2_DrawMouseCursor(hotspot_x_offset, hotspot_y_offset);
#else
	d2_CursorHotspotOffsetX = hotspot_x_offset;
	d2_CursorHotspotOffsetY = hotspot_y_offset;
#endif
}

/* --- d2_UpdateProgressOverlay.c --- */
typedef void(__stdcall* ClearFn)(D3D_DEVICE_VIEW*, int, int, int, int, float, int);

extern int d2_ProgressOverlayGaugeId;

extern int d2_ProgressOverlayStepCounter;
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif

void d2_UpdateHudVisibility(int show);
void d2_MarkDialogFormControls(int v);
int d2_CreateValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags);
extern char* d2_GoldUiDrawingSurface;
extern float d3_ViewportWidthF;
extern float d3_ViewportX;
#ifdef REBREW_GOLD
typedef struct D2_PROGRESS_SURF {
	int pad0;
	int width;
	int height;
} D2_PROGRESS_SURF;

void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
int d2_ClearSurface(char* surface);
/* removed conflicting: int d2_LockSurface(char* s); */
/* removed conflicting: void d2_UnlockSurface(void* s); */
void dd_PresentDrawingBuffer(void);
#else
void d2_DestroyElement(int h);
void d2_StartScreenFade(
	int left,
	int top,
	int width,
	int height,
	char* textureName,
	int duration_ticks,
	int fade_flags
);
void d3_PresentFrame(void);
#endif

/* ADDRESS: GOLDDETL 0x0050fea0 */
/* ADDRESS: GOLDDE 0x00521c10 */
void d2_UpdateProgressOverlay(int phase, int cur, int max)
{
#ifdef REBREW_GOLD
	D2_PROGRESS_SURF* back;
	float x;

	if (d2_ProgressOverlayGaugeId == -1) {
		x = d3_ViewportWidthF * 0.5f + d3_ViewportX - 205.0f;
		d2_SuppressOverlay = 1;
		d2_ProgressOverlayStepCounter = 0;
		d2_ProgressOverlayGaugeId = d2_CreateValueGauge(x, d2_ScreenHeight - 0x40, 0x190, 0, 0x190, 0x83, 0x42);
		d2_SetElementValue(d2_ProgressOverlayGaugeId, 0, 0x190, 0);
		back = *(D2_PROGRESS_SURF**) &d2_GoldUiDrawingSurface;
		d2_BlitSurfaceToSurface(0, 0, back->width, back->height, (int) d2_ScreenSurface, 0, 0, (int) back);
		if (d2_ProgressOverlayGaugeId == -1) {
			d2_ProgressOverlayStepCounter++;
			return;
		}
	}
	if (phase == 0 || d2_ProgressOverlayStepCounter % 10 == 0) {
		back = *(D2_PROGRESS_SURF**) &d2_GoldUiDrawingSurface;
		d2_BlitSurfaceToSurface(0, 0, back->width, back->height, (int) back, 0, 0, (int) d2_ScreenSurface);
	}
	if (phase == 0) {
		d2_SetElementValue(d2_ProgressOverlayGaugeId, 0, 0x190, cur * 200 / max);
	}
	else if (phase == 1) {
		d2_SetElementValue(d2_ProgressOverlayGaugeId, 0, 0x190, cur * 200 / max + 200);
		if (cur >= max - 1) {
			d2_DestroyElement(d2_ProgressOverlayGaugeId);
			d2_ProgressOverlayGaugeId = -1;
			d2_SuppressOverlay = 0;
			if (d2_HudThemeResourceId != -1) {
				d2_ClearSurface((char*) d2_ScreenSurface);
				d2_DrawResource(0, 0, d2_HudThemeResourceId, d2_ScreenSurface);
				d2_LockSurface((char*) d2_ScreenSurface);
				d2_RefreshTownView(1, 0);
				d2_UnlockSurface((void*) d2_ScreenSurface);
				back = *(D2_PROGRESS_SURF**) &d2_GoldUiDrawingSurface;
				d2_BlitSurfaceToSurface(0, 0, back->width, back->height, (int) d2_ScreenSurface, 0, 0, (int) back);
			}
			d2_SceneOverlayModalCount = 1;
		}
	}
	if (d2_ProgressOverlayStepCounter % 10 == 0 && d2_ProgressOverlayGaugeId != -1) {
		if (d2_LockSurface((char*) d2_ScreenSurface)) {
			d2_DrawValueGauge(d2_ProgressOverlayGaugeId, d2_ScreenSurface);
			d2_UpdateMouseCursorOffset();
			d2_UnlockSurface((void*) d2_ScreenSurface);
			dd_PresentDrawingBuffer();
		}
	}
	d2_ProgressOverlayStepCounter++;
#else
	if (d2_ProgressOverlayGaugeId == -1) {
		d2_SuppressOverlay = 1;
		d2_UpdateHudVisibility(0);
		d2_MarkDialogFormControls(1);
		((ClearFn) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			 ->vtbl->unk_00[36])((d3_Direct3DDevice8), 0, 0, 1, 0, 1.0f, 0);
		d2_ProgressOverlayStepCounter = 0;
		d2_ProgressOverlayGaugeId =
			d2_CreateValueGauge(d2_ViewportWidth / 2 - 0xcd, d2_ScreenHeight - 0x40, 0x190, 0, 0x190, 0x83, 0x42);
		d2_SetElementValue(d2_ProgressOverlayGaugeId, 0, 0x190, 0);
		if (d2_ProgressOverlayGaugeId == -1) {
			d2_ProgressOverlayStepCounter++;
			return;
		}
	}
	if (phase == 0) {
		d2_SetElementValue(d2_ProgressOverlayGaugeId, 0, 0x190, cur * 200 / max);
	}
	else if (phase == 1) {
		d2_SetElementValue(d2_ProgressOverlayGaugeId, 0, 0x190, cur * 200 / max + 200);
		if (cur >= max - 1) {
			d2_DestroyElement(d2_ProgressOverlayGaugeId);
			d2_ProgressOverlayGaugeId = -1;
			d2_SuppressOverlay = 0;
			d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x5a, 2);
			d2_UpdateHudVisibility(1);
			d2_MarkDialogFormControls(0);
			if (d2_HudThemeResourceId != -1) {
				d2_RefreshTownView(1, 0);
			}
			d2_SceneOverlayModalCount = 1;
		}
	}
	if (d2_ProgressOverlayStepCounter % 10 == 0 && d2_ProgressOverlayGaugeId != -1) {
		d2_RenderAllElements(1);
		d3_PresentFrame();
	}
	d2_ProgressOverlayStepCounter++;
#endif
}

/* --- d2_InitHudPanels.c --- */
#ifdef REBREW_GOLD
extern short d2_GoldScreenHeight;
extern short d2_GoldViewportWidth;
extern int d2_HudClockRectSlot;
extern int d2_HudTopBarWindowId;
extern void* d2_GoldHudRightBarShape;
extern char* d2_GoldUiDrawingSurface;
extern int d3_ViewportLeft_2;
extern int d3_ViewportTop_2;
extern int d3_ViewportRight_2;
extern int d3_ViewportBottom_2;
extern int d2_GoldDirtyMaxX;
extern int d2_GoldDirtyMaxY;
extern int d2_GoldDirtyMinX;
extern int d2_GoldDirtyMinY;
extern unsigned char shp_GoldKeyColorRed;
extern unsigned char shp_GoldKeyColorGreen;
extern unsigned char shp_GoldKeyColorBlue;
extern int d2_GoldGroundplanElements[15];
extern int d2_HudThemeResourceId;
extern int d2_EventBarToggleButtonId;
extern int* d2_GoldControlTable;
extern char* d2_GoldHudAuxSurface;

void d2_SetClipRect(int left, int top, int right, int bottom);
int d2_AllocHudRectSlot(int x, int y, int w, int h, int flag);
/* removed dup: int d2_CreateWindow(int x, int y, int w, int h, int flag); */
/* removed dup: void d2_CenterWindow(int window, int flag); */
void m_FreeTracked(void* ptr);
/* removed dup char* d2_GetResourceData */
/* removed conflicting: int d2_LockSurface(char* surface); */
int d2_ClearSurface(char* surface);
int d2_DrawSpriteFromSet(int x, int y, int surface, void* shape, unsigned char frame);
void* shp_CreateShapeFromSurface(int originX, int originY, int width, int height, char* surface, int mode, int alpha);
/* removed conflicting: int d2_UnlockSurface(void* surface); */
char* d2_CreateSurface(int* desc, int type);
int d2_CreateElement(short a, short b, int c);
void d2_SetSlotVisibility(int id, int flag);
/* ADDRESS: GOLD 0x00521eb0 */
/* ADDRESS: GOLDDE 0x00521e70 */
void d2_InitHudPanels(int resource_id)
{
	int i;
	int surface_description[16];
	char* shape;

	d2_SetClipRect(0, 0, d2_GoldViewportWidth, d2_GoldScreenHeight);
	d2_HudClockRectSlot = d2_AllocHudRectSlot(d2_GoldViewportWidth - 0x50, 0x11, 0x30, 0x30, 0);
	d2_HudTopBarWindowId = ((int (*)(int, int, int, int, int)) d2_CreateWindow)(4, 0xa, 0x288, 0x30, 0);
	d2_CenterWindow(d2_HudTopBarWindowId, 1);

	if (d2_GoldHudRightBarShape != 0) {
		m_FreeTracked(d2_GoldHudRightBarShape);
		d2_GoldHudRightBarShape = 0;
	}

	shape = d2_GetResourceData(resource_id);
	if (d2_LockSurface(d2_GoldUiDrawingSurface)) {
		d2_ClearSurface(d2_GoldUiDrawingSurface);
		d2_DrawSpriteFromSet(0, 0, (int) d2_GoldUiDrawingSurface, shape, 0);
		shp_GoldKeyColorRed = 0;
		shp_GoldKeyColorGreen = 0;
		shp_GoldKeyColorBlue = 0;
		d2_GoldHudRightBarShape = shp_CreateShapeFromSurface(
			d3_ViewportLeft_2,
			d3_ViewportTop_2,
			d3_ViewportRight_2 - d3_ViewportLeft_2 + 1,
			d3_ViewportBottom_2 - d3_ViewportTop_2,
			d2_GoldUiDrawingSurface,
			0,
			1
		);
		d2_ClearSurface(d2_GoldUiDrawingSurface);
		d2_UnlockSurface(d2_GoldUiDrawingSurface);
	}

	for (i = 0; i < 15; i++) {
		d2_GoldGroundplanElements[i] = -1;
	}

	d2_GoldDirtyMinX = d3_ViewportRight_2;
	d2_GoldDirtyMaxX = d3_ViewportLeft_2;
	d2_GoldDirtyMaxY = d3_ViewportTop_2;

	for (i = 0; i < 16; i++) {
		surface_description[i] = 0;
	}

	d2_HudThemeResourceId = resource_id;
	d2_GoldDirtyMinY = d3_ViewportBottom_2;
	surface_description[1] = 0x68;
	surface_description[2] = 0x6e;

	d2_GoldHudAuxSurface = d2_CreateSurface(surface_description, 3);
	d2_ClearSurface(d2_GoldHudAuxSurface);

	d2_EventBarToggleButtonId = d2_CreateElement(0x286, 0x23c, 0x544);
	*(int*) ((char*) (d2_GoldControlTable + d2_EventBarToggleButtonId * 187) + 0x4c) = 1;
	d2_SetSlotVisibility(d2_EventBarToggleButtonId, 0);
}
#else
#include <string.h>

/* SIZE 0x5c */
typedef struct {
	int flags;
	int width;
	int height;
	char padc[0x1c];
	int format;
	char pad2c[0x30];
} D2_SURFACE_DESC_HUD;

/* SIZE 0xc */
typedef struct {
	int handle;
	int width;
	int height;
} D2_SURFACE_HUD;

/* SIZE 0x10 */
typedef struct {
	int left;
	int top;
	int right;
	int bottom;
} D2_RECT_HUD;

#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/Units/d3/d3_object.h"
extern int d2_HudClockRectSlot;
extern int d2_HudRightBarSurface;
extern int d2_HudBottomRightSurface;
extern int d2_HudTopBarSurface;
extern int d2_HudTopBarXOffsets[3];
extern int d2_GroundplanElements[15];
#include "Develop/DieGildeAddOn/game/game_data.h"
/* removed dup: extern int tp_d2_GroundplanSurface; */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"

void d2_SetClipRect(int, int, int, int);
/* removed dup: int d2_CreateWindow(int, int, int, int, int); */
D2_SURFACE_HUD* d2_CreateSurface(D2_SURFACE_DESC_HUD*, int);
/* removed conflicting: int d2_LockSurface(D2_SURFACE_HUD*); */
void d2_DrawShapeToArgbSurface(int, int, char*, D2_SURFACE_HUD*);
int d2_CreateTiledSurface(int, int, int, int, D2_SURFACE_HUD*, int);
void d2_ReleaseSurface(D2_SURFACE_HUD*);
void d2_ClearSurface(D2_SURFACE_HUD*);
int d2_CreateElement(int, int, int);
void d2_SetSlotVisibility(int, int);

/* ADDRESS: GOLDTL 0x00526db0 */
/* ADDRESS: GOLDDETL 0x00510060 */
void d2_InitHudPanels(char* name)
{
	D2_SURFACE_DESC_HUD desc2;
	D2_SURFACE_DESC_HUD desc;
	int descriptorSize;
	D2_SURFACE_DESC_HUD* surfaceDescriptor;
	char* themeResourceData;
	D2_SURFACE_HUD* surface;

	d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	d2_HudClockRectSlot = d2_AllocHudRectSlot(d2_ViewportWidth - 0x50, 0x11, 0x30, 0x30, 0);
	d2_HudTopBarWindowId = ((int (*)(int, int, int, int, int)) d2_CreateWindow)(4, 0xa, 0x288, 0x30, 0);
	d2_CenterWindow(d2_HudTopBarWindowId, 1);
	themeResourceData = d2_LoadObj((int) name, 0);
	descriptorSize = sizeof(desc);
	surfaceDescriptor = &desc;
	/*
	 * The reference zero-fills with the hand-written block-fill prelude no
	 * msvc6 C spelling emits (archived docs/codegen-walls.md 6b).
	 */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (surfaceDescriptor);
		int fill_len_ = (int) (descriptorSize);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	__asm {
		mov edi, surfaceDescriptor ; edi = destination
		mov ebx, descriptorSize    ; ebx = byte count
		xor eax, eax               ; fill value 0
		lea ecx, [edi+edi*2]       ; ecx = 3 * destination
		and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx               ; bytes left after the head
		jle short L1               ; too short for the aligned path: do it all bytewise
		rep stosb                  ; fill one byte at a time
		mov ecx, ebx               ; ecx = bytes after the head
		and ebx, 3                 ; ebx = tail bytes
		shr ecx, 2                 ; ecx = whole dwords
		rep stosd                  ; fill four bytes at a time
	L1:
		add ecx, ebx               ; ecx = remaining bytes
		rep stosb                  ; fill one byte at a time
	}
#endif
	desc.width = d3_ScreenWidth;
	desc.height = d3_ScreenHeight;
	desc.format = 0x15;
	surface = d2_CreateSurface(&desc, 0x20);
	if (surface != 0) {
		if (d2_LockSurface(surface) != 0) {
			d2_DrawShapeToArgbSurface(0, 0, themeResourceData + *(int*) (themeResourceData + 0x45), surface);
			d2_UnlockSurface(surface);
		}
		d2_HudRightBarSurface =
			d2_CreateTiledSurface(surface->width - 0x80, 0, 0x80, surface->height - 0x80, surface, 0);
		d2_HudBottomRightSurface =
			d2_CreateTiledSurface(surface->width - 0x100, surface->height - 0x80, 0x100, 0x80, surface, 0);
		d2_HudTopBarSurface =
			d2_CreateTiledSurface(d2_HudTopBarXOffsets[main_ResolutionIndex], 0, 0x288, 0x40, surface, 0);
		d2_ReleaseSurface(surface);
	}
	m_FreeTracked(themeResourceData);
	memset(d2_GroundplanElements, 0xff, sizeof(d2_GroundplanElements));
	(*(char**) &d2_HudThemeResourceId) = name;
	((D2_RECT_HUD*) &d2_DirtyMaxX)->right = d3_ViewportRight_2;
	((D2_RECT_HUD*) &d2_DirtyMaxX)->left = d3_ViewportLeft_2;
	((D2_RECT_HUD*) &d2_DirtyMaxX)->top = d3_ViewportTop_2;
	((D2_RECT_HUD*) &d2_DirtyMaxX)->bottom = d3_ViewportBottom_2;
	memset(&desc2, 0, sizeof(desc2));
	desc2.width = 0x68;
	desc2.height = 0x6e;
	desc2.format = 0x15;
	(*(D2_SURFACE_HUD**) &tp_d2_GroundplanSurface) = d2_CreateSurface(&desc2, 3);
	d2_ClearSurface((*(D2_SURFACE_HUD**) &tp_d2_GroundplanSurface));
	d2_EventBarToggleButtonId = d2_CreateElement(0x286, 0x23c, 0x544);
	((D2_CONTROL_TL*) d2_Controls)[d2_EventBarToggleButtonId].value_05c = 1;
	d2_SetSlotVisibility(d2_EventBarToggleButtonId, 0);
}
#endif

/* --- d2_GetHudThemeResourceId.c --- */

/* removed dup: extern char io_OptPanelMode; */

extern GM_SLOT_TABLE_KIND gm_SlotTableKindView[768];

/* ADDRESS: GOLDDETL 0x005102b0 */
/* ADDRESS: GOLDDE 0x00522040 */
int d2_GetHudThemeResourceId(void)
{
	int r;
	int i;
	int k;

	r = 0x534;
	if (io_OptPanelMode == 0) {
		for (i = 0; i < 768; i++) {
			if (gm_SlotTableKindView[i].kind == 6 || gm_SlotTableKindView[i].kind == 7) {
				break;
			}
		}
		k = gm_MapEntityStatRange(gm_SlotTableKindView[i].b);
		if (k == 1 || k == 2 || k == 10) {
			r = 0x534;
		}
		else if (k == 3 || k == 4) {
			r = 0x538;
		}
		else if (k == 11 || k == 12 || k == 6) {
			r = 0x53c;
		}
		else if (k == 5 || k == 7 || k == 8 || k == 9) {
			r = 0x540;
		}
	}
	else if (io_OptPanelMode == 1) {
		r = 0x534;
	}
	else if (io_OptPanelMode == 2) {
		r = 0x538;
	}
	else if (io_OptPanelMode == 3) {
		r = 0x53c;
	}
	else if (io_OptPanelMode == 4) {
		r = 0x540;
	}
	return r;
}

/* --- d2_UpdateHudVisibility.c --- */
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_window.h"
#endif

#ifndef REBREW_GOLD
/* Window record of the T&L clients. */

/* SIZE 0x3cc */

/* removed dup extern HUD_WINDOW d2_Windows[0x60]; */
#endif

extern int d2_HudVisibleFlag;
extern int d2_GroundplanElements[15];
extern int d2_HudMsgFilterBtnId;
extern int d2_HudUnusedBtnId;
extern int d2_HudTreasuryLabelId;

void d2_SetFormVisibility(int h, int v);
void d2_SetSlotVisibility(int h, int v);

/* ADDRESS: GOLDDETL 0x00510370 */
/* ADDRESS: GOLDDE 0x00522100 */
void d2_UpdateHudVisibility(int show)
{
	int i;

	d2_HudVisibleFlag = show;
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, show);
	}
	d2_SetEventLeisteVisibility(show);
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, show);
	}
	if (d2_HudFamilyTreeButtonId != -1) {
		d2_SetSlotVisibility(d2_HudFamilyTreeButtonId, show);
	}
	if (d2_HudRankingButtonId != -1) {
		d2_SetSlotVisibility(d2_HudRankingButtonId, show);
	}
	if (d2_HudCityStatsButtonId != -1) {
		d2_SetSlotVisibility(d2_HudCityStatsButtonId, show);
	}
	if (d2_HudInventoryButtonId != -1) {
		d2_SetSlotVisibility(d2_HudInventoryButtonId, show);
	}
	if (d2_HudPlayerStatsButtonId != -1) {
		d2_SetSlotVisibility(d2_HudPlayerStatsButtonId, show);
	}
	if (d2_HudMsgFilterBtnId != -1) {
		d2_SetSlotVisibility(d2_HudMsgFilterBtnId, show);
	}
	if (d2_HudUnusedBtnId != -1) {
		d2_SetSlotVisibility(d2_HudUnusedBtnId, show);
	}
	if (d2_HudCityMapButtonId != -1) {
		d2_SetSlotVisibility(d2_HudCityMapButtonId, show);
	}
	if (d2_HudCompassButtonId != -1) {
		d2_SetSlotVisibility(d2_HudCompassButtonId, show);
	}
	if (d2_EventBarToggleButtonId != -1 && show == 0) {
		d2_SetSlotVisibility(d2_EventBarToggleButtonId, show);
	}
	if (d2_HudPlayerTitleButtonId != -1) {
		d2_SetSlotVisibility(d2_HudPlayerTitleButtonId, show);
	}
	if (d2_HudTreasuryLabelId != -1) {
		d2_SetSlotVisibility(d2_HudTreasuryLabelId, show);
	}
	if (d2_HudTopBarWindowId != -1) {
		d2_SetSlotVisibility(((HUD_WINDOW*) d2_Windows)[d2_HudTopBarWindowId].id, show);
	}
	for (i = 0; i < 15; i++) {
		if (d2_GroundplanElements[i] != -1) {
			d2_SetSlotVisibility(d2_GroundplanElements[i], show);
		}
	}
}

/* --- d2_IsHudOverlayControl.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int d2_HudUnusedBtnId;
extern int d2_HudTreasuryLabelId;

/* ADDRESS: GOLDTL 0x00527240 */
int d2_IsHudOverlayControl(int x)
{
	if (d2_HudFamilyTreeButtonId == x) {
		return 1;
	}
	if (d2_HudRankingButtonId == x) {
		return 1;
	}
	if (d2_HudCityStatsButtonId == x) {
		return 1;
	}
	if (d2_HudInventoryButtonId == x) {
		return 1;
	}
	if (d2_HudPlayerStatsButtonId == x) {
		return 1;
	}
	if (d2_HudUnusedBtnId == x) {
		return 1;
	}
	if (d2_HudCityMapButtonId == x) {
		return 1;
	}
	if (d2_HudCompassButtonId == x) {
		return 1;
	}
	if (d2_HudPlayerTitleButtonId == x) {
		return 1;
	}
	return d2_HudTreasuryLabelId == x;
}
#endif

/* --- d2_DestroyHudOverlay.c --- */
extern int d2_HudUnusedBtnId;
extern int d2_HudMsgFilterBtnId;
extern int d2_HudTreasuryLabelId;

void d2_SetFormVisibility(int h, int v);
void d2_DestroyElement(int h);
void d2_SetSlotVisibility(int h, int v);

/* ADDRESS: GOLDDETL 0x005104f0 */
/* ADDRESS: GOLDDE 0x00522280 */
void d2_DestroyHudOverlay(void)
{
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 0);
	}
	if (d2_HudFamilyTreeButtonId != -1) {
		d2_DestroyElement(d2_HudFamilyTreeButtonId);
		d2_HudFamilyTreeButtonId = -1;
	}
	if (d2_HudRankingButtonId != -1) {
		d2_DestroyElement(d2_HudRankingButtonId);
		d2_HudRankingButtonId = -1;
	}
	if (d2_HudCityStatsButtonId != -1) {
		d2_DestroyElement(d2_HudCityStatsButtonId);
		d2_HudCityStatsButtonId = -1;
	}
	if (d2_HudUnusedBtnId != -1) {
		d2_DestroyElement(d2_HudUnusedBtnId);
		d2_HudUnusedBtnId = -1;
	}
	if (d2_HudInventoryButtonId != -1) {
		d2_DestroyElement(d2_HudInventoryButtonId);
		d2_HudInventoryButtonId = -1;
	}
	if (d2_HudPlayerStatsButtonId != -1) {
		d2_DestroyElement(d2_HudPlayerStatsButtonId);
		d2_HudPlayerStatsButtonId = -1;
	}
	if (d2_HudMsgFilterBtnId != -1) {
		d2_DestroyElement(d2_HudMsgFilterBtnId);
		d2_HudMsgFilterBtnId = -1;
	}
	if (d2_HudCityMapButtonId != -1) {
		d2_DestroyElement(d2_HudCityMapButtonId);
		d2_HudCityMapButtonId = -1;
	}
	if (d2_HudCompassButtonId != -1) {
		d2_DestroyElement(d2_HudCompassButtonId);
		d2_HudCompassButtonId = -1;
	}
	if (d2_HudPlayerTitleButtonId != -1) {
		d2_DestroyElement(d2_HudPlayerTitleButtonId);
		d2_HudPlayerTitleButtonId = -1;
	}
	if (d2_HudTreasuryLabelId != -1) {
		d2_DestroyElement(d2_HudTreasuryLabelId);
		d2_HudTreasuryLabelId = -1;
	}
	if (d2_EventBarToggleButtonId != -1) {
		d2_SetSlotVisibility(d2_EventBarToggleButtonId, 0);
	}
}

/* --- d2_DestroyAllHudPanels.c --- */
extern int d2_GroundplanElements[15];
extern char* d2_GroundplanMaskSurface;
/* removed dup: extern int tp_d2_GroundplanSurface; */
extern int d2_HudRightBarSurface;
extern int d2_HudBottomRightSurface;
extern int d2_HudTopBarSurface;
extern int d2_HudClockRectSlot;
int d2_HudTopBarWindowId = 0xffffffff;
extern int d2_SelectionPanelDirty;

/* removed dup: void d2_ReleaseSurface(int h); */
void d2_CloseWindow(int h);

/* ADDRESS: GOLD 0x00522400 */
/* ADDRESS: GOLDTL 0x00527420 */
/* ADDRESS: GOLDDETL 0x00510630 */
/* ADDRESS: GOLDDE 0x005223c0 */
void d2_DestroyAllHudPanels(void)
{
	int i;

	for (i = 0; i < 15; i++) {
		if (d2_GroundplanElements[i] != -1) {
			d2_DestroyElement(d2_GroundplanElements[i]);
			d2_GroundplanElements[i] = -1;
		}
	}
	if (d2_GroundplanMaskSurface != 0) {
		d2_ReleaseSurface((void*) d2_GroundplanMaskSurface);
		d2_GroundplanMaskSurface = 0;
	}
	if (tp_d2_GroundplanSurface != 0) {
		d2_ReleaseSurface((void*) tp_d2_GroundplanSurface);
		tp_d2_GroundplanSurface = 0;
	}
#if defined(REBREW_GOLD)
	if (d2_HudRightBarSurface != 0) {
		m_FreeTracked((void*) d2_HudRightBarSurface);
		d2_HudRightBarSurface = 0;
	}
#else
	if (d2_HudRightBarSurface != 0) {
		((void (*)(void*, int)) d2_ReleaseSurfaceGroup)((void*) d2_HudRightBarSurface, 0);
		d2_HudRightBarSurface = 0;
	}
	if (d2_HudBottomRightSurface != 0) {
		((void (*)(void*, int)) d2_ReleaseSurfaceGroup)((void*) d2_HudBottomRightSurface, 0);
		d2_HudBottomRightSurface = 0;
	}
	if (d2_HudTopBarSurface != 0) {
		((void (*)(void*, int)) d2_ReleaseSurfaceGroup)((void*) d2_HudTopBarSurface, 0);
		d2_HudTopBarSurface = 0;
	}
#endif
	if (d2_EventBarToggleButtonId != -1) {
		d2_DestroyElement(d2_EventBarToggleButtonId);
		d2_EventBarToggleButtonId = -1;
	}
	if (d2_HudClockRectSlot != -1) {
		d2_FreeHudRectSlot(d2_HudClockRectSlot);
	}
	d2_DestroyHudOverlay();
	d2_HudThemeResourceId = -1;
	if (d2_HudTopBarWindowId != -1) {
		d2_CloseWindow(d2_HudTopBarWindowId);
		d2_HudTopBarWindowId = -1;
	}
	d2_DestroySelectionPanel();
	d2_SelectionPanelDirty = 1;
}

/* --- d2_LoadBuildingGroundplan.c --- */
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <string.h>
/* removed dup: extern char* lpGebaeudePROT; */
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* removed dup: void d2_ReleaseSurface(int); */
/* removed conflicting: void d2_LockSurface(int); */
/* removed conflicting: void d2_UnlockSurface(int); */
int d2_LoadBmp24Surface(char*);
int gm_GetBuildingTypeCategory(int);
/* removed dup OBJECT_INSTANCE* gm_QueryEntities */
/* removed dup OBJECT_INSTANCE* gm_NextEntityQueryMatch */
/* removed dup: int d2_CompareRgb(void*, void*); */
void d2_ReadSurfacePixel(int, int, int, void*);
int d2_WriteSurfacePixel(int, int, unsigned char, unsigned char, unsigned char, int);
int gm_GetWareIconId(void*);
/* removed dup: int d2_CreateElement(short, short, int); */
int sprintf(char*, const char*, ...);
char* strrchr(const char*, int);

/* removed conflicting: extern char* d2_VisitedBuilding; */
/* removed conflicting: extern unsigned char* d2_InteriorBuilding; */
extern int d2_GroundplanElements[15];
extern char d2_ResourceBaseDir[256];
extern unsigned char d2_GroundplanMarkerColors[15][3];
extern char* d2_GroundplanMaskSurface;
extern char* d2_GoldHudAuxSurface;
/* ADDRESS: GOLD 0x005224e0 */
/* ADDRESS: GOLDDE 0x005224a0 */
void d2_LoadBuildingGroundplan(void)
{
#define GROUNDPLAN_VISITED_BUILDING ((int) &d2_VisitedBuilding)
#define GROUNDPLAN_INTERIOR_BUILDING ((int) &d2_InteriorBuilding)
#define GROUNDPLAN_ELEMENT_IDS ((int) d2_GroundplanElements)
#define GROUNDPLAN_RESOURCE_DIR ((int) d2_ResourceBaseDir)
#define GROUNDPLAN_VIEWPORT_WIDTH ((int) &d2_ViewportWidth)
#define GROUNDPLAN_MASK_SURFACE ((int) &d2_GroundplanMaskSurface)
#define GROUNDPLAN_DISPLAY_SURFACE ((int) &d2_GoldHudAuxSurface)
	char bitmap_path[256];
	char pixel_rgb[3];
	unsigned char white[3] = {0xff, 0xff, 0xff};
	char* resource_root;
	char* category_or_path_or_palette_cursor;
	char* prototype_name;
	char* building_prototype;
	unsigned char* building_record;
	int surface_or_category_or_y;
	int ware_icon_id;
	int pixel_coordinate;
	int prototype_item_index;
	int matching_item_index;
	int groundplan_element_count;
	int mask_surface;
	OBJECT_INSTANCE* ware_instance;
	short* prototype_item_cursor;
	int prototype_item_id;
	int created_element_id;
	int pixel_or_color_index;

	surface_or_category_or_y = 0;

	resource_root = (char*) GROUNDPLAN_RESOURCE_DIR;
	groundplan_element_count = 0;
	matching_item_index = 0;
	ware_icon_id = 0;
	building_record = *(int*) GROUNDPLAN_VISITED_BUILDING ? (unsigned char*) *(int*) GROUNDPLAN_VISITED_BUILDING
														  : (unsigned char*) *(int*) GROUNDPLAN_INTERIOR_BUILDING;
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (surface_or_category_or_y) {
		d2_ReleaseSurface(surface_or_category_or_y);
		*(int*) GROUNDPLAN_MASK_SURFACE = 0;
	}
	building_prototype = (((char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned int) *building_record]));
	category_or_path_or_palette_cursor = building_prototype;
	prototype_name = category_or_path_or_palette_cursor + 1;
	sprintf(bitmap_path, "%sbmp\\groundplans\\riss_%s.bmp", resource_root, prototype_name);
	surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
	*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
	if (surface_or_category_or_y) {
		goto have_surface;
	}
	surface_or_category_or_y = gm_GetBuildingTypeCategory(*building_record);
	if (surface_or_category_or_y == 1) {
		if (*category_or_path_or_palette_cursor == 0x16) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_wirtshaus.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x0e) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_parfuemerie.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 8) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_tinkturei.bmp", resource_root);
		}
		else {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_%s.bmp", resource_root, prototype_name);
			surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
			*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
			if (surface_or_category_or_y) {
				goto have_surface;
			}
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_handwerksbetrieb.bmp", resource_root);
		}
		goto have_image;
	}
	else if (surface_or_category_or_y == 3) {
		if (*category_or_path_or_palette_cursor == 0x0f) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_rathaus.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x01) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\Riss_Arbeiterunterkunft.bmp", resource_root);
		}
		goto have_image;
	}
	else if (surface_or_category_or_y == 5) {
		sprintf(bitmap_path, "%sbmp\\groundplans\\riss_zunfthaus.bmp", resource_root);
	}
	else {
		if (*category_or_path_or_palette_cursor == 0x05) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_geldleihe.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x09) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_lagerhaus.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x07) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_kirche.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x13) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_stadtwache.bmp", resource_root);
		}
		else {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_%s.bmp", resource_root, prototype_name);
			surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
			*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
			if (surface_or_category_or_y) {
				goto have_surface;
			}
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_handwerksbetrieb.bmp", resource_root);
		}
	}
have_image:
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (!surface_or_category_or_y) {
		surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
		*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
		if (!surface_or_category_or_y) {
			return;
		}
	}
have_surface:
	d2_LockSurface(surface_or_category_or_y);
	d2_LockSurface(*(int*) GROUNDPLAN_DISPLAY_SURFACE);
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	for (pixel_coordinate = 0; pixel_coordinate < *(int*) (surface_or_category_or_y + 8); pixel_coordinate++) {
		for (pixel_or_color_index = 0; pixel_or_color_index < *(int*) (surface_or_category_or_y + 4);
			 pixel_or_color_index++) {
			d2_ReadSurfacePixel(pixel_or_color_index, pixel_coordinate, surface_or_category_or_y, pixel_rgb);
			d2_WriteSurfacePixel(
				pixel_or_color_index,
				pixel_coordinate,
				pixel_rgb[0],
				pixel_rgb[1],
				pixel_rgb[2],
				*(int*) GROUNDPLAN_DISPLAY_SURFACE
			);
			surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
		}
	}
	d2_UnlockSurface((void*) *(int*) GROUNDPLAN_DISPLAY_SURFACE);
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (surface_or_category_or_y) {
		d2_ReleaseSurface(surface_or_category_or_y);
		*(int*) GROUNDPLAN_MASK_SURFACE = 0;
	}
	category_or_path_or_palette_cursor = strrchr(bitmap_path, '.');
	*category_or_path_or_palette_cursor = 0;
	strcat(bitmap_path, "_C.bmp");
	*(int*) GROUNDPLAN_MASK_SURFACE = d2_LoadBmp24Surface(bitmap_path);
	groundplan_element_count = 0;
	d2_LockSurface(*(int*) GROUNDPLAN_MASK_SURFACE);
	mask_surface = *(int*) GROUNDPLAN_MASK_SURFACE;
	surface_or_category_or_y = 0;
	if (mask_surface) {
		while (1) {
			if (surface_or_category_or_y >= *(int*) (mask_surface + 8)) {
				break;
			}
			for (pixel_coordinate = 0; pixel_coordinate < *(int*) (mask_surface + 4); pixel_coordinate++) {
				d2_ReadSurfacePixel(pixel_coordinate, surface_or_category_or_y, mask_surface, pixel_rgb);
				if (d2_CompareRgb(pixel_rgb, white)) {
					goto next_pixel;
				}
				d2_ReadSurfacePixel(
					pixel_coordinate + 1,
					surface_or_category_or_y,
					*(int*) GROUNDPLAN_MASK_SURFACE,
					pixel_rgb
				);
				pixel_or_color_index = 0;
				category_or_path_or_palette_cursor = (char*) d2_GroundplanMarkerColors;
				while ((int) category_or_path_or_palette_cursor <
					   (int) d2_GroundplanMarkerColors + (int) sizeof(d2_GroundplanMarkerColors)) {
					if (!d2_CompareRgb(pixel_rgb, category_or_path_or_palette_cursor)) {
						if (pixel_or_color_index >= 0xf) {
							goto next_pixel;
						}
						matching_item_index = 0;
						if (*building_prototype == 2) {
							ware_instance =
								(OBJECT_INSTANCE*) gm_QueryEntities(*(unsigned int*) (building_record + 0x5d), 1, 4, 2);
							while (ware_instance) {
								if (ware_instance->type.s16 != 0xfd) {
									if (matching_item_index == pixel_or_color_index) {
										goto found;
									}
									matching_item_index++;
								}
								ware_instance = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
							}
							goto next_pixel;
						}
						prototype_item_index = 0;
						prototype_item_cursor = (short*) (building_prototype + 0x23);
						while (prototype_item_index < 0x40) {
							if (*prototype_item_cursor != -1) {
								resource_root =
									(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*prototype_item_cursor & 0x7fff].kind;
								prototype_item_id = *prototype_item_cursor & 0x7fff;
								if ((*resource_root == 2 || *resource_root == 6) && prototype_item_id != 0xfd) {
									if (matching_item_index == pixel_or_color_index) {
										goto found2;
									}
									matching_item_index++;
								}
							}
							prototype_item_index++;
							prototype_item_cursor++;
						}
						goto next_pixel;
					}
					category_or_path_or_palette_cursor += 3;
					pixel_or_color_index++;
				}
				goto next_pixel;
			found2:
				ware_instance = (OBJECT_INSTANCE*)
					gm_QueryEntities(*(unsigned int*) (building_record + 0x5d), 1, 0, prototype_item_id);
			found:
				if (ware_instance != 0) {
					ware_icon_id = gm_GetWareIconId(ware_instance);
					if (ware_icon_id != -1) {
						created_element_id = d2_CreateElement(
							(short) (*(short*) GROUNDPLAN_VIEWPORT_WIDTH + (short) pixel_coordinate - 0x7e),
							(surface_or_category_or_y + 0x4c),
							ware_icon_id
						);
						*(int*) (groundplan_element_count * 4 + GROUNDPLAN_ELEMENT_IDS) = created_element_id;
						groundplan_element_count++;
					}
				}
			next_pixel:
				mask_surface = *(int*) GROUNDPLAN_MASK_SURFACE;
			}
			surface_or_category_or_y++;
		}
	}
	surface_or_category_or_y = *(int*) GROUNDPLAN_DISPLAY_SURFACE;
	if (surface_or_category_or_y) {
		d2_UnlockSurface((void*) surface_or_category_or_y);
		mask_surface = *(int*) GROUNDPLAN_MASK_SURFACE;
	}
	if (mask_surface) {
		d2_UnlockSurface((void*) mask_surface);
	}
#undef GROUNDPLAN_MASK_SURFACE
#undef GROUNDPLAN_DISPLAY_SURFACE
#undef GROUNDPLAN_VISITED_BUILDING
#undef GROUNDPLAN_INTERIOR_BUILDING
#undef GROUNDPLAN_ELEMENT_IDS
#undef GROUNDPLAN_RESOURCE_DIR
#undef GROUNDPLAN_VIEWPORT_WIDTH
}
#else
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <string.h>
/* removed dup: extern char* lpGebaeudePROT; */
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* removed dup: void d2_ReleaseSurface(int); */
/* removed conflicting: void d2_LockSurface(int); */
/* removed conflicting: void d2_UnlockSurface(int); */
int d2_LoadBmp24Surface(char*);
int gm_GetBuildingTypeCategory(int);
/* removed dup OBJECT_INSTANCE* gm_QueryEntities */
/* removed dup OBJECT_INSTANCE* gm_NextEntityQueryMatch */
/* removed dup: int d2_CompareRgb(void*, void*); */
void d2_ReadSurfacePixel(int, int, int, void*);
int gm_GetWareIconId(void*);
int d2_CreateElement(int, int, int);
int sprintf(char*, const char*, ...);
char* strrchr(const char*, int);

/* removed conflicting: extern char* d2_VisitedBuilding; */
/* removed conflicting: extern unsigned char* d2_InteriorBuilding; */
extern int d2_GroundplanElements[15];
extern char d2_ResourceBaseDir[256];
extern unsigned char d2_GroundplanMarkerColors[15][3];
extern char* d2_GroundplanMaskSurface;
/* removed dup: extern int tp_d2_GroundplanSurface; */
/* ADDRESS: GOLDTL 0x00527540 */
/* ADDRESS: GOLDDETL 0x00510750 */
void d2_LoadBuildingGroundplan(void)
{
#define GROUNDPLAN_VISITED_BUILDING ((int) &d2_VisitedBuilding)
#define GROUNDPLAN_INTERIOR_BUILDING ((int) &d2_InteriorBuilding)
#define GROUNDPLAN_ELEMENT_IDS ((int) d2_GroundplanElements)
#define GROUNDPLAN_RESOURCE_DIR ((int) d2_ResourceBaseDir)
#define GROUNDPLAN_VIEWPORT_WIDTH ((int) &d2_ViewportWidth)
#define GROUNDPLAN_MASK_SURFACE ((int) &d2_GroundplanMaskSurface)
#define GROUNDPLAN_DISPLAY_SURFACE ((int) &tp_d2_GroundplanSurface)
	char bitmap_path[256];
	char pixel_rgb[3];
	unsigned char white[3] = {0xff, 0xff, 0xff};
	char* resource_root;
	char* category_or_path_or_palette_cursor;
	char* prototype_name;
	char* building_prototype;
	unsigned char* building_record;
	int surface_or_category_or_y;
	int ware_icon_id;
	int pixel_coordinate;
	int prototype_item_index;
	int matching_item_index;
	int groundplan_element_count;
	int mask_surface;
	OBJECT_INSTANCE* ware_instance;
	short* prototype_item_cursor;
	int prototype_item_id;
	int created_element_id;
	int pixel_or_color_index;

	resource_root = (char*) GROUNDPLAN_RESOURCE_DIR;
	surface_or_category_or_y = 0;

	groundplan_element_count = 0;
	matching_item_index = 0;
	ware_icon_id = 0;
	building_record = *(int*) GROUNDPLAN_VISITED_BUILDING ? (unsigned char*) *(int*) GROUNDPLAN_VISITED_BUILDING
														  : (unsigned char*) *(int*) GROUNDPLAN_INTERIOR_BUILDING;
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (surface_or_category_or_y) {
		d2_ReleaseSurface((void*) surface_or_category_or_y);
		*(int*) GROUNDPLAN_MASK_SURFACE = 0;
	}
	surface_or_category_or_y = *(int*) GROUNDPLAN_DISPLAY_SURFACE;
	if (surface_or_category_or_y) {
		d2_ReleaseSurface((void*) surface_or_category_or_y);
		*(int*) GROUNDPLAN_DISPLAY_SURFACE = 0;
	}
	building_prototype = (((char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned int) *building_record]));
	category_or_path_or_palette_cursor = building_prototype;
	prototype_name = category_or_path_or_palette_cursor + 1;
	sprintf(bitmap_path, "%sbmp\\groundplans\\riss_%s.bmp", resource_root, prototype_name);
	surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
	*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
	if (surface_or_category_or_y) {
		goto have_surface;
	}
	surface_or_category_or_y = gm_GetBuildingTypeCategory(*building_record);
	if (surface_or_category_or_y == 1) {
		if (*category_or_path_or_palette_cursor == 0x16) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_wirtshaus.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x0e) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_parfuemerie.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 8) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_tinkturei.bmp", resource_root);
		}
		else {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_%s.bmp", resource_root, prototype_name);
			surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
			*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
			if (surface_or_category_or_y) {
				goto have_surface;
			}
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_handwerksbetrieb.bmp", resource_root);
		}
		goto have_image;
	}
	else if (surface_or_category_or_y == 3) {
		if (*category_or_path_or_palette_cursor == 0x0f) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_rathaus.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x01) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\Riss_Arbeiterunterkunft.bmp", resource_root);
		}
		goto have_image;
	}
	else if (surface_or_category_or_y == 5) {
		sprintf(bitmap_path, "%sbmp\\groundplans\\riss_zunfthaus.bmp", resource_root);
	}
	else {
		if (*category_or_path_or_palette_cursor == 0x05) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_geldleihe.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x09) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_lagerhaus.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x07) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_kirche.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x13) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_stadtwache.bmp", resource_root);
		}
		else {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_%s.bmp", resource_root, prototype_name);
			surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
			*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
			if (surface_or_category_or_y) {
				goto have_surface;
			}
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_handwerksbetrieb.bmp", resource_root);
		}
	}
have_image:
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (!surface_or_category_or_y) {
		surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
		*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
		if (!surface_or_category_or_y) {
			return;
		}
	}
have_surface:
	d2_LockSurface(surface_or_category_or_y);
	*(int*) GROUNDPLAN_DISPLAY_SURFACE = d2_LoadBmp24Surface(bitmap_path);
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (surface_or_category_or_y) {
		d2_ReleaseSurface((void*) surface_or_category_or_y);
		*(int*) GROUNDPLAN_MASK_SURFACE = 0;
	}
	category_or_path_or_palette_cursor = strrchr(bitmap_path, '.');
	*category_or_path_or_palette_cursor = 0;
	strcat(bitmap_path, "_C.bmp");
	*(int*) GROUNDPLAN_MASK_SURFACE = d2_LoadBmp24Surface(bitmap_path);
	groundplan_element_count = 0;
	d2_LockSurface(*(int*) GROUNDPLAN_MASK_SURFACE);
	mask_surface = *(int*) GROUNDPLAN_MASK_SURFACE;
	surface_or_category_or_y = 0;
	if (!mask_surface) {
		return;
	}
	if (mask_surface) {
		while (1) {
			if (surface_or_category_or_y >= *(int*) (mask_surface + 8)) {
				break;
			}
			for (pixel_coordinate = 0; pixel_coordinate < *(int*) (mask_surface + 4); pixel_coordinate++) {
				d2_ReadSurfacePixel(pixel_coordinate, surface_or_category_or_y, mask_surface, pixel_rgb);
				if (d2_CompareRgb(pixel_rgb, white)) {
					goto next_pixel;
				}
				d2_ReadSurfacePixel(
					pixel_coordinate + 1,
					surface_or_category_or_y,
					*(int*) GROUNDPLAN_MASK_SURFACE,
					pixel_rgb
				);
				pixel_or_color_index = 0;
				category_or_path_or_palette_cursor = (char*) d2_GroundplanMarkerColors;
				while ((int) category_or_path_or_palette_cursor <
					   (int) d2_GroundplanMarkerColors + (int) sizeof(d2_GroundplanMarkerColors)) {
					if (!d2_CompareRgb(pixel_rgb, category_or_path_or_palette_cursor)) {
						if (pixel_or_color_index >= 0xf) {
							goto next_pixel;
						}
						matching_item_index = 0;
						if (*building_prototype == 2) {
							ware_instance =
								(OBJECT_INSTANCE*) gm_QueryEntities(*(unsigned int*) (building_record + 0x5d), 1, 4, 2);
							while (ware_instance) {
								if (ware_instance->type.s16 != 0xfd) {
									if (matching_item_index == pixel_or_color_index) {
										goto found;
									}
									matching_item_index++;
								}
								ware_instance = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
							}
							goto next_pixel;
						}
						prototype_item_index = 0;
						prototype_item_cursor = (short*) (building_prototype + 0x23);
						while (prototype_item_index < 0x40) {
							if (*prototype_item_cursor != -1) {
								resource_root =
									(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*prototype_item_cursor & 0x7fff].kind;
								prototype_item_id = *prototype_item_cursor & 0x7fff;
								if ((*resource_root == 2 || *resource_root == 6) && prototype_item_id != 0xfd) {
									if (matching_item_index == pixel_or_color_index) {
										goto found2;
									}
									matching_item_index++;
								}
							}
							prototype_item_index++;
							prototype_item_cursor++;
						}
						goto next_pixel;
					}
					category_or_path_or_palette_cursor += 3;
					pixel_or_color_index++;
				}
				goto next_pixel;
			found2:
				ware_instance = (OBJECT_INSTANCE*)
					gm_QueryEntities(*(unsigned int*) (building_record + 0x5d), 1, 0, prototype_item_id);
			found:
				if (ware_instance != 0) {
					ware_icon_id = gm_GetWareIconId(ware_instance);
					if (ware_icon_id != -1) {
						created_element_id = d2_CreateElement(
							(short) (*(int*) GROUNDPLAN_VIEWPORT_WIDTH + pixel_coordinate - 0x7e),
							(short) (surface_or_category_or_y + 0x4c),
							ware_icon_id
						);
						*(int*) (groundplan_element_count * 4 + GROUNDPLAN_ELEMENT_IDS) = created_element_id;
						groundplan_element_count++;
					}
				}
			next_pixel:
				mask_surface = *(int*) GROUNDPLAN_MASK_SURFACE;
			}
			surface_or_category_or_y++;
		}
	}
	d2_UnlockSurface((void*) mask_surface);
#undef GROUNDPLAN_MASK_SURFACE
#undef GROUNDPLAN_DISPLAY_SURFACE
#undef GROUNDPLAN_VISITED_BUILDING
#undef GROUNDPLAN_INTERIOR_BUILDING
#undef GROUNDPLAN_ELEMENT_IDS
#undef GROUNDPLAN_RESOURCE_DIR
#undef GROUNDPLAN_VIEWPORT_WIDTH
}
#endif

/* --- d2_UpdateBuildingGroundplan.c --- */

#pragma pack(push, 1)
typedef struct {
	unsigned char kind, unknown001[0x22];
	short entries[0x40];
	unsigned char unknown0a3[0x1aa];
} GROUNDPLAN_BLD_PROTO;
#pragma pack(pop)
typedef struct {
	int left;
	int top;
	int right;
	int bottom;
} Rect47bf;

typedef struct {
	char pad0[0x18];
	int* items;
} D2_SPRITE_SET;

extern int d3_CurrentContextIndex;
extern int d2_GroundplanCachedContextIdx;
/* removed dup: extern char* lpGebaeudePROT; */
extern char* lpObjektePROT;
extern unsigned char gm_ActiveTownIndex;
extern char gm_TownTable[];
/* removed conflicting: extern char* sv_SelectedBuilding; */
/* removed conflicting: extern char* d2_VisitedBuilding; */
/* removed conflicting: extern char* d2_InteriorBuilding; */
extern char* d2_GroundplanCachedVisitedBldg;
extern char* d2_GroundplanCachedSelectedBldg;
extern int d2_GroundplanDirtyFlag;
extern char* d2_GroundplanMaskSurface;
extern int io_LeftButtonPressed;
extern short io_ActiveCursorX;
extern int d2_GroundplanElements[15];
/* Mask colour of each groundplan position. */
unsigned char d2_GroundplanMarkerColors[15][3] = {
	{0xff, 0xfe, 0x05},
	{0x05, 0x25, 0xff},
	{0xff, 0x2f, 0x11},
	{0x05, 0xff, 0x18},
	{0xfc, 0x36, 0xe3},
	{0xff, 0x99, 0x05},
	{0x05, 0xff, 0xf6},
	{0x7a, 0x05, 0x05},
	{0xb6, 0x57, 0xff},
	{0x3c, 0x05, 0x50},
	{0x19, 0x48, 0x05},
	{0x0b, 0xc4, 0x5e},
	{0xc5, 0x05, 0x67},
	{0xef, 0x9c, 0x99},
	{0x05, 0x08, 0x72},
};
extern char str_empty[];

int d2_FindResourceByName(const char* name);
#if !defined(REBREW_GOLD)
int d2_DrawSpriteFromSet(int x, int y, int unused, D2_SPRITE_SET* s, int idx);
#endif
void* d2_QueueTexturedQuad(int x, int y, int w, int h, int tex, Rect47bf* src);
/* removed conflicting: int d2_LockSurface(void* s); */
/* removed dup: void d2_ReadSurfacePixel(...); */
/* removed conflicting: int d2_UnlockSurface(void* o); */
/* removed dup */
/* removed dup OBJECT_INSTANCE* gm_NextEntityQueryMatch */
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
void gm_ChangeBuildingRoom(int n, int v);
void d2_SetMouseTooltip(char* a);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);
int sprintf(char*, const char*, ...);
char* strupr(char*);

#if defined(REBREW_GOLD)
/* removed dup: int d2_DrawSpriteFromSet(...); */
int d2_BlitSurface(int x, int y, int w, int h, char* src, int sx, int sy, int dst, int flags);
#endif
/* ADDRESS: GOLDTL 0x005279f0 */
/* ADDRESS: GOLDDETL 0x00510c00 */
/* ADDRESS: GOLDDE 0x005229b0 */
void d2_UpdateBuildingGroundplan(unsigned int inputFlags)
{
	int room_idx;
	int idx;
	int val;
	int x;
	int y;
	int id;
	char key[4];
#if !defined(REBREW_GOLD)
	Rect47bf r;
#endif
	char name[128];
	char path[128];
	OBJECT_INSTANCE* obj_inst;
	BUILDING_PROTOTYPE* bp;
	char* p;
	char* q;
	char* s;
	char* d;
	char c;

	if (d3_CurrentContextIndex != d2_GroundplanCachedContextIdx ||
		sv_SelectedBuilding != d2_GroundplanCachedSelectedBldg ||
		d2_VisitedBuilding != d2_GroundplanCachedVisitedBldg || d2_GroundplanDirtyFlag != 0) {
		d2_GroundplanCachedVisitedBldg = d2_VisitedBuilding;
		d2_GroundplanCachedSelectedBldg = sv_SelectedBuilding;
		p = (char*) d2_GroundplanElements;
		do {
			if (*(int*) p != -1) {
				d2_DestroyElement(*(int*) p);
				*(int*) p = -1;
			}
			p += 4;
		} while ((int) p < (int) (d2_GroundplanElements + 15));
		if (d2_VisitedBuilding || d2_InteriorBuilding) {
			d2_LoadBuildingGroundplan();
		}
		d2_GroundplanCachedContextIdx = d3_CurrentContextIndex;
	}
	if (!d2_VisitedBuilding && !d2_InteriorBuilding) {
		s = &gm_TownTable[(unsigned int) gm_ActiveTownIndex * 0x2f4];
		d = name;
		do {
			c = *s;
			*d = c;
			s++;
			d++;
		} while (c);
		strupr(name);
		sprintf(path, "_STADTWAPPEN_%s", name);
		idx = d2_FindResourceByName(path);
		if (idx == -1) {
			idx = d2_FindResourceByName("_STADTWAPPEN_BERLIN");
		}
		val = (int) d2_GetResourceData(idx);
#if defined(REBREW_GOLD)
		d2_DrawSpriteFromSet(
			d2_ViewportWidth - 0x6e,
			0x5b,
			d2_ScreenSurface,
			(char*) val,
			(unsigned char) (d2_ResourceOffset + 1)
		);
#else
		d2_DrawSpriteFromSet(
			d2_ViewportWidth - 0x6e,
			0x5b,
			d2_ScreenSurface,
			(D2_SPRITE_SET*) val,
			d2_ResourceOffset + 1
		);
#endif
	}
	else {
		if (tp_d2_GroundplanSurface) {
#if defined(REBREW_GOLD)
			d2_BlitSurface(
				0,
				0,
				*(int*) (tp_d2_GroundplanSurface + 4),
				*(int*) (tp_d2_GroundplanSurface + 8),
				tp_d2_GroundplanSurface,
				d2_ViewportWidth - 0x6e,
				0x5b,
				d2_ScreenSurface,
				1
			);
#else
			r.left = 0;
			r.top = 0;
			r.right = *(int*) (tp_d2_GroundplanSurface + 0x54);
			r.bottom = *(int*) (tp_d2_GroundplanSurface + 0x58);
			d2_QueueTexturedQuad(
				d2_ViewportWidth - 0x6e,
				0x5b,
				0x68,
				0x6e,
				*(int*) (tp_d2_GroundplanSurface + 0x20),
				&r
			);
#endif
		}
		if (inputFlags & 0x2000) {
			x = (io_ActiveCursorX - d2_ViewportWidth) + 0x72;
			y = io_ActiveCursorY - 0x59;
			if (d2_GroundplanMaskSurface && x >= 0 && x < *(int*) (d2_GroundplanMaskSurface + 4) && y >= 0 &&
				y < *(int*) (d2_GroundplanMaskSurface + 8)) {
				d2_LockSurface(d2_GroundplanMaskSurface);
				d2_ReadSurfacePixel(x, y, (int) d2_GroundplanMaskSurface, (unsigned char*) key);
				idx = 0;
				q = (char*) d2_GroundplanMarkerColors;
				do {
					if (!d2_CompareRgb(key, q)) {
						break;
					}
					q += 3;
					idx++;
				} while ((int) q < (int) d2_GroundplanMarkerColors + (int) sizeof(d2_GroundplanMarkerColors));
				d2_UnlockSurface(d2_GroundplanMaskSurface);
				if (idx < 0xf) {
					if (d2_VisitedBuilding) {
						obj_inst = 0;
						bp = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *d2_VisitedBuilding];
						room_idx = 0;
						if (bp->category == 2) {
							obj_inst =
								(OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (d2_VisitedBuilding + 0x5d), 1, 4, 2);
							while (obj_inst) {
								if (obj_inst->type.u16 != 0xfd) {
									if (room_idx == idx) {
										break;
									}
									room_idx++;
								}
								obj_inst = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
							}
						}
						else {
							for (val = 0; val < 0x40; val++) {
								if (bp->components[val] != 0xffff) {
									s = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[bp->components[val] & 0x7fff].kind;
									id = bp->components[val] & 0x7fff;
									if ((*s == 2 || *s == 6) && id != 0xfd) {
										if (room_idx == idx) {
											obj_inst = (OBJECT_INSTANCE*)
												gm_QueryEntities(*(int*) (d2_VisitedBuilding + 0x5d), 1, 0, id);
											break;
										}
										room_idx++;
									}
								}
							}
						}
						if (io_LeftButtonPressed) {
							if (!obj_inst) {
								goto update_interior_selection;
							}
							if (obj_inst->type.u16 != *(unsigned short*) sv_SelectedBuilding &&
								d2_DispatchTutorialEvent(0x19, (int) d2_VisitedBuilding, 0, obj_inst->type.u16) == 1 &&
								gm_EntityBlockedField[gm_LocalPlayerSlot * 0x21c] <= 0) {
								if (((
										int (*)(int a, int b, void* c, int d)
									) gm_GetEntityUiFlags)(gm_LocalPlayerSlot, (int) d2_VisitedBuilding, obj_inst, 0) &
									0x4000) {
									gm_ChangeBuildingRoom(-1, obj_inst->type.u16);
								}
								goto update_interior_selection;
							}
						}
						if (obj_inst) {
							d2_SetMouseTooltip(txt_TextEntries[TXT_OBJEKT_NAMES + (obj_inst->type.u16 * 2)]);
						}
					}
				update_interior_selection:
					if (d2_InteriorBuilding) {
						val = 0;
						obj_inst = 0;
						obj_inst = 0;
						bp = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *d2_InteriorBuilding];
						room_idx = 0;
						room_idx = 0;
						for (val = 0; val < 0x40; val++) {
							if (bp->components[val] != 0xffff) {
								s = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[bp->components[val] & 0x7fff].kind;
								id = bp->components[val] & 0x7fff;
								if ((*s == 2 || *s == 6) && id != 0xfd) {
									if (room_idx == idx) {
										obj_inst = (OBJECT_INSTANCE*)
											gm_QueryEntities(*(int*) (d2_InteriorBuilding + 0x5d), 1, 0, id);
										break;
									}
									room_idx++;
								}
							}
						}
						if (io_LeftButtonPressed) {
							if (!obj_inst) {
								goto done;
							}
							if ((!sv_SelectedBuilding ||
								 (obj_inst->type.u16 != *(unsigned short*) sv_SelectedBuilding &&
								  d2_DispatchTutorialEvent(0x19, (int) d2_InteriorBuilding, 0, obj_inst->type.u16) ==
									  1)) &&
								gm_EntityBlockedField[gm_LocalPlayerSlot * 0x21c] <= 0) {
								if (!(((int (*)(int a, int b, void* c, int d)) gm_GetEntityUiFlags)(
										  gm_LocalPlayerSlot,
										  (int) d2_InteriorBuilding,
										  obj_inst,
										  0
									  ) &
									  0x4000)) {
									goto done;
								}
								d2_EnterBuildingObjekt((char*) d2_InteriorBuilding, obj_inst->entity_id.s32, str_empty);
								goto done;
							}
						}
						if (obj_inst) {
							d2_SetMouseTooltip(txt_TextEntries[TXT_OBJEKT_NAMES + (obj_inst->type.u16 * 2)]);
						}
					}
				}
			}
		}
	}
done:
	d2_GroundplanDirtyFlag = 0;
}

/* --- gm_CollectGebaeudeUpgrades.c --- */

/* ADDRESS: GOLDDETL 0x00511120 */
/* ADDRESS: GOLDDE 0x00522ec0 */
void gm_CollectGebaeudeUpgrades(unsigned char* e)
{
	int t;
	int v;

	t = gm_GetBuildingTypeCategory(*e);
	if (t == 3) {
		d2_HudTreasuryCitySlot = 1;
		return;
	}
	if (t == 5 && gm_GetBuildingCategorySlot(*e, &v)) {
		d2_HudTreasuryCitySlot = v;
	}
}

/* --- d2_RefreshTownView.c --- */

/* Town view refresh (runs only when 0x007f4ca0 slot +0xa2 == 6): refreshFlags bit 0 rebuilds
 * 0x2f4B (Gold 0x2ecB) element cache at 0x01015ea0 (ids in g_6a25xx), else refreshes label text. */

extern unsigned char g_slot_table[];

extern unsigned short gm_LocalPlayerSlot;
extern int d2_HudRightBarSurface;
extern int d2_HudBottomRightSurface;
extern int d2_HudTopBarSurface;
/* d2_ScreenSurface: declared in d2_gui.h, included below before use. */
extern int d3_ScreenWidth;
extern int d3_ScreenHeight;
extern unsigned char main_ResolutionIndex;
extern unsigned char io_OptPanelHelp;
extern unsigned char gm_ActiveTownIndex;
extern char str_empty[];
extern int d2_HudFamilyTreeButtonId;
extern int d2_HudRankingButtonId;
extern int d2_HudCityStatsButtonId;
extern int d2_HudInventoryButtonId;
extern int d2_HudPlayerStatsButtonId;
extern int d2_HudMsgFilterBtnId;
extern int d2_HudCityMapButtonId;
extern int d2_HudCompassButtonId;
extern int d2_HudPlayerTitleButtonId;
extern int d2_HudTreasuryLabelId;
extern int d2_HudClockRectSlot;
extern int d2_HudThemeResourceId;
extern int d2_EventBarToggleButtonId;
extern int d2_EventBarLastCount;
extern int d2_ActionPopupCount;
extern int d2_ActionPopupSelectedIndex;
/* removed conflicting: extern unsigned char* d2_InteriorBuilding; */
/* removed conflicting: extern int d2_VisitedBuilding; */
extern int d2_HudTreasuryCitySlot;
extern int d2_PendingTradeCartCostDelta;
extern int d2_EventBarExpanded;
extern int sv_ActiveSceneDialogId;
extern int d2_LastTextWidth;
extern int d2_ActionPopupFormId;
extern char* d3_ActiveCamera;

void d2_SetClipRect(int, int, int, int);
int d2_DrawSprite(int, int, int, int);
/* removed dup: void d2_UpdateBuildingGroundplan(int); */
/* removed conflicting: char* d2_SelectFont(int); */
void gm_PackGameTime(int*, char*);
int main_GetLanguage(void);
int gm_GetSeasonFromDate(char*);
void d2_DrawDefaultFontText(int, int, int, char*, int);
void* d2_GetResourceData(int);
/* removed dup: int d2_DrawSpriteFromSet(int, int, int, void*, int); */
/* removed conflicting: int d2_DrawWordWrappedText(int, int, int, int, int, char*, int); */
void d2_SetSlotVisibility(int, int);
void d2_SetLabelText(int, const char*);
/* removed conflicting: int gm_FormatEntityTitleAndName(int, int, int, char*); */
char* gm_FindPublicTreasury(int);
int gm_SumContainerCredits(int);
int gm_QueryEntitySum(int, int);
int gm_AmountToUnits(int, int);
/* removed conflicting: int io_FormatTextBuffer(char*, int, ...); */
int d2_FindResourceByName(const char*);
/* removed conflicting int d2_SetForm(int, int); */

#define ELEM(i) ((char*) &HUD_CONTROL(i))

extern char gm_TownTable[];

/* Town record: resource name, display name, rest of the 0x2f4-byte row. */
typedef struct {
	char name[0x20];
	char title[0x20];
	char pad_40[0x2f4 - 0x40];
} TOWN_NAME_ROW;
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

int d2_AddElementToWindow(short, short, int, int);
int d2_ShowTxt(short, short, char*, int);
/* removed dup: int d2_CreateElement(short, short, int); */
void d2_PositionControl(short, short, int);
int d2_BlitShape(int, int, int, int);
int gm_SumQueryEntryValues(int);

extern int d3_ViewportLeft_2;
extern int d3_ViewportTop_2;
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;
extern int d2_LastTextHeight;

#define HUD_CONTROL(i) (((D2_CONTROL_GOLD*) d2_Controls)[(i)])
#define HUD_VISIBLE value_04c
#define HUD_FLAGS flags_1c0
#define HUD_CENTERED value_05c
#define HUD_FRAME value_078
#define HUD_RESOURCE resource_id
#define HUD_TOOLTIP 0xbc
#define HUD_WINDOW GOLD_GUI_WINDOW
#define HUD_WINDOW_Y(w) ((w)->y)
#define HUD_WINDOW_ID(w) ((w)->id)
#define gm_SumContainerCredits gm_SumQueryEntryValues
#else
/* removed conflicting: int d2_AddElementToWindow(int, int, int, int); */
int d2_ShowTxt(int, int, char*, int);
int d2_CreateElement(int, int, int);
void d2_PositionControl(int, int, int);

#define HUD_CONTROL(i) (((D2_CONTROL_TL*) d2_Controls)[(i)])
#define HUD_VISIBLE value_05c
#define HUD_FLAGS flags_1d0
#define HUD_CENTERED value_06c
#define HUD_FRAME value_088
#define HUD_RESOURCE value_008
#define HUD_TOOLTIP 0xcc
#define HUD_WINDOW int
#define HUD_WINDOW_Y(w) ((w)[2])
#define HUD_WINDOW_ID(w) ((w)[0x9f])
#endif
/* removed conflicting: extern int gm_GameTime; */
extern int d2_HudTopBarXOffsets[];
static const float flt_0_1591549 = 0.15915494f;

/* removed dup: extern const double dbl_4_0; */
#ifndef REBREW_GOLD
/* removed dup: extern Win_1015f40 d2_Windows[0x60]; */
#endif
extern char* txt_TextEntries[];

#ifdef REBREW_GOLD
#define WINDOW_X(i) (d2_Windows[(i)].x)
#else
/* Window record: x at +4. */
#define WINDOW_X(i) (*(int*) ((char*) &d2_Windows[(i)] + 4))
#endif
/* Packed clock record at gm_GameTime: hour (short) at +4, minute at +6. */
#define CLOCK_HOUR (*(int*) ((char*) &gm_GameTime + 4) & 0xffff)
#define CLOCK_MINUTE (*(int*) ((char*) &gm_GameTime + 6))
#if defined(REBREW_GOLDDETL)
int gm_SumQueryEntryValues(int containerId);
#define gm_SumContainerCredits gm_SumQueryEntryValues
#endif

/* ADDRESS: GOLDTL 0x00527f60 */
/* ADDRESS: GOLD 0x00522f50 */
/* ADDRESS: GOLDDE 0x00522f10 */
/* ADDRESS: GOLDDETL 0x00511170 */
void d2_RefreshTownView(unsigned char refreshFlags, int groundplanId)
{
	char buf[0x100];
	char name[0x100];
	char text[0x100];
	char date[12];
	int tmp;
	int id;
	int val;
	int si;
	void* res;
	HUD_WINDOW* w;

	if (g_slot_table[2 + gm_LocalPlayerSlot * 0x21c] != 6) {
		return;
	}
#ifdef REBREW_GOLD
	if (d2_HudRightBarSurface) {
		d2_BlitShape(d3_ViewportLeft_2, d3_ViewportTop_2, d2_ScreenSurface, d2_HudRightBarSurface);
	}
#else
	d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	if (d2_HudRightBarSurface) {
		d2_DrawSprite(d3_ScreenWidth - 0x80, 0, d2_ScreenSurface, d2_HudRightBarSurface);
	}
	if (d2_HudBottomRightSurface) {
		d2_DrawSprite(d3_ScreenWidth - 0x100, d3_ScreenHeight - 0x80, d2_ScreenSurface, d2_HudBottomRightSurface);
	}
	if (d2_HudTopBarSurface) {
		d2_DrawSprite(d2_HudTopBarXOffsets[main_ResolutionIndex], 0, d2_ScreenSurface, d2_HudTopBarSurface);
	}
#endif

	if (refreshFlags & 1) {
		if (d2_HudFamilyTreeButtonId != -1) {
			d2_DestroyElement(d2_HudFamilyTreeButtonId);
			d2_HudFamilyTreeButtonId = -1;
		}
		if (d2_HudRankingButtonId != -1) {
			d2_DestroyElement(d2_HudRankingButtonId);
			d2_HudRankingButtonId = -1;
		}
		if (d2_HudCityStatsButtonId != -1) {
			d2_DestroyElement(d2_HudCityStatsButtonId);
			d2_HudCityStatsButtonId = -1;
		}
		if (d2_HudPlayerTitleButtonId != -1) {
			d2_DestroyElement(d2_HudPlayerTitleButtonId);
			d2_HudPlayerTitleButtonId = -1;
		}
		if (d2_HudTreasuryLabelId != -1) {
			d2_DestroyElement(d2_HudTreasuryLabelId);
			d2_HudTreasuryLabelId = -1;
		}
		if (d2_HudInventoryButtonId != -1) {
			d2_DestroyElement(d2_HudInventoryButtonId);
			d2_HudInventoryButtonId = -1;
		}
		if (d2_HudPlayerStatsButtonId != -1) {
			d2_DestroyElement(d2_HudPlayerStatsButtonId);
			d2_HudPlayerStatsButtonId = -1;
		}
		if (d2_HudMsgFilterBtnId != -1) {
			d2_DestroyElement(d2_HudMsgFilterBtnId);
			d2_HudMsgFilterBtnId = -1;
		}
		if (d2_HudCityMapButtonId != -1) {
			d2_DestroyElement(d2_HudCityMapButtonId);
			d2_HudCityMapButtonId = -1;
		}
		if (d2_HudCompassButtonId != -1) {
			d2_DestroyElement(d2_HudCompassButtonId);
			d2_HudCompassButtonId = -1;
		}

		d2_HudFamilyTreeButtonId = d2_AddElementToWindow(
			0x10,
			8,
			*(int*) (g_slot_table + 0x54 + gm_LocalPlayerSlot * 0x21c),
			d2_HudTopBarWindowId
		);
		HUD_CONTROL(d2_HudFamilyTreeButtonId).HUD_FLAGS = 0x43;
		HUD_CONTROL(d2_HudFamilyTreeButtonId).HUD_VISIBLE = 1;

		d2_HudRankingButtonId = d2_AddElementToWindow(0x23a, 0xd, 0x522, d2_HudTopBarWindowId);
		HUD_CONTROL(d2_HudRankingButtonId).HUD_FLAGS = 0x43;
		HUD_CONTROL(d2_HudRankingButtonId).HUD_VISIBLE = 1;

		d2_HudPlayerTitleButtonId = d2_ShowTxt(0x39, 0xd, str_empty, d2_HudTopBarWindowId);
		HUD_CONTROL(d2_HudPlayerTitleButtonId).HUD_FLAGS = 0x43;
		HUD_CONTROL(d2_HudPlayerTitleButtonId).HUD_VISIBLE = 1;
		HUD_CONTROL(d2_HudPlayerTitleButtonId).font = 0x55;

		d2_HudPlayerStatsButtonId =
			d2_CreateElement((short) (d2_ViewportWidth - 0x8d), (short) (d2_ScreenHeight - 0x73), 0x583);
		HUD_CONTROL(d2_HudPlayerStatsButtonId).HUD_FLAGS = 0x43;
		HUD_CONTROL(d2_HudPlayerStatsButtonId).HUD_VISIBLE = 1;

		d2_HudMsgFilterBtnId =
			d2_CreateElement((short) (d2_ViewportWidth - 0x57), (short) (d2_ScreenHeight - 0x4f), 0x7d9);
		HUD_CONTROL(d2_HudMsgFilterBtnId).HUD_FLAGS = 3;
		HUD_CONTROL(d2_HudMsgFilterBtnId).HUD_VISIBLE = 1;

		d2_HudInventoryButtonId =
			d2_CreateElement((short) (d2_ViewportWidth - 0x2a), (short) (d2_ScreenHeight - 0x66), 0x584);
		HUD_CONTROL(d2_HudInventoryButtonId).HUD_FLAGS = 0x43;
		HUD_CONTROL(d2_HudInventoryButtonId).HUD_VISIBLE = 1;

		d2_HudCityMapButtonId = d2_CreateElement((short) (d2_ViewportWidth - 0x4a), 0xd6, 0x585);
		HUD_CONTROL(d2_HudCityMapButtonId).HUD_FLAGS = 0x43;
		HUD_CONTROL(d2_HudCityMapButtonId).HUD_VISIBLE = 1;

		d2_HudCompassButtonId = d2_CreateElement((short) (d2_ViewportWidth - 0x48), 0xd7, 0x551);
		HUD_CONTROL(d2_HudCompassButtonId).HUD_FLAGS = 0x43;
		HUD_CONTROL(d2_HudCompassButtonId).HUD_VISIBLE = 1;
		HUD_CONTROL(d2_HudCompassButtonId).kind = 8;

		d2_HudTreasuryLabelId =
			d2_CreateShowTxtElement((short) (d2_ViewportWidth - 0x6a), (short) (d2_ScreenHeight - 0x7e), str_empty);
		HUD_CONTROL(d2_HudTreasuryLabelId).HUD_CENTERED = 1;
		HUD_CONTROL(d2_HudTreasuryLabelId).font = 0x54;
		HUD_CONTROL(d2_HudTreasuryLabelId).width = 0x6b;
		HUD_CONTROL(d2_HudTreasuryLabelId).height = 0x20;
	}
	else {
		if (io_OptPanelHelp) {
			if (d2_HudFamilyTreeButtonId != -1) {
				strcpy(ELEM(d2_HudFamilyTreeButtonId) + HUD_TOOLTIP, txt_TextEntries[0x1f45]);
			}
			if (d2_HudRankingButtonId != -1) {
				strcpy(ELEM(d2_HudRankingButtonId) + HUD_TOOLTIP, txt_TextEntries[0x1f48]);
			}
			if (d2_HudPlayerTitleButtonId != -1) {
				strcpy(ELEM(d2_HudPlayerTitleButtonId) + HUD_TOOLTIP, txt_TextEntries[0x1f44]);
			}
			if (d2_HudPlayerStatsButtonId != -1) {
				strcpy(ELEM(d2_HudPlayerStatsButtonId) + HUD_TOOLTIP, txt_TextEntries[0x1f43]);
			}
			if (d2_HudInventoryButtonId != -1) {
				strcpy(ELEM(d2_HudInventoryButtonId) + HUD_TOOLTIP, txt_TextEntries[0x1f42]);
			}
			if (d2_HudCompassButtonId != -1) {
				strcpy(ELEM(d2_HudCompassButtonId) + HUD_TOOLTIP, txt_TextEntries[0x1f46]);
			}
		}
		else {
			if (d2_HudFamilyTreeButtonId != -1) {
				*(ELEM(d2_HudFamilyTreeButtonId) + HUD_TOOLTIP) = *str_empty;
			}
			if (d2_HudRankingButtonId != -1) {
				*(ELEM(d2_HudRankingButtonId) + HUD_TOOLTIP) = *str_empty;
			}
			if (d2_HudPlayerTitleButtonId != -1) {
				*(ELEM(d2_HudPlayerTitleButtonId) + HUD_TOOLTIP) = *str_empty;
			}
			if (d2_HudPlayerStatsButtonId != -1) {
				*(ELEM(d2_HudPlayerStatsButtonId) + HUD_TOOLTIP) = *str_empty;
			}
			if (d2_HudInventoryButtonId != -1) {
				*(ELEM(d2_HudInventoryButtonId) + HUD_TOOLTIP) = *str_empty;
			}
			if (d2_HudCompassButtonId != -1) {
				*(ELEM(d2_HudCompassButtonId) + HUD_TOOLTIP) = *str_empty;
			}
		}

		d2_UpdateBuildingGroundplan(groundplanId);
		d2_SelectFont(0x55);
		gm_PackGameTime((int*) &gm_GameTime, date);
		if (main_GetLanguage() == 2) {
			sprintf(text, "%s A.D.%i", txt_TextEntries[0x4c + gm_GetSeasonFromDate(date)], *(short*) (date + 2));
			d2_DrawDefaultFontText(WINDOW_X(d2_HudTopBarWindowId) + 0x181, 0x17, d2_ScreenSurface, text, 0);
		}
		else {
			sprintf(text, "%s A.D.%i", txt_TextEntries[0x4c + gm_GetSeasonFromDate(date)], *(short*) (date + 2));
			d2_DrawDefaultFontText(WINDOW_X(d2_HudTopBarWindowId) + 0x195, 0x17, d2_ScreenSurface, text, 0);
		}

		tmp = CLOCK_MINUTE % 0x3c;
		val = (int) (tmp * 0.8);
		res = d2_GetResourceData(0x581);
		d2_DrawSpriteFromSet(d2_ViewportWidth - 0x50, 0x11, d2_ScreenSurface, (D2_SPRITE_SET*) res, val);
#ifdef REBREW_GOLD
		d2_AddDirtyRect(d2_ViewportWidth - 0x50, 0x11, d2_LastDrawnShapeWidth, d2_LastDrawnShapeHeight);
#endif

		tmp = CLOCK_HOUR * 0x3c + CLOCK_MINUTE;
		val = (int) (((double) tmp * 4.0) * (1.0 / 60.0)) % 0x30;
		res = d2_GetResourceData(0x582);
		d2_DrawSpriteFromSet(d2_ViewportWidth - 0x50, 0x11, d2_ScreenSurface, (D2_SPRITE_SET*) res, val);
#ifdef REBREW_GOLD
		d2_AddDirtyRect(d2_ViewportWidth - 0x50, 0x11, d2_LastDrawnShapeWidth, d2_LastDrawnShapeHeight);
#endif

		if (sv_ActiveSceneDialogId == d2_HudClockRectSlot) {
			sprintf(text, "%02i:%02i", CLOCK_HOUR, CLOCK_MINUTE);
			d2_SelectFont(0x54);
			d2_DrawWordWrappedText(d2_ViewportWidth - 0x50, 2, 0x2e, 0x14, d2_ScreenSurface, text, 0x28);
#ifdef REBREW_GOLD
			d2_AddDirtyRect(d2_ViewportWidth - 0x50, 2, d2_LastTextWidth, d2_LastTextHeight);
#endif
			d2_SelectFont(0x55);
		}

		if (d2_InteriorBuilding == 0 && d2_VisitedBuilding == 0 && d2_HudCompassButtonId != -1) {
			if (d2_HudCityMapButtonId != -1) {
				d2_SetSlotVisibility(d2_HudCityMapButtonId, 0);
				d2_SetSlotVisibility(d2_HudCompassButtonId, 1);
				HUD_CONTROL(d2_HudCompassButtonId).HUD_FRAME =
					(int) (fmod(*(float*) (d3_ActiveCamera + 0x88), 6.2831855f) * flt_0_1591549 * 48.0 + 48.5) % 0x30;
				goto hidden;
			}
		}
		else if (d2_HudCityMapButtonId != -1) {
			d2_SetSlotVisibility(d2_HudCityMapButtonId, 1);
		}
		if (d2_HudCompassButtonId != -1) {
			d2_SetSlotVisibility(d2_HudCompassButtonId, 0);
		}
	hidden:
		d2_SelectFont(0x55);

		if (d2_HudPlayerTitleButtonId != -1) {
			gm_FormatEntityTitleAndName(gm_LocalPlayerSlot, 1, 2, name);
			strcpy(text, name);
			d2_SetLabelText(d2_HudPlayerTitleButtonId, text);
		}
		sprintf(text, "%i", *(int*) (g_slot_table + 0x194 + gm_LocalPlayerSlot * 0x21c));
		d2_DrawDefaultFontText(WINDOW_X(d2_HudTopBarWindowId) + 0x23a, 0x17, d2_ScreenSurface, text, 0);
		if (d2_HudRankingButtonId != -1) {
			d2_PositionControl(WINDOW_X(d2_HudTopBarWindowId) + d2_LastTextWidth + 0x23d, 0x18, d2_HudRankingButtonId);
		}

		if (d2_VisitedBuilding != 0 || d2_InteriorBuilding != 0) {
			if (d2_HudCityStatsButtonId != -1) {
				d2_DestroyElement(d2_HudCityStatsButtonId);
				d2_HudCityStatsButtonId = -1;
			}
		}
		else {
			if (d2_HudCityStatsButtonId == -1) {
				strcpy(name, ((TOWN_NAME_ROW*) gm_TownTable)[gm_ActiveTownIndex].name);
				strupr(name);
				sprintf(buf, "_STADTWAPPEN_%s", name);
				id = d2_FindResourceByName(buf);
				if (id != -1) {
					d2_HudCityStatsButtonId = d2_CreateElement((short) (d2_ViewportWidth - 0x6e), 0x5b, id);
				}
				else {
					d2_HudCityStatsButtonId = d2_CreateElement((short) (d2_ViewportWidth - 0x6e), 0x5b, 0x5b1);
				}
				HUD_CONTROL(d2_HudCityStatsButtonId).HUD_FLAGS = 0x43;
				HUD_CONTROL(d2_HudCityStatsButtonId).HUD_VISIBLE = 1;
			}
			if (io_OptPanelHelp) {
				if (d2_HudCityStatsButtonId != -1) {
					strcpy(ELEM(d2_HudCityStatsButtonId) + HUD_TOOLTIP, txt_TextEntries[0x1f47]);
				}
			}
			else if (d2_HudCityStatsButtonId != -1) {
				*(ELEM(d2_HudCityStatsButtonId) + HUD_TOOLTIP) = *str_empty;
			}
			d2_SelectFont(0x56);
			strcpy(name, ((TOWN_NAME_ROW*) gm_TownTable)[gm_ActiveTownIndex].title);
			d2_DrawWordWrappedText(d2_ViewportWidth - 0x70, 0x5d, 0x68, 0x14, d2_ScreenSurface, name, 8);
#ifdef REBREW_GOLD
			d2_AddDirtyRect(d2_ViewportWidth - 0x70, 0x5d, d2_LastTextWidth, d2_LastTextHeight);
#endif
		}
		d2_SelectFont(0x54);

		if (d2_HudTreasuryCitySlot == 0) {
			if (d2_InteriorBuilding != 0 && *d2_InteriorBuilding == 'G') {
				si = *(int*) (d2_InteriorBuilding + 0x65);
			}
			else {
				si = gm_ActiveTownIndex;
			}
			val = gm_QueryEntitySum(*(int*) (g_slot_table + 0x178 + gm_LocalPlayerSlot * 0x21c), si) +
				  d2_PendingTradeCartCostDelta;
		}
		else {
			val = gm_SumContainerCredits(*(int*) (gm_FindPublicTreasury(d2_HudTreasuryCitySlot) + 0x14)) +
				  d2_PendingTradeCartCostDelta;
			si = gm_ActiveTownIndex;
		}
		if (d2_HudTreasuryLabelId != -1) {
			if (val != 0) {
				tmp = gm_AmountToUnits(val, si);
				io_FormatTextBuffer(text, (int) "%I~ %w", (int) (float) tmp, si);
				d2_SetLabelText(d2_HudTreasuryLabelId, text);
			}
			else {
				d2_SetLabelText(d2_HudTreasuryLabelId, txt_TextEntries[0x1f00]);
			}
		}
	}

	if (d2_HudFamilyTreeButtonId != -1) {
		if (HUD_CONTROL(d2_HudFamilyTreeButtonId).HUD_RESOURCE !=
			*(int*) (g_slot_table + 0x54 + gm_LocalPlayerSlot * 0x21c)) {
			d2_DestroyElement(d2_HudFamilyTreeButtonId);
			d2_HudFamilyTreeButtonId = -1;
			d2_HudFamilyTreeButtonId = d2_AddElementToWindow(
				0x10,
				8,
				*(int*) (g_slot_table + 0x54 + gm_LocalPlayerSlot * 0x21c),
				d2_HudTopBarWindowId
			);
			HUD_CONTROL(d2_HudFamilyTreeButtonId).HUD_FLAGS = 3;
			HUD_CONTROL(d2_HudFamilyTreeButtonId).HUD_VISIBLE = 1;
		}
	}
	if (d2_ActionPopupSelectedIndex < 0) {
		return;
	}
	if (d2_ActionPopupCount > 3) {
		d2_SetSlotVisibility(d2_EventBarToggleButtonId, 1);
	}
	else {
		d2_SetSlotVisibility(d2_EventBarToggleButtonId, 0);
		d2_EventBarExpanded = 0;
	}
	if (d2_DialogButtonAction != -1 && d2_CurrentElementId == d2_EventBarToggleButtonId) {
		d2_EventBarExpanded = (d2_EventBarExpanded == 0);
	}
	if (d2_EventBarLastCount != d2_ActionPopupCount ||
		(d2_DialogButtonAction != -1 && d2_CurrentElementId == d2_EventBarToggleButtonId)) {
		if (d2_EventBarExpanded) {
			d2_SetForm(d2_ActionPopupFormId, 0);
			w = (HUD_WINDOW*) &d2_Windows[d2_CurrentWindowId];
			d2_PositionControl(d2_ViewportWidth - d2_ActionPopupCount * 0x20 - 0x1d, HUD_WINDOW_Y(w), HUD_WINDOW_ID(w));
			d2_PositionControl(
				d2_ViewportWidth - d2_ActionPopupCount * 0x20 - 0x4d,
				d2_ScreenHeight - 0x21,
				d2_EventBarToggleButtonId
			);
		}
		else {
			d2_SetForm(d2_ActionPopupFormId, 0);
			w = (HUD_WINDOW*) &d2_Windows[d2_CurrentWindowId];
			d2_PositionControl(d2_ViewportWidth - 0x7d, HUD_WINDOW_Y(w), HUD_WINDOW_ID(w));
			d2_PositionControl(d2_ViewportWidth - 0xad, d2_ScreenHeight - 0x21, d2_EventBarToggleButtonId);
		}
		d2_EventBarLastCount = d2_ActionPopupCount;
	}
	if (d2_EventBarExpanded) {
		d2_SetClipRect(0, 0, d2_ViewportWidth - 0x8c, d2_ScreenHeight);
		res = d2_GetResourceData(d2_HudThemeResourceId + 3);
		d2_DrawSpriteFromSet(
			d2_ViewportWidth - d2_ActionPopupCount * 0x20 - 0x37,
			d2_ScreenHeight - 0x37,
			d2_ScreenSurface,
			res,
			0
		);
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	}
}

/* --- d2_RestoreHudPanels.c --- */
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* d2_GoldUiDrawingSurface;
extern int d2_HudThemeResourceId;
extern int d2_HudTopBarWindowId;

typedef struct D2_SURFACE_DIM {
	int pad0;
	int width;
	int height;
} D2_SURFACE_DIM;

int d2_ClearSurface(char* surface);
/* removed conflicting: int d2_LockSurface(char* s); */
/* removed conflicting: void d2_UnlockSurface(void* s); */
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
void* d2_StartScreenFade(int x, int y, int w, int h, char* textureName, int duration, int flags);
/* removed conflicting: int main_RunFrameLoop(void* handler_fn, int flags); */

/* ADDRESS: GOLD 0x00524050 */
/* ADDRESS: GOLDDE 0x00524010 */
void d2_RestoreHudPanels(void)
{
	void* sprite;
	D2_SURFACE_DIM* dst;

	d2_ClearSurface(*(char**) &d2_ScreenSurface);
	d2_DrawResource(0, 0, d2_HudThemeResourceId, d2_ScreenSurface);
	if (d2_LockSurface(*(char**) &d2_ScreenSurface) != 0) {
		d2_RefreshTownView(1, 0);
		d2_UnlockSurface(*(void**) &d2_ScreenSurface);
	}
	dst = *(D2_SURFACE_DIM**) &d2_GoldUiDrawingSurface;
	d2_BlitSurfaceToSurface(0, 0, dst->width, dst->height, *(int*) &d2_ScreenSurface, 0, 0, (int) dst);
	sprite = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0, 1);
	main_RunFrameLoop(0, 0x1c6);
	d2_ReleaseOverlaySprite(sprite);
	d2_CenterWindowAxes(d2_HudTopBarWindowId, 1);
	d2_BlitSurfaceToSurface(
		0,
		0,
		d2_ViewportWidth,
		d2_ScreenHeight,
		*(int*) &d2_GoldUiDrawingSurface,
		0,
		0,
		*(int*) &d2_ScreenSurface
	);
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* removed dup: void d2_ClearSurface(int); */
#include "Develop/Units/d2.v1/d2_gui.h"
void d2_PositionWindow(int, int);

/* ADDRESS: GOLDDETL 0x005121e0 */
void d2_RestoreHudPanels(void)
{
	d2_ClearSurface((void*) d2_ScreenSurface);
	d2_RefreshTownView(1, 0);
	d2_UpdateViewportCenter(0x140);
	d2_PositionWindow(d2_HudTopBarWindowId, 1);
}
#endif

/* --- he_AddActionActor.c --- */

/* ADDRESS: GOLDDETL 0x00512210 */
/* ADDRESS: GOLDDE 0x00524100 */
void he_AddActionActor(int slot_idx, char* action)
{
	char* rec;
	int i;

	rec = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slot_idx]);
	for (i = 0; i < 8; i++) {
		if (*(int*) (action + 0x8c + i * 4) == *&((ENTITY_RECORD_VIEW*) rec)->entity_id) {
			break;
		}
	}
	if (i >= 8) {
		for (i = 0; i < 8; i++) {
			if (*(int*) (action + 0x8c + i * 4) == -1) {
				*(int*) (action + 0x8c + i * 4) = *&((ENTITY_RECORD_VIEW*) rec)->entity_id;
				break;
			}
		}
	}
}

/* --- he_RemoveActionActor.c --- */

/* ADDRESS: GOLDDETL 0x00512270 */
/* ADDRESS: GOLDDE 0x00524160 */
void he_RemoveActionActor(int slot_idx, char* action)
{
	ENTITY_SLOT* rec;
	int i;

	rec = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slot_idx]);
	for (i = 0; i < 8; i++) {
		if (*(int*) (action + 0x8c + i * 4) == rec->entity_id.s32) {
			*(int*) (action + 0x8c + i * 4) = -1;
			return;
		}
	}
}

/* --- he_CountActionActors.c --- */
/* he_CountActionActors: count != -1 in 8 ints at a+0x8c. */

/* ADDRESS: GOLDTL 0x005290b0 */
/* ADDRESS: GOLDDETL 0x005122c0 */
/* ADDRESS: GOLDDE 0x005241b0 */
int he_CountActionActors(char* action)
{
	int i;
	int count;
	count = 0;
	for (i = 0; i < 8; i++) {
		if (*(int*) (action + 0x8c + i * 4) != -1) {
			count++;
		}
	}
	return count;
}

/* --- gm_CountBuildingWorkers.c --- */
extern unsigned char* lpGebaeudePROT;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
/* removed dup: int ahm_CheckFlag(unsigned char*); */

/* ADDRESS: GOLDDETL 0x005122e0 */
/* ADDRESS: GOLDDE 0x005241d0 */
void gm_CountBuildingWorkers(char* o)
{
	int i;
	ENTITY_SLOT* e;
	BUILDING_PROTOTYPE* t;

	*(int*) (o + 0x14) = 0;
	*(int*) (o + 0x18) = 0;
	for (i = 0; i < 8; i++) {
		if (((int*) (o + 0x8c))[i] != -1) {
			e = gm_LookupEntityRecordById(((int*) (o + 0x8c))[i]);
			if (e != 0 && e->home_building.up != 0) {
				t = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e->home_building.up];
				if (e->role_id.u8 == t->role_22f) { /* NOLINT(bugprone-branch-clone): keep native role precedence. */
					(*(int*) (o + 0x14))++;
				}
				else if (e->role_id.u8 == t->role_230) {
					(*(int*) (o + 0x18))++;
				}
				else if (t->category == 0x1e && ahm_CheckFlag((unsigned char*) e) != 0) {
					(*(int*) (o + 0x14))++;
				}
			}
		}
	}
}

/* --- he_AssignActionSlot.c --- */

#if !defined(REBREW_GOLD)
#define ch_UNIVERSE_STRIDE 0x3dc
#else
#define ch_UNIVERSE_STRIDE 0x3e0
#endif
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
extern pos14_7f4c00 gm_GameTime;
extern char d3_Universes[];
extern float gm_BuildingOpenHours[];
extern float gm_BuildingCloseHours[];

extern void he_FreeAction(char*);
/* removed dup: extern int cm_SendSetHE(char, char*); */
extern void cm_BeginPacketFieldDelta(char*, int);
extern int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
extern void cm_SendSetAttribute(void);
extern char* ch_CreateAction(char*, int, ...);
extern int gm_GetSeason(int*);
/* removed dup: extern int init_EnsureObjektSceneContext(char*); */
extern int init_AllocateGebaeudeSceneSlot(unsigned char*);
/* removed conflicting: extern void* evt_FindScriptById(int); */
/* removed conflicting: extern void evt_RequestScriptExit(char*); */
extern int he_CountActionActors(char*);
extern void he_RemoveActionActor(int, char*);
extern void he_AddActionActor(int, char*);
extern void gm_CountBuildingWorkers(char*);

/* SIZE 0x21c */
typedef struct {
	unsigned short entity_index; /* +0x00 */
	int entity_id;               /* +0x04 */
	char pad08[0x164];
	char* ptr_16c; /* +0x16c */
	char pad170[0xc];
	unsigned char* assigned_action; /* +0x17c */
	char pad180[4];
	char* ptr_184; /* +0x184 */
	char pad188[0x94];
} SLOT_VIEW;

/* SIZE 0x24d */
typedef struct {
	unsigned char type; /* +0x00 */
	char pad1[0x27];
	int object; /* +0x28 */
	char pad2c[0x5c];
	int field88; /* +0x88 */
} ACTION_CONTEXT_REC;

/* Shows one entity of the scene slot and queues the matching action; the object type selects one of
 * two scene-hook paths, then a4 replaces the shown object. */
/* ADDRESS: GOLD 0x005242a0 */
/* ADDRESS: GOLDDE 0x00524260 */
/* ADDRESS: GOLDDETL 0x00512370 */
/* ADDRESS: GOLDTL 0x00529160 */
void he_AssignActionSlot(BUILDING_RECORD* activeRec, char* sceneObj, int index, unsigned char* newShown)
{
	unsigned char* old;
	SLOT_VIEW* slot;
	ACTION_CONTEXT_REC* rec;
	int contextIdx;
	int cls;
	int obj;
	char* script;
	unsigned int tick;
	unsigned char type;

	type = 0;
	if (index >= 0x300) {
		return;
	}
	slot = &((SLOT_VIEW*) gm_EntitySlotTable)[index];
	old = slot->assigned_action;
	if (old == newShown) {
		return;
	}
	if (activeRec == 0) {
		activeRec = (BUILDING_RECORD*) slot->ptr_16c;
	}
	if (sceneObj != 0) {
		rec = (ACTION_CONTEXT_REC*) (lpGebaeudePROT + (unsigned int) activeRec->type.u8 * 0x24d);
		if (*(short*) sceneObj != 0xfd) {
			contextIdx = init_EnsureObjektSceneContext(sceneObj);
		}
		else {
			contextIdx = init_AllocateGebaeudeSceneSlot((unsigned char*) activeRec);
		}
		cls = gm_GetSeason((int*) &gm_GameTime);
		tick = (*(int*) &gm_GameTimeHour) & 0xffff;
		if ((((float) (int) tick < gm_BuildingCloseHours[cls] && gm_BuildingOpenHours[cls] <= (float) (int) tick) ||
			 rec->type == 4 || rec->type == 0x13 || rec->type == 0x1d) &&
			contextIdx >= 0 && slot->ptr_184 != 0 &&
			(int) (d3_Universes + contextIdx * ch_UNIVERSE_STRIDE) != ((ACTION_CONTEXT_REC*) slot->ptr_184)->field88) {
			rec = (ACTION_CONTEXT_REC*)
				ch_CreateAction(slot->ptr_184, 0x33, contextIdx, activeRec->entity_id.s32, *(int*) (sceneObj + 2));
			strcpy((char*) rec + 0x70, "sv_ChangePlayerHE");
			rec = (ACTION_CONTEXT_REC*) ch_CreateAction(slot->ptr_184, 0x39, contextIdx);
			strcpy((char*) rec + 0x70, "sv_ChangePlayerHE");
			obj = ((ACTION_CONTEXT_REC*) slot->ptr_184)->object;
			if (obj != -1) {
				script = (char*) evt_FindScriptById(obj);
				if (script != 0) {
					evt_RequestScriptExit(script);
				}
			}
		}
	}
	if (old != 0) {
		he_RemoveActionActor(slot->entity_index, (char*) old);
		/* NOLINTBEGIN(bugprone-branch-clone): the native code has these arms in this order. */
		switch (*old) {
		case 3:
			gm_CountBuildingWorkers((char*) old);
			break;
		case 4:
			gm_CountBuildingWorkers((char*) old);
			break;
		case 8:
			gm_CountBuildingWorkers((char*) old);
			break;
		case 9:
			gm_CountBuildingWorkers((char*) old);
			break;
		case 40:
			if (slot->ptr_184 != 0) {
				obj = ((ACTION_CONTEXT_REC*) slot->ptr_184)->object;
				if (obj != -1) {
					evt_RequestScriptExit(evt_FindScriptById(obj));
				}
			}
			if (*(int*) (old + 0x70) < 3) {
				*(pos14_7f4c00*) (old + 0x52) = gm_GameTime;
				*(int*) (old + 0x70) = -1;
			}
			break;
		case 20:
			gm_CountBuildingWorkers((char*) old);
			if (he_CountActionActors((char*) old) <= 0) {
				*(pos14_7f4c00*) (old + 0x52) = gm_GameTime;
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 21:
			gm_CountBuildingWorkers((char*) old);
			if (he_CountActionActors((char*) old) <= 0) {
				*(pos14_7f4c00*) (old + 0x52) = gm_GameTime;
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 140:
			gm_CountBuildingWorkers((char*) old);
			if (he_CountActionActors((char*) old) <= 0) {
				*(pos14_7f4c00*) (old + 0x52) = gm_GameTime;
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 72:
			if (he_CountActionActors((char*) old) <= 0) {
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 73:
			if (he_CountActionActors((char*) old) <= 0) {
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 117:
			if (he_CountActionActors((char*) old) <= 0) {
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 161:
			if (he_CountActionActors((char*) old) <= 0) {
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 22:
			he_FreeAction((char*) old);
			break;
		case 136:
			he_FreeAction((char*) old);
			break;
		case 137:
			he_FreeAction((char*) old);
			break;
		case 141:
			he_FreeAction((char*) old);
			break;
		case 143:
			he_FreeAction((char*) old);
			break;
		}
		/* NOLINTEND(bugprone-branch-clone) */
	}
	else if (slot->ptr_184 != 0 && ((ACTION_CONTEXT_REC*) slot->ptr_184)->object != -1) {
		obj = ((ACTION_CONTEXT_REC*) slot->ptr_184)->object;
		script = (char*) evt_FindScriptById(obj);
		if (script != 0 && (strstr(script, "pause") != 0 || strstr(script, "Pause") != 0)) {
			evt_RequestScriptExit(script);
		}
	}
	if (newShown != 0) {
		he_AddActionActor(slot->entity_index, (char*) newShown);
		switch (*newShown) {
		case 3:
		case 4:
		case 8:
		case 9:
		case 20:
		case 21:
		case 140:
			gm_CountBuildingWorkers((char*) newShown);
			break;
		}
		type = *newShown;
	}
	else {
		type = 0;
	}
	if (slot->assigned_action == 0 || newShown != 0) {
		if (type == 0) {
			return;
		}
	}
	cm_BeginPacketFieldDelta((char*) slot, slot->entity_id);
	cm_AppendCommandSyncField(1, 1, 0x180, &type);
	cm_SendSetAttribute();
	slot->assigned_action = newShown;
}

/* --- gm_IsEntityAtBuilding.c --- */
#if !defined(REBREW_GOLD)
/* removed dup: char* d3_FindSceneObject(char* rootObj, int flags, int matchPtr, char* matchName); */
#endif
void d3_TransformPoint(char*, char*, float*);

/* ADDRESS: GOLDDETL 0x00512880 */
/* ADDRESS: GOLDDE 0x00524770 */
int gm_IsEntityAtBuilding(char* a, char* b)
{
	float pos[4];
	char* d;
	char* x;

	d = *(char**) (a + 0x184);
	if (*(char**) (b + 0x61) != 0) {
		if (d == 0) {
			return 0;
		}
		x = d3_FindSceneObject(*(char**) (b + 0x61), 0x100, 0, "dummy_TUER");
		if (x != 0) {
			d3_TransformPoint(x, x + 0x4c, pos);
		}
		else {
			d3_TransformPoint(*(char**) (b + 0x61), *(char**) (b + 0x61) + 0x4c, pos);
		}
		if (CompareVector3WithinTolerance((float*) (*(char**) (d + 0x34) + 0x4c), pos, 750.0f) != 0 &&
			*(int*) (d + 0x128) == 0) {
			return 1;
		}
	}
	if (d != 0 && *(int*) (d + 0x2c) == *(int*) (b + 1)) {
		return 1;
	}
	return 0;
}

/* --- ch_IsEntityNearBuildingDoor.c --- */
extern char d3_Universes[];

#if !defined(REBREW_GOLD)
/* removed dup: char* d3_FindSceneObject(char* rootObj, int flags, int matchPtr, char* matchName); */
#endif
void d3_TransformPoint(char*, char*, float*);

/* ADDRESS: GOLDDETL 0x00512920 */
/* ADDRESS: GOLDDE 0x00524810 */
int ch_IsEntityNearBuildingDoor(OBJECT_INSTANCE* actor, unsigned char* building)
{
	float radius;
	float pos[4];
	char* fig;
	char* door;

	radius = 650.0f;
	if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building].category == 10) {
		radius = 1950.0f;
	}
	fig = actor->scene_object;
	if (*(char**) (building + 0x61) != 0) {
		if (fig == 0) {
			return 0;
		}
		if (*(char**) (fig + 0x88) == d3_Universes) {
			door = d3_FindSceneObject(*(char**) (building + 0x61), 0x100, 0, "dummy_TUER");
			if (door != 0) {
				d3_TransformPoint(door, door + 0x4c, pos);
			}
			else {
				d3_TransformPoint(*(char**) (building + 0x61), *(char**) (building + 0x61) + 0x4c, pos);
				radius = 3250.0f;
			}
			if (CompareVector3WithinTolerance((float*) (*(char**) (fig + 0x34) + 0x4c), pos, radius) != 0) {
				return 1;
			}
		}
	}
	if (fig != 0 && *(int*) (fig + 0x2c) == *(int*) (building + 1)) {
		return 1;
	}
	return 0;
}

/* --- d2_UpdateBuildingWorkerSlots.c --- */

extern char str_empty[];
extern int d2_PlayerBarFormId;
extern char d2_PlayerBarEntityFilterMode;

int d2_CreateChildWindow(D2_COORD x, D2_COORD y, D2_COORD cx, D2_COORD cy, int a5, int win);
void d2_CloseWindow(int id);
int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int id, int win);
/* removed dup: void d2_SetLabelText(int id, char* text); */
void d2_SetElementEnabled(int id, int flag);
/* removed conflicting void d2_SetForm(int screen, int flag); */
void d2_AddDisplayCounter(int key, int amt);
void d3snd_PlayObjectClickSound(char* entity);
int gm_MapEntityToCategorySlot(int key);
/* removed conflicting: void gm_FormatEntityTitleAndName(int id, int a, int b, char* gear_icons); */

#if defined(REBREW_GOLD)
extern char d2_PlayerBarWorkerSlots[];
#define WORKER_ENTITY_BASE ((int) gm_EntitySlotTable)
#define WORKER_ACTION_ADDRESS ((int) &d2_DialogButtonAction)
#define WORKER_SELECTION_ADDRESS ((int) &d2_SelectedPerson)
#else
typedef struct {
	int a;
	int pad4;
	int b;
	int c;
	int d;
	int e;
	int f;
	int g;
	char pad20[8];
} WorkerRow;
extern WorkerRow d2_PlayerBarWorkerSlots[32];
#define WORKER_ENTITY_BASE ((int) gm_EntitySlotTable)
#define WORKER_ACTION_ADDRESS ((int) &d2_DialogButtonAction)
#define WORKER_SELECTION_ADDRESS ((int) &d2_SelectedPerson)
#endif
int* gm_GetEquippedCombatGear(char*);
extern s_7e2ac0 he_ActionJobNames[48];

/* ADDRESS: GOLD 0x00524940 */
/* ADDRESS: GOLDTL 0x00529800 */
/* ADDRESS: GOLDDETL 0x00512a10 */
/* ADDRESS: GOLDDE 0x00524900 */
int d2_GetEntityGearIcons(char* entity, int* out)
{
	int n;
	int i;
	unsigned char* s;
	int* p;

	n = 0;
	s = *(unsigned char**) (entity + 0x17c);
	if (s != 0 && *s != 0) {
		for (i = 0; i < 48; i++) {
			if (he_ActionJobNames[i].key == *s) {
				out[n++] = he_ActionJobNames[i].v;
				if (he_ActionJobNames[i].w != -1) {
					out[n++] = *(unsigned short*) (s + he_ActionJobNames[i].w) + 0xdf;
					break;
				}
			}
		}
	}
	p = gm_GetEquippedCombatGear(entity);
	if (p != 0 && *p != 0) {
		out[n++] = *p + 0xdf;
	}
	return n;
}

/* ADDRESS: GOLD 0x005249d0 */
/* ADDRESS: GOLDTL 0x00529890 */
/* ADDRESS: GOLDDETL 0x00512aa0 */
/* ADDRESS: GOLDDE 0x00524990 */
void d2_UpdateBuildingWorkerSlots(char* building)
{
	/* One row of the player bar. */
	typedef struct {
		int item;
		int frame;
		int gear1;
		int gear2;
		int entity;
		int label;
		int window;
		int value;
		int selected;
		int pad24;
	} PlayerBarRow;
	/* SIZE 0x21c: the entity table's record, as far as the player bar uses it. */
	typedef struct {
		char pad000[0x8];
		char active; /* 0x008 */
		char pad009[0x30 - 0x9];
		char name[0x164 - 0x30]; /* 0x030 */
		unsigned char busy;      /* 0x164 */
		unsigned char job;       /* 0x165 */
		char pad166[0x16c - 0x166];
		char* building; /* 0x16c */
		char pad170[0x180 - 0x170];
		char state; /* 0x180 */
		char pad181[0x184 - 0x181];
		char* home;    /* 0x184 */
		char selected; /* 0x188 */
		char pad189[0x18c - 0x189];
		int image; /* 0x18c */
		char pad190[0x1c8 - 0x190];
		int flags; /* 0x1c8 */
		char pad1cc[0x21c - 0x1cc];
	} WorkerEntity;
#define WORKER_ROWS ((PlayerBarRow*) d2_PlayerBarWorkerSlots)
#define WORKER_ENTITIES ((WorkerEntity*) gm_EntitySlotTable)
#define WORKER_CONTROLS ((D2_GUI_CONTROL*) d2_Controls)
	int i;
	int j;
	int n;
	int first;
	int second;
	int is_selected;
	unsigned char* prototype;
	int pct;
	int gear_icons[8];
	char worker_health_text[128];
	char worker_title_and_name[256];

	if (d2_PlayerBarFormId != -1) {
		prototype = lpGebaeudePROT + *(unsigned char*) building * 0x24d;
		d2_SetForm(d2_PlayerBarFormId, 1);
		ResetDisplayCounters();
		for (i = 0; i < 32; i++) {
			if (WORKER_ROWS[i].entity != 0xffff && (WORKER_ENTITIES[WORKER_ROWS[i].entity].home == 0 ||
													WORKER_ENTITIES[WORKER_ROWS[i].entity].active == 0)) {
				if (WORKER_ROWS[i].gear1 != -1) {
					d2_DestroyElement(WORKER_ROWS[i].gear1);
					WORKER_ROWS[i].gear1 = -1;
				}
				if (WORKER_ROWS[i].gear2 != -1) {
					d2_DestroyElement(WORKER_ROWS[i].gear2);
					WORKER_ROWS[i].gear2 = -1;
				}
				d2_DestroyElement(WORKER_ROWS[i].item);
				WORKER_ROWS[i].item = -1;
				d2_DestroyElement(WORKER_ROWS[i].label);
				WORKER_ROWS[i].label = -1;
				d2_DestroyElement(WORKER_ROWS[i].frame);
				WORKER_ROWS[i].frame = -1;
				if (WORKER_ROWS[i].window != -1) {
					d2_CloseWindow(WORKER_ROWS[i].window);
				}
				WORKER_ROWS[i].window = -1;
				WORKER_ROWS[i].entity = 0xffff;
			}
		}
		for (i = 0; i < 768; i++) {
			if (WORKER_ENTITIES[i].building == building && WORKER_ENTITIES[i].home != 0 &&
				WORKER_ENTITIES[i].active != 0) {
				if (d2_PlayerBarEntityFilterMode == 0) {
					if ((WORKER_ENTITIES[i].job != prototype[0x22f] && WORKER_ENTITIES[i].job != prototype[0x230]) ||
						WORKER_ENTITIES[i].busy != 0) {
						continue;
					}
				}
				else if (d2_PlayerBarEntityFilterMode == 1) {
					n = gm_MapEntityToCategorySlot(WORKER_ENTITIES[i].job);
					if (WORKER_ENTITIES[i].busy != 0 || (n != 10 && n != 11 && n != 12)) {
						continue;
					}
				}
				for (j = 0; j < 32; j++) {
					if (WORKER_ROWS[j].entity == i) {
						break;
					}
				}
				if (j < 32) {
					continue;
				}
				for (j = 0; j < 32; j++) {
					if (WORKER_ROWS[j].entity == 0xffff) {
						break;
					}
				}
				if (j > 32) {
					break;
				}
				gm_FormatEntityTitleAndName(i, 1, 1, worker_title_and_name);
				d2_SetForm(d2_PlayerBarFormId, 1);
				WORKER_ROWS[j].frame = d2_AddElementToWindow(6, j * 0x4e, 0x5dc, d2_CurrentWindowId);
				WORKER_ROWS[j].item =
					d2_AddElementToWindow(8, j * 0x4e + 0x11, WORKER_ENTITIES[i].image, d2_CurrentWindowId);
				WORKER_ROWS[j].label = d2_ShowTxt(0, j * 0x4e + 4, str_empty, d2_CurrentWindowId);
				WORKER_CONTROLS[WORKER_ROWS[j].label].value_06c = 1;
				WORKER_CONTROLS[WORKER_ROWS[j].label].width = 0x5f;
				WORKER_CONTROLS[WORKER_ROWS[j].item].value_058 = 1;
				WORKER_CONTROLS[WORKER_ROWS[j].item].associated_object = &WORKER_ENTITIES[i];
				if (WORKER_ROWS[j].window != -1) {
					d2_CloseWindow(WORKER_ROWS[j].window);
					WORKER_ROWS[j].window = -1;
				}
				WORKER_ROWS[j].entity = i;
				WORKER_ROWS[j].value = 0;
				if (*prototype == 0x10 || *prototype == 0x13 || *prototype == 4) {
					d2_SetForm(d2_PlayerBarFormId, 1);
					WORKER_ROWS[j].window = d2_CreateChildWindow(6, j * 0x4e + 0x3f, 0x50, 0xf, 0, d2_CurrentWindowId);
					d2_AddElementToWindow(4, 1, 0x5df, d2_CurrentWindowId);
					d2_DrawSkillBar(0x10, 4, (char*) &WORKER_ENTITIES[WORKER_ROWS[j].entity], 2, 0x4f1);
					d2_AddElementToWindow(0x28, 1, 0x5e0, d2_CurrentWindowId);
					d2_DrawSkillBar(0x34, 4, (char*) &WORKER_ENTITIES[WORKER_ROWS[j].entity], 3, 0x4f1);
				}
				if (WORKER_ENTITIES[i].selected != 0) {
					d2_SetElementValue(WORKER_ROWS[j].item, 1);
				}
				else {
					d2_SetElementValue(WORKER_ROWS[j].item, 0);
				}
			}
		}
		for (i = 0; i < 32; i++) {
			if (d2_DialogButtonAction != -1 && WORKER_ROWS[i].entity != 0xffff &&
				d2_CurrentElementId == WORKER_ROWS[i].item) {
				if (WORKER_CONTROLS[WORKER_ROWS[i].item].value_038 != 0) {
					WORKER_ENTITIES[WORKER_ROWS[i].entity].selected = 1;
					d3snd_PlayObjectClickSound((char*) &WORKER_ENTITIES[WORKER_ROWS[i].entity]);
				}
				else {
					WORKER_ENTITIES[WORKER_ROWS[i].entity].selected = 0;
				}
			}
			if (WORKER_ROWS[i].entity != 0xffff &&
				*(int*) (WORKER_ENTITIES[WORKER_ROWS[i].entity].home + 0x2c) == *(int*) (building + 1) &&
				!(WORKER_ENTITIES[WORKER_ROWS[i].entity].flags & 0x800) &&
				WORKER_ENTITIES[WORKER_ROWS[i].entity].state != 0x14) {
				d2_SetElementEnabled(WORKER_ROWS[i].item, 1);
			}
			else {
				d2_SetElementEnabled(WORKER_ROWS[i].item, 0);
			}
		}
		for (i = 0; i < 32; i++) {
			if (WORKER_ROWS[i].entity != 0xffff) {
				if (WORKER_ENTITIES[WORKER_ROWS[i].entity].selected != 0) {
					d2_AddDisplayCounter(WORKER_CONTROLS[WORKER_ROWS[i].item].value_008, 1);
					d2_SetElementValue(WORKER_ROWS[i].item, 1);
				}
				else {
					d2_SetElementValue(WORKER_ROWS[i].item, 0);
				}
				second = -1;
				if (WORKER_ROWS[i].gear1 != -1) {
					d2_DestroyElement(WORKER_ROWS[i].gear1);
					WORKER_ROWS[i].gear1 = -1;
				}
				if (WORKER_ROWS[i].gear2 != -1) {
					d2_DestroyElement(WORKER_ROWS[i].gear2);
					WORKER_ROWS[i].gear2 = -1;
				}
				d2_SetForm(d2_PlayerBarFormId, 1);
				if (WORKER_ROWS[i].label != -1) {
					pct = gm_GetEntityHealthRatio((char*) &WORKER_ENTITIES[WORKER_ROWS[i].entity]) * 100.0;
					sprintf(worker_health_text, "%s %i%%", WORKER_ENTITIES[WORKER_ROWS[i].entity].name, pct);
					d2_SetLabelText(WORKER_ROWS[i].label, worker_health_text);
					WORKER_CONTROLS[WORKER_ROWS[i].label].width = 0x5f;
				}
				n = d2_GetEntityGearIcons((char*) &WORKER_ENTITIES[WORKER_ROWS[i].entity], gear_icons);
				if (n != 0) {
					if (n > 1) {
						second = gear_icons[1];
					}
					first = gear_icons[0];
					if (first != -1) {
						if (WORKER_ROWS[i].gear1 == -1) {
							if (first >= 0xdf && first <= 0x3bb) {
								WORKER_ROWS[i].gear1 =
									d2_AddWindowImage(0x38, i * 0x4e + 0x10, first, d2_CurrentWindowId, -2);
							}
							else {
								WORKER_ROWS[i].gear1 =
									d2_AddElementToWindow(0x38, i * 0x4e + 0x10, first, d2_CurrentWindowId);
							}
						}
						else if (first != WORKER_CONTROLS[WORKER_ROWS[i].gear1].value_008) {
							d2_DestroyElement(WORKER_ROWS[i].gear1);
							WORKER_ROWS[i].gear1 = -1;
							if (first >= 0xdf && first <= 0x3bb) {
								WORKER_ROWS[i].gear1 =
									d2_AddWindowImage(0x38, i * 0x4e + 0x10, first, d2_CurrentWindowId, -2);
							}
							else {
								WORKER_ROWS[i].gear1 =
									d2_AddElementToWindow(0x38, i * 0x4e + 0x10, first, d2_CurrentWindowId);
							}
						}
					}
					if (second != -1) {
						if (WORKER_ROWS[i].gear2 == -1) {
							if (second >= 0xdf && second <= 0x3bb) {
								WORKER_ROWS[i].gear2 =
									d2_AddWindowImage(0x38, i * 0x4e + 0x28, second, d2_CurrentWindowId, -2);
							}
							else {
								WORKER_ROWS[i].gear2 =
									d2_AddElementToWindow(0x38, i * 0x4e + 0x28, second, d2_CurrentWindowId);
							}
						}
						else if (second != WORKER_CONTROLS[WORKER_ROWS[i].gear2].value_008) {
							d2_DestroyElement(WORKER_ROWS[i].gear2);
							WORKER_ROWS[i].gear2 = -1;
							if (second != 0) {
								WORKER_ROWS[i].gear2 =
									d2_AddWindowImage(0x38, i * 0x4e + 0x28, second, d2_CurrentWindowId, -2);
							}
							else {
								WORKER_ROWS[i].gear2 =
									d2_AddElementToWindow(0x38, i * 0x4e + 0x28, second, d2_CurrentWindowId);
							}
						}
					}
				}
			}
		}
		for (i = 0; i < 32; i++) {
			if (WORKER_ROWS[i].entity != 0xffff) {
				is_selected = WORKER_ENTITIES[WORKER_ROWS[i].entity].selected != 0;
				WORKER_ROWS[i].selected = is_selected;
				WORKER_CONTROLS[WORKER_ROWS[i].item].value_038 = is_selected;
				WORKER_CONTROLS[WORKER_ROWS[i].item].value_03c = is_selected;
			}
		}
		if (d2_DialogButtonAction == 0x51d) {
			for (i = 0; i < 32; i++) {
				if (WORKER_ROWS[i].selected != 0) {
					he_AssignActionSlot((struct BUILDING_RECORD*) building, 0, WORKER_ROWS[i].entity, 0);
				}
			}
			sv_ClearObjectSelection();
		}
		if (d2_SelectedPerson != 0 && *(char*) (d2_SelectedPerson + 0x188) == 0) {
			d2_SelectedPerson = 0;
		}
	}
	return;
}

/* --- d2_InitPlayerBar.c --- */

/* Offsets of the scroll step and of the two scroll controls of a window. */
#ifdef REBREW_GOLD
#define WINDOW_SCROLL_STEP 0x264
#define WINDOW_SCROLL_CONTROLS 0x3a8
#else
#undef WINDOW_SCROLL_STEP
#define WINDOW_SCROLL_STEP 0x274
#undef WINDOW_SCROLL_CONTROLS
#define WINDOW_SCROLL_CONTROLS 0x3b8
#endif

/* SIZE 0x28 */
typedef struct WORKER_SLOT {
	int a;
	int pad4;
	int b;
	int c;
	int d;
	int e;
	int f;
	int g;
	char pad20[8];
} WORKER_SLOT;

extern int d2_PlayerBarFormId;
extern char d2_PlayerBarEntityFilterMode;
#ifdef REBREW_GOLD
/* removed dup WORKER_SLOT d2_PlayerBarWorkerSlots */
#endif

/* removed dup: int d2_LoadForm(D2_COORD x, int y, char* name); */
/* removed conflicting: void d2_SetForm(int form, int mode); */
int d2_GetWindowListItem(int form, int window, int item);
void d2_SetFormVisibility(int form, int visible);

/* ADDRESS: GOLDDETL 0x005132d0 */
/* ADDRESS: GOLDDE 0x00525220 */
void d2_InitPlayerBar(int unused, char arg)
{
	int owner;
	int id;
	int i;

	if (d2_PlayerBarFormId == -1) {
		d2_PlayerBarEntityFilterMode = arg;
		if (main_ResolutionIndex == 0) {
			d2_PlayerBarFormId = d2_LoadForm(d2_ViewportWidth - 0x68, 0x106, "Misc\\PlayerBar");
		}
		else {
			d2_PlayerBarFormId = d2_LoadForm(d2_ViewportWidth - 0x68, 0x106, "Misc\\PlayerBar_1");
		}
		d2_SetForm(d2_PlayerBarFormId, 1);
		owner = d2_CurrentWindowId;
		d2_SetForm(d2_PlayerBarFormId, 2);
		id = d2_GetWindowListItem(d2_PlayerBarFormId, 2, 0);
		((D2_GUI_CONTROL*) d2_Controls)[id].flags_1d0 = 3;
		((int*) ((char*) &d2_Windows[d2_CurrentWindowId] + WINDOW_SCROLL_CONTROLS))[0] = id;
		((D2_GUI_CONTROL*) d2_Controls)[id].value_1f0 = owner;
		id = d2_GetWindowListItem(d2_PlayerBarFormId, 2, 1);
		((D2_GUI_CONTROL*) d2_Controls)[id].flags_1d0 = 3;
		((int*) ((char*) &d2_Windows[d2_CurrentWindowId] + WINDOW_SCROLL_CONTROLS))[1] = id;
		((D2_GUI_CONTROL*) d2_Controls)[id].value_1f0 = owner;
		*(int*) ((char*) &d2_Windows[owner] + WINDOW_SCROLL_STEP) = 0x4e;
		if (d2_PlayerBarFormId != -1) {
			if (d2_InfoPanelFormId != -1) {
				d2_SetFormVisibility(d2_InfoPanelFormId, 0);
			}
			d2_SetForm(d2_PlayerBarFormId, 1);
			for (i = 0; i < 32; i++) {
				((WORKER_SLOT*) d2_PlayerBarWorkerSlots)[i].a = -1;
				((WORKER_SLOT*) d2_PlayerBarWorkerSlots)[i].b = -1;
				((WORKER_SLOT*) d2_PlayerBarWorkerSlots)[i].c = -1;
				((WORKER_SLOT*) d2_PlayerBarWorkerSlots)[i].d = 0xffff;
				((WORKER_SLOT*) d2_PlayerBarWorkerSlots)[i].e = -1;
				((WORKER_SLOT*) d2_PlayerBarWorkerSlots)[i].f = -1;
				((WORKER_SLOT*) d2_PlayerBarWorkerSlots)[i].g = 0;
			}
			d2_SetForm(d2_PlayerBarFormId, 2);
			id = d2_AddWindowImage(0x11, 4, 0x51d, d2_CurrentWindowId, -2);
			((D2_GUI_CONTROL*) d2_Controls)[id].value_05c = 1;
			((D2_GUI_CONTROL*) d2_Controls)[id].flags_1d0 = 3;
			for (i = 0; i < 768; i++) {
				if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected != 0 &&
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].stat_category != 0) {
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected = 0;
				}
			}
		}
	}
}

/* --- d2_RestoreHudAfterDialog.c --- */
extern int d2_PlayerBarFormId;

void d2_DestroyForm(int);

void d2_SetFormVisibility(int, int);

/* ADDRESS: GOLDDETL 0x005134e0 */
/* ADDRESS: GOLDDE 0x00525440 */
void d2_RestoreHudAfterDialog(void)
{
	d2_DestroyForm(d2_PlayerBarFormId);
	d2_PlayerBarFormId = -1;
	ResetDisplayCounters();
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 1);
	}
	d2_UpdateSelectionPanels();
}

/* --- gm_QuerySeason.c --- */
int gm_GetSeason(int* clock);

/* ADDRESS: GOLDTL 0x0052a310 */
/* ADDRESS: GOLD 0x005254c0 */
/* ADDRESS: GOLDDE 0x00525480 */
/* ADDRESS: GOLDDETL 0x00513520 */
int gm_QuerySeason(int* clock)
{
	return gm_GetSeason(clock);
}

/* --- d3_ApplyLightingVectorsToObject.c --- */
/* Each existing block holds two 0x70-byte lighting presets. */
#if defined(REBREW_GOLD)
#define LIGHT_DAY_ALT ((int) d3_DayLightVectors + 0x70)
#define LIGHT_NIGHT_ALT ((int) d3_NightLightVectors + 0x70)
#define OBJECT_LIGHT_FLAGS 0x211
#define OBJECT_LIGHT_ALT 0x10
#else
#define OBJECT_LIGHT_FLAGS 0x215
#define OBJECT_LIGHT_ALT 4
#define LIGHT_DAY_ALT ((int) d3_DayLightVectors + 0x70)
#define LIGHT_NIGHT_ALT ((int) d3_NightLightVectors + 0x70)
#endif
/* ADDRESS: GOLDTL 0x0052a320 */
/* ADDRESS: GOLDDETL 0x00513530 */
/* ADDRESS: GOLD 0x005254d0 */
/* ADDRESS: GOLDDE 0x00525490 */
char d3_ApplyLightingVectorsToObject(char* e)
{
	char* base;
	int* src;
	int i;
	char** meshSlot;

	if (gm_HourlyWeatherSlots.snow_mode == 0) {
		if (e[OBJECT_LIGHT_FLAGS] & OBJECT_LIGHT_ALT) {
			base = (char*) LIGHT_DAY_ALT;
		}
		else {
			base = (char*) d3_DayLightVectors;
		}
	}
	else {
		base = (char*) LIGHT_NIGHT_ALT;
		if ((e[OBJECT_LIGHT_FLAGS] & OBJECT_LIGHT_ALT) == 0) {
			base = (char*) d3_NightLightVectors;
		}
	}

	meshSlot = (char**) (e + 0x1e8);
	src = (int*) base;
	for (i = 0; i < 0x150; i += 0x38) {
		*(int*) (*meshSlot + i + 0x18) = *src;
		*(int*) (*meshSlot + i + 0x1c) = src[1];
		*(int*) (*meshSlot + i + 0x20) = src[2];
		*(int*) (*meshSlot + i + 0x24) = src[3];
		src += 4;
	}
	return 1;
}

/* --- gm_UpdateWeatherAndSky.c --- */

typedef struct {
	float v[24];
} Vec24;

/* SIZE 0x4 */
typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char b;
	unsigned char a;
} Col;

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x108];
	int f108[4];
	int f118[4];
	char pad128[0x2f4 - 0x128];
} SkyFrame;

#if defined(REBREW_GOLD)
#define D3_CONTEXT_SLOT_SIZE 0x3e0
#else
#define D3_CONTEXT_SLOT_SIZE 0x3dc
#endif

/* SIZE D3_CONTEXT_SLOT_SIZE: 0x3e0 in GOLD, 0x3dc elsewhere */
typedef struct {
	char pad0[0x2c];
	int f2c;
	char pad30[D3_CONTEXT_SLOT_SIZE - 0x30];
} D3_CONTEXT_SLOT;

extern D3_SCENE_CONTEXT_SLOT d3_SceneContextSlots[64];

void gm_PackGameTime(int*, char*);
/* removed conflicting: unsigned short gm_RandomMod(int); */
int rand(void);
/* removed conflicting: float gm_RandomFloat01(void); */
double sin(double);
double cos(double);
#pragma intrinsic(sin, cos)

int* d3_CreateSky(float, float, float);
int d3_CreateSkyLayer(int, int, int, Col, float, int, float, float);
void d3_SetSkyLayerScrollSpeed(int, int, float);
/* removed dup: void d3_RemoveSkyLayer(int, int); */
void gm_InitWeatherWave(int, int, Vec24*, Vec24*);
void d3_SelectSceneContext(int, int);
void d3_DestroyRain(int);
int* d3_CreateSnowEffect(int);
void d3_DestroySnowEffect(int);
void d3_SetSnowEffectOptions(int*, int, ...);
void d3_SetRainEffectOptions(int*, int, ...);

SKY_LAYER_PRESET gm_FineSkyPresets[4] = {
	{"Sky_Schoen_01", 3.0f, 0.8f, -0.25f},
	{"Sky_Schoen_02", 3.0f, 0.8f, -0.25f},
	{"Sky_Leicht_01", 3.0f, 0.8f, -0.25f},
	{"Sky_Leicht_02", 3.0f, 0.8f, -0.25f},
};
SKY_LAYER_PRESET gm_CloudySkyPresets[3] = {
	{"Sky_Mittel_01", 3.0f, 0.8f, -0.25f},
	{"Sky_Mittel_02", 3.0f, 0.8f, -0.25f},
	{"Sky_Mittel_03", 3.0f, 0.8f, -0.25f},
};
SKY_LAYER_PRESET gm_DarkSkyPresets[3] = {
	{"sky_schwer_01", 3.0f, 0.8f, -0.25f},
	{"sky_schwer_02", 3.0f, 0.8f, -0.25f},
	{"sky_dunkel_01", 3.0f, 0.8f, -0.25f},
};

/* ADDRESS: GOLDTL 0x0052a3a0 */
/* ADDRESS: GOLDDETL 0x005135b0 */
/* ADDRESS: GOLDDE 0x00525510 */
void gm_UpdateWeatherAndSky(void* now, int flag)
{
	char buf[12];
	float step;
	float angle;
	int mode;
	int i;
	int maxv;
	int player;
	Col col;

	gm_PackGameTime(now, buf);
	mode = gm_QuerySeason(now);
	gm_TownWeatherChance = ((int*) (gm_TownTable + 0x108))[gm_ActiveTownIndex * 189 + mode];
	gm_HourlyWeatherSlots.snow_probability = ((int*) (gm_TownTable + 0x118))[gm_ActiveTownIndex * 189 + mode];
	if (flag != 0) {
		if (mode == 3) {
			gm_HourlyWeatherSlots.snow_mode = (gm_RandomMod(100) < gm_TownWeatherChance / 2) + 1;
		}
		else {
			gm_HourlyWeatherSlots.snow_mode = 0;
		}
		for (i = 0; i < 24; i++) {
			gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] = 0;
		}
		for (i = 0; i < 24; i++) {
			if (gm_RandomMod(100) < gm_TownWeatherChance) {
				gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] =
					gm_RandomMod(gm_TownWeatherChance * 10);
			}
			if (gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] > 700) {
				gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] =
					(gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] & 1) + 999;
			}
			else if (gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] > 500) {
				gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] =
					(gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] & 1) + 499;
			}
			else if (gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] > 250) {
				gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] =
					(gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] & 1) + 149;
			}
			else {
				gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] = 0;
			}
			if (gm_HourlyWeatherSlots.snow_mode == 0 &&
				gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] >= 999) {
				gm_HourlyWeatherSlots.samples.weather_variant_by_hour[i] = gm_RandomMod(3);
			}
			else {
				gm_HourlyWeatherSlots.samples.weather_variant_by_hour[i] = 0;
			}
		}
		angle = gm_RandomFloat01() * 6.2831853;
		step = rand() > 0x3fff ? -0.175f : 0.175f;
		for (i = 0; i < 24; i++) {
			((Vec24*) &gm_HourlyWeatherSlots.samples.wave_sine_samples)->v[i] = sin(angle);
			((Vec24*) &gm_HourlyWeatherSlots.samples.wave_cosine_samples)->v[i] = cos(angle);
			angle += gm_RandomFloat01() * step;
		}
	}
	gm_InitWeatherWave(
		mode,
		gm_GameTime.a,
		(Vec24*) &gm_HourlyWeatherSlots.samples.wave_sine_samples,
		(Vec24*) &gm_HourlyWeatherSlots.samples.wave_cosine_samples
	);
	gm_HourlyWeatherSlots.samples.lightning_times[0] = 0;
	gm_HourlyWeatherSlots.samples.lightning_times[1] = 0;
	gm_HourlyWeatherSlots.applied_weather_hour = -1;
	maxv = 0;
	for (i = 0; i < 24; i++) {
		if (maxv <= gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i]) {
			maxv = gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i];
		}
	}
	if (gm_HourlyWeatherSlots.snow_mode != 0) {
		if (gm_HourlyWeatherSlots.snow_mode == 1) {
			if (gm_HourlyWeatherSlots.rain_effect != 0) {
				d3_DestroyRain(gm_HourlyWeatherSlots.rain_effect);
				gm_HourlyWeatherSlots.rain_effect = 0;
			}
		}
		else if (gm_HourlyWeatherSlots.rain_effect == 0) {
			gm_HourlyWeatherSlots.rain_effect = (int) d3_CreateRain(maxv);
		}
		if (gm_HourlyWeatherSlots.snow_effect == 0) {
			gm_HourlyWeatherSlots.snow_effect = (int) d3_CreateSnowEffect(maxv);
		}
		d3_SetSnowEffectOptions((int*) gm_HourlyWeatherSlots.snow_effect, 2, 0, 0, 3, 0xff);
		d3_SetSnowEffectOptions((int*) gm_HourlyWeatherSlots.snow_effect, 1, 0, 0);
	}
	else {
		if (gm_HourlyWeatherSlots.snow_effect != 0) {
			d3_DestroySnowEffect(gm_HourlyWeatherSlots.snow_effect);
			gm_HourlyWeatherSlots.snow_effect = 0;
		}
		if (gm_HourlyWeatherSlots.rain_effect == 0) {
			gm_HourlyWeatherSlots.rain_effect = (int) d3_CreateRain(maxv);
		}
		d3_SetRainEffectOptions((int*) gm_HourlyWeatherSlots.rain_effect, 1, 0, 0);
	}
	if (d3_ActiveSky == 0) {
		d3_ActiveSky = (int) d3_CreateSky(-0.95f, -0.2f, 600.0f);
	}
	for (i = 0; i < 6; i++) {
		if (d3_SkyLayers[i] != 0) {
			d3_RemoveSkyLayer((char*) d3_ActiveSky, (char*) (int) d3_SkyLayers[i]);
			d3_SkyLayers[i] = 0;
		}
	}
	*(int*) &col = 0xff;
	col.b = 0;
	d3_SkyLayers[0] = d3_CreateSkyLayer(
		d3_ActiveSky,
		0,
		(int) gm_FineSkyPresets[0].texture_name,
		col,
		gm_FineSkyPresets[0].scale,
		0,
		gm_FineSkyPresets[0].v_scale,
		gm_FineSkyPresets[0].v_offset
	);
	d3_SetSkyLayerScrollSpeed(d3_ActiveSky, d3_SkyLayers[0], 0);
	*(int*) &col = 0;
	col.b = 0;
	d3_SkyLayers[1] = d3_CreateSkyLayer(
		d3_ActiveSky,
		0,
		(int) gm_FineSkyPresets[1].texture_name,
		col,
		gm_FineSkyPresets[1].scale,
		0,
		gm_FineSkyPresets[1].v_scale,
		gm_FineSkyPresets[1].v_offset
	);
	d3_SetSkyLayerScrollSpeed(d3_ActiveSky, d3_SkyLayers[1], 0);
	*(int*) &col = 0;
	col.b = 0;
	d3_SkyLayers[2] = d3_CreateSkyLayer(
		d3_ActiveSky,
		0,
		(int) gm_DarkSkyPresets[2].texture_name,
		col,
		gm_DarkSkyPresets[2].scale,
		0,
		gm_DarkSkyPresets[2].v_scale,
		gm_DarkSkyPresets[2].v_offset
	);
	d3_SetSkyLayerScrollSpeed(d3_ActiveSky, d3_SkyLayers[2], 0);
	player = d3_CurrentContextIndex;
	for (i = 0; i < 64; i++) {
		if (((D3_CONTEXT_SLOT*) d3_SceneContextSlots)[i].f2c != 0) {
			d3_SelectSceneContext(i, 1);
			d3_ApplySceneLightingPreset();
		}
	}
	d3_SelectSceneContext(player, 1);
	d3_LastDaylightTimelinePos = -100;
	d3_DaylightLampStage = 0;
	d3_UpdateDaylightPhase(now);
}

unsigned int d3_LastSceneScriptTick = 0xffffffff;
float d3_CameraMinHeight = 450.0f;
float d3_CameraMinPitch = -0.4712389f;
float d3_CameraMaxHeight = 1600.0f;
float d3_CameraMaxPitch = -1.0821041f;
int d3_CameraAnimDuration = 50;
float d3_CameraPanSpeedScale = 1.0f;
float d3_SummerAmbientColorPresets[7][4] = {
	{26.0f, 15.0f, 71.0f},
	{23.0f, 34.0f, 55.0f},
	{68.0f, 51.0f, 43.0f},
	{99.0f, 78.0f, 40.0f},
	{71.0f, 56.0f, 37.0f},
	{34.0f, 22.0f, 52.0f},
	{26.0f, 15.0f, 71.0f}
};
float d3_WinterAmbientColorPresets[7][4] = {
	{17.0f, 15.0f, 71.0f},
	{14.0f, 27.0f, 58.0f},
	{14.0f, 22.0f, 58.0f},
	{20.0f, 32.0f, 55.0f},
	{20.0f, 24.0f, 61.0f},
	{20.0f, 12.0f, 46.0f},
	{17.0f, 15.0f, 71.0f}
};
int d3_LastDaylightPhaseIndex = -1;
float d3_DaylightPhaseFraction = 0.5f;
int d3_LastStormHour = -1;

/* --- d3_ApplySceneLightingPreset.c --- */
/* SIZE 0x60 */
struct s_1041d80 {
	float v[3];
	char pad[0x54];
};

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(char* scene, int node, int flags, void* callback, void* context);
#endif

/* ADDRESS: GOLDDETL 0x005139e0 */
/* ADDRESS: GOLDDE 0x00525940 */
void d3_ApplySceneLightingPreset(void)
{
	float (*src)[4];
	int i;

	if (*(int*) (((char*) d3_ActiveScene) + 0xac) != 0) {
		d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 8, (void*) d3_ApplyLightingVectorsToObject, 0);
		if (gm_HourlyWeatherSlots.snow_mode == 0) {
			src = d3_SummerAmbientColorPresets;
		}
		else {
			src = d3_WinterAmbientColorPresets;
		}
		for (i = 0; i < 7; i++) {
			*(float*) (((char*) d3_ActiveScene) + i * 0x60 + 0x128) = src[i][0];
			*(float*) (((char*) d3_ActiveScene) + i * 0x60 + 0x12c) = src[i][1];
			*(float*) (((char*) d3_ActiveScene) + i * 0x60 + 0x130) = src[i][2];
			(*(float*) &d3_SceneAmbientColor) = src[i][0];
			d3_SceneAmbientColor.y = src[i][1];
			d3_SceneAmbientColor.z = src[i][2];
			((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a.x = src[i][0];
			((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a.y = src[i][1];
			((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a.z = src[i][2];
		}
	}
}

/* --- gm_UpdateDaylightSchedule.c --- */
const int gm_DaylightScheduleTable[4][6] = {
	{390, 510, 630, 1050, 1170, 1290},
	{300, 420, 540, 1140, 1260, 1380},
	{420, 540, 660, 1020, 1140, 1260},
	{480, 600, 690, 960, 1020, 1140}
};

#pragma pack(1)
/* SIZE 0xa */
struct hm_6a2900 {
	int pad;
	char h;
	char m;
	int v;
};
#pragma pack()

/* Start of the six phases of a day; the year's season replaces them. */
struct hm_6a2900 gm_DaylightPhaseSchedule[6] = {
	{0, 4, 0, 14400},
	{0, 6, 0, 21600},
	{0, 12, 0, 43200},
	{0, 16, 0, 57600},
	{0, 18, 0, 64800},
	{0, 19, 0, 68400},
};

/* removed dup: int gm_GetSeason(int); */

/* ADDRESS: GOLDDETL 0x00513aa0 */
/* ADDRESS: GOLDDE 0x00525a00 */
void gm_UpdateDaylightSchedule(int date)
{
	int season;
	int i;

	season = gm_GetSeason((int*) date);
	for (i = 0; i < 6; i++) {
		gm_DaylightPhaseSchedule[i].h = gm_DaylightScheduleTable[season][i] / 60;
		gm_DaylightPhaseSchedule[i].m = gm_DaylightScheduleTable[season][i] - gm_DaylightPhaseSchedule[i].h * 60;
		gm_DaylightPhaseSchedule[i].v = (gm_DaylightPhaseSchedule[i].h * 60 + gm_DaylightPhaseSchedule[i].m) * 60;
	}
}

/* --- d3_ToggleSceneObjFlag.c --- */

/* removed conflicting: double gm_RandomFloat01(void); */

/* ADDRESS: GOLDDETL 0x00513b20 */
/* ADDRESS: GOLDDE 0x00525a80 */
char d3_ToggleSceneObjFlag(char* e, int flag)
{
	float v;

	if (flag == 0) {
		v = (gm_RandomFloat01() * 0.6 + 0.3);
	}
	else {
		v = (-0.3 - gm_RandomFloat01() * 0.6);
	}
	if (*(int*) (e + 0x1e8) != 0) {
		*(float*) (*(int*) (e + 0x1e8) + 0x1a4) = v;
	}
	return 1;
}

/* --- d3_UpdateDaylightPhase.c --- */
#pragma pack(2)
/* SIZE 0xe */
typedef struct {
	int day;
	unsigned short hour;
	int minute;
	int second;
} Stamp;
#pragma pack()

typedef struct {
	char pad0[0x2c];
	int f2c;
#ifdef REBREW_GOLD
	char pad30[0x3e0 - 0x30];
#else
	char pad30[0x3dc - 0x30];
#endif
} Slot_52a960;
/* SIZE 0x3dc */

#ifdef REBREW_GOLD
#define DAYLIGHT_CUR_BYTE_OFF 0x26
#else
#define DAYLIGHT_CUR_BYTE_OFF 0x2a
#endif

#pragma pack(1)
/* SIZE 0xa */
/* removed dup struct hm_6a2900 */
#pragma pack()
extern struct hm_6a2900 gm_DaylightPhaseSchedule[6];
extern D3_SCENE_CONTEXT_SLOT d3_SceneContextSlots[64];

double fabs(double);
int abs(int);
#pragma intrinsic(fabs, abs)

#if !defined(REBREW_GOLD)
/* removed dup: void d3_VisitSceneObjects(int scene, int node, int mask, char (*fn)(char*, int), int arg); */
#endif
#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_gold_scene_visit.h"
#endif
void d3_BlendSceneLightingPreset(int idx, float frac, float w, int changed);

/* Day-light phase from the clock. v is reused for the truncated phase so it
 * shares the dead parameter slot, and the 0.2 test is written !(d > 0.2)
 * for the reference's `and eax, 0x4100` form. */
/* ADDRESS: GOLDDETL 0x00513b70 */
/* ADDRESS: GOLDDE 0x00525ad0 */
void d3_UpdateDaylightPhase(char* now)
{
	int s;
	int v;
	float light;
	float x;
	float frac;
	int idx;
	int changed;

	light = 0.0f;
	s = (((Stamp*) now)->hour * 60 + ((Stamp*) now)->minute) * 60;
	if (s < gm_DaylightPhaseSchedule[0].v) {
		v = 0;
	}
	else if (s < gm_DaylightPhaseSchedule[1].v) {
		v = (s - gm_DaylightPhaseSchedule[0].v) * 100 / (gm_DaylightPhaseSchedule[1].v - gm_DaylightPhaseSchedule[0].v);
	}
	else if (s < gm_DaylightPhaseSchedule[2].v) {
		v = (s - gm_DaylightPhaseSchedule[1].v) * 100 /
				(gm_DaylightPhaseSchedule[2].v - gm_DaylightPhaseSchedule[1].v) +
			100;
	}
	else if (s < gm_DaylightPhaseSchedule[3].v) {
		v = (s - gm_DaylightPhaseSchedule[2].v) * 200 /
				(gm_DaylightPhaseSchedule[3].v - gm_DaylightPhaseSchedule[2].v) +
			200;
	}
	else if (s < gm_DaylightPhaseSchedule[4].v) {
		v = (s - gm_DaylightPhaseSchedule[3].v) * 100 /
				(gm_DaylightPhaseSchedule[4].v - gm_DaylightPhaseSchedule[3].v) +
			400;
	}
	else if (s < gm_DaylightPhaseSchedule[5].v) {
		v = (s - gm_DaylightPhaseSchedule[4].v) * 100 /
				(gm_DaylightPhaseSchedule[5].v - gm_DaylightPhaseSchedule[4].v) +
			500;
	}
	else {
		v = 600;
	}
	if (d3_CloudSkyLayer != 0) {
		light = d3_CloudSkyLayer[DAYLIGHT_CUR_BYTE_OFF] * 0.003921569f;
	}
	if (((Slot_52a960*) d3_SceneContextSlots)[d3_CurrentContextIndex].f2c != 0 &&
		(unsigned int) gm_GameTicks < (unsigned int) (gm_HourlyWeatherSlots.samples.lightning_times[0] +
													  gm_HourlyWeatherSlots.samples.lightning_times[1])) {
		d3_InterpolateSceneFog(0, 2, 1.0f);
		d3_DaylightLightingFrozen = 1;
		return;
	}
	if (d3_DaylightLightingFrozen != 0) {
		d3_InterpolateSceneFog(0, 1, light);
		d3_DaylightLightingFrozen = 0;
	}
	if ((fabs(d3_DaylightCloudFactor - 1.0f) < 0.1 && abs(d3_LastDaylightTimelinePos - v) < 10 &&
		 d3_LastDaylightContextIndex == d3_CurrentContextIndex) ||
		d3_ActiveCameraAnimation != 0) {
		d3_InterpolateSceneFog(0, 1, light);
		return;
	}
	if (!(fabs(d3_DaylightCloudFactor - 1.0f) > 0.2) && abs(d3_LastDaylightTimelinePos - v) < 100) {
		changed = d3_LastDaylightContextIndex != d3_CurrentContextIndex;
	}
	else {
		changed = 1;
	}
	d3_LastDaylightContextIndex = d3_CurrentContextIndex;
	d3_LastDaylightTimelinePos = v;
	d3_DaylightCloudFactor = 1.0f;
	x = (v * 0.01);
	v = x;
	idx = v % 7;
	if (d3_LastDaylightPhaseIndex != idx && ((Slot_52a960*) d3_SceneContextSlots)[d3_CurrentContextIndex].f2c != 0) {
		if (idx >= 0 && d3_DaylightLampStage == 0) {
			d3_VisitSceneObjects((char*) d3_ActiveScene, 0, 6, d3_ToggleSceneObjFlag, 0);
			d3_DaylightLampStage++;
		}
		else if (idx >= 3 && d3_DaylightLampStage == 1) {
			d3_VisitSceneObjects((char*) d3_ActiveScene, 0, 6, d3_ToggleSceneObjFlag, (void*) 1);
			d3_DaylightLampStage++;
		}
		d3_LastDaylightPhaseIndex = idx;
	}
	d3_DaylightPhaseIndex = idx;
	frac = x - v;
	d3_DaylightPhaseFraction = frac;
	d3_BlendSceneLightingPreset(idx, frac, 1.0f, changed);
	d3_InterpolateSceneFog(0, 1, light);
}

/* --- d3_SetCameraHeightFraction.c --- */
/* SIZE 0xc */
typedef struct {
	float x;
	float y;
	float z;
} H43_Vec3;

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} H43_Vec4;

/* SIZE 0x90 */
typedef struct {
	char pad0[0x4c];
	H43_Vec3 pos;
	char pad58[0x84 - 0x58];
	H43_Vec3 rot;
} H43_View;

void d3_SetNodePosition(void*, void*);
void d3_SetObjectRotation(void*, void*);

/* ADDRESS: GOLDDETL 0x00513e70 */
/* ADDRESS: GOLDDE 0x00525dd0 */
void d3_SetCameraHeightFraction(float t)
{
	float h;
	H43_Vec4 p;
	H43_Vec3 r;

	if (d3_CurrentContextIndex == 0) {
		d3_CameraHeightFraction = t;
		d3_CameraPitchFraction = t;
		h = d3_SampleAverageTerrainHeight((float*) &((H43_View*) d3_ActiveCamera)->pos);
		p.x = ((H43_View*) d3_ActiveCamera)->pos.x;
		p.y = ((H43_View*) d3_ActiveCamera)->pos.y;
		p.z = ((H43_View*) d3_ActiveCamera)->pos.z;
		p.y = (d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CameraHeightFraction + d3_CameraMinHeight + h;
		d3_SetNodePosition(((H43_View*) d3_ActiveCamera), &p);
		r.x = ((H43_View*) d3_ActiveCamera)->rot.x;
		r.y = ((H43_View*) d3_ActiveCamera)->rot.y;
		r.z = ((H43_View*) d3_ActiveCamera)->rot.z;
		r.x = (d3_CameraMaxPitch - d3_CameraMinPitch) * d3_CameraPitchFraction + d3_CameraMinPitch;
		d3_SetObjectRotation(((H43_View*) d3_ActiveCamera), &r);
		(*d3_CameraTargetRotation) = ((H43_View*) d3_ActiveCamera)->rot.x;
		d3_CameraTargetRotY = ((H43_View*) d3_ActiveCamera)->rot.y;
		d3_CameraTargetRotZ = ((H43_View*) d3_ActiveCamera)->rot.z;
		(*d3_SavedCameraPos) = ((H43_View*) d3_ActiveCamera)->pos.x;
		d3_SavedCameraPosY = ((H43_View*) d3_ActiveCamera)->pos.y;
		d3_SavedCameraPosZ = ((H43_View*) d3_ActiveCamera)->pos.z;
	}
}

/* --- d3_AdjustCameraHeight.c --- */

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} H44_Vec4;

/* SIZE 0x80 */
typedef struct {
	char pad0[0x4c];
	float x;
	float y;
	float z;
	char pad58[0x7c - 0x58];
	float height;
} H44_View;

/* removed dup: void d3_SetNodePosition(void*, void*); */

/* ADDRESS: GOLDDETL 0x00513f80 */
/* ADDRESS: GOLDDE 0x00525ee0 */
void d3_AdjustCameraHeight(void)
{
	float step;
	H44_Vec4 p;
	float d;
	H44_View* v;

	if (((H44_View*) d3_ActiveCamera) != 0) {
		d = d3_SampleAverageTerrainHeight(&((H44_View*) d3_ActiveCamera)->x);
		v = ((H44_View*) d3_ActiveCamera);
		d = d + ((d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CameraHeightFraction + d3_CameraMinHeight) -
			(v->height + v->y);
		if (fabs(d) > 5.0) {
			step = d * 0.06666667f;
			if (step > 0.0f) {
				if (!(step < 10.0f)) {
					step = 10.0f;
				}
			}
			else if (step < 0.0f) {
				if (!(step > -10.0f)) {
					step = -10.0f;
				}
			}
			p.x = v->x;
			p.y = v->y;
			p.z = v->z;
			p.y = p.y + step;
			if (d3_ActiveCameraAnimation == 0) {
				d3_SetNodePosition((H43_View*) v, &p);
			}
			d3_CameraHeightStep = step;
		}
		else {
			d3_CameraHeightStep = 0.0f;
		}
	}
}

/* --- d3_UpdateCameraAtScreenEdges.c --- */
extern int io_MouseLeftBound;
extern int d3_CameraHorizontalIndex;
extern int d3_CameraVerticalStep;
extern int d3_CameraEdgeScrollCooldown;
extern short io_ActiveCursorX;
extern short io_ActiveCursorY;
extern char* d3_ActiveCamera;
/* removed conflicting: extern int d3_SavedCameraPos; */
/* removed dup: extern int d3_SavedCameraPosY; */
/* removed dup: extern int d3_SavedCameraPosZ; */
/* removed conflicting: extern int d3_CameraTargetRotation; */
/* removed dup: extern int d3_CameraTargetRotY; */
/* removed dup: extern int d3_CameraTargetRotZ; */
extern int d3_CameraAnimating;

int CompareVector3WithinTolerance(float*, float*, float);
void d3_FreeObjectAnimation(char*);
void d3_AnimateObjectTransform(char*, void*, void*, int, int);

/* ADDRESS: GOLD 0x00526030 */
/* ADDRESS: GOLDTL 0x0052ae80 */
/* ADDRESS: GOLDDETL 0x00514090 */
/* ADDRESS: GOLDDE 0x00525ff0 */
void d3_UpdateCameraAtScreenEdges(void)
{
	int miny;
	int maxx;
	int minx;
	int maxy;
	float ref[4];
	int next[4];
	int cur[4];

	minx = io_MouseLeftBound + 1;
	maxx = io_MouseRightBound - 1;
	miny = io_MouseTopBound + 1;
	maxy = io_MouseBottomBound - 1;
	ref[0] = 0.0f;
	ref[1] = 0.0f;
	ref[2] = 0.0f;
	ref[3] = 0.0f;

	if (d3_CameraEdgeScrollCooldown) {
		if (io_ActiveCursorX < minx) {
			return;
		}
		if (io_ActiveCursorX > maxx) {
			return;
		}
		if (io_ActiveCursorY < miny) {
			return;
		}
		if (io_ActiveCursorY > maxy) {
			return;
		}
		d3_CameraEdgeScrollCooldown = 0;
		return;
	}

	if (io_ActiveCursorY > miny && io_ActiveCursorY < maxy) {
		if (io_ActiveCursorX < minx) {
			if (d3_CameraHorizontalIndex <= -1) {
				return;
			}
			d3_CameraHorizontalIndex--;
		}
		else if (io_ActiveCursorX > maxx) {
			if (d3_CameraHorizontalIndex >= 1) {
				return;
			}
			d3_CameraHorizontalIndex++;
		}
		else {
			return;
		}
		d3_CameraVerticalStep = 0;
	}
	else {
		if (io_ActiveCursorY < miny) {
			if (d3_CameraVerticalStep <= -1) {
				return;
			}
			d3_CameraVerticalStep--;
		}
		else if (io_ActiveCursorY > maxy) {
			if (d3_CameraVerticalStep >= 1) {
				return;
			}
			d3_CameraVerticalStep++;
		}
		d3_CameraHorizontalIndex = 0;
	}

	if (d3_CameraHorizontalIndex == -1) {
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xe4), ref, 0.2f)) {
			return;
		}
		cur[0] = *(int*) (d3_ActiveCamera + 0xe4);
		cur[1] = *(int*) (d3_ActiveCamera + 0xe8);
		cur[2] = *(int*) (d3_ActiveCamera + 0xec);
		next[0] = *(int*) (d3_ActiveCamera + 0xf0);
		next[1] = *(int*) (d3_ActiveCamera + 0xf4);
		next[2] = *(int*) (d3_ActiveCamera + 0xf8);
	}
	else if (d3_CameraHorizontalIndex == 0 && d3_CameraVerticalStep == 0) {
		cur[0] = *(int*) (d3_ActiveCamera + 0x5c);
		cur[1] = *(int*) (d3_ActiveCamera + 0x60);
		cur[2] = *(int*) (d3_ActiveCamera + 0x64);
		next[0] = *(int*) (d3_ActiveCamera + 0x90);
		next[1] = *(int*) (d3_ActiveCamera + 0x94);
		next[2] = *(int*) (d3_ActiveCamera + 0x98);
	}
	else if (d3_CameraHorizontalIndex == 1) {
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xfc), ref, 0.2f)) {
			return;
		}
		cur[0] = *(int*) (d3_ActiveCamera + 0xfc);
		cur[1] = *(int*) (d3_ActiveCamera + 0x100);
		cur[2] = *(int*) (d3_ActiveCamera + 0x104);
		next[0] = *(int*) (d3_ActiveCamera + 0x108);
		next[1] = *(int*) (d3_ActiveCamera + 0x10c);
		next[2] = *(int*) (d3_ActiveCamera + 0x110);
	}
	else if (d3_CameraVerticalStep == -1) {
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xb4), ref, 0.2f)) {
			return;
		}
		cur[0] = *(int*) (d3_ActiveCamera + 0xb4);
		cur[1] = *(int*) (d3_ActiveCamera + 0xb8);
		cur[2] = *(int*) (d3_ActiveCamera + 0xbc);
		next[0] = *(int*) (d3_ActiveCamera + 0xc0);
		next[1] = *(int*) (d3_ActiveCamera + 0xc4);
		next[2] = *(int*) (d3_ActiveCamera + 0xc8);
	}
	else if (d3_CameraVerticalStep == 1) {
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xcc), ref, 0.2f)) {
			return;
		}
		cur[0] = *(int*) (d3_ActiveCamera + 0xcc);
		cur[1] = *(int*) (d3_ActiveCamera + 0xd0);
		cur[2] = *(int*) (d3_ActiveCamera + 0xd4);
		next[0] = *(int*) (d3_ActiveCamera + 0xd8);
		next[1] = *(int*) (d3_ActiveCamera + 0xdc);
		next[2] = *(int*) (d3_ActiveCamera + 0xe0);
	}

	(*(int*) &d3_SavedCameraPos) = cur[0];
	(*(int*) &d3_SavedCameraPosY) = cur[1];
	(*(int*) &d3_SavedCameraPosZ) = cur[2];
	(*(int*) &d3_CameraTargetRotation) = next[0];
	(*(int*) &d3_CameraTargetRotY) = next[1];
	(*(int*) &d3_CameraTargetRotZ) = next[2];
	d3_FreeObjectAnimation(d3_ActiveCamera);
	d3_CameraAnimating = 0;
	d3_ActiveCameraAnimation = 0;
	d3_AnimateObjectTransform(d3_ActiveCamera, cur, next, d3_CameraAnimDuration, 8);
	d3_CameraEdgeScrollCooldown = 1;
}

/* --- d3_UpdateMouseDragCamera.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int d3_CameraDragLastX;
extern int d3_CameraDragLastY;
extern int d3_CameraDragActive;

extern float d3_MouseDragRotation[3];
/* Scene camera; inferred owner in d3_camera.h. */

extern char io_TabKeyDown;

typedef struct {
	float x;
	float y;
	float z;
	float w;
} DragVector4;

extern DragVector4 g_773e04;

float* __stdcall D3DXMatrixTranspose(float*, const float*);
/* removed dup: void d3_SetObjectRotation(char*, float*); */
/* removed dup: void d3_SetNodePosition(char*, float*); */

__inline static void v3add(DragVector4* o, DragVector4* a, DragVector4* c)
{
	o->x = a->x + c->x;
	o->y = a->y + c->y;
	o->z = a->z + c->z;
}

__inline static float v3len(DragVector4* a)
{
	return (float) sqrt(a->z * a->z + a->y * a->y + a->x * a->x);
}

/* ADDRESS: GOLDTL 0x0052b230 */
int d3_UpdateMouseDragCamera(void)
{
	float m[16];
	float d[4];
	float b[4];
	DragVector4 v;
	double sc;
	float y;
	float len;
	short my;
	short mx;
	char* p;
	int i;
	int r;

	r = 0;
	my = io_PolledCursorY;
	mx = *(short*) io_PolledCursorState;
	if (io_MiddleButtonHeld != 0 && d3_CameraDragActive == 0) {
		d3_CameraDragLastX = mx;
		d3_CameraDragActive = 1;
		d3_CameraDragLastY = my;
	}
	if (io_LeftButtonHeld != 0) {
		p = d3_ActiveCamera;
		if (p != 0 && io_MiddleButtonHeld != 0) {
			if (io_TabKeyDown != 0) {
				d[0] = (float) ((int) my - d3_CameraDragLastY) * 0.0025f + *(float*) (p + 0x84);
				*(float*) d3_MouseDragRotation = d[0];
				sc = (double) *(float*) (p + 0x88);
				*(float*) ((char*) d3_MouseDragRotation + 0x4) = (float) sc;
				sc = (double) *(float*) (p + 0x8c);
				*(float*) ((char*) d3_MouseDragRotation + 0x8) = (float) sc;
				*(float*) d3_MouseDragRotation = fmod(*(float*) d3_MouseDragRotation, 6.2831854820251465);
			}
			else {
				d[0] = (float) (double) *(float*) (p + 0x84);
				i = (int) mx - d3_CameraDragLastX;
				*(float*) d3_MouseDragRotation = d[0];
				*(float*) ((char*) d3_MouseDragRotation + 0x4) = *(float*) (p + 0x88) - (float) i * 0.0025f;
				sc = (double) *(float*) (p + 0x8c);
				*(float*) ((char*) d3_MouseDragRotation + 0x8) = (float) sc;
				*(float*) ((char*) d3_MouseDragRotation + 0x4) =
					fmod(*(float*) ((char*) d3_MouseDragRotation + 0x4), 6.2831854820251465);
			}
			d3_SetObjectRotation(p, (float*) d3_MouseDragRotation);
			p = d3_ActiveCamera;
			if (main_FrameLoopDepth == main_BaseFrameLoopDepth &&
				(*(int*) &d2_VisitedBuilding == 0 || *(int*) &d2_InteriorBuilding != 0)) {
				*(int*) &d3_CameraTargetRotation[0] = *(int*) (p + 0x84);
				*(int*) &d3_CameraTargetRotY = *(int*) (p + 0x88);
				*(int*) &d3_CameraTargetRotZ = *(int*) (p + 0x8c);
				*(int*) &d3_SavedCameraPos = *(int*) (p + 0x4c);
				*(int*) &d3_SavedCameraPosY = *(int*) (p + 0x50);
				*(int*) &d3_SavedCameraPosZ = *(int*) (p + 0x54);
			}
			d3_CameraDragLastX = *(short*) io_PolledCursorState;
			d3_CameraDragLastY = io_PolledCursorY;
			r = 1;
		}
	}
	else {
		p = d3_ActiveCamera;
	}
	if (io_MiddleButtonHeld == 0 && d3_CameraDragActive != 0) {
		d3_CameraDragActive = 0;
		return 0;
	}
	if (p != 0 && io_MiddleButtonHeld != 0 && io_LeftButtonHeld == 0) {
		p += 0x18c;
		D3DXMatrixTranspose(m, (float*) p);
		sc = (double) ((int) *(short*) io_PolledCursorState - d3_CameraDragLastX);
		d[0] = (float) sc;
		d[1] = (float) sc * 0.0f;
		d[2] = (float) sc * 0.0f;
		v.x = m[8] * d[2] + m[4] * d[1] + m[0] * d[0];
		v.y = m[9] * d[2] + m[5] * d[1] + m[1] * d[0];
		v.z = m[10] * d[2] + m[6] * d[1] + m[2] * d[0];
		if (io_TabKeyDown != 0) {
			sc = ((double) (d3_CameraDragLastY - (int) io_PolledCursorY) * 2.5);
			b[0] = ((double) sc * 0.0);
			b[1] = (float) sc;
			b[2] = ((double) sc * 0.0);
			v3add(&v, (DragVector4*) b, &v);
			v.x = v.x + *(float*) (d3_ActiveCamera + 0x4c);
			v.y = v.y + *(float*) (d3_ActiveCamera + 0x50);
			v.z = v.z + *(float*) (d3_ActiveCamera + 0x54);
		}
		else {
			y = ((double) ((int) io_PolledCursorY - d3_CameraDragLastY) * 2.5);
			d[0] = ((double) y * 0.0);
			d[1] = ((double) y * 0.0);
			d[2] = ((double) y * -1.0);
			b[0] = m[0] * d[0] + m[4] * d[1] + m[8] * d[2];
			b[1] = m[1] * d[0] + m[5] * d[1] + m[9] * d[2];
			b[2] = m[2] * d[0] + m[6] * d[1] + m[10] * d[2];
			y = v3len((DragVector4*) b);
			v3add(&v, (DragVector4*) b, &v);
			v.y = 0.0f;
			len = (float) sqrt((v.z * v.z + v.x * v.x));
			v.x *= y / len;
			v.y *= y / len;
			v.z *= y / len;
			v.x = v.x + *(float*) (d3_ActiveCamera + 0x4c);
			v.y = v.y + *(float*) (d3_ActiveCamera + 0x50);
			v.z = v.z + *(float*) (d3_ActiveCamera + 0x54);
			v.y = *(float*) (d3_ActiveCamera + 0x50);
		}
		r = CompareVector3WithinTolerance((float*) &g_773e04, (float*) &v, 0.1f);
		if (r == 0) {
			d3_SetNodePosition(d3_ActiveCamera, (float*) &v);
			if (main_FrameLoopDepth == main_BaseFrameLoopDepth &&
				(*(int*) &d2_VisitedBuilding == 0 || *(int*) &d2_InteriorBuilding != 0)) {
				p = d3_ActiveCamera;
				*(int*) &d3_CameraTargetRotation[0] = *(int*) (p + 0x84);
				*(int*) &d3_CameraTargetRotY = *(int*) (p + 0x88);
				*(int*) &d3_CameraTargetRotZ = *(int*) (p + 0x8c);
				*(int*) &d3_SavedCameraPos = *(int*) (p + 0x4c);
				*(int*) &d3_SavedCameraPosY = *(int*) (p + 0x50);
				*(int*) &d3_SavedCameraPosZ = *(int*) (p + 0x54);
			}
		}
		g_773e04 = v;
		d3_CameraDragLastX = *(short*) io_PolledCursorState;
		d3_CameraDragLastY = io_PolledCursorY;
		r = 1;
	}
	return r;
}
#endif

/* --- d3_PanCameraFromInput.c --- */
extern const float d3_UnitAxisVectors[3];
/* removed dup: extern unsigned short d2_CursorStateId; */
extern short io_ActiveCursorX;
/* removed conflicting: extern int d2_InteriorBuilding; */
/* removed conflicting: extern int d2_VisitedBuilding; */
extern volatile int gm_GameTicks;
extern int io_MouseLeftBound;
extern int d3_ActiveScene;
extern char io_DownKeyDown;
extern char io_RightKeyDown;
extern char io_LeftKeyDown;
extern char io_UpKeyDown;

#if defined(REBREW_GOLD)
void d3_TransposeMatrix4x4(int* src, int* dst);
#define TRANSPOSE_MATRIX(out, in) d3_TransposeMatrix4x4((int*) (in), (int*) (out))
#else
float* __stdcall D3DXMatrixTranspose(float* out, const float* in);
#undef TRANSPOSE_MATRIX
#define TRANSPOSE_MATRIX D3DXMatrixTranspose
#endif
/* removed dup: void d3_SetNodePosition(char* p, int* v); */

extern int d3_CameraPanLastTick;
extern float d3_CameraPanVelY;
extern float d3_CameraPanVelX;
extern float d3_LastCameraPos[3];
extern float d3_LastCameraPanVelX;
extern float d3_LastCameraPanVelY;
/* ADDRESS: GOLDTL 0x0052b720 */
/* ADDRESS: GOLDDETL 0x00514440 */
/* ADDRESS: GOLD 0x005263e0 */
/* ADDRESS: GOLDDE 0x005263a0 */
int d3_PanCameraFromInput(void)
{
	unsigned short mode;
	short pos;
	int ret;
	int skipx;
	int skipy;
	float f;
	float step;
	float v[4];
	float q[4];
	float d[4];
	float mat[16];

	mode = d2_CursorStateId;
	skipx = 0;
	skipy = 0;
	ret = 0;
	if (mode >= 1 && mode <= 8) {
		d2_CursorStateId = 0;
	}
	if (d3_ActiveCameraAnimation != 0 || d3_CameraAnimating != 0) {
		return 0;
	}
	if (d3_CameraPanLastTick != 0) {
		f = (double) (unsigned int) (gm_GameTicks - d3_CameraPanLastTick) * 0.4;
	}
	else {
		f = 1.0f;
	}
	f = (f < 4.0) ? f : 4.0;
	pos = io_ActiveCursorX;
	d3_CameraPanLastTick = gm_GameTicks;
	step = 5.0 * f;
	if ((io_ActiveCursorY == io_MouseTopBound && pos < io_MouseLeftBound + 0x40) ||
		(io_ActiveCursorY < io_MouseTopBound + 0x40 && pos == io_MouseLeftBound)) {
		if (d3_CameraPanVelY == 0.0f) {
			d3_CameraPanVelY = 10.0f;
		}
		if (d3_CameraPanVelY < 50.0) {
			d3_CameraPanVelY = d3_CameraPanVelY + step;
		}
		if (d3_CameraPanVelX == 0.0f) {
			d3_CameraPanVelX = -10.0f;
		}
		if (d3_CameraPanVelX > -50.0) {
			d3_CameraPanVelX = d3_CameraPanVelX - step;
		}
		d2_CursorStateId = 5;
		goto done;
	}
	if ((io_ActiveCursorY == io_MouseTopBound && pos > io_MouseRightBound - 0x40) ||
		(io_ActiveCursorY < io_MouseTopBound + 0x40 && pos == io_MouseRightBound)) {
		if (d3_CameraPanVelY == 0.0f) {
			d3_CameraPanVelY = 10.0f;
		}
		if (d3_CameraPanVelY < 50.0) {
			d3_CameraPanVelY = d3_CameraPanVelY + step;
		}
		if (d3_CameraPanVelX == 0.0f) {
			d3_CameraPanVelX = 10.0f;
		}
		if (d3_CameraPanVelX < 50.0) {
			d3_CameraPanVelX = d3_CameraPanVelX + step;
		}
		d2_CursorStateId = 6;
		goto done;
	}
	if ((io_ActiveCursorY == io_MouseBottomBound && pos > io_MouseRightBound - 0x40) ||
		(io_ActiveCursorY > io_MouseBottomBound - 0x40 && pos == io_MouseRightBound)) {
		if (d3_CameraPanVelY == 0.0f) {
			d3_CameraPanVelY = -10.0f;
		}
		if (d3_CameraPanVelY > -50.0) {
			d3_CameraPanVelY = d3_CameraPanVelY - step;
		}
		if (d3_CameraPanVelX == 0.0f) {
			d3_CameraPanVelX = 10.0f;
		}
		if (d3_CameraPanVelX < 50.0) {
			d3_CameraPanVelX = d3_CameraPanVelX + step;
		}
		d2_CursorStateId = 8;
		goto done;
	}
	if ((io_ActiveCursorY == io_MouseBottomBound && pos < io_MouseLeftBound + 0x40) ||
		(io_ActiveCursorY > io_MouseBottomBound - 0x40 && pos == io_MouseLeftBound)) {
		if (d3_CameraPanVelY == 0.0f) {
			d3_CameraPanVelY = -10.0f;
		}
		if (d3_CameraPanVelY > -50.0) {
			d3_CameraPanVelY = d3_CameraPanVelY - step;
		}
		if (d3_CameraPanVelX == 0.0f) {
			d3_CameraPanVelX = -10.0f;
		}
		if (d3_CameraPanVelX > -50.0) {
			d3_CameraPanVelX = d3_CameraPanVelX - step;
		}
		d2_CursorStateId = 7;
		goto done;
	}
	if (pos != io_MouseLeftBound && !io_LeftKeyDown) {
		if (pos != io_MouseRightBound && !io_RightKeyDown) {
			if (io_ActiveCursorY != io_MouseBottomBound && !io_DownKeyDown) {
				if (io_ActiveCursorY == io_MouseTopBound || io_UpKeyDown) {
					if (d3_CameraPanVelY == 0.0f) {
						d3_CameraPanVelY = 10.0f;
					}
					if (d3_CameraPanVelY < 50.0) {
						d3_CameraPanVelY = d3_CameraPanVelY + step;
					}
					skipx = 1;
					d2_CursorStateId = 2;
				}
			}
			else {
				if (d3_CameraPanVelY == 0.0f) {
					d3_CameraPanVelY = -10.0f;
				}
				if (d3_CameraPanVelY > -50.0) {
					d3_CameraPanVelY = d3_CameraPanVelY - step;
				}
				skipx = 1;
				d2_CursorStateId = 1;
			}
		}
		else {
			if (d3_CameraPanVelX == 0.0f) {
				d3_CameraPanVelX = 10.0f;
			}
			if (d3_CameraPanVelX < 50.0) {
				d3_CameraPanVelX = d3_CameraPanVelX + step;
			}
			d2_CursorStateId = 3;
			skipy = 1;
		}
	}
	else {
		if (d3_CameraPanVelX == 0.0f) {
			d3_CameraPanVelX = -10.0f;
		}
		if (d3_CameraPanVelX > -50.0) {
			d3_CameraPanVelX = d3_CameraPanVelX - step;
		}
		d2_CursorStateId = 4;
		skipy = 1;
	}
	if (!skipy) {
		if (d3_CameraPanVelX > 0.0f) {
			d3_CameraPanVelX = d3_CameraPanVelX - step;
			if (d3_CameraPanVelX < 0.0f) {
				d3_CameraPanVelX = 0.0f;
			}
		}
		else if (d3_CameraPanVelX < 0.0f) {
			d3_CameraPanVelX = d3_CameraPanVelX + step;
			if (d3_CameraPanVelX > 0.0f) {
				d3_CameraPanVelX = 0.0f;
			}
		}
	}
	if (!skipx) {
		if (d3_CameraPanVelY > 0.0f) {
			d3_CameraPanVelY = d3_CameraPanVelY - step;
			if (d3_CameraPanVelY < 0.0f) {
				d3_CameraPanVelY = 0.0f;
			}
		}
		else if (d3_CameraPanVelY < 0.0f) {
			d3_CameraPanVelY = d3_CameraPanVelY + step;
			if (d3_CameraPanVelY > 0.0f) {
				d3_CameraPanVelY = 0.0f;
			}
		}
	}
done:
	if (d3_ActiveCamera == 0) {
		goto end;
	}
	if (d3_CameraPanVelX == 0.0f && d3_CameraPanVelY == 0.0f) {
		goto end;
	}
	if (d2_InteriorBuilding != 0) {
		f = f * 0.5;
	}
	else if (d2_VisitedBuilding != 0) {
		f = f * 0.25;
	}
	step = d3_CameraPanSpeedScale * f * (d3_CameraHeightFraction * 1.5 + 0.6f);
	TRANSPOSE_MATRIX(mat, (float*) ((char*) d3_ActiveCamera + 0x18c));
	d[0] = d3_CameraPanVelX * step * 1.1;
	d[1] = d3_CameraPanVelY * step * 1.1;
	q[0] = d3_UnitAxisVectors[0] * mat[0] + d3_UnitAxisVectors[1] * mat[4] + d3_UnitAxisVectors[2] * mat[8];
	q[2] = d3_UnitAxisVectors[0] * mat[2] + d3_UnitAxisVectors[1] * mat[6] + d3_UnitAxisVectors[2] * mat[10];
	q[1] = 0.0f;
	if ((float) sqrt((q[0] * q[0] + q[2] * q[2])) < 0.1f) {
		v[0] = d[0];
		v[1] = d[1];
		v[2] = 0.0f;
		q[0] = mat[0] * v[0] + mat[4] * v[1] + mat[8] * v[2];
		q[2] = mat[2] * v[0] + mat[6] * v[1] + mat[10] * v[2];
	}
	else {
		step = -d3_WrapYawDelta((int) d3_UnitAxisVectors, (int) &q[0]);
		v[0] = d[0];
		v[1] = 0.0f;
		v[2] = d[1];
		q[0] = d[0] * cos(step) + d[1] * sin(step);
		q[2] = d[1] * cos(step) - d[0] * sin(step);
	}
	q[1] = 0.0f;
	v[0] = *(float*) ((char*) d3_ActiveCamera + 0x4c) + q[0];
	v[1] = *(float*) ((char*) d3_ActiveCamera + 0x50);
	v[2] = *(float*) ((char*) d3_ActiveCamera + 0x54) + q[2];
	if (CompareVector3WithinTolerance(d3_LastCameraPos, v, 0.1f) == 0) {
		char* obj;
		float t;
		float u;
		int n;

		obj = *(char**) ((char*) d3_ActiveScene + 0xb0);
		if (obj != 0) {
			t = *(float*) obj + *(float*) (obj + 0x10) * 20.0f;
			if (v[0] < t) {
				v[0] = t;
			}
			else {
				n = *(int*) (obj + 0x20) - 20;
				t = *(float*) obj + (float) n * *(float*) (obj + 0x10);
				if (v[0] > t) {
					v[0] = t;
				}
			}
			t = *(float*) (obj + 8) + *(float*) (obj + 0x18) * 20.0f;
			n = *(int*) (obj + 0x20) - 20;
			u = *(float*) (obj + 8) + (float) n * *(float*) (obj + 0x18);
			if (!(v[2] > u)) {
				v[2] = u;
			}
			if (!(v[2] < t)) {
				v[2] = t;
			}
		}
		d3_SetNodePosition((char*) d3_ActiveCamera, (int*) v);
		ret = 1;
	}
	d3_LastCameraPos[0] = q[0];
	d3_LastCameraPos[1] = q[1];
	d3_LastCameraPos[2] = q[2];
end:
	d3_LastCameraPanVelX = d3_CameraPanVelX;
	d3_LastCameraPanVelY = d3_CameraPanVelY;
	return ret;
}

/* --- d3_UpdateCameraFromMouse.c --- */

/* SIZE 0xc */
typedef struct {
	float x;
	float y;
	float z;
} H48_Vec3;

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} H48_Vec4;

/* SIZE 0x90 */
typedef struct D3_CAMERA_VIEW {
	char pad0[0x4c];
	H48_Vec3 position;
	char pad58[0x84 - 0x58];
	H48_Vec3 rotation;
	char pad90[0x18c - 0x90];
	float transformMatrix[16];
} D3_CAMERA_VIEW;

/* SIZE 0x21c */
typedef struct {
	char pad0[0x21c];
} Entity;

extern int d3_CameraAnimating;
extern int io_MiddleButtonHeld;
extern int d3_CamPanDragActive;
extern short io_ActiveCursorX;
extern short io_ActiveCursorY;
extern int io_MouseLeftBound;
extern int d3_CamDragRestoreCursorX;
extern int d3_CamDragLastMouseX;
extern int d3_CamDragRestoreCursorY;
extern int d3_CamDragLastMouseY;
extern int d3_CamDragSavedMouseRight;
extern int d3_CamDragSavedMouseBottom;
extern int d3_CamDragSavedMouseLeft;
extern int d3_CamDragSavedMouseTop;
extern char* d3_ActiveCamera;
/* removed conflicting: extern short (*(short*) &io_PolledCursorState); */
extern short io_PolledCursorY;
extern int io_LeftButtonHeld;
extern int io_MouseWheelUp;
extern int io_MouseWheelDown;
extern int d3_CamOrbitDragActive;
extern int d3_CamMovedThisFrame;
extern int d3_CamOrbitAnchorX;
extern int d3_CamOrbitAnchorY;
/* removed dup: extern int io_OptScrollSpeed; */
extern float d3_CameraHeightFraction;
extern float d3_CamOrbitStartHeightFrac;
extern float d3_CameraPitchFraction;
extern float d3_CamOrbitBaseY;
extern float d3_CamOrbitStartPitchFrac;
extern float d3_CamOrbitStartYaw;
/* removed conflicting extern float d3_UnitAxisVectors[3]; */
static const double dbl_2_div_33 = 2.0 / 33.0;
static const float flt_0_0035 = 0.0035f;
static const float flt_0_0015 = 0.0015f;
static const float flt_neg_2000_div_3 = -2000.0f / 3.0f;
extern int d3_ActiveScene;
extern unsigned short gm_LocalPlayerSlot;
extern float d3_CamLastTrackedPosX;
extern float d3_CamLastTrackedPosY;
extern float d3_CamLastTrackedPosZ;

void io_SetMouseCursorPos(int, int);
int CompareVector3WithinTolerance(float*, float*, float);
/* removed dup: void d3_SetNodePosition(void*, void*); */
/* removed dup: void d3_SetObjectRotation(void*, void*); */
/* removed conflicting char* gm_GetEntityTableEntry(void*); */
void d3_SetCameraHeightFraction(float);
#if defined(REBREW_GOLD)
void d3_TransposeMatrix4x4(int* src, int* dst);
#undef TRANSPOSE_MATRIX
#define TRANSPOSE_MATRIX(out, in) d3_TransposeMatrix4x4((int*) (in), (int*) (out))
#else
float* __stdcall D3DXMatrixTranspose(float*, const float*);
#undef TRANSPOSE_MATRIX
#define TRANSPOSE_MATRIX D3DXMatrixTranspose
#endif
/* removed dup: float d3_WrapYawDelta(float*, float*); */

/* ADDRESS: GOLDTL 0x0052c060 */
/* ADDRESS: GOLDDETL 0x00514d80 */
/* ADDRESS: GOLDDE 0x00526cf0 */
int d3_UpdateCameraFromMouse(void)
{
	short s902;
	H48_Vec4 v;
	H48_Vec4 q;
	H48_Vec4 d;
	H48_Vec3 rotation;
	H48_Vec4 pos;
	float ang;
	int dt;
	float t2;
	int ret;
	float f;
	float t;
	int n;
	float transformMatrix[16];
	char* ent;
	D3_CAMERA_VIEW* cam;
	int x;
	int y;
	double sc;

	if (d3_CameraAnimating != 0) {
		return 0;
	}
	s902 = io_PolledCursorY;
	cam = (D3_CAMERA_VIEW*) d3_ActiveCamera;
	if (io_MiddleButtonHeld != 0) {
		if (d3_CamPanDragActive == 0) {
			d3_CamDragRestoreCursorX = io_ActiveCursorX;
			d3_CamDragRestoreCursorY = io_ActiveCursorY;
			d3_CamDragLastMouseX = io_ActiveCursorX;
			d3_CamDragLastMouseY = io_ActiveCursorY;
			d3_CamPanDragActive = 1;
			CursorOsBypass = 0;
			d3_CamDragSavedMouseRight = io_MouseRightBound;
			d3_CamDragSavedMouseBottom = io_MouseBottomBound;
			d3_CamDragSavedMouseLeft = io_MouseLeftBound;
			d3_CamDragSavedMouseTop = io_MouseTopBound;
			io_MouseRightBound = 0x7d00;
			io_MouseBottomBound = 0x7d00;
			io_MouseLeftBound = -0x7d00;
			io_MouseTopBound = -0x7d00;
		}
		if (io_LeftButtonHeld != 0 && d3_CamOrbitDragActive == 0) {
			d3_CamOrbitDragActive = 1;
			d3_CamOrbitAnchorX = (*(short*) &io_PolledCursorState);
			d3_CamOrbitAnchorY = s902;
			*(int*) &d3_CamOrbitStartHeightFrac = *(int*) &d3_CameraHeightFraction;
			d3_CamOrbitBaseY =
				cam->position.y -
				((d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CamOrbitStartHeightFrac + d3_CameraMinPitch);
			*(int*) &d3_CamOrbitStartPitchFrac = *(int*) &d3_CameraPitchFraction;
			io_MouseBottomBound = d3_CamOrbitAnchorY - (int) ((1.0 - d3_CamOrbitStartPitchFrac) * flt_neg_2000_div_3);
			io_MouseTopBound = d3_CamOrbitAnchorY - (int) ((0.0 - d3_CamOrbitStartPitchFrac) * flt_neg_2000_div_3);
			d3_CamOrbitStartYaw = cam->rotation.y;
		}
	}
	if (io_LeftButtonHeld == 0 || io_MiddleButtonHeld == 0) {
		if (d3_CamOrbitDragActive != 0) {
			d3_CamOrbitDragActive = 0;
			d3_CamOrbitStartHeightFrac = d3_CamOrbitStartHeightFrac + (s902 - d3_CamOrbitAnchorY) * 0.004;
			d3_CamDragLastMouseX = (*(short*) &io_PolledCursorState);
			d3_CamDragLastMouseY = s902;
			io_MouseRightBound = 0x7d00;
			io_MouseBottomBound = 0x7d00;
			io_MouseLeftBound = -0x7d00;
			io_MouseTopBound = -0x7d00;
		}
		if (io_MiddleButtonHeld == 0 && d3_CamPanDragActive != 0) {
			io_MouseRightBound = d3_CamDragSavedMouseRight;
			io_MouseBottomBound = d3_CamDragSavedMouseBottom;
			io_MouseLeftBound = d3_CamDragSavedMouseLeft;
			io_MouseTopBound = d3_CamDragSavedMouseTop;
			CursorOsBypass = 1;
			d3_CamPanDragActive = 0;
			io_SetMouseCursorPos(d3_CamDragRestoreCursorX, d3_CamDragRestoreCursorY);
			d3_CamDragRestoreCursorX = 0;
			d3_CamDragRestoreCursorY = 0;
			d3_CamOrbitDragActive = 0;
			return 0;
		}
	}

	if (cam == 0) {
		goto tail;
	}
	if (io_MiddleButtonHeld == 0) {
		goto afterFirst;
	}
	if (io_LeftButtonHeld == 0) {
		goto afterFirst;
	}
	if (d3_CamOrbitDragActive == 0) {
		goto afterFirst;
	}
	n = d3_CamOrbitAnchorX;
	dt = io_MouseWheelDown - io_MouseWheelUp;
	f = (float) dt * 5.0f;
	f = f + s902;
	f = f - d3_CamOrbitAnchorY;
	f = f * flt_0_0015;
	t = d3_CamOrbitStartHeightFrac + f;
	d3_CameraHeightFraction = t;
	pos.x = cam->position.x;
	pos.y = cam->position.y;
	pos.z = cam->position.z;
	pos.y = (d3_CameraMaxHeight - d3_CameraMinHeight) * t + d3_CamOrbitBaseY;
	t2 = d3_CamOrbitStartPitchFrac + f;
	d3_CameraPitchFraction = t2;
	rotation.x = cam->rotation.x;
	rotation.y = cam->rotation.y;
	rotation.z = cam->rotation.z;
	t = (d3_CameraMaxPitch - d3_CameraMinPitch) * t2 + d3_CameraMinPitch;
	rotation.x = t;
	rotation.y = d3_CamOrbitStartYaw - ((int) (*(short*) &io_PolledCursorState) - n) * flt_0_0035;
	if (CompareVector3WithinTolerance((float*) &cam->position, (float*) &pos, 0.1f) == 0 ||
		CompareVector3WithinTolerance(
			(float*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation,
			(float*) &rotation,
			0.001f
		) == 0) {
		d3_SetNodePosition((void*) d3_ActiveCamera, &pos);
		d3_SetObjectRotation((void*) d3_ActiveCamera, &rotation);
		ent = (char*) gm_GetEntityTableEntry((void*) ((ENTITY_RECORD_VIEW*) &gm_EntitySlotTable + gm_LocalPlayerSlot));
		if (ent != 0) {
			*(float*) (ent + 0x88) = d3_CameraPitchFraction;
			*(int*) (ent + 0x8c) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.x;
			*(int*) (ent + 0x90) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.y;
			*(int*) (ent + 0x94) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.z;
			*(int*) (ent + 0x9c) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.x;
			*(int*) (ent + 0xa0) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.y;
			*(int*) (ent + 0xa4) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.z;
		}
	}
afterFirst:
	cam = (D3_CAMERA_VIEW*) d3_ActiveCamera;
	if (cam == 0) {
		goto tail;
	}
	if (d3_CamOrbitDragActive != 0) {
		goto predict;
	}
	dt = io_MouseWheelDown - io_MouseWheelUp;
	if (io_MouseWheelDown - io_MouseWheelUp == 0) {
		goto predict;
	}
	sc = d3_CameraHeightFraction = d3_CameraHeightFraction + (float) dt * 0.1f;
	sc = ((f = sc) > 1.0) ? 1.0 : sc;
	sc = ((f = sc) < 0.0) ? 0.0 : sc;
	d3_SetCameraHeightFraction(sc);
	ent = (char*) gm_GetEntityTableEntry((void*) ((ENTITY_RECORD_VIEW*) &gm_EntitySlotTable + gm_LocalPlayerSlot));
	if (ent != 0) {
		*(float*) (ent + 0x88) = d3_CameraPitchFraction;
		*(int*) (ent + 0x8c) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.x;
		*(int*) (ent + 0x90) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.y;
		*(int*) (ent + 0x94) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.z;
		*(int*) (ent + 0x9c) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.x;
		*(int*) (ent + 0xa0) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.y;
		*(int*) (ent + 0xa4) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.z;
	}
	cam = (D3_CAMERA_VIEW*) d3_ActiveCamera;
predict:
	if (cam == 0) {
		goto tail;
	}
	if (io_MiddleButtonHeld == 0) {
		goto tail;
	}
	if (io_LeftButtonHeld != 0) {
		goto tail;
	}
	TRANSPOSE_MATRIX(transformMatrix, cam->transformMatrix);
	sc = (float) (int) io_OptScrollSpeed * dbl_2_div_33;
	d.x = (float) ((int) (*(short*) &io_PolledCursorState) - d3_CamDragLastMouseX) * sc;
	d.y = (-((float) ((int) io_PolledCursorY - d3_CamDragLastMouseY))) * sc;
	q.x = d3_UnitAxisVectors[0] * transformMatrix[0] + d3_UnitAxisVectors[1] * transformMatrix[4] +
		  d3_UnitAxisVectors[2] * transformMatrix[8];
	q.z = d3_UnitAxisVectors[0] * transformMatrix[2] + d3_UnitAxisVectors[1] * transformMatrix[6] +
		  d3_UnitAxisVectors[2] * transformMatrix[10];
	q.y = 0.0f;
	if ((float) sqrt((q.x * q.x + q.z * q.z)) < 0.1f) {
		v.x = d.x;
		v.y = d.y;
		v.z = 0.0f;
		q.x = transformMatrix[0] * v.x + transformMatrix[4] * v.y + transformMatrix[8] * v.z;
		q.z = transformMatrix[2] * v.x + transformMatrix[6] * v.y + transformMatrix[10] * v.z;
	}
	else {
		ang = -d3_WrapYawDelta((int) d3_UnitAxisVectors, (int) &q.x);
		v.x = d.x;
		v.y = 0.0f;
		v.z = d.y;
		q.x = d.x * cos(ang) + d.y * sin(ang);
		q.z = d.y * cos(ang) - d.x * sin(ang);
	}
	q.y = 0.0f;
	v.x = ((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.x + q.x;
	v.y = ((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.y;
	v.z = ((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.z + q.z;
	if (CompareVector3WithinTolerance(&d3_CamLastTrackedPosX, (float*) &v, 0.1f) == 0) {
		ent = *(char**) ((char*) d3_ActiveScene + 0xb0);
		if (ent != 0) {
			t = *(float*) ent + *(float*) (ent + 0x10) * 20.0f;
			if (v.x < t) {
				v.x = t;
			}
			else {
				n = *(int*) (ent + 0x20) - 20;
				t = *(float*) ent + (float) n * *(float*) (ent + 0x10);
				if (v.x > t) {
					v.x = t;
				}
			}
			t = *(float*) (ent + 8) + *(float*) (ent + 0x18) * 20.0f;
			n = *(int*) (ent + 0x20) - 20;
			t2 = *(float*) (ent + 8) + (float) n * *(float*) (ent + 0x18);
			if (!(v.z > t2)) {
				v.z = t2;
			}
			if (!(v.z < t)) {
				v.z = t;
			}
		}
		d3_SetNodePosition((void*) d3_ActiveCamera, &v);
		ent = (char*) gm_GetEntityTableEntry((void*) ((ENTITY_RECORD_VIEW*) &gm_EntitySlotTable + gm_LocalPlayerSlot));
		if (ent != 0) {
			*(int*) (ent + 0x8c) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.x;
			*(int*) (ent + 0x90) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.y;
			*(int*) (ent + 0x94) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.z;
			*(int*) (ent + 0x9c) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.x;
			*(int*) (ent + 0xa0) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.y;
			*(int*) (ent + 0xa4) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.z;
		}
	}
	d3_CamLastTrackedPosX = v.x;
	d3_CamLastTrackedPosY = v.y;
	d3_CamLastTrackedPosZ = v.z;
	d3_CamDragLastMouseX = (*(short*) &io_PolledCursorState);
	d3_CamDragLastMouseY = io_PolledCursorY;
	d3_CamMovedThisFrame = 1;
tail:
	ret = d3_CamMovedThisFrame - io_MouseWheelUp + io_MouseWheelDown + d3_CamOrbitDragActive;
	return ret;
}

/* --- d3_UpdateCameraController.c --- */

/* SIZE 0x90 */
typedef struct {
	char pad0[0x4c];
	int x;
	int y;
	int z;
	char pad58[0x84 - 0x58];
	int rx;
	int ry;
	int rz;
} H49_View;

/* SIZE 0x21c */
typedef struct {
	char pad0[0x21c];
} H49_Rec;

extern int d2_SceneTooltipFormId;
extern char cut_CameraUpdateEnabled[4];
extern char io_TabKeyDown;
void io_SetMouseCursorPos(int a, int b);

extern short d2_GoldViewportWidth;
extern short d2_GoldScreenHeight;

/* ADDRESS: GOLDDETL 0x005156d0 */
/* ADDRESS: GOLD 0x00527680 */
/* ADDRESS: GOLDDE 0x00527640 */
int d3_UpdateCameraController(void)
{
	ENTITY_TABLE_ENTRY* p;

	if (((H49_View*) d3_ActiveCamera) != 0 && tb_TimerPaused == 0) {
		if (d3_SelectionBoxActive == 0 && d2_SceneTooltipFormId == -1) {
			if (io_MiddleButtonHeld == 0) {
				d3_CameraPanActive = d3_PanCameraFromInput();
			}
			if (!(main_LoopFlags & 0x8000)) {
				d3_UpdateCameraFromMouse();
			}
			if (cut_CameraUpdateEnabled[0] != 0 && io_TabKeyDown == 0) {
				d3_AdjustCameraHeight();
			}
			if (d3_CameraPanActive != 0 && main_FrameLoopDepth == main_BaseFrameLoopDepth &&
				(*(int*) &d2_VisitedBuilding) == 0 && (*(int*) &d2_InteriorBuilding) == 0) {
				p = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(
					(char*) (((H49_Rec*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]))
				);
				if (p != 0) {
					p->f_8c.s32 = ((H49_View*) d3_ActiveCamera)->x;
					p->f_90 = ((H49_View*) d3_ActiveCamera)->y;
					p->f_94.s32 = ((H49_View*) d3_ActiveCamera)->z;
					p->f_9c = ((H49_View*) d3_ActiveCamera)->rx;
					p->f_a0 = ((H49_View*) d3_ActiveCamera)->ry;
					p->f_a4 = ((H49_View*) d3_ActiveCamera)->rz;
					p->f_88.s32 = (*(int*) &d3_CameraPitchFraction);
				}
			}
			(*(int*) d3_CameraTargetRotation) = ((H49_View*) d3_ActiveCamera)->rx;
			(*(int*) &d3_CameraTargetRotY) = ((H49_View*) d3_ActiveCamera)->ry;
			(*(int*) &d3_CameraTargetRotZ) = ((H49_View*) d3_ActiveCamera)->rz;
			(*(int*) d3_SavedCameraPos) = ((H49_View*) d3_ActiveCamera)->x;
			(*(int*) &d3_SavedCameraPosY) = ((H49_View*) d3_ActiveCamera)->y;
			(*(int*) &d3_SavedCameraPosZ) = ((H49_View*) d3_ActiveCamera)->z;
		}
		return d3_CameraPanActive;
	}
	d3_CameraPanActive = 0;
	if (CursorOsBypass == 0) {
#if defined(REBREW_GOLD)
		int r;
		int cx;
		int b;
		r = d2_GoldViewportWidth;
		b = d2_GoldScreenHeight;
		io_MouseLeftBound = 0;
		io_MouseTopBound = 0;
		io_MouseRightBound = r - 8;
		io_MouseBottomBound = b;
		CursorOsBypass = 1;
		cx = io_CursorXGold;
		io_SetMouseCursorPos(cx, cx);
#else
		io_MouseLeftBound = 0;
		io_MouseTopBound = 0;
		io_MouseRightBound = d2_ViewportWidth - 8;
		io_MouseBottomBound = d2_ScreenHeight;
		CursorOsBypass = 1;
		io_SetMouseCursorPos(io_ActiveCursorX, io_ActiveCursorX);
#endif
	}
	return 0;
}

/* --- d3_FocusCameraOnEntity.c --- */

#define MAXV(a, b) ((a) > (b) ? (a) : (b))
#define MINV(a, b) ((b) < (a) ? (b) : (a))

/* removed conflicting extern float d3_UnitAxisVectors[3]; */
extern char* d2_SelectedBuilding;

typedef struct {
	char pad0[0x8c];
	float pos[3];
	int pad98;
	float rot[3];
} H50_Save;

typedef struct {
	char pad0[0x21c];
} H50_House;

#pragma pack(push, 1)
typedef struct {
	char pad0[0x61];
	char* obj;
} H50_Ent;
#pragma pack(pop)

float* __stdcall D3DXMatrixTranspose(float* out, const float* in);
/* removed conflicting: void d3_TransformPoint(char* e, char* pos, float* out); */
void d3_FreeObjectAnimation(char* cam);
/* removed dup: void d3_AnimateObjectTransform(char* cam, float* a, float* b, int d, int e); */

/* ADDRESS: GOLDTL 0x0052cbb0 */
/* ADDRESS: GOLDDETL 0x005158d0 */
/* ADDRESS: GOLDDE 0x00527840 */
void d3_FocusCameraOnEntity(H50_Ent* entity)
{
	float n;
	float q[4];
	float rot[3];
	float lo;
	float hi;
	float off[4];
	float p[4];
	float m[16];
	float d[4];
	float h;
	float dx;
	float dz;
	float dy;
	float len;
	float a;
	float b;
	float c;
	char* obj;
	char* cam;
	H50_Save* save;

	obj = entity->obj;
	d3_GetObjectVerticalBounds(obj, &lo, &hi);
#if defined(REBREW_GOLD)
	d3_TransposeMatrix4x4((int*) (d3_ActiveCamera + 0x18c), (int*) m);
#else
	D3DXMatrixTranspose(m, (float*) (d3_ActiveCamera + 0x18c));
#endif
	a = d3_UnitAxisVectors[0] * -600.0f;
	b = d3_UnitAxisVectors[1] * -600.0f;
	c = d3_UnitAxisVectors[2] * -600.0f;
	off[0] = m[8] * c + m[4] * b + m[0] * a;
	off[1] = m[9] * c + m[5] * b + m[1] * a;
	off[2] = m[10] * c + m[6] * b + m[2] * a;
	d3_TransformPoint(obj, obj + 0x4c, p);
	q[0] = p[0] + off[0];
	q[1] = p[1] + off[1];
	q[2] = p[2] + off[2];
	h = d3_SampleAverageTerrainHeight(q);
	q[1] = ((d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CameraHeightFraction + d3_CameraMinHeight) + h;
	d[1] = q[1] - p[1];
	d3_GetObjectVerticalBounds(obj, &lo, &hi);
	n = off[1] / ((hi - lo) * 0.5f + d[1]);
	q[0] = (q[0] - (n * off[0] - off[0] * 1.8));
	q[2] = (q[2] - (n * off[2] - off[2] * 1.8));
	cam = d3_ActiveCamera;
	*(int*) &rot[0] = *(int*) (cam + 0x84);
	*(int*) &rot[1] = *(int*) (cam + 0x88);
	*(int*) &rot[2] = *(int*) (cam + 0x8c);
	d3_FreeObjectAnimation(cam);
	d3_ActiveCameraAnimation = 0;
	d3_CameraAnimating = 0;
	h = d3_SampleAverageTerrainHeight(q);
	q[1] = ((d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CameraHeightFraction + d3_CameraMinHeight) + h;
	cam = d3_ActiveCamera;
	dx = q[0] - *(float*) (cam + 0x4c);
	dy = q[1] - *(float*) (cam + 0x50);
	dz = q[2] - *(float*) (cam + 0x54);
	n = d3_CameraAnimDuration;
	len = (float) sqrt(dz * dz + dy * dy + dx * dx) * n * 0.0005f;
	d3_AnimateObjectTransform(
		cam,
		(int*) q,
		(int*) rot,
		(int) MINV(MAXV(n, len), (float) (d3_CameraAnimDuration * 3)),
		0x68
	);
	d3_CameraTargetRotation[0] = rot[0];
	d3_CameraTargetRotation[1] = rot[1];
	d3_CameraTargetRotation[2] = rot[2];
	d3_SavedCameraPos[0] = q[0];
	d3_SavedCameraPos[1] = q[1];
	d3_SavedCameraPos[2] = q[2];
	save = (H50_Save*) gm_GetEntityTableEntry(
		(char*) (((H50_House*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]))
	);
	if (save != 0) {
		*(int*) &save->pos[0] = *(int*) &q[0];
		*(int*) &save->pos[1] = *(int*) &q[1];
		*(int*) &save->pos[2] = *(int*) &q[2];
		*(int*) &save->rot[0] = *(int*) &rot[0];
		*(int*) &save->rot[1] = *(int*) &rot[1];
		*(int*) &save->rot[2] = *(int*) &rot[2];
	}
	d2_SelectedBuilding = (char*) entity;
	d3_FocusedEntityObject = entity->obj;
}

/* --- d3_SnapCameraToEntity.c --- */

/* SIZE 0xc */
typedef struct {
	float x;
	float y;
	float z;
} H51_Vec3;

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} H51_Vec4;

typedef struct H51_View {
	char pad0[0x4c];
	H51_Vec3 pos;
	char pad58[0x84 - 0x58];
	H51_Vec3 rot;
	char pad90[0x18c - 0x90];
	float mat[16];
} H51_View;

typedef struct H51_Save {
	char pad0[0x8c];
	H51_Vec3 pos;
	int pad98;
	H51_Vec3 rot;
} H51_Save;

#pragma pack(push, 1)
typedef struct H51_Ent {
	char pad0[0x61];
	char* obj;
} H51_Ent;
#pragma pack(pop)

typedef struct H51_House {
	char pad0[0x21c];
} H51_House;
/* SIZE 0x21c */

/* removed conflicting extern float d3_UnitAxisVectors[3]; */
extern char* d2_SelectedBuilding;

#ifdef REBREW_GOLD
#else
/* removed dup: float* __stdcall D3DXMatrixTranspose(float* out, float* in); */
#endif
/* removed dup: void d3_TransformPoint(char* src, char* pos, H51_Vec3* out); */
/* removed dup: void d3_FreeObjectAnimation(H51_View* v); */
void d3_SetNodePosition(void*, void*);
void d3_SetObjectRotation(void*, void*);

/* ADDRESS: GOLDDETL 0x00515c40 */
/* ADDRESS: GOLDDE 0x00527bb0 */
void d3_SnapCameraToEntity(H51_Ent* entity)
{
	H51_Vec4 q;
	H51_Vec3 rot;
	float lo;
	float hi;
	H51_Vec4 off;
	H51_Vec4 p;
	float m[16];
	H51_Vec4 d;
	float r;
	float h;
	float h2;
	float a;
	float b;
	float c;
	char* obj;
	H51_Save* s;

	obj = entity->obj;
	d3_GetObjectVerticalBounds(obj, &lo, &hi);
#ifdef REBREW_GOLD
	d3_TransposeMatrix4x4((int*) ((H51_View*) d3_ActiveCamera)->mat, (int*) m);
#else
	D3DXMatrixTranspose(m, ((H51_View*) d3_ActiveCamera)->mat);
#endif
	a = d3_UnitAxisVectors[0] * -600.0f;
	b = d3_UnitAxisVectors[1] * -600.0f;
	c = d3_UnitAxisVectors[2] * -600.0f;
	off.x = a * m[0] + b * m[4] + c * m[8];
	off.y = a * m[1] + b * m[5] + c * m[9];
	off.z = a * m[2] + b * m[6] + c * m[10];
	d3_TransformPoint(obj, obj + 0x4c, (float*) &p);
	q.x = p.x + off.x;
	q.y = p.y + off.y;
	q.z = p.z + off.z;
	h = d3_SampleAverageTerrainHeight((float*) &q);
	q.y = ((d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CameraHeightFraction + d3_CameraMinHeight) + h;
	d.y = q.y - p.y;
	d3_GetObjectVerticalBounds(obj, &lo, &hi);
	r = off.y / ((hi - lo) * 0.5f + d.y);
	q.x = (q.x - (r * off.x - off.x * 1.8));
	q.z = (q.z - (r * off.z - off.z * 1.8));
	*(int*) &rot.x = *(int*) &((H51_View*) d3_ActiveCamera)->rot.x;
	*(int*) &rot.y = *(int*) &((H51_View*) d3_ActiveCamera)->rot.y;
	*(int*) &rot.z = *(int*) &((H51_View*) d3_ActiveCamera)->rot.z;
	d3_FreeObjectAnimation((char*) d3_ActiveCamera);
	d3_ActiveCameraAnimation = 0;
	d3_CameraAnimating = 0;
	h2 = d3_SampleAverageTerrainHeight((float*) &q);
	q.y = ((d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CameraHeightFraction + d3_CameraMinHeight) + h2;
	d3_CameraTargetRotation[0] = rot.x;
	d3_CameraTargetRotation[1] = rot.y;
	d3_CameraTargetRotation[2] = rot.z;
	d3_SavedCameraPos[0] = q.x;
	d3_SavedCameraPos[1] = q.y;
	d3_SavedCameraPos[2] = q.z;
	d3_SetNodePosition((H51_View*) d3_ActiveCamera, (H51_Vec3*) &q);
	d3_SetObjectRotation((H51_View*) d3_ActiveCamera, &rot);
	s = (H51_Save*) gm_GetEntityTableEntry(
		(char*) (((H51_House*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]))
	);
	if (s != 0) {
		*(int*) &s->pos.x = *(int*) &q.x;
		*(int*) &s->pos.y = *(int*) &q.y;
		*(int*) &s->pos.z = *(int*) &q.z;
		*(int*) &s->rot.x = *(int*) &rot.x;
		*(int*) &s->rot.y = *(int*) &rot.y;
		*(int*) &s->rot.z = *(int*) &rot.z;
	}
	d2_SelectedBuilding = (char*) entity;
	d3_FocusedEntityObject = entity->obj;
}

/* --- d3_EmitOrientedNodeEffect.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern const float d3_UnitAxisVectors[3];
extern void d3_TransformPoint(char*, char*, float*);
/* removed conflicting: extern void d3_AnimateObjectTransform(int, float*, float*, int, int); */
extern float flt_0_0;
extern char* d3_ActiveCamera;

/* Emit one oriented effect for a node. d3_TransformPoint resolves the node's anchor offset, which
 * is shifted by 600 units of the anchor span plus the 900 unit height offset. Two arccosines derive
 * the heading/pitch pair from the horizontal delta; arguments outside [-1,1] clamp to the domain
 * edge and the sign of the delta selects the branch. */
/* ADDRESS: GOLDTL 0x0052d1f0 */
void d3_EmitOrientedNodeEffect(char* effectNode)
{
	float base[4];
	float level[4];
	float pos[4];
	float dir[4];
	float angles[3];
	float dot;
	float s[4];

	d3_TransformPoint(effectNode, effectNode + 0x4c, base);
	level[0] = 0.0f;
	level[1] = 0.0f;
	level[2] = -1.0f;
	s[0] = (((D3_OBJECT_VIEW_TL*) effectNode)->transformYX + ((D3_OBJECT_VIEW_TL*) effectNode)->transformXX) * flt_0_0 +
		   ((D3_OBJECT_VIEW_TL*) effectNode)->transformZX * level[2];
	angles[0] = 0.0f;
	angles[1] = 0.0f;
	angles[2] = 0.0f;
	dir[1] = 0.0f;
	s[1] = (((D3_OBJECT_VIEW_TL*) effectNode)->transformYY + ((D3_OBJECT_VIEW_TL*) effectNode)->transformXY) * flt_0_0 +
		   ((D3_OBJECT_VIEW_TL*) effectNode)->transformZY * level[2];
	s[2] = (((D3_OBJECT_VIEW_TL*) effectNode)->transformYZ + ((D3_OBJECT_VIEW_TL*) effectNode)->transformXZ) * flt_0_0 +
		   ((D3_OBJECT_VIEW_TL*) effectNode)->transformZZ * level[2];
	s[0] *= 600.0f;
	s[1] *= 600.0f;
	s[2] *= 600.0f;
	pos[0] = base[0] + s[0];
	pos[1] = base[1] + s[1];
	pos[2] = base[2] + s[2];
	pos[1] = pos[1] + 900.0f;
	dir[0] = base[0] - pos[0];
	dir[2] = base[2] - pos[2];
	d3_NormalizeVector(dir);
	dot = (d3_UnitAxisVectors[2] * dir[2] + d3_UnitAxisVectors[1] * dir[1]) + d3_UnitAxisVectors[0] * dir[0];
	angles[1] = acos(__min(__max(-1.0, dot), 1.0));
	if (dir[0] > 0.0) {
		angles[1] = -angles[1];
	}
	dir[0] = base[0] - pos[0];
	dir[1] = base[1] - pos[1];
	dir[2] = base[2] - pos[2];
	level[0] = base[0] - pos[0];
	level[1] = 0.0f;
	level[2] = base[2] - pos[2];
	d3_NormalizeVector(dir);
	d3_NormalizeVector(level);
	dot = (dir[2] * level[2] + dir[1] * level[1]) + dir[0] * level[0];
	angles[0] = acos(__min(__max(-1.0, dot), 1.0));
	if (dir[1] < 0.0) {
		angles[0] = -angles[0];
	}
	pos[1] = pos[1] + 700.0f;
	d3_AnimateObjectTransform(d3_ActiveCamera, pos, angles, d3_CameraAnimDuration, 0x28);
}
#endif

/* --- d3_AnimateCameraToObject.c --- */

#undef MAXV
#define MAXV(a, b) ((a) > (b) ? (a) : (b))
#undef MINV
#define MINV(a, b) ((b) < (a) ? (b) : (a))

/* removed conflicting extern float d3_UnitAxisVectors[3]; */

float* __stdcall D3DXMatrixTranspose(float*, const float*);
/* removed conflicting: void d3_TransformPoint(char*, void*, float*); */
/* removed conflicting: void d3_FreeObjectAnimation(void* cam); */
void d3_AnimateObjectTransform(char* cam, void* a, void* b, int d, int e);

/* ADDRESS: GOLDDETL 0x00515f10 */
/* ADDRESS: GOLDDE 0x00527e90 */
void d3_AnimateCameraToObject(char* entity)
{
	float lo;
	float hi;
	float w[4];
	float r[4];
	float t[3];
	float p[4];
	float m[16];
	float offsetX;
	float offsetY;
	float offsetZ;
	float dir[4];
	float dy;
	float h;
	float dx;
	float dz;
	float len;
	float n;
	char* cam;

	d3_GetObjectVerticalBounds(entity, &lo, &hi);
#if defined(REBREW_GOLD)
	d3_TransposeMatrix4x4((int*) (d3_ActiveCamera + 0x18c), (int*) m);
#else
	D3DXMatrixTranspose(m, (float*) (d3_ActiveCamera + 0x18c));
#endif
	offsetX = d3_UnitAxisVectors[0] * -600.0f;
	offsetY = d3_UnitAxisVectors[1] * -600.0f;
	offsetZ = d3_UnitAxisVectors[2] * -600.0f;
	r[0] = m[8] * offsetZ + m[4] * offsetY + m[0] * offsetX;
	r[1] = m[9] * offsetZ + m[5] * offsetY + m[1] * offsetX;
	r[2] = m[10] * offsetZ + m[6] * offsetY + m[2] * offsetX;
	d3_TransformPoint(entity, entity + 0x4c, p);
	w[0] = p[0] + r[0];
	w[1] = p[1] + r[1];
	w[2] = p[2] + r[2];
	h = d3_SampleAverageTerrainHeight(w);
	w[1] = h + ((d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CameraHeightFraction + d3_CameraMinHeight);
	dir[1] = w[1] - p[1];
	d3_GetObjectVerticalBounds(entity, &lo, &hi);
	n = r[1] / ((hi - lo) * 0.5f + dir[1]);
	w[0] = (w[0] - (n * r[0] - r[0] * 1.8));
	w[2] = (w[2] - (n * r[2] - r[2] * 1.8));
	cam = d3_ActiveCamera;
	t[0] = *(float*) (cam + 0x84);
	t[1] = *(float*) (cam + 0x88);
	t[2] = *(float*) (cam + 0x8c);
	d3_FreeObjectAnimation(cam);
	d3_ActiveCameraAnimation = 0;
	d3_CameraAnimating = 0;
	h = d3_SampleAverageTerrainHeight(w);
	w[1] = h + ((d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CameraHeightFraction + d3_CameraMinHeight);
	cam = d3_ActiveCamera;
	dx = w[0] - *(float*) (cam + 0x4c);
	dy = w[1] - *(float*) (cam + 0x50);
	dz = w[2] - *(float*) (cam + 0x54);
	n = d3_CameraAnimDuration;
	len = (float) sqrt(dz * dz + dy * dy + dx * dx) * n * 0.0005f;
	d3_AnimateObjectTransform(cam, w, t, (int) MINV(MAXV(n, len), (float) (d3_CameraAnimDuration * 3)), 0x68);
}

/* --- d3_CopyActiveCameraFields.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)

/* ADDRESS: GOLDTL 0x0052d760 */
void d3_CopyActiveCameraFields(char* out)
{
	if (d3_ActiveCamera == 0) {
		return;
	}
	*(int*) (out + 0x00) = *(int*) (d3_ActiveCamera + 0x4c);
	*(int*) (out + 0x04) = *(int*) (d3_ActiveCamera + 0x50);
	*(int*) (out + 0x08) = *(int*) (d3_ActiveCamera + 0x54);
	*(int*) (out + 0x10) = *(int*) (d3_ActiveCamera + 0x84);
	*(int*) (out + 0x14) = *(int*) (d3_ActiveCamera + 0x88);
	*(int*) (out + 0x18) = *(int*) (d3_ActiveCamera + 0x8c);
}
#endif

/* --- d3_SetActiveCameraTransform.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)

/* ADDRESS: GOLDTL 0x0052d7c0 */
void d3_SetActiveCameraTransform(int* src)
{
	if ((d3_ActiveCamera) != 0 && src != 0) {
		*(int*) ((d3_ActiveCamera) + 0x4c) = src[0];
		*(int*) ((d3_ActiveCamera) + 0x50) = src[1];
		*(int*) ((d3_ActiveCamera) + 0x54) = src[2];
		*(int*) ((d3_ActiveCamera) + 0x84) = src[4];
		*(int*) ((d3_ActiveCamera) + 0x88) = src[5];
		*(int*) ((d3_ActiveCamera) + 0x8c) = src[6];
	}
}
#endif

/* --- d3_AnimateCameraToStoredTransform.c --- */

/* ADDRESS: GOLD 0x00528180 */
/* ADDRESS: GOLDDETL 0x005161b0 */
/* ADDRESS: GOLDDE 0x00528140 */
void d3_AnimateCameraToStoredTransform(void)
{
	d3_AnimateObjectToTransform(
		d3_ActiveCamera,
		d3_SavedCameraPos[0],
		d3_SavedCameraPosY,
		d3_SavedCameraPosZ,
		d3_CameraTargetRotation[0],
		d3_CameraTargetRotY,
		d3_CameraTargetRotZ,
		d3_CameraAnimDuration,
		8
	);
}

/* --- d3_CreatePennantAtFlagDummy.c --- */
extern char g_7f4cf4[];
int strcmpi(const char*, const char*);
/* removed conflicting: void d3_TransformPoint(char*, float*, float*); */
int d3_CreateSceneModelObject(void*, void*, void*, const char*);
void d3_ApplyWorldTransformToObject(void*, void*, void*);
char SelectTextureSet(void*, int, unsigned char, char);
/* removed conflicting: int d3_ApplyObjectAnimation(void*, const char*, int); */

/* ADDRESS: GOLD 0x005281c0 */
/* ADDRESS: GOLDTL 0x0052d860 */
/* ADDRESS: GOLDDETL 0x005161f0 */
/* ADDRESS: GOLDDE 0x00528180 */
char d3_CreatePennantAtFlagDummy(char* e, char* o)
{
	float rot[3];
	char name[16];
	float m[16];
	void* obj;

	if (strcmpi(e, "dummy_FAHNE") != 0) {
		return 1;
	}
	rot[0] = 0;
	rot[1] = 0;
	rot[2] = 0;
	d3_TransformPoint(e, (char*) (e + 0x4c), (float*) name);
	obj = (void*) d3_CreateSceneModelObject(*(void**) (o + 0x61), name, rot, "sp_WIMPEL");
	rot[0] = 0;
	rot[1] = 3.14159274f;
	rot[2] = 0;
	d3_BuildEulerRotationMatrix(rot, m);
	d3_ApplyWorldTransformToObject(obj, name, m);
	if (*(unsigned short*) (o + 0x27) != 0xffff) {
		SelectTextureSet(
			obj,
			*(int*) ((char*) obj + 0x1cc),
			(*(char*) (*(unsigned short*) (o + 0x27) * 0x21c + (int) &g_7f4cf4) + 0x66),
			1
		);
		((D3_OBJECT*) obj)->scene_kind = 4;
	}
	d3_ApplyObjectAnimation(obj, "sonstiges\\sp_WIMPEL.baf", 1);
#if defined(REBREW_GOLD)
	*((unsigned char*) obj + 0x212) = ((*((unsigned char*) obj + 0x212) & 0xf7) | 0x44);
	*((unsigned char*) obj + 0x211) &= 0xfd;
#else
	*((unsigned char*) obj + 0x216) = ((*((unsigned char*) obj + 0x216) & 0xfd) | 0x11);
	*((unsigned char*) obj + 0x214) &= 0x7f;
#endif
	return 1;
}

/* --- d3_ApplyWimpelTextureCallback.c --- */
int strcmpi(const char*, const char*);
/* removed conflicting void SelectTextureSet(char*, int, char, int); */

/* ADDRESS: GOLDDETL 0x00516300 */
/* ADDRESS: GOLDDE 0x00528290 */
char d3_ApplyWimpelTextureCallback(char* obj, char* building)
{
	if (strcmpi(obj, "sp_WIMPEL") == 0 && *(unsigned short*) (building + 0x27) != 0xffff) {
		SelectTextureSet(
			obj,
			*(int*) (obj + 0x1cc),
			*(char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (building + 0x27)].value_054 + 0x66,
			1
		);
	}
	return 1;
}

/* --- d3_CreateEntityFlagPennant.c --- */
/* SIZE 0x21c */
struct s_7f4ca0 {
	char pad[2];
	char kind;
	char pad2[0x219];
};

/* removed dup: void d3_VisitSceneObjects(int scene, char* node, int flags, void* callback, char* context); */

/* Offsets of the link to the next object and of the list flags */
#ifdef REBREW_GOLD
#define OBJECT_NEXT 0x1f0
#define OBJECT_LIST_FLAGS 0x210
#else
#define OBJECT_NEXT 0x1f4
#define OBJECT_LIST_FLAGS 0x214
#endif

/* ADDRESS: GOLDDETL 0x00516360 */
/* ADDRESS: GOLD 0x00528330 */
/* ADDRESS: GOLDDE 0x005282f0 */
void d3_CreateEntityFlagPennant(char* e)
{
	char* o;
	int saved;
	char k;

	o = *(char**) (e + 0x61);
	if (o == 0) {
		return;
	}
	if (*(unsigned short*) (e + 0x27) == 0xffff) {
		return;
	}
	k = ((struct s_7f4ca0*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (e + 0x27)])->kind;
	if (k == 6 || k == 7 || k == 5) {
		if ((o[OBJECT_LIST_FLAGS] & 1) == 0) {
			saved = *(int*) (o + OBJECT_NEXT);
			*(int*) (o + OBJECT_NEXT) = 0;
			d3_VisitSceneObjects(
				(char*) d3_ActiveScene,
				(int) *(char**) (e + 0x61),
				0x100,
				(void*) d3_CreatePennantAtFlagDummy,
				e
			);
			*(int*) (*(char**) (e + 0x61) + OBJECT_NEXT) = saved;
		}
		else {
			d3_VisitSceneObjects((char*) d3_ActiveScene, (int) o, 0x100, (void*) d3_CreatePennantAtFlagDummy, e);
		}
	}
}

/* --- d3_UpdateBuildingWimpelTextures.c --- */

/* SIZE 0x21c */
struct s_7f4ca0_2 {
	char pad[2];
	char kind;
	char pad2[0x51];
	int res;
	char pad3[0x1c4];
};

void d3_SelectSceneContext(int, int);
/* removed conflicting: char* gm_StartFilteredEntitySearch(int, int, int); */
char* gm_AddObjekt(void);
char* gm_FindNextFilteredEntity(void);
/* removed conflicting char* gm_QueryEntities(int, int, int, int, int, int, int); */
/* removed conflicting char* gm_NextEntityQueryMatch(void); */
#if !defined(REBREW_GOLD)
/* removed dup: void d3_VisitSceneObjects(int scene, char* node, int flags, void* callback, char* context); */
#endif
int d3_GetContextIndex(int);
/* removed conflicting void SelectTextureSet(char*, int, int, int); */

/* ADDRESS: GOLDDETL 0x00516400 */
/* ADDRESS: GOLDDE 0x00528390 */
void d3_UpdateBuildingWimpelTextures(int idx)
{
	int save;
	struct s_7f4ca0_2* r;
	char* e;
	char* d;
	int n;

	save = d3_CurrentContextIndex;
	r = ((struct s_7f4ca0_2*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx]);
	d3_SelectSceneContext(0, 1);
	for (e = gm_StartFilteredEntitySearch(1, 4, idx); e != 0; e = gm_FindNextFilteredEntity()) {
		if (*(char**) (e + 0x61) != 0) {
			d3_VisitSceneObjects(
				(char*) d3_ActiveScene,
				(int) *(char**) (e + 0x61),
				0x340,
				(void*) d3_ApplyWimpelTextureCallback,
				e
			);
		}
	}
	for (e = gm_QueryEntities(0, 3, 7, 3, idx, 4, 0x1d); e != 0; e = gm_NextEntityQueryMatch()) {
		d = *(char**) (e + 0x3b);
		if (d != 0) {
			d3_SelectSceneContext(d3_GetContextIndex(*(int*) (d + 0x88)), 1);
			if (r != 0 && r->res != 0 && (r->kind == 5 || r->kind == 6 || r->kind == 7)) {
				n = r->res - 0x599;
				if (n != 0) {
					SelectTextureSet(**(char***) (d + 0x124), *(int*) (**(char***) (d + 0x124) + 0x1cc), n, 1);
				}
			}
		}
	}
	d3_SelectSceneContext(save, 1);
}

/* --- gm_UpdateBuildingSmokeEffect.c --- */

typedef struct {
	unsigned char category;
	unsigned char pad[0x24c];
} H63_BUILDING_PROTOTYPE;

extern int g_7f4c00;
extern int g_7f4c04;
extern H63_BUILDING_PROTOTYPE* g_868050;
extern void* g_7f4e1c[];
extern int g_6b8010;

int gm_GetSeason(int*);
/* removed conflicting char d3_SelectSceneContext(int, int); */
#if !defined(REBREW_GOLD)
/* removed conflicting: char* d3_FindSceneObject(char* rootObj, int flags, int matchPtr, char* matchName); */
#endif
/* removed conflicting: void* evt_LoadGfxScript(char*); */
/* removed conflicting: int evt_CallScriptFunction(void*, int, int, int, int); */
/* removed conflicting: void* evt_FindScriptById(int); */
/* removed conflicting: void evt_RequestScriptExit(void*); */
/* removed conflicting: void d3_TransformPoint(char*, float*, float*); */
/* ADDRESS: GOLDTL 0x0052db70 */
/* ADDRESS: GOLDDETL 0x00516500 */
/* ADDRESS: GOLDDE 0x00528490 */
void gm_UpdateBuildingSmokeEffect(unsigned char* b)
{
	int season;
	int i;
	void* pSlotObj;
	char* pScene;
	void* pScript;
	void* pTemp;
	int ctx;
	float ft;
	float v[4];

	season = gm_GetSeason(&g_7f4c00);
	if (g_868050[*b].category == 7 || *(int*) (b + 0x61) == 0) {
		return;
	}

	for (i = 0; i < 0x300; i++) {
		if (*(unsigned char*) (gm_EntitySlotTable + i * 0x21c + 8) > 0 &&
			*(unsigned short*) (gm_EntitySlotTable + i * 0x21c) != 0xffff &&
			*(unsigned char*) (gm_EntitySlotTable + i * 0x21c + 2) != 10 &&
			*(int*) (gm_EntitySlotTable + i * 0x21c + 0x16c) == (int) b &&
			*(unsigned char*) (gm_EntitySlotTable + i * 0x21c + 0x180) == 4) {
			goto create;
		}
	}

cleanup:
	if (*(int*) (b + 0x95) != -1) {
		pTemp = evt_FindScriptById(*(int*) (b + 0x95));
		if (pTemp != 0) {
			evt_RequestScriptExit(pTemp);
		}
		*(int*) (b + 0x95) = -1;
	}
	return;

create:
	pSlotObj = g_7f4e1c[i * 0x87];
	if (pSlotObj != 0 && *(int*) ((char*) pSlotObj + 0xc8) != 0) {
		goto cleanup;
	}
	if (*(int*) (b + 0x95) != -1) {
		return;
	}
	ft = (g_7f4c04 & 0xffff);
	if (!(ft >= gm_BuildingOpenHours[season])) {
		return;
	}
	if (!(ft < gm_BuildingCloseHours[season])) {
		return;
	}
	ctx = g_6b8010;
	d3_SelectSceneContext(0, 1);
	pScene = d3_FindSceneObject((char*) *(int*) (b + 0x61), 0x100, 0, "dummy_RAUCH_0");
	if (pScene != 0) {
		pScript = evt_LoadGfxScript("effekte\\Schornstein_dunkel.esc");
		if (pScript != 0) {
			d3_TransformPoint(pScene, (char*) (pScene + 0x4c), v);
			if (evt_CallScriptFunction(pScript, 3, (int) v[0], (int) v[1], (int) v[2]) != 0) {
				*(int*) (b + 0x95) = *(int*) ((char*) pScript + 0x100);
			}
			*(int*) ((char*) pScript + 0x104) = 0;
		}
	}
	d3_SelectSceneContext(ctx, 1);
}

/* --- d3_CollectWimpelNodes.c --- */
/* ADDRESS: GOLDDETL 0x005166d0 */
/* ADDRESS: GOLD 0x005286a0 */
/* ADDRESS: GOLDDE 0x00528660 */
char d3_CollectWimpelNodes(char* name, int* list)
{
	if (strstr(name, "sp_WIMPEL")) {
		list[list[0] + 1] = (int) name;
		list[0]++;
	}
	return list[0] < 0x20;
}

/* --- d3_DestroyEntityWimpelNodes.c --- */

/* SIZE 0x84 */
struct D3_WIMPEL_NODE_LIST {
	int n;
	char* a[32];
};

/* removed conflicting: void d3_VisitSceneObjects(int scene, char* node, int flags, void* callback, struct D3_WIMPEL_NODE_LIST* context); */
/* removed conflicting: char d3_CollectWimpelNodes(char*, struct D3_WIMPEL_NODE_LIST*); */
void d3_RemoveSubTreeFromCellTree(char*, int);

#ifdef REBREW_GOLD
#define OBJ_SND_STATE_OFF 0x1f0
#define OBJ_SND_FLAG_OFF 0x210
#else
#define OBJ_SND_STATE_OFF 0x1f4
#define OBJ_SND_FLAG_OFF 0x214
#endif

/* ADDRESS: GOLD 0x005286e0 */
/* ADDRESS: GOLDDETL 0x00516710 */
/* ADDRESS: GOLDDE 0x005286a0 */
void d3_DestroyEntityWimpelNodes(char* e)
{
	struct D3_WIMPEL_NODE_LIST l;
	char* o;
	int saved;
	int i;

	o = *(char**) (e + 0x61);
	if (o != 0) {
		memset(&l, 0, sizeof(l));
		if ((o[OBJ_SND_FLAG_OFF] & 1) == 0) {
			saved = *(int*) (o + OBJ_SND_STATE_OFF);
			*(int*) (o + OBJ_SND_STATE_OFF) = 0;
			d3_VisitSceneObjects(
				(char*) d3_ActiveScene,
				(int) *(char**) (e + 0x61),
				0x40,
				(void*) d3_CollectWimpelNodes,
				&l
			);
			*(int*) (*(char**) (e + 0x61) + OBJ_SND_STATE_OFF) = saved;
		}
		else {
			d3_VisitSceneObjects((char*) d3_ActiveScene, (int) o, 0x40, (void*) d3_CollectWimpelNodes, &l);
		}
		for (i = 0; i < l.n; i++) {
			if (d3_SceneCellTree != 0) {
				d3_RemoveSubTreeFromCellTree(l.a[i], d3_SceneCellTree);
			}
			d3_DestroyObject((D3_OBJECT*) (l.a[i]));
		}
	}
}

/* --- d3_RefreshBuildingPennants.c --- */
/* SIZE 0x21c */
struct s_7f4ca0_3 {
	char pad[2];
	char kind;
	char pad2[0x219];
};

extern char* gm_CityEntity;

void d3_SelectSceneContext(int, int);
/* removed conflicting: char* gm_StartFilteredEntitySearch(int, int); */
char* gm_AddObjekt(void);
char* gm_FindNextFilteredEntity(void);
void d3_CreateEntityFlagPennant(char*);

/* ADDRESS: GOLDDETL 0x005167e0 */
/* ADDRESS: GOLDDE 0x00528770 */
void d3_RefreshBuildingPennants(void)
{
	int save;
	struct s_7f4ca0_3* r;
	char* e;

	save = d3_CurrentContextIndex;
	r = 0;
	d3_SelectSceneContext(0, 1);
	for (e = gm_StartFilteredEntitySearch(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		if (((BUILDING_RECORD*) e)->slot_index.u16 != 0xffff) {
			r = ((struct s_7f4ca0_3*) &(
				(ENTITY_RECORD_VIEW*) gm_EntitySlotTable
			)[((BUILDING_RECORD*) e)->slot_index.u16]);
		}
		if (r != 0 && r != ((struct s_7f4ca0_3*) gm_CityEntity) && (r->kind == 6 || r->kind == 7 || r->kind == 5) &&
			(e[0x5a] & 1) == 0) {
			d3_DestroyEntityWimpelNodes(e);
			d3_CreateEntityFlagPennant(e);
		}
	}
	d3_SelectSceneContext(save, 1);
}

/* --- d2_CreateWindowTextButton.c --- */

int d2_AddWindowTextButton(char* offsetX, int offsetY, int resourceId, int text, int windowId);
void d2_SetElementFont(int, int);

#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_gui.h"
#else
#include "Develop/Units/d2.v1/d2_gui.h"
#endif

/* ADDRESS: GOLD 0x00528840 */
/* ADDRESS: GOLDDETL 0x00516870 */
/* ADDRESS: GOLDDE 0x00528800 */
int d2_CreateWindowTextButton(int a, int b, int c)
{
	int h;

	h = d2_AddWindowTextButton((char*) a + 3, b, 0xc5, c, d2_CurrentWindowId);
	d2_SetElementFont(h, 0x54);
#ifdef REBREW_GOLD
	*(int*) ((char*) &d2_Controls[h] + 0x5c) = 1;
#else
	((D2_CONTROL_TL*) (d2_Controls))[h].value_06c = 1;
#endif
	d2_SetElementWidth(h, 0x60);
	return h;
}

/* --- d2_ShowBuildingInfoPanel.c --- */
/* SIZE 0x3cc */

#ifdef REBREW_GOLD
/* SIZE 0x2ec */
typedef struct {
	char pad0[0x4c];
	int shown;
	char pad50[0x2e8 - 0x50];
	void* link;
} D2_CTRL_VIEW;
#else
/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x5c];
	int shown;
	char pad60[0x2f0 - 0x60];
	void* link;
} D2_CTRL_VIEW;
#endif

/* SIZE 0x21c */
typedef struct {
	char pad0[0x21c];
} ENTITY_REC_VIEW;

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x2f4];
} DYNASTY_REC_VIEW;

extern int d2_InfoPanelFormId;
extern int d2_InfoPanelBuildingIconId;
extern int d2_InfoPanelSlotIconIds[4];
extern int d2_InfoPanelInventoryBtnId;
extern int d2_InfoPanelTopButtonId;
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif

/* removed conflicting extern ENTITY_REC_VIEW gm_EntitySlotTable[]; */
/* removed conflicting extern DYNASTY_REC_VIEW gm_TownTable[]; */
extern char* gm_CityEntity;
extern unsigned char* lpGebaeudePROT;
/* removed conflicting: extern unsigned char* d2_InteriorBuilding; */

/* removed conflicting: int gm_GetEntityMood(unsigned char* s); */
#ifdef REBREW_GOLD
/* removed conflicting: int d2_LoadForm(short a, int b, char* s); */
#else
int d2_LoadForm(int a, int b, char* s);
#endif
/* removed conflicting void d2_SetForm(int h, int mode); */
void io_FormatEntityNameMarkup(int entityIndex, int name_variant, int format, char* out);
int io_AppendText(char*, ...);
/* removed conflicting: int d2_AddElementToWindow(int x, int y, int kind, int owner); */
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
#if defined(REBREW_GOLD)
typedef struct H66_D2_WIN {
	char pad00[0x08];
	short width;
	char pad0a[0x3c4 - 0x0a];
} H66_D2_WIN;
#else
typedef struct H66_D2_WIN {
	char pad00[0x0c];
	int width;
	char pad10[0x3cc - 0x10];
} H66_D2_WIN;
#endif
#ifdef REBREW_GOLD
#define INFOPANEL_SCREEN_W d2_ViewportWidth
#define INFOPANEL_WINDOWS d2_Windows
#define INFOPANEL_CONTROLS d2_Controls
#else
#define INFOPANEL_SCREEN_W d2_ViewportWidth
#define INFOPANEL_WINDOWS d2_Windows
#define INFOPANEL_CONTROLS d2_Controls
#endif
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);

/* ADDRESS: GOLDTL 0x0052df40 */
/* ADDRESS: GOLDDETL 0x005168d0 */
/* ADDRESS: GOLDDE 0x00528860 */
void d2_ShowBuildingInfoPanel(unsigned char* building)
{
	unsigned char _mk_73 = -1;
	int _t7;
	char name[128];
	int pct;
	register int kind;
	unsigned char* t;
	int r;

	pct = gm_GetEntityMood(building);
	if (d2_InfoPanelFormId == -1) {
		d2_InfoPanelFormId = d2_LoadForm(INFOPANEL_SCREEN_W - 0x68, 0x106, "panel\\infopanel_gebaeude");
		d2_SetForm(d2_InfoPanelFormId, 1);
		if (*building != 0x47) {
			io_FormatEntityNameMarkup(*(unsigned short*) (building + 0x27), 2, 1, name);
			if (building[5] != 0) {
				_t7 = *building * 14 + 0x48e;
				io_AppendText("$Z%s$A%s$A>%s<", name, _t7, building + 5);
			}
			else {
				io_AppendText("$Z%s$A%s", name, *building * 14 + 0x48e);
			}
		}
		else {
			io_AppendText("$Z%s$A%s", 0x870, &((DYNASTY_REC_VIEW*) gm_TownTable)[*(int*) (building + 0x65)]);
		}
		d2_SetForm(d2_InfoPanelFormId, 0);
		d2_InfoPanelBuildingIconId = d2_AddElementToWindow(
			(((H66_D2_WIN*) INFOPANEL_WINDOWS)[d2_CurrentWindowId].width - 0x30) >> 1,
			0x48,
			*building + 0x427,
			d2_CurrentWindowId
		);
		((D2_CTRL_VIEW*) INFOPANEL_CONTROLS)[d2_InfoPanelBuildingIconId].shown = 1;
		if (*(unsigned short*) (0x27 + building) != 0xffff &&
			*(unsigned short*) (building + 0x27) != *(unsigned short*) gm_CityEntity) {
			((D2_CTRL_VIEW*) INFOPANEL_CONTROLS)[d2_InfoPanelBuildingIconId].link =
				&((ENTITY_REC_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (building + 0x27)];
		}
		if (*building == 0x47 || *building == 0x1d || *building == 0x57) {
			d2_CurrentValueBar = -1;
		}
		else {
			d2_CurrentValueBar = d2_AddWindowValueGauge(0x15, 0x7b, 0x38, 0, 0x64, 0x75, 0x442, d2_CurrentWindowId);
			d2_SetElementValue(d2_CurrentValueBar, 0, 0x64, pct);
		}
		if ((building[0x5a] & 1) != 0 || *building == 0x47 || *building == 0x1d || *building == 0x57) {
			d2_InfoPanelTopButtonId = -1;
			d2_InfoPanelInventoryBtnId = -1;
		}
		else {
			kind = gm_GetBuildingTypeCategory(*building);
			t = (unsigned char*) &*(((BUILDING_PROTOTYPE*) lpGebaeudePROT) + (*building));
			r = gm_GetEntityUiFlags(gm_LocalPlayerSlot, building, 0, 0);
			if (*(unsigned short*) (building + 0x27) == gm_LocalPlayerSlot ||
				*(unsigned short*) (building + 0x25) == gm_LocalPlayerSlot || (r & 0x10) != 0) {
				d2_InfoPanelTopButtonId = d2_CreateWindowTextButton(0, 0x8c, (int) txt_TextEntries[8043]);
			}
			else {
				d2_InfoPanelTopButtonId = d2_CreateWindowTextButton(0, 0x8c, (int) txt_TextEntries[8045]);
			}
			if ((kind == 1 || kind == 2 || kind == 4 || kind == 7 || kind == 8 || *t == 0x10 || *t == 0x1e ||
				 *t == 0x1f || *t == 0x1d) &&
				*t != 5) {
				if (d2_InteriorBuilding == 0) {
					if (0) {
					}
					d2_InfoPanelInventoryBtnId = d2_CreateWindowTextButton(0, 0xa6, (int) "Transport");
				}
			}
			else {
				d2_InfoPanelInventoryBtnId = -1;
			}
		}
		d2_InfoPanelSlotIconIds[0] = -1;
	}
}

/* --- d2_ShowGebaeudeItemInfoPanel.c --- */
/* SIZE 0x3cc */

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x5c];
	int f5c;
	char pad60[0x2f4 - 0x60];
} H67_Ent;

extern int d2_InfoPanelFormId;
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
/* removed conflicting: extern char* d2_VisitedBuilding; */
/* removed conflicting: extern unsigned char* d2_InteriorBuilding; */

extern int d2_InfoPanelPickerBtnId;
extern int d2_InfoPanelTopButtonId;

/* removed conflicting: int d2_LoadForm(short a, short b, char* s); */
/* removed conflicting void d2_SetForm(int h, int mode); */
int io_AppendText(char*, ...);
/* removed conflicting: int d2_AddElementToWindow(short x, short y, int kind, int owner); */
/* removed conflicting: unsigned short* gm_ResolveParentEntity(unsigned short* e); */
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#define ITEM_INFO_SCREEN_WIDTH d2_ViewportWidth
#define ITEM_INFO_WINDOW_WIDTH (((GOLD_GUI_WINDOW*) d2_Windows)[d2_CurrentWindowId].width)
#define ITEM_INFO_CONTROL_VALUE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].value_04c)
#else
#define ITEM_INFO_SCREEN_WIDTH d2_ViewportWidth
#define ITEM_INFO_WINDOW_WIDTH (((D2_WIN*) d2_Windows)[d2_CurrentWindowId].width)
#define ITEM_INFO_CONTROL_VALUE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_05c)
#endif

/* ADDRESS: GOLDDETL 0x00516be0 */
/* ADDRESS: GOLDDE 0x00528b80 */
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
	d2_InfoPanelFormId = d2_LoadForm(ITEM_INFO_SCREEN_WIDTH - 0x68, 0x106, "panel\\infopanel_gebaeude");
	d2_SetForm(d2_InfoPanelFormId, 1);
	if (((unsigned char*) d2_VisitedBuilding) != 0 || d2_InteriorBuilding != 0) {
		store =
			((unsigned char*) d2_VisitedBuilding) != 0 ? ((unsigned char*) d2_VisitedBuilding) : d2_InteriorBuilding;
	}
	if (store != 0) {
		if (store[5] != 0) {
			io_AppendText("$Z%s$A>%s<$A%s", *store * 14 + 0x48e, store + 5, *item * 2 + 0x9a8);
		}
		else {
			io_AppendText("$Z%s$A%s", *store * 14 + 0x48e, *item * 2 + 0x9a8);
		}
	}
	else {
		io_AppendText("$Z%s", *item * 2 + 0x9a8);
	}
	d2_SetForm(d2_InfoPanelFormId, 0);
	id = d2_AddElementToWindow(((ITEM_INFO_WINDOW_WIDTH - 0x30) >> 1) - 1, 0x48, *item + 0xdf, d2_CurrentWindowId);
	ITEM_INFO_CONTROL_VALUE(id) = 1;
	rec = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*item];
	if (store != 0 && (*rec == 2 || *rec == 6)) {
		parent = gm_ResolveParentEntity(item);
		fl = gm_GetEntityUiFlags(gm_LocalPlayerSlot, store, 0, 0);
		if (*parent != gm_LocalPlayerSlot && !(fl & 0x10)) {
			d2_InfoPanelPickerBtnId = d2_CreateWindowTextButton(0, 0xa6, (int) txt_TextEntries[8047]);
		}
		else {
			if (gm_CollectBuildingSubObjects(store, item, 0)) {
				d2_InfoPanelTopButtonId = d2_CreateWindowTextButton(0, 0x8c, (int) txt_TextEntries[8046]);
			}
			d2_InfoPanelPickerBtnId = d2_CreateWindowTextButton(0, 0xa6, (int) txt_TextEntries[8047]);
		}
	}
}

/* --- d2_OpenTransporterInfoPanel.c --- */
/* SIZE 0x3cc */

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x5c];
	int f5c;
	char pad60[0x2f4 - 0x60];
} H68_Ent;

extern int d2_InfoPanelFormId;
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
extern int d2_InfoPanelTradeRouteBtnId;
extern int d2_TransporterPanelWinId;
extern int g_6b5c48;

/* removed conflicting: unsigned short* gm_ResolveParentEntity(unsigned short* e); */
#ifdef REBREW_GOLD
/* removed conflicting: int d2_LoadForm(short a, int b, char* s); */
#else
int d2_LoadForm(int a, int b, char* s);
#endif
/* removed conflicting void d2_SetForm(int h, int mode); */
int io_AppendText(char*, ...);
/* removed conflicting: int d2_AddElementToWindow(int x, int y, int kind, int owner); */
int d2_CreateWindowTextButton(int x, int y, int z);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
#if defined(REBREW_GOLD)
typedef struct H68_D2_WIN {
	char pad00[0x08];
	short width;
	char pad0a[0x3c4 - 0x0a];
} H68_D2_WIN;
#else
typedef struct H68_D2_WIN {
	char pad00[0x0c];
	int width;
	char pad10[0x3cc - 0x10];
} H68_D2_WIN;
#endif
#if defined(REBREW_GOLD)
typedef struct H68_D2_CONTROL_TL {
	char pad00[0x4c];
	int value_05c;
	char pad50[0x2ec - 0x50];
} H68_D2_CONTROL_TL;
#else
typedef struct H68_D2_CONTROL_TL {
	char pad00[0x5c];
	int value_05c;
	char pad60[0x2f4 - 0x60];
} H68_D2_CONTROL_TL;
#endif
#ifdef REBREW_GOLD
#define FORM_BASE_X d2_ViewportWidth
#else
#undef FORM_BASE_X
#define FORM_BASE_X d2_ViewportWidth
#endif

/* ADDRESS: GOLDDETL 0x00516de0 */
/* ADDRESS: GOLDDE 0x00528d90 */
void d2_OpenTransporterInfoPanel(unsigned short* e)
{
	unsigned short* parent;
	int x;
	int id;

	if (d2_InfoPanelFormId == -1) {
		parent = gm_ResolveParentEntity(e);
		if (parent != 0) {
			d2_InfoPanelFormId = d2_LoadForm(FORM_BASE_X - 0x68, 0x106, "panel\\infopanel_transporter");
			d2_SetForm(d2_InfoPanelFormId, 1);
			io_AppendText("$Z%2N1$A%s", *parent, *e * 2 + 0x9a8);
			d2_SetForm(d2_InfoPanelFormId, 0);
			x = ((((H68_D2_WIN*) d2_Windows)[d2_CurrentWindowId].width - 0x30) >> 1) - 1;
			id = d2_AddElementToWindow(x, 0x30, *e + 0xdf, d2_CurrentWindowId);
			((H68_D2_CONTROL_TL*) d2_Controls)[id].value_05c = 1;
			if (*parent == gm_LocalPlayerSlot) {
				d2_InfoPanelTradeRouteBtnId = d2_CreateWindowTextButton(x, 0xac, (int) txt_TextEntries[17113]);
			}
			d2_CurrentValueBar = d2_AddWindowValueGauge(0x18, 0x66, 0x30, 0, 0x64, 0x75, 0x442, d2_CurrentWindowId);
			d2_SetElementValue(d2_CurrentValueBar, 0, 0x64, *((unsigned char*) e + 0x12));
			d2_SetForm(d2_InfoPanelFormId, 2);
			d2_TransporterPanelWinId = d2_CurrentWindowId;
			g_6b5c48 = *(int*) ((char*) e + 0x3b);
		}
	}
}

/* --- d2_OpenBuildingInfoPanel.c --- */
/* SIZE 0x3cc */

#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
extern int d2_InfoPanelBuildBtnId;
extern int d2_InfoPanelPickerBtnId;
extern int d2_InfoPanelPlantingBtnId;

#ifdef REBREW_GOLD
/* removed conflicting: int d2_LoadForm(short a, int b, char* s); */
#undef FORM_BASE_X
#define FORM_BASE_X d2_ViewportWidth
#else
int d2_LoadForm(int a, int b, char* s);
#undef FORM_BASE_X
#define FORM_BASE_X d2_ViewportWidth
#endif
/* removed conflicting void d2_SetForm(int h, int mode); */
int d2_CreateWindowTextButton(int x, int y, int z);
/* removed conflicting: int gm_GetEntityMood(unsigned char* s); */
void io_FormatEntityNameMarkup(int entityIndex, int name_variant, int format, char* out);
int io_AppendText(char*, ...);
/* removed conflicting: int d2_AddElementToWindow(int x, int y, int kind, int owner); */
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
#if defined(REBREW_GOLD)
typedef struct H69_D2_WIN {
	char pad00[0x08];
	short width;
	char pad0a[0x3c4 - 0x0a];
} H69_D2_WIN;
#else
typedef struct H69_D2_WIN {
	char pad00[0x0c];
	int width;
	char pad10[0x3cc - 0x10];
} H69_D2_WIN;
#endif

/* ADDRESS: GOLDDETL 0x00516f30 */
/* ADDRESS: GOLDDE 0x00528ee0 */
void d2_OpenBuildingInfoPanel(void)
{
	char name[128];
	int pct;

	if (d2_InfoPanelFormId != -1) {
		return;
	}
	if (d2_InteriorBuilding == 0) {
		if (((unsigned char*) d2_VisitedBuilding) != 0) {
			return;
		}
		d2_InfoPanelFormId = d2_LoadForm(FORM_BASE_X - 0x68, 0x106, "panel\\infopanel_standard");
		d2_SetForm(d2_InfoPanelFormId, 0);
		d2_InfoPanelBuildBtnId = d2_CreateWindowTextButton(0, 0x8c, (int) txt_TextEntries[8042]);
		d2_InfoPanelPickerBtnId = d2_CreateWindowTextButton(0, 0xa6, (int) txt_TextEntries[8047]);
		return;
	}
	if (*(unsigned short*) (d2_InteriorBuilding + 0x27) != gm_LocalPlayerSlot) {
		return;
	}
	pct = gm_GetEntityMood(d2_InteriorBuilding);
	d2_InfoPanelFormId = d2_LoadForm(FORM_BASE_X - 0x68, 0x106, "panel\\infopanel_gebaeude");
	d2_SetForm(d2_InfoPanelFormId, 0);
	d2_SetForm(d2_InfoPanelFormId, 1);
	io_FormatEntityNameMarkup(*(unsigned short*) (d2_InteriorBuilding + 0x27), 2, 1, name);
	io_AppendText("$Z%s$A%s$A%s", name, *d2_InteriorBuilding * 14 + 0x48e, d2_InteriorBuilding + 5);
	d2_SetForm(d2_InfoPanelFormId, 0);
	d2_AddElementToWindow(
		((((H69_D2_WIN*) d2_Windows)[d2_CurrentWindowId].width - 0x30) >> 1) - 1,
		0x4c,
		*d2_InteriorBuilding + 0x427,
		d2_CurrentWindowId
	);
	d2_CurrentValueBar = d2_AddWindowValueGauge(0x15, 0x7a, 0x30, 0, 0x64, 0x75, 0x442, d2_CurrentWindowId);
	d2_SetElementValue(d2_CurrentValueBar, 0, 0x64, pct);
	d2_InfoPanelTopButtonId = d2_CreateWindowTextButton(0, 0x8c, (int) txt_TextEntries[8043]);
	if (*d2_InteriorBuilding == 0x1e) {
		d2_InfoPanelPlantingBtnId = d2_CreateWindowTextButton(0, 0xa6, (int) txt_TextEntries[8044]);
	}
	else {
		d2_InfoPanelPickerBtnId = d2_CreateWindowTextButton(0, 0xa6, (int) txt_TextEntries[8047]);
	}
}

/* --- d2_OpenPersonInfoPanel.c --- */

/* SIZE 0x3cc */

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x5c];
	int linked;
	char pad60[0x2f0 - 0x60];
	char* owner;
} H70_Ctl;

extern int d2_PersonPanelPortraitId;
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif

#if defined(REBREW_GOLD)
/* removed conflicting: int d2_LoadForm(short a, int b, char* s); */ /* Gold computes the x position in 16 bits */
#else
int d2_LoadForm(int a, int b, char* s);
#endif
/* removed conflicting void d2_SetForm(int h, int mode); */
int gm_GetEntityRelation(int a, int b);
int gm_MapEntityToCategorySlot(int k);
void io_FormatEntityNameMarkup(int entityIndex, int name_variant, int format, char* out);
int io_AppendText(char*, ...);
/* removed conflicting: int d2_AddElementToWindow(int x, int y, int kind, int owner); */
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
#if defined(REBREW_GOLD)
typedef struct H70_D2_WIN {
	char pad00[0x08];
	short width;
	char pad0a[0x3c4 - 0x0a];
} H70_D2_WIN;
#else
typedef struct H70_D2_WIN {
	char pad00[0x0c];
	int width;
	char pad10[0x3cc - 0x10];
} H70_D2_WIN;
#endif
typedef struct H70_D2_CONTROL_TL {
	char pad00[0x5c];
	int value_05c;
	char pad60[0x2f0 - 0x60];
	void* associated_object;
} H70_D2_CONTROL_TL;

#if defined(REBREW_GOLD)
/* Gold's window records are 0x3c4 bytes with a short width (the array at GOLD 0x00f8f128 starts at
 * that field) and its control records 0x2ec bytes; Gold_TL's are 0x3cc and 0x2f4 */
typedef struct {
	short width;
	char pad[0x3c4 - 0x2];
} D2_INFOPANEL_WIN_GOLD;

typedef struct {
	char pad0[0x4c];
	int value_04c;
	char pad50[0x2e8 - 0x50];
	void* associated_object;
} D2_INFOPANEL_CTL_GOLD;

extern D2_INFOPANEL_WIN_GOLD g_f8f128[];
extern int d2_CurrentValueBar; /* GOLD 0x00623870: the panel's value gauge */
#endif

/* ADDRESS: GOLDDETL 0x00517140 */
/* ADDRESS: GOLD 0x00529130 */
/* ADDRESS: GOLDDE 0x005290f0 */
void d2_OpenPersonInfoPanel(char* e)
{
	char buf[512];
	int rel;
	int kind;
	int pct;
	int x;
	int v;

#if defined(REBREW_GOLD)
	if (d2_InfoPanelFormId != -1) {
		return;
	}
	d2_InfoPanelFormId = d2_LoadForm(*(short*) &d2_ViewportWidth - 0x68, 0x106, "panel\\infopanel_personen");
	d2_SetForm(d2_InfoPanelFormId, 1);
	if (e != 0 && sv_SelectedPersonCount < 2) {
		rel = gm_GetEntityRelation(gm_LocalPlayerSlot, *(unsigned short*) e);
		kind = 0;
		if (*(unsigned char*) (e + 0x165) != 0) {
			kind = gm_MapEntityToCategorySlot(*(unsigned char*) (e + 0x165));
		}
		pct = (int) (gm_GetEntityHealthRatio(e) * 100.0);
		io_FormatEntityNameMarkup(*(unsigned short*) e, 1, 4, buf);
		io_AppendText("%s %i%%", buf, pct);
		d2_SetForm(d2_InfoPanelFormId, 0);
		x = (g_f8f128[d2_CurrentWindowId].width - 0x30) >> 1;
		d2_CurrentValueBar = d2_AddWindowValueGauge(0x18, 0x6c, 0x30, 0, 0x64, 0x75, 0x442, d2_CurrentWindowId);
		d2_SetElementValue(d2_CurrentValueBar, -0x7f, 0x7f, rel);
		if (e[2] == 5 || e[2] == 6 || e[2] == 7) {
			d2_AddElementToWindow(x - 8, 0x30, *(int*) (e + 0x54), d2_CurrentWindowId);
		}
		if (kind == 0xb || kind == 0xc || kind == 0xa) {
			v = *(unsigned char*) (e + 0x82);
			d2_AddElementToWindow(0x19, 0x7e, 0x5df, d2_CurrentWindowId);
			d2_DrawSegmentedBar(0x29, 0x7e, v, 0x4f1);
			d2_AddElementToWindow(0x19, 0x8c, 0x5e0, d2_CurrentWindowId);
			d2_DrawSegmentedBar(0x29, 0x8c, *(unsigned char*) (e + 0x83), 0x4f1);
		}
	}
	else {
		sprintf(buf, "%i %s", sv_SelectedPersonCount, txt_TextEntries[17148]);
		io_AppendText(buf);
	}
	d2_SetForm(d2_InfoPanelFormId, 0);
	x = (g_f8f128[d2_CurrentWindowId].width - 0x30) >> 1;
	if (e != 0) {
		d2_PersonPanelPortraitId = d2_AddElementToWindow(x, 0x38, *(int*) (e + 0x18c), d2_CurrentWindowId);
		((D2_INFOPANEL_CTL_GOLD*) d2_Controls)[d2_PersonPanelPortraitId].associated_object = e;
		((D2_INFOPANEL_CTL_GOLD*) d2_Controls)[d2_PersonPanelPortraitId].value_04c = 1;
	}
	else {
		d2_AddElementToWindow(x, 0x38, 0x521, d2_CurrentWindowId);
	}
#else
	if (d2_InfoPanelFormId != -1) {
		return;
	}
	d2_InfoPanelFormId = d2_LoadForm(d2_ViewportWidth - 0x68, 0x106, "panel\\infopanel_personen");
	d2_SetForm(d2_InfoPanelFormId, 1);
	if (e != 0 && sv_SelectedPersonCount < 2) {
		rel = gm_GetEntityRelation(gm_LocalPlayerSlot, *(unsigned short*) e);
		kind = 0;
		if (*(unsigned char*) (e + 0x165) != 0) {
			kind = gm_MapEntityToCategorySlot(*(unsigned char*) (e + 0x165));
		}
		pct = (gm_GetEntityHealthRatio(e) * 100.0);
		io_FormatEntityNameMarkup(*(unsigned short*) e, 1, 4, buf);
		io_AppendText("%s %i%%", buf, pct);
		d2_SetForm(d2_InfoPanelFormId, 0);
		x = (((H70_D2_WIN*) d2_Windows)[d2_CurrentWindowId].width - 0x30) >> 1;
		d2_CurrentValueBar = d2_AddWindowValueGauge(0x18, 0x6c, 0x30, 0, 0x64, 0x75, 0x442, d2_CurrentWindowId);
		d2_SetElementValue(d2_CurrentValueBar, -0x7f, 0x7f, rel);
		if (e[2] == 5 || e[2] == 6 || e[2] == 7) {
			d2_AddElementToWindow(x - 8, 0x30, *(int*) (e + 0x54), d2_CurrentWindowId);
		}
		if (kind == 0xb || kind == 0xc || kind == 0xa) {
			v = *(unsigned char*) (e + 0x82);
			d2_AddElementToWindow(0x19, 0x7e, 0x5df, d2_CurrentWindowId);
			d2_DrawSegmentedBar(0x29, 0x7e, v, 0x4f1);
			d2_AddElementToWindow(0x19, 0x8c, 0x5e0, d2_CurrentWindowId);
			d2_DrawSegmentedBar(0x29, 0x8c, *(unsigned char*) (e + 0x83), 0x4f1);
		}
	}
	else {
		sprintf(buf, "%i %s", sv_SelectedPersonCount, (int) txt_TextEntries[17148]);
		io_AppendText(buf);
	}
	d2_SetForm(d2_InfoPanelFormId, 0);
	x = (((H70_D2_WIN*) d2_Windows)[d2_CurrentWindowId].width - 0x30) >> 1;
	if (e != 0) {
		d2_PersonPanelPortraitId = d2_AddElementToWindow(x, 0x38, *(int*) (e + 0x18c), d2_CurrentWindowId);
		(*(char**) &((H70_D2_CONTROL_TL*) d2_Controls)[d2_PersonPanelPortraitId].associated_object) = e;
		(*&((H70_D2_CONTROL_TL*) d2_Controls)[d2_PersonPanelPortraitId].value_05c) = 1;
	}
	else {
		d2_AddElementToWindow(x, 0x38, 0x521, d2_CurrentWindowId);
	}
#endif
}

/* --- d2_UpdateSelectionPanel.c --- */
extern char* lpObjektePROT;
#ifdef REBREW_GOLD
/* Gold passes window coordinates as words; the shared header has the TL view. */
#define d2_AddWindowImage d2_AddWindowImage_header_view
#endif
#ifdef REBREW_GOLD
#undef d2_AddWindowImage
int d2_AddWindowImage(short x, short y, int image, int window_id, int context);
#endif
#ifdef REBREW_GOLD
typedef GuiWin D2_WIN;
typedef D2_CONTROL_GOLD D2_CONTROL_TL;
#include "Develop/Units/d2.v1/gold_window.h"
#define SELECTION_WINDOWS d2_Windows
#define SELECTION_CONTROLS d2_Controls
#define SELECTION_PROGRESS value_1e4
#define SELECTION_VALUE_A value_04c
#define SELECTION_VALUE_B value_05c
#else
#define SELECTION_WINDOWS d2_Windows
#define SELECTION_CONTROLS d2_Controls
#define SELECTION_PROGRESS value_1f4
#define SELECTION_VALUE_A value_05c
#define SELECTION_VALUE_B value_06c
#endif
extern int d2_InfoPanelBuildingIconId;
extern int d2_InfoPanelSlotIconIds[4];
extern int d2_TransporterPanelWinId;
extern int d2_PersonPanelPortraitId;
extern int d2_InfoPanelTradeRouteBtnId;
/* removed conflicting: extern unsigned char* d2_SelectedBuilding; */
extern int* d2_SelectedItem;

/* removed conflicting: int gm_GetEntityMood(char* a); */
/* removed conflicting void d2_SetForm(int h, int mode); */
int io_AppendText(char*, ...);
void io_FormatEntityNameMarkup(int entityIndex, int name_variant, int format, char* out);
/* removed conflicting: char* he_StartHandlungSearch(int a, int b, int c, int d, int e); */
int gm_GetElapsedMinutes(void* a, void* b);
void gm_AddTime(void* p, int a, int b, int c);
/* removed conflicting: int d2_AddElementToWindow(short x, short y, int kind, int owner); */
int d2_ClearWindowChildren(int win, int keep);
void d2_RunTradeRouteEditor(char* e);
/* removed conflicting: char* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument); */
/* removed conflicting char* gm_QueryEntities(int container_id, int arg_count, int filter_kind, ...); */
/* removed conflicting char* gm_NextEntityQueryMatch(void); */
int gm_GetMsgField(int a, int b);
int sprintf(char* buf, const char* fmt, ...);
extern char str_dollar_C[];
extern int d2_CurrentElementId;
extern int d2_InfoPanelFormId;
extern int d2_CurrentValueBar;
extern int sv_SelectedPersonCount;
extern char gm_TownTable[];

static const double dbl_0_01 = 0.01;
static const double dbl_100_0 = 100.0;

/* ADDRESS: GOLD 0x005293c0 */
/* ADDRESS: GOLDTL 0x0052ea30 */
/* ADDRESS: GOLDDETL 0x005173c0 */
/* ADDRESS: GOLDDE 0x00529380 */
void d2_UpdateSelectionPanel(void)
{
	char name[256];
	char buf[0x40];
	int kinds[8];
	pos14_7f4c00 pos;
	int pct;
	int i;
	int k;
	int x;
	unsigned short flags;
	char* e;
	char* s;
	char* p;
	unsigned char c;
	float ratio;
	int n;
	float elapsed;

	ratio = 0.0f;
	if (d2_InfoPanelFormId == -1) {
		return;
	}
	if (d2_SelectedBuilding != 0 && d2_CurrentValueBar != -1 && d2_InfoPanelBuildingIconId != -1) {
		pct = gm_GetEntityMood(d2_SelectedBuilding);
		d2_SetForm(d2_InfoPanelFormId, 1);
		io_AppendText(str_dollar_C);
		if (*(unsigned char*) d2_SelectedBuilding != 0x47) {
			io_FormatEntityNameMarkup(*(unsigned short*) (d2_SelectedBuilding + 0x27), 2, 1, name);
			if (d2_SelectedBuilding[5] != 0) {
				io_AppendText(
					"$Z%s$A%s$A>%s<",
					name,
					*(unsigned char*) d2_SelectedBuilding * 0xe + 0x48e,
					d2_SelectedBuilding + 5
				);
			}
			else {
				io_AppendText("$Z%s$A%s", name, *(unsigned char*) d2_SelectedBuilding * 0xe + 0x48e);
			}
		}
		else {
			io_AppendText(
				"$Z%s$A%s",
				(char*) 0x870,
				((int) gm_TownTable + *(int*) (d2_SelectedBuilding + 0x65) * 0x2f4)
			);
		}
		d2_SetElementValue(d2_CurrentValueBar, 0, 100, pct);
		flags = *(unsigned short*) (d2_SelectedBuilding + 0x5a);
		if (flags & 4) {
			e = he_StartHandlungSearch(2, 0, 0x1c, 3, *(int*) (d2_SelectedBuilding + 1));
			if (e == 0) {
				return;
			}
			elapsed = (float) gm_GetElapsedMinutes(e + 0x44, e + 0xb8);
			ratio = (float) gm_GetElapsedMinutes(e + 0x44, (char*) &gm_GameTime) / elapsed;
			((D2_CONTROL_TL*) (SELECTION_CONTROLS))[d2_InfoPanelBuildingIconId].SELECTION_PROGRESS.real = ratio;
			if (d2_InfoPanelSlotIconIds[0] == -1) {
				d2_SetForm(d2_InfoPanelFormId, 0);
				d2_InfoPanelSlotIconIds[0] = d2_AddElementToWindow(
					((((D2_WIN*) SELECTION_WINDOWS)[d2_CurrentWindowId].width - 0x30) >> 1) + 0x2f,
					0x4c,
					0x4ff,
					d2_CurrentWindowId
				);
			}
		}
		else if (flags & 1) {
			e = he_StartHandlungSearch(2, 0, 0xd, 3, *(int*) (d2_SelectedBuilding + 1));
			ratio = 0.05f;
			if (e != 0) {
				ratio = *(int*) (e + 0x70) >= 4 ? (float) *(int*) (e + 0xc8) / (float) *(int*) (e + 0xc4) : ratio;
				ratio = dbl_0_01 > ratio ? dbl_0_01 : ratio;
				if (d2_InfoPanelSlotIconIds[0] == -1) {
					d2_SetForm(d2_InfoPanelFormId, 0);
					d2_InfoPanelSlotIconIds[0] = d2_AddElementToWindow(
						((((D2_WIN*) SELECTION_WINDOWS)[d2_CurrentWindowId].width - 0x30) >> 1) + 0x2f,
						0x4c,
						0x4ff,
						d2_CurrentWindowId
					);
				}
			}
			((D2_CONTROL_TL*) (SELECTION_CONTROLS))[d2_InfoPanelBuildingIconId].SELECTION_PROGRESS.real = ratio;
		}
		else if (flags & 0x40) {
			e = he_StartHandlungSearch(2, 0, 0x1e, 3, *(int*) (d2_SelectedBuilding + 1));
			if (e == 0) {
				return;
			}
			elapsed = (float) gm_GetElapsedMinutes(e + 0x44, e + 0x52);
			ratio = (float) gm_GetElapsedMinutes(e + 0x44, (char*) &gm_GameTime) / elapsed;
			((D2_CONTROL_TL*) (SELECTION_CONTROLS))[d2_InfoPanelBuildingIconId].SELECTION_PROGRESS.real = ratio;
			if (d2_InfoPanelSlotIconIds[0] == -1) {
				d2_SetForm(d2_InfoPanelFormId, 0);
				d2_InfoPanelSlotIconIds[0] = d2_AddElementToWindow(
					((((D2_WIN*) SELECTION_WINDOWS)[d2_CurrentWindowId].width - 0x30) >> 1) + 0x2f,
					0x4c,
					0x4ff,
					d2_CurrentWindowId
				);
			}
		}
		else if (flags & 0x80) {
			e = he_StartHandlungSearch(2, 0, 0x1f, 3, *(int*) (d2_SelectedBuilding + 1));
			if (e == 0) {
				return;
			}
			elapsed = (float) gm_GetElapsedMinutes(e + 0x44, e + 0x52);
			ratio = (float) gm_GetElapsedMinutes(e + 0x44, (char*) &gm_GameTime) / elapsed;
			((D2_CONTROL_TL*) (SELECTION_CONTROLS))[d2_InfoPanelBuildingIconId].SELECTION_PROGRESS.real = ratio;
			if (d2_InfoPanelSlotIconIds[0] == -1) {
				d2_SetForm(d2_InfoPanelFormId, 0);
				d2_InfoPanelSlotIconIds[0] = d2_AddElementToWindow(
					((((D2_WIN*) SELECTION_WINDOWS)[d2_CurrentWindowId].width - 0x30) >> 1) + 0x2f,
					0x4c,
					0x4ff,
					d2_CurrentWindowId
				);
			}
		}
		else if (d2_InfoPanelSlotIconIds[0] != -1) {
			d2_DestroyElement(d2_InfoPanelSlotIconIds[0]);
			d2_InfoPanelSlotIconIds[0] = -1;
		}
	}
	else if (d2_SelectedPerson != 0) {
		s = (char*) d2_SelectedPerson;
		if (sv_SelectedPersonCount < 2 && s != 0) {
			d2_SetForm(d2_InfoPanelFormId, 1);
			pct = (gm_GetEntityHealthRatio(s) * dbl_100_0);
			io_FormatEntityNameMarkup(*(unsigned short*) s, 1, 4, name);
			io_AppendText("$C%s %i%%", name, pct);
		}
		if (*(int*) (s + 0x16c) != 0 && *(unsigned short*) (*(int*) (s + 0x16c) + 0x27) == gm_LocalPlayerSlot &&
			sv_SelectedPersonCount < 2) {
			for (i = 0; i < 4; i++) {
				if (d2_InfoPanelSlotIconIds[i] != -1) {
					d2_DestroyElement(d2_InfoPanelSlotIconIds[i]);
					d2_InfoPanelSlotIconIds[i] = -1;
				}
			}
			d2_SetForm(d2_InfoPanelFormId, 0);
			x = ((((D2_WIN*) SELECTION_WINDOWS)[d2_CurrentWindowId].width - 0x30) >> 1);
			n = d2_GetEntityGearIcons((char*) d2_SelectedPerson, kinds);
			for (k = 0; k < n; k++) {
				if (kinds[k] >= 0xdf && kinds[k] < 0x3bb) {
					d2_InfoPanelSlotIconIds[k] =
						d2_AddWindowImage(x + 0x32, k * 0x1a + 0x38, kinds[k], d2_CurrentWindowId, -2);
				}
				else {
					d2_InfoPanelSlotIconIds[k] =
						d2_AddElementToWindow(x + 0x32, k * 0x1a + 0x38, kinds[k], d2_CurrentWindowId);
				}
			}
			p = *(char**) (s + 0x17c);
			if (p != 0) {
				if (d2_PersonPanelPortraitId == -1) {
					return;
				}
				c = *p;
				/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
				if (c == 0x8f) {
					elapsed = (float) gm_GetElapsedMinutes(p + 0x44, p + 0xb8);
					if (elapsed != 0.0f) {
						ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / elapsed;
					}
				}
				else if (c == 0x16) {
					elapsed = (float) gm_GetElapsedMinutes(p + 0x44, p + 0xb8);
					if (elapsed != 0.0f) {
						ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / elapsed;
					}
				}
				else if (c == 0x40) {
					if (*(int*) (p + 0x70) < 2) {
						ratio = 0.01f;
					}
					else if (*(int*) (p + 0x70) == 2) {
						elapsed = (float) gm_GetElapsedMinutes(p + 0x44, p + 0x52);
						if (elapsed != 0.0f) {
							ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / elapsed;
						}
					}
				}
				else if (c == 0x61) {
					pos = *(pos14_7f4c00*) (p + 0xc4);
					gm_AddTime(&pos, 8, 0, 0);
					elapsed = (float) gm_GetElapsedMinutes(p + 0xc4, &pos);
					if (elapsed != 0.0f) {
						ratio = (float) gm_GetElapsedMinutes(p + 0xc4, (char*) &gm_GameTime) / elapsed;
					}
				}
				else if (c == 0x43) {
					pos = *(pos14_7f4c00*) (p + 0x44);
					gm_AddTime(&pos, 0x18, 0, 0);
					elapsed = (float) gm_GetElapsedMinutes(p + 0x44, &pos);
					if (elapsed != 0.0f) {
						ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / elapsed;
					}
				}
				else if (c == 0x62) {
					if (*(int*) (p + 0x70) < 4) {
						ratio = 0.01f;
					}
					else if (*(int*) (p + 0x70) == 4) {
						pos = *(pos14_7f4c00*) (p + 0x44);
						gm_AddTime(&pos, 0x60, 0, 0);
						elapsed = (float) gm_GetElapsedMinutes(p + 0x44, &pos);
						if (elapsed != 0.0f) {
							ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / elapsed;
						}
					}
				}
				else if (c == 0x65) {
					if (*(int*) (p + 0x70) < 2) {
						ratio = 0.01f;
					}
					else {
						pos = *(pos14_7f4c00*) (p + 0x44);
						gm_AddTime(&pos, 0x18, 0, 0);
						elapsed = (float) gm_GetElapsedMinutes(p + 0x44, &pos);
						if (elapsed != 0.0f) {
							ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / elapsed;
						}
					}
				}
				else if (c == 0x48) {
					if (*(int*) (p + 0x70) < 1) {
						ratio = 0.01f;
					}
					else if (*(int*) (p + 0x70) == 1) {
						elapsed = (float) gm_GetElapsedMinutes(p + 0x44, p + 0xcc);
						if (elapsed != 0.0f) {
							ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / elapsed;
						}
					}
				}
				else if (c == 0x6c) {
					elapsed = (float) gm_GetElapsedMinutes(p + 0x44, p + 0xb4);
					if (elapsed != 0.0f) {
						ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / elapsed;
					}
				}
				((D2_CONTROL_TL*) (SELECTION_CONTROLS))[d2_PersonPanelPortraitId].SELECTION_PROGRESS.real = ratio;
			}
			else if (d2_PersonPanelPortraitId != -1) {
				((D2_CONTROL_TL*) (SELECTION_CONTROLS))[d2_PersonPanelPortraitId].SELECTION_PROGRESS.bits = 0;
			}
		}
		else {
			for (i = 0; i < 4; i++) {
				if (d2_InfoPanelSlotIconIds[i] != -1) {
					d2_DestroyElement(d2_InfoPanelSlotIconIds[i]);
					d2_InfoPanelSlotIconIds[i] = -1;
				}
			}
		}
	}
	else if (d2_TransporterPanelWinId != -1 && d2_SelectedItem != 0) {
		for (i = 0; i < 4; i++) {
			if (d2_InfoPanelSlotIconIds[i] != -1) {
				d2_DestroyElement(d2_InfoPanelSlotIconIds[i]);
				d2_InfoPanelSlotIconIds[i] = -1;
			}
		}
		if (d2_SelectedItem == 0) {
			return;
		}
		if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) d2_SelectedItem].kind) != 0x1d) {
			return;
		}
		if (d2_InfoPanelTradeRouteBtnId != -1 && d2_DialogButtonAction != -1 &&
			d2_CurrentElementId == d2_InfoPanelTradeRouteBtnId && (main_LoopFlags & 0x2000)) {
			d2_RunTradeRouteEditor((char*) d2_SelectedItem);
		}
		if (d2_CurrentValueBar != -1) {
			d2_SetElementValue(d2_CurrentValueBar, 0, 100, *((unsigned char*) d2_SelectedItem + 0x12));
		}
		d2_SetForm(d2_InfoPanelFormId, 2);
		for (i = 0; i < 4; i++) {
			if (d2_InfoPanelSlotIconIds[i] != -1) {
				d2_DestroyElement(d2_InfoPanelSlotIconIds[i]);
				d2_InfoPanelSlotIconIds[i] = -1;
			}
		}
		d2_ClearWindowChildren(d2_CurrentWindowId, 1);
		e = *(char**) ((char*) d2_SelectedItem + 0x24);
		if (e != 0) {
			s = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xb4));
			if (s != 0) {
				io_AppendText("$Y$Z%s", (unsigned char) *s * 0xe + 0x48e);
			}
		}
		e = gm_QueryEntities(*(int*) ((char*) d2_SelectedItem + 0x14), 1, 0, 0x1dd);
		if (e == 0) {
			return;
		}
		s = gm_QueryEntities(*(int*) (e + 0x14), 1, 5);
		if (s == 0) {
			return;
		}
		p = (char*) d2_InfoPanelSlotIconIds;
		i = 3;
		do {
			if (i >= 0x83) {
				return;
			}
			*(int*) p = d2_AddWindowImage(i, 0x28, *(unsigned short*) s + 0xdf, d2_CurrentWindowId, -2);
			sprintf(buf, "%i", gm_GetMsgField((int) e, (int) s));
			n = d2_ShowTxt(i - 2, 0x1c, buf, d2_CurrentWindowId);
			((D2_CONTROL_TL*) (SELECTION_CONTROLS))[n].SELECTION_VALUE_A = 1;
			((D2_CONTROL_TL*) (SELECTION_CONTROLS))[n].SELECTION_VALUE_B = 1;
			((D2_CONTROL_TL*) (SELECTION_CONTROLS))[n].width = 0x20;
			s = gm_NextEntityQueryMatch();
			i += 0x20;
			p += 4;
		} while (s != 0);
	}
	else {
		for (i = 0; i < 4; i++) {
			if (d2_InfoPanelSlotIconIds[i] != -1) {
				d2_DestroyElement(d2_InfoPanelSlotIconIds[i]);
				d2_InfoPanelSlotIconIds[i] = -1;
			}
		}
	}
}

/* --- d2_DestroySelectionPanel.c --- */
extern int d2_InfoPanelBuildingIconId;
extern int d2_InfoPanelSlotIconIds[4];
extern int d2_TransporterPanelWinId;
extern int d2_PersonPanelPortraitId;
extern int d2_InfoPanelBuildBtnId;
extern int d2_InfoPanelPickerBtnId;
extern int d2_InfoPanelInventoryBtnId;
extern int d2_InfoPanelTradeRouteBtnId;
extern int d2_InfoPanelPlantingBtnId;

void d2_DestroyForm(int);
/* ADDRESS: GOLD 0x529ff0 */

/* ADDRESS: GOLDDETL 0x005180a0 */
/* ADDRESS: GOLD 0x00529ff0 */
/* ADDRESS: GOLDDE 0x00529fb0 */
void d2_DestroySelectionPanel(void)
{
	int i;

	if (d2_InfoPanelFormId != -1) {
		for (i = 0; i < 4; i++) {
			if (d2_InfoPanelSlotIconIds[i] != -1) {
				d2_DestroyElement(d2_InfoPanelSlotIconIds[i]);
				d2_InfoPanelSlotIconIds[i] = -1;
			}
		}
		d2_DestroyForm(d2_InfoPanelFormId);
		d2_InfoPanelFormId = -1;
		d2_InfoPanelBuildingIconId = -1;
		d2_CurrentValueBar = -1;
		d2_InfoPanelPlantingBtnId = -1;
		d2_InfoPanelTopButtonId = -1;
		d2_InfoPanelInventoryBtnId = -1;
		d2_InfoPanelTradeRouteBtnId = -1;
		d2_InfoPanelBuildBtnId = -1;
		d2_InfoPanelPickerBtnId = -1;
		d2_PersonPanelPortraitId = -1;
		d2_TransporterPanelWinId = -1;
	}
}

/* --- d2_NoopTargetPickerCallback.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0052f7a0 */
int d2_NoopTargetPickerCallback(void)
{
	return 0;
}
#endif

/* --- d2_UpdateSelectionPanels.c --- */
typedef unsigned char u8;

#if defined(REBREW_GOLD)
extern char gm_InWorldHud;
#endif
typedef struct SelectProto {
	unsigned char kind;
	unsigned char rest[0x24c];
} SelectProto;
#ifdef REBREW_GOLD
extern char* lpObjektePROT;
#endif
extern int d2_PlayerBarFormId;
extern int d2_InfoPanelPickerBtnId;
extern int d2_InfoPanelInventoryBtnId;
extern int d2_SelectionPanelDirty;
extern char* d2_SelectedBuilding;
extern int* d2_SelectedItem;
extern char* d3_FocusedEntityObject;
extern int d2_SelectedEntityUiFlags;
extern int d2_ScratchEntityUiFlags;
extern char str_empty[];
/* removed conflicting void* gm_QueryEntities(int, int, int, ...); */
int gm_GetBuildingTypeCategory(int);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
void d2_DispatchTutorialInput(int, int, int, int);
int d2_OpenTargetPicker(char*, int, int, void*);
void d2_RunTechTreeDialog(char*, int);
void d2_RunGebaeudeOptionenDialog(BUILDING_RECORD* ent);
void d2_ShowGebaeudeOptions(char*);

/* Dispatch selection actions, then refresh changed panel state. */
/* Selection snapshot globals; each has a GOLDTL, GOLD and GOLDDETL data row. */
extern char* d2_LastFocusedEntityObject;
extern void* d2_PrevVisitedBuilding;
extern void* d2_PrevInteriorBuilding;
extern char* d2_LastSelectedBuilding;
extern void* d2_PrevSelectedBuilding;
extern unsigned short* d2_LastSelectedItem;
extern int d2_PrevSelectedPerson;
extern int d2_PrevSelectedCount;
extern int d2_PrevSelectionGuardFlag;

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define d2_NoopTargetPickerCallback am_RunBuergermeisterUpgrade
#endif

/* ADDRESS: GOLDTL 0x0052f7b0 */
/* ADDRESS: GOLDDE 0x0052a050 */
/* ADDRESS: GOLDDETL 0x00518130 */
void d2_UpdateSelectionPanels(void)
{
	int query[20];
	char* selected;
	char* record;
	int count;
	int focus;
	unsigned short* item;
	int kind;

	char* pick;

	pick = 0;
	if (d2_PlayerBarFormId != -1) {
		return;
	}
	if (gm_InWorldHud == 0) {
		return;
	}
	if (d2_SelectedBuilding != 0 && gm_QueryEntities(*(int*) (d2_SelectedBuilding + 0x5d), 2, 6, 0, 0x2a) == 0 &&
		gm_QueryEntities(*(int*) (d2_SelectedBuilding + 0x5d), 2, 6, 0, 0x116) == 0) {
		d2_SetElementEnabled(d2_InfoPanelInventoryBtnId, 0);
	}
	else {
		d2_SetElementEnabled(d2_InfoPanelInventoryBtnId, 1);
	}
	if ((main_LoopFlags & 0x2000) && d2_DialogButtonAction != -1 && d2_InfoPanelTopButtonId != -1 &&
		d2_CurrentElementId == d2_InfoPanelTopButtonId) {
		if (d2_VisitedBuilding != 0) {
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, (u8*) d2_VisitedBuilding, 0, 0);
		}
		else if (d2_InteriorBuilding != 0) {
			if (sv_SelectedBuilding == 0) {
				d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, d2_InteriorBuilding, 0, 0);
			}
			else {
				item = gm_QueryEntities(
					*(int*) (d2_InteriorBuilding + 0x5d),
					1,
					0,
					*(unsigned short*) (d2_InteriorBuilding + 0x29)
				);
				d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, item, 0);
			}
		}
		else {
			selected = d2_SelectedBuilding;
			if (selected == 0) {
				goto refresh;
			}
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, (u8*) selected, 0, 0);
		}
		if (d2_VisitedBuilding != 0 && (d2_ScratchEntityUiFlags & 0x10)) {
			d2_RunTechTreeDialog(d2_VisitedBuilding, *(unsigned short*) (d2_VisitedBuilding + 0x29));
		}
		else if (d2_InteriorBuilding != 0 && sv_SelectedBuilding == 0) {
			d2_RunGebaeudeOptionenDialog((BUILDING_RECORD*) d2_InteriorBuilding);
		}
		else if (d2_InteriorBuilding != 0 && (d2_ScratchEntityUiFlags & 0x10)) {
			d2_RunTechTreeDialog((char*) d2_InteriorBuilding, *(unsigned short*) sv_SelectedBuilding);
		}
		else if (d2_SelectedBuilding != 0) {
			kind = gm_GetBuildingTypeCategory(*(u8*) d2_SelectedBuilding);
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, (u8*) d2_SelectedBuilding, 0, 0);
			if ((kind == 3 || kind == 5) && (d2_ScratchEntityUiFlags & 0x10)) {
				d2_ShowGebaeudeOptions(d2_SelectedBuilding);
			}
			else {
				(d2_RunGebaeudeOptionenDialog)((BUILDING_RECORD*) d2_SelectedBuilding);
			}
		}
	}
	else if (
		d2_DialogButtonAction != -1 && d2_InfoPanelInventoryBtnId != -1 &&
		d2_CurrentElementId == d2_InfoPanelInventoryBtnId && (main_LoopFlags & 0x2000)
	) {
		selected = d2_SelectedBuilding;
		if (selected != 0 && *(u8*) selected != 0x47) {
			kind = gm_GetBuildingTypeCategory(*(u8*) selected);
			record = (char*) &((SelectProto*) lpGebaeudePROT)[*(u8*) selected];
			if (kind == 1 || kind == 2 || kind == 4 || kind == 7 || kind == 8 || *(u8*) record == 0x10 ||
				*(u8*) record == 0x1e) {
				if (d2_TutorialAllowsFlag(0x400) == 1) {
					d2_SelectedEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, (u8*) selected, 0, 0);
					d2_DispatchTutorialInput(0x12, (int) selected, 0, 0);
					d2_RunTradeInventoryPanel((int) selected, 1);
					d2_DispatchTutorialInput(0x12, (int) selected, 1, 0);
					d2_SelectedBuilding = selected;
					d2_ResetUiInputAndBounds();
				}
			}
		}
	}
	else if (
		d2_DialogButtonAction != -1 && d2_InfoPanelPickerBtnId != -1 &&
		d2_CurrentElementId == d2_InfoPanelPickerBtnId && (main_LoopFlags & 0x2000)
	) {
		if (d2_TutorialAllowsFlag(0x80) == 1) {
			memset(query, 0, sizeof(query));
			{
				query[1] = 0;
				query[5] = 4;
			}
			d2_DispatchTutorialInput(0xf, 0, 0, 0);
			d2_OpenTargetPicker((char*) query, (int) str_empty, (int) str_empty, (void*) d2_NoopTargetPickerCallback);
			d2_DispatchTutorialInput(0xf, 0, 1, 0);
		}
	}
refresh:
	d2_UpdateSelectionPanel();
	if (d2_SelectedBuilding == *(char**) ((int) &d2_LastSelectedBuilding) &&
		d2_InteriorBuilding == *(u8**) ((int) &d2_PrevInteriorBuilding) &&
		d2_VisitedBuilding == *(char**) ((int) &d2_PrevVisitedBuilding) &&
		sv_SelectedBuilding == *(char**) ((int) &d2_PrevSelectedBuilding) &&
		d2_SelectedItem == *(int**) ((int) &d2_LastSelectedItem) &&
		d2_SelectedPerson == *(int*) ((int) &d2_PrevSelectedPerson) &&
		(*(int*) &sv_SelectionGuardFlag & 0xff) == d2_PrevSelectionGuardFlag &&
		sv_SelectedPersonCount == *(int*) ((int) &d2_PrevSelectedCount) && d2_SelectionPanelDirty == 0) {
		return;
	}
	d2_SelectionPanelDirty = 0;
	d2_DestroySelectionPanel();
	if (d2_SelectedItem != 0 && ((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) d2_SelectedItem].kind == 0x1d &&
		sv_SelectedPersonCount == 0 && d2_SelectedPerson == 0) {
		d2_OpenTransporterInfoPanel((unsigned short*) d2_SelectedItem);
	}
	else if (d3_FocusedEntityObject == 0 && sv_SelectionGuardFlag == 0 && sv_SelectedPersonCount == 0) {
		if (sv_SelectedBuilding == 0 && d2_SelectedPerson == 0) {
			d2_OpenBuildingInfoPanel();
		}
	}
	else if (
		sv_SelectedPersonCount != 0 &&
		(d2_SelectedPerson != d2_PrevSelectedPerson || d2_PrevSelectedCount != sv_SelectedPersonCount)
	) {
		if (sv_SelectedPersonCount > 1) {
			d2_OpenPersonInfoPanel(0);
		}
		else {
			d2_OpenPersonInfoPanel((char*) d2_SelectedPerson);
			d2_PrevSelectedPerson = d2_SelectedPerson;
			d2_UpdateSelectionPanel();
		}
	}
	d2_PrevSelectionGuardFlag = *(int*) &sv_SelectionGuardFlag & 0xff;
	d2_PrevSelectedCount = sv_SelectedPersonCount;
	if (d3_FocusedEntityObject == 0 && d2_InteriorBuilding == 0 && d2_VisitedBuilding == 0) {
		d2_PrevInteriorBuilding = 0;
		d2_PrevVisitedBuilding = 0;
		d2_LastFocusedEntityObject = 0;
		d2_PrevSelectedBuilding = sv_SelectedBuilding;
		d2_PrevSelectedPerson = d2_SelectedPerson;
		d2_LastSelectedItem = (unsigned short*) d2_SelectedItem;
		d2_LastSelectedBuilding = d2_SelectedBuilding;
		return;
	}
	d2_PrevInteriorBuilding = d2_InteriorBuilding;
	d2_PrevVisitedBuilding = d2_VisitedBuilding;
	d2_PrevSelectedBuilding = sv_SelectedBuilding;
	d2_PrevSelectedPerson = d2_SelectedPerson;
	d2_LastSelectedItem = (unsigned short*) d2_SelectedItem;
	d2_LastSelectedBuilding = d2_SelectedBuilding;
	if ((d2_SelectedItem != 0 || sv_SelectedBuilding != 0) && d2_InfoPanelFormId == -1) {
		d2_PrevInteriorBuilding = d2_InteriorBuilding;
		d2_PrevVisitedBuilding = d2_VisitedBuilding;
		d2_LastFocusedEntityObject = d3_FocusedEntityObject;
		d2_PrevSelectedBuilding = sv_SelectedBuilding;
		if (d2_SelectedItem != 0) {
			d2_LastFocusedEntityObject = d3_FocusedEntityObject;
			d2_LastSelectedItem = (unsigned short*) d2_SelectedItem;
			d2_ShowGebaeudeItemInfoPanel((unsigned short*) d2_SelectedItem);
			d2_UpdateSelectionPanel();
			return;
		}
		if (sv_SelectedBuilding != 0) {
			d2_PrevSelectedBuilding = sv_SelectedBuilding;
			d2_ShowGebaeudeItemInfoPanel((unsigned short*) sv_SelectedBuilding);
			d2_UpdateSelectionPanel();
			return;
		}
		return;
	}
	if (d2_SelectedBuilding == 0 && d2_InteriorBuilding == 0) {
		d2_LastFocusedEntityObject = 0;
		return;
	}
	d2_PrevInteriorBuilding = d2_InteriorBuilding;
	d2_PrevVisitedBuilding = d2_VisitedBuilding;
	d2_PrevSelectedBuilding = sv_SelectedBuilding;
	d2_LastFocusedEntityObject = d3_FocusedEntityObject;
	d2_LastSelectedBuilding = d2_SelectedBuilding;
	if (d2_SelectedBuilding != 0) {
		pick = d2_SelectedBuilding;
	}
	else if (d2_InteriorBuilding != 0) {
		pick = (char*) d2_InteriorBuilding;
	}
	d2_ShowBuildingInfoPanel((u8*) pick);
	d2_UpdateSelectionPanel();
}

/* --- sv_UpdateSceneHover.c --- */
extern s_7e46c0 d2_StatusTextObjectCache[32];
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern int d2_OverlayAnimSlotId;
/* removed conflicting: extern char* sv_HoveredObjekt; */
/* removed conflicting: extern char* d2_InteriorBuilding; */
extern char* d2_SelectedBuilding;
extern int d2_ScratchEntityUiFlags;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
/* removed conflicting char* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2); */
/* removed conflicting: unsigned short* gm_NextEntityQueryMatch(void); */
/* removed conflicting: int gm_FormatEntityTitleAndName(int a1, int a2, int a3, char* a4); */
/* removed conflicting: int io_FormatTextBuffer(char* buf, int a, int b); */

typedef struct SV_STATUS_TEXT_CACHE {
	char* obj;
	char pad04[0x40];
	short state;
	char pad46[2];
	char text[0x80];
} SV_STATUS_TEXT_CACHE;
/* ADDRESS: GOLDDE 0x0052a680 */
void sv_UpdateSceneHover(void)
{
	char key[0x60];
	char* target;
	char* name;
	char* field;
	char* text;
	unsigned short* rec;
	unsigned int v;
	int n;
	char c;
	unsigned short w;
	unsigned int idx;
	int eleven;
	int cursorX;
	int cursorY;

	d2_HoveredSceneObject = 0;
	w = (unsigned short) d2_CursorStateId;
	if (w >= 1 && w <= 8) {
		return;
	}
	sv_HoverCursorX = cursorX = io_ActiveCursorX;
	sv_HoverCursorY = cursorY = io_ActiveCursorY;
	if (cursorX > d3_ViewportLeft_2 && cursorX < d3_ViewportRight_2 && cursorY > d3_ViewportTop_2 &&
		cursorY < d3_ViewportBottom_2 && d2_HoveredWindow == -1 && sv_ActiveSceneDialogId == -1) {
		if ((d2_HoveredSceneObject = d3_FindSceneObjectAtScreenPoint(cursorX, cursorY, 0x20, 1)) == 0) {
			d2_HoveredSceneObject = d3_FindSceneObjectAtScreenPoint(io_ActiveCursorX, io_ActiveCursorY, 0x40, 1);
		}
	}
	if (!d2_HoveredSceneObject) {
		if (d2_CurrentElementId == -1 || !(((D2_CONTROL_GOLD*) d2_Controls)[d2_CurrentElementId].flags_1c0 & 0x40)) {
			d2_HoverTextBuffer[0] = 0;
		}
		if (d2_OverlayAnimSlotId != -1) {
			d2_ClearAnimationSlot(d2_OverlayAnimSlotId);
			d2_OverlayAnimSlotId = -1;
			sv_SceneHoverTimer = -1;
		}
		sv_PrevHoveredSceneObject = 0;
		sv_HoveredObjekt = 0;
		sv_HoveredBuilding = 0;
		sv_HoveredCharacter = 0;
		d2_CursorStateId = 0;
		return;
	}
	if (!(main_LoopFlags & 0x10)) {
		return;
	}
	if ((unsigned char) sv_HoverHighlightEnabled) {
		return;
	}
	if (!d2_HoveredSceneObject) {
		return;
	}
	if (d2_HoveredWindow != -1) {
		return;
	}
	if (sv_ActiveSceneDialogId != -1) {
		return;
	}
	target = 0;
	d2_ScratchEntityUiFlags = 0;
	sv_HoverBuildingSubstate = 0;
	sv_HoverCategoryFlag = 0;
	sv_HoverCharacterSubstate = 0;
	d2_CursorStateId = 0;
	sv_HoveredObjekt = 0;
	sv_HoveredBuilding = target;
	sv_HoveredCharacter = 0;
	sv_HoveredInteriorItem = 0;
	c = d2_HoveredSceneObject[0x4b];
	n = 8;
	eleven = 0xb;
	switch (c) {
	case 1:
		sv_HoveredObjekt = *(char**) (d2_HoveredSceneObject + 0x200);
		target = d2_InteriorBuilding;
		if (target) {
			d2_ScratchEntityUiFlags =
				gm_GetEntityUiFlags(gm_LocalPlayerSlot, target, (unsigned short*) sv_HoveredObjekt, 0);
		}
		else {
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, (unsigned short*) sv_HoveredObjekt, 0);
		}
		if (sv_HoveredObjekt) {
			v = *(unsigned short*) sv_HoveredObjekt;
			name = g_item_def_table + (v << 6) + v;
			if ((*name == 6 || *name == 2) && (d2_ScratchEntityUiFlags & 0x4000)) {
				sprintf(
					d2_HoverTextBuffer,
					"%s %s",
					(int) txt_TextEntries[TXT_OBJEKT_NAMES + v * 2],
					txt_TextEntries[131]
				);
				d2_CursorStateId = (short) eleven;
			}
			else {
				sprintf(d2_HoverTextBuffer, "%s", (int) txt_TextEntries[TXT_OBJEKT_NAMES + v * 2]);
				d2_CursorStateId = 0x16;
			}
		}
		sv_HoverBuildingSubstate = d2_ScratchEntityUiFlags;
		break;
	case 2:
		sv_HoveredBuilding = *(char**) (d2_HoveredSceneObject + 0x200);
		d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, sv_HoveredBuilding, 0, 0);
		if (sv_HoveredBuilding && !(sv_HoveredBuilding[0x5a] & 1)) {
			if (sv_HoveredBuilding[5]) {
				idx = *(unsigned char*) sv_HoveredBuilding;
				sprintf(
					d2_HoverTextBuffer,
					"%s >%s<",
					*(unsigned int*) (((char*) &txt_TextEntries[TXT_BUILDING_NAMES]) + idx * 0x38),
					sv_HoveredBuilding + 5
				);
			}
			else {
				idx = *(unsigned char*) sv_HoveredBuilding;
				field = *(char**) (((char*) &txt_TextEntries[TXT_BUILDING_NAMES]) + idx * 0x38);
				name = d2_HoverTextBuffer;
				do {
					c = *field;
					field++;
					*name = c;
					name++;
				} while (c);
			}
		}
		sv_HoverCategoryFlag = d2_ScratchEntityUiFlags;
		break;
	case 3:
		sv_HoveredCharacter = *(char**) (d2_HoveredSceneObject + 0x200);
		d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, 0, (int) sv_HoveredCharacter);
		if (sv_HoveredCharacter &&
			(gm_FormatEntityTitleAndName(*(unsigned short*) sv_HoveredCharacter, 1, 4, d2_HoverTextBuffer),
			 *(char*) ((int) sv_HoveredCharacter + 0x165) == 0x1c) &&
			((*(unsigned char*) (sv_HoveredCharacter + 0x1b4) & 1) &&
			 ((d2_ScratchEntityUiFlags & 0x800) && d3_CurrentContextIndex))) {
			w = *(unsigned short*) sv_HoveredCharacter;
			io_FormatTextBuffer(d2_HoverTextBuffer, 0x414c, w);
			d2_CursorStateId = 0x2e;
		}
		sv_HoverCharacterSubstate = d2_ScratchEntityUiFlags;
		break;
	default:
		d2_HoverTextBuffer[0] = 0;
		break;
	}
	if (d2_SelectedBuilding && sv_HoveredBuilding == d2_SelectedBuilding && (sv_HoverCategoryFlag & 1) &&
		!(sv_HoveredBuilding[0x5a] & 1)) {
		d2_CursorStateId = (short) eleven;
	}
	target = d2_InteriorBuilding;
	if (target || (target = d2_VisitedBuilding)) {
		if (d2_HoveredSceneObject) {
			if (!strncmp(d2_HoveredSceneObject, "contact_gate_", 0xd)) {
				strcpy(key, d2_HoveredSceneObject + 0x10);
				if (d2_InteriorBuilding) {
					text = gm_QueryEntities(*(unsigned int*) (target + 0x5d), 1, 4, 6);
				}
				else {
					text = gm_QueryEntities(*(unsigned int*) (target + 0x5d), 1, 4, 2);
				}
				while (text) {
					name = g_item_def_table + (*(unsigned short*) text << 6) + *(unsigned short*) text;
					if (!strcmpi(key, name + 1)) {
						break;
					}
					text = gm_NextEntityQueryMatch();
				}
				if (text) {
					sv_HoveredInteriorItem = (unsigned short*) text;
				}
				else if (d2_InteriorBuilding) {
					sv_HoveredInteriorItem =
						(unsigned short*) gm_QueryEntities(*(unsigned int*) (target + 0x5d), 1, 0, 0xfd);
				}
				if (sv_HoveredInteriorItem) {
					d2_ScratchEntityUiFlags =
						gm_GetEntityUiFlags(gm_LocalPlayerSlot, target, sv_HoveredInteriorItem, 0);
					if (d2_ScratchEntityUiFlags & 1) {
						d2_CursorStateId = (short) eleven;
						if (*sv_HoveredInteriorItem == 0xfd) {
							if (sv_SelectedBuilding) {
								sprintf(
									d2_HoverTextBuffer,
									"%s %s",
									(int)
										txt_TextEntries[TXT_OBJEKT_NAMES + *(unsigned short*) sv_SelectedBuilding * 2],
									txt_TextEntries[132]
								);
							}
							else {
								idx = *(unsigned char*) target;
								sprintf(
									d2_HoverTextBuffer,
									"%s %s",
									*(unsigned int*) (idx * 0x38 + (int) &txt_TextEntries[TXT_BUILDING_NAMES]),
									txt_TextEntries[132]
								);
							}
						}
						else {
							sprintf(
								d2_HoverTextBuffer,
								"%s %s",
								(int) txt_TextEntries[TXT_OBJEKT_NAMES + *sv_HoveredInteriorItem * 2],
								txt_TextEntries[131]
							);
						}
					}
					else {
						sv_HoveredInteriorItem = 0;
					}
				}
			}
		}
	}
	if (strcmp(d2_HoveredSceneObject, "tp_TUER") == 0 && (target = *(char**) (d2_HoveredSceneObject + 0x200)) != 0) {
		if (d2_ScratchEntityUiFlags & 1) {
			d2_CursorStateId = (short) eleven;
			if (target[5]) {
				idx = *(unsigned char*) target;
				sprintf(
					d2_HoverTextBuffer,
					"%s >%s< %s",
					*(unsigned int*) (idx * 0x38 + (int) &txt_TextEntries[TXT_BUILDING_NAMES]),
					target + 5,
					txt_TextEntries[131]
				);
				goto done;
			}
			idx = *(unsigned char*) target;
			sprintf(
				d2_HoverTextBuffer,
				"%s %s",
				*(unsigned int*) (idx * 0x38 + (int) &txt_TextEntries[TXT_BUILDING_NAMES]),
				txt_TextEntries[131]
			);
		}
		else {
			if (target[5]) {
				idx = *(unsigned char*) target;
				sprintf(
					d2_HoverTextBuffer,
					"%s >%s<",
					*(unsigned int*) (idx * 0x38 + (int) &txt_TextEntries[TXT_BUILDING_NAMES]),
					target + 5
				);
			}
			else {
				idx = *(unsigned char*) target;
				field = *(char**) (idx * 0x38 + (int) &txt_TextEntries[TXT_BUILDING_NAMES]);
				name = d2_HoverTextBuffer;
				do {
					c = *field;
					field++;
					*name = c;
					name++;
				} while (c);
			}
		}
	}
	else {
		for (n = 0; n < 0x20; n++) {
			if (((SV_STATUS_TEXT_CACHE*) d2_StatusTextObjectCache)[n].obj == d2_HoveredSceneObject) {
				strcpy(d2_HoverTextBuffer, ((SV_STATUS_TEXT_CACHE*) d2_StatusTextObjectCache)[n].text);
				d2_CursorStateId = ((SV_STATUS_TEXT_CACHE*) d2_StatusTextObjectCache)[n].state;
			}
		}
	}
done:
	if (d2_OverlayAnimSlotId != -1) {
		d2_ClearAnimationSlot(d2_OverlayAnimSlotId);
		d2_OverlayAnimSlotId = -1;
		sv_SceneHoverTimer = 0;
	}
	sv_PrevHoveredSceneObject = d2_HoveredSceneObject;
	return;
}
#else
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

extern int d2_OverlayAnimSlotId;
/* removed conflicting: extern char* d2_InteriorBuilding; */
extern char* d2_SelectedBuilding;
extern int d2_ScratchEntityUiFlags;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
/* removed conflicting char* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2); */
/* removed conflicting: unsigned short* gm_NextEntityQueryMatch(void); */
/* removed conflicting: int gm_FormatEntityTitleAndName(int a1, int a2, int a3, char* a4); */
/* removed conflicting: int io_FormatTextBuffer(char* buf, int a, int b); */

typedef struct SV_STATUS_TEXT_CACHE {
	char* obj;
	char pad04[0x40];
	short state;
	char pad46[2];
	char text[0x80];
} SV_STATUS_TEXT_CACHE;
/* ADDRESS: GOLDTL 0x0052fde0 */
/* ADDRESS: GOLDDETL 0x00518760 */
void sv_UpdateSceneHover(void)
{
	char key[0x60];
	char* target;
	char* name;
	char* field;
	char* text;
	unsigned short* rec;
	unsigned int v;
	int n;
	char c;
	unsigned short w;
	unsigned int idx;
	int eleven;
	int cursorX;
	int cursorY;
	SV_STATUS_TEXT_CACHE* ent;

	d2_HoveredSceneObject = 0;
	w = (unsigned short) d2_CursorStateId;
	if (w >= 1 && w <= 8) {
		return;
	}
	sv_HoverCursorX = cursorX = io_ActiveCursorX;
	sv_HoverCursorY = cursorY = io_ActiveCursorY;
	if (cursorX > d3_ViewportLeft_2 && cursorX < d3_ViewportRight_2 && cursorY > d3_ViewportTop_2 &&
		cursorY < d3_ViewportBottom_2 && d2_HoveredWindow == -1 && sv_ActiveSceneDialogId == -1) {
		if ((d2_HoveredSceneObject = d3_FindSceneObjectAtScreenPoint(cursorX, cursorY, 0x20, 1)) == 0) {
			d2_HoveredSceneObject = d3_FindSceneObjectAtScreenPoint(io_ActiveCursorX, io_ActiveCursorY, 0x40, 1);
		}
	}
	if (!d2_HoveredSceneObject) {
		if (d2_CurrentElementId == -1 || !(((H75_D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId].flags_1d0 & 0x40)) {
			d2_HoverTextBuffer[0] = 0;
		}
		if (d2_OverlayAnimSlotId != -1) {
			d2_ClearAnimationSlot(d2_OverlayAnimSlotId);
			d2_OverlayAnimSlotId = -1;
			sv_SceneHoverTimer = -1;
		}
		sv_PrevHoveredSceneObject = 0;
		sv_HoveredObjekt = 0;
		sv_HoveredBuilding = 0;
		sv_HoveredCharacter = 0;
		d2_CursorStateId = 0;
		return;
	}
	if (!(main_LoopFlags & 0x10)) {
		return;
	}
	if ((unsigned char) sv_HoverHighlightEnabled) {
		return;
	}
	if (!d2_HoveredSceneObject) {
		return;
	}
	if (d2_HoveredWindow != -1) {
		return;
	}
	if (sv_ActiveSceneDialogId != -1) {
		return;
	}
	target = 0;
	d2_ScratchEntityUiFlags = 0;
	sv_HoverBuildingSubstate = 0;
	sv_HoverCategoryFlag = 0;
	sv_HoverCharacterSubstate = 0;
	d2_CursorStateId = 0;
	sv_HoveredObjekt = 0;
	sv_HoveredBuilding = target;
	sv_HoveredCharacter = 0;
	sv_HoveredInteriorItem = 0;
	c = d2_HoveredSceneObject[0x4b];
	n = 8;
	eleven = 0xb;
	switch (c) {
	case 1:
		sv_HoveredObjekt = *(char**) (d2_HoveredSceneObject + 0x204);
		target = d2_InteriorBuilding;
		if (target) {
			d2_ScratchEntityUiFlags =
				gm_GetEntityUiFlags(gm_LocalPlayerSlot, target, (unsigned short*) sv_HoveredObjekt, 0);
		}
		else {
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, (unsigned short*) sv_HoveredObjekt, 0);
		}
		if (sv_HoveredObjekt) {
			v = *(unsigned short*) sv_HoveredObjekt;
			name = g_item_def_table + (v << 6) + v;
			if ((*name == 6 || *name == 2) && (d2_ScratchEntityUiFlags & 0x4000)) {
				sprintf(
					d2_HoverTextBuffer,
					"%s %s",
					(int) txt_TextEntries[TXT_OBJEKT_NAMES + v * 2],
					txt_TextEntries[131]
				);
				d2_CursorStateId = (short) eleven;
			}
			else {
				sprintf(d2_HoverTextBuffer, "%s", (int) txt_TextEntries[TXT_OBJEKT_NAMES + v * 2]);
				d2_CursorStateId = 0x16;
			}
		}
		sv_HoverBuildingSubstate = d2_ScratchEntityUiFlags;
		break;
	case 2:
		sv_HoveredBuilding = *(char**) (d2_HoveredSceneObject + 0x204);
		d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, sv_HoveredBuilding, 0, 0);
		if (sv_HoveredBuilding && !(sv_HoveredBuilding[0x5a] & 1)) {
			if (sv_HoveredBuilding[5]) {
				idx = *(unsigned char*) sv_HoveredBuilding;
				sprintf(
					d2_HoverTextBuffer,
					"%s >%s<",
					*(unsigned int*) (((char*) &txt_TextEntries[TXT_BUILDING_NAMES]) + idx * 0x38),
					sv_HoveredBuilding + 5
				);
			}
			else {
				idx = *(unsigned char*) sv_HoveredBuilding;
				field = *(char**) (((char*) &txt_TextEntries[TXT_BUILDING_NAMES]) + idx * 0x38);
				name = d2_HoverTextBuffer;
				do {
					c = *field;
					field++;
					*name = c;
					name++;
				} while (c);
			}
		}
		sv_HoverCategoryFlag = d2_ScratchEntityUiFlags;
		break;
	case 3:
		sv_HoveredCharacter = *(char**) (d2_HoveredSceneObject + 0x204);
		d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, 0, (int) sv_HoveredCharacter);
		if (sv_HoveredCharacter &&
			(gm_FormatEntityTitleAndName(*(unsigned short*) sv_HoveredCharacter, 1, 4, d2_HoverTextBuffer),
			 *(char*) ((int) sv_HoveredCharacter + 0x165) == 0x1c) &&
			((*(unsigned char*) (sv_HoveredCharacter + 0x1b4) & 1) &&
			 ((d2_ScratchEntityUiFlags & 0x800) && d3_CurrentContextIndex))) {
			w = *(unsigned short*) sv_HoveredCharacter;
			io_FormatTextBuffer(d2_HoverTextBuffer, 0x414c, w);
			d2_CursorStateId = 0x2e;
		}
		sv_HoverCharacterSubstate = d2_ScratchEntityUiFlags;
		break;
	default:
		d2_HoverTextBuffer[0] = 0;
		break;
	}
	if (d2_SelectedBuilding && sv_HoveredBuilding == d2_SelectedBuilding && (sv_HoverCategoryFlag & 1) &&
		!(sv_HoveredBuilding[0x5a] & 1)) {
		d2_CursorStateId = (short) eleven;
	}
	target = d2_InteriorBuilding;
	if (target || (target = d2_VisitedBuilding)) {
		if (d2_HoveredSceneObject) {
			if (!strncmp(d2_HoveredSceneObject, "contact_gate_", 0xd)) {
				strcpy(key, d2_HoveredSceneObject + 0x10);
				if (d2_InteriorBuilding) {
					text = gm_QueryEntities(*(unsigned int*) (target + 0x5d), 1, 4, 6);
				}
				else {
					text = gm_QueryEntities(*(unsigned int*) (target + 0x5d), 1, 4, 2);
				}
				while (text) {
					name = g_item_def_table + (*(unsigned short*) text << 6) + *(unsigned short*) text;
					if (!strcmpi(key, name + 1)) {
						break;
					}
					text = gm_NextEntityQueryMatch();
				}
				if (text) {
					sv_HoveredInteriorItem = (unsigned short*) text;
				}
				else if (d2_InteriorBuilding) {
					sv_HoveredInteriorItem =
						(unsigned short*) gm_QueryEntities(*(unsigned int*) (target + 0x5d), 1, 0, 0xfd);
				}
				if (sv_HoveredInteriorItem) {
					d2_ScratchEntityUiFlags =
						gm_GetEntityUiFlags(gm_LocalPlayerSlot, target, sv_HoveredInteriorItem, 0);
					if (d2_ScratchEntityUiFlags & 1) {
						d2_CursorStateId = (short) eleven;
						if (*sv_HoveredInteriorItem == 0xfd) {
							if (sv_SelectedBuilding) {
								sprintf(
									d2_HoverTextBuffer,
									"%s %s",
									(int)
										txt_TextEntries[TXT_OBJEKT_NAMES + *(unsigned short*) sv_SelectedBuilding * 2],
									txt_TextEntries[132]
								);
							}
							else {
								idx = *(unsigned char*) target;
								sprintf(
									d2_HoverTextBuffer,
									"%s %s",
									*(unsigned int*) (idx * 0x38 + (int) &txt_TextEntries[TXT_BUILDING_NAMES]),
									txt_TextEntries[132]
								);
							}
						}
						else {
							sprintf(
								d2_HoverTextBuffer,
								"%s %s",
								(int) txt_TextEntries[TXT_OBJEKT_NAMES + *sv_HoveredInteriorItem * 2],
								txt_TextEntries[131]
							);
						}
					}
					else {
						sv_HoveredInteriorItem = 0;
					}
				}
			}
		}
	}
	if (strcmp(d2_HoveredSceneObject, "tp_TUER") == 0 && (target = *(char**) (d2_HoveredSceneObject + 0x204)) != 0) {
		if (d2_ScratchEntityUiFlags & 1) {
			d2_CursorStateId = (short) eleven;
			if (target[5]) {
				idx = *(unsigned char*) target;
				sprintf(
					d2_HoverTextBuffer,
					"%s >%s< %s",
					*(unsigned int*) (idx * 0x38 + (int) &txt_TextEntries[TXT_BUILDING_NAMES]),
					target + 5,
					txt_TextEntries[131]
				);
				goto done;
			}
			idx = *(unsigned char*) target;
			sprintf(
				d2_HoverTextBuffer,
				"%s %s",
				*(unsigned int*) (idx * 0x38 + (int) &txt_TextEntries[TXT_BUILDING_NAMES]),
				txt_TextEntries[131]
			);
		}
		else {
			if (target[5]) {
				idx = *(unsigned char*) target;
				sprintf(
					d2_HoverTextBuffer,
					"%s >%s<",
					*(unsigned int*) (idx * 0x38 + (int) &txt_TextEntries[TXT_BUILDING_NAMES]),
					target + 5
				);
			}
			else {
				idx = *(unsigned char*) target;
				field = *(char**) (idx * 0x38 + (int) &txt_TextEntries[TXT_BUILDING_NAMES]);
				name = d2_HoverTextBuffer;
				do {
					c = *field;
					field++;
					*name = c;
					name++;
				} while (c);
			}
		}
	}
	else {
		n = 0x20;
		for (n = 0; n < 0x20; n++) {
			if (((SV_STATUS_TEXT_CACHE*) d2_StatusTextObjectCache)[n].obj == d2_HoveredSceneObject) {
				strcpy(d2_HoverTextBuffer, ((SV_STATUS_TEXT_CACHE*) d2_StatusTextObjectCache)[n].text);
				d2_CursorStateId = ((SV_STATUS_TEXT_CACHE*) d2_StatusTextObjectCache)[n].state;
			}
		}
	}
done:
	if (d2_OverlayAnimSlotId != -1) {
		d2_ClearAnimationSlot(d2_OverlayAnimSlotId);
		d2_OverlayAnimSlotId = -1;
		sv_SceneHoverTimer = 0;
	}
	sv_PrevHoveredSceneObject = d2_HoveredSceneObject;
	return;
}
#endif

/* --- sv_ResetSelectionState.c --- */
/* removed conflicting: unsigned short* gm_StartFilteredEntitySearch(int, ...); */
/* removed conflicting: unsigned short* gm_NextEntityQueryMatch(void); */
/* removed conflicting void* gm_QueryEntities(int, int, ...); */
extern int* d2_SelectedItem;
extern char* d2_SelectedBuilding;
extern char* d3_FocusedEntityObject;
/* ADDRESS: GOLDTL 0x00530510 */
/* ADDRESS: GOLD 0x0052ade0 */
/* ADDRESS: GOLDDETL 0x00518e90 */
/* ADDRESS: GOLDDE 0x0052adb0 */
void sv_ResetSelectionState(void)
{
	unsigned short* entity;
	void* visited;
	unsigned short id;

	visited = d2_VisitedBuilding;
	d2_SelectedItem = 0;
	d2_SelectedBuilding = 0;
	sv_SelectionClearedFlag = 0;
	d3_FocusedEntityObject = 0;
	if (visited == 0) {
		entity = (unsigned short*) d2_InteriorBuilding;
		if (entity == 0) {
			entity = gm_StartFilteredEntitySearch(1, 0, 0x44);
		}
	}
	else {
		if (d2_InteriorBuilding == 0) {
			return;
		}
		entity = (unsigned short*) d2_InteriorBuilding;
	}
	if (entity == 0) {
		return;
	}
	sv_SelectionGuardFlag = 0;
	entity = gm_QueryEntities(*(int*) ((char*) entity + 0x5d), 1, 5);
	if (entity == 0) {
		return;
	}
	do {
		id = *entity;
		if ((unsigned char) g_item_def_table[id * 65] == 0x1d) {
			*(int*) ((char*) entity + 0x20) &= 0xfffffffd;
		}
	} while ((entity = gm_NextEntityQueryMatch()) != 0);
}

/* --- sv_HandleObjects.c --- */
/* removed conflicting extern char* d2_SelectedPerson; */
extern char* sv_ClickedObjekt;
extern char* d2_HoveredSceneObject;
extern char* d2_ActiveCameraSceneObject;
/* removed conflicting: extern char* sv_HoveredObjekt; */
extern char* sv_HoveredBuilding;
/* removed conflicting: extern char* sv_HoveredCharacter; */
extern int sv_SelectedInteriorItem;
extern unsigned short* sv_HoveredInteriorItem;
/* removed conflicting: extern char* d2_VisitedBuilding; */
/* removed conflicting: extern char* d2_InteriorBuilding; */
/* removed conflicting: extern char* sv_SelectedBuilding; */
extern int sv_SelectedPersonCount;
extern char sv_SelectionGuardFlag;
extern unsigned short* sv_SelectedObjekt;
extern char* sv_ActiveSceneCharacter;
extern int he_StreifeTargetGroup;
extern int d2_InsideBuildingActive;
/* removed conflicting: extern char* d2_SelectedItem; */
extern char* d2_SelectedBuilding;
extern int io_LeftButtonClicked;
extern short io_ActiveCursorX;
extern int sv_ActiveSceneDialogId;
extern char* lpObjektePROT;
extern char* sv_SelectedCharacter;
extern int main_FrameLoopDepth;
extern int d2_CameraUiFrameLoopDepth;
extern int g_6b5c48;
/* removed dup: extern char* d3_FindSceneObject(int, int, int, char*); */
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
extern void d3snd_PlayObjectClickSound(char*);
extern void sv_ResetSelectionState(void);

#define ENTITY_RESET_STATE_1 ((int) &d2_SelectedPerson)
#define ENTITY_RESET_STATE_2 ((int) &d3_FocusedEntityObject)
#define ENTITY_RESET_FIRST ((int) gm_EntitySlotTable + 0x188)
#define ENTITY_RESET_END ((int) &gm_EntitySlotTable + 0x65588)
#define ENTITY_RESET_STATE_3 ((int) &sv_SelectedPersonCount)

/* ADDRESS: GOLDTL 0x005305a0 */
/* ADDRESS: GOLD 0x0052ae70 */
/* ADDRESS: GOLDDETL 0x00518f20 */
/* ADDRESS: GOLDDE 0x0052ae40 */
void sv_ClearObjectSelection(void)
{
	int p;
	*(int*) ENTITY_RESET_STATE_1 = 0;
	*(int*) ENTITY_RESET_STATE_2 = 0;
	for (p = ENTITY_RESET_FIRST; p < ENTITY_RESET_END; p += 0x21c) {
		*(char*) p = 0;
	}
	*(int*) ENTITY_RESET_STATE_3 = 0;
}

typedef int (*Fn_5305d0)(char*, int, char*, int);

/* Aktualisiert die Szenenauswahl aus den Quickjump-Kontaktfeldern; die
 * Auswahl wird auf die Objektliste abgebildet und neu gezeichnet. */
/* ADDRESS: GOLDTL 0x005305d0 */
/* ADDRESS: GOLD 0x0052aea0 */
/* ADDRESS: GOLDDETL 0x00518f50 */
/* ADDRESS: GOLDDE 0x0052ae70 */
void sv_HandleObjects(void)
{
	char buf[0x80];
	int match;
	char* p;
	char* v;
	int created;
	int flags;
	char* found;
	char* obj;
	Fn_5305d0 handler;

	created = 0;
	match = 0;
	p = 0;
	he_StreifeTargetGroup = 0;
	sv_SelectedObjekt = 0;
	sv_ClickedObjekt = 0;
	sv_ActiveSceneCharacter = 0;
	sv_SelectedInteriorItem = 0;
	if (d2_SelectedPerson != 0 && ((char*) d2_SelectedPerson)[0x188] == 0) {
		d2_SelectedPerson = 0;
	}
	if (d2_InsideBuildingActive != 0) {
		v = d2_VisitedBuilding != 0 ? d2_VisitedBuilding : d2_InteriorBuilding;
		if (v == d2_EnteredBuilding.entity) {
			if (sv_SelectedBuilding == d2_EnteredBuilding.objekt ||
				(d2_InteriorBuilding != 0 && sv_SelectedBuilding == 0 && d2_EnteredBuilding.objekt != 0 &&
				 *(unsigned short*) d2_EnteredBuilding.objekt == 0xfd)) {
				if (d2_EnteredBuilding.name[0] != 0) {
					found = d3_FindSceneObject(0, 0x60, 0, d2_EnteredBuilding.name);
					if (found != 0) {
						d2_HoveredSceneObject = found;
						created = 1;
						d2_InsideBuildingActive = 0;
					}
					else {
						sprintf(
							buf,
							"sv_HandleObjects(): Could not find QuickJump.ContactName: %s",
							d2_EnteredBuilding.name
						);
					}
				}
				d2_InsideBuildingActive = 0;
			}
			if (v == d2_EnteredBuilding.entity &&
				(d2_EnteredBuilding.objekt == 0 || *(unsigned short*) d2_EnteredBuilding.objekt == 0xfd)) {
				if (d2_EnteredBuilding.name[0] != 0) {
					found = d3_FindSceneObject(0, 0x60, 0, d2_EnteredBuilding.name);
					if (found != 0) {
						d2_HoveredSceneObject = found;
						created = 1;
						d2_InsideBuildingActive = 0;
					}
					else {
						sprintf(
							buf,
							"sv_HandleObjects(): Could not find QuickJump.ContactName: %s",
							d2_EnteredBuilding.name
						);
					}
				}
				d2_InsideBuildingActive = 0;
			}
		}
	}
	if ((io_LeftButtonClicked != 0 && d3_ActiveCameraAnimation == 0 && io_ActiveCursorX > d3_ViewportLeft_2 &&
		 io_ActiveCursorX < d3_ViewportRight_2 && io_ActiveCursorY > d3_ViewportTop_2 &&
		 io_ActiveCursorY < d3_ViewportBottom_2 && d2_HoveredWindow == -1 && sv_ActiveSceneDialogId == -1) ||
		created != 0) {
		if (d2_HoveredSceneObject != 0) {
			he_StreifeTargetGroup = (int) sv_HoveredBuilding;
			sv_SelectedObjekt = (unsigned short*) sv_HoveredObjekt;
			sv_ClickedObjekt = d2_HoveredSceneObject;
			sv_ActiveSceneCharacter = sv_HoveredCharacter;
			sv_SelectedInteriorItem = (int) sv_HoveredInteriorItem;
			if (sv_HoveredObjekt != 0) {
				p = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) sv_HoveredObjekt]);
			}
			if (strcmp(d2_HoveredSceneObject, "tp_TUER") == 0 || (p != 0 && *p == 6) || sv_HoveredInteriorItem != 0) {
				match = 1;
			}
#if defined(REBREW_GOLD)
			if ((*(unsigned char*) (d2_HoveredSceneObject + 0x211) & 1) != 0 && match == 0) {
#else
			if ((*(unsigned char*) (d2_HoveredSceneObject + 0x214) & 0x40) != 0 && match == 0) {
#endif
				d3_AnimateCameraToNode(d2_HoveredSceneObject, d3_CameraAnimDuration);
				d2_ActiveCameraSceneObject = d2_HoveredSceneObject;
				if (d2_HoveredSceneObject != 0) {
					obj = *(char**) (d2_HoveredSceneObject + 0x1d4);
					if (obj != 0) {
						handler = *(Fn_5305d0*) (obj + 0x108);
						if (handler != 0) {
							(*handler)(d2_HoveredSceneObject, 2, obj + 0x10c, 0);
						}
					}
				}
				d2_CameraUiFrameLoopDepth = main_FrameLoopDepth;
			}
			sv_SelectedCharacter = d2_HoveredSceneObject;
			if (sv_HoveredCharacter != 0 && sv_HoveredCharacter[8] != 0) {
				flags = gm_GetEntityUiFlags((unsigned short) gm_LocalPlayerSlot, 0, 0, (int) sv_HoveredCharacter);
				sv_ClearObjectSelection();
				if ((flags & 0x800) != 0 && (sv_HoveredCharacter[0x165] != 0x1c ||
											 (*(unsigned char*) (sv_HoveredCharacter + 0x1b4) & 1) == 0)) {
					((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) sv_HoveredCharacter].unk_17c[12] = 1;
					d2_SelectedPerson = (int) sv_HoveredCharacter;
					g_6b5c48 = *(int*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) sv_HoveredCharacter]
									.unk_17c[8];
					sv_SelectedPersonCount = 1;
					d3snd_PlayObjectClickSound(sv_HoveredCharacter);
				}
				g_6b5c48 =
					*(int*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) sv_HoveredCharacter].unk_17c[8];
			}
			if (sv_SelectedPersonCount == 0 && sv_SelectionGuardFlag == 0 && sv_HoveredBuilding != 0 &&
				d2_SelectedItem == 0) {
				d3_FocusedEntityObject = d2_HoveredSceneObject;
			}
			d2_SelectedBuilding = sv_HoveredBuilding;
			d2_SelectedItem = (int*) sv_HoveredObjekt;
			if (sv_HoveredBuilding != 0) {
				d3_FocusedEntityObject = d2_HoveredSceneObject;
			}
			if (sv_HoveredObjekt != 0) {
				p = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) sv_HoveredObjekt]);
				d3_FocusedEntityObject = d2_HoveredSceneObject;
				if (*p == 0x1d) {
					sv_ClearObjectSelection();
					return;
				}
			}
		}
		else if (sv_SelectionGuardFlag == 0) {
			sv_ResetSelectionState();
			return;
		}
	}
}

/* --- ch_CollectContextCharacters.c --- */
void ch_SetVisible(char*, int);

/* SIZE 0x21c */
struct s_7f4ca0_4 {
	char pad[0x184];
	char* d;
	char pad2[0x94];
};

/* ADDRESS: GOLDDETL 0x00519380 */
/* ADDRESS: GOLDDE 0x0052b2a0 */
void ch_CollectContextCharacters(char* building)
{
	struct s_7f4ca0_4** next_slot;
	int slot_index;

	memset(((struct s_7f4ca0_4**) ch_ContextCharacters), 0, sizeof(struct s_7f4ca0_4* [32]));
	if (building != 0) {
		next_slot = ((struct s_7f4ca0_4**) ch_ContextCharacters);
		for (slot_index = 0;
			 slot_index < 768 && (int) next_slot < (int) &((struct s_7f4ca0_4**) ch_ContextCharacters)[31];
			 slot_index++) {
			if (((struct s_7f4ca0_4*) gm_EntitySlotTable)[slot_index].d != 0 &&
				*(int*) (((struct s_7f4ca0_4*) gm_EntitySlotTable)[slot_index].d + 0x2c) == *(int*) (building + 1)) {
				*next_slot++ = &((struct s_7f4ca0_4*) gm_EntitySlotTable)[slot_index];
				if ((int) next_slot > (int) &((struct s_7f4ca0_4**) ch_ContextCharacters)[8]) {
					ch_SetVisible(((struct s_7f4ca0_4*) gm_EntitySlotTable)[slot_index].d, 0);
				}
			}
		}
	}
	else {
		next_slot = ((struct s_7f4ca0_4**) ch_ContextCharacters);
		for (slot_index = 0;
			 slot_index < 768 && (int) next_slot < (int) &((struct s_7f4ca0_4**) ch_ContextCharacters)[31];
			 slot_index++) {
			if (((struct s_7f4ca0_4*) gm_EntitySlotTable)[slot_index].d != 0 &&
				*(int*) (((struct s_7f4ca0_4*) gm_EntitySlotTable)[slot_index].d + 0x2c) == -1) {
				*next_slot++ = &((struct s_7f4ca0_4*) gm_EntitySlotTable)[slot_index];
			}
		}
	}
}

/* --- he_RegisterActionMeta.c --- */

/* SIZE 0x20 */
struct s_7e2ac0 {
	int key;
	char name[16];
	int a;
	int v;
	int w;
};

extern s_7e2ac0 he_ActionJobNames[48];

/* ADDRESS: GOLDDETL 0x00519430 */
/* ADDRESS: GOLDDE 0x0052b350 */
int he_RegisterActionMeta(int key, char* name, int a, int v, int w)
{
	int i;

	for (i = 0; i < 48; i++) {
		if (((struct s_7e2ac0*) he_ActionJobNames)[i].key == 0) {
			if (name != 0) {
				strcpy(((struct s_7e2ac0*) he_ActionJobNames)[i].name, name);
			}
			((struct s_7e2ac0*) he_ActionJobNames)[i].key = key;
			((struct s_7e2ac0*) he_ActionJobNames)[i].a = a;
			((struct s_7e2ac0*) he_ActionJobNames)[i].v = v;
			((struct s_7e2ac0*) he_ActionJobNames)[i].w = w;
			return 1;
		}
	}
	return 0;
}

/* --- he_FindActionMetaName.c --- */

/* SIZE 0x20 */
typedef struct {
	int kind;
	char name[16];
	int timed;
	char pad18[8];
} Job;

extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern s_7e2ac0 he_ActionJobNames[48];
extern float gm_BuildingOpenHours[];
extern float gm_BuildingCloseHours[];

int gm_GetSeason(int* stamp);

/* ADDRESS: GOLDDETL 0x005194a0 */
/* ADDRESS: GOLDDE 0x0052b3c0 */
int he_FindActionMetaName(char* ent, int owner, char* out)
{
	int hour;
	int i;
	float t;

	hour = gm_GetSeason(&(*(int*) &gm_GameTime));
	for (i = 0; ((Job*) he_ActionJobNames)[i].kind != 0; i++) {
		if (((Job*) he_ActionJobNames)[i].kind == *(unsigned char*) (ent + 0x180)) {
			if ((*(unsigned int*) (ent + 0x1cc) & 0x1000000) != 0) {
				break;
			}
			if (*(int*) (ent + 0x16c) != owner) {
				break;
			}
			if (((Job*) he_ActionJobNames)[i].timed != 0) {
				t = ((*(int*) &gm_GameTimeHour) & 0xffff);
				if (!(t < gm_BuildingCloseHours[hour])) {
					break;
				}
				if (!(t >= gm_BuildingOpenHours[hour])) {
					break;
				}
			}
			strcpy(out, ((Job*) he_ActionJobNames)[i].name);
			return 1;
		}
	}
	return 0;
}

/* --- ch_AttachEntityGfxScript.c --- */
int sprintf(char*, const char*, ...);
/* removed dup */
/* removed conflicting: void evt_CallScriptFunction(char*, int, char*); */

/* ADDRESS: GOLDDETL 0x00519570 */
/* ADDRESS: GOLDDE 0x0052b490 */
char* ch_AttachEntityGfxScript(char* ent, int script_id)
{
	char buf[0x80];
	char* script;

	sprintf(buf, "sp_%i", *(int*) (ent + 4));
	script = evt_LoadGfxScript((const char*) script_id);
	if (script != 0) {
		evt_CallScriptFunction(script, 1, buf);
		*(int*) (script + 0xc94) = *(int*) (ent + 0x184);
		*(int*) (*(char**) (ent + 0x184) + 0x28) = *(int*) (script + 0x100);
	}
	return script;
}

/* --- d3_UpdateBuildingSceneScripts.c --- */
#ifdef REBREW_GOLD
extern char* lpObjektePROT;
#endif
typedef struct JobProto {
	unsigned char kind;
	unsigned char rest[0x24c];
} JobProto;

extern float gm_BuildingCloseHours[];
/* removed conflicting: extern int vfs_RootDir; */

extern pos14_7f4c00 gm_GameTime;
extern s_7e2ac0 he_ActionJobNames[48];

int gm_GetSeason(int*);
/* removed conflicting: int cm_GetCommandStatus(unsigned int); */
/* removed conflicting: int evt_FindScriptById(int); */
/* removed conflicting: void evt_RequestScriptExit(void*); */
EVT_SCRIPT_RECORD* evt_LoadScript(char*);
typedef struct VFS_FILE VFS_FILE;
typedef struct VFS_DIR VFS_DIR;
VFS_FILE* vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);
/* removed conflicting: int evt_CallScriptFunction(char*, int, ...); */
void init_GetGebaeudeSceneName(int, char*);

/* ADDRESS: GOLDTL 0x00530c60 */
/* ADDRESS: GOLDDETL 0x005195e0 */
/* ADDRESS: GOLDDE 0x0052b500 */
void d3_UpdateBuildingSceneScripts(unsigned char* building)
{
	int mode;
	int id;
	int stop;
	int hit;
	int j;
	int k;
	int i;
	int hour;
	int n;
	int r;
	int c;
	char* itemdef;
	BUILDING_PROTOTYPE* type_row;
	char* ent;
	char* info;
	char* info2;
	char* p;
	char* h;
	char* s;
	EVT_SCRIPT_RECORD* script;
	void* found;
	char job[0x60];
	char name[0x80];
	char path[0x80];
	char sp[0x80];
	int flags[8];

	itemdef = 0;
	if (sv_SelectedBuilding != 0 && *(unsigned short*) sv_SelectedBuilding != 0xfd) {
		itemdef = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) sv_SelectedBuilding]);
	}
	type_row = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building];
	if ((unsigned int) gm_GameTicks > d3_LastSceneScriptTick + 500) {
		if (d3_ActiveScene != 0) {
			info = *(char**) (d3_ActiveScene + 0x3c8);
			if (info != 0 && *(int*) (info + 0x318) != 0) {
				((void (*)(int, int, int, int)) * (int*) (info + 0x318))(d3_ActiveScene, 6, (int) (info + 0x31c), 0);
			}
		}
		d3_LastSceneScriptTick = gm_GameTicks;
	}
	hour = gm_GetSeason((int*) &gm_GameTime);
	i = 0;
	do {
		ent = ch_ContextCharacters[i];
		if (ent != 0 && (info = *(char**) (ent + 0x184)) != 0 && *(int*) (info + 0x2c) == *(int*) (building + 1) &&
			*(unsigned char*) (ent + 8) > 0 && *(int*) (info + 0x88) == d3_ActiveScene) {
			mode = 0;
			job[0] = 0;
			r = he_FindActionMetaName(ent, (int) building, job);
			if (r != 0) {
				if (type_row->category == 0x0d) {
					if (sv_SelectedBuilding != 0) {
						if (*(unsigned short*) sv_SelectedBuilding == 0x37 &&
							*(int*) (*(char**) (ent + 0x184) + 0x30) == *(int*) (sv_SelectedBuilding + 2)) {
							mode = 1;
						}
						else if (
							*(unsigned short*) sv_SelectedBuilding == 0xfd &&
							*(int*) (*(char**) (ent + 0x184) + 0x30) == *(int*) (sv_SelectedBuilding + 2)
						) {
							p = *(char**) (ent + 0x17c);
							mode = 1;
							if (p != 0 && *(int*) (p + 0xc8) != 0) {
								mode = 0;
							}
						}
					}
					else {
						p = *(char**) (ent + 0x17c);
						mode = 1;
						if (p != 0 && *(int*) (p + 0xc8) != 0) {
							mode = 0;
						}
					}
				}
				else {
					if (type_row->category == 8 && *(unsigned short*) sv_SelectedBuilding == 0xdd &&
						ent[0x180] == 0x15) {
						mode = 1;
					}
					else {
						p = *(char**) (ent + 0x17c);
						mode = 1;
						if (p != 0 && *p == 4 && *(int*) (p + 0xc8) != 0) {
							mode = 0;
						}
					}
				}
			}
			else {
				if (type_row->category == 0x16 && sv_SelectedBuilding != 0 &&
					*(unsigned short*) sv_SelectedBuilding == 0x120 &&
					*(int*) (*(char**) (ent + 0x184) + 0x30) == *(int*) (sv_SelectedBuilding + 2) &&
					(*(unsigned int*) (ent + 0x1c8) & 0x1000) == 0) {
					strcpy(job, "besucher");
					mode = 1;
				}
				else if (
					type_row->category == 1 && *(char**) (ent + 0x170) == (char*) building &&
					(*(unsigned int*) (ent + 0x1c8) & 0x1000) == 0
				) {
					strcpy(job, "bewohner");
					mode = 1;
				}
				else if (
					ent[0x180] == 0 && *(char**) (ent + 0x16c) == (char*) building &&
					*(int*) (*(char**) (ent + 0x184) + 0x28) == -1
				) {
					if (ent[0x164]) {
						strcpy(job, "meister");
					}
					else if (ent[0x165] == 0x1c && (*(unsigned char*) (ent + 0x1b4) & 1)) {
						strcpy(job, "faulenzen");
					}
					else {
						strcpy(job, "pause");
					}
					mode = 1;
				}
			}
			if (ent[0x165] == 0x1c && (*(unsigned char*) (ent + 0x1b4) & 1) &&
				*(int*) (*(char**) (ent + 0x184) + 0x28) == -1) {
				strcpy(job, "faulenzen");
				mode = 1;
			}
			if (mode && job[0] != 0) {
				info = *(char**) (ent + 0x184);
				if (*(int*) (info + 0x28) != -1 && evt_FindScriptById(*(int*) (info + 0x28)) != 0) {
					/* already running */
				}
				else if (*(int*) (info + 0x28) == -1) {
					k = 0;
					while (k < 8) {
						flags[k] = 1;
						k += 1;
					}
					for (j = 0; j < 32; j++) {
						info2 = ch_ContextCharacters[j];
						if (info2 != 0 && (info2 = *(char**) (info2 + 0x184)) != 0 &&
							(id = *(int*) (info2 + 0x28)) != -1 && (h = (char*) evt_FindScriptById(id)) != 0 &&
							(s = strstr(h, job)) != 0) {
							n = strlen(job);
							c = s[n] - '0';
							if (c < 0 || c > 9) {
								break;
							}
							flags[c] = 0;
						}
					}
					k = 0;
					while (k < 8) {
						if (flags[k]) {
							break;
						}
						k += 1;
					}
					if (ent[0x180] == 0x16) {
						strcpy(name, "Training_Allgemein");
					}
					else {
						if (itemdef == 0) {
							init_GetGebaeudeSceneName(*building, name);
						}
						else {
							strcpy(name, itemdef + 1);
						}
					}
					sprintf(path, "%slocations\\%s\\%s%i_%s.esc", evt_ScriptPath, name, job, k, name);
					if (!vfs_LookupPath(path, (VFS_DIR*) vfs_RootDir, (VFS_DIR**) &found)) {
						sprintf(path, "%slocations\\%s\\%s0_%s.esc", evt_ScriptPath, name, job, name);
					}
					if (vfs_LookupPath(path, (VFS_DIR*) vfs_RootDir, (VFS_DIR**) &found)) {
						sprintf(sp, "sp_%i", *(int*) (ent + 4));
						script = evt_LoadScript(path);
						if (script != 0) {
							evt_CallScriptFunction((char*) script, 1, sp);
							script->f_c94 = (int) info;
							*(int*) (info + 0x28) = script->f_100;
						}
					}
				}
			}
			else {
				stop = 0;
				if (*(char**) (ent + 0x16c) == (char*) building && (info = *(char**) (ent + 0x184)) != 0 &&
					(id = *(int*) (info + 0x28)) != -1) {
					if (ent[0x180] == 0 || (float) (gm_GameTime.b & 0xffff) > gm_BuildingCloseHours[hour]) {
						stop = 1;
					}
					p = *(char**) (ent + 0x17c);
					if ((p != 0 && *p == 4 && *(int*) (p + 0xc8) != 0) || stop) {
						hit = 0;
						h = (char*) evt_FindScriptById(id);
						if (h != 0) {
							for (j = 0; j < 48; j++) {
								if (hit) {
									break;
								}
								if (he_ActionJobNames[j].key != 0 && *(char*) he_ActionJobNames[j].pad != 0 &&
									strstr(h, (char*) he_ActionJobNames[j].pad) != 0) {
									hit = 1;
								}
							}
							if (hit) {
								evt_RequestScriptExit(h);
							}
						}
					}
				}
			}
		}
		i += 1;
	} while (i < 0x20);
}

/* --- evt_WaitForScriptExit.c --- */
/* removed dup */
/* removed conflicting: void main_RunFrameLoop(int, unsigned int); */

/* ADDRESS: GOLDDETL 0x00519c50 */
/* ADDRESS: GOLDDE 0x0052bb70 */
void evt_WaitForScriptExit(int script_id)
{
	unsigned int fl;
	char* script;

	fl = ((*(unsigned int*) &main_LoopFlags) & 0xffffff3f) | 0x100200;
	for (script = evt_FindScriptById(script_id); script != 0 && (script[0x124] & evt_SCRIPT_RUNNING) != 0;
		 script = evt_FindScriptById(script_id)) {
		main_RunFrameLoop(0, fl);
	}
}

/* --- he_RedirectStreifeSelection.c --- */

/* SIZE 0xf8: stack message sent through cm_SendCopyEntityData */
typedef struct {
	int h0;
	unsigned char kind;
	char p5[3];
	int owner;
	char pc[0x2a];
	unsigned char flag36;
	char p37[0x21];
	int v58;
	int v5c;
	char p60[0x10];
	int ids[4];
	char p80[0x78];
} STREIFE_REDIRECT_MSG;
/* removed dup */
void cm_SendCancelCharacterActions(int);
void ch_StartMovement(int, int, int, int, int, int);
/* removed conflicting: int cm_SendSetHE(int, char*); */
void cm_SendCopyEntityData(void*);

/* SIZE 0x21c: the fields of an entity record used here */
typedef struct {
	unsigned short entity_index; /* +0x000 */
	char p2[2];
	int entity_id; /* +0x004 */
	char p8[0x164];
	int home_building; /* +0x16c */
	char p170[0xc];
	char* action; /* +0x17c */
	char p180[8];
	char selected; /* +0x188 */
	char p189[0x93];
} STREIFE_ENTITY;

#define ROW_INDEX(n) (((STREIFE_ENTITY*) gm_EntitySlotTable)[n].entity_index)
#define ROW_ID(n) (((STREIFE_ENTITY*) gm_EntitySlotTable)[n].entity_id)
#define ROW_HOME(n) (((STREIFE_ENTITY*) gm_EntitySlotTable)[n].home_building)
#define ROW_ACTION(n) (((STREIFE_ENTITY*) gm_EntitySlotTable)[n].action)
#define ROW_SELECTED(n) (((STREIFE_ENTITY*) gm_EntitySlotTable)[n].selected)

/* ADDRESS: GOLD 0x0052bbf0 */
/* ADDRESS: GOLDTL 0x00531320 */
/* ADDRESS: GOLDDETL 0x00519ca0 */
/* ADDRESS: GOLDDE 0x0052bbc0 */
void he_RedirectStreifeSelection(void)
{
	STREIFE_REDIRECT_MSG msg;
	int done;
	int state;
	int first;
	char* hit;
	int n;
	int* cursor;
	int count;
	OBJECT_INSTANCE* r;
	int i;

	count = 0;
	done = 0;
	state = 0;
	hit = 0;
	first = 0;
	msg.kind = 0;
	cursor = msg.ids;
	for (n = 0; n < 0x300; n++) {
		if (done) {
			break;
		}
		if (ROW_SELECTED(n) != 0) {
			if (state == 0) {
				if (ROW_ACTION(n) != 0 && ROW_HOME(n) != 0) {
					state = 0x43;
					hit = ROW_ACTION(n);
					if (*ROW_ACTION(n) == 'C') {
						if (ROW_HOME(n) != he_StreifeTargetGroup) {
							msg.kind = 'C';
							msg.flag36 = 2;
							first = ROW_HOME(n);
							msg.owner = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
							msg.v58 = *(int*) (he_StreifeTargetGroup + 1);
							msg.v5c = *(int*) (ROW_HOME(n) + 1);
							*cursor++ = ROW_ID(n);
							count++;
							for (i = count; i < 4; i++) {
								cursor[i - count] = -1;
							}
							for (i = 0; i < 4; i++) {
								if (*(int*) (hit + 0xc4 + i * 4) == ROW_ID(n)) {
									*(int*) (hit + 0xc4 + i * 4) = -1;
									break;
								}
							}
						}
						else {
							r = gm_QueryEntities(*(int*) (he_StreifeTargetGroup + 0x5d), 1, 0, 0x146);
							for (i = 0; i < 4; i++) {
								if (*(int*) (hit + 0xc4 + i * 4) == ROW_ID(n)) {
									*(int*) (hit + 0xc4 + i * 4) = -1;
									break;
								}
							}
							((void (*)(char*, int, int, int))
								 he_AssignActionSlot)((char*) he_StreifeTargetGroup, 0, ROW_INDEX(n), 0);
							cm_SendCancelCharacterActions(ROW_ID(n));
							ch_StartMovement(ROW_ID(n), *(int*) (he_StreifeTargetGroup + 1), r->entity_id.s32, 0, 0, 0);
						}
					}
				}
			}
			else if (state == 0x43 && ROW_HOME(n) == first && ROW_ACTION(n) == hit) {
				if (ROW_HOME(n) != he_StreifeTargetGroup) {
					*cursor = ROW_ID(n);
					count++;
					cursor++;
					for (i = 0; i < 4; i++) {
						if (*(int*) (hit + 0xc4 + i * 4) == ROW_ID(n)) {
							*(int*) (hit + 0xc4 + i * 4) = -1;
							break;
						}
					}
					if (count > 3) {
						done = 1;
					}
				}
				else {
					r = gm_QueryEntities(*(int*) (he_StreifeTargetGroup + 0x5d), 1, 0, 0x146);
					for (i = 0; i < 4; i++) {
						if (*(int*) (hit + 0xc4 + i * 4) == ROW_ID(n)) {
							*(int*) (hit + 0xc4 + i * 4) = -1;
							break;
						}
					}
					((void (*)(char*, int, int, int))
						 he_AssignActionSlot)((char*) he_StreifeTargetGroup, 0, ROW_INDEX(n), 0);
					cm_SendCancelCharacterActions(ROW_ID(n));
					ch_StartMovement(ROW_ID(n), *(int*) (he_StreifeTargetGroup + 1), r->entity_id.s32, 0, 0, 0);
				}
			}
			ROW_SELECTED(n) = 0;
		}
	}
	if (hit != 0) {
		((int (*)(int, char*)) cm_SendSetHE)(*(int*) (hit + 0x70), hit);
	}
	if (msg.kind != 0) {
		cm_SendCopyEntityData(&msg);
	}
}

/* --- sv_UpdateObjectSelection.c --- */

/* SIZE 0x2c */
typedef struct {
	float ox;
	float oy;
	float oz;
	int pad0c;
	float sx;
	float sy;
	float sz;
	int pad1c;
	int n;
	int* cells;
	unsigned char* data;
} SELECTION_SCENE_MAP;

/* SIZE 0x1c */
typedef struct {
	int id;
	char pad4[0x18];
} SELECTION_MAP_CELL;

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	short pad2;
	int handle;
	char f8;
	char pad9[0x163];
	int f16c;
	char pad170[0x14];
	char* owner;
	char flag;
	char pad189[3];
	int f18c;
	char pad190[0x8c];
} SELECTION_ENTITY_SLOT;

/* removed conflicting: extern int sv_ClickedObjekt; */

/* removed conflicting: void* evt_FindScriptById(int); */
/* removed conflicting: int evt_RequestScriptExit(char*); */
char d3sm_RaycastScreenPoint(int, int, int, int*, int*);
void d2_AddDisplayCounter(int key, int amt);
void ResetDisplayCounters(void);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
/* removed conflicting: int init_EnsureObjektSceneContext(char*); */
int init_AllocateGebaeudeSceneSlot(unsigned char*);

/* ADDRESS: GOLDTL 0x00531620 */
/* ADDRESS: GOLDDETL 0x00519fa0 */
/* ADDRESS: GOLDDE 0x0052bec0 */
void sv_UpdateObjectSelection(void)
{
	SELECTION_SCENE_MAP* volatile map;
	SELECTION_ENTITY_SLOT* s;
	char* ent;
	char** pp;
	char* p;
	char* e;
	char* f;
	int one;
	union {
		char buf[0x80];
		int offs[9][2];
	} u;
	int a;
	int b;
	int ix;
	int iy;
	int k;
	int cell;
	SELECTION_SCENE_MAP* m;
	int idx;
	int ei;
	int w;

	b = -1;
	a = -1;
	ent = 0;
	one = 1;
	map = *(SELECTION_SCENE_MAP**) ((char*) d3_ActiveScene + 0xb0);
	if (d2_VisitedBuilding != 0) {
		ent = d2_VisitedBuilding;
	}
	else if (d2_InteriorBuilding != 0) {
		ent = (char*) d2_InteriorBuilding;
	}
	if (io_LeftButtonDoubleClicked != 0) {
		goto L684;
	}
	if (d3_SelectionBoxActive != 0) {
		d3snd_PlaySelectedObjectClickSound();
		d3_ClearSelectionBox();
		if (io_LeftButtonDoubleClicked != 0) {
			goto L684;
		}
	}
	goto L6d3;

L684:
	if (io_RightButtonHeld == 0) {
		if (d3_SelectionBoxActive == 0 && CursorOsBypass != 0 && d2_HoveredWindow == -1 && ent != 0 &&
			*(unsigned short*) (ent + 0x27) == gm_LocalPlayerSlot) {
			d3_BeginSelectionBox();
		}
		goto La5d;
	}

L6d3:
	if (sv_SelectedPersonCount == 0) {
		goto La5d;
	}
	if (sv_SelectedInteriorItem != 0) {
		goto L192f;
	}
	if (sv_ClickedObjekt != 0) {
		goto La50;
	}
	if ((*(int*) &sv_SelectedObjekt) != 0) {
		goto La50;
	}
	if (he_StreifeTargetGroup != 0) {
		he_RedirectStreifeSelection();
		goto La5d;
	}
	if (map == 0 || ent == 0 || io_LeftButtonClicked == 0 || d2_HoveredWindow != -1) {
		goto La5d;
	}
	k = 0;
	for (idx = 0; idx < 0x300; idx++) {
		s = &((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx];
		if (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].flag == 0) {
			continue;
		}
		if (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].f8 == 0) {
			continue;
		}
		if ((gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, 0, (int) s) & 0x800) == 0) {
			continue;
		}
		if (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].owner == 0) {
			continue;
		}
		cell = 0;
		u.offs[0][0] = 0;
		u.offs[0][1] = 0;
		u.offs[1][0] = -1;
		u.offs[1][1] = 0;
		u.offs[2][0] = -1;
		u.offs[2][1] = -1;
		u.offs[3][0] = 0;
		u.offs[3][1] = -1;
		u.offs[4][0] = one;
		u.offs[4][1] = -1;
		u.offs[5][0] = one;
		u.offs[5][1] = 0;
		u.offs[6][0] = one;
		u.offs[6][1] = one;
		u.offs[7][0] = 0;
		u.offs[7][1] = one;
		u.offs[8][0] = -1;
		u.offs[8][1] = one;
		if (d3sm_RaycastScreenPoint((int) map, io_ActiveCursorX, io_ActiveCursorY, &b, &a) != 0) {
			m = map;
			for (;;) {
				ix = (int) (u.offs[k][0] * (50.0 / m->sx) + b);
				iy = (int) (u.offs[k][1] * (50.0 / m->sz) + a);
				if (ix < m->n && iy < m->n) {
					cell = ((SELECTION_MAP_CELL*) map->cells)[m->n * iy + ix].id;
				}
				k++;
				if (k >= 8) {
					ix = b;
					iy = a;
					break;
				}
				if (ix < 0 || ix >= m->n || iy < 0 || iy >= m->n || cell == 0 || cell == 0xd) {
					continue;
				}
				break;
			}
			if (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].f16c != 0) {
				((void (*)(int, int, int, int)) he_AssignActionSlot)(
					((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].f16c,
					0,
					((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].id,
					0
				);
			}
			f = ((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].owner;
			w = *(int*) (f + 0x28);
			if (w != -1) {
				f = evt_FindScriptById(w);
				if (f != 0) {
					evt_RequestScriptExit(f);
				}
			}
			cm_RequestWalkOnPath(
				((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].handle,
				ix,
				iy,
				d3_CurrentContextIndex
			);
		}
	}
	if (sv_SelectedInteriorItem == 0) {
		goto La50;
	}

L192f:
	if (map == 0 || io_LeftButtonClicked == 0 || d2_HoveredWindow != -1) {
		goto La50;
	}
	ei = -1;
	sprintf(u.buf, "dummy_%s", (char*) sv_ClickedObjekt + 8);
	if (d3_FindSceneObject((char*) sv_ClickedObjekt, 0x100, 0, u.buf) == 0) {
		strcpy(u.buf, (char*) sv_ClickedObjekt);
	}
	for (pp = ch_ContextCharacters; (int) pp < (int) (ch_ContextCharacters + 32); pp++) {
		e = *pp;
		p = 0;
		if (e == 0) {
			continue;
		}
		if (e[0x188] == 0) {
			continue;
		}
		cm_SendCancelCharacterActions(*(int*) (e + 4));
		if (*(int*) (e + 0x16c) != 0) {
			((void (*)(int, int, int, int)) he_AssignActionSlot)(*(int*) (e + 0x16c), 0, *(unsigned short*) e, 0);
		}
		if (*(unsigned short*) sv_SelectedInteriorItem != 0xfd) {
			ei = init_EnsureObjektSceneContext((char*) sv_SelectedInteriorItem);
		}
		else if (d2_InteriorBuilding != 0) {
			ei = init_AllocateGebaeudeSceneSlot(d2_InteriorBuilding);
		}
		else if (d2_VisitedBuilding != 0) {
			ei = 0;
		}
		if (d2_InteriorBuilding != 0) {
			p = (char*) d2_InteriorBuilding;
		}
		else if (d2_VisitedBuilding != 0) {
			p = d2_VisitedBuilding;
		}
		if (ei >= 0) {
			cm_RequestUseGate(*(int*) (e + 4), *(int*) (p + 1), *(int*) ((char*) sv_SelectedInteriorItem + 2));
		}
	}
	sv_ClearObjectSelection();
	sv_SelectedInteriorItem = 0;

La50:
	if (he_StreifeTargetGroup != 0) {
		he_RedirectStreifeSelection();
	}

La5d:
	sv_SelectedPersonCount = 0;
	ResetDisplayCounters();
	for (idx = 0; idx < 0x300; idx++) {
		e = ((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].owner;
		if (e != 0) {
			if (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].flag != sv_EntityGreyTintFlags[idx] &&
				(*(unsigned char*) (e + 0x8c) & 0x40) == 0) {
				if (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].flag != 0) {
					d3_SetObjectGreyTint(*(int*) (e + 0x34), one);
				}
				else {
					d3_SetObjectGreyTint(*(int*) (e + 0x34), 0);
				}
			}
			if (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].flag != 0) {
				if (sv_SelectedPersonCount == 0) {
					d2_SelectedPerson = (int) &((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx];
				}
				sv_SelectedPersonCount = sv_SelectedPersonCount + 1;
				f = (char*) ((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].f16c;
				if (f != 0 &&
					*(int*) (f + 1) == *(int*) (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].owner + 0x2c) &&
					!(d2_InteriorBuilding == 0 &&
					  (sv_SelectedBuilding == 0 || *(unsigned short*) sv_SelectedBuilding == 0x120))) {
					d2_AddDisplayCounter(((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].f18c, one);
				}
			}
		}
		sv_EntityGreyTintFlags[idx] = ((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].flag;
	}
	if (io_RightButtonReleased != 0 && sv_SelectedPersonCount != 0) {
		sv_ClearObjectSelection();
	}
}

/* --- gm_UpdateGraveyardFlags.c --- */
/* removed conflicting char* gm_NextEntityQueryMatch(void); */

/* SIZE 0x21c */
struct s_7f4ca0_5 {
	unsigned short id;
	char kind;
	char pad[0x169];
	char* p;
	char pad2[0x44];
	unsigned char flags;
	char pad3[0x67];
};

/* removed conflicting char* gm_QueryEntities(int, int, int, int, int); */

/* ADDRESS: GOLDDETL 0x0051a500 */
/* ADDRESS: GOLDDE 0x0052c420 */
void gm_UpdateGraveyardFlags(void)
{
	char* e;
	int i;

	for (e = gm_QueryEntities(0, 2, 7, 4, 0x1d); e != 0; e = gm_NextEntityQueryMatch()) {
		*(int*) (e + 0x20) = 0;
		for (i = 0; i < 768; i++) {
			if (((struct s_7f4ca0_5*) gm_EntitySlotTable)[i].id != 0xffff &&
				((struct s_7f4ca0_5*) gm_EntitySlotTable)[i].kind == 1 &&
				((struct s_7f4ca0_5*) gm_EntitySlotTable)[i].p != 0 &&
				*(int*) (((struct s_7f4ca0_5*) gm_EntitySlotTable)[i].p + 1) == ((OBJECT_INSTANCE*) e)->f_1c.s32 &&
				(((struct s_7f4ca0_5*) gm_EntitySlotTable)[i].flags & 1) != 0) {
				*(int*) (e + 0x20) |= 1;
			}
		}
	}
}

/* --- d2_ClearHoverTooltipSlot.c --- */
extern char d2_HoverTooltipSlots[];

/* ADDRESS: GOLD 0x0052c4d0 */
/* ADDRESS: GOLDTL 0x00531c00 */
/* ADDRESS: GOLDDETL 0x0051a580 */
/* ADDRESS: GOLDDE 0x0052c4a0 */
void d2_ClearHoverTooltipSlot(int value)
{
	int i;
	int cursor;

	for (i = 0, cursor = (int) d2_HoverTooltipSlots; cursor < (int) d2_HoverTooltipSlots + 0x4300;
		 cursor += 0x10c, i++) {
		if (*(int*) cursor == value) {
			*(int*) ((int) d2_HoverTooltipSlots + i * 268) = 0;
			return;
		}
	}
}

/* --- d2_SetHoverTooltip.c --- */

/* SIZE 0x10c */
struct s_7e6060 {
	int a;
	int t;
	char* o;
	char name[0x100];
};

extern struct s_7e6060 d2_HoverTooltipEntries[64];

/* removed conflicting: void d2_ClearHoverTooltipSlot(void); */

/* ADDRESS: GOLDDETL 0x0051a5c0 */
/* ADDRESS: GOLDDE 0x0052c4e0 */
void d2_SetHoverTooltip(char* obj, int text_id, char* name)
{
	int i;
	int k;
	struct s_7e6060* slot;

	if (obj == 0) {
		return;
	}
	if (*(char**) (obj + 0x88) != ((char*) d3_ActiveScene)) {
		return;
	}
	for (i = 0; i < 64; i++) {
		if (d2_HoverTooltipEntries[i].o == obj) {
			return;
		}
	}
	for (k = 0; k < 64; k++) {
		if (d2_HoverTooltipEntries[k].o == 0) {
			break;
		}
	}
	if (k >= 64) {
		int now;

		now = gm_GameTicks;
		k = -1;
		for (i = 0; i < 64; i++) {
			if (d2_HoverTooltipEntries[i].t < now) {
				k = i;
			}
		}
		if (k == -1) {
			return;
		}
	}
	slot = &d2_HoverTooltipEntries[k];
	slot->t = gm_GameTicks;
	slot->o = obj;
	slot->a = text_id;
	*(void**) (obj + 0x228) = (void*) d2_ClearHoverTooltipSlot;
	if (name != 0) {
		strcpy(slot->name, name);
	}
	else {
		slot->name[0] = 0;
	}
}

/* --- d2_UpdateHoverTooltip.c --- */
#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
typedef D3_OBJECT_VIEW_GOLD SCENE_OBJECT_VIEW;
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef D3_OBJECT_VIEW_TL SCENE_OBJECT_VIEW;
#endif

/* Selects the hovered object from the cursor selection and sends its action code as text to the tooltip channel. */

/* removed conflicting: extern int sv_HoveredCharacter; */
/* removed conflicting: extern int d2_HoveredSceneObject; */
/* removed conflicting: extern int d2_VisitedBuilding; */
/* removed conflicting: extern int d2_InteriorBuilding; */
/* removed conflicting: extern short* sv_SelectedBuilding; */
/* removed conflicting: extern int sv_HoveredObjekt; */
extern int io_LeftButtonClicked;
extern int hst_DueEventReadOffset;
extern char* txt_TextEntries[];
extern char str_empty[];

/* removed conflicting: unsigned short gm_RandomMod(int a); */
/* removed dup */
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
int ch_FindCharacterByKey(int a, ...);
int gm_MapEntityToCategorySlot(int a);
int gm_MapEntityStatRange(int a);
BUILDING_RECORD* gm_SearchTable67(int a);
ENTITY_SLOT* gm_LookupEntityRecordById(int a);
float gm_GetCityStatsSummary(char* p);
float gm_GetBuildingLevelRatio(void);

struct Building_531d20 {
	unsigned char class_id;
	char pad1[0x24c];
};
/* ADDRESS: GOLDTL 0x00531d20 */
/* ADDRESS: GOLDDETL 0x0051a6a0 */
/* ADDRESS: GOLDDE 0x0052c5c0 */
void d2_UpdateHoverTooltip(void)
{
	int id;
	int idx;
	float f[10];
	char text[0x200];
	unsigned char* sel;
	struct Building_531d20* kind;
	unsigned char* ent;
	ENTITY_SLOT* idp;
	char** names;
	int rec;
	int obj;
	int i;
	int n;
	char mode;
	int action;

	if (sv_HoveredCharacter == 0) {
		if (d2_HoveredSceneObject == 0) {
			return;
		}
		if (((SCENE_OBJECT_VIEW*) d2_HoveredSceneObject)->scene_kind != 2) {
			return;
		}
		if (sv_HoveredObjekt != 0) {
			return;
		}
	}
	if (io_LeftButtonClicked == 0) {
		return;
	}
	sel = 0;
	kind = 0;
	if (d2_VisitedBuilding != 0) {
		sel = (unsigned char*) d2_VisitedBuilding;
	}
	else if (d2_InteriorBuilding != 0) {
		sel = (unsigned char*) d2_InteriorBuilding;
	}
	if (sel != 0) {
		kind = &((struct Building_531d20*) lpGebaeudePROT)[*sel];
	}
	if (sv_HoveredCharacter == 0 ||
		(gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, 0, (int) sv_HoveredCharacter), sv_HoveredCharacter == 0)) {
		rec = d2_HoveredSceneObject != 0 ? ch_FindCharacterByKey((int) d2_HoveredSceneObject) : 0;
	}
	else {
		rec = *(int*) (sv_HoveredCharacter + 0x184);
	}
	if (rec != 0 && (*(unsigned char*) (rec + 4) & 1) == 0) {
		return;
	}
	if (sel != 0 && !(kind->class_id == 0x16 && *(short*) sv_SelectedBuilding == 0x120) && kind->class_id != 0x0f) {
		return;
	}
	gm_RandomMod(4);
	id = -1;
	text[0] = str_empty[0];
	for (i = 1; i < 0x200; i++) {
		text[i] = 0;
	}
	obj = -1;
	if (sv_HoveredCharacter != 0) {
		mode = 1;
		if (*(unsigned char*) (sv_HoveredCharacter + 0x164) != 0) {
			i = gm_MapEntityStatRange(*(unsigned char*) (sv_HoveredCharacter + 0x164));
		}
		else if (*(unsigned char*) (sv_HoveredCharacter + 0x165) != 0) {
			i = gm_MapEntityToCategorySlot(*(unsigned char*) (sv_HoveredCharacter + 0x165));
		}
		else {
			goto set_idx_00531d20;
		}
		if (i == 0x0b || i == 0x0c) {
			mode = 0;
			idx = gm_RandomMod(4) + 1;
		}
		else {
		set_idx_00531d20:
			idx = gm_RandomMod(4) + 1;
		}
		if (mode == 0 && idx == 3) {
			idx = 4;
		}
		rec = *(int*) (sv_HoveredCharacter + 0x17c);
		if (rec != 0) {
			idx = -1;
			action = *(unsigned char*) (sv_HoveredCharacter + 0x180);
			switch (action) {
			case 0x49:
				ent = (unsigned char*) gm_SearchTable67(*(int*) (rec + 0xac));
				if (ent != 0) {
					io_FormatTextBuffer(
						text,
						0x124a + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) *(unsigned short*) (ent + 0x27),
						ent
					);
				}
				break;
			case 0x44:
				ent = (unsigned char*) gm_SearchTable67(*(int*) (rec + 0xac));
				if (ent != 0) {
					io_FormatTextBuffer(
						text,
						0x1259 + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) *(unsigned short*) (ent + 0x27),
						ent
					);
				}
				break;
			case 0x28:
				io_FormatTextBuffer(text, 0x124d + (gm_RandomMod(3) & 0xffff));
				break;
			case 0x3c:
				idp = gm_LookupEntityRecordById(*(int*) (rec + 0xac));
				if (idp != 0) {
					io_FormatTextBuffer(
						text,
						0x1253 + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) idp->entity_index.u16
					);
				}
				break;
			case 0x14:
				if (*(int*) (sv_HoveredCharacter + 0x16c) != 0) {
					ent = *(unsigned char**) (sv_HoveredCharacter + 0x16c);
					if (((struct Building_531d20*) lpGebaeudePROT)[*ent].class_id == 0x20) {
						io_FormatTextBuffer(text, 0x1286 + (gm_RandomMod(3) & 0xffff));
					}
					else {
						io_FormatTextBuffer(text, 0x1256 + (gm_RandomMod(3) & 0xffff));
					}
				}
				break;
			case 0x19:
				ent = (unsigned char*) gm_SearchTable67(*(int*) (rec + 0xac));
				if (ent != 0) {
					io_FormatTextBuffer(
						text,
						0x125c + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) *(unsigned short*) (ent + 0x27),
						ent
					);
				}
				break;
			case 0x62:
				io_FormatTextBuffer(text, 0x125f + (gm_RandomMod(3) & 0xffff));
				break;
			case 0x18:
				idp = gm_LookupEntityRecordById(*(int*) (rec + 0xc4));
				if (idp != 0) {
					io_FormatTextBuffer(
						text,
						0x1262 + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) idp->entity_index.u16
					);
				}
				break;
			case 0x40:
				ent = (unsigned char*) gm_SearchTable67(*(int*) (rec + 0xac));
				if (ent != 0 && *(unsigned short*) (ent + 0x27) != 0xffff) {
					io_FormatTextBuffer(
						text,
						0x1265 + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) *(unsigned short*) (ent + 0x27),
						ent
					);
				}
				break;
			case 0x43:
				io_FormatTextBuffer(text, 0x1268 + (gm_RandomMod(3) & 0xffff));
				break;
			case 0x61:
				io_FormatTextBuffer(text, 0x126b + (gm_RandomMod(3) & 0xffff));
				break;
			case 0x48:
				io_FormatTextBuffer(text, 0x126e + (gm_RandomMod(3) & 0xffff));
				break;
			case 0x64:
				ent = (unsigned char*) gm_SearchTable67(*(int*) (rec + 0xb0));
				if (ent != 0) {
					io_FormatTextBuffer(
						text,
						0x1271 + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) *(unsigned short*) (ent + 0x27),
						ent
					);
				}
				break;
			case 0x65:
				io_FormatTextBuffer(text, 0x1274 + (gm_RandomMod(3) & 0xffff));
				break;
			case 0x1a:
				idp = gm_LookupEntityRecordById(*(int*) (rec + 0xb4));
				if (idp != 0) {
					io_FormatTextBuffer(
						text,
						0x1277 + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) idp->entity_index.u16
					);
				}
				break;
			case 0x3f:
			case 0x75:
				ent = (unsigned char*) gm_SearchTable67(*(int*) (rec + 0xac));
				if (ent != 0) {
					io_FormatTextBuffer(
						text,
						0x1250 + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) *(unsigned short*) (ent + 0x27),
						ent
					);
				}
				break;
			case 0x89:
				idp = gm_LookupEntityRecordById(*(int*) (rec + 0xb0));
				if (idp != 0) {
					io_FormatTextBuffer(
						text,
						0x127a + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) idp->entity_index.u16
					);
				}
				break;
			case 0x8e:
				io_FormatTextBuffer(text, 0x127d + (gm_RandomMod(3) & 0xffff));
				break;
			case 0xa1:
				io_FormatTextBuffer(text, 0x1280 + (gm_RandomMod(3) & 0xffff));
				break;
			case 0x8c:
				if (*(int*) (sv_HoveredCharacter + 0x16c) != 0) {
					unsigned char* bp;
					ent = *(unsigned char**) (sv_HoveredCharacter + 0x16c);
					bp = lpGebaeudePROT + *ent * 0x24d;
					if (*bp == 0x1d) {
						io_FormatTextBuffer(text, 0x1283 + (gm_RandomMod(3) & 0xffff));
					}
					else if (*bp == 0x1f) {
						io_FormatTextBuffer(text, 0x1289 + (gm_RandomMod(3) & 0xffff));
					}
				}
				break;
			default:
				idx = gm_RandomMod(4) + 1;
				if (mode == 0 && idx == 3) {
					idx = 4;
				}
				break;
			}
		}
	}
	else {
		idx = gm_RandomMod(4) + 1;
	}
	if (idx >= 0 && idx <= 4) {
		obj = idx * 0xf + 0x11e9;
		id = obj;
	}
	if ((short) gm_RandomMod(2) == 0) {
		if (he_StartHandlungSearch(1, 0, 0x52) != 0) {
			idx = 5;
		}
	}
	gm_GetCityStatsSummary((char*) f);
	switch (idx) {
	case 1:
		obj = ((f[1] * 5.0) * 3.0 + id);
		obj += gm_RandomMod(3) & 0xffff;
		break;
	case 2:
		obj = ((gm_GetBuildingLevelRatio() * 5.0) * 3.0 + id);
		obj += gm_RandomMod(3) & 0xffff;
		break;
	case 3:
		obj = ((f[2] * 5.0) * 3.0 + id);
		obj += gm_RandomMod(3) & 0xffff;
		break;
	case 4:
		obj = ((f[0] * 5.0) * 3.0 + id);
		obj += gm_RandomMod(3) & 0xffff;
		break;
	case 5:
		if (hst_DueEventReadOffset != -1) {
			n = 1;
			names = &txt_TextEntries[hst_DueEventReadOffset - 4];
			do {
				if (**names == 0) {
					break;
				}
				n++;
				names++;
			} while (n < 5);
			obj = ((gm_RandomMod(n - 1) & 0xffff) - 5) + hst_DueEventReadOffset;
		}
		break;
	}
	if (sv_HoveredCharacter != 0) {
		if (obj != -1) {
			d2_SetHoverTooltip(*(char**) (sv_HoveredCharacter + 0x184), obj, 0);
			return;
		}
		if (text[0] != 0) {
			d2_SetHoverTooltip(*(char**) (sv_HoveredCharacter + 0x184), 0, text);
		}
		return;
	}
	if (d2_HoveredSceneObject != 0) {
		d2_SetHoverTooltip((char*) ch_FindCharacterByKey((int) d2_HoveredSceneObject), obj, 0);
	}
}

/* --- d2_RenderHoverTooltips.c --- */
#if !defined(REBREW_GOLD)

/* SIZE 0x10c */
/* removed dup struct s_7e6060 */

extern /* removed dup d2_HoverTooltipEntries */

	/* removed conflicting: void d2_SelectFont(int); */
	char
	d3_GetObjectScreenRect(void*, int*);
/* removed conflicting: void d2_DrawWordWrappedText(int, int, int, int, int, char*, int); */

/* ADDRESS: GOLDTL 0x00532650 */
/* ADDRESS: GOLDDETL 0x0051afd0 */
void d2_RenderHoverTooltips(void)
{
	int i;
	char* m;
	int r[4];
	int x;
	int y;

	for (i = 0; i < 64; i++) {
		if (d2_HoverTooltipEntries[i].o != 0 &&
			(unsigned int) gm_GameTicks > (unsigned int) (d2_HoverTooltipEntries[i].t + 0x12c)) {
			d2_HoverTooltipEntries[i].o = 0;
		}
	}
	d2_SelectFont(0x54);
	for (i = 0; i < 64; i++) {
		if (d2_HoverTooltipEntries[i].o == 0) {
			continue;
		}
		m = *(char**) (d2_HoverTooltipEntries[i].o + 0x34);
		if (*(int*) (m + 0x20c) != d3_ActiveScene) {
			continue;
		}
		if (*(int*) (m + 0x218) != 1) {
			if (!d3_GetObjectScreenRect(m, r)) {
				continue;
			}
		}
		else {
			m = *(char**) (d2_HoverTooltipEntries[i].o + 0x22c);
			if (m == 0) {
				continue;
			}
			if (*(int*) (m + 0x218) == 1) {
				continue;
			}
			if (!d3_GetObjectScreenRect(m, r)) {
				continue;
			}
		}
		y = r[1] - 0x40;
		x = (r[2] - r[0]) / 2 + r[0] - 0x50;
		if (d2_HoverTooltipEntries[i].name[0] != 0) {
			d2_DrawWordWrappedText(x, y, 0xa0, 0x60, d2_ScreenSurface, d2_HoverTooltipEntries[i].name, 0x28);
		}
		else {
			d2_DrawWordWrappedText(
				x,
				y,
				0xa0,
				0x60,
				d2_ScreenSurface,
				txt_TextEntries[d2_HoverTooltipEntries[i].a],
				0x28
			);
		}
	}
}
#endif

/* --- d3_DrawBuildingUpgradeLabel.c --- */

/* removed conflicting: unsigned short* gm_NextEntityQueryMatch(void); */
/* removed conflicting void* gm_QueryEntities(int, int, ...); */
char d3_GetObjectScreenRect(void*, int*);
/* removed conflicting: void d2_DrawWordWrappedText(int, int, int, int, int, char*, int); */

#if defined(REBREW_GOLD)
extern char* lpObjektePROT;
extern int d2_LastTextWidth;
extern int d2_LastTextHeight;
void d2_AddDirtyRect(int x, int y, int w, int h);
#define UPGRADE_14A5530 ((int) txt_TextEntries + 0x210)
#define UPGRADE_TYPE_NAMES ((int) txt_TextEntries + 0x26a0)
#define UPGRADE_BUILDING_NAMES ((char*) &txt_TextEntries[TXT_OBJEKT_NAMES] - 0x1468)
#elif defined(REBREW_GOLDDETL)
#define UPGRADE_14A5530 ((int) txt_TextEntries + 0x210)
#define UPGRADE_TYPE_NAMES ((int) txt_TextEntries + 0x26a0)
#define UPGRADE_BUILDING_NAMES ((int) txt_TextEntries + 0x1238)
#else
#define UPGRADE_14A5530 ((int) txt_TextEntries + 0x210)
#define UPGRADE_TYPE_NAMES ((int) txt_TextEntries + 0x26a0)
#define UPGRADE_BUILDING_NAMES ((int) txt_TextEntries + 0x1238)
#endif

typedef struct UpgradeWareRecord {
	unsigned char kind;
	char name[0x40];
} UpgradeWareRecord;
/* ADDRESS: GOLDTL 0x00532750 */
/* ADDRESS: GOLDDETL 0x0051b0d0 */
/* ADDRESS: GOLDDE 0x0052d010 */
void d3_DrawBuildingUpgradeLabel(char* sceneNode)
{
	int rc[4];
	char key[0x60];
	char value[0x100];
	unsigned short* item;
	unsigned short* hit;
	char* ownerRec;
	UpgradeWareRecord* ware;

	if ((int) d2_InteriorBuilding != 0) {
		ownerRec = (char*) d2_InteriorBuilding;
	}
	else {
		if (d2_VisitedBuilding == 0) {
			return;
		}
		ownerRec = d2_VisitedBuilding;
	}
	if (strstr(sceneNode, "gate") == 0) {
		return;
	}
	strcpy(key, sceneNode + 0x10);
	if ((int) d2_InteriorBuilding != 0) {
		item = gm_QueryEntities(*(int*) (ownerRec + 0x5d), 1, 4, 6);
	}
	else {
		item = gm_QueryEntities(*(int*) (ownerRec + 0x5d), 1, 4, 2);
	}
	while (item != 0) {
		ware = (UpgradeWareRecord*) lpObjektePROT + *item;
		if (strcmpi(key, (char*) ware + 1) == 0) {
			hit = item;
			goto found;
		}
		item = gm_NextEntityQueryMatch();
	}
	if ((int) d2_InteriorBuilding == 0) {
		return;
	}
	hit = gm_QueryEntities(*(int*) (ownerRec + 0x5d), 1, 0, 0xfd);
found:
	if (hit == 0) {
		return;
	}
	if (*hit == 0xfd) {
		if ((int) sv_SelectedBuilding != 0) {
			sprintf(
				value,
				"%s %s",
				*(char**) ((int) *(unsigned short*) (int) sv_SelectedBuilding * 8 + UPGRADE_TYPE_NAMES),
				*(char**) UPGRADE_14A5530
			);
		}
		else {
			sprintf(
				value,
				"%s %s",
				*(char**) (UPGRADE_BUILDING_NAMES + *(unsigned char*) ownerRec * 0x38),
				*(char**) UPGRADE_14A5530
			);
		}
	}
	else {
		sprintf(
			value,
			"%s %s",
			*(char**) ((int) *hit * 8 + UPGRADE_TYPE_NAMES),
			txt_TextEntries[TXT_HOVER_ENTER_BUILDING_HINT]
		);
	}
	if (d3_GetObjectScreenRect(sceneNode, rc)) {
#if defined(REBREW_GOLD)
		int y = rc[1];
		int x = (rc[2] - rc[0]) / 2 + rc[0] - 0x50;
		d2_DrawWordWrappedText(x, y, 0xa0, 0x60, d2_ScreenSurface, value, 0x28);
		d2_AddDirtyRect(x, y, d2_LastTextWidth, d2_LastTextHeight);
#else
		d2_DrawWordWrappedText((rc[2] - rc[0]) / 2 + rc[0] - 0x50, rc[1], 0xa0, 0x60, d2_ScreenSurface, value, 0x28);
#endif
	}
}

/* --- d2_DrawBuildingUpgradeLabels.c --- */

/* SIZE 0xc8 */

extern s_7e46c0 d2_StatusTextObjectCache[32];

/* removed conflicting: void d2_SelectFont(int); */
/* removed conflicting: char d3_GetObjectScreenRect(char*, int*); */
/* removed conflicting: void d2_DrawWordWrappedText(int, int, int, int, int, char*, int); */
void d3_TraverseSceneObjects(int, int, int, void*);
/* removed conflicting: void d3_DrawBuildingUpgradeLabel(void); */
#if defined(REBREW_GOLD)
extern int d2_LastTextWidth;
extern int d2_LastTextHeight;
void d2_AddDirtyRect(int x, int y, int w, int h);
#endif

/* ADDRESS: GOLDDETL 0x0051b280 */
/* ADDRESS: GOLD 0x0052d210 */
/* ADDRESS: GOLDDE 0x0052d1e0 */
void d2_DrawBuildingUpgradeLabels(void)
{
	int r[4];
	s_7e46c0* p;
	char* e;
#if defined(REBREW_GOLD)
	int x;
	int y;
#endif

	d2_SelectFont(0x54);
	for (p = d2_StatusTextObjectCache; (int) p < (int) &d2_StatusTextObjectCache[32]; p++) {
		e = p->e;
#if defined(REBREW_GOLD)
		/* Gold also marks the label's rectangle dirty */
		if (e != 0 && (*(int*) (e + 0x1cc) != 0 || *(int*) (e + 0x218) == 0)) {
			if (d3_GetObjectScreenRect(e, r) != 0) {
				y = r[1];
				x = r[0] + (r[2] - r[0]) / 2 - 0x50;
				d2_DrawWordWrappedText(x, y, 0xa0, 0x60, d2_ScreenSurface, p->name, 0x28);
				d2_AddDirtyRect(x, y, d2_LastTextWidth, d2_LastTextHeight);
			}
		}
#else
		if (e != 0 && (*(int*) (e + 0x1cc) != 0 || *(int*) (e + 0x218) == 0) && d3_GetObjectScreenRect(e, r) != 0) {
			d2_DrawWordWrappedText(r[0] + (r[2] - r[0]) / 2 - 0x50, r[1], 0xa0, 0x60, d2_ScreenSurface, p->name, 0x28);
		}
#endif
	}
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x20, (void*) d3_DrawBuildingUpgradeLabel);
}

/* --- d2_DrawBuildingItemLabels.c --- */

#pragma pack(push, 1)
/* SIZE 0x61 */
typedef struct {
	char pad0[0x5d];
	int home;
} Player;

/* SIZE 0x41 */
typedef struct {
	unsigned char type;
	char pad1[0x40];
} Ware;
#pragma pack(pop)

/* SIZE 0x18 */
typedef struct {
	char pad0[0x14];
	int home;
} Estate;

/* SIZE 0x1c */
typedef struct {
	unsigned short slot;
	char pad2[0x16];
	void* model;
} H93_Unit;

/* SIZE 0x8 */
typedef struct {
	char* name;
	int pad4;
} WareName;

extern char* lpObjektePROT;
extern int d2_LastTextHeight;
extern int d2_LastTextWidth;

/* removed conflicting void* gm_QueryEntities(int, int, int, ...); */
/* removed conflicting: void d2_SelectFont(int); */
char d3_GetObjectScreenRect(void*, int*);
/* removed conflicting: void d2_DrawWordWrappedText(int, int, int, int, int, char*, int); */
#ifdef REBREW_GOLD
void d2_AddDirtyRect(int, int, int, int);
#endif
/* removed dup H93_Unit* gm_NextEntityQueryMatch */

/* ADDRESS: GOLDDETL 0x0051b320 */
/* ADDRESS: GOLDDE 0x0052d2a0 */
void d2_DrawBuildingItemLabels(void)
{
	int r[4];
	int home;
	H93_Unit* u;
	Estate* e;
	OBJECT_PROTOTYPE* w;
#ifdef REBREW_GOLD
	int x;
	int y;
#endif

	if (((Estate*) sv_SelectedBuilding) != 0) {
		home = ((Estate*) sv_SelectedBuilding)->home;
	}
	else {
		if (((Player*) d2_InteriorBuilding) == 0) {
			return;
		}
		e = gm_QueryEntities(((Player*) d2_InteriorBuilding)->home, 1, 0, 0xfd);
		if (e != 0) {
			home = e->home;
		}
		else {
			home = ((Player*) d2_InteriorBuilding)->home;
		}
	}
	d2_SelectFont(0x54);
	for (u = gm_QueryEntities(home, 1, 5); u != 0; u = gm_NextEntityQueryMatch()) {
		w = &((OBJECT_PROTOTYPE*) lpObjektePROT)[u->slot];
		if (u->model != 0 && w->kind != 6 && w->kind != 2 && d3_GetObjectScreenRect(u->model, r)) {
#ifdef REBREW_GOLD
			y = r[1];
			x = (r[2] - r[0]) / 2 + r[0] - 0x50;
			d2_DrawWordWrappedText(
				x,
				y,
				0xa0,
				0x60,
				d2_ScreenSurface,
				((WareName*) &txt_TextEntries[TXT_OBJEKT_NAMES])[u->slot].name,
				0x28
			);
			d2_AddDirtyRect(x, y, d2_LastTextWidth, d2_LastTextHeight);
#else
			d2_DrawWordWrappedText(
				(r[2] - r[0]) / 2 + r[0] - 0x50,
				r[1],
				0xa0,
				0x60,
				d2_ScreenSurface,
				((WareName*) &txt_TextEntries[TXT_OBJEKT_NAMES])[u->slot].name,
				0x28
			);
#endif
		}
	}
	if (((Estate*) sv_SelectedBuilding) != 0) {
		home = ((Estate*) sv_SelectedBuilding)->home;
	}
	else if (((Player*) d2_InteriorBuilding) != 0) {
		home = ((Player*) d2_InteriorBuilding)->home;
	}
	for (u = gm_QueryEntities(home, 2, 5, 6); u != 0; u = gm_NextEntityQueryMatch()) {
		w = &((OBJECT_PROTOTYPE*) lpObjektePROT)[u->slot];
		if (u->model != 0 && (w->kind == 6 || w->kind == 2) && d3_GetObjectScreenRect(u->model, r)) {
#ifdef REBREW_GOLD
			y = r[1];
			x = (r[2] - r[0]) / 2 + r[0] - 0x50;
			d2_DrawWordWrappedText(
				x,
				y,
				0xa0,
				0x60,
				d2_ScreenSurface,
				((WareName*) &txt_TextEntries[TXT_OBJEKT_NAMES])[u->slot].name,
				0x28
			);
			d2_AddDirtyRect(x, y, d2_LastTextWidth, d2_LastTextHeight);
#else
			d2_DrawWordWrappedText(
				(r[2] - r[0]) / 2 + r[0] - 0x50,
				r[1],
				0xa0,
				0x60,
				d2_ScreenSurface,
				((WareName*) &txt_TextEntries[TXT_OBJEKT_NAMES])[u->slot].name,
				0x28
			);
#endif
		}
	}
}

/* --- d2_DrawActiveFormLabels.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* removed dup: extern Win_1015f40 d2_Windows[0x60]; */
/* removed conflicting: extern char d2_FormPageWindows[]; */
/* removed conflicting: int d2_SelectFont(int); */
/* removed conflicting: int d2_DrawWordWrappedText(int, int, int, int, int, int, int); */

/* ADDRESS: GOLDTL 0x00532b40 */
void d2_DrawActiveFormLabels(void)
{
	int rec;
	int idx;
	int v;
	int* tbl;

	d2_SelectFont(0x54);
	for (rec = (int) d2_FormPageWindows; rec < ((int) d2_FormPageWindows + 0x8340); rec += 0x2bc) {
		if (*(int*) (rec + 0x18c) != 1) {
			continue;
		}
		idx = *(int*) rec * 972;
		v = *(int*) (d2_WindowElementIdView + idx);
		tbl = (int*) *(int*) &d2_Controls;
		if (tbl[v * 189 + 18] != 0) {
			continue;
		}
		d2_DrawWordWrappedText(
			*(int*) (((int) d2_Windows + 0x4) + idx),
			*(int*) (((int) d2_Windows + 0x8) + idx) - 0x14,
			0xa0,
			0x60,
			d2_ScreenSurface,
			rec + 0x230,
			0x20
		);
	}
}
#endif

/* --- d2_DrawCameraScrollArrows.c --- */
/* removed conflicting: extern char d3_ZeroVec4[]; */
/* removed conflicting: extern char main_LoopFlags; */
/* removed conflicting: extern int d2_VisitedBuilding; */
/* removed conflicting: extern int d2_InteriorBuilding; */
/* removed conflicting: extern int sv_SelectedBuilding; */
extern int d2_SelectedEntityUiFlags;
extern int d2_ScratchEntityUiFlags;
extern char* d3_ActiveCamera;
extern int d2_ScreenSurface;
extern int d2_CenterX;
extern int d2_DialogCenterY;
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

#define SCREEN_H d2_ScreenHeight
#define SCREEN_W d2_ViewportWidth
#else
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

#define SCREEN_H d2_ScreenHeight
#define SCREEN_W d2_ViewportWidth
#endif
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
/* removed conflicting: extern int d2_GetResourceData(int resource_id); */
extern void d2_SetClipRect(int left, int top, int right, int bottom);
/* removed conflicting: extern void d2_DrawSpriteFromSet(int x, int y, int surface, int sprite_set, int sprite_index); */

/* ADDRESS: GOLDTL 0x00532bd0 */
/* ADDRESS: GOLDDETL 0x0051b4c0 */
/* ADDRESS: GOLDDE 0x0052d480 */
void d2_DrawCameraScrollArrows(void)
{
	int rightState = 0;
	int leftState = 0;
	int bottomState = 0;
	int topState = 0;
	int resource;
	int selection;

	if (!(main_LoopFlags & 8)) {
		return;
	}
	if (d2_VisitedBuilding != 0 || d2_InteriorBuilding != 0) {
		selection = (int) (d2_VisitedBuilding ? d2_VisitedBuilding : d2_InteriorBuilding);
		if (selection != 0) {
			if (sv_SelectedBuilding != 0 || d2_InteriorBuilding != 0) {
				d2_ScratchEntityUiFlags = ((
					int (*)(int a0, int a1, int a2, int a3)
				) gm_GetEntityUiFlags)(gm_LocalPlayerSlot, (int) selection, (int) sv_SelectedBuilding, 0);
				if (!(d2_ScratchEntityUiFlags & 0x1000)) {
					return;
				}
			}
		}
	}
	if (!(d2_SelectedEntityUiFlags & 0x1000)) {
		return;
	}
	resource = (int) d2_GetResourceData(0x52c);
	if (d3_CameraHorizontalIndex == -1) {
		rightState = 1;
		if (!CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xfc), (float*) d3_ZeroVec4, 0.2f)) {
			rightState = 2;
		}
	}
	else if (d3_CameraHorizontalIndex == 1) {
		leftState = 1;
		if (!CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xe4), (float*) d3_ZeroVec4, 0.2f)) {
			leftState = 2;
		}
	}
	else if (d3_CameraHorizontalIndex == 0) {
		if (!CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xe4), (float*) d3_ZeroVec4, 0.2f)) {
			leftState = 1;
		}
		if (!CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xfc), (float*) d3_ZeroVec4, 0.2f)) {
			rightState = 1;
		}
	}
	if (d3_CameraVerticalStep == -1) {
		bottomState = 1;
		if (!CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xb4), (float*) d3_ZeroVec4, 0.2f)) {
			bottomState = 2;
		}
	}
	else if (d3_CameraVerticalStep == 1) {
		topState = 1;
		if (!CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xcc), (float*) d3_ZeroVec4, 0.2f)) {
			topState = 2;
		}
	}
	else if (d3_CameraVerticalStep == 0) {
		if (!CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xb4), (float*) d3_ZeroVec4, 0.2f)) {
			bottomState = 1;
		}
		if (!CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xcc), (float*) d3_ZeroVec4, 0.2f)) {
			topState = 1;
		}
	}
	d2_SetClipRect(0, 0, *(int*) (d2_ScreenSurface + 4), *(int*) (d2_ScreenSurface + 8));
	if (bottomState == 2) {
		d2_DrawSpriteFromSet(d2_CenterX - 0x10, SCREEN_H - 0x20, d2_ScreenSurface, (D2_SPRITE_SET*) resource, 0);
	}
	else if (bottomState == 1) {
		d2_DrawSpriteFromSet(
			d2_CenterX - 0x10,
			SCREEN_H - 0x20,
			d2_ScreenSurface,
			(D2_SPRITE_SET*) resource,
			bottomState
		);
	}
	if (leftState == 2) {
		d2_DrawSpriteFromSet(4, d2_DialogCenterY, d2_ScreenSurface, (D2_SPRITE_SET*) resource, leftState);
	}
	else if (leftState == 1) {
		d2_DrawSpriteFromSet(4, d2_DialogCenterY, d2_ScreenSurface, (D2_SPRITE_SET*) resource, 3);
	}
	if (rightState == 2) {
		d2_DrawSpriteFromSet(SCREEN_W - 0x96, d2_DialogCenterY, d2_ScreenSurface, (D2_SPRITE_SET*) resource, 4);
	}
	else if (rightState == 1) {
		d2_DrawSpriteFromSet(SCREEN_W - 0x96, d2_DialogCenterY, d2_ScreenSurface, (D2_SPRITE_SET*) resource, 5);
	}
	if (topState == 2) {
		d2_DrawSpriteFromSet(d2_CenterX - 0x10, 0x38, d2_ScreenSurface, (D2_SPRITE_SET*) resource, 6);
	}
	else if (topState == 1) {
		d2_DrawSpriteFromSet(d2_CenterX - 0x10, 0x38, d2_ScreenSurface, (D2_SPRITE_SET*) resource, 7);
	}
}

/* --- d3_EndCameraAndUiMode.c --- */
/* SIZE 0x90 */
typedef struct {
	char pad0[0x4c];
	float pos[3];
	char pad58[0x84 - 0x58];
	float rot[3];
} H96_View;

extern int d2_CameraUiFrameLoopDepth;
extern char* d2_ActiveCameraSceneObject;
/* removed conflicting: extern int d2_SelectedItem; */

/* removed conflicting: void d3_FreeObjectAnimation(H96_View* v); */
void d3_SetNodePosition(void*, void*);
void d3_SetObjectRotation(void*, void*);

/* ADDRESS: GOLDDETL 0x0051b7e0 */
/* ADDRESS: GOLDDE 0x0052d7a0 */
void d3_EndCameraAndUiMode(void)
{
	int done;
	char* e;

	done = 0;
	if (d3_ActiveCameraAnimation != 0) {
		if (CompareVector3WithinTolerance(d3_CameraTargetPos, d3_SavedCameraPos, 0.1f)) {
			d3_FreeObjectAnimation((char*) d3_ActiveCamera);
			d3_ActiveCameraAnimation = 0;
			d3_CameraAnimating = 0;
			done = 1;
			d3_SetNodePosition(((H96_View*) d3_ActiveCamera), d3_SavedCameraPos);
			d3_SetObjectRotation(((H96_View*) d3_ActiveCamera), d3_CameraTargetRotation);
		}
		else {
			d3_FreeObjectAnimation((char*) d3_ActiveCamera);
			d3_ActiveCameraAnimation = 0;
			d3_CameraAnimating = 0;
		}
	}
	if (main_FrameLoopDepth > main_BaseFrameLoopDepth && done == 0) {
		if (d2_CameraUiFrameLoopDepth >= main_FrameLoopDepth - d2_DialogCloseRequested) {
			d3_AnimateCameraToStoredTransform();
			d2_CameraUiFrameLoopDepth = main_FrameLoopDepth - d2_DialogCloseRequested;
			if (d2_ActiveCameraSceneObject != 0) {
				e = *(char**) (d2_ActiveCameraSceneObject + 0x1d4);
				if (e != 0 && *(void**) (e + 0x18c) != 0) {
					(*(void (**)(char*, int, char*, int))(e + 0x18c))(d2_ActiveCameraSceneObject, 3, e + 0x190, 0);
				}
				d2_ActiveCameraSceneObject = 0;
			}
			if (d2_SelectedItem != 0) {
				sv_ResetSelectionState();
			}
		}
	}
	else if (
		(!CompareVector3WithinTolerance(((H96_View*) d3_ActiveCamera)->rot, d3_CameraTargetRotation, 0.1f) ||
		 !CompareVector3WithinTolerance(((H96_View*) d3_ActiveCamera)->pos, d3_SavedCameraPos, 0.1f)) &&
		done == 0
	) {
		d3_AnimateCameraToStoredTransform();
		if (d2_ActiveCameraSceneObject != 0) {
			e = *(char**) (d2_ActiveCameraSceneObject + 0x1d4);
			if (e != 0 && *(void**) (e + 0x18c) != 0) {
				(*(void (**)(char*, int, char*, int))(e + 0x18c))(d2_ActiveCameraSceneObject, 3, e + 0x190, 0);
			}
			d2_ActiveCameraSceneObject = 0;
		}
	}
	if (d2_SelectedItem != 0) {
		sv_ResetSelectionState();
	}
}

/* --- d2_UpdateBuildingCameraAndUi.c --- */
#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object.h"
extern int io_RightButtonReleased;
/* removed conflicting: extern char io_LastKeyScancode; */
/* removed conflicting: extern float d3_CameraTargetPos; */

extern char* d3_ActiveCamera;
/* removed conflicting: extern float d3_SavedCameraPos; */
/* removed conflicting: extern float d3_CameraTargetRotation; */
extern int* d2_SelectedItem;
extern char* d2_SelectedBuilding;
/* removed conflicting: extern int d2_SelectedPerson; */
extern char* g_item_def_table;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int main_FrameLoopDepth;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int main_BaseFrameLoopDepth;
extern int d2_CameraUiFrameLoopDepth;
extern char* d2_ActiveCameraSceneObject;
extern int sv_SelectedInteriorItem;
/* removed conflicting: extern char* d2_VisitedBuilding; */
/* removed conflicting: extern unsigned char* d2_InteriorBuilding; */
/* removed conflicting: extern char* sv_SelectedBuilding; */
extern int d2_BuildingUiRefreshNeeded;
extern int d2_SelectedEntityUiFlags;
extern int d2_ScratchEntityUiFlags;
extern int sv_SelectedPersonCount;
extern char sv_SelectionGuardFlag;
extern char* d2_BldgUiCachedTargetEntity;
extern char* d2_BldgUiCachedSelectedBldg;
extern unsigned char** tp_d2_ActiveHudSlot;
extern char d2_UiActionModalActive;
#include "Develop/Units/d2.v1/d2_gui.h"
/* removed dup: extern int main_FrameHandlerStack[]; */
struct popup_slot {
	char* p;
	int h;
	int x8;
};
extern struct popup_slot d2_ActionPopupSlots[16];
#ifdef REBREW_GOLD

#endif
void io_ClearInputState(void);
void io_ClearMouseAndKeyState(void);
/* removed conflicting: void io_ClearInputButtonFlags(int); */
/* removed conflicting: void sb_PlayVoice(char*, char*, int, int, int, int, int); */
/* removed conflicting: void d3_FreeObjectAnimation(void*); */
/* removed conflicting: void d3_SetNodePosition(char*, float*); */
/* removed conflicting: void d3_SetObjectRotation(char*, float*); */
void gm_UpdateAmbientAnimals(void);
int* gm_SetupEntityQuery(char*);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
void sv_ResetSelectionState(void);
void d2_HighlightSelectedControl(int);
void d2_StepTutorialStateMachine(void);
void gm_ChangeBuildingRoom(int n, int v);

#define D2_BUILDING_FRAME_HANDLER ((int) d2_RunWorldHudLoop)
/* ADDRESS: GOLD 0x0052d970 */
void d2_UpdateBuildingCameraAndUi(unsigned int flags)
{
	char* p;
	char* e;
	char* active_building;
	char* query_result;
	int* ip;
	unsigned char ch;
	int i;
	int camera_restored;

	active_building = 0;
	if (io_RightButtonReleased &&
		(main_FrameHandlerStack[main_FrameLoopDepth * 2] != D2_BUILDING_FRAME_HANDLER || sv_SelectedPersonCount ||
		 d2_SelectedItem || d2_SelectedPerson || d2_SelectedBuilding)) {
		sb_PlayVoice(d3snd_SystemSampleBank, "MausclickRechts_s_01", 1, 0x3f, 0x7f, 0, 0);
	}
	if (tp_d2_ActiveHudSlot) {
		if (io_RightButtonReleased == 0 && io_LastKeyScancode != 0x1c) {
			return;
		}
		if (*tp_d2_ActiveHudSlot != 0) {
			ch = **tp_d2_ActiveHudSlot;
			if (ch == 0x11 || ch == 0x26) { /* NOLINT(bugprone-branch-clone) */
				d2_UiActionModalActive = 1;
			}
			else if (ch == 0x69) {
				d2_UiActionModalActive = 1;
			}
			else if (ch == 0x87) {
				d2_StepTutorialStateMachine();
			}
			else {
				d2_HighlightSelectedControl(0);
			}
		}
		else {
			d2_HighlightSelectedControl(0);
		}
		io_ClearInputButtonFlags(0x10);
		if (io_LastKeyScancode != 0x1c) {
			return;
		}
		io_LastKeyScancode = 0;
		return;
	}
	if (io_RightButtonReleased != 0 && d2_CurrentElementId != -1) {
		i = 0;
		ip = &d2_ActionPopupSlots[0].h;
		while ((int) ip < (int) &d2_ActionPopupSlots[16].h) {
			if (*ip != -1 && (ip - 1) != 0 &&
				d2_CurrentElementId == *(int*) ((char*) &((H97_D2_CONTROL_TL*) d2_Controls)[*ip])) {
				*(int*) (d2_ActionPopupSlots[i].p + 0x70) = -1;
				d2_UiActionModalActive = 0;
				io_ClearInputState();
				break;
			}
			ip += 3;
			i += 1;
		}
	}
	if (flags & 0x800) {
		d2_HandleEntityChooser();
		gm_UpdateAmbientAnimals();
		if (io_RightButtonReleased && d2_SelectedBuilding &&
			main_FrameHandlerStack[main_FrameLoopDepth * 2] == D2_BUILDING_FRAME_HANDLER) {
			sv_ResetSelectionState();
		}
		else {
			if (d2_VisitedBuilding != 0) {
				if (sv_SelectedInteriorItem && sv_SelectedPersonCount == 0 && sv_SelectionGuardFlag == 0) {
					sb_PlayVoice((char*) d3snd_DoorRoomSampleBank, "RaumWechseln_s", 1, 0x3f, 0x7f, 0, 0);
					*(unsigned short*) (d2_VisitedBuilding + 0x29) = *(unsigned short*) sv_SelectedInteriorItem;
					d2_DialogCloseRequested = (main_FrameLoopDepth - main_BaseFrameLoopDepth) + 1;
					d3_SetNodePosition(d3_ActiveCamera, d3_SavedCameraPos);
					d3_SetObjectRotation(d3_ActiveCamera, d3_CameraTargetRotation);
					d3_CameraHorizontalIndex = 0;
					d3_CameraVerticalStep = 0;
				}
			}
			else if (
				d2_InteriorBuilding != 0 && sv_SelectedBuilding != 0 && sv_SelectedInteriorItem != 0 &&
				sv_SelectedPersonCount == 0 && sv_SelectionGuardFlag == 0
			) {
				d2_DialogCloseRequested = (main_FrameLoopDepth - main_BaseFrameLoopDepth) + 1;
				d3_SetNodePosition(d3_ActiveCamera, d3_SavedCameraPos);
				d3_SetObjectRotation(d3_ActiveCamera, d3_CameraTargetRotation);
				d3_CameraHorizontalIndex = 0;
				d3_CameraVerticalStep = 0;
			}
			if (io_RightButtonReleased &&
				(sv_SelectionGuardFlag != 0 ||
				 (d2_SelectedItem != 0 && g_item_def_table[*(unsigned short*) d2_SelectedItem * 0x41] == 0x1d))) {
				sv_ResetSelectionState();
				io_ClearInputButtonFlags(0x10);
			}
			if ((d2_VisitedBuilding != 0 &&
				 d2_DispatchTutorialEvent(0x1a, (int) d2_VisitedBuilding, 0, *(unsigned short*) sv_SelectedBuilding) ==
					 0) ||
				(d2_InteriorBuilding != 0 && d2_DispatchTutorialEvent(0x1c, (int) d2_InteriorBuilding, 0, 0) == 0)) {
				io_ClearMouseAndKeyState();
			}
			if (sv_SelectedPersonCount || sv_SelectionGuardFlag || io_RightButtonReleased == 0) {
				goto done;
			}
			camera_restored = 0;
			if (d3_ActiveCameraAnimation) {
				if (d2_VisitedBuilding == 0 && d2_InteriorBuilding == 0) {
					goto done;
				}
				if (CompareVector3WithinTolerance((float*) &d3_CameraTargetPos, (float*) d3_SavedCameraPos, 0.1f)) {
					d3_FreeObjectAnimation(d3_ActiveCamera);
					d3_ActiveCameraAnimation = 0;
					d3_CameraAnimating = 0;
					camera_restored = 1;
					d3_SetNodePosition(d3_ActiveCamera, d3_SavedCameraPos);
					d3_SetObjectRotation(d3_ActiveCamera, d3_CameraTargetRotation);
				}
				else {
					d3_FreeObjectAnimation(d3_ActiveCamera);
					d3_ActiveCameraAnimation = 0;
					d3_CameraAnimating = 0;
				}
			}
			if (main_FrameLoopDepth > main_BaseFrameLoopDepth && !camera_restored) {
				d2_DialogCloseRequested = 1;
				if (d2_CameraUiFrameLoopDepth < main_FrameLoopDepth - 1) {
					goto done;
				}
				if (d2_VisitedBuilding != 0 || d2_InteriorBuilding != 0) {
					d3_AnimateCameraToStoredTransform();
				}
				d2_CameraUiFrameLoopDepth = main_FrameLoopDepth - d2_DialogCloseRequested;
				if (d2_ActiveCameraSceneObject != 0) {
					e = *(char**) (d2_ActiveCameraSceneObject + 0x1d4);
					if (e != 0 && *(int*) (e + 0x18c) != 0) {
						(*(void (**)(char*, int, char*, int))(e + 0x18c))(d2_ActiveCameraSceneObject, 3, e + 400, 0);
					}
					d2_ActiveCameraSceneObject = 0;
				}
				sv_ResetSelectionState();
			}
			else {
				if (!CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0x84), d3_CameraTargetRotation, 0.1f) &&
					!CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0x4c), d3_SavedCameraPos, 0.1f) &&
					!camera_restored) {
					if (d2_VisitedBuilding != 0 || d2_InteriorBuilding != 0) {
						d3_AnimateCameraToStoredTransform();
					}
					if (d2_ActiveCameraSceneObject != 0) {
						e = *(char**) (d2_ActiveCameraSceneObject + 0x1d4);
						if (e != 0 && *(int*) (e + 0x18c) != 0) {
							(*(void (**)(char*, int, char*, int))(e + 0x18c))(
								d2_ActiveCameraSceneObject,
								3,
								e + 400,
								0
							);
						}
						d2_ActiveCameraSceneObject = 0;
					}
					sv_ResetSelectionState();
					goto done;
				}
				else {
					if (d2_VisitedBuilding == 0 && d2_InteriorBuilding == 0 && sv_SelectedBuilding == 0) {
						if (main_FrameLoopDepth == main_BaseFrameLoopDepth && d2_SelectedItem) {
							sv_ResetSelectionState();
						}
						goto done;
					}
					query_result = 0;
					if (sv_SelectedBuilding != 0) {
						p = 0;
						if (d2_VisitedBuilding != 0) {
							i = d2_DispatchTutorialEvent(
								0x1a,
								(int) d2_VisitedBuilding,
								0,
								*(unsigned short*) sv_SelectedBuilding
							);
							if (i == 1 && (unsigned) gm_EntityBlockedField[gm_LocalPlayerSlot * 0x21c] <= 0) {
								p = d2_VisitedBuilding;
							}
						}
						else if (d2_InteriorBuilding != 0) {
							i = d2_DispatchTutorialEvent(0x1c, (int) d2_InteriorBuilding, 0, 0);
							if (i == 1 && (unsigned) gm_EntityBlockedField[gm_LocalPlayerSlot * 0x21c] <= 0) {
								p = d2_InteriorBuilding;
							}
						}
						if (p != 0 && *(unsigned short*) sv_SelectedBuilding == 0xf2) {
							query_result = (char*) gm_SetupEntityQuery(p);
						}
						if (d2_VisitedBuilding != 0 && query_result != 0 && query_result != sv_SelectedBuilding) {
							gm_ChangeBuildingRoom(-1, *(unsigned short*) query_result);
						}
						else {
							sv_SelectedBuilding = 0;
						}
					}
					else if (d2_InteriorBuilding != 0 || d2_VisitedBuilding != 0) {
						d2_InteriorBuilding = 0;
						d2_VisitedBuilding = 0;
						sv_SelectedBuilding = 0;
					}
					d2_DialogCloseRequested = 1;
					if (d2_VisitedBuilding != 0 && sv_SelectedBuilding == 0) {
						d2_VisitedBuilding = 0;
					}
					d3_SetNodePosition(d3_ActiveCamera, d3_SavedCameraPos);
					d3_SetObjectRotation(d3_ActiveCamera, d3_CameraTargetRotation);
					d3_CameraHorizontalIndex = 0;
					d3_CameraVerticalStep = 0;
				}
			}
		}
	}
done:
	if (flags & 0x100) {
		d2_UpdateSelectionPanels();
	}
	if (d2_VisitedBuilding != 0) {
		active_building = d2_VisitedBuilding;
	}
	else if (d2_InteriorBuilding != 0) {
		active_building = d2_InteriorBuilding;
	}
	if ((flags & 8) && active_building != 0) {
		if (sv_SelectedBuilding != 0) {
			d2_ScratchEntityUiFlags =
				gm_GetEntityUiFlags(gm_LocalPlayerSlot, active_building, (unsigned short*) sv_SelectedBuilding, 0);
		}
		else {
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, active_building, 0, 0);
		}
		if (*(unsigned short*) (active_building + 0x27) == gm_LocalPlayerSlot || (d2_ScratchEntityUiFlags & 0x1000)) {
			d3_UpdateCameraAtScreenEdges();
		}
	}
	if (d2_BldgUiCachedTargetEntity == active_building && d2_BldgUiCachedSelectedBldg == sv_SelectedBuilding &&
		d2_BuildingUiRefreshNeeded == 0) {
		return;
	}
	d2_SelectedEntityUiFlags =
		gm_GetEntityUiFlags(gm_LocalPlayerSlot, active_building, (unsigned short*) sv_SelectedBuilding, 0);
	d2_ClearStatusTextSlots();
	d2_BldgUiCachedTargetEntity = active_building;
	d2_BldgUiCachedSelectedBldg = sv_SelectedBuilding;
	d2_BuildingUiRefreshNeeded = 0;
}
#else
#include "Develop/Units/d3/d3_object.h"
extern int io_RightButtonReleased;
/* removed conflicting: extern char io_LastKeyScancode; */
/* removed conflicting: extern float d3_CameraTargetPos; */

extern char* d3_ActiveCamera;
/* removed conflicting: extern float d3_SavedCameraPos; */
/* removed conflicting: extern float d3_CameraTargetRotation; */
extern int* d2_SelectedItem;
extern char* d2_SelectedBuilding;
/* removed conflicting: extern int d2_SelectedPerson; */
extern char* g_item_def_table;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int main_FrameLoopDepth;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int main_BaseFrameLoopDepth;
extern int d2_CameraUiFrameLoopDepth;
extern char* d2_ActiveCameraSceneObject;
extern int sv_SelectedInteriorItem;
/* removed conflicting: extern char* d2_VisitedBuilding; */
/* removed conflicting: extern unsigned char* d2_InteriorBuilding; */
/* removed conflicting: extern char* sv_SelectedBuilding; */
extern int d2_BuildingUiRefreshNeeded;
extern int d2_SelectedEntityUiFlags;
extern int d2_ScratchEntityUiFlags;
extern int sv_SelectedPersonCount;
extern char sv_SelectionGuardFlag;
extern char* d2_BldgUiCachedTargetEntity;
extern char* d2_BldgUiCachedSelectedBldg;
extern unsigned char** tp_d2_ActiveHudSlot;
extern char d2_UiActionModalActive;
#include "Develop/Units/d2.v1/d2_gui.h"
/* removed dup: extern int main_FrameHandlerStack[]; */
struct popup_slot {
	char* p;
	int h;
	int x8;
};
extern struct popup_slot d2_ActionPopupSlots[16];
#ifdef REBREW_GOLD
typedef struct H97_D2_CONTROL_TL {
	int value_000;
	char pad04[0x2f4 - 0x04];
} H97_D2_CONTROL_TL;
#endif
void io_ClearInputState(void);
void io_ClearMouseAndKeyState(void);
/* removed conflicting: void io_ClearInputButtonFlags(int); */
/* removed conflicting: void sb_PlayVoice(char*, char*, int, int, int, int, int); */
/* removed conflicting: void d3_FreeObjectAnimation(void*); */
/* removed conflicting: void d3_SetNodePosition(char*, float*); */
/* removed conflicting: void d3_SetObjectRotation(char*, float*); */
void gm_UpdateAmbientAnimals(void);
int* gm_SetupEntityQuery(char*);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
void sv_ResetSelectionState(void);
void d2_HighlightSelectedControl(int);
void d2_StepTutorialStateMachine(void);
void gm_ChangeBuildingRoom(int n, int v);

#define D2_BUILDING_FRAME_HANDLER ((int) d2_RunWorldHudLoop)
/* ADDRESS: GOLDTL 0x00533090 */
/* ADDRESS: GOLDDETL 0x0051b980 */
/* ADDRESS: GOLDDE 0x0052d940 */
void d2_UpdateBuildingCameraAndUi(unsigned int flags)
{
	char* p;
	char* e;
	char* active_building;
	char* query_result;
	int* ip;
	unsigned char ch;
	int i;
	int camera_restored;

	active_building = 0;
	if (io_RightButtonReleased &&
		(main_FrameHandlerStack[main_FrameLoopDepth * 2] != D2_BUILDING_FRAME_HANDLER || sv_SelectedPersonCount ||
		 d2_SelectedItem || d2_SelectedPerson || d2_SelectedBuilding)) {
		sb_PlayVoice(d3snd_SystemSampleBank, "MausclickRechts_s_01", 1, 0x3f, 0x7f, 0, 0);
	}
	if (tp_d2_ActiveHudSlot) {
		if (io_RightButtonReleased == 0 && io_LastKeyScancode != 0x1c) {
			return;
		}
		if (*tp_d2_ActiveHudSlot != 0) {
			ch = **tp_d2_ActiveHudSlot;
			if (ch == 0x11 || ch == 0x26) { /* NOLINT(bugprone-branch-clone) */
				d2_UiActionModalActive = 1;
			}
			else if (ch == 0x69) {
				d2_UiActionModalActive = 1;
			}
			else if (ch == 0x87) {
				d2_StepTutorialStateMachine();
			}
			else {
				d2_HighlightSelectedControl(0);
			}
		}
		else {
			d2_HighlightSelectedControl(0);
		}
		io_ClearInputButtonFlags(0x10);
		if (io_LastKeyScancode != 0x1c) {
			return;
		}
		io_LastKeyScancode = 0;
		return;
	}
	if (io_RightButtonReleased != 0 && d2_CurrentElementId != -1) {
		i = 0;
		ip = &d2_ActionPopupSlots[0].h;
		while ((int) ip < (int) &d2_ActionPopupSlots[16].h) {
			if (*ip != -1 && (ip - 1) != 0 &&
				d2_CurrentElementId == *(int*) ((char*) &((H97_D2_CONTROL_TL*) d2_Controls)[*ip])) {
				*(int*) (d2_ActionPopupSlots[i].p + 0x70) = -1;
				d2_UiActionModalActive = 0;
				io_ClearInputState();
				break;
			}
			ip += 3;
			i += 1;
		}
	}
	if (flags & 0x800) {
		d2_HandleEntityChooser();
		gm_UpdateAmbientAnimals();
		if (io_RightButtonReleased && d2_SelectedBuilding &&
			main_FrameHandlerStack[main_FrameLoopDepth * 2] == D2_BUILDING_FRAME_HANDLER) {
			sv_ResetSelectionState();
		}
		else {
			if (d2_VisitedBuilding != 0) {
				if (sv_SelectedInteriorItem && sv_SelectedPersonCount == 0 && sv_SelectionGuardFlag == 0) {
					sb_PlayVoice((char*) d3snd_DoorRoomSampleBank, "RaumWechseln_s", 1, 0x3f, 0x7f, 0, 0);
					*(unsigned short*) (d2_VisitedBuilding + 0x29) = *(unsigned short*) sv_SelectedInteriorItem;
					d2_DialogCloseRequested = (main_FrameLoopDepth - main_BaseFrameLoopDepth) + 1;
					d3_SetNodePosition(d3_ActiveCamera, d3_SavedCameraPos);
					d3_SetObjectRotation(d3_ActiveCamera, d3_CameraTargetRotation);
					d3_CameraHorizontalIndex = 0;
					d3_CameraVerticalStep = 0;
				}
			}
			else if (
				d2_InteriorBuilding != 0 && sv_SelectedBuilding != 0 && sv_SelectedInteriorItem != 0 &&
				sv_SelectedPersonCount == 0 && sv_SelectionGuardFlag == 0
			) {
				d2_DialogCloseRequested = (main_FrameLoopDepth - main_BaseFrameLoopDepth) + 1;
				d3_SetNodePosition(d3_ActiveCamera, d3_SavedCameraPos);
				d3_SetObjectRotation(d3_ActiveCamera, d3_CameraTargetRotation);
				d3_CameraHorizontalIndex = 0;
				d3_CameraVerticalStep = 0;
			}
			if (io_RightButtonReleased &&
				(sv_SelectionGuardFlag != 0 ||
				 (d2_SelectedItem != 0 && g_item_def_table[*(unsigned short*) d2_SelectedItem * 0x41] == 0x1d))) {
				sv_ResetSelectionState();
				io_ClearInputButtonFlags(0x10);
			}
			if ((d2_VisitedBuilding != 0 &&
				 d2_DispatchTutorialEvent(0x1a, (int) d2_VisitedBuilding, 0, *(unsigned short*) sv_SelectedBuilding) ==
					 0) ||
				(d2_InteriorBuilding != 0 && d2_DispatchTutorialEvent(0x1c, (int) d2_InteriorBuilding, 0, 0) == 0)) {
				io_ClearMouseAndKeyState();
			}
			if (sv_SelectedPersonCount || sv_SelectionGuardFlag || io_RightButtonReleased == 0) {
				goto done;
			}
			camera_restored = 0;
			if (d3_ActiveCameraAnimation) {
				if (d2_VisitedBuilding == 0 && d2_InteriorBuilding == 0) {
					goto done;
				}
				if (CompareVector3WithinTolerance((float*) &d3_CameraTargetPos, (float*) d3_SavedCameraPos, 0.1f)) {
					d3_FreeObjectAnimation(d3_ActiveCamera);
					d3_ActiveCameraAnimation = 0;
					d3_CameraAnimating = 0;
					camera_restored = 1;
					d3_SetNodePosition(d3_ActiveCamera, d3_SavedCameraPos);
					d3_SetObjectRotation(d3_ActiveCamera, d3_CameraTargetRotation);
				}
				else {
					d3_FreeObjectAnimation(d3_ActiveCamera);
					d3_ActiveCameraAnimation = 0;
					d3_CameraAnimating = 0;
				}
			}
			if (main_FrameLoopDepth > main_BaseFrameLoopDepth && !camera_restored) {
				d2_DialogCloseRequested = 1;
				if (d2_CameraUiFrameLoopDepth < main_FrameLoopDepth - 1) {
					goto done;
				}
				if (d2_VisitedBuilding != 0 || d2_InteriorBuilding != 0) {
					d3_AnimateCameraToStoredTransform();
				}
				d2_CameraUiFrameLoopDepth = main_FrameLoopDepth - d2_DialogCloseRequested;
				if (d2_ActiveCameraSceneObject != 0) {
					e = *(char**) (d2_ActiveCameraSceneObject + 0x1d4);
					if (e != 0 && *(int*) (e + 0x18c) != 0) {
						(*(void (**)(char*, int, char*, int))(e + 0x18c))(d2_ActiveCameraSceneObject, 3, e + 400, 0);
					}
					d2_ActiveCameraSceneObject = 0;
				}
				sv_ResetSelectionState();
			}
			else {
				if (!CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0x84), d3_CameraTargetRotation, 0.1f) &&
					!CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0x4c), d3_SavedCameraPos, 0.1f) &&
					!camera_restored) {
					if (d2_VisitedBuilding != 0 || d2_InteriorBuilding != 0) {
						d3_AnimateCameraToStoredTransform();
					}
					if (d2_ActiveCameraSceneObject != 0) {
						e = *(char**) (d2_ActiveCameraSceneObject + 0x1d4);
						if (e != 0 && *(int*) (e + 0x18c) != 0) {
							(*(void (**)(char*, int, char*, int))(e + 0x18c))(
								d2_ActiveCameraSceneObject,
								3,
								e + 400,
								0
							);
						}
						d2_ActiveCameraSceneObject = 0;
					}
					sv_ResetSelectionState();
					goto done;
				}
				else {
					if (d2_VisitedBuilding == 0 && d2_InteriorBuilding == 0 && sv_SelectedBuilding == 0) {
						if (main_FrameLoopDepth == main_BaseFrameLoopDepth && d2_SelectedItem) {
							sv_ResetSelectionState();
						}
						goto done;
					}
					query_result = 0;
					if (sv_SelectedBuilding != 0) {
						p = 0;
						if (d2_VisitedBuilding != 0) {
							i = d2_DispatchTutorialEvent(
								0x1a,
								(int) d2_VisitedBuilding,
								0,
								*(unsigned short*) sv_SelectedBuilding
							);
							if (i == 1 && (unsigned) gm_EntityBlockedField[gm_LocalPlayerSlot * 0x21c] <= 0) {
								p = d2_VisitedBuilding;
							}
						}
						else if (d2_InteriorBuilding != 0) {
							i = d2_DispatchTutorialEvent(0x1c, (int) d2_InteriorBuilding, 0, 0);
							if (i == 1 && (unsigned) gm_EntityBlockedField[gm_LocalPlayerSlot * 0x21c] <= 0) {
								p = d2_InteriorBuilding;
							}
						}
						if (p != 0 && *(unsigned short*) sv_SelectedBuilding == 0xf2) {
							query_result = (char*) gm_SetupEntityQuery(p);
						}
						if (d2_VisitedBuilding != 0 && query_result != 0 && query_result != sv_SelectedBuilding) {
							gm_ChangeBuildingRoom(-1, *(unsigned short*) query_result);
						}
						else {
							sv_SelectedBuilding = 0;
						}
					}
					else if (d2_InteriorBuilding != 0 || d2_VisitedBuilding != 0) {
						d2_InteriorBuilding = 0;
						d2_VisitedBuilding = 0;
						sv_SelectedBuilding = 0;
					}
					d2_DialogCloseRequested = 1;
					if (d2_VisitedBuilding != 0 && sv_SelectedBuilding == 0) {
						d2_VisitedBuilding = 0;
					}
					d3_SetNodePosition(d3_ActiveCamera, d3_SavedCameraPos);
					d3_SetObjectRotation(d3_ActiveCamera, d3_CameraTargetRotation);
					d3_CameraHorizontalIndex = 0;
					d3_CameraVerticalStep = 0;
				}
			}
		}
	}
done:
	if (flags & 0x100) {
		d2_UpdateSelectionPanels();
	}
	if (d2_VisitedBuilding != 0) {
		active_building = d2_VisitedBuilding;
	}
	else if (d2_InteriorBuilding != 0) {
		active_building = d2_InteriorBuilding;
	}
	if ((flags & 8) && active_building != 0) {
		if (sv_SelectedBuilding != 0) {
			d2_ScratchEntityUiFlags =
				gm_GetEntityUiFlags(gm_LocalPlayerSlot, active_building, (unsigned short*) sv_SelectedBuilding, 0);
		}
		else {
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, active_building, 0, 0);
		}
		if (*(unsigned short*) (active_building + 0x27) == gm_LocalPlayerSlot || (d2_ScratchEntityUiFlags & 0x1000)) {
			d3_UpdateCameraAtScreenEdges();
		}
	}
	if (d2_BldgUiCachedTargetEntity == active_building && d2_BldgUiCachedSelectedBldg == sv_SelectedBuilding &&
		d2_BuildingUiRefreshNeeded == 0) {
		return;
	}
	d2_SelectedEntityUiFlags =
		gm_GetEntityUiFlags(gm_LocalPlayerSlot, active_building, (unsigned short*) sv_SelectedBuilding, 0);
	d2_ClearStatusTextSlots();
	d2_BldgUiCachedTargetEntity = active_building;
	d2_BldgUiCachedSelectedBldg = sv_SelectedBuilding;
	d2_BuildingUiRefreshNeeded = 0;
}
#endif

/* --- d2_DrawMouseTooltip.c --- */
#if !defined(REBREW_GOLD)

/* removed conflicting: void d2_SelectFont(int); */
/* removed conflicting: void d2_DrawWordWrappedText(int, int, int, int, int, char*, int); */

/* ADDRESS: GOLDDETL 0x0051c090 */
void d2_DrawMouseTooltip(void)
{
	if (d2_HoverTextBuffer[0] != 0 && io_OptShowCursorTxt != 0) {
		d2_SelectFont(0x54);
		d2_DrawWordWrappedText(
			d2_MouseX - 0x36,
			d2_MouseY + 0x34,
			0xa0,
			0x60,
			d2_ScreenSurface,
			d2_HoverTextBuffer,
			0xa8
		);
	}
}
#endif

/* --- d2_DrawStatusBannerText.c --- */
extern char d2_StatusBannerText[];
extern int d2_StatusBannerStartTick;

/* removed conflicting: void d2_SelectFont(int); */
/* removed conflicting: void d2_DrawWordWrappedText(int, int, int, int, int, char*, int); */
#ifdef REBREW_GOLD
void d2_AddDirtyRect(int, int, int, int);
extern int d2_LastTextWidth;
extern int d2_LastTextHeight;
#endif

/* ADDRESS: GOLDDETL 0x0051c0e0 */
/* ADDRESS: GOLDDE 0x0052e0c0 */
void d2_DrawStatusBannerText(void)
{
	int x;
	int y;

	if (d2_StatusBannerText[0] != 0) {
		d2_SelectFont(0x53);
		if (main_LoopFlags & 0x8000) {
			x = d2_CenterX - 0x12c;
			y = (d2_UiCenterScale * 505.0f);
		}
		else {
			x = d2_CenterX - 0x12c;
			y = (d2_UiCenterScale * 575.0f);
		}
		d2_DrawWordWrappedText(x, y, 0x258, 0x18, d2_ScreenSurface, d2_StatusBannerText, 0x28);
#ifdef REBREW_GOLD
		d2_AddDirtyRect(x, y, d2_LastTextWidth, d2_LastTextHeight);
#endif
		if ((*(unsigned int*) &gm_GameTicks) >= (unsigned int) (d2_StatusBannerStartTick + 0x15e)) {
			d2_StatusBannerText[0] = 0;
		}
	}
}

/* --- d3_ClearSceneObjectCache.c --- */
extern s_7e46c0 d2_StatusTextObjectCache[32];
#define VA_7E46C0 ((int) d2_StatusTextObjectCache)
#define VA_7E5FC0 ((int) &d2_StatusTextObjectCache + 0x1900)

#if defined(REBREW_GOLDDETL)
#define SCENE_OBJECT_CACHE ((int) d2_StatusTextObjectCache)
#define SCENE_OBJECT_CACHE_END ((int) &d2_StatusTextObjectCache + 0x1900)
#else
#define SCENE_OBJECT_CACHE VA_7E46C0
#define SCENE_OBJECT_CACHE_END VA_7E5FC0
#endif

/* ADDRESS: GOLD 0x0052e1a0 */
/* ADDRESS: GOLDTL 0x00533880 */
/* ADDRESS: GOLDDETL 0x0051c170 */
/* ADDRESS: GOLDDE 0x0052e170 */
void d3_ClearSceneObjectCache(void)
{
	int a;

	for (a = SCENE_OBJECT_CACHE; a < SCENE_OBJECT_CACHE_END; a += 0xc8) {
		*(int*) a = 0;
	}
}

/* --- d2_ClearStatusTextSlots.c --- */
extern s_7e46c0 d2_StatusTextObjectCache[32];
#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
typedef D3_OBJECT_VIEW_GOLD STATUS_TEXT_VIEW;
#define STATUS_TEXT_PICK_MASK pick_mask
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef D3_OBJECT_VIEW_TL STATUS_TEXT_VIEW;
#define STATUS_TEXT_PICK_MASK pick_mask.s32
#endif

#if defined(REBREW_GOLDDETL)
#define STATUS_TEXT_TABLE_VA ((int) d2_StatusTextObjectCache)
#elif defined(REBREW_GOLD)
#define STATUS_TEXT_TABLE_VA ((int) d2_StatusTextObjectCache)
#else
#define STATUS_TEXT_TABLE_VA ((int) d2_StatusTextObjectCache)
#endif

/* ADDRESS: GOLDTL 0x005338a0 */
/* ADDRESS: GOLDDETL 0x0051c190 */
/* ADDRESS: GOLDDE 0x0052e190 */
void d2_ClearStatusTextSlots(void)
{
	int a;

	for (a = STATUS_TEXT_TABLE_VA; a < STATUS_TEXT_TABLE_VA + 0x1900; a += 0xc8) {
		if (*(int*) a != 0) {
			(*(STATUS_TEXT_VIEW**) a)->STATUS_TEXT_PICK_MASK = 0;
		}
		*(int*) a = 0;
	}
}

/* --- RegisterStatusText.c --- */
#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
typedef D3_OBJECT_VIEW_GOLD SCENE_OBJECT_VIEW;
#define SCENE_PICK_MASK pick_mask
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef D3_OBJECT_VIEW_TL SCENE_OBJECT_VIEW;
#define SCENE_PICK_MASK pick_mask.s32
#endif

/* SIZE 0xc8 */
typedef struct {
	char* obj;
	char name[0x40];
	int arg;
	char path[0x80];
} Cache;

extern s_7e46c0 d2_StatusTextObjectCache[32];

/* removed conflicting: char* d3_FindSceneObjectByName(char* name, int mode); */

/* ADDRESS: GOLDDETL 0x0051c1c0 */
/* ADDRESS: GOLDDE 0x0052e1c0 */
char* RegisterStatusText(char* name, char* path, int arg)
{
	char buf[256];
	int i;

	for (i = 0; i < 32; i++) {
		if (((Cache*) d2_StatusTextObjectCache)[i].obj != 0 &&
			strcmp(((Cache*) d2_StatusTextObjectCache)[i].name, name) == 0) {
			((SCENE_OBJECT_VIEW*) ((Cache*) d2_StatusTextObjectCache)[i].obj)->SCENE_PICK_MASK = 1;
			return ((Cache*) d2_StatusTextObjectCache)[i].obj;
		}
	}
	for (i = 0; i < 32; i++) {
		if (((Cache*) d2_StatusTextObjectCache)[i].obj == 0) {
			break;
		}
	}
	if (i >= 32) {
		sprintf(buf, "RegisterStatusText(): Too many Objects:%s", name);
		return 0;
	}
	((Cache*) d2_StatusTextObjectCache)[i].obj = (char*) d3_FindSceneObjectByName((int) name, 2);
	if (((Cache*) d2_StatusTextObjectCache)[i].obj == 0) {
		sprintf(buf, "RegisterStatusText(): Object not found: %s", name);
		return 0;
	}
	((Cache*) d2_StatusTextObjectCache)[i].arg = arg;
	strncpy(((Cache*) d2_StatusTextObjectCache)[i].path, path, 0x80);
	strncpy(((Cache*) d2_StatusTextObjectCache)[i].name, name, 0x40);
	((Cache*) d2_StatusTextObjectCache)[i].path[0x7f] = 0;
	((Cache*) d2_StatusTextObjectCache)[i].name[0x3f] = 0;
	((SCENE_OBJECT_VIEW*) ((Cache*) d2_StatusTextObjectCache)[i].obj)->SCENE_PICK_MASK = 1;
	return ((Cache*) d2_StatusTextObjectCache)[i].obj;
}

/* --- d2_ShowStatusBanner.c --- */
extern char d2_StatusBannerText[];
extern int d2_StatusBannerStartTick;
extern volatile int gm_GameTicks;

#ifdef REBREW_GOLD
#define VA_6A251C ((int) &d2_StatusBannerStartTick)
#undef VA_7E5FC0
#define VA_7E5FC0 ((int) d2_StatusBannerText)
#else
#define VA_6A251C ((int) &d2_StatusBannerStartTick)
#undef VA_7E5FC0
#define VA_7E5FC0 ((int) d2_StatusBannerText)
#endif

#if defined(REBREW_GOLDDETL)
#define STATUS_BANNER_TEXT ((int) d2_StatusBannerText)
#define STATUS_BANNER_TIME ((int) &d2_StatusBannerStartTick)
#else
#define STATUS_BANNER_TEXT VA_7E5FC0
#define STATUS_BANNER_TIME VA_6A251C
#endif

/* ADDRESS: GOLDDETL 0x0051c330 */
/* ADDRESS: GOLD 0x0052e360 */
/* ADDRESS: GOLDDE 0x0052e330 */
void d2_ShowStatusBanner(char* a)
{
	strcpy((char*) STATUS_BANNER_TEXT, a);
	*(int*) STATUS_BANNER_TIME = gm_GameTicks;
}

/* --- d2_CreateButtonRow.c --- */

int d2_MeasureTextWidth(char* s, int font);
/* removed conflicting: int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId); */

/* ADDRESS: GOLDTL 0x00533a60 */
/* ADDRESS: GOLD 0x0052e380 */
/* ADDRESS: GOLDDETL 0x0051c350 */
/* ADDRESS: GOLDDE 0x0052e350 */
void d2_CreateButtonRow(int windowId, int y, int* outIds, int labelCount, ...)
{
#ifdef REBREW_GOLD
	GuiWin* winp;
#else
	D2_WIN* winp;
#endif
	va_list ap;
	char buf[32][64];
	char* src;
	int maxw;
	int i;
	int w;
	int step;
	int start;

#ifdef REBREW_GOLD
	winp = &((GuiWin*) d2_Windows)[windowId];
#else
	winp = &((D2_WIN*) d2_Windows)[windowId];
#endif
	maxw = 0;
	va_start(ap, labelCount);
	for (i = 0; i < labelCount; i++) {
		src = va_arg(ap, char*);
		strcpy(buf[i], src);
#ifdef REBREW_GOLD
		w = d2_MeasureTextWidth(src, winp->font) + 0x20;
#else
		w = d2_MeasureTextWidth(src, ((D2_WIN_VIEW_TL*) winp)->default_font_id) + 0x20;
#endif
		if (w > maxw) {
			maxw = w;
		}
	}
	va_end(ap);
	start = winp->width / (labelCount + 1);
	if (maxw > start) {
		step = maxw + 8;
		if (step * labelCount > winp->width) {
			start = (step * labelCount - winp->width) / 2 + step / 2;
		}
		else {
			start = (winp->width - step * labelCount) / 2 + step / 2;
		}
	}
	else {
		step = start;
	}
	for (i = 0; i < labelCount; i++) {
		w = d2_AddWindowTextButton((char*) (start + step * i - maxw / 2), y, 0xbf, (int) buf[i], windowId);
		outIds[i] = w;
#ifdef REBREW_GOLD
		d2_Controls[w].font = 0x53;
#else
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[w].font)) = 0x53;
#endif
		d2_SetElementWidth(w, maxw);
	}
}

/* --- d2_LayoutCenteredButtonRow.c --- */

/* removed dup: extern Win_1015f40 d2_Windows[0x60]; */

int d2_MeasureTextWidth(char* s, int font);
/* removed conflicting: int d2_AddWindowTextButton(int x, int y, int resource_id, int text, int window_id); */
void d2_SetElementWidth(int element, int width);
#ifdef REBREW_GOLD

#endif
/* ADDRESS: GOLDTL 0x00533bb0 */
/* ADDRESS: GOLDDETL 0x0051c4a0 */
/* ADDRESS: GOLDDE 0x0052e4b0 */
void d2_LayoutCenteredButtonRow(int windowId, int y, int* button_ids, int labelCount, ...)
{
#ifdef REBREW_GOLD
	H105_D2_WIN* winp;
	int maxw;
	char buf[32][64];
	va_list ap;
	char* src;
	int i;
	int w;
	int q;
	int step;
	int start;
	int span;

	winp = &((H105_D2_WIN*) d2_Windows)[windowId];
	maxw = 0;
	va_start(ap, labelCount);
	for (i = 0; i < labelCount; i++) {
		src = va_arg(ap, char*);
		strcpy(buf[i], src);
		w = d2_MeasureTextWidth(src, 0x54) + 0x20;
		if (w > maxw) {
			maxw = w;
		}
	}
	va_end(ap);
	q = winp->width / (labelCount + 1);
	start = q;
	if (maxw > q) {
		step = maxw + 8;
		span = step * labelCount;
		if (span > winp->width) {
			start = (span - winp->width) / 2 + step / 2;
		}
		else {
			start = (winp->width - span) / 2 + step / 2;
		}
	}
	else {
		step = q;
	}

	for (i = 0; i < labelCount; i++, start += step) {
		w = d2_AddWindowTextButton((char*) (start - maxw / 2), y, 0xc5, (int) buf[i], windowId);
		button_ids[i] = w;
		((H105_D2_CONTROL_TL*) (d2_Controls))[w].font = 0x54;
		d2_SetElementWidth(w, maxw);
	}
#else
	H105_D2_WIN* winp;
	va_list ap;
	char buf[32][64];
	char* src;
	int maxw;
	int i;
	int w;
	int step;
	int start;

	winp = &((H105_D2_WIN*) d2_Windows)[windowId];
	maxw = 0;
	va_start(ap, labelCount);
	for (i = 0; i < labelCount; i++) {
		src = va_arg(ap, char*);
		strcpy(buf[i], src);
		w = d2_MeasureTextWidth(src, 0x54) + 0x20;
		if (w > maxw) {
			maxw = w;
		}
	}
	va_end(ap);
	start = winp->width / (labelCount + 1);
	if (maxw > start) {
		step = maxw + 8;
		if (step * labelCount > winp->width) {
			start = (step * labelCount - winp->width) / 2 + step / 2;
		}
		else {
			start = (winp->width - step * labelCount) / 2 + step / 2;
		}
	}
	else {
		step = start;
	}
	for (i = 0; i < labelCount; i++) {
		w = d2_AddWindowTextButton((char*) (start + step * i - maxw / 2), y, 0xc5, (int) buf[i], windowId);
		button_ids[i] = w;
		*(int*) (((char*) &((H105_D2_CONTROL_TL*) d2_Controls)[w].font)) = 0x54;
		d2_SetElementWidth(w, maxw);
	}
#endif
}

/* --- d2_MarkDialogFormControls.c --- */

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x20];
	int alive;
	char pad24[0x24];
	int marked;
	char pad4c[4];
	void* home;
	char pad54[0x2a0];
} H106_Unit;

/* SIZE 0x2bc */
typedef struct {
	char pad0[0x190];
	int x190;
	char pad194[0xc];
	int x1a0;
	char pad1a4[0x118];
} Home;

#ifdef REBREW_GOLD

/* Gold's form records are 0x2ac bytes (Gold_TL's 0x2bc); its controls are gold_gui.h's D2_CONTROL_GOLD */
typedef struct D2_FORM_GOLD {
	char pad0[0x190];
	int x190;
	char pad194[0x0c];
	int x1a0;
	char pad1a4[0x108];
} D2_FORM_GOLD;
#endif
extern int d2_MarkedDialogControlCount;
extern unsigned short d2_MarkedDialogControlIds[];
extern D2_FORM_RECORD d2_Forms[];

/* ADDRESS: GOLDDETL 0x0051c5e0 */
/* ADDRESS: GOLD 0x0052e630 */
/* ADDRESS: GOLDDE 0x0052e600 */
void d2_MarkDialogFormControls(int mark)
{
	int i;
	int k;
#if defined(REBREW_GOLD)
	D2_FORM_GOLD* h;

	if (mark != 0) {
		d2_MarkedDialogControlCount = 0;
		for (i = 0; i < 48; i++) {
			if (((D2_FORM_GOLD*) d2_Forms)[i].x190 != 0 && ((D2_FORM_GOLD*) d2_Forms)[i].x1a0 != 0) {
				h = &((D2_FORM_GOLD*) d2_Forms)[i];
				/* Gold's native compares against 0x300 here, like GOLDDETL (d2_capacity.h gives English 0x400) */
				for (k = 0; k < 0x300; k++) {
					if (((D2_CONTROL_GOLD*) d2_Controls)[k].kind != 0 &&
						((D2_CONTROL_GOLD*) d2_Controls)[k].value_040 == (int) h &&
						((D2_CONTROL_GOLD*) d2_Controls)[k].value_038 == 0) {
						d2_MarkedDialogControlIds[d2_MarkedDialogControlCount++] = (unsigned short) k;
						((D2_CONTROL_GOLD*) d2_Controls)[k].value_038 = 1;
					}
				}
			}
		}
	}
	else {
		for (i = 0; i < d2_MarkedDialogControlCount; i++) {
			((D2_CONTROL_GOLD*) d2_Controls)[d2_MarkedDialogControlIds[i]].value_038 = 0;
		}
	}
#else
	Home* h;

	if (mark != 0) {
		d2_MarkedDialogControlCount = 0;
		for (i = 0; i < 48; i++) {
			if (((Home*) d2_Forms)[i].x190 != 0 && ((Home*) d2_Forms)[i].x1a0 != 0) {
				h = &((Home*) d2_Forms)[i];
				for (k = 0; k < d2_ELEMENT_CAPACITY; k++) {
					if ((*&((H106_D2_CONTROL_TL*) d2_Controls)[k].kind) != 0 &&
						(*(void**) &((H106_D2_CONTROL_TL*) d2_Controls)[k].value_050) == h &&
						(*&((H106_D2_CONTROL_TL*) d2_Controls)[k].value_048) == 0) {
						d2_MarkedDialogControlIds[d2_MarkedDialogControlCount++] = k;
						(*&((H106_D2_CONTROL_TL*) d2_Controls)[k].value_048) = 1;
					}
				}
			}
		}
	}
	else {
		for (i = 0; i < d2_MarkedDialogControlCount; i++) {
			(*&((H106_D2_CONTROL_TL*) d2_Controls)[d2_MarkedDialogControlIds[i]].value_048) = 0;
		}
	}
#endif
}

/* --- d2_DrawPanelFrame.c --- */

/* removed conflicting: void d2_AddElementToWindow(int, int, int, int); */

/* ADDRESS: GOLDDETL 0x0051c6b0 */
/* ADDRESS: GOLDDE 0x0052e6d0 */
void d2_DrawPanelFrame(int wnd, int page, int icon)
{
	unsigned char* p;

	d2_AddElementToWindow(0x257, 9, 0x520, wnd);
	if (icon != 0) {
		d2_AddElementToWindow(0xb, 9, icon, wnd);
	}
	else {
		p = (unsigned char*) d2_VisitedBuilding;
		if (p == 0) {
			p = d2_InteriorBuilding;
		}
		if (p == 0) {
			d2_AddElementToWindow(0xb, 9, 0x520, wnd);
		}
		else {
			d2_AddElementToWindow(0xb, 9, *p + 0x427, wnd);
		}
	}
	p = (unsigned char*) d2_VisitedBuilding;
	if (p == 0) {
		p = d2_InteriorBuilding;
	}
	if (p == 0) {
		d2_AddElementToWindow(0x257, 9, 0x444, wnd);
	}
	else if (page != 0x73b) {
		d2_AddElementToWindow(0x257, 9, *p + 0x427, wnd);
	}
	else {
		d2_AddElementToWindow(0x1eb, 9, 0x520, wnd);
		d2_AddElementToWindow(0x1eb, 9, *p + 0x427, wnd);
	}
	if (page != 0x73b) {
		d2_AddElementToWindow(0, 0, page, wnd);
		d2_AddElementToWindow(0, 0x190, page + 1, wnd);
		d2_AddElementToWindow(0, 0x4d, page + 2, wnd);
		d2_AddElementToWindow(0x247, 0x4d, page + 3, wnd);
	}
	else {
		d2_AddElementToWindow(0, 0, 0x73b, wnd);
		d2_AddElementToWindow(0, 0x43, 0x73d, wnd);
		d2_AddElementToWindow(0x1f7, 0x43, 0x73e, wnd);
		d2_AddElementToWindow(0, 0x1a8, 0x73c, wnd);
	}
	((int*) ((char*) &d2_Windows[d2_CurrentWindowId] + D2_WINDOW_MARGINS))[0] = 0x18;
	((int*) ((char*) &d2_Windows[d2_CurrentWindowId] + D2_WINDOW_MARGINS))[1] = 0x18;
	((int*) ((char*) &d2_Windows[d2_CurrentWindowId] + D2_WINDOW_MARGINS))[2] = 0x18;
	((int*) ((char*) &d2_Windows[d2_CurrentWindowId] + D2_WINDOW_MARGINS))[3] = 0x18;
}

/* --- d2_CreateWindowScrollbar.c --- */

/* Offsets of the scroll position, scroll step and scroll controls of a window. */
#ifdef REBREW_GOLD
#define WINDOW_SCROLL 0x248
#undef WINDOW_SCROLL_STEP
#define WINDOW_SCROLL_STEP 0x264
#undef WINDOW_SCROLL_CONTROLS
#define WINDOW_SCROLL_CONTROLS 0x3a8
#else
#define WINDOW_SCROLL 0x258
#undef WINDOW_SCROLL_STEP
#define WINDOW_SCROLL_STEP 0x274
#undef WINDOW_SCROLL_CONTROLS
#define WINDOW_SCROLL_CONTROLS 0x3b8
#endif

extern char str_empty[];

/* removed conflicting: int d2_AddElementToWindow(int x, int y, int kind, int owner); */

/* ADDRESS: GOLDDETL 0x0051c830 */
/* ADDRESS: GOLDDE 0x0052e860 */
int d2_CreateWindowScrollbar(int x, int y, int owner, int other, int step, int* id2, int* id1, int* id3)
{
	char* window;

	window = (char*) &d2_Windows[other];
	*id1 = d2_AddElementToWindow(x, y, 3, owner);
	((int*) ((char*) &d2_Windows[owner] + WINDOW_SCROLL_CONTROLS))[0] = *id1;
	((D2_GUI_CONTROL*) d2_Controls)[*id1].value_05c = 1;
	((D2_GUI_CONTROL*) d2_Controls)[*id1].flags_1d0 = 3;
	*id2 = d2_AddElementToWindow(x, y + 0x2a, 4, owner);
	((int*) ((char*) &d2_Windows[owner] + WINDOW_SCROLL_CONTROLS))[1] = *id2;
	((D2_GUI_CONTROL*) d2_Controls)[*id2].value_05c = 1;
	((D2_GUI_CONTROL*) d2_Controls)[*id2].flags_1d0 = 3;
	((D2_GUI_CONTROL*) d2_Controls)[*id2].value_1f0 = other;
	((D2_GUI_CONTROL*) d2_Controls)[*id1].value_1f0 = other;
	*id3 = d2_ShowTxt(x - 0x13, y + 0x19, str_empty, owner);
	((int*) ((char*) &d2_Windows[owner] + WINDOW_SCROLL_CONTROLS))[2] = *id3;
	((D2_GUI_CONTROL*) d2_Controls)[*id3].font = 0x54;
	((D2_GUI_CONTROL*) d2_Controls)[*id3].value_06c = 1;
	((D2_GUI_CONTROL*) d2_Controls)[*id3].width = 0x30;
	*(int*) (window + WINDOW_SCROLL) = 0;
	*(int*) (window + WINDOW_SCROLL_STEP) = step;
	return 1;
}

/* --- d2_InitWindowBounds.c --- */

/* Offsets of the size and of the background resource of a window. */
#ifdef REBREW_GOLD
#define WINDOW_WIDTH 0x8
#define WINDOW_RESOURCE 0x388
#else
#define WINDOW_WIDTH 0xc
#define WINDOW_RESOURCE 0x398
#endif

typedef struct WINDOW_BOUNDS {
	char pad0[WINDOW_WIDTH];
	D2_COORD width;
	D2_COORD height;
	char pad1[WINDOW_RESOURCE - WINDOW_WIDTH - 2 * sizeof(D2_COORD)];
	int resource;
	char pad2[D2_WINDOW_MARGINS - WINDOW_RESOURCE - 4];
	int margins[4];
	char pad3[D2_WINDOW_SIZE - D2_WINDOW_MARGINS - 0x10];
} WINDOW_BOUNDS;

typedef struct RESOURCE_SIZE {
	char pad0[0x50];
	short width;
	short height;
} RESOURCE_SIZE;
/* SIZE 0x54 */

/* ADDRESS: GOLD 0x0052ea60 */
/* ADDRESS: GOLDTL 0x005340f0 */
/* ADDRESS: GOLDDETL 0x0051c9e0 */
/* ADDRESS: GOLDDE 0x0052ea30 */
void d2_InitWindowBounds(int index)
{
	RESOURCE_SIZE* size;

	if (((WINDOW_BOUNDS*) d2_Windows)[index].resource != -1) {
		size = &((RESOURCE_SIZE*) d2_FileObjTable)[((WINDOW_BOUNDS*) d2_Windows)[index].resource];
		((WINDOW_BOUNDS*) d2_Windows)[index].width = size->width;
		((WINDOW_BOUNDS*) d2_Windows)[index].height = size->height;
		((WINDOW_BOUNDS*) d2_Windows)[index].margins[0] = 0x18;
		((WINDOW_BOUNDS*) d2_Windows)[index].margins[1] = 0x18;
		((WINDOW_BOUNDS*) d2_Windows)[index].margins[2] = 0x1b;
		((WINDOW_BOUNDS*) d2_Windows)[index].margins[3] = 0xb;
	}
}

/* --- d2_DrawSegmentedBar.c --- */

#ifdef REBREW_GOLD
int d2_AddElementToWindow(short x, short y, int id, int win);
#else
/* removed conflicting: void d2_AddElementToWindow(int, int, int, int); */
#endif

/* ADDRESS: GOLDDETL 0x0051ca50 */
/* ADDRESS: GOLDDE 0x0052eaa0 */
void d2_DrawSegmentedBar(int x0, int y, int len, int t)
{
	int w;
	int n;
	int rem;
	int i;

	w = *(short*) (d2_FileObjTable + t * 0x54 + 0x50) + 2;
	n = (len * 0.04761905f);
	rem = n % 2;
	n /= 2;
	for (i = 0; i < n; i++) {
		d2_AddElementToWindow(x0 + i * w, y, t, d2_CurrentWindowId);
	}
	if (rem != 0) {
		d2_AddElementToWindow(x0 + i * w, y, t + 1, d2_CurrentWindowId);
	}
}

/* --- d2_DrawSkillBar.c --- */
/* Draws a two-colour bar: the current value (gm_GetScaledEntitySkill) against the */
/* stored one at p[idx + 0x80], one segment image per 21 units and a half */
/* segment for an odd count. Values within 1% draw as one plain bar. When */
/* cur > max the odd stored-value segment reuses image `bar`, not `bar + 1`; */
/* the binary does this (its tail is cross-jumped with the other arm). */

typedef struct BarImg {
	char pad0[0x50];
	short w;
	char pad52[2];
} BarImg;
/* SIZE 0x54 */

#ifdef REBREW_GOLD
/* removed conflicting: int d2_AddElementToWindow(short x, short y, int a3, int win); */
#else
int d2_AddElementToWindow(int x, int y, int a3, int win);
#endif

/* ADDRESS: GOLDDETL 0x0051cb00 */
/* ADDRESS: GOLDDE 0x0052eb50 */
void d2_DrawSkillBar(int x, int y, char* entity, int skillIndex, int bar)
{
	int w;
	int cur;
	int max;
	int m;
	int d;
	int n;
	int r;
	int half;
	int i;

	w = ((BarImg*) d2_FileObjTable)[bar].w + 2;
	cur = gm_GetScaledEntitySkill(entity, skillIndex);
	max = (unsigned char) entity[skillIndex + 0x80];
	if (cur > max) {
		m = cur;
	}
	else {
		m = max;
	}
	d = cur - max;
	if (fabs(d) / m > 0.01f) {
		if (cur < max) {
			n = (max * 0.0476190485f);
			r = n % 2;
			half = n / 2;
			for (i = 0; i < half; i++) {
				d2_AddElementToWindow(x + i * w, y, bar + 2, d2_CurrentWindowId);
			}
			if (r) {
				d2_AddElementToWindow(x + i * w, y, bar + 3, d2_CurrentWindowId);
			}
			n = (cur * 0.0476190485f);
			r = n % 2;
			half = n / 2;
			for (i = 0; i < half; i++) {
				d2_AddElementToWindow(x + i * w, y, bar, d2_CurrentWindowId);
			}
			if (r) {
				d2_AddElementToWindow(x + i * w, y, bar + 1, d2_CurrentWindowId);
			}
		}
		else if (cur > max) {
			n = (cur * 0.0476190485f);
			r = n % 2;
			half = n / 2;
			for (i = 0; i < half; i++) {
				d2_AddElementToWindow(x + i * w, y, bar + 4, d2_CurrentWindowId);
			}
			if (r) {
				d2_AddElementToWindow(x + i * w, y, bar + 5, d2_CurrentWindowId);
			}
			n = (max * 0.0476190485f);
			r = n % 2;
			half = n / 2;
			for (i = 0; i < half; i++) {
				d2_AddElementToWindow(x + i * w, y, bar, d2_CurrentWindowId);
			}
			if (r) {
				d2_AddElementToWindow(x + i * w, y, bar, d2_CurrentWindowId);
			}
		}
	}
	else {
		n = (max * 0.0476190485f);
		r = n % 2;
		half = n / 2;
		for (i = 0; i < half; i++) {
			d2_AddElementToWindow(x + i * w, y, bar, d2_CurrentWindowId);
		}
		if (r) {
			d2_AddElementToWindow(x + i * w, y, bar + 1, d2_CurrentWindowId);
		}
	}
}

/* --- d3_BeginSelectionBox.c --- */

#define MAX_(a, b) ((a) > (b) ? (a) : (b))
#define MIN_(a, b) ((a) < (b) ? (a) : (b))

/* ADDRESS: GOLDDETL 0x0051ce10 */
/* ADDRESS: GOLDDE 0x0052ee50 */
void d3_BeginSelectionBox(void)
{
	int a;
	int b;

	a = MIN_(MAX_(d3_ViewportLeft, io_ActiveCursorX), d3_ViewportRight - 1);
	b = MIN_(MAX_(d3_ViewportTop, io_ActiveCursorY), d3_ViewportBottom - 1);
	d3_SelectionBoxStartX = a;
	d3_SelectionBoxEndX = a;
	d3_SelectionBoxActive = 1;
	d3_SelectionBoxStartY = b;
	d3_SelectionBoxEndY = b;
}

/* --- d3_ClearSelectionBox.c --- */

/* ADDRESS: GOLDTL 0x005345a0 */
/* ADDRESS: GOLDDETL 0x0051ce90 */
/* ADDRESS: GOLDDE 0x0052eed0 */
void d3_ClearSelectionBox(void)
{
	d3_SelectionBoxActive = 0;
}

/* --- d3_UpdateCharacterBoxSelection.c --- */
#if !defined(REBREW_GOLD)
typedef struct {
	float x;
	float y;
	float z;
} H114_Vec3;
/* SIZE 0xc */

/* the centre accumulator is a 4-float vector; only x, y and z are summed */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} H114_Vec4;
/* SIZE 0x10 */

typedef struct {
	float m[4][4];
} Mat4;
/* SIZE 0x40 */

typedef float* (*BoundsFn)(char*, char*, int);

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern int d3_SelectionBoxStartX;
extern int d3_SelectionBoxStartY;
extern int d3_SelectionBoxEndX;
extern int d3_SelectionBoxEndY;
extern float d3_ProjectionMatrix[16];
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
void d3_UpdateObjectCameraTransform(char*, char*, int);
H114_Vec3* __stdcall D3DXVec3Project(H114_Vec3*, H114_Vec3*, char*, Mat4*, Mat4*, Mat4*);

/* ADDRESS: GOLDDETL 0x0051cea0 */
void d3_UpdateCharacterBoxSelection(void)
{
	int x0;
	int x1;
	int y0;
	int y1;
	H114_Vec3 v;
	H114_Vec4 c;
	Mat4 m;
	int k;
	char* e;
	char* o;
	char* s;
	char* sub;
	float* p;
	int i;

	if (d3_SelectionBoxActive != 0) {
		d3_SelectionBoxEndX = MIN(MAX(d3_ViewportLeft, io_ActiveCursorX), d3_ViewportRight - 1);
		d3_SelectionBoxEndY = MIN(MAX(d3_ViewportTop, io_ActiveCursorY), d3_ViewportBottom - 1);
		x0 = MIN(d3_SelectionBoxStartX, d3_SelectionBoxEndX);
		y0 = MIN(d3_SelectionBoxStartY, d3_SelectionBoxEndY);
		x1 = MAX(d3_SelectionBoxStartX, d3_SelectionBoxEndX);
		y1 = MAX(d3_SelectionBoxStartY, d3_SelectionBoxEndY);
		for (k = 0; k < 32; k++) {
			e = ch_ContextCharacters[k];
			if (e == 0 || e[8] == 0) {
				continue;
			}
			i = ((int (*)(int, int, int, char*)) gm_GetEntityUiFlags)(gm_LocalPlayerSlot, 0, 0, e);
			e[0x188] = 0;
			if ((i & 0x800) == 0) {
				continue;
			}
			o = *(char**) (e + 0x184);
			if (o == 0 || *(int*) (o + 0x88) != d3_ActiveScene) {
				continue;
			}
			s = *(char**) (o + 0x34);
			if (*(char**) (s + 0x1cc) == 0) {
				continue;
			}
			d3_UpdateObjectCameraTransform(s, d3_ActiveCamera, 0);
			sub = *(char**) (s + 0x1cc);
			p = (*(BoundsFn*) (*(char**) (sub + 0x318) + 0x1f0))(s, sub, *(int*) (s + 0x1ec) + 0x48);
			if (p == 0) {
				continue;
			}
			c.x = 0.0f;
			c.y = 0.0f;
			c.z = 0.0f;
			m.m[0][1] = m.m[0][2] = m.m[0][3] = m.m[1][0] = m.m[1][2] = m.m[1][3] = m.m[2][0] = m.m[2][1] = m.m[2][3] =
				m.m[3][0] = m.m[3][1] = m.m[3][2] = 0.0f;
			m.m[0][0] = m.m[1][1] = m.m[2][2] = m.m[3][3] = 1.0f;
			for (i = 0; i < 8; i++) {
				c.x += p[0];
				c.y += p[1];
				c.z += p[2];
			}
			c.x *= 0.125f;
			c.y *= 0.125f;
			c.z *= 0.125f;
			v.x = c.x;
			v.y = c.y;
			v.z = c.z;
			if (v.z >= 0.0f) {
				D3DXVec3Project(&v, &v, d3_D3DViewport, (Mat4*) d3_ProjectionMatrix, &m, &m);
				if (v.z >= 0.0f && v.z <= 1.0f && x0 <= v.x && x1 >= v.x && y0 <= v.y && y1 >= v.y) {
					e[0x188] = 1;
				}
			}
		}
	}
}
#endif

/* --- d3_UpdateSelectionBoxCharacters.c --- */
#if !defined(REBREW_GOLD)
#undef MAXV
#define MAXV(a, b) (((a) > (b)) ? (a) : (b))
#undef MINV
#define MINV(a, b) (((a) < (b)) ? (a) : (b))

typedef struct {
	float x;
	float y;
	float z;
} H115_Vec3;
/* SIZE 0xc */

typedef struct {
	float x;
	float y;
	float z;
	float w;
} H115_Vec4;
/* SIZE 0x10 */

typedef struct {
	float m[16];
} H115_Mat4;
/* SIZE 0x40 */

extern int d3_SelectionBoxStartX;
extern int d3_SelectionBoxStartY;
extern int d3_SelectionBoxEndX;
extern int d3_SelectionBoxEndY;
extern float d3_ProjectionMatrix[16];

int gm_GetEntityControlMask(int who, char* obj);
void d3_UpdateObjectCameraTransform(char* obj, char* cam, int flag);
/* removed conflicting D3DXVec3Project */

typedef H115_Vec3* (*BoxFn)(char* obj, char* mesh, int arg);

/* Flags every selectable object whose box centre projects into the
 * drag rectangle. */
/* ADDRESS: GOLDDETL 0x0051d190 */
void d3_UpdateSelectionBoxCharacters(void)
{
	int x0;
	int x1;
	int y0;
	int y1;
	H115_Vec3 v;
	H115_Vec4 s;
	H115_Mat4 m;
	int k;
	char* obj;
	char* p;
	char* e;
	H115_Vec3* b;
	int i;

	if (d3_SelectionBoxActive == 0) {
		return;
	}
	d3_SelectionBoxEndX = MINV(MAXV(d3_ViewportLeft, io_ActiveCursorX), d3_ViewportRight - 1);
	d3_SelectionBoxEndY = MINV(MAXV(d3_ViewportTop, io_ActiveCursorY), d3_ViewportBottom - 1);
	x0 = MINV(d3_SelectionBoxStartX, d3_SelectionBoxEndX);
	y0 = MINV(d3_SelectionBoxStartY, d3_SelectionBoxEndY);
	x1 = MAXV(d3_SelectionBoxStartX, d3_SelectionBoxEndX);
	y1 = MAXV(d3_SelectionBoxStartY, d3_SelectionBoxEndY);
	for (k = 0; k < 32; k++) {
		obj = ch_ContextCharacters[k];
		if (obj == 0 || obj[8] == 0) {
			continue;
		}
		i = gm_GetEntityControlMask(gm_LocalPlayerSlot, obj);
		obj[0x188] = 0;
		if ((i & 0x800) == 0) {
			continue;
		}
		p = *(char**) (obj + 0x184);
		if (p == 0 || *(int*) (p + 0x88) != d3_ActiveScene) {
			continue;
		}
		e = *(char**) (p + 0x34);
		if (*(char**) (e + 0x1cc) == 0) {
			continue;
		}
		d3_UpdateObjectCameraTransform(e, d3_ActiveCamera, 0);
		b = (*(BoxFn*) (*(char**) (*(char**) (e + 0x1cc) + 0x318) +
						0x1f0))(e, *(char**) (e + 0x1cc), *(int*) (e + 0x1ec) + 0x48);
		if (b == 0) {
			continue;
		}
		s.x = 0.0f;
		s.y = 0.0f;
		s.z = 0.0f;
		m.m[1] = m.m[2] = m.m[3] = m.m[4] = m.m[6] = m.m[7] = m.m[8] = m.m[9] = m.m[11] = m.m[12] = m.m[13] = m.m[14] =
			0.0f;
		m.m[0] = m.m[5] = m.m[10] = m.m[15] = 1.0f;
		/* the reference adds the first corner eight times: b never advances */
		for (i = 0; i < 8; i++) {
			s.x += b->x;
			s.y += b->y;
			s.z += b->z;
		}
		s.x *= 0.125f;
		s.y *= 0.125f;
		s.z *= 0.125f;
		v.x = s.x;
		v.y = s.y;
		v.z = s.z;
		if (v.z >= 0.0f) {
			D3DXVec3Project(
				(H114_Vec3*) &v,
				(H114_Vec3*) &v,
				d3_D3DViewport,
				(Mat4*) d3_ProjectionMatrix,
				(Mat4*) &m,
				(Mat4*) &m
			);
			if (v.z >= 0.0f && v.z <= 1.0f && x0 <= v.x && x1 >= v.x && y0 <= v.y && y1 >= v.y) {
				obj[0x188] = 1;
			}
		}
	}
}
#endif

/* --- d3_DrawSelectionBox.c --- */
#if !defined(REBREW_GOLD)
extern int d3_SelectionBoxStartX;
extern int d3_SelectionBoxStartY;
extern int d3_SelectionBoxEndX;
extern int d3_SelectionBoxEndY;

/* ADDRESS: GOLDDETL 0x0051d480 */
void d3_DrawSelectionBox(void)
{
	if (d3_SelectionBoxActive != 0) {
		dd_BeginLines();
		dd_Line(d3_SelectionBoxStartX, d3_SelectionBoxStartY, d3_SelectionBoxEndX, d3_SelectionBoxStartY, -1);
		dd_Line(d3_SelectionBoxEndX, d3_SelectionBoxStartY, d3_SelectionBoxEndX, d3_SelectionBoxEndY + 1, -1);
		dd_Line(d3_SelectionBoxEndX, d3_SelectionBoxEndY, d3_SelectionBoxStartX, d3_SelectionBoxEndY, -1);
		dd_Line(d3_SelectionBoxStartX, d3_SelectionBoxEndY, d3_SelectionBoxStartX, d3_SelectionBoxStartY, -1);
		dd_EndLines();
	}
}
#endif

/* --- d2_HandleBookPageButton.c --- */

void d2_TurnBookPagesForward(void* obj);
void d2_TurnBookPagesBack(void* obj);

/* ADDRESS: GOLDDETL 0x0051d510 */
/* ADDRESS: GOLDDE 0x0052f340 */
void d2_HandleBookPageButton(void* obj)
{
	int v;

	v = *(int*) ((char*) &d2_DialogButtonAction);
	if (v == 0x767) {
		d2_TurnBookPagesForward(obj);
	}
	else if (v == 0x768) {
		d2_TurnBookPagesBack(obj);
	}
}

/* --- d2_OpenJournalBook.c --- */
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_book_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/client_types.h"

#include <stdarg.h>
#include <stdio.h>
extern unsigned char d3_WBufferEnabled;
/* removed conflicting: int d3_FindSceneObjectByName(int, int); */
char d3_SetObjectVisible(char*, char);
/* removed dup: char* d3_CreateSceneModelObject(char*, float*, float*, char*); */
void d3_UpdateObjectLighting(char*);
int d2_CreateRenderableForm(int, int, int);
/* removed conflicting: void d2_CaptureFormPageTextures(int, void*, void*); */
void d2_RenderFormToTextures(int);
void d2_SetFormControlsEnabled(int, int);
void d3_SetZEnable(int);
/* removed dup: SOUND_VOICE* sb_PlayVoice(char*, const char*, int, int, int, int, int); */
extern int d3snd_BookSampleBank;

/* ADDRESS: GOLD 0x0052f390 */
/* ADDRESS: GOLDDE 0x0052f360 */
char* d2_OpenJournalBook(int model, char* parent, signed char count, ...)
{
	D2_BOOK_RECORD* book;
	char* object;
	char upper[96];
	char lower[96];
	int i;
	int page;
	va_list ap;

	book = m_alloc(0x274, "f3_sv:OpenBook:b");
	if (book == 0) {
		return 0;
	}
	object = (char*) d3_FindSceneObjectByName(model, 1);
	book->f_0 = object;
	if (object == 0) {
		m_FreeTracked(book);
		return 0;
	}
	if (parent != 0) {
		d3_SetObjectVisible(object, 0);
		book->f_4.p = book->f_0;
		object = book->f_0;
		book->f_0 = (char*) d3_CreateSceneModelObject(
			*(char**) (object + 0x1f8),
			(float*) (object + 0x4c),
			(float*) (object + 0x84),
			parent
		);
	}
	else {
		book->f_4.s32 = 0;
	}
	*(unsigned char*) (book->f_0 + 0x210) &= 0xdf;
	d3_UpdateObjectLighting(book->f_0);
	book->f_271 = count;
	book->f_270 = 0;
	book->f_268 = -1;
	book->f_26c = -1;
	va_start(ap, count);
	for (i = 0; i < count; i++) {
		page = d2_CreateRenderableForm(0, 0, va_arg(ap, int));
		((int*) (((char*) book) + 0x228))[i] = page;
		if (page == 0) {
			va_end(ap);
			m_FreeTracked(book);
			return 0;
		}
		sprintf(upper, "Buch_Seite%i_oben_ns_nm", i + 1);
		sprintf(lower, "Buch_Seite%i_unten_ns_nm", i + 1);
		d2_CaptureFormPageTextures(((int*) (((char*) book) + 0x228))[i], upper, lower);
		d2_RenderFormToTextures(((int*) (((char*) book) + 0x228))[i]);
		if (i > 2) {
			d2_SetFormControlsEnabled(((int*) (((char*) book) + 0x228))[i], 0);
		}
	}
	va_end(ap);
	{
		char flag;

		flag = d3_WBufferEnabled;
		if (flag != 0) {
			book->f_272 = flag;
			d3_SetZEnable(0);
		}
	}
	sb_PlayVoice((char*) d3snd_BookSampleBank, "Aufklappen_s", 1, 0x3f, 0x7f, 0, 0);
	return (char*) book;
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/client_types.h"

#include <stdio.h>
#include <string.h>
extern D2_FORM_RECORD d2_Forms[];
/* removed conflicting: extern void d3_SetObjectVisible(int object, int on); */
/* removed conflicting: extern int d3_CreateSceneModelObject(int parent, int position, int rotation, int id); */
extern int d2_CreateRenderableForm(int x, int y, int formName);
extern void d3_SetZEnableMode(int on);
/* removed conflicting: extern void sb_PlayVoice(int bank, char* name, int loop, int pan, int vol, int fade_in, int repeat_interval); */

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x51d530: addresses read from its body (D18) */
#define D2_BOOK_FORM_TABLE_BASE ((int) d2_Forms + 0x1a4)
#else
#define D2_BOOK_FORM_TABLE_BASE ((int) &d2_Forms + 0x1a4)
#endif
/* ADDRESS: GOLDTL 0x00534c40 */
/* ADDRESS: GOLDDETL 0x0051d530 */
int* d2_OpenJournalBook(unsigned int sceneObjectName, int createModelInstance, char pageCount, ...)
{
	int tmp;
	int* journalBook;
	int pageLimit;
	int renderedPageIndex;
	char* pageArguments;
	char topPageTextureName[96];
	char bottomPageTextureName[96];
	unsigned int* formHandleSlot;

	journalBook = m_alloc(0x274, "f3_sv:OpenBook:b");
	if (journalBook == 0) {
		return 0;
	}
	tmp = d3_FindSceneObjectByName(sceneObjectName, 1);
	*journalBook = tmp;
	if (tmp == 0) {
		m_FreeTracked(journalBook);
		return 0;
	}
	if (createModelInstance != 0) {
		d3_SetObjectVisible(tmp, 0);
		tmp = *journalBook;
		journalBook[1] = tmp;
		*journalBook = d3_CreateSceneModelObject(
			*(void**) (tmp + 0x1fc),
			(void*) (tmp + 0x4c),
			(void*) (tmp + 0x84),
			(const char*) createModelInstance
		);
	}
	else {
		journalBook[1] = 0;
	}
	tmp = 0;
	renderedPageIndex = 0;
	*(unsigned char*) (*journalBook + 0x215) &= 0xf7;
	*((char*) journalBook + 0x271) = pageCount;
	*((char*) journalBook + 0x270) = 0;
	journalBook[0x9a] = -1;
	journalBook[0x9b] = -1;
	pageLimit = pageCount;
	if (tmp < pageLimit) {
		pageArguments = &pageCount;
		formHandleSlot = (unsigned int*) &journalBook[0x8a];
		while (tmp < pageLimit) {
			pageArguments = pageArguments + 4;
			*formHandleSlot = d2_CreateRenderableForm(0, 0, *(unsigned int*) pageArguments);
			if (*formHandleSlot == 0) {
				m_FreeTracked(journalBook);
				return 0;
			}
			tmp = renderedPageIndex + 1;
			sprintf(topPageTextureName, "Buch_Seite%i_oben_ns_nm", tmp);
			sprintf(bottomPageTextureName, "Buch_Seite%i_unten_ns_nm", tmp);
			d2_CaptureFormPageTextures(*formHandleSlot, topPageTextureName, bottomPageTextureName);
			{
				int i;
				for (i = 0; i < *(int*) (*(int*) (*(int*) (*journalBook + 0x1cc) + 0x318) + 0x1e4); i++) {
					if (strcmpi(
							*(char**) (*(int*) (*(int*) (*journalBook + 0x1cc) + 0x31c) + i * 4),
							topPageTextureName
						) == 0) {
						*(unsigned int*) (*formHandleSlot * 700 + (D2_BOOK_FORM_TABLE_BASE + 0x110)) =
							*(unsigned int*) (*(int*) (*(int*) (*(int*) (*journalBook + 0x1cc) + 0x31c) + i * 4) +
											  0x50);
						*(unsigned int*) (*(int*) (*(int*) (*(int*) (*journalBook + 0x1cc) + 0x31c) + i * 4) + 0x50) =
							*(unsigned int*) (*(int*) (*formHandleSlot * 700 + D2_BOOK_FORM_TABLE_BASE) + 0x20);
					}
					else if (
						strcmpi(
							*(char**) (*(int*) (*(int*) (*journalBook + 0x1cc) + 0x31c) + i * 4),
							bottomPageTextureName
						) == 0
					) {
						*(unsigned int*) (*formHandleSlot * 700 + (D2_BOOK_FORM_TABLE_BASE + 0x114)) =
							*(unsigned int*) (*(int*) (*(int*) (*(int*) (*journalBook + 0x1cc) + 0x31c) + i * 4) +
											  0x50);
						*(unsigned int*) (*(int*) (*(int*) (*(int*) (*journalBook + 0x1cc) + 0x31c) + i * 4) + 0x50) =
							*(unsigned int*) (*(int*) (*formHandleSlot * 700 + (D2_BOOK_FORM_TABLE_BASE + 4)) + 0x20);
					}
				}
			}
			d2_RenderFormToTextures(*formHandleSlot);
			if (renderedPageIndex > 2) {
				d2_SetFormControlsEnabled(*formHandleSlot, 0);
			}
			renderedPageIndex = tmp;
			formHandleSlot = formHandleSlot + 1;
		}
	}
finish:
	if ((unsigned char) (*(int*) &d3_WBufferEnabled) != 0) {
		*((char*) journalBook + 0x272) = (*(int*) &d3_WBufferEnabled);
		d3_SetZEnableMode(0);
	}
	sb_PlayVoice((void*) d3snd_BookSampleBank, "Aufklappen_s", 1, 0x3f, 0x7f, 0, 0);
	return journalBook;
}
#endif

/* --- d3_CloseBookPagerDialog.c --- */
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_book_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/client_types.h"

#include <stdarg.h>
#include <stdio.h>
/* removed conflicting: int d3_FindSceneObjectByName(int, int); */
char d3_SetObjectVisible(char*, char);
/* removed dup: char* d3_CreateSceneModelObject(char*, float*, float*, char*); */
void d3_UpdateObjectLighting(char*);
int d2_CreateRenderableForm(int, int, int);
/* removed conflicting: void d2_CaptureFormPageTextures(int, void*, void*); */
void d2_RenderFormToTextures(int);
void d2_SetFormControlsEnabled(int, int);
void d3_SetZEnable(int);
/* removed dup: SOUND_VOICE* sb_PlayVoice(char*, const char*, int, int, int, int, int); */
extern int d3snd_BookSampleBank;

#include "Develop/Units/d3/d3_object.h"
int d3_RemoveObjectAnim(char*);
void d2_RestoreFormPageTextures(int);
void d2_DestroyForm(int);
void d2_DestroyElement(int);

/* Inferred: close a book and release its temporary object and page resources. */

/* ADDRESS: GOLD 0x0052f560 */
/* ADDRESS: GOLDDE 0x0052f530 */
void d3_CloseBookPagerDialog(char* book)
{
	int i;
	if (book != 0) {
		d3_RemoveObjectAnim(*(char**) book);
		if (*(char**) (book + 4) != 0) {
			d3_SetObjectVisible(*(char**) (book + 4), 1);
			d3_DestroyObject(*(D3_OBJECT**) book);
			*(char**) book = *(char**) (book + 4);
		}
		for (i = 0; i < *(signed char*) (book + 0x271); ++i) {
			d2_RestoreFormPageTextures(((int*) (book + 0x228))[i]);
			d2_DestroyForm(((int*) (book + 0x228))[i]);
		}
		if (*(int*) (book + 0x268) != -1) {
			d2_DestroyElement(*(int*) (book + 0x268));
		}
		if (*(int*) (book + 0x26c) != -1) {
			d2_DestroyElement(*(int*) (book + 0x26c));
		}
		if (book[0x272] != 0) {
			d3_SetZEnable(1);
		}
		m_FreeTracked(book);
		sb_PlayVoice((char*) d3snd_BookSampleBank, "Zuklappen_s", 1, 0x3f, 0x7f, 0, 0);
	}
}
#else
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* SIZE 0x274 */
typedef struct {
	char* obj;
	char* next;
	char pad8[0x228 - 8];
	int items[16];
	int cb_a;
	int cb_b;
	char first;
	char count;
	char sound;
	char pad273;
} Pager;

/* SIZE 0x2bc */
typedef struct {
	char pad0[4];
	char* a;
	char* b;
	char padc[0x114 - 0xc];
	int va;
	int vb;
	char pad11c[0x2bc - 0x11c];
} H119_Item;

extern H119_Item g_10382e0[];
#include "Develop/DieGildeAddOn/game/game_data.h"

void d3_RemoveObjectAnim(char* o);
/* removed conflicting: void d3_SetObjectVisible(char* o, int v); */

void d2_DestroyForm(int h);
void d3_SetZEnableMode(int v);
/* removed conflicting: void sb_PlayVoice(int h, char* s, int a, int b, int c, int d, int e); */

/* ADDRESS: GOLDDETL 0x0051d820 */
void d3_CloseBookPagerDialog(Pager* p)
{
	char* e;
	int i;
	int j;

	if (p != 0) {
		d3_RemoveObjectAnim(p->obj);
		if (p->next != 0) {
			d3_SetObjectVisible(p->next, 1);
			for (j = 0; j < *(int*) (*(char**) (*(char**) (p->obj + 0x1cc) + 0x318) + 0x1e4); j++) {
				for (i = 0; i < p->count; i++) {
					e = (*(char***) (*(char**) (p->obj + 0x1cc) + 0x31c))[j];
					if (*(int*) (e + 0x50) == *(int*) (g_10382e0[p->items[i]].a + 0x20)) {
						*(int*) (e + 0x50) = g_10382e0[p->items[i]].va;
					}
					else if (*(int*) (e + 0x50) == *(int*) (g_10382e0[p->items[i]].b + 0x20)) {
						*(int*) (e + 0x50) = g_10382e0[p->items[i]].vb;
					}
				}
			}
			d3_DestroyObject((D3_OBJECT*) (p->obj));
			p->obj = p->next;
		}
		for (i = 0; i < p->count; i++) {
			d2_ResetFormBackground(p->items[i]);
			d2_DestroyForm(p->items[i]);
		}
		if (p->cb_a != -1) {
			d2_DestroyElement(p->cb_a);
		}
		if (p->cb_b != -1) {
			d2_DestroyElement(p->cb_b);
		}
		if (p->sound != 0) {
			d3_SetZEnableMode(1);
		}
		m_FreeTracked(p);
		sb_PlayVoice((void*) d3snd_BookSampleBank, "Zuklappen_s", 1, 0x3f, 0x7f, 0, 0);
	}
}
#endif

/* --- d2_UpdatePagedPanel.c --- */
/* SIZE 0x274 */
typedef struct {
	char pad0[0x228];
	int items[16];
	int owner2;
	int owner1;
	signed char first;
	signed char count;
} Panel;

extern int d2_PagedPanelParityToggle;

/* removed conflicting: void d2_TurnBookPagesBack(Panel*); */
/* removed conflicting: void d2_TurnBookPagesForward(Panel*); */

/* ADDRESS: GOLDDETL 0x0051d9c0 */
/* ADDRESS: GOLDDE 0x0052f600 */
void d2_UpdatePagedPanel(Panel* panel)
{
	int i;

	if (panel == 0) {
		return;
	}
	for (i = 0; i < panel->count; i++) {
		if (i < panel->first || i > panel->first + 1) {
			d2_SetFormControlsEnabled(panel->items[i], 0);
		}
	}
	if (panel->owner1 != -1 && d2_CurrentElementId == panel->owner1 && io_LeftButtonClicked != 0) {
		d2_TurnBookPagesBack(panel);
	}
	if (panel->owner2 != -1 && d2_CurrentElementId == panel->owner2 && io_LeftButtonClicked != 0) {
		d2_TurnBookPagesForward(panel);
	}
	for (i = panel->first + (unsigned char) d2_PagedPanelParityToggle; i < panel->count; i++) {
		if (i > panel->first + (unsigned char) d2_PagedPanelParityToggle) {
			break;
		}
		d2_RenderFormToTextures(panel->items[i]);
	}
	*(unsigned char*) &d2_PagedPanelParityToggle ^= 1;
}

/* --- d2_SetBookPageTextures.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern char str_empty[];

void d2_SetFormTextures(int, char*, char*);

int d2_SetBookPageTextures(char* o, char n)
{
	int i;

	if (o == 0) {
		return 0;
	}
	if (n > o[0x271]) {
		return 0;
	}
	for (i = 0; i < o[0x271]; i++) {
		if (i >= n && i <= n + 1) {
			d2_SetFormTextures(((int*) (o + 0x228))[i], o + 8 + (i & 3) * 0x80, str_empty);
		}
		else {
			d2_SetFormTextures(((int*) (o + 0x228))[i], str_empty, str_empty);
		}
	}
	return 1;
}
#endif

/* --- d2_TurnBookPages.c --- */

/* SIZE 0x7c */
typedef struct {
	char pad0[0x68];
	char* name;
	char pad6c;
	unsigned char flags;
	char pad6e[0xe];
} Page;

/* SIZE 0x284 (GOLD) / 0x590 (GOLDTL) */
typedef struct {
	char pad0[0xf4];
#if defined(REBREW_GOLD)
	char sounds[0x1c];
#else
	char sounds[0x328];
#endif
	Page pages[3];
} Pages;

/* SIZE 0x1f0 */
typedef struct {
	char pad0[0x1ec];
	Pages* pages;
} Model;

/* SIZE 0x272 */
typedef struct {
	Model* model;
	char pad4[0x224];
	int widgets[18];
	signed char page;
	signed char count;
} Book;

extern char str_empty[];

void d2_SetFormTextures(int, char*, char*);
/* removed conflicting: void d3_ApplyObjectAnimation(Model*, char*, int); */
/* removed conflicting: void d2_HandleBookPageButton(Book*); */
/* removed conflicting: void* sb_PlayVoice(char*, const char*, int, int, int, int, int); */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0052f740 */
/* ADDRESS: GOLDDE 0x0052f710 */
int d2_TurnBookPages(void* book_ptr, signed char dir)
{
	Book* book = (Book*) book_ptr;
	char top[0x40];
	char bottom[0x40];
	char name[0x200];
	Page* pg;
	char* r;
	int i;

	if (book == 0) {
		return 0;
	}
	if (dir >= 0) {
		if (book->page + 2 >= book->count) {
			return 0;
		}
	}
	else if (book->page - 2 < 0) {
		return 0;
	}
	for (i = 0; i < 3; i++) {
		strcpy(name, "buch\\Buch_vorblaettern.baf");
		r = StripPathAndExt(name);
		pg = &book->model->pages->pages[i];
		if (pg->name != 0 && strcmpi(pg->name, r) == 0 && dir > 0) {
			if (!(pg->flags & 0x20)) {
				return 0;
			}
			d3_RemoveObjectAnimation(book->model->pages->sounds, book->model->pages->pages[i].name);
		}
		strcpy(name, "buch\\Buch_zurueckblaettern.baf");
		r = StripPathAndExt(name);
		if (pg->name != 0 && strcmpi(pg->name, r) == 0) {
			if (!(pg->flags & 0x20) && dir > 0) {
				return 0;
			}
			d3_RemoveObjectAnimation(book->model->pages->sounds, book->model->pages->pages[i].name);
		}
	}
	for (i = 0; i < 3; i++) {
		if (book->model->pages->pages[i].name != 0 && !(book->model->pages->pages[i].flags & 0x20)) {
			return 0;
		}
	}
	for (i = 0; i < book->count; i++) {
		if (i >= (dir > 0 ? book->page : book->page - 2) && i <= (dir > 0 ? book->page + 4 : book->page + 2)) {
			sprintf(top, "Buch_Seite%i_oben_ns_nm", (i & 3) + 1);
			sprintf(bottom, "Buch_Seite%i_unten_ns_nm", (i & 3) + 1);
			d2_SetFormTextures(book->widgets[i], top, bottom);
			d2_SetFormControlsEnabled(book->widgets[i], 1);
		}
		else {
			d2_SetFormTextures(book->widgets[i], &(*str_empty), &(*str_empty));
			d2_SetFormControlsEnabled(book->widgets[i], 0);
		}
	}
	if (dir > 0) {
		d3_ApplyObjectAnimation(book->model, "buch\\Buch_vorblaettern.baf", 0x12);
	}
	else {
		d3_ApplyObjectAnimation(book->model, "buch\\Buch_zurueckblaettern.baf", 0x12);
	}
	book->page += dir;
	d2_HandleBookPageButton(book);
	sb_PlayVoice((char*) d3snd_BookSampleBank, "Umblaettern_s", 1, 0x3f, 0x7f, 0, 0);
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x00535270 */
/* ADDRESS: GOLDDETL 0x0051dad0 */
int d2_TurnBookPages(void* b_ptr, signed char dir)
{
	Book* b = (Book*) b_ptr;
	char top[0x40];
	char bottom[0x40];
	char name[0x200];
	Page* pg;
	char* r;
	int i;

	if (b == 0) {
		return 0;
	}
	if (dir >= 0) {
		if (b->page + 2 >= b->count) {
			return 0;
		}
	}
	else if (b->page - 2 < 0) {
		return 0;
	}
	for (i = 0; i < 3; i++) {
		strcpy(name, "buch\\Buch_vorblaettern.baf");
		r = StripPathAndExt(name);
		pg = &b->model->pages->pages[i];
		if (pg->name != 0 && strcmpi(pg->name, r) == 0 && dir > 0) {
			if (!(pg->flags & 0x20)) {
				return 0;
			}
			d3_RemoveObjectAnimation(b->model->pages->sounds, b->model->pages->pages[i].name);
		}
		strcpy(name, "buch\\Buch_zurueckblaettern.baf");
		r = StripPathAndExt(name);
		if (pg->name != 0 && strcmpi(pg->name, r) == 0) {
			if (!(pg->flags & 0x20) && dir > 0) {
				return 0;
			}
			d3_RemoveObjectAnimation(b->model->pages->sounds, b->model->pages->pages[i].name);
		}
	}
	for (i = 0; i < 3; i++) {
		if (b->model->pages->pages[i].name != 0 && !(b->model->pages->pages[i].flags & 0x20)) {
			return 0;
		}
	}
	for (i = 0; i < b->count; i++) {
		if (i >= (dir > 0 ? b->page : b->page - 2) && i <= (dir > 0 ? b->page + 4 : b->page + 2)) {
			sprintf(top, "Buch_Seite%i_oben_ns_nm", (i & 3) + 1);
			sprintf(bottom, "Buch_Seite%i_unten_ns_nm", (i & 3) + 1);
			d2_SetFormTextures(b->widgets[i], top, bottom);
			d2_SetFormControlsEnabled(b->widgets[i], 1);
		}
		else {
			d2_SetFormTextures(b->widgets[i], &(*str_empty), &(*str_empty));
			d2_SetFormControlsEnabled(b->widgets[i], 0);
		}
	}
	if (dir > 0) {
		d3_ApplyObjectAnimation(b->model, "buch\\Buch_vorblaettern.baf", 0x12);
	}
	else {
		d3_ApplyObjectAnimation(b->model, "buch\\Buch_zurueckblaettern.baf", 0x12);
	}
	b->page += dir;
	d2_HandleBookPageButton(b);
	sb_PlayVoice(((char*) d3snd_BookSampleBank), "Umblaettern_s", 1, 0x3f, 0x7f, 0, 0);
	return 1;
}
#endif

/* --- d2_TurnBookPagesForward.c --- */

/* ADDRESS: GOLD 0x0052fa20 */
/* ADDRESS: GOLDTL 0x00535550 */
/* ADDRESS: GOLDDETL 0x0051ddb0 */
/* ADDRESS: GOLDDE 0x0052f9f0 */
void d2_TurnBookPagesForward(void* obj)
{
	d2_TurnBookPages(obj, 2);
}

/* --- d2_TurnBookPagesBack.c --- */

/* ADDRESS: GOLDDETL 0x0051ddc0 */
/* ADDRESS: GOLDDE 0x0052fa00 */
void d2_TurnBookPagesBack(void* obj)
{
	d2_TurnBookPages(obj, -2);
}

/* --- d2_scroll_perga.c --- */

/* removed conflicting: int d2_LoadForm(int, int, char*); */
void d2_CenterDialogWindows(int);
/* removed conflicting void d2_SetForm(int, int); */
/* removed conflicting: int d2_AddElementToWindow(int, int, int, int); */
extern int d2_ScrollPergaForm;
/* removed dup: extern char* d2_CurrentWindow; */

int d2_ScrollPergaForm = 0xffffffff;

unsigned char d3_DayLightVectors[224] = {
	0x00, 0x00, 0x05, 0x43, 0x00, 0x00, 0x03, 0x43, 0x00, 0x00, 0x7f, 0x43, 0x00, 0x80, 0x99, 0x43, 0x00, 0x00, 0xee,
	0x42, 0x00, 0x00, 0x0f, 0x43, 0x00, 0x00, 0x5a, 0x43, 0x00, 0x00, 0xaf, 0x43, 0x00, 0x00, 0x55, 0x43, 0x00, 0x00,
	0x34, 0x43, 0x00, 0x00, 0x20, 0x43, 0x00, 0x80, 0xbb, 0x43, 0x00, 0x00, 0x7f, 0x43, 0x00, 0x00, 0x4e, 0x43, 0x00,
	0x00, 0xf6, 0x42, 0x00, 0x80, 0xff, 0x43, 0x00, 0x00, 0x7f, 0x43, 0x00, 0x00, 0x39, 0x43, 0x00, 0x00, 0xac, 0x42,
	0x00, 0x80, 0xff, 0x43, 0x00, 0x00, 0x22, 0x43, 0x00, 0x00, 0x01, 0x43, 0x00, 0x00, 0x45, 0x43, 0x00, 0x00, 0xa3,
	0x43, 0x00, 0x00, 0x05, 0x43, 0x00, 0x00, 0x03, 0x43, 0x00, 0x00, 0x7f, 0x43, 0x00, 0x80, 0x99, 0x43, 0x00, 0x00,
	0x05, 0x43, 0x00, 0x00, 0xe0, 0x42, 0x00, 0x00, 0x7f, 0x43, 0x00, 0x00, 0xec, 0x43, 0x00, 0x00, 0xde, 0x42, 0x00,
	0x00, 0x0d, 0x43, 0x00, 0x00, 0x35, 0x43, 0x00, 0x80, 0xe2, 0x43, 0x00, 0x00, 0x3b, 0x43, 0x00, 0x00, 0x53, 0x43,
	0x00, 0x00, 0x1a, 0x43, 0x00, 0x00, 0xb9, 0x43, 0x00, 0x00, 0x7f, 0x43, 0x00, 0x00, 0x42, 0x43, 0x00, 0x00, 0xea,
	0x42, 0x00, 0x80, 0xff, 0x43, 0x00, 0x00, 0x7f, 0x43, 0x00, 0x00, 0x2f, 0x43, 0x00, 0x00, 0x68, 0x42, 0x00, 0x00,
	0xcf, 0x43, 0x00, 0x00, 0x4c, 0x43, 0x00, 0x00, 0x40, 0x43, 0x00, 0x00, 0x35, 0x43, 0x00, 0x80, 0xd1, 0x43, 0x00,
	0x00, 0x05, 0x43, 0x00, 0x00, 0xe0, 0x42, 0x00, 0x00, 0x7f, 0x43, 0x00, 0x00, 0xec, 0x43
};

unsigned char d3_NightLightVectors[224] = {
	0x00, 0x00, 0xe8, 0x42, 0x00, 0x00, 0x03, 0x43, 0x00, 0x00, 0x7f, 0x43, 0x00, 0x80, 0x88, 0x43, 0x00, 0x00, 0xd8,
	0x42, 0x00, 0x00, 0x0f, 0x43, 0x00, 0x00, 0x48, 0x43, 0x00, 0x00, 0x97, 0x43, 0x00, 0x00, 0xfa, 0x42, 0x00, 0x00,
	0x31, 0x43, 0x00, 0x00, 0x20, 0x43, 0x00, 0x80, 0xa0, 0x43, 0x00, 0x00, 0x0e, 0x43, 0x00, 0x00, 0x47, 0x43, 0x00,
	0x00, 0x5d, 0x43, 0x00, 0x80, 0xaa, 0x43, 0x00, 0x00, 0x27, 0x43, 0x00, 0x00, 0x2f, 0x43, 0x00, 0x00, 0x2c, 0x43,
	0x00, 0x00, 0xad, 0x43, 0x00, 0x00, 0x0e, 0x43, 0x00, 0x00, 0x0a, 0x43, 0x00, 0x00, 0x48, 0x43, 0x00, 0x80, 0xb1,
	0x43, 0x00, 0x00, 0xe2, 0x42, 0x00, 0x00, 0x03, 0x43, 0x00, 0x00, 0x7f, 0x43, 0x00, 0x80, 0x83, 0x43, 0x00, 0x00,
	0x05, 0x43, 0x00, 0x00, 0xe0, 0x42, 0x00, 0x00, 0x7f, 0x43, 0x00, 0x80, 0xa0, 0x43, 0x00, 0x00, 0xee, 0x42, 0x00,
	0x00, 0x14, 0x43, 0x00, 0x00, 0x10, 0x43, 0x00, 0x00, 0xdb, 0x43, 0x00, 0x00, 0xf4, 0x42, 0x00, 0x00, 0x12, 0x43,
	0x00, 0x00, 0x10, 0x43, 0x00, 0x80, 0xbb, 0x43, 0x00, 0x00, 0x13, 0x43, 0x00, 0x00, 0x36, 0x43, 0x00, 0x00, 0x45,
	0x43, 0x00, 0x80, 0xb1, 0x43, 0x00, 0x00, 0x08, 0x43, 0x00, 0x00, 0x01, 0x43, 0x00, 0x00, 0x10, 0x43, 0x00, 0x00,
	0xa8, 0x43, 0x00, 0x00, 0x1a, 0x43, 0x00, 0x00, 0x40, 0x43, 0x00, 0x00, 0x4e, 0x43, 0x00, 0x80, 0x9b, 0x43, 0x00,
	0x00, 0x05, 0x43, 0x00, 0x00, 0xe0, 0x42, 0x00, 0x00, 0x7f, 0x43, 0x00, 0x00, 0x9e, 0x43
};
#if defined(REBREW_GOLD)
#define SCROLL_CREATE_FORM d2_ScrollPergaForm
#define SCROLL_CREATE_TOP d2_ScrollPergaTopElem
#define SCROLL_CREATE_BOTTOM d2_ScrollPergaBottomElem
#define SCROLL_CREATE_NAME "misc\\scroll_perga"
#define SCROLL_CREATE_CENTER d2_CenterDialogWindows
#else
#define SCROLL_CREATE_FORM d2_ScrollPergaForm
#define SCROLL_CREATE_TOP d2_ScrollPergaTopElem
#define SCROLL_CREATE_BOTTOM d2_ScrollPergaBottomElem
#define SCROLL_CREATE_NAME "misc\\scroll_perga"
#define SCROLL_CREATE_CENTER d2_CenterDialogWindows
#endif
/* ADDRESS: GOLDTL 0x00535570 */
/* ADDRESS: GOLDDETL 0x0051ddd0 */
/* ADDRESS: GOLD 0x0052fa40 */
/* ADDRESS: GOLDDE 0x0052fa10 */
int d2_CreateScrollPerga(void)
{
	if (SCROLL_CREATE_FORM != -1) {
		return -1;
	}
	SCROLL_CREATE_FORM = d2_LoadForm(0, 0, SCROLL_CREATE_NAME);
	SCROLL_CREATE_CENTER(SCROLL_CREATE_FORM);
	if (SCROLL_CREATE_FORM == -1) {
		return SCROLL_CREATE_FORM;
	}
	d2_SetForm(SCROLL_CREATE_FORM, 0);
	{
		int top = d2_AddElementToWindow(0, 0, 0x6e0, d2_CurrentWindowId);
		int window = d2_CurrentWindowId;
		SCROLL_CREATE_TOP = top;
		SCROLL_CREATE_BOTTOM = d2_AddElementToWindow(0, 0x1d1, 0x6e0, window);
	}
	return SCROLL_CREATE_FORM;
}
/* ADDRESS: GOLDTL 0x00535630 */
/* ADDRESS: GOLDDETL 0x0051de90 */
/* ADDRESS: GOLD 0x0052fb00 */
/* ADDRESS: GOLDDE 0x0052fad0 */
void d2_UpdateScrollPerga(void)
{
	int v;

	if (SCROLL_CREATE_FORM != -1) {
		d2_SetForm(SCROLL_CREATE_FORM, 1);
#if defined(REBREW_GOLD)
		v = *(int*) (d2_CurrentWindow + 0x248) / 6 % 12;
#else
		v = *(int*) (d2_CurrentWindow + 0x258) / 6 % 12;
#endif
		if (v < 0) {
			v = 0;
		}
#if defined(REBREW_GOLD)
		((D2_CONTROL_GOLD*) d2_Controls)[SCROLL_CREATE_TOP].value_078 = v;
		((D2_CONTROL_GOLD*) d2_Controls)[SCROLL_CREATE_BOTTOM].value_078 = v;
#else
		((D2_CONTROL_TL*) (d2_Controls))[SCROLL_CREATE_TOP].value_088 = v;
		((D2_CONTROL_TL*) (d2_Controls))[SCROLL_CREATE_BOTTOM].value_088 = v;
#endif
	}
}
#undef SCROLL_CREATE_FORM
#undef SCROLL_CREATE_TOP
#undef SCROLL_CREATE_BOTTOM
#undef SCROLL_CREATE_NAME
#undef SCROLL_CREATE_CENTER

/* --- d2_DestroyScrollPerga.c --- */
extern int d2_ScrollPergaForm;
int d2_ScrollPergaTopElem = 0xffffffff;
int d2_ScrollPergaBottomElem = 0xffffffff;

void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x0051de50 */
/* ADDRESS: GOLDDE 0x0052fa90 */
void d2_DestroyScrollPerga(void)
{
	if (d2_ScrollPergaForm != -1) {
		d2_DestroyForm(d2_ScrollPergaForm);
		d2_ScrollPergaForm = -1;
		d2_ScrollPergaTopElem = -1;
		d2_ScrollPergaBottomElem = -1;
	}
}

/* --- main_ExitToFrameHandler.c --- */

/* ADDRESS: GOLDTL 0x005356b0 */
/* ADDRESS: GOLDDETL 0x0051df10 */
/* ADDRESS: GOLDDE 0x0052fb50 */
void main_ExitToFrameHandler(void* handler_fn)
{
	int i;

	for (i = main_FrameLoopDepth; i >= 0; i--) {
		if (main_FrameHandlerStack[i * 2] == (int) handler_fn) {
			d2_DialogCloseRequested = main_FrameLoopDepth - i;
			return;
		}
	}
}

/* --- main_PumpWindowMessages.c --- */
extern char main_WindowMsg[];
/* removed conflicting: typedef void* HWND; */

extern HWND main_GameWindow;
extern int main_QuitRequested;

/* removed conflicting: __declspec(dllimport) int __stdcall PeekMessageA(void*, HWND, unsigned int, unsigned int, unsigned int); */
/* removed conflicting: __declspec(dllimport) int __stdcall GetMessageA(void*, HWND, unsigned int, unsigned int); */
/* removed conflicting: __declspec(dllimport) int __stdcall TranslateMessage(void*); */
/* removed conflicting: __declspec(dllimport) int __stdcall DispatchMessageA(void*); */

/* ADDRESS: GOLDTL 0x005356e0 */
/* ADDRESS: GOLDDETL 0x0051df40 */
/* ADDRESS: GOLD 0x0052fbb0 */
/* ADDRESS: GOLDDE 0x0052fb80 */
int main_PumpWindowMessages(void)
{
	while (PeekMessageA((LPMSG) main_WindowMsg, main_GameWindow, 0, 0, 0) != 0) {
		if (GetMessageA((LPMSG) main_WindowMsg, main_GameWindow, 0, 0) == 0) {
			main_QuitRequested = 1;
		}
		else {
			TranslateMessage((const MSG*) main_WindowMsg);
			DispatchMessageA((const MSG*) main_WindowMsg);
		}
	}
	return 1;
}

/* --- sv_WaitForNetworkSync.c --- */

__declspec(dllimport) unsigned int __stdcall timeGetTime(void);
/* removed conflicting: int cm_RequestSysMessage(int, char*); */
/* removed conflicting: int d2_OpenMessageBox(int, int); */
void d2_SetFormVisibility(int, int);
int cm_GetCommandStatus(int);
/* removed conflicting: void main_RunFrameLoop(int, int); */
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x0051dfd0 */
/* ADDRESS: GOLDDE 0x0052fc10 */
void sv_WaitForNetworkSync(int flags)
{
	char buf[0x7c];
	unsigned int start;
	int s;
	int h;

	start = timeGetTime();
	memset(buf, 0, sizeof(buf));
	strcpy(buf, "sv_NetworkSync");
	s = cm_RequestSysMessage(0xe, buf);
	main_LoopFlags = flags;
	flags |= 0x300000;
	h = d2_OpenMessageBox((int) txt_TextEntries[122], 0);
	d2_SetFormVisibility(h, 0);
	while (cm_GetCommandStatus(s) == 0) {
		if (timeGetTime() > start + 0x5dc) {
			d2_SetFormVisibility(h, 1);
		}
		main_RunFrameLoop(0, flags);
	}
	d2_DestroyForm(h);
}

/* --- cm_SaveGameAndWait.c --- */
extern char str_empty[];

#pragma intrinsic(memset, strcpy)

/* removed conflicting: int cm_RequestSysMessage(int, char*); */
void d2_ShowStatusBanner(char*);
/* removed conflicting: void main_RunFrameLoop(int, int); */

/* ADDRESS: GOLD 0x0052fd20 */
/* ADDRESS: GOLDTL 0x00535850 */
/* ADDRESS: GOLDDETL 0x0051e0b0 */
/* ADDRESS: GOLDDE 0x0052fcf0 */
void cm_SaveGameAndWait(int flags, char* name)
{
	char buf[0x7c];
	int cmd_slot;

	memset(buf, 0, sizeof(buf));
	strcpy(buf, name);
	cmd_slot = cm_RequestSysMessage(0xe, buf);
	flags |= 0x300000;
	while (cm_GetCommandStatus(cmd_slot) == 0) {
		d2_ShowStatusBanner(name);
		main_RunFrameLoop(0, flags);
	}
	d2_ShowStatusBanner(str_empty);
}

/* --- cm_WaitNetworkSyncBanner.c --- */

/* removed conflicting: int cm_RequestSysMessage(int, char*); */
void d2_ShowStatusBanner(char*);
/* removed conflicting: void main_RunFrameLoop(int, int); */

/* ADDRESS: GOLD 0x0052fdb0 */
/* ADDRESS: GOLDTL 0x005358e0 */
/* ADDRESS: GOLDDETL 0x0051e140 */
/* ADDRESS: GOLDDE 0x0052fd80 */
void cm_WaitNetworkSyncBanner(char* name)
{
	char buf[0x7c];
	int s;

	memset(buf, 0, sizeof(buf));
	strcpy(buf, name);
	s = cm_RequestSysMessage(0xe, buf);
	while (cm_GetCommandStatus(s) == 0) {
		d2_ShowStatusBanner(name);
		main_RunFrameLoop(0, cut_EventLoopFlags | 0x210000);
	}
}

/* --- cm_StepCommandQueue.c --- */

/* Both are defined in command.c. No canonical header declares them. */
int cm_PollCommandQueue(void);
int cm_ExecCommand(void);

/* ADDRESS: GOLD 0x0052fe30 */
/* ADDRESS: GOLDTL 0x00535960 */
/* ADDRESS: GOLDDETL 0x0051e1c0 */
/* ADDRESS: GOLDDE 0x0052fe00 */
void cm_StepCommandQueue(void)
{
	cm_FlushCommandQueue();
	cm_PollCommandQueue();
	cm_ExecCommand();
}

/* --- d3_AnimateObjectRotationOffset.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)

typedef struct {
	float x;
	int y;
	int z;
} D3_OFFSET_VEC3;

/* removed conflicting: void d3_AnimateObjectTransform(char*, char*, D3_OFFSET_VEC3*, int, int); */

/* ADDRESS: GOLDTL 0x00535970 */
void d3_AnimateObjectRotationOffset(char* e)
{
	D3_OFFSET_VEC3 v;

	v.x = *(float*) (e + 0x84) + 1.47;
	v.y = *(int*) (e + 0x88);
	v.z = *(int*) (e + 0x8c);
	d3_AnimateObjectTransform(e, e + 0x4c, &v, 0x46, 0x20);
}
#endif

/* --- gm_DispatchDebugActionKeys.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern char* d2_SelectedBuilding;

typedef struct {
	unsigned char kind;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Blk24;
/* SIZE 0x18 */

/* removed conflicting: char* gm_LookupEntityRecordById(int); */
int ai_StartGraveyardOwner(int, char*, int, Blk24*, Blk24*);
/* removed conflicting: char* gm_StartFilteredEntitySearch(int, int, int); */
void d2_OpenBlutracheDialog(char*);
void d2_ShowBlutracheDialog(int);
void d2_RunEhrerbietungDialog(int);
void d2_RunKanoneUI(int);

/* ADDRESS: GOLDTL 0x005359c0 */
void gm_DispatchDebugActionKeys(void)
{
	char* o;
	char* e;
	Blk24 b1;
	Blk24 b2;

	switch (*(unsigned char*) &io_LastKeyScancode) {
	case 0x1e:
		d2_RunCardGameDialog();
		return;
	case 0x30:
		o = d2_SelectedBuilding;
		if (o != 0) {
			d2_RunBlutracheDialog(o);
		}
		return;
	case 0x2e:
		o = d2_SelectedBuilding;
		if (o != 0) {
			d2_ShowBlutracheDialog((int) o);
		}
		return;
	case 0x20:
		o = d2_SelectedBuilding;
		if (o != 0) {
			d2_RunEhrerbietungDialog((int) o);
		}
		return;
	case 0x12:
		o = d2_SelectedBuilding;
		if (o != 0) {
			d2_OpenBlutracheDialog(o);
		}
		return;
	case 0x25:
		e = (char*) gm_LookupEntityRecordById(
			*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot] + 0x60)
		);
		if (e != 0) {
			gm_ApplyEntityHealthDelta(*(unsigned short*) e, -1000);
		}
		else {
			e = (char*) gm_LookupEntityRecordById(
				*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot] + 0x60)
			);
			if (e != 0) {
				gm_ApplyEntityHealthDelta(*(unsigned short*) e, -1000);
			}
		}
		return;
	case 0x14:
		if (d2_SelectedBuilding == 0) {
			return;
		}
		ai_StartGraveyardOwner(0, (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 0, &b2, &b1);
		return;
	case 0x16:
		o = d2_SelectedBuilding;
		if (o == 0) {
			return;
		}
		e = gm_StartFilteredEntitySearch(1, 5, 0xf);
		if (e == 0) {
			return;
		}
		if (gm_ComputeCannonShot((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], o, (int) e) == 0) {
			return;
		}
		ai_FireCannonVolley((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], o);
		return;
	case 0x2f:
		o = d2_SelectedBuilding;
		if (o != 0) {
			d2_RunKanoneUI((int) o);
		}
		break;
	}
	return;
}
#endif

/* --- gm_DispatchDebugSubsystemKeys.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int main_D2TickEnabled;
extern int main_ScriptTickEnabled;
void d2_ShowStatusBanner(char*);
void d2_RunTradeRouteEditor(char*);
/* removed dup unsigned short* gm_QueryEntities */
/* removed conflicting: void cm_RequestSysMessage(char, char*); */

extern int* d2_SelectedItem;
/* ADDRESS: GOLDTL 0x00535bd0 */
void gm_DispatchDebugSubsystemKeys(void)
{
	char* object_entry;
	int i;
	char dialog_buf[124];

	switch (*(unsigned char*) &io_LastKeyScancode) {
	case 37:
		object_entry = *(void**) &d2_SelectedItem;
		if (object_entry) {
			d2_BroadcastCutscene0xa2(object_entry);
		}
		break;
	case 35:
		if (he_ActionsTickEnabled = (he_ActionsTickEnabled == 0)) {
			d2_ShowStatusBanner("Update He on");
		}
		else {
			d2_ShowStatusBanner("Update He off");
		}
		break;
	case 19:
		object_entry = *(void**) &d2_SelectedItem;
		if (object_entry) {
			d2_RunTradeRouteEditor(object_entry);
		}
		else {
			d2_RunTradeRouteEditor((char*) gm_QueryEntities(0, 2, 7, 4, 0x1d));
		}
		break;
	case 23:
		if (gm_PopulationTickEnabled = (gm_PopulationTickEnabled == 0)) {
			d2_ShowStatusBanner("main_update_sim on");
		}
		else {
			d2_ShowStatusBanner("main_update_sim off");
		}
		break;
	case 30:
		if (ai_TickEnabled = (ai_TickEnabled == 0)) {
			d2_ShowStatusBanner("main_update_ai on");
		}
		else {
			d2_ShowStatusBanner("main_update_ai off");
		}
		break;
	case 32:
		if (main_D2TickEnabled = (main_D2TickEnabled == 0)) {
			d2_ShowStatusBanner("main_update_d2 on");
		}
		else {
			d2_ShowStatusBanner("main_update_d2 off");
		}
		break;
	case 46:
		if (ch_UpdateCharactersEnabled = (ch_UpdateCharactersEnabled == 0)) {
			d2_ShowStatusBanner("update_character on");
		}
		else {
			d2_ShowStatusBanner("update_character off");
		}
		break;
	case 20:
		gm_ApplyEntityHealthDelta(gm_LocalPlayerSlot, -1000);
		break;
	case 21:
		if (gm_ClientModeFlags & 4) {
			for (i = 0; i < 31; i++) {
				((int*) dialog_buf)[i] = 0;
			}
			*(int*) dialog_buf = -1;
			cm_RequestSysMessage(0x11, dialog_buf);
		}
		break;
	case 18:
		if (main_ScriptTickEnabled = (main_ScriptTickEnabled == 0)) {
			d2_ShowStatusBanner("update_script on");
		}
		else {
			d2_ShowStatusBanner("update_script off");
		}
		break;
	case 4:
		if (main_RenderSceneLayerFlag = (main_RenderSceneLayerFlag == 0)) {
			d2_ShowStatusBanner("update_d3 on");
		}
		else {
			d2_ShowStatusBanner("update_d3 off");
		}
		break;
	case 25:
		if (main_RenderHudLayerFlag = (main_RenderHudLayerFlag == 0)) {
			d2_ShowStatusBanner("update_panel on");
		}
		else {
			d2_ShowStatusBanner("update_panel off");
		}
		break;
	default:
		break;
	}
}
#endif

/* --- d2_DispatchDebugHotkey.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)

/* removed conflicting: extern unsigned char io_LastKeyScancode; */
extern char str_empty[];
extern char* d2_SelectedBuilding;
/* removed conflicting extern char* d2_SelectedPerson; */
extern char gm_EntitySlotTable[];
extern pos14_7f4c00 gm_GameTime;
extern int gm_DebugCheatSlotIndex;
/* removed conflicting: extern char* d2_VisitedBuilding; */
/* removed conflicting: extern unsigned char* d2_InteriorBuilding; */
/* removed conflicting: extern char* sv_SelectedBuilding; */
extern unsigned char gm_ClientModeFlags;
extern int cut_CombatCutsceneLightingActive;

void ch_QueuePlayAnimation(char*, char*, int);
char* CreateAnimationEvent(char*, char*);
int ch_QueueStandUpAnimation(char*, char*);
void ch_SetBodyAttachment(char*, int, char*);
/* removed conflicting: int gm_RandomMod(int); */
/* removed conflicting: void d3_DestroyObject(int); */
void gm_SetMissionOverrideFlag(void);
/* removed conflicting: void cm_SendCopyEntityData(void*); */
/* removed conflicting: int cm_RequestSysMessage(int, void*); */
char* cm_GetCommandResult(int);
int cm_SendAllocCharacter(int, int, int, int, int, int, char*);
/* removed conflicting: void gm_AddTime(pos14_7f4c00*, int, int, int); */
void cm_StepCommandQueue(void);

/* The slot table fields the hotkeys touch. */
typedef struct HOTKEY_SLOT {
	unsigned short id;   /* +0x000 */
	unsigned char kind;  /* +0x002 */
	unsigned char pad_3; /* +0x003 */
	int entity_id;       /* +0x004 */
	unsigned char f_8;   /* +0x008 */
	unsigned char f_9;   /* +0x009 */
	char pad_a[0x1a];    /* +0x00a */
	int f_24;            /* +0x024 */
	char pad_28[0x28];   /* +0x028 */
	unsigned short f_50; /* +0x050 */
	char pad_52[0xa];    /* +0x052 */
	int f_5c;            /* +0x05c */
	char pad_60[0x106];  /* +0x060 */
	unsigned char f_166; /* +0x166 */
	char pad_167[0x4a];  /* +0x167 */
	unsigned char f_1b1; /* +0x1b1 */
	char pad_1b2[0x6a];  /* +0x1b2 */
} HOTKEY_SLOT;

#define SLOTS ((HOTKEY_SLOT*) gm_EntitySlotTable)

/* ADDRESS: GOLDTL 0x00535ec0 */
void d2_DispatchDebugHotkey(void)
{
	/* Slot, seat and action records are built in fixed char buffers and
	   written through byte offsets; the slot table stride is 0x21c. */
	char slot_buf[0x114];
	char seat_buf[0xf8];
	char act_buf[0xf8];

	switch ((unsigned char) io_LastKeyScancode) {
	case 0x20: {
		int n;
		int i;

		memset(slot_buf, 0, sizeof(slot_buf));
		slot_buf[8] = 4;
		slot_buf[0x26] = 0x22;
		((CM_CUTSCENE_PACKET_04*) slot_buf)->f_14 = -1;
		slot_buf[0x30] = 2;
		((CM_CUTSCENE_PACKET_04*) slot_buf)->sender_entity_id = SLOTS[gm_LocalPlayerSlot].entity_id;
		((CM_CUTSCENE_PACKET_04*) slot_buf)->actor_entity_id = ((CM_CUTSCENE_PACKET_04*) slot_buf)->sender_entity_id;
		n = 1;
		for (i = 0; i < 768 && n < 2; i++) {
			if (SLOTS[i].id != 0xffff && SLOTS[i].f_166 != 0 && gm_LocalPlayerSlot != SLOTS[i].id) {
				((int*) (slot_buf + 0x34))[n] = SLOTS[i].entity_id;
				n++;
			}
		}
		slot_buf[0x7c] = 0;
		*(pos14_7f4c00*) (slot_buf + 0x18) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (slot_buf + 0x18), 0, 0x1e, 0);
		cm_EnqueueStagedPacket(slot_buf);
		return;
	}
	case 0x19:
		cm_RequestSetEntityLevel(SLOTS[gm_LocalPlayerSlot].entity_id, 1);
		return;
	case 0x22: {

		if (d2_SelectedPerson == 0) {
			return;
		}
		m_FreeTracked(*(void**) (d2_SelectedPerson + 0x184));
		*(int*) (d2_SelectedPerson + 0x184) = 0;
		return;
	}
	case 0x24:
		SLOTS[gm_LocalPlayerSlot].f_1b1 = 2;
		return;
	case 0x16:
		SLOTS[gm_DebugCheatSlotIndex].f_24 += ((int (*)(int)) gm_RandomMod)(0x80) & 0xffff;
		return;
	case 0x30: {
		if (d2_SelectedBuilding == 0) {
			return;
		}
		act_buf[4] = 0x47;
		((HE_MESSAGE_HEADER*) act_buf)->f_c.s32 = -1;
		act_buf[0x36] = 2;
		((HE_MESSAGE_HEADER*) act_buf)->f_8.s32 = SLOTS[gm_LocalPlayerSlot].entity_id;
		*(pos14_7f4c00*) (act_buf + 0x28) = gm_GameTime;
		*(int*) (act_buf + 0x58) = SLOTS[*(unsigned short*) (d2_SelectedBuilding + 0x27)].entity_id;
		*(int*) (act_buf + 0x5c) = ((HE_MESSAGE_HEADER*) act_buf)->f_8.s32;
		*(unsigned short*) (act_buf + 0x62) = 0x1d76;
		*(unsigned short*) (act_buf + 0x60) = 0x1d6d;
		cm_SendCopyEntityData(act_buf);
		return;
	}
	case 0x23: {
		int me;
		int n;

		me = gm_LocalPlayerSlot;
		if (SLOTS[me].f_5c != -1) {
			return;
		}
		for (n = me + 1; n < 0xff; n++) {
			if (SLOTS[n].f_9 == 1 && SLOTS[n].kind != 0x0a && SLOTS[n].f_5c == -1) {
				SLOTS[n].kind = 8;
				SLOTS[n].f_5c = SLOTS[me].entity_id;
				SLOTS[n].f_50 = SLOTS[me].f_50;
				SLOTS[me].f_5c = SLOTS[n].entity_id;
				SLOTS[me].f_8 = 0;
				return;
			}
		}
		return;
	}
	case 0x17:
		gm_SetMissionOverrideFlag();
		return;
	case 0x11: {
		char* p;
		int n;
		int e;

		if (d2_InteriorBuilding == 0 && d2_VisitedBuilding == 0) {
			return;
		}
		e = 0;
		if (d2_InteriorBuilding != 0) {
			e = (int) d2_InteriorBuilding;
		}
		else if (d2_VisitedBuilding != 0) {
			e = (int) d2_VisitedBuilding;
		}
		n = cm_SendAllocCharacter(0, *(int*) (e + 1), *(int*) (sv_SelectedBuilding + 2), 0, 4, 0, str_empty);
		if (cm_GetCommandStatus(n) == 0) {
			do {
				cm_StepCommandQueue();
			} while (cm_GetCommandStatus(n) == 0);
		}
		p = cm_GetCommandResult(n);
		if (*(char**) (p + 0x184) != 0) {
			*(unsigned short*) (*(char**) (p + 0x184) + 0x8c) |= 0x1000;
			ch_SetBodyAttachment(*(char**) (p + 0x184), 2, "ub_BIERKRUG");
			CreateAnimationEvent(*(char**) (p + 0x184), "sitzend/hinsetzen");
			ch_QueuePlayAnimation(*(char**) (p + 0x184), "sitzend/sitz_schreiben", 4);
		}
		return;
	}
	case 0x25: {
		if (d2_SelectedPerson == 0) {
			return;
		}
		memset(seat_buf, 0, sizeof(seat_buf));
		seat_buf[4] = 0x72;
		((HE_MESSAGE_HEADER*) seat_buf)->f_c.s32 = -1;
		seat_buf[0x36] = 2;
		((HE_MESSAGE_HEADER*) seat_buf)->f_8.s32 = SLOTS[gm_LocalPlayerSlot].entity_id;
		*(pos14_7f4c00*) (seat_buf + 0x28) = gm_GameTime;
		*(int*) (seat_buf + 0x58) = *(int*) (d2_SelectedPerson + 4);
		cm_SendCopyEntityData(seat_buf);
		return;
	}
	case 0x26:
		if (d2_SelectedBuilding == 0) {
			return;
		}
		d3_DestroyObject(*(D3_OBJECT**) (d2_SelectedBuilding + 0x61));
		return;
	case 0x2e: {
		int n;

		if (cut_CombatCutsceneLightingActive != 0) {
			return;
		}
		memset(slot_buf, 0, sizeof(slot_buf));
		for (n = 1; n < 768; n++) {
			if (SLOTS[n].f_9 != SLOTS[gm_LocalPlayerSlot].f_9) {
				break;
			}
		}
		((CM_CUTSCENE_PACKET_06*) slot_buf)->f_c = SLOTS[gm_LocalPlayerSlot].entity_id;
		((CM_CUTSCENE_PACKET_06*) slot_buf)->f_34 = ((CM_CUTSCENE_PACKET_06*) slot_buf)->f_c;
		slot_buf[8] = 6;
		slot_buf[0x26] = 0x20;
		((CM_CUTSCENE_PACKET_06*) slot_buf)->f_14 = -1;
		slot_buf[0x30] = 2;
		((CM_CUTSCENE_PACKET_06*) slot_buf)->f_38 = SLOTS[n].entity_id;
		*(pos14_7f4c00*) (slot_buf + 0x18) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (slot_buf + 0x18), 0, 0x1e, 0);
		cm_EnqueueStagedPacket(slot_buf);
		return;
	}
	case 0x1e: {
		char* m;

		SLOTS[gm_LocalPlayerSlot].f_166 = SLOTS[gm_LocalPlayerSlot].f_166 ? 0 : 0xf;
		if (d2_SelectedPerson == 0) {
			return;
		}
		ch_CancelActionQueue(*(char**) (d2_SelectedPerson + 0x184));
		m = *(char**) (d2_SelectedPerson + 0x184);
		if (*(unsigned char*) (m + 0x8c) & 0x10) {
			ch_QueueStandUpAnimation(m, "sitzend/aufstehen");
			return;
		}
		CreateAnimationEvent(m, "sitzend/hinsetzen");
		ch_QueuePlayAnimation(*(char**) (d2_SelectedPerson + 0x184), "sitzend/sitz_schreiben", 6);
		return;
	}
	case 0x1f: {
		if ((gm_ClientModeFlags & 4) == 0) {
			return;
		}
		memset(seat_buf, 0, 0x7c);
		((HE_MESSAGE_HEADER*) seat_buf)->f_0.s32 = -1;
		cm_RequestSysMessage(0x11, seat_buf);
		return;
	}
	default:
		return;
	}
}
#endif

/* --- gm_DispatchDebugMode.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* removed conflicting: extern unsigned char io_LastKeyScancode; */
extern int gm_CachedDebugMode;

extern void gm_DispatchDebugSubsystemKeys(void);

/* Mode byte g_14cf950 selects O/P/R; every other value re-dispatches the
 * cached mode in g_77480c. */
/* ADDRESS: GOLDTL 0x005365d0 */
void gm_DispatchDebugMode(void)
{
	switch ((unsigned char) io_LastKeyScancode) {
	case 0x4f:
		gm_CachedDebugMode = 1;
		break;
	case 0x50:
		gm_CachedDebugMode = 2;
		break;
	case 0x52:
		gm_CachedDebugMode = 0;
		break;
	}
	if (gm_CachedDebugMode == 0) {
		gm_DispatchDebugSubsystemKeys();
	}
	else if (gm_CachedDebugMode == 1) {
		gm_DispatchDebugActionKeys();
	}
	else if (gm_CachedDebugMode == 2) {
		d2_DispatchDebugHotkey();
	}
}
#endif

/* --- cut_PlayHitReaction.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* removed conflicting: unsigned short gm_RandomMod(int n); */
void d3_ScheduleActionTimer(char* o, int a, int b);
/* removed conflicting: void d3_SpawnBlutEffect(int h, int n, float a, float b, float c, float d); */
int cut_RandMod(int n);
void ch_QueuePlayAnimation(char* o, char* anim, int loop);

void cut_PlayHitReaction(char* o)
{
	char anims[2][32] = {"kampf/arm_greifen", "kampf/bauch_greifen"};

	d3_ScheduleActionTimer(o, 0, 0);
	*(int*) (o + 0x24) += -40 - gm_RandomMod(60);
	if (cut_HandleUnitDefeat(o) == 0) {
		((void (*)(int, int, float, float, float, float))
			 d3_SpawnBlutEffect)(*(int*) (*(char**) (o + 0x184) + 0x34), 0x40, 0.25f, 0.1f, 0.14f, 55.0f);
		if (*(int*) (*(char**) (o + 0x184) + 0x128) == 0) {
			ch_QueuePlayAnimation(*(char**) (o + 0x184), anims[cut_RandMod(2)], 1);
		}
	}
}
#endif

/* --- gm_HandleCannonAimInput.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)

int cut_UpdateActiveBombs(void);
/* removed conflicting: void sb_PlayVoice(int, char*, int, int, int, int, int); */
char d3sm_RaycastScreenPoint(int, int, int, int*, int*);
char d3_GridPointToWorld(int, int, int, char*);
void d3_SpawnBombObject(char*);
/* removed conflicting: void io_ClearInputButtonFlags(int); */

void gm_HandleCannonAimInput(void)
{
	int a;
	int b;
	char buf[16];
	int p;

	cut_UpdateActiveBombs();
	if (io_RightShiftKeyDown != 0) {
		d2_CursorStateId = 0x21;
		if (io_LeftButtonPressed != 0) {
			sb_PlayVoice(0, "schuss_s", 1, 0x3f, 0x7f, 0, 0);
			if ((*(int*) &sv_HoveredCharacter) != 0) {
				cut_PlayHitReaction((char*) (*(int*) &sv_HoveredCharacter));
			}
			d2_SelectedPerson = 0;
		}
		if (io_RightButtonReleased != 0) {
			p = *(int*) (((char*) d3_ActiveScene) + 0xb0);
			if (d3sm_RaycastScreenPoint(p, d2_MouseX, d2_MouseY, &b, &a) != 0 &&
				d3_GridPointToWorld(p, b, a, buf) != 0) {
				d3_SpawnBombObject(buf);
			}
			io_ClearInputButtonFlags(0x10);
		}
	}
}
#endif

/* --- d2_RunChatConsole.c --- */

/* SIZE 0x21c */
typedef struct H140_House {
	char pad0[2];
	char kind;
	char pad3;
	int f4;
	char pad8[0x4c];
	int f54;
	char pad58[0x1c4];
} H140_House;

/* SIZE 0x2f4 */

/* SIZE 0x80 */
typedef struct Chat {
	int names[8];
	char text[0x60];
} Chat;

extern unsigned char d2_ChatFilterChannelFlags[8];
extern char str_empty[];
extern char lb_QuickChatBuffer[];

/* removed conflicting: int d2_LoadForm(D2_COORD, D2_COORD, char*); */
void d2_CenterForm(int, int);
/* removed conflicting void d2_SetForm(int, int); */
int d2_AddElementToWindow(D2_COORD, D2_COORD, int, int);
/* removed conflicting: int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId); */
void d2_SetElementFont(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
/* removed conflicting: int main_RunFrameLoop(void*, int); */
/* removed conflicting: char* d2_GetControlValue(int); */
void cm_RequestSendChat(Chat*);
void d2_DestroyForm(int);

/* ADDRESS: GOLD 0x0052fe40 */
/* ADDRESS: GOLDDE 0x0052fe10 */
/* ADDRESS: GOLDDETL 0x0051e1d0 */
void d2_RunChatConsole(void)
{
	int ids[8];
	Chat chat;
	int dlg;
	int win;
	int edit;
	int n;
	int i;

	ids[0] = -1;
	ids[1] = -1;
	ids[2] = -1;
	ids[3] = -1;
	ids[4] = -1;
	ids[5] = -1;
	ids[6] = -1;
	ids[7] = -1;
	d2_QuickChatLastTick = 0;
	dlg = d2_LoadForm(0, 0, "misc\\chatconsole");
	d2_CenterForm(dlg, 3);
	d2_SetForm(dlg, 3);
	n = 0;
	for (i = 0; i < 768; i++) {
		if (((H140_House*) gm_EntitySlotTable)[i].kind == 7) {
			ids[n] = d2_AddElementToWindow(
				n * 0x30 + 0x64,
				4,
				((H140_House*) gm_EntitySlotTable)[i].f54,
				d2_CurrentWindowId
			);
			((D2_GUI_CONTROL*) d2_Controls)[ids[n]].value_058 = 1;
			((D2_GUI_CONTROL*) d2_Controls)[ids[n]].associated_object = &((H140_House*) gm_EntitySlotTable)[i];
			d2_SetElementValue(ids[n], d2_ChatFilterChannelFlags[n]);
			n++;
		}
	}
	win = d2_AddWindowTextButton(0, 0, 0xc5, (int) txt_TextEntries[7362], d2_CurrentWindowId);
	d2_SetElementFont(win, 0x54);
	d2_SetForm(dlg, 2);
	edit = d2_GetWindowListItem(dlg, 2, io_AppendText((char*) (0x1cc3), str_empty));
	d2_SetBildArgument(edit, 0x60);
	while (main_RunFrameLoop((int) d2_RunChatConsole, 0x657c7)) {
		d2_SetForm(dlg, 1);
		io_AppendText((char*) ((int) "$C"));
		io_AppendText((char*) ((int) lb_QuickChatBuffer));
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		d2_SelectControl(edit);
		if ((d2_DialogButtonAction != -1 || io_LastKeyScancode == 0x1c) &&
			(d2_CurrentElementId == win || io_LastKeyScancode == 0x1c)) {
			for (i = 0; i < 8; i++) {
				if (ids[i] != -1 && d2_GetControlValue(ids[i]) != 0) {
					chat.names[i] = ((H140_House*) ((D2_GUI_CONTROL*) d2_Controls)[ids[i]].associated_object)->f4;
				}
			}
			sprintf(chat.text, "$%iFF ", ((H140_House*) gm_EntitySlotTable)[gm_LocalPlayerSlot].f54 - 0x59a);
			strcat(chat.text, (const char*) d2_GetControlValue(edit));
			strcat(chat.text, "$A");
			d2_SetElementValue(edit, str_empty);
			cm_RequestSendChat(&chat);
			d2_DialogCloseRequested = 1;
		}
	}
	for (i = 0; i < 8; i++) {
		if (ids[i] != -1) {
			d2_ChatFilterChannelFlags[i] = (unsigned char) d2_GetControlValue(ids[i]);
		}
	}
	d2_DestroyForm(dlg);
	io_LastKeyScancode = 0;
}

/* --- d2_UpdateQuickChatOverlay.c --- */
typedef struct Handler {
	void (*fn)(void);
	int arg;
} Handler;
/* SIZE 8 */

/* removed dup extern Handler main_FrameHandlerStack[]; */
extern int main_FrameLoopDepth;
/* removed conflicting: extern volatile unsigned int gm_GameTicks; */
int d2_QuickChatLastTick = 0xffffffff;
extern int d2_QuickChatFormId;
extern char lb_QuickChatBuffer[];

/* removed conflicting: int d2_LoadForm(int, int, char*); */
void d2_CenterForm(int, int);
void d2_DestroyForm(int);
/* removed conflicting void d2_SetForm(int, int); */
int io_AppendText(char*, ...);

#if defined(REBREW_GOLD)
#define QUICK_DESTROY d2_DestroyForm
#else
#define QUICK_DESTROY d2_DestroyForm
#endif
#define QUICK_IN_CONSOLE (((Handler*) main_FrameHandlerStack)[main_FrameLoopDepth].fn == d2_RunChatConsole)
#define QUICK_LAST_TICK d2_QuickChatLastTick
#define QUICK_FORM d2_QuickChatFormId
#define QUICK_NAME "misc\\quickchat"
#define QUICK_CENTER d2_CenterForm
#define QUICK_PREFIX str_dollar_C
#define QUICK_BUFFER lb_QuickChatBuffer
/* ADDRESS: GOLDTL 0x00536b10 */
/* ADDRESS: GOLDDETL 0x0051e4d0 */
/* ADDRESS: GOLD 0x00530130 */
/* ADDRESS: GOLDDE 0x00530100 */
void d2_UpdateQuickChatOverlay(void)
{
	/* A single pass shares the failed load and missing form return at +0x7d. */
	do {
		if (!QUICK_IN_CONSOLE && (unsigned int) QUICK_LAST_TICK > gm_GameTicks - 0x23a && QUICK_LAST_TICK != -1) {
			if (QUICK_FORM == -1) {
				QUICK_FORM = d2_LoadForm(0, 0, QUICK_NAME);
				QUICK_CENTER(QUICK_FORM, 3);
				if (QUICK_FORM == -1) {
					continue;
				}
			}
			d2_SetForm(QUICK_FORM, 0);
			io_AppendText((char*) ((int) QUICK_PREFIX));
			io_AppendText((char*) ((int) QUICK_BUFFER));
			return;
		}
		if (QUICK_FORM == -1) {
			return;
		}
		QUICK_DESTROY(QUICK_FORM);
		QUICK_FORM = -1;
	} while (0);
}
#undef QUICK_IN_CONSOLE
#undef QUICK_LAST_TICK
#undef QUICK_FORM
#undef QUICK_NAME
#undef QUICK_CENTER
#undef QUICK_DESTROY
#undef QUICK_PREFIX
#undef QUICK_BUFFER

/* --- d3_UpdateWeatherAndSkyBlend.c --- */

/* Sky/time-of-day blend body: seeds the active slot from g_7f4c04, drives the
 * two host objects 0x7e453c/0x7e4538, then selects a sky texture class by the
 * slot limit and pushes the blended positions to the scene object 0x6b89c0. */

/* removed dup: extern int gm_GameTimeHour; */
/* removed dup extern unsigned char* d3_SkyLayers; */
extern unsigned char* d3_WeatherSkyLayer;
extern unsigned char* d3_CloudSkyLayer;
extern int d3_ActiveSky;

#define W_HOUR gm_HourlyWeatherSlots.applied_weather_hour
#define W_RAIN gm_HourlyWeatherSlots.rain_effect
#define W_SNOW gm_HourlyWeatherSlots.snow_effect
#define W_SLOTS gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour

/* removed conflicting: unsigned short gm_RandomMod(int); */
/* removed conflicting: void d3_SetSnowEffectOptions(int, ...); */
/* removed conflicting: void d3_SetRainEffectOptions(int, ...); */
void d3_SetSkyLayerTransition(void*, void*, unsigned char, float);
/* removed conflicting: void d3_SetSkyLayerScrollSpeed(void*, void*, float); */

#if defined(REBREW_GOLD)
#define SKY_STATE 0x26
#else
#define SKY_STATE 0x2a
#endif
/* ADDRESS: GOLDTL 0x00536bb0 */
/* ADDRESS: GOLD 0x005301d0 */
/* ADDRESS: GOLDDETL 0x0051e570 */
/* ADDRESS: GOLDDE 0x005301a0 */
void d3_UpdateWeatherAndSkyBlend(void)
{
	float f1;
	float f2;
	float f;
	int lim;
	int i;
	char* name;

	W_HOUR = (*(int*) &gm_GameTimeHour) & 0xffff;
	if (W_SNOW != 0) {
		d3_SetSnowEffectOptions((int*) W_SNOW, 1, 1, W_SLOTS[W_HOUR], 1000);
	}
	if (W_RAIN != 0) {
		if (W_SNOW != 0) {
			if (W_SLOTS[W_HOUR] & 1) {
				d3_SetRainEffectOptions((int*) W_RAIN, 1, 1, W_SLOTS[W_HOUR] / 5, 1000);
			}
			else {
				d3_SetRainEffectOptions((int*) W_RAIN, 1, 1, 0, 1000);
			}
		}
		else {
			d3_SetRainEffectOptions((int*) W_RAIN, 1, 1, W_SLOTS[W_HOUR], 1000);
		}
	}
	f1 = ((float*) gm_HourlyWeatherSlots.samples.wave_sine_samples)[W_HOUR];
	f2 = ((float*) gm_HourlyWeatherSlots.samples.wave_cosine_samples)[W_HOUR];
	lim = W_SLOTS[(W_HOUR + 0x17) % 0x18];
	if (lim <= W_SLOTS[W_HOUR]) {
		lim = W_SLOTS[W_HOUR];
	}
	if (lim <= W_SLOTS[(W_HOUR + 1) % 0x18]) {
		lim = W_SLOTS[(W_HOUR + 1) % 0x18];
	}
	if (W_SNOW != 0) {
		d3_SetSnowEffectOptions(
			(int*) W_SNOW,
			1,
			2,
			(int) ((double) -f1 * (double) lim * 2.0),
			(int) ((double) -f2 * (double) lim * 2.0),
			1000
		);
	}
	if (W_RAIN != 0) {
		d3_SetRainEffectOptions(
			(int*) W_RAIN,
			1,
			2,
			(int) ((double) -f1 * (double) lim * 0.5),
			(int) ((double) -f2 * (double) lim * 0.5),
			1000
		);
	}
	if (d3_ActiveSky == 0) {
		return;
	}
	f = (sqrt(f1 * f1 + f2 * f2) * (lim + 0x96) * 0.125);

	if (d3_WeatherSkyLayer[SKY_STATE] == 0) {
		if (lim < 0x32) {
			i = (unsigned int) gm_RandomMod(4);
			if (strcmpi(*(char**) (d3_WeatherSkyLayer + 0x1c), (char*) &gm_FineSkyPresets[i]) == 0) {
				i++;
			}
			name = (char*) &gm_FineSkyPresets[i];
		}
		else if (lim < 0x96) {
			i = (unsigned int) gm_RandomMod(3);
			if (strcmpi(*(char**) (d3_WeatherSkyLayer + 0x1c), (char*) &gm_CloudySkyPresets[i]) == 0) {
				i++;
			}
			name = (char*) &gm_CloudySkyPresets[i];
		}
		else {
			i = (unsigned int) gm_RandomMod(2);
			if (strcmpi(*(char**) (d3_WeatherSkyLayer + 0x1c), (char*) &gm_DarkSkyPresets[i]) == 0) {
				i++;
			}
			name = (char*) &gm_DarkSkyPresets[i];
		}
		d3_SetSkyLayerTexture(d3_WeatherSkyLayer, name);
		*(int*) d3_WeatherSkyLayer = *(int*) (name + 0x40);
		((int*) d3_WeatherSkyLayer)[6] = *(int*) (name + 0x44);
		((int*) d3_WeatherSkyLayer)[5] = *(int*) (name + 0x48);
		d3_SetSkyLayerTransition((void*) d3_ActiveSky, d3_WeatherSkyLayer, 0xff, 1500.0f);
	}
	if (d3_WeatherSkyLayer[SKY_STATE] == 0xff) {
		if (lim < 0x32) {
			i = (unsigned int) gm_RandomMod(4);
			if (strcmpi(*(char**) ((unsigned char*) d3_SkyLayers[0] + 0x1c), (char*) &gm_FineSkyPresets[i]) == 0) {
				i++;
			}
			name = (char*) &gm_FineSkyPresets[i];
		}
		else if (lim < 0x96) {
			i = (unsigned int) gm_RandomMod(3);
			if (strcmpi(*(char**) ((unsigned char*) d3_SkyLayers[0] + 0x1c), (char*) &gm_CloudySkyPresets[i]) == 0) {
				i++;
			}
			name = (char*) &gm_CloudySkyPresets[i];
		}
		else {
			i = (unsigned int) gm_RandomMod(2);
			if (strcmpi(*(char**) ((unsigned char*) d3_SkyLayers[0] + 0x1c), (char*) &gm_DarkSkyPresets[i]) == 0) {
				i++;
			}
			name = (char*) &gm_DarkSkyPresets[i];
		}
		d3_SetSkyLayerTexture((void*) d3_SkyLayers[0], name);
		*(int*) d3_SkyLayers[0] = *(int*) (name + 0x40);
		((int*) d3_SkyLayers[0])[6] = *(int*) (name + 0x44);
		((int*) d3_SkyLayers[0])[5] = *(int*) (name + 0x48);
		d3_SetSkyLayerTransition((void*) d3_ActiveSky, d3_WeatherSkyLayer, 0, 1500.0f);
	}
	d3_SetSkyLayerScrollSpeed(d3_ActiveSky, (int) d3_SkyLayers[0], (f * 0.75));
	d3_SetSkyLayerScrollSpeed(d3_ActiveSky, (int) d3_WeatherSkyLayer, f);
	if (lim == 0) {
		d3_SetSkyLayerTransition((void*) d3_ActiveSky, d3_CloudSkyLayer, 0, 2500.0f);
	}
	else {
		d3_SetSkyLayerTransition((void*) d3_ActiveSky, d3_CloudSkyLayer, ((lim << 6) / 1000 + 0x60), 1000.0f);
	}
	d3_SetSkyLayerScrollSpeed(d3_ActiveSky, (int) d3_CloudSkyLayer, (f * 1.5));
}

/* --- d3_UpdateLightningAndThunder.c --- */
extern unsigned short gm_GameTimeHour;
extern int d3snd_ThunderSampleBank;
extern float d3snd_AmbientVolumeScale;

void d3_RenderRainLines();
void d3_UpdateAndRenderSnow();
/* removed conflicting: unsigned short gm_RandomMod(int); */
/* removed conflicting: int sb_PlayVoice(int, char*, int, int, int, int, int); */

/* ADDRESS: GOLDDETL 0x0051ea40 */
/* ADDRESS: GOLDDE 0x00530670 */
void d3_UpdateLightningAndThunder(void)
{
	if (gm_HourlyWeatherSlots.rain_effect != 0) {
		d3_RenderRainLines(gm_HourlyWeatherSlots.rain_effect);
	}
	if (gm_HourlyWeatherSlots.snow_effect != 0) {
		d3_UpdateAndRenderSnow(gm_HourlyWeatherSlots.snow_effect);
	}
	if (gm_HourlyWeatherSlots.samples.weather_variant_by_hour[(unsigned short) (*(int*) &gm_GameTimeHour)] != 0) {
		if (gm_RandomMod(300) == 0 ||
			(gm_HourlyWeatherSlots.samples.weather_variant_by_hour[(unsigned short) (*(int*) &gm_GameTimeHour)] == 3 &&
			 gm_RandomMod(100) == 0)) {
			gm_HourlyWeatherSlots.samples.lightning_times[0] = gm_GameTicks;
			gm_HourlyWeatherSlots.samples.lightning_times[1] = gm_RandomMod(8) + 8;
			sb_PlayVoice(
				(void*) d3snd_ThunderSampleBank,
				"DonnerMittel_s",
				1,
				0x3f,
				(127.0f * d3snd_AmbientVolumeScale),
				0,
				0
			);
		}
	}
	if (d3_CurrentContextIndex == 0) {
		if ((unsigned short) (*(int*) &gm_GameTimeHour) >= 0xb && (unsigned short) (*(int*) &gm_GameTimeHour) <= 0x11 &&
			gm_HourlyWeatherSlots.samples
					.weather_effect_strength_by_hour[(unsigned short) (*(int*) &gm_GameTimeHour) - 1] != 0 &&
			gm_HourlyWeatherSlots.samples
					.weather_effect_strength_by_hour[(unsigned short) (*(int*) &gm_GameTimeHour)] == 0 &&
			gm_GameTimeMinute > 0x1e) {
			if (gm_RandomMod(0x80) > 0x60 && (*(int*) &SonnenstrahlenObjekt) == 0) {
				CreateSonnenstrahlen();
			}
			d3_LastStormHour = (unsigned short) (*(int*) &gm_GameTimeHour);
		}
		if (d3_LastStormHour != -1 && (unsigned short) (*(int*) &gm_GameTimeHour) > d3_LastStormHour &&
			gm_GameTimeMinute > 0x1e) {
			if ((*(int*) &SonnenstrahlenObjekt) != 0) {
				StopSonnenstrahlen(SonnenstrahlenObjekt, 1);
			}
			d3_LastStormHour = -1;
		}
	}
}

/* --- main_InitFrameLoopNoop.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00537200 */
void main_InitFrameLoopNoop(void)
{
}
#endif

/* --- main_RunAdvanceGameDialog.c --- */
/* removed conflicting: extern char io_LastKeyScancode; */

void d2_DispatchTutorialInput(int, int, int, int);
/* removed conflicting: int d2_LoadForm(int, int, char*); */
void d2_CenterDialogWindows(int);
int io_AppendText(char*, ...);
/* removed conflicting: int main_RunFrameLoop(void (*)(void), int); */
void d2_DestroyForm(int);
/* ADDRESS: GOLD 0x530820 */

/* ADDRESS: GOLDDETL 0x0051ebc0 */
/* ADDRESS: GOLD 0x00530820 */
/* ADDRESS: GOLDDE 0x005307f0 */
void main_RunAdvanceGameDialog(void)
{
	int saved;
	int flags;
	int h;

	saved = io_OptGameSpeed;
	flags = main_LoopFlags;
	if (d2_TutorialAllowsFlag(8) != 0) {
		d2_DispatchTutorialInput(0xb, 0, 0, 0);
		flags = (flags & 0xffffc3e7) | 0xc0;
		main_AdvanceDialogActive = 1;
		io_OptGameSpeed = 0x2ee;
		ch_GameWalkSpeedScale = 4.9375f;
		h = d2_LoadForm(0, 0, "misc\\advancegame");
		d2_CenterDialogWindows(h);
		io_AppendText((char*) (0x82));
		while (main_RunFrameLoop((int) main_RunAdvanceGameDialog, flags) != 0) {
			if (io_LastKeyScancode != 0 || io_LeftButtonClicked != 0 || io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
		}
		io_OptGameSpeed = saved;
		main_AdvanceDialogActive = 0;
		ch_GameWalkSpeedScale = (saved * 0.00625f + 0.25);
		d2_DestroyForm(h);
		d2_DispatchTutorialInput(0xb, 0, 1, 0);
	}
}

/* --- d2_UpdateViewportCenter.c --- */
extern float d3_ViewportWidthF;
extern float d3_ViewportX;
extern float d3_ViewportHeightF;
extern float d3_ViewportY;
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

#else
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

#endif

/* ADDRESS: GOLDTL 0x00537320 */
/* ADDRESS: GOLDDETL 0x0051ecd0 */
/* ADDRESS: GOLDDE 0x00530900 */
void d2_UpdateViewportCenter(int flags)
{
	if (flags & 0x40) {
		if (flags & 0x100) {
			d2_CenterX = (d3_ViewportWidthF * 0.5f + d3_ViewportX - d2_UiCenterScale * 6.0f);
			d2_DialogCenterY = (d3_ViewportHeightF * 0.5f + d2_UiCenterScale * 10.0f + d3_ViewportY);
		}
		else {
			d2_CenterX = (d3_ViewportWidthF * 0.5f + d3_ViewportX);
			d2_DialogCenterY = (d3_ViewportHeightF * 0.5f + d3_ViewportY);
		}
	}
	else {
#if defined(REBREW_GOLD)
		d2_CenterX = d2_ViewportWidth >> 1;
		d2_DialogCenterY = d2_ScreenHeight >> 1;
#else
		d2_CenterX = d2_ViewportWidth >> 1;
		d2_DialogCenterY = d2_ScreenHeight >> 1;
#endif
	}
}

/* --- main_PopFrameLoopsToBase.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x005373b0 */
void main_PopFrameLoopsToBase(void)
{
	int a;
	int b;

	if (gm_LocalPlayerSlot == 0xffff) {
		return;
	}
	a = main_FrameLoopDepth;
	b = main_BaseFrameLoopDepth;
	if (a > b) {
		d2_DialogCloseRequested = a - b;
	}
}
#endif

/* --- main_RunFrameLoop.c --- */
extern int main_FrameLoopDepth;
extern int main_BaseFrameLoopDepth;
extern int d2_SceneOverlayModalCount;
extern int main_WindowMinimized;
extern int main_FrameLoopArg0;
extern int main_ExitGameLoopFlag;
extern int main_FrameSkipRenderFlag;
extern int d3snd_SoundEnabled;
/* removed dup: extern int main_FrameHandlerStack[]; */
/* removed conflicting: extern int main_LoopFlags; */
extern int d2_InsideBuildingActive;
extern int d3_SelectionBoxActive;
extern unsigned short gm_GameTimeHour;
extern char gm_EntitySlotTable[];
extern unsigned int cm_NextLocalTickDeadline;
extern volatile int gm_GameTicks;
extern char gm_InWorldHud;
extern char main_AdvanceDialogActive;
extern int main_RenderSceneLayerFlag;
extern pos14_7f4c00 gm_GameTime;
extern int d3_CurrentContextIndex;
extern char* d3_ActiveCamera;
extern int d3_CurrentTick;
extern int d3_SceneCellTree;
/* removed conflicting: extern int d2_VisitedBuilding; */
/* removed conflicting: extern int d2_InteriorBuilding; */
extern int ch_RenderSceneId;
extern int ch_UpdateCharactersEnabled;
extern int d3_CurrentFloor;
extern int d3_ActiveRain;
extern int io_MiddleButtonHeld;
extern int d2_CurrentElementId;
/* removed dup extern char* d2_Controls; */
/* removed conflicting: extern int d2_HoveredSceneObject; */
/* removed conflicting: extern int sv_HoveredObjekt; */
extern int d3_CameraPanActive;
extern int d3_ActiveCameraAnimation;
extern int d2_SuppressOverlay;
/* removed dup extern int tp_d2_ActiveHudSlot; */
extern int d2_HoverTextEnabled;
extern int d2_SceneTooltipFormId;
extern int d2_HudThemeResourceId;
extern int main_RenderHudLayerFlag;
extern int cut_StartTick;
extern char io_LeftControlKeyDown;
extern char main_DemoRecordTriggerFlag;
/* removed conflicting: extern int sv_SelectedBuilding; */
/* removed dup extern int d3_Direct3DDevice8; */
extern char d3_D3DViewport[];
/* removed conflicting: extern char gm_ClientModeFlags; */
/* removed conflicting: extern unsigned char io_LastKeyScancode; */
/* removed conflicting: extern short io_PolledCursorState[]; */
extern short io_PolledCursorY;
extern int d2_MouseX;
extern int d2_MouseY;
extern int tp_d2_SelectedControl;
extern int io_LeftButtonClicked;
extern int sv_ActiveSceneDialogId;
extern int d2_HudClockRectSlot;
extern int gm_AllEntitiesControllable;
extern int main_RoundEndRequested;
extern char main_PauseMenuOpen;
extern int d2_HudPlayerTitleButtonId;
extern int d2_HudRankingButtonId;
extern int d2_HudInventoryButtonId;
extern int d2_HudPlayerStatsButtonId;
extern int d2_HudMsgFilterBtnId;
extern int d2_HudCityStatsButtonId;
extern int d2_HudFamilyTreeButtonId;
extern int d2_DialogButtonAction;
extern int main_FrameCounter;
extern int ai_SysMessageRoundFlag;
extern int gm_ActiveMissionEntityId;
extern char main_HudOverlayTriggered;
extern char g_774988[];
extern unsigned int main_FrameCountdownTicks;
extern void gm_AdvanceGameClock(void);
extern void main_RunGameLoop(int skipBuildingInit);
extern char gm_SyncGameTime[];
extern char str_empty[];
extern int CursorOsBypass;
extern int msx_AudioVolumeSettings;

extern void* memcpy(void*, const void*, unsigned int);

#if !defined(REBREW_GOLD)
/* removed dup extern void main_PumpWindowMessages(); */
#endif
extern void io_PopQueuedInputState();
extern void io_ClearInputState();
extern char* cut_FindCutsceneById(int);
extern void d2_ShowStatusBanner(char*);
extern void d2_ProcessMouseInput();
extern void d2_UpdateBuildingCameraAndUi(unsigned int);
extern void ReportMessage(const char*);
extern void d2_UpdateActionPopupFocus();
extern void he_RunQueuedActions();
/* takes Quad4* stamp; void* keeps this header-free view; caller passes gm_SyncGameTime */
extern void cm_RequestUpdateGameTime(void*);
extern int cut_UpdateCutscenes();
/* removed dup extern void cm_PollCommandQueue(); */
extern int cm_ExecCommand();
extern void ProcessActiveContexts();
extern void main_FrameLoopNoop();
extern void d3_UpdateDaylightPhase(char*);
/* takes (Cell*, char*, int); void* keeps this header-free view; caller passes d3_SceneCellTree */
extern void d3_UpdateFrustumCellVisibility(void*, char*, int);
extern void d3_UpdateCameraAnimAndSunRays();
extern void d3_RenderDefaultFrame();
extern void d3_UpdateBuildingSceneScripts(unsigned char*);
extern void d2_UpdateBuildingWorkerSlots(char*);
extern void ch_UpdatePendingPositions();
extern void ch_Update();
extern void ch_UpdateCharacterObjectPositions();
extern void gm_UpdateWeatherWave();
extern void d3_UpdateCannonProjectiles();
extern void d3_UpdateWeatherAndSkyBlend(void);
extern void d3snd_UpdateRainSoundTier();
extern void gm_UpdateAmbientAudio();
extern void d3snd_UpdateVoiceQueue();
extern void msx_StopOutdoorTrackOnSeason();
extern void d3_UpdateLightningAndThunder();
/* takes Lines*; void* keeps this header-free view; caller passes d3_ActiveRain */
extern void d3_RenderRainLines();
extern void d3_UpdateSelectionBoxCharacters();
extern void d3_UpdateCharacterBoxSelection();
extern void d3_DrawSelectionBox();
extern void d3snd_UpdateSoundSources();
extern void d3snd_UpdateAmbientSources();
extern void sb_UpdateVoices();
extern void sv_UpdateSceneHover();
extern void d2_SetMouseTooltip();
extern void d2_SetOverlayAnimation(int, int);
extern void sv_HandleObjects();
extern void sv_UpdateObjectSelection();
extern void d2_UpdateHoverTooltip();
extern void d2_UpdateSceneTooltip();
extern void d2_RefreshTownView(unsigned char, int);
#if defined(REBREW_GOLD)
/* removed conflicting: extern void d2_RenderAllElements(void); */
#else
extern void d2_RenderAllElements(int);
#endif
extern void d2_DrawElapsedTimer();
extern void d2_RenderHoverTooltips();
extern void d2_DrawBuildingUpgradeLabels();
extern void d2_DrawBuildingItemLabels();
extern void d2_DrawCameraPanArrows();
extern void d2_DrawCameraScrollArrows();
extern void d2_DrawMouseTooltip();
extern void d2_DrawStatusBannerText();
extern void d2_UpdateMouseCursorOffset();
/* takes (int, Snd*, char*); void* keeps this header-free view; caller passes 0, 0, 0 */
extern void d2_FlushQueuedQuads(int, void*, char*);
extern void d2_ResetDrawState();
extern void d2_SweepFadeOverlays();
extern void io_PollMouseInput();
extern void d2_UpdateViewportCenter(int);
extern void d3_PresentFrame();
extern void d2_RunPauseOptionsMenu();
extern void d2_UpdateQuickChatOverlay();
extern void d2_RunChatConsole();
extern void main_RunAdvanceGameDialog();
extern void d2_RunWorldHudLoop(void);
/* removed conflicting: extern void main_ExitToFrameHandler(int); */
extern void d2_PauseGameLoop();
extern void main_HandleHotkeyAction();
extern void main_ProcessGameHotkeys();
extern void d2_ShowPrivilegien();
extern void d2_RunPlayerRankingDialog();
extern void d2_ShowInventoryDialog();
extern void d2_OpenPlayerStats();
extern void d2_RunMessageFilterDialog();
extern void d2_RunStadtStatistikDialog();
extern void d2_RunStammbaumDialog(int, int, int, int);
/* takes TIMER_CALLBACK; void* keeps this header-free view; callers pass gm_AdvanceGameClock */
/* removed dup extern void tb_SetCallbackPaused(void*, int); */
extern int d2_RunMessageBox(int parent, int flags);
extern void d2_ShowMissionDoneDialog();
extern int sprintf(char* buf, const char* fmt, ...);
extern void ls_SaveNetworkGame(char*, char*);
extern void cm_SaveGameAndWait(int, char*);
#if defined(REBREW_GOLD)
extern int d2_ScreenSurface;
extern int main_RenderElementsEnabled;
extern short g_f8a674;
extern short g_f8a676;
extern int main_PumpWindowMessages(void);
extern void d2_UpdateHoverSlotDialogs(void);
extern void d2_FlushDirtyRects(void);
extern void d3_UpdateControllableBoxHighlights(void);
extern void d3_UpdateSelectionBoxHighlights(void);
extern void d3_DrawDragSelectionBox(void);
/* removed conflicting: extern int d2_LockSurface(char*); */
/* removed conflicting: extern int d2_UnlockSurface(void*); */
extern void d2_DrawAllSprites(void);
extern void d2_TickFadeOverlays(void);
extern void d2_RenderFloatingMessages(void);
extern void d2_DrawHoverTooltip(void);
extern void dd_PresentDrawingBuffer(void);
extern void d2_RunCompareDialog(void);
extern void d2_ShowInventoryPanel(void);
extern void d2_ShowTutorialOptionsDialog(void);
#endif

/* ADDRESS: GOLD 0x005309d0 */
/* ADDRESS: GOLDTL 0x005373e0 */
/* ADDRESS: GOLDDETL 0x0051ed60 */
/* ADDRESS: GOLDDE 0x005309a0 */
int main_RunFrameLoop(int handler_fn, unsigned int flags)
{
	int result;
	float master_volume_factor;
	int alternate_selection_mode;
	char save_name[260];
	char save_title[260];
	int active_building;
	int hud_button_id;
	int suppress_round_end;
	int title_index;
	int update_weather;
	int render_hover_labels;
	int handle_objects;
	char* cutscene;
	int handler_slot_address;
	volatile int* roundEndRequested;

	main_LoopFlags = flags;
#if defined(REBREW_GOLD)
	main_PumpWindowMessages();
#else
	main_PumpWindowMessages();
#endif
	io_PopQueuedInputState();
	if (handler_fn != 0) {
		if (*(int*) ((char*) main_FrameHandlerStack + main_FrameLoopDepth * 8) != handler_fn) {
			io_ClearInputState();
		}
		if (gm_LocalPlayerSlot != 0xffff) {
			if ((gm_EntitySlotTable[gm_LocalPlayerSlot * 540 + 2] == 6 ||
				 gm_EntitySlotTable[gm_LocalPlayerSlot * 540 + 2] == 7) &&
				gm_EntitySlotTable[gm_LocalPlayerSlot * 540 + 8] == 0 &&
				main_FrameLoopDepth > main_BaseFrameLoopDepth) {
				cutscene =
					(char*) cut_FindCutsceneById(*(int*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 540 + 0x20c));
				if (cutscene != 0 && cutscene[8] == 8 && !(flags & 0x10000)) {
					d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth;
					d2_ShowStatusBanner(txt_TextEntries[137]);
				}
			}
		}
	}
#if defined(REBREW_GOLD)
	if (main_WindowMinimized != 0) {
		return 1;
	}
	if (flags & 4) {
		d2_ProcessMouseInput();
		if (main_WindowMinimized != 0) {
			d2_SceneOverlayModalCount = 1;
		}
	}
#else
	if (flags & 4) {
		d2_ProcessMouseInput();
	}
	if (main_WindowMinimized != 0) {
		d2_SceneOverlayModalCount = 1;
	}
#endif
	if (d2_DialogCloseRequested == 0 && (flags & 0x100) && !(flags & 0x100000)) {
		d2_UpdateBuildingCameraAndUi(flags);
	}
#if !defined(REBREW_GOLD)
	main_FrameLoopArg0 = handler_fn;
#endif
	if (handler_fn != 0) {
		if (*(int*) ((char*) main_FrameHandlerStack + main_FrameLoopDepth * 8) == handler_fn) {
			result = 1;
		}
		else if (d2_DialogCloseRequested != 0) {
			result = 0;
		}
		else {
			result = 1;
			for (handler_slot_address = (int) main_FrameHandlerStack;
				 handler_slot_address < (int) main_FrameHandlerStack + 0x400;
				 handler_slot_address += 8) {
				if (*(int*) handler_slot_address == handler_fn) {
					ReportMessage("MASTER(): Function already registrated!");
					result = 0;
					break;
				}
			}
			if (result != 0) {
				main_FrameLoopDepth++;
				*(int*) ((char*) main_FrameHandlerStack + main_FrameLoopDepth * 8) = handler_fn;
			}
		}
		if (d2_DialogCloseRequested != 0 && result != 0) {
			d2_DialogCloseRequested--;
			if (main_FrameLoopDepth != 0) {
				*(int*) ((char*) main_FrameHandlerStack + main_FrameLoopDepth * 8) = 0;
				main_FrameLoopDepth--;
			}
			result = 0;
		}
	}
	else {
		result = 1;
	}
	if ((flags & 1) && main_ExitGameLoopFlag == 0) {
		if (flags & 0x100) {
#if defined(REBREW_GOLD)
			d2_UpdateHoverSlotDialogs();
#else
			d2_UpdateActionPopupFocus();
#endif
		}
		he_RunQueuedActions();
		if (nt_ClientSocket == -1 && gm_GameTicks > cm_NextLocalTickDeadline && gm_InWorldHud != 0) {
			cm_RequestUpdateGameTime(gm_SyncGameTime);
		}
		if (!(flags & 0x10000) && gm_InWorldHud != 0 && d2_InsideBuildingActive == 0 && cut_UpdateCutscenes() != 0 &&
			main_AdvanceDialogActive != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	if (flags & 0x20000) {
		if (gm_GameTicks > cm_NextLocalTickDeadline) {
			cm_FlushCommandQueue();
			cm_PollCommandQueue();
			cm_ExecCommand();
			cm_NextLocalTickDeadline = gm_GameTicks + 7;
		}
	}
	if (result == 0 || d2_InsideBuildingActive != 0) {
		d2_SceneOverlayModalCount++;
	}
	if (flags & 0x200) {
		ProcessActiveContexts();
	}
	if (d2_SceneOverlayModalCount == 0) {
		if (flags & 0x80) {
#if defined(REBREW_GOLD)
			d2_FlushDirtyRects();
#else
			main_FrameLoopNoop();
#endif
		}
		if (d2_SceneOverlayModalCount == 0 && (flags & 0x40) && main_RenderSceneLayerFlag != 0) {
			if (!(flags & 0x10000) && (flags & 0x40000)) {
				d3_UpdateDaylightPhase((char*) &gm_GameTime);
			}
			if (d3_CurrentContextIndex == 0) {
				d3_UpdateFrustumCellVisibility((void*) d3_SceneCellTree, (char*) d3_ActiveCamera, d3_CurrentTick);
			}
			d3_UpdateCameraAnimAndSunRays();
			d3_RenderDefaultFrame();
		}
	}
	active_building = (int) d2_VisitedBuilding;
	if (active_building == 0) {
		active_building = (int) d2_InteriorBuilding;
	}
	alternate_selection_mode = flags & 0x8000;
	if (alternate_selection_mode == 0 && gm_InWorldHud != 0) {
		ch_CollectContextCharacters((char*) active_building);
	}
	if (active_building != 0 && !(flags & 0x10000)) {
		d3_UpdateBuildingSceneScripts((unsigned char*) active_building);
		d2_UpdateBuildingWorkerSlots((char*) active_building);
		ch_RenderSceneId = *(int*) (active_building + 1);
	}
	else {
		ch_RenderSceneId = -1;
	}
#if defined(REBREW_GOLD)
	if (gm_InWorldHud != 0) {
		gm_UpdateWeatherWave();
		d3_UpdateCannonProjectiles();
	}
#endif
	if (ch_UpdateCharactersEnabled != 0) {
		ch_UpdatePendingPositions();
		ch_Update();
		ch_UpdateCharacterObjectPositions();
	}
#if !defined(REBREW_GOLD)
	if (gm_InWorldHud != 0) {
		gm_UpdateWeatherWave();
		d3_UpdateCannonProjectiles();
	}
#endif
	update_weather = flags & 0x4000;
	if (update_weather != 0 && (gm_GameTime.b & 0xffff) != gm_HourlyWeatherSlots.applied_weather_hour) {
		d3_UpdateWeatherAndSkyBlend();
	}
	if (main_FrameSkipRenderFlag != 0) {
		d3snd_UpdateRainSoundTier();
	}
	if (d3snd_SoundEnabled != 0) {
		gm_UpdateAmbientAudio();
		d3snd_UpdateVoiceQueue();
	}
	if (msx_MusicEnabled != 0 && (flags & 0x40000)) {
		msx_StopOutdoorTrackOnSeason();
	}
	if (d2_SceneOverlayModalCount == 0) {
		if (d3_CurrentFloor != 0 && update_weather != 0 && (flags & 0x40)) {
			d3_UpdateLightningAndThunder();
		}
		if (d2_SceneOverlayModalCount == 0) {
			if ((flags & 0x10000) && d3_ActiveRain != 0) {
				d3_RenderRainLines((void*) d3_ActiveRain);
			}
			if (d2_SceneOverlayModalCount == 0 && d3_SelectionBoxActive != 0) {
#if defined(REBREW_GOLD)
				if (alternate_selection_mode != 0) {
					d3_UpdateControllableBoxHighlights();
				}
				else {
					d3_UpdateSelectionBoxHighlights();
				}
				d3_DrawDragSelectionBox();
#else
				if (alternate_selection_mode != 0) {
					d3_UpdateSelectionBoxCharacters();
				}
				else {
					d3_UpdateCharacterBoxSelection();
				}
				d3_DrawSelectionBox();
#endif
			}
		}
	}
	if (d3snd_SoundEnabled != 0) {
		d3snd_UpdateSoundSources();
		if (main_FrameSkipRenderFlag != 0) {
			d3snd_UpdateAmbientSources();
		}
		sb_UpdateVoices();
	}
	if (d2_DialogCloseRequested == 0 && !(flags & 0x100000)) {
		if (alternate_selection_mode == 0) {
			sv_UpdateSceneHover();
		}
		handle_objects = flags & 0x10;
		if (handle_objects == 0) {
			if (io_MiddleButtonHeld == 0) {
#if defined(REBREW_GOLD)
				if (d2_CurrentElementId == -1 ||
					!(*(char*) ((char*) d2_Controls + d2_CurrentElementId * 748 + 0x1c0) & 0x40))
#else
				if (d2_CurrentElementId == -1 ||
					!(*(char*) ((char*) d2_Controls + d2_CurrentElementId * 756 + 0x1d0) & 0x40))
#endif
				{
					d2_SetMouseTooltip(str_empty);
				}
				d2_HoveredSceneObject = 0;
				sv_HoveredObjekt = 0;
				if (alternate_selection_mode == 0) {
					d2_SetOverlayAnimation(0, 0);
				}
			}
		}
		if (io_MiddleButtonHeld == 0) {
			if (handle_objects != 0) {
				sv_HandleObjects();
			}
			if (flags & 0x20) {
				sv_UpdateObjectSelection();
				d2_UpdateHoverTooltip();
			}
		}
	}
	if (flags & 0x400) {
		d2_UpdateSceneTooltip();
	}
#if defined(REBREW_GOLD)
	if (d2_SceneOverlayModalCount == 0 && (flags & 0x80) && d2_LockSurface((char*) d2_ScreenSurface) != 0) {
		if (d2_HudThemeResourceId != -1 && (flags & 0x100) && main_RenderHudLayerFlag != 0) {
			d2_RefreshTownView(2, flags);
		}
		if (main_RenderElementsEnabled != 0) {
			d2_RenderAllElements();
		}
		d2_UnlockSurface((void*) d2_ScreenSurface);
		d2_DrawAllSprites();
	}
	else if (d2_InsideBuildingActive != 0) {
		d2_TickFadeOverlays();
	}
	io_PollMouseInput();
	if (CursorOsBypass != 0) {
		g_f8a674 = ((short*) io_PolledCursorState)[0];
		g_f8a676 = io_PolledCursorY;
	}
	d2_UpdateViewportCenter(flags);
	if (d2_SceneOverlayModalCount == 0 && (flags & 0x80)) {
		if (d2_LockSurface((char*) d2_ScreenSurface) != 0) {
			if (cut_StartTick != 0) {
				d2_DrawElapsedTimer();
			}
			render_hover_labels = flags & 0x1000;
			if (render_hover_labels != 0 && main_FrameLoopDepth == main_BaseFrameLoopDepth &&
				tp_d2_ActiveHudSlot == 0) {
				d2_RenderFloatingMessages();
				if (io_LeftControlKeyDown != 0) {
					d2_DrawBuildingUpgradeLabels();
				}
				else if (main_DemoRecordTriggerFlag != 0) {
					d2_DrawBuildingItemLabels();
				}
			}
			if (flags & 0x80000) {
				d2_DrawCameraPanArrows();
			}
			else if (sv_SelectedBuilding != 0 || d2_InteriorBuilding != 0) {
				d2_DrawCameraScrollArrows();
			}
			if (render_hover_labels != 0 && io_MiddleButtonHeld == 0 && d3_CameraPanActive == 0 &&
				d3_ActiveCameraAnimation == 0 && d3_SelectionBoxActive == 0 && d2_SuppressOverlay == 0 &&
				tp_d2_ActiveHudSlot == 0) {
				d2_DrawHoverTooltip();
			}
			d2_DrawStatusBannerText();
			d2_UpdateMouseCursorOffset();
			d2_UnlockSurface((void*) d2_ScreenSurface);
		}
		dd_PresentDrawingBuffer();
	}
#else
	if (d2_SceneOverlayModalCount == 0 && (flags & 0x80)) {
		render_hover_labels = flags & 0x1000;
		if (!(render_hover_labels != 0 && io_MiddleButtonHeld == 0 && d3_CameraPanActive == 0 &&
			  d3_ActiveCameraAnimation == 0 && d3_SelectionBoxActive == 0 && d2_SuppressOverlay == 0 &&
			  tp_d2_ActiveHudSlot == 0)) {
			d2_HoverTextEnabled = 0;
		}
		else {
			d2_HoverTextEnabled = 1;
			if (d2_SceneTooltipFormId != -1) {
				d2_HoverTextEnabled = 0;
			}
		}
		if (d2_HudThemeResourceId != -1 && (flags & 0x100) && main_RenderHudLayerFlag != 0) {
			d2_RefreshTownView(2, flags);
		}
		d2_RenderAllElements((~flags >> 6) & 1);
		if (cut_StartTick != 0) {
			d2_DrawElapsedTimer();
		}
		if (render_hover_labels != 0 && main_FrameLoopDepth == main_BaseFrameLoopDepth && tp_d2_ActiveHudSlot == 0) {
			d2_RenderHoverTooltips();
			if (io_LeftControlKeyDown != 0) {
				d2_DrawBuildingUpgradeLabels();
			}
			else if (main_DemoRecordTriggerFlag != 0) {
				d2_DrawBuildingItemLabels();
			}
		}
		if (flags & 0x80000) {
			d2_DrawCameraPanArrows();
		}
		else if ((flags & 8) && (sv_SelectedBuilding != 0 || d2_InteriorBuilding != 0)) {
			d2_DrawCameraScrollArrows();
		}
		if (render_hover_labels != 0 && io_MiddleButtonHeld == 0 && d3_CameraPanActive == 0 &&
			d3_ActiveCameraAnimation == 0 && d3_SelectionBoxActive == 0 && d2_SuppressOverlay == 0 &&
			tp_d2_ActiveHudSlot == 0) {
			d2_DrawMouseTooltip();
		}
		d2_DrawStatusBannerText();
		d2_UpdateMouseCursorOffset();
		d2_FlushQueuedQuads(0, 0, 0);
		(*(void(__stdcall**)(int, int))(*(int*) d3_Direct3DDevice8 + 0xa0))(
			(int) d3_Direct3DDevice8,
			(int) d3_D3DViewport
		);
		d2_ResetDrawState();
	}
	else if (d2_InsideBuildingActive != 0) {
		d2_SweepFadeOverlays();
	}
	io_PollMouseInput();
	if (CursorOsBypass != 0) {
		d2_MouseX = ((short*) io_PolledCursorState)[0];
		d2_MouseY = io_PolledCursorY;
	}
	d2_UpdateViewportCenter(flags);
	if (d2_SceneOverlayModalCount == 0 && (flags & 0x80)) {
		d3_PresentFrame();
	}
#endif
	if (io_LastKeyScancode == 1 && (flags & 0x2000)) {
		master_volume_factor = (float) (msx_AudioVolumeSettings & 0xff) * 0.007874016f;
		SetMasterVolume((int) (((float) *((unsigned char*) &msx_AudioVolumeSettings + 2) * master_volume_factor) *
							   0.33333334f));
		sb_SetMasterVolume((int) (((float) *((unsigned char*) &msx_AudioVolumeSettings + 1) * master_volume_factor) *
								  0.33333334f));
		d2_RunPauseOptionsMenu();
		master_volume_factor = (float) (msx_AudioVolumeSettings & 0xff) * 0.007874016f;
		SetMasterVolume((int) ((float) *((unsigned char*) &msx_AudioVolumeSettings + 2) * master_volume_factor));
		sb_SetMasterVolume((int) ((float) *((unsigned char*) &msx_AudioVolumeSettings + 1) * master_volume_factor));
	}
	d2_UpdateQuickChatOverlay();
	if (gm_InWorldHud != 0) {
		if ((gm_ClientModeFlags & 4) && tp_d2_SelectedControl == 0 && io_LastKeyScancode == 0x1c && (flags & 0x2000)) {
			d2_RunChatConsole();
		}
		if (gm_InWorldHud != 0) {
			if ((unsigned char) io_LastKeyScancode == 0xcf ||
				(io_LeftButtonClicked != 0 && sv_ActiveSceneDialogId == d2_HudClockRectSlot)) {
				if (!(flags & 0x10000) && main_AdvanceDialogActive == 0 && !(gm_ClientModeFlags & 4)) {
					if (gm_AllEntitiesControllable == 0) {
						main_RunAdvanceGameDialog();
					}
					else {
						main_RoundEndRequested = 1;
						main_ExitToFrameHandler(main_RunGameLoop);
					}
				}
			}
			if (gm_InWorldHud != 0) {
				if (main_PauseMenuOpen == 0 && !(gm_ClientModeFlags & 4) && alternate_selection_mode == 0 &&
					io_LastKeyScancode == 0x39) {
					d2_PauseGameLoop();
				}
				if (gm_InWorldHud != 0 && !(flags & 0x300000)) {
					main_HandleHotkeyAction();
				}
			}
		}
	}
	if (d2_HudThemeResourceId != -1 && (flags & 0x2000) && !(flags & 0x100000) &&
		main_FrameLoopDepth == main_BaseFrameLoopDepth) {
		if (gm_InWorldHud != 0) {
			main_ProcessGameHotkeys();
		}
		if (gm_LocalPlayerSlot != 0xffff && (unsigned char) gm_EntitySlotTable[gm_LocalPlayerSlot * 540 + 8] > 0) {
			if (d2_DialogButtonAction != -1) {
				hud_button_id = d2_CurrentElementId;
				if (hud_button_id == d2_HudPlayerTitleButtonId) {
					d2_ShowPrivilegien();
				}
#if defined(REBREW_GOLD)
				else if (hud_button_id == d2_HudRankingButtonId) {
					d2_RunCompareDialog();
				}
				else if (hud_button_id == d2_HudInventoryButtonId) {
					d2_ShowInventoryPanel();
				}
				else if (hud_button_id == d2_HudPlayerStatsButtonId) {
					d2_OpenPlayerStats();
				}
				else if (hud_button_id == d2_HudCityStatsButtonId) {
					d2_RunStadtStatistikDialog();
				}
				else if (hud_button_id == d2_HudMsgFilterBtnId) {
					d2_ShowTutorialOptionsDialog();
				}
#else
				else if (hud_button_id == d2_HudRankingButtonId) {
					d2_RunPlayerRankingDialog();
				}
				else if (hud_button_id == d2_HudInventoryButtonId) {
					d2_ShowInventoryDialog();
				}
				else if (hud_button_id == d2_HudPlayerStatsButtonId) {
					d2_OpenPlayerStats();
				}
				else if (hud_button_id == d2_HudMsgFilterBtnId) {
					d2_RunMessageFilterDialog();
				}
				else if (hud_button_id == d2_HudCityStatsButtonId) {
					d2_RunStadtStatistikDialog();
				}
#endif
				else if (hud_button_id == d2_HudFamilyTreeButtonId) {
					d2_RunStammbaumDialog(
						*(int*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 540 + 4),
						0x11,
						0,
						0x657c7
					);
				}
			}
		}
		else if (d2_DialogButtonAction != -1) {
			hud_button_id = d2_CurrentElementId;
			if (hud_button_id == d2_HudPlayerTitleButtonId || hud_button_id == d2_HudRankingButtonId ||
				hud_button_id == d2_HudInventoryButtonId || hud_button_id == d2_HudPlayerStatsButtonId ||
				hud_button_id == d2_HudCityStatsButtonId || hud_button_id == d2_HudFamilyTreeButtonId) {
				d2_ShowStatusBanner(txt_TextEntries[137]);
			}
		}
	}
	main_FrameCounter++;
	suppress_round_end = flags & 0x10000;
	if (suppress_round_end == 0) {
		/* Native code reloads the request flag in each alternative. */
		roundEndRequested = &main_RoundEndRequested;
		if ((d2_DialogCloseRequested == 0 && d2_InsideBuildingActive == 0 && ai_SysMessageRoundFlag != 0 &&
			 *roundEndRequested == 0) ||
			(nt_ClientSocket == -1 && (unsigned short) gm_GameTimeHour >= 0x17 && *roundEndRequested == 0)) {
			if (!((gm_ClientModeFlags & 0x80))) {
				main_RoundEndRequested = 1;
				tb_SetCallbackPaused((void*) gm_AdvanceGameClock, 1);
				main_LoopFlags |= 0x100000;
				d2_RunMessageBox((int) txt_TextEntries[129], 0xc4);
				main_ExitToFrameHandler(main_RunGameLoop);
			}
		}
	}
	if (main_RoundEndRequested != 0 && d2_DialogCloseRequested == 0 &&
		*(int*) ((char*) main_FrameHandlerStack + main_FrameLoopDepth * 8) == (int) d2_RunWorldHudLoop) {
		d2_DialogCloseRequested = 1;
	}
	if (suppress_round_end == 0 && main_HudOverlayTriggered == 0 && gm_ActiveMissionEntityId != -1 &&
		gm_InWorldHud != 0) {
		main_HudOverlayTriggered = 1;
		tb_SetCallbackPaused((void*) gm_AdvanceGameClock, 1);
		d2_ShowMissionDoneDialog(0x65fff);
		tb_SetCallbackPaused((void*) gm_AdvanceGameClock, 0);
		main_HudOverlayTriggered = 0;
	}
	if (g_774988[0] != 0 && !(main_LoopFlags & 0x200000)) {
		if (cm_SaveRequestSlot == 1) {
			memcpy(save_name, "QUICKSAVE", 10);
		}
		else if (cm_SaveRequestSlot == 0) {
			memcpy(save_name, "AUTOSAVE", 9);
		}
		else {
			sprintf(save_name, "GILDE_SAVEGAME_%i", cm_SaveRequestSlot);
		}
		title_index = 0;
		do {
			save_title[title_index] = g_774988[title_index];
		} while (g_774988[title_index++] != 0);
		g_774988[0] = 0;
		ls_SaveNetworkGame(save_name, save_title);
	}
	if (main_FrameCountdownTicks > 0 && !(main_LoopFlags & 0x200000)) {
		main_FrameCountdownTicks--;
		cm_SaveGameAndWait(flags, txt_TextEntries[7346]);
	}
	if (d2_SceneOverlayModalCount > 0) {
		d2_SceneOverlayModalCount--;
	}
	return result;
}
