#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
extern unsigned short gm_LocalPlayerSlot;
/* Council session controller. */
#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"

#include <stdio.h>
extern char gm_EntityIdField[];
extern char cut_ParticipantSlots[];
extern char str_empty[];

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

#define SITZUNG_REC ((SITZUNG_TEILNEHMER*) cut_ParticipantSlots)
#define SITZUNG_ENT ((SITZUNG_ENTITY*) gm_EntitySlotTable)
#define EVENT_IDS ((int*) (event + 0x34))
#define IST_MASTER (*(int*) (event + 0xc) == *(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c))
#define ELEMENT_AKTIV(n) (((D2_GUI_CONTROL*) d2_Controls)[n].value_03c)
#define KARTEN_BREITE (*(short*) (d2_FileObjTable + 0x1ebd8))

SITZUNG_ENTITY* gm_LookupEntityRecordById(int);
int sb_LoadLocalizedSampleBankIfAllowed(char*, int);
int msx_StartMusicIfAllowed(int);
void cm_WaitNetworkSyncBanner(char*);
int amt_GetOfficeGroupHumanFlags(int);
void amt_ResolveOfficeApplications(int, int, OFFICE_SLOT*);

int d2_LoadForm(int, int, char*);
void d2_SetFormVisibility(int, int);
void d2_CenterForm(int, int);
int msx_StartAmbientTrack(char*, int);
char* gm_SelectEntityHeadSet(int);
int evt_StartGfxScript(char*, char*);
void io_FormatTextBuffer(char*, char*, ...);
int cut_WaitForScript(int);
int amt_IsCandidateInOffice(int, char*);
int d2_SetForm(int, int);
int d2_BuildPersonStatusDesc(void*);
int d2_DrawPersonCard(int, int, int, int, int*, int);
int d3snd_QueueSoundIfAllowed(int, int, char*, int, int);
int io_AppendText(char*, ...);
unsigned int cut_RandMod(unsigned int);
int d2_ClearWindowChildren(int, int);
void cut_RunTurnRound(unsigned char* cutscene, int id);
int amt_IsNextOfficeStep(void*, int);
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

		cm_WaitNetworkSyncBanner(str_empty);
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

			cm_WaitNetworkSyncBanner(str_empty);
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
					ambient_handle = msx_StartAmbientTrack("Athmos\\Athmo_sitzung.mp3", 0x40);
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
				io_FormatTextBuffer(text, "cutscenes\\sitzungen\\%s", flug[gruppen_index]);
				cut_WaitForScript(evt_StartGfxScript(text, str_empty));
				szene_aktiv = 1;
				cm_WaitNetworkSyncBanner(str_empty);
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
					cm_WaitNetworkSyncBanner(str_empty);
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
					ambient_handle = msx_StartAmbientTrack("Athmos\\Athmo_sitzung.mp3", 0x40);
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
				io_FormatTextBuffer(text, "cutscenes\\sitzungen\\%s", flug[gruppen_index]);
				cut_WaitForScript(evt_StartGfxScript(text, str_empty));
				szene_aktiv = 1;
				cm_WaitNetworkSyncBanner(str_empty);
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
					cm_WaitNetworkSyncBanner(str_empty);
				}
			}

			if (szene_aktiv != 0) {
				cut_FadeToBlack();
				cut_WaitMilliseconds(1000);
				cut_WaitForScriptExit(evt_StartGfxScript("cutscenes\\sitzungen\\sitzungen_exit.esc", str_empty));
				cut_CleanupCutscene();
			}
			d2_DestroyForm(haupt_fenster);
		}
	}

	if (IST_MASTER) {
		amt_SyncAllOfficeSlots();
	}
	cut_UnloadSampleBank(absetzung_bank);
	cut_UnloadSampleBank(amtswahl_bank);
	if (ambient_handle != 0) {
		msx_StopAmbientTrack(ambient_handle);
	}
	msx_RestoreMusicIfAllowed();
	memcpy(event, event_copy, 0x114);
	d2_DispatchTutorialInput(0x30, 0, 0, 0);
}
