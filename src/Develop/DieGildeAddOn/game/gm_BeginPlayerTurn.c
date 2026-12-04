#include "Develop/DieGildeAddOn/game/entity_record.h"
/*
 * Round/day refresh for the town view.
 *
 * Rebuilt from the native listing 0x540020..0x541149 (size 4393).  Native
 * frame: `sub esp,0x3b8`, then the four saved registers are pushed below it
 * and locals run from esp+0x10 through esp+0x3b7.
 *
 * Local frame recovered from the esp offsets in the listing:
 *   0x10 int             loop counter, address-taken by gm_FindRichestEntity
 *   0x14 int             age of the newest entity (float bit pattern)
 *   0x18 int             candidate age / scratch
 *   0x1c int             scratch
 *   0x20 Pos (0x14)      the clock record handed to gm_QuerySeason; its +0x12
 *                        short is the entity index produced by gm_FindRichestEntity
 *   0x34 Ev (0x7c)       HUD element record, always zeroed 0xf8 with 0x100
 *   0xb0 Ev (0x7c)       second element record, zeroed by the same rep stosd
 *   0x12c Ev (0x7c)      timer record, stamp/now at +0x00/+0x04
 *   0x1a8 char[0x220]    render list filled by gm_BuildDealSummary (0x210 in use,
 *                        0x10 of tail keeps the native 0x3b8 frame)
 */
#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/client_types.h"
#include "he_tables.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern HE_AP_EVENT he_ApEvents[256];	/* 0x007dcae0 */

#pragma pack(2)
typedef struct {
	pos14_7f4c00 clock;
	short e;
	short f;
	short out;			/* +0x12, written by gm_FindRichestEntity */
} Pos;					/* 0x14 */
#pragma pack()

typedef struct {
	int stamp;			/* +0x00 */
	union {
		unsigned char id;	/* +0x04 */
		int now;		/* +0x04 */
	};
	int ent;			/* +0x08 */
	int kind;			/* +0x0c */
	int f10;			/* +0x10 */
	int f14;			/* +0x14 */
	char pad18[0x10];		/* +0x18..0x27 */
	int year;			/* +0x28 */
	int mon;			/* +0x2c */
	int day;			/* +0x30 */
	short wd;			/* +0x34 */
	unsigned char visible;		/* +0x36 */
	char pad37[0x21];		/* +0x37..0x57 */
	int f58;			/* +0x58 */
	int f5c;			/* +0x5c */
	char pad60[0x1c];
} Ev;					/* 0x7c */

extern int gm_LocalPlayerSlot;			/* 0x00774970 */
extern unsigned char gm_ClientModeFlags;		/* 0x007747b0 */
extern int gm_TurnTickCounter;			/* 0x00774950 */
extern int gm_RoundSummaryShown;			/* 0x00774978 */
extern int he_Event0x85Enabled;			/* 0x007747f0 */
extern unsigned char io_OptHints;		/* 0x0077670b */
extern signed char gm_SelectedMissionIndex;		/* 0x006a3440 */
extern int cut_PendingCutscenesReady;			/* 0x006a3420 */
extern int d2_InfoPanelFormId;			/* 0x006a25b8 */
extern int d2_CurrentWindowId;			/* 0x00772514 */
extern unsigned char gm_ActiveTownIndex;		/* 0x00773d75 */
extern int gm_CachedSeasonIndex;			/* 0x007e4314 */
extern int hst_DueHistoryScrollActive;			/* 0x01007cd0 */
extern pos14_7f4c00 gm_GameTime;		/* 0x007f4c00 */
extern char gm_EntitySlotTable[];			/* slot table, stride 0x21c */
extern unsigned char* lpGebaeudePROT;		/* entity type table */
extern float gm_BuildingOpenHours[];
extern float gm_BuildingCloseHours[];
extern float flt_0_005;
extern float flt_32_0;
extern float flt_0_75;
extern int d2_DirtyMaxX;
extern int d2_DirtyMaxY;
extern int d2_DirtyMinX;
extern int d2_DirtyMinY;
extern int d2_ScreenHeight;
extern int d2_ViewportWidth;
extern int d3_ViewportLeft_2;
extern int d3_ViewportTop_2;
extern int d3_ViewportRight_2;
extern int d3_ViewportBottom_2;
extern int str_Beamed_home;
extern int g_6a42fc;
extern int g_6a4300;
extern int d2_DialogButtonAction;
extern unsigned char io_LastKeyScancode[];

int __cdecl gm_GetSeason(int*);
int __cdecl gm_QuerySeason(pos14_7f4c00*);
#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
extern char str_BLACK[6];
extern int d2_DialogCloseRequested;
extern int (__stdcall *imp_timeGetTime)(void);
extern int main_LoopFlags;
void* __cdecl d2_StartScreenFade(int, int, int, int, int, int, int);
int __cdecl main_RunFrameLoop(int, int);
void __cdecl d2_SetBackdropResource(int);
void __cdecl d2_ClearBackdropResource(void);
void __cdecl d2_ReleaseOverlaySprite(void*);
void __cdecl sv_WaitForNetworkSync(int);
void __cdecl d2_DestroyScrollPerga(void);
void __cdecl gm_BuildDealSummary(int, void*);
void* __cdecl cm_RequestSysMessage(int, void*);
int __cdecl cm_GetCommandStatus(void*);
void __cdecl cm_StepCommandQueue(void);
void __cdecl tb_SetCallbackPaused(int, int);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, ...);
void __cdecl cm_SendCopyEntityData(void*);
void __cdecl cm_SendLogAction(int);
void __cdecl cm_SendTraceEnd(int);
void __cdecl cm_RequestMoveCredits(int, int, char, int);
int __cdecl cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
int __cdecl d2_SetFormVisibility(int, int);
void __cdecl d2_ToggleActionPopupBar(int);
int __cdecl d2_CreateScrollPerga(void);
void __cdecl d2_SetForm(int, int);
int __cdecl d2_GetFormWindow(int, int);
void __cdecl d2_AddWindowScrollButtons(int, int, int, int, int);
int __cdecl io_AppendText(int, ...);
void __cdecl cm_RequestKillSpieler(int, int);
int __cdecl he_SumEventCostsForSubject(int);
void __cdecl d3_ResetWorldSceneState(void);
void __cdecl d2_UpdateHudVisibility(int);
void __cdecl d2_RestoreHudPanels(void);
int __cdecl gm_AccumulateTyped2(void*);
void* __cdecl gm_StartFilteredEntitySearch(int, int, int);
void* __cdecl gm_QueryEntities(int, int, int, int);
int __cdecl gm_NextEntityQueryMatch(void);
int __cdecl gm_IsLocalSimEntity(void*);
void __cdecl ch_SetVisible(int, int);
void* __cdecl fcn_00503e80(void);
int __cdecl gm_GetBuildingTypeCategory(int);
int __cdecl ai_IsEntityTurnActive(void*);
unsigned short __cdecl gm_RandomMod(int);
int __cdecl gm_GetEntityMood(void*);
int __cdecl gm_CalculateGebaeudeValue(void*, int);
int __cdecl gm_IsNpcEntityState(void*);
void* __cdecl evt_FindScriptById(int);
void __cdecl evt_RequestScriptExit(void*);
void __cdecl ch_CancelActionQueue(void*);
char* __cdecl ch_CreateAction(void*, int, ...);
void __cdecl amt_NotifyLowRankEligibility(void*);
void __cdecl msx_FadeMasterVolumeIfTrackActive(float, int);

#define SLOTPTR(k) ((char *)&((ENTITY_RECORD*)gm_EntitySlotTable)[(k)])
#define SLOT4(k) (*(int *) (SLOTPTR(k) + 4))
#define ENTTYPE(t) (((BUILDING_PROTOTYPE*)lpGebaeudePROT)[(t)].category)
#define ENTCLASS(t) (((BUILDING_PROTOTYPE*)lpGebaeudePROT)[(t)].level)
#define OBJBYTE (*(unsigned char *) obj)

#if defined(REBREW_GOLD)
#define gm_QuerySeason ((int (__cdecl*)(pos14_7f4c00*))0x5254c0)
#define d2_StartScreenFade ((void* (__cdecl*)(int,int,int,int,int,int,int))0x4767c0)
#define d2_SetBackdropResource ((void (__cdecl*)(int))0x46cfc0)
#define d2_ClearBackdropResource ((void (__cdecl*)(void))0x541cb0)
#define d2_ReleaseOverlaySprite ((void (__cdecl*)(void*))0x476850)
#define d2_ToggleActionPopupBar ((void (__cdecl*)(int))0x53dc50)
#define d2_GetFormWindow ((int (__cdecl*)(int,int))0x475fe0)
#define d2_UpdateHudVisibility ((void (__cdecl*)(int))0x522140)
#define d2_RestoreHudPanels ((void (__cdecl*)(void))0x524050)
#define ai_IsEntityTurnActive ((int (__cdecl*)(void*))0x47dd80)
#define gm_IsNpcEntityState ((int (__cdecl*)(void*))0x47e8a0)
#define fcn_00503e80 ((void* (__cdecl*)(void))0x501030)
#define gm_LocalPlayerSlot (*(int*)0x6f25b8)
#define gm_ClientModeFlags (*(unsigned char*)0x6f23f8)
#define gm_TurnTickCounter (*(int*)0x6f2598)
#define gm_RoundSummaryShown (*(int*)0x6f25c0)
#define he_Event0x85Enabled (*(int*)0x6f2438)
#define io_OptHints (*(unsigned char*)0x6f366b)
#define gm_SelectedMissionIndex (*(signed char*)0x624588)
#define cut_PendingCutscenesReady (*(int*)0x624568)
#define d2_InfoPanelFormId (*(int*)0x623868)
#define d2_CurrentWindowId (*(int*)0x6ed938)
#define gm_ActiveTownIndex (*(unsigned char*)0x6f1bc5)
#define gm_CachedSeasonIndex (*(int*)0x760454)
#define hst_DueHistoryScrollActive (*(int*)0xf83650)
#define gm_GameTime (*(pos14_7f4c00*)0x770ae0)
#define gm_EntitySlotTable ((char*)0x770b80)
#define lpGebaeudePROT (*(unsigned char**)0x7e3f30)
#define he_ApEvents ((HE_AP_EVENT*)0x758ca0)
#define gm_BuildingOpenHours ((float*)0x617810)
#define gm_BuildingCloseHours ((float*)0x617820)
#define flt_0_005 (*(float*)0x5eceb0)
#define flt_0_75 (*(float*)0x5eb94c)
#define d2_DirtyMaxX (*(int*)0xfb9060)
#define d2_DirtyMaxY (*(int*)0xfb9064)
#define d2_DirtyMinX (*(int*)0xfb9068)
#define d2_DirtyMinY (*(int*)0xfb906c)
#define d2_ScreenHeight (*(short*)0xfb9070)
#define d2_ViewportWidth (*(short*)0xfb9072)
#define d3_ViewportLeft_2 (*(int*)0x6248ac)
#define d3_ViewportTop_2 (*(int*)0x6248b0)
#define d3_ViewportRight_2 (*(int*)0x6248b4)
#define d3_ViewportBottom_2 (*(int*)0x6248b8)
#define str_Beamed_home (*(int*)0x6253ac)
#define g_6a42fc (*(int*)0x6253b0)
#define g_6a4300 (*(int*)0x6253b4)
#define d2_DialogButtonAction (*(int*)0xf8a668)
#define io_LastKeyScancode ((unsigned char*)0x1468410)
#define TURN_ACCEPT_ACTION 0
#define TURN_CALLBACK 0x538740
#define TURN_PAUSED_CALLBACK 0x5315f0
#define TURN_TRACE_NAME 0x5ff6c8
#define TURN_WINDOW_STRIDE 0x3c4
#define TURN_SUMMARY_BYTES 0x210
#define imp_timeGetTime (*(int (__stdcall **)(void))0x5eb284)
#define ADDR_10161B4 0xf8f384
#define d2_DialogCloseRequested (*(int*)0x6f22a0)
#define main_LoopFlags (*(int*)0x760638)
#else
#define TURN_ACCEPT_ACTION 2
#if defined(REBREW_GOLDDE)
#define TURN_CALLBACK 0x526b30
#define TURN_PAUSED_CALLBACK 0x51f960
#define TURN_TRACE_NAME 0x628980
#else
#define TURN_CALLBACK 0x540020
#define TURN_PAUSED_CALLBACK 0x538060
#define TURN_TRACE_NAME 0x67e330
#endif
#define TURN_WINDOW_STRIDE 972
#define TURN_SUMMARY_BYTES 0x220
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x526b30: addresses read from its body (D18) */
#define ADDR_10161B4 0xfbb614
#else
#define ADDR_10161B4 0x10161b4
#endif
#endif
/* ADDRESS: GOLD 0x00538740 */
/* ADDRESS: GOLDTL 0x00540020 */
/* ADDRESS: GOLDDE 0x00526b30 */
void __cdecl gm_BeginPlayerTurn(void)
{
	int i;
	int agebits;
	int cand;
	int left;
	Pos pos;
	Ev evs[2];
	Ev tm;
	unsigned char arr[TURN_SUMMARY_BYTES];
	ENTITY_TABLE_ENTRY* v5;
	int season;
	void* hp;
	void* wait;
	void* obj;
	int n;
	int w;

	v5 = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(SLOTPTR(gm_LocalPlayerSlot & 0xffff));
	hp = 0;
	gm_GetSeason((int*) &gm_GameTime);
	pos.clock.a = gm_GameTime.a;
	pos.clock.b = gm_GameTime.b;
	pos.clock.c = gm_GameTime.c;
	pos.clock.d = gm_GameTime.d;
	if ((gm_ClientModeFlags & 4) && (gm_TurnTickCounter > 1)) {
		pos.clock.a++;
	}
	season = gm_QuerySeason((pos14_7f4c00*) &pos);
	ahm_DealPlayerPrototypes();
	v5->f_58 = 0.5f;
	v5->f_5c = 1.0f;
	v5->f_60 = 1.0f;

	if (cut_PendingCutscenesReady != 0) {
		d2_DirtyMinX = 0;
		d2_DirtyMaxX = d2_ViewportWidth;
		d2_DirtyMaxY = 0;
		d2_DirtyMinY = d2_ScreenHeight;
		if (gm_RoundSummaryShown == 0) {
			hp = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) str_BLACK, 0, 1);
			while (!(*(unsigned char*) hp & 4)) {
				main_RunFrameLoop(0, 0x24087);
			}
			d2_SetBackdropResource(0x79d);
			d2_ReleaseOverlaySprite(hp);
			d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) str_BLACK, 0x32, 0xa);
		}
	}
	if (gm_ClientModeFlags & 4) {
		sv_WaitForNetworkSync(0x24087);
	}

	gm_BuildDealSummary(gm_LocalPlayerSlot & 0xffff, arr);
	gm_UpdateDaylightSchedule((pos14_7f4c00*) &pos);
	gm_CachedSeasonIndex = gm_QuerySeason((pos14_7f4c00*) &pos);
	gm_FindRichestEntity(&pos.out, &i);
	i = 0;
	tm.stamp = pos.clock.a;
	tm.now = (*(int (__stdcall **) (void)) &imp_timeGetTime) ();
	wait = cm_RequestSysMessage(0, &tm);
	while (cm_GetCommandStatus(wait) == 0) {
		cm_StepCommandQueue();
	}
	tb_SetCallbackPaused(TURN_PAUSED_CALLBACK, 1);

	if ((gm_ClientModeFlags & 0x80) == 0) {
		if (he_StartHandlungSearch(1, 0, 0x66) == 0) {
			memset(evs, 0, sizeof(evs));
			evs[0].ent = SLOT4(gm_LocalPlayerSlot & 0xffff);
			evs[0].year = gm_GameTime.a;
			evs[0].id = 0x66;
			evs[0].kind = -1;
			evs[0].visible = 1;
			evs[0].mon = gm_GameTime.b;
			evs[0].day = gm_GameTime.c;
			evs[0].wd = gm_GameTime.d;
			cm_SendCopyEntityData(&evs[0]);
		}
		if (he_StartHandlungSearch(1, 0, 0x70) == 0) {
			memset(evs, 0, sizeof(evs));
			evs[0].ent = SLOT4(gm_LocalPlayerSlot & 0xffff);
			evs[0].year = gm_GameTime.a;
			evs[0].id = 0x70;
			evs[0].kind = -1;
			evs[0].visible = 1;
			evs[0].mon = gm_GameTime.b;
			evs[0].day = gm_GameTime.c;
			evs[0].wd = gm_GameTime.d;
			cm_SendCopyEntityData(&evs[0]);
		}
		if (he_StartHandlungSearch(1, 0, 0x68) == 0) {
			memset(evs, 0, sizeof(evs));
			evs[0].ent = SLOT4(gm_LocalPlayerSlot & 0xffff);
			evs[0].year = gm_GameTime.a;
			evs[0].id = 0x68;
			evs[0].kind = -1;
			evs[0].visible = 1;
			evs[0].mon = gm_GameTime.b;
			evs[0].day = gm_GameTime.c;
			evs[0].wd = gm_GameTime.d;
			cm_SendCopyEntityData(&evs[0]);
		}
	}
	if (he_Event0x85Enabled != 0) {
		if (he_StartHandlungSearch(1, 0, 0x85) == 0) {
			memset(evs, 0, sizeof(evs));
			evs[0].ent = SLOT4(gm_LocalPlayerSlot & 0xffff);
			evs[0].year = gm_GameTime.a;
			evs[0].id = 0x85;
			evs[0].kind = -1;
			evs[0].visible = 1;
			evs[0].mon = gm_GameTime.b;
			evs[0].day = gm_GameTime.c;
			evs[0].wd = gm_GameTime.d;
			cm_SendCopyEntityData(&evs[0]);
		}
	}
	if (he_StartHandlungSearch(1, 0, 0x7c) == 0) {
		memset(evs, 0, sizeof(evs));
		evs[0].ent = SLOT4(gm_LocalPlayerSlot & 0xffff);
		evs[0].year = gm_GameTime.a;
		evs[0].id = 0x7c;
		evs[0].kind = -1;
		evs[0].visible = 1;
		evs[0].mon = gm_GameTime.b;
		evs[0].day = gm_GameTime.c;
		evs[0].wd = gm_GameTime.d;
		cm_SendCopyEntityData(&evs[0]);
	}
	if (he_StartHandlungSearch(1, 0, 0x93) == 0) {
		memset(evs, 0, sizeof(evs));
		evs[0].ent = SLOT4(gm_LocalPlayerSlot & 0xffff);
		evs[0].year = gm_GameTime.a;
		evs[0].id = 0x93;
		evs[0].kind = -1;
		evs[0].visible = 1;
		evs[0].mon = gm_GameTime.b;
		evs[0].day = gm_GameTime.c;
		evs[0].wd = gm_GameTime.d;
		cm_SendCopyEntityData(&evs[0]);
	}
	if (he_StartHandlungSearch(1, 0, 0x84) == 0 && io_OptHints != 0) {
		memset(evs, 0, sizeof(evs));
		evs[0].ent = SLOT4(gm_LocalPlayerSlot & 0xffff);
		evs[0].year = gm_GameTime.a;
		evs[0].id = 0x84;
		evs[0].kind = -1;
		evs[0].visible = 1;
		evs[0].mon = gm_GameTime.b;
		evs[0].day = gm_GameTime.c;
		evs[0].wd = gm_GameTime.d;
		cm_SendCopyEntityData(&evs[0]);
	}

	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 0);
	}
	d2_ToggleActionPopupBar(0xffff);
	if (cut_PendingCutscenesReady != 0) {
		w = d2_CreateScrollPerga();
		d2_SetForm(w, 2);
		io_AppendText(0x7d);
		d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, d2_GetFormWindow(w, 1), 0x767);
		*(int*) (ADDR_10161B4 + d2_GetFormWindow(w, 1) * TURN_WINDOW_STRIDE) = 0x18;
		d2_SetForm(w, 1);
		io_AppendText(0x2051, &pos, (int) gm_BuildingOpenHours[season],
			     (int) gm_BuildingCloseHours[season] % 12);
		io_AppendText(0x1ef9);
		io_AppendText(0x1eff, *(int*) (SLOTPTR(gm_LocalPlayerSlot & 0xffff) + 0x190));
		i = 0;
		while (i < 0x100) {
			if ((he_ApEvents[i].value_08 != 0
			     || he_ApEvents[i].value_0c != 0
			     || he_ApEvents[i].name[0] != 0)
			    && he_ApEvents[i].subject_id == (gm_LocalPlayerSlot & 0xffff)) {
				if (he_ApEvents[i].value_08 != 0) {
					if (he_ApEvents[i].value_08 >= 0) {
						io_AppendText(0x1efc,
							     he_ApEvents[i].name,
							     he_ApEvents[i].value_08);
					} else {
						io_AppendText(0x1efb,
							     he_ApEvents[i].name,
							     he_ApEvents[i].value_08);
					}
				} else if (he_ApEvents[i].value_0c > 0) {
					io_AppendText(0x1efe,
						     he_ApEvents[i].name,
						     he_ApEvents[i].value_0c);
				} else if (he_ApEvents[i].value_0c < 0) {
					io_AppendText(0x1efd,
						     he_ApEvents[i].name,
						     he_ApEvents[i].value_0c);
				} else {
					io_AppendText(0x1efb,
						     he_ApEvents[i].name);
				}
			}
			i++;
		}
		for (i = 0; arr[4 + i * 5] != 0; i++) {
			if (i >= 9) {
				break;
			}
			io_AppendText(0x1efd, arr[4 + i * 5] + 0x253, *(int*) (arr + 5 + i * 5));
		}
		io_AppendText(0x1efa, *(int*) (SLOTPTR(gm_LocalPlayerSlot & 0xffff) + 0x194));
		while (main_RunFrameLoop(TURN_CALLBACK, 0x24087) != 0) {
			if (d2_DialogButtonAction == TURN_ACCEPT_ACTION || io_LastKeyScancode[0] == 0x1c) {
				d2_DialogCloseRequested = 1;
			}
		}
		hp = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) str_BLACK, 0x1e, 1);
		while (!(*(unsigned char*) hp & 4)) {
			main_RunFrameLoop(0, main_LoopFlags | 0x80);
		}
		d2_DestroyScrollPerga();
		d2_ClearBackdropResource();
	}
	cm_RequestTransferCurrencyNoKill(-1, SLOT4(gm_LocalPlayerSlot & 0xffff), gm_ActiveTownIndex,
		     -he_SumEventCostsForSubject(gm_LocalPlayerSlot & 0xffff));
	gm_SendRandomTurnEvents(3, SLOT4(gm_LocalPlayerSlot & 0xffff));
	cm_RequestSysMessage(1, 0);
	if (gm_ClientModeFlags & 4) {
		sv_WaitForNetworkSync(0x24087);
	}
	d2_DirtyMinX = d3_ViewportRight_2;
	d2_DirtyMaxX = d3_ViewportLeft_2;
	d2_DirtyMaxY = d3_ViewportTop_2;
	d2_DirtyMinY = d3_ViewportBottom_2;
	d3_ResetWorldSceneState();
	d2_UpdateHudVisibility(1);
	d2_RestoreHudPanels();
	if (cut_PendingCutscenesReady != 0) {
		if (hp != 0) {
			d2_ReleaseOverlaySprite(hp);
		}
		d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) str_BLACK, 0x32, 0xa);
	}
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 1);
	}
	if (gm_SelectedMissionIndex != 5 && gm_SelectedMissionIndex > -1) {
		if (he_StartHandlungSearch(2, 0, 0x4c, 2, gm_LocalPlayerSlot & 0xffff) == 0) {
			memset(evs, 0, sizeof(evs));
			evs[0].id = 0x4c;
			evs[0].ent = SLOT4(gm_LocalPlayerSlot & 0xffff);
			evs[0].kind = SLOT4(gm_LocalPlayerSlot & 0xffff);
			evs[0].f10 = 0;
			evs[0].f14 = 0;
			evs[0].year = gm_GameTime.a;
			evs[0].mon = gm_GameTime.b;
			evs[0].day = gm_GameTime.c;
			evs[0].wd = gm_GameTime.d;
			evs[0].visible = 1;
			cm_SendCopyEntityData(&evs[0]);
		}
	}

	if (gm_ClientModeFlags & 8) {
		char* p;

		p = gm_StartFilteredEntitySearch(1, 0, 0x44);
		obj = gm_QueryEntities(((BUILDING_RECORD*) p)->f_5d.s32, 1, 4, 0x1d);
		if (obj != 0) {
			char* s;
			int ent;

			do {
				ent = *(int*) ((char*) obj + 0x3b);
				p = gm_StartFilteredEntitySearch(1, 1, *(int*) ((char*) obj + 0x1c));
				if (p != 0
				    && (s = SLOTPTR(*(unsigned short*) (p + 0x27))) != 0
				    && gm_IsLocalSimEntity(s) != 0)
					ch_SetVisible(ent, 1);
				else
					ch_SetVisible(ent, 0);
			} while ((obj = gm_NextEntityQueryMatch()) != 0);
		}
	}

	for (i = 0; i < 0x300; i++) {
		int leftw;

		if (*(unsigned short*) SLOTPTR(i) == 0xffff) {
			continue;
		}
		if (*(unsigned char*) (SLOTPTR(i) + 2) == 6 || *(unsigned char*) (SLOTPTR(i) + 2) == 7) {
			continue;
		}
		leftw = gm_AccumulateTyped2(SLOTPTR(i)) * 75;
		left = leftw;
		n = 0;
		obj = gm_StartFilteredEntitySearch(1, 4, i);
		if (obj != 0) {
			do {
				if (gm_GetBuildingTypeCategory(OBJBYTE) == 1 || gm_GetBuildingTypeCategory(OBJBYTE) == 4
				    || gm_GetBuildingTypeCategory(OBJBYTE) == 2 || ENTTYPE(OBJBYTE) == 0x13
				    || ENTTYPE(OBJBYTE) == 4 || ENTTYPE(OBJBYTE) == 0x10
				    || ENTTYPE(OBJBYTE) == 5 || ENTTYPE(OBJBYTE) == 9) {
					unsigned char c = ENTCLASS(OBJBYTE);

					if (c == 1) {
						n += 2;
					} else if (c == 2) {
						n += 4;
					} else if (c == 3) {
						n += 8;
					}
				}
				if (ai_IsEntityTurnActive(SLOTPTR(i)) != 0 || *(unsigned char*) (SLOTPTR(i) + 2) == 1) {
					if (gm_GetEntityMood(obj) < gm_RandomMod(0x5a)) {
						ENTITY_TABLE_ENTRY* ent;

						cand = gm_CalculateGebaeudeValue(obj, 0x64);
						*(float*) &agebits = (float) cand * flt_0_005;
						if (32.0f > *(float*) &agebits) {
							*(float*) &agebits = 32.0f;
						}
						if ((*(float*) &cand = left) * flt_0_75 > *(float*) &agebits) {
							memset(evs, 0, sizeof(evs));
							evs[0].id = 0x1c;
							evs[0].kind = -1;
							evs[0].visible = 1;
							evs[0].f5c = 0xa;
							evs[0].ent = SLOT4(i);
							evs[0].f58 = *(int*) ((char*) obj + 1);
							cm_SendLogAction(TURN_TRACE_NAME);
							cm_RequestMoveCredits(-1, SLOT4(i), gm_ActiveTownIndex,
								     (*(float*) &agebits));
							cm_SendCopyEntityData(&evs[0]);
							cm_SendTraceEnd(TURN_TRACE_NAME);
							ent = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(SLOTPTR(i));
							if (ent != 0) {
								ent->f_44 =
									((float) ent->f_44
									       + *(float*) &agebits);
							}
							leftw = (*(float*) &cand - *(float*) &agebits);
							left = leftw;
						}
					}
				}
			} while ((obj = fcn_00503e80()) != 0);
		}

		obj = gm_StartFilteredEntitySearch(1, 4, i);
		if (obj != 0) {
			do {
				unsigned char c;
				int v;

				if (gm_GetBuildingTypeCategory(OBJBYTE) != 1 && gm_GetBuildingTypeCategory(OBJBYTE) != 4
				    && gm_GetBuildingTypeCategory(OBJBYTE) != 2 && ENTTYPE(OBJBYTE) != 0x13
				    && ENTTYPE(OBJBYTE) != 4 && ENTTYPE(OBJBYTE) != 0x10
				    && ENTTYPE(OBJBYTE) != 5 && ENTTYPE(OBJBYTE) != 9) {
					goto next2;
				}
				c = ENTCLASS(OBJBYTE);
				if (c == 1) {
					*(int*) ((char*) obj + 0x39) = leftw * 2 / n;
					v = (*(int*) ((char*) obj + 0x39) < 0) ? 0 : *(int*) ((char*) obj + 0x39);
					*(int*) ((char*) obj + 0x39) = v;
					if (ENTTYPE(OBJBYTE) == 5) {
						if (v >= 0x2ee00) {
							v = 0x2ee00;
						}
					} else if (v >= 0xfa00) {
						v = 0xfa00;
					}
					*(int*) ((char*) obj + 0x39) = v;
				} else if (c == 2) {
					*(int*) ((char*) obj + 0x39) = leftw * 4 / n;
					v = (*(int*) ((char*) obj + 0x39) < 0) ? 0 : *(int*) ((char*) obj + 0x39);
					*(int*) ((char*) obj + 0x39) = v;
					if (ENTTYPE(OBJBYTE) == 5) {
						if (v >= 0x4e200) {
							v = 0x4e200;
						}
					} else if (v >= 0x1f400) {
						v = 0x1f400;
					}
					*(int*) ((char*) obj + 0x39) = v;
				} else if (c == 3) {
					*(int*) ((char*) obj + 0x39) = leftw * 8 / n;
					v = (*(int*) ((char*) obj + 0x39) < 0) ? 0 : *(int*) ((char*) obj + 0x39);
					*(int*) ((char*) obj + 0x39) = v;
					if (ENTTYPE(OBJBYTE) == 5) {
						if (v >= 0x9c400) {
							v = 0x9c400;
						}
					} else if (v >= 0x3e800) {
						v = 0x3e800;
					}
					*(int*) ((char*) obj + 0x39) = v;
				}
next2:
				;
			} while ((obj = fcn_00503e80()) != 0);
		}
	}

	for (i = 0; i < 0x300; i++) {

		if (*(unsigned short*) SLOTPTR(i) == 0xffff) {
			continue;
		}
		((int*) (SLOTPTR(i) + 0x1c8))[0] &= 0xffffe7ff;
		if (gm_IsNpcEntityState(SLOTPTR(i)) != 0) {
			*(int*) (SLOTPTR(i) + 0x1b8) = *(int*) (*(int*) (SLOTPTR(i) + 0x16c) + 0x39);
		}
	}

	cand = -1;
	agebits = -1;
	for (i = 0; i < 0x300; i++) {
#if defined(REBREW_GOLD)
		cand = -1;
		agebits = -1;
#endif
		if (*(char**) (SLOTPTR(i) + 0x184) != 0
		    && he_GetEntityHomeTarget(SLOTPTR(i), &cand, &agebits, &left) != 0
		    && (cand != *(int*) (*(char**) (SLOTPTR(i) + 0x184) + 0x2c)
			|| agebits != *(int*) (*(char**) (SLOTPTR(i) + 0x184) + 0x30))) {
			if (*(int*) (*(char**) (SLOTPTR(i) + 0x184) + 0x28) != -1) {
				evt_RequestScriptExit(evt_FindScriptById(*(int*) (*(char**) (SLOTPTR(i) + 0x184) + 0x28)));
			}
			ch_CancelActionQueue(*(char**) (SLOTPTR(i) + 0x184));
			if (agebits != -1) {
				char* r = ch_CreateAction(*(char**) (SLOTPTR(i) + 0x184), 0x33, left, cand, agebits);

				if (r != 0) {
					r += 0x70;
					*(int*) r = str_Beamed_home;
					*(int*) (r + 4) = g_6a42fc;
					*(int*) (r + 8) = g_6a4300;
				}
			}
		}
		if ((gm_ClientModeFlags & 8) && *(char**) (SLOTPTR(i) + 0x184) != 0
		    && *(unsigned char*) (SLOTPTR(i) + 2) == 0x0d && *(int*) (SLOTPTR(i) + 0x17c) == 0) {
			cm_RequestKillSpieler(*(int*) (SLOTPTR(i) + 4), 1);
		}
	}

	hst_DueHistoryScrollActive = 1;
	amt_NotifyLowRankEligibility(SLOTPTR(gm_LocalPlayerSlot & 0xffff));
	msx_FadeMasterVolumeIfTrackActive(1.0f, 0x7d0);
}
