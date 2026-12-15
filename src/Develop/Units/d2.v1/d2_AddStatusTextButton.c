#include "Develop/Units/d2.v1/d2_gui.h"

/* ADDRESS: GOLD 0x00533860 */
int d2_AddStatusTextButton(int buttonIndex, int textId, int windowId)
{
	int r;
	int off;

	r = d2_AddWindowTextButton(0x20, buttonIndex * 43 + 10, 0xbf, textId, windowId);
	off = r * 187 * 4;
	*(int*) ((char*) d2_Controls + off + 0x5c) = 1;
	d2_SetElementWidth(r, 0x12c);
	return r;
}

#if defined(REBREW_GOLD)
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/client_sprites.h"
#include "Develop/Units/d3/client_scene_loader.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

typedef struct Sprite Sprite;
Sprite* d2_CreateOverlaySprite(int, int, int, int, int, int, int);
void main_DrainWindowMessages(void);
void io_PopQueuedInputState(void);
void evt_ResetCurrentContextId(void);
int main_RunFrameLoop(int, unsigned int);
char d3_SelectSceneContext(int, char);
void d3_ClearScene(void);
void ReportClientMessage(const char*);
void d2_DrawSpritesWithSurfaceRestore(int);
int d2_LoadForm(short, short, char*);
int d2_SetForm(int, int);
void msx_SetAudioFadeDuration(int);
void d2_UpdateRadioGroup(int);
void d2_ApplyElementEnabled(int, int);
void gm_ResetHistoricalCursors(void);
int d2_OpenFileSelector(int, int, int, int, int, char*);
void main_LoadCitySelectionScene(char*, int);
void d2_ShowCreditsScreen(void);
void d2_ClearRadioGroup(int);
void d2_FreeWindowSlot(int);
int main_GetLanguageId(void);
void d3_SetViewportProjectionParams(float, float, int, int, int, int, int, int, int);
void d2_CenterForm(int, int);
int d2_CreateRadioGroup(int, ...);
void d2_NoOp(void);
extern unsigned char io_LastKeyScancode;
extern int io_LeftButtonPressed;
extern char str_s_s_2[];
extern char str_BLACK[];
extern char str_A_ALLGEMEIN[];
extern char str_Stadtname[];
extern char str_Unknown[];
extern char main_GfxPath[];
extern unsigned char gm_PlayerCount;
extern char main_CitiesDataPath[];
extern char str_scenes_ChooseCity_Europa_ed3[];
extern char str_scenes_ChooseCity_ed3[];
extern int main_FrameLoopDepth;
extern int main_BaseFrameLoopDepth;
extern unsigned char gm_ClientModeFlags;
extern int main_ExitGameLoopFlag;
extern int main_PendingGfxApply;
extern int main_QuitRequested;
extern char d2_SelectedPlayerName[];
extern char d2_MenuPlayerSetup[];
extern int main_LoopFlags;
extern int d2_DirtyMaxY;
extern int d2_DirtyMinX;
extern int d3_ViewportZFar;
extern int d3_ProjectionDist;
extern int d3_ViewportZNear;

/* ADDRESS: GOLD 0x005338c0 */
void main_Menue(void)
{
	char first_scenario_filename[260];
	char first_scenario_path[260];
	char profileValueB[96];
	char second_scenario_filename[260];
	char second_scenario_path[260];
	char profileValueA[96];
	DWORD(WINAPI * read_profile)(LPCSTR, LPCSTR, LPCSTR, LPSTR, DWORD, LPCSTR);
	char* menu_overlay;
	int menu_window_id;
	int b[12];
	int setup_bytes_or_radio_group;
	int form_id_or_music_track;
	unsigned char refresh_menu;

	b[9] = -1;
	b[1] = -1;
	b[2] = -1;
	b[5] = -1;
	b[0] = -1;
	main_DrainWindowMessages();
	io_PopQueuedInputState();
	io_LastKeyScancode = 0;
	evt_ResetCurrentContextId();
	menu_overlay = (char*) d2_CreateOverlaySprite(
		0,
		0,
		(*(short*) &d2_ViewportWidth),
		(*(short*) &d2_ScreenHeight),
		(int) str_BLACK,
		0,
		1
	);
	while ((*(unsigned char*) menu_overlay & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
	}
	d2_SuppressOverlay = 1;
	d3_SelectSceneContext(0, 0);
	d3_ClearScene();
	if (main_GetLanguageId() == 0) {
		d3_LoadSceneStream(str_scenes_ChooseCity_ed3, 0, 0);
	}
	else {
		d3_LoadSceneStream(str_scenes_ChooseCity_Europa_ed3, 0, 0);
	}
	main_DrainWindowMessages();
	d3_SelectSceneContext(1, 0);
	d3_ClearScene();
	if (!d3_LoadSceneStream("scenes/*spielerauswahl.ed3", 0, 0)) {
		ReportClientMessage("main_Menue:Could not load 3D-scene...");
	}
	d3_SetViewportProjectionParams(
		(*(short*) &d2_ViewportWidth),
		(*(short*) &d2_ScreenHeight),
		0,
		0,
		d3_ViewportZNear,
		d3_ViewportZFar,
		d3_ProjectionDist,
		(*(short*) &d2_ViewportWidth),
		(*(short*) &d2_ScreenHeight)
	);
	main_BaseFrameLoopDepth = main_FrameLoopDepth + 1;
	*(int*) &gm_ClientModeFlags = 0;
	setup_bytes_or_radio_group = 0x8c;
	memset(d2_MenuPlayerSetup, 0, setup_bytes_or_radio_group);
	d2_DirtyMaxX = (*(short*) &d2_ViewportWidth);
	d2_SuppressOverlay = 0;
	d2_DirtyMinX = 0;
	d2_DirtyMaxY = 0;
	d2_DirtyMinY = (*(short*) &d2_ScreenHeight);
	d2_ResetDisplaySurface();
	d2_DrawSpritesWithSurfaceRestore(0x797);
	refresh_menu = 0;
	form_id_or_music_track = d2_LoadForm(0, 0, "MENU\\MAIN_MENU");
	d2_CenterForm(form_id_or_music_track, 3);
	d2_SetForm(form_id_or_music_track, 0);
	menu_window_id = d2_CurrentWindowId;
	b[4] = d2_AddStatusTextButton(0, *(int*) 0x144134c, menu_window_id);
	b[7] = d2_AddStatusTextButton(1, *(int*) 0x1441330, menu_window_id);
	b[10] = d2_AddStatusTextButton(2, *(int*) 0x1449e24, menu_window_id);
	b[3] = d2_AddStatusTextButton(3, *(int*) 0x1441350, menu_window_id);
	b[8] = d2_AddStatusTextButton(4, (*(int*) 0x1441338), menu_window_id);
	b[11] = d2_AddStatusTextButton(7, *(int*) 0x1441354, menu_window_id);
	b[6] = d2_AddStatusTextButton(8, *(int*) 0x1441358, menu_window_id);
	if (*(int*) 0x6f245c == 0) {
		b[9] = d2_AddStatusTextButton(5, (*(int*) 0x144133c), menu_window_id);
		b[1] = d2_AddStatusTextButton(6, (*(int*) 0x1441340), menu_window_id);
		setup_bytes_or_radio_group = d2_CreateRadioGroup(9, b[4], b[7], b[10], b[3], b[8], b[9], b[1], b[11], b[6]);
	}
	else {
		b[2] = d2_AddStatusTextButton(4, (int) "Create Save with INI", menu_window_id);
		b[5] = d2_AddStatusTextButton(5, (int) "Create Save for Network", menu_window_id);
		b[0] = d2_AddStatusTextButton(6, (int) "Check Textfile", menu_window_id);
		setup_bytes_or_radio_group = d2_CreateRadioGroup(9, b[4], b[7], b[10], b[3], b[8], b[2], b[5], b[11], b[6]);
	}
	if (msx_MusicEnabled != 0) {
		switch (rand() % 3) {
		case 0:
			*(int*) 0x6f2418 = (int) msx_StartTrack("cd1\\Rittersleut.mp3", 1);
			break;
		case 1:
			*(int*) 0x6f2418 = (int) msx_StartTrack("cd1\\MauerUndTor.mp3", 1);
			break;
		case 2:
			*(int*) 0x6f2418 = (int) msx_StartTrack("cd2\\KraeuterUndPhiolen.mp3", 1);
			break;
		}
	}
	d2_FreeOverlaySprite(menu_overlay);
	d2_CreateOverlaySprite(
		0,
		0,
		(*(short*) &d2_ViewportWidth),
		(*(short*) &d2_ScreenHeight),
		(int) str_BLACK,
		0x5a,
		10
	);
	io_LastKeyScancode = 0;
	msx_SetAudioFadeDuration(2000);
	read_profile = GetPrivateProfileStringA;
	do {
		d2_UpdateRadioGroup(setup_bytes_or_radio_group);
		if (refresh_menu) {
			d2_DrawSpritesWithSurfaceRestore(0x797);
			refresh_menu = 0;
		}
		if (io_LeftButtonPressed != 0 && d2_CurrentElementId != -1) {
			if (d2_CurrentElementId == b[4]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				d2_NoOp();
				gm_ResetHistoricalCursors();
				if (d2_StartSinglePlayerChooseCity()) {
					*(int*) &gm_ClientModeFlags |= 1;
					d2_DialogCloseRequested = 1;
				}
				else {
					goto reenable_menu_window;
				}
			}
			else if (d2_CurrentElementId == b[10]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				if (d2_ChooseTutorial()) {
					d2_InitDefaultMenueProfile();
					gm_PlayerCount = 1;
					strcpy(d2_SelectedPlayerName, "Tutorial");
					*(int*) &gm_ClientModeFlags = 0x89;
					d2_DialogCloseRequested = 1;
				}
				else {
				reenable_menu_window:
					d2_ApplyElementEnabled(menu_window_id, 1);
				}
			}
			else if (d2_CurrentElementId == b[2]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				if (d2_OpenFileSelector(
						0x24087,
						1,
						(int) "$Z$[Load INI$]",
						(int) main_CitiesDataPath,
						(int) ".INI",
						first_scenario_filename
					)) {
					sprintf(first_scenario_path, str_s_s_2, main_GfxPath, first_scenario_filename);
					read_profile(str_A_ALLGEMEIN, str_Stadtname, str_Unknown, profileValueA, 0x60, first_scenario_path);
					main_LoadCitySelectionScene(profileValueA, 0);
				}
				goto reenable_menu_window;
			}
			else if (d2_CurrentElementId == b[5]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				if (d2_OpenFileSelector(
						0x24087,
						1,
						(int) "$Z$[Load INI$]",
						(int) main_CitiesDataPath,
						(int) ".INI",
						second_scenario_filename
					)) {
					sprintf(second_scenario_path, str_s_s_2, main_GfxPath, second_scenario_filename);
					read_profile(
						str_A_ALLGEMEIN,
						str_Stadtname,
						str_Unknown,
						profileValueB,
						0x60,
						second_scenario_path
					);
					main_LoadCitySelectionScene(profileValueB, 1);
				}
				d2_ApplyElementEnabled(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == b[7]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				if (d2_ShowLoadGameMenu()) {
					d2_DialogCloseRequested = 1;
				}
				d2_ApplyElementEnabled(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == b[3]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				if (d2_ShowChooseNetworkDialog()) {
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_ApplyElementEnabled(menu_window_id, 1);
					*(int*) &gm_ClientModeFlags = 0;
				}
			}
			else if (d2_CurrentElementId == b[9]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				d2_ShowGraphicsOptions();
				d2_ApplyElementEnabled(menu_window_id, 1);
				refresh_menu = 1;
				if (main_PendingGfxApply != 0) {
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == b[1]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				d2_ShowSoundOptions();
				d2_ApplyElementEnabled(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == b[8]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				d2_ShowGameOptions();
				d2_ApplyElementEnabled(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == b[6]) {
				main_ExitGameLoopFlag = 1;
				main_QuitRequested = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == b[0]) {
				d2_ShowAmountDialog();
			}
			else if (d2_CurrentElementId == b[11]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				if (msx_MusicEnabled != 0) {
					msx_SetAudioFadeDuration(1000);
					msx_StartTrack("cd2\\ZumGutenEnd.mp3", 1);
				}
				d2_ShowCreditsScreen();
				d2_ApplyElementEnabled(menu_window_id, 1);
				if (msx_MusicEnabled != 0) {
					msx_SetAudioFadeDuration(1000);
					msx_StartTrackInternal(*(Chan_14cc460**) 0x6f2418, 1);
				}
			}
		}
		if (io_LastKeyScancode == 1) {
			main_QuitRequested = 1;
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) (void*) main_Menue, 0x24087) != 0);
	d2_ClearRadioGroup(setup_bytes_or_radio_group);
	d2_FreeWindowSlot(form_id_or_music_track);
	d2_ResetDisplaySurface();
	d3_SelectSceneContext(0, 0);
	d3_ClearScene();
	d3_SelectSceneContext(1, 0);
	d3_ClearScene();
	msx_SetAudioFadeDuration(1000);
	form_id_or_music_track = *(int*) 0x6f2418;
	if (form_id_or_music_track != 0) {
		msx_StopTrack((Chan_14cc460*) form_id_or_music_track, 1);
		d2_SuppressOverlay = 1;
		while (*(char*) (*(int*) 0x6f2418 + 0x104)) {
			main_RunFrameLoop(0, main_LoopFlags);
		}
		Sleep(1000);
	}
	msx_SetAudioFadeDuration(5000);
}

#endif
