#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/d3/d3_object.h"
void __cdecl main_RunGameLoop();
extern char g_85a0a4[];
__declspec(dllimport) void __stdcall Sleep(unsigned long);
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
int __cdecl d3_InitUniverse();
int __cdecl d3_SelectSceneContext();
int __cdecl d2_RenderAndPresentFrame();
int __cdecl d2_SetBackdropResource();
int __cdecl d2_AddElementToWindow();
int __cdecl d2_LoadForm();
int __cdecl d2_CenterForm();
int __cdecl d2_DestroyForm();
int __cdecl d2_GetWindowListItem();
int __cdecl d2_CreateGuiWindow();
int __cdecl d2_SetElementEnabled();
int __cdecl d2_SetForm();
int __cdecl d2_ClearSurface();
void __cdecl gm_ReplenishOfficeCandidates(void);
int __cdecl hst_ShowDueHistoryScroll();
int __cdecl plt_UpdatePlantStages();
int __cdecl d3snd_QueueSound();
int __cdecl cm_RequestCopyEntityData();
void __cdecl cut_ResetEventSlots(int* event);
char __cdecl cut_RunPendingCutscenes(int);
int __cdecl srv_FormatStatEntity();
int __cdecl amt_UpdateAllOffices();
#include "Develop/DieGildeAddOn/command/command.h"
int __cdecl gm_UpdateAllTitles();
int __cdecl gm_UpdateEconomyStats();
int __cdecl gm_GetDisasterState();
void __cdecl gm_InitDisasterState(int, int, int, float);
int __cdecl gm_UpdateDisasterState();
int __cdecl gm_UpdateBuildingSubsidies();
int __cdecl gm_AdvanceRoundCounters();
int __cdecl gm_PackGameTime();
BUILDING_RECORD* __cdecl gm_FindNextFilteredEntity();
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch();
int __cdecl init_AllocateGebaeudeSceneSlot();
int __cdecl io_AppendText(char*, ...);
int __cdecl fcn_00522c0();
int __cdecl d2_ShowModalMessageBox();
int __cdecl main_ExitToFrameHandler();
int __cdecl sv_WaitForNetworkSync();
int __cdecl main_RunFrameLoop();
int __cdecl gm_ApplyHourlyEntityUpdates();
int __cdecl gm_UpdateOwnerBuildings();
int __cdecl CheckGameDisc();
#if defined(REBREW_GOLDDE)
/* The German round check calls the return-one body at 0x529e60. */
int __cdecl ai_PrivilegeAction33AlwaysAllowed(void);
#define gm_CheckRoundDisc ai_PrivilegeAction33AlwaysAllowed
#else
#define gm_CheckRoundDisc CheckGameDisc
#endif
int __cdecl main_PlayOutroMovie();
int __cdecl he_DispatchFlaggedEvents();
int __cdecl he_TickEventDeals();
void __cdecl he_TickApEvents(void);
int __cdecl ai_SpawnRoundImmigrants();
void __cdecl he_RunDailyActionMaintenance(void);
int __cdecl gm_RunRoundPostActionsNoop();
int __cdecl io_FormatTextBuffer();
int __cdecl d2_CreateScrollPerga();
int __cdecl cm_StepCommandQueue();
int __cdecl gm_RandomMod(int);
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
typedef struct ResetProto { unsigned char kind; unsigned char rest[0x24c]; } ResetProto;
extern int cut_PendingCutscenesReady; extern int main_ExitGameLoopFlag; extern char gm_RoundSkipPromptFlag; extern int nt_ClientSocket; extern int d2_SuppressOverlay; extern double dbl_2_5;
#if defined(REBREW_GOLD)
extern short d2_ScreenHeight; extern short d2_ViewportWidth; extern int gm_CurrentYear;
#else
extern int d2_ScreenHeight; extern int d2_ViewportWidth;
#endif
/* ADDRESS: GOLDTL 0x00543080 */
/* ADDRESS: GOLDDE 0x00529910 */
void __cdecl gm_RunRoundUpdate(void)
{
	int savedSpeed;
	int tmpVal;
	BUILDING_RECORD* bldPtr;
	unsigned int* ptr;
	int tmpIdx;
	int loopStat;
	char messageText[256];
	char timeBuf[12];
	char* entPtr;
	Rec24_99f5a0 st;
	BUILDING_PROTOTYPE* proto;

	tmpIdx = -1;
	savedSpeed = *&d3snd_AmbientEnabled;
	gm_UpdateBuildingGridStats();
	loopStat = 0;
	do {
		srv_FormatStatEntity(&((ENTITY_RECORD*) gm_EntitySlotTable)[loopStat]);
		*(unsigned int*) &((ENTITY_RECORD*) gm_EntitySlotTable)[loopStat].unk_198[0x30] &= 0xe0874703;
		((ENTITY_RECORD*) gm_EntitySlotTable)[loopStat].entity_flags &= 0x3d31ffc7;
		if (((ENTITY_RECORD*) gm_EntitySlotTable)[loopStat].entity_state == 6) {
			tmpIdx = loopStat;
		}
		loopStat += 1;
	} while (loopStat < 768);
	*(short*) &gm_LocalPlayerSlot = tmpIdx;
	he_DispatchFlaggedEvents();
	if (!(gm_ClientModeFlags & 4) && (unsigned short) gm_RandomMod(10) > 6) {
		loopStat = gm_CheckRoundDisc();
		while (loopStat != 1) {
			d2_SuppressOverlay = 0;
			*&main_LoopFlags = 0x24087;
			io_FormatTextBuffer(messageText, 0x79);
			if (!d2_ShowModalMessageBox(messageText, 1)) {
				main_ExitGameLoopFlag = 1;
				main_ExitToFrameHandler((int) main_RunGameLoop);
				return;
			}
			d2_RenderAndPresentFrame();
			Sleep(1000);
			loopStat = gm_CheckRoundDisc();
		}
	}
	*&main_LoopFlags = 0x24087;
	if (gm_ClientModeFlags & 4) {
		sv_WaitForNetworkSync(0x24087);
	}
	cut_ResetEventSlots(0);
	if (cut_RunPendingCutscenes(tmpIdx) && cut_PendingCutscenesReady) {
#if defined(REBREW_GOLD)
		d2_DirtyMinX = 0;
		d2_DirtyMaxX = d2_ViewportWidth;
		d2_DirtyMaxY = 0;
		d2_DirtyMinY = d2_ScreenHeight;
#else
		d2_DirtyMinX = 0;
		d2_DirtyMaxX = d2_ViewportWidth;
		d2_DirtyMaxY = 0;
		d2_DirtyMinY = d2_ScreenHeight;
#endif
		d2_ClearSurface(*&d2_ScreenSurface);
		d2_SetBackdropResource(0x79d);
	}
	he_TickEventDeals();
	he_TickApEvents();
	if (cut_PendingCutscenesReady) {
		tmpVal = d2_LoadForm(0, 0, ((int) &cut_PendingCutscenesReady + 0xf8c));
		d2_CenterForm(tmpVal, 3);
		d2_SetForm(tmpVal, 1);
		io_AppendText((char*) (0x7d));
#if defined(REBREW_GOLD)
		gm_PackGameTime((int) &gm_CurrentYear, timeBuf);
#else
		gm_PackGameTime((int) &gm_GameTime, timeBuf);
#endif
		d2_SetForm(tmpVal, 0);
		d2_DestroyForm(tmpVal);
	}
	bldPtr = gm_StartFilteredEntitySearch(1, 6);
	while (bldPtr) {
		proto = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[bldPtr->type.u8];
		if (bldPtr->type.u8 == 0x1e) {
			tmpIdx = init_AllocateGebaeudeSceneSlot((unsigned char *) bldPtr);
			if (tmpIdx != -1) {
				tmpVal = d3_CurrentContextIndex;
				d3_SelectSceneContext((int) *(char*) (((BUILDING_PROTOTYPE *)lpGebaeudePROT)[bldPtr->type.u8].category + (unsigned long)&d3_BuildingCategorySceneIndices), 1);
				d3_InitUniverse(3);
				plt_UpdatePlantStages(bldPtr->f_71.u32);
				d3_DeinitUniverse(3);
				d3_SelectSceneContext(tmpVal, 1);
			}
		} else if (proto->category == 7) {
			bldPtr->f_69.s32 = 0;
		}
		bldPtr = gm_FindNextFilteredEntity();
	}
	tmpIdx = 0;
	gm_UpdateAllTownSeasonPrices();
	gm_PushCityHistorySample();
	if ((*&nt_NetSyncFlags & 8) || nt_ClientSocket == -1) {
		cm_PruneCompletedStraftaten();
		cm_StepCommandQueue();
		Sleep(100);
		entPtr = (char*) ((int) &gm_EntityIdField + 0x4);
		do {
			if (*(unsigned short*) &entPtr[-8] != 0xffff && *entPtr) {
				gm_UpdateOwnerBuildings(tmpIdx);
			}
			entPtr = &entPtr[0x21c];
			tmpIdx += 1;
		} while ((int) entPtr < ((int) &g_85a0a4 + 0x4));
		cm_StepCommandQueue();
		Sleep(100);
		gm_UpdateActiveEntities();
		cm_StepCommandQueue();
		Sleep(100);
		gm_RefreshEntityChainStats();
		cm_StepCommandQueue();
		Sleep(100);
		gm_AdvanceRoundCounters(3);
		gm_UpdateBuildingSubsidies();
		cm_StepCommandQueue();
		Sleep(100);
		gm_CollectAllTaxes();
		amt_UpdateAllOffices();
		cm_StepCommandQueue();
		Sleep(100);
		he_RunDailyActionMaintenance();
		gm_RunRoundPostActionsNoop();
		cm_StepCommandQueue();
		Sleep(100);
		gm_UpdateAllTitles();
		cm_StepCommandQueue();
		Sleep(100);
		ai_RollNpcActionFlags();
		cm_StepCommandQueue();
		Sleep(100);
		gm_UpdateEconomyStats();
		gm_GetDisasterState(&st);
		if (st.head == -1) {
			gm_InitDisasterState(1, 0x3f800000, 0x3f000000, (10.0 - (double)(4 - gm_DifficultyLevel) * dbl_2_5));
		} else {
			gm_UpdateDisasterState();
		}
		ai_SpawnRoundImmigrants();
		cm_StepCommandQueue();
		Sleep(100);
		ptr = (unsigned int*) &gm_EntityIdField;
		do {
			cm_RequestCopyEntityData(0xffffffff, *ptr, 0, 3);
			ptr = &ptr[0x87];
		} while ((int) ptr < (int) &g_85a0a4);
		cm_RequestCopyEntityData(0xffffffff, 0xffffffff, 0, 4);
		gm_ReplenishOfficeCandidates();
	} else {
		gm_AdvanceRoundCounters(2);
	}
	ptr = (unsigned int*) ((int) &gm_EntityIdField + 0x1e8);
	do {
		*ptr = 0;
		ptr = &ptr[0x87];
	} while ((int) ptr < ((int) &g_85a0a4 + 0x1e8));
	if (cut_PendingCutscenesReady) {
		if (gm_RoundSkipPromptFlag && !(gm_ClientModeFlags & 4)) {
			tmpVal = d2_CreateScrollPerga();
			d2_SetForm(tmpVal, 2);
			io_AppendText((char*) (0x7d));
			d2_SetForm(tmpVal, 1);
			io_AppendText((char*) (0x1ba0), *(int*) &gm_LocalPlayerSlot & 0xffff, *(int*) &gm_LocalPlayerSlot & 0xffff);
			d3snd_QueueSound(0xfffffff9, 0, ((int) &cut_PendingCutscenesReady + 0xf6c), 0xffffffff, 0);
			tmpIdx = main_RunFrameLoop((int) gm_RunRoundUpdate, 0x66087);
			while (tmpIdx) {
#if defined(REBREW_GOLD)
				if (*&d2_DialogButtonAction == 0) {
					d2_DialogCloseRequested = 1;
				}
#else
				if (*&d2_DialogButtonAction == 2) {
					d2_DialogCloseRequested = 1;
				}
#endif
				tmpIdx = main_RunFrameLoop((int) gm_RunRoundUpdate, 0x66087);
			}
			d2_DestroyForm(tmpVal);
			main_PlayOutroMovie();
			main_ExitGameLoopFlag = 1;
		}
		if (cut_PendingCutscenesReady && !main_ExitGameLoopFlag) {
			if (!(*&nt_NetSyncFlags & 8) && nt_ClientSocket != -1) {
				hst_ShowDueHistoryScroll(0);
			} else {
				hst_ShowDueHistoryScroll(1);
			}
		}
	}
	if ((*&nt_NetSyncFlags & 8) || nt_ClientSocket == -1) {
		gm_ApplyHourlyEntityUpdates();
	}
	*(char*) &d3snd_AmbientEnabled = savedSpeed;
}
