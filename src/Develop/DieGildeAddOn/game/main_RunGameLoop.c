/*
 * Client frame loop: window/render setup, the main round loop and shutdown.
 *
 * Reconstructed from 0x5438c0..0x54474b. The body tail-jumps into the
 * shutdown path at 0x53fa80.
 */

#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/net/net.h"

#include <string.h>
__declspec(dllimport) void __stdcall Sleep(unsigned long);
__declspec(dllimport) void* __stdcall LoadLibraryA(const char*);
__declspec(dllimport) void* __stdcall GetProcAddress(void*, const char*);
__declspec(dllimport) int __stdcall FreeLibrary(void*);

extern unsigned char gm_ClientModeFlags; /* 0x007747b0 */
extern int main_LoopFlags;               /* 0x007e46ac */
#include "Develop/Units/vfs/txt_text_ids.h"
extern int main_NetworkModeGateFlag;        /* 0x007747e0 */
extern unsigned char io_OptDifficultyLevel; /* 0x0077670a */
extern int gm_DifficultyLevel;              /* 0x007747b4 */
extern int gm_CachedSeasonIndex;            /* 0x007e4314 */
extern short nt_ServerPort;                 /* 0x007e2510 */
extern int d2_SuppressOverlay;              /* 0x007725c8 */
extern int main_QuitAppFlag;                /* 0x00774958 */
extern int main_ExitGameLoopFlag;           /* 0x00774954 */
extern int gm_GameSessionRunning;           /* 0x0077497c */
extern int gm_TurnTickCounter;              /* 0x00774950 */
extern unsigned int main_PlayerTurnIndex;
#include "Develop/DieGildeAddOn/game/game_player.h" /* 0x00774970 */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
extern unsigned char nt_NetSyncFlags;                 /* 0x0077494c */
extern unsigned char ls_SaveSlotIndex;                /* 0x00773de8 */
extern unsigned char gm_ActiveTownIndex;              /* 0x00773d75 */
extern int main_MultiplayerSyncGateFlag;              /* 0x006a342c */
extern int d3_ViewportLeft_2;                         /* 0x006a3764 */
extern int d3_ViewportTop_2;                          /* 0x006a3768 */
extern int d3_ViewportRight_2;                        /* 0x006a376c */
extern int d3_ViewportBottom_2;                       /* 0x006a3770 */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h" /* 0x01040490 */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h" /* 0x01040494 */
extern int d3_ProjectionDist;                         /* 0x010432a4 */
extern int d3_ViewportZFar;                           /* 0x010421a0 */
extern int d3_ViewportZNear;                          /* 0x010529c8 */
extern int gm_BonusStartEnabled;                      /* 0x007747f8 */
extern int main_PostInitMenuFlag;                     /* 0x007747fc */
extern int g_7f3a30;                                  /* 0x007f3a30 */
extern int g_7f3a34;                                  /* 0x007f3a34 */
extern int d2_SceneOverlayModalCount;                 /* 0x00774670 */
extern int main_RoundEndRequested;                    /* 0x00774960 */
extern int ai_SysMessageRoundFlag;                    /* 0x00fb5744 */
extern int cm_SessionQuitEntityId;                    /* 0x0068a9dc */
extern int d2_LoadingScreenFormId;                    /* 0x007e1d40 */

extern char nt_LocalSessionInfo[];   /* 0x007e2520 */
extern char main_CitiesDataPath[];   /* 0x006a3778 */
extern char d2_SelectedPlayerName[]; /* 0x007e1d00 */
extern char main_GfxPath[];          /* 0x006a3448 */
extern char str_empty[];             /* 0x006b5c60 */
#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLDDE)
#define str_player_left_terminated "$3AEin Spieler hat die Partie verlassen. Das Spiel wurde beendet...$2A%ia[Okay]"
#else
#define str_player_left_terminated "$3AA player has left the game. The game was terminated...          $2A%ia[Okay]"
#endif
#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLDDE)
#define str_network_error_terminated "$3AEs trat ein Netzwerkfehler auf! Das Spiel wurde beendet...$2A%ia[Okay]"
#else
#define str_network_error_terminated "$3AA network error has occured! The game was terminated......$2A%ia[Okay]"
#endif
extern char g_7e254a[];       /* 0x007e254a */
extern char nt_IniHostName[]; /* 0x007e2000 */
extern char gm_GameTime[];    /* 0x007f4c00 */

void srv_InitBuildingTypeTable(void);
void hst_SetHistoryScrollModeFlag(int);
#if defined(REBREW_GOLDDETL)
/* The German disc check calls the return-one body at 0x529e60. */
int ai_PrivilegeAction33AlwaysAllowed(void);
#define main_CheckDisc ai_PrivilegeAction33AlwaysAllowed
#elif defined(REBREW_GOLD)
int gm_AlwaysAllowSpecialObjectUse(void);
#define main_CheckDisc gm_AlwaysAllowSpecialObjectUse
#else
int CheckGameDisc(void);
#define main_CheckDisc CheckGameDisc
#endif
void io_FormatTextBuffer(void*, int);
int d2_ShowModalMessageBox(void*, int);
void d2_RenderAndPresentFrame(void);
int d2_LoadForm(int, int, const char*);
void d2_CenterDialogWindows(int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
void nt_InitBroadcastSocket(int);
void nt_ConnectTcp(int, int);
void cm_ResetCommandQueue(void);
int d2_RunNetLobbySetup(void);
void d2_ShowLoadingScreen(void);
void d2_SetForm(int, int);
void d2_SetProgressPercent(int, int);
void main_PumpWindowMessages(void);
void gm_InitGameSession(void);
void gm_CreateSetupFamily(void);
void gm_ShutdownGameRuntime(void);
void main_FadeOutToBlack(void);
void main_ShutdownEngine(void);
void init_AllocateKind0bSceneSlot(void);
void gm_InitCityAndTradeState(unsigned char);
void init_LocalData(void);
void gm_RestockTownMarket(unsigned char);
void gm_InitStartingBuildingsAndWorkers(void);
int gm_QuerySeason(void*);
void gm_UpdateWeatherAndSky(void*, int);
void d3_ResetWorldSceneState(void);
void d2_RestoreHudPanels(void);
void gm_BeginPlayerTurn(void);
int cm_RequestSysMessage(int, void*);
int cm_GetCommandStatus(int);
void cm_StepCommandQueue(void);
void sv_WaitForNetworkSync(int);
void cm_BeginCommandSync(void);
void cm_EndCommandSync(void);
int cm_AreQueuedCommandsDone(void);
void he_PostSimPersonal(void);
void he_RestartMarktSupervisor(void);
void he_RestartAction0xa6(void);
void he_ClearActivePlayerActions(void);
void d2_ToggleActionPopupBar(int);
void d2_RunWorldHudLoop(void);
void tb_SetCallbackPaused(void*, int);
void gm_AddTime(void*, int, int, int);
void sim_SetSyncParams(void*, int, int, int);
int cm_RequestUpdateGameTime(void*);
void d2_RunRoundSummaryDialog(void);
int amt_ProcessOfficeElections(void);
void amt_SyncAllOfficeSlots(void);
int cm_EnqueueStagedPacket(void*);
void gm_RunRoundUpdate(void);
void cm_RequestMoveCredits(int, int, int, int);
int gm_ConvertUnitsToAmount(int, int);
void ls_LoadNetworkGame(void*);
void ls_StartNetworkGame(void*);
void* fopen(char*, const char*);
long ftell(void* stream);
void* m_alloc(int, const char*);
void m_FreeTracked(void*);
void ls_SaveGame(char*, char*, int);
void d2_LoadCityMapImage(void);
void d2_InitDefaultBookmarks(void);
void d3_RebuildWorldScene(void);
void d3_RebuildSceneQuadtree(void);
void gm_ApplyGameSettings(void);
void d3_SetViewport(float, float, float, float, int, int, int, int, int);
int gm_SearchTable67(int);
int gm_FindRecordById(int);
void init_LoadObjektScene(int objectTypeIndex);
void init_LoadGebaeudeScene(int);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);
void cm_SendCopyEntityData(void*);
void* d2_GetHudThemeResourceId(void);
void d2_InitHudPanels(void*);
void d3_SelectSceneContext(int, int);
void main_RundenBeginn(void);

/* Rectangle-plus-handle records exchanged with the town view. */
typedef struct {
	int x;
	int y;
	int w;
	short h;
} SyncRect;

extern char gm_SlotTableKindView[];
void main_RunGameLoop(int skipBuildingInit);
void gm_AdvanceGameClock(void);
#define LOOP_CREDIT_END ((int) (gm_SlotTableKindView + 0x65400))
#define LOOP_FRAME_CALLBACK ((int) main_RunGameLoop)
#define LOOP_PAUSE_CALLBACK ((int) gm_AdvanceGameClock)
/* ADDRESS: GOLD 0x0053bd80 */
/* ADDRESS: GOLDTL 0x005438c0 */
/* ADDRESS: GOLDDETL 0x0052a150 */
/* ADDRESS: GOLDDE 0x0053bb20 */
void main_RunGameLoop(int skipBuildingInit)
{
	register int _dummy_reg_8 = 0;
	unsigned char _mk_20 = 0x24;
	int _dummy_reg_67;
	int _dummy_reg_40 = 0;
	int c;
	int _t647;
	SyncRect r[3];
	unsigned char buf[0x280];
	char name[0x104];
	unsigned char path[0x104];
	int h;
	int n;
	int x;
	int count;
	unsigned short _mk_99 = 0x16c;
	int p;
	void* fp;
	void* proc;
	void* base;
	_dummy_reg_67 = 0;

	if (((gm_ClientModeFlags & 1)) && ((!skipBuildingInit))) {
		srv_InitBuildingTypeTable();
	}
	nt_ServerDllHandle = 0;
	if (gm_ClientModeFlags & 4) {
		h = -1;
		hst_SetHistoryScrollModeFlag(0);
		if (gm_ClientModeFlags & 0x10) {
			if (main_CheckDisc() != 1) {
				int r;

				n = 0x24087;
				do {
					main_LoopFlags = n;
					io_FormatTextBuffer(buf + 0x6c, 0x79);
					r = d2_ShowModalMessageBox(buf + 0x6c, 1);
					if (r == 0) {
						break;
					}
					d2_RenderAndPresentFrame();
					Sleep(1000);
				} while (1);
				main_QuitAppFlag ^= main_QuitAppFlag;
				main_ExitGameLoopFlag = 1;
				return;
			}
			nt_ServerDllHandle = (int) LoadLibraryA(nt_ServerDllPath);
			if (nt_ServerDllHandle == 0) {
				main_LoopFlags = 0x66087;
				d2_ShowModalMessageBox(txt_TextEntries[7339], 0x100);
				main_QuitAppFlag = 0;
				main_ExitGameLoopFlag = 1;
				return;
			}
			h = d2_LoadForm(0, 0, "misc\\Messagebox_NONE_PERGA");
			d2_CenterDialogWindows(h);
			io_AppendText((char*) (0x3ff6));
			main_RunFrameLoop(0, 0x24087);
			proc = GetProcAddress((void*) nt_ServerDllHandle, "Init");
			if (proc == 0) {
				FreeLibrary((void*) nt_ServerDllHandle);
				nt_ServerDllHandle = 0;
				main_LoopFlags = 0x66087;
				d2_DestroyForm(h);
				d2_ShowModalMessageBox(txt_TextEntries[7339], 0x100);
				main_QuitAppFlag ^= main_QuitAppFlag;
				main_ExitGameLoopFlag = 1;
				return;
			}
			if (((int (*)(int)) proc)((int) nt_LocalSessionInfo) == 0) {
				FreeLibrary((void*) nt_ServerDllHandle);
				if (!(0)) {
					nt_ServerDllHandle = 0;
				}
				main_LoopFlags = 0x66087;
				d2_DestroyForm(h);
				d2_ShowModalMessageBox(txt_TextEntries[7339], 0x100);
				main_QuitAppFlag = 0;
				main_ExitGameLoopFlag = 1;
				return;
			}
			Sleep(0x9c4);
			nt_InitBroadcastSocket(0x3039);
			gm_GameSessionRunning = 1;
		}
		nt_ConnectTcp((int) nt_IniHostName, *(int*) &nt_ServerPort);
		d2_DestroyForm(h);
	}
	else {
		nt_ConnectTcp(0, 0);
		if (main_CheckDisc() != 1) {
			int r;

			n = 0x24087;
			while (1) {
				if (!(0)) {
					d2_SuppressOverlay = 0;
				}
				main_LoopFlags = n;
				io_FormatTextBuffer(buf + 0x6c, 0x79);
				r = d2_ShowModalMessageBox(buf + 0x6c, 1);
				if (!r) {
					break;
				}
				d2_SuppressOverlay = 1;
				d2_RenderAndPresentFrame();
				Sleep(1000);
			}
			main_QuitAppFlag = 0;
			main_ExitGameLoopFlag = 1;
			return;
		}
	}
	cm_ResetCommandQueue();
	if (gm_ClientModeFlags & 0x44) {
		d2_SuppressOverlay &= 0;
		if (d2_RunNetLobbySetup() != 0) {
			if (nt_ServerDllHandle != 0) {
				Sleep(1000);
				FreeLibrary((void*) nt_ServerDllHandle);
				nt_ServerDllHandle = 0;
			}
			main_QuitAppFlag &= 0;
			main_ExitGameLoopFlag = 1;
			return;
		}
	}
	d2_SuppressOverlay = 1;
	{
		d2_ShowLoadingScreen();
		d2_SetForm(d2_LoadingScreenFormId, 1);
	}
	if (gm_ClientModeFlags & 4) {
		d2_SetProgressPercent((int) txt_TextEntries[7341], 5);
	}
	else {
		d2_SetProgressPercent((int) txt_TextEntries[109], 5);
	}
	main_PumpWindowMessages();
	d2_SetProgressPercent((int) txt_TextEntries[108], 5);
	gm_InitGameSession();
	if ((gm_ClientModeFlags & 1) && (main_NetworkModeGateFlag != 0)) {
		gm_CreateSetupFamily();
	}
	d2_SetProgressPercent(0, 10);
	if (gm_ClientModeFlags & 0x41) {
		if (!(gm_ClientModeFlags & 4)) {
			sprintf(name, "%s/%s.cty", main_CitiesDataPath, d2_SelectedPlayerName);
			if (((int (*)(char*, int)) ls_LoadSavegame)(name, 2) == 0) {
				main_ShutdownEngine();
				return;
			}
			gm_CreateSetupFamily();
			((void (*)(int)) &gm_InitCityAndTradeState)((int) gm_ActiveTownIndex);
			init_LocalData();
			((void (*)(int)) &gm_RestockTownMarket)((int) gm_ActiveTownIndex);
			d2_SetProgressPercent(0, 100);
			d2_SetProgressPercent(0, 100);
			if (gm_BonusStartEnabled != 0) {
				gm_InitStartingBuildingsAndWorkers();
			}
		}
		else {
			if (nt_ClientSocket != -1) {
				if (!(!(gm_ClientModeFlags & 0x40))) {
					ls_LoadNetworkGame(g_7e254a);
				}
				else {
					ls_StartNetworkGame(ls_NetworkSavePath);
				}
				gm_DifficultyLevel = 2;
			}
			else {
				d2_ShowModalMessageBox(txt_TextEntries[7340], 0);
				gm_ShutdownGameRuntime();
				main_FadeOutToBlack();
				return;
			}
		}
	}
	else if (gm_ClientModeFlags & 0x40) {
		gm_DifficultyLevel = 2;
		if (nt_ClientSocket != -1) {
			ls_LoadNetworkGame(ls_NetworkSavePath);
		}
		else {
			d2_ShowModalMessageBox(txt_TextEntries[7340], 0);
			gm_ShutdownGameRuntime();
			main_FadeOutToBlack();
			return;
		}
	}
	else if (gm_ClientModeFlags & 2) {
		gm_DifficultyLevel = io_OptDifficultyLevel;
		if (((int (*)(char*, int)) ls_LoadSavegame)(ls_NetworkSavePath, 1) == 0) {
			main_LoopFlags = 0x46086;
			d2_ShowModalMessageBox(txt_TextEntries[7364], 0);
			main_ExitGameLoopFlag = 1;
			gm_ShutdownGameRuntime();
			main_FadeOutToBlack();
			return;
		}
		gm_UpdateDaylightSchedule((int) gm_GameTime);
		gm_CachedSeasonIndex = gm_QuerySeason(gm_GameTime);
	}
	init_AllocateKind0bSceneSlot();
	if (gm_ClientModeFlags & 1) {
		if (!(gm_ClientModeFlags & 4)) {
			(r[2]).x = 0;
			sim_SetSyncParams(&2 [r], 6, 0, 0);
			x = cm_RequestSysMessage(3, &r[2]);
			if (cm_GetCommandStatus(x) == 0) {
				do {
					cm_StepCommandQueue();
				} while (cm_GetCommandStatus(x) == 0);
			}
			if ((!!main_PostInitMenuFlag)) {
				n = 750000;
			}
			else {
				n = (5 - gm_DifficultyLevel) * 250;
			}
			p = ((int) gm_SlotTableKindView);
			do {
				if ((*(char*) (p + 6) != 0) && ((*(char*) p == 6) || (*(char*) p == 7))) {
					c = ((int (*)(int, unsigned char)) &gm_ConvertUnitsToAmount)(n, gm_ActiveTownIndex);
					((
						void (*)(int, int, unsigned char, int)
					) &cm_RequestMoveCredits)(*(int*) (p + 2), -1, gm_ActiveTownIndex, c);
				}
				p += 0x21c;
			} while (!(p >= LOOP_CREDIT_END));
		}
		if (gm_ClientModeFlags & 1) {
			hst_LoadHistoryText();
		}
	}
	main_PumpWindowMessages();
	d2_LoadCityMapImage();
	main_PumpWindowMessages();
	main_FadeOutToBlack();
	d2_SuppressOverlay = 0;
	d2_InitHudPanels(d2_GetHudThemeResourceId());
	d3_SelectSceneContext(0, 0);
	if ((gm_ClientModeFlags & 1) && (!(gm_ClientModeFlags & 0x40))) {
		d3_RebuildWorldScene();
		d3_RebuildSceneQuadtree();
		d2_InitDefaultBookmarks();
	}
	gm_ApplyGameSettings();
	d3_SetViewport(
		(d3_ViewportRight_2 - d3_ViewportLeft_2),
		(d3_ViewportBottom_2 - d3_ViewportTop_2),
		d3_ViewportLeft_2,
		d3_ViewportTop_2,
		d3_ViewportZNear,
		d3_ViewportZFar,
		d3_ProjectionDist,
		d2_ViewportWidth,
		d2_ScreenHeight
	);
	if (gm_ClientModeFlags & 2) {
		gm_UpdateWeatherAndSky(gm_GameTime, 0);
		if (g_7f3a30 != -1) {
			base = (void*) gm_SearchTable67(g_7f3a30);
			x = gm_FindRecordById(g_7f3a34);
			d2_SceneOverlayModalCount = 2;
			if ((base) && (x != 0)) {
				init_LoadObjektScene(*(unsigned short*) x);
				d2_EnterBuildingObjekt(base, *(int*) (x + 2), str_empty);
			}
			else {
				init_LoadGebaeudeScene(*((unsigned char*) base));
				d2_EnterBuildingObjekt(base, -1, str_empty);
			}
		}
	}
	if (gm_LocalPlayerSlot < 0x300) {
		do {
			if (main_ExitGameLoopFlag != 0) {
				break;
			}
			else {
				if (*(char*) ((*(int*) &gm_LocalPlayerSlot & 0xffff) * 0x21c + ((int) gm_SlotTableKindView)) == 6) {
					break;
				}
				gm_LocalPlayerSlot++;
			}
		} while (gm_LocalPlayerSlot < 0x300);
	}
	if (gm_ClientModeFlags & 0x80) {
		d2_StartTutorial();
		memset(buf + 0x6c, 0, 0xf8);
		buf[0x70] = 0x87;
		((HE_MESSAGE_HEADER*) (buf + 0x6c))->f_c.s32 = -1;
		buf[0xa2] = 9;
		{
			((HE_MESSAGE_HEADER*) (buf + 0x6c))->f_8.s32 =
				*(int*) ((*(int*) &gm_LocalPlayerSlot & 0xffff) * 0x21c + ((int) (gm_SlotTableKindView + 2)));
			cm_SendCopyEntityData(buf + 0x6c);
		}
	}
	for (;;) {
		if (main_ExitGameLoopFlag != 0) {
			break;
		}
		if (main_RunFrameLoop((void*) LOOP_FRAME_CALLBACK, 0x20007) == 0) {
			break;
		}
		if (gm_TurnTickCounter >= 0x320) {
			break;
		}
		(*(int*) &main_PlayerTurnIndex) = 0;
		if (!(gm_ClientModeFlags & 0x42)) {
			gm_LocalPlayerSlot = 0;
			(*(int*) &main_PlayerTurnIndex) = 0;
			main_RundenBeginn();
		}
		else {
			count = *(int*) &gm_LocalPlayerSlot & 0xffff;
			if (count > 0) {
				p = ((int) gm_SlotTableKindView);
				do {
					if (*(char*) p == 6) {
						(*(int*) &main_PlayerTurnIndex)++;
					}
					p += 0x21c;
				} while (--count != 0);
			}
		}
		if (gm_LocalPlayerSlot < 0x300) {
			do {
				if (main_ExitGameLoopFlag != 0) {
					break;
				}
				if (*(char*) ((*(int*) &gm_LocalPlayerSlot & 0xffff) * 0x21c + ((int) gm_SlotTableKindView)) == 6) {
					break;
				}
				gm_LocalPlayerSlot++;
			} while (gm_LocalPlayerSlot < 0x300);
		}
		if (*(char*) ((*(int*) &gm_LocalPlayerSlot & 0xffff) * 0x21c + ((int) gm_SlotTableKindView)) != 6) {
			goto l_gate;
		}
		if (!(gm_ClientModeFlags & 0x46)) {
			r[2].x = *(int*) ((int) gm_GameTime);
			r[2].y = *(int*) ((int) (gm_GameTime + 4));
			r[2].w = *(int*) ((int) (gm_GameTime + 8));
			r[2].h = *(short*) ((int) (gm_GameTime + 12));
			sim_SetSyncParams(&r[2], 6, 0, 0);
			x = cm_RequestSysMessage(3, &r[2]);
		_loop_276:
			if (!(cm_GetCommandStatus(x) == 0)) {
				goto _end_276;
			}
			cm_StepCommandQueue();
			goto _loop_276;
		_end_276:;
		}
		if (!(gm_ClientModeFlags & 0x42)) {
			gm_BeginPlayerTurn();
		}
		else {
			d3_ResetWorldSceneState();
			d2_RestoreHudPanels();
			if (gm_ClientModeFlags & 4) {
				cm_RequestSysMessage(1, 0);
				if (gm_ClientModeFlags & 4) {
					sv_WaitForNetworkSync(0x67fff);
				}
			}
		}
		if (!(2 & gm_ClientModeFlags)) {
			cm_BeginCommandSync();
			if ((gm_ClientModeFlags & 8) || ((nt_ClientSocket != -1) && (nt_NetSyncFlags & 8))) {
				he_PostSimPersonal();
				he_RestartMarktSupervisor();
				he_RestartAction0xa6();
			}
			he_ClearActivePlayerActions();
			cm_EndCommandSync();
			while (cm_AreQueuedCommandsDone() == 0) {
				cm_StepCommandQueue();
			}
		}
		if ((!(gm_ClientModeFlags & 0x42)) && (main_MultiplayerSyncGateFlag != 0) && (main_ExitGameLoopFlag == 0) &&
			(!(gm_ClientModeFlags & 0x80))) {
			ls_SaveSlotIndex &= (0);
			if (!(gm_ClientModeFlags & 4)) {
				sprintf(name, "%s\\gamedata\\saves\\autosave.sav", main_GfxPath);
				fp = fopen(name, "rb");
				if (fp != 0) {
					sprintf(path, "%s\\gamedata\\saves\\autosave.bak", main_GfxPath);
					fseek(fp, 0, 2);
					n = ftell(fp);
					fseek(fp, 0, 0);
					base = m_alloc(n, "tmp");
					c = (int) fopen(path, "wb");
					if (base) {
						if (c != 0) {
							fread(base, n, 1, fp);
							fwrite(base, n, 1, (void*) c);
							fclose((void*) c);
						}
						m_FreeTracked(base);
					}
					fclose(fp);
				}
				sprintf(name, "%s/standard.scr", main_CitiesDataPath);
				ls_LoadSavePreview(name);
				ls_SaveGame("Gamedata\\Saves\\Autosave.SAV", "Autosave", 1);
			}
			else {
				if (gm_ClientModeFlags & 0x10) {
					memset(buf + 0x6c, 0, 0x7c);
					*(int*) (buf + 0x6c) = 0;
					strcpy(buf + 0x70, "AUTOSAVE");
					x = cm_RequestSysMessage(15, buf + 0x6c);
					while (cm_GetCommandStatus(x) == 0) {
						cm_StepCommandQueue();
					}
				}
			}
		}
		d2_ToggleActionPopupBar(gm_LocalPlayerSlot & 0xffff);
		c = 0;
		ai_SysMessageRoundFlag = c;
		main_RoundEndRequested = c;
		d2_RunWorldHudLoop();
		if (c != main_ExitGameLoopFlag) {
			goto l_inc;
		}
		tb_SetCallbackPaused((void*) LOOP_PAUSE_CALLBACK, 1);
		if (!(gm_ClientModeFlags & 8)) {
			r[1].x = *(int*) ((int) gm_GameTime);
			r[1].y = *(int*) ((int) (gm_GameTime + 4));
			r[1].w = *(int*) ((int) (gm_GameTime + 8));
			r[1].h = *(short*) ((int) (gm_GameTime + 12));
			while ((unsigned short) r[1].y < 0x17) {
				gm_AddTime(&r[1], c, 0x1e, c);
				x = cm_RequestUpdateGameTime(&r[1]);
				while (cm_GetCommandStatus(x) == 0) {
					cm_StepCommandQueue();
				}
			}
		}
		d2_RunRoundSummaryDialog();
		if (main_ExitGameLoopFlag != c) {
			goto l_inc;
		}
		if (main_QuitAppFlag != c) {
			goto l_inc;
		}
		*(int*) &gm_ClientModeFlags &= ~0x42;
	l_inc:
		(*(int*) &main_PlayerTurnIndex) += 1;
	l_gate:
		if (main_ExitGameLoopFlag != 0) {
			(*(int*) &main_PlayerTurnIndex) = *(int*) &main_PlayerTurnIndex;
			goto l_step;
		}
		if (nt_ClientSocket == -1) {
			tb_SetCallbackPaused((void*) LOOP_PAUSE_CALLBACK, 1);
			r[0].x = *(int*) ((int) gm_GameTime);
			(r[0]).y = *(int*) ((int) (gm_GameTime + 4));
			r[0].w = *(int*) ((int) (gm_GameTime + 8));
			r[0].h = *(short*) ((int) (gm_GameTime + 12));
			while ((unsigned short) r[0].y < 0x17) {
				gm_AddTime(&r[0], 0, 0x1e, 0);
				x = cm_RequestUpdateGameTime(&r[0]);
				while (cm_GetCommandStatus(x) == 0) {
					cm_StepCommandQueue();
				}
			}
			gm_AddTime(&r[0], 0x18, 0, 0);
			sim_SetSyncParams(&r[0], 6, 0, 0);
			cm_RequestUpdateGameTime(&r[0]);
			tb_SetCallbackPaused((void*) LOOP_PAUSE_CALLBACK, 0);
		}
		if (((nt_NetSyncFlags & 8) != 0) || (nt_ClientSocket == -1)) {
			if (amt_ProcessOfficeElections() != 0) {
				_t647 = (int) (buf + 0x16c);
				memset((void*) _t647, 0, 0x114);
				c = 0;
				p = ((int) (gm_SlotTableKindView + 2));
				if (!(p >= ((int) (gm_SlotTableKindView + 0x65402)))) {
					do {
						if (*(char*) (p - 2) == 6) {
							n = *(int*) p;
							*(int*) ((buf + 0x16c) + 0xc) = n;
							*(volatile int*) ((buf + 0x16c) + 0x34 + 4 * c) = n;
							c++;
						}
						else if (*(char*) (p - 2) == 7) {
							*(int*) ((buf + 0x16c) + 0x34 + c * 4) = *(int*) p;
							c++;
						}
						p += 0x21c;
					} while (p < ((int) (gm_SlotTableKindView + 0x65402)));
				}
				(buf + _mk_99)[0x30] = c;
				*(int*) ((buf + 0x16c) + 0x18) = *(int*) ((int) gm_GameTime);
				*(int*) ((buf + 0x16c) + 0x1c) = *(int*) ((int) (gm_GameTime + 4));
				main_LoopFlags = 0x24087;
				(0x16c + buf)[8] = 1;
				(buf + 0x16c)[0x26] = 0x61;
				*(int*) ((buf + 0x16c) + 0x14) = -1;
				*(int*) ((buf + 0x16c) + 0x20) = *(int*) ((int) (gm_GameTime + 8));
				*(short*) (buf + (0x16c + _mk_20)) = *(short*) ((int) (gm_GameTime + 12));
				x = cm_EnqueueStagedPacket(buf + 0x16c);
				while (cm_GetCommandStatus(x) == 0) {
					cm_StepCommandQueue();
				}
			}
			else {
				amt_SyncAllOfficeSlots();
			}
		}
		if (gm_ClientModeFlags & 4) {
			sv_WaitForNetworkSync(0x24087);
		}
		gm_RunRoundUpdate();
	l_step:
		gm_TurnTickCounter += 1;
		if (main_ExitGameLoopFlag != 0) {
			break;
		}
	}
	if (gm_ClientModeFlags & 4) {
		if (!(cm_SessionQuitEntityId == -1)) {
			if (cm_SessionQuitEntityId !=
				*(int*) ((0xffff & (*(int*) &gm_LocalPlayerSlot)) * 0x21c + ((int) (gm_SlotTableKindView + 2)))) {
				d2_ShowModalMessageBox(str_player_left_terminated, 0);
			}
		}
		else {
			d2_ShowModalMessageBox(str_network_error_terminated, 0);
		}
	}
	if (gm_ClientModeFlags & 0x80) {
		d2_ShutdownTutorial();
	}
	gm_ShutdownGameRuntime();
	{
		int dummy2;
		dummy2 = 1;
		(void) dummy2;
	}
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
#endif
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
#endif
