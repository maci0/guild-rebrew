#include "Develop/Units/Msx/msx.h"

#include <stdio.h>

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

extern int g_774818;
extern unsigned char g_77534c;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char g_6a3550[];
#include "Develop/client_types.h"
extern Page_1038144 d2_FormPageWindows[];
extern Win_1015f40 d2_Windows[0x60];
extern int d2_ScreenHeight;
extern int g_1040494;
extern char g_7e25a0[];
extern char* g_7747b8;
extern char g_7e2080[];
extern int g_774820;
extern int g_774824;
extern char g_7e23e0[];
extern char g_774944;
extern int g_67a590;
extern unsigned int g_67a0d8;

void txt_OpenText(char*, int);
int txt_LoadTextFileDefinition(char*);
#include "Develop/Units/Error/error_message.h"
void txt_ResetHistoryTextBanks(void);
void d2_ClearScreen(void);
int d2_LoadForm(int, int, char*);
void d2_PositionWindow(int, int);
void d2_PositionControl(int, int, int);
int io_AppendText(char*, ...);
void nt_ConnectTcp(int, int);
void cm_ResetCommandQueue(void);
void main_ClearStartupBuffer(void);
void gm_InitGameData(char*);
void gm_ResetSlot170Table(void);
void init_LoadCharacterNames(void);
void ls_FreeList774a78(void);
float eval_ObjektPreis2Credits(int, int);
void msx_InitAIL(void);
int sb_Init(int, int, int, int, int);
void d3snd_InitSources(int);
void d3sndw_Init(int);
void sb_SetSampleBasePath(char*);
int sb_LoadSampleBank(char*, int);
void main_PreloadSound(char*);
void msx_InitDrivers(int, int, int);
void msx_ApplyAudioSettings(void);
void main_InitFrameProfile(void);
void d3_ResetSceneContextIndices(void);
int ch_InitActionQueue(void);
void d3_InitRenderVertexBuffers(void);
void ai_InitContextAndGoodsLists(void);
void ahm_ReloadAlchemyPrototypes(int);
void hmt_CreateBinaryFile(void);
void gm_LoadHistoricalTable(void);
void cut_InitCombatActionWeights(void);
void d2_DestroyForm(int);
unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
void main_RunFrameLoop(int, int);
void d2_ReleaseOverlaySprite(unsigned char*);
void evt_AllocScriptEngineBuffers(void);
void evt_RegisterCoreCommands(void);
void evt_RegisterSceneCommands(void);
void ch_RegisterScriptCommands(void);
void evt_RegisterSoundCommands(void);
void evt_GetLoadAndRunGfxScriptFunc(void);
void gm_ApplyGameSettings(void);
int main_PumpWindowMessages(void);
#include <windows.h>
#include <stdlib.h>
#include <string.h>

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

extern char* fcn_0064e790(char* s, int c);
extern int atoi(char* s);
extern int gm_RandomMod(int n);
extern int gm_FindHeadIconIndex(char* name);
extern void hst_SetHistoryScrollModeFlag(unsigned char v);
extern void main_LoadMessageFilterMask(char* ini);
extern int main_CheckExistingInstance(void** handle);
extern int main_CreateWindow(HINSTANCE inst, int unused, int windowed);
extern int main_InitRuntime(void);
extern void main_PlayIntroMovies(void);
extern int main_CreateGameWindowAndDevice(int topmost);
extern int main_OpenEngine(void);
extern void main_ShutdownEngine(void);
extern void main_ShutdownSubsystems(void);
extern int main_PumpWindowMessages(void);
extern void main_Menue(void);
extern void main_SetLanguageByName(char* language);
extern Rec6* gm_GetStatRecord(Rec6* dst, int idx);
extern void main_RunGameLoop(int v);
extern void main_SetScreensaverActive(void* p);
extern int d2_DialogCloseRequested;
extern short nt_ServerPort;
extern int main_IniTextureDivider;
extern char main_IniLanguage[64];
extern int main_IsWindowsNT;
extern int main_QuitAppFlag;
extern int main_ScreensaverWasActive;
extern char nt_IniHostName[128];
extern char str_patrizier_MANN2[16];

int main_OpenEngine(void);
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0053cf50 */
int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command, int show)
{
    return 0;
}
#else
extern char main_AppInstance[];
extern int main_ShowIntroFlag;
extern char str_BERUF[8];
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x52b320: addresses read from its body (D18) */
#define ADDR_7E23E3 0x64e85c
#define ADDR_7E2434 0x78a76e
#else
#define ADDR_7E23E3 0x7e23e3
#define ADDR_7E2434 0x7e2434
#endif
/* ADDRESS: GOLDTL 0x00544c50 */
/* ADDRESS: GOLDDE 0x0052b320 */
int WINAPI WinMain(void *instance, void *previous, char *command, int show)
{
	char text[0x100];
	char pbuf[0x8c];
	void *mutex;
	int server;
	int windowed;
	char *p;
	char *e;
	char *q;
	int i;
	int n;
	int mode;
	int val;

	server = 0;
	*(void**) main_AppInstance = instance;
	{
	OSVERSIONINFOA os;
	os.dwOSVersionInfoSize = sizeof(os);
	GetVersionExA(&os);
	main_IsWindowsNT = (os.dwPlatformId != 1);
	}

	GetModuleFileNameA(*(HMODULE*) main_AppInstance, (char*) 0x7e22c0, 0x104);
	strcpy((char*) 0x7e2080, (char*) 0x7e22c0);
	p = strrchr((char*) 0x7e2080, 0x5c);
	*p = 0;
	p = strrchr((char*) 0x7e22c0, 0x5c) + 1;
	strcpy(p, "game.INI");

	main_LoadMessageFilterMask((char*) 0x7e22c0);

	GetPrivateProfileStringA("Network", "Server", "Server\\Server.dll", (char*) 0x7e1be0, 0x104, (char*) 0x7e22c0);
	strcpy((char*) 0x7e25e0, (char*) 0x7e1be0);
	p = strrchr((char*) 0x7e25e0, 0x5c);
	*p = 0;
	_strupr(command);

	main_IniTextureDivider = GetPrivateProfileIntA("Gfx", "TextureDivider", 0, (char*) 0x7e22c0);
	msx_MusicEnabled = GetPrivateProfileIntA("Sound", "msx", 0, (char*) 0x7e22c0);
	*(int*) 0x6a3444 = GetPrivateProfileIntA("Sound", "ambient", 0, (char*) 0x7e22c0);
	d3snd_SoundEnabled = GetPrivateProfileIntA("Sound", "sfx", 0, (char*) 0x7e22c0);
	*(int*) 0x774938 = GetPrivateProfileIntA("Sound", "weather", 1, (char*) 0x7e22c0);

	GetPrivateProfileStringA("General", "Bildmodus", "FULLSCREEN", text, 0x100, (char*) 0x7e22c0);
	_strupr(text);
	windowed = (memcmp(text, (void*) 0x6a46cc, 0xd) == 0);
	if (strstr(command, (char*) 0x6a46cc) != 0)
		windowed = 1;
	if (strstr(command, (char*) 0x6a46f0) != 0)
		windowed = 0;

	GetPrivateProfileStringA("General", "GfxPath", "\\project\\gfx\\", (char*) 0x6a3448, 0x104, (char*) 0x7e22c0);
	GetPrivateProfileStringA("General", "GamePath", "\\project\\game\\", (char*) 0x6a3550, 0x104, (char*) 0x7e22c0);
	GetPrivateProfileStringA("General", "MoviePath", "\\project\\movie\\", (char*) 0x6a3658, 0x104, (char*) 0x7e22c0);
	GetPrivateProfileStringA("General", "Language", "german", main_IniLanguage, 0x40, (char*) 0x7e22c0);
	main_SetLanguageByName(main_IniLanguage);
	main_ShowIntroFlag = GetPrivateProfileIntA("General", "show_intro", 0, (char*) 0x7e22c0);
	g_77534c = GetPrivateProfileIntA("Gfx", "cur_res", 0, (char*) 0x7e22c0);
	i = g_77534c;
	q = (char*) 0x6acf68 + i * 8;
	*(int*) 0x6acf80 = *(int*) q;
	*(int*) 0x6acf84 = *(int*) (q + 4);
	if (strstr(command, (char*) 0x6a4648) != 0)
		*(int*) 0x7747fc = 1;

	GetPrivateProfileStringA("General", "Stadt", "Augsburg", (char*) 0x7e1d00, 0x40, (char*) 0x7e22c0);
	GetPrivateProfileStringA("Network", "Host", "128.0.0.1", nt_IniHostName, 0x80, (char*) 0x7e22c0);
	*(int*) &nt_ServerPort = GetPrivateProfileIntA("Network", "Port", 0x1d6b, (char*) 0x7e22c0);

	p = strstr(command, (char*) 0x6a4618);
	if (p != 0) {
		p += 7;
		e = fcn_0064e790(p, 0x22);
		q = (char*) 0x7e1d00;
		if (e != 0) {
			while (e > p)
				*q++ = *p++;
		}
		*q = 0;
	}

	p = strstr(command, str_BERUF);
	if (p != 0) {
		p += 7;
		e = fcn_0064e790(p, 0x22);
		q = (char*) 0x774828;
		if (e != 0) {
			while (p < e)
				*q++ = *p++;
		}
		*q = 0;
	}

	p = strstr(command, (char*) 0x6a4608);
	if (p != 0) {
		p += 4;
		e = fcn_0064e790(p, 0x22);
		q = nt_IniHostName;
		if (e != 0) {
			while (p < e)
				*q++ = *p++;
		}
		*q = 0;
		server = 1;
	} else {
		n = server;
	}

	p = strstr(command, (char*) 0x6a4600);
	if (p != 0) {
		p += 6;
		e = fcn_0064e790(p, 0x22);
		if (e != 0 && p < e) {
			i = e - p;
			memcpy(pbuf, p, i);
			pbuf[i] = 0;
		} else {
			pbuf[0] = 0;
		}
		*(int*) &nt_ServerPort = atoi(pbuf);
	}

	if (main_CheckExistingInstance(&mutex) != 0)
		exit(1);

	if (main_CreateWindow((HINSTANCE) instance, show, windowed) == 0) {
		main_ShutdownEngine();
		return 0;
	}
	if (main_InitRuntime() == 0) {
		main_ShutdownEngine();
		return 0;
	}
	if (main_ShowIntroFlag != 0)
		main_PlayIntroMovies();
	if (main_CreateGameWindowAndDevice(windowed) == 0) {
		main_ShutdownEngine();
		return 0;
	}
	if (main_OpenEngine() == 0) {
		main_ShutdownEngine();
		return 0;
	}

	mode = 9;
	val = 0x59a;
	do {
		if (*(int*) 0x7747ec != 0) {
			n = 0x38;
			if (*(char*) 0x774828 != 0) {
				for (i = 0; i < 0x5f; i++) {
					if (strcmpi((char*) 0x774828, *(char**) (0x14a57e0 + i * 4)) == 0) {
						n = i;
						break;
					}
				}
			}
			*(int*) &gm_ClientModeFlags = mode;
			*(char*) 0x7e23e0 = (gm_RandomMod(0x5f) + 1);
			*(char*) 0x7e23e1 = (gm_RandomMod(0x5f) + 1);
			*(char*) ADDR_7E23E3 = n;
			*(char*) 0x7e23e2 = 0x12;
			*(int*) 0x7e23e4 = val;
			*(char*) 0x7e23e8 = 0;
			*(char*) 0x7e23e9 = 1;
			strcpy((char*) 0x7e23ea, "Tobias");
			strcpy((char*) 0x7e240a, "Severin");
			*(int*) 0x7e2468 = gm_FindHeadIconIndex(str_patrizier_MANN2) + 0x639;
			p = (char*) gm_GetStatRecord((Rec6*) (pbuf + 4), (int) *(unsigned char*) ADDR_7E23E3);
			*(int*) 0x7e2430 = *(int*) p;
			*(short*) pbuf = *(short*) (p + 4);
			*(char*) ADDR_7E2434 = *(short*) pbuf;
			*(char*) 0x7e2433 = 0xa8;
			*(char*) 0x7e2430 = 0;
			*(char*) 0x7e2431 = 0;
			hst_SetHistoryScrollModeFlag(1);
		} else if (server != 0) {
			*(int*) &gm_ClientModeFlags = 5;
		} else {
			main_Menue();
			if (*(int*) 0x77495c != 0) {
				main_ShutdownSubsystems();
				main_PumpWindowMessages();
				if (main_CreateGameWindowAndDevice(windowed) == 0) {
					main_ShutdownEngine();
					return 0;
				}
				*(int*) 0x77495c = server;
				main_PumpWindowMessages();
			}
		}
		main_QuitAppFlag = 1;
		if (*(int*) &gm_ClientModeFlags != 0 && *(int*) 0x77496c == 0) {
			do {
				main_RunGameLoop(0);
			} while (main_QuitAppFlag != 0);
		}
		if (*(int*) 0x7747ec != 0 || server != 0)
			*(int*) 0x77496c = 1;
		d2_DialogCloseRequested = 0;
		*(int*) 0x774650 = 0;
	} while (*(int*) 0x77496c == 0);

	main_ShutdownEngine();
	if (main_ScreensaverWasActive != 0)
		main_SetScreensaverActive((void*) 1);
	return 1;
}
#endif
