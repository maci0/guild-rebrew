#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern unsigned short gm_LocalPlayerSlot;

/*
 * Personnel book window controller (GOLDTL 0x005b6300..0x005b787b).
 *
 * 1. Building record and book window, names, header labels, wage and working
 *    hours gauges, master gauge and the four page captions.
 * 2. Up to twelve worker gauges laid out over three pages, two columns by two
 *    rows.
 * 3. Dialog loop: wage change, round balance, master hire / fire, mercenary
 *    pay, worker refresh from the entity table and the hire / fire / train
 *    packets (types 6, 0x31, 0x32; 7 hires the master).
 */

/* SIZE 0xf8 */
typedef struct {
	int id;    /* +0x00 */
	char type; /* +0x04 */
	char pad05[3];
	int owner_entity_id;    /* +0x08 */
	int building_entity_id; /* +0x0c */
	int f10;                /* +0x10 */
	char pad14[0x28 - 0x14];
	int f28;   /* +0x28 */
	int f2c;   /* +0x2c */
	int f30;   /* +0x30 */
	short w34; /* +0x34 */
	char b36;  /* +0x36 */
	char pad37[0x58 - 0x37];
	char b58; /* +0x58 */
	char b59; /* +0x59 */
	char pad5a[0x5c - 0x5a];
	int row_action_flags[12]; /* +0x5c */
	int f8c;                  /* +0x8c */
	char pad90[0xf8 - 0x90];
} MSG;

/* SIZE 0x5c */
typedef struct {
	int row_x;                /* +0x00 */
	int row_y;                /* +0x04 */
	char* entity_record;      /* +0x08 */
	int selection_element;    /* +0x0c */
	int relation_gauge;       /* +0x10 */
	int name_label;           /* +0x14 */
	int value_label;          /* +0x18 */
	int portrait_element;     /* +0x1c */
	unsigned char row_state;  /* +0x20 */
	int role;                 /* +0x24 */
	int extra_element_ids[6]; /* +0x28 */
	char pad40[0x58 - 0x40];
	int window_id; /* +0x58 */
} Row;

/* SIZE 0x98 */
typedef struct {
	int count;
	int workers[0x18];
	int other[0xc]; /* +0x64 */
	int special;
} SLOTS;

/* SIZE 0x54 */
typedef struct {
	int f00[3];
	int total; /* +0x0c */
	int f10[17];
} BALANCE;

#if defined(REBREW_GOLD)
/* SIZE 0x3c4 */
typedef struct {
	char pad00[8];
	short w; /* +0x08 */
	short h; /* +0x0a */
	char pad0c[0x3c4 - 0xc];
} WIN;
#else
/* SIZE 0x3cc */
typedef struct {
	char pad00[0xc];
	int w; /* +0x0c */
	int h; /* +0x10 */
	char pad14[0x3cc - 0x14];
} WIN;
#endif

#define GUI(i) (((D2_GUI_CONTROL*) d2_Controls)[i])
#define ENTITY(i) (((ENTITY_RECORD*) gm_EntitySlotTable)[i])

extern unsigned char* lpGebaeudePROT;
extern unsigned char gm_ActiveTownIndex;
extern char gm_ClientModeFlags;
extern char d2_Windows[];
extern WIN* d2_CurrentWindow;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/vfs/txt_text_ids.h"
int* d2_OpenJournalBook(unsigned int, int, char, ...);
void d2_UpdatePagedPanel(int*);
void d2_HandleBookPageButton(int*);
int d2_DispatchTutorialInput(int, int, int, int);
int d2_CanCloseWindowDuringTutorial(void);
int gm_FormatEntityTitleAndName(int, unsigned char, int, char*);
char* gm_FindBuildingOwner(BUILDING_RECORD*);
int gm_CalcBuildingRoundBalance(BUILDING_RECORD*, int, BALANCE*);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_GetControlValue(int);
void d2_SetValueGaugeStepLabels(int slot, int count, ...);
void d2_CreateGauge(int x, int y, void* gauge);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);
void d2_TurnBookPagesForward(int*);
void d2_TurnBookPagesBack(int*);
int gm_ConvertUnitsToAmount(int, unsigned char);
int gm_CheckEntityStock(void*, int, unsigned char);
int cm_GetCommandStatus(int);
void cm_BeginPacketFieldDelta(void*, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
int cm_RequestChangeAttribute(void);
void cm_SendLogAction(char*);
void cm_RequestMoveCredits(int, int, char, int);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_SendTraceEnd(char*);
void cm_SendCopyEntityData(void*);
void d2_DestroyElement(int);
int gm_CollectBuildingObjectSlots(BUILDING_RECORD*, SLOTS*);
int d2_ShowTxt(D2_COORD, D2_COORD, char*, int);
char* he_StartHandlungSearch(int, ...);
char* he_fn_Handlung(void);
float gm_GetHireWage(unsigned char*, int, int, int);
float gm_GetTypeWageBase(unsigned char*, int, int, int);
int d2_ShowModalMessageBox(char*, int);
void io_FormatTextBuffer(char*, int, ...);
int d2_CreateRadioGroup(int, ...);
void d3_CloseBookPagerDialog(int*);
int gm_CheckEntityType(BUILDING_RECORD*);
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern int sv_SelectedBuilding;
extern int gm_AllEntitiesControllable;
extern int io_RightButtonReleased;
extern unsigned char io_LastKeyScancode;

/* ADDRESS: GOLDTL 0x005b6300 */
/* ADDRESS: GOLDDETL 0x00598b00 */
/* ADDRESS: GOLD 0x005aacd0 */
/* ADDRESS: GOLDDE 0x005aab80 */
void d2_ShowPersonalbuch(BUILDING_RECORD* gebaeude, int gebaeude_id)
{
	int i;
	int* fenster;
	int auswahl;
	int handle_b;
	int handle_d;
	BUILDING_PROTOTYPE* typ;
	int handle_c;
	char* besitzer;
	int hoehe;
	int seite;
	int anzahl;
	int meister_b;
	int slot_zahl;
	int regler_wert;
	int radio_gruppe;
	int stunden_regler;
	int meister_c;
	int kommando;
	int lohn_regler;
	int breite;
	int handle_e;
	MSG nachricht;
	Row meister = {0};
	BALANCE bilanz;
	char name_text[0x60];
	Row zeilen[12];
	SLOTS slots;
	char zahl_b[0x60];
	char zahl_a[0x60];
	char text_a[0x200];
	char text_b[0x400];
	Row alte_zeilen[12];
	char text_c[0x400];
	char text_d[0x400];
	int* iterator;
	int spalte;
	int zeile;
	int j;
	int k;
	int element;
	int element_b;
	int betrag;
	int anteil;
	int drittel;
	int lohn;
	int lohn_b;
	int slot;
	int belegt;
	int frei;
	int alt;
	int buchseite;
	int leer;
	int zahlung;
	char* zeiger;
	char* chef;
	char* meister_person;
	ENTITY_RECORD* person;
	WIN* win;

	slot_zahl = 0;
	meister_b = -1;
	meister_c = -1;
	handle_c = -1;
	handle_b = -1;
	handle_d = -1;
	stunden_regler = -1;
	auswahl = -1;
	radio_gruppe = -1;
	kommando = -1;
	typ = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[gebaeude->type.u8];
	if (typ->category != 4 && typ->category != 0x13 && typ->category != 0x10) {
		fenster = d2_OpenJournalBook(
			gebaeude_id,
			(int) "Buch",
			4,
			"Buch\\Personalbuch_1",
			"Buch\\Personalbuch_2",
			"Buch\\Personalbuch_3",
			"Buch\\Personalbuch_4"
		);
	}
	else {
		fenster = d2_OpenJournalBook(
			gebaeude_id,
			(int) "Buch",
			4,
			"Buch\\Personalbuch_1_Diebesgilde",
			"Buch\\Personalbuch_2",
			"Buch\\Personalbuch_3",
			"Buch\\Personalbuch_4"
		);
	}
	d2_UpdatePagedPanel(fenster);
	d2_DispatchTutorialInput(0x21, (int) fenster, 0, 0);
	gm_FormatEntityTitleAndName(gebaeude->slot_index.u16, 1, 2, zahl_a);
	gm_FormatEntityTitleAndName(gebaeude->owner_slot_index.u16, 1, 2, zahl_b);
	zeiger = gm_FindBuildingOwner(gebaeude);
	if (zeiger == 0) {
		strcpy(name_text, txt_TextEntries[TXT_NO_ENTITY_NAME]);
	}
	else {
		gm_FormatEntityTitleAndName(*(unsigned short*) zeiger, 1, 1, name_text);
	}
	d2_SetForm(fenster[0x8a], 3);
	lohn_regler = d2_GetWindowListItem(fenster[0x8a], 3, 2);
	d2_SetElementValue(lohn_regler, 0x32, 0x96, gebaeude->wage_percent);
	if (typ->category != 4 && typ->category != 0x13 && typ->category != 0x10) {
		stunden_regler = d2_GetWindowListItem(fenster[0x8a], 3, 3);
		d2_SetElementValue(stunden_regler, 0, 4, gebaeude->work_intensity_level);
		d2_SetValueGaugeStepLabels(
			stunden_regler,
			5,
			txt_TextEntries[6702],
			txt_TextEntries[6703],
			txt_TextEntries[6704],
			txt_TextEntries[6705],
			txt_TextEntries[6706]
		);
	}
	d2_SetForm(fenster[0x8a], 3);
	io_AppendText("$8A");
	io_AppendText("$8A");
	handle_e = d2_GetWindowListItem(fenster[0x8a], 3, io_AppendText((char*) 0x1a20));
	if (typ->category != 5 && typ->category != 9) {
		d2_SetForm(fenster[0x8a], 3);
		d2_CreateGauge(d2_CurrentWindow->w / 2 - 0x18, 0x20, &meister);
		element = d2_ShowTxt(meister.row_x - 0x38, meister.row_y - 0x20, txt_TextEntries[6701], d2_CurrentWindowId);
		GUI(element).value_06c = 1;
		GUI(element).width = 0xa0;
	}
	for (buchseite = 0; buchseite < 4; buchseite++) {
		d2_SetForm(fenster[0x8a + buchseite], 1);
		io_AppendText((char*) 0x1a1d);
		if (buchseite == 0) {
			d2_SetForm(fenster[0x8a], 5);
		}
		else {
			d2_SetForm(fenster[0x8a + buchseite], 4);
		}
		io_AppendText("%s %i", 0x1a37, buchseite + 1);
	}
	if (typ->category == 4 || typ->category == 0x13 || typ->category == 0x10) {
		element = d2_GetWindowListItem(fenster[0x8a], 3, 3);
		element_b = d2_GetWindowListItem(fenster[0x8a], 3, 1);
		d2_DestroyElement(element);
		d2_DestroyElement(element_b);
		stunden_regler = -1;
	}
	d2_SetForm(fenster[0x8c], 3);

	win = &((WIN*) d2_Windows)[d2_CurrentWindowId];
	breite = win->w / 2;
	hoehe = win->h / 2;
	for (i = 0; i < 12; i++) {
		zeilen[i].entity_record = 0;
		zeilen[i].selection_element = -1;
	}

	spalte = 0;
	i = 0;
	seite = 1;
	iterator = &fenster[0x8b];
	for (; i < 12; i++) {
		if (i >= typ->capacity_232 + typ->capacity_231) {
			break;
		}
		zeile = spalte / 2;
		if (zeile >= 2) {
			spalte = 0;
			zeile = 0;
			seite++;
			iterator++;
			if (seite > 3) {
				break;
			}
		}
		d2_SetForm(*iterator, 3);
		zeilen[i].window_id = *iterator;
		d2_CreateGauge(spalte % 2 * breite + 0x28, zeile * hoehe + 0x11, &zeilen[i]);
		if (i == 0 && radio_gruppe == -1) {
			radio_gruppe = d2_CreateRadioGroup(0);
			if (meister.selection_element != -1) {
				d2_AddToRadioGroup(radio_gruppe, meister.selection_element);
			}
			d2_AddToRadioGroup(radio_gruppe, zeilen[0].selection_element);
		}
		else {
			d2_AddToRadioGroup(radio_gruppe, zeilen[i].selection_element);
		}
		spalte++;
	}
	d2_SelectRadioGroup(radio_gruppe, -1);
	anzahl = i;
	d2_InitWorkerOverlaySlots((char*) fenster, (char*) gebaeude);
	d2_SetOverlayAnimation(0, 0);

	while (main_RunFrameLoop((void*) d2_ShowPersonalbuch, 0x677c7)) {
		if (io_RightButtonReleased != 0 && d2_CanCloseWindowDuringTutorial() == 1) {
			d2_DialogCloseRequested = 1;
		}
		d2_UpdateWorkerOverlaySlots((int) fenster, (int) gebaeude);
		d2_UpdatePagedPanel(fenster);
		d2_HandleBookPageButton(fenster);
		if (io_LastKeyScancode == 0xcd) {
			d2_TurnBookPagesForward(fenster);
		}
		if (io_LastKeyScancode == 0xcb) {
			d2_TurnBookPagesBack(fenster);
		}
		if (*(char*) &fenster[0x9c] == 0) {
			if (lohn_regler != -1) {
				regler_wert = d2_GetControlValue(lohn_regler);
				if (regler_wert != gebaeude->wage_percent && (kommando == -1 || cm_GetCommandStatus(kommando) != 0)) {
					cm_BeginPacketFieldDelta(gebaeude, gebaeude->entity_id.s32);
					cm_AppendPacketFieldDelta(4, 1, 0x3d, &regler_wert);
					kommando = cm_RequestChangeAttribute();
				}
			}
			d2_SetForm(fenster[0x8a], 4);
			gm_CalcBuildingRoundBalance(gebaeude, gm_LocalPlayerSlot, &bilanz);
			io_AppendText((char*) 0x1a2c, bilanz.total);
			besitzer = gm_FindBuildingOwner(gebaeude);
			if (besitzer != 0 && *(unsigned short*) besitzer != gm_LocalPlayerSlot && besitzer[8] != 0 &&
				meister.portrait_element == -1) {
				meister.entity_record = besitzer;
				d2_UpdateGauge((int) besitzer, (int) &meister, 0);
			}
			else if ((besitzer == 0 || besitzer[8] == 0) && meister.portrait_element != -1) {
				meister.entity_record = 0;
				d2_ClearGauge((int*) &meister);
				handle_b = -1;
			}
			if (d2_DialogButtonAction != -1) {
				meister_person = meister.entity_record;
				if (d2_DialogButtonAction != -1 && d2_CurrentElementId == meister.selection_element &&
					meister.selection_element != -1) {
					for (j = 0; j < 3; j++) {
						d2_SetForm(fenster[0x8a + j], 2);
						io_AppendText(str_dollar_C);
					}
					handle_c = -1;
					handle_b = -1;
					handle_d = -1;
					auswahl = i;
					if (meister_person == 0 && meister.row_state != 2) {
						chef = (char*) &ENTITY(gebaeude->slot_index.u16);
						lohn = (int) gm_GetHireWage((unsigned char*) chef, gebaeude->type.u8, 0, -1);
						element = meister.window_id;
						d2_SetForm(element, 2);
						meister_c = d2_GetWindowListItem(
							element,
							2,
							io_AppendText((char*) 0x1a22, lohn, typ->worker_kind[0] + 0x130)
						);
					}
					else if (meister.row_state == 1) {
						element = meister.window_id;
						d2_SetForm(element, 2);
						io_AppendText(str_dollar_C);
						meister_b = d2_GetWindowListItem(
							element,
							2,
							io_AppendText((char*) 0x1a21, *(unsigned short*) meister_person)
						);
					}
				}
			}
			if (d2_DialogButtonAction != -1 && d2_CurrentElementId == handle_e && slot_zahl != 0 &&
				!(gm_ClientModeFlags & 0x80)) {
				betrag = d2_PromptSoeldnerAmountDialog();
				if (betrag != 0) {
					anteil = betrag / slot_zahl;
					drittel = betrag / slot_zahl / 3;
					if (gm_CheckEntityStock(
							&ENTITY(gm_LocalPlayerSlot),
							gm_ConvertUnitsToAmount(betrag, gm_ActiveTownIndex),
							gm_ActiveTownIndex
						)) {
						for (zahlung = 0; zahlung < anzahl; zahlung++) {
							zeiger = zeilen[zahlung].entity_record;
							if (zeiger != 0) {
								cm_SendLogAction("pay_worker");
								cm_RequestMoveCredits(
									*(int*) (zeiger + 4),
									-1,
									gm_ActiveTownIndex,
									gm_ConvertUnitsToAmount(anteil, gm_ActiveTownIndex)
								);
								cm_RequestCopyEntityData(
									ENTITY(gm_LocalPlayerSlot).entity_id,
									*(int*) (zeiger + 4),
									drittel,
									0
								);
								cm_SendTraceEnd("pay_worker");
							}
						}
						zeiger = meister.entity_record;
						if (zeiger != 0) {
							cm_SendLogAction("pay_meister");
							cm_RequestMoveCredits(
								*(int*) (zeiger + 4),
								-1,
								gm_ActiveTownIndex,
								gm_ConvertUnitsToAmount(anteil, gm_ActiveTownIndex)
							);
							cm_RequestCopyEntityData(
								ENTITY(gm_LocalPlayerSlot).entity_id,
								*(int*) (zeiger + 4),
								drittel,
								0
							);
							cm_SendTraceEnd("pay_meister");
						}
						cm_RequestMoveCredits(
							-1,
							ENTITY(gm_LocalPlayerSlot).entity_id,
							gm_ActiveTownIndex,
							gm_ConvertUnitsToAmount(betrag, gm_ActiveTownIndex)
						);
					}
				}
			}
			if (d2_DialogButtonAction != -1) {
				meister_person = meister.entity_record;
				if (d2_CurrentElementId == meister_c && meister_c != -1 && !(gm_ClientModeFlags & 0x80)) {
					if (besitzer == 0 || besitzer[8] == 0) {
						zeiger = he_StartHandlungSearch(2, 0, 7, 3, gebaeude->entity_id.s32);
						while (zeiger != 0) {
							if (((MSG*) (zeiger + 0x54))->b58 == 0) {
								break;
							}
							zeiger = he_fn_Handlung();
						}
						if (zeiger == 0) {
							memset(&nachricht, 0, sizeof(nachricht));
							nachricht.type = 7;
							nachricht.owner_entity_id = ENTITY(gm_LocalPlayerSlot).entity_id;
							nachricht.building_entity_id = gebaeude->entity_id.s32;
							nachricht.b36 = 1;
							nachricht.f28 = gm_GameTime;
							nachricht.f2c = gm_GameTimeHour;
							nachricht.f30 = gm_GameTimeSliceDword;
							nachricht.w34 = gm_GameTimeTailWord;
							nachricht.row_action_flags[0] = 1;
							if (gm_CheckEntityType(gebaeude) != 0) {
								nachricht.row_action_flags[1] = -1;
							}
							else {
								nachricht.row_action_flags[1] = *(int*) (sv_SelectedBuilding + 2);
							}
							nachricht.b58 = 0;
							cm_SendCopyEntityData(&nachricht);
							io_FormatTextBuffer(
								text_a,
								0x1939,
								((BUILDING_PROTOTYPE*) lpGebaeudePROT)[gebaeude->type.u8].worker_kind[0] + 0x130
							);
							d2_ShowModalMessageBox(text_a, 0);
						}
						for (j = 0; j < 3; j++) {
							d2_SetForm(fenster[0x8a + j], 2);
							io_AppendText(str_dollar_C);
						}
						meister.row_state = 2;
						handle_c = -1;
						handle_b = -1;
						handle_d = -1;
						meister_b = -1;
					}
				}
				else if (d2_CurrentElementId == meister_b && meister_person != 0) {
					if (d2_ShowModalMessageBox(txt_TextEntries[TXT_FIRE_WORKER_CONFIRM], 1) != 0) {
						for (j = 0; j < 3; j++) {
							d2_SetForm(fenster[0x8a + j], 2);
							io_AppendText(str_dollar_C);
						}
						memset(&nachricht, 0, sizeof(nachricht));
						nachricht.type = 0x31;
						nachricht.owner_entity_id = ENTITY(gm_LocalPlayerSlot).entity_id;
						nachricht.building_entity_id = gebaeude->entity_id.s32;
						nachricht.f28 = gm_GameTime;
						nachricht.f2c = gm_GameTimeHour;
						nachricht.f30 = gm_GameTimeSliceDword;
						nachricht.w34 = gm_GameTimeTailWord;
						nachricht.b36 = 1;
						*(int*) &nachricht.b58 = *(int*) (meister_person + 4);
						cm_SendCopyEntityData(&nachricht);
						for (j = 0; j < 3; j++) {
							d2_SetForm(fenster[0x8a + j], 2);
							io_AppendText(str_dollar_C);
						}
						auswahl = -1;
						handle_c = -1;
						handle_b = -1;
						handle_d = -1;
						meister_b = -1;
					}
				}
			}
		}

		memcpy(alte_zeilen, zeilen, sizeof(zeilen));
		for (leer = 0; leer < anzahl; leer++) {
			zeilen[leer].entity_record = 0;
		}
		slot_zahl = gm_CollectBuildingObjectSlots(gebaeude, &slots);
		for (k = 0; k < 2; k++) {
			for (slot = 0; slot < 12; slot++) {
				if (slots.workers[k * 12 + slot] != 0xffff) {
					for (belegt = 0; belegt < anzahl; belegt++) {
						if (zeilen[belegt].entity_record == (char*) &ENTITY(slots.workers[k * 12 + slot])) {
							break;
						}
					}
					if (belegt >= anzahl) {
						for (frei = 0; frei < anzahl; frei++) {
							if (zeilen[frei].entity_record == 0) {
								person = &ENTITY(slots.workers[k * 12 + slot]);
								zeilen[frei].entity_record = (char*) person;
								zeilen[frei].role = person->role_flags[0];
								break;
							}
						}
					}
				}
			}
		}
		for (alt = 0; alt < anzahl; alt++) {
			if (zeilen[alt].entity_record != alte_zeilen[alt].entity_record ||
				zeilen[alt].role != alte_zeilen[alt].role) {
				d2_ClearGauge((int*) &zeilen[alt]);
			}
		}

		zeiger = he_StartHandlungSearch(2, 0, 6, 3, gebaeude->entity_id.s32);
		for (i = 0; i < anzahl; i++) {
			if (zeilen[i].entity_record != 0) {
				if (zeilen[i].portrait_element == -1) {
					d2_UpdateGauge((int) zeilen[i].entity_record, (int) &zeilen[i], 0);
				}
			}
			else {
				d2_PopulateBookActionGauge((int) gebaeude, (int) &zeilen[i], 6, i);
			}
		}
		d2_PopulateBookActionGauge((int) gebaeude, (int) &meister, 7, 0);

		if (handle_b != -1 && auswahl != -1 && zeilen[auswahl].entity_record == 0) {
			auswahl = -1;
			handle_c = -1;
			handle_b = -1;
			handle_d = -1;
			meister_b = -1;
			for (j = 0; j < 3; j++) {
				d2_SetForm(fenster[0x8a + j], 2);
				io_AppendText(str_dollar_C);
			}
		}
		if (d2_DialogButtonAction != -1) {
			for (i = 0; i < 12; i++) {
				if (zeilen[i].selection_element == d2_CurrentElementId) {
					for (j = 0; j < 3; j++) {
						d2_SetForm(fenster[0x8a + j], 2);
						io_AppendText(str_dollar_C);
					}
					handle_c = -1;
					handle_b = -1;
					handle_d = -1;
					meister_b = -1;
					auswahl = i;
					zeiger = zeilen[i].entity_record;
					if (zeiger == 0) {
						chef = (char*) &ENTITY(gebaeude->slot_index.u16);
						lohn = (int) gm_GetHireWage((unsigned char*) chef, gebaeude->type.u8, -1, 1);
						element = zeilen[i].window_id;
						d2_SetForm(element, 2);
						handle_c = d2_GetWindowListItem(
							element,
							2,
							io_AppendText((char*) 0x1a22, lohn, typ->role_230 + 0x20d)
						);
					}
					else if (zeilen[i].row_state == 1) {
						element = zeilen[i].window_id;
						d2_SetForm(element, 2);
						io_AppendText(str_dollar_C);
						handle_b =
							d2_GetWindowListItem(element, 2, io_AppendText((char*) 0x1a21, *(unsigned short*) zeiger));
						if (((unsigned char*) zeiger)[0x165] == typ->role_230) {
							handle_d = d2_GetWindowListItem(
								element,
								2,
								io_AppendText((char*) 0x1a25, *(unsigned short*) zeiger)
							);
						}
					}
				}
			}
			if (d2_CurrentElementId == handle_c && auswahl != -1) {
				zeiger = he_StartHandlungSearch(2, 0, 6, 3, gebaeude->entity_id.s32);
				if (zeiger != 0) {
					((int*) (zeiger + 0xb0))[auswahl] = 1;
				}
				else {
					memset(&nachricht, 0, sizeof(nachricht));
					nachricht.type = 6;
					nachricht.owner_entity_id = ENTITY(gm_LocalPlayerSlot).entity_id;
					nachricht.building_entity_id = gebaeude->entity_id.s32;
					nachricht.b36 = 1;
					nachricht.f28 = gm_GameTime;
					nachricht.f2c = gm_GameTimeHour;
					nachricht.f30 = gm_GameTimeSliceDword;
					nachricht.w34 = gm_GameTimeTailWord;
					nachricht.row_action_flags[auswahl] = 1;
					if (gm_CheckEntityType(gebaeude) != 0) {
						nachricht.f8c = -1;
					}
					else {
						nachricht.f8c = *(int*) (sv_SelectedBuilding + 2);
					}
					nachricht.b59 = 1;
					nachricht.b58 = typ->role_230;
					cm_SendCopyEntityData(&nachricht);
				}
				auswahl = -1;
				for (j = 0; j < 3; j++) {
					d2_SetForm(fenster[0x8a + j], 2);
					io_AppendText(str_dollar_C);
				}
				d2_DispatchTutorialInput(0x22, 0, 0, 0);
			}
			else if (d2_CurrentElementId == handle_b && auswahl != -1 && !(gm_ClientModeFlags & 0x80)) {
				if (d2_ShowModalMessageBox(txt_TextEntries[TXT_FIRE_WORKER_CONFIRM], 1) != 0) {
					for (j = 0; j < 3; j++) {
						d2_SetForm(fenster[0x8a + j], 2);
						io_AppendText(str_dollar_C);
					}
					memset(&nachricht, 0, sizeof(nachricht));
					nachricht.type = 0x31;
					nachricht.owner_entity_id = ENTITY(gm_LocalPlayerSlot).entity_id;
					nachricht.building_entity_id = gebaeude->entity_id.s32;
					nachricht.f28 = gm_GameTime;
					nachricht.f2c = gm_GameTimeHour;
					nachricht.f30 = gm_GameTimeSliceDword;
					nachricht.w34 = gm_GameTimeTailWord;
					nachricht.b36 = 1;
					*(int*) &nachricht.b58 = *(int*) (zeilen[auswahl].entity_record + 4);
					cm_SendCopyEntityData(&nachricht);
					auswahl = -1;
				}
			}
			else if (d2_CurrentElementId == handle_d && auswahl != -1) {
				zeiger = zeilen[auswahl].entity_record;
				if (*(char**) (zeiger + 0x184) != 0 &&
					*(int*) (*(char**) (zeiger + 0x184) + 0x2c) != gebaeude->entity_id.s32) {
					io_FormatTextBuffer(text_c, 0x42c4, *(unsigned short*) zeiger);
					d2_ShowModalMessageBox(text_c, 4);
				}
				else if (gm_AllEntitiesControllable == 0 && *(int*) (zeiger + 0x174) < 4) {
					io_FormatTextBuffer(text_d, 0x1a27, 4);
					d2_ShowModalMessageBox(text_d, 4);
				}
				else {
					chef = (char*) &ENTITY(gebaeude->slot_index.u16);
					lohn =
						(gm_GetTypeWageBase((unsigned char*) chef, gebaeude->type.u8, -1, 1) *
						 ((double) gebaeude->wage_percent * 0.01));
					lohn_b =
						(gm_GetTypeWageBase((unsigned char*) chef, gebaeude->type.u8, -1, 0) *
						 ((double) gebaeude->wage_percent * 0.01));
					if (zeiger[9] == 0) {
						io_FormatTextBuffer(
							text_b,
							0x1a28,
							*(unsigned short*) zeiger,
							typ->role_22f + 0x20d,
							lohn,
							lohn_b
						);
					}
					else {
						io_FormatTextBuffer(
							text_b,
							0x1a29,
							*(unsigned short*) zeiger,
							typ->role_22f + 0x230,
							lohn,
							lohn_b
						);
					}
					if (d2_ShowModalMessageBox(text_b, 0) != 0) {
						memset(&nachricht, 0, sizeof(nachricht));
						nachricht.type = 0x32;
						nachricht.owner_entity_id = ENTITY(gm_LocalPlayerSlot).entity_id;
						nachricht.building_entity_id = gebaeude->entity_id.s32;
						nachricht.f28 = gm_GameTime;
						nachricht.f2c = gm_GameTimeHour;
						nachricht.f30 = gm_GameTimeSliceDword;
						nachricht.w34 = gm_GameTimeTailWord;
						nachricht.b36 = 2;
						*(int*) &nachricht.b58 = *(int*) (zeiger + 4);
						cm_SendCopyEntityData(&nachricht);
						for (j = 0; j < 3; j++) {
							d2_SetForm(fenster[0x8a + j], 2);
							io_AppendText(str_dollar_C);
						}
						auswahl = -1;
						handle_d = -1;
					}
				}
			}
		}
	}

	if (radio_gruppe != -1) {
		d2_ClearRadioGroup(radio_gruppe);
	}
	cm_BeginPacketFieldDelta(gebaeude, gebaeude->entity_id.s32);
	if (stunden_regler != -1) {
		regler_wert = d2_GetControlValue(stunden_regler);
		cm_AppendPacketFieldDelta(4, 1, 0x41, &regler_wert);
	}
	if (lohn_regler != -1) {
		regler_wert = d2_GetControlValue(lohn_regler);
		cm_AppendPacketFieldDelta(4, 1, 0x3d, &regler_wert);
	}
	cm_RequestChangeAttribute();
	d2_DispatchTutorialInput(0x21, 0, 1, 0);
	d3_CloseBookPagerDialog(fenster);
	d3_EndCameraAndUiMode();
}
