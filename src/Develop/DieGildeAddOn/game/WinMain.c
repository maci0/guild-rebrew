#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/Msx/msx.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/net/net.h"

#include <stdio.h>
/* clang-format on */

typedef struct {
	int image;
	int window;
	char pad8[0x2bc - 8];
} Screen;

typedef struct {
	char pad0[0x10];
	int height;
	char pad14[0x27c - 0x14];
	int id;
	char pad280[0x3cc - 0x280];
} Window;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
/* clang-format on */

void txt_OpenText(char*, int);
int txt_LoadTextFileDefinition(char*);
/* clang-format off */
#include "Develop/Units/Error/error_message.h"
/* clang-format on */
void txt_ResetHistoryTextBanks(void);
int d2_LoadForm(int, int, char*);
void d2_PositionWindow(int, int);
void d2_PositionControl(int, int, int);
int io_AppendText(char*, ...);
void nt_ConnectTcp(int, int);
void cm_ResetCommandQueue(void);
void gm_InitGameData(char*);
float eval_ObjektPreis2Credits(int, int);
void msx_InitAIL(void);
int sb_Init(int, int, int, int, int);
void d3snd_InitSources(int);
void d3sndw_Init(int);
int sb_LoadSampleBank(char*, int);
void main_PreloadSound(char*);
void msx_InitDrivers(int, int, int);
void d3_ResetSceneContextIndices(void);
int ch_InitActionQueue(void);
void d3_InitRenderVertexBuffers(void);
void ai_InitContextAndGoodsLists(void);
void ahm_ReloadAlchemyPrototypes(int);
void hmt_CreateBinaryFile(void);
void gm_LoadHistoricalTable(void);
void d2_DestroyForm(int);
unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
void main_RunFrameLoop(int, int);
void d2_ReleaseOverlaySprite(unsigned char*);
void evt_AllocScriptEngineBuffers(void);
void evt_GetLoadAndRunGfxScriptFunc(void);
int main_PumpWindowMessages(void);
/* clang-format off */
#include <windows.h>
#include <stdlib.h>
#include <string.h>
/* clang-format on */

typedef struct rec6 {
	short w[3];
} Rec6;

typedef struct str9 {
	char b[9];
} Str9;

typedef struct str8 {
	char b[8];
} Str8;

typedef struct str7 {
	char b[7];
} Str7;

extern int atoi(char* s);
extern int gm_RandomMod(int n);
extern int gm_FindHeadIconIndex(char* name);
extern void hst_SetHistoryScrollModeFlag(unsigned char v);
extern int main_CreateWindow(HINSTANCE inst, int unused, int windowed);
extern int main_InitRuntime(void);
extern int main_CreateGameWindowAndDevice(int topmost);
extern void main_SetLanguageByName(char* language);
extern Rec6* gm_GetStatRecord(Rec6* dst, int idx);
extern void main_RunGameLoop(int skipBuildingInit);
extern void main_SetScreensaverActive(void* p);
extern short nt_ServerPort;
extern char str_patrizier_MANN2[16];

extern char str_BERUF[8];
#if defined(REBREW_GOLD)
#define ADDR_7E23E3 0x75e5a3
#define ADDR_7E2434 0x75e5f4
#define ADDR_6A3444 0x62458c
#define ADDR_6A3448 0x624590
#define ADDR_6A3550 0x624698
#define ADDR_6A3658 0x6247a0
#define ADDR_6A4600 0x6255cc
#define ADDR_6A4608 0x6255d4
#define ADDR_6A4618 0x6255e4
#define ADDR_6A4648 0x625614
#define ADDR_6A46CC 0x5fc2b8
#define ADDR_6A46F0 0x5fc2ac
#define ADDR_6ACF68 0x62d7b8
#define ADDR_6ACF6C 0x62d7bc
#define ADDR_6ACF80 0x62d7d0
#define ADDR_6ACF84 0x62d7d4
#define ADDR_774650 0x6f229c
#define ADDR_7747EC 0x6f2434
#define ADDR_7747FC 0x6f2444
#define ADDR_774828 0x6f2470
#define ADDR_774938 0x6f2580
#define ADDR_77495C 0x6f25a4
#define ADDR_77496C 0x6f25b4
#define ADDR_7E1BE0 0x75dda0
#define ADDR_7E1D00 0x75dec0
#define ADDR_7E2080 0x75e240
#define ADDR_7E22C0 0x75e480
#define ADDR_7E23E0 0x75e5a0
#define ADDR_7E23E1 0x75e5a1
#define ADDR_7E23E2 0x75e5a2
#define ADDR_7E23E4 0x75e5a4
#define ADDR_7E23E8 0x75e5a8
#define ADDR_7E23E9 0x75e5a9
#define ADDR_7E23EA 0x75e5aa
#define ADDR_7E240A 0x75e5ca
#define ADDR_7E2430 0x75e5f0
#define ADDR_7E2431 0x75e5f1
#define ADDR_7E2433 0x75e5f3
#define ADDR_7E2468 0x75e628
#define ADDR_7E25E0 0x75e7a0
#define ADDR_14A57E0 0x143a680
#else
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x52b320: addresses read from its body (D18) */
#define ADDR_7E23E3 0x64e85c
#define ADDR_7E2434 0x78a76e
#else
#define ADDR_7E23E3 0x7e23e3
#define ADDR_7E2434 0x7e2434
#endif
#define ADDR_6A3444 0x6a3444
#define ADDR_6A3448 0x6a3448
#define ADDR_6A3550 0x6a3550
#define ADDR_6A3658 0x6a3658
#define ADDR_6A4600 0x6a4600
#define ADDR_6A4608 0x6a4608
#define ADDR_6A4618 0x6a4618
#define ADDR_6A4648 0x6a4648
#define ADDR_6A46CC 0x6a46cc
#define ADDR_6A46F0 0x6a46f0
#define ADDR_6ACF68 0x6acf68
#define ADDR_6ACF6C 0x6acf6c
#define ADDR_6ACF80 0x6acf80
#define ADDR_6ACF84 0x6acf84
#define ADDR_774650 0x774650
#define ADDR_7747EC 0x7747ec
#define ADDR_7747FC 0x7747fc
#define ADDR_774828 0x774828
#define ADDR_774938 0x774938
#define ADDR_77495C 0x77495c
#define ADDR_77496C 0x77496c
#define ADDR_7E1BE0 0x7e1be0
#define ADDR_7E1D00 0x7e1d00
#define ADDR_7E2080 0x7e2080
#define ADDR_7E22C0 0x7e22c0
#define ADDR_7E23E0 0x7e23e0
#define ADDR_7E23E1 0x7e23e1
#define ADDR_7E23E2 0x7e23e2
#define ADDR_7E23E4 0x7e23e4
#define ADDR_7E23E8 0x7e23e8
#define ADDR_7E23E9 0x7e23e9
#define ADDR_7E23EA 0x7e23ea
#define ADDR_7E240A 0x7e240a
#define ADDR_7E2430 0x7e2430
#define ADDR_7E2431 0x7e2431
#define ADDR_7E2433 0x7e2433
#define ADDR_7E2468 0x7e2468
#define ADDR_7E25E0 0x7e25e0
#define ADDR_14A57E0 0x14a57e0
#endif
/* ADDRESS: GOLD 0x0053cf50 */
int WINAPI WinMain(void* instance, void* previous, char* command, int show)
{
	char text[0x100];
	char pbuf[0x8c];
	void* mutex;
	int server;
	int windowed;
	char* p;
	char* e;
	char* q;
	int mode;
	int val;
	int i;
	int n;

	server = 0;
	*(void**) main_AppInstance = instance;
	{
		OSVERSIONINFOA os;
		os.dwOSVersionInfoSize = sizeof(os);
		GetVersionExA(&os);
		main_IsWindowsNT = (os.dwPlatformId != 1);
	}

	GetModuleFileNameA(*(HMODULE*) main_AppInstance, (char*) ADDR_7E22C0, 0x104);
	strcpy(main_IniDirPath, io_GameIniPath);
	p = strrchr((char*) ADDR_7E2080, 0x5c);
	*p = 0;
	p = strrchr((char*) ADDR_7E22C0, 0x5c) + 1;
	strcpy(p, "game.INI");

	main_LoadMessageFilterMask((char*) ADDR_7E22C0);

	GetPrivateProfileStringA(
		"Network",
		"Server",
		"Server\\Server.dll",
		(char*) ADDR_7E1BE0,
		0x104,
		(char*) ADDR_7E22C0
	);
#if defined(REBREW_GOLD)
	n = 0;
	do {
		((char*) ADDR_7E25E0)[n] = ((char*) ADDR_7E1BE0)[n];
	} while (((char*) ADDR_7E1BE0)[n++] != 0);
#else
	n = 0;
	do {
		((char*) ADDR_7E25E0)[n] = ((char*) ADDR_7E1BE0)[n];
	} while (((char*) ADDR_7E1BE0)[n++] != 0);
	((char*) ADDR_7E25E0)[n - 1] = 0;
#endif
	p = strrchr((char*) ADDR_7E25E0, 0x5c);
	*p = 0;
	_strupr(command);

	main_IniTextureDivider = GetPrivateProfileIntA("Gfx", "TextureDivider", 0, (char*) ADDR_7E22C0);
	msx_MusicEnabled = GetPrivateProfileIntA("Sound", "msx", 0, (char*) ADDR_7E22C0);
	*(int*) ADDR_6A3444 = GetPrivateProfileIntA("Sound", "ambient", 0, (char*) ADDR_7E22C0);
	d3snd_SoundEnabled = GetPrivateProfileIntA("Sound", "sfx", 0, (char*) ADDR_7E22C0);
	*(int*) ADDR_774938 = GetPrivateProfileIntA("Sound", "weather", 1, (char*) ADDR_7E22C0);

	GetPrivateProfileStringA("General", "Bildmodus", "FULLSCREEN", text, 0x100, (char*) ADDR_7E22C0);
	_strupr(text);
#if defined(REBREW_GOLD)
	windowed = memcmp(text, (void*) ADDR_6A46CC, 0xd) == 0 ? 1 : 3;
#else
	windowed = (memcmp(text, (void*) ADDR_6A46CC, 0xd) == 0);
#endif
	if (strstr(command, (char*) ADDR_6A46CC) != 0) {
		windowed = 1;
	}
	if (strstr(command, (char*) ADDR_6A46F0) != 0) {
#if defined(REBREW_GOLD)
		windowed = 3;
#else
		windowed = 0;
#endif
	}

	GetPrivateProfileStringA("General", "GfxPath", "\\project\\gfx\\", (char*) ADDR_6A3448, 0x104, (char*) ADDR_7E22C0);
	GetPrivateProfileStringA(
		"General",
		"GamePath",
		"\\project\\game\\",
		(char*) ADDR_6A3550,
		0x104,
		(char*) ADDR_7E22C0
	);
	GetPrivateProfileStringA(
		"General",
		"MoviePath",
		"\\project\\movie\\",
		(char*) ADDR_6A3658,
		0x104,
		(char*) ADDR_7E22C0
	);
	GetPrivateProfileStringA("General", "Language", "german", main_IniLanguage, 0x40, (char*) ADDR_7E22C0);
	main_SetLanguageByName(main_IniLanguage);
	main_ShowIntroFlag = GetPrivateProfileIntA("General", "show_intro", 0, (char*) ADDR_7E22C0);
	main_ResolutionIndex = GetPrivateProfileIntA("Gfx", "cur_res", 0, (char*) ADDR_7E22C0);
	i = main_ResolutionIndex;
	i <<= 3;
	val = *(int*) (ADDR_6ACF68 + i);
	mode = *(int*) (ADDR_6ACF6C + i);
	*(int*) ADDR_6ACF84 = mode;
	*(int*) ADDR_6ACF80 = val;
	if (strstr(command, (char*) ADDR_6A4648) != 0) {
		*(int*) ADDR_7747FC = 1;
	}

	GetPrivateProfileStringA("General", "Stadt", "Augsburg", (char*) ADDR_7E1D00, 0x40, (char*) ADDR_7E22C0);
	GetPrivateProfileStringA("Network", "Host", "128.0.0.1", nt_IniHostName, 0x80, (char*) ADDR_7E22C0);
	*(int*) &nt_ServerPort = GetPrivateProfileIntA("Network", "Port", 0x1d6b, (char*) ADDR_7E22C0);

	p = strstr(command, (char*) ADDR_6A4618);
	if (p != 0) {
		p += 7;
		q = (char*) ADDR_7E1D00;
		e = strchr(p, 0x22);
		if (e != 0) {
			while (p < e) {
				*q++ = *p++;
			}
		}
		*q = 0;
	}

	p = strstr(command, str_BERUF);
	if (p != 0) {
		p += 7;
		q = (char*) ADDR_774828;
		e = strchr(p, 0x22);
		if (e != 0) {
			while (p < e) {
				*q++ = *p++;
			}
		}
		*q = 0;
	}

	p = strstr(command, (char*) ADDR_6A4608);
	if (p != 0) {
		p += 4;
		q = nt_IniHostName;
		e = strchr(p, 0x22);
		if (e != 0) {
			while (p < e) {
				*q++ = *p++;
			}
		}
		*q = 0;
		server = 1;
	}

	p = strstr(command, (char*) ADDR_6A4600);
	if (p != 0) {
		p += 6;
		q = pbuf;
		e = strchr(p, 0x22);
		if (e != 0 && p < e) {
			i = e - p;
			memcpy(pbuf, p, i);
			q = pbuf + i;
		}
		*q = 0;
		*(int*) &nt_ServerPort = atoi(pbuf);
	}

	if (main_CheckExistingInstance(&mutex) != 0) {
		exit(1);
	}

	if (main_CreateWindow((HINSTANCE) instance, show, windowed) == 0) {
		main_ShutdownEngine();
		return 0;
	}
	else {
		if (main_InitRuntime() == 0) {
			main_ShutdownEngine();
			return 0;
		}
		if (main_ShowIntroFlag != 0) {
			main_PlayIntroMovies();
		}
		if (main_CreateGameWindowAndDevice(windowed) == 0) {
			main_ShutdownEngine();
			return 0;
		}
		if (main_OpenEngine() == 0) {
			main_ShutdownEngine();
			return 0;
		}

		val = 0x59a;
		mode = 9;
		do {
			if (*(int*) ADDR_7747EC == 0) {
				if (server == 0) {
					main_Menue();
					if (*(int*) ADDR_77495C != 0) {
						main_ShutdownSubsystems();
						main_PumpWindowMessages();
						if (main_CreateGameWindowAndDevice(windowed) == 0) {
							main_ShutdownEngine();
							return 0;
						}
						*(int*) ADDR_77495C = server;
						main_PumpWindowMessages();
					}
				}
				else {
					*(int*) &gm_ClientModeFlags = 5;
				}
			}
			else {
				n = 0x38;
				if (*(char*) ADDR_774828 != 0) {
					for (i = 0; i < 0x5f; i++) {
						if (strcmpi((char*) ADDR_774828, *(char**) (ADDR_14A57E0 + i * 4)) == 0) {
							n = i;
							break;
						}
					}
				}
				*(int*) &gm_ClientModeFlags = mode;
				*(char*) ADDR_7E23E0 = (gm_RandomMod(0x5f) + 1);
				*(char*) ADDR_7E23E1 = (gm_RandomMod(0x5f) + 1);
				*(char*) ADDR_7E23E3 = n;
				*(char*) ADDR_7E23E2 = 0x12;
				*(int*) ADDR_7E23E4 = val;
				*(char*) ADDR_7E23E8 = 0;
				*(char*) ADDR_7E23E9 = 1;
				i = gm_FindHeadIconIndex(str_patrizier_MANN2) + 0x639;
				strcpy((char*) ADDR_7E23EA, "Tobias");
				*(int*) ADDR_7E2468 = i;
				strcpy((char*) ADDR_7E240A, "Severin");
				val = *(unsigned char*) ADDR_7E23E3;
				p = (char*) gm_GetStatRecord((Rec6*) (pbuf + 4), val);
				*(int*) ADDR_7E2430 = *(int*) p;
				*(short*) pbuf = *(short*) (p + 4);
				*(char*) ADDR_7E2434 = *(short*) pbuf;
				*(char*) ADDR_7E2433 = 0xa8;
				*(char*) ADDR_7E2430 = 0;
				*(char*) ADDR_7E2431 = 0;
				hst_SetHistoryScrollModeFlag(1);
			}
			if (*(int*) &gm_ClientModeFlags != 0 && *(int*) ADDR_77496C == 0) {
				main_QuitAppFlag = 1;
				do {
					main_RunGameLoop(0);
				} while (main_QuitAppFlag != 0);
			}
			if (*(int*) ADDR_7747EC != 0 || server != 0) {
				*(int*) ADDR_77496C = 1;
			}
			d2_DialogCloseRequested = 0;
			*(int*) ADDR_774650 = 0;
		} while (*(int*) ADDR_77496C == 0);

		main_ShutdownEngine();
		if (main_ScreensaverWasActive != 0) {
			main_SetScreensaverActive((void*) 1);
		}
		return 1;
	}
}
#else
/* clang-format off */
#include "Develop/Units/Msx/msx.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/net/net.h"

#include <stdio.h>
/* clang-format on */

typedef struct {
	int image;
	int window;
	char pad8[0x2bc - 8];
} Screen;

typedef struct {
	char pad0[0x10];
	int height;
	char pad14[0x27c - 0x14];
	int id;
	char pad280[0x3cc - 0x280];
} Window;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
/* clang-format on */

void txt_OpenText(char*, int);
int txt_LoadTextFileDefinition(char*);
/* clang-format off */
#include "Develop/Units/Error/error_message.h"
/* clang-format on */
void txt_ResetHistoryTextBanks(void);
int d2_LoadForm(int, int, char*);
void d2_PositionWindow(int, int);
void d2_PositionControl(int, int, int);
int io_AppendText(char*, ...);
void nt_ConnectTcp(int, int);
void cm_ResetCommandQueue(void);
void gm_InitGameData(char*);
float eval_ObjektPreis2Credits(int, int);
void msx_InitAIL(void);
int sb_Init(int, int, int, int, int);
void d3snd_InitSources(int);
void d3sndw_Init(int);
int sb_LoadSampleBank(char*, int);
void main_PreloadSound(char*);
void msx_InitDrivers(int, int, int);
void d3_ResetSceneContextIndices(void);
int ch_InitActionQueue(void);
void d3_InitRenderVertexBuffers(void);
void ai_InitContextAndGoodsLists(void);
void ahm_ReloadAlchemyPrototypes(int);
void hmt_CreateBinaryFile(void);
void gm_LoadHistoricalTable(void);
void d2_DestroyForm(int);
unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
void main_RunFrameLoop(int, int);
void d2_ReleaseOverlaySprite(unsigned char*);
void evt_AllocScriptEngineBuffers(void);
void evt_GetLoadAndRunGfxScriptFunc(void);
int main_PumpWindowMessages(void);
/* clang-format off */
#include <windows.h>
#include <stdlib.h>
#include <string.h>
/* clang-format on */

typedef struct rec6 {
	short w[3];
} Rec6;

typedef struct rec5 {
	char b[5];
} Rec5;

typedef struct screen_size {
	int width;
	int height;
} ScreenSize;

extern int atoi(char* s);
extern int gm_RandomMod(int n);
extern int gm_FindHeadIconIndex(char* name);
extern void hst_SetHistoryScrollModeFlag(unsigned char v);
extern int main_CreateWindow(HINSTANCE inst, int unused, int windowed);
extern int main_InitRuntime(void);
extern int main_CreateGameWindowAndDevice(int topmost);
extern void main_SetLanguageByName(char* language);
extern Rec6 gm_GetStatRecord(int idx);
extern void main_RunGameLoop(int skipBuildingInit);
extern void main_SetScreensaverActive(void* p);
extern short nt_ServerPort;
extern char str_patrizier_MANN2[16];
extern char str_BERUF[8];
extern char main_GfxPath[];
extern char str_project_game[];
extern char main_CmdLineScenario[64];
extern char d2_MenuPlayerSetup[];
extern int g_6a3444;           /* 0x006a3444 */
extern ScreenSize g_6acf68[3]; /* 0x006acf68 */
extern int g_7747ec;           /* 0x007747ec */
extern char g_7e25e0[260];     /* 0x007e25e0 */

/* ADDRESS: GOLDTL 0x00544c50 */
/* ADDRESS: GOLDDETL 0x0052b320 */
/* ADDRESS: GOLDDE 0x0053ccf0 */
int WINAPI WinMain(void* instance, void* previous, char* command, int show)
{
	char pbuf[0x80];
	OSVERSIONINFOA os;
	char text[0x100];
	int server;
	int windowed;
	char* p;
	char* e;
	char* q;
	int i;
	int n;

	server = 0;
	*(void**) main_AppInstance = instance;
	os.dwOSVersionInfoSize = sizeof(os);
	GetVersionExA(&os);
	main_IsWindowsNT = (os.dwPlatformId != 1);

	GetModuleFileNameA(*(HMODULE*) main_AppInstance, io_GameIniPath, 0x104);
	strcpy(main_IniDirPath, io_GameIniPath);
	p = strrchr(main_IniDirPath, 0x5c);
	*p = 0;
	p = strrchr(io_GameIniPath, 0x5c) + 1;
	strcpy(p, "game.INI");

	main_LoadMessageFilterMask(io_GameIniPath);

	GetPrivateProfileStringA("Network", "Server", "Server\\Server.dll", nt_ServerDllPath, 0x104, io_GameIniPath);
	strcpy(g_7e25e0, nt_ServerDllPath);
	p = strrchr(g_7e25e0, 0x5c);
	*p = 0;
	_strupr(command);

	main_IniTextureDivider = GetPrivateProfileIntA("Gfx", "TextureDivider", 0, io_GameIniPath);
	msx_MusicEnabled = GetPrivateProfileIntA("Sound", "msx", 0, io_GameIniPath);
	g_6a3444 = GetPrivateProfileIntA("Sound", "ambient", 0, io_GameIniPath);
	d3snd_SoundEnabled = GetPrivateProfileIntA("Sound", "sfx", 0, io_GameIniPath);
	main_FrameSkipRenderFlag = GetPrivateProfileIntA("Sound", "weather", 1, io_GameIniPath);

	GetPrivateProfileStringA("General", "Bildmodus", "FULLSCREEN", text, 0x100, io_GameIniPath);
	_strupr(text);
#if defined(REBREW_GOLD)
	windowed = strcmp(text, "DIRECTWINDOW") == 0 ? 1 : 3;
#else
	windowed = (strcmp(text, "DIRECTWINDOW") == 0);
#endif
	if (strstr(command, "DIRECTWINDOW") != 0) {
		windowed = 1;
	}
	if (strstr(command, "FULLSCREEN") != 0) {
#if defined(REBREW_GOLD)
		windowed = 3;
#else
		windowed = 0;
#endif
	}

	GetPrivateProfileStringA("General", "GfxPath", "\\project\\gfx\\", main_GfxPath, 0x104, io_GameIniPath);
	GetPrivateProfileStringA("General", "GamePath", "\\project\\game\\", str_project_game, 0x104, io_GameIniPath);
	GetPrivateProfileStringA("General", "MoviePath", "\\project\\movie\\", main_MoviePath, 0x104, io_GameIniPath);
	GetPrivateProfileStringA("General", "Language", "german", main_IniLanguage, 0x40, io_GameIniPath);
	main_SetLanguageByName(main_IniLanguage);
	main_ShowIntroFlag = GetPrivateProfileIntA("General", "show_intro", 0, io_GameIniPath);
	main_ResolutionIndex = GetPrivateProfileIntA("Gfx", "cur_res", 0, io_GameIniPath);
	main_ScreenWidth = g_6acf68[main_ResolutionIndex].width;
	main_ScreenHeight = g_6acf68[main_ResolutionIndex].height;
	if (strstr(command, "MO_MONEY") != 0) {
		main_PostInitMenuFlag = 1;
	}

	GetPrivateProfileStringA("General", "Stadt", "Augsburg", d2_SelectedPlayerName, 0x40, io_GameIniPath);
	GetPrivateProfileStringA("Network", "Host", "128.0.0.1", nt_IniHostName, 0x80, io_GameIniPath);
	*(int*) &nt_ServerPort = GetPrivateProfileIntA("Network", "Port", 0x1d6b, io_GameIniPath);

	e = strstr(command, "STADT=\"");
	if (e != 0) {
		p = e + 7;
		q = d2_SelectedPlayerName;
		e = strchr(p, 0x22);
		if (e != 0) {
			while (p < e) {
				*q++ = *p++;
			}
		}
		*q = 0;
	}

	e = strstr(command, str_BERUF);
	if (e != 0) {
		p = e + 7;
		q = main_CmdLineScenario;
		e = strchr(p, 0x22);
		if (e != 0) {
			while (p < e) {
				*q++ = *p++;
			}
		}
		*q = 0;
	}

	e = strstr(command, "IP=\"");
	if (e != 0) {
		p = e + 4;
		q = nt_IniHostName;
		e = strchr(p, 0x22);
		if (e != 0) {
			while (p < e) {
				*q++ = *p++;
			}
		}
		*q = 0;
		server = 1;
	}

	e = strstr(command, "PORT=\"");
	if (e != 0) {
		p = e + 6;
		q = pbuf;
		e = strchr(p, 0x22);
		if (e != 0 && p < e) {
			i = e - p;
			memcpy(pbuf, p, i);
			q = pbuf + i;
		}
		*q = 0;
		*(int*) &nt_ServerPort = atoi(pbuf);
	}

	{
		void* mutex;

		if (main_CheckExistingInstance(&mutex) != 0) {
			exit(1);
		}
	}

	if (main_CreateWindow((HINSTANCE) instance, show, windowed) == 0) {
		main_ShutdownEngine();
		return 0;
	}
	if (main_InitRuntime() == 0) {
		main_ShutdownEngine();
		return 0;
	}
	if (main_ShowIntroFlag != 0) {
		main_PlayIntroMovies();
	}
	if (main_CreateGameWindowAndDevice(windowed) == 0) {
		main_ShutdownEngine();
		return 0;
	}
	if (main_OpenEngine() == 0) {
		main_ShutdownEngine();
		return 0;
	}

	do {
		if (g_7747ec == 0 && server == 0) {
			main_Menue();
			if (main_PendingGfxApply != 0) {
				main_ShutdownSubsystems();
				main_PumpWindowMessages();
				if (main_CreateGameWindowAndDevice(windowed) == 0) {
					main_ShutdownEngine();
					return 0;
				}
				main_PendingGfxApply = 0;
				main_PumpWindowMessages();
			}
		}
		else if (g_7747ec != 0) {
			Rec6 r;

			n = 0x38;
			if (main_CmdLineScenario[0] != 0) {
				for (i = 0; i < 0x5f; i++) {
					if (strcmpi(main_CmdLineScenario, txt_TextEntries[i + 304]) == 0) {
						n = i;
						break;
					}
				}
			}
			*(int*) &gm_ClientModeFlags = 9;
			d2_MenuPlayerSetup[0] = gm_RandomMod(0x5f) + 1;
			d2_MenuPlayerSetup[1] = gm_RandomMod(0x5f) + 1;
			d2_MenuPlayerSetup[3] = n;
			d2_MenuPlayerSetup[2] = 0x12;
			*(int*) (d2_MenuPlayerSetup + 4) = 0x59a;
			d2_MenuPlayerSetup[8] = 0;
			d2_MenuPlayerSetup[9] = 1;
			*(int*) (d2_MenuPlayerSetup + 0x88) = gm_FindHeadIconIndex(str_patrizier_MANN2) + 0x639;
			strcpy(d2_MenuPlayerSetup + 0xa, "Tobias");
			strcpy(d2_MenuPlayerSetup + 0x2a, "Severin");
			r = gm_GetStatRecord(*(unsigned char*) (d2_MenuPlayerSetup + 3));
			*(Rec5*) (d2_MenuPlayerSetup + 0x50) = *(Rec5*) &r;
			d2_MenuPlayerSetup[0x53] = (char) 0xa8;
			d2_MenuPlayerSetup[0x50] = 0;
			d2_MenuPlayerSetup[0x51] = 0;
			hst_SetHistoryScrollModeFlag(1);
		}
		else {
			*(int*) &gm_ClientModeFlags = 5;
		}
		main_QuitAppFlag = 1;
		if (*(int*) &gm_ClientModeFlags != 0 && main_QuitRequested == 0) {
			do {
				main_RunGameLoop(0);
			} while (main_QuitAppFlag != 0);
		}
		if (g_7747ec != 0 || server != 0) {
			main_QuitRequested = 1;
		}
		d2_DialogCloseRequested = 0;
		main_FrameLoopDepth = 0;
	} while (main_QuitRequested == 0);

	main_ShutdownEngine();
	if (main_ScreensaverWasActive != 0) {
		main_SetScreensaverActive((void*) 1);
	}
	return 1;
}
#endif
