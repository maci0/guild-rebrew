/* clang-format off */
#include <string.h>
#include "Units/units_storage.h"
#include "Units/d3/d3_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include <stdio.h>
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d3/d3_object_view.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/DieGildeAddOn/game/head_set.h"
#include "Develop/DieGildeAddOn/game/sky_presets.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/DieGildeAddOn/game/cutscene_clock.h"
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/cutscene.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/Units/d2.v1/control_kinds.h"
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/client_input.h"
#endif
/* clang-format on */

int cut_EventLoopFlags = 0x717c6;
int cut_TurnDurationTicks = 10;
int cut_DuelHudFormId = -1;
int cut_SceneScriptId = -1;
char cut_ShufflePoolLimit[4] = {0x01, 0x00, 0x00, 0x00};
int d2_ProgressBarTotalDuration = 1;
int d2_VoteRow1Count = 0;
int d2_VoteRow0Count = 0;
int d2_VoteRow2Count = 0;
unsigned short* cut_ActivePlayerEntity = 0;
int cut_DuelTurnPhase = 0;
int cut_DuelTurnCounter = 0;
int cut_CurrentTick = 0;
int cut_ClockDeadline = 0;
int cut_ClockExpired = 0;
int cut_SkipMode = 0;
int* cut_ActiveCutscene = 0;
int cut_DuelFinishedFlag = 0;
int he_SalonSceneFlags = 0;
int cut_SceneCutsceneDepth = 0;
unsigned char* cut_BlackFadeOverlay = 0;
int cut_StartTick = 0;
unsigned char cut_DuelHitPointsDeltaB = 0;
unsigned char cut_DuelHitPointsDeltaA = 0;
char cut_DuelAccuracyBoostA = 0;
char cut_DuelAccuracyBoostB = 0;
char cut_DuelDamageReductionA = 0;
char cut_DuelDamageReductionB = 0;
int cut_ShufflePoolPos = 0;
int d3_CutsceneSkyLayer = 0;
int d3_CutsceneSkyDome = 0;
int d3_ActiveRain = 0;
unsigned int d2_ProgressBarStartTick = 0;
char d2_MessageBoxActiveLock = 0;
void d2_CenterForm(int, int);
void d2_SetFormVisibility(int, int);
void cut_RunTurnRound(unsigned char*, int);
#if defined(REBREW_GOLD)
char* ch_CreateQueuedAction(char*, void*, int, int, int);
int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
#endif
void cm_StepCommandQueue(void);
int cut_DestroyActiveCharacter(int);
#if defined(REBREW_GOLD)
char* cut_FindCutsceneById(int);
void* cut_FindLowestIdFlaggedCutscene(void);
#endif

int d3snd_QueueSoundIfAllowed(int, int, char*, int, int);
int evt_StartGfxScript(const char*, const char*);
char* gm_SelectEntityHeadSet(int);
void* gm_SearchTable67(int);
unsigned short* gm_StartFilteredEntitySearch(int, ...);
#if !defined(REBREW_GOLD)
char* cut_GetRandSeed(void);
void d2_ClearSurface();
void d3_BlendSceneLightingPreset(int, int, float, int);
void* evt_FindScriptById(int);
void* evt_LoadGfxScript();
int gm_FindPlayerById(int);
int gm_GetSeason(int*);
int gm_QueryEntities();
unsigned short gm_RandomMod(int);
#endif
int sb_LoadLocalizedSampleBankIfAllowed(char*, int);
int sb_LoadSampleBank();
int gm_ValidateProzessCharge(char*, int);

void cut_WaitForScript(int);
int cut_UnloadSampleBank(char*);
void msx_StartMusicIfAllowed();
void* gm_LookupEntityRecordById(int);

/* --- cut_SkipCombatCutscene.c --- */
extern int cut_DuelTurnCounter;
void cut_ResolveSimpleCombat(void*);
void cut_RunTacticalCombat(void*, void*);

/* ADDRESS: GOLD 0x004d8b10 */
/* ADDRESS: GOLDTL 0x004da170 */
/* ADDRESS: GOLDDETL 0x004c6e60 */
/* ADDRESS: GOLDDE 0x004d8b10 */
void cut_SkipCombatCutscene(void* p, void* q)
{
	if (cut_DuelTurnCounter == 0) {
		cut_ResolveSimpleCombat(p);
		return;
	}
	cut_RunTacticalCombat(p, q);
}

/* --- cut_ResetCharacterSlots.c --- */

/* ADDRESS: GOLD 0x004d8b30 */
/* ADDRESS: GOLDDE 0x004d8b30 */
/* ADDRESS: GOLDTL 0x004da190 */
/* ADDRESS: GOLDDETL 0x004c6e80 */
void cut_ResetCharacterSlots(void)
{
	memset(cutscene_Workspace.cut_CutsceneSpectators, 0, 0x40);
}

/* --- d2_DrawElapsedTimer.c --- */

void d2_SelectFont(int c);
int sprintf(char*, const char*, ...);
void d2_DrawWordWrappedText(int, int, int, int, int, char*, int);
#if defined(REBREW_GOLD)
void d2_AddDirtyRect(int, int, int, int);
extern int d2_LastTextWidth;
extern int d2_LastTextHeight;
#endif

/* ADDRESS: GOLDTL 0x004da1b0 */
/* ADDRESS: GOLDDETL 0x004c6ea0 */
/* ADDRESS: GOLDDE 0x004d8b50 */
void d2_DrawElapsedTimer(void)
{
	char buf[0x80];

	d2_SelectFont(0x54);
	sprintf(
		buf,
		"%2i : %2i : %3i ms",
		(((unsigned int) gm_GameTicks) - (*(unsigned int*) &cut_StartTick)) * 14 / 60000,
		(((unsigned int) gm_GameTicks) - (*(unsigned int*) &cut_StartTick)) * 14 / 1000 % 60,
		(((unsigned int) gm_GameTicks) - (*(unsigned int*) &cut_StartTick)) * 14 % 1000
	);
	d2_DrawWordWrappedText(0, 10, 200, 0x18, d2_ScreenSurface, buf, 0x30);
#if defined(REBREW_GOLD)
	d2_AddDirtyRect(0, 10, d2_LastTextWidth, d2_LastTextHeight);
#endif
}

/* --- cut_DestroyAllActiveCharacters.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDDETL 0x004c6f70 */
void cut_DestroyAllActiveCharacters(void)
{
	int a;
	int v;

	for (a = (int) &cutscene_Workspace.cut_CutsceneSpectators;
		 a < ((int) &cutscene_Workspace.cut_CutsceneSpectators + 0x40);
		 a += 4) {
		v = *(int*) a;
		if (v != 0) {
			cut_DestroyActiveCharacter(v);
		}
	}
}
#else
/* ADDRESS: GOLD 0x004d8c40 */
/* ADDRESS: GOLDDE 0x004d8c40 */
void cut_DestroyAllCharacters(void)
{
	int p;

	for (p = (int) &cutscene_Workspace.cut_CutsceneSpectators;
		 p < ((int) &cutscene_Workspace.cut_CutsceneSpectators + 0x40);
		 p += 4) {
		if (*(int*) p != 0) {
			cut_DestroyActiveCharacter(*(int*) p);
		}
	}
}
#endif

/* --- cut_SpawnCutsceneSpectator.c --- */
void d3_TransformPoint(char*, char*, float*);
#if defined(REBREW_GOLD)
void* cut_CreateCharacterIfActive(char*, float*);
#endif
#if !defined(REBREW_GOLDDETL)
int cut_RandMod(int);
#endif
void ch_SetToDummy(char*, char*);

/* ADDRESS: GOLDTL 0x004da2b0 */
char* cut_SpawnCutsceneSpectator(unsigned short* entity, char* prefix, int idx)
{
	float pos[4];
	char name[0x80];
	char* w;
	char* r;
	char* o;
	int k;

	pos[0] = 0.0f;
	pos[1] = 0.0f;
	pos[2] = 0.0f;
	pos[3] = 0.0f;
	sprintf(name, "%s_%02i", prefix, idx + 1);
	w = d3_FindSceneObject(0, 0x100, 0, name);
	if (w == 0) {
		goto fail;
	}
	d3_TransformPoint(w, w + 0x4c, pos);
	r = gm_SelectEntityHeadSet(*entity);
	if (r == 0) {
		k = cut_RandMod(3);
		if (k == 1) {
			strcpy(name, "buerger_MANN");
		}
		else if (k == 2) {
			strcpy(name, "buerger2_MANN");
		}
		else {
			strcpy(name, "handwerker3_MANN");
		}
	}
	else {
		strcpy(name, r + 4);
	}
#if defined(REBREW_GOLD)
	o = cut_CreateCharacterIfActive(name, pos);
#else
	o = cut_CreateCharacterAtPosition(name, pos);
#endif
	cutscene_Workspace.cut_CutsceneSpectators[idx] = o;
	if (o != 0) {
		ch_SetToDummy(o, w);
		sprintf(name, "sp_%i", *(int*) (entity + 2));
		strcpy(*(char**) (o + 0x34), name);
		strcpy(o + 8, name);
		return o;
	}
fail:
	return 0;
}

/* --- ch_RefreshContextCharacters.c --- */
#if !defined(REBREW_GOLD)

typedef struct {
	char pad[0x184];
	char* ref;
	char tail[0x94];
} Ent21c;
/* SIZE 0x21c */

void ch_RefreshContextCharacters(void)
{
	int self;
	int n;
	int i;

	self = d3_ActiveScene;
	memset(((Ent21c**) hud_State.ch_ContextCharacters), 0, sizeof(Ent21c* [32]));
	n = 0;
	for (i = 0; i < 768; i++) {
		if (n >= 31) {
			break;
		}
		if ((*(char**) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].ptr_184) != 0 &&
			*(int*) ((*(char**) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].ptr_184) +
					 0x88) == self) {
			((Ent21c**) hud_State.ch_ContextCharacters)[n] =
				((Ent21c*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]);
			n++;
		}
	}
}
#endif

/* --- d2_AddCouncilSeatMarker.c --- */
#if !defined(REBREW_GOLD)

void d2_AddElementToWindow(int, int, int, int);

/* ADDRESS: GOLDDETL 0x004c6fa0 */
void d2_AddCouncilSeatMarker(int unused, void* ctx)
{
	(void) unused;
	d2_AddElementToWindow(0x8c, (short) (0x44 - *(short*) ((char*) ctx + 0x2c) * 10), 0x4df, d2_CurrentWindowId);
	(*(int*) ((char*) ctx + 0x2c))++;
}
#else
void d2_AddElementToWindow(int, int, int, int);

/* ADDRESS: GOLD 0x004d8c70 */
/* ADDRESS: GOLDDE 0x004d8c70 */
void d2_AddPageCounterElement(int unused, void* ctx)
{
	(void) unused;
	((void (*)(int, unsigned short, int, int)) d2_AddElementToWindow)(
		0x8c,
		(unsigned short) (0x44 - *(short*) ((char*) ctx + 0x2c) * 10),
		0x4df,
		d2_CurrentWindowId
	);
	(*(int*) ((char*) ctx + 0x2c))++;
}
#endif

/* --- d2_UpdateVoteTallyIcons.c --- */
#if !defined(REBREW_GOLD)
/* Owned (GOLDTL) by src/Develop/Units/d2.v1/d2_AddCouncilSeatMarker.c. */
extern int d2_VoteRow0Count;
extern int d2_VoteRow1Count;
extern int d2_VoteRow2Count;

void d2_SetElementFont(int, int);

/* The positional GOLD twin 0x4d8cb0 is NOT the same build: its first 0xcf bytes match, then the a3
 * branches drop the reference's `movsx eax,dx` truncation (`lea edx,[eax+eax*4+0x28] / add edx,edx
 * / push edx`) where GOLDTL has `... / movsx eax,dx / push eax`, and the a3==1 arm loads `g_772514`
 * before the counter. The `(short)` cast is source-level, so one body cannot carry both markers;
 * the file stays GOLDTL-only. */

/* ADDRESS: GOLDTL 0x004da510 */
/* ADDRESS: GOLDDETL 0x004c6fe0 */
void d2_UpdateVoteTallyIcons(int unused, int reset, int row)
{
	char buf[0x40];
	int h;

	(void) unused;

	if (reset != 0) {
		d2_ClearWindowChildren(d2_CurrentWindowId, 1);
		io_FormatTextBuffer(buf, 0x12d3);
		h = d2_ShowTxt(0, 0x20, buf, d2_CurrentWindowId);
		d2_SetElementFont(h, 0x54);
		io_FormatTextBuffer(buf, 0x12d4);
		h = d2_ShowTxt(0, 0x3e, buf, d2_CurrentWindowId);
		d2_SetElementFont(h, 0x54);
		io_FormatTextBuffer(buf, 0x12d5);
		h = d2_ShowTxt(0, 0x2f, buf, d2_CurrentWindowId);
		d2_SetElementFont(h, 0x54);
		d2_VoteRow0Count = 0;
		d2_VoteRow1Count = 0;
		d2_VoteRow2Count = 0;
		return;
	}
	if (row == 0) {
		d2_AddElementToWindow((short) ((d2_VoteRow0Count * 5 + 40) * 2), 0x20, 0x4df, d2_CurrentWindowId);
		d2_VoteRow0Count++;
		return;
	}
	if (row == 1) {
		d2_AddElementToWindow((short) ((d2_VoteRow1Count * 5 + 40) * 2), 0x3e, 0x4df, d2_CurrentWindowId);
		d2_VoteRow1Count++;
		return;
	}
	if (row == 2) {
		d2_AddElementToWindow((short) ((d2_VoteRow2Count * 5 + 40) * 2), 0x2f, 0x4df, d2_CurrentWindowId);
		d2_VoteRow2Count++;
	}
}
#else
void io_FormatTextBuffer(char* out, int id, ...);
void d2_SetElementFont(int, int);

/* ADDRESS: GOLD 0x004d8cb0 */
/* ADDRESS: GOLDDE 0x004d8cb0 */
void d2_UpdateVoteTallyMarkers(int unused, int resetMarkers, int voteRowIndex)
{
	char buf[0x40];
	int h;

	(void) unused;

	if (resetMarkers != 0) {
		d2_ClearWindowChildren(d2_CurrentWindowId, 1);
		io_FormatTextBuffer(buf, 0x12d3);
		h = d2_ShowTxt(0, 0x20, buf, d2_CurrentWindowId);
		d2_SetElementFont(h, 0x54);
		io_FormatTextBuffer(buf, 0x12d4);
		h = d2_ShowTxt(0, 0x3e, buf, d2_CurrentWindowId);
		d2_SetElementFont(h, 0x54);
		io_FormatTextBuffer(buf, 0x12d5);
		h = d2_ShowTxt(0, 0x2f, buf, d2_CurrentWindowId);
		d2_SetElementFont(h, 0x54);
		d2_VoteRow0Count = 0;
		d2_VoteRow1Count = 0;
		d2_VoteRow2Count = 0;
		return;
	}
	if (voteRowIndex == 0) {
		d2_AddElementToWindow((d2_VoteRow0Count * 5 + 40) * 2, 0x20, 0x4df, d2_CurrentWindowId);
		d2_VoteRow0Count++;
		return;
	}
	if (voteRowIndex == 1) {
		d2_AddElementToWindow((d2_VoteRow1Count * 5 + 40) * 2, 0x3e, 0x4df, d2_CurrentWindowId);
		d2_VoteRow1Count++;
		return;
	}
	if (voteRowIndex == 2) {
		d2_AddElementToWindow((d2_VoteRow2Count * 5 + 40) * 2, 0x2f, 0x4df, d2_CurrentWindowId);
		d2_VoteRow2Count++;
	}
}
#endif

/* --- cut_RunOfficeSessions.c --- */

/* Entity record as this function reads it. */
typedef struct {
	unsigned short index; /* +0x000 */
	char pad002[2];
	int id; /* +0x004 */
	char pad008[0x166 - 0x8];
	char stimmrecht; /* +0x166 */
	char pad167;
	unsigned char amt; /* +0x168 */
	char pad169[0x1b1 - 0x169];
	char verhindert; /* +0x1b1 */
	char pad1b2[0x21c - 0x1b2];
} SITZUNG_ENTITY;

/* Person card descriptor (d2_BuildPersonStatusDesc / d2_DrawPersonCard). */
typedef struct {
	SITZUNG_ENTITY* e; /* +0x00 */
	int element;       /* +0x04 */
	int pad08[3];
	int f14; /* +0x14 */
	int pad18[5];
	int marker; /* +0x2c */
	int f30;    /* +0x30 */
	int pad34;
} SITZUNG_KARTE;

/* cut_ParticipantSlots row. */
typedef struct {
	int f0;
	int f4;
	int f8;
	int fc;
	int id; /* +0x10 */
	char pad14[0x94 - 0x14];
	int stimme; /* +0x94 */
	int grund;  /* +0x98 */
	int f9c;    /* +0x9c */
	char pada0[0x35c - 0xa0];
} SITZUNG_TEILNEHMER;

/* Context handed to the turn callback: art 1 = dismissal (personen: holder,
   applicant), art 2 = election (personen: the candidates). */
typedef struct {
	int art;
	unsigned char id;
	int amt;
	int personen[4];
} SITZUNG_KONTEXT;

#define SITZUNG_REC ((SITZUNG_TEILNEHMER*) cutscene_Workspace.cut_ParticipantSlots)
#define SITZUNG_ENT ((SITZUNG_ENTITY*) ((char*) (&spiel_ActorSlots.gm_EntitySlotTable)))
#define EVENT_IDS ((int*) (event + 0x34))
#define IST_MASTER                                                                                                     \
	(*(int*) (event + 0xc) == *(int*) (((char*) ((char*) &spiel_ActorSlots.gm_EntitySlotTable + 0x4)) +                \
									   (unsigned int) gm_LocalPlayerSlot * 0x21c))
#define ELEMENT_AKTIV(n) (((D2_GUI_CONTROL*) d2_GuiElementTable)[n].value_03c)
#define KARTEN_BREITE (*(short*) (d2_FileObjTable + 0x1ebd8))

void cm_WaitNetworkSyncBanner(char*);
int amt_GetOfficeGroupHumanFlags(int);
void amt_ResolveOfficeApplications(int, int, OFFICE_SLOT*);
int d2_BuildPersonStatusDesc(void*);
int d2_DrawPersonCard(int, int, int, int, int*, int);
void cut_CleanupCutscene(void);
void d2_DestroyForm(int);
void msx_RestoreMusicIfAllowed(void);
void d2_DispatchTutorialInput(int, int, int, int);

#if defined(REBREW_GOLD)
void d2_UpdateVoteTallyMarkers(int a1, int reset, int row);
void d2_AddPageCounterElement(int a1, void* ctx);
#define d2_UpdateVoteTallyIcons d2_UpdateVoteTallyMarkers
#define d2_AddCouncilSeatMarker d2_AddPageCounterElement
#endif

/* ADDRESS: GOLDTL 0x004da690 */
/* ADDRESS: GOLDDETL 0x004c7160 */
/* ADDRESS: GOLDDE 0x004d8e20 */
/* ADDRESS: GOLD 0x004d8e20 */
void cut_RunOfficeSessions(char* event)
{
	/* Declared before the string tables: the native body emits these six
	   stores scattered into the fill stalls of the sitzung copies. */
	int gruppen_ordnung[6] = {6, 5, 4, 3, 2, 1};
	char sitzung[6][0x30] = {
		"Sitzung_Wohnsitz.ed3",
		"Sitzung_Kirche.ed3",
		"Sitzung_Rat.ed3",
		"Sitzung_Diebe.ed3",
		"Sitzung_Wache.ed3",
		"Sitzung_zunft.ed3",
	};
	char flug[6][0x20] = {
		"sitzungen_flug_wohnsitz.esc",
		"sitzungen_flug_kirche.esc",
		"sitzungen_flug_rat.esc",
		"sitzungen_flug_diebe.esc",
		"sitzungen_flug_wache.esc",
		"sitzungen_flug_zunft.esc",
	};
	char event_copy[0x114];
	OFFICE_SLOT slots[6];
	SITZUNG_ENTITY* teilnehmer[6];
	SITZUNG_ENTITY* event_entities[8];
	int sitz_index[6];
	SITZUNG_KARTE karten[6];
	int i;
	int j;
	SITZUNG_ENTITY* amtsinhaber;
	int links_fenster;
	int teilnehmer_zahl;
	int kopf_fenster;
	int waehler_zahl;
	int haupt_fenster;
	SITZUNG_ENTITY* antragsteller;
	int abwahl_zahl;
	int gruppen_index;
	int amtswahl_bank;
	int slot_zahl;
	int ambient_handle;
	int slot_index;
	int fuss_fenster;
	int absetzung_bank;
	int szene_aktiv;
	int amts_gruppe;
	int event_personen;
	int auswahl_zahl;
	int stimm_zahl;
	int kandidaten_zahl;
	int sieger;
	int hoechst;
	int gleichstand;
	int befehl;
	char* kopf_set = 0;
	SITZUNG_ENTITY* person;

	memcpy(event_copy, event, 0x114);
	ambient_handle = 0;
	absetzung_bank = sb_LoadLocalizedSampleBankIfAllowed("ABSETZUNG.sbf", 0);
	amtswahl_bank = sb_LoadLocalizedSampleBankIfAllowed("AMTSWAHL.sbf", 0);
	msx_StartMusicIfAllowed(0);

	for (i = 0, event_personen = 0; i < *(unsigned char*) (event + 0x30); i++) {
		person = gm_LookupEntityRecordById(EVENT_IDS[i]);
		if (person != 0) {
			event_entities[event_personen] = person;
			event_personen++;
		}
	}
	for (i = event_personen; i < 8; i++) {
		event_entities[i] = 0;
	}

	for (gruppen_index = 0; gruppen_index < 6; gruppen_index++) {
		amts_gruppe = gruppen_ordnung[gruppen_index];
		slot_zahl = amt_FindOfficeSlotsByKind(amts_gruppe, 6, slots);
		for (i = 0, teilnehmer_zahl = 0; i < slot_zahl; i++) {
			person = gm_LookupEntityRecordById(slots[i].mplayerid);
			if (person != 0 && person->verhindert == 0) {
				sitz_index[teilnehmer_zahl] = i;
				teilnehmer[teilnehmer_zahl] = person;
				teilnehmer_zahl++;
			}
		}

		cm_WaitNetworkSyncBanner("");
		if (amt_GetOfficeGroupHumanFlags(amts_gruppe) == 0) {
			if (IST_MASTER) {
				amt_ResolveOfficeApplications(amts_gruppe, slot_zahl, slots);
			}
		}
		else {
			if (slot_zahl < 6) {
				for (i = slot_zahl; i < 6; i++) {
					teilnehmer[i] = 0;
				}
			}
			for (i = 0; i < teilnehmer_zahl; i++) {
				EVENT_IDS[i] = teilnehmer[i]->id;
				SITZUNG_REC[i].id = teilnehmer[i]->id;
				SITZUNG_REC[i].f9c = 0;
				SITZUNG_REC[i].f4 = 0;
				SITZUNG_REC[i].f8 = 1;
			}
			auswahl_zahl = teilnehmer_zahl;
			for (i = 0; i < event_personen; i++) {
				for (j = 0; j < teilnehmer_zahl; j++) {
					if (SITZUNG_REC[j].id == event_entities[i]->id) {
						goto naechste_person;
					}
				}
				EVENT_IDS[auswahl_zahl] = event_entities[i]->id;
				SITZUNG_REC[auswahl_zahl].id = event_entities[i]->id;
				SITZUNG_REC[auswahl_zahl].f4 = 0;
				SITZUNG_REC[auswahl_zahl].f8 = 1;
				SITZUNG_REC[auswahl_zahl].f9c = 1;
				auswahl_zahl++;
			naechste_person:;
			}
			*(unsigned char*) (event + 0x30) = auswahl_zahl;
			for (i = auswahl_zahl; i < 16; i++) {
				EVENT_IDS[i] = -1;
				SITZUNG_REC[i].id = -1;
			}

			cm_WaitNetworkSyncBanner("");
			haupt_fenster = d2_LoadForm(0, 0, "cutscenes\\sitzung_main");
			d2_SetFormVisibility(haupt_fenster, 0);
			d2_CenterForm(haupt_fenster, 3);

			/* first pass: dismissals */
			abwahl_zahl = 0;
			for (i = 0; i < slot_zahl; i++) {
				if (slots[i].status == 2) {
					abwahl_zahl++;
				}
			}
			szene_aktiv = 0;
			if (abwahl_zahl != 0) {
				char text[256];

				cut_StartSceneCutscene(sitzung[gruppen_index]);
				if (ambient_handle == 0) {
					ambient_handle = (int) msx_StartAmbientTrack("Athmos\\Athmo_sitzung.mp3", 0x40);
				}
				for (i = 0; i < teilnehmer_zahl; i++) {
					kopf_set = gm_SelectEntityHeadSet(teilnehmer[i]->index);
					if (kopf_set != 0) {
						sprintf(text, "%i %s", sitz_index[i], kopf_set + 4);
					}
					else {
						sprintf(text, "%i stallbursche_MANN", sitz_index[i]);
					}
					evt_StartGfxScript("cutscenes\\sitzungen\\sitzungen_create.esc", text);
				}
				for (i = 0; i < teilnehmer_zahl; i++) {
					sprintf(text, "%i", sitz_index[i]);
					evt_StartGfxScript("cutscenes\\sitzungen\\sitzungen_create_2.esc", text);
				}
				io_FormatTextBuffer(text, (int) "cutscenes\\sitzungen\\%s", flug[gruppen_index]);
				cut_WaitForScript(evt_StartGfxScript(text, ""));
				szene_aktiv = 1;
				cm_WaitNetworkSyncBanner("");
			}

			for (slot_index = 0; slot_index < slot_zahl; slot_index++) {
				int stimmen[3];

				if (abwahl_zahl == 0) {
					break;
				}
				stimmen[0] = 0;
				stimmen[1] = 0;
				stimmen[2] = 0;
				if (amt_IsCandidateInOffice(amts_gruppe, (char*) &slots[slot_index]) != 0) {
					SITZUNG_KONTEXT abwahl;
					SITZUNG_KARTE karte;

					for (i = 0, stimm_zahl = 0; i < teilnehmer_zahl; i++) {
						if (teilnehmer[i]->stimmrecht != 0) {
							stimm_zahl++;
						}
					}
					fuss_fenster = d2_LoadForm(0, 0, "cutscenes\\sitzung_bottom");
					d2_CenterForm(fuss_fenster, 3);
					kopf_fenster = d2_LoadForm(0, 0, "cutscenes\\sitzung_top_absetzen");
					d2_CenterForm(kopf_fenster, 3);
					abwahl_zahl--;
					amtsinhaber = gm_LookupEntityRecordById(slots[slot_index].mplayerid);
					antragsteller = gm_LookupEntityRecordById(slots[slot_index].msetter);
					d2_SetForm(kopf_fenster, 1);
					karte.e = amtsinhaber;
					karte.f14 = 0;
					karte.f30 = 0;
					d2_BuildPersonStatusDesc(&karte);
					d2_DrawPersonCard(0x28, 0, d2_CurrentWindowId, 0x54, (int*) &karte, 1);
					d2_SetForm(kopf_fenster, 2);
					d2_UpdateVoteTallyIcons(d2_CurrentWindowId, 1, 0);
					d3snd_QueueSoundIfAllowed(-8, absetzung_bank, "_ABSETZEN_KAMMERN", amts_gruppe - 1, 0x32);
					d2_SetFormVisibility(haupt_fenster, 1);
					d2_SetForm(haupt_fenster, 0);
					io_AppendText(str_dollar_C);
					io_AppendText((char*) 0x12c4);
					io_AppendText(
						(char*) 0x12c5,
						amts_gruppe + 0x12a9,
						amts_gruppe + 0x12bb,
						antragsteller->index,
						amtsinhaber->index
					);
					cut_WaitMilliseconds(0x9c4);
					d2_SetForm(fuss_fenster, 0);
					d2_ClearWindowChildren(d2_CurrentWindowId, 1);
					if (stimm_zahl > 0) {
						int abstand;

						abstand = (0x320 - KARTEN_BREITE * stimm_zahl) / (stimm_zahl + 1);
						for (i = 0, j = 0; i < teilnehmer_zahl; i++) {
							if (teilnehmer[i]->stimmrecht != 0) {
								karten[i].e = teilnehmer[i];
								karten[i].f14 = 0;
								karten[i].f30 = 0;
								d2_BuildPersonStatusDesc(&karten[i]);
								d2_DrawPersonCard(
									KARTEN_BREITE * j + abstand * (j + 1),
									0,
									d2_CurrentWindowId,
									0x54,
									(int*) &karten[i],
									0
								);
								j++;
							}
						}
					}
					cut_WaitMilliseconds(0x9c4);
					abwahl.art = 1;
					abwahl.id = slots[slot_index].id;
					abwahl.amt = slots[slot_index].mamt;
					abwahl.personen[0] = slots[slot_index].mplayerid;
					abwahl.personen[1] = slots[slot_index].msetter;
					d2_SetFormVisibility(haupt_fenster, 0);
					cut_RunTurnRound((unsigned char*) event, (int) &abwahl);
					cut_WaitMilliseconds(1000);
					d2_SetFormVisibility(haupt_fenster, 1);
					for (i = 0; i < teilnehmer_zahl; i++) {
						if ((unsigned int) SITZUNG_REC[i].stimme < 3) {
							person = gm_LookupEntityRecordById(SITZUNG_REC[i].id);
							stimmen[SITZUNG_REC[i].stimme] += 1;
							d2_SetForm(haupt_fenster, 0);
							ELEMENT_AKTIV(karten[i].element) = 1;
							io_AppendText(str_dollar_C);
							io_AppendText((char*) 0x12c7, person->index);
							cut_WaitMilliseconds(1000);
							d2_SetForm(haupt_fenster, 0);
							if (SITZUNG_REC[i].stimme == 0) {
								d3snd_QueueSoundIfAllowed(
									person->index,
									absetzung_bank,
									"_ABSETZEN_JA",
									cut_RandMod(4),
									100
								);
								io_AppendText((char*) 0x12c8);
								if (SITZUNG_REC[i].grund == 1) {
									io_AppendText((char*) (cut_RandMod(2) + 0x12cb), antragsteller->index);
								}
								else if (SITZUNG_REC[i].grund == 2) {
									io_AppendText((char*) (cut_RandMod(2) + 0x12cf), antragsteller->index);
								}
								d2_SetForm(kopf_fenster, 2);
								d2_UpdateVoteTallyIcons(d2_CurrentWindowId, 0, 0);
							}
							else if (SITZUNG_REC[i].stimme == 1) {
								d3snd_QueueSoundIfAllowed(
									person->index,
									absetzung_bank,
									"_ABSETZEN_NEIN",
									cut_RandMod(4),
									100
								);
								io_AppendText((char*) 0x12ca);
								if (SITZUNG_REC[i].grund == 1) {
									io_AppendText(
										(char*) (cut_RandMod(2) + 0x12cd),
										amtsinhaber->index,
										antragsteller->index
									);
								}
								else if (SITZUNG_REC[i].grund == 2) {
									io_AppendText((char*) (cut_RandMod(2) + 0x12d1), amtsinhaber->index);
								}
								d2_SetForm(kopf_fenster, 2);
								d2_UpdateVoteTallyIcons(d2_CurrentWindowId, 0, 1);
							}
							else {
								d3snd_QueueSoundIfAllowed(
									person->index,
									absetzung_bank,
									"_ABSETZEN_ENTHALTUNG",
									cut_RandMod(4),
									100
								);
								io_AppendText((char*) 0x12c9);
								d2_SetForm(kopf_fenster, 2);
								d2_UpdateVoteTallyIcons(d2_CurrentWindowId, 0, 2);
							}
							cut_WaitMilliseconds(4000);
							ELEMENT_AKTIV(karten[i].element) = 0;
							cut_WaitMilliseconds(1000);
						}
					}
					if (stimmen[0] > stimmen[1]) {
						d3snd_QueueSoundIfAllowed(
							-8,
							absetzung_bank,
							"_ABSETZEN_ERGEBNIS_ABGESETZT",
							cut_RandMod(3),
							100
						);
						d2_SetForm(haupt_fenster, 0);
						io_AppendText(str_dollar_C);
						io_AppendText((char*) 0x12d6, stimmen[0], stimmen[1], amtsinhaber->index);
						cut_WaitMilliseconds(4000);
						if (IST_MASTER) {
							for (i = 0; i < teilnehmer_zahl; i++) {
								if (SITZUNG_REC[i].id != amtsinhaber->id) {
									if (SITZUNG_REC[i].stimme == 0) {
										cm_RequestCopyEntityData(SITZUNG_REC[i].id, amtsinhaber->id, -0x28, 1);
									}
									else if (SITZUNG_REC[i].stimme == 1) {
										cm_RequestCopyEntityData(SITZUNG_REC[i].id, amtsinhaber->id, 10, 1);
									}
									else {
										cm_RequestCopyEntityData(SITZUNG_REC[i].id, amtsinhaber->id, -0x14, 1);
									}
								}
							}
							befehl = amt_SendOfficeCommand(slots[slot_index].id, 0, 0, 3, 0xff);
							while (cm_GetCommandStatus(befehl) == 0) {
								cm_StepCommandQueue();
							}
						}
					}
					else {
						person = gm_LookupEntityRecordById(slots[slot_index].mplayerid);
						d3snd_QueueSoundIfAllowed(
							-8,
							absetzung_bank,
							"_ABSETZEN_ERGEBNIS_NICHT_ABGESETZT",
							cut_RandMod(3),
							100
						);
						d2_SetForm(haupt_fenster, 0);
						io_AppendText(str_dollar_C);
						io_AppendText((char*) 0x12d7, stimmen[0], stimmen[1], amtsinhaber->index, amtsinhaber->index);
						cut_WaitMilliseconds(4000);
						if (IST_MASTER) {
							for (i = 0; i < teilnehmer_zahl; i++) {
								if (SITZUNG_REC[i].id != amtsinhaber->id) {
									if (SITZUNG_REC[i].stimme == 0) {
										cm_RequestCopyEntityData(SITZUNG_REC[i].id, amtsinhaber->id, -0x28, 1);
									}
									else if (SITZUNG_REC[i].stimme == 1) {
										cm_RequestCopyEntityData(SITZUNG_REC[i].id, amtsinhaber->id, 10, 1);
									}
									else {
										cm_RequestCopyEntityData(SITZUNG_REC[i].id, amtsinhaber->id, 5, 1);
									}
								}
							}
							if (person != 0) {
								befehl =
									amt_SendOfficeCommand(slots[slot_index].id, (unsigned char*) person, 0, 1, 0xff);
							}
							else {
								befehl = amt_SendOfficeCommand(slots[slot_index].id, 0, 0, 4, 0xff);
							}
							while (cm_GetCommandStatus(befehl) == 0) {
								cm_StepCommandQueue();
							}
						}
					}
					d2_SetForm(haupt_fenster, 0);
					d2_SetFormVisibility(haupt_fenster, 0);
					io_AppendText(str_dollar_C);
					d2_DestroyForm(kopf_fenster);
					d2_DestroyForm(fuss_fenster);
					cut_WaitMilliseconds(1000);
					cm_WaitNetworkSyncBanner("");
				}
			}

			/* second pass: elections */
			abwahl_zahl = 0;
			for (i = 0; i < slot_zahl; i++) {
				if (slots[i].status == 3 && slots[i].pcount != 0) {
					abwahl_zahl++;
				}
			}
			if (abwahl_zahl != 0 && szene_aktiv == 0) {
				char text[256];

				cut_StartSceneCutscene(sitzung[gruppen_index]);
				if (ambient_handle == 0) {
					ambient_handle = (int) msx_StartAmbientTrack("Athmos\\Athmo_sitzung.mp3", 0x40);
				}
				for (i = 0; i < teilnehmer_zahl; i++) {
					kopf_set = gm_SelectEntityHeadSet(teilnehmer[i]->index);
					if (kopf_set != 0) {
						sprintf(text, "%i %s", sitz_index[i], kopf_set + 4);
					}
					else {
						sprintf(text, "%i stallbursche_MANN", sitz_index[i]);
					}
					evt_StartGfxScript("cutscenes\\sitzungen\\sitzungen_create.esc", text);
				}
				for (i = 0; i < teilnehmer_zahl; i++) {
					sprintf(text, "%i", sitz_index[i]);
					evt_StartGfxScript("cutscenes\\sitzungen\\sitzungen_create_2.esc", text);
				}
				io_FormatTextBuffer(text, (int) "cutscenes\\sitzungen\\%s", flug[gruppen_index]);
				cut_WaitForScript(evt_StartGfxScript(text, ""));
				szene_aktiv = 1;
				cm_WaitNetworkSyncBanner("");
			}

			for (slot_index = 0; slot_index < slot_zahl; slot_index++) {
				int wahl_stimmen[4];

				if (abwahl_zahl == 0) {
					break;
				}
				wahl_stimmen[0] = 0;
				wahl_stimmen[1] = 0;
				wahl_stimmen[2] = 0;
				wahl_stimmen[3] = 0;
				if (slots[slot_index].status == 3 && slots[slot_index].pcount != 0) {
					SITZUNG_KONTEXT wahl;
					SITZUNG_ENTITY* kandidaten[4];
					SITZUNG_KARTE kandidaten_karten[4];

					abwahl_zahl--;
					wahl.art = 2;
					wahl.id = slots[slot_index].id;
					wahl.amt = slots[slot_index].mamt;
					waehler_zahl = 0;
					for (i = 0; i < teilnehmer_zahl; i++) {
						if (amt_IsNextOfficeStep(teilnehmer[i], wahl.amt) != 0 && teilnehmer[i]->verhindert == 0) {
							waehler_zahl++;
						}
					}
					fuss_fenster = d2_LoadForm(0, 0, "cutscenes\\sitzung_bottom");
					d2_CenterForm(fuss_fenster, 3);
					links_fenster = d2_LoadForm(0, 0, "cutscenes\\sitzung_left_wahl");
					d2_CenterForm(links_fenster, 2);
					d2_SetForm(links_fenster, 0);
					kandidaten_zahl = 0;
					for (i = 0; i < 768; i++) {
						if (kandidaten_zahl >= slots[slot_index].pcount || kandidaten_zahl >= 4) {
							break;
						}
						if (SITZUNG_ENT[i].amt == slots[slot_index].mamt) {
							kandidaten[kandidaten_zahl] = &SITZUNG_ENT[i];
							d2_SetForm(links_fenster, kandidaten_zahl + 1);
							kandidaten_karten[kandidaten_zahl].e = &SITZUNG_ENT[i];
							kandidaten_karten[kandidaten_zahl].f14 = 0;
							kandidaten_karten[kandidaten_zahl].marker = 0;
							kandidaten_karten[kandidaten_zahl].f30 = 0;
							d2_BuildPersonStatusDesc(&kandidaten_karten[kandidaten_zahl]);
							d2_DrawPersonCard(
								(0xa0 - KARTEN_BREITE) / 2,
								0,
								d2_CurrentWindowId,
								0x54,
								(int*) &kandidaten_karten[kandidaten_zahl],
								1
							);
							wahl.personen[kandidaten_zahl] = SITZUNG_ENT[i].id;
							kandidaten_zahl++;
						}
					}
					if (kandidaten_zahl == 0) {
						continue;
					}
					if (kandidaten_zahl < 4) {
						for (i = kandidaten_zahl; i < 4; i++) {
							kandidaten[i] = 0;
							wahl.personen[i] = -1;
						}
					}
					d3snd_QueueSoundIfAllowed(-8, amtswahl_bank, "_INTRO", amts_gruppe - 1, 100);
					d3snd_QueueSoundIfAllowed(-8, amtswahl_bank, "_BEWERBER", kandidaten_zahl - 1, 500);
					d2_SetFormVisibility(haupt_fenster, 1);
					d2_SetForm(haupt_fenster, 0);
					io_AppendText(str_dollar_C);
					io_AppendText((char*) 0x12d8);
					io_AppendText(
						(char*) 0x12d9,
						amts_gruppe + 0x12a9,
						amts_gruppe + 0x12bb,
						slots[slot_index].mamt + 0x253
					);
					for (i = 0; i < kandidaten_zahl; i++) {
						io_AppendText((char*) 0x12db, kandidaten[i]->index, kandidaten[i]->index);
					}
					cut_WaitMilliseconds(0x9c4);
					d2_SetForm(fuss_fenster, 0);
					d2_ClearWindowChildren(d2_CurrentWindowId, 1);
					if (waehler_zahl > 0) {
						int abstand;

						abstand = (0x320 - KARTEN_BREITE * waehler_zahl) / (waehler_zahl + 1);
						for (i = 0, j = 0; i < teilnehmer_zahl; i++) {
							if (amt_IsNextOfficeStep(teilnehmer[i], wahl.amt) != 0) {
								karten[i].e = teilnehmer[i];
								karten[i].f14 = 0;
								karten[i].f30 = 0;
								d2_BuildPersonStatusDesc(&karten[i]);
								d2_DrawPersonCard(
									KARTEN_BREITE * j + abstand * (j + 1),
									0,
									d2_CurrentWindowId,
									0x54,
									(int*) &karten[i],
									0
								);
								j++;
							}
						}
					}
					cut_WaitMilliseconds(0x9c4);
					if (kandidaten_zahl == 1) {
						d3snd_QueueSoundIfAllowed(-8, amtswahl_bank, "_ERGEBNIS", 0, 100);
						ELEMENT_AKTIV(kandidaten_karten[0].element) = 1;
						d2_SetForm(haupt_fenster, 0);
						io_AppendText(str_dollar_C);
						io_AppendText((char*) 0x12e0, kandidaten[0]->index, slots[slot_index].mamt + 0x253);
						cut_WaitMilliseconds(4000);
						if (IST_MASTER) {
							befehl =
								amt_SendOfficeCommand(slots[slot_index].id, (unsigned char*) kandidaten[0], 0, 1, 0xff);
							while (cm_GetCommandStatus(befehl) == 0) {
								cm_StepCommandQueue();
							}
						}
					}
					else if (waehler_zahl == 0) {
						j = cut_RandMod(kandidaten_zahl);
						d3snd_QueueSoundIfAllowed(-8, amtswahl_bank, "_ERGEBNIS", 1, 100);
						d2_SetForm(haupt_fenster, 0);
						io_AppendText(str_dollar_C);
						io_AppendText((char*) 0x12e1);
						cut_WaitMilliseconds(1000);
						ELEMENT_AKTIV(kandidaten_karten[j].element) = 1;
						io_AppendText((char*) 0x12e2, kandidaten[j]->index);
						cut_WaitMilliseconds(4000);
						if (IST_MASTER) {
							befehl =
								amt_SendOfficeCommand(slots[slot_index].id, (unsigned char*) kandidaten[j], 0, 1, 0xff);
							while (cm_GetCommandStatus(befehl) == 0) {
								cm_StepCommandQueue();
							}
						}
					}
					else {
						d2_SetFormVisibility(haupt_fenster, 0);
						cut_RunTurnRound((unsigned char*) event, (int) &wahl);
						cut_WaitMilliseconds(1000);
						d2_SetFormVisibility(haupt_fenster, 1);
						for (i = 0; i < teilnehmer_zahl; i++) {
							if (SITZUNG_REC[i].stimme != -1) {
								for (j = 0; j < kandidaten_zahl; j++) {
									if (wahl.personen[j] == SITZUNG_REC[i].stimme) {
										ELEMENT_AKTIV(karten[i].element) = 1;
										d2_SetForm(haupt_fenster, 0);
										io_AppendText(str_dollar_C);
										io_AppendText((char*) 0x12de, teilnehmer[i]->index);
										wahl_stimmen[j]++;
										cut_WaitMilliseconds(1000);
										ELEMENT_AKTIV(kandidaten_karten[j].element) = 1;
										d2_SetForm(links_fenster, j + 1);
										d2_AddCouncilSeatMarker(j + 1, &kandidaten_karten[j]);
										d2_SetForm(haupt_fenster, 0);
										io_AppendText((char*) 0x12df, kandidaten[j]->index);
										cut_WaitMilliseconds(4000);
										ELEMENT_AKTIV(karten[i].element) = 0;
										ELEMENT_AKTIV(kandidaten_karten[j].element) = 0;
										break;
									}
								}
							}
						}
						gleichstand = 0;
						for (i = 0, hoechst = -1, sieger = -1; i < kandidaten_zahl; i++) {
							if (wahl_stimmen[i] > hoechst) {
								gleichstand = 0;
								hoechst = wahl_stimmen[i];
								sieger = i;
							}
							else if (wahl_stimmen[i] == hoechst) {
								gleichstand = 1;
							}
						}
						if (gleichstand == 0) {
							if (sieger != -1) {
								ELEMENT_AKTIV(kandidaten_karten[sieger].element) = 1;
								d3snd_QueueSoundIfAllowed(-8, amtswahl_bank, "_ERGEBNIS", 3, 100);
								d2_SetForm(haupt_fenster, 0);
								io_AppendText(str_dollar_C);
								io_AppendText(
									(char*) 0x12e5,
									slots[slot_index].mamt + 0x253,
									kandidaten[sieger]->index
								);
								cut_WaitMilliseconds(4000);
								if (IST_MASTER) {
									befehl = amt_SendOfficeCommand(
										slots[slot_index].id,
										(unsigned char*) kandidaten[sieger],
										0,
										1,
										0xff
									);
									while (cm_GetCommandStatus(befehl) == 0) {
										cm_StepCommandQueue();
									}
								}
							}
						}
						else if (sieger != -1) {
							/* tie: walk on from a random candidate to the next with the top count */
							j = cut_RandMod(kandidaten_zahl);
							i = kandidaten_zahl;
							do {
								if (wahl_stimmen[j] == hoechst) {
									sieger = j;
									break;
								}
								i--;
								j = (j + 1) % kandidaten_zahl;
							} while (i != 0);
							d3snd_QueueSoundIfAllowed(-8, amtswahl_bank, "_ERGEBNIS", 2, 100);
							d2_SetForm(haupt_fenster, 0);
							io_AppendText(str_dollar_C);
							io_AppendText((char*) 0x12e3);
							cut_WaitMilliseconds(1000);
							ELEMENT_AKTIV(kandidaten_karten[sieger].element) = 1;
							io_AppendText((char*) 0x12e4, kandidaten[sieger]->index);
							cut_WaitMilliseconds(4000);
							if (IST_MASTER) {
								befehl = amt_SendOfficeCommand(
									slots[slot_index].id,
									(unsigned char*) kandidaten[sieger],
									0,
									1,
									0xff
								);
								while (cm_GetCommandStatus(befehl) == 0) {
									cm_StepCommandQueue();
								}
							}
						}
					}
					d2_SetForm(haupt_fenster, 0);
					io_AppendText(str_dollar_C);
					d2_SetFormVisibility(haupt_fenster, 0);
					d2_DestroyForm(links_fenster);
					d2_DestroyForm(fuss_fenster);
					cut_WaitMilliseconds(1000);
					cm_WaitNetworkSyncBanner("");
				}
			}

			if (szene_aktiv != 0) {
				cut_FadeToBlack();
				cut_WaitMilliseconds(1000);
				cut_WaitForScriptExit(evt_StartGfxScript("cutscenes\\sitzungen\\sitzungen_exit.esc", ""));
				cut_CleanupCutscene();
			}
			d2_DestroyForm(haupt_fenster);
		}
	}

	if (IST_MASTER) {
		amt_SyncAllOfficeSlots();
	}
	cut_UnloadSampleBank((char*) absetzung_bank);
	cut_UnloadSampleBank((char*) amtswahl_bank);
	if (ambient_handle != 0) {
		msx_StopAmbientTrack((Chan_14cc460*) ambient_handle);
	}
	msx_RestoreMusicIfAllowed();
	memcpy(event, event_copy, 0x114);
	d2_DispatchTutorialInput(0x30, 0, 0, 0);
}

#undef SITZUNG_REC
#undef SITZUNG_ENT
#undef EVENT_IDS
#undef IST_MASTER
#undef ELEMENT_AKTIV
#undef KARTEN_BREITE
#if defined(REBREW_GOLD)
#undef d2_UpdateVoteTallyIcons
#undef d2_AddCouncilSeatMarker
#else
char* ch_CreateQueuedAction(char*, void*, int, int, int);
int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
char* cut_FindCutsceneById(int);
#endif

#if defined(REBREW_GOLD)
char* cut_GetRandSeed(void);
void d3_BlendSceneLightingPreset(int, int, float, int);
void* evt_FindScriptById(int);
void* evt_LoadGfxScript();
int gm_FindPlayerById(int);
int gm_GetSeason(int*);
int gm_QueryEntities();
unsigned short gm_RandomMod(int);
#endif

/* --- d2_RunCouncilVoteDialog.c --- */
extern char* d2_CurrentWindow;

#if defined(REBREW_GOLD)
#define CUT_WIN_WIDTH (*(short*) (d2_CurrentWindow + 8))
#define CUT_OK_ACTION 0
#else
#define CUT_WIN_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#define CUT_OK_ACTION 2
#endif

int d2_GetWindowListItem(int, int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);

/* ADDRESS: GOLDTL 0x004dc230 */
/* ADDRESS: GOLDDETL 0x004c8d00 */
/* ADDRESS: GOLDDE 0x004da9e0 */
int d2_RunCouncilVoteDialog(ENTITY_SLOT* subjectEntity, ENTITY_SLOT* candidateA, char* candidateB, int* out)
{
	int aux;
	int h;
	int t;
	int b0;
	int b2;
	int w;
	int res;

	*out = 0;
	h = d2_LoadForm(0, 0, "cutscenes\\sitzungen");
	d2_CenterForm(h, 1);
	d2_SetForm(h, 0);
	t = io_AppendText((char*) (0x12c6), candidateA->entity_index.u16, subjectEntity->entity_index.u16);
	b0 = d2_GetWindowListItem(h, 0, t);
	d2_GetWindowListItem(h, 0, t + 1);
	b2 = d2_GetWindowListItem(h, 0, t + 2);
	w = d2_AddWindowValueGauge((CUT_WIN_WIDTH - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
	d2_UpdateProgressBar(w, 0x5dc, 1);
	res = ai_CompareOfficeCandidates(
		(unsigned short*) subjectEntity,
		(unsigned short*) candidateA,
		(unsigned short*) candidateB,
		&aux
	);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	while (main_RunFrameLoop((int) d2_RunCouncilVoteDialog, cut_EventLoopFlags) != 0) {
		if (d2_UpdateProgressBar(w, 0, 0) == 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			res = 0;
			d2_DialogCloseRequested = 1;
			if (d2_CurrentElementId != b0) {
				res = (d2_CurrentElementId != b2) + 1;
			}
		}
	}
	d2_DestroyForm(h);
	return res;
}

/* --- cut_ShowSessionDialog.c --- */

extern int cut_EventLoopFlags;

int d2_RunCouncilVoteDialog(ENTITY_SLOT* voter, ENTITY_SLOT* first, char* second, int* out);
int amt_FindOfficeSlotByKey(unsigned char key, void* out);
int amt_GetRoleTemplate(int role, void* out);
int amt_CollectOfficeCandidates(int key, int max, void* out);
int ai_SelectOfficeCandidate(int officeKey, unsigned short* referenceId, int* entityIds, int* out);

int io_AppendText(char* fmt, ...);
int d2_GetWindowListItem(int form, int a, int b);
int d2_AddWindowValueGauge(int x, int y, int len, int val, int max, int res, int flags, int id);
void d2_DestroyForm(int form);
/* ADDRESS: GOLDTL 0x004dc3a0 */
/* ADDRESS: GOLDDETL 0x004c8e70 */
/* ADDRESS: GOLD 0x004dab50 */
/* ADDRESS: GOLDDE 0x004dab50 */
int cut_ShowSessionDialog(int officeKey, unsigned short* referenceId, int* entityIds, int* out)
{
	char officeSlot[0x18];
	char roleTemplate[24];
	void* candidates[4];
	int candidateHandles[4];
	int selectionOut;
	int candidateCount;
	int gauge;
	int i;
	int foundCount;
	int form;
	int result;

	*out = 0;
	if (amt_FindOfficeSlotByKey(officeKey, officeSlot) == 0) {
		return -1;
	}
	if (amt_GetRoleTemplate(*(int*) (officeSlot + 8) & 0xff, roleTemplate) == 0) {
		return -1;
	}
	candidateCount = amt_CollectOfficeCandidates(*(int*) (officeSlot + 8) & 0xff, 2, candidates);
	i = 0;
	foundCount = 0;
	for (; i < 4; i++) {
		char* candidate;

		candidate = gm_LookupEntityRecordById(entityIds[i]);
		if (candidate != 0) {
			candidates[foundCount] = candidate;
			foundCount++;
		}
	}
	if (foundCount == 0) {
		return -1;
	}
	result = ai_SelectOfficeCandidate(officeKey, referenceId, entityIds, &selectionOut);
	form = d2_LoadForm(0, 0, "cutscenes\\sitzungen");
	d2_CenterForm(form, 1);
	d2_SetForm(form, 0);
	if (candidateCount < 2) {
		io_AppendText((char*) 0x12dc, referenceId[0], referenceId[0], (*(int*) (officeSlot + 8) & 0xff) + 0x253);
	}
	else {
		io_AppendText((char*) 0x12dd, referenceId[0], referenceId[0], (*(int*) (officeSlot + 8) & 0xff) + 0x253);
	}
	for (i = 0; i < foundCount; i++) {
		candidateHandles[i] =
			d2_GetWindowListItem(form, 0, io_AppendText("%ia[%1N3]$A", *(unsigned short*) candidates[i]));
	}
	for (i = foundCount; i < 4; i++) {
		candidateHandles[i] = -1;
	}
	gauge = d2_AddWindowValueGauge((CUT_WIN_WIDTH - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
	d2_UpdateProgressBar(gauge, 0x5dc, 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	while (main_RunFrameLoop((int) d2_RunCouncilVoteDialog, cut_EventLoopFlags) != 0) {
		if (d2_UpdateProgressBar(gauge, 0, 0) == 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			for (i = 0; i < foundCount; i++) {
				if (d2_CurrentElementId == candidateHandles[i]) {
					result = *(int*) ((char*) candidates[i] + 4);
					d2_DialogCloseRequested = 1;
					break;
				}
			}
		}
	}
	d2_DestroyForm(form);
	return result;
}

/* --- cut_HandleOfficeSessionStep.c --- */

/* ADDRESS: GOLD 0x4dada0 */

/* ADDRESS: GOLDDETL 0x004c90c0 */
/* ADDRESS: GOLD 0x004dada0 */
/* ADDRESS: GOLDDE 0x004dada0 */
void cut_HandleOfficeSessionStep(char* o, int* m)
{
	char* a;
	char* p;
	char* q;
	int r;
	int out;

	*(int*) (o + 0x94) = -1;
	*(int*) (o + 0x98) = -1;
	if (*(int*) (o + 0x9c) != 0) {
		return;
	}
	a = gm_LookupEntityRecordById(*(int*) (o + 0x10));
	if (a == 0 || a[0x166] == 0 || ((ENTITY_SLOT*) a)->f_1b1.u8 > 0) {
		return;
	}
	if (m[0] == 1) {
		p = gm_LookupEntityRecordById(m[3]);
		q = gm_LookupEntityRecordById(m[4]);
		if (p == 0 || q == 0) {
			return;
		}
		r = d2_RunCouncilVoteDialog((ENTITY_SLOT*) a, (ENTITY_SLOT*) p, q, &out);
		*(int*) (o + 0x98) = out;
		*(int*) (o + 0x94) = r;
		sprintf(o + 0x14, "");
	}
	else if (m[0] == 2) {
		if (amt_IsNextOfficeStep(a, m[2]) == 0) {
			return;
		}
		r = ((int (*)(char, unsigned short*, int*, int*))
				 cut_ShowSessionDialog)(*(char*) (m + 1), (unsigned short*) a, (int*) (m + 3), &out);
		*(int*) (o + 0x98) = out;
		*(int*) (o + 0x94) = r;
		sprintf(o + 0x14, "");
	}
}

/* --- cut_HandleOfficeSessionEvent.c --- */
int sprintf(char* buf, const char* fmt, ...);

int ai_CompareOfficeCandidates(
	unsigned short* subjectEntity,
	unsigned short* candidateA,
	unsigned short* candidateB,
	int* comparisonOut
);

/* ADDRESS: GOLDTL 0x004dc6e0 */
/* ADDRESS: GOLD 0x004dae90 */
/* ADDRESS: GOLDDETL 0x004c91b0 */
/* ADDRESS: GOLDDE 0x004dae90 */
void cut_HandleOfficeSessionEvent(char* obj, int* request)
{
	char* entity;
	char* firstEntity;
	char* secondEntity;
	int tmp;
	int r;

	*(int*) (obj + 0x94) = -1;
	*(int*) (obj + 0x98) = -1;
	if (*(int*) (obj + 0x9c) != 0) {
		return;
	}
	entity = gm_LookupEntityRecordById(*(int*) (obj + 0x10));
	if (entity == 0) {
		return;
	}
	if (entity[0x166] == 0) {
		return;
	}
	if (((ENTITY_SLOT*) entity)->f_1b1.u8 > 0) {
		return;
	}
	if (request[0] == 1) {
		firstEntity = gm_LookupEntityRecordById(request[3]);
		secondEntity = gm_LookupEntityRecordById(request[4]);
		if (firstEntity == 0 || secondEntity == 0) {
			return;
		}
		r = ai_CompareOfficeCandidates(
			(unsigned short*) entity,
			(unsigned short*) firstEntity,
			(unsigned short*) secondEntity,
			&tmp
		);
		*(int*) (obj + 0x98) = tmp;
		*(int*) (obj + 0x94) = r;
		obj += 0x14;
		sprintf(obj, "");
		return;
	}
	if (request[0] == 2) {
		r = amt_IsNextOfficeStep(entity, request[2]);
		if (r == 0) {
			return;
		}
		r = ((int (*)(char, unsigned short*, int*, int*))
				 ai_SelectOfficeCandidate)(*(char*) (request + 1), (unsigned short*) entity, request + 3, &tmp);
		*(int*) (obj + 0x98) = tmp;
		*(int*) (obj + 0x94) = r;
		obj += 0x14;
		sprintf(obj, "");
		return;
	}
}

/* --- cut_NotifyProzess.c --- */

struct unit;
struct unit* he_StartHandlungSearch(int, ...);
struct unit* he_fn_Handlung(void);
void he_SendCmdMessage(int*, char*, char*, char*);

/* Inferred source placement; registration proves the validator slot. */
/* ADDRESS: GOLDTL 0x004dc7d0 */
/* ADDRESS: GOLDDETL 0x004c92a0 */
/* ADDRESS: GOLDDE 0x004daf80 */
int cut_NotifyProzess(char* cmd)
{
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	ENTITY_SLOT* c;
	ENTITY_SLOT* d;
	ENTITY_SLOT* e;
	ENTITY_SLOT* f;
	ENTITY_SLOT* bad;
	HE_ACTION_RECORD* unit;
	char suffix[64];
	char text[512];
	int error;

	bad = 0;
	error = 0;
	a = gm_LookupEntityRecordById(*(int*) (cmd + 0x34));
	if (a != 0 && a->entity_state.c != 15 && a->health.c != 0) {
		if (a->f_1b1.c != 0) {
			bad = a;
			error = 7;
			unit = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x3d);
			while (unit != 0) {
				if (unit->f_ac.s32 == a->entity_id.s32) {
					error = 6;
					break;
				}
				unit = (HE_ACTION_RECORD*) he_fn_Handlung();
			}
		}
	}
	else {
		error = 1;
	}
	b = gm_LookupEntityRecordById(*(int*) (cmd + 0x38));
	if (error == 0) {
		if (b != 0 && b->entity_state.c != 15 && b->health.c != 0) {
			/* Native second-participant validation reuses the first. */
			if (a->f_1b1.c != 0) {
				bad = a;
				error = 7;
				unit = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x3d);
				while (unit != 0) {
					if (unit->f_ac.s32 == a->entity_id.s32) {
						error = 6;
						break;
					}
					unit = (HE_ACTION_RECORD*) he_fn_Handlung();
				}
			}
		}
		else {
			error = 2;
		}
	}
	c = gm_LookupEntityRecordById(*(int*) (cmd + 0x3c));
	if (error == 0) {
		if (c != 0 && c->entity_state.c != 15 && c->health.c != 0) {
			if (c->f_1b1.c != 0) {
				bad = c;
				error = 7;
				unit = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x3d);
				while (unit != 0) {
					if (unit->f_ac.s32 == c->entity_id.s32) {
						error = 6;
						break;
					}
					unit = (HE_ACTION_RECORD*) he_fn_Handlung();
				}
			}
		}
		else {
			error = 3;
		}
	}
	d = gm_LookupEntityRecordById(*(int*) (cmd + 0x40));
	if (error == 0) {
		if (d != 0 && d->entity_state.c != 15 && d->health.c != 0) {
			if (d->f_1b1.c != 0) {
				bad = d;
				error = 7;
				unit = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x3d);
				while (unit != 0) {
					if (unit->f_ac.s32 == d->entity_id.s32) {
						error = 6;
						break;
					}
					unit = (HE_ACTION_RECORD*) he_fn_Handlung();
				}
			}
		}
		else {
			error = 4;
		}
	}
	e = gm_LookupEntityRecordById(*(int*) (cmd + 0x44));
	if (error == 0) {
		if (e != 0 && e->entity_state.c != 15 && e->health.c != 0) {
			if (e->f_1b1.c != 0) {
				bad = e;
				error = 7;
				unit = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x3d);
				while (unit != 0) {
					if (unit->f_ac.s32 == e->entity_id.s32) {
						error = 6;
						break;
					}
					unit = (HE_ACTION_RECORD*) he_fn_Handlung();
				}
			}
		}
		else {
			error = 4;
		}
	}
	f = gm_LookupEntityRecordById(*(int*) (cmd + 0x48));
	if (error == 0 && (unsigned char) cmd[0x30] >= 6) {
		if (f != 0 && f->entity_state.c != 15 && f->health.c != 0) {
			if (f->f_1b1.c != 0) {
				bad = f;
				error = 7;
				unit = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x3d);
				while (unit != 0) {
					if (unit->f_ac.s32 == f->entity_id.s32) {
						error = 6;
						break;
					}
					unit = (HE_ACTION_RECORD*) he_fn_Handlung();
				}
			}
		}
		else {
			error = 5;
		}
	}
	if (error == 0) {
		/* Native formatter treats its second word as an ID below 0x4800, otherwise an address. */
		io_FormatTextBuffer(suffix, (int) "%s", 0x11d7);
		if (a->entity_state.c == 6 || a->entity_state.c == 7) {
			io_FormatTextBuffer(text, 0x11d0, b->entity_index.u16);
			strcat(text, suffix);
			he_SendCmdMessage((int*) a, cmd, text, "");
		}
		if (b->entity_state.c == 6 || b->entity_state.c == 7) {
			io_FormatTextBuffer(text, 0x11d1, a->entity_index.u16);
			strcat(text, suffix);
			he_SendCmdMessage((int*) b, cmd, text, "");
		}
		if (c->entity_state.c == 6 || c->entity_state.c == 7) {
			io_FormatTextBuffer(text, 0x11d2, a->entity_index.u16, b->entity_index.u16);
			strcat(text, suffix);
			he_SendCmdMessage((int*) c, cmd, text, "");
		}
		io_FormatTextBuffer(text, 0x11d3, a->entity_index.u16, b->entity_index.u16);
		strcat(text, suffix);
		if (d->entity_state.c == 6 || d->entity_state.c == 7) {
			he_SendCmdMessage((int*) d, cmd, text, "");
		}
		if (e->entity_state.c == 6 || e->entity_state.c == 7) {
			he_SendCmdMessage((int*) e, cmd, text, "");
		}
		if (f != 0 && (f->entity_state.c == 6 || f->entity_state.c == 7)) {
			io_FormatTextBuffer(text, 0x11d5, a->entity_index.u16, b->entity_index.u16);
			strcat(text, suffix);
			he_SendCmdMessage((int*) f, cmd, text, "");
		}
		return 1;
	}
	switch (error) {
	case 1:
		io_FormatTextBuffer(text, 0x11d8);
		break;
	case 2:
		io_FormatTextBuffer(text, 0x11d9);
		break;
	case 3:
		io_FormatTextBuffer(text, 0x11da);
		break;
	case 4:
		io_FormatTextBuffer(text, 0x11db);
		break;
	case 5:
		io_FormatTextBuffer(text, 0x11dc);
		break;
	case 6:
		io_FormatTextBuffer(text, 0x11df, bad->entity_index.u16);
		break;
	case 7:
		io_FormatTextBuffer(text, 0x11de, bad->entity_index.u16);
		break;
	}
	if (a != 0 && a != bad && (a->entity_state.c == 6 || a->entity_state.c == 7)) {
		he_PostEntityMessage(a->entity_id.s32, -1, text, 0, 0x5f5, 0);
	}
	if (b != 0 && b != bad && (b->entity_state.c == 6 || b->entity_state.c == 7)) {
		he_PostEntityMessage(b->entity_id.s32, -1, text, 0, 0x5f5, 0);
	}
	if (c != 0 && c != bad && (c->entity_state.c == 6 || c->entity_state.c == 7)) {
		he_PostEntityMessage(c->entity_id.s32, -1, text, 0, 0x5f5, 0);
	}
	if (d != 0 && d != bad && (d->entity_state.c == 6 || d->entity_state.c == 7)) {
		he_PostEntityMessage(d->entity_id.s32, -1, text, 0, 0x5f5, 0);
	}
	if (e != 0 && e != bad && (e->entity_state.c == 6 || e->entity_state.c == 7)) {
		he_PostEntityMessage(e->entity_id.s32, -1, text, 0, 0x5f5, 0);
	}
	if (f != 0 && f != bad && (f->entity_state.c == 6 || f->entity_state.c == 7)) {
		he_PostEntityMessage(f->entity_id.s32, -1, text, 0, 0x5f5, 0);
	}
	cm_RequestUpdateStraftatState(*(int*) (cmd + 0x34), *(int*) (cmd + 0x34), *(int*) (cmd + 0x7c), 0);
	return 0;
}

/* --- cut_RunProzess.c --- */
int d3snd_PlaySoundEffectIfAllowed(int a1, int a2, char* name, int mode);
#if !defined(REBREW_GOLD)
int cut_RandMod(int straftat_zahl);
#endif
int sb_CheckVoicePlaying(int a1);
unsigned int strlen(const char*);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);

int gm_CalcTrialTortureFee(int a, int b);

void cut_EvaluateTortureStep(void* m);
int cm_RequestTransferCurrencyNoKill(
	int destination_entity_id,
	int source_entity_id,
	unsigned char slot_kind,
	int amount
);
int gm_HasActiveSpecialObject(int a, int b);
void cut_FormatProzessPunishment(int a, int b, char* s);
void cut_ExecuteProzessPunishment(int a, int b, int c, int d, int e);
void gm_IncrementMissionActionCount(int a, int b);

void d3_SelectSceneContext(int a, int b);

typedef struct S2d {
	char b[0x2d];
} S2d;

int gs_FormatStraftatText(int a, S2d s, int c);
void* memcpy(void*, const void*, unsigned int);
void* memset(void*, int, unsigned int);
char* strcpy(char*, const char*);

typedef struct CMsg {
	int state;             /* +0x00 */
	float f04;             /* +0x04 */
	int i08;               /* +0x08 */
	float f0c;             /* +0x0c */
	unsigned char text[4]; /* +0x10 */
	int id[6];             /* +0x14 */
	int pad[8];            /* +0x2c */
	float f4c;             /* +0x4c */
} CMsg;

typedef struct TrialLaw {
	int i00;              /* +0x00 */
	int i04;              /* +0x04 */
	int i08;              /* +0x08 */
	int strafmass;        /* +0x0c */
	int i10;              /* +0x10 */
	int i14;              /* +0x14 */
	int wert;             /* +0x18 */
	unsigned char b1c[2]; /* +0x1c */
	unsigned char stimme; /* +0x1e */
	unsigned char b1f[5]; /* +0x1f */
} TrialLaw;

#define max(a, b) ((a) > (b) ? (a) : (b))
#define min(a, b) ((a) < (b) ? (a) : (b))

/* ADDRESS: GOLDTL 0x004dcf50 */
/* ADDRESS: GOLD 0x004db700 */
/* ADDRESS: GOLDDE 0x004db700 */
void cut_RunProzess(char* event_arg)
{
	int event;
	CMsg msg;
	char namen_buf[0x100];
	int straftat_liste[0x20];
	int straftat_auswahl[0x20];
	char format_buf[0x100];
	char datei_buf[0x200];
	int i;
	int j;
	int straftat_zahl;
	int auswahl_zahl;
	float gesetz_faktor;
	float anklage_summe;
	ENTITY_SLOT* angeklagter;
	ENTITY_SLOT* anklaeger;
	ENTITY_SLOT* richter;
	ENTITY_SLOT* zeuge_a;
	ENTITY_SLOT* zeuge_b;
	char* beisitzer;
	int skript_hnd;
	int prozess_bank;
	int stimme_wartend;
	int bank_h0;
	int bank_h14;
	int bank_strafe;
	int bank_anklage;
	int urteil;
	int zufall;
	int stimmen_wurf;
	int spieler_slot;
	int folter_passiert;
	int gebuehr_drittel;
	int akkumulator;
	char* ketten_ende;
	char* text_ende;
	char* name_zeiger;
	char* beisitzer_rec;
	int bank_unschuld;
	int bank_weiter;
	int bank_folter1;
	int bank_methode;
	int bank_gestehen;
	int bank_folter2;
	int szenen_kontext;
	int athmo;

	event = (int) event_arg;
	folter_passiert = 0;
	szenen_kontext = -1;
	anklage_summe = 0.0f;
	athmo = 0;
	bank_gestehen = 0;
	bank_methode = 0;
	bank_weiter = 0;
	bank_folter1 = 0;
	bank_folter2 = 0;
	bank_unschuld = 0;
	{
		float faktoren[5];
		TrialLaw gesetz;

		faktoren[0] = 1.4f;
		faktoren[1] = 1.2f;
		faktoren[2] = 1.0f;
		faktoren[3] = 0.8f;
		faktoren[4] = 0.6f;
		gm_GetLawEntry(0, &gesetz);
		gesetz_faktor = faktoren[max(min(gesetz.wert, 4), 0)];
	}
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
	cut_StartSceneCutscene("Gericht.ed3");
	msg.f04 = 0.0f;
	msg.i08 = 0;
	msg.f0c = 1000.0f;
	msg.id[0] = *(int*) (event + 0x34);
	msg.id[1] = *(int*) (event + 0x38);
	msg.id[2] = *(int*) (event + 0x3c);
	msg.id[3] = *(int*) (event + 0x40);
	msg.id[4] = *(int*) (event + 0x44);
	msg.text[0] = 10;
	msg.text[1] = 0;
	msg.pad[0] = 0;
	msg.pad[1] = 0;
	msg.pad[2] = 0;
	msg.pad[3] = 0;
	msg.pad[4] = 0;
	msg.pad[5] = 0;
	msg.pad[6] = 0;
	msg.pad[7] = 0;
	msg.f4c = 0.0f;
	msg.id[5] = *(int*) (event + 0x48);
	msg.state = 0;
	straftat_zahl = gs_CollectStraftatenByState(*(int*) (event + 0x7c), straftat_liste);
	msg.text[1] = (char) straftat_zahl;
	anklaeger = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (event + 0x34));
	if (anklaeger == 0) {
		return;
	}
	angeklagter = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (event + 0x38));
	if (angeklagter == 0) {
		return;
	}
	richter = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (event + 0x3c));
	if (richter == 0) {
		return;
	}
	zeuge_a = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (event + 0x40));
	if (zeuge_a == 0) {
		return;
	}
	zeuge_b = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (event + 0x44));
	if (zeuge_b == 0) {
		return;
	}
	beisitzer = gm_LookupEntityRecordById(*(int*) (event + 0x48));
	if (beisitzer == 0) {
		if (msg.text[1] > 2 && *(int*) (event + 0x48) != -1) {
			return;
		}
	}
	if (cut_SkipMode == 0) {
		athmo = (int) msx_StartAmbientTrack("Athmos\\Athmo_sitzung.mp3", 0x40);
	}
	if (cut_RandMod(2) != 0) {
		msx_StartMusicIfAllowed("cd2\\ArmerDelinquent.mp3");
	}
	else {
		msx_StartMusicIfAllowed("cd2\\ImKerker.mp3");
	}
	prozess_bank = sb_LoadLocalizedSampleBankIfAllowed("ADDON\\PROZESS_NEU.sbf", 0);
	msg.pad[0] = gm_CalcTrialCourtFee((unsigned short*) anklaeger, (unsigned short*) angeklagter);
	sprintf(namen_buf, "%s ", (char*) gm_SelectEntityHeadSet(richter->entity_index.u16) + 4);
	ketten_ende = namen_buf + strlen(namen_buf);
	sprintf(ketten_ende, "%s ", (char*) gm_SelectEntityHeadSet(anklaeger->entity_index.u16) + 4);
	ketten_ende = namen_buf + strlen(namen_buf);
	sprintf(ketten_ende, "%s ", (char*) gm_SelectEntityHeadSet(angeklagter->entity_index.u16) + 4);
	ketten_ende = namen_buf + strlen(namen_buf);
	sprintf(ketten_ende, "%s ", (char*) gm_SelectEntityHeadSet(zeuge_a->entity_index.u16) + 4);
	ketten_ende = namen_buf + strlen(namen_buf);
	sprintf(ketten_ende, "%s", (char*) gm_SelectEntityHeadSet(zeuge_b->entity_index.u16) + 4);
	evt_StartGfxScript("cutscenes\\prozess\\prozess-create2.esc", namen_buf);
	evt_StartGfxScript("cutscenes\\prozess\\prozess-richter.esc", "2");
	evt_StartGfxScript("cutscenes\\prozess\\prozess-beisitzer1.esc", "2");
	evt_StartGfxScript("cutscenes\\prozess\\prozess-beisitzer2.esc", "2");
	skript_hnd = evt_StartGfxScript("cutscenes\\prozess\\prozess-intro.esc", "");
	cut_WaitForScript(skript_hnd);
	evt_StartGfxScript("cutscenes\\prozess\\prozess-richter-reden.esc", "");
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (0x1491));
	stimme_wartend = d3snd_PlaySoundEffectIfAllowed(richter->entity_index.u16, prozess_bank, "_PROZESS_NEU", 5);
	while (stimme_wartend != 0 && sb_CheckVoicePlaying(stimme_wartend) != 0) {
		cut_WaitTicks(1);
	}
	cut_WaitTicks(1);
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (str_dollar_C));
	io_AppendText(
		(char*) (0x1492),
		anklaeger->entity_index.u16,
		angeklagter->entity_index.u16,
		anklaeger->entity_index.u16
	);
	cut_WaitTicks(4);
	skript_hnd = evt_StartGfxScript("cutscenes\\prozess\\prozess-klaeger.esc", "1");
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (str_dollar_C));
	io_AppendText((char*) (0x1499), angeklagter->entity_index.u16);
	stimme_wartend = d3snd_PlaySoundEffectIfAllowed(
		anklaeger->entity_index.u16,
		prozess_bank,
		"_PROZESS_NEU",
		angeklagter->gender.c == 1
	);
	while (stimme_wartend != 0 && sb_CheckVoicePlaying(stimme_wartend) != 0) {
		cut_WaitTicks(1);
	}
	cut_WaitTicks(1);
	cut_WaitForScript(skript_hnd);
	{
		int flags[0x20];
		int anzahl;
		int rest;
		int erste;
		int zweite;
		int tat_nr;

		memset(flags, 0, sizeof(flags));
		for (auswahl_zahl = 0; auswahl_zahl < straftat_zahl; auswahl_zahl++) {
			straftat_auswahl[auswahl_zahl] = gesetz_Storage.cm_CrimeRecords[straftat_liste[auswahl_zahl]].id;
		}
		for (rest = auswahl_zahl; rest < 0x20; rest++) {
			straftat_auswahl[rest] = -1;
		}
		for (erste = 0; erste < straftat_zahl; erste++) {
			if (flags[erste] != -1) {
				STRAFTAT_RECORD tat;

				flags[erste] = 1;
				tat = gesetz_Storage.cm_CrimeRecords[straftat_liste[erste]];
				for (zweite = erste + 1; zweite < straftat_zahl; zweite++) {
					if (flags[zweite] != -1) {
						STRAFTAT_RECORD vergleich;

						vergleich = gesetz_Storage.cm_CrimeRecords[straftat_liste[zweite]];
						if (tat.kind == vergleich.kind) {
							flags[zweite] = -1;
							flags[erste]++;
						}
					}
				}
			}
		}
		for (tat_nr = 0; tat_nr < straftat_zahl; tat_nr++) {
			STRAFTAT_RECORD tat;
			TrialLaw gesetz;

			tat = gesetz_Storage.cm_CrimeRecords[straftat_liste[tat_nr]];
			gm_GetLawEntry(tat.kind, &gesetz);
			anzahl = flags[tat_nr];
			anklage_summe += (float) gesetz.strafmass * gesetz_faktor;
			if (anzahl != -1) {
				skript_hnd = evt_StartGfxScript("cutscenes\\prozess\\prozess-klaeger.esc", "1");
				gs_FormatStraftatText((int) format_buf, *(S2d*) &tat, anzahl);
				d2_SetForm(cut_DuelHudFormId, 0);
				io_AppendText((char*) (((int) "$C$Z")));
				io_AppendText((char*) ((int) format_buf));
				stimme_wartend = d3snd_PlaySoundEffectIfAllowed(
					anklaeger->entity_index.u16,
					prozess_bank,
					"_PROZESS_GESETZ",
					gesetz.stimme
				);
				while (stimme_wartend != 0 && sb_CheckVoicePlaying(stimme_wartend) != 0) {
					cut_WaitTicks(1);
				}
				cut_WaitTicks(1);
				cut_RandMod(0x1e);
				io_AppendText((char*) (str_dollar_C));
				cut_WaitForScript(skript_hnd);
			}
		}
	}
	msg.f04 = anklage_summe;
	bank_h0 = 0;
	evt_StartGfxScript("cutscenes\\prozess\\prozess-richter-reden.esc", "");
	io_AppendText((char*) (0x14ba), angeklagter->entity_index.u16, straftat_zahl);
	stimme_wartend = d3snd_PlaySoundEffectIfAllowed(
		richter->entity_index.u16,
		prozess_bank,
		"_PROZESS_NEU",
		(angeklagter->gender.c != 0) + 2
	);
	while (stimme_wartend != 0 && sb_CheckVoicePlaying(stimme_wartend) != 0) {
		cut_WaitTicks(1);
	}
	cut_WaitTicks(1);
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (str_dollar_C));
	evt_StartGfxScript("cutscenes\\prozess\\prozess-angeklagter.esc", "0");
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
	{
		int id;
		int idx;

		cut_RunTurnRound((unsigned char*) event, (int) &msg);
		id = *(int*) (event + 0xc);
		idx = gm_LocalPlayerSlot;
		if (id == *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + idx * 540)) {
			gs_ClearStraftatenByIds(angeklagter->entity_id.s32, auswahl_zahl, straftat_auswahl);
		}
	}
	evt_StartGfxScript("cutscenes\\prozess\\prozess-angeklagter.esc", "1");
	{
		int cnt2;
		int idx;
		int verdict;

		cnt2 = *(unsigned char*) (event + 0x30);
		idx = 0;
		if (cnt2 > 0) {
			do {
				if (*(int*) (cutscene_Workspace.cut_ParticipantSlots + 0x10 + idx * 0x35c) == msg.id[1]) {
					break;
				}
				idx++;
			} while (idx < cnt2);
		}
		msg.f0c = *(float*) (cutscene_Workspace.cut_ParticipantSlots + 0x98 + idx * 0x35c);
		verdict = *(int*) (((char*) cutscene_Workspace.cut_ParticipantSlots + 0x94) + idx * 0x35c);
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (str_dollar_C));
		msg.state = 4;
		if (verdict == 1) {
			float fm;

			fm = gm_CalcEntityFavor(angeklagter->entity_index.u16, richter->entity_index.u16, 1);
			msg.i08 = verdict;
			fm *= anklage_summe;
			fm *= 0.002f;
			msg.f04 = anklage_summe - fm;
			skript_hnd = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_3_SCHULDIG.sbf", 0);
			d3snd_QueueSoundIfAllowed(angeklagter->entity_index.u16, skript_hnd, "_PROZESS_3_SCHULDIG", 0, 0);
			io_AppendText((char*) (0x14bd), angeklagter->entity_index.u16, 0x14be);
		}
		else {
			msg.i08 = 0;
			skript_hnd = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_3_NICHT_SCHULDIG.sbf", 0);
			d3snd_QueueSoundIfAllowed(angeklagter->entity_index.u16, skript_hnd, "_PROZESS_3_NICHT_SCHULDIG", 0, 0);
			io_AppendText((char*) (0x14bd), angeklagter->entity_index.u16, 0x14c4);
			if (beisitzer != 0 && straftat_zahl > 2) {
				msg.state = 1;
			}
		}
	}
	cut_WaitTicks(2);
	evt_StartGfxScript("cutscenes\\prozess\\prozess-beisitzer1.esc", "1");
	evt_StartGfxScript("cutscenes\\prozess\\prozess-beisitzer2.esc", "1");
	evt_StartGfxScript("cutscenes\\prozess\\prozess-richter-reden.esc", "1");
	evt_StartGfxScript("cutscenes\\prozess\\prozess-richter.esc", "");

	/* ---- 0x4dd976: msg.state == 1 follow-up ---- */
	if (msg.state == 1) {
		msg.pad[1] = gm_CalcTrialTortureFee((int) anklaeger, (int) angeklagter);
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (str_dollar_C));
		io_AppendText((char*) (0x14ca), anklaeger->entity_index.u16, angeklagter->entity_index.u16, msg.pad[1]);
		cut_WaitTicks(4);
		skript_hnd = evt_StartGfxScript("cutscenes\\prozess\\prozess-folter-1.esc", "");
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (str_dollar_C));
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
		cut_RunTurnRound((unsigned char*) event, (int) &msg);
		cut_WaitForScript(skript_hnd);
		{
			int cnt2;
			cnt2 = *(unsigned char*) (event + 0x30);
			i = 0;
			if (cnt2 > 0) {
				do {
					if (*(int*) (cutscene_Workspace.cut_ParticipantSlots + 0x10 + i * 0x35c) == msg.id[0]) {
						break;
					}
					i++;
				} while (i < cnt2);
			}
		}
		urteil = *(int*) (((char*) cutscene_Workspace.cut_ParticipantSlots + 0x94) + i * 0x35c);
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (str_dollar_C));
		if (urteil == 1) {
			zufall = cut_RandMod(6);
			stimmen_wurf = cut_RandMod(6);
			bank_folter1 = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_4_FOLTER_1.sbf", 0);
			bank_folter2 = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_4_FOLTER_2.sbf", 0);
			d3snd_QueueSoundIfAllowed(anklaeger->entity_index.u16, bank_folter1, "_PROZESS_4_FOLTER_1", zufall, 0x32);
			d3snd_QueueSoundIfAllowed(
				anklaeger->entity_index.u16,
				bank_folter2,
				"_PROZESS_4_FOLTER_2",
				stimmen_wurf,
				0x12c
			);
			io_AppendText((char*) (0x14d9));
			cut_WaitTicks(1);
			io_AppendText((char*) (str_dollar_C));
			skript_hnd = evt_StartGfxScript("cutscenes\\prozess\\prozess-folter-3.esc", "");
			msg.pad[6] = 1;
		}
		else {
			skript_hnd = evt_StartGfxScript("cutscenes\\prozess\\prozess-folter-2.esc", "");
			io_AppendText((char*) (0x14d8));
			msg.pad[6] = 0;
		}
		cut_WaitTicks(4);
		cut_WaitForScript(skript_hnd);
		msg.pad[7] = 0;
		if (msg.pad[6] != 0) {
			char folterFile[7][0x10] = {
				"dschraube.esc",
				"stiefel.esc",
				"peitsche.esc",
				"brandeisen.esc",
				"eistropfer.esc",
				"kaefig.esc",
				"streckbank.esc"
			};
			char folterName[7][0x20] = {
				"DAUMENSCHRAUBEN",
				"SPANISCHE_STIEFEL",
				"NEUNSCHWAENZIGE_PEITSCHE",
				"ESSE_UND_BRANDEISEN",
				"EISWASSERTROPFER",
				"HAENGENDER_KAEFIG",
				"STRECKBANK"
			};
			int folterText[7] = {0x14ed, 0x14f2, 0x14f7, 0x14fc, 0x1501, 0x1506, 0x150b};

			spieler_slot = gm_LocalPlayerSlot;
			if (*(int*) (event + 0xc) ==
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + spieler_slot * 540)) {
				gebuehr_drittel = msg.pad[1] / 3;
				cm_RequestTransferCurrencyNoKill(
					richter->entity_id.s32,
					anklaeger->entity_id.s32,
					(signed char) gm_ActiveTownIndex,
					gebuehr_drittel
				);
				cm_RequestTransferCurrencyNoKill(
					zeuge_a->entity_id.s32,
					anklaeger->entity_id.s32,
					(signed char) gm_ActiveTownIndex,
					gebuehr_drittel
				);
				cm_RequestTransferCurrencyNoKill(
					zeuge_b->entity_id.s32,
					anklaeger->entity_id.s32,
					(signed char) gm_ActiveTownIndex,
					gebuehr_drittel
				);
			}

			/* 0x4de05c */
			memcpy(format_buf, "cutscenes\\prozess\\folter\\", 26);
			text_ende = format_buf + strlen(format_buf);
			beisitzer_rec = gm_LookupEntityRecordById(*(int*) (event + 0x48));
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText((char*) (str_dollar_C));
			msg.state = 2;
			skript_hnd = evt_StartGfxScript("cutscenes\\prozess\\prozess-klaeger.esc", "0");
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
			cut_RunTurnRound((unsigned char*) event, (int) &msg);
			{
				int cnt2;
				cnt2 = *(unsigned char*) (event + 0x30);
				i = 0;
				if (cnt2 > 0) {
					do {
						if (*(int*) (cutscene_Workspace.cut_ParticipantSlots + 0x10 + i * 0x35c) == msg.id[0]) {
							break;
						}
						i++;
					} while (i < cnt2);
				}
			}
			cut_WaitForScript(skript_hnd);
			skript_hnd = evt_StartGfxScript("cutscenes\\prozess\\prozess-klaeger.esc", "1");
			urteil = *(int*) (((char*) cutscene_Workspace.cut_ParticipantSlots + 0x94) + i * 0x35c) & 0xf;
			msg.pad[3] = max(min(urteil, 6), 0);
			msg.pad[4] = gm_CalcTrialTortureRounds((char*) &msg);
			msg.pad[5] = 0;
			sprintf(datei_buf, "PROZESS_5_FOLTER2_%s.sbf", folterName[urteil]);
			bank_gestehen = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_5_FOLTER2_GESTEHEN.sbf", 0);
			bank_methode = sb_LoadLocalizedSampleBankIfAllowed(datei_buf, 0);
			bank_weiter = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_5_FOLTER2_WEITER.sbf", 0);
			bank_unschuld = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_5_FOLTER2_UNSCHULDSBETEUERUNG.sbf", 0);
			sprintf(datei_buf, "_PROZESS_5_FOLTER2_%s", folterName[urteil]);
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText((char*) (str_dollar_C));
			io_AppendText((char*) (0x14dd), anklaeger->entity_index.u16, urteil * 2 + 0xb20);
			cut_WaitTicks(4);
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText((char*) (str_dollar_C));
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
			cut_WaitTicks(2);
			cut_WaitForScript(skript_hnd);
			msg.state = 3;
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
			cut_RunTurnRound((unsigned char*) event, (int) &msg);
			{
				int cnt2;
				cnt2 = *(unsigned char*) (event + 0x30);
				i = 0;
				if (cnt2 > 0) {
					do {
						if (*(int*) (cutscene_Workspace.cut_ParticipantSlots + 0x10 + i * 0x35c) == msg.id[5]) {
							break;
						}
						i++;
					} while (i < cnt2);
				}
			}
			msg.pad[5] = *(int*) (((char*) cutscene_Workspace.cut_ParticipantSlots + 0x94) + i * 0x35c);
			ketten_ende = namen_buf + strlen(namen_buf);
			name_zeiger = (char*) gm_SelectEntityHeadSet(((ENTITY_SLOT*) beisitzer_rec)->entity_index.u16);
			if (name_zeiger != 0) {
				sprintf(ketten_ende, " %s", name_zeiger + 4);
			}
			else {
				sprintf(ketten_ende, " handwerker_MANN");
			}
			szenen_kontext = d3_CurrentContextIndex;
			cut_StartSceneCutscene("ob_GEFAENGNIS_FOLTERKAMMER.ed3");
			evt_StartGfxScript("cutscenes\\prozess\\folter-create.esc", namen_buf);
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText((char*) (str_dollar_C));
			io_AppendText((char*) (0x14e4));
			stimme_wartend = d3snd_PlaySoundEffectIfAllowed(richter->entity_index.u16, prozess_bank, "_PROZESS_NEU", 4);
			while (stimme_wartend != 0 && sb_CheckVoicePlaying(stimme_wartend) != 0) {
				cut_WaitTicks(1);
			}
			cut_WaitTicks(1);
			strcpy(text_ende, folterFile[urteil]);
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText((char*) (str_dollar_C));
			skript_hnd = evt_StartGfxScript(format_buf, "");
			cut_WaitTicks(5);
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
			d2_SetForm(cut_DuelHudFormId, 0);
			zufall = cut_RandMod(5);
			d3snd_QueueSoundIfAllowed(anklaeger->entity_index.u16, bank_methode, datei_buf, zufall, 0x320);
			io_AppendText((char*) (str_dollar_C));
			io_AppendText((char*) (0x14ec), folterText[urteil] + zufall);
			cut_WaitTicks(5);
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
			cut_EvaluateTortureStep(&msg);
			cut_WaitForScript(skript_hnd);
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
			d2_SetForm(cut_DuelHudFormId, 0);
			if (msg.pad[7] == 0) {
				folter_passiert = 0;
				zufall = cut_RandMod(6);
				d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
				d2_SetForm(cut_DuelHudFormId, 0);
				io_AppendText((char*) (str_dollar_C));
				io_AppendText((char*) (zufall + 0x14e6));
				d3snd_QueueSoundIfAllowed(
					angeklagter->entity_index.u16,
					bank_unschuld,
					"_PROZESS_5_FOLTER2_UNSCHULDSBETEUERUNG",
					zufall,
					0x1f4
				);
				cut_WaitTicks(5);
			}
			else {
				zufall = cut_RandMod(0xa);
				d3snd_QueueSoundIfAllowed(
					angeklagter->entity_index.u16,
					bank_gestehen,
					"_PROZESS_5_FOLTER2_GESTEHEN",
					zufall,
					0
				);
				d3snd_QueueSoundIfAllowed(
					angeklagter->entity_index.u16,
					bank_weiter,
					"_PROZESS_5_FOLTER2_WEITER",
					0,
					0x1f4
				);
				d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
				d2_SetForm(cut_DuelHudFormId, 0);
				io_AppendText((char*) (str_dollar_C));
				io_AppendText((char*) (zufall + 0x1514));
				io_AppendText((char*) ("$N"));
				io_AppendText((char*) (0x1510));
				cut_WaitTicks(4);
				folter_passiert = 1;
			}
		}
		/* 0x4de5fc */
		msg.state = 4;
	}

	/* ---- 0x4de60f ---- */
	if (msg.pad[6] != 0) {
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (str_dollar_C));
		if (msg.pad[7] == 0) {
			io_AppendText((char*) (0x151f), angeklagter->entity_index.u16, anklaeger->entity_index.u16);
			msg.f04 = msg.f04 * 0.8f;
		}
		else {
			io_AppendText((char*) (0x151e), angeklagter->entity_index.u16, anklaeger->entity_index.u16);
			msg.f04 = msg.f04 * 1.1f;
		}
		cut_WaitTicks(4);
		skript_hnd = evt_StartGfxScript("cutscenes\\prozess\\folterexit.esc", "");
		if (skript_hnd != 0) {
			cut_WaitForScript(skript_hnd);
		}
		if (cut_SkipMode == 0 && szenen_kontext != -1) {
			d3_SelectSceneContext(szenen_kontext, 0);
		}
	}
	/* 0x4de6e0 */
	evt_StartGfxScript("cutscenes\\prozess\\prozess-richter.esc", "1");
	evt_StartGfxScript("cutscenes\\prozess\\prozess-beisitzer1.esc", "1");
	evt_StartGfxScript("cutscenes\\prozess\\prozess-beisitzer2.esc", "1");
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (str_dollar_C));
	if (msg.pad[6] != 0) {
		bank_h0 = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_6_FOLTERERGEBNIS.sbf", 0);
		evt_StartGfxScript("cutscenes\\prozess\\prozess-richter-reden.esc", "");
		if (folter_passiert != 0) {
			d3snd_QueueSoundIfAllowed(richter->entity_index.u16, bank_h0, "_PROZESS_6_FOLTERERGEBNIS", 0, 0x64);
			io_AppendText((char*) (0x1520), angeklagter->entity_index.u16, 0x1521);
		}
		else {
			d3snd_QueueSoundIfAllowed(richter->entity_index.u16, bank_h0, "_PROZESS_6_FOLTERERGEBNIS", 1, 0x64);
			io_AppendText((char*) (0x1520), angeklagter->entity_index.u16, 0x1522);
		}
		cut_WaitTicks(4);
	}
	/* 0x4de7c9 */
	bank_anklage = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_6_ANKUENDIGUNG.sbf", 0);
	d3snd_QueueSoundIfAllowed(richter->entity_index.u16, bank_anklage, "_PROZESS_6_ANKUENDIGUNG", 0, 0);
	evt_StartGfxScript("cutscenes\\prozess\\prozess-richter-reden.esc", "");
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (str_dollar_C));
	io_AppendText((char*) (0x1523));
	cut_WaitTicks(4);
	evt_StartGfxScript("cutscenes\\prozess\\prozess-richter.esc", "1");
	evt_StartGfxScript("cutscenes\\prozess\\prozess-beisitzer1.esc", "1");
	evt_StartGfxScript("cutscenes\\prozess\\prozess-beisitzer2.esc", "1");
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
	cut_RunTurnRound((unsigned char*) event, (int) &msg);
	cut_UnloadSampleBank((char*) (bank_anklage));
	{
		int cnt2;
		cnt2 = *(unsigned char*) (event + 0x30);
		i = 0;
		if (cnt2 > 0) {
			do {
				if (*(int*) (cutscene_Workspace.cut_ParticipantSlots + 0x10 + i * 0x35c) == msg.id[2]) {
					break;
				}
				i++;
			} while (i < cnt2);
		}
	}
	bank_strafe = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_6_ABSTIMMUNG_ERGEBNISSE.sbf", 0);
	evt_StartGfxScript("cutscenes\\prozess\\prozess-abstimmen-3.esc", "");
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (str_dollar_C));
	io_AppendText((char*) (0x1528), richter->entity_index.u16);
	cut_WaitTicks(2);
	akkumulator = *(int*) (((char*) cutscene_Workspace.cut_ParticipantSlots + 0x94) + i * 0x35c);
	d3snd_QueueSoundIfAllowed(
		richter->entity_index.u16,
		bank_strafe,
		"_PROZESS_6_ABSTIMMUNG_ERGEBNISSE",
		cut_RandMod(3) + *(int*) (((char*) cutscene_Workspace.cut_ParticipantSlots + 0x94) + i * 0x35c) * 3,
		0x64
	);
	io_AppendText((char*) (akkumulator + 0x152c));
	cut_WaitTicks(2);
	evt_StartGfxScript("cutscenes\\prozess\\prozess-richter.esc", "1");
	evt_StartGfxScript("cutscenes\\prozess\\prozess-beisitzer1.esc", "1");
	evt_StartGfxScript("cutscenes\\prozess\\prozess-beisitzer2.esc", "1");
	if (msg.id[3] != -1) {
		int ereignis_x74;
		char* name_zeiger;

		ereignis_x74 = *(int*) (((char*) cutscene_Workspace.cut_ParticipantSlots + 0x3f0) + i * 0x35c);
		evt_StartGfxScript("cutscenes\\prozess\\prozess-abstimmen-1.esc", "");
		d2_SetForm(cut_DuelHudFormId, 0);
		name_zeiger = gm_LookupEntityRecordById(msg.id[3]);
		io_AppendText((char*) ("$N"));
		io_AppendText((char*) (0x1528), *(unsigned short*) name_zeiger);
		cut_WaitTicks(2);
		io_AppendText((char*) (ereignis_x74 + 0x152c));
		d3snd_QueueSoundIfAllowed(
			zeuge_a->entity_index.u16,
			bank_strafe,
			"_PROZESS_6_ABSTIMMUNG_ERGEBNISSE",
			cut_RandMod(3) + *(int*) (((char*) cutscene_Workspace.cut_ParticipantSlots + 0x3f0) + i * 0x35c) * 3,
			0x64
		);
		cut_WaitTicks(2);
		akkumulator += *(int*) (((char*) cutscene_Workspace.cut_ParticipantSlots + 0x3f0) + i * 0x35c);
		evt_StartGfxScript("cutscenes\\prozess\\prozess-beisitzer1.esc", "2");
	}
	if (msg.id[4] != -1) {
		int ereignis_x74;
		char* name_zeiger;

		ereignis_x74 = *(int*) (((char*) cutscene_Workspace.cut_ParticipantSlots + 0x74c) + i * 0x35c);
		evt_StartGfxScript("cutscenes\\prozess\\prozess-abstimmen-2.esc", "");
		d2_SetForm(cut_DuelHudFormId, 0);
		name_zeiger = gm_LookupEntityRecordById(msg.id[4]);
		io_AppendText((char*) ("$N"));
		io_AppendText((char*) (0x1528), *(unsigned short*) name_zeiger);
		cut_WaitTicks(2);
		io_AppendText((char*) (ereignis_x74 + 0x152c));
		d3snd_QueueSoundIfAllowed(
			zeuge_b->entity_index.u16,
			bank_strafe,
			"_PROZESS_6_ABSTIMMUNG_ERGEBNISSE",
			cut_RandMod(3) + *(int*) (((char*) cutscene_Workspace.cut_ParticipantSlots + 0x74c) + i * 0x35c) * 3,
			0x64
		);
		cut_WaitTicks(2);
		akkumulator += *(int*) (((char*) cutscene_Workspace.cut_ParticipantSlots + 0x74c) + i * 0x35c);
		evt_StartGfxScript("cutscenes\\prozess\\prozess-beisitzer2.esc", "2");
	}
	/* 0x4deb1c */
	cut_UnloadSampleBank((char*) (bank_strafe));
	cut_UnloadSampleBank((char*) (bank_h0));
	bank_h14 = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_8.sbf", 0);
	if ((unsigned int) akkumulator < 2) {
		/* 0x4deb4a: guilty verdict */
		bank_strafe = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_7_SCHULDIG.sbf", 0);
		bank_h0 = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_7_STRAFEN.sbf", 0);
		msg.state = 5;
		evt_StartGfxScript("cutscenes\\prozess\\prozess-abstimmen-3.esc", "");
		evt_StartGfxScript("cutscenes\\prozess\\prozess-richter-reden.esc", "");
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
		cut_RunTurnRound((unsigned char*) event, (int) &msg);
		{
			int cnt2;
			cnt2 = *(unsigned char*) (event + 0x30);
			i = 0;
			if (cnt2 > 0) {
				do {
					if (*(int*) (cutscene_Workspace.cut_ParticipantSlots + 0x10 + i * 0x35c) == msg.id[2]) {
						break;
					}
					i++;
				} while (i < cnt2);
			}
		}
		urteil = *(int*) (((char*) cutscene_Workspace.cut_ParticipantSlots + 0x94) + i * 0x35c);
		if ((unsigned int) urteil >= 4 && anklaeger->entity_state.c == 6 && angeklagter->f_166.c != 0) {
			gm_IncrementMissionActionCount((int) anklaeger, 0x13);
		}
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (str_dollar_C));
		io_AppendText((char*) (0x152f), angeklagter->entity_index.u16);
		io_AppendText((char*) (0x1530));
		d3snd_QueueSoundIfAllowed(
			richter->entity_index.u16,
			bank_strafe,
			"_PROZESS_7_SCHULDIG",
			((angeklagter->gender.c == 1) & 1),
			0x64
		);
		d3snd_QueueSoundIfAllowed(richter->entity_index.u16, bank_strafe, "_PROZESS_7_SCHULDIG", 2, 0xfa);
		cut_WaitTicks(3);
		gm_ValidateProzessCharge((char*) angeklagter, urteil);
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
		d2_SetForm(cut_DuelHudFormId, 0);
		cut_FormatProzessPunishment((int) angeklagter, urteil, datei_buf);
		io_AppendText((char*) ((int) datei_buf));
		if (angeklagter->f_166.c != 0) {
			if (urteil == 4 || urteil == 6 || urteil == 8) {
				int* p;

				p = (int*) gm_GetEntityTableEntry((char*) anklaeger);
				if (p != 0) {
					p[0x6c / 4] += 1;
				}
			}
		}
		d3snd_QueueSoundIfAllowed(richter->entity_index.u16, bank_h0, "_PROZESS_7_STRAFEN", urteil, 0x64);
		d3snd_QueueSoundIfAllowed(
			richter->entity_index.u16,
			bank_h14,
			"_PROZESS_8",
			((angeklagter->gender.c == 1) & 1),
			0xc8
		);
		spieler_slot = gm_LocalPlayerSlot;
		if (*(int*) (event + 0xc) ==
			*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + spieler_slot * 540)) {
			cut_ExecuteProzessPunishment((int) angeklagter, urteil, (int) richter, (int) zeuge_a, (int) zeuge_b);
		}
		io_AppendText((char*) (0x1531));
		spieler_slot = gm_LocalPlayerSlot;
		if (*(int*) (event + 0xc) ==
			*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + spieler_slot * 540)) {
			gebuehr_drittel = msg.pad[0] / 3;
			cm_RequestTransferCurrencyNoKill(
				richter->entity_id.s32,
				angeklagter->entity_id.s32,
				(signed char) gm_ActiveTownIndex,
				gebuehr_drittel
			);
			cm_RequestTransferCurrencyNoKill(
				zeuge_a->entity_id.s32,
				angeklagter->entity_id.s32,
				(signed char) gm_ActiveTownIndex,
				gebuehr_drittel
			);
			cm_RequestTransferCurrencyNoKill(
				zeuge_b->entity_id.s32,
				angeklagter->entity_id.s32,
				(signed char) gm_ActiveTownIndex,
				gebuehr_drittel
			);
		}
		cut_WaitTicks(6);
		io_AppendText((char*) (str_dollar_C));
		io_AppendText((char*) (0x1557), msg.pad[0], angeklagter->entity_index.u16);
		cut_WaitTicks(4);
	}
	else {
		/* 0x4dee4f: not guilty verdict */
		bank_strafe = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_7_NICHT_SCHULDIG.sbf", 0);
		d3snd_QueueSoundIfAllowed(
			richter->entity_index.u16,
			bank_strafe,
			"_PROZESS_7_NICHT_SCHULDIG",
			angeklagter->gender.c == 1,
			0x64
		);
		d3snd_QueueSoundIfAllowed(
			richter->entity_index.u16,
			bank_h14,
			"_PROZESS_8",
			2 + ((anklaeger->gender.c == 1) & 1),
			0xc8
		);
		evt_StartGfxScript("cutscenes\\prozess\\prozess-abstimmen-3.esc", "");
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (str_dollar_C));
		io_AppendText((char*) (0x152e), angeklagter->entity_index.u16);
		cut_WaitTicks(4);
		io_AppendText((char*) (str_dollar_C));
		io_AppendText((char*) (0x1557), msg.pad[0], anklaeger->entity_index.u16);
		cut_WaitTicks(4);
		spieler_slot = gm_LocalPlayerSlot;
		if (*(int*) (event + 0xc) ==
			*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + spieler_slot * 540)) {
			gebuehr_drittel = msg.pad[0] / 3;
			cm_RequestTransferCurrencyNoKill(
				richter->entity_id.s32,
				anklaeger->entity_id.s32,
				(signed char) gm_ActiveTownIndex,
				gebuehr_drittel
			);
			cm_RequestTransferCurrencyNoKill(
				zeuge_a->entity_id.s32,
				anklaeger->entity_id.s32,
				(signed char) gm_ActiveTownIndex,
				gebuehr_drittel
			);
			cm_RequestTransferCurrencyNoKill(
				zeuge_b->entity_id.s32,
				anklaeger->entity_id.s32,
				(signed char) gm_ActiveTownIndex,
				gebuehr_drittel
			);
		}
	}
	/* 0x4defad */
	spieler_slot = gm_LocalPlayerSlot;
	if (*(int*) (event + 0xc) == *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + spieler_slot * 540)) {
		if (msg.pad[6] != 0 && msg.f4c < 0.0f) {
			gm_ApplyEntityHealthDelta(angeklagter->entity_index.u16, msg.f4c);
		}
		if (gm_HasActiveSpecialObject((int) angeklagter, 0x22e) != 0) {
			cm_RequestCopyEntityData(angeklagter->entity_id.s32, richter->entity_id.s32, -0x1a, 1);
			cm_RequestCopyEntityData(anklaeger->entity_id.s32, richter->entity_id.s32, 0x1a, 1);
			cm_RequestCopyEntityData(angeklagter->entity_id.s32, zeuge_a->entity_id.s32, -0x1a, 1);
			cm_RequestCopyEntityData(anklaeger->entity_id.s32, zeuge_a->entity_id.s32, 0x1a, 1);
			cm_RequestCopyEntityData(angeklagter->entity_id.s32, zeuge_b->entity_id.s32, -0x1a, 1);
			cm_RequestCopyEntityData(anklaeger->entity_id.s32, zeuge_b->entity_id.s32, 0x1a, 1);
		}
	}
	/* 0x4df09b cleanup ladder */
	cut_FadeToBlack();
	skript_hnd = evt_StartGfxScript("cutscenes\\prozess\\prozess-ende.esc", "");
	cut_WaitForScript(skript_hnd);
	skript_hnd = evt_StartGfxScript("cutscenes\\prozess\\prozess-exit.esc", "");
	cut_WaitForScript(skript_hnd);
	if (athmo != 0) {
		msx_StopAmbientTrack((Chan_14cc460*) (athmo));
	}
	msx_RestoreMusicIfAllowed();
	d3snd_StopTrackedVoices();
	if (prozess_bank != 0) {
		cut_UnloadSampleBank((char*) (prozess_bank));
	}
	if (bank_h0 != 0) {
		cut_UnloadSampleBank((char*) (bank_h0));
	}
	if (bank_strafe != 0) {
		cut_UnloadSampleBank((char*) (bank_strafe));
	}
	if (bank_h14 != 0) {
		cut_UnloadSampleBank((char*) (bank_h14));
	}
	if (bank_gestehen != 0) {
		cut_UnloadSampleBank((char*) (bank_gestehen));
	}
	if (bank_methode != 0) {
		cut_UnloadSampleBank((char*) (bank_methode));
	}
	if (bank_weiter != 0) {
		cut_UnloadSampleBank((char*) (bank_weiter));
	}
	if (bank_folter1 != 0) {
		cut_UnloadSampleBank((char*) (bank_folter1));
	}
	if (bank_folter2 != 0) {
		cut_UnloadSampleBank((char*) (bank_folter2));
	}
	if (bank_unschuld != 0) {
		cut_UnloadSampleBank((char*) (bank_folter2));
	}

	return;
}

#if !defined(REBREW_GOLD)
void* cut_FindLowestIdFlaggedCutscene(void);
#endif

/* --- cut_PromptProzessChoice.c --- */

void gm_GenerateShuffledIndices(unsigned char, int*);
int gm_CalcProzessBasePenalty(char*);
void d2_SetElementEnabled(int, int);

/* Inferred name and source home; the native registry selects this two-argument callback. */
/* ADDRESS: GOLDTL 0x004df1b0 */
/* ADDRESS: GOLDDETL 0x004cbc80 */
/* ADDRESS: GOLDDE 0x004dd960 */
void cut_PromptProzessChoice(char* participant, int* action)
{
	/* Reference allocator order needs extra register candidates here. */
	register int _dummy_19 = 0;
	register int _dummy_20 = 0;
	int buttons[7];
	unsigned char rates[7] = {8, 10, 12, 15, 18, 21, 24};
	int available[3];
	int order[7];
	ENTITY_SLOT* own;
	ENTITY_SLOT* other;
	int dialog;
	int timer;
	int value;
	int base;
	int i;
	int choice;
	int text_id;

	*(int*) (participant + 0x94) = -1;
	memset(buttons, 0xff, sizeof(buttons));
	own = gm_LookupEntityRecordById(*(int*) (participant + 0x10));
	other = gm_LookupEntityRecordById(action[6]);
	switch (action[0]) {
	case 0:
		if (*(int*) (participant + 0x10) != action[6]) {
			return;
		}
		*(float*) (participant + 0x98) = other->f_24 + other->scale.f32;
		dialog = d2_LoadForm(0, 0, "cutscenes\\prozess");
		d2_CenterForm(dialog, 3);
		d2_SetForm(dialog, 0);
		io_AppendText((char*) (0x14bc), own->entity_index.u16);
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		*(int*) (participant + 0x94) = 0;
		timer = d2_AddWindowValueGauge((CUT_WIN_WIDTH - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
		d2_UpdateProgressBar(timer, 1500, 1);
		while (main_RunFrameLoop((int) cut_PromptProzessChoice, cut_EventLoopFlags)) {
			if (!d2_UpdateProgressBar(timer, 0, 0)) {
				d2_DialogCloseRequested = 1;
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				d2_DialogCloseRequested = 1;
				if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
					*(int*) (participant + 0x94) = 0;
				}
				else if (d2_MouseInputTables.d2_DialogButtonAction == CUT_OK_ACTION) {
					*(int*) (participant + 0x94) = 1;
				}
			}
		}
		d2_DestroyForm(dialog);
		return;
	case 1:
		if (*(int*) (participant + 0x10) != action[5]) {
			return;
		}
		dialog = d2_LoadForm(0, 0, "cutscenes\\prozess");
		d2_CenterForm(dialog, 3);
		d2_SetForm(dialog, 0);
		io_AppendText((char*) (0x14cb), own->entity_index.u16, other->entity_index.u16);
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		*(int*) (participant + 0x94) = 0;
		timer = d2_AddWindowValueGauge((CUT_WIN_WIDTH - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
		d2_UpdateProgressBar(timer, 1500, 1);
		while (main_RunFrameLoop((int) cut_PromptProzessChoice, cut_EventLoopFlags)) {
			if (!d2_UpdateProgressBar(timer, 0, 0)) {
				d2_DialogCloseRequested = 1;
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				d2_DialogCloseRequested = 1;
				if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
					*(int*) (participant + 0x94) = 0;
				}
				else if (d2_MouseInputTables.d2_DialogButtonAction == CUT_OK_ACTION) {
					*(int*) (participant + 0x94) = 1;
				}
			}
		}
		d2_DestroyForm(dialog);
		return;
	case 2:
		if (*(int*) (participant + 0x10) != action[5]) {
			return;
		}
		gm_GenerateShuffledIndices(7, order);
		value = (gm_CalcPersonWealth(own->entity_index.u16) + gm_CalcPersonWealth(other->entity_index.u16)) / 2000;
		dialog = d2_LoadForm(0, 0, "cutscenes\\folterwahl");
		d2_CenterForm(dialog, 3);
		d2_SetForm(dialog, 0);
		io_AppendText((char*) (0x14db), own->entity_index.u16);
		for (i = 0; i < 3; i++) {
			choice = order[i];
			buttons[i] = d2_GetWindowListItem(
				dialog,
				0,
				io_AppendText((char*) (0x14dc), choice * 2 + 0xb20, rates[choice] * value)
			);
		}
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		*(int*) (participant + 0x94) = order[cut_RandMod(3)];
		timer = d2_AddWindowValueGauge((CUT_WIN_WIDTH - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
		d2_UpdateProgressBar(timer, 1500, 1);
		while (main_RunFrameLoop((int) cut_PromptProzessChoice, cut_EventLoopFlags)) {
			if (!d2_UpdateProgressBar(timer, 0, 0)) {
				d2_DialogCloseRequested = 1;
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				for (i = 0; i < 3; i++) {
					if (d2_CurrentElementId == buttons[i]) {
						*(int*) (participant + 0x94) = order[i];
						d2_DialogCloseRequested = 1;
						break;
					}
				}
			}
		}
		d2_DestroyForm(dialog);
		return;
	case 3:
		if (*(int*) (participant + 0x10) != action[10]) {
			return;
		}
		dialog = d2_LoadForm(0, 0, "cutscenes\\folterwahl");
		d2_CenterForm(dialog, 3);
		d2_SetForm(dialog, 0);
		io_AppendText((char*) (0x14e3), own->entity_index.u16, other->entity_index.u16, other->entity_index.u16);
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		*(int*) (participant + 0x94) = 0;
		timer = d2_AddWindowValueGauge((CUT_WIN_WIDTH - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
		d2_UpdateProgressBar(timer, 1500, 1);
		while (main_RunFrameLoop((int) cut_PromptProzessChoice, cut_EventLoopFlags)) {
			if (!d2_UpdateProgressBar(timer, 0, 0)) {
				d2_DialogCloseRequested = 1;
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				d2_DialogCloseRequested = 1;
				if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
					*(int*) (participant + 0x94) = 0;
				}
				else if (d2_MouseInputTables.d2_DialogButtonAction == CUT_OK_ACTION) {
					*(int*) (participant + 0x94) = 1;
					cm_RequestCopyEntityData(own->entity_id.s32, other->entity_id.s32, 0x23, 1);
				}
			}
		}
		d2_DestroyForm(dialog);
		return;
	case 6:
		if (*(int*) (participant + 0x10) != action[6]) {
			return;
		}
		dialog = d2_LoadForm(0, 0, "cutscenes\\prozess");
		d2_CenterForm(dialog, 3);
		d2_SetForm(dialog, 0);
		io_AppendText((char*) (0x1512), own->entity_index.u16);
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		*(int*) (participant + 0x94) = 0;
		timer = d2_AddWindowValueGauge((CUT_WIN_WIDTH - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
		d2_UpdateProgressBar(timer, 1500, 1);
		while (main_RunFrameLoop((int) cut_PromptProzessChoice, cut_EventLoopFlags)) {
			if (!d2_UpdateProgressBar(timer, 0, 0)) {
				d2_DialogCloseRequested = 1;
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				d2_DialogCloseRequested = 1;
				if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
					*(int*) (participant + 0x94) = 1;
				}
				else if (d2_MouseInputTables.d2_DialogButtonAction == CUT_OK_ACTION) {
					*(int*) (participant + 0x94) = 0;
				}
			}
		}
		d2_DestroyForm(dialog);
		return;
	case 4:
		value = *(int*) (participant + 0x10);
		if (value != action[7] && value != action[8] && value != action[9]) {
			return;
		}
		dialog = d2_LoadForm(0, 0, "cutscenes\\prozess");
		d2_CenterForm(dialog, 3);
		d2_SetForm(dialog, 0);
		io_AppendText((char*) (0x1529), own->entity_index.u16);
		io_AppendText((char*) (0x152a));
		io_AppendText((char*) (0x152b));
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		*(int*) (participant + 0x94) = 1;
		timer = d2_AddWindowValueGauge((CUT_WIN_WIDTH - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
		d2_UpdateProgressBar(timer, 1500, 1);
		while (main_RunFrameLoop((int) cut_PromptProzessChoice, cut_EventLoopFlags)) {
			if (!d2_UpdateProgressBar(timer, 0, 0)) {
				d2_DialogCloseRequested = 1;
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				d2_DialogCloseRequested = 1;
				if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
					*(int*) (participant + 0x94) = 1;
				}
				else if (d2_MouseInputTables.d2_DialogButtonAction == CUT_OK_ACTION) {
					*(int*) (participant + 0x94) = 0;
				}
			}
		}
		d2_DestroyForm(dialog);
		return;
	case 5:
		if (*(int*) (participant + 0x10) != action[7]) {
			return;
		}
		available[0] = -1;
		available[1] = -1;
		available[2] = -1;
		base = gm_CalcProzessBasePenalty((char*) action);
		dialog = d2_LoadForm(0, 0, "cutscenes\\prozess");
		d2_CenterForm(dialog, 3);
		d2_SetForm(dialog, 0);
		io_AppendText((char*) (0x1532), own->entity_index.u16);
		i = 0;
		text_id = base * 3 + 0x1534;
		do {
			choice = d2_GetWindowListItem(dialog, 0, io_AppendText((char*) (0x1533), text_id));
			available[i] = choice;
			if (gm_ValidateProzessCharge((char*) other, i + base)) {
				d2_SetElementEnabled(choice, 0);
			}
			i++;
			text_id += 3;
		} while (i < 3);
		if (available[1] != -1) {
			*(int*) (participant + 0x94) = base + 1;
		}
		else if (cut_RandMod(2)) {
			*(int*) (participant + 0x94) = base + 2;
		}
		else {
			*(int*) (participant + 0x94) = base;
		}
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		timer = d2_AddWindowValueGauge((CUT_WIN_WIDTH - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
		d2_UpdateProgressBar(timer, 1500, 1);
		while (main_RunFrameLoop((int) cut_PromptProzessChoice, cut_EventLoopFlags)) {
			if (!d2_UpdateProgressBar(timer, 0, 0)) {
				d2_DialogCloseRequested = 1;
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				d2_DialogCloseRequested = 1;
				if (d2_CurrentElementId == available[0]) {
					*(int*) (participant + 0x94) = base;
				}
				else if (d2_CurrentElementId == available[1]) {
					*(int*) (participant + 0x94) = base + 1;
				}
				else if (d2_CurrentElementId == available[2]) {
					*(int*) (participant + 0x94) = base + 2;
				}
			}
		}
		d2_DestroyForm(dialog);
		return;
	}
}

/* --- cut_HandleProzessEvent.c --- */

int ai_ShouldConfessTrialTorture(int*);
int ai_SelectRandomTorture(int*);
int ai_ShouldSpareTrialTorture(int*);
int ai_ChooseProzessSentence(char*, int*);

/* ADDRESS: GOLDTL 0x004dfba0 */
/* ADDRESS: GOLD 0x004de340 */
/* ADDRESS: GOLDDETL 0x004cc670 */
/* ADDRESS: GOLDDE 0x004de340 */
void cut_HandleProzessEvent(char* context, int* ev)
{
	char* e;

	*(int*) (context + 0x94) = -1;
	switch (ev[0]) {
	case 0:
		if (*(int*) (context + 0x10) == ev[6]) {
			e = gm_LookupEntityRecordById(ev[6]);
			*(float*) (context + 0x98) = ((ENTITY_SLOT*) e)->f_24 + ((ENTITY_SLOT*) e)->scale.f32;
			*(int*) (context + 0x94) = ai_ShouldConfessTrialTorture(ev);
		}
		break;
	case 1:
		if (*(int*) (context + 0x10) == ev[5]) {
			*(int*) (context + 0x94) = IsRandomSecondChoice(ev);
		}
		break;
	case 2:
		if (*(int*) (context + 0x10) == ev[5]) {
			*(int*) (context + 0x94) = ai_SelectRandomTorture(ev);
		}
		break;
	case 3:
		if (*(int*) (context + 0x10) == ev[10]) {
			*(int*) (context + 0x94) = ai_ShouldSpareTrialTorture(ev);
			if (*(int*) (context + 0x94) == 1) {
				cm_RequestCopyEntityData(*(int*) (context + 0x10), ev[6], 0x23, 1);
			}
		}
		break;
	case 6:
		if (*(int*) (context + 0x10) == ev[6]) {
			*(int*) (context + 0x94) = gm_RandomMod(2);
		}
		break;
	case 4:
		if (*(int*) (context + 0x10) == ev[7] || *(int*) (context + 0x10) == ev[8] ||
			*(int*) (context + 0x10) == ev[9]) {
			e = gm_LookupEntityRecordById(((int*) cut_ActivePlayerEntity)[1]);
			*(int*) (context + 0x94) = ai_ShouldAcquitTrial((unsigned short*) e, (char*) ev);
		}
		break;
	case 5:
		if (*(int*) (context + 0x10) == ev[7]) {
			e = gm_LookupEntityRecordById(ev[7]);
			*(int*) (context + 0x94) = ai_ChooseProzessSentence(e, ev);
		}
		break;
	}
}

#if defined(REBREW_GOLD)
void d2_ClearSurface();
#endif
/* --- d3_SpawnBlutlacheEffect.c --- */

int d3_CreateSceneModelObject(int a, char* pos, float* rot, char* name);
int d3_ApplyObjectAnimation(int h, char* name, int k);

/* ADDRESS: GOLD 0x004de4b0 */
/* ADDRESS: GOLDTL 0x004dfd10 */
/* ADDRESS: GOLDDETL 0x004cc7e0 */
/* ADDRESS: GOLDDE 0x004de4b0 */
int d3_SpawnBlutlacheEffect(char* e)
{
	float rot[3];
	int h;

	rot[0] = 0.0f;
	rot[1] = 0.0f;
	rot[2] = 0.0f;
	rot[1] = ((unsigned int (*)(int)) cut_RandMod)(0x168) * 3.1415927f * 0.005555555555555556;
	h = d3_CreateSceneModelObject(0, *(char**) (*(char**) (e + 0x14) + 0x34) + 0x4c, rot, "ub_Blutlache");
	return d3_ApplyObjectAnimation(h, "sonstiges\\ub_Blutlache.baf", 0x12);
}

/* --- cut_TriggerUnitCollapse.c --- */
#if !defined(REBREW_GOLD)

typedef struct {
	char c[0x19];
} blk19;
/* SIZE 0x19 */

int cut_TriggerUnitCollapse(char* e)
{
	char* o;

	if (gm_GetEntityHealthRatio(e) < 0.1) {
		((void (*)(char*, int, float, float, float, float))
			 d3_SpawnBlutEffect)(*(char**) (*(char**) (e + 0x184) + 0x34), 0x40, 0.25f, 0.1f, 0.14f, 55.0f);
		ch_CancelActionQueue(*(char**) (e + 0x184));
		o = ch_CreateQueuedAction(*(char**) (e + 0x184), d3_SpawnBlutlacheEffect, 0x12, 0x36, 1);
		*(blk19*) (o + 0xf0) = *(blk19*) "bewegung/zu_boden_sinken";
		(*(D3_OBJECT_VIEW_TL**) (*(char**) (e + 0x184) + 0x34))->scene_kind = 0;
		cut_DuelFinishedFlag = 1;
		return 1;
	}
	return 0;
}
#endif

/* --- gm_CheckDuelKnockout.c --- */
#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view.h"
typedef D3_OBJECT_VIEW_GOLD COMBAT_OBJECT_VIEW;
#else
#include "Develop/Units/d3/d3_object_view.h"
typedef D3_OBJECT_VIEW_TL COMBAT_OBJECT_VIEW;
#endif

#if defined(REBREW_GOLD)
typedef struct {
	char c[0x19];
} blk19;
/* SIZE 0x19 */
#endif

/* ADDRESS: GOLDDETL 0x004cc860 */
/* ADDRESS: GOLDDE 0x004de530 */
int gm_CheckDuelKnockout(char* e)
{
	char* o;

	if (gm_GetEntityHealthRatio(e) < 0.2) {
		((void (*)(char*, int, float, float, float, float))
			 d3_SpawnBlutEffect)(*(char**) (*(char**) (e + 0x184) + 0x34), 0x40, 0.25f, 0.1f, 0.14f, 55.0f);
		ch_CancelActionQueue(*(char**) (e + 0x184));
		o = ch_CreateQueuedAction(*(char**) (e + 0x184), d3_SpawnBlutlacheEffect, 0x12, 0x36, 1);
		*(blk19*) (o + 0xf0) = *(blk19*) "bewegung/zu_boden_sinken";
		(*(COMBAT_OBJECT_VIEW**) (*(char**) (e + 0x184) + 0x34))->scene_kind = 0;
		cut_DuelFinishedFlag = 1;
		return 1;
	}
	return 0;
}

/* --- cut_InitShufflePool.c --- */

/* Fills the shuffle table with count shuffled indices and restarts the cycle. */
/* ADDRESS: GOLDTL 0x004dfef0 */
/* ADDRESS: GOLDDETL 0x004cc910 */
/* ADDRESS: GOLD 0x004de5e0 */
/* ADDRESS: GOLDDE 0x004de5e0 */
void cut_InitShufflePool(int count)
{
	gm_GenerateShuffledIndices(count, cutscene_Workspace.gm_ShuffledIndices);
	*(int*) cut_ShufflePoolLimit = count;
	cut_ShufflePoolPos = 0;
}

/* --- gm_NextCyclicShuffledIndex.c --- */
/* Returns the entry at the pool position modulo a and advances the position. */

/* ADDRESS: GOLDTL 0x004dff20 */
/* ADDRESS: GOLDDETL 0x004cc940 */
/* ADDRESS: GOLDDE 0x004de610 */
int gm_NextCyclicShuffledIndex(int a)
{
	int out;

	out = cutscene_Workspace.gm_ShuffledIndices[cut_ShufflePoolPos % (*(int*) cut_ShufflePoolLimit)] % a;
	cut_ShufflePoolPos++;
	return out;
}

/* --- cut_ResolveDuelShot.c --- */

int cut_RandMod(int);
void sb_PlayVoice(char*, char*, int, int, int, int, int);

int ch_QueuePlayAnimation(char*, char*, int);
int d3snd_PlaySoundEffect(int, int, char*, int);
void d3_ScheduleActionTimer(char*, int, int);

/* Resolves the shot of a duel action: the challenger's skill decides whether
 * the bullet hits, the victim takes damage and the matching gesture and log
 * message are played. */
/* ADDRESS: GOLDTL 0x004dff50 */
/* ADDRESS: GOLD 0x004de640 */
/* ADDRESS: GOLDDETL 0x004cc970 */
/* ADDRESS: GOLDDE 0x004de640 */
void cut_ResolveDuelShot(char* task)
{
	char* e;
	char* foe;
	float a;
	int n;
	int hit;

	d2_SetForm(cut_DuelHudFormId, 0);
	e = *(char**) (task + 0x180);
	foe = *(char**) (task + 0x17c);
	a = gm_GetEntitySkill(e, 3);
	gm_GetEntitySkill(foe, 3);
	a = a * 0.8;
	if (gm_HasActiveSpecialObject((int) e, 0x16f) != 0) {
		a = a * 1.5;
	}
	if ((e == cutscene_Workspace.cut_DuelFighterB && cut_DuelAccuracyBoostB) ||
		(e == cutscene_Workspace.cut_DuelFighterA && cut_DuelAccuracyBoostA)) {
		a = a * 0.66;
	}
	hit = cut_RandFloat() < a;
	if (hit) {
		if ((e == cutscene_Workspace.cut_DuelFighterB && cut_DuelDamageReductionB) ||
			(e == cutscene_Workspace.cut_DuelFighterA && cut_DuelDamageReductionA)) {
			n = cut_RandMod(0xf) + 5;
		}
		else {
			n = cut_RandMod(0x1e) + 0xf;
		}
		if (gm_HasActiveSpecialObject((int) foe, 0x2b5) != 0) {
			n = ((float) n * 0.75f);
		}
		if (foe == cutscene_Workspace.cut_DuelFighterB) {
			cut_DuelHitPointsDeltaB = cut_DuelHitPointsDeltaB + n;
		}
		else {
			cut_DuelHitPointsDeltaA = cut_DuelHitPointsDeltaA + n;
		}
		{
			double d = *(float*) (foe + 0x1c) * 0.01;
			d3_ScheduleActionTimer(foe, (int) (d * n), 0);
		}
	}
	else {
		n = 0;
	}

	sb_PlayVoice(0, "Schuss", 1, 0x3f, 0x7f, 0, 0);
	if (((int (*)(char*, int)) gm_CheckDuelKnockout)(foe, n) == 0) {
		if (hit) {
			((void (*)(char*, int, float, float, float, float))
				 d3_SpawnBlutEffect)(*(char**) (*(char**) (foe + 0x184) + 0x34), 0x40, 0.25f, 0.1f, 0.14f, 55.0f);
			if (*(int*) (*(char**) (foe + 0x184) + 0x128) == 0) {
				ch_QueuePlayAnimation(*(char**) (foe + 0x184), "kampf/taumeln", 1);
			}
			d2_SetForm(cut_DuelHudFormId, 0);
			task = (char*) gm_NextCyclicShuffledIndex(6);
			io_AppendText((char*) ((int) task + 0x1102), *(unsigned short*) foe);
			d3snd_PlaySoundEffect(*(unsigned short*) foe, 0, "_DUELL_INTRO_C2_AUSWAHL_SCHIESSEN_TREFFER", (int) task);
			{
				float x;
				float y;

				{
					float foeStat = *(float*) (foe + 0x1c);
					y = foeStat * n * 0.01;
				}
				x = (float) *(int*) (foe + 0x24) - y;
				*(int*) (foe + 0x24) = x;
				gm_ApplyEntityHealthDelta(*(unsigned short*) foe, -y);
			}
		}
		else {
			if (*(int*) (*(char**) (foe + 0x184) + 0x128) == 0) {
				ch_QueuePlayAnimation(*(char**) (foe + 0x184), "kampf/stich_ausweichen", 1);
			}
			task = (char*) gm_NextCyclicShuffledIndex(9);
			io_AppendText((char*) ((int) task + 0x1109), *(unsigned short*) foe);
			d3snd_PlaySoundEffect(*(unsigned short*) foe, 0, "_DUELL_INTRO_C2_AUSWAHL_SCHIESSEN_DANEBEN", (int) task);
		}
	}
	else {
		cut_DuelFinishedFlag = 1;
	}
}

/* --- cut_PlayDuelIntroMove.c --- */
typedef struct {
	char c[0x18];
} DuelActionAnim;
/* SIZE 0x18 */

void cut_ResolveDuelShot(char* task);

/* Duel intro: plays the challenger's opening move chosen by the duel kind. */
/* ADDRESS: GOLD 0x004de900 */
/* ADDRESS: GOLDTL 0x004e0210 */
/* ADDRESS: GOLDDETL 0x004ccc30 */
/* ADDRESS: GOLDDE 0x004de900 */
void cut_RunDuelTurn(char* e, char* foe)
{
	unsigned char* d;
	int t;
	CH_ACTION_RECORD* o;
	float a;
	float b;

	if (cut_DuelFinishedFlag == 0) {
		d = (unsigned char*) gm_FindPlayerById(*(int*) (e + 4));
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (str_dollar_C));
		switch (d[0x94]) {
		case 4:
			d2_SetForm(cut_DuelHudFormId, 0);
			t = gm_NextCyclicShuffledIndex(7);
			io_AppendText((char*) (t + 0x10fa), *(unsigned short*) e);
			d3snd_PlaySoundEffect(*(unsigned short*) e, 0, "_DUELL_INTRO_C2_AUSWAHL_SCHIESSEN", t);
			cut_WaitTicks(2);
			io_AppendText((char*) ((int) "$N"));
			o = (CH_ACTION_RECORD*)
				ch_CreateQueuedAction(*(char**) (e + 0x184), (void*) cut_ResolveDuelShot, 6, 0x2e, 1);
			o->f_17c.p = foe;
			o->f_180.p = e;
			strcpy((char*) o + 0xf0, "kampf/schiessen_pistole");
			break;
		case 3:
			d2_SetForm(cut_DuelHudFormId, 0);
			a = gm_GetEntitySkill(e, 2);
			if (cut_RandFloat() < a) {
				if (e[2] == 6 || e[2] == 7) {
					io_AppendText((char*) (0x10f6), *(unsigned short*) e);
				}
				else {
					io_AppendText((char*) (0x10f7), *(unsigned short*) e);
				}
				if (e == cutscene_Workspace.cut_DuelFighterB) {
					cut_DuelDamageReductionA = 1;
				}
				else {
					cut_DuelDamageReductionB = 1;
				}
			}
			else {
				if (e[2] == 6 || e[2] == 7) {
					io_AppendText((char*) (0x10f8), *(unsigned short*) e);
				}
				else {
					io_AppendText((char*) (0x10f9), *(unsigned short*) e);
				}
			}
			io_AppendText((char*) ((int) "$N"));
			break;
		case 2:
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText((char*) (0x10e8), *(unsigned short*) e);
			t = gm_NextCyclicShuffledIndex(8);
			io_AppendText((char*) (t + 0x10e9));
			d3snd_PlaySoundEffect(*(unsigned short*) e, 0, "_DUELL_INTRO_C2_AUSWAHL_LAESTERN", t);
			io_AppendText((char*) ((int) "$N"));
			ch_QueuePlayAnimation(*(char**) (e + 0x184), "gestik/abfaellig", 1);
			cut_WaitTicks(2);
			a = gm_GetEntitySkill(e, 4);
			b = gm_GetEntitySkill(foe, 4);
			a += cut_RandFloat();
			if (cut_RandFloat() + b < a) {
				d2_SetForm(cut_DuelHudFormId, 0);
				if (foe[2] == 6 || foe[2] == 7) {
					io_AppendText((char*) (0x10f2), *(unsigned short*) foe);
				}
				else {
					io_AppendText((char*) (0x10f3), *(unsigned short*) foe);
				}
				if (e == cutscene_Workspace.cut_DuelFighterB) {
					cut_DuelAccuracyBoostA = 1;
				}
				else {
					cut_DuelAccuracyBoostB = 1;
				}
			}
			else {
				d2_SetForm(cut_DuelHudFormId, 0);
				if (foe[2] == 6 || foe[2] == 7) {
					io_AppendText((char*) (0x10f4), *(unsigned short*) foe);
				}
				else {
					io_AppendText((char*) (0x10f5), *(unsigned short*) foe);
				}
			}
			io_AppendText((char*) ((int) "$N"));
			break;
		}
		cut_WaitTicks(4);
	}
}

/* --- cut_HandleDuellOfficeLoss.c --- */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"

int amt_SendOfficeCommand(
	unsigned char id,
	unsigned char* owner_entity,
	unsigned char* setter_entity,
	int office_status,
	int validation_mode
);

/* ADDRESS: GOLD 0x004debe0 */
/* ADDRESS: GOLDDE 0x004debe0 */
/* ADDRESS: GOLDDETL 0x004ccf10 */
void cut_HandleDuellOfficeLoss(char* duel)
{
	int office_slot[6];
	int office_role[6];
	char announcement[0x400];
	char* first_entity;
	char* second_entity;
	char* losing_entity;
	char* recipient_kind;
	int gender_text_id;

	first_entity = gm_LookupEntityRecordById(*(int*) (duel + 0x34));
	second_entity = gm_LookupEntityRecordById(*(int*) (duel + 0x38));
	if (first_entity != 0 && second_entity != 0) {
		losing_entity = second_entity;
		if (!(gm_GetEntitySkill(first_entity, 3) > gm_GetEntitySkill(second_entity, 3))) {
			losing_entity = first_entity;
		}
		if (((ENTITY_SLOT*) losing_entity)->f_166.u8 != 0) {
			if (srv_GetEntityOfficeSlot((unsigned char*) losing_entity, office_role, office_slot) != 0) {
#if defined(REBREW_GOLD)
				if (*(int*) (duel + 0xc) == *(int*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 4 +
													 gm_LocalPlayerSlot * (int) sizeof(ENTITY_SLOT))) {
					amt_SendOfficeCommand((unsigned char) office_slot[0], 0, 0, 4, 0xff);
					recipient_kind = (char*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 2);
#else
				if (*(int*) (duel + 0xc) ==
					((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id.s32) {
					amt_SendOfficeCommand((unsigned char) office_slot[0], 0, 0, 4, 0xff);
					recipient_kind = ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 2;
#endif
					do {
						if (*recipient_kind == 6 || *recipient_kind == 7) {
							if (((ENTITY_SLOT*) losing_entity)->gender.u8 != 0) {
								gender_text_id = 0x10c9;
							}
							else {
								gender_text_id = 0x10c8;
							}
							io_FormatTextBuffer(
								announcement,
								0x10c7,
								((ENTITY_SLOT*) losing_entity)->entity_index.u16,
								gender_text_id
							);
							he_PostEntityMessage(
								((ENTITY_SLOT*) (recipient_kind - 2))->entity_id.s32,
								-1,
								announcement,
								0,
								0x5fe,
								""
							);
						}
						recipient_kind += sizeof(ENTITY_SLOT);
					} while ((int) recipient_kind <
							 (int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 768 * (int) sizeof(ENTITY_SLOT) + 2);
				}
			}
		}
	}
}

/* --- cut_MainDuell.c --- */
/* cut_MainDuell: duel cutscene driver. Creates the two duelant entities from
   the 0x21c-byte entity snapshots, builds the intro dialog pages and scores the
   duel. */
typedef struct {
	int id;  /* +0x000  entity id (low word used) */
	int idx; /* +0x004  lookup key for gm_FindPlayerById */
	char pad8[0x1c];
	int acc; /* +0x024  accumulated duel score */
	char pad28[0x15c];
	int entity; /* +0x184  created entity object */
	char pad188[0x94];
} Snap; /* 0x21c */

typedef struct {
	int v[6];
} Chunk24;

extern int cut_SkipMode;

int sb_LoadLocalizedSampleBank(char* name, int x);
int cut_PlayEventScript(const char* name);
int ch_SpawnEntityCharacter(char* entity, int sceneCtx, int* posPtr, int* rotPtr, int parentObj, int* dummyName);

int d3snd_PlaySoundEffectIfAllowed(int a, int b, char* c, int d);

char* ch_CreateAction(char* e, int kind, int p);

int cut_RandMod(int n);

void evt_StopScriptIfActive(int a);
void ReportMessage(char* msg);

/* ADDRESS: GOLDTL 0x004e0620 */
/* ADDRESS: GOLDDETL 0x004cd040 */
/* ADDRESS: GOLDDE 0x004ded10 */
void cut_MainDuell(char* event_slot)
{
	int keepB;
	int bank;
	char* loser;
	int event;
	int keepA;
	int snd;
	int sel0;
	char scene[6][0x20] = {{"duell.ed3"}, {"duell.ed3"}, {"duell.ed3"}, {"duell.ed3"}, {"duell.ed3"}, {"duell.ed3"}};
	int outS[6];
	Snap sA;
	Snap sB;
	int outR[6];
	char buf1[0xc8];
	char buf2[0x400];
	int sel;
	int lvl;
	int i;
	int j;
	int n;
	int t;
	char* e1;
	char* e2;
	char* p;
	char* e;
	char* q;

	keepA = 0;
	keepB = 0;
	sel0 = gm_RandomMod(3) - 5;
	loser = 0;
	e1 = gm_LookupEntityRecordById(*(int*) (event_slot + 0x34));
	e2 = gm_LookupEntityRecordById(*(int*) (event_slot + 0x38));
	if (e1 == 0 || e2 == 0) {
		goto fail;
	}
	if (cut_SkipMode != 0) {
		cut_HandleDuellOfficeLoss(event_slot);
		return;
	}
	cut_ResetEventSlots((int*) event_slot);
	lvl = (signed char) event_slot[0x7c];
	cut_StartSceneCutscene(scene[lvl]);
	cut_InitShufflePool(0xa);
	d3_UpdateSeasonTextures();
	sel = gm_GetSeason((int*) &gm_ClockTimestampNow);
	if (sel == 3) {
		sel = 0;
	}
	else if (sel == 0 || sel == 2) {
		sel = 1;
	}
	else if (sel == 1) {
		sel = 2;
	}
	d3_BlendSceneLightingPreset(sel, 0.0f, 1.0f, 1);
	d3_InterpolateSceneFog(0, 1, 0.0f);
	d3_ResetActionTimers();
	if (sel == 0) {
		msx_StartMusicIfAllowed("cd2\\satisfaktion.mp3");
	}
	else if (sel == 1) {
		msx_StartMusicIfAllowed("cd2\\DerSeuchenzug.mp3");
	}
	else {
		msx_StartMusicIfAllowed("cd2\\AmKuehlenGrabe.mp3");
	}

	snd = (int) sb_LoadSampleBank("duell_sfx.sbf", 0);
	bank = sb_LoadLocalizedSampleBank("duell.sbf", 0);
	event = cut_PlayEventScript("cutscenes\\duell\\enter_DUELL.esc");

	e1 = gm_LookupEntityRecordById(*(int*) (event_slot + 0x34));
	e2 = gm_LookupEntityRecordById(*(int*) (event_slot + 0x38));
	sB = *(Snap*) e1;
	sA = *(Snap*) e2;
	cutscene_Workspace.cut_DuelFighterB = (char*) &sB;
	cutscene_Workspace.cut_DuelFighterA = (char*) &sA;
	cut_DuelHitPointsDeltaB = 0;
	cut_DuelHitPointsDeltaA = 0;
	ch_SpawnEntityCharacter((char*) &sB, d3_CurrentContextIndex, 0, 0, 0, (int*) "dummy_DUELLANT_A_ENTRY");
	ch_SpawnEntityCharacter((char*) &sA, d3_CurrentContextIndex, 0, 0, 0, (int*) "dummy_DUELLANT_B_ENTRY");
	if (sB.entity != 0 && sA.entity != 0) {
		ch_SetBodyAttachment((char*) sB.entity, 2, "ob_PISTOLE");
		*(unsigned char*) (sB.entity + 0x240) = 4;
		ch_SetBodyAttachment((char*) sA.entity, 2, "ob_PISTOLE");
		*(unsigned char*) (sA.entity + 0x240) = 4;

		i = 0;
		do {
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText(str_dollar_C);
			io_AppendText((char*) (lvl * 3 + 0x10cb + i));
			sprintf(buf1, "_DUELL_INTRO_NEU_0%d", i);
			p = (char*) d3snd_PlaySoundEffectIfAllowed(-7, 0, buf1, -1);
			while (p != 0 && sb_CheckVoicePlaying((int) p) != 0) {
				cut_WaitTicks(2);
			}
			i++;
		} while (i < 3);

		ch_QueueWalkToDummy((char*) sB.entity, d3_FindSceneObject(0, 0x100, 0, "dummy_DUELL_START_A"));
		ch_CreateAction((char*) sB.entity, 0x35, (int) d3_FindSceneObject(0, 0x100, 0, "dummy_DUELL_SCHUSS_A"));
		ch_QueueWalkToDummy((char*) sA.entity, d3_FindSceneObject(0, 0x100, 0, "dummy_DUELL_START_B"));
		ch_CreateAction((char*) sA.entity, 0x35, (int) d3_FindSceneObject(0, 0x100, 0, "dummy_DUELL_SCHUSS_B"));

		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) (0x10dd));
		cut_WaitTicks(4);
		io_AppendText(str_dollar_C);
		d3snd_PlaySoundEffect(-7, 0, "_DUELL_INTRO_BEGRUESSUNG_RUECKEN", -1);

		cut_RunTurnRound((unsigned char*) event_slot, 0);
		e = (char*) gm_FindPlayerById(sB.idx);
		if (*(unsigned char*) (e + 0x94) == 1) {
			p = d3_FindSceneObject(0, 0x100, 0, "dummy_DUELL_BETRUG_A");
		}
		else {
			p = d3_FindSceneObject(0, 0x100, 0, "dummy_DUELL_SCHUSS_A");
		}
		ch_QueueWalkToDummy((char*) sB.entity, p);
		ch_CreateAction((char*) sB.entity, 0x35, *(int*) (sA.entity + 0x34));
		if (*(unsigned char*) (e + 0x94) == 1) {
			t = gm_NextCyclicShuffledIndex(6);
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText((char*) (t + 0x10df));
			io_AppendText("$A");
			d3snd_PlaySoundEffect(sel0, bank, "_DUELL_INTRO_C2_SEKUNDANTEN", t);
			p = ch_CreateQueuedAction((char*) sB.entity, (void*) cut_ResolveDuelShot, 6, 0x2e, 1);
			*(int*) (p + 0x17c) = (int) &sA;
			*(int*) (p + 0x180) = (int) &sB;
			*(Chunk24*) (p + 0xf0) = *(Chunk24*) "kampf/schiessen_pistole";
			keepA = 1;
		}

		e = (char*) gm_FindPlayerById(sA.idx);
		if (*(unsigned char*) (e + 0x94) == 1) {
			p = d3_FindSceneObject(0, 0x100, 0, "dummy_DUELL_BETRUG_B");
		}
		else {
			p = d3_FindSceneObject(0, 0x100, 0, "dummy_DUELL_SCHUSS_B");
		}
		ch_QueueWalkToDummy((char*) sA.entity, p);
		ch_CreateAction((char*) sA.entity, 0x35, *(int*) (sB.entity + 0x34));
		if (*(unsigned char*) (e + 0x94) == 1) {
			t = gm_NextCyclicShuffledIndex(6);
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText((char*) (t + 0x10df));
			d3snd_PlaySoundEffect(sel0, bank, "_DUELL_INTRO_C2_SEKUNDANTEN", t);
			p = ch_CreateQueuedAction((char*) sA.entity, (void*) cut_ResolveDuelShot, 6, 0x2e, 1);
			*(int*) (p + 0x17c) = (int) &sB;
			*(int*) (p + 0x180) = (int) &sA;
			*(Chunk24*) (p + 0xf0) = *(Chunk24*) "kampf/schiessen_pistole";
			keepB = 1;
		}

		cut_WaitTicks(6);
		j = 0;
		cut_DuelFinishedFlag = 0;
		while (j < 3) {
			if (cut_DuelFinishedFlag != 0) {
				break;
			}
			cut_RunTurnRound((unsigned char*) event_slot, (int) event_slot);
			e = (char*) gm_FindPlayerById(sA.idx);
			cut_DuelAccuracyBoostA = 0;
			cut_DuelAccuracyBoostB = 0;
			cut_DuelDamageReductionA = 0;
			cut_DuelDamageReductionB = 0;
			if (*(unsigned char*) (e + 0x94) == 2 || *(unsigned char*) (e + 0x94) == 3) {
				((void (*)(char*, char*, char*)) cut_RunDuelTurn)((char*) &sA, (char*) &sB, "B");
				((void (*)(char*, char*, char*)) cut_RunDuelTurn)((char*) &sB, (char*) &sA, "A");
			}
			else {
				((void (*)(char*, char*, char*)) cut_RunDuelTurn)((char*) &sB, (char*) &sA, "A");
				((void (*)(char*, char*, char*)) cut_RunDuelTurn)((char*) &sA, (char*) &sB, "B");
			}
			if ((cut_DuelAccuracyBoostA != 0 || cut_DuelDamageReductionA != 0) &&
				(cut_DuelAccuracyBoostB != 0 || cut_DuelDamageReductionB != 0)) {
				t = cut_RandMod(9);
				d2_SetForm(cut_DuelHudFormId, 0);
				io_AppendText((char*) (t + 0x1113));
				d3snd_PlaySoundEffect(-5, 0, "_DUELL_INTRO_C2_DOKTOR", t);
				cut_WaitTicks(5);
			}
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText(str_dollar_C);
			j++;
		}
		if (cut_DuelFinishedFlag != 0) {
			if (gm_GetEntityHealthRatio((char*) &sB) > gm_GetEntityHealthRatio((char*) &sA)) {
				loser = (char*) &sA;
			}
			else {
				loser = (char*) &sB;
			}
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText(str_dollar_C);
			n = *(unsigned short*) loser;
			io_AppendText((char*) (0x111d), n, n);
			cut_WaitTicks(5);
		}
		else {
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText(str_dollar_C);
			io_AppendText((char*) (0x111c));
		}

		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText(str_dollar_C);
		if (keepA == 0) {
			if (cut_DuelHitPointsDeltaB != 0) {
				io_AppendText((char*) (0x111e), sB.id & 0xffff);
				gm_ApplyEntityHealthDelta(sB.id, ((*(int*) &cut_DuelHitPointsDeltaB & 0xff) * 5.0));
				sB.acc = ((*(int*) &cut_DuelHitPointsDeltaB & 0xff) * 5.0 + sB.acc);
			}
			else {
				io_AppendText((char*) (0x111f), sB.id & 0xffff, sB.id & 0xffff);
			}
		}
		else {
			if (cut_DuelHitPointsDeltaB != 0) {
				io_AppendText((char*) (0x1120), sB.id & 0xffff);
			}
			else {
				io_AppendText((char*) (0x1121), sB.id & 0xffff);
			}
		}
		cut_WaitTicks(4);

		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText(str_dollar_C);
		if (keepB == 0) {
			if (cut_DuelHitPointsDeltaA != 0) {
				io_AppendText((char*) (0x111e), sA.id & 0xffff);
				gm_ApplyEntityHealthDelta(sA.id, ((cut_DuelHitPointsDeltaA & 0xff) * 5.0));
				sA.acc = ((cut_DuelHitPointsDeltaA & 0xff) * 5.0 + sA.acc);
			}
			else {
				io_AppendText((char*) (0x111f), sA.id & 0xffff, sA.id & 0xffff);
			}
		}
		else {
			if (cut_DuelHitPointsDeltaA != 0) {
				io_AppendText((char*) (0x1120), sA.id & 0xffff);
			}
			else {
				io_AppendText((char*) (0x1121), sA.id & 0xffff);
			}
		}
		cut_WaitTicks(4);

		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText(str_dollar_C);
		if (loser != 0) {
			if (*(unsigned char*) (loser + 0x166) != 0) {
				n = *(unsigned short*) loser;
				t = *(unsigned char*) (loser + 9);
				io_AppendText((char*) (0x1123 + t), n);
				d3snd_PlaySoundEffect(-8, 0, "_DUELL_INTRO_D2", *(unsigned char*) (loser + 9) + 1);
				if (srv_GetEntityOfficeSlot(loser, outR, outS) != 0) {
					if (*(int*) (event_slot + 0xc) ==
						((int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))[gm_LocalPlayerSlot * 135]) {
						amt_SendOfficeCommand(outS[0], 0, 0, 4, 0xff);
						q = (char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2));
						do {
							if (*q == 6 || *q == 7) {
								if (*(unsigned char*) (loser + 9) != 0) {
									t = 0x10c9;
								}
								else {
									t = 0x10c8;
								}
								io_FormatTextBuffer(buf2, 0x10c7, *(unsigned short*) loser, t);
								he_PostEntityMessage(*(int*) (q + 2), -1, buf2, 0, 0x5fe, "");
							}
							q += 0x21c;
						} while ((int) q <
								 (int) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)) +
									 0x65400);
					}
				}
			}
		}
		else {
			io_AppendText((char*) (0x1122), sB.id & 0xffff, sA.id & 0xffff);
			d3snd_PlaySoundEffect(-8, 0, "_DUELL_INTRO_D2", 0);
		}

		cut_WaitTicks(5);
		if (((int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))[gm_LocalPlayerSlot * 135] ==
			*(int*) (event_slot + 0xc)) {
			cm_RequestCopyEntityData(sB.idx, sA.idx, 0xf, 1);
			cm_RequestCopyEntityData(sA.idx, sB.idx, 0xf, 1);
		}
		cut_FadeToBlack();
		cut_DestroyActiveCharacter(sB.entity);
		sB.entity = 0;
		cut_DestroyActiveCharacter(sA.entity);
		sA.entity = 0;
		evt_StopScriptIfActive(event);
		cut_WaitForScriptExit(event);
		cut_CleanupCutscene();
		sb_ReleaseSampleBank((char*) bank);
		sb_ReleaseSampleBank((char*) snd);
		d3_ClearActionTimers();
		msx_RestoreMusicIfAllowed();
		return;
	}
	ReportMessage("cut_MainDuell(): Could not create character");
fail:
	return;
}

/* --- cut_NotifyDuell.c --- */

typedef struct Ent {
	unsigned short id;
	unsigned char kind;
	char pad3;
	int handle;
	char pad8[0x170 - 0x8];
	char* link;
	char pad174[0x1b1 - 0x174];
	char busy;
	char pad1b2[0x21c - 0x1b2];
} Ent;
/* SIZE 0x21c */

typedef struct DuelCmd {
	char pad0[0x34];
	int a;
	int b;
} DuelCmd;

/* ADDRESS: GOLDDETL 0x004cdd50 */
/* ADDRESS: GOLD 0x004dfa20 */
/* ADDRESS: GOLDDE 0x004dfa20 */
int cut_NotifyDuell(char* event)
{
	DuelCmd* cmd;
	char buf[0x200];
	Ent* a;
	Ent* b;
	char* link;
	int n;
	int result;

	cmd = (DuelCmd*) event;
	result = 0;
	a = gm_LookupEntityRecordById(cmd->a);
	b = gm_LookupEntityRecordById(cmd->b);
	if (a == 0 || b == 0) {
		return 0;
	}
	if (b->busy != 0 || a->busy != 0) {
		if (b->kind == 6 || b->kind == 7) {
			he_PostEntityMessage(
				(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[b->id].entity_id),
				-1,
				txt_TextTable.txt_TextEntries[4559],
				0,
				0x5ec,
				0
			);
		}
		if (a->kind == 6 || a->kind == 7) {
			he_PostEntityMessage(
				(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[a->id].entity_id),
				-1,
				txt_TextTable.txt_TextEntries[4559],
				0,
				0x5ec,
				0
			);
		}
		return 0;
	}
	if (gm_GetEntityHealthRatio((char*) a) <= 0.0f) {
		if (b->kind == 6 || b->kind == 7) {
			he_PostEntityMessage(
				(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[b->id].entity_id),
				-1,
				txt_TextTable.txt_TextEntries[4558],
				0,
				0x5ec,
				0
			);
		}
		return 0;
	}
	if (gm_GetEntityHealthRatio((char*) b) <= 0.0f) {
		if (a->kind == 6 || a->kind == 7) {
			he_PostEntityMessage(
				(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[a->id].entity_id),
				-1,
				txt_TextTable.txt_TextEntries[4558],
				0,
				0x5ec,
				0
			);
		}
		return 0;
	}
	if (a->kind == 6 || a->kind == 7) {
		io_FormatTextBuffer(buf, 0x11ca, b->id);
		strcat(buf, txt_TextTable.txt_TextEntries[4557]);
		he_SendCmdMessage((int*) a, (char*) cmd, buf, "");
		result = 1;
	}
	if (b->kind == 6 || b->kind == 7) {
		io_FormatTextBuffer(buf, 0x11ca, a->id);
		strcat(buf, txt_TextTable.txt_TextEntries[4557]);
		he_SendCmdMessage((int*) b, (char*) cmd, buf, "");
		result = 1;
	}
	if (result != 0) {
		n = -1;
		link = a->link;
		if (link == 0) {
			link = b->link;
		}
		if (link != 0) {
			n = ((BUILDING_RECORD*) link)->entity_id.s32;
		}
		gm_TryRecordCrime(0x14, 1, a->handle, b->handle, n);
	}
	return result;
}

/* --- d2_duell_prompts.c --- */

/* ADDRESS: GOLDTL 0x004e15c0 */
/* ADDRESS: GOLDDETL 0x004cdfe0 */
/* ADDRESS: GOLDDE 0x004dfcb0 */
void d2_PromptDuellCheatDialog(char* state)
{
	int h;
	int w;

	h = d2_LoadForm(0, 0, "cutscenes\\duell");
	d2_CenterForm(h, 3);
	d2_SetForm(h, 0);
	io_AppendText((char*) (0x10de), *cut_ActivePlayerEntity);
	state[0x94] = 0;
	state[0x14] = ""[0];
	w = d2_AddWindowValueGauge((CUT_WIN_WIDTH - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
	d2_UpdateProgressBar(w, cut_TurnDurationTicks * 75, 1);
	while (main_RunFrameLoop((int) d2_PromptDuellCheatDialog, cut_EventLoopFlags) != 0) {
		if (d2_UpdateProgressBar(w, 0, 0) == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == CUT_OK_ACTION) {
			state[0x94] = 1;
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
			state[0x94] = 0;
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
}

/* ADDRESS: GOLDTL 0x004e16e0 */
/* ADDRESS: GOLDDETL 0x004ce100 */
/* ADDRESS: GOLDDE 0x004dfdd0 */
void d2_PromptDuellChoiceDialog(char* state, int* event)
{
	int b2;
	char* x;
	char* y;
	ENTITY_SLOT* who;
	int h;
	int t;
	int b0;
	int b1;
	int w;

	x = gm_LookupEntityRecordById(event[13]);
	y = gm_LookupEntityRecordById(event[14]);
	if (((ENTITY_SLOT*) x)->entity_id.s32 == ((int*) cut_ActivePlayerEntity)[1]) {
		who = (ENTITY_SLOT*) y;
	}
	else {
		who = (ENTITY_SLOT*) x;
	}
	h = d2_LoadForm(0, 0, "cutscenes\\duell");
	d2_CenterForm(h, 3);
	d2_SetForm(h, 0);
	t = io_AppendText(
		(char*) (0x10e6),
		cut_DuelTurnCounter,
		*(unsigned short*) ((int*) cut_ActivePlayerEntity),
		who->entity_index.u16
	);
	b0 = d2_GetWindowListItem(h, 0, t);
	b1 = d2_GetWindowListItem(h, 0, t + 1);
	b2 = d2_GetWindowListItem(h, 0, t + 2);
	state[0x94] = 4;
	state[0x14] = ""[0];
	w = d2_AddWindowValueGauge((CUT_WIN_WIDTH - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
	d2_UpdateProgressBar(w, cut_TurnDurationTicks * 75, 1);
	while (main_RunFrameLoop((int) d2_PromptDuellChoiceDialog, cut_EventLoopFlags) != 0) {
		d2_UpdateFloatingStatTexts();
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == b0) {
				state[0x94] = 2;
			}
			else if (d2_CurrentElementId == b1) {
				state[0x94] = 3;
			}
			else if (d2_CurrentElementId == b2) {
				state[0x94] = 4;
			}
			d2_DialogCloseRequested = 1;
		}
		if (d2_UpdateProgressBar(w, 0, 0) == 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
}

/* --- cut_SelectDuellResponse.c --- */

/* ADDRESS: GOLDDETL 0x004ce2b0 */
/* ADDRESS: GOLDDE 0x004dff80 */
void cut_SelectDuellResponse(char* state)
{
	int r;

	if (cut_DuelTurnCounter == 0) {
		if ((unsigned int) cut_RandMod(10) > 7) {
			state[0x94] = 1;
		}
		else {
			state[0x94] = 0;
		}
	}
	else {
		r = cut_RandMod(100);
		if (r > 50) {
			state[0x94] = 4;
		}
		else if (r > 15) {
			state[0x94] = 2;
		}
		else {
			state[0x94] = 3;
		}
	}
}

/* ADDRESS: GOLD 0x004dfff0 */
/* ADDRESS: GOLDTL 0x004e1900 */
/* ADDRESS: GOLDDETL 0x004ce320 */
/* ADDRESS: GOLDDE 0x004dfff0 */
void d2_RunDuellPromptDialog(void)
{
	if (cut_DuelTurnCounter == 0) {
		((void (*)(void)) d2_PromptDuellCheatDialog)();
	}
	else {
		((void (*)(void)) d2_PromptDuellChoiceDialog)();
	}
}

/* --- cut_RunTobyCutscene.c --- */

/* ADDRESS: GOLD 0x004e0010 */
/* ADDRESS: GOLDTL 0x004e1920 */
/* ADDRESS: GOLDDETL 0x004ce340 */
/* ADDRESS: GOLDDE 0x004e0010 */
void cut_RunTobyCutscene(char* cutscene)
{
	cut_StartSceneCutscene("cutscene_toby.ed3");
	cut_RunTurnRound((unsigned char*) cutscene, 0);
	cut_RunTurnRound((unsigned char*) cutscene, 0);
	cut_WaitTicks(5);
	cut_CleanupCutscene();
}

/* --- cut_NoopTobyCutsceneStep.c --- */
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004e1950 */
void cut_NoopTobyCutsceneStep(void)
{
}
#endif

/* --- cut_NotifyHinrichtung.c --- */

/* ADDRESS: GOLD 0x004e0040 */
/* ADDRESS: GOLDTL 0x004e1960 */
/* ADDRESS: GOLDDETL 0x004ce370 */
/* ADDRESS: GOLDDE 0x004e0040 */
int cut_NotifyHinrichtung(char* x)
{
	char buf[0x200];
	char* a;
	char* o;
	int i;

	if (x[0x7d] == 0) {
		a = gm_LookupEntityRecordById(*(int*) (x + 0x34));
		if (a == 0) {
			return 0;
		}
		if (a[2] == 6 || a[2] == 7) {
			io_FormatTextBuffer(buf, 0x11c5);
			strcat(buf, txt_TextTable.txt_TextEntries[4553]);
			he_SendCmdMessage((int*) a, x, buf, "");
		}
		io_FormatTextBuffer(buf, 0x11c8, ((ENTITY_SLOT*) a)->entity_index.u16);
		for (i = 1; i < (unsigned char) x[0x30]; i++) {
			o = gm_LookupEntityRecordById(*(int*) (x + 0x34 + i * 4));
			if (o != 0 && (o[2] == 6 || o[2] == 7)) {
				he_SendCmdMessage((int*) o, x, buf, "");
			}
		}
		return 1;
	}
	a = gm_LookupEntityRecordById(*(int*) (x + 0x34));
	if (a == 0) {
		return 0;
	}
	io_FormatTextBuffer(buf, 0x11c8, ((ENTITY_SLOT*) a)->entity_index.u16);
	for (i = 1; i < (unsigned char) x[0x30]; i++) {
		o = gm_LookupEntityRecordById(*(int*) (x + 0x34 + i * 4));
		if (o != 0 && (o[2] == 6 || o[2] == 7)) {
			he_SendCmdMessage((int*) o, x, buf, "");
		}
	}
	return 1;
}

/* --- cut_PlayHinrichtung.c --- */

struct CHARACTER_PORTRAIT_SPEC;

void cut_StartSceneCutscene(char*);
char d3_InterpolateSceneFog(unsigned int, unsigned int, float);
void d3_InitSkyLayer(char*);
void d3_CreateSceneRain(int);

HEAD_SET* gm_FindOrAllocHeadSet(int, int);
float gm_ApplyEntityHealthDelta(unsigned short, int);
void cut_WaitMilliseconds(int);
void d3_DestroySceneRain(void);
void d3_DestroySkyLayer(void);
/* ADDRESS: GOLDTL 0x004e1b00 */
/* ADDRESS: GOLDDETL 0x004ce510 */
/* ADDRESS: GOLD 0x004e01e0 */
/* ADDRESS: GOLDDE 0x004e01e0 */
void cut_PlayHinrichtung(char* eventRecord_arg)
{
	int eventRecord;
	unsigned int mode;
	ENTITY_SLOT* p;
	int ranges[5];
	char buf[256];
	ENTITY_SLOT* q;
	ENTITY_SLOT* r;
	ENTITY_SLOT* s;
	int id;
	char* r_dst;
	char* s_dst;

	eventRecord = (int) eventRecord_arg;
	mode = cut_RandMod(3);
	ranges[0] = 14000;
	ranges[1] = 12000;
	ranges[2] = 12000;
	ranges[3] = 15000;
	ranges[4] = 10000;
	p = gm_LookupEntityRecordById(*(int*) (eventRecord + 0x34));
	if (p == 0) {
		return;
	}
	q = gm_LookupEntityRecordById(*(int*) (eventRecord + 0x38));
	r = gm_LookupEntityRecordById(*(int*) (eventRecord + 0x3c));
	s = gm_LookupEntityRecordById(*(int*) (eventRecord + 0x40));
	cut_EventLoopFlags = 0x702c6;
	d2_SuppressOverlay = 1;
	cut_StartSceneCutscene("Richtplatz.ed3");
	d3_BlendSceneLightingPreset(0, 0, 1.0f, 1);
	d3_InterpolateSceneFog(0, 0, 0.0f);
	if (mode == 1) {
		d3_InitSkyLayer((char*) (cut_RandMod(3) * 0x4c + (int) gm_DarkSkyPresets));
	}
	else if (mode == 2) {
		d3_InitSkyLayer((char*) (cut_RandMod(3) * 0x4c + (int) gm_CloudySkyPresets));
	}
	else {
		d3_InitSkyLayer((char*) (cut_RandMod(4) * 0x4c + (int) gm_FineSkyPresets));
	}
	msx_StartMusicIfAllowed("cd2\\ArmerDelinquent.mp3");
	if (mode == 1) {
		d3_CreateSceneRain(500);
	}
	if (q != 0) {
		id = (int) gm_SelectEntityHeadSet(q->entity_index.u16);
	}
	else {
		id = (int) gm_FindOrAllocHeadSet(gm_RandomMod(2) & 0xffff, (gm_RandomMod(0x5e) & 0xffff) + 1);
	}
	sprintf(buf, "%s ", id + 4);

	r_dst = buf + strlen(buf);
	sprintf(r_dst, "%s ", (int) gm_SelectEntityHeadSet(p->entity_index.u16) + 4);

	r_dst = buf + strlen(buf);
	if (r != 0) {
		id = (int) gm_SelectEntityHeadSet(r->entity_index.u16);
	}
	else {
		id = (int) gm_FindOrAllocHeadSet(gm_RandomMod(2) & 0xffff, (gm_RandomMod(0x5e) & 0xffff) + 1);
	}
	sprintf(r_dst, "%s ", id + 4);

	s_dst = buf + strlen(buf);
	if (s != 0) {
		id = (int) gm_SelectEntityHeadSet(s->entity_index.u16);
	}
	else {
		id = (int) gm_FindOrAllocHeadSet(gm_RandomMod(2) & 0xffff, (gm_RandomMod(0x5e) & 0xffff) + 1);
	}
	sprintf(s_dst, str_fmt_s, id + 4);
	evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-create.esc", buf);
	cut_WaitForScript(evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-intro.esc", ""));
	if (*(int*) (eventRecord + 0xc) ==
		*(int*) (gm_LocalPlayerSlot * 0x21c + (int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))) {
		gm_ApplyEntityHealthDelta(p->entity_index.u16, -(p->scale.f32 + 5.0f));
	}
	switch (*(signed char*) (eventRecord + 0x7c)) {
	case 0:
		evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-kopf.esc", "");
		break;
	case 1:
	case 2:
		evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-galgen.esc", "");
		break;
	case 3:
		evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-shaufen.esc", "");
		break;
	case 4:
		evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-kanone.esc", "");
		break;
	}
	cut_WaitMilliseconds(ranges[*(signed char*) (eventRecord + 0x7c)]);
	cut_FadeToBlack();
	cut_WaitForScript(evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-exit.esc", ""));
	if (mode != 0) {
		d3_DestroySceneRain();
	}
	d3_DestroySkyLayer();
	cut_StartTick = 0;
	cut_CleanupCutscene();
	d2_SuppressOverlay = 0;
	msx_RestoreMusicIfAllowed();
}

/* --- gm_NotifyHochzeit.c --- */
/* Owned (both targets) by src/Develop/DieGildeAddOn/game/he_SetActionSubject.c. */

void cm_RequestChangeBits(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x004ce8b0 */
/* ADDRESS: GOLDDE 0x004e0580 */
int gm_NotifyHochzeit(char* event)
{
	char buf[0x200];
	ENTITY_SLOT* e1;
	ENTITY_SLOT* e2;
	char* p;

	e1 = gm_LookupEntityRecordById(*(int*) (event + 0x34));
	e2 = gm_LookupEntityRecordById(*(int*) (event + 0x38));
	if (e1 != 0) {
		if (e2 != 0 && e1->gender.c != e2->gender.c) {
			if (e1->entity_state.c == 6 || e1->entity_state.c == 7) {
				io_FormatTextBuffer(buf, 0x11c3, e2->entity_index.u16);
				he_SendCmdMessage((int*) e1, event, buf, "_PA_WERBUNG_EVENT_ZUSAGE_M1_00");
			}
			if (e1->entity_state.c == 6 || e1->entity_state.c == 7 || e1->entity_state.c == 5) {
				io_FormatTextBuffer(buf, 0x11c4, e1->entity_index.u16, e2->entity_index.u16);
				for (p = ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4);
					 (int) p < (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + 0x65400);
					 p += 0x21c) {
					if ((*(p - 2) == 6 || *(p - 2) == 7) && *(int*) p != e1->entity_id.s32 &&
						*(int*) p != e2->entity_id.s32) {
						he_PostEntityMessage(
							*(int*) p,
							-1,
							buf,
							0,
							0x5fe,
							"_PA_WERBUNG_EVENT_NACHRICHT_HOCHZEIT_M1_00"
						);
					}
				}
			}
			if (e1->entity_state.c == 6 || e1->entity_state.c == 7) {
				return 1;
			}
		}
		cm_RequestChangeBits(e1->entity_id.s32, 0x1c8, 4, 0, 0x40000);
	}
	if (e2 != 0) {
		cm_RequestChangeBits(e2->entity_id.s32, 0x1c8, 4, 0, 0x40000);
	}
	return 0;
}

/* --- cut_ReleaseSceneContexts.c --- */

void sb_StopVoice(int, int);
void evt_StopScriptIfActive(int);

/* ADDRESS: GOLDDETL 0x004cea00 */
/* ADDRESS: GOLDDE 0x004e06d0 */
int cut_ReleaseSceneContexts(int* scene)
{
	cut_FadeToBlack();
	if (scene[3] != 0) {
		sb_StopVoice(scene[3], 0);
	}
	scene[3] = 0;
	sb_ReleaseSampleBank((char*) scene[2]);
	if (scene[1] != -1) {
		d2_DestroyForm(scene[1]);
	}
	if (scene[0] != -1) {
		evt_StopScriptIfActive(scene[0]);
	}
	scene[0] = evt_StartGfxScript("cutscenes\\hochzeit\\hochzeit-exit.esc", "");
	cut_WaitForScript(scene[0]);
	scene[0] = -1;
	scene[1] = -1;
	cut_StartTick = 0;
	cut_CleanupCutscene();
	msx_RestoreMusicIfAllowed();
	d2_SuppressOverlay = 0;
	return 1;
}

/* --- cut_PlayHochzeitCutscene.c --- */

int cut_WaitForTimeoutOrInput(int, int, int);
int d3snd_PlaySoundEffectIfAllowed(int, int, char*, int);
int sb_CheckVoicePlaying(int);
int cut_WaitForScriptOrInput(int, void*, int*);

/* ADDRESS: GOLDTL 0x004e2090 */
/* ADDRESS: GOLDDETL 0x004ceaa0 */
/* ADDRESS: GOLDDE 0x004e0770 */
void cut_PlayHochzeitCutscene(char* event_arg)
{
	int event;
	ENTITY_SLOT* entity1;
	ENTITY_SLOT* entity2;
	unsigned short* swapEntity;
	char text[256];
	int value;
	int otherName;
	int scene[4];

	event = (int) event_arg;
	entity1 = gm_LookupEntityRecordById(*(int*) (event + 0x34));
	if (entity1 == 0) {
		return;
	}
	entity2 = gm_LookupEntityRecordById(*(int*) (event + 0x38));
	if (entity2 == 0) {
		return;
	}
	if (((char*) entity1)[2] == 6) {
		gm_IncrementMissionActionCount((int) entity1, 0x28);
	}
	if (((char*) entity2)[2] == 6) {
		gm_IncrementMissionActionCount((int) entity2, 0x28);
	}
	cut_EventLoopFlags = 0x702c6;
	d2_SuppressOverlay = 1;
	cm_RequestChangeBits(entity1->entity_id.s32, 0x1c8, 4, 0, 0x40000);
	cm_RequestChangeBits(entity2->entity_id.s32, 0x1c8, 4, 0, 0x40000);
	value = (int) gm_SelectEntityHeadSet(entity1->entity_index.u16);
	otherName = (int) gm_SelectEntityHeadSet(entity2->entity_index.u16);
	if (((char*) entity1)[9] == 0) {
		sprintf(text, "%s %s %i", (char*) (value + 4), (char*) (otherName + 4), 1);
	}
	else {
		swapEntity = (unsigned short*) entity2;
		entity2 = entity1;
		entity1 = (ENTITY_SLOT*) swapEntity;
		sprintf(text, "%s %s %i", (char*) (otherName + 4), (char*) (value + 4), 1);
	}

	scene[2] = sb_LoadLocalizedSampleBankIfAllowed("ADDON\\HOCHZEIT_NEU.sbf", 0);
	cut_StartSceneCutscene("KIRCHE_HOCHZEIT.ed3");
	msx_StartMusicIfAllowed("cd2\\Hochzeit.mp3");
	scene[1] = d2_LoadForm(0, 0, "cutscenes\\hochzeit");
	d2_CenterForm(scene[1], 3);
	d2_SetFormVisibility(scene[1], 0);
	scene[0] = evt_StartGfxScript("cutscenes\\hochzeit\\hochzeit-create.esc", text);
	scene[0] = evt_StartGfxScript("cutscenes\\hochzeit\\hochzeit-intro.esc", "");
	scene[0] = evt_StartGfxScript("cutscenes\\hochzeit\\hochzeit-reden1.esc", "");
	if (cut_WaitForTimeoutOrInput(0x5dc, (int) cut_ReleaseSceneContexts, (int) scene)) {
		return;
	}
	d2_SetFormVisibility(scene[1], 1);
	d2_SetForm(scene[1], 0);
	io_AppendText((char*) 0x1aa9, entity1->entity_index.u16, entity2->entity_index.u16);
	scene[3] = d3snd_PlaySoundEffectIfAllowed(0xfffffff9, scene[2], "_HOCHZEIT_NEU_MAIN_00", 0);
	value = sb_CheckVoicePlaying(scene[3]);
	while (value != 0) {
		if (cut_WaitForTimeoutOrInput(1000, (int) cut_ReleaseSceneContexts, (int) scene)) {
			return;
		}
		value = sb_CheckVoicePlaying(scene[3]);
	}
	if (cut_WaitForTimeoutOrInput(1000, (int) cut_ReleaseSceneContexts, (int) scene)) {
		return;
	}
	d2_SetForm(scene[1], 0);
	io_AppendText(str_dollar_C);
	d2_SetFormVisibility(scene[1], 0);
	value = cut_WaitForScriptOrInput(scene[0], (void*) cut_ReleaseSceneContexts, scene);
	if (value != 0) {
		return;
	}
	if (cut_WaitForTimeoutOrInput(1000, (int) cut_ReleaseSceneContexts, (int) scene)) {
		return;
	}
	scene[0] = evt_StartGfxScript("cutscenes\\hochzeit\\hochzeit-reden2.esc", "");
	d2_SetForm(scene[1], 0);
	d2_SetFormVisibility(scene[1], 1);
	io_AppendText((char*) 0x1aac, entity1->entity_index.u16, entity2->entity_index.u16);
	scene[3] = d3snd_PlaySoundEffectIfAllowed(0xfffffff9, scene[2], "_HOCHZEIT_NEU_MAIN_03", 0);
	value = sb_CheckVoicePlaying(scene[3]);
	while (value != 0) {
		if (cut_WaitForTimeoutOrInput(1000, (int) cut_ReleaseSceneContexts, (int) scene)) {
			return;
		}
		value = sb_CheckVoicePlaying(scene[3]);
	}
	if (cut_WaitForTimeoutOrInput(1000, (int) cut_ReleaseSceneContexts, (int) scene)) {
		return;
	}
	d2_SetForm(scene[1], 0);
	io_AppendText(str_dollar_C);
	d2_SetFormVisibility(scene[1], 0);
	if (cut_WaitForTimeoutOrInput(500, (int) cut_ReleaseSceneContexts, (int) scene)) {
		return;
	}
	d2_SetFormVisibility(scene[1], 1);
	d2_SetForm(scene[1], 0);
	io_AppendText((char*) 0x1aab);
	scene[3] = d3snd_PlaySoundEffectIfAllowed(0xfffffff9, scene[2], "_HOCHZEIT_NEU_M", 0);
	value = sb_CheckVoicePlaying(scene[3]);
	while (value != 0) {
		if (cut_WaitForTimeoutOrInput(1000, (int) cut_ReleaseSceneContexts, (int) scene)) {
			return;
		}
		value = sb_CheckVoicePlaying(scene[3]);
	}
	if (cut_WaitForTimeoutOrInput(1000, (int) cut_ReleaseSceneContexts, (int) scene)) {
		return;
	}
	value = cut_WaitForScriptOrInput(scene[0], (void*) cut_ReleaseSceneContexts, scene);
	if (value != 0) {
		return;
	}
	scene[0] = evt_StartGfxScript("cutscenes\\hochzeit\\hochzeit-reden3.esc", "");
	d2_SetFormVisibility(scene[1], 0);
	d2_SetForm(scene[1], 0);
	io_AppendText(str_dollar_C);
	if (cut_WaitForTimeoutOrInput(0x5dc, (int) cut_ReleaseSceneContexts, (int) scene)) {
		return;
	}
	d2_SetFormVisibility(scene[1], 1);
	d2_SetForm(scene[1], 0);
	io_AppendText((char*) 0x1aaa, entity2->entity_index.u16, entity1->entity_index.u16);
	scene[3] = d3snd_PlaySoundEffectIfAllowed(0xfffffff9, scene[2], "_HOCHZEIT_NEU_MAIN_01", 0);
	value = sb_CheckVoicePlaying(scene[3]);
	while (value != 0) {
		if (cut_WaitForTimeoutOrInput(1000, (int) cut_ReleaseSceneContexts, (int) scene)) {
			return;
		}
		value = sb_CheckVoicePlaying(scene[3]);
	}
	if (cut_WaitForTimeoutOrInput(500, (int) cut_ReleaseSceneContexts, (int) scene)) {
		return;
	}
	d2_SetFormVisibility(scene[1], 0);
	d2_SetForm(scene[1], 0);
	io_AppendText(str_dollar_C);
	if (cut_WaitForTimeoutOrInput(500, (int) cut_ReleaseSceneContexts, (int) scene)) {
		return;
	}
	d2_SetFormVisibility(scene[1], 1);
	d2_SetForm(scene[1], 0);
	io_AppendText((char*) 0x1aab);
	scene[3] = d3snd_PlaySoundEffectIfAllowed(0xfffffff9, scene[2], "_HOCHZEIT_NEU_W", 0);
	value = sb_CheckVoicePlaying(scene[3]);
	while (value != 0) {
		if (cut_WaitForTimeoutOrInput(1000, (int) cut_ReleaseSceneContexts, (int) scene)) {
			return;
		}
		value = sb_CheckVoicePlaying(scene[3]);
	}
	if (cut_WaitForTimeoutOrInput(500, (int) cut_ReleaseSceneContexts, (int) scene)) {
		return;
	}
	value = cut_WaitForScriptOrInput(scene[0], (void*) cut_ReleaseSceneContexts, scene);
	if (value != 0) {
		return;
	}
	scene[0] = evt_StartGfxScript("cutscenes\\hochzeit\\hochzeit-reden4.esc", "");
	d2_SetForm(scene[1], 0);
	io_AppendText((char*) 0x1aad);
	scene[3] = d3snd_PlaySoundEffectIfAllowed(0xfffffff9, scene[2], "_HOCHZEIT_NEU_MAIN_04", 0);
	value = sb_CheckVoicePlaying(scene[3]);
	while (value != 0) {
		if (cut_WaitForTimeoutOrInput(1000, (int) cut_ReleaseSceneContexts, (int) scene)) {
			return;
		}
		value = sb_CheckVoicePlaying(scene[3]);
	}
	if (cut_WaitForTimeoutOrInput(500, (int) cut_ReleaseSceneContexts, (int) scene)) {
		return;
	}
	d2_SetFormVisibility(scene[1], 0);
	d2_SetForm(scene[1], 0);
	io_AppendText(str_dollar_C);
	if (cut_WaitForScriptOrInput(scene[0], (void*) cut_ReleaseSceneContexts, scene)) {
		return;
	}
	scene[0] = 0xffffffff;
	cut_ReleaseSceneContexts(scene);
}

/* --- cut_birth_death_events.c --- */

extern int tp_d2_SelectedControl;
int cut_PlayEventScript(const char*);

void d2_CenterDialogWindows(int);

float gm_GetEntityHealth(char*);

/* ADDRESS: GOLD 0x004e0e90 */
/* ADDRESS: GOLDTL 0x004e27b0 */
/* ADDRESS: GOLDDETL 0x004cf1c0 */
/* ADDRESS: GOLDDE 0x004e0e90 */
int gm_NotifyGeburt(char* event)
{
	char buf[0x200];
	char* parent;
	char* child;
	char* spouse;

	parent = gm_LookupEntityRecordById(*(int*) (event + 0x34));
	child = gm_LookupEntityRecordById(*(int*) (event + 0x38));
	if (parent == 0 || child == 0) {
		return 0;
	}
	spouse = gm_LookupEntityRecordById(((ENTITY_SLOT*) parent)->spouse_entity_id);
	if (spouse == 0 || spouse[2] == 0xf) {
		cm_RequestKillSpieler(((ENTITY_SLOT*) child)->entity_id.s32, 1);
		return 0;
	}
	if (parent[2] == 6 || parent[2] == 7) {
		io_FormatTextBuffer(buf, 0x11c1);
		strcat(buf, txt_TextTable.txt_TextEntries[4546]);
		he_SendCmdMessage((int*) parent, event, buf, "");
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004e2890 */
/* ADDRESS: GOLDDETL 0x004cf2a0 */
/* ADDRESS: GOLDDE 0x004e0f70 */
void cut_PlayBirthCutscene(char* event)
{
	char buf[0x10];
	char* parent;
	char* child;
	int snd;
	int esc;
	int n;
	int sc;
	int w;

	parent = gm_LookupEntityRecordById(*(int*) (event + 0x34));
	child = gm_LookupEntityRecordById(*(int*) (event + 0x38));
	if (parent == 0 || child == 0) {
		return;
	}
	{
		int v;

		v = 8;
		cm_BeginPacketFieldDelta(child, ((ENTITY_SLOT*) child)->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 2, &v);
		cm_RequestChangeAttribute();
	}
	cut_EventLoopFlags = 0x702c6;
	d2_SuppressOverlay = 1;
	snd = sb_LoadLocalizedSampleBankIfAllowed("GEBURT.sbf", 0);
	msx_StartMusicIfAllowed("cd2\\Geburt.mp3");
	cut_StartSceneCutscene("Geburt.ed3");
	esc = cut_PlayEventScript("cutscenes\\geburt\\enter_Geburt.esc");
	if (cut_WaitForTimeoutOrInput(0x1964, 0, 0) == 0) {
		if (parent[9] == 0) {
			if (child[9] == 0) {
				d3snd_QueueSoundIfAllowed(-8, snd, "_GEBURT", cut_RandMod(2), 0);
			}
			else {
				d3snd_QueueSoundIfAllowed(-8, snd, "_GEBURT", cut_RandMod(2) + 2, 0);
			}
		}
		else if (child[9] == 0) {
			d3snd_QueueSoundIfAllowed(-8, snd, "_GEBURT", cut_RandMod(2) + 4, 0);
		}
		else {
			d3snd_QueueSoundIfAllowed(-8, snd, "_GEBURT", cut_RandMod(2) + 6, 0);
		}
		if (cut_WaitForTimeoutOrInput(1000, 0, 0) == 0) {
			for (n = cut_RandMod(4) + 2; n > 0; n--) {
				d3snd_QueueSoundIfAllowed(-8, snd, "_GEBURT_GESCHREI", cut_RandMod(5), gm_RandomMod(0x800) + 1000);
			}
			cut_WaitForTimeoutOrInput(7000, 0, 0);
		}
	}
	sc = d2_LoadForm(0, 0, "cutscenes\\geburt");
	d2_CenterDialogWindows(sc);
	d2_SetForm(sc, 1);
	if (child[9] == 0) {
		io_AppendText((char*) (0x1aae));
	}
	else {
		io_AppendText((char*) (0x1aaf));
	}
	d2_SetForm(sc, 2);
	w = d2_GetWindowListItem(sc, 2, io_AppendText((char*) ((int) "$L%t"), child + 0x30));
	d2_SetBildArgument(w, 0xf);
	d2_SelectControl(w);
	for (;;) {
		if (io_LastKeyCode == 0x1c || tp_d2_SelectedControl == 0) {
			strcpy(buf, (char*) d2_GetControlValue(w));
			if (buf[0] != 0) {
				break;
			}
			d2_SelectControl(w);
		}
		if (main_RunFrameLoop(0, cut_EventLoopFlags) == 0 || he_Event0x85Enabled != 0) {
			break;
		}
	}
	cm_BeginPacketFieldDelta(child, ((ENTITY_SLOT*) child)->entity_id.s32);
	cm_AppendPacketFieldDelta(1, 0x10, 0x30, buf);
	cm_RequestChangeAttribute();
	d2_DestroyForm(sc);
	cut_FadeToBlack();
	evt_StopScriptIfActive(esc);
	cut_WaitForScript(esc);
	d3snd_StopTrackedVoices();
	cut_UnloadSampleBank((char*) (snd));
	cut_StartTick = 0;
	cut_CleanupCutscene();
	msx_RestoreMusicIfAllowed();
	d2_SuppressOverlay = 0;
}

/* ADDRESS: GOLD 0x004e1220 */
/* ADDRESS: GOLDTL 0x004e2b40 */
/* ADDRESS: GOLDDETL 0x004cf550 */
/* ADDRESS: GOLDDE 0x004e1220 */
int cut_CheckDeathCutscene(char* event)
{
	if (gm_GetEntityHealth(gm_LookupEntityRecordById(*(int*) (event + 0x34))) > 0.0f) {
		return 0;
	}
	return 1;
}

/* --- cut_PlayDeathCutscene.c --- */
extern void main_RunGameLoop(int skipBuildingInit);
/* TOD cutscene setup handler, 0x4e2b70..0x4e301e (1199 bytes).  Registered
 * with id 8 through cut_RegisterEventCallbacks at 0x4e7299; frame is a 0x23EC-byte local
 * block (single `add esp,0x23EC; ret` exit at 0x4e3018/0x4e301e). */

int gm_CountChildren(void* p, void* buf);
void d2_RunStammbaumDialog(int a, int b, int c, int d);
void cm_RequestChangeBits(int a, int b, int c, int d, int e);
void main_ExitToFrameHandler(int p);
void gm_LiquidateEntityAssets(void* a, void* b, int c);
void d3snd_StopTrackedVoices(void);
/* ADDRESS: GOLDTL 0x004e2b70 */
/* ADDRESS: GOLD 0x004e1250 */
/* ADDRESS: GOLDDETL 0x004cf580 */
/* ADDRESS: GOLDDE 0x004e1250 */
void cut_PlayDeathCutscene(char* arg)
{
	int yslot;
	int xslot;
	int w[6];
	char buf1[0x400];
	char buf2[0x1fb8];
	ENTITY_SLOT* obj;
	int handle;
	int i;
	int state;
	int start;
	int r;
	int idxval;
	unsigned int mask;

	obj = (void*) gm_LookupEntityRecordById(*(int*) ((char*) arg + 0x34));
	mask = *(volatile unsigned int*) &gm_ClockTimestampNow.b;
	idxval = 0;
	i = 0;
	w[0] = 8;
	w[1] = 0xa;
	w[2] = 0xc;
	w[3] = 0xf;
	w[4] = 0x12;
	w[5] = 0x14;
	state = 6;
	cut_EventLoopFlags = 0x702c6;
	d2_SuppressOverlay = 1;
	mask &= 0xffff;
	while (i < 6) {
		if ((int) mask < w[i]) {
			state = i;
			break;
		}
		i++;
	}
	msx_StartMusicIfAllowed("cd2\\AmKuehlenGrabe.mp3");
	handle = sb_LoadLocalizedSampleBank("tod.sbf", 1);
	cut_StartSceneCutscene("Tod.ed3");
	d3_InitSkyLayer("Sky_Schoen_02");
	d3_BlendSceneLightingPreset(state, idxval, 1.0f, 1);
	d3_InterpolateSceneFog(idxval, idxval, 0.0f);
	xslot = evt_StartGfxScript("cutscenes\\tod\\enter_TOD.esc", "");
	state = cut_WaitForTimeoutOrInput(3000, idxval, idxval);
	if (state == 0) {
		d3snd_QueueSoundIfAllowed(-8, handle, "_TOD_HS", idxval, idxval);
		d3snd_QueueSoundIfAllowed(-8, handle, "_TOD_HS", 2, 4000);
		d3snd_QueueSoundIfAllowed(-8, handle, "_TOD_HS", 3, 3000);
		d3snd_QueueSoundIfAllowed(-8, handle, "_TOD_HS", 4, 2000);
		d3snd_QueueSoundIfAllowed(-8, handle, "_TOD_HS", 5, 4000);
		d3snd_QueueSoundIfAllowed(-8, handle, "_TOD_HS", 6, 500);
		state = cut_WaitForTimeoutOrInput(0x2af8, idxval, idxval);
	}
	if (state == 0) {
		float f10;
		start = gm_GameTicks;
		while (*(volatile unsigned int*) &gm_GameTicks < (unsigned int) (start + 0x339) && state == 0) {
			main_RunFrameLoop(0, cut_EventLoopFlags);
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				state = 1;
			}
			if ((float) (unsigned int) (gm_GameTicks - start) * (1.0f / 825.0f) < 1.0f) {
				f10 = (float) (unsigned int) (gm_GameTicks - start) * (1.0f / 825.0f);
			}
			else {
				f10 = 1.0f;
			}
			d3_InterpolateSceneFog(0, 1, f10);
		}
		d3_InterpolateSceneFog(0, 1, 1.0f);
		cut_WaitForTimeoutOrInput(0x2cec, 0, 0);
	}
	idxval = 0;
	sb_PlayVoice((char*) idxval, "GLOCKEN_r", 1, 0x3f, 0x7f, idxval, idxval);
	d2_SuppressOverlay = idxval;
	r = gm_CountChildren(obj, &yslot);
	if (r != 0) {
		r = 0;
		if ((obj->entity_flags.s32 & 1) != 0 && (obj->entity_flags.s32 & 2) == 0) {
			idxval = obj->entity_index.u16;
			io_FormatTextBuffer(buf1, 0x40fb, 0x40f5, idxval);
			r = d2_ShowMessageBox(buf1, 0x10);
		}
		if (r == 0) {
			d2_RunStammbaumDialog(
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + 540 * gm_LocalPlayerSlot),
				0xa,
				*(int*) ((int) txt_TextTable.txt_TextEntries + 0x6ac8),
				cut_EventLoopFlags
			);
		}
		else {
			float f10;
			int alo;
			alo = 0;
			f10 = 100.0f;
			cm_BeginPacketFieldDelta((char*) obj, obj->entity_id.s32);
			cm_AppendPacketFieldDelta(4, 1, 0x1c, &f10);
			cm_AppendPacketFieldDelta(4, 1, 0x24, &alo);
#if !defined(REBREW_GOLDDE) && !defined(REBREW_GOLDDETL)
			obj->health.c = 100;
#endif
			cm_RequestChangeAttribute();
			cm_RequestChangeBits(obj->entity_id.s32, 0x1cc, 4, 2, 0);
		}
	}
	else {
		if ((obj->entity_flags.s32 & 1) != 0 && (obj->entity_flags.s32 & 2) == 0) {
			int f10;
			float alo;
			f10 = 0;
			alo = 100.0f;
			io_FormatTextBuffer(buf1, 0x40fc, 0x40f5, obj->entity_index.u16);
			d2_ShowMessageBox(buf1, 0x10);
			cm_BeginPacketFieldDelta((char*) obj, obj->entity_id.s32);
			cm_AppendPacketFieldDelta(4, 1, 0x1c, &alo);
			cm_AppendPacketFieldDelta(4, 1, 0x24, &f10);
			cm_RequestChangeAttribute();
			cm_RequestChangeBits(obj->entity_id.s32, 0x1cc, 4, 2, 0);
#if !defined(REBREW_GOLDDE) && !defined(REBREW_GOLDDETL)
			obj->health.c = 100;
#endif
		}
		else if ((gm_ClientModeFlags & 8) != 0) {
			obj->health.c = 0;
			main_ExitGameLoopFlag = 1;
			if (yslot != 0) {
				io_FormatTextBuffer(buf1, 0x1ab4);
			}
			else {
				io_FormatTextBuffer(buf1, 0x1ab3, obj->entity_index.u16);
			}
			d2_ShowMessageBox(buf1, 0);
			main_ExitToFrameHandler((int) main_RunGameLoop);
		}
		else {
			gm_LiquidateEntityAssets(obj, buf2, 1);
			d2_ShowMessageBox(buf2, 0x10);
		}
	}
	cut_FadeToBlack();
	evt_StopScriptIfActive(xslot);
	cut_WaitForScript(xslot);
	d3_DestroySkyLayer();
	cut_CleanupCutscene();
	d3snd_StopTrackedVoices();
	sb_ReleaseSampleBank((void*) handle);
	msx_RestoreMusicIfAllowed();
	cut_StartTick = 0;
}

/* --- cut_RunPleiteCutscene.c --- */
/* Pleite cutscene setup handler, 0x4e3020..0x4e32be (671 bytes).  Registered
 * with id 9 through cut_RegisterEventCallbacks at 0x4e72b9; frame is a 0x22D0-byte local
 * block with two `add esp,0x22D0; ret` exits at 0x4e329c/0x4e32a2 and
 * 0x4e32b8/0x4e32be. */

typedef struct {
	char path[0x100]; /* 0x18 sprintf path buffer */
	char msg[0x200];  /* 0x118 message buffer */
	char big[0x1fb8]; /* 0x318 work buffer */
} PLEITE_CUTSCENE_FRAME;

/* ADDRESS: GOLDTL 0x004e3020 */
/* ADDRESS: GOLDDETL 0x004cfa30 */
/* ADDRESS: GOLDDE 0x004e1700 */
/* ADDRESS: GOLD 0x004e1700 */
void cut_RunPleiteCutscene(char* arg)
{
	int table[6];
	PLEITE_CUTSCENE_FRAME f;
	ENTITY_SLOT* obj;
	int handle;
	int h2;
	int i;
	int state;
	int r;
	unsigned int mask;
	unsigned char flags;

	obj = (void*) gm_LookupEntityRecordById(*(int*) (arg + 0x34));
	mask = *(unsigned int*) ((char*) &gm_ClockTimestampNow + 0x4);
	table[0] = 8;
	table[1] = 0xa;
	table[2] = 0xc;
	table[3] = 0xf;
	table[4] = 0x12;
	table[5] = 0x14;
	state = 6;
	cut_EventLoopFlags = 0x702c6;
	d2_SuppressOverlay = 1;
	for (i = 0; i < 6; i++) {
		if ((int) (mask & 0xffff) < table[i]) {
			state = i;
			break;
		}
	}
	handle = sb_LoadLocalizedSampleBank("pleite.sbf", 1);
	msx_StartMusicIfAllowed("cd2\\DerSeuchenzug.mp3");
	cut_StartSceneCutscene("Pleite.ed3");
	d3_BlendSceneLightingPreset(state, 0, 1.0f, 1);
	d3_InterpolateSceneFog(0, 0, 0.0f);
	d3_InitSkyLayer("sky_dunkel_01");
	sprintf(f.path, "%i", state);
	h2 = evt_StartGfxScript("cutscenes\\pleite\\enter_Pleite.esc", f.path);
	r = cut_WaitForTimeoutOrInput(0x1770, 0, 0);
	if (r == 0) {
		d3snd_QueueSoundIfAllowed(-8, handle, "_PLEITE_HS", 0, 0);
		d3snd_QueueSoundIfAllowed(-8, handle, "_PLEITE_HS", 1, 2500);
		d3snd_QueueSoundIfAllowed(-8, handle, "_PLEITE_HS", 2, 500);
		r = cut_WaitForTimeoutOrInput(0x3e80, 0, 0);
		if (r == 0) {
			d3_CreateSceneRain(250);
			r = cut_WaitForTimeoutOrInput(0x2af8, 0, 0);
			if (r == 0) {
				d3snd_QueueSoundIfAllowed(-8, handle, "_PLEITE_HS", 3, 0x251c);
				d3snd_QueueSoundIfAllowed(-8, handle, "_PLEITE_HS", 4, 0x1194);
				d3snd_QueueSoundIfAllowed(-8, handle, "_PLEITE_HS", 5, 500);
				cut_WaitForTimeoutOrInput(0x5dc0, 0, 0);
			}
		}
	}
	flags = gm_ClientModeFlags;
	d2_SuppressOverlay = 0;
	if ((flags & 4) != 0) {
		io_FormatTextBuffer(f.msg, 0x3fda, obj->entity_index.u16);
	}
	else {
		io_FormatTextBuffer(f.msg, 0x1ab1, obj->entity_index.u16);
	}
	d2_ShowMessageBox(f.msg, 0);
	cut_FadeToBlack();
	evt_StopScriptIfActive(h2);
	cut_WaitForScript(h2);
	d3_DestroySkyLayer();
	d3_DestroySceneRain();
	cut_CleanupCutscene();
	d3snd_StopTrackedVoices();
	sb_ReleaseSampleBank((void*) handle);
	msx_RestoreMusicIfAllowed();
	flags = gm_ClientModeFlags;
	cut_StartTick = 0;
	if ((flags & 8) != 0) {
		obj->health.c = 0;
		main_ExitGameLoopFlag = 1;
		main_ExitToFrameHandler((int) main_RunGameLoop);
	}
	else {
		gm_LiquidateEntityAssets(obj, f.big, 0);
	}
}

/* --- cut_BroadcastCutsceneNotice.c --- */

void he_SendCmdMessage(int* a1, char* a2, char* text, char* extra);

/* ADDRESS: GOLDTL 0x004e32c0 */
/* ADDRESS: GOLDDETL 0x004cfcd0 */
/* ADDRESS: GOLDDE 0x004e19a0 */
/* ADDRESS: GOLD 0x004e19a0 */
int cut_BroadcastCutsceneNotice(char* cutscene)
{
	char buf[0x200];
	void* info;
	ENTITY_SLOT* player;
	int i;

	info = gm_SearchTable67(*(int*) (cutscene + 0x7c));
	if (info == 0) {
		return 0;
	}
	io_FormatTextBuffer(buf, 0x3fd9, info, *(int*) (cutscene + 0x80));
	if ((gm_ClientModeFlags & 4)) {
		strcat(buf, txt_TextTable.txt_TextEntries[4544]);
	}
	else {
		strcat(buf, txt_TextTable.txt_TextEntries[4543]);
	}
	for (i = 0; i < *(unsigned char*) (cutscene + 0x30); i++) {
		player = gm_LookupEntityRecordById(*(int*) (cutscene + 0x34 + i * 4));
		if (player != 0 && (player->entity_state.u8 == 6 || player->entity_state.u8 == 7)) {
			he_SendCmdMessage((int*) player, cutscene, buf, "");
		}
	}
	return 1;
}

/* --- cut_RunAuction.c --- */
/* Auction house dialog. Opens the "Versteigerung" cutscene set, builds the
 * auctioneer and bidder actors, runs the bidding rounds and cleans the
 * scene up again. arg is the auction record: player at +0x30 (bidder
 * count), bidder ids at +0x34, +0x7c and +0x80 the auctioneer data. */

extern char* gm_CityEntity;
typedef struct {
	unsigned char kind;
	unsigned char unknown01[0x24c];
} Building4e33a0;
/* Bid block cut_RunTurnRound hands to cut_RunAuctionBidDialog as one int array. */
typedef struct {
	int states[8];  /* +0x00: bid per bidder, -1 when out */
	int price;      /* +0x20: minimum bid */
	int ids[8];     /* +0x24: bidder entity ids */
	int auctioneer; /* +0x44: event +0x7c */
	int count;      /* +0x48: bidder count */
	int countdown;  /* +0x4c: rounds left */
} AUCTION_BIDS;
/* Bid part of one participant slot (stride 0x35c), seen from cut_TrialVerdicts. */
typedef struct {
	int bid;    /* +0x00 */
	int active; /* +0x04 */
	unsigned char unknown08[0x354];
} AUCTION_SLOT;

int cut_RandMod(int a);
void SelectTextureSet(int a, int b, int c, int d);

void d2_CenterForm(int dlg, int a);
void cut_WaitTicks(int a);
int gm_GetGuildHall(int a);
void cm_SendSetGebBesitzer(int a, int b, int c);

#if defined(REBREW_GOLD)
void* cut_CreateCharacterIfActive(char* name, float* b);
#define cut_CreateCharacterAtPosition cut_CreateCharacterIfActive
#endif

/* ADDRESS: GOLDTL 0x004e33a0 */
/* ADDRESS: GOLDDETL 0x004cfdb0 */
/* ADDRESS: GOLDDE 0x004e1a80 */
void cut_RunAuction(char* arg_c)
{
	int* arg;
	int i;
	int best;
	int bidCount;
	Building4e33a0* proto;
	int other;
	int found;
	int foundName;
	int variant;
	int script;
	int npc;
	int who;
	int* bidPtr;
	void* npc2;
	char temp[0x200];
	char line[0x40];
	char name[0x40];
	int objs[8];
	int bidders[8];
	AUCTION_BIDS bids;
	int escBehavior;
	float bid[4];
	int auctioneer;
	int bank_comments;
	int bank_intro;
	int dlg;
	int start;
	int done;
	int besti;
	int building;
	char label[3];
	int bank_bids;
	int round;
	int result;

	arg = (int*) arg_c;
	building = (int) gm_StartFilteredEntitySearch(1, 1, arg[0x7c / 4]);
	besti = -1;
	bid[0] = 0.0f;
	bid[1] = 0.0f;
	bid[2] = 0.0f;
	bid[3] = 0.0f;
	result = cut_RandMod(3);
	msx_StartMusicIfAllowed(0);
	if (building == 0) {
		return;
	}
	proto = &((Building4e33a0*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) building];
	if (proto->kind == 0x0b) {
		sprintf(name, str_fmt_s, "WALDSTUECK");
	}
	else if (proto->kind == 0x0d) {
		sprintf(name, str_fmt_s, "MINE");
	}
	else if (proto->kind == 0x0c) {
		sprintf(name, str_fmt_s, "STEINBRUCH");
	}
	else {
		return;
	}
	bids.price = arg[0x80 / 4];
	bids.auctioneer = arg[0x7c / 4];
	bids.count = *(unsigned char*) (((char*) arg) + 0x30);
	for (i = 0; i < *(unsigned char*) (((char*) arg) + 0x30); i++) {
		bids.states[i] = 0;
		bidders[i] = (int) gm_LookupEntityRecordById(arg[0x34 / 4 + i]);
		bids.states[i] = bidders[i] != 0 ? 0 : -1;
		bids.ids[i] = arg[0x34 / 4 + i];
	}
	for (; i < 8; i++) {
		bids.states[i] = 0;
		bids.ids[i] = -1;
		bidders[i] = 0;
	}
	bank_intro = (int) sb_LoadLocalizedSampleBankIfAllowed("VERSTEIGERUNG_INTRO.sbf", 0);
	bank_bids = (int) sb_LoadLocalizedSampleBankIfAllowed("VERSTEIGERUNG_GEBOTE.sbf", 0);
	bank_comments = (int) sb_LoadLocalizedSampleBankIfAllowed("VERSTEIGERUNG_KOMMENTARE.sbf", 0);
	cut_StartSceneCutscene("Versteigerung.ed3");
	npc = (int) d3_FindSceneObject(0, 0x40, 0, "ub_STAFELEI");
	if (npc != 0) {
		if (proto->kind == 0x0b) {
			SelectTextureSet(npc, *(int*) ((char*) npc + 0x1cc), 0, 1);
		}
		else if (proto->kind == 0x0c) {
			SelectTextureSet(npc, *(int*) ((char*) npc + 0x1cc), 1, 1);
		}
		else if (proto->kind == 0x0d) {
			SelectTextureSet(npc, *(int*) ((char*) npc + 0x1cc), 2, 1);
		}
	}
	if (result == 0) {
		result = -5;
		sprintf(line, str_fmt_s, "buerger3_DICKER");
		sprintf(label, str_fmt_s, "M1");
	}
	else if (result == 1) {
		result = -4;
		sprintf(line, str_fmt_s, "wirt2_DICKER");
		sprintf(label, str_fmt_s, "M2");
	}
	else {
		result = -2;
		sprintf(line, str_fmt_s, "buergerin2_FRAU");
		sprintf(label, str_fmt_s, "W1");
	}
	npc = (int) d3_FindSceneObject(0, 0x100, 0, "dummy_AUKTIONATOR");
	if (npc != 0) {
		d3_TransformPoint((char*) npc, (char*) (npc + 0x4c), bid);
	}
	auctioneer = (int) cut_CreateCharacterAtPosition(line, bid);
	if (auctioneer != 0) {
		ch_SetToDummy((char*) auctioneer, (char*) npc);
		strcpy((char*) auctioneer + 8, "Auktionator");
		strcpy(*(char**) ((char*) auctioneer + 0x34), "Auktionator");
	}
	for (i = 0; i < *(unsigned char*) (((char*) arg) + 0x30); i++) {
		sprintf(temp, "dummy_RP_%02i", i);
		npc2 = d3_FindSceneObject(0, 0x100, 0, temp);
		if (npc2 != 0) {
			d3_TransformPoint((char*) npc2, (char*) ((int) npc2 + 0x4c), bid);
		}
		who = bidders[i];
		if (who != 0 && (foundName = (int) gm_SelectEntityHeadSet(*(unsigned short*) who)) != 0) {
			sprintf(temp, str_fmt_s, (char*) (foundName + 4));
		}
		else {
			foundName = cut_RandMod(3);
			if (foundName == 1) {
				strcpy(temp, "buerger_MANN");
			}
			else if (foundName == 2) {
				strcpy(temp, "buerger2_MANN");
			}
			else {
				strcpy(temp, "handwerker3_MANN");
			}
		}
		if (who != 0) {
			objs[i] = (int) cut_CreateCharacterAtPosition(temp, bid);
			ch_SetToDummy((char*) objs[i], (char*) npc2);
		}
		else {
			objs[i] = 0;
		}
	}
	escBehavior = (int) evt_StartGfxScript("cutscenes\\auktion\\behavior_auktionator.esc", "");
	script = (int) evt_StartGfxScript("cutscenes\\auktion\\Enterfly_auktion.esc", "");
	sprintf(temp, "_VERSTEIGERUNG_INTRO_%s_00", label);
	d3snd_QueueSoundIfAllowed(-7, bank_intro, temp, -1, 0);
	sprintf(temp, "_VERSTEIGERUNG_INTRO_%s", name);
	variant = cut_RandMod(3);
	d3snd_QueueSoundIfAllowed(result, bank_intro, temp, variant, 500);
	dlg = (int) d2_LoadForm(0, 0, "cutscenes\\pacht_main");
	if (cut_SkipMode != 0) {
		d2_SetFormVisibility(dlg, 0);
	}
	d2_CenterForm(dlg, 3);
	d2_SetForm(dlg, 0);
	io_AppendText((void*) 0x1aa2, (void*) building, (void*) bids.price);
	cut_WaitForScript(script);
	for (round = 0, done = 0; round < 5; round++) {
		if (done != 0) {
			break;
		}
		start = 10 - round;
		best = 0;
		bidCount = 0;
		bids.countdown = start;
		cut_RunTurnRound((unsigned char*) arg, (int) bids.states);
		if (start > 6 && cut_RandMod(3) != 0) {
			d3snd_QueueSoundIfAllowed(
				cut_RandMod(4) != 0 ? -4 : -2,
				bank_comments,
				"_VERSTEIGERUNG_KOMMENTARE",
				cut_RandMod(6),
				cut_RandMod(0x200) + 0x32
			);
		}
		for (i = 0; i < *(unsigned char*) (((char*) arg) + 0x30); i++) {
			if (((AUCTION_SLOT*) ((char*) cutscene_Workspace.cut_ParticipantSlots + 0x94))[i].active != 0 &&
				bidders[i] != 0) {
				bids.states[i] = ((AUCTION_SLOT*) ((char*) cutscene_Workspace.cut_ParticipantSlots + 0x94))[i].bid;
				if (best < bids.states[i]) {
					best = bids.states[i];
					besti = i;
					bids.price = bids.states[besti];
				}
				bidCount++;
			}
			else {
				bids.states[i] = -1;
			}
		}
		if (bidCount < 2) {
			done = 1;
		}
		else if (start > 6) {
			if (bidCount < *(unsigned char*) (((char*) arg) + 0x30) >> 1) {
				d3snd_QueueSoundIfAllowed(result, bank_bids, "_VERSTEIGERUNG_GEBOTE", cut_RandMod(4) + 2, 250);
			}
			else {
				d3snd_QueueSoundIfAllowed(result, bank_bids, "_VERSTEIGERUNG_GEBOTE", cut_RandMod(2), 250);
			}
			bids.price += 0x20;
			d2_SetForm(dlg, 0);
			io_AppendText(
				(void*) 0x1aa3,
				(void*) building,
				(void*) (round + 2),
				(void*) 5,
				(void*) bidCount,
				(void*) bids.states[besti]
			);
		}
		cut_WaitTicks(5);
	}
	if (besti > -1) {
		int price;
		int time;

		bidPtr = &bids.states[besti];
		price = *bidPtr;
		time = gm_ClockTimestampNow.a;
		d3snd_QueueSoundIfAllowed(result, bank_bids, "_VERSTEIGERUNG_GEBOTE", 6, 200);
		d2_SetForm(dlg, 0);
		who = bidders[besti];
		io_AppendText((void*) 0x1aa4, (void*) (*(unsigned short*) who), (void*) bids.price);
		if (arg[3] == ((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id) {
			found = 0;
			for (i = 0; i < 0x300; i++) {
				if (*((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + i * 0x21c + 0x166) == 0x0b) {
					found = (int) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + i * 0x21c);
					break;
				}
			}
			cm_BeginPacketFieldDelta((char*) building, *(int*) ((char*) building + 1));
			cm_AppendPacketFieldDelta(4, 1, 0x69, &price);
			cm_AppendPacketFieldDelta(4, 1, 0x6d, &time);
			cm_RequestChangeAttribute();
			cm_SendSetGebBesitzer(
				*(int*) ((char*) building + 1),
				*(int*) (gm_CityEntity + 4),
				*(int*) ((char*) who + 4)
			);
			other = gm_GetGuildHall(1);
			other = gm_QueryEntities(*(int*) ((char*) other + 0x5d), 2, 6, 0, 0x115);
			if (who == found) {
				cm_RequestTransferCurrencyNoKill(
					*(int*) ((char*) other + 2),
					*(int*) ((char*) who + 4),
					0,
					(*bidPtr * 0.9f)
				);
			}
			else if (found != 0) {
				cm_RequestTransferCurrencyNoKill(
					*(int*) ((char*) other + 2),
					*(int*) ((char*) who + 4),
					0,
					(*bidPtr * 0.9f)
				);
				cm_RequestTransferCurrencyNoKill(
					((ENTITY_SLOT*) found)->entity_id.s32,
					*(int*) ((char*) who + 4),
					0,
					(*bidPtr * 0.1f)
				);
			}
			else {
				cm_RequestTransferCurrencyNoKill(*(int*) ((char*) other + 2), *(int*) ((char*) who + 4), 0, *bidPtr);
			}
		}
	}
	else {
		d3snd_QueueSoundIfAllowed(result, bank_bids, "_VERSTEIGERUNG_GEBOTE", 7, 200);
		d2_SetForm(dlg, 0);
		io_AppendText((void*) 0x1aa5, (void*) building);
		if (arg[3] == ((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id) {
			cm_SendSetGebBesitzer(
				*(int*) ((char*) building + 1),
				*(int*) (gm_CityEntity + 4),
				*(int*) (gm_CityEntity + 4)
			);
		}
	}
	d3snd_QueueSoundIfAllowed(result, bank_bids, "_VERSTEIGERUNG_GEBOTE", 8, 500);
	cut_WaitForScript((int) evt_StartGfxScript("cutscenes\\auktion\\Auktion_Outro.esc", ""));
	d2_DestroyForm(dlg);
	cut_FadeToBlack();
	evt_StopScriptIfActive(escBehavior);
	cut_WaitForScript(escBehavior);
	for (i = 0; i < *(unsigned char*) ((char*) arg + 0x30); i++) {
		if (objs[i] != 0) {
			cut_DestroyActiveCharacter(objs[i]);
		}
	}
	if (auctioneer != 0) {
		cut_DestroyActiveCharacter(auctioneer);
	}
	cut_CleanupCutscene();
	d3snd_StopTrackedVoices();
	cut_UnloadSampleBank((char*) (bank_intro));
	cut_UnloadSampleBank((char*) (bank_bids));
	cut_UnloadSampleBank((char*) (bank_comments));
	msx_RestoreMusicIfAllowed();
}

/* --- cut_RunAuctionBidDialog.c --- */

int gm_AccumulateTyped2(char*);
void d2_ClampAmountToRange(int, int, int, int*);
int gm_AmountToUnits(int, unsigned char);
int gm_ConvertUnitsToAmount(char*, unsigned char);

/* ADDRESS: GOLDTL 0x004e3de0 */
/* ADDRESS: GOLD 0x004e24c0 */
/* ADDRESS: GOLDDETL 0x004d07f0 */
/* ADDRESS: GOLDDE 0x004e24c0 */
void cut_RunAuctionBidDialog(char* a, int* b)
{
	int i;
	int val;
	int cap;
	int max;
	int lo;
	int hi;
	int dlg;
	int w;
	int bar;
	int x;
	char* o;
	char* t;

	*(int*) (a + 0x98) = 0;
	for (i = 0; i < b[0x12]; i++) {
		if (b[9 + i] == *(int*) (a + 0x10)) {
			break;
		}
	}
	if (i >= b[0x12]) {
		return;
	}
	if (b[i] == -1) {
		return;
	}
	*(int*) (a + 0x94) = b[8];
	gm_StartFilteredEntitySearch(1, 1, b[0x11]);
	val = b[8];
	o = gm_LookupEntityRecordById(*(int*) (a + 0x10));
	if (o == 0) {
		return;
	}
	cap = gm_AccumulateTyped2(o);
	d2_ClampAmountToRange(val, cap, 0x20, &max);
	lo = gm_AmountToUnits(val, gm_ActiveTownIndex);
	hi = gm_AmountToUnits(max, gm_ActiveTownIndex);
	if (cap < val) {
		return;
	}
	dlg = d2_LoadForm(0, 0, "cutscenes\\pacht");
	d2_CenterForm(dlg, 3);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	d2_SetForm(dlg, 0);
	t = (char*) io_AppendText((char*) (0x1aa6), gm_ActiveTownIndex);
	io_AppendText((char*) (0x1aa7));
	w = d2_GetWindowListItem(dlg, 0, (int) t);
	d2_SetElementValue(w, lo, hi, lo);
	bar = d2_AddWindowValueGauge((CUT_WIN_WIDTH - 0x12c) / 2 - 8, 8, 0x12c, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
	d2_UpdateProgressBar(bar, 0x5dc, 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	while (main_RunFrameLoop((int) cut_RunAuctionBidDialog, cut_EventLoopFlags) != 0) {
		if (d2_UpdateProgressBar(bar, 0, 0) == 0) {
			d2_DialogCloseRequested = 1;
		}
		else {
			x = d2_MouseInputTables.d2_DialogButtonAction;
			if (x != -1) {
				d2_DialogCloseRequested = 1;
				if (x != 1 && x == CUT_OK_ACTION) {
					*(int*) (a + 0x98) = 1;
					*(int*) (a + 0x94) = gm_ConvertUnitsToAmount((char*) d2_GetControlValue(w), gm_ActiveTownIndex);
				}
			}
		}
	}
	d2_DestroyForm(dlg);
}

/* --- cut_HandleAuctionEvent.c --- */
float cut_RandFloat(void);

/* ADDRESS: GOLDTL 0x004e3ff0 */
/* ADDRESS: GOLDDETL 0x004d0a00 */
/* ADDRESS: GOLDDE 0x004e26d0 */
void cut_HandleAuctionEvent(char* participant, int* bidCtx)
{
	int i;
	int val;
	int n;
	float fv;
	float f1;
	float f2;
	char* o;

	*(int*) (participant + 0x98) = 0;
	for (i = 0; i < bidCtx[0x12]; i++) {
		if (bidCtx[9 + i] == *(int*) (participant + 0x10)) {
			break;
		}
	}
	if (i >= bidCtx[0x12]) {
		return;
	}
	if (bidCtx[i] == -1) {
		return;
	}
	*(int*) (participant + 0x94) = bidCtx[8];
	gm_StartFilteredEntitySearch(1, 1, bidCtx[0x11]);
	val = bidCtx[8];
	o = gm_LookupEntityRecordById(*(int*) (participant + 0x10));
	if (o == 0) {
		return;
	}
	fv = (val + bidCtx[0x13] * 32000);
	f1 = cut_RandFloat() / 6.0f + 0.3f;
	n = (f1 * gm_AccumulateTyped2(o) < fv ? (f2 = cut_RandFloat() / 6.0f + 0.3f, f2 * gm_AccumulateTyped2(o)) : fv);
	if (n < val) {
		return;
	}
	if (!(cut_RandFloat() > (float) val / n)) {
		return;
	}
	if (n > val * 2) {
		n = val * 2;
	}
	n -= val;
	*(int*) (participant + 0x98) = 1;
	n = ((float) val + ((unsigned int (*)(int)) cut_RandMod)(n) * (bidCtx[0x13] * 0.1f));
	*(int*) (participant + 0x94) = n % 32 + n;
}

/* --- he_salon_scenes.c --- */

void cut_WaitTicks(int);

#ifdef REBREW_GOLD
extern char* d2_GoldUiDrawingSurface;
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
/* Shows the cleared screen: copies it to the back surface, runs one frame and copies it back. */
#define PRESENT_CLEARED_SCREEN()                                                                                       \
	d2_BlitSurfaceToSurface(                                                                                           \
		0,                                                                                                             \
		0,                                                                                                             \
		d2_ViewportWidth,                                                                                              \
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),                                                   \
		d2_ScreenSurface,                                                                                              \
		0,                                                                                                             \
		0,                                                                                                             \
		(int) d2_GoldUiDrawingSurface                                                                                  \
	);                                                                                                                 \
	main_RunFrameLoop(0, 0x86);                                                                                        \
	d2_BlitSurfaceToSurface(                                                                                           \
		0,                                                                                                             \
		0,                                                                                                             \
		d2_ViewportWidth,                                                                                              \
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),                                                   \
		(int) d2_GoldUiDrawingSurface,                                                                                 \
		0,                                                                                                             \
		0,                                                                                                             \
		d2_ScreenSurface                                                                                               \
	);
#define SCENE_CONTEXT_STRIDE 0x3e0
#define SCENE_BUSY_FLAGS (d3_SceneCtxData.d3_Universes + 0x3d5)
#else
#define PRESENT_CLEARED_SCREEN()
#define SCENE_CONTEXT_STRIDE 0x3dc
#define SCENE_BUSY_FLAGS ((char*) ((char*) &d3_SceneCtxData.d3_Universes + 0x3d5))
#endif

extern unsigned char* cut_BlackFadeOverlay;
extern int he_SalonSceneFlags;

unsigned char* d2_StartScreenFade(
	int left,
	int top,
	int width,
	int height,
	char* textureName,
	int duration_ticks,
	int fade_flags
);
int gm_CheckEntityType(unsigned char*);
void init_LoadGebaeudeScene(int);
void init_LoadObjektScene(int objectTypeIndex);
void d3_SelectSceneContext(int, int);
void d3_InflateUniverse(char);

/* ADDRESS: GOLD 0x004e2860 */
/* ADDRESS: GOLDTL 0x004e4180 */
/* ADDRESS: GOLDDETL 0x004d0b90 */
/* ADDRESS: GOLDDE 0x004e2860 */
void he_RunSalonEvent(char* event)
{
	int* m;
	void* dyn;
	int fallback;
	int i;

	m = (int*) event;
	fallback = 0;
	msx_StartMusicIfAllowed(0);
	gm_ResolveEntityById(&dyn, 0, 0, m[5]);
	if (dyn != 0) {
		cut_SwitchEntityScene(dyn, 0x17);
	}
	else {
		fallback = 1;
		cut_StartSceneCutscene("ob_SALON.ed3");
	}
	cut_WaitTicks(5);
	for (i = 0; i < 4; i++) {
		if (m[14 + i] != -1) {
			cm_RequestCopyEntityData(m[13], m[14 + i], 0xa, 1);
			cm_RequestCopyEntityData(m[14 + i], m[13], 0xa, 1);
		}
	}
	if (fallback) {
		cut_FadeToBlack();
		cut_CleanupCutscene();
	}
	msx_RestoreMusicIfAllowed();
}

/* ADDRESS: GOLDTL 0x004e4230 */
/* ADDRESS: GOLDDETL 0x004d0c40 */
/* ADDRESS: GOLD 0x004e2910 */
/* ADDRESS: GOLDDE 0x004e2910 */
void cut_SwitchEntityScene(unsigned char* entity, unsigned int sceneId)
{
	int flags;

	if (cut_SkipMode) {
		return;
	}
	if ((d2_VisitedBuilding == entity && ((BUILDING_RECORD*) entity)->interior_object_id == sceneId) ||
		(d2_InteriorBuilding == entity && ((BUILDING_RECORD*) entity)->interior_object_id == sceneId)) {
		if (*((unsigned char*) cut_ActiveCutscene + 0x26) & 0x20) {
			d2_ClearSurface(d2_ScreenSurface);
			PRESENT_CLEARED_SCREEN()
		}
		if (cut_BlackFadeOverlay) {
			d2_ReleaseOverlaySprite(cut_BlackFadeOverlay);
			cut_BlackFadeOverlay = 0;
			d2_StartScreenFade(
				0,
				0,
				d2_ViewportWidth,
				(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
				"BLACK",
				0x5a,
				0xa
			);
		}
	}
	else {
		if (gm_QueryEntities(((BUILDING_RECORD*) entity)->object_list_head.s32, 1, 0, sceneId)) {
			if (!gm_CheckEntityType(entity)) {
				if (init_SceneContextIndices[sceneId] != -2) {
					if (init_SceneContextIndices[sceneId] == -1 ||
						SCENE_BUSY_FLAGS[init_SceneContextIndices[sceneId] * SCENE_CONTEXT_STRIDE]) {
						init_LoadObjektScene(sceneId);
					}
					d3_SelectSceneContext(init_SceneContextIndices[sceneId], 0);
					d3_UpdateBuildingView(entity, sceneId);
				}
			}
			else {
				if (d3_BuildingCategorySceneIndices[((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*entity]
														.category]) {
					if (d3_BuildingCategorySceneIndices
								[((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*entity].category] == -1 ||
						SCENE_BUSY_FLAGS
							[d3_BuildingCategorySceneIndices
								 [((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*entity].category] *
							 SCENE_CONTEXT_STRIDE]) {
						init_LoadGebaeudeScene(
							((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*entity].category
						);
					}
					d3_SelectSceneContext(
						d3_BuildingCategorySceneIndices
							[((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*entity].category],
						0
					);
					d3_UpdateBuildingView(entity, 0xfd);
				}
			}
		}
		flags = d3_UniverseStateFlags;
		if (flags) {
			he_SalonSceneFlags = flags;
			d3_InflateUniverse(flags & 0xfd);
			he_SalonSceneFlags &= 0xfffffffd;
		}
		if (*((unsigned char*) cut_ActiveCutscene + 0x26) & 0x20) {
			d2_ClearSurface(d2_ScreenSurface);
			PRESENT_CLEARED_SCREEN()
		}
		if (cut_BlackFadeOverlay) {
			d2_ReleaseOverlaySprite(cut_BlackFadeOverlay);
			cut_BlackFadeOverlay = 0;
			d2_StartScreenFade(
				0,
				0,
				d2_ViewportWidth,
				(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
				"BLACK",
				0x5a,
				0xa
			);
		}
	}
}

/* --- d3_ApplyDisplayFlags.c --- */
#if !defined(REBREW_GOLD)

void d3_ApplyDisplayFlags(void)
{
	void* p;

	p = *(void**) &he_SalonSceneFlags;
	if (p != 0) {
		d3_DeflateUniverse((int) p);
	}
}
#endif

/* --- d2_SetFormVisibilityIfAllowed.c --- */

void d2_SetFormVisibility(int k, int flag);

/* ADDRESS: GOLD 0x004e2bd0 */
/* ADDRESS: GOLDTL 0x004e4450 */
/* ADDRESS: GOLDDETL 0x004d0e40 */
/* ADDRESS: GOLDDE 0x004e2bd0 */
void d2_SetFormVisibilityIfAllowed(int k, int flag)
{
	if (cut_SkipMode != 0) {
		*(float*) &flag = 0.0f;
	}
	d2_SetFormVisibility(k, flag);
}

/* --- cut_PlayEventScript.c --- */

int evt_RunScript(void* script);

/* ADDRESS: GOLDTL 0x004e4470 */
/* ADDRESS: GOLDDETL 0x004d0e60 */
/* ADDRESS: GOLDDE 0x004e2bf0 */
/* ADDRESS: GOLD 0x004e2bf0 */
int cut_PlayEventScript(const char* a)
{
	EVT_SCRIPT_RECORD* p;

	p = 0;
	if (cut_SkipMode == 0) {
		p = (void*) evt_LoadGfxScript(a);
		if (p != 0) {
			evt_RunScript(p);
			return p->f_100;
		}
	}
	return 0;
}

/* --- evt_StartGfxScript.c --- */

void evt_RunScriptLine(char*, int);

/* ADDRESS: GOLDDETL 0x004d0ea0 */
/* ADDRESS: GOLDDE 0x004e2c30 */
int evt_StartGfxScript(const char* scriptPath, const char* args)
{
	char* p;

	if (cut_SkipMode == 0) {
		p = evt_LoadGfxScript(scriptPath);
		if (p != 0) {
			evt_RunScriptLine((char*) p, (int) args);
			return *(int*) (p + 0x100);
		}
	}
	return 0;
}

/* --- cut_WaitForScript.c --- */

/* ADDRESS: GOLDDETL 0x004d0ee0 */
/* ADDRESS: GOLDDE 0x004e2c70 */
void cut_WaitForScript(int scriptId)
{
	if (cut_SkipMode == 0 && main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000) != 0) {
		while (evt_FindScriptById(scriptId) != 0 && main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000) != 0) {
		}
	}
}

/* --- cut_WaitForScriptOrInput.c --- */

/* ADDRESS: GOLDDETL 0x004d0f30 */
/* ADDRESS: GOLDDE 0x004e2cc0 */
int cut_WaitForScriptOrInput(int id, void* cb, int* arg)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	if (main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000) == 0) {
		return 0;
	}
	do {
		if (evt_FindScriptById(id) == 0) {
			return 0;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			if (cb != 0) {
				return ((int (*)(int*)) cb)(arg);
			}
			return 1;
		}
	} while (main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000) != 0);
	return 0;
}

/* --- cut_WaitForScriptExit.c --- */

/* ADDRESS: GOLDDETL 0x004d0fb0 */
/* ADDRESS: GOLDDE 0x004e2d40 */
void cut_WaitForScriptExit(int script_id)
{
	if (cut_SkipMode == 0 && main_RunFrameLoop(0, 0x79706) != 0) {
		while (evt_FindScriptById(script_id) != 0 && main_RunFrameLoop(0, 0x79706) != 0) {
		}
	}
}

/* --- evt_StopScriptIfActive.c --- */

void evt_RequestScriptExit(void*);

/* ADDRESS: GOLDDETL 0x004d1000 */
/* ADDRESS: GOLDDE 0x004e2d90 */
void evt_StopScriptIfActive(int scriptId)
{
	void* p;

	if (*(int*) ((char*) &cut_SkipMode) != 0) {
		return;
	}
	p = (void*) evt_FindScriptById(scriptId);
	if (p != 0) {
		evt_RequestScriptExit(p);
	}
}

/* --- cut_ExitPendingEvtScripts.c --- */
typedef struct {
	char pad[0x100];
	int id;
	int state;
	char mid[0x1c];
	unsigned char flags;
	char tail[0xb73];
} Obj;
/* SIZE 0xc98 */

/* ADDRESS: GOLDDETL 0x004d1030 */
/* ADDRESS: GOLDDE 0x004e2dc0 */
int cut_ExitPendingEvtScripts(void)
{
	int i;
	Obj* o;

	for (i = 0; i < 128; i++) {
		o = &((Obj*) evt_ScriptSlots)[i];
		if (o->id != -1 && (o->flags & 1) != 0 && o->state == -2) {
			evt_RequestScriptExit(o);
		}
	}
	return 0;
}

/* --- cut_WaitForPendingScripts.c --- */

__inline static int any_pending(void)
{
	int i;

	for (i = 0; i < 128; i++) {
		if (((Obj*) evt_ScriptSlots)[i].id != -1 && ((Obj*) evt_ScriptSlots)[i].state == -2) {
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004e4680 */
/* ADDRESS: GOLDDETL 0x004d1070 */
/* ADDRESS: GOLDDE 0x004e2e00 */
void cut_WaitForPendingScripts(void)
{
	while (main_RunFrameLoop(0, 0x79706) != 0) {
		if (!any_pending()) {
			return;
		}
	}
}

/* --- d3_FormatObjectLodDebugInfo.c --- */
#if !defined(REBREW_GOLD)

int sprintf(char* buf, const char* fmt, ...);

char d3_FormatObjectLodDebugInfo(void* context)
{
	char buf[0x100];

	sprintf(
		buf,
		"Name: %s    active_lod: %x    fl.type: %i   fl.oldtype: %i ",
		context,
		*(int*) ((char*) context + 0x1cc),
		*(int*) ((char*) context + 0x218),
		*(int*) ((char*) context + 0x21c)
	);
	return 1;
}
#endif

/* --- d3_FinalizeLodDebugInfoNoop.c --- */
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004e4720 */
void d3_FinalizeLodDebugInfoNoop(void)
{
}
#endif

/* --- cut_StartSceneCutscene.c --- */
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/Units/d3/d3_floor.h"
#define CUT_FLOOR D3_FLOOR_GOLD
#define FLOOR_FLAGS renderFlags.u8
#define CUT_BACK_SURFACE (*(int*) &d2_GoldUiDrawingSurface)
void d3_SetFloorTextureResolution(unsigned int resolution);
#else
#include "Develop/Units/d3/d3_floor.h"
#define CUT_FLOOR D3_FLOOR_TL
#define FLOOR_FLAGS renderFlags
#endif

typedef void (*CutsceneUiCallback)(char*, int, char*, int);

int d3_FindFreeSceneContext(void);

void d3_ApplySceneLightingPreset(void);

/* ADDRESS: GOLDTL 0x004e4730 */
/* ADDRESS: GOLD 0x004e2e60 */
/* ADDRESS: GOLDDE 0x004e2e60 */
/* ADDRESS: GOLDDETL 0x004d10d0 */
void cut_StartSceneCutscene(char* sceneName)
{
	char buf[0x80];
	char* ui;
	int n;

	if (cut_SkipMode != 0) {
		return;
	}
	{
		int s;

		s = d3_FindFreeSceneContext();
		d3_SelectSceneContext(s, 0);
		sprintf(buf, "scenes/*%s", sceneName);
		d3_LoadScene(buf, 0, 0);
		d3_SelectSceneContext(0, 1);
		d3_SelectSceneContext(s, 0);
	}
	if (((char*) d3_CurrentFloor) != 0) {
		if ((*(char*) (&io_GameOptions.d3_TerrainDetailSetting)) == 0) {
			n = 2;
			((CUT_FLOOR*) d3_CurrentFloor)->FLOOR_FLAGS = (((CUT_FLOOR*) d3_CurrentFloor)->FLOOR_FLAGS & 0xeb) | 8;
#ifdef REBREW_GOLD
			d3_SetFloorTextureResolution(0x40);
#endif
		}
		else {
			n = 1;
			((CUT_FLOOR*) d3_CurrentFloor)->FLOOR_FLAGS = (((CUT_FLOOR*) d3_CurrentFloor)->FLOOR_FLAGS & 0xe7) | 4;
#ifdef REBREW_GOLD
			d3_SetFloorTextureResolution(0x40);
#endif
		}
#ifdef REBREW_GOLD
		d3_SetFloorRenderMode((int) d3_CurrentFloor, n >> 1, 1);
#else
		d3_SetFloorDetailLevel(((char*) d3_CurrentFloor), n >> 1, 1);
#endif
	}
	if ((((char*) cut_ActiveCutscene)[0x26] & 0x20) != 0) {
		d2_ClearSurface(d2_ScreenSurface);
#ifdef REBREW_GOLD
		d2_BlitSurfaceToSurface(
			0,
			0,
			d2_ViewportWidth,
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
			d2_ScreenSurface,
			0,
			0,
			CUT_BACK_SURFACE
		);
		main_RunFrameLoop(0, 0x86);
		d2_BlitSurfaceToSurface(
			0,
			0,
			d2_ViewportWidth,
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
			CUT_BACK_SURFACE,
			0,
			0,
			d2_ScreenSurface
		);
#endif
	}
	if (gm_GetSeason(&(*(int*) &gm_ClockTimestampNow)) == 3) {
		d3_ApplySceneLightingPreset();
	}
	evt_ActiveContextId = -2;
	cut_SceneCutsceneDepth++;
	if (((char*) d3_ActiveScene) != 0) {
		ui = *(char**) (((char*) d3_ActiveScene) + 0x3c8);
		if (ui != 0 && *(CutsceneUiCallback*) (ui + 0x210) != 0) {
			(*(CutsceneUiCallback*) (ui + 0x210))(((char*) d3_ActiveScene), 4, ui + 0x214, 0);
		}
	}
	cut_SceneScriptId = evt_LastGfxScriptId;
	d3_PrecacheAllSceneTextures(1);
	if ((*(int*) &cut_BlackFadeOverlay) != 0) {
		d2_ReleaseOverlaySprite((void*) (*(int*) &cut_BlackFadeOverlay));
		(*(int*) &cut_BlackFadeOverlay) = 0;
	}
	d2_StartScreenFade(
		0,
		0,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		"BLACK",
		0x5a,
		0xa
	);
}

/* --- cut_FadeToBlack.c --- */

/* ADDRESS: GOLDTL 0x004e48b0 */
/* ADDRESS: GOLDDETL 0x004d1250 */
/* ADDRESS: GOLD 0x004e3060 */
/* ADDRESS: GOLDDE 0x004e3060 */
void cut_FadeToBlack(void)
{
	if (cut_SkipMode == 0) {
		cut_BlackFadeOverlay = d2_StartScreenFade(
			0,
			0,
			d2_ViewportWidth,
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
			"BLACK",
			0x5a,
			1
		);
		while ((*cut_BlackFadeOverlay & 4) == 0) {
			main_RunFrameLoop(0, cut_EventLoopFlags | 0x80);
		}
	}
}

/* --- cut_CleanupCutscene.c --- */

typedef void (*hook_4e4910)(char*, int, char*, int);

void d3sm_Destroy(char*);
void d3_FreeObjectAnimation(void*);

/* ADDRESS: GOLDTL 0x004e4910 */
/* ADDRESS: GOLDDETL 0x004d12b0 */
/* ADDRESS: GOLDDE 0x004e30c0 */
void cut_CleanupCutscene(void)
{
	char* w;
	char* ui;

	if (cut_SkipMode != 0) {
		return;
	}
	if (cut_SceneCutsceneDepth <= 0) {
		return;
	}
	if (cut_SceneScriptId != -1) {
		w = evt_FindScriptById(cut_SceneScriptId);
		if (w != 0) {
			evt_RequestScriptExit(w);
		}
	}
	if (((char*) d3_ActiveScene) != 0) {
		ui = *(char**) (((char*) d3_ActiveScene) + 0x3c8);
		if (ui != 0 && *(hook_4e4910*) (ui + 0x294) != 0) {
			(*(hook_4e4910*) (ui + 0x294))(((char*) d3_ActiveScene), 5, ui + 0x298, 0);
		}
	}
	if (evt_LastGfxScriptId != -1) {
		for (w = evt_FindScriptById(evt_LastGfxScriptId); w != 0 && (w[0x124] & 1) != 0;
			 w = evt_FindScriptById(evt_LastGfxScriptId)) {
			main_RunFrameLoop(0, cut_EventLoopFlags | 0x80);
		}
	}
	cut_ExitPendingEvtScripts();
	cut_WaitForPendingScripts();
	if (cut_SceneScriptId != -1) {
		for (w = evt_FindScriptById(cut_SceneScriptId); w != 0 && (w[0x124] & 1) != 0;
			 w = evt_FindScriptById(cut_SceneScriptId)) {
			main_RunFrameLoop(0, cut_EventLoopFlags | 0x80);
		}
	}
	if (*(int*) (((char*) d3_ActiveScene) + 0xb0) != 0) {
		d3sm_Destroy(*(char**) (((char*) d3_ActiveScene) + 0xb0));
		*(int*) (((char*) d3_ActiveScene) + 0xb0) = 0;
	}
	d3_FreeObjectAnimation(d3_ActiveCamera);
	d3_ActiveCameraAnimation = 0;
	d3_CameraAnimating = 0;
	d3_ClearSceneState();
	cut_SceneCutsceneDepth--;
}

/* --- cut_UpdateClock.c --- */

/* ADDRESS: GOLDTL 0x004e4a60 */
/* ADDRESS: GOLDDETL 0x004d1400 */
/* ADDRESS: GOLDDE 0x004e3210 */
void cut_UpdateClock(void)
{
	cut_ClockExpired = cut_CurrentTick > cut_ClockDeadline;
	cut_CurrentTick++;
}

/* --- cut_CreateCharacterAtPosition.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDDETL 0x004d1420 */
char* cut_CreateCharacterAtPosition(char* resource, float* position)
{
	if (*&cut_SkipMode != 0) {
		return 0;
	}
	return ch_CreateAtPosition(resource, position);
}
#else
/* ADDRESS: GOLD 0x004e3230 */
/* ADDRESS: GOLDDE 0x004e3230 */
void* cut_CreateCharacterIfActive(char* resource, float* position)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	return ch_CreateAtPosition(resource, position);
}
#endif

/* --- cut_DestroyActiveCharacter.c --- */

/* ADDRESS: GOLDDETL 0x004d1440 */
/* ADDRESS: GOLDDE 0x004e3250 */
int cut_DestroyActiveCharacter(int obj)
{
	if (cut_SkipMode != 0) {
		return 1;
	}
	return ch_DestroyCharacter((char*) obj);
}

/* --- sb_LoadSampleBankIfAllowed.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x004e4ac0 */
int sb_LoadSampleBankIfAllowed(void)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	return sb_LoadSampleBank();
}
#endif

/* --- sb_LoadLocalizedSampleBankIfAllowed.c --- */

/* ADDRESS: GOLD 0x004e3270 */
/* ADDRESS: GOLDTL 0x004e4ae0 */
/* ADDRESS: GOLDDETL 0x004d1460 */
/* ADDRESS: GOLDDE 0x004e3270 */
int sb_LoadLocalizedSampleBankIfAllowed(char* name, int mode)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	return sb_LoadLocalizedSampleBank(name, mode);
}

/* --- cut_UnloadSampleBank.c --- */
/* ADDRESS: GOLD 0x004e3290 */
/* ADDRESS: GOLDDETL 0x004d1480 */
/* ADDRESS: GOLDDE 0x004e3290 */
int cut_UnloadSampleBank(char* bank)
{
	if (*&cut_SkipMode != 0) {
		return 0;
	}
	return sb_ReleaseSampleBank(bank);
}

/* --- d3snd_PlaySoundEffectIfAllowed.c --- */

/* ADDRESS: GOLD 0x004e32b0 */
/* ADDRESS: GOLDTL 0x004e4b20 */
/* ADDRESS: GOLDDETL 0x004d14a0 */
/* ADDRESS: GOLDDE 0x004e32b0 */
int d3snd_PlaySoundEffectIfAllowed(int a, int b, char* c, int d)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	return d3snd_PlaySoundEffect(a, b, c, d);
}

/* --- d3snd_QueueSoundIfAllowed.c --- */
int d3snd_QueueSound(void);

/* ADDRESS: GOLD 0x004e32d0 */
/* ADDRESS: GOLDTL 0x004e4b40 */
/* ADDRESS: GOLDDETL 0x004d14c0 */
/* ADDRESS: GOLDDE 0x004e32d0 */
int d3snd_QueueSoundIfAllowed(int a, int b, char* c, int d, int e)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	return ((int (*)(int, int, char*, int, int)) d3snd_QueueSound)(a, b, c, d, e);
}

/* --- d3_InitSkyLayer.c --- */
/* SIZE 0x4 */
typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char b;
	unsigned char a;
} D3_SKY_COLOR;

extern int d3_CutsceneSkyDome;
extern int d3_CutsceneSkyLayer;

#ifdef REBREW_GOLD
int* d3_CreateSky(float a, float b, float c);
#else
int d3_CreateSky(float a, float b, float c);
#endif
int d3_CreateSkyLayer(int h, int a, int b, D3_SKY_COLOR c, float d, int e, float f, float g);
void d3_SetSkyLayerScrollSpeed(int h, int s, int a);
void d3_SetSkyLayerTransition(int h, int s, int a, float b);

/* ADDRESS: GOLD 0x004e32f0 */
/* ADDRESS: GOLDTL 0x004e4b60 */
/* ADDRESS: GOLDDETL 0x004d14e0 */
/* ADDRESS: GOLDDE 0x004e32f0 */
void d3_InitSkyLayer(char* textureName)
{
	D3_SKY_COLOR c;

	if (cut_SkipMode == 0) {
		d3_ActiveSky = d3_CutsceneSkyDome = (int) d3_CreateSky(-2.25f, -0.2f, 600.0f);
		*(int*) &c = 0;
		c.b = 0;
		d3_CutsceneSkyLayer = d3_CreateSkyLayer(d3_CutsceneSkyDome, 0, (int) textureName, c, 3.0f, 0, 0.8f, -0.25f);
		d3_SetSkyLayerScrollSpeed(d3_CutsceneSkyDome, d3_CutsceneSkyLayer, 0);
		d3_SetSkyLayerTransition(d3_CutsceneSkyDome, d3_CutsceneSkyLayer, 0xff, 10.0f);
	}
}

/* --- d3_DestroySkyLayer.c --- */

/* ADDRESS: GOLDDETL 0x004d1580 */
/* ADDRESS: GOLDDE 0x004e3390 */
void d3_DestroySkyLayer(void)
{
	if (cut_SkipMode == 0) {
		if (d3_CutsceneSkyLayer != 0) {
			d3_RemoveSkyLayer((char*) d3_CutsceneSkyDome, (char*) d3_CutsceneSkyLayer);
		}
		d3_FreeSkyDome((char*) d3_CutsceneSkyDome);
		d3_ActiveSky = 0;
	}
}

/* --- d3_CreateSceneRain.c --- */
/* d3_CreateSceneRain: if(![0x6f0d8c]) *(0x6f0dbc)=d3_CreateRain(arg). */

/* ADDRESS: GOLDDE 0x004e33d0 */
/* ADDRESS: GOLDDETL 0x004d15c0 */
void d3_CreateSceneRain(int a)
{
	if (cut_SkipMode == 0) {
		*&d3_ActiveRain = (int) d3_CreateRain(a);
	}
}

/* --- d3_DestroySceneRain.c --- */
/* d3_DestroySceneRain: if(![0x6f0d8c]){ d3_DestroyRain([0x6f0dbc]); [0x6f0dbc]=0; }. */

int d3_DestroyRain(int);

/* ADDRESS: GOLDDE 0x004e33f0 */
/* ADDRESS: GOLDTL 0x004e4c60 */
/* ADDRESS: GOLDDETL 0x004d15e0 */
void d3_DestroySceneRain(void)
{
	if (cut_SkipMode == 0) {
		d3_DestroyRain(d3_ActiveRain);
		d3_ActiveRain = 0;
	}
}

/* --- cut_WaitTicks.c --- */

/* ADDRESS: GOLDDETL 0x004d1610 */
/* ADDRESS: GOLDDE 0x004e3420 */
void cut_WaitTicks(int dur)
{
	int end;

	end = cut_CurrentTick;
	if (cut_SkipMode != 0) {
		return;
	}
	if (main_RunFrameLoop((int) cut_WaitTicks, cut_EventLoopFlags | 0x8000) == 0) {
		return;
	}
	do {
		if (cut_CurrentTick >= end + dur) {
			d2_DialogCloseRequested = 1;
		}
		d2_UpdateFloatingStatTexts();
		d2_AppendPendingPlayerNames((unsigned char*) (*(int*) &cut_ActiveCutscene));
	} while (main_RunFrameLoop((int) cut_WaitTicks, cut_EventLoopFlags | 0x8000) != 0);
}

/* --- cut_WaitForTimeoutOrInput.c --- */

/* ADDRESS: GOLDDETL 0x004d1680 */
/* ADDRESS: GOLDDE 0x004e3490 */
int cut_WaitForTimeoutOrInput(int secs, int cb_arg, int arg)
{
	int (*cb)(int);
	int start;
	int res;

	cb = (int (*)(int)) cb_arg;

	start = (*(unsigned int*) &gm_GameTicks);
	res = 0;
	if (cut_SkipMode != 0) {
		return 0;
	}
	if (main_RunFrameLoop((int) cut_WaitMilliseconds, cut_EventLoopFlags | 0x8000) != 0) {
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				if (cb != 0) {
					res = cb(arg);
				}
				else {
					res = 1;
				}
				d2_DialogCloseRequested = 1;
			}
			else if ((*(unsigned int*) &gm_GameTicks) >= secs * (1.0 / 14.0) + start) {
				d2_DialogCloseRequested = 1;
			}
			d2_UpdateFloatingStatTexts();
			d2_AppendPendingPlayerNames((unsigned char*) (*(int*) &cut_ActiveCutscene));
		} while (main_RunFrameLoop((int) cut_WaitMilliseconds, cut_EventLoopFlags | 0x8000) != 0);
	}
	return res;
}

/* --- cut_WaitSeconds.c --- */

/* ADDRESS: GOLDDETL 0x004d1760 */
/* ADDRESS: GOLDDE 0x004e3570 */
void cut_WaitMilliseconds(int secs)
{
	int start;
	double end;

	start = (*(unsigned int*) &gm_GameTicks);
	if (cut_SkipMode != 0) {
		return;
	}
	if (main_RunFrameLoop((int) cut_WaitMilliseconds, cut_EventLoopFlags | 0x8000) == 0) {
		return;
	}
	end = secs * (1.0 / 14.0) + start;
	do {
		if ((*(unsigned int*) &gm_GameTicks) >= end) {
			d2_DialogCloseRequested = 1;
		}
		d2_UpdateFloatingStatTexts();
		d2_AppendPendingPlayerNames((unsigned char*) (*(int*) &cut_ActiveCutscene));
	} while (main_RunFrameLoop((int) cut_WaitMilliseconds, cut_EventLoopFlags | 0x8000) != 0);
}

/* --- msx_StartMusicIfAllowed.c --- */

/* ADDRESS: GOLDDETL 0x004d1810 */
/* ADDRESS: GOLDDE 0x004e3620 */
void msx_StartMusicIfAllowed(void)
{
	if (cut_SkipMode == 0) {
		d3snd_StopTrackedVoices();
		((void (*)(void)) msx_OverrideMusicTrack)();
	}
}

/* --- msx_RestoreMusicIfAllowed.c --- */
/* Guarded tail-call to the shared sound control (Gold 0x4c2480). */

/* ADDRESS: GOLDDETL 0x004d1830 */
/* ADDRESS: GOLD 0x004e3640 */
/* ADDRESS: GOLDTL 0x004e4eb0 */
/* ADDRESS: GOLDDE 0x004e3640 */
void msx_RestoreMusicIfAllowed(void)
{
	if (cut_SkipMode == 0) {
		msx_RestoreMusicVolume();
	}
}

/* --- d3_UpdateSeasonTextures.c --- */

void d3_EnumObjectsUniverseNoUserData(int, int, int, void*);
void d3_ApplyVegetationTextureSet(void);
void d3_ApplySeasonTextureSet(void);

/* ADDRESS: GOLDDETL 0x004d1840 */
/* ADDRESS: GOLDDE 0x004e3650 */
void d3_UpdateSeasonTextures(void)
{
	gm_GetSeason((int*) &gm_ClockTimestampNow);
	d3_EnumObjectsUniverseNoUserData(d3_ActiveScene, 0, 0xc0, d3_ApplyVegetationTextureSet);
	d3_EnumObjectsUniverseNoUserData(d3_ActiveScene, 0, 0xc0, d3_ApplySeasonTextureSet);
	d3_UpdateTerrainSeasonTextures();
}

/* --- cut_ResetEventSlots.c --- */

/* Inferred name and source home; byte views preserve the native strided accesses. */
/* ADDRESS: GOLD 0x004e36a0 */
/* ADDRESS: GOLDTL 0x004e4f10 */
/* ADDRESS: GOLDDETL 0x004d1890 */
/* ADDRESS: GOLDDE 0x004e36a0 */
void cut_ResetEventSlots(int* event)
{
	int* slot;
	int* participant;
	int* cell;
	int* id;
	int i;
	int j;
	int n;

	id = event + 13;
	for (n = 0; n < 16; n++) {
		slot = (int*) (cutscene_Workspace.cut_ParticipantSlots + 0xc + n * 0x35c);
		i = 0;
		slot[-3] = 1;
		slot[-1] = 0;
		slot[-2] = 0;
		slot[0] = 1;
		if (event != 0) {
			slot[1] = *id;
			if (*(unsigned char*) (event + 2) == 3) {
				for (; i < *(unsigned char*) ((char*) event + 0x30); i++) {
					participant = (int*) (cutscene_Workspace.cut_ParticipantSlots + 0x10 + i * 0x35c);
					if (*participant != -1) {
						cell = participant + 0x22;
						for (j = 16; j != 0; j--) {
							cell[-1] = -1;
							cell[0] = 0;
							cell += 11;
						}
					}
				}
			}
		}
		else {
			slot[1] = -1;
		}
		*(unsigned char*) (slot + 2) = 0;
		id++;
	}
}

/* --- cut_AreAllPlayersDone.c --- */
typedef struct {
	int used;
	int x4;
	int x8;
	int xc;
	int x10;
	char name[0x348];
} Player35c;
/* SIZE 0x35c */

/* ADDRESS: GOLDDETL 0x004d1940 */
/* ADDRESS: GOLDDE 0x004e3750 */
int cut_AreAllPlayersDone(unsigned char* cutscene)
{
	int i;
	int r;

	r = 1;
	for (i = 0; i < cutscene[0x30]; i++) {
		if (((Player35c*) cutscene_Workspace.cut_ParticipantSlots)[i].used != 0 &&
			((Player35c*) cutscene_Workspace.cut_ParticipantSlots)[i].x8 == 0 &&
			((Player35c*) cutscene_Workspace.cut_ParticipantSlots)[i].x10 != -1) {
			r = 0;
			break;
		}
	}
	return r;
}

/* --- cut_AreAllPlayersReady.c --- */
#if !defined(REBREW_GOLD)

int cut_AreAllPlayersReady(unsigned char* cutscene)
{
	int i;
	int r;

	r = 1;
	for (i = 0; i < cutscene[0x30]; i++) {
		if (((Player35c*) cutscene_Workspace.cut_ParticipantSlots)[i].used != 0 &&
			((Player35c*) cutscene_Workspace.cut_ParticipantSlots)[i].x10 != -1 &&
			gm_LookupEntityRecordById(((Player35c*) cutscene_Workspace.cut_ParticipantSlots)[i].x10) != 0 &&
			((Player35c*) cutscene_Workspace.cut_ParticipantSlots)[i].x4 == 0) {
			r = 0;
			break;
		}
	}
	return r;
}
#endif

/* --- cut_ResetParticipantState.c --- */
#if !defined(REBREW_GOLD)
typedef struct {
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	char f14;
	char pad15[0x347];
} rec35c;
/* SIZE 0x35c */

int cm_RequestSendCutInfo(int, int);
int cm_GetCommandStatus(int);

void cut_ResetParticipantState(unsigned char* s, int id)
{
	int i;
	rec35c copy;
	int h;

	for (i = 0; i < s[0x30]; i++) {
		if (((rec35c*) cutscene_Workspace.cut_ParticipantSlots)[i].f10 == id) {
			copy = ((rec35c*) cutscene_Workspace.cut_ParticipantSlots)[i];
			copy.f8 = 0;
			copy.f4 = 1;
			copy.f0 = 1;
			copy.fc = 1;
			copy.f14 = 0;
			cm_StageRawPacketPayload(0x35c, &copy);
			h = cm_RequestSendCutInfo(id, *(int*) s);
			while (cm_GetCommandStatus(h) == 0) {
				cm_StepCommandQueue();
			}
		}
	}
}
#endif

/* --- d2_AppendPendingPlayerNames.c --- */

/* ADDRESS: GOLDDETL 0x004d1990 */
/* ADDRESS: GOLDDE 0x004e37a0 */
void d2_AppendPendingPlayerNames(unsigned char* ctx)
{
	int i;

	for (i = 0; i < ctx[0x30]; i++) {
		if (((Player35c*) cutscene_Workspace.cut_ParticipantSlots)[i].xc == 0 &&
			((Player35c*) cutscene_Workspace.cut_ParticipantSlots)[i].x8 != 0) {
			d2_SetForm(*(int*) (ctx + 0x2c), 0);
			io_AppendText(((Player35c*) cutscene_Workspace.cut_ParticipantSlots)[i].name);
			io_AppendText("$A");
			((Player35c*) cutscene_Workspace.cut_ParticipantSlots)[i].xc = 1;
		}
	}
}

/* --- cut_FindPrevActiveSlot.c --- */
/* ADDRESS: GOLDTL 0x004e51a0 */
/* ADDRESS: GOLDDETL 0x004d19f0 */
/* ADDRESS: GOLDDE 0x004e3800 */
int cut_FindPrevActiveSlot(char* cutscene, int count)
{
	int i;

	for (i = count - 1; i > 0; i--) {
		if (*(int*) (cutscene + 0x34 + i * 4) != -1) {
			return i;
		}
	}
	return 0;
}

/* --- cut_RunTurnRound.c --- */
/*
 * Run one hotkey/command step for the current object (building or vehicle):
 * refresh the selected entity list, handle the "cut" action, then dispatch
 * the per-type handler and its associated window.
 */

#if defined(REBREW_GOLD)
typedef struct {
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	char f14;
	char pad15[0x347];
} rec35c;
/* SIZE 0x35c */
#endif

typedef void (*cmd_handler)(void*, int);

typedef struct {
	cmd_handler f0;
	cmd_handler f4;
	unsigned char f8;
	char pad9[0xb];
} cmd_entry;
/* SIZE 0x14 */

extern int cut_DuelTurnPhase; /* 0x00772f28 */

/* The second and third callback and the flag of every event kind. */
int cm_RequestSysMessage(int, void*);

int d2_ShowStatusBanner(int);
int cm_RequestSendCutInfo(int, int);
int cm_GetCommandStatus(int);
int cut_AreAllPlayersDone(unsigned char*);

void cut_SetRandSeed(int);

/* ADDRESS: GOLDTL 0x004e51d0 */
/* ADDRESS: GOLDDETL 0x004d1a20 */
/* ADDRESS: GOLD 0x004e3830 */
/* ADDRESS: GOLDDE 0x004e3830 */
void cut_RunTurnRound(unsigned char* cutscene, int id)
{
	struct {
		int head;
		char text[120];
	} msg;
	int saved;
	int i;
	unsigned char kind;
	int h;
	int ent;
	int found;
	int turn;
	int* ids;
	rec35c* rec;

	saved = (int) cut_GetRandSeed();
	cut_ResetEventSlots((int*) cutscene);
	if (gm_ClientModeFlags & 4) {
		if (*(int*) (cutscene + 0xc) ==
			*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + (unsigned int) gm_LocalPlayerSlot * 0x21c)) {
			if (cut_SkipMode != 0) {
				goto wait_for_turn_sync;
			}
			memset(&msg, 0, sizeof(msg));
			msg.head = *(int*) cutscene;
			sprintf(msg.text, "cut_type:%i", cutscene[8]);
			cm_RequestSysMessage(0x11, &msg);
		}
	wait_for_turn_sync:
		if (cut_SkipMode == 0) {
			cm_WaitNetworkSyncBanner(txt_TextTable.txt_TextEntries[7346]);
		}
	}
	d2_ShowStatusBanner((int) &"");
	if (gm_ClientModeFlags & 8) {
		for (i = 0; i < (int) cutscene[0x30]; i++) {
			cut_DuelTurnPhase = i;
			if (*(int*) (cutscene + 0x34 + i * 4) == -1) {
				continue;
			}
			cut_ActivePlayerEntity = gm_LookupEntityRecordById(*(int*) (cutscene + 0x34 + i * 4));
			if (cut_ActivePlayerEntity == 0) {
				*(int*) (cutscene + 0x34 + i * 4) = -1;
				continue;
			}
			rec = &((rec35c*) cutscene_Workspace.cut_ParticipantSlots)[i];
			if (*(unsigned char*) ((char*) cut_ActivePlayerEntity + 2) == 6) {
				cut_ClockDeadline = cut_CurrentTick + cut_TurnDurationTicks;
				cut_ClockExpired = 0;
				((cmd_entry*) (cutscene_Workspace.he_EventCallbacks + 4))[cutscene[8]].f0(rec, id);
			}
			else if (((cmd_entry*) (cutscene_Workspace.he_EventCallbacks + 4))[cutscene[8]].f4 != 0) {
				((cmd_entry*) (cutscene_Workspace.he_EventCallbacks + 4))[cutscene[8]].f4(rec, id);
			}
			d2_SetForm(*(int*) (cutscene + 0x2c), 0);
			io_AppendText((char*) ((int) ((char*) rec + 0x14)));
			io_AppendText("$A");
		}
	}
	else if (gm_ClientModeFlags & 4) {
		cut_ActivePlayerEntity = (unsigned short*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) +
													(unsigned int) gm_LocalPlayerSlot * 0x21c);
		kind = ((cmd_entry*) (cutscene_Workspace.he_EventCallbacks + 4))[cutscene[8]].f8;
		if (kind == 1) {
			if (*(int*) (cutscene + 0xc) == *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
													 (unsigned int) gm_LocalPlayerSlot * 0x21c)) {
				i = 0;
				if (cutscene[0x30] > 0) {
					ids = (int*) (cutscene + 0x34);
					rec = (rec35c*) cutscene_Workspace.cut_ParticipantSlots;
					do {
						int* next;

						next = ids + 1;
						ent = (int) gm_LookupEntityRecordById(*ids);
						if (ent != 0 && *(unsigned char*) (ent + 2) != 6 && *(unsigned char*) (ent + 2) != 7 &&
							rec->f8 == 0) {
							rec35c c1;

							c1 = *rec;
							cut_ActivePlayerEntity = (unsigned short*) ent;
							if (((cmd_entry*) (cutscene_Workspace.he_EventCallbacks + 4))[cutscene[8]].f4 != 0) {
								((cmd_entry*) (cutscene_Workspace.he_EventCallbacks + 4))[cutscene[8]].f4(&c1, id);
							}
							c1.f8 = 1;
							c1.f4 = 0;
							cm_StageRawPacketPayload(0x35c, &c1);
							h = cm_RequestSendCutInfo(*(int*) (ent + 4), *(int*) cutscene);
							while (cm_GetCommandStatus(h) == 0) {
								cm_StepCommandQueue();
							}
							d2_AppendPendingPlayerNames(cutscene);
							main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000);
						}
						i++;
						ids = next;
						rec++;
					} while (i < (int) cutscene[0x30]);
				}
			}
			cut_ActivePlayerEntity = (unsigned short*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) +
														(unsigned int) gm_LocalPlayerSlot * 0x21c);
			for (i = 0; i < (int) cutscene[0x30]; i++) {
				if (((int*) (cutscene + 0x34))[i] == *(int*) ((char*) cut_ActivePlayerEntity + 4)) {
					rec35c c1;

					c1 = ((rec35c*) cutscene_Workspace.cut_ParticipantSlots)[i];
					cut_ClockDeadline = cut_TurnDurationTicks + cut_CurrentTick;
					cut_ClockExpired = 0;
					((cmd_entry*) (cutscene_Workspace.he_EventCallbacks + 4))[cutscene[8]].f0(&c1, id);
					c1.f8 = 1;
					c1.f4 = 0;
					cm_StageRawPacketPayload(0x35c, &c1);
					h = cm_RequestSendCutInfo(*(int*) ((char*) cut_ActivePlayerEntity + 4), *(int*) cutscene);
					while (cm_GetCommandStatus(h) == 0) {
						cm_StepCommandQueue();
					}
					break;
				}
			}
			while (cut_AreAllPlayersDone(cutscene) == 0) {
				d2_AppendPendingPlayerNames(cutscene);
				d2_ShowStatusBanner((int) txt_TextTable.txt_TextEntries[7347]);
				main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000);
			}
		}
		else if (kind == 0) {
			turn = -1;
			found = -1;
			for (i = 0; i < (int) cutscene[0x30]; i++) {
				if (((int*) (cutscene + 0x34))[i] == *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
															  (unsigned int) gm_LocalPlayerSlot * 0x21c)) {
					turn = i;
					if (turn != -1) {
						found = cut_FindPrevActiveSlot(cutscene, turn);
					}
					break;
				}
			}
			while (cut_AreAllPlayersDone(cutscene) == 0) {
				d2_AppendPendingPlayerNames(cutscene);
				main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000);
				if (turn != -1 && (turn == 0 || ((rec35c*) cutscene_Workspace.cut_ParticipantSlots)[found].f8 == 1) &&
					((rec35c*) cutscene_Workspace.cut_ParticipantSlots)[turn].f8 == 0) {
					rec35c c1;

					c1 = ((rec35c*) cutscene_Workspace.cut_ParticipantSlots)[turn];
					cut_DuelTurnPhase = turn;
					cut_ActivePlayerEntity = gm_LookupEntityRecordById(*(int*) (cutscene + 0x34 + turn * 4));
					d2_AppendPendingPlayerNames(cutscene);
					cut_ClockDeadline = cut_TurnDurationTicks + cut_CurrentTick;
					cut_ClockExpired = 0;
					((cmd_entry*) (cutscene_Workspace.he_EventCallbacks + 4))[cutscene[8]].f0(&c1, id);
					c1.f8 = 1;
					c1.f4 = 0;
					cm_StageRawPacketPayload(0x35c, &c1);
					h = cm_RequestSendCutInfo(*(int*) ((char*) cut_ActivePlayerEntity + 4), *(int*) cutscene);
					while (cm_GetCommandStatus(h) == 0) {
						cm_StepCommandQueue();
					}
					d2_AppendPendingPlayerNames(cutscene);
					main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000);
				}
				if (*(int*) (cutscene + 0xc) == *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
														 (unsigned int) gm_LocalPlayerSlot * 0x21c)) {
					for (i = 0; i < (int) cutscene[0x30]; i++) {
						ent = (int) gm_LookupEntityRecordById(((int*) (cutscene + 0x34))[i]);
						if (ent != 0 && *(unsigned char*) (ent + 2) != 6 && *(unsigned char*) (ent + 2) != 7 &&
							(i == 0 ||
							 ((rec35c*) cutscene_Workspace.cut_ParticipantSlots)[cut_FindPrevActiveSlot(cutscene, i)]
									 .f8 == 1) &&
							((rec35c*) cutscene_Workspace.cut_ParticipantSlots)[i].f8 == 0) {
							rec35c c2;

							c2 = ((rec35c*) cutscene_Workspace.cut_ParticipantSlots)[i];
							cut_DuelTurnPhase = i;
							cut_ActivePlayerEntity = (unsigned short*) ent;
							if (((cmd_entry*) (cutscene_Workspace.he_EventCallbacks + 4))[cutscene[8]].f4 != 0) {
								((cmd_entry*) (cutscene_Workspace.he_EventCallbacks + 4))[cutscene[8]].f4(&c2, id);
							}
							c2.f8 = 1;
							c2.f4 = 0;
							cm_StageRawPacketPayload(0x35c, &c2);
							h = cm_RequestSendCutInfo(*(int*) (ent + 4), *(int*) cutscene);
							while (cm_GetCommandStatus(h) == 0) {
								cm_StepCommandQueue();
							}
							break;
						}
					}
				}
			}
			d2_AppendPendingPlayerNames(cutscene);
			main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000);
		}
	}
	cut_DuelTurnCounter += 1;
	cut_SetRandSeed(saved);
}

/* --- cut_PauseWorldAndCharacters.c --- */
#if !defined(REBREW_GOLD)

void ch_SetAnimationPaused(char*, int);

/* ADDRESS: GOLDDETL 0x004d21d0 */
void cut_PauseWorldAndCharacters(void)
{
	char** p;

	tb_PauseFunction(gm_AdvanceGameClock, 1);
	for (p = ((char**) ch_Storage.ch_CharacterSlots); (int) p < (int) (((char**) ch_Storage.ch_CharacterSlots) + 0x300);
		 p++) {
		if (*p != 0 && (*(unsigned char*) (*p + 0x8c) & 4) == 0) {
			ch_SetAnimationPaused(*p, 1);
		}
	}
}
#else
int tb_PauseFunction(TIMER_CALLBACK callback, int paused);
int ch_SetAnimationPaused(void*, int);

/* ADDRESS: GOLD 0x004e3fe0 */
/* ADDRESS: GOLDDE 0x004e3fe0 */
void gm_PauseGameSimulation(void)
{
	int p;

	tb_PauseFunction(gm_AdvanceGameClock, 1);
	for (p = (int) ch_Storage.ch_CharacterSlots; p < ((int) ch_Storage.ch_CharacterSlots + 0xc00); p += 4) {
		int n;

		n = *(int*) p;
		if (n != 0 && (*(char*) (n + 0x8c) & 4) == 0) {
			ch_SetAnimationPaused((void*) n, 1);
		}
	}
}
#endif

/* --- gm_ResumeGame.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDDETL 0x004d2210 */
void gm_ResumeGame(void)
{
	char** p;

	tb_PauseFunction(gm_AdvanceGameClock, 0);
	for (p = ((char**) ch_Storage.ch_CharacterSlots); (int) p < (int) (((char**) ch_Storage.ch_CharacterSlots) + 0x300);
		 p++) {
		if (*p != 0 && (*(unsigned char*) (*p + 0x8c) & 4) != 0) {
			ch_SetAnimationPaused(*p, 0);
		}
	}
}
#else
/* ADDRESS: GOLD 0x004e4020 */
/* ADDRESS: GOLDDE 0x004e4020 */
void gm_ResumeGameSimulation(void)
{
	int p;

	tb_PauseFunction(gm_AdvanceGameClock, 0);
	for (p = (int) ch_Storage.ch_CharacterSlots; p < ((int) ch_Storage.ch_CharacterSlots + 0xc00); p += 4) {
		int n;

		n = *(int*) p;
		if (n != 0 && (*(char*) (n + 0x8c) & 4) != 0) {
			ch_SetAnimationPaused((void*) n, 0);
		}
	}
}
#endif

/* --- cut_ExecuteCutscene.c --- */

extern char d3_FloorFogClampEnabled;
extern float d3_FogDistanceScale;
extern float d2_UiCenterScale;
extern float d3_ViewportZFar;
extern int d2_HudVisibleFlag;
#if defined(REBREW_GOLD)
/* Same functions under their GOLD names. */
#define cut_DestroyAllActiveCharacters cut_DestroyAllCharacters
#define cut_PauseWorldAndCharacters gm_PauseGameSimulation
#define gm_ResumeGame gm_ResumeGameSimulation
#define d2_ClearBackdropResource d2_NoOp
void cut_DestroyAllCharacters(void);
void gm_PauseGameSimulation(void);
void gm_ResumeGameSimulation(void);
#endif
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#define CUT_SCENE_CONTROL_COUNT 0x300
#else
#define CUT_SCENE_CONTROL_COUNT 0x400
#endif
int cut_PreviousContextIndex;
CUTSCENE_WORKSPACE cutscene_Workspace;

void d2_SetOverlayAnimation(int a, int b);
void d2_ClearBackdropResource(void);
void d3_SetViewVolume(float w, float h, float x, float y, float znear, float zfar, float dist, int sw, int sh);

void d2_CenterForm(int a, int b);
void d2_SetFormVisibility(int a, int b);
void d2_DestroyForm(int a);

void d3_UpdateSceneDetailLevel(int a, int b);

/* ADDRESS: GOLDTL 0x004e5a00 */
/* ADDRESS: GOLDDETL 0x004d2250 */
/* ADDRESS: GOLDDE 0x004e4060 */
/* ADDRESS: GOLD 0x004e4060 */
void cut_ExecuteCutscene(int* event)
{
#if defined(REBREW_GOLDDE) || defined(REBREW_GOLDDETL)
#define CUT_SCENE_DISPLAY_FLAGS 0x10080
#else
#define CUT_SCENE_DISPLAY_FLAGS 0x110080
#endif
#if defined(REBREW_GOLD)
	unsigned char* e = (unsigned char*) event;
#else
#define e ((unsigned char*) event)
#endif
	int flag;
	int ready;
	float savedSpeed;
	int count;
	int savedFogClamp;
	int saved_6b5c34;
	struct {
		int maxX;
		int maxY;
		int minX;
		int minY;
	} dirty;
	struct {
		float x;
		float y;
		float z;
		float w;
	} pos;
	struct {
		float x;
		float y;
		float z;
		float w;
	} rot;
	char text[0x200];
	float t;
	int obj;
	int i;
	int n;
	int savedForm;
	int a;
	int flags;
	int* record;

	savedSpeed = ch_GameWalkSpeedScale;
	saved_6b5c34 = ch_LowPolyMode;
	flag = 0;
	count = 0;
	savedFogClamp = 0;
	ready = 0;
	sprintf(text, "Exec Cutscene(Mainfunc start) <Type = %i> <id = %i", e[8], *(int*) e);
	dirty.minX = d2_BoundsBlock.d2_DirtyMinX;
	dirty.maxX = d2_BoundsBlock.d2_DirtyMaxX;
	dirty.maxY = d2_BoundsBlock.d2_DirtyMaxY;
	dirty.minY = d2_BoundsBlock.d2_DirtyMinY;
	cut_PreviousContextIndex = d3_CurrentContextIndex;
	cutscene_Workspace.cut_SavedEventContextId = evt_ActiveContextId;
	cut_DuelTurnCounter = 0;
	d3_ResetActionTimers();
	a = 0x480;
#ifdef NOASM
	{
		char* fill_dst_ = cutscene_Workspace.cut_SceneScratchBuffer;
		int fill_len_ = (int) (a);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	__asm {
#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLD)
        mov edi, offset cutscene_Workspace + 0x960     ; edi = destination
#else
        mov edi, offset cutscene_Workspace + 0xb60     ; edi = destination
#endif
        mov ebx, a                   ; ebx = byte count
        xor eax, eax                 ; fill value 0
        lea ecx, [edi+edi*2]         ; ecx = 3 * destination
        and ecx, 3                   ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx                 ; bytes left after the head
        jle short fill_tail          ; too short for the aligned path: do it all bytewise
        rep stosb                    ; fill one byte at a time
        mov ecx, ebx                 ; ecx = bytes after the head
        and ebx, 3                   ; ebx = tail bytes
        shr ecx, 2                   ; ecx = whole dwords
        rep stosd                    ; fill four bytes at a time
fill_tail:
        add ecx, ebx                 ; ecx = remaining bytes
        rep stosb                    ; fill one byte at a time
	}
#endif
	cut_SkipMode = 0;
	e[0x26] |= 4;
	if (hud_State.main_LoopFlags & 0x200000) {
		e[0x26] |= 0x40;
	}
	cut_EventLoopFlags = 0x717c6;
	if (e[0x26] & 0x40) {
		cut_EventLoopFlags = 0x716c6;
	}
	if (gm_ClientModeFlags & 8) {
		flag = 1;
		for (i = 0; i < e[0x30]; i++) {
			if (((int*) (e + 0x34))[i] != -1) {
				record = (int*) gm_LookupEntityRecordById(((int*) (e + 0x34))[i]);
				if (record != 0 && *((unsigned char*) record + 2) == 6) {
					flag = 0;
					break;
				}
			}
		}
		for (i = 0; i < e[0x30]; i++) {
			if (((int*) (e + 0x34))[i] != -1) {
				record = (int*) gm_LookupEntityRecordById(((int*) (e + 0x34))[i]);
				if (record != 0 && *((unsigned char*) record + 2) == 6) {
					flag = 0;
					break;
				}
			}
		}
		if (flag != 0) {
			if ((e[0x26] == 0) & 2) {
				return;
			}
		}
	}
	if (e[0x26] & 2) {
		if (gm_ClientModeFlags & 8) {
			if (flag != 0) {
				cut_SkipMode = 1;
			}
		}
		else if (gm_ClientModeFlags & 4) {
			if (cut_IsParticipant(
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c),
					e
				) == 0) {
				cut_SkipMode = 1;
			}
		}
	}
	if (cut_SkipMode == 0) {
		flags = (hud_State.main_LoopFlags & ~8) | CUT_SCENE_DISPLAY_FLAGS;
		cut_BlackFadeOverlay = (unsigned char*) d2_StartScreenFade(
			0,
			0,
			d2_ViewportWidth,
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
			"BLACK",
			0x5a,
			1
		);
		while ((*cut_BlackFadeOverlay & 4) == 0) {
			main_RunFrameLoop(0, flags);
		}
		pos.x = hud_State.d3_SavedCameraPos[0];
		pos.y = hud_State.d3_SavedCameraPos[1];
		pos.z = hud_State.d3_SavedCameraPos[2];
		rot.x = hud_State.d3_CameraTargetRotation[0];
		rot.y = hud_State.d3_CameraTargetRotation[1];
		rot.z = hud_State.d3_CameraTargetRotation[2];
		if (gm_ClientModeFlags & 8) {
			cut_PauseWorldAndCharacters();
		}
		tb_OpenFunction(cut_UpdateClock, 0x46);
		savedFogClamp = *(unsigned char*) &d3_FloorFogClampEnabled;
		d3_FloorFogClampEnabled = 0;
		ch_GameWalkSpeedScale = 0.6f;
		d3_FogDistanceScale = 1.0f;
		count = 0;
		ch_LowPolyMode = 0;
		d2_SetOverlayAnimation(0, 0);
		sv_ClearObjectSelection();
		ResetDisplayCounters();
		d2_ResetUiInputAndBounds();
		d2_mouse_TailRegistry.d2_HoverTextBuffer[0] = 0;
		for (i = 0; i < CUT_SCENE_CONTROL_COUNT; i++) {
			if (((D2_GUI_CONTROL*) d2_GuiElementTable)[i].kind != 0 &&
				((D2_GUI_CONTROL*) d2_GuiElementTable)[i].value_048 == 0) {
				cutscene_Workspace.cut_HiddenControlIndices[count] = i;
				((D2_GUI_CONTROL*) d2_GuiElementTable)[i].value_048 = 1;
				count++;
			}
		}
		d2_ClearBackdropResource();
		cut_ResetCharacterSlots();
		if (e[0x26] & 0x20) {
			cut_EventLoopFlags &= ~0x100;
			d3_SetViewVolume(
				(float) d2_ViewportWidth,
				(float) (*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) - d2_UiCenterScale * 150.0f,
				0.0f,
				d2_UiCenterScale * 75.0f,
				d3_SceneCtxData.d3_ViewportZNear,
				d3_ViewportZFar,
				d3_FrameDepthBuffers.d3_ProjectionDist,
				d2_ViewportWidth,
				(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight))
			);
			t = d2_UiCenterScale * 75.0f;
			d2_BoundsBlock.d2_DirtyMinX = 0;
			d2_BoundsBlock.d2_DirtyMaxX = d2_ViewportWidth;
			d2_BoundsBlock.d2_DirtyMaxY = (int) t;
			d2_BoundsBlock.d2_DirtyMinY =
				(int) ((float) (*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) - t);
			if (d2_HudVisibleFlag != 0) {
				d2_UpdateHudVisibility(0);
				ready = 1;
			}
			else {
				ready = 0;
			}
		}
	}
	else if (cut_ActiveCutscene == 0) {
		cut_ResetEventSlots((int*) e);
	}
	savedForm = cut_DuelHudFormId;
	if (e[8] == 2) {
		obj = d2_LoadForm(0, 0, "cutscenes\\prozess_main");
	}
	else if (e[0x26] & 0x20) {
		obj = d2_LoadForm(0, 0, "cutscenes\\announcement_cinemascope");
	}
	else {
		obj = d2_LoadForm(0, 0, "cutscenes\\announcement");
	}
	*(int*) (e + 0x2c) = obj;
	cut_DuelHudFormId = obj;
	d2_CenterForm(cut_DuelHudFormId, 3);
	if (cut_SkipMode != 0) {
		d2_SetFormVisibility(cut_DuelHudFormId, 0);
	}
	cut_SetRandSeed(*(int*) (e + 0x78));
	sprintf(text, "Exec Cutscene(Mainfunc) <Type = %i>", e[8]);
	cut_ActiveCutscene = (int*) e;
	(*(void (**)(int*))(cutscene_Workspace.he_EventCallbacks + e[8] * 20))((int*) e);
	d2_DestroyForm(*(int*) (e + 0x2c));
	cut_DuelHudFormId = savedForm;
	if (cut_SkipMode == 0) {
		cut_DestroyAllActiveCharacters();
		ch_LowPolyMode = saved_6b5c34;
		if (gm_ClientModeFlags & 8) {
			gm_ResumeGame();
		}
		cut_TurnDurationTicks = 0xa;
		tb_CloseFunction(cut_UpdateClock);
		for (i = 0; i < count; i++) {
			((D2_GUI_CONTROL*) d2_GuiElementTable)[cutscene_Workspace.cut_HiddenControlIndices[i]].value_048 = 0;
		}
		if (e[0x26] & 0x20) {
			if (!(e[0x26] & 0x40) || (e[0x26] & 1)) {
				d3_SetViewVolume(
					(float) (d3_ViewportRight_2 - d3_ViewportLeft_2),
					(float) (d3_ViewportBottom_2 - d3_ViewportTop_2),
					(float) d3_ViewportLeft_2,
					(float) d3_ViewportTop_2,
					d3_SceneCtxData.d3_ViewportZNear,
					d3_ViewportZFar,
					d3_FrameDepthBuffers.d3_ProjectionDist,
					d2_ViewportWidth,
					(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight))
				);
				d2_BoundsBlock.d2_DirtyMinX = dirty.minX;
				d2_BoundsBlock.d2_DirtyMaxX = dirty.maxX;
				d2_BoundsBlock.d2_DirtyMaxY = dirty.maxY;
				d2_BoundsBlock.d2_DirtyMinY = dirty.minY;
				if (ready != 0 && !(e[0x26] & 0x40)) {
					d2_UpdateHudVisibility(1);
					d2_RestoreHudPanels();
				}
			}
		}
		d3_SelectSceneContext(cut_PreviousContextIndex, 0);
		if (d3_ActiveSky != 0) {
			d3_InvalidateSkyGrid((char*) d3_ActiveSky, 1);
		}
		hud_State.d3_SavedCameraPos[0] = pos.x;
		hud_State.d3_SavedCameraPos[1] = pos.y;
		hud_State.d3_SavedCameraPos[2] = pos.z;
		hud_State.d3_CameraTargetRotation[0] = rot.x;
		hud_State.d3_CameraTargetRotation[1] = rot.y;
		hud_State.d3_CameraTargetRotation[2] = rot.z;
		d3_InterpolateSceneFog(0, 1, 0);
		d3_FloorFogClampEnabled = savedFogClamp;
		ch_GameWalkSpeedScale = savedSpeed;
		if (d2_VisitedBuilding == 0 && d2_InteriorBuilding == 0) {
			d3_FogDistanceScale = 1.0 - ((*(int*) (&io_GameOptions.d3_FogDensitySetting)) & 0xff) * 0.01;
		}
		d3_UpdateSceneDetailLevel(d3_CurrentFloor, 0);
		d3_PrecacheAllSceneTextures(1);
		if (cut_BlackFadeOverlay != 0) {
			d2_ReleaseOverlaySprite((void*) cut_BlackFadeOverlay);
			cut_BlackFadeOverlay = 0;
			d2_StartScreenFade(
				0,
				0,
				d2_ViewportWidth,
				(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
				"BLACK",
				0x5a,
				0xa
			);
		}
	}
	cut_ResetEventSlots((int*) e);
	if (*(int*) (e + 0xc) ==
		*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c)) {
		for (i = 0; i < 16; i++) {
			*(int*) (cutscene_Workspace.cut_ParticipantSlots + i * 0x35c + 4) = 0;
			*(int*) (cutscene_Workspace.cut_ParticipantSlots + i * 0x35c) = 0;
			*(int*) (cutscene_Workspace.cut_ParticipantSlots + i * 0x35c + 8) = 0;
			if (((int*) (e + 0x34))[i] != -1) {
				record = (int*) gm_LookupEntityRecordById(((int*) (e + 0x34))[i]);
				if (record != 0) {
					int none = -1;

					cm_BeginPacketFieldDelta((char*) record, record[1]);
					cm_AppendCommandSyncField(4, 1, (short) ((int) record - (int) cm_AttrDeltaBase + 0x20c), &none);
					cm_SendSetAttribute();
				}
			}
		}
	}
	n = *(int*) (e + 0xc);
	if (n != -1) {
		int none = -1;

		record = (int*) gm_LookupEntityRecordById(n);
		if (record != 0) {
			cm_BeginPacketFieldDelta((char*) record, record[1]);
			cm_AppendCommandSyncField(4, 1, (short) ((int) record - (int) cm_AttrDeltaBase + 0x20c), &none);
			cm_SendSetAttribute();
		}
	}
	cut_ActiveCutscene = 0;
	evt_ActiveContextId = cutscene_Workspace.cut_SavedEventContextId;
#undef e
#undef CUT_SCENE_CONTROL_COUNT
#undef CUT_SCENE_DISPLAY_FLAGS
}

/* --- cut_IsParticipant.c --- */

/* ADDRESS: GOLDDETL 0x004d2a50 */
/* ADDRESS: GOLDDE 0x004e4870 */
int cut_IsParticipant(int id, unsigned char* cutscene)
{
	int i;

	for (i = 0; i < cutscene[0x30]; i++) {
		if (*(int*) (cutscene + 0x34 + i * 4) == id) {
			if (gm_LookupEntityRecordById(id) != 0) {
				return 1;
			}
			break;
		}
	}
	return 0;
}

/* --- he_SendCmdMessage.c --- */

char* gm_SetupEntityQuery(char*);
int cm_SendRawEntityPacket(char* rec, int size, char* src);

/* ADDRESS: GOLD 0x004e48b0 */
/* ADDRESS: GOLDTL 0x004e6240 */
/* ADDRESS: GOLDDETL 0x004d2a90 */
/* ADDRESS: GOLDDE 0x004e48b0 */
void he_SendCmdMessage(int* sender, char* target, char* text, char* extra)
{
	char message[0xf8];
	char buf[0x800];
	char* entity;
	char* query;
	int k;
	int n;

	memset(message, 0, sizeof(message));
	message[4] = 0x11;
	*(int*) (message + 0xc) = -1;
	message[0x36] = 9;
	*(int*) (message + 0x58) = 0x5ec;
	*(int*) (message + 8) = sender[1];
	k = *(int*) (target + 0x14);
	if (k != -1 && (target[0x26] & 0x10) != 0) {
		message[0x9c] = 0xe;
	}
	else {
		message[0x9c] = 0xc;
	}
	*(int*) (message + 0x5c) = k;
	*(int*) (message + 0x64) = *(int*) target;
	*(int*) (message + 0x60) = -1;
	if (k != -1) {
		entity = gm_SearchTable67(k);
		if (entity != 0) {
			if (gm_CheckEntityType(entity) == 0) {
				query = gm_SetupEntityQuery(entity);
				if (query != 0) {
					*(int*) (message + 0x60) = *(int*) (query + 2);
				}
			}
			else {
				query = (char*) gm_QueryEntities(((BUILDING_RECORD*) entity)->object_list_head.s32, 1, 0, 0xfd);
				if (query != 0) {
					*(int*) (message + 0x60) = *(int*) (query + 2);
				}
			}
		}
	}
	strcpy(buf, text);
	n = strlen(buf) + 1;
	if (extra != 0 && *extra != 0) {
		memcpy(buf + n, extra, strlen(extra) + 1);
		message[0x9c] |= 0x10;
		cm_SendRawEntityPacket(message, strlen(extra) + n + 1, buf);
	}
	else {
		cm_SendRawEntityPacket(message, strlen(text) + 1, text);
	}
}

/* --- cut_CheckMaster.c --- */

int cm_RequestSetCutsceneMaster(int*, char*);

/* ADDRESS: GOLDTL 0x004e63e0 */
/* ADDRESS: GOLDDETL 0x004d2c30 */
/* ADDRESS: GOLDDE 0x004e4a50 */
int cut_CheckMaster(int* event)
{
	int flag;
	char buf[0x80];
	ENTITY_SLOT* e;
	int i;
	int r;

	if (cut_IsParticipant(event[3], (unsigned char*) event) == 0) {
		flag = 1;
		e = gm_LookupEntityRecordById(event[3]);
		sprintf(buf, "cut_CheckMaster(): invalid master for id %i", event[0]);
		for (i = 0; i < 16; i++) {
			if (flag == 0) {
				break;
			}
			if (event[i + 13] != -1) {
				e = gm_LookupEntityRecordById(event[i + 13]);
				if (e != 0 && (e->entity_state.c == 6 || e->entity_state.c == 7)) {
					flag = 0;
				}
			}
		}
		if (e != 0 && e->entity_id.s32 != event[3]) {
			sprintf(buf, "cut_CheckMaster(): new master for id %i => %i", event[0], e->entity_id.s32);
			r = cm_RequestSetCutsceneMaster(event, (char*) e);
			while (cm_GetCommandStatus(r) == 0) {
				cm_StepCommandQueue();
			}
			return 0;
		}
	}
	return 1;
}

/* --- cut_CutsceneReady.c --- */

/* SIZE 0x40 */
typedef struct {
	int id[16];
} CUTSCENE_PARTICIPANT_IDS;

/* SIZE 0x48 */
typedef struct {
	int cutscene_id;
	CUTSCENE_PARTICIPANT_IDS participant_ids;
	int pad;
} CUTSCENE_READY_PACKET;

int cm_RequestCutsceneReady(CUTSCENE_READY_PACKET*);

/* ADDRESS: GOLD 0x004e4b50 */
/* ADDRESS: GOLDTL 0x004e64e0 */
/* ADDRESS: GOLDDETL 0x004d2d30 */
/* ADDRESS: GOLDDE 0x004e4b50 */
int cut_CutsceneReady(int* cutscene)
{
	CUTSCENE_READY_PACKET packet;
	ENTITY_SLOT* participant;
	int participant_index;
	int command_id;

	memset(&packet, 0, sizeof(packet));
	if ((*((unsigned char*) cutscene + 0x26) & 0x80) == 0) {
		command_id = -1;
		for (participant_index = 0; participant_index < *((unsigned char*) cutscene + 0x30); participant_index++) {
			if (cutscene[13 + participant_index] != -1) {
				participant = gm_LookupEntityRecordById(cutscene[13 + participant_index]);
				if (participant == 0 || (participant->cutscene_id != -1 && participant->cutscene_id != cutscene[0] &&
										 (participant->entity_state.c == 6 || participant->entity_state.c == 7))) {
					command_id = ((
						int (*)(int, int)
					) cm_RequestRemoveCutsceneParticipant)(cutscene[0], cutscene[13 + participant_index]);
				}
			}
		}
		if (command_id != -1) {
			do {
				if (cm_GetCommandStatus(command_id) != 0) {
					break;
				}
				cm_StepCommandQueue();
			} while (1);
		}
	}
	else {
		for (participant_index = 0; participant_index < *((unsigned char*) cutscene + 0x30); participant_index++) {
			if (cutscene[13 + participant_index] != -1) {
				participant = gm_LookupEntityRecordById(cutscene[13 + participant_index]);
				if (participant != 0 && participant->cutscene_id != -1 && participant->cutscene_id != cutscene[0] &&
					(participant->entity_state.c == 6 || participant->entity_state.c == 7)) {
					return 0;
				}
			}
		}
	}
	if (cut_CheckMaster(cutscene) == 0) {
		return -1;
	}
	packet.cutscene_id = cutscene[0];
	packet.participant_ids = *(CUTSCENE_PARTICIPANT_IDS*) (cutscene + 13);
	cm_SendLogAction((int) "cut_CutsceneReady");
	command_id = cm_RequestCutsceneReady(&packet);
	cm_SendTraceEnd((int) "cut_CutsceneReady");
	while (cm_GetCommandStatus(command_id) == 0) {
		cm_StepCommandQueue();
	}
	return cm_GetCommandStatus(command_id) != 2;
}

/* --- cut_UpdateCutscenes.c --- */

/* SIZE 0xe */

typedef struct {
	int id;
	int done;
	unsigned char type;
	char pad9[3];
	int key;
	char pad10[8];
	GAME_TIMESTAMP t;
	unsigned char flags;
	char pad27;
	int busy;
	char pad2c[4];
	char active;
	char pad31[0xe3];
} CutsceneUpdEnt;
/* SIZE 0x114 */

typedef struct {
	EVENT_CHECK fn;
	char pad4[0x10];
} Kind;
/* SIZE 0x14 */

void gm_AddTime(GAME_TIMESTAMP*, int, int, int);
int gm_CompareGameTime(GAME_TIMESTAMP*, GAME_TIMESTAMP*);

/* ADDRESS: GOLDTL 0x004e6650 */
/* ADDRESS: GOLDDETL 0x004d2ea0 */
/* ADDRESS: GOLDDE 0x004e4cc0 */
int cut_UpdateCutscenes(void)
{
	GAME_TIMESTAMP t;
	int i;
	int r;

	for (i = 0; i < 96; i++) {
		if (((CutsceneUpdEnt*) cut_Cutscenes)[i].active != 0 && (((CutsceneUpdEnt*) cut_Cutscenes)[i].flags & 5) == 0) {
			t = ((CutsceneUpdEnt*) cut_Cutscenes)[i].t;
			gm_AddTime(&t, 0, -60, 0);
			if (((CutsceneUpdEnt*) cut_Cutscenes)[i].key == -1 &&
				((nt_NetSyncFlags & 8) != 0 || ((*(int*) &gm_ClientModeFlags) & 8) != 0)) {
				((CutsceneUpdEnt*) cut_Cutscenes)[i].key =
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c);
			}
			if (*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c) ==
					((CutsceneUpdEnt*) cut_Cutscenes)[i].key &&
				((CutsceneUpdEnt*) cut_Cutscenes)[i].busy == 0 &&
				gm_CompareGameTime(&(*(GAME_TIMESTAMP*) &gm_ClockTimestampNow), &t) > 0) {
				r = cut_CutsceneReady((int*) &((CutsceneUpdEnt*) cut_Cutscenes)[i]);
				if (r == -1) {
					gm_AddTime(&((CutsceneUpdEnt*) cut_Cutscenes)[i].t, 0, 5, 0);
					if (((CutsceneUpdEnt*) cut_Cutscenes)[i].t.hour >= 22) {
						gm_AddTime(&((CutsceneUpdEnt*) cut_Cutscenes)[i].t, 9, 0, 0);
					}
					continue;
				}
				if (r == 0) {
					gm_AddTime(&((CutsceneUpdEnt*) cut_Cutscenes)[i].t, 0, 30, 0);
					if (((CutsceneUpdEnt*) cut_Cutscenes)[i].t.hour >= 22) {
						gm_AddTime(&((CutsceneUpdEnt*) cut_Cutscenes)[i].t, 9, 0, 0);
					}
					continue;
				}
				if (((Kind*) (cutscene_Workspace.he_EventCallbacks + 0x10))[((CutsceneUpdEnt*) cut_Cutscenes)[i].type]
							.fn != 0 &&
					((Kind*) (cutscene_Workspace.he_EventCallbacks + 0x10))[((CutsceneUpdEnt*) cut_Cutscenes)[i].type]
							.fn((char*) &((CutsceneUpdEnt*) cut_Cutscenes)[i]) == 0) {
					cm_RequestRemoveCutscene(((CutsceneUpdEnt*) cut_Cutscenes)[i].id);
					continue;
				}
			}
			if (((Kind*) (cutscene_Workspace.he_EventCallbacks + 0x10))[((CutsceneUpdEnt*) cut_Cutscenes)[i].type].fn ==
					0 &&
				gm_CompareGameTime(
					&(*(GAME_TIMESTAMP*) &gm_ClockTimestampNow),
					&((CutsceneUpdEnt*) cut_Cutscenes)[i].t
				) > 0) {
				((CutsceneUpdEnt*) cut_Cutscenes)[i].done = 1;
			}
			if (gm_CompareGameTime(
					&(*(GAME_TIMESTAMP*) &gm_ClockTimestampNow),
					&((CutsceneUpdEnt*) cut_Cutscenes)[i].t
				) > 0 &&
				((CutsceneUpdEnt*) cut_Cutscenes)[i].done == 0) {
				if (cut_IsParticipant(
						*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c),
						(unsigned char*) &((CutsceneUpdEnt*) cut_Cutscenes)[i]
					) != 0 &&
					(((CutsceneUpdEnt*) cut_Cutscenes)[i].flags & 0x80) != 0) {
					if (*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c +
								 0x208) == ((CutsceneUpdEnt*) cut_Cutscenes)[i].id) {
						((CutsceneUpdEnt*) cut_Cutscenes)[i].done = 1;
					}
				}
				else if (
					((CutsceneUpdEnt*) cut_Cutscenes)[i].key ==
						*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c) &&
					(((CutsceneUpdEnt*) cut_Cutscenes)[i].flags & 2) != 0
				) {
					((CutsceneUpdEnt*) cut_Cutscenes)[i].done = 1;
				}
				else {
					cut_FreeCutscene(((CutsceneUpdEnt*) cut_Cutscenes)[i].id);
				}
			}
			if (gm_CompareGameTime(&(*(GAME_TIMESTAMP*) &gm_ClockTimestampNow), &t) > 0 &&
				((CutsceneUpdEnt*) cut_Cutscenes)[i].done != 0) {
				d2_InsideBuildingActive.active = 0;
				cut_ExecuteCutscene((int*) &((CutsceneUpdEnt*) cut_Cutscenes)[i]);
				cut_FreeCutscene(((CutsceneUpdEnt*) cut_Cutscenes)[i].id);
			}
		}
	}
	return 0;
}

/* --- cut_FindLowestIdFlaggedCutscene.c --- */
typedef struct {
	int id;
	char pad4[4];
	unsigned char type;
	char pad9[0xb];
	int key;
	char pad18[0xe];
	unsigned char flags;
	char pad27[9];
	char active;
	char pad31[3];
	int list[16];
	char tail[0xa0];
} Ent114;
/* SIZE 0x114 */

/* ADDRESS: GOLDDETL 0x004d3120 */
/* ADDRESS: GOLDDE 0x004e4f40 */
void* cut_FindLowestIdFlaggedCutscene(void)
{
	unsigned int best;
	int i;

	best = -1;
	for (i = 0; i < 96; i++) {
		if (((Ent114*) cut_Cutscenes)[i].active != 0 && ((Ent114*) cut_Cutscenes)[i].id != -1 &&
			(((Ent114*) cut_Cutscenes)[i].flags & 1) != 0 && best >= (unsigned int) ((Ent114*) cut_Cutscenes)[i].id) {
			best = ((Ent114*) cut_Cutscenes)[i].id;
		}
	}
	if (best != (unsigned int) -1) {
		return cut_FindCutsceneById(best);
	}
	return 0;
}

/* --- cut_RunPendingCutscenes.c --- */

/* ADDRESS: GOLDDETL 0x004d3160 */
/* ADDRESS: GOLDDE 0x004e4f80 */
char cut_RunPendingCutscenes(int idx)
{
	char ok;
	int* p;
	int saved;

	ok = 0;
	saved = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + idx * 0x21c + 0x208);
	p = cut_FindLowestIdFlaggedCutscene();
	while (p != 0) {
		if (cut_IsParticipant(
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + idx * 0x21c),
				(unsigned char*) p
			) != 0) {
			*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + idx * 0x21c + 0x208) = *p;
			cut_ExecuteCutscene(p);
			*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + idx * 0x21c + 0x208) = -1;
			ok = 1;
		}
		cut_FreeCutscene(*p);
		p = cut_FindLowestIdFlaggedCutscene();
	}
	cm_BeginPacketFieldDelta(
		((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + idx * 0x21c - 4,
		*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + idx * 0x21c)
	);
	cm_AppendCommandSyncField(
		4,
		1,
		(((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + idx * 0x21c + 0x208 - cm_AttrDeltaBase),
		&saved
	);
	cm_SendSetAttribute();
	return ok;
}

/* --- cut_FindCutscene.c --- */
/* ADDRESS: GOLDDETL 0x004d3230 */
/* ADDRESS: GOLDDE 0x004e5050 */
Ent114* cut_FindCutscene(int type, int key)
{
	int i;

	for (i = 0; i < 96; i++) {
		if (((Ent114*) cut_Cutscenes)[i].active != 0 && ((Ent114*) cut_Cutscenes)[i].type == type &&
			((Ent114*) cut_Cutscenes)[i].key == key) {
			return &((Ent114*) cut_Cutscenes)[i];
		}
	}
	return 0;
}

/* --- cut_FindCutsceneById.c --- */

/* ADDRESS: GOLD 0x004e50a0 */
/* ADDRESS: GOLDTL 0x004e6a30 */
/* ADDRESS: GOLDDETL 0x004d3280 */
/* ADDRESS: GOLDDE 0x004e50a0 */
char* cut_FindCutsceneById(int id)
{
	int i;
	int a;

	for (i = 0, a = (int) cut_Cutscenes; a < (int) cut_Cutscenes + 0x6780; a += 0x114, i++) {
		if (*(char*) (a + 0x30) != 0 && *(int*) a == id) {
			return (char*) ((int) cut_Cutscenes + i * 276);
		}
	}
	return 0;
}

/* --- gm_FindPlayerById.c --- */

/* ADDRESS: GOLD 0x004e50e0 */
/* ADDRESS: GOLDTL 0x004e6a70 */
/* ADDRESS: GOLDDETL 0x004d32c0 */
/* ADDRESS: GOLDDE 0x004e50e0 */
int gm_FindPlayerById(int id)
{
	int i;
	int a;

	i = 0;
	for (a = (int) cutscene_Workspace.cut_ParticipantSlots + 0x10;
		 a < (int) cutscene_Workspace.cut_ParticipantSlots + 0x35d0;
		 a += 0x35c, i++) {
		if (*(int*) a == id) {
			return ((int) cutscene_Workspace.cut_ParticipantSlots + i * 860);
		}
	}
	return 0;
}

/* --- cut_FindFreeCutscene.c --- */

/* ADDRESS: GOLDDETL 0x004d3300 */
/* ADDRESS: GOLDDE 0x004e5120 */
char* cut_FindFreeCutscene(void)
{
	int a;
	int i;

	i = 0;
	for (a = (int) cut_Cutscenes; a < (int) cut_Cutscenes + 0x6780; a += 0x114) {
		if (*(int*) a == -1) {
			return (char*) ((int) cut_Cutscenes + i * 0x114);
		}
		i++;
	}
	return 0;
}

/* --- cut_AllocCutscene.c --- */

#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLDDETL 0x004d3330 */
/* ADDRESS: GOLDDE 0x004e5150 */
char* cut_AllocCutscene(void* src)
{
	char* p;

	p = cut_FindFreeCutscene();
	if (p != 0) {
		memcpy(p, src, 0x114);
		*(int*) p = cut_NextCutsceneId;
		if (p[0x31] == 0) {
			p[0x31] = 8;
		}
	}
	return p;
}

/* --- cutscene.c --- */

char cut_Cutscenes[26496];

/* ADDRESS: GOLDDETL 0x004d3360 */
/* ADDRESS: GOLDDE 0x004e5180 */
void cut_FreeCutscene(int id)
{
	char* cutscene;

	cutscene = cut_FindCutsceneById(id);
	if (cutscene != 0) {
		memset(cutscene, 0, 0x114);
		*(int*) cutscene = -1;
	}
}

#ifndef REBREW_GOLD
void cut_FreeAllCutscenes(void)
{
	int record_address;

	for (record_address = (int) cut_Cutscenes; record_address < ((int) cut_Cutscenes + 0x6780);
		 record_address += 0x114) {
		if (*(int*) record_address != -1) {
			cut_FreeCutscene(*(int*) record_address);
		}
	}
}

#endif

/* ADDRESS: GOLDDETL 0x004d3390 */
/* ADDRESS: GOLDDE 0x004e51b0 */
int cut_AddParticipant(int id, int v)
{
	char* p;
	int i;

	p = cut_FindCutsceneById(id);
	if (p != 0) {
		for (i = 0; i < *(unsigned char*) (p + 0x30); i++) {
			if (*(int*) (p + 0x34 + i * 4) == v) {
				return 0;
			}
		}
		if (*(unsigned char*) (p + 0x30) < 0x10) {
			*(int*) (p + 0x34 + *(unsigned char*) (p + 0x30) * 4) = v;
			p[0x30]++;
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004d33f0 */
/* ADDRESS: GOLDDE 0x004e5210 */
int cut_RemoveParticipant(int a, int b)
{
	unsigned char* s;
	int i;

	s = (unsigned char*) cut_FindCutsceneById(a);
	if (s == 0) {
		return 0;
	}
	for (i = 0; i < s[0x30]; i++) {
		if (*(int*) (s + 0x34 + i * 4) == b) {
			*(int*) (s + 0x34 + i * 4) = -1;
			break;
		}
	}
	if (cut_ActiveCutscene != 0 && *cut_ActiveCutscene == a) {
		for (i = 0; i < 16; i++) {
			if (*(int*) (cutscene_Workspace.cut_ParticipantSlots + i * 0x35c + 0x10) == b) {
				*(int*) (cutscene_Workspace.cut_ParticipantSlots + i * 0x35c + 0x10) = -1;
				break;
			}
		}
	}
	return 1;
}

/* --- cut_SetRandSeed.c --- */

/* ADDRESS: GOLDTL 0x004e6c60 */
/* ADDRESS: GOLDDETL 0x004d3480 */
/* ADDRESS: GOLD 0x004e52a0 */
/* ADDRESS: GOLDDE 0x004e52a0 */
void cut_SetRandSeed(int seed)
{
	char buf[0x40];

	*(int*) &cutscene_Workspace.cut_RandomSeed = seed;
	sprintf(buf, "cut_randseed: %i", seed);
}

/* --- cut_GetRandSeed.c --- */
/* cut_GetRandSeed: format a message with the current global string. */

/* ADDRESS: GOLD 0x004e52c0 */
/* ADDRESS: GOLDTL 0x004e6c80 */
/* ADDRESS: GOLDDETL 0x004d34a0 */
/* ADDRESS: GOLDDE 0x004e52c0 */
char* cut_GetRandSeed(void)
{
	char buf[0x40];

	sprintf(buf, "cut_getrandseed: %i", cutscene_Workspace.cut_RandomSeed);
	return (char*) cutscene_Workspace.cut_RandomSeed;
}

/* --- cut_RandMod.c --- */

/* ADDRESS: GOLDDETL 0x004d34d0 */
/* ADDRESS: GOLDDE 0x004e52f0 */
int cut_RandMod(int n)
{
	char buf[0x40];

	if (n == 0) {
		return 0;
	}
	cutscene_Workspace.cut_RandomSeed = cutscene_Workspace.cut_RandomSeed * 0x41c64e6d + 0x3039;
	sprintf(buf, "cut_rnd: %i", ((unsigned short*) &cutscene_Workspace.cut_RandomSeed)[1] % 0x7fffu);
	return ((unsigned short*) &cutscene_Workspace.cut_RandomSeed)[1] % 0x7fffu % n;
}

/* --- cut_RandFloat.c --- */

/* ADDRESS: GOLDTL 0x004e6d20 */
/* ADDRESS: GOLDDETL 0x004d3540 */
/* ADDRESS: GOLDDE 0x004e5360 */
float cut_RandFloat(void)
{
	char buf[0x40];

	cutscene_Workspace.cut_RandomSeed = cutscene_Workspace.cut_RandomSeed * 0x41c64e6d + 0x3039;
	sprintf(
		buf,
		"cut_rndfloat: %f",
		((unsigned short*) &cutscene_Workspace.cut_RandomSeed)[1] % 0x7fffu * (1.0f / 32767.0f)
	);
	return ((unsigned short*) &cutscene_Workspace.cut_RandomSeed)[1] % 0x7fffu * (1.0f / 32767.0f);
}

/* --- d3_ApplyObjectTextureSetCallback.c --- */

void SelectTextureSet(int, int, int, int);

/* ADDRESS: GOLDTL 0x004e6da0 */
char d3_ApplyObjectTextureSetCallback(char* obj, int* id)
{
	int kind;
	int who;

	who = *id;
	kind = ((D3_OBJECT*) obj)->scene_kind;
	if (kind != 2 && kind != 4 && kind != 3) {
		if (strncmp(obj, "pfl_", 4) != 0 && strncmp(obj, "vg_", 3) != 0 && strncmp(obj, "!vg_", 4) != 0) {
			SelectTextureSet((int) obj, *(int*) (obj + 0x1cc), who, 1);
		}
	}
	return 1;
}

/* --- d2_group.c --- */
extern unsigned int d2_ProgressBarStartTick;
typedef struct {
	char pad0[0xc];
	int w;
	int h;
	char pad14[0x14];
	int* ids;
	int count;
} Screen;
typedef struct {
	char pad0[0x20];
	int kind;
	char pad24[0x2d0];
} Obj2f4;
typedef List8c_102cbc8 List8c;

extern char d2_MessageBoxActiveLock;

int d2_CreateRadioGroup(int n, ...);
void d2_UpdateRadioGroup(int);

/* ADDRESS: GOLD 0x004e53e0 */
/* ADDRESS: GOLDTL 0x004e6e20 */
/* ADDRESS: GOLDDETL 0x004d35c0 */
/* ADDRESS: GOLDDE 0x004e53e0 */
int d2_UpdateProgressBar(int h, int total, int reset)
{
	int pct;
	int v;

	pct = 100;
	if (reset != 0) {
		d2_ProgressBarStartTick = (*(unsigned int*) &gm_GameTicks);
		d2_ProgressBarTotalDuration = total;
		d2_SetElementEnabled(h, 0);
	}
	else {
		v =
			((1.0f -
			  (float) ((*(unsigned int*) &gm_GameTicks) - d2_ProgressBarStartTick) / d2_ProgressBarTotalDuration) *
			 100.0f);
		pct = max(v, 0);
	}
	d2_SetElementValue(h, 0, 100, pct);
	return pct;
}

/* ADDRESS: GOLDTL 0x004e6eb0 */
/* ADDRESS: GOLD 0x004e5470 */
/* ADDRESS: GOLDDE 0x004e5470 */
/* ADDRESS: GOLDDETL 0x004d3650 */
int d2_ShowMessageBox(char* text, unsigned int flags)
{
	int mode;
	int result;
	unsigned int start;
	int id;
	int f80;
	int h;
	int me;
	int list;
	int i;
	int k;

	start = (*(unsigned int*) &gm_GameTicks);
	id = -1;
	result = 0;
	if (d2_MessageBoxActiveLock != 0) {
		return 0;
	}
	mode = hud_State.main_LoopFlags & ~0x38;
	if (flags & 2) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_Autosize");
	}
	else if (flags & 0x10) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_BIG");
	}
	else if (flags & 0x20) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_VERY_BIG");
	}
	else if (flags & 0x100) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_NONE_PERGA");
		d2_SetForm(h, 1);
	}
	else {
		h = d2_LoadForm(0, 0, "misc\\Messagebox");
	}
	if (flags & 8) {
		mode = 0x717c6;
	}
	io_AppendText(text);
	me = d2_CurrentWindowId;
	d2_CenterDialogWindows(h);
	d2_MessageBoxActiveLock = 1;
	list = d2_CreateRadioGroup(0);
#if defined(REBREW_GOLD)
	for (i = 0; i < ((GuiWin*) d2_CurrentWindow)->count; i++) {
		k = ((GuiWin*) d2_CurrentWindow)->list[i];
		if (d2_GuiElementTable[k].kind != d2_CONTROL_WINDOW) {
#else
	for (i = 0; i < ((Screen*) d2_CurrentWindow)->count; i++) {
		k = ((Screen*) d2_CurrentWindow)->ids[i];
		if (((D2_CONTROL_TL*) d2_GuiElementTable)[k].kind != d2_CONTROL_WINDOW) {
#endif
			d2_AddToRadioGroup(list, k);
		}
	}
	d2_SelectRadioGroup(list, 0);
	d2_SetForm(h, 0);
#if !defined(REBREW_GOLD)
	f80 = flags & 0x80;
	if (f80) {
#else
	if (flags & 0x80) {
#endif
		id = d2_AddWindowValueGauge(
			0x1c,
#if defined(REBREW_GOLD)
			((GuiWin*) d2_CurrentWindow)->height - 0x18,
			((GuiWin*) d2_CurrentWindow)->width - 0x40,
#else
			((Screen*) d2_CurrentWindow)->h - 0x18,
			((Screen*) d2_CurrentWindow)->w - 0x40,
#endif
			0,
			500,
			0x83,
			0x42,
			d2_CurrentWindowId
		);
	}
	while (main_RunFrameLoop((int) d2_ShowMessageBox, mode) != 0) {
		d2_UpdateRadioGroup(list);
		if (flags & 0x40) {
			d2_BringFormToFront(h);
		}
#if defined(REBREW_GOLD)
		if (d2_MouseInputTables.d2_DialogButtonAction == 0 && d2_mouse_TailRegistry.d2_HoveredWindow == me) {
#else
		if (d2_MouseInputTables.d2_DialogButtonAction == 2 && d2_mouse_TailRegistry.d2_HoveredWindow == me) {
#endif
			result = ((List8c_102cbc8*) ((char*) d2_FramePool.d2_RadioGroups + 0x8))[list].n + 1;
			d2_DialogCloseRequested = 1;
		}
		else if (
			(d2_MouseInputTables.d2_DialogButtonAction == 1 && d2_mouse_TailRegistry.d2_HoveredWindow == me) ||
			io_LastKeyCode == 1
		) {
			result = 0;
			d2_DialogCloseRequested = 1;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
#if defined(REBREW_GOLD)
		if ((flags & 0x80) && id != -1) {
#else
		if (f80 && id != -1) {
#endif
			d2_SetElementValue(id, 0, 500, (int) ((*(unsigned int*) &gm_GameTicks) - start));
		}
		if ((flags & 4) && (*(unsigned int*) &gm_GameTicks) > start + 500) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_MessageBoxActiveLock = 0;
	d2_ClearRadioGroup(list);
	d2_DestroyForm(h);
	return result;
}

/* --- cut_registry.c --- */
extern void cut_RegisterEventCallbacks(
	int idx,
	EVENT_RUN runEvent,
	void* a3,
	void* a4,
	EVENT_CHECK checkEvent,
	unsigned char a6
);

struct CUTSCENE_EVENT_SLOT {
	int id;
	char rest[0x110];
};

void cut_HandleOfficeSessionEvent(char* obj, int* request);

void cut_RunAuctionBidDialog(char* a, int* b);

/* ADDRESS: GOLD 0x004e5730 */
/* ADDRESS: GOLDTL 0x004e7160 */
/* ADDRESS: GOLDDETL 0x004d3900 */
/* ADDRESS: GOLDDE 0x004e5730 */
void cut_RegisterEventCallbacks(
	int idx,
	EVENT_RUN runEvent,
	void* stepEvent,
	void* handleEvent,
	EVENT_CHECK checkEvent,
	unsigned char flags
)
{
	int o;

	o = idx * 20;
	*(EVENT_RUN*) (cutscene_Workspace.he_EventCallbacks + o) = runEvent;
	*(void**) (cutscene_Workspace.he_EventCallbacks + 4 + o) = stepEvent;
	*(void**) (cutscene_Workspace.he_EventCallbacks + 8 + o) = handleEvent;
	*(EVENT_CHECK*) (cutscene_Workspace.he_EventCallbacks + 0x10 + o) = checkEvent;
	*(unsigned char*) (cutscene_Workspace.he_EventCallbacks + 0xc + o) = flags;
}

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
void d2_NoOp(void);
#define cut_NoopTobyCutsceneStep d2_NoOp
#endif

/* ADDRESS: GOLD 0x004e5770 */
/* ADDRESS: GOLDTL 0x004e71a0 */
/* ADDRESS: GOLDDETL 0x004d3940 */
/* ADDRESS: GOLDDE 0x004e5770 */
void cut_InitCutsceneRegistry(void)
{
	int i;

	memset(((struct CUTSCENE_EVENT_SLOT*) cut_Cutscenes), 0, sizeof(struct CUTSCENE_EVENT_SLOT[96]));
	for (i = 0; i < 96; i++) {
		((struct CUTSCENE_EVENT_SLOT*) cut_Cutscenes)[i].id = -1;
	}
	cut_RegisterEventCallbacks(0, cut_RunTobyCutscene, (void*) cut_NoopTobyCutsceneStep, 0, 0, 0);
	cut_RegisterEventCallbacks(
		1,
		cut_RunOfficeSessions,
		(void*) cut_HandleOfficeSessionStep,
		(void*) cut_HandleOfficeSessionEvent,
		0,
		0
	);
	cut_RegisterEventCallbacks(
		2,
		cut_RunProzess,
		(void*) cut_PromptProzessChoice,
		(void*) cut_HandleProzessEvent,
		cut_NotifyProzess,
		0
	);
	cut_RegisterEventCallbacks(
		3,
		cut_RunCombatCutscene,
		(void*) cut_SkipCombatCutscene,
		0,
		cut_NotifyCombatCutscene,
		1
	);
	cut_RegisterEventCallbacks(
		4,
		cut_MainDuell,
		(void*) d2_RunDuellPromptDialog,
		(void*) cut_SelectDuellResponse,
		cut_NotifyDuell,
		0
	);
	cut_RegisterEventCallbacks(5, cut_PlayHinrichtung, 0, 0, cut_NotifyHinrichtung, 0);
	cut_RegisterEventCallbacks(6, cut_PlayHochzeitCutscene, 0, 0, gm_NotifyHochzeit, 0);
	cut_RegisterEventCallbacks(7, cut_PlayBirthCutscene, 0, 0, gm_NotifyGeburt, 0);
	cut_RegisterEventCallbacks(8, cut_PlayDeathCutscene, 0, 0, cut_CheckDeathCutscene, 0);
	cut_RegisterEventCallbacks(9, cut_RunPleiteCutscene, 0, 0, 0, 0);
	cut_RegisterEventCallbacks(
		10,
		cut_RunAuction,
		(void*) cut_RunAuctionBidDialog,
		(void*) cut_HandleAuctionEvent,
		cut_BroadcastCutsceneNotice,
		1
	);
	cut_RegisterEventCallbacks(11, he_RunSalonEvent, 0, 0, 0, 0);
	cut_ResetEventSlots(0);
}
