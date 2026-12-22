#if defined(REBREW_GOLD)
#include <string.h>

typedef struct {
	char unknown00[9];
	char name[0x100];
	char path[0x107];
} CITY_MAP_FILE_SLOT;

extern char* d3_ActiveCamera;
extern int vfs_RootDir;
extern int gm_PlayerCount;
extern char* txt_TextEntries[];
extern char d2_SelectedPlayerName[];
extern int main_LoopFlags;
extern int cut_EventLoopFlags;
extern short d2_ScreenHeight;
extern short d2_ViewportWidth;
extern int d3_ViewportZFar;
extern int d3_ViewportZNear;
extern int d3_ProjectionDist;
extern int g_144acf0;
extern int g_144acf4;
extern int d2_CurrentWindowId;
extern short io_CursorXGold;
extern short io_CursorYGold;
extern int io_LeftButtonClicked;
extern char* g_6f22e8;
extern char* sv_ClickedObjekt;
extern int io_RightButtonReleased;
extern unsigned char io_LastKeyScancode;
extern int d2_DialogCloseRequested;
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;

void d3_ClearSceneObjectCache(void);
void d2_ClearStatusTextSlots(void);
void d3_SelectSceneContext(int, int);
void d3_SetNodePosition(char*, char*);
void d3_SetObjectRotation(char*, char*);
void d3_BlendSceneLightingPreset(int, int, float, int);
int vfs_ListFilesByExtension(char*, char*, void*);
int vfs_Tfopen(char*, char*, int);
int ls_LoadSavegameHeader(int, char*);
void CloseVfsStream(int);
char* d3_SpawnCityMarkerObject(char*);
int sprintf(char*, char*, ...);
char* _strupr(char*);
int txt_FindEntryIndex(char*);
void RegisterStatusText(char*, char*, int);
char* d3_CreateSceneModelObject(int, float*, float*, char*);
void d3_UpdateObjectLighting(char*);
void d3_ApplyObjectAnimation(char*, char*, int);
int d3_SetObjectVisible(char*, int);
int cut_PlayEventScript(char*);
void cut_WaitForScript(int);
int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
void d2_PositionFormWindows(int, int);
int d2_SetForm(int, int);
int io_AppendText(int);
void d3_SetViewport(float, float, int, int, int, int, int, int, int);
void d2_CreateButtonRow(int, int, int*, int, int, int);
int main_RunFrameLoop(void*, int);
char* d3_FindSceneObjectAtScreenPoint(float, float, int, int);
void d3_AnimateObjectTransform(char*, float*, float*, int, int);
void d2_SetFormVisibility(int, int);
void d2_RunChooseOpponentsDialog(int);
int d2_RunChooseIntroMenu(void);
int d2_RunChooseHistoryDialog(void);
void d2_DestroyForm(int);
void d3_ClearSlotAnimation(char*, char*);
void d3_DestroyObject(char*);
/* ADDRESS: GOLD 0x00537490 */
/* ADDRESS: GOLDDE 0x00537230 */
int d2_RunChooseCityDialog(int unused, int network)
{
	char langName[0x40];
	char hdr[0xfc];
	char* cities[0x40];
	char namebuf[0x100];
	int values[0x40];
	CITY_MAP_FILE_SLOT names[0x40];
	char* obj;
	char* city;
	char* image;
	char* sel;
	int win1;
	int win2;
	int tmp_ids[2];
	int ok_id;
	int info_id;
	int count;
	int i;
	int h;
	int idx;
	int result;
	int prev;
	int highlight;

	result = 0;
	obj = 0;
	prev = 0;
	highlight = -1;
	d3_ClearSceneObjectCache();
	d2_ClearStatusTextSlots();
	d3_SelectSceneContext(0, 0);
	d3_SetNodePosition(d3_ActiveCamera, d3_ActiveCamera + 0x5c);
	d3_SetObjectRotation(d3_ActiveCamera, d3_ActiveCamera + 0x90);
	d3_BlendSceneLightingPreset(0, 0, 1.0f, 0);
	if (network == 0) {
		count = vfs_ListFilesByExtension("gamedata/cities", ".CTY", names);
	}
	else {
		count = vfs_ListFilesByExtension("gamedata/cities", ".NET", names);
	}
	for (i = 0; i < count; i++) {
		h = vfs_Tfopen(names[i].path, "rb", vfs_RootDir);
		if (h == 0) {
			return 0;
		}
		if (ls_LoadSavegameHeader(h, hdr) == 0) {
			CloseVfsStream(h);
			return 0;
		}
		CloseVfsStream(h);
		values[i] = (signed char) hdr[0x30] - (gm_PlayerCount & 0xff);
		city = d3_SpawnCityMarkerObject(hdr + 5);
		cities[i] = city;
		if (city != 0) {
			char keybuf[0x100];
			sprintf(keybuf, "_STADTAUSWAHL_%s_INFO+0", hdr + 5);
			_strupr(keybuf);
			idx = txt_FindEntryIndex(keybuf);
			if (idx != -1) {
				strcpy(langName, txt_TextEntries[idx]);
			}
			else {
				strcpy(langName, hdr + 5);
			}
			sprintf(namebuf, "stadt_%s", hdr + 5);
			strcpy(city, namebuf);
			RegisterStatusText(namebuf, langName, 0);
		}
	}
	city = cities[4];
	sel = city;
	if (city != 0) {
		float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		float dir[3] = {0.0f, 0.0f, 0.0f};
		pos[0] = *(float*) (city + 0x4c);
		pos[1] = *(float*) (city + 0x50);
		pos[2] = *(float*) (city + 0x54);
		obj = d3_CreateSceneModelObject(0, pos, dir, "sp_STADTTURM");
		obj[0x211] |= 4;
		obj[0x212] = (obj[0x212] & 0xf7) | 4;
		d3_UpdateObjectLighting(obj);
		d3_ApplyObjectAnimation(obj, "sonstiges\\wimpel_STADTTURM.baf", 1);
	}
	d3_SetObjectVisible(city, 0);
	main_LoopFlags = 0x12d6;
	cut_EventLoopFlags = 0x12d6;
	cut_WaitForScript(cut_PlayEventScript("Startmenu/A_Stadtwahl.esc"));
	win1 = d2_LoadForm(0, 0, "Menu\\CHOOSECITY_HEADER");
	d2_CenterForm(win1, 3);
	d2_PositionFormWindows(win1, 1);
	d2_SetForm(win1, 0);
	io_AppendText(0x1abb);
	d3_SetViewport(
		(float) d2_ViewportWidth,
		(float) d2_ScreenHeight,
		0,
		0,
		d3_ViewportZNear,
		d3_ViewportZFar,
		d3_ProjectionDist,
		d2_ViewportWidth,
		d2_ScreenHeight
	);
	win2 = d2_LoadForm(0, 0, "Menu\\CHOOSECITY");
	d2_CenterForm(win2, 3);
	d2_PositionFormWindows(win2, 1);
	d2_SetForm(win2, 2);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, tmp_ids, 2, g_144acf0, g_144acf4);
	ok_id = tmp_ids[0];
	info_id = tmp_ids[1];
	while (main_RunFrameLoop((void*) d2_RunChooseCityDialog, 0x10d6) != 0) {
		sv_ClickedObjekt = 0;
		image = d3_FindSceneObjectAtScreenPoint((float) io_CursorXGold, (float) io_CursorYGold, 0x60, 1);
		g_6f22e8 = image;
		if (io_LeftButtonClicked != 0) {
			sv_ClickedObjekt = image;
		}
		else if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (sv_ClickedObjekt != 0 && strncmp(sv_ClickedObjekt, "stadt_", 6) == 0) {
			sel = sv_ClickedObjekt;
		}
		if (sel != (char*) prev) {
			float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			float dir[3] = {0.0f, 0.0f, 0.0f};
			d2_SetForm(win2, 1);
			io_AppendText((int) "$C");
			pos[0] = pos[0] + *(float*) (sel + 0x4c);
			pos[1] = pos[1] + *(float*) (sel + 0x50);
			pos[2] = pos[2] + *(float*) (sel + 0x54);
			d3_AnimateObjectTransform(obj, pos, dir, 0x28, 0x20);
			for (i = 0; i < count; i++) {
				if (sel == cities[i]) {
					if (cities[i] != 0) {
						char keybuf[0x100];
						strcpy(d2_SelectedPlayerName, sel + 6);
						sprintf(keybuf, "_STADTAUSWAHL_%s_BESCHR+0", d2_SelectedPlayerName);
						_strupr(keybuf);
						idx = txt_FindEntryIndex(keybuf);
						if (idx != -1) {
							d2_SetForm(win2, 1);
							io_AppendText(idx);
							io_AppendText((int) "$A");
							io_AppendText(idx + 1);
						}
						d3_SetObjectVisible(sel, 0);
						highlight = values[i];
					}
				}
				else if (cities[i] != 0) {
					d3_SetObjectVisible(cities[i], 1);
				}
			}
			prev = (int) sel;
		}
		if (d2_DialogButtonAction == 0) {
			if (d2_CurrentElementId == info_id) {
				d2_SetFormVisibility(win2, 0);
				d2_SetFormVisibility(win1, 0);
				d2_RunChooseOpponentsDialog(highlight);
				d2_SetFormVisibility(win2, 1);
				d2_SetFormVisibility(win1, 1);
				if (d2_DialogButtonAction != 0) {
					goto not_checked;
				}
			}
			if (d2_CurrentElementId == ok_id) {
				goto accepted;
			}
		}
	not_checked:
		if (io_LastKeyScancode != 0x1c) {
			continue;
		}
	accepted:
		d2_SetFormVisibility(win2, 0);
		d2_SetFormVisibility(win1, 0);
		if (network != 0) {
			d2_DialogCloseRequested = 1;
			result = 1;
		}
		else {
			if (d2_RunChooseIntroMenu() != 0 && d2_RunChooseHistoryDialog() != 0) {
				d2_DialogCloseRequested = 1;
				result = 1;
				d2_SetFormVisibility(win2, 1);
			}
			d2_SetFormVisibility(win2, 1);
			d2_SetFormVisibility(win1, 1);
		}
	}
	if (win2 != -1) {
		d2_DestroyForm(win2);
	}
	if (win1 != -1) {
		d2_DestroyForm(win1);
	}
	if (obj != 0) {
		d3_ClearSlotAnimation(obj, "wimpel_STADTTURM");
		d3_DestroyObject(obj);
	}
	for (i = 0; i < count; i++) {
		if (cities[i] != 0) {
			d3_DestroyObject(cities[i]);
		}
	}
	return result;
}
#else
extern char* d3_SpawnCityMarkerObject(char* name);
extern int ls_LoadSavegameHeader(void*, char*);
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
extern int d3_ProjectionDist;
extern int d3_ViewportZFar;
extern int d3_ViewportZNear;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char io_LastKeyScancode;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char str_STADTAUSWAHL_s_INFO_0[24];
extern char str_dollar_A[3];
extern char str_rb[3];
extern char str_stadt_s[9];
extern char* sv_ClickedObjekt;
#include "Develop/Units/vfs/txt_text_entries.h"
extern unsigned char gm_PlayerCount;
extern int vfs_RootDir;
extern int g_14b5e50;
extern int g_14b5e54;

void d3_ClearSceneObjectCache(void);
void d2_ClearStatusTextSlots(void);
void d3_SelectSceneContext(int, int);
void d3_SetNodePosition(char*, int*);
void d3_SetObjectRotation(char*, int*);
void d3_BlendSceneLightingPreset(int, int, float, int);
int sprintf(char*, const char*, ...);
char* strcpy(char*, const char*);
typedef struct {
	char unknown00[9];
	char name[0x100];
	char path[0x107];
} CITY_MAP_FILE_SLOT;
int vfs_ListFilesByExtension(char*, char*, CITY_MAP_FILE_SLOT*);
int vfs_Tfopen(char*, char*, int);
int d2_InitHudPanels(int, char*);
int ls_LoadSavegameHeader(void*, char*);
void CloseVfsStream(int);
char* d3_SpawnCityMapMarker(char*);
int txt_FindEntryIndex(char*);
void RegisterStatusText(char*, char*, int);
char* d3_CreateSceneModelObject(int, void*, void*, char*);
void d3_ApplyObjectAnimation(char*, char*, int);
char d3_SetObjectVisible(char*, char);
int cut_PlayEventScript(char*);
void cut_WaitForScript(int);
int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d3_SetViewport(float, float, float, float, int, int, int, int, int);
void d2_CreateButtonRow(int, int, int*, int, ...);
int main_RunFrameLoop(void*, int);
char* d3_FindSceneObjectAtScreenPoint(float, float, int, int);
void d2_SetFormVisibility(int, int);
int d3_ClearSlotAnimation(char*, char*);
void d2_DestroyForm(int);
void d3_DestroyObject(char*);
void d3_AnimateObjectTransform(char*, float*, float*, int, int);

/* Local frame layout; the 0x8984-byte frame is mostly the city name table. */
#if defined(REBREW_GOLDDETL) /* German twin GOLDDE 0x525880: addresses read from its body (D18) */
#define ADDR_6A41B8 ((int) ".CTY")
#define ADDR_6A41B0 ((int) ".NET")
#else
#define ADDR_6A41B8 ((int) ".CTY")
#define ADDR_6A41B0 ((int) ".NET")
#endif
#define CITY_ACCEPT_ACTION 2
#define CITY_HIGHLIGHT_MODEL ((int) "sp_STADTTURM")
#define CITY_HIGHLIGHT_ANIMATION ((int) "sonstiges\\wimpel_STADTTURM.baf")
#define CITY_LEAVE_SCRIPT ((int) "Startmenu/A_Stadtwahl.esc")
#define CITY_MAIN_FORM ((int) "Menu\\CHOOSECITY_HEADER")
#define CITY_INFO_FORM ((int) "Menu\\CHOOSECITY")
#define CITY_OBJECT_PREFIX ((int) "stadt_")
#define CITY_CLEAR_TEXT ((int) "$C")
#define CITY_INFO_KEY_FORMAT ((int) "_STADTAUSWAHL_%s_BESCHR+0")
#define CITY_ANIMATION_SLOT ((int) "wimpel_STADTTURM")
/* ADDRESS: GOLDTL 0x0053ed60 */
/* ADDRESS: GOLDDETL 0x00525880 */
int d2_RunChooseCityDialog(int unused, int network)
{
	char langName[0x40];
	char hdr[0xfc];
	char* cities[0x40];
	char namebuf[0x100];
	int values[0x40];
	CITY_MAP_FILE_SLOT names[0x40];
	char* obj;
	char* city;
	char* image;
	char* sel;
	int win1;
	int win2;
	int tmp_ids[2];
	int ok_id;
	int info_id;
	int count;
	int i;
	int h;
	int idx;
	int result;
	int prev;
	int highlight;

	result = 0;
	obj = 0;
	prev = 0;
	highlight = -1;
	d3_ClearSceneObjectCache();
	d2_ClearStatusTextSlots();
	d3_SelectSceneContext(0, 0);
	d3_SetNodePosition(d3_ActiveCamera, (int*) (d3_ActiveCamera + 0x5c));
	d3_SetObjectRotation(d3_ActiveCamera, (int*) (d3_ActiveCamera + 0x90));
	d3_BlendSceneLightingPreset(0, 0, 1.0f, 0);
	if (network == 0) {
		count = vfs_ListFilesByExtension(main_CitiesDataPath, (char*) ADDR_6A41B8, names);
	}
	else {
		count = vfs_ListFilesByExtension(main_CitiesDataPath, (char*) ADDR_6A41B0, names);
	}
	for (i = 0; i < count; i++) {
		h = vfs_Tfopen(names[i].path, str_rb, vfs_RootDir);
		if (h == 0) {
			return 0;
		}
		if (ls_LoadSavegameHeader((void*) h, hdr) == 0) {
			CloseVfsStream(h);
			return 0;
		}
		CloseVfsStream(h);
		values[i] = (signed char) hdr[0x30] - (*(int*) &gm_PlayerCount & 0xff);
		city = d3_SpawnCityMapMarker(hdr + 5);
		cities[i] = city;
		if (city != 0) {
			char keybuf[0x100];
			sprintf(keybuf, str_STADTAUSWAHL_s_INFO_0, hdr + 5);
			_strupr(keybuf);
			idx = txt_FindEntryIndex(keybuf);
			if (idx != -1) {
				strcpy(langName, txt_TextEntries[idx]);
			}
			else {
				strcpy(langName, hdr + 5);
			}
			sprintf(namebuf, str_stadt_s, hdr + 5);
			strcpy(city, namebuf);
			RegisterStatusText(namebuf, langName, 0);
		}
	}
	city = cities[4];
	sel = city;
	if (city != 0) {
		float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		float dir[3] = {0.0f, 0.0f, 0.0f};
		pos[0] = *(float*) (city + 0x4c);
		pos[1] = *(float*) (city + 0x50);
		pos[2] = *(float*) (city + 0x54);
		obj = d3_CreateSceneModelObject(0, pos, dir, (char*) CITY_HIGHLIGHT_MODEL);
		obj[0x215] = obj[0x215] | 1;
		obj[0x216] = (obj[0x216] & 0xfd) | 1;
		d3_ApplyObjectAnimation(obj, (char*) CITY_HIGHLIGHT_ANIMATION, 1);
	}
	d3_SetObjectVisible(city, 0);
	main_LoopFlags = 0x12d6;
	cut_EventLoopFlags = 0x12d6;
	cut_WaitForScript(cut_PlayEventScript((char*) CITY_LEAVE_SCRIPT));
	win1 = d2_LoadForm(0, 0, (char*) CITY_MAIN_FORM);
	d2_CenterForm(win1, 3);
	d2_PositionFormWindows(win1, 1);
	d2_SetForm(win1, 0);
	io_AppendText((char*) (0x1abb));
	d3_SetViewport(
		(float) d2_ViewportWidth,
		(float) d2_ScreenHeight,
		0.0f,
		0.0f,
		d3_ViewportZNear,
		d3_ViewportZFar,
		d3_ProjectionDist,
		d2_ViewportWidth,
		d2_ScreenHeight
	);
	win2 = d2_LoadForm(0, 0, (char*) CITY_INFO_FORM);
	d2_CenterForm(win2, 3);
	d2_PositionFormWindows(win2, 1);
	d2_SetForm(win2, 2);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, tmp_ids, 2, g_14b5e50, g_14b5e54);
	ok_id = tmp_ids[0];
	info_id = tmp_ids[1];
	while (main_RunFrameLoop((void*) d2_RunChooseCityDialog, 0x10d6) != 0) {
		sv_ClickedObjekt = 0;
		image = d3_FindSceneObjectAtScreenPoint((float) io_ActiveCursorX, (float) io_ActiveCursorY, 0x60, 1);
		d2_HoveredSceneObject = image;
		if (io_LeftButtonClicked != 0) {
			sv_ClickedObjekt = image;
		}
		else if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (sv_ClickedObjekt != 0 && strncmp(sv_ClickedObjekt, (char*) CITY_OBJECT_PREFIX, 6) == 0) {
			sel = sv_ClickedObjekt;
		}
		if (sel != prev) {
			float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			float dir[3] = {0.0f, 0.0f, 0.0f};
			d2_SetForm(win2, 1);
			io_AppendText((char*) (CITY_CLEAR_TEXT));
			pos[0] = pos[0] + *(float*) (sel + 0x4c);
			pos[1] = pos[1] + *(float*) (sel + 0x50);
			pos[2] = pos[2] + *(float*) (sel + 0x54);
			d3_AnimateObjectTransform(obj, pos, dir, 0x28, 0x20);
			for (i = 0; i < count; i++) {
				if (sel == cities[i]) {
					if (cities[i] != 0) {
						char keybuf[0x100];
						strcpy(d2_SelectedPlayerName, sel + 6);
						sprintf(keybuf, (char*) CITY_INFO_KEY_FORMAT, d2_SelectedPlayerName);
						_strupr(keybuf);
						idx = txt_FindEntryIndex(keybuf);
						if (idx != -1) {
							d2_SetForm(win2, 1);
							io_AppendText((char*) (idx));
							io_AppendText(str_dollar_A);
							io_AppendText((char*) (idx + 1));
						}
						d3_SetObjectVisible(sel, 0);
						highlight = values[i];
					}
				}
				else if (cities[i] != 0) {
					d3_SetObjectVisible(cities[i], 1);
				}
			}
			prev = sel;
		}
		if (d2_DialogButtonAction == CITY_ACCEPT_ACTION) {
			if (d2_CurrentElementId == info_id) {
				d2_SetFormVisibility(win2, 0);
				d2_SetFormVisibility(win1, 0);
				d2_RunChooseOpponentsDialog(highlight);
				d2_SetFormVisibility(win2, 1);
				d2_SetFormVisibility(win1, 1);
				if (d2_DialogButtonAction != CITY_ACCEPT_ACTION) {
					goto not_checked;
				}
			}
			if (d2_CurrentElementId == ok_id) {
				goto accepted;
			}
		}
	not_checked:
		if (io_LastKeyScancode != 0x1c) {
			continue;
		}
	accepted:
		d2_SetFormVisibility(win2, 0);
		d2_SetFormVisibility(win1, 0);
		if (network != 0) {
			d2_DialogCloseRequested = 1;
			result = 1;
		}
		else {
			if (d2_RunChooseIntroMenu() != 0 && d2_RunChooseHistoryDialog() != 0) {
				d2_DialogCloseRequested = 1;
				result = 1;
				d2_SetFormVisibility(win2, 1);
			}
			d2_SetFormVisibility(win2, 1);
			d2_SetFormVisibility(win1, 1);
		}
	}
	if (win2 != -1) {
		d2_DestroyForm(win2);
	}
	if (win1 != -1) {
		d2_DestroyForm(win1);
	}
	if (obj != 0) {
		d3_ClearSlotAnimation(obj, (char*) CITY_ANIMATION_SLOT);
		d3_DestroyObject(obj);
	}
	for (i = 0; i < count; i++) {
		if (cities[i] != 0) {
			d3_DestroyObject(cities[i]);
		}
	}
	return result;
}
#endif
