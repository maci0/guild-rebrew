#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern char str_7A[4];
extern char str_6A[4];
extern char str_s_i[6];
extern char str_empty[];
extern unsigned short gm_LocalPlayerSlot;

/*
 * Personnel book window controller.  Native extent 0x005b7880..0x005b8752
 * (3794 bytes), chkstk frame 0x110c, no frame pointer, saved registers
 * ebx/ebp/esi/edi.  Native order:
 *
 * 1. Building record and book window (d2_OpenJournalBook /
 * d2_UpdatePagedPanel), id buffers through gm_FormatEntityTitleAndName, header
 * labels and the four slot buttons.
 * 2. Twelve 0x5c-byte row records laid out over three pages, four zeilen per
 *    page; each row carries a radio button (d2_CreateRadioGroup /
 * d2_AddToRadioGroup), a d2 icon, a label and a value control.
 * 3. Dialog loop: broadcast gating, per-row packet builds (types 6, 0x31,
 *    0x32), row refresh from the entity table at 0x7f4ca0 (0x21c-byte
 *    entities), the alte_zeilen-area diff and the label/value repaint.
 *
 * The frame is one aggregate at chkstk offset 0.  Frame layout (native esp
 * offsets; four saved registers sit below it):
 *   0x000 15 scalar slot_liste
 *   0x03c message packet, 0xf8 bytes (f28/f2c/f30/w34, flag at +0x36,
 *         handle at +0x58, per-row flags at +0x5c, trailing value at +0x8c)
 *   0x134 twelve row records, 0x5c each
 *   0x584 0x60 name buffer
 *   0x5e4 0x80 worker buffer
 *   0x664 0x80 default buffer
 *   0x6e4 0x80 number buffer
 *   0x764 slot table, 0x26 ints
 *   0x7fc 0x60 number buffer
 *   0x85c 0x60 number buffer
 *   0x8bc 0x400 text_buf buffer
 *   0xcbc second twelve-row block
 */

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
/* SIZE 0xf8 */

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
/* SIZE 0x5c */

typedef struct {
	char pad0[0x18];
	int w; /* +0x18 */
	int h; /* +0x1c */
	char pad20[0x4c - 0x20];
	int f4c; /* +0x4c */
	char pad50[0x5c - 0x50];
	int f5c; /* +0x5c */
	char pad60[0x6c - 0x60];
	int f6c; /* +0x6c */
	char pad70[0x2f4 - 0x70];
} Ctl;
/* SIZE 0x2f4 */

typedef struct {
	int* iterator;
	int seite;
	int anzahl;
	int handle_a;
	char* fenster;
	int steuerwert;
	int handle_b;
	int handle_c;
	int steuerwert_3;
	int handle_d;
	unsigned char* typ_datensatz;
	int radio_gruppe;
	int slot_zahl;
	int steuerwert_2;
	int handle_e;
	MSG nachricht;
	Row zeilen[12];
	char name_text[0x60];
	char arbeiter_text[0x80];
	char default_text[0x80];
	char zahl_text[0x80];
	int slot_liste[0x26];
	char zahl_b[0x60];
	char zahl_a[0x60];
	char text_buf[0x400];
	Row alte_zeilen[12];
} FRAME;
/* SIZE 0x110c */

#define GUI(i) (((D2_CONTROL_TL*) d2_Controls)[i])

extern int lpGebaeudePROT;
extern unsigned char gm_ActiveTownIndex;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
void* d2_OpenJournalBook(unsigned int, int, int, ...);
void d2_UpdatePagedPanel(char*);
void d2_HandleBookPageButton(char*);
int gm_FormatEntityTitleAndName(int, int, int, char*);
char* gm_FindBuildingOwner(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);
void d2_TurnBookPagesForward(char*);
void d2_TurnBookPagesBack(char*);
int gm_ConvertUnitsToAmount(int, int);
int gm_CheckEntityStock(void*, int, int);
void cm_SendLogAction(int);
void cm_RequestMoveCredits(int, int, int, int);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_SendTraceEnd(int);
void cm_SendCopyEntityData(void*);
void d2_DestroyElement(int);
int gm_CollectBuildingObjectSlots(unsigned char*, int*);
int d2_AddElementToWindow(int, int, int, int);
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
int d2_SetLabelText(int, char*);
int d2_ShowTxt(int, int, char*, int);
int he_StartHandlungSearch(int, int, int, int, int);
float gm_GetHireWage(unsigned char*, int, int, int);
int d2_ShowModalMessageBox(char*, int);
int io_FormatTextBuffer(char*, char*, ...);
int gm_GetEntityRelation(int, int);
int d2_CreateRadioGroup(int, int);
void d3_CloseBookPagerDialog(char*);
int gm_CheckEntityType(char*);
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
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
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x59a080: paired native  \
                                operands (D18) */
#define ADDR_1015F4C ((int) d2_Windows + 0xc)
#define ADDR_1015F50 ((int) d2_Windows + 0x10) /* window-table delta 0x5aba0, as 0x1015f4c */
#define ADDR_14ABBB0 ((int) txt_TextEntries + 0x6890)
#define ADDR_14ABBF8 ((int) txt_TextEntries + 0x68d8)
#define ADDR_14ABC28 0x1450b88
#else
#define ADDR_1015F4C ((int) d2_Windows + 0xc)
#define ADDR_1015F50 ((int) d2_Windows + 0x10)
#define ADDR_14ABBB0 ((int) txt_TextEntries + 0x6890)
#define ADDR_14ABBF8 ((int) txt_TextEntries + 0x68d8)
#define ADDR_14ABC28 0x14abc28
#endif
/* ADDRESS: GOLDTL 0x005b7880 */
/* ADDRESS: GOLDDETL 0x0059a080 */
void d2_RunSoeldnerbuchDialog(unsigned char* gebaeude, int gebaeude_id)
{
	FRAME f;
	char* zeiger;
	Row* zeile;
	int i = 0;
	int anzahl_n;
	int zeile_y;
	int pro_zeile;
	int entity_id;
	char* fenster_zeiger;
	double prozent;

	f.handle_c = -1;
	f.handle_b = -1;
	f.handle_d = -1;
	f.handle_a = -1;
	f.slot_zahl = 0;
	f.radio_gruppe = -1;
	f.typ_datensatz = (unsigned char*) ((int) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[gebaeude[0]]);
	f.fenster = d2_OpenJournalBook(
		gebaeude_id,
		(int) str_Buch,
		4,
		(int) str_Buch_Soeldnerbuch_1,
		(int) str_Buch_Personalbuch_2,
		(int) str_Buch_Personalbuch_3,
		(int) str_Buch_Personalbuch_4
	);
	fenster_zeiger = f.fenster;
	d2_UpdatePagedPanel(fenster_zeiger);
	gm_FormatEntityTitleAndName(*(unsigned short*) (gebaeude + 0x27), 1, 2, f.zahl_a);
	gm_FormatEntityTitleAndName(*(unsigned short*) (gebaeude + 0x25), 1, 2, f.zahl_b);
	zeiger = gm_FindBuildingOwner((int) gebaeude);
	if (zeiger == 0) {
		char* src;
		int k;
		src = *(char**) ADDR_14ABC28;
		for (k = 0;; k++) {
			f.name_text[k] = src[k];
			if (src[k] == 0) {
				break;
			}
		}
	}
	else {
		gm_FormatEntityTitleAndName(*(unsigned short*) zeiger, 1, 1, f.name_text);
	}
	d2_SetForm(*(int*) (fenster_zeiger + 0x228), 3);
	io_AppendText(str_7A);
	io_AppendText(str_6A);
	f.handle_e = d2_GetWindowListItem(*(int*) (fenster_zeiger + 0x228), 3, io_AppendText((char*) 0x1a20));
	d2_SetForm(*(int*) (fenster_zeiger + 0x228), 3);
	for (i = 0; i < 4; i++) {
		d2_SetForm(*(int*) (fenster_zeiger + 0x228 + i * 4), 1);
		io_AppendText((char*) 0x1a1d);
		if (i == 0) {
			d2_SetForm(*(int*) (fenster_zeiger + 0x228), 5);
		}
		else {
			d2_SetForm(*(int*) (fenster_zeiger + 0x228 + i * 4), 4);
		}
		io_AppendText(str_s_i, (char*) 0x1a37, i + 1);
	}
	d2_SetForm(*(int*) (fenster_zeiger + 0x230), 3);

	anzahl_n = *(int*) ((int) &d2_CurrentWindowId) * 0x3cc;
	f.steuerwert_3 = *(int*) (ADDR_1015F4C + anzahl_n) / 2;
	f.steuerwert_2 = *(int*) (ADDR_1015F50 + anzahl_n) / 2;
	for (i = 0; i < 12; i++) {
		f.zeilen[i].entity_record = 0;
		f.zeilen[i].selection_element = -1;
	}

	f.iterator = (int*) (fenster_zeiger + 0x22c);
	f.anzahl = 0;
	i = 0;
	f.seite = 1;
	while (1) {
		if (i >= (f.typ_datensatz[0x232] + f.typ_datensatz[0x231])) {
			break;
		}
		if (f.anzahl / 2 >= 2) {
			f.anzahl = 0;
			f.seite++;
			f.iterator++;
			if (f.seite > 3) {
				break;
			}
		}
		d2_SetForm(*f.iterator, 3);
		f.zeilen[i].window_id = *f.iterator;
		f.steuerwert = f.anzahl % 2 * f.steuerwert_3 + 0x10;
		f.zeilen[i].row_y = f.anzahl / 2 * f.steuerwert_2 + 0x11;
		f.zeilen[i].row_x = f.steuerwert;
		f.steuerwert = f.steuerwert + 0x18;
		f.zeilen[i].selection_element =
			d2_AddElementToWindow(f.steuerwert, f.zeilen[i].row_y, 0x5db, *(int*) ((int) &d2_CurrentWindowId));
		if (i == 0) {
			f.radio_gruppe = d2_CreateRadioGroup(1, f.zeilen[i].selection_element);
		}
		else {
			d2_AddToRadioGroup(f.radio_gruppe, f.zeilen[i].selection_element);
		}
		f.steuerwert -= 0x36;
		f.zeilen[i].name_label = d2_ShowTxt(
			f.steuerwert,
			f.zeilen[i].row_y - 0x11,
			*(char**) ADDR_14ABC28,
			*(int*) ((int) &d2_CurrentWindowId)
		);
		GUI(f.zeilen[i].selection_element).value_05c = 1;
		GUI(f.zeilen[i].name_label).width = 0xa0;
		GUI(f.zeilen[i].name_label).value_06c = 1;
		f.zeilen[i].value_label =
			d2_ShowTxt(f.steuerwert, f.zeilen[i].row_y + 0x44, str_empty, *(int*) ((int) &d2_CurrentWindowId));
		GUI(f.zeilen[i].value_label).value_06c = 1;
		f.zeilen[i].entity_record = 0;
		GUI(f.zeilen[i].value_label).width = 0xa0;
		f.zeilen[i].portrait_element = -1;
		f.zeilen[i].relation_gauge = -1;
		for (anzahl_n = 0; anzahl_n < 6; anzahl_n++) {
			((int*) f.zeilen[i].extra_element_ids)[anzahl_n] = -1;
		}
		i++;
		f.anzahl++;
		if (i >= 12) {
			break;
		}
	}
	f.anzahl = i;

	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop((void*) d2_RunSoeldnerbuchDialog, 0x677c7)) {
		if (*(int*) ((int) &io_RightButtonReleased)) {
			*(int*) ((int) &d2_DialogCloseRequested) = 1;
		}
		d2_UpdatePagedPanel(f.fenster);
		d2_HandleBookPageButton(f.fenster);
		if (*(unsigned char*) ((int) &io_LastKeyScancode) == 0xcd) {
			d2_TurnBookPagesForward(f.fenster);
		}
		if (*(unsigned char*) ((int) &io_LastKeyScancode) == 0xcb) {
			d2_TurnBookPagesBack(f.fenster);
		}
		if (*(f.fenster + 0x270)) {
			goto L7e3d;
		}
		if (*(int*) ((int) &d2_DialogButtonAction) != -1 && f.handle_e == *(int*) ((int) &d2_CurrentElementId) &&
			f.slot_zahl != 0) {
			anzahl_n = d2_PromptSoeldnerAmountDialog();
			if (anzahl_n == 0) {
				goto L7e3d;
			}
			pro_zeile = anzahl_n / f.slot_zahl;
			zeile_y = pro_zeile / 3;
			if (gm_CheckEntityStock(
					(void*) ((int) &(
						(ENTITY_RECORD*) ((int) gm_EntitySlotTable)
					)[*(unsigned short*) ((int) &gm_LocalPlayerSlot)]),
					gm_ConvertUnitsToAmount(anzahl_n, gm_ActiveTownIndex),
					gm_ActiveTownIndex
				)) {
				f.seite = f.anzahl;
				f.iterator = (int*) &f.zeilen[0].entity_record;
				if (f.seite > 0) {
					do {
						zeiger = (char*) *f.iterator;
						if (zeiger != 0) {
							cm_SendLogAction(((int) str_pay_worker));
							cm_RequestMoveCredits(
								*(int*) (zeiger + 4),
								-1,
								gm_ActiveTownIndex,
								gm_ConvertUnitsToAmount(pro_zeile, gm_ActiveTownIndex)
							);
							cm_RequestCopyEntityData(
								*(int*) ((int) &(
											 (ENTITY_RECORD*) ((int) gm_EntitySlotTable)
										 )[*(unsigned short*) (int) &gm_LocalPlayerSlot

							] + 4),
								*(int*) (zeiger + 4),
								zeile_y,
								0
							);
							cm_SendTraceEnd(((int) str_pay_worker));
						}
						f.iterator = (int*) ((char*) f.iterator + 0x5c);
						f.seite--;
					} while (f.seite != 0);
				}
				cm_RequestMoveCredits(
					-1,
					*(int*) ((int) &(
								 (ENTITY_RECORD*) ((int) gm_EntitySlotTable)
							 )[*(unsigned short*) ((int) &gm_LocalPlayerSlot)] +
							 4),
					gm_ActiveTownIndex,
					gm_ConvertUnitsToAmount(anzahl_n, gm_ActiveTownIndex)
				);
			}
		}
	L7e3d:
		anzahl_n = f.anzahl;
		{
			int* dst;
			int* src;
			dst = (int*) f.zeilen;
			src = (int*) f.alte_zeilen;
			for (i = 0x114; i != 0; i--) {
				*src = *dst;
				dst++;
				src++;
			}
		}
		if (anzahl_n > 0) {
			for (i = 0; i < anzahl_n; i++) {
				f.zeilen[i].entity_record = 0;
			}
		}
		f.slot_zahl = gm_CollectBuildingObjectSlots(gebaeude, f.slot_liste);
		for (i = 0; i < 12; i++) {
			entity_id = f.slot_liste[0x19 + i];
			if (entity_id == 0xffff) {
				continue;
			}
			zeiger = (char*) ((int) &((ENTITY_RECORD*) ((int) gm_EntitySlotTable))[entity_id]);
			if (*(char*) ((int) &((ENTITY_RECORD*) ((int) gm_EntitySlotTable))[entity_id] + 0x164) != 0) {
				continue;
			}
			for (zeile_y = 0;; zeile_y++) {
				if (zeile_y >= anzahl_n) {
					break;
				}
				if (f.zeilen[zeile_y].entity_record == (unsigned char*) zeiger) {
					break;
				}
			}
			if (zeile_y < anzahl_n) {
				continue;
			}
			for (zeile_y = 0;; zeile_y++) {
				if (zeile_y >= anzahl_n) {
					break;
				}
				if (f.zeilen[zeile_y].entity_record == 0) {
					f.zeilen[zeile_y].entity_record = (unsigned char*) zeiger;
					break;
				}
			}
			if (zeile_y >= anzahl_n) {
				continue;
			}
		}
		if (f.anzahl > 0) {
			f.seite = f.anzahl;
			i = 0;
			while (f.seite > 0) {
				if (f.zeilen[i].entity_record != f.alte_zeilen[i].entity_record) {
					if (f.zeilen[i].portrait_element != -1) {
						d2_DestroyElement(f.zeilen[i].portrait_element);
						f.zeilen[i].portrait_element = -1;
					}
					if (f.zeilen[i].relation_gauge != -1) {
						d2_DestroyElement(f.zeilen[i].relation_gauge);
						f.zeilen[i].relation_gauge = -1;
					}
					for (zeile_y = 0; zeile_y < 6; zeile_y++) {
						if (f.zeilen[i].extra_element_ids[zeile_y] != -1) {
							d2_DestroyElement(f.zeilen[i].extra_element_ids[zeile_y]);
							f.zeilen[i].extra_element_ids[zeile_y] = -1;
						}
					}
				}
				i++;
				f.seite--;
			}
		}

		f.seite = he_StartHandlungSearch(2, 0, 6, 3, *(int*) (gebaeude + 1));
		f.iterator = (int*) (f.seite + 0xb0);
		f.steuerwert_3 = anzahl_n;
		i = 0;
		if (anzahl_n > 0) {
			zeile = f.zeilen;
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
						gm_FormatEntityTitleAndName(*(unsigned short*) zeile->entity_record, 1, 1, f.zahl_text);
						d2_SetLabelText(zeile->name_label, f.zahl_text);
						GUI(zeile->name_label).value_06c = 1;
						GUI(zeile->name_label).width = 0xa0;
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
						GUI(zeile->relation_gauge).disabled = 1;
					}
					if (zeile->relation_gauge != -1) {
						f.steuerwert = gm_GetEntityRelation(
							*(unsigned short*) ((int) &gm_LocalPlayerSlot),
							*(unsigned short*) zeile->entity_record
						);
						prozent = (f.steuerwert + 128.0) * 100.0;
						d2_SetElementValue(zeile->relation_gauge, 0, 0x64, (int) (prozent * 0.00392156862745098));
					}
				}
				else if (f.seite != 0 && ((char*) f.seite)[0xac] == 0x13 && *f.iterator != 0) {
					{
						char* src;
						int k;
						src = *(char**) ADDR_14ABBB0;
						for (k = 0;; k++) {
							f.arbeiter_text[k] = src[k];
							if (src[k] == 0) {
								break;
							}
						}
					}
					zeile->row_state = 2;
					d2_SetLabelText(zeile->name_label, f.arbeiter_text);
					GUI(zeile->name_label).width = 0xa0;
					GUI(zeile->name_label).height = 0x28;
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
					for (zeile_y = 0; zeile_y < 6; zeile_y++) {
						if (zeile->extra_element_ids[zeile_y] != -1) {
							d2_DestroyElement(zeile->extra_element_ids[zeile_y]);
							zeile->extra_element_ids[zeile_y] = -1;
						}
					}
					{
						char* src;
						int k;
						src = *(char**) ADDR_14ABC28;
						for (k = 0;; k++) {
							f.default_text[k] = src[k];
							if (src[k] == 0) {
								break;
							}
						}
					}
					zeile->row_state = 0;
					d2_SetLabelText(zeile->name_label, f.default_text);
					GUI(zeile->name_label).width = 0xa0;
					GUI(zeile->name_label).height = 0x28;
					d2_SetLabelText(zeile->value_label, str_empty);
				}
				f.iterator++;
				zeile++;
				f.steuerwert_3--;
			} while (f.steuerwert_3 != 0);
		}

		if (f.handle_b != -1 && f.handle_a != -1 && f.zeilen[f.handle_a].entity_record == 0) {
			f.handle_c = -1;
			f.handle_b = -1;
			f.handle_d = -1;
			f.handle_a = -1;
			for (i = 0; i < 3; i++) {
				d2_SetForm(*(int*) (f.fenster + 0x228 + i * 4), 2);
				io_AppendText(str_dollar_C);
			}
		}
		if (*(int*) ((int) &d2_DialogButtonAction) == -1) {
			goto L870d;
		}
		for (i = 0; i < 12; i++) {
			if (f.zeilen[i].selection_element != *(int*) ((int) &d2_CurrentElementId)) {
				continue;
			}
			for (zeile_y = 0; zeile_y < 3; zeile_y++) {
				d2_SetForm(*(int*) (f.fenster + 0x228 + zeile_y * 4), 2);
				io_AppendText(str_dollar_C);
			}
			f.handle_a = i;
			f.handle_b = -1;
			f.handle_c = -1;
			f.handle_d = -1;
			if (f.zeilen[i].entity_record == 0) {
				anzahl_n = gm_GetHireWage(
					(unsigned char*) ((int) &(
						(ENTITY_RECORD*) ((int) gm_EntitySlotTable)
					)[*(unsigned short*) (gebaeude + 0x27)

				]),
					gebaeude[0],
					-1,
					1
				);
				d2_SetForm(f.zeilen[i].window_id, 2);
				f.handle_c = d2_GetWindowListItem(
					f.zeilen[i].window_id,
					2,
					io_AppendText((char*) 0x1a22, anzahl_n, (char*) 0x220)
				);
			}
			else if (f.zeilen[i].row_state == 1) {
				d2_SetForm(f.zeilen[i].window_id, 2);
				io_AppendText(str_dollar_C);
				f.handle_b = d2_GetWindowListItem(
					f.zeilen[i].window_id,
					2,
					io_AppendText((char*) 0x1a21, *(unsigned short*) f.zeilen[i].entity_record)
				);
				if (*(f.zeilen[i].entity_record + 0x165) == f.typ_datensatz[0x230]) {
					f.handle_d = d2_GetWindowListItem(
						f.zeilen[i].window_id,
						2,
						io_AppendText((char*) 0x1a25, *(unsigned short*) f.zeilen[i].entity_record)
					);
				}
			}
		}
		if (*(int*) ((int) &d2_CurrentElementId) == f.handle_c && f.handle_a != -1) {
			zeiger = (char*) he_StartHandlungSearch(2, 0, 6, 3, *(int*) (gebaeude + 1));
			if (zeiger != 0) {
				*(int*) (zeiger + 0xb0 + f.handle_a * 4) = 1;
			}
			else {
				memset(&f.nachricht, 0, 0xf8);
				f.nachricht.building_entity_id = *(int*) (gebaeude + 1);
				f.nachricht.type = 6;
				f.nachricht.b36 = 1;
				f.nachricht.f30 = *(int*) ((int) &gm_GameTimeSliceDword);
				f.nachricht.owner_entity_id = *(int*) ((int) &(
														   (ENTITY_RECORD*) ((int) gm_EntitySlotTable)
													   )[*(unsigned short*) ((int) &gm_LocalPlayerSlot)

				] + 4);
				f.nachricht.f28 = *(int*) ((int) &gm_GameTime);
				f.nachricht.f2c = *(int*) ((int) &gm_GameTimeHour);
				f.nachricht.w34 = *(short*) ((int) &gm_GameTimeTailWord);
				f.nachricht.row_action_flags[f.handle_a] = 1;
				if (gm_CheckEntityType((char*) gebaeude) != 0) {
					f.nachricht.f8c = -1;
				}
				else {
					f.nachricht.f8c = *(int*) (*(int*) ((int) &sv_SelectedBuilding) + 2);
				}
				f.nachricht.b59 = 0;
				f.nachricht.b58 = 0x13;
				cm_SendCopyEntityData(&f.nachricht);
			}
			f.handle_a = -1;
			for (i = 0; i < 3; i++) {
				d2_SetForm(*(int*) (f.fenster + 0x228 + i * 4), 2);
				io_AppendText(str_dollar_C);
			}
			goto L870d;
		}
		if (*(int*) ((int) &d2_CurrentElementId) == f.handle_b && f.handle_a != -1) {
			if (d2_ShowModalMessageBox(*(char**) ADDR_14ABBF8, 1) != 0) {
				for (i = 0; i < 3; i++) {
					d2_SetForm(*(int*) (f.fenster + 0x228 + i * 4), 2);
					io_AppendText(str_dollar_C);
				}
				memset(&f.nachricht, 0, 0xf8);
				f.nachricht.type = 0x31;
				f.nachricht.b36 = 1;
				f.nachricht.owner_entity_id = *(int*) ((int) &(
														   (ENTITY_RECORD*) ((int) gm_EntitySlotTable)
													   )[*(unsigned short*) ((int) &gm_LocalPlayerSlot)

				] + 4);
				f.nachricht.building_entity_id = *(int*) (gebaeude + 1);
				f.nachricht.f28 = *(int*) ((int) &gm_GameTime);
				f.nachricht.f30 = *(int*) ((int) &gm_GameTimeSliceDword);
				f.nachricht.f2c = *(int*) ((int) &gm_GameTimeHour);
				f.nachricht.w34 = *(short*) ((int) &gm_GameTimeTailWord);
				*(int*) &f.nachricht.b58 = *(int*) (f.zeilen[f.handle_a].entity_record + 4);
				cm_SendCopyEntityData(&f.nachricht);
				f.handle_a = -1;
			}
			goto L870d;
		}
		if (*(int*) ((int) &d2_CurrentElementId) == f.handle_d && f.handle_a != -1) {
			zeiger = (char*) f.zeilen[f.handle_a].entity_record;
			if (*(int*) (zeiger + 0x174) < 4) {
				io_FormatTextBuffer(f.text_buf, (char*) 0x1a27, 4);
				d2_ShowModalMessageBox(f.text_buf, 0);
			}
			else {
				memset(&f.nachricht, 0, 0xf8);
				f.nachricht.type = 0x32;
				f.nachricht.b36 = 2;
				f.nachricht.owner_entity_id = *(int*) ((int) &(
														   (ENTITY_RECORD*) ((int) gm_EntitySlotTable)
													   )[*(unsigned short*) ((int) &gm_LocalPlayerSlot)

				] + 4);
				f.nachricht.building_entity_id = *(int*) (gebaeude + 1);
				f.nachricht.f28 = *(int*) ((int) &gm_GameTime);
				f.nachricht.f2c = *(int*) ((int) &gm_GameTimeHour);
				f.nachricht.f30 = *(int*) ((int) &gm_GameTimeSliceDword);
				f.nachricht.w34 = *(short*) ((int) &gm_GameTimeTailWord);
				*(int*) &f.nachricht.b58 = *(int*) (zeiger + 4);
				cm_SendCopyEntityData(&f.nachricht);
				f.handle_a = -1;
			}
		}
	L870d:;
	}

	if (f.radio_gruppe != -1) {
		d2_ClearRadioGroup(f.radio_gruppe);
	}
	d3_CloseBookPagerDialog(f.fenster);
	d3_EndCameraAndUiMode();
}
