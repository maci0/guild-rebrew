#include "Develop/Units/Msx/msx.h"

#include <stdio.h>
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

int __cdecl d2_LoadForm(int, int, char*);
float __cdecl eval_ObjektPreis2Credits(int, int);
void __cdecl main_PreloadSound(char*);
void __cdecl hmt_CreateBinaryFile(void);
void __cdecl gm_LoadHistoricalTable(void);
void __cdecl main_RunFrameLoop(int, int);

#if defined(REBREW_GOLD)

typedef struct {
	int image;
	int window;
	char pad8[0x2ac - 8];
} Screen;

#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/d2.v1/client_sprites.h"

extern int main_SoundEnabledInitFlag;
extern int d2_SuppressOverlay;
extern char str_project_game[];
extern Screen g_fb1024[];
extern Slot_f8f110 g_f8f110[];
extern short d2_ScreenHeight;
extern short d2_ViewportWidth;
extern char g_75e760[];
extern int d3snd_SoundEnabled;
extern int msx_MusicEnabled;
extern int d3snd_SystemSampleBank;
extern char main_IniDirPath[];
extern int ahm_ReloadProtoParam_2;
extern int ahm_ReloadProtoFlag;
extern char d2_MenuPlayerSetup[];
extern unsigned char main_WindowActivated;
extern int d3e_EventHandlerResolver;
#include "Develop/Units/d3/d3_animation.h"

void __cdecl fcn_0042cbc0(char*, int);
int __cdecl txt_LoadTextDefinitionList(char*);
void __cdecl ReportClientMessage(char*);
void __cdecl txt_ResetHistoryTextBanks(void);
void __cdecl d2_ResetDisplaySurface(void);
void __cdecl d2_CenterWindowAxes(int, int);
void __cdecl d2_MoveElement(int, short, int);
void __cdecl io_AppendText(int, char*);
void __cdecl nt_ConnectToHost(int, int);
void __cdecl cm_ResetCommandQueue(void);
void __cdecl gm_InitializeGameTables(char*);
void __cdecl msx_InitAIL(void);
int __cdecl sb_Init(int, int, int, int, int);
void __cdecl d3snd_InitSoundSources(int);
void __cdecl d3sndw_Init(int);
int __cdecl sb_LoadSampleBankFromFile(char*, int);
void __cdecl msx_InitDrivers(int, int, int);
void __cdecl main_InitFrameRateTimer(void);
void __cdecl d3_ResetSceneContextIndices(void);
void __cdecl ch_InitActionQueue(void);
void __cdecl d3_InitSnowMipMaps(void);
void __cdecl ai_InitGoodsAndContext(void);
void __cdecl ahm_ReloadAlchemyPrototypes(int);
void __cdecl d2_FreeWindowSlot(int);
unsigned char* __cdecl d2_CreateOverlaySprite(int, int, int, int, char*, int, int);
void __cdecl evt_InitScriptEngine(void);
void __cdecl fcn_0042b700(void);
void __cdecl main_DrainWindowMessages(void);

/* ADDRESS: GOLD 0x005321c0 */
int __cdecl main_OpenEngine(void)
{
	char ini[0x104];
	char path[0x104];
	int n;
	int screen;
	unsigned char* fade;

	d2_SuppressOverlay = 1;
	if (main_SoundEnabledInitFlag != 0) {
		sprintf(path, "%s%s", str_project_game, "die_gilde_add_on_text.def");
		fcn_0042cbc0(path, 0);
	} else {
		sprintf(path, "%s%s", str_project_game, "die_gilde_add_on_text.def");
		if (txt_LoadTextDefinitionList(path) == 0) {
			ReportClientMessage("main_OpenEngine(): could not open txt-engine!");
		}
	}
	txt_ResetHistoryTextBanks();
	d2_ResetDisplaySurface();
	screen = d2_LoadForm(0, 0, "Misc\\Loading_main");
	d2_CenterWindowAxes(g_fb1024[screen].image, 3);
	d2_MoveElement(0, d2_ScreenHeight - ((GOLD_GUI_WINDOW*) ((char*) g_f8f110 + 0x10))[g_fb1024[screen].window].height - 0x30,
		((GOLD_GUI_WINDOW*) ((char*) g_f8f110 + 0x10))[g_fb1024[screen].window].id);
	d2_CenterWindowAxes(g_fb1024[screen].window, 1);
	io_AppendText(0x73, g_75e760);
	nt_ConnectToHost(0, 0);
	cm_ResetCommandQueue();
	main_ClearStartupBuffer();
	sprintf(path, "%sdata\\", str_project_game);
	gm_InitializeGameTables(path);
	gm_ResetSlot170Table();
	init_LoadCharacterNames();
	ls_FreeList774a78();
	eval_ObjektPreis2Credits(0x1d5, 100);
	eval_ObjektPreis2Credits(0x1d7, 100);
	eval_ObjektPreis2Credits(0x1d4, 100);
	eval_ObjektPreis2Credits(0x1da, 100);
	eval_ObjektPreis2Credits(0x1d9, 100);
	eval_ObjektPreis2Credits(0x1d6, 100);
	eval_ObjektPreis2Credits(0x1d8, 100);
	if (d3snd_SoundEnabled != 0) {
		msx_InitAIL();
		if (sb_Init(10000000, 0x30, 2, 0x10, 44100) != 0) {
			d3snd_SoundEnabled = 0;
			msx_MusicEnabled = 0;
		}
		d3snd_InitSoundSources(0x40);
		d3sndw_Init(0x30);
		sprintf(path, "%ssfx\\", str_project_game);
		sb_SetSampleBasePath(path);
		d3snd_SystemSampleBank = sb_LoadSampleBankFromFile("system.sbf", 0);
		sprintf(ini, "%s\\include_sfx.ini", main_IniDirPath);
		main_PreloadSound(ini);
	}
	if (msx_MusicEnabled != 0) {
		msx_InitDrivers(2, 0x10, 44100);
		sprintf(path, "%smsx\\", str_project_game);
		SetTrackPath(path);
	}
	msx_ApplyAudioSettings();
	main_InitFrameRateTimer();
	d3_ResetSceneContextIndices();
	ch_InitActionQueue();
	d3_InitSnowMipMaps();
	ai_InitGoodsAndContext();
	ahm_ReloadAlchemyPrototypes(ahm_ReloadProtoParam_2);
	if (ahm_ReloadProtoFlag != 0) {
		hmt_CreateBinaryFile();
	}
	ahm_ReloadProtoFlag = 0;
	gm_LoadHistoricalTable();
	cut_InitCombatActionWeights();
	d2_FreeWindowSlot(screen);
	fade = d2_CreateOverlaySprite(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x5a, 1);
	while ((*fade & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
	}
	d2_FreeOverlaySprite(fade);
	n = 0x8c;
	/*
	 * The reference zero-fills with the hand-written block-fill prelude no
	 * msvc6 C spelling emits (archived docs/codegen-walls.md 6b).
	 */
	__asm {
		mov edi, offset d2_MenuPlayerSetup
		mov ebx, n
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L1
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L1:
		add ecx, ebx
		rep stosb
	}
	main_WindowActivated = 1;
	evt_InitScriptEngine();
	evt_RegisterCoreCommands();
	evt_RegisterSceneCommands();
	ch_RegisterScriptCommands();
	evt_RegisterSoundCommands();
	d3e_EventHandlerResolver = (int) fcn_0042b700;
	d3_AnimCacheBudget = 0x400000;
	gm_ApplyGameSettings();
	main_DrainWindowMessages();
	return 1;
}

#else

typedef struct {
	int image;
	int window;
	char pad8[0x2bc - 8];
} Screen;

#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Error/error_message.h"

extern int main_SoundEnabledInitFlag;
extern char str_project_game[];
extern Page_1038144 d2_FormPageWindows[];
extern Win_1015f40 d2_Windows[0x60];
extern int d2_ScreenHeight;
extern int d2_ViewportWidth;
extern char g_7e25a0[];
extern char* d3snd_SystemSampleBank;
extern char main_IniDirPath[];
extern int ahm_ReloadProtoParam;
extern int ahm_ReloadProtoFlag;
extern char d2_MenuPlayerSetup[];
extern char main_WindowActivated;
extern int d3e_EventHandlerResolver;
extern unsigned int d3_AnimCacheBudget;

void __cdecl txt_OpenText(char*, int);
int __cdecl txt_LoadTextFileDefinition(char*);
void __cdecl txt_ResetHistoryTextBanks(void);
void __cdecl d2_ClearScreen(void);
void __cdecl d2_PositionWindow(int, int);
void __cdecl d2_PositionControl(int, int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl nt_ConnectTcp(int, int);
void __cdecl cm_ResetCommandQueue(void);
void __cdecl gm_InitGameData(char*);
void __cdecl msx_InitAIL(void);
int __cdecl sb_Init(int, int, int, int, int);
void __cdecl d3snd_InitSources(int);
void __cdecl d3sndw_Init(int);
int __cdecl sb_LoadSampleBank(char*, int);
void __cdecl msx_InitDrivers(int, int, int);
void __cdecl main_InitFrameProfile(void);
void __cdecl d3_ResetSceneContextIndices(void);
int __cdecl ch_InitActionQueue(void);
void __cdecl d3_InitRenderVertexBuffers(void);
void __cdecl ai_InitContextAndGoodsLists(void);
void __cdecl ahm_ReloadAlchemyPrototypes(int);
void __cdecl d2_DestroyForm(int);
unsigned char* __cdecl d2_StartScreenFade(int, int, int, int, char*, int, int);
void __cdecl d2_ReleaseOverlaySprite(unsigned char*);
void __cdecl evt_AllocScriptEngineBuffers(void);
void __cdecl evt_GetLoadAndRunGfxScriptFunc(void);
int __cdecl main_PumpWindowMessages(void);

/* ADDRESS: GOLDTL 0x00538d00 */
/* ADDRESS: GOLDDE 0x00520500 */
int __cdecl main_OpenEngine(void)
{
	char ini[0x104];
	char path[0x104];
	int n;
	int screen;
	unsigned char* fade;

	d2_SuppressOverlay = 1;
	if (main_SoundEnabledInitFlag != 0) {
		sprintf(path, "%s%s", str_project_game, "die_gilde_add_on_text.def");
		txt_OpenText(path, 0);
	} else {
		sprintf(path, "%s%s", str_project_game, "die_gilde_add_on_text.def");
		if (txt_LoadTextFileDefinition(path) == 0) {
			ReportClientMessage("main_OpenEngine(): could not open txt-engine!");
		}
	}
	txt_ResetHistoryTextBanks();
	d2_ClearScreen();
	screen = d2_LoadForm(0, 0, "Misc\\Loading_main");
	d2_PositionWindow(((Screen*)d2_FormPageWindows)[screen].image, 3);
	d2_PositionControl(0, d2_ScreenHeight - ((D2_WIN*)d2_Windows)[((Screen*)d2_FormPageWindows)[screen].window].height - 0x30,
		((D2_WIN*)d2_Windows)[((Screen*)d2_FormPageWindows)[screen].window].slot);
	d2_PositionWindow(((Screen*)d2_FormPageWindows)[screen].window, 1);
#if defined(REBREW_GOLDDE)
	io_AppendText("$ADie Gilde - Gold Edition - Version 2.05$X");
#else
	io_AppendText((char*)0x73, g_7e25a0);
#endif
	nt_ConnectTcp(0, 0);
	cm_ResetCommandQueue();
	main_ClearStartupBuffer();
	sprintf(path, "%sdata\\", str_project_game);
	gm_InitGameData(path);
	gm_ResetSlot170Table();
	init_LoadCharacterNames();
	ls_FreeList774a78();
	eval_ObjektPreis2Credits(0x1d5, 100);
	eval_ObjektPreis2Credits(0x1d7, 100);
	eval_ObjektPreis2Credits(0x1d4, 100);
	eval_ObjektPreis2Credits(0x1da, 100);
	eval_ObjektPreis2Credits(0x1d9, 100);
	eval_ObjektPreis2Credits(0x1d6, 100);
	eval_ObjektPreis2Credits(0x1d8, 100);
	if (d3snd_SoundEnabled != 0) {
		msx_InitAIL();
		if (sb_Init(10000000, 0x30, 2, 0x10, 44100) != 0) {
			d3snd_SoundEnabled = 0;
			msx_MusicEnabled = 0;
		}
		d3snd_InitSources(0x40);
		d3sndw_Init(0x30);
		sprintf(path, "%ssfx\\", str_project_game);
		sb_SetSampleBasePath(path);
		(*(int*)&d3snd_SystemSampleBank) = sb_LoadSampleBank("system.sbf", 0);
		sprintf(ini, "%s\\include_sfx.ini", main_IniDirPath);
		main_PreloadSound(ini);
	}
	if (msx_MusicEnabled != 0) {
		msx_InitDrivers(2, 0x10, 44100);
		sprintf(path, "%smsx\\", str_project_game);
		SetTrackPath(path);
	}
	msx_ApplyAudioSettings();
	main_InitFrameProfile();
	d3_ResetSceneContextIndices();
	ch_InitActionQueue();
	d3_InitRenderVertexBuffers();
	ai_InitContextAndGoodsLists();
	ahm_ReloadAlchemyPrototypes(ahm_ReloadProtoParam);
	if (ahm_ReloadProtoFlag != 0) {
		hmt_CreateBinaryFile();
	}
	ahm_ReloadProtoFlag = 0;
	gm_LoadHistoricalTable();
	cut_InitCombatActionWeights();
	d2_DestroyForm(screen);
	fade = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x5a, 1);
	while ((*fade & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
	}
	d2_ReleaseOverlaySprite(fade);
	n = 0x8c;
	/*
	 * The reference zero-fills with the hand-written block-fill prelude no
	 * msvc6 C spelling emits (archived docs/codegen-walls.md 6b).
	 */
	__asm {
		mov edi, offset d2_MenuPlayerSetup
		mov ebx, n
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L1
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L1:
		add ecx, ebx
		rep stosb
	}
	(*(unsigned char*)&main_WindowActivated) = 1;
	evt_AllocScriptEngineBuffers();
	evt_RegisterCoreCommands();
	evt_RegisterSceneCommands();
	ch_RegisterScriptCommands();
	evt_RegisterSoundCommands();
	d3e_EventHandlerResolver = (int) evt_GetLoadAndRunGfxScriptFunc;
	(*(int*)&d3_AnimCacheBudget) = 0x400000;
	gm_ApplyGameSettings();
	main_PumpWindowMessages();
	return 1;
}

#endif
