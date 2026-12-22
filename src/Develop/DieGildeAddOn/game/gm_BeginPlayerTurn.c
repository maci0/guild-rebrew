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
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
#include "he_tables.h"

#include <string.h>

#pragma pack(2)
typedef struct {
	pos14_7f4c00 clock;
	short e;
	short f;
	short out; /* +0x12, written by gm_FindRichestEntity */
} Pos;         /* 0x14 */
#pragma pack()

typedef struct {
	int stamp; /* +0x00 */
	union {
		unsigned char id; /* +0x04 */
		int now;          /* +0x04 */
	};
	int entity_id_feld;    /* +0x08 */
	int kind;              /* +0x0c */
	int f10;               /* +0x10 */
	int f14;               /* +0x14 */
	char pad18[0x10];      /* +0x18..0x27 */
	int year;              /* +0x28 */
	int mon;               /* +0x2c */
	int day;               /* +0x30 */
	short wd;              /* +0x34 */
	unsigned char visible; /* +0x36 */
	char pad37[0x21];      /* +0x37..0x57 */
	int f58;               /* +0x58 */
	int f5c;               /* +0x5c */
	char pad60[0x1c];
} Ev; /* 0x7c */

extern unsigned short gm_LocalPlayerSlot;   /* 0x00774970 */
extern unsigned char gm_ClientModeFlags;    /* 0x007747b0 */
extern int gm_TurnTickCounter;              /* 0x00774950 */
extern int gm_RoundSummaryShown;            /* 0x00774978 */
extern int he_Event0x85Enabled;             /* 0x007747f0 */
extern unsigned char io_OptHints;           /* 0x0077670b */
extern signed char gm_SelectedMissionIndex; /* 0x006a3440 */
extern int cut_PendingCutscenesReady;       /* 0x006a3420 */
extern int d2_InfoPanelFormId;              /* 0x006a25b8 */
extern int d2_CurrentWindowId;              /* 0x00772514 */
extern unsigned char gm_ActiveTownIndex;    /* 0x00773d75 */
extern int gm_CachedSeasonIndex;            /* 0x007e4314 */
extern int hst_DueHistoryScrollActive;      /* 0x01007cd0 */
extern pos14_7f4c00 gm_GameTime;            /* 0x007f4c00 */
extern unsigned char* lpGebaeudePROT;       /* entity type table */
extern float gm_BuildingOpenHours[];
extern float gm_BuildingCloseHours[];
extern float flt_0_005;
extern float flt_0_75;
extern int d2_DirtyMaxX;
extern int d2_DirtyMaxY;
extern int d2_DirtyMinX;
extern int d2_DirtyMinY;
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

extern int d3_ViewportLeft_2;
extern int d3_ViewportTop_2;
extern int d3_ViewportRight_2;
extern int d3_ViewportBottom_2;
extern int str_Beamed_home;
extern int g_6a42fc;
extern int g_6a4300;
extern int d2_DialogButtonAction;
extern unsigned char io_LastKeyScancode[];

int gm_GetSeason(int*);
int gm_QuerySeason(pos14_7f4c00*);
#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
extern Win_1015f40 d2_Windows[0x60];
extern char str_BLACK[6];
extern int d2_DialogCloseRequested;
extern unsigned int(__stdcall* imp_timeGetTime)(void);
extern int main_LoopFlags;
void* d2_StartScreenFade(
	int verbleibend,
	int top,
	int width,
	int height,
	int textureName,
	int duration_ticks,
	int fade_flags
);
int main_RunFrameLoop(int, int);
void d2_SetBackdropResource(int);
void d2_ClearBackdropResource(void);
void d2_ReleaseOverlaySprite(void*);
void sv_WaitForNetworkSync(int);
void d2_DestroyScrollPerga(void);
void gm_BuildDealSummary(int, void*);
void* cm_RequestSysMessage(int, void*);
int cm_GetCommandStatus(void*);
void cm_StepCommandQueue(void);
void tb_SetCallbackPaused(int, int);
HE_ACTION_RECORD* he_StartHandlungSearch(int, ...);
void cm_SendCopyEntityData(void*);
void cm_SendLogAction(int);
void cm_SendTraceEnd(int);
void cm_RequestMoveCredits(int, int, char, int);
int cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
int d2_SetFormVisibility(int, int);
void d2_ToggleActionPopupBar(int);
int d2_CreateScrollPerga(void);
void d2_SetForm(int, int);
int d2_GetFormWindow(int, int);
void d2_AddWindowScrollButtons(int, int, int, int, int);
int io_AppendText(int, ...);
void cm_RequestKillSpieler(int, int);
int he_SumEventCostsForSubject(int);
void d3_ResetWorldSceneState(void);
void d2_UpdateHudVisibility(int);
void d2_RestoreHudPanels(void);
int gm_AccumulateTyped2(void*);
void* gm_StartFilteredEntitySearch(int, int, int);
void* gm_QueryEntities(int, int, int, int);
int gm_NextEntityQueryMatch(void);
int gm_IsLocalSimEntity(void*);
void ch_SetVisible(int, int);
void* gm_FindNextFilteredEntity(void);
int ai_IsEntityTurnActive(void*);
unsigned short gm_RandomMod(int);
int gm_GetEntityMood(void*);
int gm_CalculateGebaeudeValue(void*, int);
int gm_IsNpcEntityState(void*);
void* evt_FindScriptById(int);
void evt_RequestScriptExit(void*);
void ch_CancelActionQueue(void*);
char* ch_CreateAction(void*, int, ...);
void amt_NotifyLowRankEligibility(void*);
void msx_FadeMasterVolumeIfTrackActive(float, int);

#define SLOTPTR(k) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(k)])
#define SLOT4(k) (*(int*) (SLOTPTR(k) + 4))
#define ENTTYPE(t) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(t)].category)
#define ENTCLASS(t) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(t)].level)
#define OBJBYTE (*(unsigned char*) objekt)

#if defined(REBREW_GOLD)
void* d2_CreateOverlaySprite(int, int, int, int, int, int, int);
void d2_DrawSpritesWithSurfaceRestore(int);
void d2_NoOp(void);
void d2_FreeOverlaySprite(void*);
int d2_GetWindowChildByIndex(int, int);
void d2_SetHudVisibility(int);
void d2_ShowTownOverviewOverlay(void);
int gm_CanEvaluateMaster(void*);
void gm_BeginPlayerTurn(void);
void gm_AdvanceGameClock(void);
extern char str_renovieren[11];
#define TURN_CALLBACK ((int) gm_BeginPlayerTurn)
#define TURN_PAUSED_CALLBACK ((int) gm_AdvanceGameClock)
#define TURN_TRACE_NAME ((int) str_renovieren)
#define d2_StartScreenFade d2_CreateOverlaySprite
#define d2_SetBackdropResource d2_DrawSpritesWithSurfaceRestore
#define d2_ClearBackdropResource d2_NoOp
#define d2_ReleaseOverlaySprite d2_FreeOverlaySprite
#define d2_GetFormWindow d2_GetWindowChildByIndex
#define d2_UpdateHudVisibility d2_SetHudVisibility
#define d2_RestoreHudPanels d2_ShowTownOverviewOverlay
#define gm_IsNpcEntityState gm_CanEvaluateMaster
#define TURN_ACCEPT_ACTION 0
#define TURN_WINDOW_STRIDE 0x3c4
#define TURN_SUMMARY_BYTES 0x210
#define ADDR_10161B4 ((int) d2_Windows + 0x264)
#else
void gm_BeginPlayerTurn(void);
void gm_AdvanceGameClock(void);
extern char str_renovieren[11];
#define TURN_CALLBACK ((int) gm_BeginPlayerTurn)
#define TURN_PAUSED_CALLBACK ((int) gm_AdvanceGameClock)
#define TURN_TRACE_NAME ((int) str_renovieren)
#define TURN_ACCEPT_ACTION 2
#define TURN_WINDOW_STRIDE 972
#define TURN_SUMMARY_BYTES 0x220
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x526b30: addresses read from its body (D18) */
#define ADDR_10161B4 ((int) d2_Windows + 0x274)
#else
#define ADDR_10161B4 ((int) d2_Windows + 0x274)
#endif
#endif
/* ADDRESS: GOLD 0x00538740 */
/* ADDRESS: GOLDTL 0x00540020 */
/* ADDRESS: GOLDDETL 0x00526b30 */
/* ADDRESS: GOLDDE 0x005384e0 */
void gm_BeginPlayerTurn(void)
{
	int i;
	int alters_bits;
	int kandidat;
	int verbleibend;
	Pos uhr_pos;
	Ev ereignisse[2];
	Ev timer_msg;
	unsigned char zusammenfassung[TURN_SUMMARY_BYTES];
	ENTITY_TABLE_ENTRY* lokaler_spieler;
	int saison;
	void* fade_overlay;
	void* befehl_wartend;
	void* objekt;
	int anzahl;
	int breite;
	unsigned short zufalls_wurf;

	lokaler_spieler =
		(ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(SLOTPTR(*(unsigned int*) &gm_LocalPlayerSlot & 0xffff));
	fade_overlay = 0;
	gm_GetSeason((int*) &gm_GameTime);
	uhr_pos.clock.a = gm_GameTime.a;
	uhr_pos.clock.b = gm_GameTime.b;
	uhr_pos.clock.c = gm_GameTime.c;
	uhr_pos.clock.d = gm_GameTime.d;
	if ((gm_ClientModeFlags & 4) && (gm_TurnTickCounter > 1)) {
		uhr_pos.clock.a++;
	}
	saison = gm_QuerySeason((pos14_7f4c00*) &uhr_pos);
	ahm_DealPlayerPrototypes();
	lokaler_spieler->f_58 = 0.5f;
	lokaler_spieler->f_5c = 1.0f;
	lokaler_spieler->f_60 = 1.0f;

	if (cut_PendingCutscenesReady != 0) {
		d2_DirtyMinX = 0;
		d2_DirtyMaxX = d2_ViewportWidth;
		d2_DirtyMaxY = 0;
		d2_DirtyMinY = d2_ScreenHeight;
		if (gm_RoundSummaryShown == 0) {
			fade_overlay = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) str_BLACK, 0, 1);
			while (!(*(unsigned char*) fade_overlay & 4)) {
				main_RunFrameLoop(0, 0x24087);
			}
			d2_SetBackdropResource(0x79d);
			d2_ReleaseOverlaySprite(fade_overlay);
			d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) str_BLACK, 0x32, 0xa);
		}
	}
	if (gm_ClientModeFlags & 4) {
		sv_WaitForNetworkSync(0x24087);
	}

	gm_BuildDealSummary(gm_LocalPlayerSlot & 0xffff, zusammenfassung);
	gm_UpdateDaylightSchedule((int) &uhr_pos);
	gm_CachedSeasonIndex = gm_QuerySeason((pos14_7f4c00*) &uhr_pos);
	gm_FindRichestEntity(&uhr_pos.out, &i);
	i = 0;
	timer_msg.stamp = uhr_pos.clock.a;
	timer_msg.now = (*(unsigned int(__stdcall**)(void)) & imp_timeGetTime)();
	befehl_wartend = cm_RequestSysMessage(0, &timer_msg);
	if (cm_GetCommandStatus(befehl_wartend) == 0) {
		do {
			cm_StepCommandQueue();
		} while (cm_GetCommandStatus(befehl_wartend) == 0);
	}
	tb_SetCallbackPaused(TURN_PAUSED_CALLBACK, 1);

	if ((gm_ClientModeFlags & 0x80) == 0) {
		if (he_StartHandlungSearch(1, 0, 0x66) == 0) {
			memset(ereignisse, 0, sizeof(ereignisse));
			ereignisse[0].entity_id_feld = SLOT4(gm_LocalPlayerSlot & 0xffff);
			ereignisse[0].year = gm_GameTime.a;
			ereignisse[0].id = 0x66;
			ereignisse[0].kind = -1;
			ereignisse[0].visible = 1;
			ereignisse[0].mon = gm_GameTime.b;
			ereignisse[0].day = gm_GameTime.c;
			ereignisse[0].wd = gm_GameTime.d;
			cm_SendCopyEntityData(&ereignisse[0]);
		}
		if (he_StartHandlungSearch(1, 0, 0x70) == 0) {
			memset(ereignisse, 0, sizeof(ereignisse));
			ereignisse[0].entity_id_feld = SLOT4(gm_LocalPlayerSlot & 0xffff);
			ereignisse[0].year = gm_GameTime.a;
			ereignisse[0].id = 0x70;
			ereignisse[0].kind = -1;
			ereignisse[0].visible = 1;
			ereignisse[0].mon = gm_GameTime.b;
			ereignisse[0].day = gm_GameTime.c;
			ereignisse[0].wd = gm_GameTime.d;
			cm_SendCopyEntityData(&ereignisse[0]);
		}
		if (he_StartHandlungSearch(1, 0, 0x68) == 0) {
			memset(ereignisse, 0, sizeof(ereignisse));
			ereignisse[0].entity_id_feld = SLOT4(gm_LocalPlayerSlot & 0xffff);
			ereignisse[0].year = gm_GameTime.a;
			ereignisse[0].id = 0x68;
			ereignisse[0].kind = -1;
			ereignisse[0].visible = 1;
			ereignisse[0].mon = gm_GameTime.b;
			ereignisse[0].day = gm_GameTime.c;
			ereignisse[0].wd = gm_GameTime.d;
			cm_SendCopyEntityData(&ereignisse[0]);
		}
	}
	if (he_Event0x85Enabled != 0) {
		if (he_StartHandlungSearch(1, 0, 0x85) == 0) {
			memset(ereignisse, 0, sizeof(ereignisse));
			ereignisse[0].entity_id_feld = SLOT4(gm_LocalPlayerSlot & 0xffff);
			ereignisse[0].year = gm_GameTime.a;
			ereignisse[0].id = 0x85;
			ereignisse[0].kind = -1;
			ereignisse[0].visible = 1;
			ereignisse[0].mon = gm_GameTime.b;
			ereignisse[0].day = gm_GameTime.c;
			ereignisse[0].wd = gm_GameTime.d;
			cm_SendCopyEntityData(&ereignisse[0]);
		}
	}
	if (he_StartHandlungSearch(1, 0, 0x7c) == 0) {
		memset(ereignisse, 0, sizeof(ereignisse));
		ereignisse[0].entity_id_feld = SLOT4(gm_LocalPlayerSlot & 0xffff);
		ereignisse[0].year = gm_GameTime.a;
		ereignisse[0].id = 0x7c;
		ereignisse[0].kind = -1;
		ereignisse[0].visible = 1;
		ereignisse[0].mon = gm_GameTime.b;
		ereignisse[0].day = gm_GameTime.c;
		ereignisse[0].wd = gm_GameTime.d;
		cm_SendCopyEntityData(&ereignisse[0]);
	}
	if (he_StartHandlungSearch(1, 0, 0x93) == 0) {
		memset(ereignisse, 0, sizeof(ereignisse));
		ereignisse[0].entity_id_feld = SLOT4(gm_LocalPlayerSlot & 0xffff);
		ereignisse[0].year = gm_GameTime.a;
		ereignisse[0].id = 0x93;
		ereignisse[0].kind = -1;
		ereignisse[0].visible = 1;
		ereignisse[0].mon = gm_GameTime.b;
		ereignisse[0].day = gm_GameTime.c;
		ereignisse[0].wd = gm_GameTime.d;
		cm_SendCopyEntityData(&ereignisse[0]);
	}
	if (he_StartHandlungSearch(1, 0, 0x84) == 0 && io_OptHints != 0) {
		memset(ereignisse, 0, sizeof(ereignisse));
		ereignisse[0].entity_id_feld = SLOT4(gm_LocalPlayerSlot & 0xffff);
		ereignisse[0].year = gm_GameTime.a;
		ereignisse[0].id = 0x84;
		ereignisse[0].kind = -1;
		ereignisse[0].visible = 1;
		ereignisse[0].mon = gm_GameTime.b;
		ereignisse[0].day = gm_GameTime.c;
		ereignisse[0].wd = gm_GameTime.d;
		cm_SendCopyEntityData(&ereignisse[0]);
	}

	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 0);
	}
	d2_ToggleActionPopupBar(0xffff);
	if (cut_PendingCutscenesReady != 0) {
		breite = d2_CreateScrollPerga();
		d2_SetForm(breite, 2);
		io_AppendText(0x7d);
		d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, d2_GetFormWindow(breite, 1), 0x767);
		*(int*) (ADDR_10161B4 + d2_GetFormWindow(breite, 1) * TURN_WINDOW_STRIDE) = 0x18;
		d2_SetForm(breite, 1);
		io_AppendText(0x2051, &uhr_pos, (int) gm_BuildingOpenHours[saison], (int) gm_BuildingCloseHours[saison] % 12);
		io_AppendText(0x1ef9);
		io_AppendText(0x1eff, *(int*) (SLOTPTR(gm_LocalPlayerSlot & 0xffff) + 0x190));
		i = 0;
		while (i < 0x100) {
			if ((he_ApEvents[i].health_delta != 0 || he_ApEvents[i].currency_delta != 0 ||
				 he_ApEvents[i].name[0] != 0) &&
				he_ApEvents[i].subject_slot_index == (*(unsigned int*) &gm_LocalPlayerSlot & 0xffff)) {
				if (he_ApEvents[i].health_delta != 0) {
					if (he_ApEvents[i].health_delta >= 0) {
						io_AppendText(0x1efc, he_ApEvents[i].name, he_ApEvents[i].health_delta);
					}
					else {
						io_AppendText(0x1efb, he_ApEvents[i].name, he_ApEvents[i].health_delta);
					}
				}
				else if (he_ApEvents[i].currency_delta > 0) {
					io_AppendText(0x1efe, he_ApEvents[i].name, he_ApEvents[i].currency_delta);
				}
				else if (he_ApEvents[i].currency_delta < 0) {
					io_AppendText(0x1efd, he_ApEvents[i].name, he_ApEvents[i].currency_delta);
				}
				else {
					io_AppendText(0x1efb, he_ApEvents[i].name);
				}
			}
			i++;
		}
		for (i = 0; zusammenfassung[4 + i * 5] != 0; i++) {
			if (i >= 9) {
				break;
			}
			io_AppendText(0x1efd, zusammenfassung[4 + i * 5] + 0x253, *(int*) (zusammenfassung + 5 + i * 5));
		}
		io_AppendText(0x1efa, *(int*) (SLOTPTR(gm_LocalPlayerSlot & 0xffff) + 0x194));
		while (main_RunFrameLoop(TURN_CALLBACK, 0x24087) != 0) {
			if (d2_DialogButtonAction == TURN_ACCEPT_ACTION || io_LastKeyScancode[0] == 0x1c) {
				d2_DialogCloseRequested = 1;
			}
		}
		fade_overlay = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) str_BLACK, 0x1e, 1);
		while (!(*(unsigned char*) fade_overlay & 4)) {
			main_RunFrameLoop(0, main_LoopFlags | 0x80);
		}
		d2_DestroyScrollPerga();
		d2_ClearBackdropResource();
	}
	cm_RequestTransferCurrencyNoKill(
		-1,
		SLOT4(gm_LocalPlayerSlot & 0xffff),
		gm_ActiveTownIndex,
		-he_SumEventCostsForSubject(*(unsigned int*) &gm_LocalPlayerSlot & 0xffff)
	);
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
		if (fade_overlay != 0) {
			d2_ReleaseOverlaySprite(fade_overlay);
		}
		d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) str_BLACK, 0x32, 0xa);
	}
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 1);
	}
	if (gm_SelectedMissionIndex != 5 && gm_SelectedMissionIndex > -1) {
		if (he_StartHandlungSearch(2, 0, 0x4c, 2, gm_LocalPlayerSlot & 0xffff) == 0) {
			memset(ereignisse, 0, sizeof(ereignisse));
			ereignisse[0].id = 0x4c;
			ereignisse[0].entity_id_feld = SLOT4(gm_LocalPlayerSlot & 0xffff);
			ereignisse[0].kind = SLOT4(gm_LocalPlayerSlot & 0xffff);
			ereignisse[0].f10 = 0;
			ereignisse[0].f14 = 0;
			ereignisse[0].year = gm_GameTime.a;
			ereignisse[0].mon = gm_GameTime.b;
			ereignisse[0].day = gm_GameTime.c;
			ereignisse[0].wd = gm_GameTime.d;
			ereignisse[0].visible = 1;
			cm_SendCopyEntityData(&ereignisse[0]);
		}
	}

	if (gm_ClientModeFlags & 8) {
		char* p;

		p = gm_StartFilteredEntitySearch(1, 0, 0x44);
		objekt = gm_QueryEntities(((BUILDING_RECORD*) p)->object_list_head.s32, 1, 4, 0x1d);
		if (objekt != 0) {
			char* s;
			int entity_id_feld;

			do {
				entity_id_feld = *(int*) ((char*) objekt + 0x3b);
				p = gm_StartFilteredEntitySearch(1, 1, *(int*) ((char*) objekt + 0x1c));
				if (p != 0 && (s = SLOTPTR(*(unsigned short*) (p + 0x27))) != 0 && gm_IsLocalSimEntity(s) != 0) {
					ch_SetVisible(entity_id_feld, 1);
				}
				else {
					ch_SetVisible(entity_id_feld, 0);
				}
				/* NOLINTNEXTLINE(clang-diagnostic-int-conversion): query match returns entity ptr as int. */
			} while ((objekt = (void*) gm_NextEntityQueryMatch()) != 0);
		}
	}

	for (i = 0; i < 0x300; i++) {
		int rest_breite;

		if (*(unsigned short*) SLOTPTR(i) == 0xffff) {
			continue;
		}
		if (*(unsigned char*) (SLOTPTR(i) + 2) == 6 || *(unsigned char*) (SLOTPTR(i) + 2) == 7) {
			continue;
		}
		rest_breite = gm_AccumulateTyped2(SLOTPTR(i)) * 75;
		verbleibend = rest_breite;
		anzahl = 0;
		objekt = gm_StartFilteredEntitySearch(1, 4, i);
		if (objekt != 0) {
			do {
				if (gm_GetBuildingTypeCategory(OBJBYTE) == 1 || gm_GetBuildingTypeCategory(OBJBYTE) == 4 ||
					gm_GetBuildingTypeCategory(OBJBYTE) == 2 || ENTTYPE(OBJBYTE) == 0x13 || ENTTYPE(OBJBYTE) == 4 ||
					ENTTYPE(OBJBYTE) == 0x10 || ENTTYPE(OBJBYTE) == 5 || ENTTYPE(OBJBYTE) == 9) {
					unsigned char c = ENTCLASS(OBJBYTE);

					if (c == 1) {
						anzahl += 2;
					}
					else if (c == 2) {
						anzahl += 4;
					}
					else if (c == 3) {
						anzahl += 8;
					}
				}
				if (ai_IsEntityTurnActive(SLOTPTR(i)) != 0 || *(unsigned char*) (SLOTPTR(i) + 2) == 1) {
					zufalls_wurf = gm_RandomMod(0x5a);

					if (gm_GetEntityMood(objekt) < zufalls_wurf) {
						ENTITY_TABLE_ENTRY* entity_id_feld;

						kandidat = gm_CalculateGebaeudeValue(objekt, 0x64);
						*(float*) &alters_bits = (float) kandidat * flt_0_005;
						if (32.0f > *(float*) &alters_bits) {
							*(float*) &alters_bits = 32.0f;
						}
						if ((*(float*) & kandidat = verbleibend) * flt_0_75 > *(float*) &alters_bits) {
							memset(ereignisse, 0, sizeof(ereignisse));
							ereignisse[0].id = 0x1c;
							ereignisse[0].kind = -1;
							ereignisse[0].visible = 1;
							ereignisse[0].f5c = 0xa;
							ereignisse[0].entity_id_feld = SLOT4(i);
							ereignisse[0].f58 = *(int*) ((char*) objekt + 1);
							cm_SendLogAction(TURN_TRACE_NAME);
							cm_RequestMoveCredits(-1, SLOT4(i), gm_ActiveTownIndex, (*(float*) &alters_bits));
							cm_SendCopyEntityData(&ereignisse[0]);
							cm_SendTraceEnd(TURN_TRACE_NAME);
							entity_id_feld = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(SLOTPTR(i));
							if (entity_id_feld != 0) {
								entity_id_feld->f_44 = ((float) entity_id_feld->f_44 + *(float*) &alters_bits);
							}
							rest_breite = (*(float*) &kandidat - *(float*) &alters_bits);
							verbleibend = rest_breite;
						}
					}
				}
			} while ((objekt = gm_FindNextFilteredEntity()) != 0);
		}

		objekt = gm_StartFilteredEntitySearch(1, 4, i);
		if (objekt != 0) {
			do {
				unsigned char c;
				int v;

				if (gm_GetBuildingTypeCategory(OBJBYTE) != 1 && gm_GetBuildingTypeCategory(OBJBYTE) != 4 &&
					gm_GetBuildingTypeCategory(OBJBYTE) != 2 && ENTTYPE(OBJBYTE) != 0x13 && ENTTYPE(OBJBYTE) != 4 &&
					ENTTYPE(OBJBYTE) != 0x10 && ENTTYPE(OBJBYTE) != 5 && ENTTYPE(OBJBYTE) != 9) {
					goto next2;
				}
				c = ENTCLASS(OBJBYTE);
				if (c == 1) {
					*(int*) ((char*) objekt + 0x39) = rest_breite * 2 / anzahl;
					v = (*(int*) ((char*) objekt + 0x39) < 0) ? 0 : *(int*) ((char*) objekt + 0x39);
					*(int*) ((char*) objekt + 0x39) = v;
					if (ENTTYPE(OBJBYTE) == 5) {
						if (v >= 0x2ee00) {
							v = 0x2ee00;
						}
					}
					else if (v >= 0xfa00) {
						v = 0xfa00;
					}
					*(int*) ((char*) objekt + 0x39) = v;
				}
				else if (c == 2) {
					*(int*) ((char*) objekt + 0x39) = rest_breite * 4 / anzahl;
					v = (*(int*) ((char*) objekt + 0x39) < 0) ? 0 : *(int*) ((char*) objekt + 0x39);
					*(int*) ((char*) objekt + 0x39) = v;
					if (ENTTYPE(OBJBYTE) == 5) {
						if (v >= 0x4e200) {
							v = 0x4e200;
						}
					}
					else if (v >= 0x1f400) {
						v = 0x1f400;
					}
					*(int*) ((char*) objekt + 0x39) = v;
				}
				else if (c == 3) {
					*(int*) ((char*) objekt + 0x39) = rest_breite * 8 / anzahl;
					v = (*(int*) ((char*) objekt + 0x39) < 0) ? 0 : *(int*) ((char*) objekt + 0x39);
					*(int*) ((char*) objekt + 0x39) = v;
					if (ENTTYPE(OBJBYTE) == 5) {
						if (v >= 0x9c400) {
							v = 0x9c400;
						}
					}
					else if (v >= 0x3e800) {
						v = 0x3e800;
					}
					*(int*) ((char*) objekt + 0x39) = v;
				}
			next2:;
			} while ((objekt = gm_FindNextFilteredEntity()) != 0);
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

	kandidat = -1;
	alters_bits = -1;
	for (i = 0; i < 0x300; i++) {
		kandidat = -1;
		alters_bits = -1;
#if defined(REBREW_GOLD)
		kandidat = -1;
		alters_bits = -1;
#endif
		if (*(char**) (SLOTPTR(i) + 0x184) != 0 &&
			he_GetEntityHomeTarget(SLOTPTR(i), &kandidat, &alters_bits, &verbleibend) != 0 &&
			(kandidat != *(int*) (*(char**) (SLOTPTR(i) + 0x184) + 0x2c) ||
			 alters_bits != *(int*) (*(char**) (SLOTPTR(i) + 0x184) + 0x30))) {
			if (*(int*) (*(char**) (SLOTPTR(i) + 0x184) + 0x28) != -1) {
				evt_RequestScriptExit(evt_FindScriptById(*(int*) (*(char**) (SLOTPTR(i) + 0x184) + 0x28)));
			}
			ch_CancelActionQueue(*(char**) (SLOTPTR(i) + 0x184));
			if (alters_bits != -1) {
				char* r = ch_CreateAction(*(char**) (SLOTPTR(i) + 0x184), 0x33, verbleibend, kandidat, alters_bits);

				if (r != 0) {
					r += 0x70;
					*(int*) r = str_Beamed_home;
					*(int*) (r + 4) = g_6a42fc;
					*(int*) (r + 8) = g_6a4300;
				}
			}
		}
		if ((gm_ClientModeFlags & 8) && *(char**) (SLOTPTR(i) + 0x184) != 0 &&
			*(unsigned char*) (SLOTPTR(i) + 2) == 0x0d && *(int*) (SLOTPTR(i) + 0x17c) == 0) {
			cm_RequestKillSpieler(*(int*) (SLOTPTR(i) + 4), 1);
		}
	}

	hst_DueHistoryScrollActive = 1;
	amt_NotifyLowRankEligibility(SLOTPTR(gm_LocalPlayerSlot & 0xffff));
	msx_FadeMasterVolumeIfTrackActive(1.0f, 0x7d0);
}
