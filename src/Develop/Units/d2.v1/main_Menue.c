#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_1040480;
extern int g_1040484;
extern int g_1040488;
extern int g_104048c;
extern int d2_ScreenHeight;
extern int g_1040494;
extern int d3_ViewportZFar;
extern int d3_ProjectionDist;
extern int d3_ViewportZNear;
extern int g_14ac498;
extern int g_14ac49c;
extern int g_14ac4a0;
extern int g_14ce8d8;
extern int d2_CurrentElementId;
extern int d2_SuppressOverlay;
extern int g_774650;
extern int d2_DialogCloseRequested;
extern int g_774658;
extern int msx_MusicEnabled;
extern int g_774954;
extern int g_77496c;
extern int main_MenuMusicTrack;
extern int main_PendingGfxApply;
extern char main_CitiesDataPath[128];
extern char str_scenes_spielerauswahl_ed3[27];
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
extern char g_7e1d00[];
extern char g_7e23e0[];
#include <string.h>
#include <windows.h>

typedef struct Handler Handler;

struct Handler {
	int unused;
};

void __cdecl io_PopQueuedInputState(void);
char *__cdecl d2_StartScreenFade(int, int, int, int, char *, int, int);
int __cdecl main_PumpWindowMessages(void);
int __cdecl main_RunFrameLoop(int, int);
void __cdecl d3_SelectSceneContext(int, int);
int __cdecl d3_ClearSceneState(void);
int __cdecl main_GetLanguage(void);
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_BLACK[6];
void __cdecl ReportClientMessage(char *);
void __cdecl d3_SetViewport(float, float, int, int, int, int, int, int, int);
void __cdecl d2_ClearScreen(void);
int __cdecl d2_SetBackdropResource(int);
int __cdecl d2_LoadForm(int, int, char *);
int __cdecl d2_CenterForm(int, int);
int __cdecl d2_SetForm(int, int);
int __cdecl d2_AddMainMenuButton(int, int, int);
int __cdecl d2_CreateRadioGroup(int, int, int, int, int, int, int, int, int, int);
int __cdecl msx_StartTrack(char *, int);
void __cdecl d2_ReleaseOverlaySprite(int);
void __cdecl msx_SetFadeDuration(int);
void __cdecl evt_ResetCurrentContextId(void);
int __cdecl d2_UpdateRadioGroup(int);
void __cdecl d2_SetSlotVisibility(int, int);
int __cdecl main_LoadCitySelectionScene(char *, int);
int __cdecl d2_ShowCreditsScreen(void);
void __cdecl msx_StartTrackInternal(int, int);
void __cdecl d2_ShowAmountDialog(void);
void __cdecl d2_ShowGameOptions(void);
void __cdecl d2_ShowSoundOptions(void);
void __cdecl d2_ShowGraphicsOptions(void);
int __cdecl d2_ShowLoadGameMenu(void);
int __cdecl d2_ShowChooseNetworkDialog(void);
int __cdecl d2_ChooseTutorial(void);
void __cdecl d2_InitDefaultMenueProfile(void);
void __cdecl d2_ClearBackdropResource(void);
void __cdecl gm_ResetHistoricalCursors(void);
int __cdecl d2_StartSinglePlayerChooseCity(void);
void __cdecl d2_ClearRadioGroup(int);
void __cdecl d2_DestroyForm(int);
void __cdecl msx_StopTrack(int, int);

/* Frame pointer kept: the reference restores esp from ebp and homes every
   local at [ebp-*] (FPO off). */
#pragma optimize("y", off)

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x521c00: addresses read from its body */
#define ADDR_14AC4AC 0x145140c
#define ADDR_14AC490 0x14513f0
#define ADDR_14B4F84 0x1459ee4
#define ADDR_14AC4B0 0x1451410
#define ADDR_14AC4B4 0x1451414
#define ADDR_14AC4B8 0x1451418
#define ADDR_774814  0x71d934
#define ADDR_6A3448  0x64d818
#else
#define ADDR_14AC4AC 0x14ac4ac
#define ADDR_14AC490 0x14ac490
#define ADDR_14B4F84 0x14b4f84
#define ADDR_14AC4B0 0x14ac4b0
#define ADDR_14AC4B4 0x14ac4b4
#define ADDR_14AC4B8 0x14ac4b8
#define ADDR_774814  0x774814
#define ADDR_6A3448  0x6a3448
#endif
/* ADDRESS: GOLDTL 0x0053a400 */
/* ADDRESS: GOLDDE 0x00521c00 */
void __cdecl main_Menue(void)
{
	char v7[260];
	char v8[260];
	char v10[260];
	char v11[260];
	char profileValue[2][96];
	DWORD (WINAPI *read_profile)(LPCSTR, LPCSTR, LPCSTR, LPSTR, DWORD, LPCSTR);
	char *v4;
	char *v14;
	int v5;
	int b[12];
	int v28;
	int v15;
	unsigned char v29;

	b[9] = -1;
	b[1] = -1;
	b[2] = -1;
	b[5] = -1;
	b[0] = -1;
	main_PumpWindowMessages();
	io_PopQueuedInputState();
	*(unsigned char*) &io_LastKeyScancode = 0;
	evt_ResetCurrentContextId();
	v4 = d2_StartScreenFade(0, 0, g_1040494, d2_ScreenHeight, str_BLACK, 0, 1);
	while ((*(unsigned char *)v4 & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
	}
	d2_SuppressOverlay = 1;
	d3_SelectSceneContext(0, 0);
	d3_ClearSceneState();
	if (main_GetLanguage() == 0) {
		d3_LoadScene("scenes/*ChooseCity.ed3", 0, 0);
	} else {
		d3_LoadScene("scenes/*ChooseCity_Europa.ed3", 0, 0);
	}
	main_PumpWindowMessages();
	d3_SelectSceneContext(1, 0);
	d3_ClearSceneState();
	if (!d3_LoadScene(str_scenes_spielerauswahl_ed3, 0, 0)) {
		ReportClientMessage(str_main_Menue_Could_not_load_3D_scene);
	}
	d3_SetViewport(g_1040494, d2_ScreenHeight, 0, 0, d3_ViewportZNear, d3_ViewportZFar, d3_ProjectionDist, g_1040494, d2_ScreenHeight);
	g_774658 = g_774650 + 1;
	*(int*) &gm_ClientModeFlags = 0;
	v28 = 0x8c;
	__asm {
		mov edi, offset g_7e23e0
		mov ebx, v28
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short fill_done_menu
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	fill_done_menu:
		add ecx, ebx
		rep stosb
	}
	g_1040480 = g_1040494;
	d2_SuppressOverlay = 0;
	g_1040488 = 0;
	g_1040484 = 0;
	g_104048c = d2_ScreenHeight;
	d2_ClearScreen();
	d2_SetBackdropResource(0x797);
	v29 = 0;
	v15 = d2_LoadForm(0, 0, str_MENU_MAIN_MENU);
	d2_CenterForm(v15, 3);
	d2_SetForm(v15, 0);
	v5 = d2_CurrentWindowId;
	b[4] = d2_AddMainMenuButton(0, *(int *)ADDR_14AC4AC, v5);
	b[7] = d2_AddMainMenuButton(1, *(int *)ADDR_14AC490, v5);
	b[10] = d2_AddMainMenuButton(2, *(int *)ADDR_14B4F84, v5);
	b[3] = d2_AddMainMenuButton(3, *(int *)ADDR_14AC4B0, v5);
	b[8] = d2_AddMainMenuButton(4, g_14ac498, v5);
	b[11] = d2_AddMainMenuButton(7, *(int *)ADDR_14AC4B4, v5);
	b[6] = d2_AddMainMenuButton(8, *(int *)ADDR_14AC4B8, v5);
	if (*(int *)ADDR_774814 == 0) {
		b[9] = d2_AddMainMenuButton(5, g_14ac49c, v5);
		b[1] = d2_AddMainMenuButton(6, g_14ac4a0, v5);
		v28 = d2_CreateRadioGroup(9, b[4], b[7], b[10], b[3], b[8], b[9], b[1], b[11], b[6]);
	} else {
		b[2] = d2_AddMainMenuButton(4, (int)str_Create_Save_with_INI, v5);
		b[5] = d2_AddMainMenuButton(5, (int)str_Create_Save_for_Network, v5);
		b[0] = d2_AddMainMenuButton(6, (int)str_Check_Textfile, v5);
		v28 = d2_CreateRadioGroup(9, b[4], b[7], b[10], b[3], b[8], b[2], b[5], b[11], b[6]);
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
	d2_ReleaseOverlaySprite((int)v4);
	d2_StartScreenFade(0, 0, g_1040494, d2_ScreenHeight, str_BLACK, 0x5a, 10);
	*(unsigned char*) &io_LastKeyScancode = 0;
	msx_SetFadeDuration(2000);
	read_profile = GetPrivateProfileStringA;
	do {
		d2_UpdateRadioGroup(v28);
		if (v29) {
			d2_SetBackdropResource(0x797);
			v29 = 0;
		}
		if (g_14ce8d8 != 0 && d2_CurrentElementId != -1) {
			if (d2_CurrentElementId == b[4]) {
				d2_SetSlotVisibility(v5, 0);
				d2_ClearBackdropResource();
				gm_ResetHistoricalCursors();
				if (d2_StartSinglePlayerChooseCity()) {
					*(int*) &gm_ClientModeFlags |= 1;
					d2_DialogCloseRequested = 1;
				} else {
					goto label_53a8e3;
				}
			} else if (d2_CurrentElementId == b[10]) {
				d2_SetSlotVisibility(v5, 0);
				if (d2_ChooseTutorial()) {
					d2_InitDefaultMenueProfile();
					*&gm_PlayerCount = 1;
					strcpy(g_7e1d00, "Tutorial");
					*(int*) &gm_ClientModeFlags = 0x89;
					d2_DialogCloseRequested = 1;
				} else {
label_53a8e3:
					d2_SetSlotVisibility(v5, 1);
				}
			} else if (d2_CurrentElementId == b[2]) {
				d2_SetSlotVisibility(v5, 0);
				if (d2_OpenFileSelector(0x24087, 1, str_Z_Load_INI, main_CitiesDataPath, str_INI, v7)) {
					sprintf(v8, str_s_s_2, (char *)ADDR_6A3448, v7);
					read_profile(str_A_ALLGEMEIN, str_Stadtname, str_Unknown, profileValue[0], 0x60, v8);
					main_LoadCitySelectionScene(profileValue[0], 0);
				}
				goto label_53a8e3;
			} else if (d2_CurrentElementId == b[5]) {
				d2_SetSlotVisibility(v5, 0);
				if (d2_OpenFileSelector(0x24087, 1, str_Z_Load_INI, main_CitiesDataPath, str_INI, v10)) {
					sprintf(v11, str_s_s_2, (char *)ADDR_6A3448, v10);
					read_profile(str_A_ALLGEMEIN, str_Stadtname, str_Unknown, profileValue[1], 0x60, v11);
					main_LoadCitySelectionScene(profileValue[1], 1);
				}
				d2_SetSlotVisibility(v5, 1);
			} else if (d2_CurrentElementId == b[7]) {
				d2_SetSlotVisibility(v5, 0);
				if (d2_ShowLoadGameMenu()) {
					d2_DialogCloseRequested = 1;
				}
				d2_SetSlotVisibility(v5, 1);
			} else if (d2_CurrentElementId == b[3]) {
				d2_SetSlotVisibility(v5, 0);
				if (d2_ShowChooseNetworkDialog()) {
					d2_DialogCloseRequested = 1;
				} else {
					d2_SetSlotVisibility(v5, 1);
					*(int*) &gm_ClientModeFlags = 0;
				}
			} else if (d2_CurrentElementId == b[9]) {
				d2_SetSlotVisibility(v5, 0);
				d2_ShowGraphicsOptions();
				d2_SetSlotVisibility(v5, 1);
				v29 = 1;
				if (main_PendingGfxApply != 0) {
					d2_DialogCloseRequested = 1;
				}
			} else if (d2_CurrentElementId == b[1]) {
				d2_SetSlotVisibility(v5, 0);
				d2_ShowSoundOptions();
				d2_SetSlotVisibility(v5, 1);
			} else if (d2_CurrentElementId == b[8]) {
				d2_SetSlotVisibility(v5, 0);
				d2_ShowGameOptions();
				d2_SetSlotVisibility(v5, 1);
			} else if (d2_CurrentElementId == b[6]) {
				g_774954 = 1;
				g_77496c = 1;
				d2_DialogCloseRequested = 1;
			} else if (d2_CurrentElementId == b[0]) {
				d2_ShowAmountDialog();
			} else if (d2_CurrentElementId == b[11]) {
				d2_SetSlotVisibility(v5, 0);
				if (msx_MusicEnabled != 0) {
					msx_SetFadeDuration(1000);
					msx_StartTrack(str_cd2_ZumGutenEnd_mp3, 1);
				}
				d2_ShowCreditsScreen();
				d2_SetSlotVisibility(v5, 1);
				if (msx_MusicEnabled != 0) {
					msx_SetFadeDuration(1000);
					msx_StartTrackInternal(main_MenuMusicTrack, 1);
				}
			}
		}
		if (*(unsigned char*) &io_LastKeyScancode == 1) {
			g_77496c = 1;
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int)(void *)main_Menue, 0x24087) != 0);
	d2_ClearRadioGroup(v28);
	d2_DestroyForm(v15);
	d2_ClearScreen();
	d3_SelectSceneContext(0, 0);
	d3_ClearSceneState();
	d3_SelectSceneContext(1, 0);
	d3_ClearSceneState();
	msx_SetFadeDuration(1000);
	v15 = main_MenuMusicTrack;
	if (v15 != 0) {
		msx_StopTrack(v15, 1);
		d2_SuppressOverlay = 1;
		while (*(char *)(main_MenuMusicTrack + 0x104)) {
			main_RunFrameLoop(0, main_LoopFlags);
		}
		Sleep(1000);
	}
	msx_SetFadeDuration(5000);
}
