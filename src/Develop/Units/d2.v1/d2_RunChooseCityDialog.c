#include <string.h>
extern char* d3_ActiveCamera;
extern int d2_ScreenHeight;
extern int g_1040494;
extern int d3_ProjectionDist;
extern int d3_ViewportZFar;
extern int d3_ViewportZNear;
extern short io_ActiveCursorX;
extern short io_ActiveCursorY;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char io_LastKeyScancode;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char* sv_ClickedObjekt;
extern char* d2_HoveredSceneObject;
extern int d2_DialogButtonAction;
extern char* txt_TextEntries[];
extern int main_LoopFlags;
extern unsigned char gm_PlayerCount;
extern int vfs_RootDir;
extern int g_14b5e50;
extern int g_14b5e54;
extern int d2_CurrentWindowId;

void __cdecl d3_ClearSceneObjectCache(void);
void __cdecl d2_ClearStatusTextSlots(void);
void __cdecl d3_SelectSceneContext(int, int);
void __cdecl d3_SetNodePosition(char*, int*);
void __cdecl d3_SetObjectRotation(char*, int*);
void __cdecl d3_BlendSceneLightingPreset(int, int, float, int);
int __cdecl sprintf(char*, const char*, ...);
char* __cdecl strcpy(char*, const char*);
typedef struct { char unknown00[9]; char name[0x100]; char path[0x107]; } CITY_MAP_FILE_SLOT;
int __cdecl vfs_ListFilesByExtension(char*, char*, CITY_MAP_FILE_SLOT*);
int __cdecl vfs_Tfopen(char*, char*, int);
int __cdecl d2_InitScreenControls(int, char*);
void __cdecl CloseVfsStream(int);
char* __cdecl d3_SpawnCityMapMarker(char*);
int __cdecl sprintf(char*, const char*, ...);
int __cdecl txt_FindEntryIndex(char*);
void __cdecl RegisterStatusText(char*, char*, int);
char* __cdecl d3_CreateSceneModelObject(int, void*, void*, char*);
void __cdecl d3_ApplyObjectAnimation(char*, char*, int);
char __cdecl d3_SetObjectVisible(char*, char);
int __cdecl cut_PlayEventScript(char*);
void __cdecl cut_WaitForScript(int);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterForm(int, int);
void __cdecl d2_PositionFormWindows(int, int);
int __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d3_SetViewport(float, float, float, float, int, int, int, int, int);
void __cdecl d2_CreateButtonRow(int, int, int*, int, ...);
int __cdecl main_RunFrameLoop(void*, int);
char* __cdecl d3_FindSceneObjectAtScreenPoint(float, float, int, int);
void __cdecl d2_RunChooseOpponentsDialog(int);
void __cdecl d2_SetFormVisibility(int, int);
int __cdecl d2_RunChooseIntroMenu(void);
int __cdecl d2_RunChooseHistoryDialog(void);
int __cdecl d3_ClearSlotAnimation(char*, char*);
void __cdecl d2_DestroyForm(int);
void __cdecl d3_DestroyObject(char*);
void __cdecl d3_AnimateObjectTransform(char*, float*, float*, int, int);

/* Local frame layout; the 0x8984-byte frame is mostly the city name table. */
#if defined(REBREW_GOLD)
#define ADDR_6A41B8 0x62526c
#define ADDR_6A41B0 0x625264
#define ADDR_6A3778 0x6248c0
#define ADDR_6750E8 0x5f1084
#define ADDR_6A22A8 0x62356c
#else
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x525880: addresses read from its body (D18) */
#define ADDR_6A41B8 0x64e50c
#define ADDR_6A41B0 0x64e504
#define ADDR_6A3778 0x64db48
#define ADDR_6750E8 0x620094
#define ADDR_6A22A8 0x64c7f4
#else
#define ADDR_6A41B8 0x6a41b8
#define ADDR_6A41B0 0x6a41b0
#define ADDR_6A3778 0x6a3778
#define ADDR_6750E8 0x6750e8
#define ADDR_6A22A8 0x6a22a8
#endif
#endif
#if defined(REBREW_GOLD)
#define d2_ClearStatusTextSlots ((void (__cdecl*)(void))0x52e1c0)
#define d3_BlendSceneLightingPreset ((void (__cdecl*)(int,int,float,int))0x449de0)
#define d2_InitScreenControls ((int (__cdecl*)(int,char*))0x51cf10)
#define d3_SpawnCityMapMarker ((char* (__cdecl*)(char*))0x59a3a0)
#define d3_CreateSceneModelObject ((char* (__cdecl*)(int,void*,void*,char*))0x446e10)
#define d3_ApplyObjectAnimation ((void (__cdecl*)(char*,char*,int))0x411960)
#define cut_PlayEventScript ((int (__cdecl*)(char*))0x4e2bf0)
#define d2_CenterForm ((void (__cdecl*)(int,int))0x475840)
#define d3_SetViewport ((void (__cdecl*)(float,float,float,float,int,int,int,int,int))0x43b950)
void __cdecl d2_FreeWindowSlot(int);
#define d2_DestroyForm d2_FreeWindowSlot
#define d3_ActiveCamera (*(char**)0xfc2dec)
#define d2_ScreenHeight (*(short*)0xfb9070)
#define g_1040494 (*(short*)0xfb9072)
#define d3_ProjectionDist (*(int*)0xfc5348)
#define d3_ViewportZFar (*(int*)0xfc2564)
#define d3_ViewportZNear (*(int*)0xfe73b4)
#define io_ActiveCursorX (*(short*)0x1467380)
#define io_ActiveCursorY (*(short*)0x1467382)
#define g_14ce8cc (*(int*)0x146738c)
#define io_RightButtonReleased (*(int*)0x14673a0)
#define io_LastKeyScancode (*(char*)0x1468410)
#define d2_DialogCloseRequested (*(int*)0x6f22a0)
#define d2_DialogButtonAction (*(int*)0xf8a668)
#define d2_CurrentElementId (*(int*)0x5fe710)
#define sv_ClickedObjekt (*(char**)0x6f22e4)
#define d2_HoveredSceneObject (*(char**)0x6f22e8)
#define txt_TextEntries ((char**)0x143a1c0)
#define main_LoopFlags (*(int*)0x760638)
#define cut_EventLoopFlags (*(int*)0x60d340)
#define gm_PlayerCount (*(unsigned char*)0x6248a4)
#define vfs_RootDir (*(int*)0x6333fc)
#define g_14b5e50 (*(int*)0x144acf0)
#define g_14b5e54 (*(int*)0x144acf4)
#define d2_CurrentWindowId (*(int*)0x6ed938)
#define g_7e1d00 ((char*)0x75dec0)
#define CITY_ACCEPT_ACTION 0
#define CITY_OBJECT_NAME_FORMAT 0x625258
#define CITY_HIGHLIGHT_MODEL 0x625174
#define CITY_HIGHLIGHT_ANIMATION 0x625154
#define CITY_LEAVE_SCRIPT 0x625110
#define CITY_MAIN_FORM 0x624efc
#define CITY_INFO_FORM 0x625248
#define CITY_OBJECT_PREFIX 0x625240
#define CITY_CLEAR_TEXT 0x602548
#define CITY_INFO_KEY_FORMAT 0x625224
#define CITY_TEXT_SEPARATOR 0x60c6a0
#define CITY_ANIMATION_SLOT 0x625210
#else
#define CITY_ACCEPT_ACTION 2
#define CITY_OBJECT_NAME_FORMAT 0x6a41a4
#define CITY_HIGHLIGHT_MODEL 0x6a40a0
#define CITY_HIGHLIGHT_ANIMATION 0x6a4080
#define CITY_LEAVE_SCRIPT 0x6a4024
#define CITY_MAIN_FORM 0x6a3dd4
#define CITY_INFO_FORM 0x6a4194
#define CITY_OBJECT_PREFIX 0x6a418c
#define CITY_CLEAR_TEXT 0x6811b0
#define CITY_INFO_KEY_FORMAT 0x6a4170
#define CITY_TEXT_SEPARATOR 0x68b300
#define CITY_ANIMATION_SLOT 0x6a415c
#endif
/* ADDRESS: GOLDTL 0x0053ed60 */
/* ADDRESS: GOLDDE 0x00525880 */
int __cdecl d2_RunChooseCityDialog(int unused, int network)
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
		count = vfs_ListFilesByExtension((char*) ADDR_6A3778, (char*) ADDR_6A41B8, data.names);
	} else {
		count = vfs_ListFilesByExtension((char*) ADDR_6A3778, (char*) ADDR_6A41B0, data.names);
	}
	for (i = 0; i < count; i++) {
		h = vfs_Tfopen(data.names[i].path, (char*) ADDR_6750E8, vfs_RootDir);
		if (h == 0) {
			return 0;
		}
		if (d2_InitScreenControls(h, data.hdr) == 0) {
			CloseVfsStream(h);
			return 0;
		}
		CloseVfsStream(h);
		data.values[i] = (signed char) data.hdr[0x30] - (*(int*) &gm_PlayerCount & 0xff);
		city = d3_SpawnCityMapMarker(data.hdr + 5);
		data.cities[i] = city;
		if (city != 0) {
			sprintf(data.keybuf, (char*) ADDR_6A22A8, data.hdr + 5);
			_strupr(data.keybuf);
			idx = txt_FindEntryIndex(data.keybuf);
			if (idx != -1) {
				strcpy(data.langName, txt_TextEntries[idx]);
			} else {
				strcpy(data.langName, data.hdr + 5);
			}
			sprintf(data.namebuf, (char*) CITY_OBJECT_NAME_FORMAT, data.hdr + 5);
			strcpy(city, data.namebuf);
			RegisterStatusText(data.namebuf, data.langName, 0);
		}
	}
	city = (char*) data.cities[4];
	sel = city;
	if (city != 0) {
		pos[0] = *(float*) (city + 0x4c);
		pos[1] = *(float*) (city + 0x50);
		pos[2] = *(float*) (city + 0x54);
		pos[3] = 0.0f;
		dir[0] = 0.0f;
		dir[1] = 0.0f;
		dir[2] = 0.0f;
		obj = d3_CreateSceneModelObject(0, pos, dir, (char*) CITY_HIGHLIGHT_MODEL);
#if defined(REBREW_GOLD)
		*(char*) (obj + 0x211) |= 4;
		*(char*) (obj + 0x212) = (*(char*) (obj + 0x212) & 0xf7) | 4;
		((void (__cdecl*)(char*))0x453270)(obj);
#else
		*(char*) (obj + 0x215) = *(char*) (obj + 0x215) | 1;
		*(char*) (obj + 0x216) = (*(char*) (obj + 0x216) & 0xfd) | 1;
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
	d3_SetViewport((float) g_1040494, (float) d2_ScreenHeight, 0.0f, 0.0f, d3_ViewportZNear, d3_ViewportZFar, d3_ProjectionDist, g_1040494, d2_ScreenHeight);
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
		if (g_14ce8cc != 0) {
			sv_ClickedObjekt = image;
		} else if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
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
			for (i = 0; i < count; i++) {
				if (sel == data.cities[i]) {
					if (data.cities[i] != 0) {
						strcpy(g_7e1d00, sel + 6);
						sprintf(data.keybuf, (char*) CITY_INFO_KEY_FORMAT, g_7e1d00);
						_strupr(data.keybuf);
						idx = txt_FindEntryIndex(data.keybuf);
						if (idx != -1) {
							d2_SetForm(win2, 1);
							io_AppendText((char*) (idx));
							io_AppendText((char*) (CITY_TEXT_SEPARATOR));
							io_AppendText((char*) (idx + 1));
						}
						d3_SetObjectVisible(sel, 0);
						highlight = data.values[i];
					}
				} else if (data.cities[i] != 0) {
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
		} else {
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
		if (data.cities[i] != 0) {
			d3_DestroyObject(data.cities[i]);
		}
	}
	return result;
}
