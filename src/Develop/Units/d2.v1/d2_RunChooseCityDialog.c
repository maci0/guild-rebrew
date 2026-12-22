#if defined(REBREW_GOLD)
#include <string.h>

typedef struct {
	char unknown00[9];
	char name[0x100];
	char path[0x107];
} CITY_MAP_FILE_SLOT;

extern char *g_fc2dec;
extern int g_6333fc;
extern int g_6248a4;
extern char *g_143a1c0[];
extern char g_75dec0[];
extern int g_760638;
extern int g_60d340;
extern short g_fb9070;
extern short g_fb9072;
extern int g_fc2564;
extern int g_fe73b4;
extern int g_fc5348;
extern int g_144acf0;
extern int g_144acf4;
extern int g_6ed938;
extern short g_1467380;
extern short g_1467382;
extern int g_146738c;
extern char *g_6f22e8;
extern char *g_6f22e4;
extern int g_14673a0;
extern unsigned char g_1468410;
extern int g_6f22a0;
extern int g_f8a668;
extern int g_5fe710;

void d3_ClearSceneObjectCache(void);
void d2_ClearStatusTextSlots(void);
void d3_SelectSceneContext(int, int);
void d3_SetNodePosition(char *, char *);
void d3_SetObjectRotation(char *, char *);
void d3_BlendSceneLightingPreset(int, int, float, int);
int vfs_ListFilesByExtension(char *, char *, void *);
int vfs_Tfopen(char *, char *, int);
int ls_LoadSavegameHeader(int, char *);
void CloseVfsStream(int);
char *d3_SpawnCityMarkerObject(char *);
int sprintf(char *, char *, ...);
char *_strupr(char *);
int txt_FindEntryIndex(char *);
void RegisterStatusText(char *, char *, int);
char *d3_CreateSceneModelObject(int, float *, float *, char *);
void d3_UpdateObjectLighting(char *);
void d3_ApplyObjectAnimation(char *, char *, int);
int d3_SetObjectVisible(char *, int);
int cut_PlayEventScript(char *);
void cut_WaitForScript(int);
int d2_LoadForm(int, int, char *);
void fcn_00475840(int, int);
void d2_PositionFormWindows(int, int);
int d2_SetForm(int, int);
int io_AppendText(int);
void d3_SetViewport(float, float, int, int, int, int, int, int, int);
void d2_CreateButtonRow(int, int, int *, int, int, int);
int main_RunFrameLoop(void *, int);
char *d3_FindSceneObjectAtScreenPoint(float, float, int, int);
int strncmp(char *, char *, int);
void d3_AnimateObjectTransform(char *, float *, float *, int, int);
void d2_SetFormVisibility(int, int);
void d2_RunChooseOpponentsDialog(int);
int d2_RunChooseIntroMenu(void);
int d2_RunChooseHistoryDialog(void);
void d2_DestroyForm(int);
void d3_ClearSlotAnimation(char *, char *);
void d3_DestroyObject(char *);
/* ADDRESS: GOLD 0x00537490 */
int d2_RunChooseCityDialog(int unused, int network)
{
	char langName[0x40];
	char hdr[0xfc];
	char *cities[0x40];
	char namebuf[0x100];
	int values[0x40];
	CITY_MAP_FILE_SLOT names[0x40];
	char *obj;
	char *city;
	char *image;
	char *sel;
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
	d3_SetNodePosition(g_fc2dec, g_fc2dec + 0x5c);
	d3_SetObjectRotation(g_fc2dec, g_fc2dec + 0x90);
	d3_BlendSceneLightingPreset(0, 0, 1.0f, 0);
	if (network == 0) {
		count = vfs_ListFilesByExtension("gamedata/cities", ".CTY", names);
	}
	else {
		count = vfs_ListFilesByExtension("gamedata/cities", ".NET", names);
	}
	for (i = 0; i < count; i++) {
		h = vfs_Tfopen(names[i].path, "rb", g_6333fc);
		if (h == 0) {
			return 0;
		}
		if (ls_LoadSavegameHeader(h, hdr) == 0) {
			CloseVfsStream(h);
			return 0;
		}
		CloseVfsStream(h);
		values[i] = (signed char)hdr[0x30] - (g_6248a4 & 0xff);
		city = d3_SpawnCityMarkerObject(hdr + 5);
		cities[i] = city;
		if (city != 0) {
			char keybuf[0x100];
			sprintf(keybuf, "_STADTAUSWAHL_%s_INFO+0", hdr + 5);
			_strupr(keybuf);
			idx = txt_FindEntryIndex(keybuf);
			if (idx != -1) {
				strcpy(langName, g_143a1c0[idx]);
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
		pos[0] = *(float *)(city + 0x4c);
		pos[1] = *(float *)(city + 0x50);
		pos[2] = *(float *)(city + 0x54);
		obj = d3_CreateSceneModelObject(0, pos, dir, "sp_STADTTURM");
		obj[0x211] |= 4;
		obj[0x212] = (obj[0x212] & 0xf7) | 4;
		d3_UpdateObjectLighting(obj);
		d3_ApplyObjectAnimation(obj, "sonstiges\\wimpel_STADTTURM.baf", 1);
	}
	d3_SetObjectVisible(city, 0);
	g_760638 = 0x12d6;
	g_60d340 = 0x12d6;
	cut_WaitForScript(cut_PlayEventScript("Startmenu/A_Stadtwahl.esc"));
	win1 = d2_LoadForm(0, 0, "Menu\\CHOOSECITY_HEADER");
	fcn_00475840(win1, 3);
	d2_PositionFormWindows(win1, 1);
	d2_SetForm(win1, 0);
	io_AppendText(0x1abb);
	d3_SetViewport((float)g_fb9072, (float)g_fb9070, 0, 0, g_fe73b4, g_fc2564, g_fc5348, g_fb9072, g_fb9070);
	win2 = d2_LoadForm(0, 0, "Menu\\CHOOSECITY");
	fcn_00475840(win2, 3);
	d2_PositionFormWindows(win2, 1);
	d2_SetForm(win2, 2);
	d2_CreateButtonRow(g_6ed938, 0, tmp_ids, 2, g_144acf0, g_144acf4);
	ok_id = tmp_ids[0];
	info_id = tmp_ids[1];
	while (main_RunFrameLoop((void *)d2_RunChooseCityDialog, 0x10d6) != 0) {
		g_6f22e4 = 0;
		image = d3_FindSceneObjectAtScreenPoint((float)g_1467380, (float)g_1467382, 0x60, 1);
		g_6f22e8 = image;
		if (g_146738c != 0) {
			g_6f22e4 = image;
		}
		else if (g_14673a0 != 0 || g_1468410 == 1) {
			g_6f22a0 = 1;
		}
		if (g_6f22e4 != 0 && strncmp(g_6f22e4, "stadt_", 6) == 0) {
			sel = g_6f22e4;
		}
		if (sel != (char *)prev) {
			float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			float dir[3] = {0.0f, 0.0f, 0.0f};
			d2_SetForm(win2, 1);
			io_AppendText((int)"$C");
			pos[0] = pos[0] + *(float *)(sel + 0x4c);
			pos[1] = pos[1] + *(float *)(sel + 0x50);
			pos[2] = pos[2] + *(float *)(sel + 0x54);
			d3_AnimateObjectTransform(obj, pos, dir, 0x28, 0x20);
			for (i = 0; i < count; i++) {
				if (sel == cities[i]) {
					if (cities[i] != 0) {
						char keybuf[0x100];
						strcpy(g_75dec0, sel + 6);
						sprintf(keybuf, "_STADTAUSWAHL_%s_BESCHR+0", g_75dec0);
						_strupr(keybuf);
						idx = txt_FindEntryIndex(keybuf);
						if (idx != -1) {
							d2_SetForm(win2, 1);
							io_AppendText(idx);
							io_AppendText((int)"$A");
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
			prev = (int)sel;
		}
		if (g_f8a668 == 0) {
			if (g_5fe710 == info_id) {
				d2_SetFormVisibility(win2, 0);
				d2_SetFormVisibility(win1, 0);
				d2_RunChooseOpponentsDialog(highlight);
				d2_SetFormVisibility(win2, 1);
				d2_SetFormVisibility(win1, 1);
				if (g_f8a668 != 0) {
					goto not_checked;
				}
			}
			if (g_5fe710 == ok_id) {
				goto accepted;
			}
		}
not_checked:
		if (g_1468410 != 0x1c) {
			continue;
		}
accepted:
		d2_SetFormVisibility(win2, 0);
		d2_SetFormVisibility(win1, 0);
		if (network != 0) {
			g_6f22a0 = 1;
			result = 1;
		}
		else {
			if (d2_RunChooseIntroMenu() != 0 && d2_RunChooseHistoryDialog() != 0) {
				g_6f22a0 = 1;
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
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
extern int d3_ProjectionDist;
extern int d3_ViewportZFar;
extern int d3_ViewportZNear;
extern char io_LastKeyScancode;
extern unsigned char gm_PlayerCount;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char str_STADTAUSWAHL_s_INFO_0[24];
extern char str_dollar_A[3];
extern char str_rb[3];
extern char str_stadt_s[9];
extern char* sv_ClickedObjekt;
#include "Develop/Units/vfs/txt_text_entries.h"
/* Absolute-address store: it may alias d2_DialogButtonAction, so the dialog loop
 * reloads that global as native does instead of caching it in a register.
 * Gold keeps the symbol, where the absolute store lowers the match. */
#if defined(REBREW_GOLDDETL)
#define d2_DialogCloseRequested (*(int*) 0x0071d770)
#elif !defined(REBREW_GOLD)
#define d2_DialogCloseRequested (*(int*) 0x00774654)
#endif

extern int vfs_RootDir;
extern int g_14b5e50;
extern int g_14b5e54;

void d3_ClearSceneObjectCache(void);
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
#if defined(REBREW_GOLD)
#define ADDR_6A41B8 ".CTY"
#define ADDR_6A41B0 ".NET"
#else
extern char str_CTY[5];
extern char str_NET[5];
#define ADDR_6A41B8 ((int) str_CTY)
#define ADDR_6A41B0 ((int) str_NET)
#endif
#if defined(REBREW_GOLD)
#define d3_BlendSceneLightingPreset ((void (*)(int, int, float, int)) 0x449de0)
#define ls_LoadSavegameHeader ((int (*)(void*, char*)) 0x51cf10)
#define d3_SpawnCityMapMarker ((char* (*)(char*) ) 0x59a3a0)
#define d3_CreateSceneModelObject ((char* (*)(int, void*, void*, char*) ) 0x446e10)
#define d3_ApplyObjectAnimation ((void (*)(char*, char*, int)) 0x411960)
#define cut_PlayEventScript ((int (*)(char*)) 0x4e2bf0)
#define d2_CenterForm ((void (*)(int, int)) 0x475840)
#define d3_SetViewport ((void (*)(float, float, float, float, int, int, int, int, int)) 0x43b950)
#define d2_ScreenHeight (*(short*) 0xfb9070)
#define d2_ViewportWidth (*(short*) 0xfb9072)
#define g_14b5e50 (*(int*) 0x144acf0)
#define g_14b5e54 (*(int*) 0x144acf4)
extern char str_sp_STADTTURM[];
#define CITY_HIGHLIGHT_MODEL ((int) str_sp_STADTTURM)
#define CITY_CLEAR_TEXT ((int) str_dollar_C)
#define CITY_ACCEPT_ACTION 0
#define CITY_HIGHLIGHT_ANIMATION "sonstiges\\wimpel_STADTTURM.baf"
#define CITY_LEAVE_SCRIPT "Startmenu/A_Stadtwahl.esc"
#define CITY_MAIN_FORM "Menu\\CHOOSECITY_HEADER"
#define CITY_INFO_FORM "Menu\\CHOOSECITY"
#define CITY_OBJECT_PREFIX "stadt_"
#define CITY_INFO_KEY_FORMAT "_STADTAUSWAHL_%s_BESCHR+0"
#define CITY_ANIMATION_SLOT "wimpel_STADTTURM"
#else
extern char str_sp_STADTTURM[];
extern char str_sonstiges_wimpel_STADTTURM_baf[];
extern char str_Startmenu_A_Stadtwahl_esc[];
extern char str_Menu_CHOOSECITY_HEADER[];
extern char str_Menu_CHOOSECITY[];
extern char str_stadt[];
extern char str_STADTAUSWAHL_s_BESCHR_0[];
extern char str_wimpel_STADTTURM[];
#define CITY_ACCEPT_ACTION 2
#define CITY_HIGHLIGHT_MODEL ((int) str_sp_STADTTURM)
#define CITY_HIGHLIGHT_ANIMATION ((int) str_sonstiges_wimpel_STADTTURM_baf)
#define CITY_LEAVE_SCRIPT ((int) str_Startmenu_A_Stadtwahl_esc)
#define CITY_MAIN_FORM ((int) str_Menu_CHOOSECITY_HEADER)
#define CITY_INFO_FORM ((int) str_Menu_CHOOSECITY)
#define CITY_OBJECT_PREFIX ((int) str_stadt)
#define CITY_CLEAR_TEXT ((int) str_dollar_C)
#define CITY_INFO_KEY_FORMAT ((int) str_STADTAUSWAHL_s_BESCHR_0)
#define CITY_ANIMATION_SLOT ((int) str_wimpel_STADTTURM)
#endif
extern void d3_UpdateObjectLighting();
int d2_RunChooseCityDialog(int unused, int network)
{
	struct {
		char langName[0x40];
		char hdr[0xfc];
		char keybuf[0x100];
		char* cities[0x40];
		char namebuf[0x100];
		int values[0x40];
		CITY_MAP_FILE_SLOT names[0x40];
	} data;
	float pos[4];
	float dir[3];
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
	int highlight;
	int prev;
	int one;
	int zero;
	CITY_MAP_FILE_SLOT* slot;

	result = 0;
	obj = 0;
	prev = 0;
	highlight = -1;
	slot = data.names;
	one = 0;
	zero = 0;
	d3_ClearSceneObjectCache();
	d2_ClearStatusTextSlots();
	d3_SelectSceneContext(zero, zero);
	d3_SetNodePosition(d3_ActiveCamera, (int*) (d3_ActiveCamera + 0x5c));
	d3_SetObjectRotation(d3_ActiveCamera, (int*) (d3_ActiveCamera + 0x90));
	d3_BlendSceneLightingPreset(zero, zero, 1.0f, zero);
	if (network == zero) {
		count = vfs_ListFilesByExtension(main_CitiesDataPath, (char*) ADDR_6A41B8, data.names);
	}
	else {
		count = vfs_ListFilesByExtension(main_CitiesDataPath, (char*) ADDR_6A41B0, data.names);
	}
	for (i = zero; i < count; i++) {
		h = vfs_Tfopen(slot->path, str_rb, vfs_RootDir);
		if (h == zero) {
			return zero;
		}
		if (ls_LoadSavegameHeader((void*) h, data.hdr) == zero) {
			CloseVfsStream(h);
			return zero;
		}
		CloseVfsStream(h);
		data.values[i] = (signed char) data.hdr[0x30] - (*(int*) &gm_PlayerCount & 0xff);
		city = d3_SpawnCityMapMarker(data.hdr + 5);
		data.cities[i] = city;
		if (city != zero) {
			sprintf(data.keybuf, str_STADTAUSWAHL_s_INFO_0, data.hdr + 5);
			_strupr(data.keybuf);
			idx = txt_FindEntryIndex(data.keybuf);
			if (idx != -1) {
				strcpy(data.langName, txt_TextEntries[idx]);
			}
			else {
				idx = zero;
				for (;;) {
					data.langName[idx] = data.hdr[idx + 5];
					idx++;
					if (data.langName[idx - 1] == zero) {
						break;
					}
				}
			}
			sprintf(data.namebuf, str_stadt_s, data.hdr + 5);
			strcpy(city, data.namebuf);
			RegisterStatusText(data.namebuf, data.langName, zero);
		}
		slot++;
	}
	city = data.cities[4];
	sel = city;
	if (city != zero) {
		pos[0] = *(float*) (city + 0x4c);
		pos[3] = 0.0f;
		pos[1] = *(float*) (city + 0x50);
		pos[2] = *(float*) (city + 0x54);
		dir[0] = 0.0f;
		dir[1] = 0.0f;
		dir[2] = 0.0f;
		obj = d3_CreateSceneModelObject(zero, pos, dir, (char*) CITY_HIGHLIGHT_MODEL);
#if defined(REBREW_GOLD)
		obj[0x211] |= 4;
		obj[0x212] = (obj[0x212] & 0xf7) | 4;
		((void (*)(char*)) d3_UpdateObjectLighting)(obj);
#else
		obj[0x215] = obj[0x215] | 1;
		one = 1;
		obj[0x216] = (obj[0x216] & 0xfd) | 1;
#endif
		d3_ApplyObjectAnimation(obj, (char*) CITY_HIGHLIGHT_ANIMATION, one);
	}
	else {
		one = 1;
	}
	d3_SetObjectVisible(city, zero);
	main_LoopFlags = 0x12d6;
	cut_EventLoopFlags = 0x12d6;
	cut_WaitForScript(cut_PlayEventScript((char*) CITY_LEAVE_SCRIPT));
	win1 = d2_LoadForm(0, 0, (char*) CITY_MAIN_FORM);
	d2_CenterForm(win1, 3);
	d2_PositionFormWindows(win1, one);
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
	d2_PositionFormWindows(win2, one);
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
			pos[0] = 0.0f;
			pos[1] = 0.0f;
			pos[2] = 0.0f;
			pos[3] = 0.0f;
			dir[0] = 0.0f;
			dir[1] = 0.0f;
			dir[2] = 0.0f;
			d2_SetForm(win2, 1);
			io_AppendText((char*) (CITY_CLEAR_TEXT));
			pos[0] = pos[0] + *(float*) (sel + 0x4c);
			pos[1] = pos[1] + *(float*) (sel + 0x50);
			pos[2] = pos[2] + *(float*) (sel + 0x54);
			d3_AnimateObjectTransform(obj, pos, dir, 0x28, 0x20);
			for (h = zero; h < count; h++) {
				i = h;
				if (sel == data.cities[i]) {
					if (data.cities[i] != zero) {
						strcpy(d2_SelectedPlayerName, sel + 6);
						sprintf(data.keybuf, (char*) CITY_INFO_KEY_FORMAT, d2_SelectedPlayerName);
						_strupr(data.keybuf);
						idx = txt_FindEntryIndex(data.keybuf);
						if (idx != -1) {
							d2_SetForm(win2, 1);
							io_AppendText((char*) (idx));
							io_AppendText(str_dollar_A);
							io_AppendText((char*) (idx + 1));
						}
						d3_SetObjectVisible(sel, zero);
						highlight = data.values[i];
					}
				}
				else if (data.cities[i] != zero) {
					d3_SetObjectVisible(data.cities[i], 1);
				}
			}
			prev = sel;
		}
		if (d2_DialogButtonAction == CITY_ACCEPT_ACTION) {
			if (d2_CurrentElementId == info_id) {
				d2_SetFormVisibility(win2, 0);
				d2_SetFormVisibility(win1, 0);
				d2_RunChooseOpponentsDialog(highlight);
				d2_SetFormVisibility(win2, one);
				d2_SetFormVisibility(win1, one);
				if (d2_DialogButtonAction != CITY_ACCEPT_ACTION) {
					goto not_checked;
				}
			}
			if (ok_id == d2_CurrentElementId) {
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
				d2_SetFormVisibility(win2, one);
			}
			d2_SetFormVisibility(win2, one);
			d2_SetFormVisibility(win1, one);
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
		if (data.cities[i] != 0) {
			d3_DestroyObject(data.cities[i]);
		}
	}
	return result;
}
#if !defined(REBREW_GOLD)
#undef d2_DialogCloseRequested
#endif
#else
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
extern int d3_ProjectionDist;
extern int d3_ViewportZFar;
extern int d3_ViewportZNear;
extern char io_LastKeyScancode;
extern unsigned char gm_PlayerCount;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char str_STADTAUSWAHL_s_INFO_0[24];
extern char str_dollar_A[3];
extern char str_rb[3];
extern char str_stadt_s[9];
extern char* sv_ClickedObjekt;
#include "Develop/Units/vfs/txt_text_entries.h"
/* Absolute-address store: it may alias d2_DialogButtonAction, so the dialog loop
 * reloads that global as native does instead of caching it in a register.
 * Gold keeps the symbol, where the absolute store lowers the match. */
#if defined(REBREW_GOLDDETL)
#define d2_DialogCloseRequested (*(int*) 0x0071d770)
#elif !defined(REBREW_GOLD)
#define d2_DialogCloseRequested (*(int*) 0x00774654)
#endif

extern int vfs_RootDir;
extern int g_14b5e50;
extern int g_14b5e54;

void d3_ClearSceneObjectCache(void);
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
#if defined(REBREW_GOLD)
#define ADDR_6A41B8 ".CTY"
#define ADDR_6A41B0 ".NET"
#else
extern char str_CTY[5];
extern char str_NET[5];
#define ADDR_6A41B8 ((int) str_CTY)
#define ADDR_6A41B0 ((int) str_NET)
#endif
#if defined(REBREW_GOLD)
#define d3_BlendSceneLightingPreset ((void (*)(int, int, float, int)) 0x449de0)
#define ls_LoadSavegameHeader ((int (*)(void*, char*)) 0x51cf10)
#define d3_SpawnCityMapMarker ((char* (*)(char*) ) 0x59a3a0)
#define d3_CreateSceneModelObject ((char* (*)(int, void*, void*, char*) ) 0x446e10)
#define d3_ApplyObjectAnimation ((void (*)(char*, char*, int)) 0x411960)
#define cut_PlayEventScript ((int (*)(char*)) 0x4e2bf0)
#define d2_CenterForm ((void (*)(int, int)) 0x475840)
#define d3_SetViewport ((void (*)(float, float, float, float, int, int, int, int, int)) 0x43b950)
#define d2_ScreenHeight (*(short*) 0xfb9070)
#define d2_ViewportWidth (*(short*) 0xfb9072)
#define g_14b5e50 (*(int*) 0x144acf0)
#define g_14b5e54 (*(int*) 0x144acf4)
extern char str_sp_STADTTURM[];
#define CITY_HIGHLIGHT_MODEL ((int) str_sp_STADTTURM)
#define CITY_CLEAR_TEXT ((int) str_dollar_C)
#define CITY_ACCEPT_ACTION 0
#define CITY_HIGHLIGHT_ANIMATION "sonstiges\\wimpel_STADTTURM.baf"
#define CITY_LEAVE_SCRIPT "Startmenu/A_Stadtwahl.esc"
#define CITY_MAIN_FORM "Menu\\CHOOSECITY_HEADER"
#define CITY_INFO_FORM "Menu\\CHOOSECITY"
#define CITY_OBJECT_PREFIX "stadt_"
#define CITY_INFO_KEY_FORMAT "_STADTAUSWAHL_%s_BESCHR+0"
#define CITY_ANIMATION_SLOT "wimpel_STADTTURM"
#else
extern char str_sp_STADTTURM[];
extern char str_sonstiges_wimpel_STADTTURM_baf[];
extern char str_Startmenu_A_Stadtwahl_esc[];
extern char str_Menu_CHOOSECITY_HEADER[];
extern char str_Menu_CHOOSECITY[];
extern char str_stadt[];
extern char str_STADTAUSWAHL_s_BESCHR_0[];
extern char str_wimpel_STADTTURM[];
#define CITY_ACCEPT_ACTION 2
#define CITY_HIGHLIGHT_MODEL ((int) str_sp_STADTTURM)
#define CITY_HIGHLIGHT_ANIMATION ((int) str_sonstiges_wimpel_STADTTURM_baf)
#define CITY_LEAVE_SCRIPT ((int) str_Startmenu_A_Stadtwahl_esc)
#define CITY_MAIN_FORM ((int) str_Menu_CHOOSECITY_HEADER)
#define CITY_INFO_FORM ((int) str_Menu_CHOOSECITY)
#define CITY_OBJECT_PREFIX ((int) str_stadt)
#define CITY_CLEAR_TEXT ((int) str_dollar_C)
#define CITY_INFO_KEY_FORMAT ((int) str_STADTAUSWAHL_s_BESCHR_0)
#define CITY_ANIMATION_SLOT ((int) str_wimpel_STADTTURM)
#endif
int d2_RunChooseCityDialog(int unused, int network)
{
	struct {
		char langName[0x40];
		char hdr[0xfc];
		char keybuf[0x100];
		char* cities[0x40];
		char namebuf[0x100];
		int values[0x40];
		CITY_MAP_FILE_SLOT names[0x40];
	} data;
	float pos[4];
	float dir[3];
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
	int highlight;
	int prev;
	int one;
	int zero;
	CITY_MAP_FILE_SLOT* slot;

	result = 0;
	obj = 0;
	prev = 0;
	highlight = -1;
	slot = data.names;
	one = 0;
	zero = 0;
	d3_ClearSceneObjectCache();
	d2_ClearStatusTextSlots();
	d3_SelectSceneContext(zero, zero);
	d3_SetNodePosition(d3_ActiveCamera, (int*) (d3_ActiveCamera + 0x5c));
	d3_SetObjectRotation(d3_ActiveCamera, (int*) (d3_ActiveCamera + 0x90));
	d3_BlendSceneLightingPreset(zero, zero, 1.0f, zero);
	if (network == zero) {
		count = vfs_ListFilesByExtension(main_CitiesDataPath, (char*) ADDR_6A41B8, data.names);
	}
	else {
		count = vfs_ListFilesByExtension(main_CitiesDataPath, (char*) ADDR_6A41B0, data.names);
	}
	for (i = zero; i < count; i++) {
		h = vfs_Tfopen(slot->path, str_rb, vfs_RootDir);
		if (h == zero) {
			return zero;
		}
		if (ls_LoadSavegameHeader((void*) h, data.hdr) == zero) {
			CloseVfsStream(h);
			return zero;
		}
		CloseVfsStream(h);
		data.values[i] = (signed char) data.hdr[0x30] - (*(int*) &gm_PlayerCount & 0xff);
		city = d3_SpawnCityMapMarker(data.hdr + 5);
		data.cities[i] = city;
		if (city != zero) {
			sprintf(data.keybuf, str_STADTAUSWAHL_s_INFO_0, data.hdr + 5);
			_strupr(data.keybuf);
			idx = txt_FindEntryIndex(data.keybuf);
			if (idx != -1) {
				strcpy(data.langName, txt_TextEntries[idx]);
			}
			else {
				idx = zero;
				for (;;) {
					data.langName[idx] = data.hdr[idx + 5];
					idx++;
					if (data.langName[idx - 1] == zero) {
						break;
					}
				}
			}
			sprintf(data.namebuf, str_stadt_s, data.hdr + 5);
			strcpy(city, data.namebuf);
			RegisterStatusText(data.namebuf, data.langName, zero);
		}
		slot++;
	}
	city = data.cities[4];
	sel = city;
	if (city != zero) {
		pos[0] = *(float*) (city + 0x4c);
		pos[2] = *(float*) (city + 0x54);
		pos[1] = *(float*) (city + 0x50);
		pos[3] = 0.0f;
		dir[0] = 0.0f;
		dir[1] = 0.0f;
		dir[2] = 0.0f;
		obj = d3_CreateSceneModelObject(zero, pos, dir, (char*) CITY_HIGHLIGHT_MODEL);
#if defined(REBREW_GOLD)
		obj[0x211] |= 4;
		obj[0x212] = (obj[0x212] & 0xf7) | 4;
		((void (*)(char*)) 0x453270)(obj);
#else
		obj[0x215] = obj[0x215] | 1;
		one = 1;
		obj[0x216] = (obj[0x216] & 0xfd) | 1;
#endif
		d3_ApplyObjectAnimation(obj, (char*) CITY_HIGHLIGHT_ANIMATION, one);
	}
	else {
		one = 1;
	}
	d3_SetObjectVisible(city, zero);
	main_LoopFlags = 0x12d6;
	cut_EventLoopFlags = 0x12d6;
	cut_WaitForScript(cut_PlayEventScript((char*) CITY_LEAVE_SCRIPT));
	win1 = d2_LoadForm(0, 0, (char*) CITY_MAIN_FORM);
	d2_CenterForm(win1, 3);
	d2_PositionFormWindows(win1, one);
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
	d2_PositionFormWindows(win2, one);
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
			pos[0] = 0.0f;
			pos[1] = 0.0f;
			pos[2] = 0.0f;
			pos[3] = 0.0f;
			dir[0] = 0.0f;
			dir[1] = 0.0f;
			dir[2] = 0.0f;
			d2_SetForm(win2, 1);
			io_AppendText((char*) (CITY_CLEAR_TEXT));
			pos[0] = pos[0] + *(float*) (sel + 0x4c);
			pos[1] = pos[1] + *(float*) (sel + 0x50);
			pos[2] = pos[2] + *(float*) (sel + 0x54);
			d3_AnimateObjectTransform(obj, pos, dir, 0x28, 0x20);
			for (h = zero; h < count; h++) {
				i = h;
				if (sel == data.cities[i]) {
					if (data.cities[i] != zero) {
						strcpy(d2_SelectedPlayerName, sel + 6);
						sprintf(data.keybuf, (char*) CITY_INFO_KEY_FORMAT, d2_SelectedPlayerName);
						_strupr(data.keybuf);
						idx = txt_FindEntryIndex(data.keybuf);
						if (idx != -1) {
							d2_SetForm(win2, 1);
							io_AppendText((char*) (idx));
							io_AppendText(str_dollar_A);
							io_AppendText((char*) (idx + 1));
						}
						d3_SetObjectVisible(sel, zero);
						highlight = data.values[i];
					}
				}
				else if (data.cities[i] != zero) {
					d3_SetObjectVisible(data.cities[i], 1);
				}
			}
			prev = sel;
		}
		if (d2_DialogButtonAction == CITY_ACCEPT_ACTION) {
			if (d2_CurrentElementId == info_id) {
				d2_SetFormVisibility(win2, 0);
				d2_SetFormVisibility(win1, 0);
				d2_RunChooseOpponentsDialog(highlight);
				d2_SetFormVisibility(win2, one);
				d2_SetFormVisibility(win1, one);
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
				d2_SetFormVisibility(win2, one);
			}
			d2_SetFormVisibility(win2, one);
			d2_SetFormVisibility(win1, one);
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
		if (data.cities[i] != 0) {
			d3_DestroyObject(data.cities[i]);
		}
	}
	return result;
}
#if !defined(REBREW_GOLD)
#undef d2_DialogCloseRequested
#endif
#else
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
int d2_InitScreenControls(int, char*);
int ls_LoadSavegameHeader(int, char*);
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
#if defined(REBREW_GOLD)
#define ADDR_6A41B8 0x62526c
#define ADDR_6A41B0 0x625264
#else
#if defined(REBREW_GOLDDETL) /* German twin GOLDDE 0x525880: addresses read from its body (D18) */
#define ADDR_6A41B8 0x64e50c
#define ADDR_6A41B0 0x64e504
#else
#define ADDR_6A41B8 0x6a41b8
#define ADDR_6A41B0 0x6a41b0
#endif
#endif
#if defined(REBREW_GOLD)
#define d2_ClearStatusTextSlots ((void (*)(void)) 0x52e1c0)
#define d3_BlendSceneLightingPreset ((void (*)(int, int, float, int)) 0x449de0)
#define d2_InitScreenControls ((int (*)(int, char*)) 0x51cf10)
#define d3_SpawnCityMapMarker ((char* (*)(char*) ) 0x59a3a0)
#define d3_CreateSceneModelObject ((char* (*)(int, void*, void*, char*) ) 0x446e10)
#define d3_ApplyObjectAnimation ((void (*)(char*, char*, int)) 0x411960)
#define cut_PlayEventScript ((int (*)(char*)) 0x4e2bf0)
#define d2_CenterForm ((void (*)(int, int)) 0x475840)
#define d3_SetViewport ((void (*)(float, float, float, float, int, int, int, int, int)) 0x43b950)
void d2_DestroyForm(int);
#define d3_ActiveCamera (*(char**) 0xfc2dec)
#define d2_ScreenHeight (*(short*) 0xfb9070)
#define d2_ViewportWidth (*(short*) 0xfb9072)
#define d3_ProjectionDist (*(int*) 0xfc5348)
#define d3_ViewportZFar (*(int*) 0xfc2564)
#define d3_ViewportZNear (*(int*) 0xfe73b4)
#define io_ActiveCursorX (*(short*) 0x1467380)
#define io_ActiveCursorY (*(short*) 0x1467382)
#define io_LeftButtonClicked (*(int*) 0x146738c)
#define io_RightButtonReleased (*(int*) 0x14673a0)
#define io_LastKeyScancode (*(char*) 0x1468410)
#define d2_DialogCloseRequested (*(int*) 0x6f22a0)
#define d2_DialogButtonAction (*(int*) 0xf8a668)
#define d2_CurrentElementId (*(int*) 0x5fe710)
#define sv_ClickedObjekt (*(char**) 0x6f22e4)
#define d2_HoveredSceneObject (*(char**) 0x6f22e8)
#define main_LoopFlags (*(int*) 0x760638)
#define cut_EventLoopFlags (*(int*) 0x60d340)
#define gm_PlayerCount (*(unsigned char*) 0x6248a4)
#define vfs_RootDir (*(int*) 0x6333fc)
#define g_14b5e50 (*(int*) 0x144acf0)
#define g_14b5e54 (*(int*) 0x144acf4)
#define d2_CurrentWindowId (*(int*) 0x6ed938)
#define d2_SelectedPlayerName ((char*) 0x75dec0)
#define CITY_ACCEPT_ACTION 0
#define CITY_HIGHLIGHT_MODEL 0x625174
#define CITY_HIGHLIGHT_ANIMATION 0x625154
#define CITY_LEAVE_SCRIPT 0x625110
#define CITY_MAIN_FORM 0x624efc
#define CITY_INFO_FORM 0x625248
#define CITY_OBJECT_PREFIX 0x625240
#define CITY_CLEAR_TEXT 0x602548
#define CITY_INFO_KEY_FORMAT 0x625224
#define CITY_ANIMATION_SLOT 0x625210
#else
#define CITY_ACCEPT_ACTION 2
#define CITY_HIGHLIGHT_MODEL 0x6a40a0
#define CITY_HIGHLIGHT_ANIMATION 0x6a4080
#define CITY_LEAVE_SCRIPT 0x6a4024
#define CITY_MAIN_FORM 0x6a3dd4
#define CITY_INFO_FORM 0x6a4194
#define CITY_OBJECT_PREFIX 0x6a418c
#define CITY_CLEAR_TEXT 0x6811b0
#define CITY_INFO_KEY_FORMAT 0x6a4170
#define CITY_ANIMATION_SLOT 0x6a415c
#endif
/* ADDRESS: GOLDTL 0x0053ed60 */
/* ADDRESS: GOLDDETL 0x00525880 */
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
		if (ls_LoadSavegameHeader(h, hdr) == 0) {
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
#if defined(REBREW_GOLD)
		obj[0x211] |= 4;
		obj[0x212] = (obj[0x212] & 0xf7) | 4;
		((void (*)(char*)) 0x453270)(obj);
#else
		obj[0x215] = obj[0x215] | 1;
		obj[0x216] = (obj[0x216] & 0xfd) | 1;
#endif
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
#endif
#endif
