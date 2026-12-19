#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern int cut_SkipMode;
extern int cut_DuelHudFormId;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
extern float flt_0_002;
#include "Develop/DieGildeAddOn/game/client_straftat.h"
extern char cut_TrialVoteRecord1Field84[];
extern char cut_TrialVoteRecord2Field84[];

#include "Develop/DieGildeAddOn/game/game_law.h"
char* gm_LookupEntityRecordById(int id);
int evt_StartGfxScript(int a1, int a2);
void cut_WaitForScript(int a1);
int sb_LoadLocalizedSampleBankIfAllowed(char* name, int a2);
int d3snd_PlaySoundEffectIfAllowed(int a1, int a2, char* name, int mode);
int msx_StartAmbientTrack(char* snd, int flag);
int cut_RandMod(int n);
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

typedef struct CMsg {
	int state;             /* +0x00 */
	float f04;             /* +0x04 */
	int i08;               /* +0x08 */
	float f0c;             /* +0x0c */
	unsigned char text[4]; /* +0x10 */
	int id[6];             /* +0x14 */
	int pad[9];            /* +0x2c */
	int hnd[8];
} CMsg;

/* ADDRESS: GOLDTL 0x004dcf50 */
int cut_RunProzess(int event)
{
	CMsg msg;
	union {
		float f[5];
		int i[9];
		char c[0x2d];
	} tbl;
	union {
		int i[9];
		char c[0x2d];
	} rec;
	char str[0x100];
	int list[0x20];
	int sel[0x20];
	char work[0x100];
	char buf[0x200];
	int i;
	int j;
	int n;
	int cnt;
	float f;
	float fsum;
	ENTITY_SLOT* angeklagter;
	ENTITY_SLOT* anklaeger;
	ENTITY_SLOT* richter;
	ENTITY_SLOT* zeuge_a;
	ENTITY_SLOT* zeuge_b;
	char* beisitzer;
	int h;
	int h2;
	int hWait;
	int h0;
	int h14;
	int hStrafe;
	int hAnk;
	int x74;
	int st;
	int rnd;
	int votes;
	int eIdx;
	int didFolter;
	int div3;
	int acc;
	char* end;
	char* pend;
	char* nam;
	char* pent;
	char c1c;

	msg.hnd[7] = 0;
	msg.hnd[6] = -1;
	msg.hnd[4] = 0;
	msg.hnd[3] = 0;
	msg.hnd[1] = 0;
	msg.hnd[2] = 0;
	msg.hnd[5] = 0;
	msg.hnd[0] = 0;
	tbl.f[0] = 1.4f;
	tbl.f[1] = 1.2f;
	tbl.f[2] = 1.0f;
	tbl.f[3] = 0.8f;
	tbl.f[4] = 0.6f;
	gm_GetLawEntry(0, rec.i);
	i = rec.i[6];
	if (i < 4) {
		if (i <= 0) {
			i = 0;
		}
	}
	else {
		i = 4;
	}
	f = tbl.f[i];
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
	cut_StartSceneCutscene("Gericht.ed3");
	msg.state = 0;
	msg.f04 = 0.0f;
	msg.i08 = 0;
	msg.f0c = 1000.0f;
	msg.id[0] = *(int*) (event + 0x34);
	msg.id[1] = *(int*) (event + 0x38);
	msg.id[2] = *(int*) (event + 0x3c);
	msg.text[0] = 10;
	msg.text[1] = 0;
	msg.id[3] = *(int*) (event + 0x40);
	msg.id[4] = *(int*) (event + 0x44);
	msg.pad[0] = 0;
	msg.pad[1] = 0;
	msg.pad[2] = 0;
	msg.pad[3] = 0;
	msg.pad[4] = 0;
	msg.pad[5] = 0;
	msg.pad[6] = 0;
	msg.pad[7] = 0;
	msg.pad[8] = 0;
	msg.id[5] = *(int*) (event + 0x48);
	n = gs_CollectStraftatenByState(*(int*) (event + 0x7c), list);
	msg.text[1] = (char) n;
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
		msg.hnd[7] = msx_StartAmbientTrack("Athmos\\Athmo_sitzung.mp3", 0x40);
	}
	if (cut_RandMod(2) != 0) {
		msx_StartMusicIfAllowed("cd2\\ArmerDelinquent.mp3");
	}
	else {
		msx_StartMusicIfAllowed("cd2\\ImKerker.mp3");
	}
	h2 = sb_LoadLocalizedSampleBankIfAllowed("ADDON\\PROZESS_NEU.sbf", 0);
	msg.pad[0] = gm_CalcTrialCourtFee((unsigned short*) anklaeger, (unsigned short*) angeklagter);
	sprintf(str, "%s ", (char*) gm_SelectEntityHeadSet(richter->entity_index.u16) + 4);
	end = str + strlen(str);
	sprintf(end, "%s ", (char*) gm_SelectEntityHeadSet(anklaeger->entity_index.u16) + 4);
	end = str + strlen(str);
	sprintf(end, "%s ", (char*) gm_SelectEntityHeadSet(angeklagter->entity_index.u16) + 4);
	end = str + strlen(str);
	sprintf(end, "%s ", (char*) gm_SelectEntityHeadSet(zeuge_a->entity_index.u16) + 4);
	end = str + strlen(str);
	sprintf(end, "%s", (char*) gm_SelectEntityHeadSet(zeuge_b->entity_index.u16) + 4);
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-create2.esc", (int) str);
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter.esc", (int) "2");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer1.esc", (int) "2");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer2.esc", (int) "2");
	cut_WaitForScript(evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-intro.esc", (int) ""));
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter-reden.esc", (int) "");
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (0x1491));
	hWait = d3snd_PlaySoundEffectIfAllowed(richter->entity_index.u16, h2, "_PROZESS_NEU", 5);
	while (hWait != 0 && sb_CheckVoicePlaying(hWait) != 0) {
		cut_WaitTicks(1);
	}
	cut_WaitTicks(1);
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (0x6811b0));
	io_AppendText(
		(char*) (0x1492),
		anklaeger->entity_index.u16,
		angeklagter->entity_index.u16,
		anklaeger->entity_index.u16
	);
	cut_WaitTicks(4);
	h = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-klaeger.esc", (int) "1");
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (0x6811b0));
	io_AppendText((char*) (0x1499), angeklagter->entity_index.u16);
	hWait = d3snd_PlaySoundEffectIfAllowed(anklaeger->entity_index.u16, h2, "_PROZESS_NEU", angeklagter->gender.c == 1);
	while (hWait != 0 && sb_CheckVoicePlaying(hWait) != 0) {
		cut_WaitTicks(1);
	}
	cut_WaitTicks(1);
	cut_WaitForScript(h);
	{
		int flags[0x20];

		for (i = 0; i < 0x20; i++) {
			flags[i] = 0;
		}
		cnt = 0;
		if (n > 0) {
			do {
				sel[cnt++] = cm_CrimeRecords[list[cnt]].id;
			} while (cnt < n);
		}
		for (i = cnt; i < 0x20; i++) {
			sel[i] = -1;
		}
		if (n > 0) {
			for (i = 0; i < n; i++) {
				if (flags[i] == -1) {
					continue;
				}
				flags[i] = 1;
				memcpy(rec.c, &cm_CrimeRecords[list[i]], 45);
				for (j = i + 1; j < n; j++) {
					if (flags[j] == -1) {
						continue;
					}
					c1c = rec.c[0x1c];
					memcpy(tbl.c, &cm_CrimeRecords[list[j]], 45);
					if (c1c == tbl.c[0x1c]) {
						flags[j] = -1;
						flags[i] += 1;
					}
				}
			}
		}
		fsum = 0.0f;
		for (j = 0; j < n; j++) {
			memcpy(rec.c, &cm_CrimeRecords[list[j]], 45);
			gm_GetLawEntry(rec.c[0x1c] & 0xff, tbl.i);
			h = flags[j];
			fsum += (float) tbl.i[3] * f;
			if (h != -1) {
				h = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-klaeger.esc", (int) "1");
				gs_FormatStraftatText((int) work, *(S2d*) rec.c, h);
				d2_SetForm(cut_DuelHudFormId, 0);
				io_AppendText((char*) (0x68c998));
				io_AppendText((char*) ((int) work));
				hWait = d3snd_PlaySoundEffectIfAllowed(
					anklaeger->entity_index.u16,
					h2,
					"_PROZESS_GESETZ",
					tbl.c[0x1e] & 0xff
				);
				while (hWait != 0 && sb_CheckVoicePlaying(hWait) != 0) {
					cut_WaitTicks(1);
				}
				cut_WaitTicks(1);
				cut_RandMod(0x1e);
				io_AppendText((char*) (0x6811b0));
				cut_WaitForScript(h);
			}
		}
	}
	msg.f04 = fsum;
	didFolter = 0;
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter-reden.esc", (int) "");
	io_AppendText((char*) (0x14ba), angeklagter->entity_index.u16, n);
	hWait = d3snd_PlaySoundEffectIfAllowed(
		anklaeger->entity_index.u16,
		h2,
		"_PROZESS_NEU",
		(angeklagter->gender.c != 0) + 2
	);
	while (hWait != 0 && sb_CheckVoicePlaying(hWait) != 0) {
		cut_WaitTicks(1);
	}
	cut_WaitTicks(1);
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (0x6811b0));
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-angeklagter.esc", (int) "0");
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
	{
		int id;
		int idx;

		cut_RunTurnRound((unsigned int*) event, (int) &msg);
		id = *(int*) (event + 0xc);
		idx = gm_LocalPlayerSlot;
		if (id == *(int*) (0x7f4ca4 + idx * 540)) {
			gs_ClearStraftatenByIds(angeklagter->entity_id.s32, cnt, sel);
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
				if (*(int*) (0x9b0e30 + idx * 0x35c) == msg.id[1]) {
					break;
				}
				idx++;
			} while (idx < cnt2);
		}
		msg.f0c = *(float*) (0x9b0eb8 + idx * 0x35c);
		verdict = *(int*) (cut_TrialVerdicts + idx * 0x35c);
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (0x6811b0));
		msg.state = 4;
		if (verdict == 1) {
			float fm;

			fm = gm_CalcEntityFavor(angeklagter->entity_index.u16, anklaeger->entity_index.u16, 1);
			msg.i08 = verdict;
			fm *= fsum;
			fm *= flt_0_002;
			msg.f04 = fsum - fm;
			h = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_3_SCHULDIG.sbf", 0);
			d3snd_QueueSoundIfAllowed(angeklagter->entity_index.u16, h, "_PROZESS_3_SCHULDIG", 0, 0);
			io_AppendText((char*) (0x14bd), angeklagter->entity_index.u16, 0x14be);
		}
		else {
			h = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_3_NICHT_SCHULDIG.sbf", 0);
			msg.i08 = 0;
			d3snd_QueueSoundIfAllowed(angeklagter->entity_index.u16, h, "_PROZESS_3_NICHT_SCHULDIG", 0, 0);
			io_AppendText((char*) (0x14bd), angeklagter->entity_index.u16, 0x14c4);
			if (beisitzer != 0 && n > 2) {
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
		io_AppendText((char*) (0x6811b0));
		io_AppendText((char*) (0x14ca), anklaeger->entity_index.u16, angeklagter->entity_index.u16, msg.pad[1]);
		cut_WaitTicks(4);
		h = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-folter-1.esc", (int) "");
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (0x6811b0));
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
		cut_RunTurnRound((unsigned int*) event, (int) &msg);
		cut_WaitForScript(h);
		{
			int cnt2;
			cnt2 = *(unsigned char*) (event + 0x30);
			i = 0;
			if (cnt2 > 0) {
				do {
					if (*(int*) (0x9b0e30 + i * 0x35c) == msg.id[0]) {
						break;
					}
					i++;
				} while (i < cnt2);
			}
		}
		st = *(int*) (cut_TrialVerdicts + i * 0x35c);
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (0x6811b0));
		if (st == 1) {
			rnd = cut_RandMod(6);
			votes = cut_RandMod(6);
			msg.hnd[2] = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_4_FOLTER_1.sbf", 0);
			msg.hnd[5] = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_4_FOLTER_2.sbf", 0);
			d3snd_QueueSoundIfAllowed(anklaeger->entity_index.u16, msg.hnd[2], "_PROZESS_4_FOLTER_1", rnd, 0x32);
			d3snd_QueueSoundIfAllowed(anklaeger->entity_index.u16, msg.hnd[5], "_PROZESS_4_FOLTER_2", votes, 0x12c);
			io_AppendText((char*) (0x14d9));
			cut_WaitTicks(1);
			io_AppendText((char*) (0x6811b0));
			h = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-folter-3.esc", (int) "");
			msg.pad[6] = 1;
		}
		else {
			h = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-folter-2.esc", (int) "");
			io_AppendText((char*) (0x14d8));
			msg.pad[6] = 0;
		}
		cut_WaitTicks(4);
		cut_WaitForScript(h);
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
			tbl.i[0] = 0x14ed;
			tbl.i[1] = 0x14f2;
			tbl.i[2] = 0x14f7;
			tbl.i[3] = 0x14fc;
			tbl.i[4] = 0x1501;
			tbl.i[5] = 0x1506;
			tbl.i[6] = 0x150b;

			eIdx = gm_LocalPlayerSlot;
			if (*(int*) (event + 0xc) == *(int*) (0x7f4ca4 + eIdx * 540)) {
				div3 = msg.pad[1] / 3;
				cm_RequestTransferCurrencyNoKill(
					richter->entity_id.s32,
					anklaeger->entity_id.s32,
					*(signed char*) 0x773d75,
					div3
				);
				cm_RequestTransferCurrencyNoKill(
					zeuge_a->entity_id.s32,
					anklaeger->entity_id.s32,
					*(signed char*) 0x773d75,
					div3
				);
				cm_RequestTransferCurrencyNoKill(
					zeuge_b->entity_id.s32,
					anklaeger->entity_id.s32,
					*(signed char*) 0x773d75,
					div3
				);
			}

			/* 0x4de05c */
			memcpy(work, "cutscenes\\prozess\\folter\\", 26);
			pend = work + strlen(work);
			pent = gm_LookupEntityRecordById(*(int*) (event + 0x48));
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText((char*) (0x6811b0));
			h = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-klaeger.esc", (int) "0");
			msg.state = 2;
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
			cut_RunTurnRound((unsigned int*) event, (int) &msg);
			{
				int cnt2;
				cnt2 = *(unsigned char*) (event + 0x30);
				i = 0;
				if (cnt2 > 0) {
					do {
						if (*(int*) (0x9b0e30 + i * 0x35c) == msg.id[0]) {
							break;
						}
						i++;
					} while (i < cnt2);
				}
			}
			cut_WaitForScript(h);
			h = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-klaeger.esc", (int) "1");
			st = *(int*) (cut_TrialVerdicts + i * 0x35c) & 0xf;
			if (st >= 6) {
				msg.pad[3] = 6;
			}
			else {
				msg.pad[3] = st;
			}
			msg.pad[4] = gm_CalcTrialTortureRounds(&msg);
			msg.pad[5] = 0;
			sprintf(buf, "PROZESS_5_FOLTER2_%s.sbf", folterName[st]);
			msg.hnd[4] = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_5_FOLTER2_GESTEHEN.sbf", 0);
			msg.hnd[3] = sb_LoadLocalizedSampleBankIfAllowed(buf, 0);
			msg.hnd[1] = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_5_FOLTER2_WEITER.sbf", 0);
			msg.hnd[0] = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_5_FOLTER2_UNSCHULDSBETEUERUNG.sbf", 0);
			sprintf(buf, "_PROZESS_5_FOLTER2_%s", folterName[st]);
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText((char*) (0x6811b0));
			io_AppendText((char*) (0x14dd), anklaeger->entity_index.u16, st * 2 + 0xb20);
			cut_WaitTicks(4);
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText((char*) (0x6811b0));
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
			cut_WaitTicks(2);
			cut_WaitForScript(h);
			msg.state = 3;
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
			cut_RunTurnRound((unsigned int*) event, (int) &msg);
			{
				int cnt2;
				cnt2 = *(unsigned char*) (event + 0x30);
				i = 0;
				if (cnt2 > 0) {
					do {
						if (*(int*) (0x9b0e30 + i * 0x35c) == msg.id[5]) {
							break;
						}
						i++;
					} while (i < cnt2);
				}
			}
			msg.pad[5] = *(int*) (cut_TrialVerdicts + i * 0x35c);
			end = str + strlen(str);
			nam = (char*) gm_SelectEntityHeadSet(((ENTITY_SLOT*) pent)->entity_index.u16);
			if (nam != 0) {
				sprintf(end, " %s", nam + 4);
			}
			else {
				sprintf(end, " handwerker_MANN");
			}
			msg.hnd[6] = d3_CurrentContextIndex;
			cut_StartSceneCutscene("ob_GEFAENGNIS_FOLTERKAMMER.ed3");
			evt_StartGfxScript((int) "cutscenes\\prozess\\folter-create.esc", (int) str);
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText((char*) (0x6811b0));
			io_AppendText((char*) (0x14e4));
			hWait = d3snd_PlaySoundEffectIfAllowed(richter->entity_index.u16, h2, "_PROZESS_NEU", 4);
			while (hWait != 0 && sb_CheckVoicePlaying(hWait) != 0) {
				cut_WaitTicks(1);
			}
			cut_WaitTicks(1);
			pent = folterFile[st];
			while ((*pend++ = *pent++) != 0) {
			}
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText((char*) (0x6811b0));
			h = evt_StartGfxScript((int) work, (int) "");
			cut_WaitTicks(5);
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
			d2_SetForm(cut_DuelHudFormId, 0);
			rnd = cut_RandMod(5);
			d3snd_QueueSoundIfAllowed(anklaeger->entity_index.u16, msg.hnd[3], buf, rnd, 0x320);
			io_AppendText((char*) (0x6811b0));
			io_AppendText((char*) (0x14ec), tbl.i[st] + rnd);
			cut_WaitTicks(5);
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
			cut_EvaluateTortureStep(&msg);
			cut_WaitForScript(h);
			d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
			d2_SetForm(cut_DuelHudFormId, 0);
			if (msg.pad[7] == 0) {
				didFolter = 0;
				rnd = cut_RandMod(6);
				d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
				d2_SetForm(cut_DuelHudFormId, 0);
				io_AppendText((char*) (0x6811b0));
				io_AppendText((char*) (rnd + 0x14e6));
				d3snd_QueueSoundIfAllowed(
					angeklagter->entity_index.u16,
					msg.hnd[0],
					"_PROZESS_5_FOLTER2_UNSCHULDSBETEUERUNG",
					rnd,
					0x1f4
				);
				cut_WaitTicks(5);
			}
			else {
				rnd = cut_RandMod(0xa);
				d3snd_QueueSoundIfAllowed(
					angeklagter->entity_index.u16,
					msg.hnd[4],
					"_PROZESS_5_FOLTER2_GESTEHEN",
					rnd,
					0
				);
				d3snd_QueueSoundIfAllowed(
					angeklagter->entity_index.u16,
					msg.hnd[1],
					"_PROZESS_5_FOLTER2_WEITER",
					0,
					0x1f4
				);
				d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
				d2_SetForm(cut_DuelHudFormId, 0);
				io_AppendText((char*) (0x6811b0));
				io_AppendText((char*) (rnd + 0x1514));
				io_AppendText((char*) (0x68112c));
				io_AppendText((char*) (0x1510));
				cut_WaitTicks(4);
				didFolter = 1;
			}
		}
		/* 0x4de5fc */
		msg.state = 4;
	}

	/* ---- 0x4de60f ---- */
	if (msg.pad[6] != 0) {
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (0x6811b0));
		if (msg.pad[7] == 0) {
			io_AppendText((char*) (0x151f), angeklagter->entity_index.u16, anklaeger->entity_index.u16);
			msg.f04 = msg.f04 * 0.8f;
		}
		else {
			io_AppendText((char*) (0x151e), angeklagter->entity_index.u16, anklaeger->entity_index.u16);
			msg.f04 = msg.f04 * 1.1f;
		}
		cut_WaitTicks(4);
		h = evt_StartGfxScript((int) "cutscenes\\prozess\\folterexit.esc", (int) "");
		if (h != 0) {
			cut_WaitForScript(h);
		}
		if (cut_SkipMode == 0 && msg.hnd[6] != -1) {
			d3_SelectSceneContext(msg.hnd[6], 0);
		}
	}
	/* 0x4de6e0 */
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter.esc", (int) "1");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer1.esc", (int) "1");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer2.esc", (int) "1");
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (0x6811b0));
	if (msg.pad[6] != 0) {
		h0 = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_6_FOLTERERGEBNIS.sbf", 0);
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter-reden.esc", (int) "");
		if (didFolter != 0) {
			d3snd_QueueSoundIfAllowed(anklaeger->entity_index.u16, h0, "_PROZESS_6_FOLTERERGEBNIS", 0, 0x64);
			io_AppendText((char*) (0x1520), angeklagter->entity_index.u16, 0x1521);
		}
		else {
			d3snd_QueueSoundIfAllowed(anklaeger->entity_index.u16, h0, "_PROZESS_6_FOLTERERGEBNIS", 1, 0x64);
			io_AppendText((char*) (0x1520), angeklagter->entity_index.u16, 0x1522);
		}
		cut_WaitTicks(4);
	}
	/* 0x4de7c9 */
	hAnk = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_6_ANKUENDIGUNG.sbf", 0);
	d3snd_QueueSoundIfAllowed(anklaeger->entity_index.u16, hAnk, "_PROZESS_6_ANKUENDIGUNG", 0, 0);
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter-reden.esc", (int) "");
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (0x6811b0));
	io_AppendText((char*) (0x1523));
	cut_WaitTicks(4);
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter.esc", (int) "1");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer1.esc", (int) "1");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer2.esc", (int) "1");
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
	cut_RunTurnRound((unsigned int*) event, (int) &msg);
	cut_UnloadSampleBank(hAnk);
	st = 0;
	{
		int cnt2;
		cnt2 = *(unsigned char*) (event + 0x30);
		i = 0;
		if (cnt2 > 0) {
			do {
				if (*(int*) (0x9b0e30 + i * 0x35c) == msg.id[2]) {
					break;
				}
				i++;
			} while (i < cnt2);
		}
	}
	hStrafe = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_6_ABSTIMMUNG_ERGEBNISSE.sbf", 0);
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-abstimmen-3.esc", (int) "");
	d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) (0x6811b0));
	io_AppendText((char*) (0x1528), richter->entity_index.u16);
	cut_WaitTicks(2);
	acc = *(int*) (cut_TrialVerdicts + i * 0x35c);
	d3snd_QueueSoundIfAllowed(
		richter->entity_index.u16,
		hStrafe,
		"_PROZESS_6_ABSTIMMUNG_ERGEBNISSE",
		cut_RandMod(3) + *(int*) (cut_TrialVerdicts + i * 0x35c) * 3,
		0x64
	);
	io_AppendText((char*) (acc + 0x152c));
	cut_WaitTicks(2);
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter.esc", (int) "1");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer1.esc", (int) "1");
	evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer2.esc", (int) "1");
	if (msg.id[3] != -1) {
		x74 = *(int*) (cut_TrialVoteRecord1Field84 + i * 0x35c);
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-abstimmen-1.esc", (int) "");
		d2_SetForm(cut_DuelHudFormId, 0);
		nam = gm_LookupEntityRecordById(msg.id[3]);
		io_AppendText((char*) (0x68112c));
		io_AppendText((char*) (0x1528), *(unsigned short*) nam);
		cut_WaitTicks(2);
		io_AppendText((char*) (x74 + 0x152c));
		d3snd_QueueSoundIfAllowed(
			richter->entity_index.u16,
			hStrafe,
			"_PROZESS_6_ABSTIMMUNG_ERGEBNISSE",
			cut_RandMod(3) + *(int*) (cut_TrialVoteRecord1Field84 + i * 0x35c) * 3,
			0x64
		);
		cut_WaitTicks(2);
		acc += *(int*) (cut_TrialVoteRecord1Field84 + i * 0x35c);
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer1.esc", (int) "2");
	}
	if (msg.id[4] != -1) {
		x74 = *(int*) (cut_TrialVoteRecord2Field84 + i * 0x35c);
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-abstimmen-2.esc", (int) "");
		d2_SetForm(cut_DuelHudFormId, 0);
		nam = gm_LookupEntityRecordById(msg.id[4]);
		io_AppendText((char*) (0x68112c));
		io_AppendText((char*) (0x1528), *(unsigned short*) nam);
		cut_WaitTicks(2);
		io_AppendText((char*) (x74 + 0x152c));
		d3snd_QueueSoundIfAllowed(
			richter->entity_index.u16,
			hStrafe,
			"_PROZESS_6_ABSTIMMUNG_ERGEBNISSE",
			cut_RandMod(3) + *(int*) (cut_TrialVoteRecord2Field84 + i * 0x35c) * 3,
			0x64
		);
		cut_WaitTicks(2);
		acc += *(int*) (cut_TrialVoteRecord2Field84 + i * 0x35c);
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-beisitzer2.esc", (int) "2");
	}
	/* 0x4deb1c */
	cut_UnloadSampleBank(hStrafe);
	cut_UnloadSampleBank(h0);
	h14 = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_8.sbf", 0);
	if ((unsigned int) acc < 2) {
		/* 0x4deb4a: guilty verdict */
		hStrafe = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_7_SCHULDIG.sbf", 0);
		h0 = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_7_STRAFEN.sbf", 0);
		msg.state = 5;
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-abstimmen-3.esc", (int) "");
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-richter-reden.esc", (int) "");
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 0);
		cut_RunTurnRound((unsigned int*) event, (int) &msg);
		cnt = *(unsigned char*) (event + 0x30);
		i = 0;
		if (cnt > 0) {
			do {
				if (*(int*) (0x9b0e30 + i * 0x35c) == msg.id[2]) {
					break;
				}
				i++;
			} while (i < cnt);
		}
		st = *(int*) (cut_TrialVerdicts + i * 0x35c);
		if ((unsigned int) st >= 4 && anklaeger->entity_state.c == 6 && angeklagter->f_166.c != 0) {
			gm_IncrementMissionActionCount((int) anklaeger, 0x13);
		}
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (0x6811b0));
		io_AppendText((char*) (0x152f), angeklagter->entity_index.u16);
		io_AppendText((char*) (0x1530));
		d3snd_QueueSoundIfAllowed(
			richter->entity_index.u16,
			hStrafe,
			"_PROZESS_7_SCHULDIG",
			((angeklagter->gender.c == 1) & 1),
			0x64
		);
		d3snd_QueueSoundIfAllowed(richter->entity_index.u16, hStrafe, "_PROZESS_7_SCHULDIG", 2, 0xfa);
		cut_WaitTicks(3);
		gm_ValidateProzessCharge((int) angeklagter, st);
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
		d2_SetForm(cut_DuelHudFormId, 0);
		cut_FormatProzessPunishment((int) angeklagter, st, buf);
		io_AppendText((char*) ((int) buf));
		if (angeklagter->f_166.c != 0) {
			if (st == 4 || st == 6 || st == 8) {
				int* p;

				p = gm_GetEntityTableEntry((int) anklaeger);
				if (p != 0) {
					p[0x6c / 4] += 1;
				}
			}
		}
		d3snd_QueueSoundIfAllowed(richter->entity_index.u16, h0, "_PROZESS_7_STRAFEN", st, 0x64);
		d3snd_QueueSoundIfAllowed(
			richter->entity_index.u16,
			h14,
			"_PROZESS_8",
			((angeklagter->gender.c == 1) & 1),
			0xc8
		);
		eIdx = gm_LocalPlayerSlot;
		if (*(int*) (event + 0xc) == *(int*) (0x7f4ca4 + eIdx * 540)) {
			cut_ExecuteProzessPunishment((int) angeklagter, st, (int) richter, (int) zeuge_a, (int) zeuge_b);
		}
		io_AppendText((char*) (0x1531));
		eIdx = gm_LocalPlayerSlot;
		if (*(int*) (event + 0xc) == *(int*) (0x7f4ca4 + eIdx * 540)) {
			div3 = msg.pad[0] / 3;
			cm_RequestTransferCurrencyNoKill(
				richter->entity_id.s32,
				angeklagter->entity_id.s32,
				*(signed char*) 0x773d75,
				div3
			);
			cm_RequestTransferCurrencyNoKill(
				zeuge_a->entity_id.s32,
				angeklagter->entity_id.s32,
				*(signed char*) 0x773d75,
				div3
			);
			cm_RequestTransferCurrencyNoKill(
				zeuge_b->entity_id.s32,
				angeklagter->entity_id.s32,
				*(signed char*) 0x773d75,
				div3
			);
		}
		cut_WaitTicks(6);
		io_AppendText((char*) (0x6811b0));
		io_AppendText((char*) (0x1557), msg.pad[0], angeklagter->entity_index.u16);
		cut_WaitTicks(4);
	}
	else {
		/* 0x4dee4f: not guilty verdict */
		hStrafe = sb_LoadLocalizedSampleBankIfAllowed("PROZESS_7_NICHT_SCHULDIG.sbf", 0);
		d3snd_QueueSoundIfAllowed(
			richter->entity_index.u16,
			hStrafe,
			"_PROZESS_7_NICHT_SCHULDIG",
			((angeklagter->gender.c == 1) & 1),
			0x64
		);
		d3snd_QueueSoundIfAllowed(
			richter->entity_index.u16,
			h14,
			"_PROZESS_8",
			2 + ((anklaeger->gender.c == 1) & 1),
			0xc8
		);
		evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-abstimmen-3.esc", (int) "");
		d2_SetFormVisibilityIfAllowed(cut_DuelHudFormId, 1);
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) (0x6811b0));
		io_AppendText((char*) (0x152e), angeklagter->entity_index.u16);
		cut_WaitTicks(4);
		io_AppendText((char*) (0x6811b0));
		io_AppendText((char*) (0x1557), msg.pad[0], anklaeger->entity_index.u16);
		cut_WaitTicks(4);
		eIdx = gm_LocalPlayerSlot;
		if (*(int*) (event + 0xc) == *(int*) (0x7f4ca4 + eIdx * 540)) {
			div3 = msg.pad[0] / 3;
			cm_RequestTransferCurrencyNoKill(
				richter->entity_id.s32,
				anklaeger->entity_id.s32,
				*(signed char*) 0x773d75,
				div3
			);
			cm_RequestTransferCurrencyNoKill(
				zeuge_a->entity_id.s32,
				anklaeger->entity_id.s32,
				*(signed char*) 0x773d75,
				div3
			);
			cm_RequestTransferCurrencyNoKill(
				zeuge_b->entity_id.s32,
				anklaeger->entity_id.s32,
				*(signed char*) 0x773d75,
				div3
			);
		}
	}
	/* 0x4defad */
	eIdx = gm_LocalPlayerSlot;
	if (*(int*) (event + 0xc) == *(int*) (0x7f4ca4 + eIdx * 540)) {
		if (msg.pad[6] != 0 && *(float*) &msg.pad[8] < 0.0f) {
			gm_ApplyEntityHealthDelta(angeklagter->entity_index.u16, *(float*) &msg.pad[8]);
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
	h = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-ende.esc", (int) "");
	cut_WaitForScript(h);
	h = evt_StartGfxScript((int) "cutscenes\\prozess\\prozess-exit.esc", (int) "");
	cut_WaitForScript(h);
	if (msg.hnd[7] != 0) {
		msx_StopAmbientTrack(msg.hnd[7]);
	}
	msx_RestoreMusicIfAllowed();
	d3snd_StopTrackedVoices();
	if (h2 != 0) {
		cut_UnloadSampleBank(h2);
	}
	if (h0 != 0) {
		cut_UnloadSampleBank(h0);
	}
	if (hStrafe != 0) {
		cut_UnloadSampleBank(hStrafe);
	}
	if (h14 != 0) {
		cut_UnloadSampleBank(h14);
	}
	if (msg.hnd[4] != 0) {
		cut_UnloadSampleBank(msg.hnd[4]);
	}
	if (msg.hnd[3] != 0) {
		cut_UnloadSampleBank(msg.hnd[3]);
	}
	if (msg.hnd[1] != 0) {
		cut_UnloadSampleBank(msg.hnd[1]);
	}
	if (msg.hnd[2] != 0) {
		cut_UnloadSampleBank(msg.hnd[2]);
	}
	h = msg.hnd[5];
	if (h != 0) {
		cut_UnloadSampleBank(h);
	}
	if (msg.hnd[0] != 0) {
		cut_UnloadSampleBank(h);
	}

	return;
}
