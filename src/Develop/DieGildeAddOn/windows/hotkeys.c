/* clang-format off */
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"
#include "Units/units_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include <string.h>
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_form_window.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

/* --- d2_camera_bookmarks.c --- */

#pragma intrinsic(memset)

int d2_ScreenshotIndex = 0;
Slot_779d00 main_CameraBookmarks[11];

/* ADDRESS: GOLDTL 0x00591c30 */
/* ADDRESS: GOLDDETL 0x005778e0 */
/* ADDRESS: GOLDDE 0x00589400 */
void d2_ClearBookmarkSlot(char* bookmark)
{
	*(int*) (bookmark + 4) = -1;
	*(int*) (bookmark + 8) = -1;
}

typedef struct {
	char scan_code;
	char pad[3];
	int building_id;
	int entity_id;
} CAMERA_BOOKMARK_SLOT;
/* SIZE 0xc */

/* ADDRESS: GOLDTL 0x00591c40 */
/* ADDRESS: GOLDDETL 0x005778f0 */
/* ADDRESS: GOLDDE 0x00589410 */
void d2_ResetBookmarkSlots(void)
{
	int i;

	memset(((CAMERA_BOOKMARK_SLOT*) main_CameraBookmarks), 0, sizeof(CAMERA_BOOKMARK_SLOT[11]));
	for (i = 0; i < 11; i++) {
		((CAMERA_BOOKMARK_SLOT*) main_CameraBookmarks)[i].scan_code = (i + 0x3b);
		if (i == 10) {
			((CAMERA_BOOKMARK_SLOT*) main_CameraBookmarks)[10].scan_code = 0x57;
		}
		d2_ClearBookmarkSlot((char*) &((CAMERA_BOOKMARK_SLOT*) main_CameraBookmarks)[i]);
	}
}

typedef struct DialogItem {
	char pad0[0x18];
	int f18;
	char pad1c[0x58];
	int f5c;
	char pad60[0x84 - 0x60];
	int f84;
	char pad88[0x1a4 - 0x88];
	int f1a4;
} DialogItem;
void d2_PruneBookmarkSlots(void);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
void d2_CreateButtonRow(int, int, int*, int, int, int);
void d2_ResetSelectionAndInput(void);
void d2_ClearRadioGroup(int);
int d2_ClearWindowChildren(int, int);
int d2_CreateRadioGroup(int, ...);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
void d2_AddToRadioGroup(int, int);
void* gm_SearchTable67(int);
void* gm_FindRecordById(int);
int io_FormatTextBuffer(char*, int, ...);
#if !defined(REBREW_GOLD)
int d2_ShowTxt(int, int, char*, int);
#endif
void d2_SelectRadioGroup(int, int);
void d2_SaveBookmarkSlot(int);
void d2_UpdateRadioGroup(int);
void d2_SetElementEnabled(int, int);
void d2_FocusBookmarkSlot(void);
int main_RunFrameLoop(int, int);
void d2_DestroyForm(int);
#if defined(REBREW_GOLD)
static char bookmark_form_name[] = "special\\geb_hotkeys";
#define D2_CTRL_ARR ((D2_CONTROL_GOLD*) d2_GuiElementTable)
#define BOOKMARK_FORM_NAME ((int) bookmark_form_name)
#elif defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x577b50, paired with GOLDTL operands (D18) */
static char bookmark_form_name[] = "special\\geb_hotkeys";
#define D2_CTRL_ARR ((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))
#define BOOKMARK_FORM_NAME ((int) bookmark_form_name)
#else
#define D2_CTRL_ARR ((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))
#define BOOKMARK_FORM_NAME ((int) "special\\geb_hotkeys")
#endif
/* --- d2_PruneBookmarkSlots.c --- */
/* SIZE 0xc */
typedef Slot_779d00 Slot;

int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);

/* ADDRESS: GOLDDETL 0x00577930 */
/* ADDRESS: GOLDDE 0x00589450 */
void d2_PruneBookmarkSlots(void)
{
	int i;
	int x;
	int r;

	for (i = 0; i < 11; i++) {
		if (main_CameraBookmarks[i].b != -1) {
			x = (int) gm_SearchTable67(main_CameraBookmarks[i].b);
			if (x == 0) {
				d2_ClearBookmarkSlot((char*) &main_CameraBookmarks[i]);
			}
			else {
				r = (int) gm_FindRecordById(main_CameraBookmarks[i].c);
				/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
				if (r == 0 && main_CameraBookmarks[i].c != -1) {
					d2_ClearBookmarkSlot((char*) &main_CameraBookmarks[i]);
				}
				else if (!(((char (*)(int, int, int, int)) gm_GetEntityUiFlags)(gm_LocalPlayerSlot, x, r, 0) & 1)) {
					d2_ClearBookmarkSlot((char*) &main_CameraBookmarks[i]);
				}
			}
		}
	}
}

/* --- d2_FocusBookmarkSlot.c --- */
/* SIZE 0xc */
typedef Slot_779d00 Slot;

void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);

/* ADDRESS: GOLDDETL 0x005779b0 */
/* ADDRESS: GOLDDE 0x005894d0 */
void d2_FocusBookmarkSlot(void)
{
	int i;
	int x;
	OBJECT_INSTANCE* r;

	if (io_LastKeyCode != 0 && (*((char*) control_QueueBuffers.io_KeyDownTable + 0x2a)) == 0) {
		for (i = 0; i < 11; i++) {
			if ((char) main_CameraBookmarks[i].a == (char) io_LastKeyCode &&
				(*((char*) control_QueueBuffers.io_KeyDownTable + 0x2a)) == 0) {
				d2_PruneBookmarkSlots();
				if (main_CameraBookmarks[i].b != -1) {
					x = (int) gm_SearchTable67(main_CameraBookmarks[i].b);
					r = gm_FindRecordById(main_CameraBookmarks[i].c);
					if (r != 0) {
						d2_EnterBuildingObjekt((char*) x, r->entity_id.s32, "");
						return;
					}
					d2_EnterBuildingObjekt((char*) x, -1, "");
					return;
				}
			}
		}
	}
}

/* --- d2_SaveBookmarkSlot.c --- */
typedef struct {
	int x0;
	int x4;
	int x8;
} Tip;
/* SIZE 0xc */

char* gm_QueryEntities(int, int, int, int, int);
void d2_ShowStatusBanner(char*);

/* ADDRESS: GOLDDETL 0x00577a50 */
/* ADDRESS: GOLDDE 0x00589570 */
void d2_SaveBookmarkSlot(int index)
{
	char buf[0x100];
	char* e;
	char* t;

	t = 0;
	e = d2_VisitedBuilding;
	if (e != 0) {
		if (sv_SelectedBuilding != 0) {
			t = sv_SelectedBuilding;
		}
	}
	else {
		e = ((char*) d2_InteriorBuilding);
		if (e != 0) {
			t = sv_SelectedBuilding;
			if (t == 0) {
				t = gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, 0xfd);
			}
		}
		else {
			e = hud_State.d2_SelectedBuilding;
			if (e == 0) {
				e = gm_MarketEntity;
			}
		}
	}
	if (t != 0) {
		((Tip*) main_CameraBookmarks)[index].x4 = *(int*) (e + 1);
		((Tip*) main_CameraBookmarks)[index].x8 = *(int*) (t + 2);
	}
	else {
		((Tip*) main_CameraBookmarks)[index].x4 = *(int*) (e + 1);
		((Tip*) main_CameraBookmarks)[index].x8 = -1;
	}
	if (t != 0 && *(unsigned short*) t != 0xfd) {
		io_FormatTextBuffer(buf, (int) "%s = %G, %s", index + 0x205e, e, *(unsigned short*) t * 2 + 0x9a8);
	}
	else {
		io_FormatTextBuffer(buf, (int) "%s = %G", index + 0x205e, e);
	}
	d2_ShowStatusBanner(buf);
}

/* ADDRESS: GOLDTL 0x00591ea0 */
/* ADDRESS: GOLDDETL 0x00577b50 */
/* ADDRESS: GOLDDE 0x00589670 */
void d2_RunGebHotkeysDialog(void)
{
	int action_buttons[2];
	int text_control_id;
	int building_slot;
	int form_id;
	int previous_selection;
	int radio_group_id;
	int redraw;
	int item;
	int group_offset;
	int i;
	int radio_group_offset;
#if defined(REBREW_GOLD)
	BUILDING_RECORD* building = 0;
#else
	BUILDING_RECORD* building;
#endif
	unsigned short* entity_type;
	int lower_scroll_button_id;
	int upper_scroll_button_id;
	int scroll_text_id;
	char label_text[0x100];

#if defined(REBREW_GOLD)
	radio_group_id = -1;
	previous_selection = -1;
#else
	previous_selection = -1;
	radio_group_id = -1;
#endif
	redraw = 1;
	d2_PruneBookmarkSlots();
	form_id = d2_LoadForm(0, 0, (char*) BOOKMARK_FORM_NAME);
	item = form_id;
	d2_CenterDialogWindows(form_id);
	d2_SetForm(form_id, 0);
	d2_InitWindowBounds(*&d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(form_id, 2);
	io_AppendText((char*) (0x205b));
	d2_SetForm(form_id, 0);
	D2_WINDOW_SCROLLBAR(
		0x214,
		0x168,
		*&d2_CurrentWindowId,
		D2_GET_FORM_WINDOW(form_id, redraw),
		0x38,
		&lower_scroll_button_id,
		&upper_scroll_button_id,
		&scroll_text_id
	);
	d2_SetForm(form_id, 3);
	d2_CreateButtonRow(
		*&d2_CurrentWindowId,
		0,
		action_buttons,
		2,
		*(int*) ((int) txt_TextTable.txt_TextEntries + 0x81ac),
		*(int*) ((int) txt_TextTable.txt_TextEntries + 0x81a8)
	);
	d2_ResetSelectionAndInput();
	group_offset = -0x8c;
	do {
		if (redraw) {
			d2_SetForm(form_id, 1);
			if (radio_group_id != -1) {
				previous_selection =
					*(int*) ((char*) ((List8c_102cbc8*) ((char*) d2_FramePool.d2_RadioGroups + 0x8)) + group_offset);
				d2_ClearRadioGroup(radio_group_id);
			}
			d2_ClearWindowChildren(*&d2_CurrentWindowId, 1);
			radio_group_id = d2_CreateRadioGroup(0);
			radio_group_offset = radio_group_id * 0x8c;
			group_offset = radio_group_offset;
			*(int*) ((char*) d2_FramePool.d2_RadioGroups + group_offset) = 1;
			i = 0;
			do {
				building = 0;
				entity_type = 0;
				item = d2_AddElementToWindow(0x10, (i * 0x38 + 9) - 5, i + 0x769, *&d2_CurrentWindowId);
				d2_AddToRadioGroup(radio_group_id, item);
				if (((int*) ((int) ((char*) main_CameraBookmarks + 8)))[i * 3 - 1] != -1) {
					building = gm_SearchTable67(((int*) ((int) ((char*) main_CameraBookmarks + 8)))[i * 3 - 1]);
				}
				if (((int*) ((int) ((char*) main_CameraBookmarks + 8)))[i * 3] != -1) {
					entity_type = gm_FindRecordById(((int*) ((int) ((char*) main_CameraBookmarks + 8)))[i * 3]);
				}
				if (building != 0) {
					d2_AddElementToWindow(0x60, (i * 0x38 + 9) - 9, building->type.u8 + 0x427, *&d2_CurrentWindowId);
					building_slot = building->slot_index.u16;
					io_FormatTextBuffer(label_text, ((int) "%2N8~ %1G"), building_slot, building);
					text_control_id = d2_ShowTxt(0x9c, i * 0x38 + 9, label_text, *&d2_CurrentWindowId);
					D2_CTRL_ARR[text_control_id].width = 0x80;
					D2_CTRL_ARR[text_control_id].font = 0x54;
				}
				else {
					text_control_id = d2_ShowTxt(
						0x60,
						i * 0x38 + 9,
						*(char**) ((int) txt_TextTable.txt_TextEntries + 0x8174),
						*&d2_CurrentWindowId
					);
					D2_CTRL_ARR[text_control_id].font = 0x53;
				}
				if (entity_type != 0 && *entity_type != 0xfd) {
					d2_AddElementToWindow(0x128, (i * 0x38 + 9) - 9, *entity_type + 0xdf, *&d2_CurrentWindowId);
					io_FormatTextBuffer(label_text, ((int) "%1s"), (int) *entity_type * 2 + 0x9a8);
					text_control_id = d2_ShowTxt(0x164, (i * 0x38 + 9) + 9, label_text, *&d2_CurrentWindowId);
					D2_CTRL_ARR[text_control_id].width = 0x80;
					D2_CTRL_ARR[text_control_id].font = 0x54;
				}
			} while (++i < 11);
			d2_SelectRadioGroup(radio_group_id, previous_selection);
			redraw = 0;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || *&io_LastKeyCode == 'X' ||
			*&io_LastKeyCode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (*&d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == action_buttons[1]) {
				if (*(int*) ((char*) ((List8c_102cbc8*) ((char*) d2_FramePool.d2_RadioGroups + 0x8)) + group_offset) !=
					-1) {
					d2_ClearBookmarkSlot((
						char*
					) &main_CameraBookmarks[*(int*) ((char*) ((List8c_102cbc8*) ((char*) d2_FramePool.d2_RadioGroups +
																				 0x8)) +
													 group_offset)]);
					redraw = 1;
				}
			}
			if (d2_CurrentElementId == action_buttons[0]) {
				if (*(int*) ((char*) ((List8c_102cbc8*) ((char*) d2_FramePool.d2_RadioGroups + 0x8)) + group_offset) !=
					-1) {
					d2_SaveBookmarkSlot(
						*(int*) ((char*) ((List8c_102cbc8*) ((char*) d2_FramePool.d2_RadioGroups + 0x8)) + group_offset)
					);
					redraw = 1;
				}
			}
		}
		d2_UpdateRadioGroup(radio_group_id);
		item = *(int*) ((char*) ((List8c_102cbc8*) ((char*) d2_FramePool.d2_RadioGroups + 0x8)) + group_offset);
		if (item != -1 && *(int*) (item * 0xc + ((int) ((char*) main_CameraBookmarks + 4))) != -1) {
			d2_SetElementEnabled(action_buttons[1], 1);
		}
		else {
			d2_SetElementEnabled(action_buttons[1], 0);
		}
		if (*(int*) ((char*) ((List8c_102cbc8*) ((char*) d2_FramePool.d2_RadioGroups + 0x8)) + group_offset) == -1) {
			d2_SetElementEnabled(action_buttons[0], 0);
		}
		else {
			d2_SetElementEnabled(action_buttons[0], 1);
		}
		d2_FocusBookmarkSlot();
	} while (main_RunFrameLoop((int) d2_RunGebHotkeysDialog, 0x657c7));
	d2_ClearRadioGroup(radio_group_id);
	d2_DestroyForm(form_id);
}

/* --- ls_SaveCameraBookmarks.c --- */
/* SIZE 0xc */
typedef struct {
	unsigned char hotkey_scancode;
	unsigned char padding[3];
	int scene_table_id;
	int entity_record_id;
} BOOKMARK_SLOT_SAVE_VIEW;

unsigned int vfs_fwrite(void*, int, int, int);

/* ADDRESS: GOLDDETL 0x00577f90 */
/* ADDRESS: GOLDDE 0x00589aa0 */
int ls_SaveCameraBookmarks(int saveStream)
{
	int slotCount;
	int bookmarkIndex;

	slotCount = 0xb;
	if (vfs_fwrite(&slotCount, 4, 1, saveStream) <= 0) {
		return 0;
	}
	for (bookmarkIndex = 0; bookmarkIndex < slotCount; bookmarkIndex++) {
		if (vfs_fwrite(
				&((BOOKMARK_SLOT_SAVE_VIEW*) main_CameraBookmarks)[bookmarkIndex].hotkey_scancode,
				1,
				1,
				saveStream
			) <= 0) {
			return 0;
		}
		if (vfs_fwrite(
				&((BOOKMARK_SLOT_SAVE_VIEW*) main_CameraBookmarks)[bookmarkIndex].scene_table_id,
				4,
				1,
				saveStream
			) <= 0) {
			return 0;
		}
		if (vfs_fwrite(
				&((BOOKMARK_SLOT_SAVE_VIEW*) main_CameraBookmarks)[bookmarkIndex].entity_record_id,
				4,
				1,
				saveStream
			) <= 0) {
			return 0;
		}
	}
	return 1;
}

/* --- ls_LoadCameraBookmarks.c --- */

extern int d2_ScreenshotIndex;
/* ADDRESS: GOLD 0x00589e00 */
/* ADDRESS: GOLDTL 0x00592370 */
/* ADDRESS: GOLDDETL 0x00578020 */
/* ADDRESS: GOLDDE 0x00589b30 */
int ls_LoadCameraBookmarks(void* saveStream)
{
	int slotCount;
	int bookmarkIndex;

	slotCount = 0;
	if (ls_ReadVfsDataChecked(&slotCount, 4, 1, saveStream) == 0) {
		return 0;
	}
	for (bookmarkIndex = 0; bookmarkIndex < slotCount; bookmarkIndex++) {
		if (ls_ReadVfsDataChecked(
				&((BOOKMARK_SLOT_SAVE_VIEW*) main_CameraBookmarks)[bookmarkIndex].hotkey_scancode,
				1,
				1,
				saveStream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&((BOOKMARK_SLOT_SAVE_VIEW*) main_CameraBookmarks)[bookmarkIndex].scene_table_id,
				4,
				1,
				saveStream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&((BOOKMARK_SLOT_SAVE_VIEW*) main_CameraBookmarks)[bookmarkIndex].entity_record_id,
				4,
				1,
				saveStream
			) == 0) {
			return 0;
		}
	}
	return 1;
}

/* --- d2_SaveScreenshot.c --- */
extern char main_GfxPath[];
extern void* dd_LockedPixels;

long __stdcall D3DXSaveSurfaceToFileA(char*, int, int, int, int);

#if defined(REBREW_GOLD)
#include <stdio.h>
void* m_alloc(int, char*);
void m_FreeTracked(void*);
void dd_LockDrawingBuffer(void);
void d2_CopySurface16ToRgb24(int, int, int, int, int, int, int, void*);
void dd_UnlockDrawingBuffer(void);
char SaveBMP24(char*, int, int, unsigned char*); /* GOLD 0x00401b90 SaveBMP24 */
#endif

/* ADDRESS: GOLDDETL 0x005780b0 */
/* ADDRESS: GOLD 0x00589e90 */
/* ADDRESS: GOLDDE 0x00589bc0 */
void d2_SaveScreenshot(void)
{
	char buf[0x80];
#if defined(REBREW_GOLD)
	void* p;

	d2_ShowStatusBanner("");
	main_RunFrameLoop(0, hud_State.main_LoopFlags);
	sprintf(buf, "gamedata/screenshots/gilde%04i.bmp", d2_ScreenshotIndex++);
	p = m_alloc((d2_ViewportWidth) * ((*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight))) * 3, "f3_sv_t:d");
	dd_LockDrawingBuffer();
	d2_CopySurface16ToRgb24(
		0,
		0,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		*(int*) &dd_LockedPixels,
		0,
		0,
		p
	);
	dd_UnlockDrawingBuffer();
	SaveBMP24(buf, d2_ViewportWidth, (*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)), (unsigned char*) p);
	m_FreeTracked(p);
	d2_ShowStatusBanner(*(char**) ((char*) txt_TextTable.txt_TextEntries + 0x10bf4));
#else
	d2_ShowStatusBanner("");
	main_RunFrameLoop(0, hud_State.main_LoopFlags);
	sprintf(buf, "%sgamedata/screenshots/gilde%04i.bmp", main_GfxPath, d2_ScreenshotIndex++);
	D3DXSaveSurfaceToFileA(buf, 0, *(int*) (((char*) d2_ScreenSurface) + 0x24), 0, 0);
	d2_ShowStatusBanner(txt_TextTable.txt_TextEntries[17149]);
#endif
}

/* --- main_ProcessGameHotkeys.c --- */

/* ADDRESS: GOLDDETL 0x00578120 */
/* ADDRESS: GOLDDE 0x00589c90 */
void main_ProcessGameHotkeys(void)
{
	char c;
	int i;
	char* e;

	c = *(&io_LastKeyCode);
	if (c != 0 && *(int*) ((char*) &d2_InsideBuildingActive.active) != 1) {
		if (c == 0x58) {
			d2_RunGebHotkeysDialog();
		}
		d2_FocusBookmarkSlot();
		i = 0;
		for (e = ((char*) main_CameraBookmarks); (int) e < (int) main_CameraBookmarks + 0x84; e += 12) {
			if (*e == (char) *(&io_LastKeyCode) && *((char*) control_QueueBuffers.io_KeyDownTable + 0x2a) != 0) {
				d2_SaveBookmarkSlot(i);
			}
			i++;
		}
	}
}

/* --- main_HandleHotkeyAction.c --- */
extern int tp_d2_SelectedControl;

void d2_ShowStatusBanner(char* a);

/* ADDRESS: GOLDDETL 0x00578180 */
/* ADDRESS: GOLDDE 0x00589cf0 */
void main_HandleHotkeyAction(void)
{
	int lvl;

	lvl = (io_GameOptions.io_OptGameSpeed / 40 + 0.5f);
	if (io_LastKeyCode == 0 || d2_InsideBuildingActive.active == 1) {
		return;
	}
	if (io_LastKeyCode == 0x1f) {
		d2_SaveScreenshot();
	}
	if (io_LastKeyCode == 0x10 && tp_d2_SelectedControl == 0 && (hud_State.main_LoopFlags & 0x10000) == 0) {
		ls_QuickSave();
	}
	if ((gm_ClientModeFlags & 4) == 0) {
		if (io_LastKeyCode == 0x4e) {
			cm_RequestIncreaseGameSpeed();
			if (lvl < 4) {
				lvl++;
				io_GameOptions.io_OptGameSpeed = lvl * 40;
				gm_ApplyGameSettings();
			}
		}
		if (io_LastKeyCode == 0x4a) {
			cm_SendDecreaseGameSpeed();
			if (lvl > 0) {
				io_GameOptions.io_OptGameSpeed = (lvl - 1) * 40;
				gm_ApplyGameSettings();
			}
		}
	}
	else if (gm_ClientModeFlags & 0x10) {
		if (io_LastKeyCode == 0x4e) {
			cm_RequestIncreaseGameSpeed();
		}
		else if (io_LastKeyCode == 0x4a) {
			cm_SendDecreaseGameSpeed();
		}
	}
	else if (io_LastKeyCode == 0x4e || io_LastKeyCode == 0x4a) {
		d2_ShowStatusBanner(txt_TextTable.txt_TextEntries[134]);
	}
}

/* --- d2_SetBookmarkSlotEntity.c --- */

char* gm_FindBuildingPrimarySlot(char*);
char* gm_SetupEntityQuery(char*);

/* ADDRESS: GOLDDETL 0x00578290 */
/* ADDRESS: GOLDDE 0x00589e00 */
void d2_SetBookmarkSlotEntity(int idx, char* e)
{
	char* r;

	r = 0;
	if (*e != 0x1d) {
		r = gm_FindBuildingPrimarySlot(e);
		if (r == 0) {
			r = gm_SetupEntityQuery(e);
		}
	}
	*(int*) (((char*) main_CameraBookmarks) + 4 + idx * 12) = *(int*) (e + 1);
	if (r != 0) {
		*(int*) (((char*) main_CameraBookmarks) + 8 + idx * 12) = *(int*) (r + 2);
		return;
	}
	*(int*) (((char*) main_CameraBookmarks) + 8 + idx * 12) = -1;
}

/* --- d2_InitDefaultBookmarks.c --- */

unsigned char* gm_StartFilteredEntitySearch(int, int, int);
unsigned char* gm_AddObjekt(void);
unsigned char* gm_FindNextFilteredEntity(void);

/* ADDRESS: GOLDDETL 0x005782e0 */
/* ADDRESS: GOLDDE 0x00589e50 */
void d2_InitDefaultBookmarks(void)
{
	int i;
	int n;
	unsigned char* e;

	for (i = 0; i < 768; i++) {
		if (((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 540 + 2] == 6) {
			break;
		}
	}
	n = 1;
	d2_SetBookmarkSlotEntity(0, (*(char**) &gm_MarketEntity));
	e = gm_StartFilteredEntitySearch(1, 5, 0xf);
	if (e != 0) {
		n = 2;
		d2_SetBookmarkSlotEntity(1, (char*) e);
	}
	if (*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + i * 540 + 0x170) != 0) {
		d2_SetBookmarkSlotEntity(n, *(char**) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + i * 540 + 0x170));
	}
	n = 3;
	for (e = gm_StartFilteredEntitySearch(1, 4, i); e != 0; e = gm_FindNextFilteredEntity()) {
		if (((char) (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*e].category)) != 2) {
			d2_SetBookmarkSlotEntity(n++, (char*) e);
		}
	}
}
