#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_worker_overlay.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/txt_text_ids.h"

#include <string.h>

/*
 * Personnel gauges, the cart overlay of the worker page and the three personnel books, in native
 * address order (GOLDTL 0x005b58a0..0x005b9979). They share one file because MSVC 6 only keeps the
 * fields of a local gauge in registers when the functions that receive its address are defined
 * above the caller and take it as a pointer.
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
typedef struct D2_GAUGE {
	int row_x;                    /* +0x00 */
	int row_y;                    /* +0x04 */
	unsigned char* entity_record; /* +0x08 */
	int selection_element;        /* +0x0c */
	int relation_gauge;           /* +0x10 */
	int name_label;               /* +0x14 */
	int value_label;              /* +0x18 */
	int portrait_element;         /* +0x1c */
	unsigned char row_state;      /* +0x20 */
	int role;                     /* +0x24 */
	int extra_element_ids[6];     /* +0x28 */
	int extra_element_ids_b[6];   /* +0x40 */
	int window_id;                /* +0x58 */
} D2_GAUGE;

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

extern char str_empty[];
extern unsigned char* lpGebaeudePROT;
extern char d2_Windows[];
extern WIN* d2_CurrentWindow;
extern int d2_CurrentFormIndex;
extern unsigned short gm_LocalPlayerSlot;
extern unsigned char gm_ActiveTownIndex;
extern char gm_ClientModeFlags;
extern char* gm_MarketEntity;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern int gm_AllEntitiesControllable;
extern int main_LoopFlags;
extern int sv_SelectedBuilding;
extern int io_RightButtonReleased;
extern unsigned char io_LastKeyScancode;

int* d2_OpenJournalBook(unsigned int, int, char, ...);
void d2_UpdatePagedPanel(int*);
void d2_HandleBookPageButton(int*);
void d2_TurnBookPagesForward(int*);
void d2_TurnBookPagesBack(int*);
void d3_CloseBookPagerDialog(int*);
int d2_DispatchTutorialInput(int, int, int, int);
int d2_CanCloseWindowDuringTutorial(void);
#if defined(REBREW_GOLD)
int d2_LoadForm(short, short, char*);
#else
int d2_LoadForm(int, int, char*);
#endif
int d2_SetForm(int, int);
void d2_DestroyForm(int);
void d2_CenterDialogWindows(int);
int d2_GetWindowListItem(int, int, int);
int d2_GetControlValue(int);
int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int image, int window);
void d2_DestroyElement(int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int window);
void d2_SetValueGaugeStepLabels(int slot, int count, ...);
void d2_SetLabelText(int element, char* text);
void d2_SetControlText(int element, char* text);
void d2_SetElementFont(int element, int font_id);
void d2_SetOverlayAnimation(int, int);
int d2_CreateRadioGroup(int, ...);
int d2_ShowModalMessageBox(char*, int);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);
int io_AppendText(char*, ...);
void io_FormatTextBuffer(char*, int, ...);
int main_RunFrameLoop(void*, int);
int gm_FormatEntityTitleAndName(int, unsigned char, int, char*);
char* gm_FindBuildingOwner(BUILDING_RECORD*);
int gm_CalcBuildingRoundBalance(BUILDING_RECORD*, int, BALANCE*);
int gm_CollectBuildingObjectSlots(BUILDING_RECORD*, SLOTS*);
int gm_CheckEntityType(BUILDING_RECORD*);
int gm_ConvertUnitsToAmount(int, unsigned char);
int gm_CheckEntityStock(void*, int, unsigned char);
int gm_AccumulateTyped2(void*);
int gm_GetEntityRelation(int row, int column);
float gm_GetHireWage(unsigned char*, int, int, int);
float gm_GetTypeWageBase(unsigned char*, int, int, int);
float gm_ApplyEntityHealthDelta(unsigned short id, int delta);
int gm_FindHeadIconIndex(char* name);
int gm_CollectEntityCarts(char* a, void** out);
char* gm_StartFilteredEntitySearch(int arg_count, ...);
char* gm_EntityAccumulate(void* entity);
char* he_StartHandlungSearch(int, ...);
char* he_fn_Handlung(void);
int cm_GetCommandStatus(int);
void cm_BeginPacketFieldDelta(void*, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
int cm_RequestChangeAttribute(void);
void cm_SendLogAction(char*);
void cm_RequestMoveCredits(int, int, char, int);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_SendTraceEnd(char*);
void cm_SendCopyEntityData(void*);

/* ADDRESS: GOLDTL 0x005b58a0 */
/* ADDRESS: GOLDDETL 0x005980a0 */
/* ADDRESS: GOLD 0x005aa220 */
/* ADDRESS: GOLDDE 0x005aa0d0 */
void d2_CreateGauge(int x, int y, D2_GAUGE* s)
{
	int i;

	s->selection_element = d2_AddElementToWindow(x, y, 0x5db, d2_CurrentWindowId);
	GUI(s->selection_element).value_05c = 1;
	s->name_label = d2_ShowTxt(x - 0x36, y - 0x11, txt_TextEntries[TXT_NO_ENTITY_NAME], d2_CurrentWindowId);
	GUI(s->name_label).width = 0xa0;
	GUI(s->name_label).value_06c = 1;
	s->value_label = d2_ShowTxt(x - 0x36, y + 0x44, str_empty, d2_CurrentWindowId);
	GUI(s->value_label).width = 0xa0;
	GUI(s->value_label).value_06c = 1;
	s->portrait_element = -1;
	s->relation_gauge = -1;
	s->entity_record = 0;
	s->role = 0;
	s->window_id = d2_CurrentFormIndex;
#ifdef REBREW_GOLD
	s->row_x = x;
	s->row_y = y;
#else
	s->row_y = y;
	s->row_x = x;
#endif
	for (i = 0; i < 6; i++) {
		s->extra_element_ids[i] = -1;
		s->extra_element_ids_b[i] = -1;
	}
}

/* ADDRESS: GOLDTL 0x005b59c0 */
/* ADDRESS: GOLDDETL 0x005981c0 */
/* ADDRESS: GOLD 0x005aa340 */
/* ADDRESS: GOLDDE 0x005aa1f0 */
void d2_UpdateGauge(unsigned char* e, D2_GAUGE* g, int full)
{
	char buf[0x80];
	BUILDING_PROTOTYPE* rec;

	rec = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[**(unsigned char**) (e + 0x16c)];
	d2_SetForm(g->window_id, 3);
	g->portrait_element = d2_AddElementToWindow(g->row_x + 2, g->row_y, *(int*) (e + 0x18c), d2_CurrentWindowId);
	gm_FormatEntityTitleAndName(*(unsigned short*) e, 1, 1, buf);
	d2_SetLabelText(g->name_label, buf);
	GUI(g->name_label).value_06c = 1;
	GUI(g->name_label).width = 0xa0;
	g->relation_gauge =
		d2_AddWindowValueGauge(g->row_x - 8, g->row_y + 0x32, 0x40, 0, 0x64, 0x75, 0x42, d2_CurrentWindowId);
	GUI(g->relation_gauge).disabled = 1;
	g->row_state = 1;
	GUI(g->selection_element).associated_object = (char*) e;
	if (*(int*) (e + 0x174) != 0 && e[0x164] == 0) {
		if (g->entity_record[0x165] == rec->role_230) {
			io_FormatTextBuffer(buf, (int) "%i %s", *(int*) (e + 0x174), 0x1a39);
		}
		else if (g->entity_record[0x165] == rec->role_22f) {
			io_FormatTextBuffer(buf, (int) "%i %s", *(int*) (e + 0x174), 0x1a3a);
		}
		d2_SetLabelText(g->value_label, buf);
		GUI(g->value_label).value_06c = 1;
		GUI(g->value_label).width = 0xa0;
	}
	else if (e[0x164] == 0) {
		if (g->entity_record[0x165] == rec->role_230) {
			io_FormatTextBuffer(buf, (int) "%s", 0x1a3b);
		}
		else if (g->entity_record[0x165] == rec->role_22f) {
			io_FormatTextBuffer(buf, (int) "%s", 0x1a3c);
		}
		d2_SetLabelText(g->value_label, buf);
		GUI(g->value_label).value_06c = 1;
		GUI(g->value_label).width = 0xa0;
	}
	if (full != 0) {
		d2_DrawSegmentedBar(g->row_x, g->row_y + 0x64, e[0x83], 0x4df);
		d2_DrawSegmentedBar(g->row_x, g->row_y + 0x74, e[0x82], 0x4df);
	}
	if (g->relation_gauge != -1) {
		d2_SetElementValue(
			g->relation_gauge,
			0,
			0x64,
			(int) ((float) ((gm_GetEntityRelation(gm_LocalPlayerSlot, *(unsigned short*) g->entity_record) + 128.0) *
							100.0) /
				   255.0)
		);
	}
}

/* ADDRESS: GOLDTL 0x005b5c70 */
/* ADDRESS: GOLDDETL 0x00598470 */
/* ADDRESS: GOLD 0x005aa600 */
/* ADDRESS: GOLDDE 0x005aa4b0 */
void d2_ClearGauge(D2_GAUGE* gauge)
{
	int i;

	if (gauge->portrait_element != -1) {
		d2_DestroyElement(gauge->portrait_element);
		gauge->portrait_element = -1;
	}
	if (gauge->relation_gauge != -1) {
		d2_DestroyElement(gauge->relation_gauge);
		gauge->relation_gauge = -1;
	}
	for (i = 0; i < 6; i++) {
		if (gauge->extra_element_ids[i] != -1) {
			d2_DestroyElement(gauge->extra_element_ids[i]);
			gauge->extra_element_ids[i] = -1;
		}
		if (gauge->extra_element_ids_b[i] != -1) {
			d2_DestroyElement(gauge->extra_element_ids_b[i]);
			gauge->extra_element_ids_b[i] = -1;
		}
	}
}

/* ADDRESS: GOLDTL 0x005b5ce0 */
/* ADDRESS: GOLDDETL 0x005984e0 */
/* ADDRESS: GOLD 0x005aa670 */
/* ADDRESS: GOLDDE 0x005aa520 */
void d2_PopulateBookActionGauge(char* e, D2_GAUGE* g, int a3, int a4)
{
	char buf[0x100];
	char* p;
	char* src;
	char* dst;

	p = he_StartHandlungSearch(2, 0, a3, 3, *(int*) (e + 1));
	if (p != 0 && *(int*) (p + a4 * 4 + 0xb0) != 0) {
		src = txt_TextEntries[6692];
		dst = buf;
		while ((*dst++ = *src++) != 0) {
		}
		g->row_state = 2;
		d2_SetLabelText(g->name_label, buf);
		GUI(g->name_label).width = 0xa0;
		GUI(g->name_label).height = 0x28;
		g->row_state = 2;
		return;
	}
	if (g->entity_record != 0 && g->entity_record[8] != 0) {
		gm_FormatEntityTitleAndName(*(unsigned short*) g->entity_record, 1, 1, buf);
		d2_SetLabelText(g->name_label, buf);
		GUI(g->name_label).value_06c = 1;
		GUI(g->name_label).width = 0xa0;
		g->row_state = 1;
		return;
	}
	d2_ClearGauge(g);
	src = txt_TextEntries[TXT_NO_ENTITY_NAME];
	dst = buf;
	while ((*dst++ = *src++) != 0) {
	}
	g->row_state = 0;
	d2_SetLabelText(g->name_label, buf);
	GUI(g->name_label).width = 0xa0;
	GUI(g->name_label).height = 0x28;
	d2_SetLabelText(g->value_label, "");
	g->row_state = 0;
	GUI(g->selection_element).associated_object = 0;
}

/* ADDRESS: GOLDTL 0x005b5eb0 */
/* ADDRESS: GOLDDETL 0x005986b0 */
/* ADDRESS: GOLD 0x005aa850 */
/* ADDRESS: GOLDDE 0x005aa700 */
void d2_InitWorkerOverlaySlots(char* window_context, char* building)
{
	int worker_icons[4];
	char label_text[512];
	int i;
	char* display_entity;
	int element_id;
	char* cart;

	d2_WorkerOverlay.count = 0;
	for (i = 0; i < 3; i++) {
		d2_WorkerOverlay.buttons[i] = -1;
		d2_WorkerOverlay.labels[i] = -1;
	}
	d2_SetForm(*(int*) (window_context + 0x234), 1);
	io_AppendText("$C");
	io_AppendText((char*) 0x1a1f);
	d2_SetForm(*(int*) (window_context + 0x234), 3);
	d2_WorkerOverlay.count = gm_CollectEntityCarts(building, (void**) d2_WorkerOverlay.carts);
	if (d2_WorkerOverlay.count > 3) {
		d2_WorkerOverlay.count = 3;
	}
	for (i = 0; i < d2_WorkerOverlay.count; i++) {
		worker_icons[0] = gm_FindHeadIconIndex("arbeiter_MANN");
		worker_icons[1] = gm_FindHeadIconIndex("handwerker_MANN");
		worker_icons[2] = gm_FindHeadIconIndex("handwerker2_MANN");
		worker_icons[3] = gm_FindHeadIconIndex("handwerker3_MANN");
		d2_AddElementToWindow(0xe, i * 0x6e + 8, 0x5db, d2_CurrentWindowId);
		d2_AddElementToWindow(
			0x10,
			i * 0x6e + 10,
			worker_icons[*(int*) (d2_WorkerOverlay.carts[i] + 2) & 3] + 0x639,
			d2_CurrentWindowId
		);
		d2_AddElementToWindow(0x50, i * 0x78, *(unsigned short*) d2_WorkerOverlay.carts[i] + 0x4b1, d2_CurrentWindowId);
		cart = d2_WorkerOverlay.carts[i];
		if (*(int*) (cart + 0x24) != 0) {
			display_entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (*(int*) (cart + 0x24) + 0xb4));
			if (display_entity != 0) {
				io_FormatTextBuffer(label_text, 0x1a3e, display_entity);
			}
		}
		else {
			display_entity = gm_EntityAccumulate(cart);
			if (*display_entity == 'D') {
				display_entity = gm_MarketEntity;
			}
			io_FormatTextBuffer(label_text, 0x1a3e, display_entity);
		}
		element_id = d2_ShowTxt(0, i * 0x78 + 0x48, label_text, d2_CurrentWindowId);
		d2_WorkerOverlay.labels[i] = element_id;
		d2_SetElementFont(element_id, 0x56);
		if (building != display_entity) {
			element_id = d2_AddElementToWindow(0, i * 0x78 + 0x5a, 5, d2_CurrentWindowId);
			d2_WorkerOverlay.buttons[i] = element_id;
			((D2_GUI_CONTROL*) d2_Controls)[element_id].value_05c = 1;
			((D2_GUI_CONTROL*) d2_Controls)[d2_WorkerOverlay.buttons[i]].associated_object = display_entity;
			d2_SetElementFont(d2_WorkerOverlay.buttons[i], 0x56);
			d2_SetControlText(d2_WorkerOverlay.buttons[i], txt_TextEntries[0x1a3d]);
			((D2_GUI_CONTROL*) d2_Controls)[d2_WorkerOverlay.buttons[i]].flags_1d0 = 3;
		}
	}
}

D2_WORKER_OVERLAY d2_WorkerOverlay;

/* ADDRESS: GOLDTL 0x005b6130 */
/* ADDRESS: GOLDDETL 0x00598930 */
/* ADDRESS: GOLD 0x005aaaf0 */
/* ADDRESS: GOLDDE 0x005aa9a0 */
void d2_UpdateWorkerOverlaySlots(int book_window, int current_building)
{
	char label_text[512];
	int i;
	char* display_entity;
	int element_id;

	for (i = 0; i < d2_WorkerOverlay.count; i++) {
		if (*(int*) (d2_WorkerOverlay.carts[i] + 0x24) != 0) {
			display_entity =
				gm_StartFilteredEntitySearch(1, 1, *(int*) (*(int*) (d2_WorkerOverlay.carts[i] + 0x24) + 0xb4));
			if (display_entity != 0) {
				io_FormatTextBuffer(label_text, 0x1a3e, display_entity);
			}
		}
		else {
			display_entity = gm_EntityAccumulate(d2_WorkerOverlay.carts[i]);
			if (*display_entity == 'D') {
				display_entity = gm_MarketEntity;
			}
			io_FormatTextBuffer(label_text, 0x1a3f, display_entity);
		}
		if (d2_WorkerOverlay.labels[i] != -1) {
			d2_SetLabelText(d2_WorkerOverlay.labels[i], label_text);
			if ((char*) current_building != display_entity && d2_WorkerOverlay.buttons[i] == -1) {
				element_id = d2_AddElementToWindow(0, i * 0x78 + 0x5a, 5, d2_CurrentWindowId);
				d2_WorkerOverlay.buttons[i] = element_id;
				((D2_GUI_CONTROL*) d2_Controls)[element_id].value_05c = 1;
				((D2_GUI_CONTROL*) d2_Controls)[d2_WorkerOverlay.buttons[i]].associated_object = display_entity;
				d2_SetElementFont(d2_WorkerOverlay.buttons[i], 0x56);
				((D2_GUI_CONTROL*) d2_Controls)[d2_WorkerOverlay.buttons[i]].flags_1d0 = 3;
			}
			if (d2_WorkerOverlay.buttons[i] != -1) {
				d2_SetControlText(d2_WorkerOverlay.buttons[i], txt_TextEntries[0x1a3d]);
			}
		}
	}
	if (((char*) book_window)[0x270] == 2 && d2_DialogButtonAction == 5) {
		for (i = 0; i < 3; i++) {
			if (d2_WorkerOverlay.buttons[i] != -1 && d2_CurrentElementId == d2_WorkerOverlay.buttons[i]) {
				d2_EnterBuildingObjekt(
					((D2_GUI_CONTROL*) d2_Controls)[d2_WorkerOverlay.buttons[i]].associated_object,
					-1,
					str_empty
				);
			}
		}
	}
}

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
	D2_GAUGE meister = {0};
	BALANCE bilanz;
	char name_text[0x60];
	D2_GAUGE zeilen[12];
	SLOTS slots;
	char zahl_b[0x60];
	char zahl_a[0x60];
	char text_a[0x200];
	char text_b[0x400];
	D2_GAUGE alte_zeilen[12];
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
	unsigned char* meister_person;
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
		element = d2_ShowTxt(
			(short) meister.row_x - 0x38,
			(short) (meister.row_y - 0x20),
			txt_TextEntries[6701],
			d2_CurrentWindowId
		);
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
				meister.entity_record = (unsigned char*) besitzer;
				d2_UpdateGauge((unsigned char*) besitzer, &meister, 0);
			}
			else if ((besitzer == 0 || besitzer[8] == 0) && meister.portrait_element != -1) {
				meister.entity_record = 0;
				d2_ClearGauge(&meister);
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
							zeiger = (char*) zeilen[zahlung].entity_record;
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
						zeiger = (char*) meister.entity_record;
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
						handle_c = -1;
						handle_b = -1;
						handle_d = -1;
						meister_b = -1;
						meister.row_state = 2;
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
						if (zeilen[belegt].entity_record == (unsigned char*) &ENTITY(slots.workers[k * 12 + slot])) {
							break;
						}
					}
					if (belegt >= anzahl) {
						for (frei = 0; frei < anzahl; frei++) {
							if (zeilen[frei].entity_record == 0) {
								person = &ENTITY(slots.workers[k * 12 + slot]);
								zeilen[frei].entity_record = (unsigned char*) person;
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
				d2_ClearGauge(&zeilen[alt]);
			}
		}

		zeiger = he_StartHandlungSearch(2, 0, 6, 3, gebaeude->entity_id.s32);
		for (i = 0; i < anzahl; i++) {
			person = (ENTITY_RECORD*) zeilen[i].entity_record;
			if (person != 0) {
				if (zeilen[i].portrait_element == -1) {
					d2_UpdateGauge((unsigned char*) person, &zeilen[i], 0);
				}
			}
			else {
				d2_PopulateBookActionGauge((char*) gebaeude, &zeilen[i], 6, i);
			}
		}
		d2_PopulateBookActionGauge((char*) gebaeude, &meister, 7, 0);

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
					zeiger = (char*) zeilen[i].entity_record;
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
				zeiger = (char*) zeilen[auswahl].entity_record;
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
	D2_GAUGE zeilen[12];
	char name_text[0x60];
	char arbeiter_text[0x80];
	char default_text[0x80];
	char zahl_text[0x80];
	SLOTS slots;
	char zahl_b[0x60];
	char zahl_a[0x60];
	char text_buf[0x400];
	D2_GAUGE alte_zeilen[12];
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
		(int) "Buch",
		4,
		"Buch\\Soeldnerbuch_1",
		"Buch\\Personalbuch_2",
		"Buch\\Personalbuch_3",
		"Buch\\Personalbuch_4"
	);
	d2_UpdatePagedPanel(fenster);
	gm_FormatEntityTitleAndName(*(unsigned short*) (gebaeude + 0x27), 1, 2, zahl_a);
	gm_FormatEntityTitleAndName(*(unsigned short*) (gebaeude + 0x25), 1, 2, zahl_b);
	zeiger = gm_FindBuildingOwner((BUILDING_RECORD*) gebaeude);
	if (zeiger == 0) {
		strcpy(name_text, txt_TextEntries[TXT_NO_ENTITY_NAME]);
	}
	else {
		gm_FormatEntityTitleAndName(*(unsigned short*) zeiger, 1, 1, name_text);
	}
	d2_SetForm(fenster[0x8a], 3);
	io_AppendText("$7A");
	io_AppendText("$6A");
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
		io_AppendText("%s %i", 0x1a37, buchseite + 1);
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
		zeilen[i].name_label = d2_ShowTxt(x - 0x36, y - 0x11, txt_TextEntries[TXT_NO_ENTITY_NAME], d2_CurrentWindowId);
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
							cm_SendLogAction("pay_worker");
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
							cm_SendTraceEnd("pay_worker");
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
		slot_zahl = gm_CollectBuildingObjectSlots((BUILDING_RECORD*) gebaeude, &slots);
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
				strcpy(arbeiter_text, txt_TextEntries[6692]);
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
				strcpy(default_text, txt_TextEntries[TXT_NO_ENTITY_NAME]);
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
					if (gm_CheckEntityType((BUILDING_RECORD*) gebaeude) != 0) {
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
				if (d2_ShowModalMessageBox(txt_TextEntries[TXT_FIRE_WORKER_CONFIRM], 1) != 0) {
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

/* ADDRESS: GOLDTL 0x005b8760 */
/* ADDRESS: GOLDDETL 0x0059af60 */
/* ADDRESS: GOLD 0x005ad150 */
/* ADDRESS: GOLDDE 0x005ad000 */
int d2_RunBonusAmountDialog(void)
{
	int bonus_amount = 0;
	int loop_argument = main_LoopFlags;
	int dialog_value;
	int saved_loop_flags;
	int form_id, control_id;

	saved_loop_flags = loop_argument;
	if (!gm_CheckEntityStock(&ENTITY(gm_LocalPlayerSlot), 0x140, gm_ActiveTownIndex)) {
		return 0;
	}

	form_id = d2_LoadForm(0, 0, "misc\\Messagebox");
	dialog_value = io_AppendText((char*) 0x4141, gm_ActiveTownIndex);
	control_id = d2_GetWindowListItem(form_id, 0, dialog_value);
	dialog_value = gm_AccumulateTyped2(&ENTITY(gm_LocalPlayerSlot));
	if (dialog_value >= 0x12c0) {
		dialog_value = 0x12c0;
	}
	dialog_value = dialog_value / 32;
	d2_SetElementValue(control_id, 0xa, dialog_value, 0xa);
	d2_CenterDialogWindows(form_id);

	if (main_RunFrameLoop((void*) d2_RunBonusAmountDialog, loop_argument) == 0) {
		goto done;
	}

	for (;;) {
		loop_argument = 1;
		dialog_value = *&d2_DialogButtonAction;
		if (
			dialog_value !=
#if defined(REBREW_GOLD)
			0
#else
			2
#endif
		) {
			if (dialog_value == loop_argument) {
				goto c1;
			}
			if (io_LastKeyScancode != loop_argument) {
				goto after;
			}
		c1:
			*&d2_DialogCloseRequested = loop_argument;
			bonus_amount = 0;
			goto after;
		}
		d2_ShowModalMessageBox(txt_TextEntries[16706], 4);
		*&d2_DialogCloseRequested = loop_argument;
		bonus_amount = d2_GetControlValue(control_id);
	after:
		if (*&io_RightButtonReleased) {
			*&d2_DialogCloseRequested = loop_argument;
		}
		if (!main_RunFrameLoop((void*) d2_RunBonusAmountDialog, saved_loop_flags)) {
			break;
		}
	}

done:
	d2_DestroyForm(form_id);
	return bonus_amount;
}

/* ADDRESS: GOLDTL 0x005b88b0 */
/* ADDRESS: GOLD 0x005ad2a0 */
/* ADDRESS: GOLDDE 0x005ad150 */
/* ADDRESS: GOLDDETL 0x0059b0b0 */
void d2_RunPersonalbuchDialog(char* gebaeude, char* objekt_name)
{
	int i;
	int seite;
	int* iterator;
	int* fenster;
	int handle_a;
	int auswahl;
	int x;
	int y;
	int hoehe;
	int breite;
	int radio_gruppe;
	int handle_f;
	unsigned char* typ;
	int slot_zahl;
	int handle_d;
	int handle_e;
	D2_GAUGE meister;
	MSG nachricht;
	D2_GAUGE zeilen[12];
	char name_text[0x60];
	char zahl_text[0x80];
	char arbeiter_text[0x80];
	char default_text[0x80];
	SLOTS slots;
	char zahl_a[0x60];
	char zahl_b[0x60];
	char text_a[0x200];
	char text_b[0x400];
	D2_GAUGE alte_zeilen[12];
	int spalte;
	int anzahl;
	int j;
	int zeile;
	int betrag;
	int anteil;
	int drittel;
	int lohn;
	int beziehung;
	int slot;
	int belegt;
	int frei;
	int alt;
	int extra;
	int buchseite;
	int leer;
	char* zeiger;
	char* besitzer;
	unsigned char* person;
	WIN* win;

	slot_zahl = 0;
	handle_a = -1;
	auswahl = -1;
	radio_gruppe = -1;
	handle_f = -1;
	handle_d = -1;
	typ = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[((unsigned char*) gebaeude)[0]];
	fenster = d2_OpenJournalBook(
		(int) objekt_name,
		(int) "Buch",
		4,
		"Buch\\Soeldnerbuch_1",
		"Buch\\Personalbuch_2",
		"Buch\\Personalbuch_3",
		"Buch\\Personalbuch_4"
	);
	d2_UpdatePagedPanel(fenster);
	gm_FormatEntityTitleAndName(*(unsigned short*) (gebaeude + 0x27), 1, 2, zahl_b);
	gm_FormatEntityTitleAndName(*(unsigned short*) (gebaeude + 0x25), 1, 2, zahl_a);
	zeiger = gm_FindBuildingOwner((BUILDING_RECORD*) gebaeude);
	if (zeiger == 0) {
		strcpy(name_text, txt_TextEntries[TXT_NO_ENTITY_NAME]);
	}
	else {
		gm_FormatEntityTitleAndName(*(unsigned short*) zeiger, 1, 1, name_text);
	}
	d2_SetForm(fenster[0x8a], 3);
	io_AppendText("$7A");
	io_AppendText("$6A");
	handle_e = d2_GetWindowListItem(fenster[0x8a], 3, io_AppendText((char*) 0x413e));
	d2_SetForm(fenster[0x8a], 3);
	for (buchseite = 0; buchseite < 4; buchseite++) {
		d2_SetForm(fenster[0x8a + buchseite], 1);
		io_AppendText((char*) 0x413d);
		if (buchseite == 0) {
			d2_SetForm(fenster[0x8a], 5);
		}
		else {
			d2_SetForm(fenster[0x8a + buchseite], 4);
		}
		io_AppendText("%s %i", 0x4143, buchseite + 1);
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
		zeilen[i].name_label = d2_ShowTxt(x - 0x36, y - 0x11, txt_TextEntries[TXT_NO_ENTITY_NAME], d2_CurrentWindowId);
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

	d2_SetForm(fenster[0x8a], 3);
	d2_CreateGauge(d2_CurrentWindow->w / 2 - 0x18, 0x20, &meister);
	i = d2_ShowTxt(meister.row_x, meister.row_y - 0x20, txt_TextEntries[6701], d2_CurrentWindowId);
	GUI(i).value_06c = 1;
	GUI(i).width = 0x64;
	d2_InitWorkerOverlaySlots((char*) fenster, (char*) gebaeude);
	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop((void*) d2_RunPersonalbuchDialog, 0x677c7)) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		d2_UpdatePagedPanel(fenster);
		d2_HandleBookPageButton(fenster);
		d2_UpdateWorkerOverlaySlots((int) fenster, (int) gebaeude);
		if (io_LastKeyScancode == 0xcd) {
			d2_TurnBookPagesForward(fenster);
		}
		if (io_LastKeyScancode == 0xcb) {
			d2_TurnBookPagesBack(fenster);
		}
		if (*(char*) &fenster[0x9c] == 0) {
			if (d2_DialogButtonAction != -1 && d2_CurrentElementId == handle_e && slot_zahl != 0) {
				betrag = d2_RunBonusAmountDialog();
				if (betrag != 0) {
					anteil = betrag / slot_zahl;
					drittel = betrag / slot_zahl / 3;
					if (gm_CheckEntityStock(
							&ENTITY(gm_LocalPlayerSlot),
							gm_ConvertUnitsToAmount(betrag, gm_ActiveTownIndex),
							gm_ActiveTownIndex
						)) {
						for (i = 0; i < anzahl; i++) {
							if (zeilen[i].entity_record != 0) {
								cm_SendLogAction("pay_worker");
								cm_RequestMoveCredits(
									*(int*) (zeilen[i].entity_record + 4),
									-1,
									gm_ActiveTownIndex,
									gm_ConvertUnitsToAmount(anteil, gm_ActiveTownIndex)
								);
								cm_RequestCopyEntityData(
									ENTITY(gm_LocalPlayerSlot).entity_id,
									*(int*) (zeilen[i].entity_record + 4),
									drittel,
									0
								);
								cm_SendTraceEnd("pay_worker");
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
			besitzer = gm_FindBuildingOwner((BUILDING_RECORD*) gebaeude);
			if (besitzer != 0 && *(unsigned short*) besitzer != gm_LocalPlayerSlot && besitzer[8] != 0 &&
				meister.portrait_element == -1) {
				meister.entity_record = (unsigned char*) besitzer;
				d2_UpdateGauge((unsigned char*) besitzer, &meister, 0);
			}
			else if ((besitzer == 0 || besitzer[8] == 0) && meister.portrait_element != -1) {
				meister.entity_record = 0;
				d2_ClearGauge(&meister);
				handle_a = -1;
			}
			if (d2_DialogButtonAction != -1 && d2_CurrentElementId == meister.selection_element &&
				meister.selection_element != -1) {
				for (j = 0; j < 3; j++) {
					d2_SetForm(fenster[0x8a + j], 2);
					io_AppendText(str_dollar_C);
				}
				handle_a = -1;
				auswahl = i;
				person = meister.entity_record;
				if (person == 0 && meister.row_state != 2) {
					lohn = (int) gm_GetHireWage(
						(unsigned char*) &ENTITY(*(unsigned short*) (gebaeude + 0x27)),
						((unsigned char*) gebaeude)[0],
						0,
						-1
					);
					d2_SetForm(meister.window_id, 2);
					handle_d = d2_GetWindowListItem(
						meister.window_id,
						2,
						io_AppendText((char*) 0x1a22, lohn, typ[0x223] + 0x130)
					);
				}
				else if (meister.row_state == 1) {
					d2_SetForm(meister.window_id, 2);
					io_AppendText(str_dollar_C);
					handle_f = d2_GetWindowListItem(
						meister.window_id,
						2,
						io_AppendText((char*) 0x1a21, *(unsigned short*) person)
					);
				}
			}
			if (d2_DialogButtonAction != -1 && handle_d == d2_CurrentElementId && besitzer == 0) {
				zeiger = he_StartHandlungSearch(2, 0, 7, 3, *(int*) (gebaeude + 1));
				while (zeiger != 0) {
					if (zeiger[0xac] == 0) {
						goto hire_done;
					}
					zeiger = he_fn_Handlung();
				}
				memset(&nachricht, 0, sizeof(nachricht));
				nachricht.type = 7;
				nachricht.owner_entity_id = ENTITY(gm_LocalPlayerSlot).entity_id;
				nachricht.building_entity_id = *(int*) (gebaeude + 1);
				nachricht.b36 = 1;
				nachricht.f28 = gm_GameTime;
				nachricht.f2c = gm_GameTimeHour;
				nachricht.f30 = gm_GameTimeSliceDword;
				nachricht.w34 = gm_GameTimeTailWord;
				nachricht.row_action_flags[0] = 1;
				if (gm_CheckEntityType((BUILDING_RECORD*) gebaeude) != 0) {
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
					((BUILDING_PROTOTYPE*) lpGebaeudePROT)[((unsigned char*) gebaeude)[0]].worker_kind[0] + 0x130
				);
				d2_ShowModalMessageBox(text_a, 0);
			}
		}
	hire_done:
		if (d2_DialogButtonAction != -1 && handle_f == d2_CurrentElementId && meister.entity_record != 0) {
			if (d2_ShowModalMessageBox(txt_TextEntries[TXT_FIRE_WORKER_CONFIRM], 1) != 0) {
				for (j = 0; j < 3; j++) {
					d2_SetForm(fenster[0x8a + j], 2);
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
				*(int*) &nachricht.b58 = *(int*) (meister.entity_record + 4);
				cm_SendCopyEntityData(&nachricht);
				for (j = 0; j < 3; j++) {
					d2_SetForm(fenster[0x8a + j], 2);
					io_AppendText(str_dollar_C);
				}
				handle_a = -1;
				handle_f = -1;
				auswahl = -1;
			}
		}

		memcpy(alte_zeilen, zeilen, sizeof(zeilen));
		for (leer = 0; leer < anzahl; leer++) {
			zeilen[leer].entity_record = 0;
		}
		slot_zahl = gm_CollectBuildingObjectSlots((BUILDING_RECORD*) gebaeude, &slots);
		for (slot = 0; slot < 12; slot++) {
			if (slots.workers[slot + 12] != 0xffff && ENTITY(slots.workers[slot + 12]).stat_category == 0) {
				for (belegt = 0; belegt < anzahl; belegt++) {
					if (zeilen[belegt].entity_record == (unsigned char*) &ENTITY(slots.workers[slot + 12])) {
						break;
					}
				}
				if (belegt >= anzahl) {
					for (frei = 0; frei < anzahl; frei++) {
						if (zeilen[frei].entity_record == 0) {
							zeilen[frei].entity_record = (unsigned char*) &ENTITY(slots.workers[slot + 12]);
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
					d2_SetElementValue(
						zeilen[i].relation_gauge,
						0,
						0x64,
						(int) (((beziehung + 128.0) * 100.0) / 255.0)
					);
				}
			}
			else if (zeiger != 0 && zeiger[0xac] == 0x13 && ((int*) (zeiger + 0xb0))[i] != 0) {
				strcpy(arbeiter_text, txt_TextEntries[6692]);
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
				strcpy(default_text, txt_TextEntries[TXT_NO_ENTITY_NAME]);
				zeilen[i].row_state = 0;
				d2_SetLabelText(zeilen[i].name_label, default_text);
				GUI(zeilen[i].name_label).width = 0xa0;
				GUI(zeilen[i].name_label).height = 0x28;
				d2_SetLabelText(zeilen[i].value_label, str_empty);
			}
		}

		if (handle_a != -1 && auswahl != -1 && zeilen[auswahl].entity_record == 0) {
			auswahl = -1;
			handle_a = -1;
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
					auswahl = i;
					handle_a = -1;
					if (zeilen[i].entity_record != 0 && zeilen[i].row_state == 1) {
						d2_SetForm(zeilen[i].window_id, 2);
						io_AppendText(str_dollar_C);
						handle_a = d2_GetWindowListItem(
							zeilen[i].window_id,
							2,
							io_AppendText((char*) 0x413f, *(unsigned short*) zeilen[i].entity_record)
						);
					}
				}
			}
			if (d2_CurrentElementId == handle_a && auswahl != -1) {
				io_FormatTextBuffer(text_b, 0x4140, *(unsigned short*) zeilen[auswahl].entity_record);
				if (d2_ShowModalMessageBox(text_b, 1) != 0) {
					for (j = 0; j < 3; j++) {
						d2_SetForm(fenster[0x8a + j], 2);
						io_AppendText(str_dollar_C);
					}
					gm_ApplyEntityHealthDelta(*(unsigned short*) zeilen[auswahl].entity_record, -1000);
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
