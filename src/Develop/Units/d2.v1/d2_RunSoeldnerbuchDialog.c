#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern char str_7A[4];
extern char str_6A[4];
extern char str_s_i[6];
extern char str_empty[];
extern unsigned short gm_LocalPlayerSlot;

/*
 * Mercenary book window controller (GOLDTL 0x005b7880..0x005b8752).
 *
 * 1. Building record and book window (d2_OpenJournalBook /
 *    d2_UpdatePagedPanel), names through gm_FormatEntityTitleAndName, header
 *    labels and the four page captions.
 * 2. Up to twelve row records laid out over three pages, two columns by two
 *    rows; each row carries a radio button, a name label and a value label.
 * 3. Dialog loop: wage bonus, row refresh from the entity table, comparison
 *    with the previous rows, repaint, and the hire / fire / train packets
 *    (types 6, 0x31, 0x32).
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
	int row_x;                    /* +0x00 */
	int row_y;                    /* +0x04 */
	unsigned char* entity_record; /* +0x08 */
	int selection_element;        /* +0x0c */
	int relation_gauge;           /* +0x10 */
	int name_label;               /* +0x14 */
	int value_label;              /* +0x18 */
	int portrait_element;         /* +0x1c */
	unsigned char row_state;      /* +0x20 */
	char pad21[0x28 - 0x21];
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
extern char d2_Windows[];
extern char* txt_NoEntityName;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
int* d2_OpenJournalBook(unsigned int, int, char, ...);
void d2_UpdatePagedPanel(int*);
void d2_HandleBookPageButton(int*);
int gm_FormatEntityTitleAndName(int, unsigned char, int, char*);
char* gm_FindBuildingOwner(int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);
void d2_TurnBookPagesForward(int*);
void d2_TurnBookPagesBack(int*);
int gm_ConvertUnitsToAmount(int, unsigned char);
int gm_CheckEntityStock(void*, int, unsigned char);
void cm_SendLogAction(char*);
void cm_RequestMoveCredits(int, int, char, int);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_SendTraceEnd(char*);
void cm_SendCopyEntityData(void*);
void d2_DestroyElement(int);
int gm_CollectBuildingObjectSlots(unsigned char*, SLOTS*);
int d2_AddElementToWindow(D2_COORD, D2_COORD, int, int);
int d2_AddWindowValueGauge(
	int x,
	int zeile_y,
	int barLength,
	int value,
	int maxValue,
	int resourceId,
	int flags,
	int fenster
);
void d2_SetLabelText(int, char*);
int d2_ShowTxt(D2_COORD, D2_COORD, char*, int);
char* he_StartHandlungSearch(int, ...);
float gm_GetHireWage(unsigned char*, int, int, int);
int d2_ShowModalMessageBox(char*, int);
void io_FormatTextBuffer(char*, int, ...);
int gm_GetEntityRelation(int, int);
int d2_CreateRadioGroup(int, ...);
void d3_CloseBookPagerDialog(int*);
int gm_CheckEntityType(unsigned char*);
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern char* txt_TextEntries[];
extern char str_Buch[5];
extern char str_Buch_Personalbuch_2[20];
extern char str_Buch_Personalbuch_3[20];
extern char str_Buch_Personalbuch_4[20];
extern char str_Buch_Soeldnerbuch_1[20];
extern char str_pay_worker[];
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern int sv_SelectedBuilding;
extern int io_RightButtonReleased;
extern unsigned char io_LastKeyScancode;
extern char* g_14abbb0;
extern char* txt_FireWorkerConfirmMsg;
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x59a080: paired native  \
                                operands (D18) */
#define ADDR_1015F4C ((int) d2_Windows + 0xc)
#define ADDR_1015F50 0xfbb3b0 /* window-table delta 0x5aba0, as 0x1015f4c */
#define ADDR_14ABBB0 ((int) txt_TextEntries + 0x6890)
#define ADDR_14ABBF8 ((int) txt_TextEntries + 0x68d8)
#define ADDR_14ABC28 ((int) txt_TextEntries + 0x6908)
#else
#define ADDR_1015F4C ((int) d2_Windows + 0xc)
#define ADDR_1015F50 0x1015f50
#define ADDR_14ABBB0 ((int) txt_TextEntries + 0x6890)
#define ADDR_14ABBF8 ((int) txt_TextEntries + 0x68d8)
#define ADDR_14ABC28 ((int) txt_TextEntries + 0x6908)
#endif
/* ADDRESS: GOLDTL 0x005b7880 */
/* ADDRESS: GOLD 0x005ac260 */
/* ADDRESS: GOLDDE 0x005ac110 */
/* ADDRESS: GOLDDETL 0x0059a080 */
void d2_RunSoeldnerbuchDialog(unsigned char* gebaeude, int gebaeude_id)
{
	int* iterator;
	int seite;
	int spalte;
	int auswahl;
	int* fenster;
	int x;
	int y;
	int handle_b;
	int handle_c;
	int breite;
	int handle_d;
	unsigned char* typ;
	int radio_gruppe;
	int slot_zahl;
	int hoehe;
	int handle_e;
	MSG nachricht;
	Row zeilen[12];
	char name_text[0x60];
	char arbeiter_text[0x80];
	char default_text[0x80];
	char zahl_text[0x80];
	SLOTS slots;
	char zahl_b[0x60];
	char zahl_a[0x60];
	char text_buf[0x400];
	Row alte_zeilen[12];
	int anzahl;
	int i;
	int j;
	int zeile;
	int betrag;
	int anteil;
	int drittel;
	int lohn;
	int beziehung;
	float prozent;
	int slot;
	int belegt;
	int frei;
	int alt;
	int extra;
	int buchseite;
	int leer;
	int zahlung;
	char* zeiger;
	WIN* win;

	slot_zahl = 0;
	handle_c = -1;
	handle_b = -1;
	handle_d = -1;
	auswahl = -1;
	radio_gruppe = -1;
	typ = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[gebaeude[0]];
	fenster = d2_OpenJournalBook(
		gebaeude_id,
		(int) str_Buch,
		4,
		str_Buch_Soeldnerbuch_1,
		str_Buch_Personalbuch_2,
		str_Buch_Personalbuch_3,
		str_Buch_Personalbuch_4
	);
	d2_UpdatePagedPanel(fenster);
	gm_FormatEntityTitleAndName(*(unsigned short*) (gebaeude + 0x27), 1, 2, zahl_a);
	gm_FormatEntityTitleAndName(*(unsigned short*) (gebaeude + 0x25), 1, 2, zahl_b);
	zeiger = gm_FindBuildingOwner((int) gebaeude);
	if (zeiger == 0) {
		strcpy(name_text, txt_NoEntityName);
	}
	else {
		gm_FormatEntityTitleAndName(*(unsigned short*) zeiger, 1, 1, name_text);
	}
	d2_SetForm(fenster[0x8a], 3);
	io_AppendText(str_7A);
	io_AppendText(str_6A);
	handle_e = d2_GetWindowListItem(fenster[0x8a], 3, io_AppendText((char*) 0x1a20));
	d2_SetForm(fenster[0x8a], 3);
	for (buchseite = 0; buchseite < 4; buchseite++) {
		d2_SetForm(fenster[0x8a + buchseite], 1);
		io_AppendText((char*) 0x1a1d);
		if (buchseite == 0) {
			d2_SetForm(fenster[0x8a], 5);
		}
		else {
			d2_SetForm(fenster[0x8a + buchseite], 4);
		}
		io_AppendText(str_s_i, 0x1a37, buchseite + 1);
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
	seite = 1;
	iterator = &fenster[0x8b];
	for (i = 0; i < 12; i++) {
		if (i >= typ[0x232] + typ[0x231]) {
			break;
		}
		zeile = spalte / 2;
		if (zeile >= 2) {
			zeile = 0;
			spalte = 0;
			seite++;
			iterator++;
			if (seite > 3) {
				break;
			}
		}
		d2_SetForm(*iterator, 3);
		zeilen[i].window_id = *iterator;
		zeilen[i].row_x = spalte % 2 * breite + 0x10;
		zeilen[i].row_y = zeile * hoehe + 0x11;
		y = zeilen[i].row_y;
		x = zeilen[i].row_x + 0x18;
		zeilen[i].selection_element = d2_AddElementToWindow(x, y, 0x5db, d2_CurrentWindowId);
		if (i == 0) {
			radio_gruppe = d2_CreateRadioGroup(1, zeilen[i].selection_element);
		}
		else {
			d2_AddToRadioGroup(radio_gruppe, zeilen[i].selection_element);
		}
		zeilen[i].name_label = d2_ShowTxt(x - 0x36, y - 0x11, txt_NoEntityName, d2_CurrentWindowId);
		GUI(zeilen[i].selection_element).value_05c = 1;
		GUI(zeilen[i].name_label).width = 0xa0;
		GUI(zeilen[i].name_label).value_06c = 1;
		zeilen[i].value_label = d2_ShowTxt(x - 0x36, y + 0x44, str_empty, d2_CurrentWindowId);
		zeilen[i].entity_record = 0;
		GUI(zeilen[i].value_label).width = 0xa0;
		GUI(zeilen[i].value_label).value_06c = 1;
		zeilen[i].portrait_element = -1;
		zeilen[i].relation_gauge = -1;
		for (j = 0; j < 6; j++) {
			zeilen[i].extra_element_ids[j] = -1;
		}
		spalte++;
	}
	anzahl = i;

	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop((void*) d2_RunSoeldnerbuchDialog, 0x677c7)) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		d2_UpdatePagedPanel(fenster);
		d2_HandleBookPageButton(fenster);
		if (io_LastKeyScancode == 0xcd) {
			d2_TurnBookPagesForward(fenster);
		}
		if (io_LastKeyScancode == 0xcb) {
			d2_TurnBookPagesBack(fenster);
		}
		if (*(char*) &fenster[0x9c] == 0 && d2_DialogButtonAction != -1 && d2_CurrentElementId == handle_e &&
			slot_zahl != 0) {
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
						if (zeilen[zahlung].entity_record != 0) {
							cm_SendLogAction(str_pay_worker);
							cm_RequestMoveCredits(
								*(int*) (zeilen[zahlung].entity_record + 4),
								-1,
								gm_ActiveTownIndex,
								gm_ConvertUnitsToAmount(anteil, gm_ActiveTownIndex)
							);
							cm_RequestCopyEntityData(
								ENTITY(gm_LocalPlayerSlot).entity_id,
								*(int*) (zeilen[zahlung].entity_record + 4),
								drittel,
								0
							);
							cm_SendTraceEnd(str_pay_worker);
						}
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

		memcpy(alte_zeilen, zeilen, sizeof(zeilen));
		for (leer = 0; leer < anzahl; leer++) {
			zeilen[leer].entity_record = 0;
		}
		slot_zahl = gm_CollectBuildingObjectSlots(gebaeude, &slots);
		for (slot = 0; slot < 12; slot++) {
			if (slots.other[slot] != 0xffff && ENTITY(slots.other[slot]).stat_category == 0) {
				for (belegt = 0; belegt < anzahl; belegt++) {
					if (zeilen[belegt].entity_record == (unsigned char*) &ENTITY(slots.other[slot])) {
						break;
					}
				}
				if (belegt >= anzahl) {
					for (frei = 0; frei < anzahl; frei++) {
						if (zeilen[frei].entity_record == 0) {
							zeilen[frei].entity_record = (unsigned char*) &ENTITY(slots.other[slot]);
							break;
						}
					}
				}
			}
		}
		for (alt = 0; alt < anzahl; alt++) {
			if (zeilen[alt].entity_record != alte_zeilen[alt].entity_record) {
				if (zeilen[alt].portrait_element != -1) {
					d2_DestroyElement(zeilen[alt].portrait_element);
					zeilen[alt].portrait_element = -1;
				}
				if (zeilen[alt].relation_gauge != -1) {
					d2_DestroyElement(zeilen[alt].relation_gauge);
					zeilen[alt].relation_gauge = -1;
				}
				for (extra = 0; extra < 6; extra++) {
					if (zeilen[alt].extra_element_ids[extra] != -1) {
						d2_DestroyElement(zeilen[alt].extra_element_ids[extra]);
						zeilen[alt].extra_element_ids[extra] = -1;
					}
				}
			}
		}

		zeiger = he_StartHandlungSearch(2, 0, 6, 3, *(int*) (gebaeude + 1));
		for (i = 0; i < anzahl; i++) {
			if (zeilen[i].entity_record != 0) {
				if (zeilen[i].portrait_element == -1) {
					d2_SetForm(zeilen[i].window_id, 3);
					zeilen[i].portrait_element = d2_AddElementToWindow(
						zeilen[i].row_x + 0x1a,
						zeilen[i].row_y,
						*(int*) (zeilen[i].entity_record + 0x18c),
						d2_CurrentWindowId
					);
					gm_FormatEntityTitleAndName(*(unsigned short*) zeilen[i].entity_record, 1, 1, zahl_text);
					d2_SetLabelText(zeilen[i].name_label, zahl_text);
					GUI(zeilen[i].name_label).value_06c = 1;
					GUI(zeilen[i].name_label).width = 0xa0;
					zeilen[i].relation_gauge = d2_AddWindowValueGauge(
						zeilen[i].row_x + 0xc,
						zeilen[i].row_y + 0x32,
						0x40,
						0,
						0x64,
						0x75,
						0x42,
						d2_CurrentWindowId
					);
					zeilen[i].row_state = 1;
					GUI(zeilen[i].relation_gauge).disabled = 1;
				}
				if (zeilen[i].relation_gauge != -1) {
					beziehung = gm_GetEntityRelation(gm_LocalPlayerSlot, *(unsigned short*) zeilen[i].entity_record);
					prozent = (beziehung + 128.0) * 100.0;
					d2_SetElementValue(zeilen[i].relation_gauge, 0, 0x64, (int) (prozent / 255.0));
				}
			}
			else if (
				zeiger != 0 && ((MSG*) (zeiger + 0x54))->b58 == 0x13 &&
				((MSG*) (zeiger + 0x54))->row_action_flags[i] != 0
			) {
				strcpy(arbeiter_text, g_14abbb0);
				zeilen[i].row_state = 2;
				d2_SetLabelText(zeilen[i].name_label, arbeiter_text);
				GUI(zeilen[i].name_label).width = 0xa0;
				GUI(zeilen[i].name_label).height = 0x28;
			}
			else {
				if (zeilen[i].portrait_element != -1) {
					d2_DestroyElement(zeilen[i].portrait_element);
					zeilen[i].portrait_element = -1;
				}
				if (zeilen[i].relation_gauge != -1) {
					d2_DestroyElement(zeilen[i].relation_gauge);
					zeilen[i].relation_gauge = -1;
				}
				for (j = 0; j < 6; j++) {
					if (zeilen[i].extra_element_ids[j] != -1) {
						d2_DestroyElement(zeilen[i].extra_element_ids[j]);
						zeilen[i].extra_element_ids[j] = -1;
					}
				}
				strcpy(default_text, txt_NoEntityName);
				zeilen[i].row_state = 0;
				d2_SetLabelText(zeilen[i].name_label, default_text);
				GUI(zeilen[i].name_label).width = 0xa0;
				GUI(zeilen[i].name_label).height = 0x28;
				d2_SetLabelText(zeilen[i].value_label, str_empty);
			}
		}

		if (handle_b != -1 && auswahl != -1 && zeilen[auswahl].entity_record == 0) {
			auswahl = -1;
			handle_c = -1;
			handle_b = -1;
			handle_d = -1;
			for (i = 0; i < 3; i++) {
				d2_SetForm(fenster[0x8a + i], 2);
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
					auswahl = i;
					handle_c = -1;
					handle_b = -1;
					handle_d = -1;
					if (zeilen[i].entity_record == 0) {
						zeiger = (char*) &ENTITY(*(unsigned short*) (gebaeude + 0x27));
						lohn = (int) gm_GetHireWage((unsigned char*) zeiger, gebaeude[0], -1, 1);
						d2_SetForm(zeilen[i].window_id, 2);
						handle_c =
							d2_GetWindowListItem(zeilen[i].window_id, 2, io_AppendText((char*) 0x1a22, lohn, 0x220));
					}
					else if (zeilen[i].row_state == 1) {
						d2_SetForm(zeilen[i].window_id, 2);
						io_AppendText(str_dollar_C);
						handle_b = d2_GetWindowListItem(
							zeilen[i].window_id,
							2,
							io_AppendText((char*) 0x1a21, *(unsigned short*) zeilen[i].entity_record)
						);
						if (zeilen[i].entity_record[0x165] == typ[0x230]) {
							handle_d = d2_GetWindowListItem(
								zeilen[i].window_id,
								2,
								io_AppendText((char*) 0x1a25, *(unsigned short*) zeilen[i].entity_record)
							);
						}
					}
				}
			}
			if (d2_CurrentElementId == handle_c && auswahl != -1) {
				zeiger = he_StartHandlungSearch(2, 0, 6, 3, *(int*) (gebaeude + 1));
				if (zeiger != 0) {
					((int*) (zeiger + 0xb0))[auswahl] = 1;
				}
				else {
					memset(&nachricht, 0, sizeof(nachricht));
					nachricht.type = 6;
					nachricht.owner_entity_id = ENTITY(gm_LocalPlayerSlot).entity_id;
					nachricht.building_entity_id = *(int*) (gebaeude + 1);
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
					nachricht.b59 = 0;
					nachricht.b58 = 0x13;
					cm_SendCopyEntityData(&nachricht);
				}
				auswahl = -1;
				for (i = 0; i < 3; i++) {
					d2_SetForm(fenster[0x8a + i], 2);
					io_AppendText(str_dollar_C);
				}
			}
			else if (d2_CurrentElementId == handle_b && auswahl != -1) {
				if (d2_ShowModalMessageBox(txt_FireWorkerConfirmMsg, 1) != 0) {
					for (i = 0; i < 3; i++) {
						d2_SetForm(fenster[0x8a + i], 2);
						io_AppendText(str_dollar_C);
					}
					memset(&nachricht, 0, sizeof(nachricht));
					nachricht.type = 0x31;
					nachricht.owner_entity_id = ENTITY(gm_LocalPlayerSlot).entity_id;
					nachricht.building_entity_id = *(int*) (gebaeude + 1);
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
				if (*(int*) (zeilen[auswahl].entity_record + 0x174) < 4) {
					io_FormatTextBuffer(text_buf, 0x1a27, 4);
					d2_ShowModalMessageBox(text_buf, 0);
				}
				else {
					memset(&nachricht, 0, sizeof(nachricht));
					nachricht.type = 0x32;
					nachricht.owner_entity_id = ENTITY(gm_LocalPlayerSlot).entity_id;
					nachricht.building_entity_id = *(int*) (gebaeude + 1);
					nachricht.f28 = gm_GameTime;
					nachricht.f2c = gm_GameTimeHour;
					nachricht.f30 = gm_GameTimeSliceDword;
					nachricht.w34 = gm_GameTimeTailWord;
					nachricht.b36 = 2;
					*(int*) &nachricht.b58 = *(int*) (zeilen[auswahl].entity_record + 4);
					cm_SendCopyEntityData(&nachricht);
					auswahl = -1;
				}
			}
		}
	}

	if (radio_gruppe != -1) {
		d2_ClearRadioGroup(radio_gruppe);
	}
	d3_CloseBookPagerDialog(fenster);
	d3_EndCameraAndUiMode();
}
