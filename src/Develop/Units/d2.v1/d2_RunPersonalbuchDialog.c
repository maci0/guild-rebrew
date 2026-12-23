#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
extern char str_Buch[5];
extern char str_Buch_Personalbuch_2[20];
extern char str_Buch_Personalbuch_3[20];
extern char str_Buch_Personalbuch_4[20];
extern char str_Buch_Soeldnerbuch_1[20];
/*
 * Personnel book window builder.
 *
 * Creates the book window, builds the four header labels, up to twelve
 * worker-slot zeilen (0x5c-byte gauge records) laid out four per page over
 * three pages, refreshes the row controls for the open record, then runs the
 * shared message loop. Every selection sends the packet-builder operations for
 * the clicked slot. Closes the window and hands the tail to d3_EndCameraAndUiMode.
 *
 * Bar scale uses the compiler-literal doubles 0x666088 (128.0), 0x662c38
 * (100.0) and 0x665388 (1.0/255.0) through named externs: the pointer-cast
 * dereference forces an 8-byte aligned EBP frame and breaks the prologue.
 * Frame and local offsets match native (0x1368); the object is over native
 * because one scalar native keeps on the stack stays in a register here, and
 * paket[0xfc] absorbs that. Evidence: .scratch/row5b88b0/.
 */

typedef struct {
	int row_x;
	int row_y;
	unsigned char* entity_record;
	int selection_element;
	int relation_gauge;
	int name_label;
	int value_label;
	int portrait_element;
	unsigned char row_state;
	char pad21[0x28 - 0x21];
	int extra_element_ids[6];
	int b[6];
	int window_id;
} Row;
/* SIZE 0x5c */

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
typedef struct {
	char pad0[0x14];
	short w;
	short h;
	char pad18[0x3c - 0x18];
	int f4c;
	char pad40[0x4c - 0x40];
	int f5c;
	char pad50[0x5c - 0x50];
	int f6c;
	char pad60[0x2ec - 0x60];
} Ctl;
/* SIZE 0x2ec */
#define WINDOW_WIDTH(window) (((GOLD_GUI_WINDOW*) (window))->width)
#define WINDOW_HEIGHT(window) (((GOLD_GUI_WINDOW*) (window))->height)
#define CURRENT_WINDOW_WIDTH (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->width)
#else
typedef struct {
	char pad0[0x18];
	int w;
	int h;
	char pad20[0x4c - 0x20];
	int f4c;
	char pad50[0x5c - 0x50];
	int f5c;
	char pad60[0x6c - 0x60];
	int f6c;
	char pad70[0x2f4 - 0x70];
} Ctl;
/* SIZE 0x2f4 */
extern char d2_Windows[];
#define WINDOW_WIDTH(window) ((window)[3])
#define WINDOW_HEIGHT(window) ((window)[4])
#define CURRENT_WINDOW_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#endif

#define GUI(i) (((Ctl*) d2_Controls)[i])

void* d2_OpenJournalBook(unsigned int, int, char, ...);
void d2_UpdatePagedPanel(char*);
void d2_HandleBookPageButton(char*);
int gm_FormatEntityTitleAndName(int, int, int, char*);
char* gm_FindBuildingOwner(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_CreateGauge(int, int, Row*);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);
void d2_TurnBookPagesForward(char*);
void d2_TurnBookPagesBack(char*);
int gm_ConvertUnitsToAmount(int, int);
int gm_CheckEntityStock(void*, int, int);
void cm_RequestMoveCredits(int, int, char, int);
void cm_RequestCopyEntityData(int, int, int, int);
float gm_GetHireWage(unsigned char*, int, int, int);
int d2_ShowModalMessageBox(char*, int);
int gm_CollectBuildingObjectSlots(unsigned char*, int*);
void* he_StartHandlungSearch(int, ...);
void* he_fn_Handlung(void);
int gm_GetEntityRelation(int, int);
void d2_SetLabelText(int, const char*);
extern double dbl_128_0;
extern double dbl_0_00392156862745098;
int d2_AddElementToWindow(D2_COORD, D2_COORD, int, int);
void d3_CloseBookPagerDialog(char*);
void io_FormatTextBuffer(char*, char*, ...);
int gm_CheckEntityType(int);
int d2_CreateRadioGroup(int, ...);

extern char str_pay_worker[];
extern char str_7A[];
extern char str_s_i[];
extern char str_6A[];
extern char str_empty[];
extern char* d2_CurrentWindow;
extern int gm_GameTime;
extern unsigned char gm_EntityOccupationCode[];
extern char* txt_FireWorkerConfirmMsg;
#define PERSONAL_CALLBACK ((int) d2_RunPersonalbuchDialog)
#if defined(REBREW_GOLDDETL)
#define ADDR_14ABBB0 ((int) txt_TextEntries + 0x6890)
#define ADDR_14ABBD4 ((int) txt_TextEntries + 0x68b4)
#else
#define ADDR_14ABBB0 ((int) txt_TextEntries + 0x6890)
#define ADDR_14ABBD4 ((int) txt_TextEntries + 0x68b4)
#endif
/* ADDRESS: GOLDTL 0x005b88b0 */
/* ADDRESS: GOLD 0x005ad2a0 */
/* ADDRESS: GOLDDE 0x005ad150 */
/* ADDRESS: GOLDDETL 0x0059b0b0 */
void d2_RunPersonalbuchDialog(char* gebaeude, char* fenster_kontext)
{
	int anzahl;
	int seite;
	int* iterator;
	char* fenster;
	int handle_a;
	int auswahl;
	int steuerwert;
	int steuerwert_2;
	int steuerwert_3;
	int drittel;
	int handle_b;
	int handle_c;
	unsigned char* entity_zeiger;
	int slot_zahl;
	int handle_d;
	int handle_e;
	int handle_f;
	Row zeile_vorlage;
	char paket[0xfc];
	Row zeilen[12];
	char name_text[0x60];
	char zahl_text[0x80];
	char arbeiter_text[0x80];
	char default_text[0x80];
	int slot_liste[0x2e];
	char zahl_a[0x70];
	char zahl_b[0x30];
	char text_a[0x200];
	char text_b[0x400];
	Row alte_zeilen[12];
	int i;
	int ergebnis;
	char* zeiger;
	Row* zeile;
	/* File scope changes the German instruction order. */
	int d2_AddWindowValueGauge(
		int x,
		int y,
		int barLength,
		int value,
		int maxValue,
		int resourceId,
		int flags,
		int fenster
	);

	slot_zahl = 0;
	entity_zeiger = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) gebaeude];
	anzahl = 0;
	handle_a = -1;
	auswahl = -1;
	handle_b = -1;
	handle_f = -1;
	handle_d = -1;

	fenster = d2_OpenJournalBook(
		(unsigned int) fenster_kontext,
		(int) str_Buch,
		4,
		(int) str_Buch_Soeldnerbuch_1,
		(int) str_Buch_Personalbuch_2,
		(int) str_Buch_Personalbuch_3,
		(int) str_Buch_Personalbuch_4
	);
	d2_UpdatePagedPanel(fenster);
	gm_FormatEntityTitleAndName(*(unsigned short*) (gebaeude + 0x27), 1, 2, zahl_a);
	gm_FormatEntityTitleAndName(*(unsigned short*) (gebaeude + 0x25), 1, 2, zahl_b);
	zeiger = gm_FindBuildingOwner((int) gebaeude);
	if (zeiger == 0) {
		strcpy(name_text, *(char**) ((int) &txt_NoEntityName));
	}
	else {
		gm_FormatEntityTitleAndName(*(unsigned short*) zeiger, 1, 1, name_text);
	}

	d2_SetForm(*(int*) (fenster + 0x228), 3);
	io_AppendText((char*) ((int) str_7A));
	io_AppendText((char*) ((int) str_6A));
	handle_e = d2_GetWindowListItem(*(int*) (fenster + 0x228), 3, io_AppendText((char*) 0x413e));
	d2_SetForm(*(int*) (fenster + 0x228), 3);
	for (i = 0; i < 4;) {
		d2_SetForm(*(int*) (fenster + 0x228 + i * 4), 1);
		io_AppendText((char*) 0x413d);
		if (i == 0) {
			d2_SetForm(*(int*) (fenster + 0x228), 5);
		}
		else {
			d2_SetForm(*(int*) (fenster + 0x228 + i * 4), 4);
		}
		io_AppendText((char*) ((int) str_s_i), (char*) 0x4143, ++i);
	}
	d2_SetForm(*(int*) (fenster + 0x230), 3);

	anzahl = *(int*) ((int) &d2_CurrentWindowId);
	iterator = (int*) ((char*) d2_Windows + anzahl * D2_WINDOW_SIZE);
	steuerwert_3 = WINDOW_WIDTH(iterator) / 2;
	steuerwert_2 = WINDOW_HEIGHT(iterator) / 2;

	for (i = 0; i < 12; i++) {
		zeilen[i].entity_record = 0;
		zeilen[i].selection_element = -1;
	}

	i = 0;
	anzahl = 0;
	seite = 1;
	iterator = (int*) (fenster + 0x22c);
	while (1) {
		if (i >= (((BUILDING_PROTOTYPE*) entity_zeiger)->capacity_232 +
				  ((BUILDING_PROTOTYPE*) entity_zeiger)->capacity_231)) {
			break;
		}
		steuerwert = anzahl / 2;
		if (steuerwert >= 2) {
			anzahl = 0;
			steuerwert = 0;
			seite++;
			iterator++;
			if (seite > 3) {
				break;
			}
		}
		d2_SetForm(*iterator, 3);
		zeilen[i].window_id = *iterator;
		zeilen[i].row_x = anzahl % 2 * steuerwert_3 + 0x10;
		steuerwert = steuerwert * steuerwert_2 + 0x11;
		zeilen[i].row_y = steuerwert;
		auswahl = zeilen[i].row_x + 0x18;
		zeilen[i].selection_element =
			d2_AddElementToWindow(auswahl, steuerwert, 0x5db, *(int*) ((int) &d2_CurrentWindowId));
		if (i == 0) {
			handle_b = d2_CreateRadioGroup(1, zeilen[i].selection_element);
		}
		else {
			d2_AddToRadioGroup(handle_b, zeilen[i].selection_element);
		}
		zeilen[i].name_label = d2_ShowTxt(
			auswahl - 0x36,
			steuerwert - 0x11,
			*(char**) ((int) &txt_NoEntityName),
			*(int*) ((int) &d2_CurrentWindowId)
		);
		GUI(zeilen[i].selection_element).f5c = 1;
		GUI(zeilen[i].name_label).w = 0xa0;
		GUI(zeilen[i].name_label).f6c = 1;
		zeilen[i].value_label = d2_ShowTxt(
			auswahl - 0x36,
			steuerwert + 0x44,
			(char*) ((int) str_empty),
			*(int*) ((int) &d2_CurrentWindowId)
		);
		zeilen[i].entity_record = 0;
		GUI(zeilen[i].value_label).w = 0xa0;
		GUI(zeilen[i].value_label).f6c = 1;
		zeilen[i].portrait_element = -1;
		zeilen[i].relation_gauge = -1;
		for (steuerwert = 0; steuerwert < 6; steuerwert++) {
			zeilen[i].extra_element_ids[steuerwert] = -1;
		}
		anzahl++;
		i++;
		if (i < 12) {
			continue;
		}
		break;
	}

	steuerwert_2 = i;
	d2_SetForm(*(int*) (fenster + 0x228), 3);
	d2_CreateGauge(CURRENT_WINDOW_WIDTH / 2 - 0x18, 0x20, &zeile_vorlage);
	anzahl = d2_ShowTxt(
		zeile_vorlage.row_x,
		zeile_vorlage.row_y - 0x20,
		*(char**) ADDR_14ABBD4,
		*(int*) ((int) &d2_CurrentWindowId)
	);
	GUI(anzahl).f6c = 1;
	GUI(anzahl).w = 0x64;
	d2_InitWorkerOverlaySlots(fenster, gebaeude);
	d2_SetOverlayAnimation(0, 0);

	while (main_RunFrameLoop((void*) PERSONAL_CALLBACK, 0x677c7)) {
		if (*(int*) ((int) &io_RightButtonReleased)) {
			*(int*) ((int) &d2_DialogCloseRequested) = 1;
		}
		d2_UpdatePagedPanel(fenster);
		d2_HandleBookPageButton(fenster);
		d2_UpdateWorkerOverlaySlots((int) fenster, (int) gebaeude);
		if (*(unsigned char*) ((int) &io_LastKeyScancode) == 0xcd) {
			d2_TurnBookPagesForward(fenster);
		}
		if (*(unsigned char*) ((int) &io_LastKeyScancode) == 0xcb) {
			d2_TurnBookPagesBack(fenster);
		}
		if (fenster[0x270]) {
			goto packet2;
		}
		if (*(int*) ((int) &d2_DialogButtonAction) != -1 && *(int*) ((int) &d2_CurrentElementId) == handle_e &&
			slot_zahl != 0 && (ergebnis = d2_RunBonusAmountDialog()) != 0) {
			steuerwert = ergebnis / slot_zahl;
			drittel = steuerwert / 3;
			seite = *(unsigned char*) ((int) &gm_ActiveTownIndex);
			steuerwert_3 = gm_ConvertUnitsToAmount(ergebnis, seite);
			if (gm_CheckEntityStock(
					(void*) (((int) gm_EntitySlotTable) + *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
					steuerwert_3,
					*(unsigned char*) ((int) &gm_ActiveTownIndex)
				)) {
				zeile = zeilen;
				i = steuerwert_2;
				if (steuerwert_2 > 0) {
					do {
						if (zeile->entity_record != 0) {
							cm_SendLogAction(((int) str_pay_worker));
							steuerwert_3 =
								gm_ConvertUnitsToAmount(steuerwert, *(unsigned char*) ((int) &gm_ActiveTownIndex));
							cm_RequestMoveCredits(
								*(int*) (zeile->entity_record + 4),
								-1,
								*(unsigned char*) ((int) &gm_ActiveTownIndex),
								steuerwert_3
							);
							cm_RequestCopyEntityData(
								*(int*) (((int) gm_EntityIdField) +
										 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
								*(int*) (zeile->entity_record + 4),
								drittel,
								0
							);
							cm_SendTraceEnd(((int) str_pay_worker));
						}
						zeile++;
					} while (--i);
				}
				cm_RequestMoveCredits(
					-1,
					*(int*) (((int) gm_EntityIdField) + *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
					*(unsigned char*) ((int) &gm_ActiveTownIndex),
					gm_ConvertUnitsToAmount(ergebnis, *(unsigned char*) ((int) &gm_ActiveTownIndex))
				);
			}
		}
		zeiger = gm_FindBuildingOwner((int) gebaeude);
		if (zeiger != 0 && *(unsigned short*) zeiger != *(unsigned short*) ((int) &gm_LocalPlayerSlot) &&
			zeiger[8] != 0) {
			if (zeile_vorlage.portrait_element == -1) {
				zeile_vorlage.entity_record = (unsigned char*) zeiger;
				d2_UpdateGauge((int) zeiger, (int) &zeile_vorlage, 0);
			}
			goto owner_done;
		}
		if (zeiger == 0 || zeiger[8] == 0) {
			if (zeile_vorlage.portrait_element != -1) {
				zeile_vorlage.entity_record = 0;
				d2_ClearGauge((int*) &zeile_vorlage);
				handle_a = -1;
			}
		}
	owner_done:
		if (*(int*) ((int) &d2_DialogButtonAction) != -1 &&
			*(int*) ((int) &d2_CurrentElementId) == zeile_vorlage.selection_element &&
			zeile_vorlage.selection_element != -1) {
			iterator = (int*) (fenster + 0x228);
			for (i = 3; i; i--) {
				d2_SetForm(*iterator, 2);
				io_AppendText((char*) ((int) str_dollar_C));
				iterator++;
			}
			auswahl = anzahl;
			handle_a = -1;
			if (zeile_vorlage.entity_record == 0 && zeile_vorlage.row_state != 2) {
				steuerwert = (int) gm_GetHireWage(
					(unsigned char*) (((int) gm_EntitySlotTable) + *(unsigned short*) (gebaeude + 0x27) * 0x21c),
					*(unsigned char*) gebaeude,
					(int) zeile_vorlage.entity_record,
					-1
				);
				d2_SetForm(zeile_vorlage.window_id, 2);
				handle_d = d2_GetWindowListItem(
					zeile_vorlage.window_id,
					2,
					io_AppendText(
						(char*) 0x1a22,
						steuerwert,
						(((BUILDING_PROTOTYPE*) entity_zeiger)->worker_kind[0]) + 0x130
					)
				);
			}
			else if (zeile_vorlage.row_state == 1) {
				d2_SetForm(zeile_vorlage.window_id, 2);
				io_AppendText((char*) ((int) str_dollar_C));
				handle_f = d2_GetWindowListItem(
					zeile_vorlage.window_id,
					2,
					io_AppendText((char*) 0x1a21, *(unsigned short*) zeile_vorlage.entity_record)
				);
			}
		}
		if (*(int*) ((int) &d2_DialogButtonAction) == -1) {
			goto after2;
		}
		if (handle_d != *(int*) ((int) &d2_CurrentElementId) || zeiger != 0) {
			goto packet2;
		}
		zeiger = he_StartHandlungSearch(2, (int) zeiger, 7, 3, *(int*) (gebaeude + 1));
		if (zeiger != 0) {
			do {
				if (zeiger[0xac] == 0) {
					goto packet2;
				}
				zeiger = he_fn_Handlung();
			} while (zeiger != 0);
		}
		memset(paket, 0, 0xf8);
		((HE_MESSAGE_HEADER*) paket)->f_c.s32 = *(int*) (gebaeude + 1);
		((HE_MESSAGE_HEADER*) paket)->f_4.u8 = 7;
		((HE_MESSAGE_HEADER*) paket)->f_36.u8 = 1;
		((HE_MESSAGE_HEADER*) paket)->game_time_slice = *(int*) ((int) &gm_GameTimeSliceDword);
		*(int*) (paket + 0x5c) = 1;
		((HE_MESSAGE_HEADER*) paket)->f_8.s32 =
			*(int*) (((int) gm_EntityIdField) + *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c);
		((HE_MESSAGE_HEADER*) paket)->game_time = *(int*) ((int) &gm_GameTime);
		((HE_MESSAGE_HEADER*) paket)->game_time_hour.s32 = *(int*) ((int) &gm_GameTimeHour);
		((HE_MESSAGE_HEADER*) paket)->game_time_tail.u16 = *(unsigned short*) ((int) &gm_GameTimeTailWord);
		if (gm_CheckEntityType((int) gebaeude)) {
			*(int*) (paket + 0x5c) = -1;
		}
		else {
			*(int*) (paket + 0x5c) = *(int*) (*(int*) ((int) &sv_SelectedBuilding) + 2);
		}
		*(unsigned char*) (paket + 0x58) = 0;
		cm_SendCopyEntityData(paket);
		io_FormatTextBuffer(text_a, (char*) 0x1939, (((BUILDING_PROTOTYPE*) entity_zeiger)->worker_kind[0]) + 0x130);
		d2_ShowModalMessageBox(text_a, 0);

	packet2:
		if (*(int*) ((int) &d2_DialogButtonAction) == -1) {
			goto after2;
		}
		if (*(int*) ((int) &d2_CurrentElementId) != handle_f) {
			goto after2;
		}
		if (zeile_vorlage.entity_record == 0) {
			goto after2;
		}
		if (d2_ShowModalMessageBox(*(char**) ((int) &txt_FireWorkerConfirmMsg), 1) == 0) {
			goto after2;
		}
		for (i = 0; i < 3; i++) {
			d2_SetForm(*(int*) (fenster + 0x228 + i * 4), 2);
			io_AppendText((char*) ((int) str_dollar_C));
		}
		memset(paket, 0, 0xf8);
		((HE_MESSAGE_HEADER*) paket)->f_4.u8 = 0x31;
		((HE_MESSAGE_HEADER*) paket)->f_36.u8 = 1;
		((HE_MESSAGE_HEADER*) paket)->f_c.s32 = *(int*) (gebaeude + 1);
		((HE_MESSAGE_HEADER*) paket)->f_8.s32 =
			*(int*) (((int) gm_EntityIdField) + *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c);
		((HE_MESSAGE_HEADER*) paket)->game_time = *(int*) ((int) &gm_GameTime);
		((HE_MESSAGE_HEADER*) paket)->game_time_hour.s32 = *(int*) ((int) &gm_GameTimeHour);
		((HE_MESSAGE_HEADER*) paket)->game_time_tail.u16 = *(unsigned short*) ((int) &gm_GameTimeTailWord);
		((HE_MESSAGE_HEADER*) paket)->game_time_slice = *(int*) ((int) &gm_GameTimeSliceDword);
		*(int*) (paket + 0x5c) = *(int*) (zeile_vorlage.entity_record + 4);
		cm_SendCopyEntityData(paket);
		for (i = 0; i < 3; i++) {
			d2_SetForm(*(int*) (fenster + 0x228 + i * 4), 2);
			io_AppendText((char*) ((int) str_dollar_C));
		}
		handle_f = -1;
		handle_a = -1;
		auswahl = -1;

	after2:
		for (i = 0; i < 0x114; i++) {
			((int*) alte_zeilen)[i] = ((int*) zeilen)[i];
		}
		for (i = 0; i < steuerwert_2; i++) {
			zeilen[i].entity_record = 0;
		}
		slot_zahl = gm_CollectBuildingObjectSlots((unsigned char*) gebaeude, slot_liste);
		for (i = 0; i < 12; i++) {
			if (slot_liste[0xd + i] == 0xffff) {
				continue;
			}
			zeile = (Row*) (((int) gm_EntitySlotTable) + slot_liste[0xd + i] * 0x21c);
			if (*(char*) ((int) gm_EntityOccupationCode + slot_liste[0xd + i] * 0x21c) != 0) {
				continue;
			}
			for (steuerwert = 0; steuerwert < steuerwert_2; steuerwert++) {
				if (zeilen[steuerwert].entity_record == (unsigned char*) zeile) {
					break;
				}
			}
			if (steuerwert < steuerwert_2) {
				continue;
			}
			for (steuerwert = 0; steuerwert < steuerwert_2; steuerwert++) {
				if (zeilen[steuerwert].entity_record == 0) {
					zeilen[steuerwert].entity_record = (unsigned char*) zeile;
					break;
				}
			}
		}
		for (i = 0; i < steuerwert_2; i++) {
			if (zeilen[i].entity_record == alte_zeilen[i].entity_record) {
				continue;
			}
			if (zeilen[i].portrait_element != -1) {
				d2_DestroyElement(zeilen[i].portrait_element);
				zeilen[i].portrait_element = -1;
			}
			if (zeilen[i].relation_gauge != -1) {
				d2_DestroyElement(zeilen[i].relation_gauge);
				zeilen[i].relation_gauge = -1;
			}
			for (steuerwert = 0; steuerwert < 6; steuerwert++) {
				if (zeilen[i].extra_element_ids[steuerwert] != -1) {
					d2_DestroyElement(zeilen[i].extra_element_ids[steuerwert]);
					zeilen[i].extra_element_ids[steuerwert] = -1;
				}
			}
		}
		zeiger = he_StartHandlungSearch(2, 0, 6, 3, *(int*) (gebaeude + 1));
		iterator = (int*) (zeiger + 0xb0);
		handle_c = steuerwert_2;
		i = 0;
		if (steuerwert_2 > 0) {
			zeile = zeilen;
			do {
				if (zeile->entity_record != 0) {
					if (zeile->portrait_element == -1) {
						d2_SetForm(zeile->window_id, 3);
						zeile->portrait_element = d2_AddElementToWindow(
							zeile->row_x + 0x1a,
							zeile->row_y,
							*(int*) (zeile->entity_record + 0x18c),
							*(int*) ((int) &d2_CurrentWindowId)
						);
						gm_FormatEntityTitleAndName(*(unsigned short*) zeile->entity_record, 1, 1, zahl_text);
						d2_SetLabelText(zeile->name_label, zahl_text);
						GUI(zeile->name_label).f6c = 1;
						GUI(zeile->name_label).w = 0xa0;
						zeile->relation_gauge = d2_AddWindowValueGauge(
							zeile->row_x + 0xc,
							zeile->row_y + 0x32,
							0x40,
							0,
							0x64,
							0x75,
							0x42,
							*(int*) ((int) &d2_CurrentWindowId)
						);
						zeile->row_state = 1;
						GUI(zeile->relation_gauge).f4c = 1;
					}
					if (zeile->relation_gauge != -1) {
						steuerwert = gm_GetEntityRelation(
							*(unsigned short*) ((int) &gm_LocalPlayerSlot),
							*(unsigned short*) zeile->entity_record
						);
						d2_SetElementValue(
							zeile->relation_gauge,
							0,
							0x64,
							(int) ((steuerwert + dbl_128_0) * dbl_100_0 * dbl_0_00392156862745098)
						);
					}
				}
				else if (zeiger != 0 && zeiger[0xac] == 0x13 && *iterator != 0) {
					strcpy(arbeiter_text, *(char**) ADDR_14ABBB0);
					zeile->row_state = 2;
					d2_SetLabelText(zeile->name_label, arbeiter_text);
					GUI(zeile->name_label).w = 0xa0;
					GUI(zeile->name_label).h = 0x28;
				}
				else {
					if (zeile->portrait_element != -1) {
						d2_DestroyElement(zeile->portrait_element);
						zeile->portrait_element = -1;
					}
					if (zeile->relation_gauge != -1) {
						d2_DestroyElement(zeile->relation_gauge);
						zeile->relation_gauge = -1;
					}
					for (steuerwert = 0; steuerwert < 6; steuerwert++) {
						if (zeile->extra_element_ids[steuerwert] != -1) {
							d2_DestroyElement(zeile->extra_element_ids[steuerwert]);
							zeile->extra_element_ids[steuerwert] = -1;
						}
					}
					strcpy(default_text, *(char**) ((int) &txt_NoEntityName));
					zeile->row_state = 0;
					d2_SetLabelText(zeile->name_label, default_text);
					GUI(zeile->name_label).w = 0xa0;
					GUI(zeile->name_label).h = 0x28;
					d2_SetLabelText(zeile->value_label, (char*) ((int) str_empty));
				}
				zeile++;
				iterator++;
			} while (--handle_c);
		}
		if (handle_a != -1 && auswahl != -1 && zeilen[auswahl].entity_record == 0) {
			handle_a = -1;
			auswahl = -1;
			for (i = 0; i < 3; i++) {
				d2_SetForm(*(int*) (fenster + 0x228 + i * 4), 2);
				io_AppendText((char*) ((int) str_dollar_C));
			}
		}
		if (*(int*) ((int) &d2_DialogButtonAction) != -1) {
			for (i = 0; i < 12; i++) {
				if (zeilen[i].selection_element != *(int*) ((int) &d2_CurrentElementId)) {
					continue;
				}
				for (steuerwert = 0; steuerwert < 3; steuerwert++) {
					d2_SetForm(*(int*) (fenster + 0x228 + steuerwert * 4), 2);
					io_AppendText((char*) ((int) str_dollar_C));
				}
				handle_a = -1;
				auswahl = i;
				if (zeilen[i].entity_record != 0 && zeilen[i].row_state == 1) {
					d2_SetForm(zeilen[i].window_id, 2);
					io_AppendText((char*) ((int) str_dollar_C));
					handle_a = d2_GetWindowListItem(
						zeilen[i].window_id,
						2,
						io_AppendText((char*) 0x413f, *(unsigned short*) zeilen[i].entity_record)
					);
				}
			}
			if (*(int*) ((int) &d2_CurrentElementId) == handle_a && auswahl != -1) {
				io_FormatTextBuffer(text_b, (char*) 0x4140, *(unsigned short*) zeilen[auswahl].entity_record);
				if (d2_ShowModalMessageBox(text_b, 1) != 0) {
					for (i = 0; i < 3; i++) {
						d2_SetForm(*(int*) (fenster + 0x228 + i * 4), 2);
						io_AppendText((char*) ((int) str_dollar_C));
					}
					gm_ApplyEntityHealthDelta(*(unsigned short*) zeilen[auswahl].entity_record, -1000);
					auswahl = -1;
				}
			}
		}
	}

	if (handle_b != -1) {
		d2_ClearRadioGroup(handle_b);
	}
	d3_CloseBookPagerDialog(fenster);
	d3_EndCameraAndUiMode();
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Generated by the text lead pass. */
#pragma data_seg(".text")
