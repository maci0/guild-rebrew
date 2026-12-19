#if defined(REBREW_GOLD)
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

/* Frame pointer kept, as in the GoldTL body in main_Menue.c. */
#pragma optimize("y", off)

/* ADDRESS: GOLD 0x005338c0 */
void main_Menue(void)
{
	char selected_single_player_ini[260];
	char single_player_ini_path[260];
	char selected_network_ini[260];
	char network_ini_path[260];
	char city_names[2][96];
	DWORD(WINAPI * read_profile)(LPCSTR, LPCSTR, LPCSTR, LPSTR, DWORD, LPCSTR);
	char* fade_sprite;
	int menu_window_id;
	int menu_button_ids[12];
	int setup_bytes_or_radio_group_id;
	int dialog_id_or_music_track;
	unsigned char restore_backdrop;

	menu_button_ids[9] = -1;
	menu_button_ids[1] = -1;
	menu_button_ids[2] = -1;
	menu_button_ids[5] = -1;
	menu_button_ids[0] = -1;
	main_DrainWindowMessages();
	io_PopQueuedInputState();
	io_LastKeyScancode = 0;
	evt_ResetCurrentContextId();
	fade_sprite = (char*) d2_CreateOverlaySprite(
		0,
		0,
		(*(short*) &d2_ViewportWidth),
		(*(short*) &d2_ScreenHeight),
		(int) str_BLACK,
		0,
		1
	);
	while ((*(unsigned char*) fade_sprite & 4) == 0) {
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
	setup_bytes_or_radio_group_id = 0x8c;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (&d2_MenuPlayerSetup);
		int fill_len_ = (int) (setup_bytes_or_radio_group_id);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, offset d2_MenuPlayerSetup     ; edi = destination
		mov ebx, setup_bytes_or_radio_group_id ; ebx = byte count
		xor eax, eax                           ; fill value 0
		lea ecx, [edi+edi*2]                   ; ecx = 3 * destination
		and ecx, 3                             ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                           ; bytes left after the head
		jle short fill_done_menu               ; too short for the aligned path: do it all bytewise
		rep stosb                              ; fill one byte at a time
		mov ecx, ebx                           ; ecx = bytes after the head
		and ebx, 3                             ; ebx = tail bytes
		shr ecx, 2                             ; ecx = whole dwords
		rep stosd                              ; fill four bytes at a time
	fill_done_menu:
		add ecx, ebx                           ; ecx = remaining bytes
		rep stosb                              ; fill one byte at a time
	}
	/* clang-format on */
#endif
	d2_DirtyMaxX = (*(short*) &d2_ViewportWidth);
	d2_SuppressOverlay = 0;
	d2_DirtyMinX = 0;
	d2_DirtyMaxY = 0;
	d2_DirtyMinY = (*(short*) &d2_ScreenHeight);
	d2_ResetDisplaySurface();
	d2_DrawSpritesWithSurfaceRestore(0x797);
	restore_backdrop = 0;
	dialog_id_or_music_track = d2_LoadForm(0, 0, "MENU\\MAIN_MENU");
	d2_CenterForm(dialog_id_or_music_track, 3);
	d2_SetForm(dialog_id_or_music_track, 0);
	menu_window_id = d2_CurrentWindowId;
	menu_button_ids[4] = d2_AddStatusTextButton(0, *(int*) 0x144134c, menu_window_id);
	menu_button_ids[7] = d2_AddStatusTextButton(1, *(int*) 0x1441330, menu_window_id);
	menu_button_ids[10] = d2_AddStatusTextButton(2, *(int*) 0x1449e24, menu_window_id);
	menu_button_ids[3] = d2_AddStatusTextButton(3, *(int*) 0x1441350, menu_window_id);
	menu_button_ids[8] = d2_AddStatusTextButton(4, (*(int*) 0x1441338), menu_window_id);
	menu_button_ids[11] = d2_AddStatusTextButton(7, *(int*) 0x1441354, menu_window_id);
	menu_button_ids[6] = d2_AddStatusTextButton(8, *(int*) 0x1441358, menu_window_id);
	if (*(int*) 0x6f245c == 0) {
		menu_button_ids[9] = d2_AddStatusTextButton(5, (*(int*) 0x144133c), menu_window_id);
		menu_button_ids[1] = d2_AddStatusTextButton(6, (*(int*) 0x1441340), menu_window_id);
		setup_bytes_or_radio_group_id = d2_CreateRadioGroup(9, menu_button_ids[4], menu_button_ids[7], menu_button_ids[10], menu_button_ids[3], menu_button_ids[8], menu_button_ids[9], menu_button_ids[1], menu_button_ids[11], menu_button_ids[6]);
	}
	else {
		menu_button_ids[2] = d2_AddStatusTextButton(4, (int) "Create Save with INI", menu_window_id);
		menu_button_ids[5] = d2_AddStatusTextButton(5, (int) "Create Save for Network", menu_window_id);
		menu_button_ids[0] = d2_AddStatusTextButton(6, (int) "Check Textfile", menu_window_id);
		setup_bytes_or_radio_group_id = d2_CreateRadioGroup(9, menu_button_ids[4], menu_button_ids[7], menu_button_ids[10], menu_button_ids[3], menu_button_ids[8], menu_button_ids[2], menu_button_ids[5], menu_button_ids[11], menu_button_ids[6]);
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
	d2_FreeOverlaySprite(fade_sprite);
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
		d2_UpdateRadioGroup(setup_bytes_or_radio_group_id);
		if (restore_backdrop) {
			d2_DrawSpritesWithSurfaceRestore(0x797);
			restore_backdrop = 0;
		}
		if (io_LeftButtonPressed != 0 && d2_CurrentElementId != -1) {
			if (d2_CurrentElementId == menu_button_ids[4]) {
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
			else if (d2_CurrentElementId == menu_button_ids[10]) {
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
			else if (d2_CurrentElementId == menu_button_ids[2]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				if (d2_OpenFileSelector(
						0x24087,
						1,
						(int) "$Z$[Load INI$]",
						(int) main_CitiesDataPath,
						(int) ".INI",
						selected_single_player_ini
					)) {
					sprintf(single_player_ini_path, str_s_s_2, main_GfxPath, selected_single_player_ini);
					read_profile(str_A_ALLGEMEIN, str_Stadtname, str_Unknown, city_names[0], 0x60, single_player_ini_path);
					main_LoadCitySelectionScene(city_names[0], 0);
				}
				goto reenable_menu_window;
			}
			else if (d2_CurrentElementId == menu_button_ids[5]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				if (d2_OpenFileSelector(
						0x24087,
						1,
						(int) "$Z$[Load INI$]",
						(int) main_CitiesDataPath,
						(int) ".INI",
						selected_network_ini
					)) {
					sprintf(network_ini_path, str_s_s_2, main_GfxPath, selected_network_ini);
					read_profile(
						str_A_ALLGEMEIN,
						str_Stadtname,
						str_Unknown,
						city_names[1],
						0x60,
						network_ini_path
					);
					main_LoadCitySelectionScene(city_names[1], 1);
				}
				d2_ApplyElementEnabled(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[7]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				if (d2_ShowLoadGameMenu()) {
					d2_DialogCloseRequested = 1;
				}
				d2_ApplyElementEnabled(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[3]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				if (d2_ShowChooseNetworkDialog()) {
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_ApplyElementEnabled(menu_window_id, 1);
					*(int*) &gm_ClientModeFlags = 0;
				}
			}
			else if (d2_CurrentElementId == menu_button_ids[9]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				d2_ShowGraphicsOptions();
				d2_ApplyElementEnabled(menu_window_id, 1);
				restore_backdrop = 1;
				if (main_PendingGfxApply != 0) {
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == menu_button_ids[1]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				d2_ShowSoundOptions();
				d2_ApplyElementEnabled(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[8]) {
				d2_ApplyElementEnabled(menu_window_id, 0);
				d2_ShowGameOptions();
				d2_ApplyElementEnabled(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[6]) {
				main_ExitGameLoopFlag = 1;
				main_QuitRequested = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == menu_button_ids[0]) {
				d2_ShowAmountDialog();
			}
			else if (d2_CurrentElementId == menu_button_ids[11]) {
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
	d2_ClearRadioGroup(setup_bytes_or_radio_group_id);
	d2_FreeWindowSlot(dialog_id_or_music_track);
	d2_ResetDisplaySurface();
	d3_SelectSceneContext(0, 0);
	d3_ClearScene();
	d3_SelectSceneContext(1, 0);
	d3_ClearScene();
	msx_SetAudioFadeDuration(1000);
	dialog_id_or_music_track = *(int*) 0x6f2418;
	if (dialog_id_or_music_track != 0) {
		msx_StopTrack((Chan_14cc460*) dialog_id_or_music_track, 1);
		d2_SuppressOverlay = 1;
		while (*(char*) (*(int*) 0x6f2418 + 0x104)) {
			main_RunFrameLoop(0, main_LoopFlags);
		}
		Sleep(1000);
	}
	msx_SetAudioFadeDuration(5000);
}

#endif
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
extern int d3_ViewportZFar;
extern int d3_ProjectionDist;
extern int d3_ViewportZNear;
extern int g_14ac498;
extern int g_14ac49c;
extern int g_14ac4a0;
extern int d2_DialogCloseRequested;
extern char str_scenes_spielerauswahl_ed3[27];
extern char main_GfxPath[260];
extern char str_main_Menue_Could_not_load_3D_scene[38];
extern char str_MENU_MAIN_MENU[15];
extern char str_Create_Save_with_INI[21];
extern char str_Create_Save_for_Network[24];
extern char str_Check_Textfile[15];
extern char str_cd1_Rittersleut_mp3[20];
extern char str_cd1_MauerUndTor_mp3[20];
extern char str_cd2_KraeuterUndPhiolen_mp3[27];
extern char str_cd2_ZumGutenEnd_mp3[20];
extern char str_Z_Load_INI[15];
extern char str_INI[5];
extern char str_s_s_2[5];
extern char str_A_ALLGEMEIN[14];
extern char str_Stadtname[10];
extern char str_Unknown[8];
extern char d2_MenuPlayerSetup[140];
#include <string.h>
#include <windows.h>

typedef struct Handler Handler;

struct Handler {
	int unused;
};

char* d2_StartScreenFade(
	int left,
	int top,
	int width,
	int height,
	char* textureName,
	int duration_ticks,
	int fade_flags
);
int main_PumpWindowMessages(void);
int main_RunFrameLoop(int, int);
void d3_SelectSceneContext(int, int);
int d3_ClearSceneState(void);
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/client_scene_loader.h"
extern char str_BLACK[6];
void ReportClientMessage(char*);
void d3_SetViewport(float, float, int, int, int, int, int, int, int);
int d2_SetBackdropResource(int);
int d2_LoadForm(int, int, char*);
int d2_CenterForm(int, int);
int d2_SetForm(int, int);
int d2_CreateRadioGroup(int, int, int, int, int, int, int, int, int, int);
int msx_StartTrack(char*, int);
void d2_ReleaseOverlaySprite(int);
void msx_SetFadeDuration(int);
int d2_UpdateRadioGroup(int);
void d2_SetSlotVisibility(int, int);
int main_LoadCitySelectionScene(char*, int);
int d2_ShowCreditsScreen(void);
void msx_StartTrackInternal(int, int);
void d2_ClearBackdropResource(void);
void d2_DestroyForm(int);
void msx_StopTrack(int, int);

/* Frame pointer kept: the reference restores esp from ebp and homes every
   local at [ebp-*] (FPO off). */
#pragma optimize("y", off)

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x521c00: addresses read from its body */
#define MENU_NEW_GAME_LABEL 0x145140c
#define MENU_LOAD_GAME_LABEL 0x14513f0
#define MENU_TUTORIAL_LABEL 0x1459ee4
#define MENU_NETWORK_LABEL 0x1451410
#define MENU_CREDITS_LABEL 0x1451414
#define MENU_QUIT_LABEL 0x1451418
#define MENU_SAVE_TOOL_MODE 0x71d934
#else
#define MENU_NEW_GAME_LABEL 0x14ac4ac
#define MENU_LOAD_GAME_LABEL 0x14ac490
#define MENU_TUTORIAL_LABEL 0x14b4f84
#define MENU_NETWORK_LABEL 0x14ac4b0
#define MENU_CREDITS_LABEL 0x14ac4b4
#define MENU_QUIT_LABEL 0x14ac4b8
#define MENU_SAVE_TOOL_MODE 0x774814
#endif
enum {
	MENU_BUTTON_CHECK_TEXT,
	MENU_BUTTON_SOUND_OPTIONS,
	MENU_BUTTON_CREATE_SINGLE_SAVE,
	MENU_BUTTON_NETWORK,
	MENU_BUTTON_NEW_GAME,
	MENU_BUTTON_CREATE_NETWORK_SAVE,
	MENU_BUTTON_QUIT,
	MENU_BUTTON_LOAD_GAME,
	MENU_BUTTON_GAME_OPTIONS,
	MENU_BUTTON_GRAPHICS_OPTIONS,
	MENU_BUTTON_TUTORIAL,
	MENU_BUTTON_CREDITS,
	MENU_BUTTON_COUNT
};

/* ADDRESS: GOLDTL 0x0053a400 */
/* ADDRESS: GOLDDETL 0x00521c00 */
void main_Menue(void)
{
	char selected_single_player_ini[260];
	char single_player_ini_path[260];
	char selected_network_ini[260];
	char network_ini_path[260];
	char city_names[2][96];
	DWORD(WINAPI * read_profile)(LPCSTR, LPCSTR, LPCSTR, LPSTR, DWORD, LPCSTR);
	char* fade_sprite;
	int menu_window_id;
	int menu_button_ids[MENU_BUTTON_COUNT];
	int setup_bytes_or_radio_group_id;
	int dialog_id_or_music_track;
	unsigned char restore_backdrop;

	menu_button_ids[MENU_BUTTON_GRAPHICS_OPTIONS] = -1;
	menu_button_ids[MENU_BUTTON_SOUND_OPTIONS] = -1;
	menu_button_ids[MENU_BUTTON_CREATE_SINGLE_SAVE] = -1;
	menu_button_ids[MENU_BUTTON_CREATE_NETWORK_SAVE] = -1;
	menu_button_ids[MENU_BUTTON_CHECK_TEXT] = -1;
	main_PumpWindowMessages();
	io_PopQueuedInputState();
	*(unsigned char*) &io_LastKeyScancode = 0;
	evt_ResetCurrentContextId();
	fade_sprite = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, str_BLACK, 0, 1);
	while ((*(unsigned char*) fade_sprite & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
	}
	d2_SuppressOverlay = 1;
	d3_SelectSceneContext(0, 0);
	d3_ClearSceneState();
	if (main_GetLanguage() == 0) {
		d3_LoadScene("scenes/*ChooseCity.ed3", 0, 0);
	}
	else {
		d3_LoadScene("scenes/*ChooseCity_Europa.ed3", 0, 0);
	}
	main_PumpWindowMessages();
	d3_SelectSceneContext(1, 0);
	d3_ClearSceneState();
	if (!d3_LoadScene(str_scenes_spielerauswahl_ed3, 0, 0)) {
		ReportClientMessage(str_main_Menue_Could_not_load_3D_scene);
	}
	d3_SetViewport(
		d2_ViewportWidth,
		d2_ScreenHeight,
		0,
		0,
		d3_ViewportZNear,
		d3_ViewportZFar,
		d3_ProjectionDist,
		d2_ViewportWidth,
		d2_ScreenHeight
	);
	main_BaseFrameLoopDepth = main_FrameLoopDepth + 1;
	*(int*) &gm_ClientModeFlags = 0;
	setup_bytes_or_radio_group_id = 0x8c;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (&d2_MenuPlayerSetup);
		int fill_len_ = (int) (setup_bytes_or_radio_group_id);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, offset d2_MenuPlayerSetup     ; edi = destination
		mov ebx, setup_bytes_or_radio_group_id ; ebx = byte count
		xor eax, eax                           ; fill value 0
		lea ecx, [edi+edi*2]                   ; ecx = 3 * destination
		and ecx, 3                             ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                           ; bytes left after the head
		jle short fill_done_menu               ; too short for the aligned path: do it all bytewise
		rep stosb                              ; fill one byte at a time
		mov ecx, ebx                           ; ecx = bytes after the head
		and ebx, 3                             ; ebx = tail bytes
		shr ecx, 2                             ; ecx = whole dwords
		rep stosd                              ; fill four bytes at a time
	fill_done_menu:
		add ecx, ebx                           ; ecx = remaining bytes
		rep stosb                              ; fill one byte at a time
	}
	/* clang-format on */
#endif
	d2_DirtyMaxX = d2_ViewportWidth;
	d2_SuppressOverlay = 0;
	d2_DirtyMinX = 0;
	d2_DirtyMaxY = 0;
	d2_DirtyMinY = d2_ScreenHeight;
	d2_ClearScreen();
	d2_SetBackdropResource(0x797);
	restore_backdrop = 0;
	dialog_id_or_music_track = d2_LoadForm(0, 0, str_MENU_MAIN_MENU);
	d2_CenterForm(dialog_id_or_music_track, 3);
	d2_SetForm(dialog_id_or_music_track, 0);
	menu_window_id = d2_CurrentWindowId;
	menu_button_ids[MENU_BUTTON_NEW_GAME] = d2_AddMainMenuButton(0, *(int*) MENU_NEW_GAME_LABEL, menu_window_id);
	menu_button_ids[MENU_BUTTON_LOAD_GAME] = d2_AddMainMenuButton(1, *(int*) MENU_LOAD_GAME_LABEL, menu_window_id);
	menu_button_ids[MENU_BUTTON_TUTORIAL] = d2_AddMainMenuButton(2, *(int*) MENU_TUTORIAL_LABEL, menu_window_id);
	menu_button_ids[MENU_BUTTON_NETWORK] = d2_AddMainMenuButton(3, *(int*) MENU_NETWORK_LABEL, menu_window_id);
	menu_button_ids[MENU_BUTTON_GAME_OPTIONS] = d2_AddMainMenuButton(4, g_14ac498, menu_window_id);
	menu_button_ids[MENU_BUTTON_CREDITS] = d2_AddMainMenuButton(7, *(int*) MENU_CREDITS_LABEL, menu_window_id);
	menu_button_ids[MENU_BUTTON_QUIT] = d2_AddMainMenuButton(8, *(int*) MENU_QUIT_LABEL, menu_window_id);
	if (*(int*) MENU_SAVE_TOOL_MODE == 0) {
		menu_button_ids[MENU_BUTTON_GRAPHICS_OPTIONS] = d2_AddMainMenuButton(5, g_14ac49c, menu_window_id);
		menu_button_ids[MENU_BUTTON_SOUND_OPTIONS] = d2_AddMainMenuButton(6, g_14ac4a0, menu_window_id);
		setup_bytes_or_radio_group_id = d2_CreateRadioGroup(
			9,
			menu_button_ids[MENU_BUTTON_NEW_GAME],
			menu_button_ids[MENU_BUTTON_LOAD_GAME],
			menu_button_ids[MENU_BUTTON_TUTORIAL],
			menu_button_ids[MENU_BUTTON_NETWORK],
			menu_button_ids[MENU_BUTTON_GAME_OPTIONS],
			menu_button_ids[MENU_BUTTON_GRAPHICS_OPTIONS],
			menu_button_ids[MENU_BUTTON_SOUND_OPTIONS],
			menu_button_ids[MENU_BUTTON_CREDITS],
			menu_button_ids[MENU_BUTTON_QUIT]
		);
	}
	else {
		menu_button_ids[MENU_BUTTON_CREATE_SINGLE_SAVE] =
			d2_AddMainMenuButton(4, (int) str_Create_Save_with_INI, menu_window_id);
		menu_button_ids[MENU_BUTTON_CREATE_NETWORK_SAVE] =
			d2_AddMainMenuButton(5, (int) str_Create_Save_for_Network, menu_window_id);
		menu_button_ids[MENU_BUTTON_CHECK_TEXT] = d2_AddMainMenuButton(6, (int) str_Check_Textfile, menu_window_id);
		setup_bytes_or_radio_group_id = d2_CreateRadioGroup(
			9,
			menu_button_ids[MENU_BUTTON_NEW_GAME],
			menu_button_ids[MENU_BUTTON_LOAD_GAME],
			menu_button_ids[MENU_BUTTON_TUTORIAL],
			menu_button_ids[MENU_BUTTON_NETWORK],
			menu_button_ids[MENU_BUTTON_GAME_OPTIONS],
			menu_button_ids[MENU_BUTTON_CREATE_SINGLE_SAVE],
			menu_button_ids[MENU_BUTTON_CREATE_NETWORK_SAVE],
			menu_button_ids[MENU_BUTTON_CREDITS],
			menu_button_ids[MENU_BUTTON_QUIT]
		);
	}
	if (msx_MusicEnabled != 0) {
		switch (rand() % 3) {
		case 0:
			main_MenuMusicTrack = msx_StartTrack(str_cd1_Rittersleut_mp3, 1);
			break;
		case 1:
			main_MenuMusicTrack = msx_StartTrack(str_cd1_MauerUndTor_mp3, 1);
			break;
		case 2:
			main_MenuMusicTrack = msx_StartTrack(str_cd2_KraeuterUndPhiolen_mp3, 1);
			break;
		}
	}
	d2_ReleaseOverlaySprite((int) fade_sprite);
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, str_BLACK, 0x5a, 10);
	*(unsigned char*) &io_LastKeyScancode = 0;
	msx_SetFadeDuration(2000);
	read_profile = GetPrivateProfileStringA;
	do {
		d2_UpdateRadioGroup(setup_bytes_or_radio_group_id);
		if (restore_backdrop) {
			d2_SetBackdropResource(0x797);
			restore_backdrop = 0;
		}
		if (io_LeftButtonPressed != 0 && d2_CurrentElementId != -1) {
			if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_NEW_GAME]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				d2_ClearBackdropResource();
				gm_ResetHistoricalCursors();
				if (d2_StartSinglePlayerChooseCity()) {
					*(int*) &gm_ClientModeFlags |= 1;
					d2_DialogCloseRequested = 1;
				}
				else {
					goto restore_menu_visibility;
				}
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_TUTORIAL]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (d2_ChooseTutorial()) {
					d2_InitDefaultMenueProfile();
					*&gm_PlayerCount = 1;
					strcpy(d2_SelectedPlayerName, "Tutorial");
					*(int*) &gm_ClientModeFlags = 0x89;
					d2_DialogCloseRequested = 1;
				}
				else {
				restore_menu_visibility:
					d2_SetSlotVisibility(menu_window_id, 1);
				}
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_CREATE_SINGLE_SAVE]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (d2_OpenFileSelector(
						0x24087,
						1,
						(int) str_Z_Load_INI,
						(int) main_CitiesDataPath,
						(int) str_INI,
						selected_single_player_ini
					)) {
					sprintf(single_player_ini_path, str_s_s_2, main_GfxPath, selected_single_player_ini);
					read_profile(
						str_A_ALLGEMEIN,
						str_Stadtname,
						str_Unknown,
						city_names[0],
						0x60,
						single_player_ini_path
					);
					main_LoadCitySelectionScene(city_names[0], 0);
				}
				goto restore_menu_visibility;
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_CREATE_NETWORK_SAVE]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (d2_OpenFileSelector(
						0x24087,
						1,
						(int) str_Z_Load_INI,
						(int) main_CitiesDataPath,
						(int) str_INI,
						selected_network_ini
					)) {
					sprintf(network_ini_path, str_s_s_2, main_GfxPath, selected_network_ini);
					read_profile(str_A_ALLGEMEIN, str_Stadtname, str_Unknown, city_names[1], 0x60, network_ini_path);
					main_LoadCitySelectionScene(city_names[1], 1);
				}
				d2_SetSlotVisibility(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_LOAD_GAME]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (d2_ShowLoadGameMenu()) {
					d2_DialogCloseRequested = 1;
				}
				d2_SetSlotVisibility(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_NETWORK]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (d2_ShowChooseNetworkDialog()) {
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_SetSlotVisibility(menu_window_id, 1);
					*(int*) &gm_ClientModeFlags = 0;
				}
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_GRAPHICS_OPTIONS]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				d2_ShowGraphicsOptions();
				d2_SetSlotVisibility(menu_window_id, 1);
				restore_backdrop = 1;
				if (main_PendingGfxApply != 0) {
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_SOUND_OPTIONS]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				d2_ShowSoundOptions();
				d2_SetSlotVisibility(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_GAME_OPTIONS]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				d2_ShowGameOptions();
				d2_SetSlotVisibility(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_QUIT]) {
				main_ExitGameLoopFlag = 1;
				main_QuitRequested = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_CHECK_TEXT]) {
				d2_ShowAmountDialog();
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_CREDITS]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (msx_MusicEnabled != 0) {
					msx_SetFadeDuration(1000);
					msx_StartTrack(str_cd2_ZumGutenEnd_mp3, 1);
				}
				d2_ShowCreditsScreen();
				d2_SetSlotVisibility(menu_window_id, 1);
				if (msx_MusicEnabled != 0) {
					msx_SetFadeDuration(1000);
					msx_StartTrackInternal(main_MenuMusicTrack, 1);
				}
			}
		}
		if (*(unsigned char*) &io_LastKeyScancode == 1) {
			main_QuitRequested = 1;
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) (void*) main_Menue, 0x24087) != 0);
	d2_ClearRadioGroup(setup_bytes_or_radio_group_id);
	d2_DestroyForm(dialog_id_or_music_track);
	d2_ClearScreen();
	d3_SelectSceneContext(0, 0);
	d3_ClearSceneState();
	d3_SelectSceneContext(1, 0);
	d3_ClearSceneState();
	msx_SetFadeDuration(1000);
	dialog_id_or_music_track = main_MenuMusicTrack;
	if (dialog_id_or_music_track != 0) {
		msx_StopTrack(dialog_id_or_music_track, 1);
		d2_SuppressOverlay = 1;
		while (*(char*) (main_MenuMusicTrack + 0x104)) {
			main_RunFrameLoop(0, main_LoopFlags);
		}
		Sleep(1000);
	}
	msx_SetFadeDuration(5000);
}
#endif
