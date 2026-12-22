#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
extern unsigned short gm_LocalPlayerSlot;
/* Council session controller, native frame layout by slot. */
#include "Develop/DieGildeAddOn/game/event_callbacks.h"

#include <stddef.h>
extern unsigned char g_entity_base[];
extern char gm_EntityIdField[];
extern char gm_EntitySlotTable[];
extern char str_empty[];

int gm_LookupEntityRecordById(int);
int amt_FindOfficeSlotsByKind(int, int, void*);
int sb_LoadLocalizedSampleBankIfAllowed(char*, int);
int msx_StartMusicIfAllowed(int);
int cm_WaitNetworkSyncBanner(int);
int amt_GetOfficeGroupHumanFlags(int);
int amt_ResolveOfficeApplications(int, int, void*);

int d2_LoadForm(char*, int, int);
void d2_SetFormVisibility(int, int);
void d2_CenterForm(int, int);
int msx_StartAmbientTrack(char*, int);
int gm_SelectEntityHeadSet(int);
int evt_StartGfxScript(char*, char*);
void io_FormatTextBuffer(char*, int, ...);
int cut_WaitForScript(int);
int amt_IsCandidateInOffice(int, char*);
int d2_SetForm(int, int);
int d2_BuildPersonStatusDesc(void*);
int d2_DrawPersonCard(int, int, int, int, int*, int);
int d3snd_QueueSoundIfAllowed(int, ...);
int io_AppendText(char*, ...);
unsigned int cut_RandMod(unsigned int, ...);
int d2_ClearWindowChildren(int, int);
void cut_RunTurnRound(unsigned char* cutscene, int id);
int amt_IsNextOfficeStep(void*, int);
int amt_SendOfficeCommand(unsigned char, unsigned char*, unsigned char*, int, int);
int cm_StepCommandQueue(void);
int cm_RequestCopyEntityData(int, int, int, int);
int cut_FadeToBlack(void);
void cut_CleanupCutscene(void);
void d2_DestroyForm(int);

int amt_SyncAllOfficeSlots(void);
int cut_UnloadSampleBank(int);
void msx_StopAmbientTrack(int);
void msx_RestoreMusicIfAllowed(void);
void d2_DispatchTutorialInput(int, int, int, int);

#if defined(REBREW_GOLDDETL)
#include <stdio.h>
#endif

/* ADDRESS: GOLDTL 0x004da690 */
/* ADDRESS: GOLDDETL 0x004c7160 */
/* ADDRESS: GOLDDE 0x004d8e20 */
void cut_RunOfficeSessions(char* event)
{
#if defined(REBREW_GOLDDETL)
#define CUT_OFFICE_VA_68C010 "cutscenes\\sitzungen\\sitzungen_exit.esc"
#define CUT_OFFICE_VA_68C038 "_ERGEBNIS"
#define CUT_OFFICE_VA_68C044 "_BEWERBER"
#define CUT_OFFICE_VA_68C050 "_INTRO"
#define CUT_OFFICE_VA_68C058 "cutscenes\\sitzung_left_wahl"
#define CUT_OFFICE_VA_68C074 "_ABSETZEN_ERGEBNIS_NICHT_ABGESETZT"
#define CUT_OFFICE_VA_68C098 "_ABSETZEN_ERGEBNIS_ABGESETZT"
#define CUT_OFFICE_VA_68C0B8 "_ABSETZEN_ENTHALTUNG"
#define CUT_OFFICE_VA_68C0D0 "_ABSETZEN_NEIN"
#define CUT_OFFICE_VA_68C0E0 "_ABSETZEN_JA"
#define CUT_OFFICE_VA_68C0F0 "_ABSETZEN_KAMMERN"
#define CUT_OFFICE_VA_68C104 "cutscenes\\sitzung_top_absetzen"
#define CUT_OFFICE_VA_68C124 "cutscenes\\sitzung_bottom"
#define CUT_OFFICE_VA_68C140 "cutscenes\\sitzungen\\%s"
#define CUT_OFFICE_VA_68C158 "cutscenes\\sitzungen\\sitzungen_create_2.esc"
#define CUT_OFFICE_VA_68C184 "cutscenes\\sitzungen\\sitzungen_create.esc"
#define CUT_OFFICE_VA_68C1B0 "%i stallbursche_MANN"
#define CUT_OFFICE_VA_68C1C8 "%i %s"
#define CUT_OFFICE_VA_68C1D0 "Athmos\\Athmo_sitzung.mp3"
#define CUT_OFFICE_VA_68C1EC "cutscenes\\sitzung_main"
#define CUT_OFFICE_VA_68C204 "AMTSWAHL.sbf"
#define CUT_OFFICE_VA_68C214 "ABSETZUNG.sbf"
#define CUT_OFFICE_VA_9B0AC8 0x958948
#define CUT_OFFICE_VA_9B0ACC 0x95894c
#define CUT_OFFICE_VA_9B0AD4 0x958954
#define CUT_OFFICE_VA_9B0B60 0x9589e0
#define CUT_OFFICE_VA_9B0E24 0x958ca4
#define CUT_OFFICE_VA_9B0E30 0x958cb0
#define CUT_OFFICE_VA_9B0EB4 0x958d34
#define CUT_OFFICE_VA_9B43F0 0x95c270
#define CUT_OFFICE_VA_1015EA0 ((int) &d2_Controls)
#define sprintf sprintf
#define d2_SetForm d2_SetForm
#define msx_RestoreMusicIfAllowed msx_RestoreMusicIfAllowed
#define io_FormatTextBuffer(output, selector, value) io_FormatTextBuffer((output), (int) (selector), (value))
#elif defined(REBREW_GOLD)
#define CUT_OFFICE_VA_68C010 "cutscenes\\sitzungen\\sitzungen_exit.esc"
#define CUT_OFFICE_VA_68C038 "_ERGEBNIS"
#define CUT_OFFICE_VA_68C044 "_BEWERBER"
#define CUT_OFFICE_VA_68C050 "_INTRO"
#define CUT_OFFICE_VA_68C058 "cutscenes\\sitzung_left_wahl"
#define CUT_OFFICE_VA_68C074 "_ABSETZEN_ERGEBNIS_NICHT_ABGESETZT"
#define CUT_OFFICE_VA_68C098 "_ABSETZEN_ERGEBNIS_ABGESETZT"
#define CUT_OFFICE_VA_68C0B8 "_ABSETZEN_ENTHALTUNG"
#define CUT_OFFICE_VA_68C0D0 "_ABSETZEN_NEIN"
#define CUT_OFFICE_VA_68C0F0 "_ABSETZEN_KAMMERN"
#define CUT_OFFICE_VA_68C104 "cutscenes\\sitzung_top_absetzen"
#define CUT_OFFICE_VA_68C124 "cutscenes\\sitzung_bottom"
#define CUT_OFFICE_VA_68C158 "cutscenes\\sitzungen\\sitzungen_create_2.esc"
#define CUT_OFFICE_VA_68C184 "cutscenes\\sitzungen\\sitzungen_create.esc"
#define CUT_OFFICE_VA_68C1B0 "%i stallbursche_MANN"
#define CUT_OFFICE_VA_68C1C8 "%i %s"
#define CUT_OFFICE_VA_68C1D0 "Athmos\\Athmo_sitzung.mp3"
#define CUT_OFFICE_VA_68C1EC "cutscenes\\sitzung_main"
#define CUT_OFFICE_VA_68C204 "AMTSWAHL.sbf"
#define CUT_OFFICE_VA_68C214 "ABSETZUNG.sbf"
#define CUT_OFFICE_VA_9B0E24 0x92cae4
#define CUT_OFFICE_VA_9B0E30 0x92caf0
#define CUT_OFFICE_VA_9B0EB4 0x92cb74
#define CUT_OFFICE_VA_9B43F0 0x9300b0
#define CUT_OFFICE_VA_1015EA0 ((int) &d2_Controls)
#define CUT_OFFICE_VA_68C0E0 "_ABSETZEN_JA"
#define CUT_OFFICE_VA_68C140 "cutscenes\\sitzungen\\%s"
#define CUT_OFFICE_VA_9B0AD4 0x92caf0
#define CUT_OFFICE_VA_9B0B60 0x92cb7c
#define CUT_OFFICE_VA_9B0AC8 0x92cae4
#define CUT_OFFICE_VA_9B0ACC 0x92cae8
#else
#define CUT_OFFICE_VA_68C010 0x68c010
#define CUT_OFFICE_VA_68C038 0x68c038
#define CUT_OFFICE_VA_68C044 0x68c044
#define CUT_OFFICE_VA_68C050 0x68c050
#define CUT_OFFICE_VA_68C058 0x68c058
#define CUT_OFFICE_VA_68C074 0x68c074
#define CUT_OFFICE_VA_68C098 0x68c098
#define CUT_OFFICE_VA_68C0B8 0x68c0b8
#define CUT_OFFICE_VA_68C0D0 0x68c0d0
#define CUT_OFFICE_VA_68C0E0 0x68c0e0
#define CUT_OFFICE_VA_68C0F0 0x68c0f0
#define CUT_OFFICE_VA_68C104 0x68c104
#define CUT_OFFICE_VA_68C124 0x68c124
#define CUT_OFFICE_VA_68C140 0x68c140
#define CUT_OFFICE_VA_68C158 0x68c158
#define CUT_OFFICE_VA_68C184 0x68c184
#define CUT_OFFICE_VA_68C1B0 0x68c1b0
#define CUT_OFFICE_VA_68C1C8 ((int) "%i %s")
#define CUT_OFFICE_VA_68C1D0 0x68c1d0
#define CUT_OFFICE_VA_68C1EC 0x68c1ec
#define CUT_OFFICE_VA_68C204 0x68c204
#define CUT_OFFICE_VA_68C214 0x68c214
#define CUT_OFFICE_VA_9B0AC8 0x9b0ac8
#define CUT_OFFICE_VA_9B0ACC 0x9b0acc
#define CUT_OFFICE_VA_9B0AD4 0x9b0ad4
#define CUT_OFFICE_VA_9B0B60 0x9b0b60
#define CUT_OFFICE_VA_9B0E24 0x9b0e24
#define CUT_OFFICE_VA_9B0E30 0x9b0e30
#define CUT_OFFICE_VA_9B0EB4 0x9b0eb4
#define CUT_OFFICE_VA_9B43F0 0x9b43f0
#define CUT_OFFICE_VA_1015EA0 ((int) &d2_Controls)
#endif
	int slot_zeiger;
	int kopf_set;
	int karten_abstand;
	int teilnehmer_zahl;
	int amtsinhaber;
	int aktiv_fenster;
	int antragsteller;
	int abwahl_zahl;
	int amts_gruppe;
	int sichtbare_kandidaten;
	int befehl_id;
	int slot_zahl;
	int ambient_handle;
	int gruppen_index;
	int stimmen_bank;
	int effekt_bank;
	int szene_aktiv;
	int slot_index;
	int event_personen;
	int stimmen_zaehler[3];
	int sprecher;
	int id_oder_fenster;
	int status_fenster;
	int wahl_stimmen[4];
	int karten_x;
	int paket_lauf;
	int stimme_zeile;
	int slot_art;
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
	char mid[0x4f8];
	char event_copy[0x114];
	struct {
		int kandidaten[4];
		int teilnehmer[6];
		/* native 0x9c: second-pass packet struct (12 bytes) */
		struct {
			int slot_sub;
			int paket_art;
			unsigned char paket_byte;
		} blkD;
		int stimmen_ids[4];
	} blkA;
	struct {
		int sitz_index[6];
		int event_entities[8];
	} blkB;
	struct {
		int runde_aktiv; /* native 0xf4 */
		int padHole;     /* native 0xf8, never stored: an unwritten struct
                         member keeps the hole a dead local would lose */
		int slot_sub;    /* native 0xfc */
		int entity_a;    /* native 0x100 */
		int entity_b;    /* native 0x104 */
	} blkC;
	int n, k, i, kandidaten_zahl, auswahl_zahl, paket_zeiger;

	memcpy(event_copy, event, 0x114);
	ambient_handle = 0;
	stimmen_bank = sb_LoadLocalizedSampleBankIfAllowed((char*) CUT_OFFICE_VA_68C214, 0);
	effekt_bank = sb_LoadLocalizedSampleBankIfAllowed((char*) CUT_OFFICE_VA_68C204, 0);
	msx_StartMusicIfAllowed(0);

	event_personen = 0;
	{
		int* ids;
		ids = (int*) (event + 0x34);
		for (n = 0; n < *(unsigned char*) (event + 0x30); n++) {
			k = gm_LookupEntityRecordById(ids[n]);
			if (k) {
				blkB.event_entities[event_personen] = k;
				event_personen += 1;
			}
		}
	}
	k = event_personen;
	i = k;
	while (i < 8) {
		blkB.event_entities[i] = 0;
		i += 1;
	}

	gruppen_index = 0;
	do {
		amts_gruppe = gruppen_ordnung[gruppen_index];
		slot_zahl = amt_FindOfficeSlotsByKind(amts_gruppe, 6, &mid[0x38]);
		teilnehmer_zahl = 0;
		n = 0;
		k = 0;
		if (slot_zahl > 0) {
			do {
				int rr = gm_LookupEntityRecordById(*(int*) (&mid[0x3c] + n * 0x18));
				if (rr) {
					if (!*(char*) (rr + 0x1b1)) {
						blkB.sitz_index[k] = n;
						blkA.teilnehmer[k] = rr;
						k += 1;
					}
				}
				n += 1;
			} while (n < slot_zahl);
			teilnehmer_zahl = k;
		}

		cm_WaitNetworkSyncBanner((int) str_empty);
		if (amt_GetOfficeGroupHumanFlags(amts_gruppe) == 0) {
			unsigned short v = gm_LocalPlayerSlot;
			if (*(int*) (gm_EntityIdField + (unsigned int) v * 0x21c) == *(int*) (event + 0xc)) {
				amt_ResolveOfficeApplications(amts_gruppe, slot_zahl, &mid[0x38]);
			}
		}
		else {
			if (slot_zahl < 6) {
				for (i = slot_zahl; i < 6; i++) {
					blkA.teilnehmer[i] = 0;
				}
			}
			for (i = 0; i < teilnehmer_zahl; i++) {
				int id = *(int*) ((char*) blkA.teilnehmer[i] + 4);
				int* pd;
				pd = (int*) (CUT_OFFICE_VA_9B0AD4 + i * 0x35c);
				*(int*) (event + 0x34 + i * 4) = id;
				pd[0] = id;
				pd[0x35c / 4] = 0;
				pd[-3] = 0;
				pd[-2] = 1;
			}

			auswahl_zahl = teilnehmer_zahl;
			if (0 < event_personen) {
				paket_zeiger = CUT_OFFICE_VA_9B0E24 + teilnehmer_zahl * 0x35c;
				for (n = 0; n < event_personen; n++) {
					int q;
					id_oder_fenster = *(int*) (blkB.event_entities[n] + 4);
					for (q = 0; q < teilnehmer_zahl; q++) {
						if (*(int*) (CUT_OFFICE_VA_9B0E30 + q * 0x35c) == id_oder_fenster) {
							break;
						}
					}
					if (q == teilnehmer_zahl) {
						int* pd = (int*) paket_zeiger;
						*(int*) (event + 0x34 + auswahl_zahl * 4) = id_oder_fenster;
						pd[3] = id_oder_fenster;
						pd[0] = 0;
						pd[1] = 1;
						auswahl_zahl += 1;
						*(int*) ((char*) pd + 0x98) = 1;
						paket_zeiger = (int) (pd + 0x35c / 4);
					}
				}
			}
			*(unsigned char*) (event + 0x30) = auswahl_zahl;
			if (auswahl_zahl < 0x10) {
				int* pa = (int*) (event + 0x34) + auswahl_zahl;
				int* pt = (int*) (CUT_OFFICE_VA_9B0E30 + auswahl_zahl * 0x35c);
				do {
					*pa = -1;
					*pt = -1;
					pt += 0x35c / 4;
					pa += 1;
				} while ((int) pt < (int) CUT_OFFICE_VA_9B43F0);
			}
			/* native 0x4dac46: scene handle, per-entity text packets */
			cm_WaitNetworkSyncBanner((int) str_empty);
			aktiv_fenster = d2_LoadForm((char*) CUT_OFFICE_VA_68C1EC, 0, 0);
			d2_SetFormVisibility(aktiv_fenster, 0);
			d2_CenterForm(aktiv_fenster, 3);
			abwahl_zahl = 0;
			if (slot_zahl > 0) {
				unsigned char* pp = (unsigned char*) &mid[0x48];
				for (n = slot_zahl; n != 0; n--) {
					if (*pp == 2) {
						abwahl_zahl += 1;
					}
					pp += 0x18;
				}
			}
			szene_aktiv = 0;
			if (abwahl_zahl != 0) {
				cut_StartSceneCutscene(sitzung[gruppen_index]);
				if (ambient_handle == 0) {
					ambient_handle = msx_StartAmbientTrack((char*) CUT_OFFICE_VA_68C1D0, 0x40);
				}
				for (i = 0; i < teilnehmer_zahl; i++) {
					kopf_set = gm_SelectEntityHeadSet(*(unsigned short*) blkA.teilnehmer[i]);
					if (kopf_set != 0) {
						sprintf(&mid[0x2a8], (char*) CUT_OFFICE_VA_68C1C8, blkB.sitz_index[i], (char*) (kopf_set + 4));
					}
					else {
						sprintf(&mid[0x2a8], (char*) CUT_OFFICE_VA_68C1B0, blkB.sitz_index[i]);
					}
					evt_StartGfxScript((char*) CUT_OFFICE_VA_68C184, &mid[0x2a8]);
				}
				for (i = 0; i < teilnehmer_zahl; i++) {
					sprintf(&mid[0x2a8], "%i", blkB.sitz_index[i]);
					evt_StartGfxScript((char*) CUT_OFFICE_VA_68C158, &mid[0x2a8]);
				}
				io_FormatTextBuffer((char*) &mid[0x2a8], CUT_OFFICE_VA_68C140, flug[gruppen_index]);
				cut_WaitForScript(evt_StartGfxScript(str_empty, &mid[0x2a8]));
				szene_aktiv = 1;
				cm_WaitNetworkSyncBanner((int) str_empty);
			}
			slot_index = 0;

			/* native 0x4dade7..0x4db5f5: per-row scene pass */
			if (slot_zahl > 0) {
				slot_zeiger = (int) &mid[0x3c];
				do {
					if (abwahl_zahl == 0) {
						break;
					}
					stimmen_zaehler[0] = 0;
					stimmen_zaehler[1] = 0;
					stimmen_zaehler[2] = 0;
					if (amt_IsCandidateInOffice(amts_gruppe, (char*) (slot_zeiger - 4)) != 0) {
						i = 0;
						k = 0;
						while (i < teilnehmer_zahl) {
							if (((char*) blkA.teilnehmer[i])[0x166] != 0) {
								k += 1;
							}
							i += 1;
						}
						id_oder_fenster = d2_LoadForm((char*) CUT_OFFICE_VA_68C124, 0, 0);
						d2_CenterForm(id_oder_fenster, 3);
						status_fenster = d2_LoadForm((char*) CUT_OFFICE_VA_68C104, 0, 0);
						d2_CenterForm(status_fenster, 3);
						amtsinhaber = gm_LookupEntityRecordById(*(int*) slot_zeiger);
						antragsteller = gm_LookupEntityRecordById(*(int*) (slot_zeiger + 0x10));
						d2_SetForm(status_fenster, 1);
						*(int*) ((char*) &mid + 0x38) = amtsinhaber;
						*(int*) ((char*) &mid + 0x4c) = 0;
						*(int*) ((char*) &mid + 0x68) = 0;
						d2_BuildPersonStatusDesc((char*) &mid + 0x38);
						d2_DrawPersonCard(0x28, 0, d2_CurrentWindowId, 0x54, (int*) ((char*) &mid + 0x38), 1);
						d2_SetForm(status_fenster, 2);
						d2_UpdateVoteTallyIcons(d2_CurrentWindowId, 1, 0);
						d3snd_QueueSoundIfAllowed(-8, stimmen_bank, CUT_OFFICE_VA_68C0F0, amts_gruppe - 1, 0x32);
						d2_SetFormVisibility((int) event, 1);
						d2_SetForm((int) event, 0);
						io_AppendText(str_dollar_C);
						io_AppendText((char*) 0x12c4);
						io_AppendText(
							(char*) 0x12c5,
							(char*) amts_gruppe + 0x12a9,
							(char*) amts_gruppe + 0x12bb,
							*(unsigned short*) antragsteller,
							*(unsigned short*) amtsinhaber
						);
						cut_WaitSeconds(0x9c4);
						d2_SetForm(id_oder_fenster, 0);
						d2_ClearWindowChildren(d2_CurrentWindowId, 1);
						if (k > 0) {
							int* lane;
							karten_abstand = (0x320 - *(short*) (d2_FileObjTable + 0x1ebd8) * k) / (k + 1);
							i = 0;
							n = 0;
							karten_x = karten_abstand;
							lane = (int*) ((char*) &mid + 0x3a8);
							while (n < teilnehmer_zahl) {
								if (((char*) blkA.teilnehmer[n])[0x166] != 0) {
									lane[0] = blkA.teilnehmer[n];
									lane[5] = 0;
									lane[12] = 0;
									d2_BuildPersonStatusDesc((char*) lane);
									d2_DrawPersonCard(
										*(short*) (d2_FileObjTable + 0x1ebd8) * i + karten_x,
										0,
										d2_CurrentWindowId,
										0x54,
										lane,
										0
									);
									i += 1;
									karten_x += karten_abstand;
								}
								n += 1;
								lane = (int*) ((char*) lane + 0x38);
							}
						}
						cut_WaitSeconds(0x9c4);
						slot_art = *(unsigned char*) (slot_zeiger - 4);
						blkC.runde_aktiv = 1;
						blkC.slot_sub = *(unsigned char*) (slot_zeiger + 4);
						blkC.entity_a = *(int*) slot_zeiger;
						blkC.entity_b = *(int*) (slot_zeiger + 0x10);
						d2_SetFormVisibility(effekt_bank, 0);
						cut_RunTurnRound((unsigned int*) event, &blkC);
						cut_WaitSeconds(0x3e8);
						d2_SetFormVisibility(effekt_bank, 1);
						if (teilnehmer_zahl > 0) {
							i = 0;
							do {
								stimme_zeile = CUT_OFFICE_VA_9B0EB4 + i * 0x35c;
								if (*(unsigned int*) stimme_zeile < 3) {
									sprecher = gm_LookupEntityRecordById(*(int*) (stimme_zeile - 0x84));
									stimmen_zaehler[*(int*) stimme_zeile] += 1;
									d2_SetForm(aktiv_fenster, 0);
									*(int*) (*(int*) CUT_OFFICE_VA_1015EA0 +
											 *(int*) ((char*) &mid + 0x3ac + i * 0x38) * 0x2f4 + 0x3c) = 1;
									io_AppendText(str_dollar_C);
									io_AppendText((char*) 0x12c7, *(unsigned short*) sprecher);
									cut_WaitSeconds(0x3e8);
									d2_SetForm(aktiv_fenster, 0);
									if (*(int*) stimme_zeile == 0) {
										d3snd_QueueSoundIfAllowed(
											*(unsigned short*) sprecher,
											stimmen_bank,
											CUT_OFFICE_VA_68C0E0,
											(int) cut_RandMod(4),
											0x64
										);
										io_AppendText((char*) 0x12c8);
										if (*(int*) (stimme_zeile + 4) == 1) {
											io_AppendText(
												(char*) ((int) cut_RandMod(2) + 0x12cb),
												*(unsigned short*) antragsteller
											);
										}
										else if (*(int*) (stimme_zeile + 4) == 2) {
											io_AppendText(
												(char*) ((int) cut_RandMod(2) + 0x12cf),
												*(unsigned short*) antragsteller
											);
										}
										d2_SetForm(status_fenster, 2);
										d2_UpdateVoteTallyIcons(d2_CurrentWindowId, 0, 0);
									}
									else if (*(int*) stimme_zeile == 1) {
										d3snd_QueueSoundIfAllowed(
											*(unsigned short*) sprecher,
											stimmen_bank,
											CUT_OFFICE_VA_68C0D0,
											(int) cut_RandMod(4),
											0x64
										);
										io_AppendText((char*) 0x12ca);
										if (*(int*) (stimme_zeile + 4) == 1) {
											io_AppendText(
												(char*) ((int) cut_RandMod(2) + 0x12cd),
												*(unsigned short*) antragsteller,
												*(unsigned short*) amtsinhaber
											);
										}
										else if (*(int*) (stimme_zeile + 4) == 2) {
											io_AppendText(
												(char*) ((int) cut_RandMod(2) + 0x12d1),
												*(unsigned short*) amtsinhaber
											);
										}
										d2_SetForm(status_fenster, 2);
										d2_UpdateVoteTallyIcons(d2_CurrentWindowId, 0, 1);
									}
									else {
										d3snd_QueueSoundIfAllowed(
											*(unsigned short*) sprecher,
											stimmen_bank,
											CUT_OFFICE_VA_68C0B8,
											(int) cut_RandMod(4),
											0x64
										);
										io_AppendText((char*) 0x12c9);
										d2_SetForm(status_fenster, 2);
										d2_UpdateVoteTallyIcons(d2_CurrentWindowId, 0, 2);
									}
									cut_WaitSeconds(0xfa0);
									*(int*) (*(int*) CUT_OFFICE_VA_1015EA0 +
											 *(int*) ((char*) &mid + 0x3ac + i * 0x38) * 0x2f4 + 0x3c) = 0;
									cut_WaitSeconds(0x3e8);
								}
								i += 1;
							} while (i < teilnehmer_zahl);
						}
						/* native 0x4db332..0x4db5c5: vote result text and packet pass */
						if (stimmen_zaehler[0] > stimmen_zaehler[1]) {
							d3snd_QueueSoundIfAllowed(
								-8,
								status_fenster,
								CUT_OFFICE_VA_68C098,
								(int) cut_RandMod(3),
								0x64
							);
							d2_SetForm(aktiv_fenster, 0);
							io_AppendText(str_dollar_C);
							io_AppendText(
								(char*) 0x12d6,
								(char*) stimmen_zaehler[0],
								(char*) stimmen_zaehler[1],
								*(unsigned short*) amtsinhaber
							);
							cut_WaitSeconds(0xfa0);
							if (((unsigned int*) event)[3] ==
								*(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c)) {
								int befehl_oder_rec;
								paket_lauf = CUT_OFFICE_VA_9B0E30;
								n = teilnehmer_zahl;
								do {
									if (*(int*) paket_lauf != *(int*) (amtsinhaber + 4)) {
										if (*(int*) (paket_lauf + 0x84) == 0) {
											cm_RequestCopyEntityData(
												*(int*) paket_lauf,
												*(int*) (amtsinhaber + 4),
												-0x28,
												1
											);
										}
										else if (*(int*) (paket_lauf + 0x84) == 1) {
											cm_RequestCopyEntityData(
												*(int*) paket_lauf,
												*(int*) (amtsinhaber + 4),
												0xa,
												1
											);
										}
										else {
											cm_RequestCopyEntityData(
												*(int*) paket_lauf,
												*(int*) (amtsinhaber + 4),
												-0x14,
												1
											);
										}
									}
									paket_lauf += 0x35c;
								} while (--n);
								befehl_oder_rec =
									amt_SendOfficeCommand(*(unsigned char*) (slot_zeiger - 4), 0, 0, 3, 0xff);
								if (cm_GetCommandStatus(befehl_oder_rec) == 0) {
									do {
										cm_StepCommandQueue();
									} while (cm_GetCommandStatus(befehl_oder_rec) == 0);
								}
							}
						}
						else {
							int befehl_oder_rec;
							befehl_oder_rec = gm_LookupEntityRecordById(*(int*) slot_zeiger);
							d3snd_QueueSoundIfAllowed(
								-8,
								status_fenster,
								CUT_OFFICE_VA_68C074,
								(int) cut_RandMod(3),
								0x64
							);
							d2_SetForm(aktiv_fenster, 0);
							io_AppendText(str_dollar_C);
							io_AppendText(
								(char*) 0x12d7,
								(char*) stimmen_zaehler[0],
								(char*) stimmen_zaehler[1],
								*(unsigned short*) amtsinhaber,
								*(unsigned short*) amtsinhaber
							);
							cut_WaitSeconds(0xfa0);
							if (*(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c) ==
								((unsigned int*) event)[3]) {
								if (teilnehmer_zahl > 0) {
									n = teilnehmer_zahl;
									paket_lauf = CUT_OFFICE_VA_9B0E30;
									do {
										if (*(int*) paket_lauf != *(int*) (amtsinhaber + 4)) {
											if (*(int*) (paket_lauf + 0x84) == 0) {
												cm_RequestCopyEntityData(
													*(int*) paket_lauf,
													*(int*) (amtsinhaber + 4),
													-0x28,
													1
												);
											}
											else if (*(int*) (paket_lauf + 0x84) == 1) {
												cm_RequestCopyEntityData(
													*(int*) paket_lauf,
													*(int*) (amtsinhaber + 4),
													0xa,
													1
												);
											}
											else {
												cm_RequestCopyEntityData(
													*(int*) paket_lauf,
													*(int*) (amtsinhaber + 4),
													5,
													1
												);
											}
										}
										paket_lauf += 0x35c;
										n -= 1;
									} while (n != 0);
								}
								if (befehl_oder_rec) {
									befehl_id = amt_SendOfficeCommand(
										*(unsigned char*) (slot_zeiger - 4),
										(unsigned char*) befehl_oder_rec,
										0,
										1,
										0xff
									);
								}
								else {
									befehl_id =
										amt_SendOfficeCommand(*(unsigned char*) (slot_zeiger - 4), 0, 0, 4, 0xff);
								}
								if (cm_GetCommandStatus(befehl_id) == 0) {
									do {
										cm_StepCommandQueue();
									} while (cm_GetCommandStatus(befehl_id) == 0);
								}
							}
						}
						d2_SetForm(aktiv_fenster, 0);
						d2_SetFormVisibility(aktiv_fenster, 0);
						io_AppendText(str_dollar_C);
						d2_DestroyForm(status_fenster);
						d2_DestroyForm(id_oder_fenster);
						cut_WaitSeconds(0x3e8);
						cm_WaitNetworkSyncBanner((int) str_empty);
					}
					slot_index += 1;
					slot_zeiger += 0x18;
				} while (slot_index < slot_zahl);
			}
			/* native 0x4db5f5..0x4dc199: second packet pass */
			abwahl_zahl = 0;
			if (0 < slot_zahl) {
				i = 0;
				while (i < slot_zahl) {
					if (*(unsigned char*) (&mid[0x48] + i * 0x18) == 3 && *(int*) (&mid[0x44] + i * 0x18) != 0) {
						abwahl_zahl += 1;
					}
					i += 1;
				}
			}
			if (abwahl_zahl != 0 && szene_aktiv == 0) {
				cut_StartSceneCutscene(sitzung[gruppen_index]);
				if (ambient_handle == 0) {
					ambient_handle = msx_StartAmbientTrack((char*) CUT_OFFICE_VA_68C1D0, 0x40);
				}
				for (i = 0; i < teilnehmer_zahl; i++) {
					kopf_set = gm_SelectEntityHeadSet(*(unsigned short*) blkA.teilnehmer[i]);
					if (kopf_set != 0) {
						sprintf(&mid[0x1a8], (char*) CUT_OFFICE_VA_68C1C8, blkB.sitz_index[i], (char*) (kopf_set + 4));
					}
					else {
						sprintf(&mid[0x1a8], (char*) CUT_OFFICE_VA_68C1B0, blkB.sitz_index[i]);
					}
					evt_StartGfxScript((char*) CUT_OFFICE_VA_68C184, &mid[0x1a8]);
				}
				for (i = 0; i < teilnehmer_zahl; i++) {
					sprintf(&mid[0x1a8], "%i", blkB.sitz_index[i]);
					evt_StartGfxScript((char*) CUT_OFFICE_VA_68C158, &mid[0x1a8]);
				}
				io_FormatTextBuffer((char*) &mid[0x1a8], CUT_OFFICE_VA_68C140, flug[gruppen_index]);
				cut_WaitForScript(evt_StartGfxScript(str_empty, &mid[0x1a8]));
				cm_WaitNetworkSyncBanner((int) str_empty);
				szene_aktiv = 1;
			}
			if (slot_zahl > 0) {
				slot_index = 0;
				slot_zeiger = (int) &mid[0x40];
				while (slot_index < slot_zahl) {
					wahl_stimmen[0] = 0;
					wahl_stimmen[1] = 0;
					wahl_stimmen[2] = 0;
					wahl_stimmen[3] = 0;
					if (abwahl_zahl != 0 && *(unsigned char*) (slot_zeiger + 8) == 3 &&
						*(int*) (slot_zeiger + 4) != 0) {
						abwahl_zahl -= 1;
						blkA.blkD.paket_art = 2;
						blkA.blkD.paket_byte = *(unsigned char*) (slot_zeiger - 8);
						blkA.blkD.slot_sub = *(unsigned char*) slot_zeiger;
						i = 0;
						sichtbare_kandidaten = 0;
						while (i < teilnehmer_zahl) {
							if (amt_IsNextOfficeStep((void*) blkA.teilnehmer[i], blkA.blkD.slot_sub) != 0 &&
								((char*) blkA.teilnehmer[i])[0x1b1] == 0) {
								sichtbare_kandidaten += 1;
							}
							i += 1;
						}
						aktiv_fenster = d2_LoadForm((char*) CUT_OFFICE_VA_68C124, 0, 0);
						d2_CenterForm(aktiv_fenster, 3);
						paket_zeiger = d2_LoadForm((char*) CUT_OFFICE_VA_68C058, 0, 0);
						d2_CenterForm(paket_zeiger, 2);
						d2_SetForm(paket_zeiger, 0);
						{
							int* lane;
							int stimme_zeile;
							lane = (int*) ((char*) &mid + 0xc8);
							i = 0;
							stimme_zeile = (int) gm_EntitySlotTable;
							do {
								if (i >= *(int*) (aktiv_fenster + 4) || i >= 4) {
									break;
								}
								if (*(unsigned char*) (stimme_zeile + 0x168) == *(unsigned char*) slot_zeiger) {
									blkA.kandidaten[i] = stimme_zeile;
									d2_SetForm(aktiv_fenster, i + 1);
									*lane = stimme_zeile;
									lane[5] = 0;
									lane[11] = 0;
									lane[12] = 0;
									d2_BuildPersonStatusDesc((char*) lane);
									d2_DrawPersonCard(
										(0xa0 - *(short*) (d2_FileObjTable + 0x1ebd8)) / 2,
										0,
										d2_CurrentWindowId,
										0x54,
										lane,
										1
									);
									blkA.stimmen_ids[i] = *(int*) (stimme_zeile + 4);
									i += 1;
									lane = (int*) ((char*) lane + 0x38);
								}
								stimme_zeile += 0x21c;
							} while (stimme_zeile < (int) g_entity_base);
						}
						kandidaten_zahl = i;
						if (kandidaten_zahl != 0) {
							if (kandidaten_zahl < 4) {
								for (n = kandidaten_zahl; n < 4; n++) {
									blkA.stimmen_ids[n] = -1;
								}
								for (n = kandidaten_zahl; n < 4; n++) {
									blkA.kandidaten[n] = 0;
								}
							}
							d3snd_QueueSoundIfAllowed(-8, effekt_bank, CUT_OFFICE_VA_68C050, amts_gruppe - 1, 0x64);
							d3snd_QueueSoundIfAllowed(
								-8,
								effekt_bank,
								CUT_OFFICE_VA_68C044,
								kandidaten_zahl - 1,
								0x1f4
							);
							d2_SetFormVisibility(aktiv_fenster, 1);
							d2_SetForm(aktiv_fenster, 0);
							io_AppendText(str_dollar_C);
							io_AppendText((char*) 0x12d8);
							io_AppendText(
								(char*) 0x12d9,
								amts_gruppe + 0x12a9,
								amts_gruppe + 0x12bb,
								*(unsigned char*) slot_zeiger + 0x253
							);
							i = 0;
							while (i < kandidaten_zahl) {
								io_AppendText(
									(char*) 0x12db,
									*(unsigned short*) (blkA.kandidaten[i]),
									*(unsigned short*) (blkA.kandidaten[i])
								);
								i += 1;
							}
							cut_WaitSeconds(0x9c4);
							d2_SetForm(effekt_bank, 0);
							d2_ClearWindowChildren(d2_CurrentWindowId, 1);
							if (sichtbare_kandidaten > 0) {
								int* lane;
								int* lp;
								karten_abstand =
									(0x320 - *(short*) (d2_FileObjTable + 0x1ebd8) * sichtbare_kandidaten) /
									(sichtbare_kandidaten + 1);
								if (teilnehmer_zahl > 0) {
									i = 0;
									lp = blkA.teilnehmer;
									lane = (int*) ((char*) &mid + 0x3a8);
									karten_x = karten_abstand;
									do {
										if (amt_IsNextOfficeStep((void*) *lp, blkA.blkD.slot_sub) != 0) {
											lane[0] = *lp;
											lane[5] = 0;
											lane[12] = 0;
											d2_BuildPersonStatusDesc((char*) lane);
											d2_DrawPersonCard(
												*(short*) (d2_FileObjTable + 0x1ebd8) * i + karten_x,
												0,
												d2_CurrentWindowId,
												0x54,
												lane,
												0
											);
											karten_x += karten_abstand;
											i += 1;
										}
										lp += 1;
										lane = (int*) ((char*) lane + 0x38);
									} while (lp < blkA.teilnehmer + teilnehmer_zahl);
								}
							}
							cut_WaitSeconds(0x9c4);
						}
						else {
							goto next_slot;
						}
						if (kandidaten_zahl == 1) {
							d3snd_QueueSoundIfAllowed(-8, effekt_bank, CUT_OFFICE_VA_68C038, 0, 0x64);
							*(int*) (*(int*) CUT_OFFICE_VA_1015EA0 + *(int*) ((char*) &mid + 0xcc) * 0x2f4 + 0x3c) =
								kandidaten_zahl;
							d2_SetForm(aktiv_fenster, 0);
							io_AppendText(str_dollar_C);
							io_AppendText(
								(char*) 0x12e0,
								*(unsigned short*) blkA.kandidaten[0],
								*(unsigned char*) slot_zeiger + 0x253
							);
							cut_WaitSeconds(0xfa0);
							if (((unsigned int*) event)[3] ==
								*(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c)) {
								id_oder_fenster = amt_SendOfficeCommand(
									*(unsigned char*) (slot_zeiger - 8),
									(unsigned char*) blkA.kandidaten[0],
									0,
									kandidaten_zahl,
									0xff
								);
								if (cm_GetCommandStatus(id_oder_fenster) == 0) {
									do {
										cm_StepCommandQueue();
									} while (cm_GetCommandStatus(id_oder_fenster) == 0);
								}
							}
						}
						else if (sichtbare_kandidaten == 0) {
							int los_oder_max, befehl_oder_rec;
							/* native 0x4dbbed: count == 0, single picked row */
							los_oder_max = cut_RandMod(kandidaten_zahl);
							d3snd_QueueSoundIfAllowed(-8, effekt_bank, CUT_OFFICE_VA_68C038, 1, 0x64);
							d2_SetForm(aktiv_fenster, 0);
							io_AppendText(str_dollar_C);
							io_AppendText((char*) 0x12e1);
							cut_WaitSeconds(0x3e8);
							sprecher = blkA.kandidaten[los_oder_max];
							befehl_oder_rec = *(int*) ((char*) &mid + 0xcc + los_oder_max * 0x38);
							*(int*) (*(int*) CUT_OFFICE_VA_1015EA0 + befehl_oder_rec * 0x2f4 + 0x3c) = 1;
							io_AppendText((char*) 0x12e2, *(unsigned short*) sprecher);
							cut_WaitSeconds(0xfa0);
							if (((unsigned int*) event)[3] ==
								*(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c)) {
								befehl_oder_rec = amt_SendOfficeCommand(
									*(unsigned char*) (slot_zeiger - 8),
									(unsigned char*) sprecher,
									0,
									1,
									0xff
								);
								if (cm_GetCommandStatus(befehl_oder_rec) == 0) {
									do {
										cm_StepCommandQueue();
									} while (cm_GetCommandStatus(befehl_oder_rec) == 0);
								}
							}
						}
						else {
							/* native 0x4dbce1: count > 1, scan the 0x9b0eb4 packets */
							d2_SetFormVisibility(aktiv_fenster, 0);
							cut_RunTurnRound((unsigned int*) event, &blkA.blkD);
							cut_WaitSeconds(0x3e8);
							d2_SetFormVisibility(aktiv_fenster, 1);
							if (0 < teilnehmer_zahl) {
								int auswahl_zahl, curId;
								auswahl_zahl = 0;
								id_oder_fenster = CUT_OFFICE_VA_9B0EB4;
								status_fenster = (int) ((char*) &mid + 0x3ac);
								while (auswahl_zahl < teilnehmer_zahl) {
									curId = *(int*) id_oder_fenster;
									if (curId != -1 && kandidaten_zahl > 0) {
										int* pq;
										paket_lauf = 0;
										do {
											if (blkA.stimmen_ids[paket_lauf] == curId) {
												*(int*) (*(int*) CUT_OFFICE_VA_1015EA0 +
														 *(int*) status_fenster * 0x2f4 + 0x3c) = 1;
												d2_SetForm(aktiv_fenster, 0);
												io_AppendText(str_dollar_C);
												io_AppendText(
													(char*) 0x12de,
													*(unsigned short*) blkA.teilnehmer[auswahl_zahl]
												);
												wahl_stimmen[paket_lauf] += 1;
												cut_WaitSeconds(0x3e8);
												pq = (int*) ((char*) &mid + 0xcc + paket_lauf * 0x38);
												*(int*) (*(int*) CUT_OFFICE_VA_1015EA0 + *pq * 0x2f4 + 0x3c) = 1;
												d2_SetForm(paket_zeiger, paket_lauf + 1);
												d2_AddCouncilSeatMarker(
													paket_lauf + 1,
													((char*) &mid + 0xc8 + paket_lauf * 0x38)
												);
												d2_SetForm(aktiv_fenster, 0);
												io_AppendText(
													(char*) 0x12df,
													*(unsigned short*) blkA.kandidaten[paket_lauf]
												);
												cut_WaitSeconds(0xfa0);
												*(int*) (*(int*) CUT_OFFICE_VA_1015EA0 +
														 *(int*) status_fenster * 0x2f4 + 0x3c) = 0;
												*(int*) (*(int*) CUT_OFFICE_VA_1015EA0 + *pq * 0x2f4 + 0x3c) = 0;
												break;
											}
											paket_lauf += 1;
										} while (paket_lauf < kandidaten_zahl);
									}
									auswahl_zahl += 1;
									id_oder_fenster += 0x35c;
									status_fenster += 0x38;
								}
							}
							{
								int los_oder_max, sieger_index, befehl_oder_rec, temp_oder_befehl;
								/* native 0x4dbeab: pick the least-used variant */
								los_oder_max = -1;
								sieger_index = -1;
								befehl_oder_rec = 0;
								i = 0;
								while (i < kandidaten_zahl) {
									temp_oder_befehl = wahl_stimmen[i];
									if (temp_oder_befehl > los_oder_max) {
										befehl_oder_rec = 0;
										los_oder_max = temp_oder_befehl;
										sieger_index = i;
									}
									else if (temp_oder_befehl == los_oder_max) {
										befehl_oder_rec = 1;
									}
									i += 1;
								}
								if (befehl_oder_rec == 0) {
									if (sieger_index != -1) {
										*(int*) (*(int*) CUT_OFFICE_VA_1015EA0 +
												 *(int*) ((char*) &mid + 0xcc + sieger_index * 0x38) * 0x2f4 + 0x3c) =
											1;
										d3snd_QueueSoundIfAllowed(-8, effekt_bank, CUT_OFFICE_VA_68C038, 3, 0x64);
										d2_SetForm(aktiv_fenster, 0);
										io_AppendText(str_dollar_C);
										io_AppendText(
											(char*) 0x12e5,
											*(unsigned short*) blkA.kandidaten[sieger_index],
											*(unsigned char*) slot_zeiger + 0x253
										);
										cut_WaitSeconds(0xfa0);
										if (((unsigned int*) event)[3] ==
											*(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c)) {
											temp_oder_befehl = amt_SendOfficeCommand(
												*(unsigned char*) (slot_zeiger - 8),
												(unsigned char*) blkA.kandidaten[sieger_index],
												0,
												1,
												0xff
											);
											if (cm_GetCommandStatus(temp_oder_befehl) == 0) {
												do {
													cm_StepCommandQueue();
												} while (cm_GetCommandStatus(temp_oder_befehl) == 0);
											}
										}
									}
								}
								else if (sieger_index != -1) {
									/* native 0x4dbfd5: tie, walk forward modulo kandidaten_zahl */
									temp_oder_befehl = cut_RandMod(kandidaten_zahl);
									i = kandidaten_zahl;
									do {
										if (wahl_stimmen[temp_oder_befehl] == los_oder_max) {
											sieger_index = temp_oder_befehl;
											break;
										}
										i -= 1;
										temp_oder_befehl += 1;
										temp_oder_befehl %= kandidaten_zahl;
									} while (i != 0);
									{
										d3snd_QueueSoundIfAllowed(-8, effekt_bank, CUT_OFFICE_VA_68C038, 2, 0x64);
										d2_SetForm(aktiv_fenster, 0);
										io_AppendText(str_dollar_C);
										io_AppendText((char*) 0x12e3);
										cut_WaitSeconds(0x3e8);
										*(int*) (*(int*) CUT_OFFICE_VA_1015EA0 +
												 *(int*) ((char*) &mid + 0xcc + sieger_index * 0x38) * 0x2f4 + 0x3c) =
											1;
										io_AppendText((char*) 0x12e4, *(unsigned short*) blkA.kandidaten[sieger_index]);
										cut_WaitSeconds(0xfa0);
										if (*(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c) ==
											((unsigned int*) event)[3]) {
											temp_oder_befehl = amt_SendOfficeCommand(
												*(unsigned char*) (slot_zeiger - 8),
												(unsigned char*) blkA.kandidaten[sieger_index],
												0,
												1,
												0xff
											);
											if (cm_GetCommandStatus(temp_oder_befehl) == 0) {
												do {
													cm_StepCommandQueue();
												} while (cm_GetCommandStatus(temp_oder_befehl) == 0);
											}
										}
									}
								}
							}
							d2_SetForm(aktiv_fenster, 0);
							io_AppendText(str_dollar_C);
							d2_SetFormVisibility(aktiv_fenster, 0);
							d2_DestroyForm(aktiv_fenster);
							d2_DestroyForm(paket_zeiger);
							cut_WaitSeconds(0x3e8);
							cm_WaitNetworkSyncBanner((int) str_empty);
						}
					}
				next_slot:
					slot_index += 1;
					slot_zeiger += 0x18;
				}
			}
			if (szene_aktiv != 0) {
				cut_FadeToBlack();
				cut_WaitSeconds(0x3e8);
				cut_WaitForScriptExit(evt_StartGfxScript(str_empty, (char*) CUT_OFFICE_VA_68C010));
				cut_CleanupCutscene();
			}
			d2_DestroyForm(aktiv_fenster);
		}
		gruppen_index += 1;
	} while (gruppen_index < 6);
	/* native 0x4dc199..0x4dc221: epilogue */
	if (*(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c) == ((unsigned int*) event)[3]) {
		amt_SyncAllOfficeSlots();
	}
	cut_UnloadSampleBank(stimmen_bank);
	cut_UnloadSampleBank(effekt_bank);
	if (ambient_handle != 0) {
		msx_StopAmbientTrack(ambient_handle);
	}
	msx_RestoreMusicIfAllowed();
	memcpy(event, event_copy, 0x114);
	d2_DispatchTutorialInput(0x30, 0, 0, 0);

#undef CUT_OFFICE_VA_68C010
#undef CUT_OFFICE_VA_68C038
#undef CUT_OFFICE_VA_68C044
#undef CUT_OFFICE_VA_68C050
#undef CUT_OFFICE_VA_68C058
#undef CUT_OFFICE_VA_68C074
#undef CUT_OFFICE_VA_68C098
#undef CUT_OFFICE_VA_68C0B8
#undef CUT_OFFICE_VA_68C0D0
#undef CUT_OFFICE_VA_68C0E0
#undef CUT_OFFICE_VA_68C0F0
#undef CUT_OFFICE_VA_68C104
#undef CUT_OFFICE_VA_68C124
#undef CUT_OFFICE_VA_68C140
#undef CUT_OFFICE_VA_68C158
#undef CUT_OFFICE_VA_68C184
#undef CUT_OFFICE_VA_68C1B0
#undef CUT_OFFICE_VA_68C1C8
#undef CUT_OFFICE_VA_68C1D0
#undef CUT_OFFICE_VA_68C1EC
#undef CUT_OFFICE_VA_68C204
#undef CUT_OFFICE_VA_68C214
#undef CUT_OFFICE_VA_9B0AC8
#undef CUT_OFFICE_VA_9B0ACC
#undef CUT_OFFICE_VA_9B0AD4
#undef CUT_OFFICE_VA_9B0B60
#undef CUT_OFFICE_VA_9B0E24
#undef CUT_OFFICE_VA_9B0E30
#undef CUT_OFFICE_VA_9B0EB4
#undef CUT_OFFICE_VA_9B43F0
#undef CUT_OFFICE_VA_1015EA0
#if defined(REBREW_GOLDDETL)
#undef d2_FileObjTable
#undef gm_LocalPlayerSlot
#undef sprintf
#undef d2_SetForm
#undef msx_RestoreMusicIfAllowed
#undef io_FormatTextBuffer
#endif
}
