#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
static const float flt_0_002 = 0.002f;
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#ifdef REBREW_GOLD
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
#endif
char* gm_LookupEntityRecordById(int id);
int evt_StartGfxScript(int a1, int a2);
void cut_WaitForScript(int a1);
int sb_LoadLocalizedSampleBankIfAllowed(char* name, int a2);
int d3snd_PlaySoundEffectIfAllowed(int a1, int a2, char* name, int mode);
int msx_StartAmbientTrack(char* snd, int flag);
int cut_RandMod(int straftat_zahl);
void msx_StartMusicIfAllowed(char* snd);
int sb_CheckVoicePlaying(int a1);
void d2_SetForm(int k, int i);
unsigned int* gm_SelectEntityHeadSet(unsigned int a0);
int io_AppendText(char*, ...);
int sprintf(char*, const char*, ...);
unsigned int strlen(const char*);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
int d3snd_QueueSoundIfAllowed(int a1, int a2, char* s, int a4, int a5);

int gm_CalcTrialTortureFee(int a, int b);
int gm_CalcTrialTortureRounds(void* m);
void cut_EvaluateTortureStep(void* m);
int cm_RequestTransferCurrencyNoKill(
	int destination_entity_id,
	int source_entity_id,
	unsigned char slot_kind,
	int amount
);
void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode);
int gm_HasActiveSpecialObject(int a, int b);
void gm_ValidateProzessCharge(int a, int b);
void cut_FormatProzessPunishment(int a, int b, char* s);
void cut_ExecuteProzessPunishment(int a, int b, int c, int d, int e);
int* gm_GetEntityTableEntry(int a);
void gm_IncrementMissionActionCount(int a, int b);
void msx_RestoreMusicIfAllowed(void);
void msx_StopAmbientTrack(int a);
void d3_SelectSceneContext(int a, int b);
void cut_UnloadSampleBank(int a);

typedef struct S2d {
	char b[0x2d];
} S2d;

int gs_FormatStraftatText(int a, S2d s, int c);
void cut_RunTurnRound(unsigned char* cutscene, int id);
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

extern char gm_EntityIdField[];
static char str_N[] = "$N";
extern char str_dollar_C[];

/* ADDRESS: GOLDTL 0x004dcf50 */
/* ADDRESS: GOLD 0x004db700 */
/* ADDRESS: GOLDDE 0x004db700 */
int cut_RunProzess(int event)
{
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
		athmo = msx_StartAmbientTrack("Athmos\\Athmo_sitzung.mp3", 0x40);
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
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-create2.esc", (int) namen_buf);
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter.esc", (int) "2");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer1.esc", (int) "2");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer2.esc", (int) "2");
	skript_hnd = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-intro.esc", (int) "");
	cut_WaitForScript(skript_hnd);
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter-reden.esc", (int) "");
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
	skript_hnd = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-klaeger.esc", (int) "1");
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
			straftat_auswahl[auswahl_zahl] = cm_CrimeRecords[straftat_liste[auswahl_zahl]].id;
		}
		for (rest = auswahl_zahl; rest < 0x20; rest++) {
			straftat_auswahl[rest] = -1;
		}
		for (erste = 0; erste < straftat_zahl; erste++) {
			if (flags[erste] != -1) {
				STRAFTAT_RECORD tat;

				flags[erste] = 1;
				tat = cm_CrimeRecords[straftat_liste[erste]];
				for (zweite = erste + 1; zweite < straftat_zahl; zweite++) {
					if (flags[zweite] != -1) {
						STRAFTAT_RECORD vergleich;

						vergleich = cm_CrimeRecords[straftat_liste[zweite]];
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

			tat = cm_CrimeRecords[straftat_liste[tat_nr]];
			gm_GetLawEntry(tat.kind, &gesetz);
			anzahl = flags[tat_nr];
			anklage_summe += (float) gesetz.strafmass * gesetz_faktor;
			if (anzahl != -1) {
				skript_hnd = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-klaeger.esc", (int) "1");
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
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter-reden.esc", (int) "");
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
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-angeklagter.esc", (int) "0");
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
	{
		int id;
		int idx;

		cut_RunTurnRound((unsigned int*) event, (int) &msg);
		id = *(int*) (event + 0xc);
		idx = gm_LocalPlayerSlot;
		if (id == *(int*) (gm_EntityIdField + idx * 540)) {
			gs_ClearStraftatenByIds(angeklagter->entity_id.s32, auswahl_zahl, straftat_auswahl);
		}
	}
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-angeklagter.esc", (int) "1");
	{
		int cnt2;
		int idx;
		int verdict;

		cnt2 = *(unsigned char*) (event + 0x30);
		idx = 0;
		if (cnt2 > 0) {
			do {
				if (*(int*) (cut_ParticipantSlots + 0x10 + idx * 0x35c) == msg.id[1]) {
					break;
				}
				idx++;
			} while (idx < cnt2);
		}
		msg.f0c = *(float*) (cut_ParticipantSlots + 0x98 + idx * 0x35c);
		verdict = *(int*) (cut_TrialVerdicts + idx * 0x35c);
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (str_dollar_C));
		msg.state = 4;
		if (verdict == 1) {
			float fm;

			fm = gm_CalcEntityFavor(angeklagter->entity_index.u16, richter->entity_index.u16, 1);
			msg.i08 = verdict;
			fm *= anklage_summe;
			fm *= flt_0_002;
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
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer1.esc", (int) "1");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer2.esc", (int) "1");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter-reden.esc", (int) "1");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter.esc", (int) "");

	/* ---- 0x4dd976: msg.state == 1 follow-up ---- */
	if (msg.state == 1) {
		msg.pad[1] = gm_CalcTrialTortureFee((int) anklaeger, (int) angeklagter);
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (str_dollar_C));
		io_AppendText((char*) (0x14ca), anklaeger->entity_index.u16, angeklagter->entity_index.u16, msg.pad[1]);
		cut_WaitTicks(4);
		skript_hnd = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-folter-1.esc", (int) "");
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (str_dollar_C));
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
		cut_RunTurnRound((unsigned int*) event, (int) &msg);
		cut_WaitForScript(skript_hnd);
		{
			int cnt2;
			cnt2 = *(unsigned char*) (event + 0x30);
			i = 0;
			if (cnt2 > 0) {
				do {
					if (*(int*) (cut_ParticipantSlots + 0x10 + i * 0x35c) == msg.id[0]) {
						break;
					}
					i++;
				} while (i < cnt2);
			}
		}
		urteil = *(int*) (cut_TrialVerdicts + i * 0x35c);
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
			skript_hnd = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-folter-3.esc", (int) "");
			msg.pad[6] = 1;
		}
		else {
			skript_hnd = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-folter-2.esc", (int) "");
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
			if (*(int*) (event + 0xc) == *(int*) (gm_EntityIdField + spieler_slot * 540)) {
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
			skript_hnd = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-klaeger.esc", (int) "0");
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
			cut_RunTurnRound((unsigned int*) event, (int) &msg);
			{
				int cnt2;
				cnt2 = *(unsigned char*) (event + 0x30);
				i = 0;
				if (cnt2 > 0) {
					do {
						if (*(int*) (cut_ParticipantSlots + 0x10 + i * 0x35c) == msg.id[0]) {
							break;
						}
						i++;
					} while (i < cnt2);
				}
			}
			cut_WaitForScript(skript_hnd);
			skript_hnd = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-klaeger.esc", (int) "1");
			urteil = *(int*) (cut_TrialVerdicts + i * 0x35c) & 0xf;
			msg.pad[3] = max(min(urteil, 6), 0);
			msg.pad[4] = gm_CalcTrialTortureRounds(&msg);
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
			cut_RunTurnRound((unsigned int*) event, (int) &msg);
			{
				int cnt2;
				cnt2 = *(unsigned char*) (event + 0x30);
				i = 0;
				if (cnt2 > 0) {
					do {
						if (*(int*) (cut_ParticipantSlots + 0x10 + i * 0x35c) == msg.id[5]) {
							break;
						}
						i++;
					} while (i < cnt2);
				}
			}
			msg.pad[5] = *(int*) (cut_TrialVerdicts + i * 0x35c);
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
			evt_StartGfxScript((int) "cutscenes\\prozess\\folter-create.esc", (int) namen_buf);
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
			skript_hnd = evt_StartGfxScript((int) format_buf, (int) "");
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
				io_AppendText((char*) (str_N));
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
		skript_hnd = evt_StartGfxScript((int) "cutscenes\\prozess\\folterexit.esc", (int) "");
		if (skript_hnd != 0) {
			cut_WaitForScript(skript_hnd);
		}
		if (cut_SkipMode == 0 && szenen_kontext != -1) {
			d3_SelectSceneContext(szenen_kontext, 0);
		}
	}
	/* 0x4de6e0 */
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter.esc", (int) "1");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer1.esc", (int) "1");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer2.esc", (int) "1");
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (str_dollar_C));
	if (msg.pad[6] != 0) {
		bank_h0 = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_6_FOLTERERGEBNIS.sbf", 0);
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter-reden.esc", (int) "");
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
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter-reden.esc", (int) "");
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (str_dollar_C));
	io_AppendText((char*) (0x1523));
	cut_WaitTicks(4);
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter.esc", (int) "1");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer1.esc", (int) "1");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer2.esc", (int) "1");
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
	cut_RunTurnRound((unsigned int*) event, (int) &msg);
	cut_UnloadSampleBank(bank_anklage);
	{
		int cnt2;
		cnt2 = *(unsigned char*) (event + 0x30);
		i = 0;
		if (cnt2 > 0) {
			do {
				if (*(int*) (cut_ParticipantSlots + 0x10 + i * 0x35c) == msg.id[2]) {
					break;
				}
				i++;
			} while (i < cnt2);
		}
	}
	bank_strafe = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_6_ABSTIMMUNG_ERGEBNISSE.sbf", 0);
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-abstimmen-3.esc", (int) "");
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (str_dollar_C));
	io_AppendText((char*) (0x1528), richter->entity_index.u16);
	cut_WaitTicks(2);
	akkumulator = *(int*) (cut_TrialVerdicts + i * 0x35c);
	d3snd_QueueSoundIfAllowed(
		richter->entity_index.u16,
		bank_strafe,
		"_PROZESS_6_ABSTIMMUNG_ERGEBNISSE",
		cut_RandMod(3) + *(int*) (cut_TrialVerdicts + i * 0x35c) * 3,
		0x64
	);
	io_AppendText((char*) (akkumulator + 0x152c));
	cut_WaitTicks(2);
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter.esc", (int) "1");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer1.esc", (int) "1");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer2.esc", (int) "1");
	if (msg.id[3] != -1) {
		int ereignis_x74;
		char* name_zeiger;

		ereignis_x74 = *(int*) (cut_TrialVoteRecord1Field84 + i * 0x35c);
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-abstimmen-1.esc", (int) "");
		d2_SetForm(cut_DuelHudFormId, 0);
		name_zeiger = gm_LookupEntityRecordById(msg.id[3]);
		io_AppendText((char*) (str_N));
		io_AppendText((char*) (0x1528), *(unsigned short*) name_zeiger);
		cut_WaitTicks(2);
		io_AppendText((char*) (ereignis_x74 + 0x152c));
		d3snd_QueueSoundIfAllowed(
			zeuge_a->entity_index.u16,
			bank_strafe,
			"_PROZESS_6_ABSTIMMUNG_ERGEBNISSE",
			cut_RandMod(3) + *(int*) (cut_TrialVoteRecord1Field84 + i * 0x35c) * 3,
			0x64
		);
		cut_WaitTicks(2);
		akkumulator += *(int*) (cut_TrialVoteRecord1Field84 + i * 0x35c);
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer1.esc", (int) "2");
	}
	if (msg.id[4] != -1) {
		int ereignis_x74;
		char* name_zeiger;

		ereignis_x74 = *(int*) (cut_TrialVoteRecord2Field84 + i * 0x35c);
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-abstimmen-2.esc", (int) "");
		d2_SetForm(cut_DuelHudFormId, 0);
		name_zeiger = gm_LookupEntityRecordById(msg.id[4]);
		io_AppendText((char*) (str_N));
		io_AppendText((char*) (0x1528), *(unsigned short*) name_zeiger);
		cut_WaitTicks(2);
		io_AppendText((char*) (ereignis_x74 + 0x152c));
		d3snd_QueueSoundIfAllowed(
			zeuge_b->entity_index.u16,
			bank_strafe,
			"_PROZESS_6_ABSTIMMUNG_ERGEBNISSE",
			cut_RandMod(3) + *(int*) (cut_TrialVoteRecord2Field84 + i * 0x35c) * 3,
			0x64
		);
		cut_WaitTicks(2);
		akkumulator += *(int*) (cut_TrialVoteRecord2Field84 + i * 0x35c);
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer2.esc", (int) "2");
	}
	/* 0x4deb1c */
	cut_UnloadSampleBank(bank_strafe);
	cut_UnloadSampleBank(bank_h0);
	bank_h14 = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_8.sbf", 0);
	if ((unsigned int) akkumulator < 2) {
		/* 0x4deb4a: guilty verdict */
		bank_strafe = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_7_SCHULDIG.sbf", 0);
		bank_h0 = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_7_STRAFEN.sbf", 0);
		msg.state = 5;
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-abstimmen-3.esc", (int) "");
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter-reden.esc", (int) "");
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
		cut_RunTurnRound((unsigned int*) event, (int) &msg);
		{
			int cnt2;
			cnt2 = *(unsigned char*) (event + 0x30);
			i = 0;
			if (cnt2 > 0) {
				do {
					if (*(int*) (cut_ParticipantSlots + 0x10 + i * 0x35c) == msg.id[2]) {
						break;
					}
					i++;
				} while (i < cnt2);
			}
		}
		urteil = *(int*) (cut_TrialVerdicts + i * 0x35c);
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
		gm_ValidateProzessCharge((int) angeklagter, urteil);
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
		d2_SetForm(cut_DuelHudFormId, 0);
		cut_FormatProzessPunishment((int) angeklagter, urteil, datei_buf);
		io_AppendText((char*) ((int) datei_buf));
		if (angeklagter->f_166.c != 0) {
			if (urteil == 4 || urteil == 6 || urteil == 8) {
				int* p;

				p = gm_GetEntityTableEntry((int) anklaeger);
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
		if (*(int*) (event + 0xc) == *(int*) (gm_EntityIdField + spieler_slot * 540)) {
			cut_ExecuteProzessPunishment((int) angeklagter, urteil, (int) richter, (int) zeuge_a, (int) zeuge_b);
		}
		io_AppendText((char*) (0x1531));
		spieler_slot = gm_LocalPlayerSlot;
		if (*(int*) (event + 0xc) == *(int*) (gm_EntityIdField + spieler_slot * 540)) {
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
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-abstimmen-3.esc", (int) "");
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (str_dollar_C));
		io_AppendText((char*) (0x152e), angeklagter->entity_index.u16);
		cut_WaitTicks(4);
		io_AppendText((char*) (str_dollar_C));
		io_AppendText((char*) (0x1557), msg.pad[0], anklaeger->entity_index.u16);
		cut_WaitTicks(4);
		spieler_slot = gm_LocalPlayerSlot;
		if (*(int*) (event + 0xc) == *(int*) (gm_EntityIdField + spieler_slot * 540)) {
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
	if (*(int*) (event + 0xc) == *(int*) (gm_EntityIdField + spieler_slot * 540)) {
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
	skript_hnd = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-ende.esc", (int) "");
	cut_WaitForScript(skript_hnd);
	skript_hnd = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-exit.esc", (int) "");
	cut_WaitForScript(skript_hnd);
	if (athmo != 0) {
		msx_StopAmbientTrack(athmo);
	}
	msx_RestoreMusicIfAllowed();
	d3snd_StopTrackedVoices();
	if (prozess_bank != 0) {
		cut_UnloadSampleBank(prozess_bank);
	}
	if (bank_h0 != 0) {
		cut_UnloadSampleBank(bank_h0);
	}
	if (bank_strafe != 0) {
		cut_UnloadSampleBank(bank_strafe);
	}
	if (bank_h14 != 0) {
		cut_UnloadSampleBank(bank_h14);
	}
	if (bank_gestehen != 0) {
		cut_UnloadSampleBank(bank_gestehen);
	}
	if (bank_methode != 0) {
		cut_UnloadSampleBank(bank_methode);
	}
	if (bank_weiter != 0) {
		cut_UnloadSampleBank(bank_weiter);
	}
	if (bank_folter1 != 0) {
		cut_UnloadSampleBank(bank_folter1);
	}
	if (bank_folter2 != 0) {
		cut_UnloadSampleBank(bank_folter2);
	}
	if (bank_unschuld != 0) {
		cut_UnloadSampleBank(bank_folter2);
	}

	return;
}
