#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/d2_book_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
extern char str_8A[4];
extern char str_s_i[6];
extern char str_pay_worker[11];
/* Personnel/mercenary book controller. Native extent 0x005b6300..0x005b787b
 * (5499 bytes, chkstk frame 0x1a4c, no frame pointer).
 *
 * Frame map recovered from the native esp-relative accesses; offsets are from
 * the bottom of the chkstk allocation, so native [esp+N] reached with the four
 * saved registers pushed is frame offset N-0x10:
 *   0x00  19 int slots (loop counters, element handles, book pointer)
 *   0x4c  D2 message packet, 0xf8 bytes (+0x00 id, +0x04 type, +0x08 table
 *         words, +0x0c record value, +0x28..+0x34 form geometry, +0x58 handle,
 *         +0x5c per-row flags/handles, +0x8c trailing value)
 *   0x144 selection record, 0x5c bytes (+0x08 handle, +0x0c pos_x, +0x1c count,
 *         +0x20 state byte, +0x24 flag, +0x58 label)
 *   0x1a0 secondary record, 0x54 bytes (field at +0x0c)
 *   0x1f4 text buffer 0x60
 *   0x254 12 selection rows of 0x5c (0x450)
 *   0x6a4 dispatch list, 12 entries at +0x04
 *   0x740 text buffer 0x60, 0x7a0 text buffer 0x60
 *   0x800 text buffer 0x1fc, 0x9fc text buffer 0x400
 *   0xdfc second 12-row selection block (0x450)
 *   0x124c text buffer 0x400, 0x164c text buffer 0x400
 * The declared FRAME reproduces those offsets exactly (checked statically).
 *
 * Transcribed: the opening block through the 12-row reset, the selection
 * population loop, the dialog message loop with its per-element updates, the
 * row/row2 comparison and teardown. The chkstk allocation is 0x1a4c like the
 * native body (no spill slots), and the epilogue matches: d3_CloseBookPagerDialog runs,
 * then "add esp,0x1a60" / tail call to d3_EndCameraAndUiMode. */

typedef struct {
	int type; /* +0x00 */
	int a04;
	int a08;
	int a0c;
	short a10;
	short a12;
	int a14;
	int a18;
	short a1c;
	short a1e;
	char a20;
	char pad21[3];
	int a24;
	char pad28[0x3c - 0x28];
	int a3c;
	char pad40[0x58 - 0x40];
	int a58;
} SEL;

typedef struct {
	int id;    /* +0x00 */
	char type; /* +0x04 */
	char pad05[3];
	int f08; /* +0x08 */
	int f0c;
	int f10;
	char pad14[0x28 - 0x14];
	int f28;
	int f2c;
	int f30;
	short w34;
	char b36;
	short w38;
	char b3a;
	char pad3b[0x58 - 0x3b];
	int f58;
	int f5c[12];
	int f8c;
	char pad90[0xf8 - 0x90];
} MSG;

typedef struct {
	int zeile_i;
	char* book; /* 0x04 */
	int auswahl_i;
	int handle_1c;
	int handle_20;
	char* row; /* 0x14 */
	int handle_28;
	int mass_oder_besitzer;
	int spalten_i;
	int handle_34;
	int init_flag;
	int regler_wert;
	int radio_gruppe;
	int element_44;
	int handle_48;
	int handle_4c;
	int regler_element;
	int halbe_breite;
	int handle_58;
	MSG msg;         /* 0x4c */
	SEL sel;         /* 0x144 */
	char rec2[0x54]; /* 0x1a0 */
	char txt204[0x60];
	SEL rows[12]; /* 0x254 */
	int f6a4;
	int arr6a8[12];
	char pad6d8[0x64];
	char txt740[0x60];
	char txt7a0[0x60];
	char txt800[0x200];
	char txt9fc[0x400];
	SEL rows2[12]; /* 0xdfc */
	char txt124c[0x400];
	char txt164c[0x400];
} FRAME;

D2_BOOK_RECORD* d2_OpenJournalBook(int, int, int, int, int, int, int);
void d2_UpdatePagedPanel(int);
int d2_DispatchTutorialInput(int, int, int, int);
int gm_FormatEntityTitleAndName(int, int, int, void*);
char* gm_FindBuildingOwner(char*);
int d2_GetWindowListItem(int, int, int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_CreateGauge(void*, int, int);
void d2_SetValueGaugeStepLabels(int slot, int labelCount, int label1, int label2, int label3, int label4, int label5);
void d2_DestroyElement(int);

int d2_CanCloseWindowDuringTutorial(void);
void d2_HandleBookPageButton(int);
void d2_TurnBookPagesForward(int);
void d2_TurnBookPagesBack(int);
int d2_GetControlValue(int);
int cm_GetCommandStatus(int);
void cm_BeginPacketFieldDelta(int, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
int cm_RequestChangeAttribute(void);
void cm_SendCopyEntityData(void*);
void cm_SendLogAction(int);
void cm_SendTraceEnd(int);
void cm_RequestMoveCredits(int, int, char, int);
void cm_RequestCopyEntityData(int, int, int, int);
int io_FormatTextBuffer(char*, int, ...);
int d2_ShowModalMessageBox(char*, int);
int gm_CalcBuildingRoundBalance(int, int, void*);
int d2_CreateRadioGroup(void);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(int, int);
int ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
int gm_CollectBuildingObjectSlots(int, void*);
int gm_ConvertUnitsToAmount(int, char);
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
extern char* d2_CurrentWindow;
extern pos14_7f4c00 gm_GameTime;
extern char str_Buch[5];
extern char str_Buch_Personalbuch_1[20];
extern char str_Buch_Personalbuch_1_Diebesgilde[32];
extern char str_Buch_Personalbuch_2[20];
extern char str_Buch_Personalbuch_3[20];
extern char str_Buch_Personalbuch_4[20];
int gm_CheckEntityStock(int, int);
int he_StartHandlungSearch(int, int, int, int, int);
int he_fn_Handlung(void);
int gm_CheckEntityType(void*);
int _ftol(void);
int d3_CloseBookPagerDialog(int);
void d3_EndCameraAndUiMode(void);

#define G(p) (*(int*) (p))

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x598b00: addresses read from its body (D18) */
#define ADDR_773D75 ((int) &gm_ActiveTownIndex)
#define LOCAL_PLAYER_SLOT_ADDR ((int) &gm_LocalPlayerSlot)
#define ADDR_14ABBF8 ((int) txt_TextEntries + 0x68d8)
#define ADDR_67D370 0x627b78
#define ADDR_7F4C00 0x79cca0
#define ADDR_7F4CA4 0x79cd44
#else
#define ADDR_773D75 ((int) &gm_ActiveTownIndex)
#define LOCAL_PLAYER_SLOT_ADDR ((int) &gm_LocalPlayerSlot)
#define ADDR_14ABBF8 ((int) txt_TextEntries + 0x68d8)
#define ADDR_67D370 0x67d370
#define ADDR_7F4C00 0x7f4c00
#define ADDR_7F4CA4 0x7f4ca4
#endif
#if defined(REBREW_GOLDDETL)
#define PERSONAL_ADDR_868050 0x8100f0
#define PERSONAL_ADDR_14ABC28 ((int) txt_TextEntries + 0x6908)
#define PERSONAL_ADDR_14ABBD8 ((int) txt_TextEntries + 0x68b8)
#define PERSONAL_ADDR_14ABBDC ((int) txt_TextEntries + 0x68bc)
#define PERSONAL_ADDR_14ABBE0 ((int) txt_TextEntries + 0x68c0)
#define PERSONAL_ADDR_14ABBE4 ((int) txt_TextEntries + 0x68c4)
#define PERSONAL_ADDR_14ABBE8 ((int) txt_TextEntries + 0x68c8)
#define PERSONAL_ADDR_14ABBD4 0x1450b34
#define PERSONAL_ADDR_1015F40 ((int) d2_Windows)
#define PERSONAL_ADDR_14CF950 ((int) &io_LastKeyScancode)
#define PERSONAL_ADDR_7F4CA0 0x79cd40
#define PERSONAL_ADDR_7747B0 ((int) &gm_ClientModeFlags)
#define PERSONAL_ADDR_6AC2B0 "pay_meister"
#define PERSONAL_ADDR_7F4C0C ((int) &gm_GameTime + 0xc)
#else
#define PERSONAL_ADDR_868050 ((int) &lpGebaeudePROT)
#define PERSONAL_ADDR_14ABC28 ((int) txt_TextEntries + 0x6908)
#define PERSONAL_ADDR_14ABBD8 ((int) txt_TextEntries + 0x68b8)
#define PERSONAL_ADDR_14ABBDC ((int) txt_TextEntries + 0x68bc)
#define PERSONAL_ADDR_14ABBE0 ((int) txt_TextEntries + 0x68c0)
#define PERSONAL_ADDR_14ABBE4 ((int) txt_TextEntries + 0x68c4)
#define PERSONAL_ADDR_14ABBE8 ((int) txt_TextEntries + 0x68c8)
#define PERSONAL_ADDR_14ABBD4 0x14abbd4
#define PERSONAL_ADDR_1015F40 ((int) d2_Windows)
#define PERSONAL_ADDR_14CF950 ((int) &io_LastKeyScancode)
#define PERSONAL_ADDR_7F4CA0 0x7f4ca0
#define PERSONAL_ADDR_7747B0 ((int) &gm_ClientModeFlags)
#define PERSONAL_ADDR_6AC2B0 "pay_meister"
#define PERSONAL_ADDR_7F4C0C ((int) &gm_GameTime + 0xc)
#endif
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x598b00: paired native operands (D18) */
#define ADDR_77255C ((int) &d2_CurrentWindow)
#else
#define ADDR_77255C ((int) &d2_CurrentWindow)
#endif
/* ADDRESS: GOLDTL 0x005b6300 */
/* ADDRESS: GOLDDETL 0x00598b00 */
void d2_ShowPersonalbuch(unsigned char* entity, int page, int unused_arg)
{
	FRAME f;
	char* book;
	char* besitzer;
	char* p;
	char* typ_datensatz;
	char* mitarbeiter;
	int element;
	int i;
	int zwischen;
	int vergleich;
	int zeilen_mod;
	int pos_x;
	int pos_y;
	int anzahl;
	int zeilen_treffer;

	/* Native reads *entity after the sel stos clear, not before. */
	f.sel.type = 0;
	memset(&f.sel.a04, 0, 0x58);
	f.init_flag = 0;
	zwischen = *entity;
	typ_datensatz = (char*) (*(unsigned int*) PERSONAL_ADDR_868050) + zwischen * 0x24d;
	f.handle_34 = -1;
	f.handle_48 = -1;
	f.handle_28 = -1;
	f.handle_1c = -1;
	f.handle_20 = -1;
	f.element_44 = -1;
	f.auswahl_i = -1;
	f.radio_gruppe = -1;
	f.handle_4c = -1;
	f.row = typ_datensatz;

	if (typ_datensatz[0] != 4 && typ_datensatz[0] != 0x13 && typ_datensatz[0] != 0x10) {
		book = (char*) d2_OpenJournalBook(
			page,
			(int) str_Buch,
			4,
			(int) str_Buch_Personalbuch_1,
			(int) str_Buch_Personalbuch_2,
			(int) str_Buch_Personalbuch_3,
			(int) str_Buch_Personalbuch_4
		);
	}
	else {
		book = (char*) d2_OpenJournalBook(
			page,
			(int) str_Buch,
			4,
			(int) str_Buch_Personalbuch_1_Diebesgilde,
			(int) str_Buch_Personalbuch_2,
			(int) str_Buch_Personalbuch_3,
			(int) str_Buch_Personalbuch_4
		);
	}
	f.book = book;
	d2_UpdatePagedPanel((int) book);
	d2_DispatchTutorialInput(0x21, (int) book, 0, 0);
	gm_FormatEntityTitleAndName(*(unsigned short*) (entity + 0x27), 1, 2, f.txt7a0);
	gm_FormatEntityTitleAndName(*(unsigned short*) (entity + 0x25), 1, 2, f.txt740);
	besitzer = gm_FindBuildingOwner((char*) entity);
	if (besitzer == 0) {
		strcpy(f.txt204, *(char**) PERSONAL_ADDR_14ABC28);
	}
	else {
		gm_FormatEntityTitleAndName(((ENTITY_SLOT*) besitzer)->entity_index.u16, 1, 1, f.txt204);
	}
	d2_SetForm(*(int*) (book + 0x228), 3);
	f.regler_element = d2_GetWindowListItem(*(int*) (book + 0x228), 3, 2);
	d2_SetElementValue(f.regler_element, 0x32, 0x96, *(int*) (entity + 0x3d));
	if (typ_datensatz[0] != 4 && typ_datensatz[0] != 0x13 && typ_datensatz[0] != 0x10) {
		element = d2_GetWindowListItem(*(int*) (book + 0x228), 3, 3);
		f.element_44 = element;
		d2_SetElementValue(element, 0, 4, *(int*) (entity + 0x41));
		d2_SetValueGaugeStepLabels(
			element,
			5,
			*(int*) PERSONAL_ADDR_14ABBD8,
			*(int*) PERSONAL_ADDR_14ABBDC,
			*(int*) PERSONAL_ADDR_14ABBE0,
			*(int*) PERSONAL_ADDR_14ABBE4,
			*(int*) PERSONAL_ADDR_14ABBE8
		);
	}
	d2_SetForm(*(int*) (book + 0x228), 3);
	io_AppendText(str_8A);
	io_AppendText(str_8A);
	f.msg.f0c = d2_GetWindowListItem(*(int*) (book + 0x228), 3, io_AppendText((char*) (0x1a20)));
	if (typ_datensatz[0] != 5 && typ_datensatz[0] != 9) {
		d2_SetForm(*(int*) (book + 0x228), 3);
		d2_CreateGauge(&f.sel.a08, 0x20, *(int*) (ADDR_77255C + 0xc) / 2 - 0x18);
		element = d2_ShowTxt(
			*(short*) &f.sel.a10 - 0x38,
			(short) (f.sel.a0c - 0x20),
			(char*) *(int*) PERSONAL_ADDR_14ABBD4,
			d2_CurrentWindowId
		);
		G(G((int) &d2_Controls) + element * 756 + 0x6c) = 1;
		G(G((int) &d2_Controls) + element * 756 + 0x18) = 0xa0;
	}
	for (i = 0; i < 4; i++) {
		d2_SetForm(G(book + 0x228 + i * 4), 1);
		io_AppendText((char*) (0x1a1d));
		if (i == 0) {
			d2_SetForm(G(book + 0x228), 5);
		}
		else {
			d2_SetForm(G(book + 0x228 + i * 4), 4);
		}
		io_AppendText(str_s_i, 0x1a37, i);
	}
	if (typ_datensatz[0] == 4 || typ_datensatz[0] == 0x13 || typ_datensatz[0] == 0x10) {
		element = d2_GetWindowListItem(G(book + 0x228), 3, 3);
		zwischen = d2_GetWindowListItem(G(book + 0x228), 3, 1);
		f.element_44 = zwischen;
		d2_DestroyElement(element);
		d2_DestroyElement(zwischen);
		f.element_44 = -1;
	}
	d2_SetForm(G(book + 0x230), 3);
	p = (char*) (d2_CurrentWindowId * 0x3cc + PERSONAL_ADDR_1015F40);
	f.halbe_breite = G(p + 0xc) / 2;
	f.mass_oder_besitzer = G(p + 0x10) / 2;
	p = (char*) &f.rows[0].a0c;
	for (i = 0xc; i != 0; i--) {
		G(p - 4) = 0;
		G(p) = -1;
		p += 0x5c;
	}

	/* --- message loop: fill the selection rows for the current record --- */
	f.spalten_i = 1;
	zeilen_mod = 0;
	p = f.book + 0x22c;
	for (f.zeile_i = 0; f.zeile_i < 0xc;) {
		if (f.zeile_i >= ((unsigned char) f.row[0x232] + (unsigned char) f.row[0x231])) {
			break;
		}
		pos_y = zeilen_mod / 2;
		if (pos_y >= 2) {
			zeilen_mod = 0;
			pos_y = 0;
			p += 4;
			if (++f.spalten_i > 3) {
				break;
			}
		}
		mitarbeiter = *(char**) p;
		d2_SetForm((int) mitarbeiter, 3);
		f.rows[f.zeile_i].a58 = (int) mitarbeiter;
		d2_CreateGauge(
			(void*) ((zeilen_mod % 2) * f.element_44 + 0x28),
			pos_y * f.mass_oder_besitzer + 0x11,
			(int) &f.rows[f.zeile_i]
		);
		if (f.zeile_i == 0 && f.radio_gruppe == -1) {
			element = d2_CreateRadioGroup();
			f.radio_gruppe = element;
			if (f.sel.a0c != -1) {
				d2_AddToRadioGroup(element, f.sel.a0c);
			}
			else {
				d2_AddToRadioGroup(element, f.rows[0].a0c);
			}
		}
		else {
			d2_AddToRadioGroup(f.radio_gruppe, f.rows[f.zeile_i].a0c);
		}
		zeilen_mod++;
		f.zeile_i++;
	}
	d2_SelectRadioGroup(f.radio_gruppe, -1);
	f.spalten_i = f.zeile_i;
	d2_InitWorkerOverlaySlots(f.book, entity);
	d2_SetOverlayAnimation(0, 0);

	while (main_RunFrameLoop((int) d2_ShowPersonalbuch, 0x677c7)) {
		if (G((int) &io_RightButtonReleased) != 0 && d2_CanCloseWindowDuringTutorial() == 1) {
			G((int) &d2_DialogCloseRequested) = 1;
		}
		d2_UpdateWorkerOverlaySlots((int) f.book, (int) entity);
		d2_UpdatePagedPanel((int) f.book);
		d2_HandleBookPageButton((int) f.book);
		if (*(unsigned char*) PERSONAL_ADDR_14CF950 == 0xcd) {
			d2_TurnBookPagesForward((int) f.book);
		}
		if (*(unsigned char*) PERSONAL_ADDR_14CF950 == 0xcb) {
			d2_TurnBookPagesBack((int) f.book);
		}
		if (*(f.book + 0x270) != 0) {
			goto L6fa2;
		}
		if (f.regler_element != -1) {
			f.regler_wert = d2_GetControlValue(f.regler_element);
			if (f.regler_wert != G(entity + 0x3d)) {
				if (f.handle_4c != -1 && cm_GetCommandStatus(f.handle_4c) == 0) {
					goto L6901;
				}
				cm_BeginPacketFieldDelta((int) entity, G(entity + 1));
				cm_AppendPacketFieldDelta(4, 1, 0x3d, &f.regler_wert);
				f.handle_4c = cm_RequestChangeAttribute();
			}
		}
	L6901:
		d2_SetForm(G(f.book + 0x228), 4);
		gm_CalcBuildingRoundBalance((int) entity, *(unsigned short*) LOCAL_PLAYER_SLOT_ADDR, f.rec2);
		io_AppendText((char*) (0x1a2c), G(f.rec2 + 0xc));
		f.mass_oder_besitzer = (int) gm_FindBuildingOwner(entity);
		anzahl = G(&f.sel.a1c);
		if (f.mass_oder_besitzer == 0) {
			goto L6993;
		}
		if (*(unsigned short*) f.mass_oder_besitzer == *(unsigned short*) LOCAL_PLAYER_SLOT_ADDR) {
			goto L698c;
		}
		if (*(char*) (f.mass_oder_besitzer + 8) == 0) {
			goto L6993;
		}
		if (anzahl != -1) {
			goto L698c;
		}
		f.sel.a08 = f.mass_oder_besitzer;
		d2_UpdateGauge(f.mass_oder_besitzer, (int) &f.sel, 0);
		goto L69b6;
	L698c:
		if (*(char*) (f.mass_oder_besitzer + 8) != 0) {
			goto L69b6;
		}
	L6993:
		if (anzahl == -1) {
			goto L69b6;
		}
		f.sel.a08 = 0;
		d2_ClearGauge((int*) &f.sel);
		f.handle_1c = -1;
	L69b6:
		if (d2_DialogButtonAction == -1) {
			goto L6fa2;
		}
		if (G(ADDR_67D370) == f.sel.a0c && f.sel.a0c != -1) {
			p = f.book + 0x228;
			i = 3;
			do {
				d2_SetForm(G(p), 2);
				io_AppendText(str_dollar_C);
				p += 4;
			} while (--i);
			f.handle_28 = -1;
			f.handle_1c = -1;
			f.handle_20 = -1;
			f.auswahl_i = f.zeile_i;
			zwischen = (unsigned char) f.sel.a20;
			if (f.sel.a08 == 0 && zwischen != 2) {
				mitarbeiter = (char*) gm_GetHireWage(
					(char*) ((*(unsigned short*) (entity + 0x27) * 0x21c) + PERSONAL_ADDR_7F4CA0),
					*entity,
					0,
					(char*) -1
				);
				mitarbeiter = (char*) _ftol();
				d2_SetForm(f.sel.a58, 2);
				f.handle_48 = d2_GetWindowListItem(
					f.sel.a58,
					2,
					io_AppendText((char*) (0x1a22), (int) mitarbeiter, f.row[0x223] + 0x130)
				);
			}
			else if (zwischen == 1) {
				d2_SetForm(f.sel.a58, 2);
				io_AppendText(str_dollar_C);
				f.handle_34 =
					d2_GetWindowListItem(f.sel.a58, 2, io_AppendText((char*) (0x1a21), *(unsigned short*) f.sel.a08));
			}
		}
		if (d2_DialogButtonAction == -1) {
			goto L6fa2;
		}
		if (G(ADDR_67D370) == f.handle_58 && f.init_flag != 0 && *(signed char*) PERSONAL_ADDR_7747B0 >= 0) {
			mitarbeiter = (char*) d2_PromptSoeldnerAmountDialog();
			if (mitarbeiter == 0) {
				goto L6cb7;
			}
			pos_y = (int) mitarbeiter / f.init_flag;
			pos_x = (int) ((unsigned int) pos_y % 3);
			zeilen_treffer = *(unsigned short*) LOCAL_PLAYER_SLOT_ADDR * 0x21c;
			zwischen = gm_ConvertUnitsToAmount((int) mitarbeiter, *(char*) ADDR_773D75);
			if (gm_CheckEntityStock((zeilen_treffer + PERSONAL_ADDR_7F4CA0), zwischen) == 0) {
				goto L6cb7;
			}
			if (f.spalten_i > 0) {
				f.init_flag = f.spalten_i;
				f.zeile_i = (int) (char*) &f.rows[0].a08;
				do {
					mitarbeiter = *(char**) f.zeile_i;
					if (mitarbeiter != 0) {
						cm_SendLogAction((int) str_pay_worker);
						cm_RequestMoveCredits(
							G(mitarbeiter + 4),
							-1,
							*(char*) ADDR_773D75,
							gm_ConvertUnitsToAmount(pos_y, *(char*) ADDR_773D75)
						);
						zeilen_treffer = *(unsigned short*) LOCAL_PLAYER_SLOT_ADDR * 0x21c;
						cm_RequestCopyEntityData(G(ADDR_7F4CA4 + zeilen_treffer), G(mitarbeiter + 4), pos_x, 0);
						cm_SendTraceEnd((int) str_pay_worker);
					}
					f.zeile_i += 0x5c;
				} while (--f.init_flag != 0);
			}
			if (f.sel.a08 != 0) {
				cm_SendLogAction(PERSONAL_ADDR_6AC2B0);
				cm_RequestMoveCredits(
					G(f.sel.a08 + 4),
					-1,
					*(char*) ADDR_773D75,
					gm_ConvertUnitsToAmount(pos_y, *(char*) ADDR_773D75)
				);
				zeilen_treffer = *(unsigned short*) LOCAL_PLAYER_SLOT_ADDR * 0x21c;
				cm_RequestCopyEntityData(G(ADDR_7F4CA4 + zeilen_treffer), G(f.sel.a08 + 4), pos_x, 0);
				cm_SendTraceEnd(PERSONAL_ADDR_6AC2B0);
			}
			zeilen_treffer = *(unsigned short*) LOCAL_PLAYER_SLOT_ADDR * 0x21c;
			cm_RequestMoveCredits(
				G(ADDR_7F4CA4 + zeilen_treffer),
				-1,
				*(char*) ADDR_773D75,
				gm_ConvertUnitsToAmount((int) mitarbeiter, *(char*) ADDR_773D75)
			);
		}
	L6cb7:
		if (d2_DialogButtonAction == -1) {
			goto L6fa2;
		}
		vergleich = G(ADDR_67D370);
		if (vergleich == f.handle_48 && f.handle_48 != -1 && *(signed char*) PERSONAL_ADDR_7747B0 >= 0) {
			mitarbeiter = (char*) f.mass_oder_besitzer;
			if (mitarbeiter != 0 && mitarbeiter[8] != 0) {
				goto L6fa2;
			}
			zwischen = he_StartHandlungSearch(2, 0, 7, 3, G(entity + 1));
			if (zwischen != 0) {
				do {
					if (*(char*) (zwischen + 0xac) == 0) {
						goto L6e44;
					}
					zwischen = he_fn_Handlung();
				} while (zwischen != 0);
			}
			memset(&f.msg, 0, 0xf8);
			f.msg.type = 7;
			f.msg.b36 = 1;
			f.msg.f5c[0] = 1;
			f.msg.f0c = *(int*) (entity + 1);
			f.msg.f08 = G(ADDR_7F4CA4 + *(unsigned short*) LOCAL_PLAYER_SLOT_ADDR * 0x21c);
			f.msg.f28 = G(ADDR_7F4C00);
			f.msg.f2c = G((int) &gm_GameTimeHour);
			f.msg.f30 = G((int) &gm_GameTimeSliceDword);
			f.msg.w34 = *(short*) PERSONAL_ADDR_7F4C0C;
			if (gm_CheckEntityType(entity) != 0) {
				f.msg.f5c[1] = -1;
			}
			else {
				f.msg.f5c[1] = G(G((int) &sv_SelectedBuilding) + 8);
			}
			*(char*) &f.msg.f58 = 0;
			cm_SendCopyEntityData(&f.msg);
			io_FormatTextBuffer(f.txt800, 0x1939, f.row[0x223] + 0x130);
			d2_ShowModalMessageBox(f.txt800, 0);
		L6e44:
			p = f.book + 0x228;
			i = 3;
			do {
				d2_SetForm(G(p), 2);
				io_AppendText(str_dollar_C);
				p += 4;
			} while (--i);
			f.sel.a20 = 2;
			goto L6f92;
		}
		if (vergleich != f.handle_34 || f.sel.a08 == 0) {
			goto L6fa2;
		}
		if (d2_ShowModalMessageBox(*(char**) ADDR_14ABBF8, 1) == 0) {
			goto L6fa2;
		}
		p = f.book + 0x228;
		i = 3;
		do {
			d2_SetForm(G(p), 2);
			io_AppendText(str_dollar_C);
			p += 4;
		} while (--i);
		memset(&f.msg, 0, 0xf8);
		f.msg.type = 0x31;
		f.msg.b36 = 1;
		f.msg.f08 = G(ADDR_7F4CA4 + *(unsigned short*) LOCAL_PLAYER_SLOT_ADDR * 0x21c);
		f.msg.f0c = *(int*) (entity + 1);
		f.msg.f28 = G(ADDR_7F4C00);
		f.msg.f2c = G((int) &gm_GameTimeHour);
		f.msg.f30 = G((int) &gm_GameTimeSliceDword);
		f.msg.w34 = *(short*) PERSONAL_ADDR_7F4C0C;
		f.msg.f58 = G(f.sel.a08 + 4);
		cm_SendCopyEntityData(&f.msg);
		p = f.book + 0x228;
		i = 3;
		do {
			d2_SetForm(G(p), 2);
			io_AppendText(str_dollar_C);
			p += 4;
		} while (--i);
		f.auswahl_i = -1;
	L6f92:
		f.handle_28 = -1;
		f.handle_1c = -1;
		f.handle_20 = -1;
		f.handle_34 = -1;
	L6fa2:
		memcpy(f.rows2, f.rows, sizeof(f.rows));
		if (f.spalten_i > 0) {
			p = (char*) &f.rows[0].a08;
			i = f.spalten_i;
			do {
				G(p) = 0;
				p += 0x5c;
			} while (--i);
		}
		f.radio_gruppe = gm_CollectBuildingObjectSlots((int) entity, &f.f6a4);
		f.mass_oder_besitzer = 2;
		p = (char*) &f.arr6a8[0];
		do {
			for (zeilen_mod = 0; zeilen_mod < 0xc; zeilen_mod++, p += 4) {
				pos_x = G(p);
				if (pos_x == 0xffff) {
					continue;
				}
				if (f.spalten_i > 0) {
					for (anzahl = 0; anzahl < f.spalten_i; anzahl++) {
						if (f.rows[anzahl].a08 == (int) (char*) (pos_x * 0x21c + PERSONAL_ADDR_7F4CA0)) {
							break;
						}
					}
					if (anzahl < f.spalten_i) {
						continue;
					}
					for (anzahl = 0; anzahl < f.spalten_i; anzahl++) {
						if (f.rows[anzahl].a08 == 0) {
							break;
						}
					}
					if (anzahl >= f.spalten_i) {
						continue;
					}
					f.rows[anzahl].a08 = (int) (char*) (pos_x * 0x21c + PERSONAL_ADDR_7F4CA0);
					f.rows[anzahl].a24 = *(unsigned char*) (pos_x * 0x21c + PERSONAL_ADDR_7F4CA0 + 0x165);
				}
			}
			p = (char*) &f.arr6a8[0];
		} while (--f.mass_oder_besitzer != 0);
		if (f.spalten_i > 0) {
			mitarbeiter = (char*) &f.rows[0].a08;
			i = f.spalten_i;
			do {
				if (G(mitarbeiter) != G(mitarbeiter + ((char*) f.rows2 - (char*) f.rows)) ||
					G(mitarbeiter + 0x1c) != G(mitarbeiter + ((char*) f.rows2 - (char*) f.rows) + 0x1c)) {
					d2_ClearGauge((int*) (mitarbeiter - 8));
				}
				mitarbeiter += 0x5c;
			} while (--i);
		}
		element = he_StartHandlungSearch(2, 0, 6, 3, G(entity + 1));
		mitarbeiter = (char*) &f.rows[0].a08;
		for (i = 0; i < f.spalten_i; i++) {
			if (G(mitarbeiter) != 0) {
				if (G(mitarbeiter + 0x14) == -1) {
					d2_UpdateGauge(G(mitarbeiter), (int) (mitarbeiter - 8), 0);
				}
			}
			else {
				d2_PopulateBookActionGauge((int) entity, 6, (int) (mitarbeiter - 8), i);
			}
			mitarbeiter += 0x5c;
		}
		f.zeile_i = i;
		d2_PopulateBookActionGauge((int) entity, 7, (int) &f.sel, 0);
		if (f.handle_1c != -1 && f.auswahl_i != -1 && f.rows[f.auswahl_i].a08 == 0) {
			f.auswahl_i = -1;
			f.handle_28 = -1;
			f.handle_1c = -1;
			f.handle_20 = -1;
			f.handle_34 = -1;
			p = f.book + 0x228;
			i = 3;
			do {
				d2_SetForm(G(p), 2);
				io_AppendText(str_dollar_C);
				p += 4;
			} while (--i);
		}
		if (d2_DialogButtonAction == -1) {
			goto L77c4;
		}
		p = (char*) &f.rows[0].a0c;
		for (zeilen_mod = 0; zeilen_mod < 0xc; zeilen_mod++, p += 0x5c) {
			if (G(ADDR_67D370) != G((int) p)) {
				continue;
			}
			p = f.book + 0x228;
			i = 3;
			do {
				d2_SetForm(G(p), 2);
				io_AppendText(str_dollar_C);
				p += 4;
			} while (--i);
			f.handle_28 = -1;
			f.handle_1c = -1;
			f.handle_20 = -1;
			f.handle_34 = -1;
			f.auswahl_i = zeilen_mod;
			if (f.rows[zeilen_mod].a08 == 0) {
				gm_GetHireWage(
					(char*) ((*(unsigned short*) (entity + 0x27) * 0x21c) + PERSONAL_ADDR_7F4CA0),
					*entity,
					-1,
					1
				);
				mitarbeiter = (char*) _ftol();
				d2_SetForm(f.rows[zeilen_mod].a58, 2);
				f.handle_28 = d2_GetWindowListItem(
					f.rows[zeilen_mod].a58,
					2,
					io_AppendText((char*) (0x1a22), (int) mitarbeiter, (unsigned char) f.row[0x230] + 0x20d)
				);
			}
			else if (f.rows[zeilen_mod].a20 == 1) {
				d2_SetForm(f.rows[zeilen_mod].a58, 2);
				io_AppendText(str_dollar_C);
				f.handle_1c = d2_GetWindowListItem(
					f.rows[zeilen_mod].a58,
					2,
					io_AppendText((char*) (0x1a21), *(unsigned short*) f.rows[zeilen_mod].a08)
				);
				if (*(unsigned char*) (f.rows[zeilen_mod].a08 + 0x165) == f.row[0x230]) {
					f.handle_20 = d2_GetWindowListItem(
						f.rows[zeilen_mod].a58,
						2,
						io_AppendText((char*) (0x1a25), *(unsigned short*) f.rows[zeilen_mod].a08)
					);
				}
			}
		}
		f.zeile_i = 0xc;
		vergleich = G(ADDR_67D370);
		if (vergleich == f.handle_28 && f.auswahl_i != -1) {
			element = he_StartHandlungSearch(2, 0, 6, 3, G(entity + 1));
			if (element != 0) {
				G(element + f.auswahl_i * 4 + 0xb0) = 1;
			}
			else {
				memset(&f.msg, 0, 0xf8);
				f.msg.type = 6;
				f.msg.b36 = 1;
				f.msg.f08 = G(ADDR_7F4CA4 + *(unsigned short*) LOCAL_PLAYER_SLOT_ADDR * 0x21c);
				f.msg.f0c = *(int*) (entity + 1);
				f.msg.f28 = G(ADDR_7F4C00);
				f.msg.f2c = G((int) &gm_GameTimeHour);
				f.msg.f30 = G((int) &gm_GameTimeSliceDword);
				f.msg.w34 = *(short*) PERSONAL_ADDR_7F4C0C;
				f.msg.f5c[f.auswahl_i] = 1;
				if (gm_CheckEntityType(entity) != 0) {
					f.msg.f8c = -1;
				}
				else {
					f.msg.f8c = G(G((int) &sv_SelectedBuilding) + 8);
				}
				*((char*) &f.msg.f58 + 1) = 1;
				*(char*) &f.msg.f58 = f.row[0x230];
				cm_SendCopyEntityData(&f.msg);
			}
			f.auswahl_i = -1;
			p = f.book + 0x228;
			i = 3;
			do {
				d2_SetForm(G(p), 2);
				io_AppendText(str_dollar_C);
				p += 4;
			} while (--i);
			d2_DispatchTutorialInput(0x22, 0, 0, 0);
		}
		else if (vergleich == f.handle_1c && f.auswahl_i != -1 && *(signed char*) PERSONAL_ADDR_7747B0 >= 0) {
			if (d2_ShowModalMessageBox(*(char**) ADDR_14ABBF8, 1) == 0) {
				goto L77c4;
			}
			p = f.book + 0x228;
			i = 3;
			do {
				d2_SetForm(G(p), 2);
				io_AppendText(str_dollar_C);
				p += 4;
			} while (--i);
			memset(&f.msg, 0, 0xf8);
			f.msg.type = 0x31;
			f.msg.b36 = 1;
			f.msg.f08 = G(ADDR_7F4CA4 + *(unsigned short*) LOCAL_PLAYER_SLOT_ADDR * 0x21c);
			f.msg.f0c = *(int*) (entity + 1);
			f.msg.f28 = G(ADDR_7F4C00);
			f.msg.f2c = G((int) &gm_GameTimeHour);
			f.msg.f30 = G((int) &gm_GameTimeSliceDword);
			f.msg.w34 = *(short*) PERSONAL_ADDR_7F4C0C;
			f.msg.f58 = G(f.rows[f.auswahl_i].a08 + 4);
			cm_SendCopyEntityData(&f.msg);
			f.auswahl_i = -1;
		}
		else if (vergleich == f.handle_20 && f.auswahl_i != -1) {
			mitarbeiter = (char*) f.rows[f.auswahl_i].a08;
			if (G(mitarbeiter + 0x184) != 0 && G(mitarbeiter + 0x184) + 0x2c != G(entity + 1)) {
				io_FormatTextBuffer(f.txt124c, 0x42c4, *(unsigned short*) mitarbeiter);
				d2_ShowModalMessageBox(f.txt124c, 4);
			}
			else if (G((int) &gm_AllEntitiesControllable) == 0 && G(mitarbeiter + 0x174) < 4) {
				io_FormatTextBuffer(f.txt164c, 0x1a27, 4);
				d2_ShowModalMessageBox(f.txt164c, 4);
			}
			else {
				zwischen =
					(gm_GetTypeWageBase(
						 (unsigned char*) (*(unsigned short*) (entity + 0x27) * 0x21c + PERSONAL_ADDR_7F4CA0),
						 *entity,
						 -1,
						 1
					 ) *
					 ((double) *(int*) (entity + 0x3d) * 0.01));
				pos_x =
					(gm_GetTypeWageBase(
						 (unsigned char*) (*(unsigned short*) (entity + 0x27) * 0x21c + PERSONAL_ADDR_7F4CA0),
						 *entity,
						 -1,
						 0
					 ) *
					 ((double) *(int*) (entity + 0x3d) * 0.01));
				if (mitarbeiter[9]) {
					io_FormatTextBuffer(
						f.txt9fc,
						0x1a29,
						*(unsigned short*) mitarbeiter,
						(unsigned char) f.row[0x22f] + 0x230,
						zwischen,
						pos_x
					);
				}
				else {
					io_FormatTextBuffer(
						f.txt9fc,
						0x1a28,
						*(unsigned short*) mitarbeiter,
						(unsigned char) f.row[0x22f] + 0x20d,
						zwischen,
						pos_x
					);
				}
				if (d2_ShowModalMessageBox(f.txt9fc, 0) == 0) {
					goto L77c4;
				}
				memset(&f.msg, 0, 0xf8);
				f.msg.type = 0x32;
				f.msg.b36 = 2;
				f.msg.f08 = G(ADDR_7F4CA4 + *(unsigned short*) LOCAL_PLAYER_SLOT_ADDR * 0x21c);
				f.msg.f0c = *(int*) (entity + 1);
				f.msg.f28 = G(ADDR_7F4C00);
				f.msg.f2c = G((int) &gm_GameTimeHour);
				f.msg.f30 = G((int) &gm_GameTimeSliceDword);
				f.msg.w34 = *(short*) PERSONAL_ADDR_7F4C0C;
				f.msg.f58 = G(mitarbeiter + 4);
				cm_SendCopyEntityData(&f.msg);
				p = f.book + 0x228;
				i = 3;
				do {
					d2_SetForm(G(p), 2);
					io_AppendText(str_dollar_C);
					p += 4;
				} while (--i);
				f.auswahl_i = -1;
				f.handle_20 = -1;
			}
			goto L77c4;
		}
	L77c4:;
	}
L77de:
	if (f.radio_gruppe != -1) {
		d2_ClearRadioGroup(f.radio_gruppe);
	}
	cm_BeginPacketFieldDelta((int) entity, G(entity + 1));
	if (f.handle_4c != -1) {
		f.regler_wert = d2_GetControlValue(f.handle_4c);
		cm_AppendPacketFieldDelta(4, 1, 0x41, &f.regler_wert);
	}
	if (f.regler_element != -1) {
		f.regler_wert = d2_GetControlValue(f.regler_element);
		cm_AppendPacketFieldDelta(4, 1, 0x3d, &f.regler_wert);
	}
	cm_RequestChangeAttribute();
	d2_DispatchTutorialInput(0x21, 0, 1, 0);
	d3_CloseBookPagerDialog((int) f.book);
	d3_EndCameraAndUiMode();
}
