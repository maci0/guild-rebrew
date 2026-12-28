/* clang-format off */
#include "Develop/DieGildeAddOn/game/offer.h"
#include "Units/units_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_worker_overlay.h"
#include "Develop/Units/d3/d3_object.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d3/client_scene_transform.h"
#include <stdlib.h>
#include "Develop/DieGildeAddOn/command/command_ids.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d2.v1/d2_form_window.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/aemter.h"
#include <stdio.h>
#include <math.h>
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/Units/d2.v1/d2_win_view.h"
#include <stdarg.h>
#include "Develop/Units/d2.v1/crime_description.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_35.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/bard_event.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/DieGildeAddOn/game/client_placement.h"
#include "Develop/Units/d3/d3_object_view.h"
#include "Develop/DieGildeAddOn/game/plant_record.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/d2.v1/d2_training_rows.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/entity.h"
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/command/cm_change_player_identity_cmd.h"
#endif
/* clang-format on */
#if defined(REBREW_GOLD)
#define ACCEPT_ACTION 0
#define SOELDNER_MESSAGE ((int) txt_TextTable.txt_TextEntries[TXT_SOELDNER_MESSAGE])
#define TALENTE_WINDOW_WIDTH ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].width
#define BARD_WINDOW_STRIDE 0x3c4
#define FEST_PLAYER_TABLE ((int) spiel_ActorSlots.gm_EntitySlotTable)
#define CURRENT_WINDOW_HEIGHT (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->height)
#define PREVIEW_FLAGS (*(unsigned char*) (preview_object + 0x212))
#define PREVIEW_FLAG 2
#define FLOOR_TEXTURE_NAMES 0x1a64
#define WINDOW_FONTS ((short*) ((char*) d2_FramePool.d2_Windows + 0x27c))
#define WINDOW_FADE_OFFSET 0x394
#else
#define ACCEPT_ACTION 2
#define SOELDNER_MESSAGE ((int) txt_TextTable.txt_TextEntries[TXT_SOELDNER_MESSAGE])
#define TALENTE_WINDOW_WIDTH ((struct s_1015f4c*) ((char*) &d2_FramePool.d2_Windows + 0xc))[d2_CurrentWindowId].x
#define BARD_WINDOW_STRIDE 0x3cc
#define FEST_PLAYER_TABLE ((int) ((char*) (&spiel_ActorSlots.gm_EntitySlotTable)))
#define CURRENT_WINDOW_HEIGHT (*(int*) ((char*) d2_CurrentWindow + 0x10))
#define PREVIEW_FLAGS ((D3_OBJECT_VIEW_TL*) preview_object)->zusatz_flag.u8
#define PREVIEW_FLAG 0x80
#define FLOOR_TEXTURE_NAMES 0x7e24
#define WINDOW_FONTS ((int*) ((char*) &d2_FramePool.d2_Windows + 0x28c))
#define WINDOW_FADE_OFFSET 0x3a4
#endif
char* gm_LookupSpecialObject(int id);

#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLD)
OFFICE_SLOT amt_CollectedSlots[6] = {0};
#endif
char* d2_InventoryPanelEntity = 0;
unsigned char cm_LastCartEscortCount = 0;
int g_6f2f68 = 0;
int g_6f2f6c = 0;
int g_6f2f70 = 0;
unsigned short g_6f2f74 = 0;
int g_6f2f78 = 0;
int d2_TrainingRowCount = 0;
int d2_PlayerStatsBuildingCount = 0;
int d2_PlayerStatsActiveTab = 0;

#if defined(REBREW_GOLDDETL)
void gm_AddTime(pos14_7f4c00*, int, int, int);
void gm_CalcEntityInventoryStats(char*, char*);
#endif

/* --- gm_PickUniqueOfferId.c --- */

unsigned short gm_RandomMod(unsigned short);

/* ADDRESS: GOLDTL 0x005b5660 */
/* ADDRESS: GOLDDETL 0x00597e60 */
/* ADDRESS: GOLDDE 0x005a9e90 */
unsigned short gm_PickUniqueOfferId(int count, unsigned short* ids)
{
	int offer_index;
	int i;
	int duplicate;
	int remaining;
	Offer* offer;

	offer_index = gm_RandomMod(gm_SpecialObjectOfferCount);
	remaining = gm_SpecialObjectOfferCount;
	while (remaining) {
		offer = &gm_SpecialObjectOffers[offer_index];
		duplicate = 0;
		for (i = 0; i < count; i++) {
			if (ids[i] == offer->id) {
				duplicate = 1;
				break;
			}
		}
		if (!duplicate) {
			return offer->id;
		}
		/* Reload the stack counter before signed division. */
		remaining = *(volatile int*) &remaining - 1;
		offer_index = (offer_index + 1) % gm_SpecialObjectOfferCount;
	}
	return 0;
}

/* --- gm_PickRandomOfferId.c --- */

/* ADDRESS: GOLDDETL 0x00597ee0 */
/* ADDRESS: GOLDDE 0x005a9f10 */
unsigned short gm_PickRandomOfferId(int lo, int hi)
{
	int r;
	int n;
	int k;
	Offer* o;

	r = gm_RandomMod(gm_SpecialObjectOfferCount);
	n = gm_SpecialObjectOfferCount;
	k = n;
	while (k != 0) {
		o = &gm_SpecialObjectOffers[r];
		if (o->textId >= lo && o->textId <= hi) {
			return o->id;
		}
		k--;
		r = (r + 1) % n;
	}
	return 0;
}

/* --- d2_PromptSoeldnerAmountDialog.c --- */

typedef struct {
	char pad[0x21c];
} Player;
/* SIZE 0x21c */

int gm_CheckEntityStock(void*, int, char);
int d2_LoadForm(D2_COORD, D2_COORD, char*);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int gm_AccumulateTyped2(void*);
int main_RunFrameLoop(void*, int);
int d2_ShowModalMessageBox(int, int);
int d2_GetControlValue(int);

/* ADDRESS: GOLDDETL 0x00597f50 */
/* ADDRESS: GOLD 0x005aa0d0 */
/* ADDRESS: GOLDDE 0x005a9f80 */
int d2_PromptSoeldnerAmountDialog(void)
{
	int timer;
	int r;
	int dlg;
	int ctl;
	int v;

	r = 0;
	timer = hud_State.main_LoopFlags;
	if (gm_CheckEntityStock(
			((Player*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]),
			0x140,
			((char) gm_ActiveTownIndex)
		) == 0) {
		return 0;
	}
	dlg = d2_LoadForm(0, 0, "misc\\Messagebox");
	ctl = d2_GetWindowListItem(dlg, 0, io_AppendText((char*) (0x1a34), (unsigned char) ((char) gm_ActiveTownIndex)));
	v = gm_AccumulateTyped2(
		((Player*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot])
	);
	if (v >= 0x12c0) {
		v = 0x12c0;
	}
	d2_SetElementValue(ctl, 0xa, v / 32, 0xa);
	d2_CenterDialogWindows(dlg);
	if (main_RunFrameLoop((void*) d2_PromptSoeldnerAmountDialog, timer) != 0) {
		do {
			if (d2_MouseInputTables.d2_DialogButtonAction != ACCEPT_ACTION) {
				if (d2_MouseInputTables.d2_DialogButtonAction == 1 || io_LastKeyCode == 1) {
					d2_DialogCloseRequested = 1;
					r = 0;
				}
			}
			else {
				d2_ShowModalMessageBox((int) SOELDNER_MESSAGE, 4);
				d2_DialogCloseRequested = 1;
				r = d2_GetControlValue(ctl);
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d2_PromptSoeldnerAmountDialog, timer) != 0);
	}
	d2_DestroyForm(dlg);
	return r;
}

/* --- d2_gauge_controls.c --- */

/*
 * Personnel gauges, the cart overlay of the worker page and the three personnel books, in native
 * address order (GOLDTL 0x005b58a0..0x005b9979). They share one file because MSVC 6 only keeps the
 * fields of a local gauge in registers when the functions that receive its address are defined
 * above the caller and take it as a pointer.
 *
 * The order of three register reloads in d2_ShowPersonalbuch (GOLDTL 0x005b6cb7) depends on the
 * number of names declared above it, modulo 64.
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
	pos14_7f4c00 time; /* +0x28 */
	char b36;          /* +0x36 */
	char pad37[0x58 - 0x37];
	char b58; /* +0x58 */
	char b59; /* +0x59 */
	char pad5a[0x5c - 0x5a];
	int row_action_flags[12]; /* +0x5c */
	int f8c;                  /* +0x8c */
	char pad90[0xf8 - 0x90];
} INV_MSG;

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

#define GUI(i) (((D2_GUI_CONTROL*) d2_GuiElementTable)[i])
#define ENTITY(i) (((ENTITY_RECORD*) ((char*) (&spiel_ActorSlots.gm_EntitySlotTable)))[i])

extern WIN* d2_CurrentWindow;
#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
#endif

int* d2_OpenJournalBook(unsigned int, int, char, ...);
void d2_UpdatePagedPanel(int*);
void d2_HandleBookPageButton(int*);
void d2_TurnBookPagesForward(int*);
void d2_TurnBookPagesBack(int*);
void d3_CloseBookPagerDialog(int*);
int d2_DispatchTutorialInput(int, int, int, int);
int d2_CanCloseWindowDuringTutorial(void);
#if !defined(REBREW_GOLD)
#if !defined(REBREW_GOLDDETL)
int d2_LoadForm(D2_COORD, D2_COORD, char*);
#endif
#endif
int d2_SetForm(int, int);
int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int image, int window);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int window);
void d2_SetLabelText(int element, char* text);
void d2_SetControlText(int element, char* text);
void d2_SetElementFont(int element, int font_id);
void d2_SetOverlayAnimation(int, int);
int d2_CreateRadioGroup(int, ...);

void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);
void io_FormatTextBuffer(char*, int, ...);
int gm_FormatEntityTitleAndName(int, unsigned char, int, char*);
char* gm_FindBuildingOwner(BUILDING_RECORD*);
int gm_CalcBuildingRoundBalance(BUILDING_RECORD*, int, BALANCE*);
int gm_CollectBuildingObjectSlots(BUILDING_RECORD*, SLOTS*);
int gm_CheckEntityType(BUILDING_RECORD*);
int gm_ConvertUnitsToAmount(int, char);

int gm_GetEntityRelation(int row, int column);
float gm_GetHireWage(unsigned char*, int, int, int);
int gm_FindHeadIconIndex(char* name);
int gm_CollectEntityCarts(char* a, void** out);
char* gm_StartFilteredEntitySearch(int arg_count, ...);
char* gm_EntityAccumulate(void* entity);
char* he_StartHandlungSearch(int, ...);
char* he_fn_Handlung(void);

void cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, void*);
int cm_RequestChangeAttribute(void);

int cm_RequestMoveCredits(int, int, char, int);
int cm_RequestCopyEntityData(int, int, int, int);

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
	s->name_label =
		d2_ShowTxt(x - 0x36, y - 0x11, txt_TextTable.txt_TextEntries[TXT_NO_ENTITY_NAME], d2_CurrentWindowId);
	GUI(s->name_label).width = 0xa0;
	GUI(s->name_label).value_06c = 1;
	s->value_label = d2_ShowTxt(x - 0x36, y + 0x44, "", d2_CurrentWindowId);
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
void d2_UpdateGauge(unsigned char* e, void* g_arg, int full)
{
	D2_GAUGE* g;
	char buf[0x80];
	BUILDING_PROTOTYPE* rec;

	g = (D2_GAUGE*) g_arg;
	rec = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[**(unsigned char**) (e + 0x16c)];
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
void d2_ClearGauge(void* gauge_arg)
{
	D2_GAUGE* gauge;
	int i;

	gauge = (D2_GAUGE*) gauge_arg;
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
void d2_PopulateBookActionGauge(char* e, void* g_arg, int action_type, int field_index)
{
	D2_GAUGE* g;
	char buf[0x100];
	char* p;
	char* src;
	char* dst;

	g = (D2_GAUGE*) g_arg;
	p = he_StartHandlungSearch(2, 0, action_type, 3, *(int*) (e + 1));
	if (p != 0 && *(int*) (p + field_index * 4 + 0xb0) != 0) {
		src = txt_TextTable.txt_TextEntries[6692];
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
	src = txt_TextTable.txt_TextEntries[TXT_NO_ENTITY_NAME];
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

	inventory_Context.d2_WorkerOverlay.count = 0;
	for (i = 0; i < 3; i++) {
		inventory_Context.d2_WorkerOverlay.buttons[i] = -1;
		inventory_Context.d2_WorkerOverlay.labels[i] = -1;
	}
	d2_SetForm(*(int*) (window_context + 0x234), 1);
	io_AppendText("$C");
	io_AppendText((char*) 0x1a1f);
	d2_SetForm(*(int*) (window_context + 0x234), 3);
	inventory_Context.d2_WorkerOverlay.count =
		gm_CollectEntityCarts(building, (void**) inventory_Context.d2_WorkerOverlay.carts);
	if (inventory_Context.d2_WorkerOverlay.count > 3) {
		inventory_Context.d2_WorkerOverlay.count = 3;
	}
	for (i = 0; i < inventory_Context.d2_WorkerOverlay.count; i++) {
		worker_icons[0] = gm_FindHeadIconIndex("arbeiter_MANN");
		worker_icons[1] = gm_FindHeadIconIndex("handwerker_MANN");
		worker_icons[2] = gm_FindHeadIconIndex("handwerker2_MANN");
		worker_icons[3] = gm_FindHeadIconIndex("handwerker3_MANN");
		d2_AddElementToWindow(0xe, i * 0x6e + 8, 0x5db, d2_CurrentWindowId);
		d2_AddElementToWindow(
			0x10,
			i * 0x6e + 10,
			worker_icons[*(int*) (inventory_Context.d2_WorkerOverlay.carts[i] + 2) & 3] + 0x639,
			d2_CurrentWindowId
		);
		d2_AddElementToWindow(
			0x50,
			i * 0x78,
			*(unsigned short*) inventory_Context.d2_WorkerOverlay.carts[i] + 0x4b1,
			d2_CurrentWindowId
		);
		cart = inventory_Context.d2_WorkerOverlay.carts[i];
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
		inventory_Context.d2_WorkerOverlay.labels[i] = element_id;
		d2_SetElementFont(element_id, 0x56);
		if (building != display_entity) {
			element_id = d2_AddElementToWindow(0, i * 0x78 + 0x5a, 5, d2_CurrentWindowId);
			inventory_Context.d2_WorkerOverlay.buttons[i] = element_id;
			((D2_GUI_CONTROL*) d2_GuiElementTable)[element_id].value_05c = 1;
			((D2_GUI_CONTROL*) d2_GuiElementTable)[inventory_Context.d2_WorkerOverlay.buttons[i]].associated_object =
				display_entity;
			d2_SetElementFont(inventory_Context.d2_WorkerOverlay.buttons[i], 0x56);
			d2_SetControlText(inventory_Context.d2_WorkerOverlay.buttons[i], txt_TextTable.txt_TextEntries[0x1a3d]);
			((D2_GUI_CONTROL*) d2_GuiElementTable)[inventory_Context.d2_WorkerOverlay.buttons[i]].flags_1d0 = 3;
		}
	}
}

INVENTORY_CONTEXT inventory_Context;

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

	for (i = 0; i < inventory_Context.d2_WorkerOverlay.count; i++) {
		if (*(int*) (inventory_Context.d2_WorkerOverlay.carts[i] + 0x24) != 0) {
			display_entity = gm_StartFilteredEntitySearch(
				1,
				1,
				*(int*) (*(int*) (inventory_Context.d2_WorkerOverlay.carts[i] + 0x24) + 0xb4)
			);
			if (display_entity != 0) {
				io_FormatTextBuffer(label_text, 0x1a3e, display_entity);
			}
		}
		else {
			display_entity = gm_EntityAccumulate(inventory_Context.d2_WorkerOverlay.carts[i]);
			if (*display_entity == 'D') {
				display_entity = gm_MarketEntity;
			}
			io_FormatTextBuffer(label_text, 0x1a3f, display_entity);
		}
		if (inventory_Context.d2_WorkerOverlay.labels[i] != -1) {
			d2_SetLabelText(inventory_Context.d2_WorkerOverlay.labels[i], label_text);
			if ((char*) current_building != display_entity && inventory_Context.d2_WorkerOverlay.buttons[i] == -1) {
				element_id = d2_AddElementToWindow(0, i * 0x78 + 0x5a, 5, d2_CurrentWindowId);
				inventory_Context.d2_WorkerOverlay.buttons[i] = element_id;
				((D2_GUI_CONTROL*) d2_GuiElementTable)[element_id].value_05c = 1;
				((D2_GUI_CONTROL*) d2_GuiElementTable)[inventory_Context.d2_WorkerOverlay.buttons[i]]
					.associated_object = display_entity;
				d2_SetElementFont(inventory_Context.d2_WorkerOverlay.buttons[i], 0x56);
				((D2_GUI_CONTROL*) d2_GuiElementTable)[inventory_Context.d2_WorkerOverlay.buttons[i]].flags_1d0 = 3;
			}
			if (inventory_Context.d2_WorkerOverlay.buttons[i] != -1) {
				d2_SetControlText(inventory_Context.d2_WorkerOverlay.buttons[i], txt_TextTable.txt_TextEntries[0x1a3d]);
			}
		}
	}
	if (((char*) book_window)[0x270] == 2 && d2_MouseInputTables.d2_DialogButtonAction == 5) {
		for (i = 0; i < 3; i++) {
			if (inventory_Context.d2_WorkerOverlay.buttons[i] != -1 &&
				d2_CurrentElementId == inventory_Context.d2_WorkerOverlay.buttons[i]) {
				d2_EnterBuildingObjekt(
					((D2_GUI_CONTROL*) d2_GuiElementTable)[inventory_Context.d2_WorkerOverlay.buttons[i]]
						.associated_object,
					-1,
					""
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
	INV_MSG nachricht;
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
	typ = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[gebaeude->type.u8];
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
		strcpy(name_text, txt_TextTable.txt_TextEntries[TXT_NO_ENTITY_NAME]);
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
			txt_TextTable.txt_TextEntries[6702],
			txt_TextTable.txt_TextEntries[6703],
			txt_TextTable.txt_TextEntries[6704],
			txt_TextTable.txt_TextEntries[6705],
			txt_TextTable.txt_TextEntries[6706]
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
			txt_TextTable.txt_TextEntries[6701],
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

	win = &((WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId];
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
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 && d2_CanCloseWindowDuringTutorial() == 1) {
			d2_DialogCloseRequested = 1;
		}
		d2_UpdateWorkerOverlaySlots((int) fenster, (int) gebaeude);
		d2_UpdatePagedPanel(fenster);
		d2_HandleBookPageButton(fenster);
		if ((unsigned char) io_LastKeyCode == 0xcd) {
			d2_TurnBookPagesForward(fenster);
		}
		if ((unsigned char) io_LastKeyCode == 0xcb) {
			d2_TurnBookPagesBack(fenster);
		}
		if (*(char*) &fenster[0x9c] == 0) {
			if (lohn_regler != -1) {
				regler_wert = d2_GetControlValue(lohn_regler);
				if (regler_wert != gebaeude->wage_percent && (kommando == -1 || cm_GetCommandStatus(kommando) != 0)) {
					cm_BeginPacketFieldDelta((char*) gebaeude, gebaeude->entity_id.s32);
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
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				meister_person = meister.entity_record;
				if (d2_MouseInputTables.d2_DialogButtonAction != -1 &&
					d2_CurrentElementId == meister.selection_element && meister.selection_element != -1) {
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
			if (d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == handle_e && slot_zahl != 0 &&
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
								cm_SendLogAction((int) "pay_worker");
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
								cm_SendTraceEnd((int) "pay_worker");
							}
						}
						zeiger = (char*) meister.entity_record;
						if (zeiger != 0) {
							cm_SendLogAction((int) "pay_meister");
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
							cm_SendTraceEnd((int) "pay_meister");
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
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				meister_person = meister.entity_record;
				if (d2_CurrentElementId == meister_c && meister_c != -1 && !(gm_ClientModeFlags & 0x80)) {
					if (besitzer == 0 || besitzer[8] == 0) {
						zeiger = he_StartHandlungSearch(2, 0, 7, 3, gebaeude->entity_id.s32);
						while (zeiger != 0) {
							if (((INV_MSG*) (zeiger + 0x54))->b58 == 0) {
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
							nachricht.time = gm_ClockTimestampNow;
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
								((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[gebaeude->type.u8]
										.worker_kind[0] +
									0x130
							);
							d2_ShowModalMessageBox((int) text_a, 0);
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
					if (d2_ShowModalMessageBox((int) txt_TextTable.txt_TextEntries[TXT_FIRE_WORKER_CONFIRM], 1) != 0) {
						for (j = 0; j < 3; j++) {
							d2_SetForm(fenster[0x8a + j], 2);
							io_AppendText(str_dollar_C);
						}
						memset(&nachricht, 0, sizeof(nachricht));
						nachricht.type = 0x31;
						nachricht.owner_entity_id = ENTITY(gm_LocalPlayerSlot).entity_id;
						nachricht.building_entity_id = gebaeude->entity_id.s32;
						nachricht.time = gm_ClockTimestampNow;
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
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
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
					nachricht.time = gm_ClockTimestampNow;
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
				if (d2_ShowModalMessageBox((int) txt_TextTable.txt_TextEntries[TXT_FIRE_WORKER_CONFIRM], 1) != 0) {
					for (j = 0; j < 3; j++) {
						d2_SetForm(fenster[0x8a + j], 2);
						io_AppendText(str_dollar_C);
					}
					memset(&nachricht, 0, sizeof(nachricht));
					nachricht.type = 0x31;
					nachricht.owner_entity_id = ENTITY(gm_LocalPlayerSlot).entity_id;
					nachricht.building_entity_id = gebaeude->entity_id.s32;
					nachricht.time = gm_ClockTimestampNow;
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
					d2_ShowModalMessageBox((int) text_c, 4);
				}
				else if (gm_AllEntitiesControllable == 0 && *(int*) (zeiger + 0x174) < 4) {
					io_FormatTextBuffer(text_d, 0x1a27, 4);
					d2_ShowModalMessageBox((int) text_d, 4);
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
					if (d2_ShowModalMessageBox((int) text_b, 0) != 0) {
						memset(&nachricht, 0, sizeof(nachricht));
						nachricht.type = 0x32;
						nachricht.owner_entity_id = ENTITY(gm_LocalPlayerSlot).entity_id;
						nachricht.building_entity_id = gebaeude->entity_id.s32;
						nachricht.time = gm_ClockTimestampNow;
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
	cm_BeginPacketFieldDelta((char*) gebaeude, gebaeude->entity_id.s32);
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
	INV_MSG nachricht;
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
	typ = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[gebaeude[0]];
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
		strcpy(name_text, txt_TextTable.txt_TextEntries[TXT_NO_ENTITY_NAME]);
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

	win = &((WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId];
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
		zeilen[i].name_label =
			d2_ShowTxt(x - 0x36, y - 0x11, txt_TextTable.txt_TextEntries[TXT_NO_ENTITY_NAME], d2_CurrentWindowId);
		GUI(zeilen[i].selection_element).value_05c = 1;
		GUI(zeilen[i].name_label).width = 0xa0;
		GUI(zeilen[i].name_label).value_06c = 1;
		zeilen[i].value_label = d2_ShowTxt(x - 0x36, y + 0x44, "", d2_CurrentWindowId);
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
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		d2_UpdatePagedPanel(fenster);
		d2_HandleBookPageButton(fenster);
		if ((unsigned char) io_LastKeyCode == 0xcd) {
			d2_TurnBookPagesForward(fenster);
		}
		if ((unsigned char) io_LastKeyCode == 0xcb) {
			d2_TurnBookPagesBack(fenster);
		}
		if (*(char*) &fenster[0x9c] == 0 && d2_MouseInputTables.d2_DialogButtonAction != -1 &&
			d2_CurrentElementId == handle_e && slot_zahl != 0) {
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
							cm_SendLogAction((int) "pay_worker");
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
							cm_SendTraceEnd((int) "pay_worker");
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
				zeiger != 0 && ((INV_MSG*) (zeiger + 0x54))->b58 == 0x13 &&
				((INV_MSG*) (zeiger + 0x54))->row_action_flags[i] != 0
			) {
				strcpy(arbeiter_text, txt_TextTable.txt_TextEntries[6692]);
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
				strcpy(default_text, txt_TextTable.txt_TextEntries[TXT_NO_ENTITY_NAME]);
				zeilen[i].row_state = 0;
				d2_SetLabelText(zeilen[i].name_label, default_text);
				GUI(zeilen[i].name_label).width = 0xa0;
				GUI(zeilen[i].name_label).height = 0x28;
				d2_SetLabelText(zeilen[i].value_label, "");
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
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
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
					nachricht.time = gm_ClockTimestampNow;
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
				if (d2_ShowModalMessageBox((int) txt_TextTable.txt_TextEntries[TXT_FIRE_WORKER_CONFIRM], 1) != 0) {
					for (i = 0; i < 3; i++) {
						d2_SetForm(fenster[0x8a + i], 2);
						io_AppendText(str_dollar_C);
					}
					memset(&nachricht, 0, sizeof(nachricht));
					nachricht.type = 0x31;
					nachricht.owner_entity_id = ENTITY(gm_LocalPlayerSlot).entity_id;
					nachricht.building_entity_id = *(int*) (gebaeude + 1);
					nachricht.time = gm_ClockTimestampNow;
					nachricht.b36 = 1;
					*(int*) &nachricht.b58 = *(int*) (zeilen[auswahl].entity_record + 4);
					cm_SendCopyEntityData(&nachricht);
					auswahl = -1;
				}
			}
			else if (d2_CurrentElementId == handle_d && auswahl != -1) {
				if (*(int*) (zeilen[auswahl].entity_record + 0x174) < 4) {
					io_FormatTextBuffer(text_buf, 0x1a27, 4);
					d2_ShowModalMessageBox((int) text_buf, 0);
				}
				else {
					memset(&nachricht, 0, sizeof(nachricht));
					nachricht.type = 0x32;
					nachricht.owner_entity_id = ENTITY(gm_LocalPlayerSlot).entity_id;
					nachricht.building_entity_id = *(int*) (gebaeude + 1);
					nachricht.time = gm_ClockTimestampNow;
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
	int loop_argument = hud_State.main_LoopFlags;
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
		dialog_value = *&d2_MouseInputTables.d2_DialogButtonAction;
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
			if (io_LastKeyCode != loop_argument) {
				goto after;
			}
		c1:
			*&d2_DialogCloseRequested = loop_argument;
			bonus_amount = 0;
			goto after;
		}
		d2_ShowModalMessageBox((int) txt_TextTable.txt_TextEntries[16706], 4);
		*&d2_DialogCloseRequested = loop_argument;
		bonus_amount = d2_GetControlValue(control_id);
	after:
		if (*&(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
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
	INV_MSG nachricht;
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
	typ = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[((unsigned char*) gebaeude)[0]];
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
		strcpy(name_text, txt_TextTable.txt_TextEntries[TXT_NO_ENTITY_NAME]);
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

	win = &((WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId];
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
		zeilen[i].name_label =
			d2_ShowTxt(x - 0x36, y - 0x11, txt_TextTable.txt_TextEntries[TXT_NO_ENTITY_NAME], d2_CurrentWindowId);
		GUI(zeilen[i].selection_element).value_05c = 1;
		GUI(zeilen[i].name_label).width = 0xa0;
		GUI(zeilen[i].name_label).value_06c = 1;
		zeilen[i].value_label = d2_ShowTxt(x - 0x36, y + 0x44, "", d2_CurrentWindowId);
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
	i = d2_ShowTxt(meister.row_x, meister.row_y - 0x20, txt_TextTable.txt_TextEntries[6701], d2_CurrentWindowId);
	GUI(i).value_06c = 1;
	GUI(i).width = 0x64;
	d2_InitWorkerOverlaySlots((char*) fenster, (char*) gebaeude);
	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop((void*) d2_RunPersonalbuchDialog, 0x677c7)) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		d2_UpdatePagedPanel(fenster);
		d2_HandleBookPageButton(fenster);
		d2_UpdateWorkerOverlaySlots((int) fenster, (int) gebaeude);
		if ((unsigned char) io_LastKeyCode == 0xcd) {
			d2_TurnBookPagesForward(fenster);
		}
		if ((unsigned char) io_LastKeyCode == 0xcb) {
			d2_TurnBookPagesBack(fenster);
		}
		if (*(char*) &fenster[0x9c] == 0) {
			if (d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == handle_e && slot_zahl != 0) {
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
								cm_SendLogAction((int) "pay_worker");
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
								cm_SendTraceEnd((int) "pay_worker");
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
			if (d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == meister.selection_element &&
				meister.selection_element != -1) {
				for (j = 0; j < 3; j++) {
					d2_SetForm(fenster[0x8a + j], 2);
					io_AppendText(str_dollar_C);
				}
				handle_a = -1;
				auswahl = i;
				person = meister.entity_record;
				if (person == 0 && meister.row_state != 2) {
					zeiger = (char*) &ENTITY(*(unsigned short*) (gebaeude + 0x27));
					lohn = (int) gm_GetHireWage((unsigned char*) zeiger, ((unsigned char*) gebaeude)[0], 0, -1);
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
			if (d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == handle_d && besitzer == 0) {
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
				nachricht.time = gm_ClockTimestampNow;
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
					((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[((unsigned char*) gebaeude)[0]]
							.worker_kind[0] +
						0x130
				);
				d2_ShowModalMessageBox((int) text_a, 0);
			}
		}
	hire_done:
		if (d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == handle_f &&
			meister.entity_record != 0) {
			if (d2_ShowModalMessageBox((int) txt_TextTable.txt_TextEntries[TXT_FIRE_WORKER_CONFIRM], 1) != 0) {
				for (j = 0; j < 3; j++) {
					d2_SetForm(fenster[0x8a + j], 2);
					io_AppendText(str_dollar_C);
				}
				memset(&nachricht, 0, sizeof(nachricht));
				nachricht.type = 0x31;
				nachricht.owner_entity_id = ENTITY(gm_LocalPlayerSlot).entity_id;
				nachricht.building_entity_id = *(int*) (gebaeude + 1);
				nachricht.time = gm_ClockTimestampNow;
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
				strcpy(arbeiter_text, txt_TextTable.txt_TextEntries[6692]);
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
				strcpy(default_text, txt_TextTable.txt_TextEntries[TXT_NO_ENTITY_NAME]);
				zeilen[i].row_state = 0;
				d2_SetLabelText(zeilen[i].name_label, default_text);
				GUI(zeilen[i].name_label).width = 0xa0;
				GUI(zeilen[i].name_label).height = 0x28;
				d2_SetLabelText(zeilen[i].value_label, "");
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
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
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
				if (d2_ShowModalMessageBox((int) text_b, 1) != 0) {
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

/* --- d2_ShowNewCartDialog.c --- */

#if !defined(REBREW_GOLDDETL)
int d2_CreateRadioGroup(int n, ...);
#endif

float eval_ObjektPreis2Credits(int object_type, char price_percentage);

#if !defined(REBREW_GOLDDETL)
void d2_SetControlText(int control_id, char* text);
#endif
void cm_RequestTransferCurrencyNoKill(int destination_entity_id, int source_entity_id, char slot_kind, int amount);

int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);

/* ADDRESS: GOLDTL 0x005b9980 */
/* ADDRESS: GOLDDETL 0x0059c180 */
/* ADDRESS: GOLDDE 0x005ae240 */
void d2_ShowNewCartDialog(int sourceObj)
{
	int choiceIndex;
	int confirmButton;
	int groupId;
	volatile int groupOffset;
	int optionButtons[3];
	char messageBuf[512];
	char confirmBuf[1024];
	int form_id;
	int option_index;
	int priceValue;
	ENTITY_TABLE_ENTRY* player_entry;

	choiceIndex &= 0;
	if (gm_CollectEntityCarts((char*) sourceObj, 0) >= 3) {
		io_FormatTextBuffer(messageBuf, 0xf1, 3);
		d2_ShowModalMessageBox((int) messageBuf, 0);
		return;
	}
	form_id = d2_LoadForm(0, 0, (char*) "Handel\\Handel_Transport_neuer_Karren");
	d2_CenterDialogWindows(form_id);
	d2_SetForm(form_id, 2);
	io_AppendText((char*) (0xd8));
	optionButtons[0] = d2_GetWindowListItem(form_id, 1, 0);
	optionButtons[1] = d2_GetWindowListItem(form_id, 1, 1);
	optionButtons[2] = d2_GetWindowListItem(form_id, 1, 2);
	d2_SetForm(form_id, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70b, 0x741);
	d2_SetForm(form_id, 3);
	confirmButton = d2_GetWindowListItem(form_id, 3, io_AppendText((char*) (0xdb)));
	groupId = d2_CreateRadioGroup(3, optionButtons[0], optionButtons[1], optionButtons[2]);
	d2_SelectRadioGroup(groupId, 0);
	groupOffset = 35 * groupId;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction >= 0x5e2 && d2_MouseInputTables.d2_DialogButtonAction <= 0x5e4) {
			for (option_index = 0; option_index < 3; option_index++) {
				if (d2_CurrentElementId == optionButtons[option_index]) {
					choiceIndex = option_index;
				}
			}
		}
		else if (
			d2_MouseInputTables.d2_DialogButtonAction ==
#if defined(REBREW_GOLD)
			0
#else
			2
#endif
		) {
			if (d2_CurrentElementId == confirmButton) {
				priceValue = eval_ObjektPreis2Credits(choiceIndex + 0x134, 100);
				if (gm_CheckEntityStock(
						(gm_LocalPlayerSlot * 0x21c + ((char*) spiel_ActorSlots.gm_EntitySlotTable)),
						priceValue,
						(priceValue & 0xffffff00) | gm_ActiveTownIndex
					)) {
					switch (main_GetLanguage()) {
					case 1:
						io_FormatTextBuffer(confirmBuf, 0xd9, choiceIndex * 2 + 0xc10, priceValue);
						break;
					case 0:
						io_FormatTextBuffer(confirmBuf, 0xd9, priceValue, choiceIndex * 2 + 0xc10);
						break;
					}
					if (d2_ShowModalMessageBox((int) confirmBuf, 0x101)) {
						cm_RequestTransferCurrencyNoKill(
							-1,
							*(int*) (gm_LocalPlayerSlot * 0x21c + ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)),
							gm_ActiveTownIndex,
							priceValue
						);
						player_entry = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(
							gm_LocalPlayerSlot * 0x21c + (char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						);
						if (player_entry != 0) {
							player_entry->f_50 = player_entry->f_50 + priceValue;
						}
						cm_SendSellObjekt(*(int*) (sourceObj + 1), -1, choiceIndex + 0x134, 1, gm_ActiveTownIndex, 0);
						d2_DialogCloseRequested = 1;
					}
				}
			}
		}
		if (*(int*) ((int) ((List8c_102cbc8*) ((char*) d2_FramePool.d2_RadioGroups + 0x8)) + groupOffset * 4) != -1) {
			io_FormatTextBuffer(
				messageBuf,
				0xda,
				choiceIndex * 2 + 0xc10,
				(int) eval_ObjektPreis2Credits(choiceIndex + 0x134, 100)
			);
			d2_SetControlText(confirmButton, messageBuf);
			d2_CenterElement(confirmButton);
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowNewCartDialog, 0x677c7) != 0);
	d2_DestroyForm(form_id);
	d2_ClearRadioGroup(groupId);
}

/* --- d2_SellObjectsDialog.c --- */

/* ADDRESS: GOLDDETL 0x0059c4b0 */
/* ADDRESS: GOLDDE 0x005ae570 */
void d2_SellObjectsDialog(int n, char** items)
{
	char buf[0x400];
	int total;
	int i;
	int price;

	if (n > 0x20 || n == 0) {
		return;
	}
	total = 0;
	for (i = 0; i < n; i++) {
		total = (total + (eval_ObjektPreis2Credits(*(unsigned short*) items[i], items[i][0x12])));
	}
	price = (total * 0.4);
	switch (main_GetLanguage()) {
	case 0:
		if (n > 1) {
			io_FormatTextBuffer(buf, 0xdc, price, n, 0xc10);
		}
		else {
			io_FormatTextBuffer(buf, 0xdc, price, n, *(unsigned short*) items[0] * 2 + TXT_OBJEKT_NAMES);
		}
		break;
	case 1:
		if (n > 1) {
			io_FormatTextBuffer(buf, 0xdc, n, 0xc10, price);
		}
		else {
			io_FormatTextBuffer(buf, 0xdc, n, *(unsigned short*) items[0] * 2 + TXT_OBJEKT_NAMES, price);
		}
		break;
	}
	if (d2_ShowModalMessageBox((int) buf, 0x101) != 0) {
		for (i = 0; i < n; i++) {
			gm_RemoveClientEntityLink(items[i]);
		}
		cm_RequestMoveCredits(
			(&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot])->entity_id,
			-1,
			((char) gm_ActiveTownIndex),
			price
		);
	}
}

/* --- cm_DispatchCartTransfer.c --- */

#pragma intrinsic(memset)

/* SIZE 0xe */
extern unsigned char cm_LastCartEscortCount;

/* HE_MESSAGE_HEADER (0x58) plus the cart-transfer tail written below. */
#pragma pack(push, 1)
typedef struct {
	HE_MESSAGE_HEADER header;
	int cart_id;
	int origin_id;
	int dest_id;
	char pad_64[0x14];
	int escort_count;
} CART_TRANSFER_MSG;
#pragma pack(pop)

#if !defined(REBREW_GOLDDETL)
void gm_AddTime(pos14_7f4c00*, int, int, int);

void gm_CalcEntityInventoryStats(char*, char*);
#endif

/* ADDRESS: GOLD 0x005ae800 */
/* ADDRESS: GOLDTL 0x005b9df0 */
/* ADDRESS: GOLDDETL 0x0059c5f0 */
/* ADDRESS: GOLDDE 0x005ae6b0 */
int cm_DispatchCartTransfer(int playerIdx, char* cart, char* origin, char* dest)
{
	int res;
	char* e;
	char msg[0xf8];
	char info[0xb8];

	res = 0;
	for (e = he_StartHandlungSearch(2, 3, *(int*) (cart + 2), 0, 0x11); e != 0; e = he_fn_Handlung()) {
		*(pos14_7f4c00*) (e + 0x52) = (*&gm_ClockTimestampNow);
		((HE_ACTION_RECORD*) e)->action_state = -1;
	}
	if (d2_DispatchTutorialEvent(0x24, (int) dest, 0, 0) == 1) {
		memset(msg, 0, sizeof(msg));
		msg[4] = 0xf;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
			((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[playerIdx].entity_id;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		((HE_MESSAGE_HEADER*) msg)->f_36.c = 2;
		*(pos14_7f4c00*) (msg + 0x28) = (*&gm_ClockTimestampNow);
		gm_AddTime((pos14_7f4c00*) (msg + 0x28), 0, 0, 1);
		((CART_TRANSFER_MSG*) msg)->cart_id = *(int*) (cart + 2);
		((CART_TRANSFER_MSG*) msg)->origin_id = *(int*) (origin + 1);
		((CART_TRANSFER_MSG*) msg)->dest_id = *(int*) (dest + 1);
		((CART_TRANSFER_MSG*) msg)->escort_count = cart[0x28];
		cm_LastCartEscortCount = ((CART_TRANSFER_MSG*) msg)->escort_count;
		cm_SendCopyEntityData(msg);
		if (cart[0x28] != 0) {
			gm_CalcEntityInventoryStats(cart, info);
			res = gm_CalcEscortCost(*(int*) (info + 0xb0), cart[0x28]);
			cm_RequestTransferCurrencyNoKill(
				-1,
				((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[playerIdx].entity_id,
				gm_ActiveTownIndex,
				res
			);
		}
		if (playerIdx == gm_LocalPlayerSlot) {
			d2_DispatchTutorialInput(0x24, (int) dest, 0, 0);
		}
	}
	return res;
}

/* --- cm_CompleteAction0x0f.c --- */

/* ADDRESS: GOLD 0x005ae9c0 */
/* ADDRESS: GOLDTL 0x005b9fb0 */
/* ADDRESS: GOLDDETL 0x0059c7b0 */
/* ADDRESS: GOLDDE 0x005ae870 */
void cm_CompleteAction0x0f(char* e)
{
	char* p;

	for (p = he_StartHandlungSearch(1, 0, 0xf); p != 0; p = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) p)->f_ac.s32 == *(int*) (e + 2)) {
			*(pos14_7f4c00*) (p + 0x52) = gm_ClockTimestampNow;
			cm_SendSetHE(-1, (unsigned char*) p);
			return;
		}
	}
}

/* --- gm_CanTradeWithObject.c --- */
void d3_TransformPoint(int, int, float*);

/* ADDRESS: GOLDDETL 0x0059c820 */
/* ADDRESS: GOLDDE 0x005ae8e0 */
int gm_CanTradeWithObject(BUILDING_RECORD* building, OBJECT_INSTANCE* target)
{
	char* s;
	int id;
	char* owner;
	OBJECT_INSTANCE* next;
	int last;
	float pos[4];

	s = target->scene_object;
	if (s == 0) {
		return 0;
	}
	if (building->scene_object.s32 != 0) {
		d3_TransformPoint(building->scene_object.s32, building->scene_object.s32 + 0x4c, pos);
		if (CompareVector3WithinTolerance((float*) (*(char**) (s + 0x34) + 0x4c), pos, 1350.0f) != 0 &&
			*(int*) (s + 0x128) == 0) {
			return 1;
		}
	}
	id = target->parent_entity_id.s32;
	while (id != -1) {
		if (gm_ResolveEntityById((void**) (&owner), (void**) (&next), (void**) (&last), id) == 0) {
			return 0;
		}
		if (owner != 0) {
			return owner == building;
		}
		if (next != 0) {
			id = next->parent_entity_id.s32;
		}
		if (last != 0) {
			return 0;
		}
	}
	return 0;
}

/* --- ob_TransportFromLager.c --- */

/*
 * Move the selected goods from the warehouse for every stock slot that covers
 * the requested amount, refresh the slot display and report the remainder.
 */

unsigned short* gm_QueryEntities(int, int, ...);
void ReportMessage(const char*);
void cm_StepCommandQueue(void);
int gm_CheckInventoryCapacity(char*, int, int);
typedef struct STORAGE_SLOT STORAGE_SLOT;
int gm_GetFreeStorageSlotCapacity(STORAGE_SLOT* slot, int itemId, int maxAmount);
float gm_GetSeasonPrice(int id, unsigned char a);

int cm_SendSellObjekt(int, int, int, int, unsigned char, int);

void d2_ShowStatusBanner(char*);
void sb_PlayVoice(int, char*, int, int, int, int, int);

/* ADDRESS: GOLDTL 0x005ba0e0 */
/* ADDRESS: GOLDDETL 0x0059c8e0 */
/* ADDRESS: GOLDDE 0x005ae9a0 */
int ob_TransportFromLager(
	int destination_entity_id,
	char* source_storage_record,
	char* market_building,
	int charge_for_goods,
	int destination_inventory,
	float production_bonus_factor,
	int market_index,
	int trade_flags
)
{
	int* trade_ui_slot;

	int destination_storage_slot;
	char* market_building_prototype;
	int one_currency_unit;
	char price_message[0x100];

	destination_storage_slot = 0;
	market_building_prototype = 0;
	if (market_building) {
		market_building_prototype =
			((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + (unsigned char) *market_building * 0x24d;
	}
	if (!destination_inventory) {
		destination_storage_slot = (int) gm_QueryEntities(0, 2, 7, 1, destination_entity_id);
		if (!destination_storage_slot) {
			ReportMessage("ob_TransportFromLager(): Could not find lager by id...");
			return 0;
		}
	}
	cm_BeginCommandSync();
	{
		int transfer_quantity;
		float unit_price;
		float quantity_float;
		float base_total_price;
		float inverse_bonus_factor;
		trade_ui_slot = (int*) ((Slot_778da0(*)[8])(&produktion_Storage.d2_TradeCartUiSlots));
		do {
			if (trade_ui_slot[4] != -1 && d2_GetControlValue(trade_ui_slot[4])) {
				transfer_quantity = d2_GetControlValue(trade_ui_slot[4]);
				if (!destination_inventory) {
					if (destination_storage_slot) {
						transfer_quantity = gm_GetFreeStorageSlotCapacity(
							(STORAGE_SLOT*) destination_storage_slot,
							*trade_ui_slot,
							transfer_quantity
						);
					}
				}
				else {
					transfer_quantity =
						gm_CheckInventoryCapacity((char*) destination_inventory, *trade_ui_slot, transfer_quantity);
				}
				if (transfer_quantity > 0) {
					if (charge_for_goods) {
						if (*market_building_prototype == '\n') {
							unit_price = gm_GetSeasonPrice(*trade_ui_slot, market_index) * 1.1;
						}
						else {
							unit_price =
								gm_GetSeasonPrice(*trade_ui_slot, market_index) * *(float*) (market_building + 0x49);
						}
						if (trade_flags == 2 || trade_flags == 4) {
							unit_price = gm_GetSeasonPrice(*trade_ui_slot, market_building[0x65]);
						}
					}
					else {
						unit_price = 0.0f;
					}
					quantity_float = transfer_quantity;
					base_total_price = quantity_float * unit_price;
					inverse_bonus_factor = 1.0f / production_bonus_factor;
					if (gm_CheckEntityStock(
							spiel_ActorSlots.gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c,
							(inverse_bonus_factor * base_total_price),
							market_index
						) &&
						trade_ui_slot[0xc] >= 0) {
						one_currency_unit = gm_ConvertUnitsToAmount(1, market_index);
						if (abs((inverse_bonus_factor * quantity_float * unit_price - base_total_price)) <
							one_currency_unit) {
							production_bonus_factor = 1.0f;
						}
						if (trade_flags & 8) {
							if (destination_inventory) {
								if (!d2_DispatchTutorialEvent(0x29, (int) market_building, 0, *trade_ui_slot)) {
									goto next;
								}
								d2_DispatchTutorialInput(0x29, (int) market_building, 0, *trade_ui_slot);
							}
							else {
								if (!d2_DispatchTutorialEvent(0x27, (int) market_building, 0, *trade_ui_slot)) {
									goto next;
								}
								d2_DispatchTutorialInput(0x27, (int) market_building, 0, *trade_ui_slot);
							}
						}
						else if (trade_flags & 1) {
							if (destination_inventory) {
								if (!d2_DispatchTutorialEvent(0x2a, (int) market_building, 0, *trade_ui_slot)) {
									goto next;
								}
								d2_DispatchTutorialInput(0x2a, (int) market_building, 0, *trade_ui_slot);
							}
							else {
								if (!d2_DispatchTutorialEvent(0x25, (int) market_building, 0, *trade_ui_slot)) {
									goto next;
								}
								d2_DispatchTutorialInput(0x25, (int) market_building, 0, *trade_ui_slot);
							}
						}
						cm_SendSellObjekt(
							destination_entity_id,
							*(int*) (source_storage_record + 2),
							*trade_ui_slot,
							transfer_quantity,
							market_index,
							(unit_price / production_bonus_factor)
						);
						if (unit_price != 0.0f && production_bonus_factor != 1.0) {
							io_FormatTextBuffer(
								price_message,
								0xec,
								(int) (base_total_price * production_bonus_factor - base_total_price)
							);
							d2_ShowStatusBanner(price_message);
							sb_PlayVoice(0, "RollenKurz_s_01", 1, 0x3f, 0x7f, 0, 0);
						}
						d2_SetElementValue(
							trade_ui_slot[4],
							0,
							trade_ui_slot[0xc],
							d2_GetControlValue(trade_ui_slot[4]) - transfer_quantity,
							0
						);
					}
				}
			}
		next:
			trade_ui_slot += 0xe;
		} while ((int) trade_ui_slot < ((int) ((Slot_778da0(*)[8])(&produktion_Storage.d2_TradeCartUiSlots)) + 0x1c0));
		trade_ui_slot = (int*) ((Slot_778da0(*)[16])(&produktion_Storage.d2_StockUiSlots));
		do {
			if (trade_ui_slot[4] != -1 && d2_GetControlValue(trade_ui_slot[4])) {
				transfer_quantity = d2_GetControlValue(trade_ui_slot[4]);
				if (!destination_inventory) {
					transfer_quantity = gm_GetFreeStorageSlotCapacity(
						(STORAGE_SLOT*) destination_storage_slot,
						*trade_ui_slot,
						transfer_quantity
					);
				}
				else {
					transfer_quantity =
						gm_CheckInventoryCapacity((char*) destination_inventory, *trade_ui_slot, transfer_quantity);
				}
				if (transfer_quantity > 0) {
					if (charge_for_goods) {
						unit_price =
							gm_GetSeasonPrice(*trade_ui_slot, market_index) * *(float*) (market_building + 0x49);
					}
					else {
						unit_price = 0.0f;
					}
					quantity_float = transfer_quantity;
					base_total_price = quantity_float * unit_price;
					inverse_bonus_factor = 1.0f / production_bonus_factor;
					if (gm_CheckEntityStock(
							spiel_ActorSlots.gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c,
							(inverse_bonus_factor * base_total_price),
							market_index
						) &&
						trade_ui_slot[0xc] >= 0) {
						one_currency_unit = gm_ConvertUnitsToAmount(1, market_index);
						if (abs((inverse_bonus_factor * quantity_float * unit_price - base_total_price)) <
							one_currency_unit) {
							production_bonus_factor = 1.0f;
						}
						if (trade_flags & 8) {
							if (destination_inventory) {
								if (!d2_DispatchTutorialEvent(0x29, (int) market_building, 0, *trade_ui_slot)) {
									goto next2;
								}
								d2_DispatchTutorialInput(0x29, (int) market_building, 0, *trade_ui_slot);
							}
							else {
								if (!d2_DispatchTutorialEvent(0x27, (int) market_building, 0, *trade_ui_slot)) {
									goto next2;
								}
								d2_DispatchTutorialInput(0x27, (int) market_building, 0, *trade_ui_slot);
							}
						}
						else if (trade_flags & 1) {
							if (destination_inventory) {
								if (!d2_DispatchTutorialEvent(0x2a, (int) market_building, 0, *trade_ui_slot)) {
									goto next2;
								}
								d2_DispatchTutorialInput(0x2a, (int) market_building, 0, *trade_ui_slot);
							}
							else {
								if (!d2_DispatchTutorialEvent(0x25, (int) market_building, 0, *trade_ui_slot)) {
									goto next2;
								}
								d2_DispatchTutorialInput(0x25, (int) market_building, 0, *trade_ui_slot);
							}
						}
						cm_SendSellObjekt(
							destination_entity_id,
							*(int*) (source_storage_record + 2),
							*trade_ui_slot,
							transfer_quantity,
							market_index,
							(unit_price / production_bonus_factor)
						);
						if (unit_price != 0.0f && production_bonus_factor != 1.0) {
							io_FormatTextBuffer(
								price_message,
								0xec,
								(int) (base_total_price * production_bonus_factor - base_total_price)
							);
							d2_ShowStatusBanner(price_message);
							sb_PlayVoice(0, "RollenKurz_s_01", 1, 0x3f, 0x7f, 0, 0);
						}
						d2_SetElementValue(
							trade_ui_slot[4],
							0,
							trade_ui_slot[0xc],
							d2_GetControlValue(trade_ui_slot[4]) - transfer_quantity,
							0
						);
					}
				}
			}
		next2:
			trade_ui_slot += 0xe;
		} while ((int) trade_ui_slot < ((int) ((Slot_778da0(*)[16])(&produktion_Storage.d2_StockUiSlots)) + 0x380));
	}
	cm_EndCommandSync();
	while (!cm_AreQueuedCommandsDone()) {
		cm_StepCommandQueue();
	}
	return 1;
}

/* --- d2_CalcTradeCartCost.c --- */

typedef struct {
	int id;
	int pad4[3];
	int h;
	char pad14[0x24];
} TRADE_CART_SLOT;
/* SIZE 0x38 */

extern int d2_PendingTradeCartCostDelta;

/* ADDRESS: GOLDDETL 0x0059cf50 */
/* ADDRESS: GOLDDE 0x005af010 */
void d2_CalcTradeCartCost(unsigned char* building, float unused, int mode)
{
	float sum;
	BUILDING_PROTOTYPE* rec;
	int kind;
	int i;
	int n;
	float v;

	sum = 0.0f;
	rec = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*building];
	if (*building == 0x47) {
		kind = *(int*) (building + 0x65);
	}
	else {
		kind = gm_ActiveTownIndex;
	}
	for (i = 0; i < 8; i++) {
		if (((TRADE_CART_SLOT*) ((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots))[i].h != -1 &&
			d2_GetControlValue(((TRADE_CART_SLOT*) ((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots))[i].h) !=
				0) {
			n = d2_GetControlValue(((TRADE_CART_SLOT*) ((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots))[i].h);
			if (n != 0) {
				if (rec->category == 10) {
					v =
						(gm_GetSeasonPrice(
							 ((TRADE_CART_SLOT*) ((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots))[i].id,
							 (char) kind
						 ) *
						 1.1);
				}
				else {
					v = gm_GetSeasonPrice(
							((TRADE_CART_SLOT*) ((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots))[i].id,
							(char) kind
						) *
						*(float*) (building + 0x49);
				}
				if (mode == 2 || mode == 4) {
					v = gm_GetSeasonPrice(
						((TRADE_CART_SLOT*) ((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots))[i].id,
						building[0x65]
					);
				}
				sum += n * v;
			}
		}
	}
	for (i = 0; i < 16; i++) {
		if (((TRADE_CART_SLOT*) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots))[i].h != -1 &&
			d2_GetControlValue(((TRADE_CART_SLOT*) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots))[i].h) != 0) {
			n = d2_GetControlValue(((TRADE_CART_SLOT*) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots))[i].h);
			if (n != 0) {
				if (rec->category == 10) {
					v =
						(gm_GetSeasonPrice(
							 ((TRADE_CART_SLOT*) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots))[i].id,
							 (char) kind
						 ) *
						 1.1);
				}
				else {
					v = gm_GetSeasonPrice(
							((TRADE_CART_SLOT*) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots))[i].id,
							(char) kind
						) *
						*(float*) (building + 0x49);
				}
				if (mode == 2 || mode == 4) {
					v = gm_GetSeasonPrice(
						((TRADE_CART_SLOT*) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots))[i].id,
						building[0x65]
					);
				}
				sum += n * v;
			}
		}
	}
	d2_PendingTradeCartCostDelta = -sum;
}

/* --- d2_OpenTransportPanel.c --- */

/* ADDRESS: GOLDDETL 0x0059d0e0 */
/* ADDRESS: GOLDDE 0x005af1a0 */
void d2_OpenTransportPanel(void* obj)
{
	d2_RunTradeInventoryPanel((int) obj, 1);
}

/* --- d2_OpenLagerTradeMode2.c --- */

/* ADDRESS: GOLDDETL 0x0059d0f0 */
/* ADDRESS: GOLDDE 0x005af1b0 */
void d2_OpenLagerTradeMode2(void* p)
{
	d2_RunTradeInventoryPanel((int) p, 2);
}

/* --- d2_OpenShopTradePanel.c --- */

/* ADDRESS: GOLDDETL 0x0059d100 */
/* ADDRESS: GOLDDE 0x005af1c0 */
void d2_OpenShopTradePanel(void* p)
{
	d2_RunTradeInventoryPanel((int) p, 4);
}

/* --- d2_RunTradeInventoryPanel.c --- */

int d2_CreateButtonRow(int, int, int*, int, ...);

void d2_DrawPanelFrame(int, int, int);
void d2_ResetBuildingUiSlots(void);
int d2_AddElementToWindow(D2_COORD, D2_COORD, int, int);
void d2_OpenEntityQuickSlots(int, int, int, unsigned short, int);
int gm_HasActiveSpecialObject(char*, int);
int d2_BuildProduktionSlotGrid(int, int);
int d2_LayoutProduktionSlotGrid(int, int, int, int);
int d2_SyncWareProduktionSlotGrid(int, int);
int d2_RefreshWorkshopInventoryGrids(int, int, int, int);
int d2_SyncProduktionSlotGrid(int, int);
int gm_IsWarehouse(int);

void d2_CloseWindow(int);

int d2_CreateChildWindow(D2_COORD, D2_COORD, D2_COORD, D2_COORD, int, int);

int gm_NextEntityQueryMatch(void);

int d2_SetFormVisibility(int, int);
void d2_RunTradeRouteEditor(char*);
int gm_GetStorageSlotCapacity(int, int);
int d2_AddWindowField(int, int, int, int, int);
int d2_UpdateActiveItemSlots(void);
void d2_AddDisplayCounter(int key, int amt);
void d3_EndCameraAndUiMode(void);
float gm_GetSeasonPrice(int, unsigned char);
float gm_RandomFloat01(void);

int gm_PackGameTime(int, int);

float eval_ObjektPreis2Credits(int, char);

int gm_eval_SlotVoll(int, int, int);

#ifdef REBREW_GOLD
void d3snd_PlayWorkerOrderVoice(void);
#endif

/* One 0xf0-byte inventory entity slot. Only the eight bytes at +0x0c..+0x18
   and the two three-int arrays at +0xd8 are written by the native body so far;
   everything between them is still an unnamed region. */
typedef struct {
	int entity_ptr;
	int action_ptr;
	int is_selected;
	int entity_control_id;
	int child_window_id;
	int entity_gauge_id;
	int entity_icon_id;
	int trade_route_control_id;
	char pad20[0xb8];
	int item_control_ids[3];
	int item_capacity_gauge_ids[3];
} TRADE_INVENTORY_ENTITY_SLOT;

/*
 * Trade/transport inventory panel controller, frameless __chkstk frame
 * 0x1848 with saved ebx, ebp, esi, edi; arg1 at 0x184c, arg2 at 0x1850.
 * Frame offsets: scalars 0x00..0xb8, repair clock 0xb8, button ids 0xd4,
 * type ids 0xf0, x offsets 0x10c, scroll buttons 0x130, row ids 0x138,
 * entity stats 0x158, dialog workspace 0x210, 16 entity slots of 0xf0 at
 * 0x6d8, two 0x100 text buffers at 0x15d8/0x16d8, int[32] at 0x17d8.
 */
typedef struct TRADE_ENTITY_STATS {
	int slot_count;
	int ware_count;
	int capacity[16];
	unsigned short ware[16];
	int quantity[16];
	int v0A8;
	int v0AC;
	int load_value;
	int storage_kind;
} TRADE_ENTITY_STATS;

/* the repair clock block and the element under the cursor */
typedef struct {
	int repair_time_start;
	int repair_time_hour;
	int repair_time_slice;
	int repair_time_tail;
	int packed_repair_time;
	int max_condition_loss;
	int current_element_id;
} TRADE_PANEL_STATE;

/* control ids filled by d2_CreateButtonRow */
typedef struct {
	int destination_row_id;
	int repair_row_id;
	int new_cart_row_id;
	int sell_row_id;
	int v148;
	int v14C;
	int v150;
	int v154;
} TRADE_PANEL_ROW_IDS;

typedef struct {
	char first_status_buffer[0x100];
	char second_status_buffer[0x100];
	char selected_entity_list[0x80];
} TRADE_PANEL_BUFFERS;

extern char* d2_InventoryPanelEntity;
extern int d2_SelectedEntityUiFlags;
D2_ITEM_BUTTON d2_InventoryItemButtons[6];
int d2_ScrollbarDownButtonId;
#define ROW(offset) ((D2_GUI_CONTROL*) ((char*) d2_GuiElementTable + (offset)))
#define WINDOW_FRAME_ID(n) (*(int*) (D2_WINDOW_FRAME_IDS + (n) * D2_WINDOW_SIZE))

/* The two client families use other table names and keep these values in other places of the frame:
 * Gold holds each group of the panel state in one block and has separate cart row pointers. */
#ifdef REBREW_GOLD
#define gm_ClockTimestampNow (*(int*) (&gm_ClockTimestampNow))
#define d2_ClearSelectedControl d2_ResetSelectedControl
#define PANEL_FORM_ID s1.panel_form_id
#define TRADE_TOWN_INDEX trade_town_index
#define s2 s1
#define s4 s3
#else

#define PANEL_FORM_ID panel_form_id
#define TRADE_TOWN_INDEX s1.trade_town_index
#define cart_slot v24
#define cart_item v30
#define overlay_item v30
#endif

/* ADDRESS: GOLD 0x005af320 */
/* ADDRESS: GOLDTL 0x005ba910 */
/* ADDRESS: GOLDDETL 0x0059d110 */
/* ADDRESS: GOLDDE 0x005af1d0 */
int d2_RunTradeInventoryPanel(int buildingArg, int modeFlags)
{
	TRADE_PANEL_STATE panel;
	struct {
		int down;
		int up;
	} scroll_ids;
	TRADE_PANEL_ROW_IDS row_ids;
	char dialog_workspace[0x4c8];
	TRADE_INVENTORY_ENTITY_SLOT entity_slots[16];
	TRADE_PANEL_BUFFERS buffers;
	struct {
#ifdef REBREW_GOLD
		int panel_form_id;
#else
		int trade_town_index;
#endif
		int v38;
		int v3c;
		int v40;
		int item_filter_object;
#ifndef REBREW_GOLD
	} s1;
	struct {
#endif
		int has_cart_selection;
		int v4c;
		float production_bonus;
		int repair_button_id;
		int sell_button_id;
#ifdef REBREW_GOLD
	} s1;
#else
	} s2;
#endif
	struct {
		int has_active_item_slots;
		float sale_multiplier;
		int is_building_kind_10;
#ifndef REBREW_GOLD
	} s3;
	struct {
#endif
		int new_cart_button_id;
		int cart_management_mode;
		int building_prototype;
		int option_control_id;
		int original_building;
		int market_stall_mode;
		float v84;
		int v88;
		float storage_sale_price;
		int previous_option_value;
		int storage_prototype;
		int v98;
		int trade_control_offset;
		int destination_button_id;
#ifdef REBREW_GOLD
	} s3;
#else
	} s4;
#endif
	struct {
		int trade_control_id;
		int form_text_control_id;
	} s5;
	char escort_sync_storage;
	int vA4;
	int sold;
#ifdef REBREW_GOLD
	int trade_town_index;
#else
	int panel_form_id;
#endif
	int v30;

	int trade_building;
	int storage_object;
	int v1c;
	int row_qty;
	int v20;
	int v24;
	int v10;
	int unit_price;
	int row_a;
	int row_b;
	int v28_i;
	int slot_index;
	int items_left;
#ifdef REBREW_GOLD
	int cart_slot;
	int cart_item;
	int overlay_item;
#endif
	float v28_fl;
	int idx;
	int i;
	int j;
	OBJECT_INSTANCE* h;
	int slot_value;
	float repair_price;
	TRADE_INVENTORY_ENTITY_SLOT* e;

	storage_object = 0;
	s1.item_filter_object = 0;
	s4.storage_prototype = 0;
	s4.original_building = buildingArg;
	s4.v88 = 0;
	{
		int item_x_offsets[9] = {0x51, 0, 0, 0x30, 0x71, 0, 0x11, 0x52, 0x93};
		TRADE_ENTITY_STATS stats = {0};
		s1.v38 = 0;
		s3.is_building_kind_10 = 0;
		s1.v40 = 0;
		s1.v3c = 0;
		s2.v4c = 0;
		s3.has_active_item_slots = 0;
		s2.production_bonus = 1.0f;
		s4.previous_option_value = -1;
		{
			int building_button_ids[7] = {-1, -1, -1, -1, -1, -1, -1};
			int building_type_ids[7] = {0x95, 0x92, 0x93, 0x94, 0x97, 0x96, 0x2db};
			vA4 = -1;
			trade_building = buildingArg;
			s4.market_stall_mode = modeFlags & 8;
			if (s4.market_stall_mode != 0) {
				vA4 = d2_LoadForm(d2_ViewportWidth - 0x68, 0x106, "panel\\infopanel_marktstand");
				for (i = 0; i < 7; i++) {
					int d;

					d = d2_CreateWindowTextButton(
						0,
						0xc + i * 0x18,
						(int) txt_TextTable.txt_TextEntries[TXT_ROUTING_CATEGORY_LABELS + i]
					);
					building_button_ids[i] = d;
					if (*(unsigned short*) *(int*) ((int) &sv_SelectedBuilding) == building_type_ids[i]) {
						int k;

						k = d * sizeof(D2_GUI_CONTROL);
						ROW(k)->value_038 = 1;
						ROW(k)->value_03c = 1;
					}
				}
				trade_building = *(int*) ((int) &gm_MarketEntity);
			}

			*(char*) ((int) &cm_LastCartEscortCount) = 0;
			idx = *(unsigned char*) trade_building;
			s4.building_prototype = *(int*) ((int) &gm_QueryBaseRegistry.lpGebaeudePROT) + idx + idx * 0x24c;

			if (*(int*) ((int) &sv_SelectedBuilding) != 0) {
				s4.cart_management_mode = modeFlags & 1;
				if (s4.cart_management_mode != 0) {
					/* 0x5bab5a: refresh slot 0xff, then the 0x2a and 0x116 rows */
					s1.item_filter_object =
						(int) gm_QueryEntities(*(int*) (*(int*) ((int) &sv_SelectedBuilding) + 0x14), 2, 0, 0xff, 6);
					storage_object =
						(int) gm_QueryEntities(*(int*) (*(int*) ((int) &sv_SelectedBuilding) + 0x14), 2, 4, 5, 6);
					if (storage_object == 0) {
						storage_object =
							(int) gm_QueryEntities(*(int*) (*(int*) ((int) &sv_SelectedBuilding) + 0x14), 1, 4, 0x11);
						if (storage_object == 0) {
							storage_object = (int) gm_QueryEntities(*(int*) (trade_building + 0x5d), 2, 0, 0x2a, 6);
							if (storage_object == 0) {
								storage_object =
									(int) gm_QueryEntities(*(int*) (trade_building + 0x5d), 2, 0, 0x116, 6);
							}
						}
					}
				}
				else if (modeFlags == 2) {
					/* 0x5babe5: the a2 == 2 / a2 == 4 rows, nothing otherwise */
					storage_object = (int)
						gm_QueryEntities(*(int*) (*(int*) ((int) &sv_SelectedBuilding) + 0x14), modeFlags, 0, 0x1db, 6);
				}
				else if (modeFlags == 4) {
					storage_object =
						(int) gm_QueryEntities(*(int*) (*(int*) ((int) &sv_SelectedBuilding) + 0x14), 2, 0, 0x1dc, 6);
				}
				else {
					goto l_after;
				}
			}
			else {
				s4.cart_management_mode = modeFlags & 1;
				if (s4.cart_management_mode != 0) {
					/* 0x5bac1b: entity slot rows without an open container */
					storage_object = (int) gm_QueryEntities(*(int*) (trade_building + 0x5d), 2, 0, 0x2a, 6);
					if (storage_object == 0) {
						storage_object = (int) gm_QueryEntities(*(int*) (trade_building + 0x5d), 2, 0, 0x116, 6);
					}
				}
				else if (modeFlags == 2) {
					storage_object = (int) gm_QueryEntities(*(int*) (trade_building + 0x5d), modeFlags, 0, 0x1db, 6);
				}
				else if (modeFlags == 4) {
					storage_object = (int) gm_QueryEntities(*(int*) (trade_building + 0x5d), 2, 0, 0x1dc, 6);
				}
				else {
					goto l_after;
				}
			}
			if (storage_object == 0) {
				goto l_after;
			}

			/* 0x5bac7d: the packet header word indexes the 0x41-byte record table */
			{
				int pk;

				pk = *(unsigned short*) (char*) storage_object;
				s4.storage_prototype = pk + (*(int*) ((int) &lpObjektePROT) + (pk << 6));
			}

		l_after:
			/* 0x5bac98: clear the 16 entity slots */
			for (i = 0; i < 16; i++) {
				entity_slots[i].entity_control_id = -1;
				entity_slots[i].child_window_id = -1;
				entity_slots[i].entity_gauge_id = -1;
				entity_slots[i].entity_icon_id = -1;
				entity_slots[i].entity_ptr = 0;
				entity_slots[i].action_ptr = 0;
				entity_slots[i].is_selected = 0;
				for (j = 0; j < 3; j++) {
					entity_slots[i].item_control_ids[j] = -1;
					entity_slots[i].item_capacity_gauge_ids[j] = -1;
				}
			}

			/* 0x5bacd6: open the panel window and select its fourth page */
			d2_DispatchTutorialInput(0x23, buildingArg, 0, 0);
			PANEL_FORM_ID = d2_LoadForm(0, 0, (char*) "Handel\\Handel_Transport");
			d2_CenterDialogWindows(PANEL_FORM_ID);
			d2_SetForm(PANEL_FORM_ID, 4);

			if (s4.cart_management_mode != 0) {
				/* 0x5bad0e: four row ids through the shared layout helper */
				d2_CreateButtonRow(
					*(int*) ((int) &d2_CurrentWindowId),
					0,
					&row_ids.destination_row_id,
					4,
					*(int*) ((int) txt_TextTable.txt_TextEntries + 0x34c),
					*(int*) ((int) txt_TextTable.txt_TextEntries + 0x348),
					*(int*) ((int) txt_TextTable.txt_TextEntries + 0x344),
					*(int*) ((int) txt_TextTable.txt_TextEntries + 0x350)
				);
				s4.destination_button_id = row_ids.destination_row_id;
				s4.new_cart_button_id = row_ids.new_cart_row_id;
				s2.sell_button_id = row_ids.sell_row_id;
				TRADE_TOWN_INDEX = *(unsigned char*) &gm_ActiveTownIndex;
				s2.repair_button_id = row_ids.repair_row_id;
			}
			else {
				/* 0x5bad6d: one row id, then the entity's own selection field */
				d2_CreateButtonRow(
					*(int*) ((int) &d2_CurrentWindowId),
					0,
					&row_ids.destination_row_id,
					1,
					*(int*) ((int) txt_TextTable.txt_TextEntries + 0x34c)
				);
				s4.destination_button_id = row_ids.destination_row_id;
				s2.repair_button_id = -1;
				s4.new_cart_button_id = -1;
				s2.sell_button_id = -1;
				TRADE_TOWN_INDEX = *(int*) (trade_building + 0x65);
			}

			/* 0x5bada3: page zero, then the transport-entity branch */
			d2_SetForm(PANEL_FORM_ID, 0);

			if (modeFlags == 2) {
				s1.v40 = 1;
				s2.production_bonus = gm_CalcLevelProductionBonus(*(unsigned short*) ((int) &gm_LocalPlayerSlot));
			}
			else if (modeFlags == 4) {
				s1.v3c = 1;
				s2.production_bonus = gm_CalcLevelProductionBonus(*(unsigned short*) ((int) &gm_LocalPlayerSlot));
			}
			else if (*(short*) (trade_building + 0x27) != *(short*) ((int) &gm_LocalPlayerSlot)) {
				if (*(char*) s4.building_prototype == 0xa) {
					s3.is_building_kind_10 = 1;
					/* 0x5bae4e: the owner lookup now goes through the building the search returns */
					s4.original_building = (int) gm_StartFilteredEntitySearch(1, 0, 0x44);
					s1.v40 = 1;
					s2.production_bonus = gm_CalcLevelProductionBonus(*(unsigned short*) ((int) &gm_LocalPlayerSlot));
				}
				s1.v3c = 1;
				if (s2.repair_button_id != -1) {
					d2_SetSlotVisibility(s2.repair_button_id, 0);
				}
				if (s4.new_cart_button_id != -1) {
					d2_SetSlotVisibility(s4.new_cart_button_id, 0);
				}
				if (s2.sell_button_id != -1) {
					d2_SetSlotVisibility(s2.sell_button_id, 0);
				}
			}
			else {
				s2.v4c = 1;
			}

			d2_SetForm(PANEL_FORM_ID, 0);

			/* 0x5baec2: status-line message id for the current container state */
			if (*(int*) ((int) &d2_VisitedBuilding) == 0 && *(int*) ((int) &d2_InteriorBuilding) == 0) {
				d2_DrawPanelFrame(*(int*) ((int) &d2_CurrentWindowId), 0x70b, 0x73f);
			}
			else {
				int msg;
				unsigned char kind;

				kind = *(unsigned char*) s4.building_prototype;
				msg = 0x70b;
				if (kind == 0x13 || kind == 4 || kind == 0x10) {
					msg = 0x72f;
				}
				else if (kind == 8 || kind == 0xe) {
					msg = 0x70f;
				}
				else if (kind == 6) {
					msg = 0x713;
				}
				else if (kind == 0x16) {
					msg = 0x717;
				}
				else if (kind == 0xd || kind == 0xc || kind == 0xb) {
					msg = 0x71b;
				}
				else if (kind == 2 || kind == 7) {
					msg = 0x737;
				}
				/* the native arms push 0x73f when the trade flag is set */
				if (s1.v3c == 0) {
					d2_DrawPanelFrame(*(int*) ((int) &d2_CurrentWindowId), msg, 0x741);
				}
				else {
					d2_DrawPanelFrame(*(int*) ((int) &d2_CurrentWindowId), msg, 0x73f);
				}
			}

			D2_WINDOW_SCROLLBAR(
				0x270,
				0x15c,
				*(int*) ((int) &d2_CurrentWindowId),
				D2_GET_FORM_WINDOW(PANEL_FORM_ID, 2),
				0x5e2,
				&scroll_ids.down,
				&scroll_ids.up,
				&s5.form_text_control_id
			);
			GUI(s5.form_text_control_id).font = 0x54;
			d2_SetForm(PANEL_FORM_ID, 3);

			if (modeFlags == 2) {
				io_AppendText(
					(char*) (0xd0),
					(char*) (((int) gm_TownBaseBlock.gm_TownTable) + *(int*) (trade_building + 0x65) * 0x2f4)
				);
			}
			else if (modeFlags == 4) {
				io_AppendText(
					(char*) (0xcf),
					(char*) (((int) gm_TownBaseBlock.gm_TownTable) + *(int*) (trade_building + 0x65) * 0x2f4)
				);
			}
			else if (
				*(int*) ((int) &sv_SelectedBuilding) != 0 && *(int*) ((int) &d2_VisitedBuilding) == 0 &&
				*(int*) ((int) &d2_InteriorBuilding) == 0
			) {
				io_AppendText((char*) (TXT_OBJEKT_NAMES +
									   *(unsigned short*) (*(int*) ((int) &sv_SelectedBuilding)) * 2));
			}
			else {
				if (s1.v3c == 0) {
					io_AppendText((char*) (0xcc));
				}
				else {
					io_AppendText((char*) (0xcd));
				}
			}

			d2_SetForm(PANEL_FORM_ID, 2);
			d2_ResetBuildingUiSlots();
			d2_SetOverlayAnimation(0, 0);
			d2_SetForm(PANEL_FORM_ID, 0);

			d2_OpenEntityQuickSlots(
				*(int*) ((int) &d2_CurrentWindowId),
				0x172,
				0x64,
				*(unsigned short*) ((int) &gm_LocalPlayerSlot),
				0x1f3c
			);
			d2_SetForm(PANEL_FORM_ID, 0);
			s4.option_control_id = d2_AddElementToWindow(0x261, 0xd2, 0x528, *(int*) ((int) &d2_CurrentWindowId));
			{
				int k;
				k = s4.option_control_id * sizeof(D2_GUI_CONTROL);
				ROW(k)->flags_1d0 = 3;
				ROW(k)->value_058 = 1;
			}
			s5.trade_control_id = d2_AddElementToWindow(0x261, 0x104, 0x527, *(int*) ((int) &d2_CurrentWindowId));
			s4.trade_control_offset = s5.trade_control_id * sizeof(D2_GUI_CONTROL);
			ROW(s4.trade_control_offset)->flags_1d0 = 3;
			d2_ResetUiInputAndBounds();

			do {
				/* 0x5bb193: entity gate, then the trade-row lookup for the status code */
				if ((*(int*) ((int) &d2_SelectedEntityUiFlags) & 0x200) == 0 &&
					gm_IsGebaeudeOpen((unsigned char*) trade_building, 0, 0) == 0) {
					if (*(short*) ((int) &gm_LocalPlayerSlot) != *(short*) (trade_building + 0x27)) {
						s1.v40 = 0;
						s1.v3c = 0;
						s2.v4c = 0;
					}
					else {
						s2.v4c = 1;
					}
				}
				else if (*(short*) (trade_building + 0x27) != *(short*) ((int) &gm_LocalPlayerSlot)) {
					if (*(char*) s4.building_prototype == 0xa) {
						s3.is_building_kind_10 = 1;
						s1.v40 = 1;
					}
					s1.v3c = 1;
				}
				else {
					s2.v4c = 1;
				}
				if (gm_HasActiveSpecialObject(
						(char*) (((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable)) +
								 (int) (*(unsigned short*) ((int) &gm_LocalPlayerSlot)) * 0x21c),
						0x299
					) != 0) {
					s1.v3c = 1;
				}
				/* 0x5bb232: push the matching selection row into slot s4.v88 */
				if (s4.market_stall_mode != 0 && *(int*) ((int) &d2_MouseInputTables.d2_DialogButtonAction) != -1) {
					for (i = 0; i < 7; i++) {
						if (*(int*) ((int) &d2_CurrentElementId) == building_button_ids[i]) {
							s4.v88 = (int) gm_QueryEntities(0, 2, 7, 0, building_type_ids[i]);
							*(int*) ((int) &d2_DialogCloseRequested) = 1;
						}
					}
				}

				/* 0x5bb287: hand the selected packet to the matching dialog module */
				if (*(char*) s4.building_prototype == 0xa) {
					if (storage_object != 0) {
						s1.v38 = d2_BuildProduktionSlotGrid(storage_object, s1.item_filter_object);
						d2_LayoutProduktionSlotGrid(PANEL_FORM_ID, 1, 1, trade_building);
					}
				}
				else {
					if (storage_object != 0) {
						if (*(char*) s4.storage_prototype == 5) {
							s1.v38 = d2_SyncWareProduktionSlotGrid(trade_building, storage_object);
							d2_RefreshWorkshopInventoryGrids(PANEL_FORM_ID, 1, 1, trade_building);
						}
						else if (*(char*) s4.storage_prototype == 0x11) {
							s1.v38 = d2_SyncProduktionSlotGrid(trade_building, storage_object);
							d2_DrawProduktionSlotGrid(PANEL_FORM_ID, 1, 1, trade_building, (short*) storage_object);
						}
					}
				}

				/* 0x5bb30b: release every entity slot and the handles it owns */
				for (i = 0; i < 16; i++) {
					if (entity_slots[i].entity_ptr == 0) {
						continue;
					}
					{
						if (gm_QueryEntities(
								*(int*) (s4.original_building + 0x5d),
								2,
								1,
								*(int*) (entity_slots[i].entity_ptr + 2),
								3,
								(int) (*(unsigned short*) ((int) &gm_LocalPlayerSlot))
							) == 0 ||
							entity_slots[i].action_ptr != 0 ||
							(gm_IsWarehouse(buildingArg) != 0 && gm_CanTradeWithObject(
																	 (BUILDING_RECORD*) buildingArg,
																	 (OBJECT_INSTANCE*) entity_slots[i].entity_ptr
																 ) == 0)) {
							if (entity_slots[i].entity_control_id != -1) {
								entity_slots[i].entity_ptr = 0;
								d2_DestroyElement(entity_slots[i].entity_control_id);
								entity_slots[i].entity_control_id = -1;
								entity_slots[i].action_ptr = 0;
							}
							for (j = 0; j < 3; j++) {
								if (entity_slots[i].item_control_ids[j] != -1) {
									d2_DestroyElement(entity_slots[i].item_control_ids[j]);
									d2_RemoveElement(entity_slots[i].item_capacity_gauge_ids[j]);
									entity_slots[i].item_control_ids[j] = -1;
									entity_slots[i].item_capacity_gauge_ids[j] = -1;
								}
							}
							d2_RemoveElement(entity_slots[i].entity_gauge_id);
							entity_slots[i].entity_gauge_id = -1;
							d2_DestroyElement(entity_slots[i].entity_icon_id);
							entity_slots[i].entity_icon_id = -1;
							d2_DestroyElement(entity_slots[i].trade_route_control_id);
							entity_slots[i].trade_route_control_id = -1;
							if (entity_slots[i].child_window_id != -1) {
								d2_CloseWindow(entity_slots[i].child_window_id);
								entity_slots[i].child_window_id = -1;
							}
						}
					}
				}

				/* 0x5bb419: fill the visible slot table from the trade container */
				v20 = (int) gm_QueryEntities(
					*(int*) (s4.original_building + 0x5d),
					2,
					4,
					0x1d,
					3,
					(int) (*(unsigned short*) ((int) &gm_LocalPlayerSlot))
				);
				for (v30 = 0; v30 < 0x10; v20 = gm_NextEntityQueryMatch(), v30++) {
					if (v20 == 0) {
						break;
					}
					d2_SetForm(PANEL_FORM_ID, 2);
					if (gm_IsWarehouse(buildingArg) != 0) {
						if (gm_CanTradeWithObject((BUILDING_RECORD*) buildingArg, (OBJECT_INSTANCE*) v20) == 0) {
							continue;
						}
					}
					/* an entity that already owns a slot is left where it is */
					for (i = 0; i < 16; i++) {
						if (entity_slots[i].entity_ptr != 0 &&
							*(int*) (entity_slots[i].entity_ptr + 2) == *(int*) (v20 + 2)) {
							break;
						}
					}
					if (i < 16) {
						continue;
					}
					for (v24 = 0; v24 < 16; v24++) {
						if (entity_slots[v24].entity_ptr == 0) {
							break;
						}
					}
					j = (int) he_StartHandlungSearch(
						3,
						0,
						0xf,
						2,
						(*(unsigned short*) ((int) &gm_LocalPlayerSlot)),
						3,
						*(int*) (v20 + 2)
					);
					if (v24 >= 16) {
						continue;
					}
					if (j != 0) {
						continue;
					}
					{
						int ctrl_id;
						int icon_id;
						int route_id;
						int child_win;
						int h;

						entity_slots[v24].entity_ptr = v20;
						h = (int) (*(short*) (*(int*) ((int) &d2_FileObjTable) + 0x1ee7a)) + 0x16;
						ctrl_id = d2_AddElementToWindow(
							0x10,
							v24 * h + 0x16,
							0x4ae + (int) (*(unsigned short*) v20),
							*(int*) ((int) &d2_CurrentWindowId)
						);
						entity_slots[v24].entity_control_id = ctrl_id;
						icon_id =
							d2_AddElementToWindow(0x18, v24 * h + 0x54, 0x5e8, *(int*) ((int) &d2_CurrentWindowId));
						entity_slots[v24].entity_icon_id = icon_id;
						route_id =
							d2_AddElementToWindow(0xac, v24 * h + 0x54, 0x5eb, *(int*) ((int) &d2_CurrentWindowId));
						entity_slots[v24].trade_route_control_id = route_id;
						GUI(icon_id).value_05c = 1;
						GUI(icon_id).flags_1d0 = 0x43;
						*(char*) &GUI(icon_id).payload.bytes[0x40] = ""[0];
						GUI(route_id).value_05c = 1;
						GUI(route_id).flags_1d0 = 0x43;
						strcpy(
							(char*) &GUI(route_id).payload.bytes[0x40],
							txt_TextTable.txt_TextEntries[TXT_TRADE_ROUTE_DEFAULT_NAME]
						);
						d2_SetElementFont(route_id, 0x54);
						entity_slots[v24].entity_gauge_id = d2_AddWindowValueGauge(
							0x4b,
							v24 * h + 0x59,
							0x50,
							0,
							0x64,
							0x65,
							0x2a,
							*(int*) ((int) &d2_CurrentWindowId)
						);
						child_win = d2_CreateChildWindow(
							0x10,
							v24 * h + 0x26,
							0xc8,
							0x40,
							0x10,
							*(int*) ((int) &d2_CurrentWindowId)
						);
						entity_slots[v24].child_window_id = child_win;
						d2_SetElementFont(WINDOW_FRAME_ID(child_win), 0x53);
						GUI(ctrl_id).value_05c = 1;
					}
					i = (int) he_StartHandlungSearch(2, 3, *(int*) (v20 + 2), 0, 0x11);
					while (i != 0) {
						memcpy((char*) (i + 0x52), &gm_ClockTimestampNow, 14);
						*(int*) (i + 0x70) = -1;
						i = (int) he_fn_Handlung();
					}
				}

				/* 0x5bb720: rebind each slot to the row the container returned for it */
				idx = (int) &entity_slots[0].action_ptr;
				for (i = 0x10; i != 0; i--) {
					*(int*) idx = 0;
					idx += 0xf0;
				}
				i = (int) he_StartHandlungSearch(2, 0, 0xf, 2, (*(unsigned short*) ((int) &gm_LocalPlayerSlot)));
				if (i != 0) {
					do {
						for (j = 0; j < 16; j++) {
							if (entity_slots[j].entity_ptr != 0 &&
								*(int*) (i + 0xac) == *(int*) (entity_slots[j].entity_ptr + 2)) {
								entity_slots[j].action_ptr = i;
							}
						}
						i = (int) he_fn_Handlung();
					} while (i != 0);
				}
				s2.has_cart_selection = 0;
				for (v30 = 0; v30 < 16; v30++) {
					/* 0x5bb798: per-slot panel refresh */
					if (entity_slots[v30].child_window_id != -1) {
						*(int*) ((int) &d2_CurrentWindowId) = entity_slots[v30].child_window_id;
						io_AppendText(str_dollar_C);
					}
					idx = entity_slots[v30].entity_ptr;
					if (idx != 0) {
						gm_CalcEntityInventoryStats((char*) idx, (char*) &stats);
						for (j = 0; j < stats.slot_count; j++) {
							int elem = entity_slots[v30].item_control_ids[j];
							if (elem != -1) {
								if (s1.v38 != 0) {
									GUI(elem).disabled = 1;
								}
								else {
									GUI(elem).disabled = 0;
								}
							}
						}
						if ((*(char*) (idx + 0x13) & 0x20) != 0) {
							io_AppendText("$Z%s", 0xde);
						}
						if (entity_slots[v30].entity_gauge_id != -1) {
							d2_SetElementValue(
								entity_slots[v30].entity_gauge_id,
								0,
								0x64,
								(int) (*(unsigned char*) (idx + 0x12))
							);
						}
						if (entity_slots[v30].entity_icon_id != -1) {
							{
								int icon_id = entity_slots[v30].entity_icon_id;

								i = (int) (*(signed char*) (idx + 0x28)) + 0x5e8;
								if (GUI(icon_id).value_008 != i) {
									d2_SetElementImage(icon_id, i);
								}
								j = gm_CalcEscortCost(stats.load_value, (*(signed char*) (idx + 0x28)));
								io_FormatTextBuffer(
									(char*) &GUI(icon_id).payload.bytes[0x40],
									(int) (*(signed char*) (idx + 0x28)) + 0xe4,
									j
								);
								if (*(int*) ((int) &d2_MouseInputTables.d2_DialogButtonAction) != -1 &&
									*(int*) ((int) &d2_CurrentElementId) == icon_id) {
									if ((*(char*) (idx + 0x20) & 1) == 0) {
										int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
										*(signed char*) (idx + 0x28) = (((int) (*(signed char*) (idx + 0x28)) + 1) % 3);
										escort_sync_storage = *(signed char*) (idx + 0x28);
										cm_BeginPacketFieldDelta((char*) idx, *(int*) (idx + 2));
										cm_AppendCommandSyncField(1, 1, 0x28, &escort_sync_storage);
										cm_SendSetAttribute();
									}
									else {
										d2_ShowStatusBanner(txt_TextTable.txt_TextEntries[TXT_TRADE_INVENTORY_BANNER]);
									}
								}
							}
						}
						/* 0x5bb937: item handle, selection frame and the list of owned rows */
						{
							int route_id = entity_slots[v30].trade_route_control_id;
							if (route_id != -1) {
								if (*(char*) (idx + 0x33) != 0) {
									d2_SetControlText(
										route_id,
										(char*) (*(int*) ((int) txt_TextTable.txt_TextEntries + 0x10bac))
									);
								}
								else {
									d2_SetControlText(
										route_id,
										(char*) (*(int*) ((int) txt_TextTable.txt_TextEntries + 0x10ba8))
									);
								}
							}
							if (*(int*) ((int) &d2_MouseInputTables.d2_DialogButtonAction) != -1 &&
								*(int*) ((int) &d2_CurrentElementId) == route_id && (*(char*) (idx + 0x20) & 1) == 0) {
								d2_SetFormVisibility(PANEL_FORM_ID, 0);
								d2_RunTradeRouteEditor((char*) idx);
								d2_SetFormVisibility(PANEL_FORM_ID, 1);
							}
						}
						{
							if ((*(char*) (idx + 0x13) & 0x20) != 0 || (*(char*) (idx + 0x20) & 1) != 0) {
								entity_slots[v30].is_selected = 0;
								GUI(entity_slots[v30].entity_control_id).value_060 = 1;
							}
							else {
								GUI(entity_slots[v30].entity_control_id).value_060 = 0;
							}
							if (entity_slots[v30].is_selected != 0) {
								GUI(entity_slots[v30].entity_control_id).value_03c = 1;
							}
							else {
								GUI(entity_slots[v30].entity_control_id).value_03c = 0;
							}
						}
						gm_CalcEntityInventoryStats((char*) idx, (char*) &stats);
						d2_SetForm(PANEL_FORM_ID, 2);
						{
							for (slot_index = 0; slot_index < stats.slot_count; slot_index++) {
								j = -1;
								for (i = 0; i < stats.ware_count; i++) {
									if (entity_slots[v30].item_control_ids[slot_index] != -1 && stats.ware[i] != 0 &&
										(int) stats.ware[i] + 0xdf ==
											GUI(entity_slots[v30].item_control_ids[slot_index]).value_008) {
										j = i;
										break;
									}
								}
								if (j == -1) {
									if (entity_slots[v30].item_control_ids[slot_index] != -1) {
										d2_DestroyElement(entity_slots[v30].item_control_ids[slot_index]);
										if (entity_slots[v30].item_capacity_gauge_ids[slot_index] != -1) {
											d2_RemoveElement(entity_slots[v30].item_capacity_gauge_ids[slot_index]);
										}
										entity_slots[v30].item_control_ids[slot_index] = -1;
										entity_slots[v30].item_capacity_gauge_ids[slot_index] = -1;
									}
								}
							}
						}
						/* 0x5bbaed: draw the row list of this slot */
						for (v24 = 0; v24 < stats.ware_count; v24++) {
							if (stats.ware[v24] == 0) {
								continue;
							}
							for (v20 = 0; v20 < stats.slot_count; v20++) {
								if (entity_slots[v30].item_control_ids[v20] != -1 &&
									GUI(entity_slots[v30].item_control_ids[v20]).value_008 ==
										(int) stats.ware[v24] + 0xdf) {
									int* qty_ptr;
									int rem;

									i = entity_slots[v30].item_control_ids[v20];
									j = d2_GetControlValue(i);
									if (j > 0) {
										s2.has_cart_selection = 1;
									}
									qty_ptr = &stats.quantity[v24];
									row_qty = stats.capacity[v24];
									d2_SetElementValue(i, 0, *qty_ptr, j);
									rem = qty_ptr != 0 ? *qty_ptr : 0;
									rem -= j;
									d2_SetElementValue(entity_slots[v30].item_capacity_gauge_ids[v20], 0, row_qty, rem);
									{
										GUI(i).flags_1d0 = 0x22;
										GUI(i).value_1dc = -1;
										GUI(i).value_1e0 = 0;
										GUI(i).value_06c = 1;
									}
									sprintf(
										(char*) &GUI(i).payload.bytes[0x40],
										(const char*) "%s~ %li %s",
										*(int*) (((int) txt_TextTable.txt_TextEntries + 0x26a0) +
												 (int) stats.ware[v24] * 8),
										rem,
										*(int*) ((int) txt_TextTable.txt_TextEntries + 0xffa0)
									);
									break;
								}
							}
							if (v20 < stats.slot_count) {
								continue;
							}
							for (i = 0; i < stats.slot_count; i++) {
								if (entity_slots[v30].item_control_ids[i] == -1) {
									int cap;
									int y;

									cap = gm_GetStorageSlotCapacity(stats.storage_kind, stats.ware[v24]);
									j = (&item_x_offsets[0])
										[3 * ((int) (*(unsigned short*) entity_slots[v30].entity_ptr) - 0x134) + i];
#ifdef REBREW_GOLD
									j -= ((D2_GUI_WINDOW*) &(
											  (GOLD_GUI_WINDOW*) (&d2_FramePool.d2_Windows)
										  )[*(int*) ((int) &d2_CurrentWindowId)])
											 ->x;
#else
									j -= ((D2_GUI_WINDOW*) &(
											  (Win_1015f40*) (&d2_FramePool.d2_Windows)
										  )[*(int*) ((int) &d2_CurrentWindowId)])
											 ->x;
#endif
									j += GUI(entity_slots[v30].entity_control_id).x;
									y = ((int) (*(short*) (*(int*) ((int) &d2_FileObjTable) + 0x1ee7a)) + 0x16) * v30 +
										0x1e;
									entity_slots[v30].item_capacity_gauge_ids[i] = d2_AddWindowValueGauge(
										j - 8,
										y - 5,
										0x2f,
										0,
										cap,
										0x6a,
										0x2d,
										*(int*) ((int) &d2_CurrentWindowId)
									);
									{
										int d;
										d = d2_AddWindowField(
											j,
											y,
											(int) stats.ware[v24] + 0xdf,
											0x8a,
											*(int*) ((int) &d2_CurrentWindowId)
										);
										entity_slots[v30].item_control_ids[i] = d;
										d2_SetElementFont(d, 0x54);
									}
									break;
								}
							}
						}
					}
				}

				/* 0x5bbdd5: keep the row selection cursor in sync with the open container */
				if (*(int*) ((int) &d2_InventoryPanelWindowId) != -1) {
					if (s1.v38 == 0) {
						s3.has_active_item_slots = d2_UpdateActiveItemSlots();
						i = d2_GetControlValue(s4.option_control_id);
						if (s4.previous_option_value != i) {
							if (i != 0) {
								d2_SetSlotVisibility(WINDOW_FRAME_ID(*(int*) ((int) &d2_InventoryPanelWindowId)), 1);
								d2_SetForm(PANEL_FORM_ID, 2);
								d2_SetSlotVisibility(WINDOW_FRAME_ID(*(int*) ((int) &d2_CurrentWindowId)), 0);
							}
							else {
								d2_SetSlotVisibility(WINDOW_FRAME_ID(*(int*) ((int) &d2_InventoryPanelWindowId)), 0);
								d2_SetForm(PANEL_FORM_ID, 2);
								d2_SetSlotVisibility(WINDOW_FRAME_ID(*(int*) ((int) &d2_CurrentWindowId)), 1);
							}
						}
						s4.previous_option_value = i;
					}
					else {
						d2_UpdateActiveItemSlots();
					}
				}
				/* 0x5bbeb7: mark the open container row in the item table */
				j = 0;
				i = 0;
				for (idx = 0; idx < 16; idx++) {
					TRADE_INVENTORY_ENTITY_SLOT* slot = &entity_slots[idx];
					unsigned char* ptr = (unsigned char*) slot->entity_ptr;
					if (ptr == 0 || slot->is_selected == 0) {
						continue;
					}
					if (ptr[0x12] < 0x64) {
						j = 1;
					}
					i++;
				}
				if (i != 0) {
					{
						int k;
						k = s4.destination_button_id * sizeof(D2_GUI_CONTROL);
						ROW(k)->disabled = 0;
						ROW(k)->value_060 = 0;
					}
					if (s2.sell_button_id != -1) {
						{
							int k;
							k = s2.sell_button_id * sizeof(D2_GUI_CONTROL);
							ROW(k)->disabled = 0;
							ROW(k)->value_060 = 0;
						}
					}
					if (s4.cart_management_mode != 0) {
						/* the native body also stores through a -1 row here */
						if (j == 0 || s2.repair_button_id == -1) {
							int k = s2.repair_button_id * sizeof(D2_GUI_CONTROL);
							ROW(k)->disabled = 1;
							ROW(k)->value_060 = 1;
						}
						else {
							int k = s2.repair_button_id * sizeof(D2_GUI_CONTROL);
							ROW(k)->disabled = 0;
							ROW(k)->value_060 = 0;
						}
					}
				}
				else {
					{
						int k;
						k = s4.destination_button_id * sizeof(D2_GUI_CONTROL);
						ROW(k)->disabled = 1;
						ROW(k)->value_060 = 1;
					}
					if (s4.cart_management_mode != 0) {
						if (s2.sell_button_id != -1) {
							{
								int k;
								k = s2.sell_button_id * sizeof(D2_GUI_CONTROL);
								ROW(k)->disabled = 1;
								ROW(k)->value_060 = 1;
							}
						}
						if (s2.repair_button_id != -1) {
							{
								int k;
								k = s2.repair_button_id * sizeof(D2_GUI_CONTROL);
								ROW(k)->disabled = 1;
								ROW(k)->value_060 = 1;
							}
						}
					}
				}
				if (s1.v38 == 0 && s3.has_active_item_slots == 0) {
					ResetDisplayCounters();
				}
				if (s2.has_cart_selection != 0) {
					/* 0x5bbff0: refresh the three owned-row handles of every filled slot */
					for (v10 = 0; v10 < 16; v10++) {
						if (entity_slots[v10].entity_ptr != 0) {
							for (j = 0; j < 3; j++) {
								if (entity_slots[v10].item_capacity_gauge_ids[j] != -1) {
									i = entity_slots[v10].item_control_ids[j];
									d2_AddDisplayCounter(GUI(i).value_008, d2_GetControlValue(i));
								}
							}
						}
					}
				}

				/* 0x5bc052: tear the display counters down before the panel reloads */
				if (*(int*) ((int) &(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) != 0) {
					if (CountDisplayCounters() != 0) {
						d2_ClearSelectedControl();
						for (j = 0; j < 16; j++) {
							if (entity_slots[j].entity_ptr != 0) {
								for (i = 0; i < 3; i++) {
									if (entity_slots[j].item_control_ids[i] != -1) {
										d2_SetElementValue(entity_slots[j].item_control_ids[i], 0, 0, 0);
									}
								}
							}
						}
						for (idx = ((int) ((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots) + 0x10);
							 idx < ((int) ((Slot_778da0(*)[8])(&produktion_Storage.d2_TradeCartUiSlots)) + 0x1d0);
							 idx += 0x38) {
							if (*(int*) idx != -1) {
								d2_SetElementValue(*(int*) idx, 0, 0, 0);
							}
						}
						for (idx = ((int) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots) + 0x10);
							 idx < ((int) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots) + 0x390);
							 idx += 0x38) {
							if (*(int*) idx != -1) {
								d2_SetElementValue(*(int*) idx, 0, 0, 0);
							}
						}
						for (idx = ((int) d2_InventoryItemButtons); idx < ((int) &d2_ScrollbarDownButtonId); idx += 8) {
							if (*(int*) (idx + 4) != 0) {
								d2_SetElementValue(*(int*) idx, 0, 0, 0);
							}
						}
						s2.has_cart_selection = 0;
						s1.v38 = 0;
						s3.has_active_item_slots = 0;
						ResetDisplayCounters();
					}
					else {
						/* 0x5bc131: the panel's own row, or the pending dialog refresh */
						i = s4.option_control_id;
						if (d2_GetControlValue(i) != 0) {
							d2_SetElementValue(i, 0);
							s4.previous_option_value = 0;
						}
						else if (d2_CanCloseWindowDuringTutorial() == 1) {
							*(int*) ((int) &d2_DialogCloseRequested) = 1;
							if (s4.v88 == 0 && *(int*) ((int) &hud_State.d2_SelectedBuilding) == 0) {
								d3_EndCameraAndUiMode();
							}
						}
					}
				}

				if (*(int*) ((int) &d2_MouseInputTables.d2_DialogButtonAction) != -1 && s2.has_cart_selection == 0) {
					if (s1.v38 != 0) {
						for (j = 0; j < 16; j++) {
							if (entity_slots[j].entity_ptr != 0 &&
								entity_slots[j].entity_control_id == *(int*) ((int) &d2_CurrentElementId)) {
								if ((*(char*) (entity_slots[j].entity_ptr + 0x20) & 1) != 0) {
									d2_ShowStatusBanner(txt_TextTable.txt_TextEntries[TXT_TRADE_INVENTORY_BANNER]);
								}
								else {
									entity_slots[j].is_selected = 1;
									idx = entity_slots[j].entity_ptr;
									if (idx != 0) {
										if (s1.v3c == 0 && s2.v4c == 0) {
											io_FormatTextBuffer(
												(char*) buffers.first_status_buffer,
												0xee,
												trade_building
											);
											d2_ShowStatusBanner(buffers.first_status_buffer);
										}
										else {
											idx = (int) gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
											d2_ClearSelectedControl();
											if (gm_RandomFloat01() < 0.25f) {
												ob_TransportFromLager(
													*(int*) (idx + 2),
													(char*) storage_object,
													(char*) trade_building,
													s1.v3c,
													0,
													s2.production_bonus,
													TRADE_TOWN_INDEX,
													modeFlags
												);
											}
											else {
												ob_TransportFromLager(
													*(int*) (idx + 2),
													(char*) storage_object,
													(char*) trade_building,
													s1.v3c,
													0,
													1.0f,
													TRADE_TOWN_INDEX,
													modeFlags
												);
											}
										}
									}
								}
								break;
							}
						}
					}
					else {
						/* 0x5bc3fa: without a container the slot flags are only toggled */
						if (s3.has_active_item_slots != 0) {
							goto l_5bc453;
						}
						for (j = 0; j < 16; j++) {
							if (entity_slots[j].entity_ptr != 0 &&
								*(int*) ((int) &d2_CurrentElementId) == entity_slots[j].entity_control_id) {
								if ((*(char*) (entity_slots[j].entity_ptr + 0x20) & 1) != 0) {
									d2_ShowStatusBanner(txt_TextTable.txt_TextEntries[TXT_TRADE_INVENTORY_BANNER]);
								}
								else {
									entity_slots[j].is_selected = entity_slots[j].is_selected == 0;
								}
							}
						}
					}
				}
				else {
				l_5bc453:
					/* 0x5bc453: the row id of the selection against the shared row tables */
					j = s3.has_active_item_slots;
					idx = ((int*) ((int) d2_TemplatePool.d2_Forms + 0x8))[PANEL_FORM_ID * (D2_FORM_SIZE / 4)];
					if (*(int*) ((int) &d2_mouse_TailRegistry.d2_HoveredWindow) == idx && j != 0 &&
						*(int*) ((int) &(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc))) != 0) {
						if (s2.v4c != 0) {
							/* 0x5bc494: every trade entry of the current row */
							for (i = ((int) d2_InventoryItemButtons); i < ((int) &d2_ScrollbarDownButtonId); i += 8) {
								int slot;

								if (*(int*) (i + 4) == 0) {
									continue;
								}
								slot = (*(unsigned short*) *(int*) (i + 4));
								idx = 1;
								j = d2_GetControlValue(*(int*) i);
								if (j == 0) {
									continue;
								}
								if (s1.v40 != 0) {
									if (s3.is_building_kind_10 != 0) {
										s4.storage_sale_price = gm_GetSeasonPrice(slot, TRADE_TOWN_INDEX) * 0.9;
									}
									else {
										s4.storage_sale_price = gm_GetSeasonPrice(slot, TRADE_TOWN_INDEX) *
																*(float*) (trade_building + 0x49);
									}
								}
								else {
									s4.storage_sale_price = 0.0f;
								}
								if (s1.item_filter_object != 0 &&
									gm_QueryEntities(*(int*) (s1.item_filter_object + 0x14), 1, 0, slot) == 0) {
									idx = 0;
								}
								j = gm_eval_SlotVoll(storage_object, slot, j);
								if (idx == 0 || j == 0) {
									continue;
								}
								cm_SendSellObjekt(
									*(int*) (storage_object + 2),
									*(int*) (*(int*) ((int) &d2_InventoryPanelEntity) + 4),
									slot,
									j,
									TRADE_TOWN_INDEX,
									(s4.storage_sale_price)
								);
								d2_SetElementValue(*(int*) i, 0, 0x64, 0);
							}
						}
						else {
							/* 0x5bc5a2: no trade entry, refresh the pick slot text */
							io_FormatTextBuffer((char*) (dialog_workspace + 0x348), 0xef);
							d2_ShowModalMessageBox((int) (int) (dialog_workspace + 0x348), 0x100);
						}
					}
					else if (
						*(int*) ((int) &d2_mouse_TailRegistry.d2_HoveredWindow) ==
							*(int*) ((int) &d2_InventoryPanelWindowId) &&
						*(int*) ((int) &(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc))) != 0 &&
						s3.has_active_item_slots == 0 && s1.v38 != 0
					) {
						if (s1.v3c == 0 && s2.v4c == 0) {
							io_FormatTextBuffer((char*) buffers.second_status_buffer, 0xee, trade_building);
							d2_ShowStatusBanner(buffers.second_status_buffer);
						}
						else {
							d2_ClearSelectedControl();
							if (gm_RandomFloat01() < 0.25f) {
								ob_TransportFromLager(
									*(int*) (*(int*) ((int) &d2_InventoryPanelEntity) + 4),
									(char*) storage_object,
									(char*) trade_building,
									s1.v3c,
									(int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) +
										(int) (*(unsigned short*) ((int) &gm_LocalPlayerSlot)) * 0x21c,
									s2.production_bonus,
									TRADE_TOWN_INDEX,
									modeFlags
								);
							}
							else {
								ob_TransportFromLager(
									*(int*) (*(int*) ((int) &d2_InventoryPanelEntity) + 4),
									(char*) storage_object,
									(char*) trade_building,
									s1.v3c,
									(int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) +
										(int) (*(unsigned short*) ((int) &gm_LocalPlayerSlot)) * 0x21c,
									1.0f,
									TRADE_TOWN_INDEX,
									modeFlags
								);
							}
							for (idx = ((int) d2_InventoryItemButtons); idx < ((int) &d2_ScrollbarDownButtonId);
								 idx += 8) {
								if (*(int*) (idx + 4) == 0) {
									continue;
								}
								d2_SetElementValue(*(int*) idx, 0, 0, 0);
							}
							io_ClearInputState();
						}
					}
					else if (
						*(int*) ((int) &d2_MouseInputTables.d2_DialogButtonAction) != -1 &&
						s3.has_active_item_slots != 0 &&
						*(int*) ((int) &(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18))) != 0
					) {
						/* 0x5bc700: bind the current row to its slot and lay its rows out */
						v20 = 0;
						for (i = 0; i < 16; i++) {
							if (entity_slots[i].entity_ptr != 0 &&
								entity_slots[i].entity_control_id == *(int*) ((int) &d2_CurrentElementId)) {
								if ((*(char*) (entity_slots[i].entity_ptr + 0x20) & 1) != 0) {
									d2_ShowStatusBanner(txt_TextTable.txt_TextEntries[TXT_TRADE_INVENTORY_BANNER]);
								}
								else {
									entity_slots[i].is_selected = 1;
									v20 = entity_slots[i].entity_ptr;
								}
								break;
							}
						}
						for (idx = 0; v20 != 0 && idx < 6; idx++) {
							int slot;

							h = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (v20 + 0x14), 1, 0, 0x1dd);
							if ((int) d2_InventoryItemButtons[idx].item == 0) {
								continue;
							}
							slot = (*(unsigned short*) (int) d2_InventoryItemButtons[idx].item);
							j = d2_GetControlValue(d2_InventoryItemButtons[idx].btn);
							if (j == 0) {
								continue;
							}
							if (s1.v40 != 0) {
								if (s3.is_building_kind_10 != 0) {
									s4.v84 = gm_GetSeasonPrice(slot, TRADE_TOWN_INDEX) * 0.9;
								}
								else {
									s4.v84 =
										gm_GetSeasonPrice(slot, TRADE_TOWN_INDEX) * *(float*) (trade_building + 0x49);
								}
							}
							else {
								s4.v84 = 0.0f;
							}
							j = gm_eval_SlotVoll((int) h, slot, j);
							if (j == 0) {
								continue;
							}
							cm_SendSellObjekt(
								h->entity_id.s32,
								*(int*) (*(int*) ((int) &d2_InventoryPanelEntity) + 4),
								slot,
								j,
								TRADE_TOWN_INDEX,
								(s4.v84)
							);
							d2_SetElementValue(d2_InventoryItemButtons[idx].btn, 0, 0x64, 0);
						}
					}
				}
			l_5bc1d7:
				/* 0x5bc1d7: the selection table decides between layout and overlay */
				if (*(int*) ((int) &d2_mouse_TailRegistry.d2_HoveredWindow) !=
						((int*) ((int) d2_TemplatePool.d2_Forms + 0x8))[PANEL_FORM_ID * (D2_FORM_SIZE / 4)] ||
					s2.has_cart_selection == 0 ||
					*(int*) ((int) &(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18))) == 0) {
					goto l_5bcb2a;
				}
				if (s1.v40 == 0 && s2.v4c == 0) {
					goto l_5bcacf;
				}
				s3.sale_multiplier = 1.0f;
				if (gm_RandomFloat01() < 0.25f) {
					s3.sale_multiplier = s2.production_bonus;
				}
				cart_slot = (int) entity_slots;
				for (v1c = 0x10; v1c != 0; v1c--, cart_slot += 0xf0) {
					idx = *(int*) cart_slot;
					if (idx == 0 || (*(char*) (idx + 0x20) & 1) != 0) {
						continue;
					}
					s4.v98 = (int) gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
					cart_item = (int) (((TRADE_INVENTORY_ENTITY_SLOT*) cart_slot)->item_control_ids);
					for (items_left = 3; items_left != 0; items_left--, cart_item += 4) {
						j = *(int*) cart_item;
						if (j == -1) {
							continue;
						}
						idx = 1;
						slot_value = GUI(j).value_008 - 0xdf;
						if (s1.v40 != 0) {
							if (s3.is_building_kind_10 != 0) {
								unit_price = (int) (gm_GetSeasonPrice(slot_value, TRADE_TOWN_INDEX) * 0.9);
							}
							else {
								unit_price = (int) (gm_GetSeasonPrice(slot_value, TRADE_TOWN_INDEX) *
													*(float*) (trade_building + 0x49));
							}
							if (modeFlags == 2 || modeFlags == 4) {
								unit_price =
									(int) gm_GetSeasonPrice(slot_value, (*(unsigned char*) (trade_building + 0x65)));
							}
						}
						else {
							unit_price = 0;
						}
						if (s1.item_filter_object != 0 &&
							gm_QueryEntities(*(int*) (s1.item_filter_object + 0x14), 1, 0, slot_value) == 0) {
							idx = 0;
						}
						j = d2_GetControlValue(*(int*) cart_item);
						if (idx != 0) {
							if (j > 0) {
								sold = gm_eval_SlotVoll(storage_object, slot_value, j);
								v28_fl = (float) (sold * unit_price);
								j = gm_ConvertUnitsToAmount(1, *(unsigned char*) &gm_ActiveTownIndex);
								if ((int) (v28_fl * s3.sale_multiplier - v28_fl) < j) {
									s3.sale_multiplier = 1.0f;
								}
								if (s4.market_stall_mode != 0) {
									if (d2_DispatchTutorialEvent(0x28, trade_building, 0, slot_value) == 0) {
										continue;
									}
									d2_DispatchTutorialInput(0x28, (int) trade_building, 0, slot_value);
								}
								else if (s4.cart_management_mode != 0) {
									if (d2_DispatchTutorialEvent(0x26, trade_building, 0, slot_value) == 0) {
										continue;
									}
									d2_DispatchTutorialInput(0x26, (int) trade_building, 0, slot_value);
								}
								if (sold > 0) {
									cm_SendSellObjekt(
										*(int*) (storage_object + 2),
										*(int*) (s4.v98 + 2),
										slot_value,
										sold,
										TRADE_TOWN_INDEX,
										((float) unit_price * s3.sale_multiplier)
									);
								}
								if (s3.sale_multiplier != 1.0 && sold > 0) {
									io_FormatTextBuffer(
										(char*) (dialog_workspace + 0x248),
										0xed,
										(int) (v28_fl * s3.sale_multiplier - v28_fl)
									);
									d2_ShowStatusBanner((dialog_workspace + 0x248));
									sb_PlayVoice(0, (char*) "RollenKurz_s_01", 1, 0x3f, 0x7f, 0, 0);
								}
								if (sold > 0) {
									d2_SetElementValue(*(int*) cart_item, 0, 0x64, 0);
								}
								continue;
							}
						}
						else if (j > 0) {
							io_FormatTextBuffer(
								(char*) (dialog_workspace + 0x248),
								0xeb,
								slot_value + slot_value + TXT_OBJEKT_NAMES
							);
							d2_ShowModalMessageBox((int) (int) (dialog_workspace + 0x248), 0x100);
						}
					}
				}
			l_5bcacf:
				ResetDisplayCounters();
				for (idx = ((int) ((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots) + 0x10);
					 idx < ((int) ((Slot_778da0(*)[8])(&produktion_Storage.d2_TradeCartUiSlots)) + 0x1d0);
					 idx += 0x38) {
					if (*(int*) idx != -1) {
						d2_SetElementValue(*(int*) idx, 0, 0, 0);
					}
				}
				for (idx = ((int) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots) + 0x10);
					 idx < ((int) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots) + 0x390);
					 idx += 0x38) {
					if (*(int*) idx != -1) {
						d2_SetElementValue(*(int*) idx, 0, 0, 0);
					}
				}
				io_ClearInputState();
				goto l_5bcd16;

			l_5bcb2a:
				if (*(int*) ((int) &d2_mouse_TailRegistry.d2_HoveredWindow) ==
						*(int*) ((int) &d2_InventoryPanelWindowId) &&
					*(int*) ((int) &(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18))) != 0 &&
					s3.has_active_item_slots == 0 && s2.has_cart_selection != 0 && (s1.v40 != 0 || s2.v4c != 0)) {
					/* 0x5bcb2a: the second overlay pass over the same selection row */
					row_a = (int) entity_slots;
					for (v28_i = 0x10; v28_i != 0; v28_i--, row_a += 0xf0) {
						idx = *(int*) row_a;
						if (idx == 0 || (*(char*) (idx + 0x20) & 1) != 0) {
							continue;
						}
						h = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
						overlay_item = row_a + 0xd8;
						for (v1c = 3; v1c != 0; v1c--, overlay_item += 4) {
							j = *(int*) overlay_item;
							if (j == -1) {
								continue;
							}
							slot_value = GUI(j).value_008 - 0xdf;
							idx = 1;
							if (s1.item_filter_object != 0 &&
								gm_QueryEntities(*(int*) (s1.item_filter_object + 0x14), 1, 0, slot_value) == 0) {
								idx = 0;
							}
							i = d2_GetControlValue(j);
							if (idx == 0 || i <= 0) {
								continue;
							}
							i = gm_CheckInventoryCapacity(
								(char*) (((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable)) +
										 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
								slot_value,
								i
							);
							if (i <= 0) {
								continue;
							}
							cm_SendSellObjekt(
								*(int*) (((int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 4)) +
										 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
								h->entity_id.s32,
								slot_value,
								i,
								TRADE_TOWN_INDEX,
								0
							);
							d2_SetElementValue(j, 0, 0x64, 0);
						}
					}
					ResetDisplayCounters();
					for (idx = ((int) ((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots) + 0x10);
						 idx < ((int) ((Slot_778da0(*)[8])(&produktion_Storage.d2_TradeCartUiSlots)) + 0x1d0);
						 idx += 0x38) {
						if (*(int*) idx != -1) {
							d2_SetElementValue(*(int*) idx, 0, 0, 0);
						}
					}
					for (idx = ((int) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots) + 0x10);
						 idx < ((int) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots) + 0x390);
						 idx += 0x38) {
						if (*(int*) idx != -1) {
							d2_SetElementValue(*(int*) idx, 0, 0, 0);
						}
					}
					io_ClearInputState();
				}

			l_5bcd16:
				/* 0x5bcd16: the selection flags of the panel row */
				if (s5.trade_control_id != -1) {
					if (s2.has_cart_selection == 0) {
						if (s1.v38 == 0) {
							goto l_dis;
						}
						if (s3.is_building_kind_10 != 0) {
							goto l_dis;
						}
						if (*(short*) (trade_building + 0x27) != *(short*) ((int) &gm_LocalPlayerSlot)) {
							goto l_dis;
						}
					}
					else {
						if (s1.v38 == 0) {
							;
						}
						else {
							goto l_dis;
						}
					}
					ROW(s4.trade_control_offset)->value_05c = 1;
					ROW(s4.trade_control_offset)->value_060 = 0;
					ROW(s4.trade_control_offset)->flags_1d0 = 3;
					goto l_done;
				l_dis:
					ROW(s4.trade_control_offset)->value_05c = 0;
					ROW(s4.trade_control_offset)->value_060 = 1;
				l_done:;
				}

				/* 0x5bcd9a: the dialog status of the current trade row */
				switch (*(int*) ((int) &d2_MouseInputTables.d2_DialogButtonAction)) {
				case 0x527:
					if (d2_ShowModalMessageBox((int) *(int*) ((int) txt_TextTable.txt_TextEntries + 0x3e4), 0x101) !=
						0) {
						if (s1.v38 != 0) {
							if (s1.v40 == 0) {
								/* 0x5bcdeb: the owner rows of the two 0x38-stride tables */
								for (idx = ((int) ((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots) + 0x10);
									 idx <
									 ((int) ((Slot_778da0(*)[8])(&produktion_Storage.d2_TradeCartUiSlots)) + 0x1d0);
									 idx += 0x38) {
									if (*(int*) idx == -1) {
										continue;
									}
									j = d2_GetControlValue(*(int*) idx);
									if (j > 0) {
										cm_SendSellObjekt(
											-1,
											*(int*) (storage_object + 2),
											*(int*) (idx - 0x10),
											j,
											(gm_ActiveTownIndex),
											0
										);
										d2_SetElementValue(*(int*) idx, 0, *(int*) (idx + 0x20), 0);
									}
									else if (j < 0) {
										cm_RequestClearLagerslot(*(int*) (storage_object + 2), *(int*) (idx - 0x10));
									}
								}
								for (idx = ((int) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots) + 0x10);
									 idx < ((int) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots) + 0x390);
									 idx += 0x38) {
									if (*(int*) idx == -1) {
										continue;
									}
									j = d2_GetControlValue(*(int*) idx);
									if (j > 0) {
										cm_SendSellObjekt(
											-1,
											*(int*) (storage_object + 2),
											*(int*) (idx - 0x10),
											j,
											(gm_ActiveTownIndex),
											0
										);
										d2_SetElementValue(*(int*) idx, 0, *(int*) (idx + 0x20), 0);
									}
									else if (j < 0) {
										cm_RequestClearLagerslot(*(int*) (storage_object + 2), *(int*) (idx - 0x10));
									}
								}
							}
						}
						else if (s2.has_cart_selection != 0) {
							/* 0x5bceb8: the three owned rows of every filled slot */
							v24 = 0;
							row_b = (int) entity_slots;
							do {
								idx = *(int*) row_b;
								if (idx != 0) {
									h = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
									overlay_item = row_b + 0xd8;
									for (v1c = 3; v1c != 0; v1c--, overlay_item += 4) {
										j = *(int*) overlay_item;
										if (j == -1) {
											continue;
										}
										slot_value = GUI(j).value_008 - 0xdf;
										i = d2_GetControlValue(j);
										if (i <= 0) {
											continue;
										}
										cm_SendSellObjekt(-1, h->entity_id.s32, slot_value, i, (gm_ActiveTownIndex), 0);
										d2_SetElementValue(j, 0, stats.quantity[v24], 0);
									}
								}
								v24++;
								row_b += 0xf0;
							} while (v24 < 0x10);
						}
					}
					break;
				case D2_ACTION_CONFIRM:
				l_5bcf9f:
					/* 0x5bcf9f: the row record of the transport dialog */
					if (*(int*) ((int) &d2_CurrentElementId) == s4.destination_button_id) {
						memset(dialog_workspace, 0, 0x50);
						*(int*) (dialog_workspace + 4) = 0x400;
						*(int*) (dialog_workspace + 0x10) = 0;
						*(int*) (dialog_workspace + 0xc) = 0x40000001;
						*(int*) (dialog_workspace + 8) = 0xf07d7fb0;
						d2_SetFormVisibility(PANEL_FORM_ID, 0);
						j = 0;
						for (i = 0; i < 16; i++) {
							if (entity_slots[i].entity_ptr != 0 && entity_slots[i].is_selected != 0) {
								((int*) buffers.selected_entity_list)[j] = entity_slots[i].entity_ptr;
								j++;
							}
						}
						io_FormatTextBuffer((char*) (dialog_workspace + 0x148), 0xce, j, 0xc10);
						idx = d2_RunCityScrollMapDialog(
							0x11,
							(int) dialog_workspace,
							(int) (dialog_workspace + 0x148),
							0,
							0
						);
						if (idx != 0 && idx != buildingArg) {
							v10 = 0;
							if (gm_CheckEntityType((BUILDING_RECORD*) idx) == 0 &&
								gm_CheckEntityType((BUILDING_RECORD*) buildingArg) == 0) {
								/* 0x5bd0a1: sum the row heights of every slot for this dialog */
								for (v1c = 0; v1c < 16; v1c++) {
									if (entity_slots[v1c].entity_ptr == 0 || entity_slots[v1c].is_selected == 0) {
										continue;
									}
									if (*(char*) idx == 0x47 && *(short*) entity_slots[v1c].entity_ptr != 0x136) {
										io_FormatTextBuffer((char*) (dialog_workspace + 0x148), 0xe9);
										d2_ShowModalMessageBox((int) (int) (dialog_workspace + 0x148), 0x100);
										continue;
									}
									if (*(int*) ((int) &d2_VisitedBuilding) != 0 ||
										*(int*) ((int) &d2_InteriorBuilding) != 0) {
										i = (*(unsigned char*) (*(int*) ((int) &d2_VisitedBuilding) != 0
																	? *(int*) ((int) &d2_VisitedBuilding)
																	: *(int*) ((int) &d2_InteriorBuilding)));
										i = *(int*) ((int) &gm_QueryBaseRegistry.lpGebaeudePROT) + i * 0x24d;
										if (*(char*) i == 0x1e || *(char*) i == 0x1d) {
											goto l_5bd135;
										}
									}
									d3snd_PlayWorkerOrderVoice();
								l_5bd135:
									cm_CompleteAction0x0f((char*) entity_slots[v1c].entity_ptr);
									v10 += cm_DispatchCartTransfer(
										(*(unsigned short*) ((int) &gm_LocalPlayerSlot)),
										(char*) (entity_slots[v1c].entity_ptr),
										(char*) (buildingArg),
										(char*) idx
									);
								}
							}
							else {
								/* 0x5bd177: the same sum over a non-dialog entity list */
								for (j = 0; j < 16; j++) {
									if (entity_slots[j].entity_ptr == 0 || entity_slots[j].is_selected == 0) {
										continue;
									}
									if (*(char*) idx == 0x47 && *(short*) entity_slots[j].entity_ptr != 0x136) {
										io_FormatTextBuffer((char*) (dialog_workspace + 0x148), 0xe9);
										d2_ShowModalMessageBox((int) (int) (dialog_workspace + 0x148), 0x100);
										continue;
									}
									if (*(int*) ((int) &d2_VisitedBuilding) != 0 ||
										*(int*) ((int) &d2_InteriorBuilding) != 0) {
										i = (*(unsigned char*) (*(int*) ((int) &d2_VisitedBuilding) != 0
																	? *(int*) ((int) &d2_VisitedBuilding)
																	: *(int*) ((int) &d2_InteriorBuilding)));
										i = *(int*) ((int) &gm_QueryBaseRegistry.lpGebaeudePROT) + i * 0x24d;
										if (*(char*) i == 0x1e || *(char*) i == 0x1d) {
											goto l_5bd207;
										}
									}
									d3snd_PlayWorkerOrderVoice();
								l_5bd207:
									cm_CompleteAction0x0f((char*) entity_slots[j].entity_ptr);
									v10 += cm_DispatchCartTransfer(
										(*(unsigned short*) ((int) &gm_LocalPlayerSlot)),
										(char*) entity_slots[j].entity_ptr,
										(char*) buildingArg,
										(char*) idx
									);
								}
							}

							if (v10 > 0) {
								io_FormatTextBuffer((char*) (dialog_workspace + 0x148), 0xe3, v10);
								d2_ShowStatusBanner(dialog_workspace + 0x148);
							}
						}
						d2_SetFormVisibility(PANEL_FORM_ID, 1);
					}
					/* 0x5bd27c: the selected row, routed by the dialog that owns it */
					else if (
						*(int*) ((int) &d2_CurrentElementId) == s2.repair_button_id &&
						(*(unsigned char*) ((int) &gm_ClientModeFlags) & 0x80) == 0
					) {
						/* 0x5bd295: weighted height of every filled slot */
						int max_loss = 0;

						v24 = 0;
						v20 = 0;
						e = entity_slots;
						v1c = 0x10;
						do {
							int ent = e->entity_ptr;
							if (ent != 0 && e->is_selected != 0) {
								repair_price = eval_ObjektPreis2Credits(*(unsigned short*) ent, 0x64) * 0.008f;
								s4.v98 = 0x64 - *(unsigned char*) (ent + 0x12);
								if (s4.v98 > max_loss) {
									max_loss = s4.v98;
								}
								v20 = (int) (s4.v98 * repair_price + v20);
								v24++;
							}
							e++;
						} while (--v1c != 0);
						if (v24 != 0) {
							/* 0x5bd32c: the 0x7f4c00 box record and its text */
							memcpy(&panel.repair_time_start, &gm_ClockTimestampNow, 14);
							gm_AddTime((pos14_7f4c00*) &panel.repair_time_start, 0, max_loss * 4, 0);
							gm_PackGameTime((int) &panel.repair_time_start, (int) &panel.packed_repair_time);
							io_FormatTextBuffer(
								(char*) (dialog_workspace + 0x348),
								0xdd,
								v20,
								v24,
								(int) ((signed char*) &panel.packed_repair_time)[0],
								(int) ((signed char*) &panel.packed_repair_time)[1],
								(int) *(short*) ((char*) &panel.packed_repair_time + 2)
							);
							if (d2_ShowModalMessageBox((int) (int) (dialog_workspace + 0x348), 0x101) != 0 &&
								gm_CheckEntityStock(
									(void*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) +
											 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
									v20,
									gm_ActiveTownIndex
								) != 0) {
								cm_RequestMoveCredits(
									-1,
									*(int*) (((int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 4)) +
											 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
									TRADE_TOWN_INDEX,
									v20
								);
								/* 0x5bd440: one 0x500bb0 row box per filled slot */
								e = entity_slots;
								v1c = 0x10;
								do {
									idx = e->entity_ptr;
									if (idx != 0 && e->is_selected != 0) {
										memset(dialog_workspace + 0x50, 0, 0xf8);
										dialog_workspace[0x54] = 0x10;
										dialog_workspace[0x86] = 1;
										*(int*) (dialog_workspace + 0x58) =
											*(int*) (((int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 4)) +
													 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c);
										*(int*) (dialog_workspace + 0x5c) = *(int*) ((char*) buildingArg + 1);
										memcpy(dialog_workspace + 0x78, &gm_ClockTimestampNow, 14);
										gm_AddTime((pos14_7f4c00*) (dialog_workspace + 0x78), 0, 0, 0xa);
										*(int*) (dialog_workspace + 0xa8) = *(int*) (idx + 2);
										*(int*) (dialog_workspace + 0xb4) = 4;
										*(int*) (dialog_workspace + 0xd4) = 1;
										*(int*) (dialog_workspace + 0xac) = 0x64 - *(unsigned char*) (idx + 0x12);
										cm_SendCopyEntityData((void*) (dialog_workspace + 0x50));
									}
									e++;
								} while (--v1c != 0);
							}
						}
					}
					else if (
						*(int*) ((int) &d2_CurrentElementId) == s4.new_cart_button_id &&
						(*(unsigned char*) ((int) &gm_ClientModeFlags) & 0x80) == 0
					) {
						/* 0x5bd550: the slot list of the owning dialog is redrawn */
						d2_SetFormVisibility(PANEL_FORM_ID, 0);
						d2_ShowNewCartDialog(trade_building);
						d2_SetFormVisibility(PANEL_FORM_ID, 1);
						if (s4.storage_prototype != 0) {
							if (*(unsigned char*) s4.storage_prototype == 5) {
								s1.v38 = d2_SyncWareProduktionSlotGrid(trade_building, storage_object);
								d2_RefreshWorkshopInventoryGrids(PANEL_FORM_ID, 1, 1, trade_building);
							}
							else if (*(unsigned char*) s4.storage_prototype == 0x11) {
								s1.v38 = d2_SyncProduktionSlotGrid(trade_building, storage_object);
								d2_DrawProduktionSlotGrid(PANEL_FORM_ID, 1, 1, trade_building, (short*) storage_object);
							}
						}
					}
					else if (
						*(int*) ((int) &d2_CurrentElementId) == s2.sell_button_id &&
						(*(unsigned char*) ((int) &gm_ClientModeFlags) & 0x80) == 0
					) {
						/* 0x5bd5e7: every filled slot of the panel as a pointer list */
						i = 0;
						for (j = 0; j < 16; j++) {
							if (i >= 0x20) {
								break;
							}
							if (entity_slots[j].entity_ptr != 0 && entity_slots[j].is_selected != 0) {
								((int*) (dialog_workspace + 0x448))[i] = entity_slots[j].entity_ptr;
								i++;
							}
						}
						d2_SellObjectsDialog(i, (char**) (dialog_workspace + 0x448));
					}
				}

				/* 0x5bd632: release the dialog selection and hand the panel back */
				if (*(short*) (trade_building + 0x27) != *(short*) ((int) &gm_LocalPlayerSlot)) {
					if (s2.repair_button_id != -1) {
						d2_SetSlotVisibility(s2.repair_button_id, 0);
					}
					if (s4.new_cart_button_id != -1) {
						d2_SetSlotVisibility(s4.new_cart_button_id, 0);
					}
					if (s2.sell_button_id != -1) {
						d2_SetSlotVisibility(s2.sell_button_id, 0);
					}
				}
				if (d2_GetControlValue(s4.option_control_id) != 0) {
					d2_SetSlotVisibility(WINDOW_FRAME_ID(*(int*) ((int) &d2_InventoryPanelWindowId)), 1);
					d2_SetForm(PANEL_FORM_ID, 2);
					d2_SetSlotVisibility(WINDOW_FRAME_ID(*(int*) ((int) &d2_CurrentWindowId)), 0);
				}
				else {
					d2_SetSlotVisibility(WINDOW_FRAME_ID(*(int*) ((int) &d2_InventoryPanelWindowId)), 0);
					d2_SetForm(PANEL_FORM_ID, 2);
					d2_SetSlotVisibility(WINDOW_FRAME_ID(*(int*) ((int) &d2_CurrentWindowId)), 1);
				}
				if (s1.v3c != 0 && s1.v38 != 0) {
					d2_CalcTradeCartCost((unsigned char*) trade_building, s2.production_bonus, modeFlags);
				}
				else {
					*(int*) ((int) &d2_PendingTradeCartCostDelta) = 0;
				}
			} while (main_RunFrameLoop((void*) d2_RunTradeInventoryPanel, 0x657c7) != 0);
			d2_CloseInventoryPanel();
			ResetDisplayCounters();
			d2_DestroyForm(PANEL_FORM_ID);
			*(int*) ((int) &d2_PendingTradeCartCostDelta) = 0;
			if (s4.market_stall_mode != 0) {
				d2_DestroyForm(vA4);
				*(int*) ((int) &sv_SelectedBuilding) = s4.v88;
			}
			d2_DispatchTutorialInput(0x23, 0, 1, 0);
			return 0;
		}
	}
}

int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);

/* --- amt_CollectOfficeHolderRecords.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern OFFICE_SLOT amt_CollectedSlots[];
int gm_LookupEntityRecordById(int);

int amt_CollectOfficeHolderRecords(int max, int a, int* out)
{
	int n;
	int cnt;
	int i;
	int r;

	n = amt_FindOfficeSlotsByKind(a, 6, (OFFICE_SLOT*) amt_CollectedSlots);
	cnt = 0;
	for (i = 0; i < n; i++) {
		if (cnt >= max) {
			break;
		}
		r = gm_LookupEntityRecordById(((OFFICE_SLOT*) amt_CollectedSlots)[i].mplayerid);
		if (r != 0) {
			out[cnt++] = r;
		}
	}
	return cnt;
}
#endif

/* --- d2_LoadCityMapImage.c --- */

/* TU-local externs: no subsystem header declares these yet. */
extern int d2_CityMapPreviewSurface;

extern float d2_CityMapScale;
int d2_LoadBmp24Surface(char*);
int d2_CreateTiledSurface(int, int, int, int, int*, int);
#ifdef REBREW_GOLD
typedef struct {
	int f0;
	int w;
	int h;
	int f0c[4];
	int pixels;
} D2_BMP24_SURFACE;
int gfx_CreateSurface(int*, int);
void d2_LockSurface(int);
void d2_CopyRgb24ToSurface16(int, int, int, int, int, int, int, int);
void d2_ReleaseSurface(D2_BMP24_SURFACE*);
#else
void d2_ReleaseSurface(int*);
#endif
/* ADDRESS: GOLD 0x005b21e0 */
/* ADDRESS: GOLDTL 0x005bd820 */
/* ADDRESS: GOLDDETL 0x0059ffc0 */
/* ADDRESS: GOLDDE 0x005b2090 */
void d2_LoadCityMapImage(void)
{
#ifdef REBREW_GOLD
	char path[0x104];
	D2_BMP24_SURFACE* img;

	sprintf(
		path,
		"%sbmp\\maps\\%s.bmp",
		d2_PathTables.d2_ResourceBaseDir,
		gm_TownBaseBlock.gm_TownTable + gm_ActiveTownIndex * 756
	);
	img = (D2_BMP24_SURFACE*) d2_LoadBmp24Surface(path);
	if (img != 0) {
		{
			int desc[16];
			memset(desc, 0, sizeof(desc));
			desc[1] = img->w;
			desc[2] = img->h;
			d2_CityMapPreviewSurface = gfx_CreateSurface(desc, 0xb);
			d2_LockSurface(d2_CityMapPreviewSurface);
			d2_CopyRgb24ToSurface16(0, 0, img->w, img->h, img->pixels, 0, 0, d2_CityMapPreviewSurface);
			citymap_Storage.d2_CityMapWidth = img->w;
			citymap_Storage.d2_CityMapHeight = img->h;
		}
		d2_CityMapScale = (citymap_Storage.d2_CityMapWidth >= 0x780) ? 7.5f : 5.33f;
		d2_UnlockSurface((void*) d2_CityMapPreviewSurface);
		d2_ReleaseSurface(img);
	}
#else
	char path[0x104];
	int* img;

	if (d2_CityMapPreviewSurface != 0) {
		((void (*)(void*, int)) d2_ReleaseSurfaceGroup)((void*) d2_CityMapPreviewSurface, 0);
		d2_CityMapPreviewSurface = 0;
	}
	sprintf(
		path,
		"%sbmp\\maps\\%s.bmp",
		d2_PathTables.d2_ResourceBaseDir,
		gm_TownBaseBlock.gm_TownTable + gm_ActiveTownIndex * 756
	);
	img = (int*) d2_LoadBmp24Surface(path);
	if (img != 0) {
		d2_CityMapPreviewSurface = d2_CreateTiledSurface(0, 0, img[1], img[2], img, 0x100);
		citymap_Storage.d2_CityMapWidth = img[1];
		citymap_Storage.d2_CityMapHeight = img[2];
		d2_CityMapScale = 7.5f;
		if (citymap_Storage.d2_CityMapWidth < 0x780) {
			d2_CityMapScale = 5.33f;
		}
		d2_ReleaseSurface(img);
	}
#endif
}

/* --- d3_CollectTreeSceneObjects.c --- */
#if !defined(REBREW_GOLD)

int d3_CollectTreeSceneObjects(char* name, int* o)
{
	if (strstr(name, "vg_LBAUM01") != 0) {
		o[o[98]] = (int) name;
		o[o[98] + 48] = 0x17;
		o[98]++;
	}
	else if (strstr(name, "vg_TANNE_STAMM") != 0) {
		o[o[98]] = (int) name;
		o[o[98] + 48] = 0x18;
		o[98]++;
	}
	return o[98] < 0x30;
}

/* --- d3_CollectMapLandmarkNodes.c --- */

extern float d3_UnitAxisVectors[3];

void d3_TransformDirection(char* node, float* in, float* out);

/* ADDRESS: GOLDTL 0x005bd970 */
int d3_CollectMapLandmarkNodes(char* node, char* entries)
{
	float transformed_unit_axis[4];
	float angle;

	if (strstr(node, "ob_BRUECKE_FLUSS") != 0) {
		d3_TransformDirection(node, d3_UnitAxisVectors, transformed_unit_axis);
		angle = -d3_SignedPlanarAngle(d3_UnitAxisVectors, transformed_unit_axis);
		*(unsigned int*) (entries + *(int*) (entries + 0x400) * 4) = (unsigned int) node;
		if (angle >= 0.0 && angle < 0.39269909262657166) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1a;
		}
		if (angle >= 0.39269909262657166 && angle < 1.178097277879715) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1b;
		}
		if (angle >= 1.178097277879715 && angle < 1.9634954631328583) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1c;
		}
		if (angle >= 1.9634954631328583 && angle < 2.7488936483860016) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1d;
		}
		if (angle >= 2.7488936483860016 && angle < 3.534291833639145) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1a;
		}
		if (angle >= 3.534291833639145 && angle < 4.319690018892288) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1b;
		}
		if (angle >= 4.319690018892288 && angle < 5.1050882041454315) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1c;
		}
		if (angle >= 4.319690018892288 && angle < 5.890486389398575) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1c;
		}
		if (angle >= 5.890486389398575 && angle <= 6.2831854820251465) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1a;
		}
		*(int*) (entries + 0x400) += 1;
	}
	else if (strstr(node, "dummy_GEBIRGE") != 0) {
		*(unsigned int*) (entries + *(int*) (entries + 0x400) * 4) = (unsigned int) node;
		*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1e;
		*(int*) (entries + 0x400) += 1;
	}
	else if (strstr(node, "gb_MAUER_GR") != 0) {
		*(unsigned int*) (entries + *(int*) (entries + 0x400) * 4) = (unsigned int) node;
		*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1f;
		*(int*) (entries + 0x400) += 1;
	}
	return *(int*) (entries + 0x400) < 0x80;
}
#endif

/* --- d3_CollectTurmSchieferdach.c --- */
#if !defined(REBREW_GOLD)
char d3_CollectTurmSchieferdach(char* obj, char* list)
{
	if (strstr(obj, (void*) "gb_TURM_SCHIEFERDACH") != 0) {
		((char**) list)[*(int*) (list + 0x400)] = obj;
		((int*) list)[*(int*) (list + 0x400) + 0x80] = 0x16;
		*(int*) (list + 0x400) = *(int*) (list + 0x400) + 1;
	}
	return *(int*) (list + 0x400) < 0x80;
}
#endif

/* --- d2_RunCityScrollMapDialog.c --- */

typedef struct MsgItem {
	int id;           /* +0x00 */
	int value;        /* +0x04 */
	char pad08[0x10]; /* +0x08 */
} MsgItem;
/* SIZE 0x18 */

typedef struct MsgCtx {
	int dlg;              /* +0x000 */
	int flags;            /* +0x004 */
	int win;              /* +0x008 */
	int pad0c[0x13];      /* +0x00c */
	int msg;              /* +0x058 */
	char text[0x80];      /* +0x05c */
	MsgItem queue[0x100]; /* +0x0dc */
	int handles[0x300];   /* +0x18dc */
	int ids[0x80];        /* +0x24dc */
	int ids10[0x10];      /* +0x26dc */
	char pad[0x88];       /* +0x271c */
	int count;            /* +0x27a4 */
	char padTail[0x4];    /* +0x27a8 */
} MsgCtx;
/* SIZE 0x27ac */

extern int d2_CityScrollMapDragEnabled;
extern char* d2_CityScrollMapObjects;

void d2_InitLandkarteDialog(MsgCtx*);
void d2_BuildCityScrollMap(MsgCtx*);
void d2_UpdateCityScrollMap(MsgCtx*);
void d2_DestroyMapDialog(int*);

void d2_SetSlotVisibility(int, int);
int d2_DispatchLawTargetDialog(char*, int, int, int);

#if defined(REBREW_GOLD)
void d2_DestroyControlPanel(int*);
#define d2_DestroyMapDialog d2_DestroyControlPanel
#endif

/* ADDRESS: GOLDTL 0x005bdc30 */
/* ADDRESS: GOLD 0x005b22d0 */
/* ADDRESS: GOLDDE 0x005b2180 */
/* ADDRESS: GOLDDETL 0x005a0090 */
int d2_RunCityScrollMapDialog(int flags, void* state, char* name, void (*cb)(int, int), int unused)
{
	MsgCtx ctx;
	int i;
	int v;
	v = 0;
	memset(ctx.pad0c, 0, 0x50);
	if (state != 0) {
		memcpy(ctx.pad0c, state, 0x50);
	}
	ctx.flags = flags;
	if (name != 0) {
		strcpy(ctx.text, name);
	}
	else {
		ctx.text[0] = ""[0];
	}
	d2_InitLandkarteDialog(&ctx);
	d2_BuildCityScrollMap(&ctx);
	while (main_RunFrameLoop((void*) d2_RunCityScrollMapDialog, 0x677c7) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		d2_CityScrollMapDragEnabled = (tp_d2_SelectedControl == 0);
		d2_UpdateCityScrollMap(&ctx);
		if (flags & 4) {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0 && d2_CurrentElementId != -1) {
				for (i = 0; i < 0x10; i++) {
					if (ctx.ids10[i] != -1 && d2_CurrentElementId == ctx.ids10[i]) {
						v = *(int*) (&((D2_GUI_CONTROL*) (d2_GuiElementTable))[ctx.ids10[i]].associated_object);
						if (v != 0 && cb != 0) {
							d2_SetFormVisibility(ctx.dlg, 0);
							d2_SetSlotVisibility(*(int*) (D2_WINDOW_FRAME_IDS + ctx.win * D2_WINDOW_SIZE), 0);
							cb(v, v);
							d2_SetFormVisibility(ctx.dlg, 1);
							d2_SetSlotVisibility(*(int*) (D2_WINDOW_FRAME_IDS + ctx.win * D2_WINDOW_SIZE), 1);
						}
						else {
							d2_DialogCloseRequested = 1;
						}
						break;
					}
				}
			}
		}
		else if (
			(flags & 8) && (*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0 && d2_CurrentElementId != -1
		) {
			for (i = 0; i < 0x100; i++) {
				if (ctx.ids[i] != -1 && ctx.ids[i] == d2_CurrentElementId) {
					v = *(int*) (d2_CityScrollMapObjects + i * 4);
					d2_DialogCloseRequested = 1;
					break;
				}
			}
		}
		for (i = 0; i < ctx.count; i++) {
			if (d2_CurrentElementId != -1 && d2_CurrentElementId == ctx.queue[i].id &&
				(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0) {
				v = 0;
				if (flags & 1) {
					v = ctx.queue[i].value;
				}
				else {
					if (!(flags & 2)) {
						continue;
					}
					d2_SetFormVisibility(ctx.dlg, 0);
					d2_SetSlotVisibility(*(int*) (D2_WINDOW_FRAME_IDS + ctx.win * D2_WINDOW_SIZE), 0);
					v = d2_DispatchLawTargetDialog((char*) ctx.queue[i].value, (int) state, (int) name, (int) cb);
					d2_SetSlotVisibility(*(int*) (D2_WINDOW_FRAME_IDS + ctx.win * D2_WINDOW_SIZE), 1);
					d2_SetFormVisibility(ctx.dlg, 1);
				}
				if (v == 0) {
					continue;
				}
				if (cb == 0) {
					d2_DialogCloseRequested = 1;
					break;
				}
				if (flags & 2) {
					continue;
				}
				d2_SetFormVisibility(ctx.dlg, 0);
				d2_SetSlotVisibility(*(int*) (D2_WINDOW_FRAME_IDS + ctx.win * D2_WINDOW_SIZE), 0);
				cb(v, ctx.queue[i].value);
				d2_SetFormVisibility(ctx.dlg, 1);
				d2_SetSlotVisibility(*(int*) (D2_WINDOW_FRAME_IDS + ctx.win * D2_WINDOW_SIZE), 1);
				break;
			}
		}
	}
	d2_DispatchTutorialInput(0xd, v, 1, 0);
	d2_DestroyMapDialog(&ctx.dlg);
	return v;
}

/* --- d2_RunRoomSlotDialog.c --- */

int d2_RunRoomSlotDialog(unsigned short* room, unsigned char* building, int slotCountA, int slotCountB);

/* ADDRESS: GOLD 0x005b2680 */
/* ADDRESS: GOLDTL 0x005bdfc0 */
/* ADDRESS: GOLDDETL 0x005a0420 */
/* ADDRESS: GOLDDE 0x005b2530 */
int d2_RunRoomSlotDialog(unsigned short* room, unsigned char* building, int slotCountA, int slotCountB)
{
	int btn;
	BUILDING_PROTOTYPE* info;
	int dlg;
	int x_dlg = -1;
	int y_dlg = -1;
	int handled = 0;
	int r;

	info = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*building];
	dlg = d2_LoadForm(0, 0, "Handel\\Handel_Lager_Neuer_Slot");
	d2_CenterDialogWindows(dlg);
	io_AppendText((char*) (0x10b));
	if (*room != 0x116) {
		if (slotCountA >= (int) (unsigned char) ((char) info->dimension_240)) {
			io_AppendText((char*) (0x110));
		}
		else {
			btn = io_AppendText((char*) (0x10c), 0x1f40);
			x_dlg = d2_GetWindowListItem(dlg, 0, btn);
		}
		if (slotCountB >= (int) (unsigned char) ((char) info->dimension_241)) {
			io_AppendText((char*) (0x111));
		}
		else {
			y_dlg = d2_GetWindowListItem(dlg, 0, io_AppendText((char*) (0x10d), 0x1f40));
		}
	}
	else if (slotCountA >= (int) (unsigned char) ((char) info->dimension_242)) {
		io_AppendText((char*) (0x111));
	}
	else {
		x_dlg = d2_GetWindowListItem(dlg, 0, io_AppendText((char*) (0x10e), 0x1f40));
	}
	io_AppendText((char*) (0x10f), 1);
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == x_dlg) {
				handled = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == y_dlg) {
				handled = 2;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		r = main_RunFrameLoop(d2_RunRoomSlotDialog, 0x677c7);
	} while (r != 0);
	d2_DestroyForm(dlg);
	return handled;
}

/* --- d2_ShowLagerOptions.c --- */
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);

int d2_LoadForm(D2_COORD posX, D2_COORD posY, char* formName);
int d2_SetForm(int k, int i);
void d2_SetOverlayAnimation(int unused_arg, int resource_id);
int cm_GetCommandStatus(int command_handle);

int gm_SumQueryEntryValues(int list, unsigned char town);
void io_FormatTextBuffer(char* output, int format_selector, ...);
int d2_CheckOwnerBlocked(void* entity);

void d2_DrawPanelFrame(int wnd, int page, int icon);

typedef struct LAGER_UPGRADE_MSG {
	char unk_00[4];
	char kind; /* +0x04 */
	char unk_05[3];
	int owner_id;    /* +0x08 */
	int building_id; /* +0x0c */
	char unk_10[0x18];
	pos14_7f4c00 when; /* +0x28 */
	char f_36;         /* +0x36 */
	char unk_37[0x21];
	int storage_id; /* +0x58 */
	int f_5c;       /* +0x5c */
	int f_60;       /* +0x60 */
	char unk_64[0x94];
} LAGER_UPGRADE_MSG;

/* ADDRESS: GOLDTL 0x005be140 */
/* ADDRESS: GOLDDETL 0x005a05a0 */
/* ADDRESS: GOLDDE 0x005b26b0 */
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId)
{
	char text[1024];
	int ids[8];
	char* pending_capacity;
	char* pending_y;
	char* pending_x;
	int dialogId;
	int slot_button;
	unsigned char* prototype;
	int capacity_button;
	OBJECT_INSTANCE* storage;
	int x_limit;
	int y_limit;
	int x_count;
	int y_count;
	int axis;
	int command;
	char* entry;

	if (d2_CheckOwnerBlocked(buildingRecord)) {
		return;
	}
	prototype = gm_QueryBaseRegistry.lpGebaeudePROT + *buildingRecord * 0x24d;
	if (ownerEntityId == 0) {
		storage =
			(OBJECT_INSTANCE*) gm_QueryEntities(((BUILDING_RECORD*) buildingRecord)->object_list_head.s32, 1, 4, 2);
		if (storage) {
			ownerEntityId = storage->children;
		}
		else {
			ownerEntityId = ((BUILDING_RECORD*) buildingRecord)->object_list_head.s32;
		}
	}
	storage = (OBJECT_INSTANCE*) gm_QueryEntities(ownerEntityId, 2, 0, 0x2a, 6);
	if (!storage) {
		storage = (OBJECT_INSTANCE*) gm_QueryEntities(ownerEntityId, 2, 0, 0x116, 6);
		if (!storage) {
			storage = (OBJECT_INSTANCE*)
				gm_QueryEntities(((BUILDING_RECORD*) buildingRecord)->object_list_head.s32, 2, 0, 0x2a, 6);
			if (!storage) {
				return;
			}
		}
	}
	d2_DispatchTutorialInput(0x1d, (int) buildingRecord, 0, 0);
	dialogId = d2_LoadForm(0, 0, "Handel\\Handel_Lageroptionen");
	d2_CenterDialogWindows(dialogId);
	d2_SetForm(dialogId, 3);
	io_AppendText((char*) (0xfa));
	d2_SetForm(dialogId, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70b, 0x740);
	d2_SetForm(dialogId, 4);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		ids,
		2,
		(*(char**) ((int) txt_TextTable.txt_TextEntries + (0x3ec))),
		(*(char**) ((int) txt_TextTable.txt_TextEntries + (0x3f0)))
	);
	slot_button = ids[0];
	capacity_button = ids[1];
	if (gm_ClientModeFlags & 0x80) {
		d2_SetElementEnabled(capacity_button, 0);
	}
	d2_ResetBuildingUiSlots();
	d2_SetOverlayAnimation(0, 0);
	do {
		pending_y = he_StartHandlungSearch(2, 0, 0x12, 3, ((BUILDING_RECORD*) buildingRecord)->entity_id.s32);
		while (pending_y && *(int*) (pending_y + 0xb0) == 0) {
			pending_y = he_fn_Handlung();
		}
		pending_x = pending_y;
		pending_y = he_StartHandlungSearch(2, 0, 0x12, 3, ((BUILDING_RECORD*) buildingRecord)->entity_id.s32);
		while (pending_y && *(int*) (pending_y + 0xb4) == 0) {
			pending_y = he_fn_Handlung();
		}
		pending_capacity = he_StartHandlungSearch(2, 0, 0x13, 3, ((BUILDING_RECORD*) buildingRecord)->entity_id.s32);
		d2_SetForm(dialogId, 2);
		if (storage->type.u16 != 0x116) {
			io_AppendText((char*) (0xfe), storage->f_1c.u8[0], prototype[0x240]);
			io_AppendText((char*) (0xff), 8000);
			if (pending_x) {
				io_AppendText((char*) (0x100), *(int*) (pending_x + 0xb0));
			}
			else {
				io_AppendText((char*) (0x101));
			}
			io_AppendText((char*) (0x102), storage->f_1c.u8[1], prototype[0x241]);
			io_AppendText((char*) (0xff), 8000);
			if (pending_y) {
				io_AppendText((char*) (0x100), *(int*) (pending_y + 0xb4));
			}
			else {
				io_AppendText((char*) (0x101));
			}
		}
		else {
			io_AppendText((char*) (0x104), storage->f_1c.u8[0], prototype[0x242]);
			io_AppendText((char*) (0x105), 8000);
			if (pending_x) {
				io_AppendText((char*) (0x106), *(int*) (pending_x + 0xb0));
			}
			else {
				io_AppendText((char*) (0x107));
			}
		}
		io_AppendText((char*) (0x103), storage->quantity + 0x107, 0x3200);
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == slot_button) {
				x_count = storage->f_1c.u8[0];
				if (pending_x) {
					x_count += *(int*) (pending_x + 0xb0);
				}
				y_count = storage->f_1c.u8[1];
				if (pending_y) {
					y_count += *(int*) (pending_y + 0xb4);
				}
				axis = d2_RunRoomSlotDialog((unsigned short*) storage, buildingRecord, x_count, y_count);
				gm_SumQueryEntryValues(
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x178 + gm_LocalPlayerSlot * 0x21c),
					gm_ActiveTownIndex
				);
				if (axis == 1) {
					if (gm_CheckEntityStock(
							(((char*) spiel_ActorSlots.gm_EntitySlotTable) + (gm_LocalPlayerSlot) * 0x21c),
							8000,
							gm_ActiveTownIndex
						)) {
						command = cm_RequestMoveCredits(
							-1,
							(*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
									  (gm_LocalPlayerSlot) * 0x21c)),
							gm_ActiveTownIndex,
							8000
						);
						while (cm_GetCommandStatus(command) == 0) {
							cm_StepCommandQueue();
						}
						if (cm_GetCommandStatus(command) == 1) {
							entry = (char*) gm_GetEntityTableEntry(
								(((char*) spiel_ActorSlots.gm_EntitySlotTable) + (gm_LocalPlayerSlot) * 0x21c)
							);
							if (entry) {
								*(int*) (entry + 0x50) += 8000;
							}
							if (pending_x) {
								*(int*) (pending_x + 0xb0) += 1;
							}
							else {
								LAGER_UPGRADE_MSG x_msg;

								memset(&x_msg, 0, sizeof(x_msg));
								x_msg.kind = 0x12;
								x_msg.owner_id =
									(*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
											  (((BUILDING_RECORD*) buildingRecord)->slot_index.u16) * 0x21c));
								x_msg.building_id = ((BUILDING_RECORD*) buildingRecord)->entity_id.s32;
								x_msg.when.a = *(int*) &gm_ClockTimestampNow;
								x_msg.when.b = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
								x_msg.when.c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
								x_msg.when.d = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
								x_msg.f_36 = 1;
								x_msg.f_5c = 1;
								x_msg.f_60 = 0;
								x_msg.storage_id = storage->entity_id.s32;
								cm_SendCopyEntityData((char*) &x_msg);
							}
						}
					}
				}
				else if (axis == 2) {
					if (gm_CheckEntityStock(
							(((char*) spiel_ActorSlots.gm_EntitySlotTable) + (gm_LocalPlayerSlot) * 0x21c),
							8000,
							gm_ActiveTownIndex
						)) {
						command = cm_RequestMoveCredits(
							-1,
							(*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
									  (gm_LocalPlayerSlot) * 0x21c)),
							gm_ActiveTownIndex,
							8000
						);
						while (cm_GetCommandStatus(command) == 0) {
							cm_StepCommandQueue();
						}
						if (cm_GetCommandStatus(command) == 1) {
							entry = (char*) gm_GetEntityTableEntry(
								(((char*) spiel_ActorSlots.gm_EntitySlotTable) + (gm_LocalPlayerSlot) * 0x21c)
							);
							if (entry) {
								*(int*) (entry + 0x50) += 8000;
							}
							if (pending_y) {
								*(int*) (pending_y + 0xb4) += 1;
							}
							else {
								LAGER_UPGRADE_MSG y_msg;

								memset(&y_msg, 0, sizeof(y_msg));
								y_msg.kind = 0x12;
								y_msg.owner_id =
									(*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
											  (((BUILDING_RECORD*) buildingRecord)->slot_index.u16) * 0x21c));
								y_msg.building_id = ((BUILDING_RECORD*) buildingRecord)->entity_id.s32;
								y_msg.when.a = *(int*) &gm_ClockTimestampNow;
								y_msg.when.b = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
								y_msg.when.c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
								y_msg.when.d = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
								y_msg.f_36 = 1;
								y_msg.f_5c = 0;
								y_msg.f_60 = 1;
								y_msg.storage_id = storage->entity_id.s32;
								cm_SendCopyEntityData((char*) &y_msg);
							}
						}
					}
				}
			}
			else if (d2_CurrentElementId == capacity_button && !(gm_ClientModeFlags & 0x80)) {
				if (gm_CheckEntityStock(
						(((char*) spiel_ActorSlots.gm_EntitySlotTable) + (gm_LocalPlayerSlot) * 0x21c),
						0x3200,
						gm_ActiveTownIndex
					)) {
					io_FormatTextBuffer(text, 0x113, 0x3200);
					if (d2_ShowModalMessageBox((int) text, 0x101)) {
						command = cm_RequestMoveCredits(
							-1,
							(*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
									  (gm_LocalPlayerSlot) * 0x21c)),
							gm_ActiveTownIndex,
							0x3200
						);
						while (cm_GetCommandStatus(command) == 0) {
							cm_StepCommandQueue();
						}
						if (cm_GetCommandStatus(command) == 1) {
							entry = (char*) gm_GetEntityTableEntry(
								(((char*) spiel_ActorSlots.gm_EntitySlotTable) + (gm_LocalPlayerSlot) * 0x21c)
							);
							if (entry) {
								*(int*) (entry + 0x50) += 0x3200;
							}
							if (pending_capacity) {
								*(int*) (pending_capacity + 0xb0) += 1;
							}
							else {
								LAGER_UPGRADE_MSG capacity_msg;

								memset(&capacity_msg, 0, sizeof(capacity_msg));
								capacity_msg.kind = 0x13;
								capacity_msg.owner_id =
									(*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
											  (((BUILDING_RECORD*) buildingRecord)->slot_index.u16) * 0x21c));
								capacity_msg.building_id = ((BUILDING_RECORD*) buildingRecord)->entity_id.s32;
								capacity_msg.when.a = *(int*) &gm_ClockTimestampNow;
								capacity_msg.when.b = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
								capacity_msg.when.c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
								capacity_msg.when.d = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
								capacity_msg.f_36 = 1;
								capacity_msg.f_5c = 1;
								capacity_msg.storage_id = storage->entity_id.s32;
								cm_SendCopyEntityData((char*) &capacity_msg);
							}
						}
					}
				}
			}
		}
		if (storage->type.u16 != 0x116) {
			x_limit = prototype[0x240];
			if (pending_x) {
				x_limit -= *(int*) (pending_x + 0xb0);
			}
			y_limit = prototype[0x241];
			if (pending_y) {
				y_limit -= *(int*) (pending_y + 0xb4);
			}
			if (storage->f_1c.u8[0] >= x_limit && storage->f_1c.u8[1] >= y_limit) {
				if (slot_button != -1) {
					GUI(slot_button).value_060 = 1;
					GUI(slot_button).disabled = 1;
				}
			}
		}
		else {
			x_limit = prototype[0x242];
			y_limit = 0;
			if (pending_x) {
				x_limit -= *(int*) (pending_x + 0xb0);
			}
			if (storage->f_1c.u8[0] >= x_limit) {
				if (slot_button != -1) {
					GUI(slot_button).value_060 = 1;
					GUI(slot_button).disabled = 1;
				}
			}
		}
		if (storage->quantity >= 3 || pending_capacity) {
			if (capacity_button != -1) {
				GUI(capacity_button).value_060 = 1;
				GUI(capacity_button).disabled = 1;
				if (pending_capacity) {
					d2_SetControlText(capacity_button, (*(char**) ((int) txt_TextTable.txt_TextEntries + (0x3f4))));
				}
				else {
					goto set_capacity_text;
				}
			}
		}
		else {
			if (capacity_button != -1) {
				GUI(capacity_button).value_060 = 0;
				GUI(capacity_button).disabled = 0;
			set_capacity_text:
				d2_SetControlText(capacity_button, (*(char**) ((int) txt_TextTable.txt_TextEntries + (0x3f0))));
			}
		}
		if (storage->quantity >= 3 && storage->f_1c.u8[0] >= x_limit && storage->f_1c.u8[1] >= y_limit) {
			if (capacity_button != -1) {
				d2_SetSlotVisibility(capacity_button, 0);
			}
			d2_SetForm(dialogId, 4);
			io_AppendText((char*) (0x112));
			slot_button = capacity_button = -1;
		}
		if (storage->type.u16 == 0x116) {
			d2_SyncProduktionSlotGrid((int) buildingRecord, (int) storage);
			d2_DrawProduktionSlotGrid(dialogId, 1, 1, (int) buildingRecord, (short*) storage);
		}
		else {
			d2_SyncWareProduktionSlotGrid((int) buildingRecord, (int) storage);
			d2_RefreshWorkshopInventoryGrids(dialogId, 1, 0, (unsigned int) buildingRecord);
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) && d2_CanCloseWindowDuringTutorial() == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowLagerOptions, 0x657c7));
	d3_EndCameraAndUiMode();
	d2_DestroyForm(dialogId);
	d2_DispatchTutorialInput(0x1d, (int) buildingRecord, 1, 0);
}

/* --- d2_ResetAuxiliaryDialogSlots.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
char d2_AuxiliaryDialogSlots[16][56];
/* ADDRESS: GOLDTL 0x005bebc0 */
void d2_ResetAuxiliaryDialogSlots(void)
{
	int a;

	for (a = ((int) d2_AuxiliaryDialogSlots + 0x10); a < ((int) &d2_AuxiliaryDialogSlots + 0x390); a += 0x38) {
		*(int*) (a - 0x10) = 0;
		*(int*) a = -1;
		*(int*) (a + 0x10) = -1;
	}
}
#endif

/* --- d2_RunTalenteDialog.c --- */
/*
 * Draw the tooltip of record broadcast slot a2 (0..4) at the house of
 * g_774970.
 */

typedef pos14_7f4c00 Tbebe;

/* Message packet handed to cm_SendCopyEntityData. Field names unknown, so the layout
 * keeps raw offsets. */
typedef struct {
	int f0;
	unsigned char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x26];
	unsigned char b36;
	char pad37[0x23];
	unsigned char b5a;
	char pad5b[0x9d];
} MsgBebe;
/* SIZE 0xf8 */

struct s_1015f4c {
	int x;
	int y;
	char pad[0x384];
	int idx;
	char pad2[0xc];
	int w;
	int h;
	int c;
	int d;
	char pad3[0x20];
};

#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_window.h"
#endif

int gm_CheckPrivilege(int index, char* a2, int a3);

void d2_CenterDialogWindows(int h);
void d2_DestroyForm(int h);

void d2_SetOverlayAnimation(int a, int b);
int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int id, int layer);
void d2_InitWindowBounds(int i);

int gm_GetElapsedMinutes(void*, void*);

/* ADDRESS: GOLDTL 0x005bebe0 */
/* ADDRESS: GOLD 0x005b3280 */
/* ADDRESS: GOLDDE 0x005b3130 */
/* ADDRESS: GOLDDETL 0x005a1020 */
void d2_RunTalenteDialog(int unused1, int unused2, int broadcastSlot)
{
	int big[0x88];
	MsgBebe msg;
	int yoff[5] = {0x25e, 0x264, 0x26a, 0x270, 0x276};
	int found;
	int ids[5];
	int flag;
	unsigned char color;
	char* slot;
	int miss;
	float f;
	int h;
	int x;

	(void) unused1;
	(void) unused2;

	slot = he_StartHandlungSearch(2, 2, gm_LocalPlayerSlot, 0, 0x60);
	flag = 0;
	memset(big, 0, sizeof(big));
	ids[0] = 0x3a;
	ids[1] = 0x1a;
	ids[2] = 0x17;
	ids[3] = 0x18;
	ids[4] = 0x19;
	big[0] = 1;
	if (broadcastSlot >= 5) {
		return;
	}
	miss = (gm_CheckPrivilege(
				ids[broadcastSlot],
				((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]),
				(int) big
			) &
			2) != 0
			   ? -1
			   : 0;
	color = *(unsigned char*) (((char*) &(
								   (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							   )[gm_LocalPlayerSlot]) +
							   0x80 + broadcastSlot);
	if (color < 0x2a) {
		color = 1;
	}
	else if (color < 0x54) {
		color = 2;
	}
	else if (color < 0x7e) {
		color = 4;
	}
	else if (color < 0xa8) {
		color = 6;
	}
	else if (color < 0xd2) {
		color = 9;
	}
	else {
		color = 12;
	}
	color = color + miss;
	h = d2_LoadForm(0, 0, "Special\\Talente");
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	d2_SetOverlayAnimation(0, 0);
	io_AppendText((char*) (0x16af), broadcastSlot + 0x16b7);
	io_AppendText((char*) (broadcastSlot + 0x16c3));
	d2_SetForm(h, 2);
	x = TALENTE_WINDOW_WIDTH;
	f = (float) *(unsigned char*) (((char*) &(
									   (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								   )[gm_LocalPlayerSlot]) +
								   0x80 + broadcastSlot) *
		0.023809524f;
	if (!(f < 5.0f)) {
		f = 5.0f;
	}
	found = d2_AddElementToWindow(x / 2 - 0x18, 4, ((float) yoff[broadcastSlot] + f), d2_CurrentWindowId);
	d2_DrawSegmentedBar(
		x / 2 - 0x23,
		0x3c,
		*(unsigned char*) (((char*) &((ENTITY_RECORD*) ((char*)
															spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]) +
						   0x80 + broadcastSlot),
		0x4df
	);
	d2_SetForm(h, 3);
	if (slot != 0) {
		io_AppendText((char*) (0x16b3), ((HE_ACTION_RECORD*) slot)->f_ac.u8[2] + 0x16b7, broadcastSlot + 0x16b7);
	}
	else if (
		*(unsigned char*) (((char*) &((ENTITY_RECORD*) ((char*)
															spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]) +
						   0x80 + broadcastSlot) >= 0xfc
	) {
		io_AppendText((char*) (0x16b2));
	}
	else if (
		*(int*) (((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]) +
				 0x194) >= (int) color
	) {
		if (miss == 0) {
			switch (main_GetLanguage()) {
			case 0: /* NOLINT(bugprone-branch-clone) */
				io_AppendText((char*) (0x16b1), color, broadcastSlot + 0x16b7);
				break;
			case 1:
				io_AppendText((char*) (0x16b1), color, broadcastSlot + 0x16b7);
				break;
			}
		}
		else {
			switch (main_GetLanguage()) {
			case 0:
				io_AppendText(
					(char*) (0x16b0),
					(*(unsigned char*) (((char*) &(
											(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
										)[gm_LocalPlayerSlot]) +
										9) != 0
						 ? 0x27b
						 : TXT_OFFICE_NAMES) +
						*(unsigned char*) (((char*) &(
											   (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
										   )[gm_LocalPlayerSlot]) +
										   0x169),
					color,
					broadcastSlot + 0x16b7
				);
				break;
			case 1:
				io_AppendText(
					(char*) (0x16b0),
					(*(unsigned char*) (((char*) &(
											(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
										)[gm_LocalPlayerSlot]) +
										9) != 0
						 ? 0x27b
						 : TXT_OFFICE_NAMES) +
						*(unsigned char*) (((char*) &(
											   (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
										   )[gm_LocalPlayerSlot]) +
										   0x169),
					broadcastSlot + 0x16b7,
					color
				);
				break;
			}
		}
		flag = 1;
	}
	else {
		io_AppendText((char*) (0x16b4), color, broadcastSlot + 0x16b7);
	}
	do {
		if (slot != 0 && found != -1) {
			Tbebe t;
			float dur;

			t = *(Tbebe*) (slot + 0x44);
			gm_AddTime(&t, 5, 0, 0);
			dur = gm_GetElapsedMinutes(slot + 0x44, slot + 0x52);
			*(float*) (((char*) &((D2_GUI_CONTROL*) d2_GuiElementTable)[found].value_1f4)) =
				(float) gm_GetElapsedMinutes(slot + 0x44, &gm_ClockTimestampNow) / dur;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 && tp_d2_SelectedControl == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == D2_ACTION_CONFIRM) {
			if (flag) {
				cm_RequestModifyHealth(
					*(int*) (((char*) &(
								 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							 )[gm_LocalPlayerSlot]) +
							 4),
					-color
				);
				msg.b36 = 1;
				msg.b4 = 0x60;
				msg.b5a = broadcastSlot;
				msg.f8 = *(int*) (((char*) &(
									  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								  )[gm_LocalPlayerSlot]) +
								  4);
				msg.fc = *(int*) (((char*) &(
									  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								  )[gm_LocalPlayerSlot]) +
								  4);
				cm_SendCopyEntityData(&msg);
				d2_DispatchTutorialInput(0x2c, 0, 0, broadcastSlot);
				d2_DialogCloseRequested = 1;
			}
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunTalenteDialog, 0x677c7) != 0);
	d3_EndCameraAndUiMode();
	d2_DestroyForm(h);
}

/* --- d2_RunSabotageDialog.c --- */

int gm_CalcPersonWealth(unsigned short id);
int gm_CalculateGebaeudeValue(void* obj, int n);

int he_HasNoActiveEvent04b(void* a, void* b);
int he_HasNoActiveAction0x2e(void* a, void* b);
int he_HasNoActiveAction0x62(void* a);
int he_HasNoActiveAction0x88(void* a, void* b);
void io_FormatTextBuffer(char* buf, int id, ...);

int d2_LoadForm(D2_COORD a, D2_COORD b, char* name);
void d2_CenterDialogWindows(int dlg);

int d2_GetWindowListItem(int dlg, int a, int b);

void d2_DestroyForm(int dlg);

/* ADDRESS: GOLDTL 0x005bf0d0 */
/* ADDRESS: GOLD 0x005b3780 */
/* ADDRESS: GOLDDE 0x005b3630 */
/* ADDRESS: GOLDDETL 0x005a1510 */
int d2_RunSabotageDialog(unsigned short* obj, unsigned char* record)
{
	unsigned int count;
	unsigned int ids[6];
	char ev[0x100];
	char text2[0x80];
	char text[0x400];
	unsigned int slots[0x88];
	unsigned int idx;
	int value;
	int evid;
	int dlg;
	HE_ACTION_RECORD* entity;

	count = 0;
	if (record == 0 || *(unsigned short*) (record + 0x27) == 0xffff) {
		return 0;
	}
	memset(slots, 0, sizeof(slots));
	idx = *(unsigned short*) ((int) &gm_LocalPlayerSlot);
	slots[0] = 1;
	value =
		((float) gm_CalcPersonWealth(
			 *(unsigned short*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + idx * 0x21c)
		 ) * 0.02f +
		 (float) gm_CalculateGebaeudeValue(record, 100) * 0.05f);
	if (gm_CheckPrivilege(
			0x1b,
			(void*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
					 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
			(int) slots
		) &
		2) {
		value = value / 2;
	}
	if (gm_CheckEntityStock(
			(void*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
					 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
			value,
			gm_ActiveTownIndex
		) == 0) {
		return 0;
	}
	entity = (HE_ACTION_RECORD*) he_StartHandlungSearch(2, 2, *(unsigned short*) ((int) &gm_LocalPlayerSlot), 0, 0x19);
	while (entity != 0) {
		if (entity->f_ac.s32 == *(int*) (record + 1)) {
			io_FormatTextBuffer(text, 0x1702, *(unsigned short*) (record + 0x27), record);
			d2_ShowModalMessageBox((int) text, 0);
			return 0;
		}
		entity = (HE_ACTION_RECORD*) he_fn_Handlung();
	}
	if (he_HasNoActiveEvent04b(
			obj,
			(void*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
					 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c)
		) == 0) {
		io_FormatTextBuffer(text, 0x1703, *(unsigned short*) (record + 0x27), record);
		d2_ShowModalMessageBox((int) text, 0);
		return 0;
	}
	if (he_HasNoActiveAction0x2e(
			obj,
			(void*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
					 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c)
		) == 0) {
		io_FormatTextBuffer(text, 0x1704, *obj);
		d2_ShowModalMessageBox((int) text, 0);
		return 0;
	}
	if (he_HasNoActiveAction0x62(record) == 0) {
		io_FormatTextBuffer(ev, 0x1705, record);
		d2_ShowModalMessageBox((int) ev, 0);
		return 0;
	}
	if (he_HasNoActiveAction0x88(
			obj,
			(void*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
					 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c)
		) == 0) {
		io_FormatTextBuffer(text, 0x409f, *obj);
		d2_ShowModalMessageBox((int) text, 0);
		return 0;
	}
	dlg = d2_LoadForm(0, 0, "misc\\perga_rolle");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	evid = d2_GetWindowListItem(
		dlg,
		1,
		io_AppendText(
			(char*) (0x1700),
			0x1711,
			value,
			*(unsigned short*) (record + 0x27),
			*record * 0xe + TXT_BUILDING_NAMES
		)
	);
	/* The native 0x1705 text and later packet share ev. */
	memset(ids, 0xff, 6 * sizeof(unsigned int));
	ids[0] = dlg;
	ids[1] = 2;
	ids[2] = 3;
	ids[3] = 4;
	ids[4] = 2;
	ids[5] = 0x18;
	d2_DrawLawCandidateStatus(ids);
	while (main_RunFrameLoop((void*) d2_RunSabotageDialog, 0x677c7) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 ||
			d2_MouseInputTables.d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == D2_ACTION_CONFIRM && evid != -1 &&
			d2_CurrentElementId == evid) {
			ev[4] = 0x19;
			((HE_MESSAGE_HEADER*) ev)->f_8.s32 =
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c);
			((HE_MESSAGE_HEADER*) ev)->f_c.s32 = *(int*) (d2_VisitedBuilding + 1);
			ev[0x36] = 1;
			*(int*) (ev + 0x7c) = value;
			*(int*) (ev + 0x58) = *(int*) (record + 1);
			cm_SendLogAction((int) "sabotage");
			cm_SendCopyEntityData(ev);
			cm_SendTraceEnd((int) "sabotage");
			io_FormatTextBuffer(text2, 0x1701, *(unsigned short*) (record + 0x25), *record * 0xe + TXT_BUILDING_NAMES);
			d2_ShowModalMessageBox((int) text2, 0);
			d2_DialogCloseRequested = 1;
			count = 1;
		}
	}
	d2_DestroyForm(dlg);
	return count;
}

/* --- d2_RunSpionageDialog.c --- */

int cm_SendSetHE(char, unsigned char*);

void d2_InitWindowBounds(int);
void d2_SetElementFont(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);

int d2_MeasureTextWidth(char* s, int font);
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId);
int gm_CalcPersonWealth(unsigned short);

/* ADDRESS: GOLDTL 0x005bf580 */
/* ADDRESS: GOLD 0x005b3c20 */
/* ADDRESS: GOLDDE 0x005b3ad0 */
/* ADDRESS: GOLDDETL 0x005a19c0 */
int d2_RunSpionageDialog(char* rec)
{
	HE_ACTION_RECORD* q;
	int ret;
	int tries;
	int sel[2];
	char* h;
	int row;
	unsigned char pkt[0xf8];
	char buf[0x400];
	int row2;
	int v;
	int w1;
	int w2;
	int n;
	int ea;
	float f;
	float f2;

	ret = 0;
	tries = 0;
	q = (HE_ACTION_RECORD*) he_StartHandlungSearch(2, 2, gm_LocalPlayerSlot, 0, 0x18);
	if (q != 0) {
		while (q != 0) {
			if (q->f_c4.s32 == *(int*) (rec + 4)) {
				io_FormatTextBuffer(buf, 0x42c1, *(unsigned short*) rec);
				if (d2_ShowModalMessageBox((int) buf, 0x101) != 0) {
					*(pos14_7f4c00*) (((char*) q) + 0x52) = *(pos14_7f4c00*) &gm_ClockTimestampNow;
					q->pending_command_id = cm_SendSetHE(-1, (unsigned char*) q);
				}
				return 0;
			}
			tries++;
			q = (HE_ACTION_RECORD*) he_fn_Handlung();
		}
		if (tries >= 5) {
			io_FormatTextBuffer(buf, 0x42c0, 5);
			d2_ShowModalMessageBox((int) buf, 0x104);
			return 0;
		}
	}
	h = (char*) d2_LoadForm(0, 0, "locations\\wohnsitz\\spy");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows((int) h);
	d2_SetForm((int) h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm((int) h, 2);
	row = d2_ShowTxt(0, 3, txt_TextTable.txt_TextEntries[0x42be], d2_CurrentWindowId);
#if defined(REBREW_GOLD)
	((D2_CONTROL_GOLD*) d2_GuiElementTable)[row].value_05c = 1;
	((D2_CONTROL_GOLD*) d2_GuiElementTable)[row].width =
		((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].width;
#else
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[row].value_06c)) = 1;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[row].width)) =
		((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].width;
#endif
	d2_SetElementFont(row, 0x54);
	row2 = d2_AddWindowValueGauge(0x57, 0x14, 0xc8, 0, 0x64, 0x7b, 0x82, d2_CurrentWindowId);
	d2_SetElementValue(row2, 0, 2, 0, 1);
	d2_SetValueGaugeStepLabels(
		row2,
		3,
		(int) txt_TextTable.txt_TextEntries[0x42bb],
		(int) txt_TextTable.txt_TextEntries[0x42bc],
		(int) txt_TextTable.txt_TextEntries[0x42bd]
	);
	d2_SetForm((int) h, 3);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		sel,
		2,
		(int) txt_TextTable.txt_TextEntries[0x42b9],
		(int) txt_TextTable.txt_TextEntries[0x42ba]
	);
	while (main_RunFrameLoop((void*) d2_RunSpionageDialog, 0x677c7) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || *(unsigned short*) rec == 0xffff) {
			d2_DialogCloseRequested = 1;
		}
		else {
			v = d2_GetControlValue(row2);
			f = (float) v * 0.33f + 1.0f;
			w1 = gm_CalcPersonWealth(*(unsigned short*) ((
				(char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
			)));
			f2 = (float) w1 * 0.005f;
			w2 = gm_CalcPersonWealth(*(unsigned short*) rec);
			n = ((float) w2 * 0.005f + f2);
			n = ((float) n * f);
			d2_SetForm((int) h, 1);
			io_AppendText(str_dollar_C);
			io_AppendText((char*) (0x42b8), n, *(unsigned short*) rec);
			{
				int action = d2_MouseInputTables.d2_DialogButtonAction;

				if (action != -1 && d2_CurrentElementId == sel[0] &&
					gm_CheckEntityStock(
						((char*) &(
							(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[gm_LocalPlayerSlot]),
						n,
						gm_ActiveTownIndex
					) != 0) {
					pkt[4] = 0x18;
					((HE_MESSAGE_HEADER*) pkt)->f_8.s32 =
						*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
							  .entity_id;
					((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = -1;
					pkt[0x36] = 2;
					*(int*) (pkt + 0x70) = *(int*) (rec + 4);
					ea = *(int*) &(
							  (ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[gm_LocalPlayerSlot]
							  .ptr_170;
					*(int*) (pkt + 0x58) = ea != 0 ? *(int*) (ea + 1) : -1;
					*(int*) (pkt + 0x90) = n;
					cm_SendLogAction((int) "spionage");
					*(int*) (pkt + 0x94) = d2_GetControlValue(row2);
					cm_SendCopyEntityData(pkt);
					cm_SendTraceEnd((int) "spionage");
					io_FormatTextBuffer(buf, 0x42bf, *(unsigned short*) rec);
					d2_ShowModalMessageBox((int) buf, 0x100);
					d2_DialogCloseRequested = 1;
					ret = 1;
				}
				else if (action != -1 && d2_CurrentElementId == sel[1]) {
					d2_DialogCloseRequested = 1;
				}
			}
		}
	}
	d2_DestroyForm((int) h);
	d3_EndCameraAndUiMode();
	return ret;
}

/* --- d2_RunBeatupDialog.c --- */

int gm_SelectRandomEntityCandidate(unsigned short*);
/* ADDRESS: GOLDTL 0x005bf9e0 */
/* ADDRESS: GOLDDETL 0x005a1e20 */
/* ADDRESS: GOLDDE 0x005b3f30 */
int d2_RunBeatupDialog(unsigned short* entity)
{
	unsigned int data[136];
	unsigned char evt[0x100];
	char text[1024];
	int t[6];
	int idx;
	int res;
	int i;
	int timeout;
	int hwnd;
	HE_ACTION_RECORD* query;
	int r;

	for (i = 0; i < 136; i++) {
		data[i] = 0;
	}
	timeout = *&gm_LocalPlayerSlot;
	idx = -1;
	res = 0;
	data[0] = 1;
	r = gm_CalcPersonWealth(*(unsigned short*) (timeout * 0x21c +
												(unsigned long) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable))));
	timeout = ((float) r * 0.0085f);
	if (gm_CheckPrivilege(
			0x1b,
			(char*) (*&gm_LocalPlayerSlot * 0x21c + (int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable))),
			(int) data
		) &
		2) {
		timeout /= 2;
	}
	query = (HE_ACTION_RECORD*) he_StartHandlungSearch(2, 2, *&gm_LocalPlayerSlot, 0, 0x1a);
	while (query) {
		if (query->f_b4.s32 == *(int*) (entity + 2)) {
			io_FormatTextBuffer(text, 0x170a, *entity);
			d2_ShowModalMessageBox((int) text, 4);
			return 0;
		}
		query = (HE_ACTION_RECORD*) he_fn_Handlung();
	}
	if (!gm_CheckEntityStock(
			(void*) (*&gm_LocalPlayerSlot * 0x21c + (int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable))),
			timeout,
			*(char*) &gm_ActiveTownIndex
		)) {
		return 0;
	}
	if (!he_HasNoActiveEvent04b(
			entity,
			(void*) (*&gm_LocalPlayerSlot * 0x21c + (int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)))
		)) {
		io_FormatTextBuffer((char*) evt, 0x170b, *entity);
		d2_ShowModalMessageBox((int) (char*) evt, 0);
		return 0;
	}
	if (!he_HasNoActiveAction0x2e(
			entity,
			(void*) (*&gm_LocalPlayerSlot * 0x21c + (int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)))
		)) {
		io_FormatTextBuffer((char*) evt, 0x170c, *entity);
		d2_ShowModalMessageBox((int) (char*) evt, 0);
		return 0;
	}
	if (!he_HasNoActiveAction0x88(
			entity,
			(void*) (*&gm_LocalPlayerSlot * 0x21c + (int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)))
		)) {
		io_FormatTextBuffer((char*) evt, 0x409f);
		d2_ShowModalMessageBox((int) (char*) evt, 0);
		return 0;
	}
	hwnd = d2_LoadForm(0, 0, "misc\\perga_rolle");
	d2_CenterDialogWindows(hwnd);
	d2_SetForm(hwnd, 1);
	d2_SetOverlayAnimation(0, 0);
	if (entity) {
		d2_SetForm(hwnd, 1);
		idx = d2_GetWindowListItem(hwnd, 1, io_AppendText((char*) (0x1708), 0x1711, timeout, *entity));
	}
	for (i = 0; i < 6; i++) {
		t[i] = -1;
	}
	t[0] = hwnd;
	t[1] = 2;
	t[2] = 3;
	t[3] = 4;
	t[4] = 3;
	t[5] = 0x15;
	d2_DrawLawCandidateStatus(t);
	while (main_RunFrameLoop((void*) d2_RunBeatupDialog, 0x677c7)) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) ||
			*&d2_MouseInputTables.d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (*&d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION && idx != -1 && d2_CurrentElementId == idx) {
			evt[4] = 0x1a;
			((HE_MESSAGE_HEADER*) evt)->f_8.u32 =
				*(unsigned int*) (*&gm_LocalPlayerSlot * 0x21c +
								  (unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)));
			((HE_MESSAGE_HEADER*) evt)->f_c.u32 = *(unsigned int*) (d2_VisitedBuilding + 1);
			evt[0x36] = 1;
			*(unsigned int*) (evt + 0x84) = timeout;
			*(unsigned int*) (evt + 0x60) = *(unsigned int*) (entity + 2);
			*(unsigned int*) (evt + 0x58) = gm_SelectRandomEntityCandidate(entity);
			cm_SendLogAction((int) "beatup");
			cm_SendCopyEntityData(evt);
			cm_SendTraceEnd((int) "beatup");
			io_FormatTextBuffer(text, 0x1709, *entity);
			d2_ShowModalMessageBox((int) text, 0);
			d2_DialogCloseRequested = 1;
			res = 1;
		}
	}
	d2_DestroyForm(hwnd);
	return res;
}

/* --- d2_ShowBeweiseDetails.c --- */
#pragma intrinsic(memset)

#pragma pack(push, 1)
typedef struct {
	int id;
	char p4[0x18];
	unsigned char kind;
	char p1d[0x10];
} Rec5bfd;
/* SIZE 0x2d */
#pragma pack(pop)

typedef struct {
	int name;
	int pad[4];
} Kind5bfd;
/* SIZE 0x14 */

int gs_CollectEvidenceIndicesForTarget(int, int*, unsigned short);
void d2_SortCrimeRecordsByKind(int n, Rec5bfd* arr);
void d2_ShowWrappedText(int, int, int, int, int);
int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int id, int win);

/* ADDRESS: GOLD 0x005b4490 */
/* ADDRESS: GOLDDE 0x005b4340 */
/* ADDRESS: GOLDDETL 0x005a2230 */
void d2_ShowBeweiseDetails(unsigned short* who, unsigned short* e)
{
	int h;
	GM_LAW_ENTRY st;
	int list[32];
	int q[0x88];
	Rec5bfd recs[32];
	int n;
	int i;
	int k;
	int w;

	if (*e == 0xffff) {
		return;
	}
	n = gs_CollectEvidenceIndicesForTarget(*(int*) (e + 2), list, *who);
	if (n < 1) {
		return;
	}
	for (i = 0; i < n; i++) {
		recs[i] = ((Rec5bfd*) ((Rec2d_9a3800*) gesetz_Storage.cm_CrimeRecords))[list[i]];
	}
	d2_SortCrimeRecordsByKind(n, recs);
	h = d2_LoadForm(0, 0, "privillegien\\Beweise_Details");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 2);
	w = d2_CurrentWindowId;
	d2_SetForm(h, 4);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1742), *e);
	d2_SetForm(h, 2);
	for (k = 0; k < n; k++) {
		d2_ShowWrappedText(
			((CRIME_DESCRIPTION_VIEW*) &txt_TextTable.txt_TextEntries[5117])[recs[k].kind].name,
			10,
			k * 0x28 + 10,
			0x13b,
			0x55
		);
		if (gm_GetLawEntry(recs[k].kind, &st) != 0 && st.severity != 0) {
			for (i = 0; i < st.severity; i++) {
				d2_AddElementToWindow(i * 0x10 + 0x154, k * 0x28 + 10, 0x526, d2_CurrentWindowId);
			}
		}
	}
	memset(q, 0, sizeof(q));
	q[0] = 1;
	d2_SetForm(h, 3);
	if (gm_CheckPrivilege(0x16, (char*) e, (int) q) & 2) {
		io_AppendText((char*) (0x174a));
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_ShowBeweiseDetails, 0x657c7) != 0);
	d2_DestroyForm(h);
}

/* --- d2_RunOwnBeweiseSichtenDialog.c --- */
typedef struct {
	int x0;
	int x4;
	char pad8[8];
	int x10;
	int x14;
	char pad18[0x14];
	int x2c;
	int x30;
	int x34;
} Rec38;

void d2_AddWindowScrollButtons(int, int, int, int, int);
int gm_CollectEntityCrimesByGroup(int*, int*, int*, unsigned short);
void d2_BuildPersonStatusDesc(Rec38*);
int d2_DrawPersonCard(int, int, int, int, Rec38*, int);

void d2_ShowBeweiseDetails(unsigned short*, unsigned short*);
/* ADDRESS: GOLD 0x005b46e0 */
/* ADDRESS: GOLDTL 0x005c0020 */
/* ADDRESS: GOLDDE 0x005b4590 */
/* ADDRESS: GOLDDETL 0x005a2460 */
void d2_RunOwnBeweiseSichtenDialog(char* unused)
{
	int ids[32];
	int flagCounts[32];
	int totals[32];
	Rec38 recs[32];
	char buf[64];
	char* ent;
	char* p;
	Rec38* rec;
	int dlg;
	int i;
	int n;
	int count;
	int selected;
	int y;
	int h2;

	ent = (char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + gm_LocalPlayerSlot * 0x21c;
	dlg = d2_LoadForm(0, 0, "privillegien\\Beweise_Sichten");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x173f));
	d2_SetForm(dlg, 2);
	h2 = d2_CurrentWindowId;
	d2_SetForm(dlg, 3);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, h2, 0x767);
	n = gm_CollectEntityCrimesByGroup(ids, flagCounts, totals, ((ENTITY_SLOT*) ent)->entity_index.u16);
	count = 0;
	for (i = 0; i < n; i++) {
		p = (char*) gm_LookupEntityRecordById(ids[i]);
		if (p != 0) {

			recs[count].x0 = (int) p;
			recs[count].x2c = totals[i];
			recs[count].x34 = flagCounts[i];
			d2_BuildPersonStatusDesc(&recs[count]);
			recs[count].x30 = 1;
			count++;
		}
	}
	d2_SetForm(dlg, 2);
	if (count != 0) {

		for (i = 0; i < count; i++) {
			rec = &recs[i];
			y = 10 + i * 0x69;
			io_FormatTextBuffer(buf, (int) "%i (%i) %s", rec->x2c, rec->x34, (rec->x2c != 1) + 0x1748);
			rec->x10 = 0x32;
			rec->x14 = y;
			d2_DrawPersonCard(0x32, y, d2_CurrentWindowId, 0x56, rec, 1);
#if defined(REBREW_GOLD)
			d2_CreateRightAlignedText(
				(int) buf,
				((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].width - 0xf,
				y + 0x2d,
				200,
				0x55
			);
#else
			d2_CreateRightAlignedText(
				(int) buf,
				*(int*) ((int) ((s_1015f4c(*)[])((char*) d2_FramePool.d2_Windows + 0xc)) + d2_CurrentWindowId * 0x3cc) -
					0xf,
				y + 0x2d,
				200,
				0x55
			);
#endif
		}
	}
	else {
		io_AppendText((char*) (0x1741), gm_LocalPlayerSlot);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			selected = -1;
			for (i = 0; i < count; i++) {
				if (d2_CurrentElementId == recs[i].x4) {
					selected = i;
					break;
				}
			}
			if (selected > -1) {
				d2_ShowBeweiseDetails(
					(unsigned short*) ((char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
									   gm_LocalPlayerSlot * 0x21c),
					(unsigned short*) recs[selected].x0
				);
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunOwnBeweiseSichtenDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}

/* --- d2_RunPaymentTargetDialog.c --- */

#pragma intrinsic(memset)

int d2_ClampAmountToRange(int, int, int, int*);
int gm_AmountToUnits(int, unsigned char);
/* The native caller consumes the command queue index returned in EAX. */

int he_PostEntityMessage(int, int, char*, int, int, char*);
int gm_TryRecordCrime(int, int, int, int, int);

/* Inferred payment dialog callback; record accesses are slot +0, kind +2, id +4. */

/* ADDRESS: GOLDTL 0x005c02a0 */
/* ADDRESS: GOLD 0x005b4970 */
/* ADDRESS: GOLDDE 0x005b4820 */
/* ADDRESS: GOLDDETL 0x005a26e0 */
int d2_RunPaymentTargetDialog(char* entity)
{
	int result;
	int dlg;
	int edit;
	int accept;
	int cancel;
	int text_id;
	int amount;
	int limit;
	int command;
	ENTITY_TABLE_ENTRY* stats;
	float duration;
	int ids[6];
	char text[0x400];

	result = 0;
	if (entity == 0) {
		return 0;
	}
	dlg = d2_LoadForm(0, 0, "misc\\perga_rolle");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	text_id = io_AppendText((char*) (0x174d), *(unsigned short*) entity, gm_ActiveTownIndex);
	edit = d2_GetWindowListItem(dlg, 1, text_id);
	accept = d2_GetWindowListItem(dlg, 1, text_id + 1);
	amount = gm_CalcPersonWealth(gm_LocalPlayerSlot);
	amount = (abs(amount + gm_CalcPersonWealth(*(unsigned short*) entity)) * 0.0007843137136660516f);
	command = gm_AccumulateTyped2(
		((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot])
	);
	d2_ClampAmountToRange(amount, command, 0x20, &limit);
	d2_SetElementValue(
		edit,
		gm_AmountToUnits(amount, gm_ActiveTownIndex),
		gm_AmountToUnits(limit, gm_ActiveTownIndex),
		gm_AmountToUnits(amount, gm_ActiveTownIndex)
	);
	cancel = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x174e)));
	memset(ids, 0xff, sizeof(ids));
	ids[0] = dlg;
	ids[1] = 2;
	ids[2] = 3;
	ids[3] = 4;
	ids[4] = 2;
	ids[5] = 0x10;
	d2_DrawLawCandidateStatus(ids);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == accept) {
				amount = d2_GetControlValue(edit);
				amount = gm_ConvertUnitsToAmount(amount, gm_ActiveTownIndex);
				if (gm_CheckEntityStock(
						((char*) &(
							(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[gm_LocalPlayerSlot]),
						amount,
						gm_ActiveTownIndex
					)) {
					stats = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(((char*) &(
						(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[gm_LocalPlayerSlot]));
					if (stats != 0) {
						stats->f_28 += amount;
					}
					cm_RequestMoveCredits(
						*(int*) (entity + 4),
						*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
							  .entity_id,
						gm_ActiveTownIndex,
						amount
					);
					*(volatile float*) &duration =
						amount *
						((*(int*) &(
							   (ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						  )[gm_LocalPlayerSlot]
							   .flags_1cc &
						  0x800)
							 ? 6.0f
							 : 4.0f) *
						500.0f;
					command = gm_CalcPersonWealth(gm_LocalPlayerSlot);
					command += gm_CalcPersonWealth(*(unsigned short*) entity);
					if (entity != 0) {
						command = (int) (duration / command);
					}
					command = cm_RequestCopyEntityData(
						*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
							  .entity_id,
						*(int*) (entity + 4),
						command,
						1
					);
					while (!cm_GetCommandStatus(command)) {
						cm_StepCommandQueue();
					}
					if (entity[2] == 6 || entity[2] == 7) {
						io_FormatTextBuffer(text, 0x1751, gm_LocalPlayerSlot, amount);
						he_PostEntityMessage(*(int*) (entity + 4), -1, text, 0, 0x5fb, str_NACHRICHTEN_HS_22);
					}
					gm_TryRecordCrime(
						0x10,
						1,
						*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
							  .entity_id,
						*(int*) (entity + 4),
						-1
					);
					d2_DialogCloseRequested = 1;
					result = 1;
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunPaymentTargetDialog, 0x677c7));
	d2_DestroyForm(dlg);
	return result;
}

/* --- d2_OpenPaymentTargetPicker.c --- */
void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} PayReq;
/* SIZE 0x50 */

int d2_OpenTargetPicker(void*, char*, int, void*);

/* ADDRESS: GOLDDETL 0x005a2ab0 */
/* ADDRESS: GOLDDE 0x005b4bf0 */
void d2_OpenPaymentTargetPicker(void)
{
	PayReq req;
	char text[0x100];

	memset(&req, 0, sizeof(req));
	req.size = 0x40400;
	req.kind = 6;
	req.d = ((int*) &gm_TargetPersonTypeMask)[1];
	req.c = 0;
	io_FormatTextBuffer(text, 0x174f);
	d2_OpenTargetPicker(&req, text, 0, (void*) d2_RunPaymentTargetDialog);
	d3_EndCameraAndUiMode();
}

/* --- d2_RunStraftatAccuseDialog.c --- */

/* SIZE 0x21c */
typedef struct {
	char f0[4];
	int f4;
	char pad[0x214];
} Slot5c06;

int d2_CheckActionBlocker(void*, int);
int he_HasNoActiveAction0x88(void*, void*);
int CountMatchingStraftatEntries(int, unsigned short);

void d2_UnusedProbe5c06(void);

/* ADDRESS: GOLDTL 0x005c06e0 */
/* ADDRESS: GOLDDETL 0x005a2b20 */
/* ADDRESS: GOLDDE 0x005b4c60 */
/* ADDRESS: GOLD 0x005b4db0 */
int d2_RunStraftatAccuseDialog(unsigned short* entityRecord)
{
	int result;
	int h2;
	int h1;
	int dlg;
	int r;
	int t;
	int ids[6];
	char ev[0xf8];
	float f;
	Slot5c06* me;

	result = 0;
	if (!entityRecord) {
		return 0;
	}
	if (*entityRecord == 0xffff) {
		return 0;
	}
	if (*entityRecord == gm_LocalPlayerSlot) {
		return 0;
	}
	if (!d2_CheckActionBlocker(&((Slot5c06*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot], 2)) {
		return 0;
	}
	if (!he_HasNoActiveAction0x88(
			entityRecord,
			&((Slot5c06*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
		)) {
		char msg[0x200];
		io_FormatTextBuffer(msg, 0x409f, *entityRecord);
		d2_ShowModalMessageBox((int) msg, 0);
		return 0;
	}
	else {
		char text[0x400];
		me = &((Slot5c06*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot];
		r = CountMatchingStraftatEntries(*(int*) (entityRecord + 2), gm_LocalPlayerSlot);
		if (r <= 0) {
			io_FormatTextBuffer(text, 0x1756, *entityRecord);
			d2_ShowModalMessageBox((int) text, 0);
			return 0;
		}
		t = d2_CheckActionBlocker(&((Slot5c06*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot], 2);
		if (!t) {
			return t;
		}
		dlg = d2_LoadForm(0, 0, "misc\\perga_rolle");
		d2_CenterDialogWindows(dlg);
		d2_SetOverlayAnimation(0, 0);
		d2_SetForm(dlg, 1);
		t = io_AppendText((char*) (0x1759), r, (r != 1) + 0x1752, *entityRecord, *entityRecord);
		h1 = d2_GetWindowListItem(dlg, 1, t);
		h2 = d2_GetWindowListItem(dlg, 1, t + 1);
		memset(ids, 0xff, sizeof(ids));
		ids[0] = dlg;
		ids[1] = 2;
		ids[2] = 3;
		ids[3] = 4;
		ids[4] = 4;
		ids[5] = 0x13;
		d2_DrawLawCandidateStatus(ids);
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == h1) {
					cm_RequestModifyHealth(me->f4, -2);
					f = gm_CalcSkillDuelScore((char*) me, (char*) entityRecord, 4);
					if (gm_RandomFloat01() + f >= 1.0f) {
						ev[4] = 0x2e;
						((HE_MESSAGE_HEADER*) ev)->f_8.s32 = *(int*) (entityRecord + 2);
						((HE_MESSAGE_HEADER*) ev)->f_c.s32 = -1;
						ev[0x36] = 2;
						*(int*) (ev + 0x5c) = me->f4;
						*(int*) (ev + 0x58) = *(int*) (entityRecord + 2);
						cm_SendCopyEntityData(ev);
						io_FormatTextBuffer(text, 0x175b, *entityRecord);
					}
					else {
						io_FormatTextBuffer(text, 0x175c, *entityRecord, *entityRecord);
					}
					d2_ShowModalMessageBox((int) text, 0);
					d2_DialogCloseRequested = 1;
					result = 1;
				}
				else if (d2_CurrentElementId == h2) {
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunStraftatAccuseDialog, 0x677c7) != 0);
		d2_DestroyForm(dlg);
		return result;
	}
}

/* --- d2_OpenStraftatAccusePicker.c --- */

/* SIZE 0x50 */
typedef struct {
	int size;
	int flags;
	int w;
	int h;
	int caps;
	int rest[15];
} Desc;

/* ADDRESS: GOLDDETL 0x005a2e70 */
/* ADDRESS: GOLDDE 0x005b4fb0 */
void d2_OpenStraftatAccusePicker(void)
{
	Desc d;

	memset(&d, 0, sizeof(d));
	d.flags = 0x400;
	d.w = (*(int*) &gm_TargetPersonTypeMask);
	d.caps = 6;
	d.h = ((int*) &gm_TargetPersonTypeMask)[1];
	d2_OpenTargetPicker(&d, txt_TextTable.txt_TextEntries[5976], 0, (void*) d2_RunStraftatAccuseDialog);
}

/* --- d2_ShowAnschwaerzenDialog.c --- */
#pragma intrinsic(memset)

/* SIZE 0x21c */

/* ADDRESS: GOLDDETL 0x005a2ed0 */
/* ADDRESS: GOLDDE 0x005b5010 */
void d2_ShowAnschwaerzenDialog(int selected_obj)
{
	int cancel_btn;
	int confirm_btn;
	int msg[0x14];
	char buf[0x40];
	char text[0x200];
	unsigned short* accused;
	unsigned short* judge;
	int crime_count;
	int dlg;
	int text_idx;
	int judge_id;

	if (d2_CheckActionBlocker(
			&((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
			2
		) == 0) {
		return;
	}
	if (selected_obj == 0) {
		return;
	}
	memset(msg, 0, sizeof(msg));
	msg[1] = 0x400;
	msg[4] = 6;
	msg[2] = (*(int*) &gm_TargetPersonTypeMask);
	msg[3] = ((int*) &gm_TargetPersonTypeMask)[1];
	io_FormatTextBuffer(buf, 0x175f);
	accused = (unsigned short*) d2_OpenTargetPicker(msg, buf, 0, 0);
	if (accused == 0) {
		return;
	}
	io_FormatTextBuffer(buf, 0x1760, *accused);
	judge = (unsigned short*) d2_OpenTargetPicker(msg, buf, 0, 0);
	if (judge == 0) {
		return;
	}
	crime_count = CountMatchingStraftatEntries(((ENTITY_SLOT*) accused)->entity_id.s32, gm_LocalPlayerSlot);
	if (crime_count <= 0) {
		io_FormatTextBuffer(text, 0x1756, *accused);
		d2_ShowModalMessageBox((int) text, 0);
		d3_EndCameraAndUiMode();
		return;
	}
	if (d2_CheckActionBlocker(
			&((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
			3
		) == 0) {
		d3_EndCameraAndUiMode();
		return;
	}
	dlg = d2_LoadForm(0, 0, "misc\\perga_rolle");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	text_idx = io_AppendText((char*) 0x1761, crime_count, (crime_count != 1) + 0x1752, *judge, *accused);
	confirm_btn = d2_GetWindowListItem(dlg, 1, text_idx);
	cancel_btn = d2_GetWindowListItem(dlg, 1, text_idx + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == confirm_btn) {
				char ev[0xf8];

				judge_id = ((ENTITY_SLOT*) judge)->entity_id.s32;
				((HE_MESSAGE_HEADER*) ev)->f_8.s32 = judge_id;
				((HE_MESSAGE_HEADER*) ev)->f_c.s32 = judge_id;
				*(int*) (ev + 0x5c) =
					((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				*(int*) (ev + 0x60) = judge_id;
				*(int*) (ev + 0x58) = ((ENTITY_SLOT*) accused)->entity_id.s32;
				ev[4] = 0x2f;
				ev[0x36] = 9;
				cm_SendCopyEntityData(ev);
				cm_RequestModifyHealth(
					((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id,
					-3
				);
				io_FormatTextBuffer(text, 0x1762, *judge);
				d2_ShowModalMessageBox((int) text, 0);
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == cancel_btn) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowAnschwaerzenDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}

/* --- d2_RunAction0x35Dialog.c --- */
#pragma intrinsic(memset)

/* SIZE 0x21c */

/* ADDRESS: GOLDDETL 0x005a31d0 */
/* ADDRESS: GOLDDE 0x005b5310 */
int d2_RunAction0x35Dialog(unsigned short* obj)
{
	int res;
	int cnt;
	int arr[6];
	char text[0x400];
	int d;

	res = 0;
	if (obj == 0) {
		return 0;
	}
	if (*obj == 0xffff) {
		return 0;
	}
	if (*obj == gm_LocalPlayerSlot) {
		return 0;
	}
	if (he_CountEntityActions(
			(unsigned short*) ((ENTITY_RECORD*) &(
				(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			)[gm_LocalPlayerSlot]),
			(char*) obj,
			&cnt
		) == 0) {
		io_FormatTextBuffer(text, 0x190f, *obj);
		d2_ShowModalMessageBox((int) text, 0);
		return 0;
	}
	if (he_HasNoActiveAction0x88(
			obj,
			((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*)
														   spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot])
		) == 0) {
		io_FormatTextBuffer(text, 0x409f, *obj);
		d2_ShowModalMessageBox((int) text, 0);
		return 0;
	}
	if (cnt > 3) {
		io_FormatTextBuffer(text, 0x190e);
		d2_ShowModalMessageBox((int) text, 0);
		return 0;
	}
	if (d2_CheckActionBlocker(
			((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*)
														   spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]),
			1
		) == 0) {
		return 0;
	}
	d = d2_LoadForm(0, 0, "misc\\perga_rolle");
	d2_CenterDialogWindows(d);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(d, 1);
	io_AppendText((char*) (0x1910), *obj, *obj, 1, *obj);
	memset(arr, 0xff, sizeof(arr));
	arr[0] = d;
	arr[3] = 4;
	arr[4] = 4;
	arr[1] = 2;
	arr[2] = 3;
	arr[5] = 3;
	d2_DrawLawCandidateStatus(arr);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (
				d2_MouseInputTables.d2_DialogButtonAction ==
#if defined(REBREW_GOLD)
				0
#else
				2
#endif
			) {
				char ev[0xf8];

				gm_StartFilteredEntitySearch(1, 5, 0xa);
				ev[4] = 0x35;
				ev[0x36] = 2;
				((HE_MESSAGE_HEADER*) ev)->f_8.s32 =
					((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				((HE_MESSAGE_HEADER*) ev)->f_c.s32 =
					((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				((HE_MESSAGE_35*) ev)->f_58 = (*(int*) &gm_ClockTimestampNow);
				((HE_MESSAGE_35*) ev)->f_5c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
				((HE_MESSAGE_35*) ev)->f_60 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
				((HE_MESSAGE_35*) ev)->f_64 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
				ev[0x6d] = gm_RandomMod(0x1d);
				((HE_MESSAGE_35*) ev)->f_68 = *(int*) (obj + 2);
				cm_SendCopyEntityData(ev);
				res = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunAction0x35Dialog, 0x677c7) != 0);
	d2_DestroyForm(d);
	return res;
}

/* --- d2_OpenDuelTargetPicker.c --- */
int d2_RunAction0x35Dialog(unsigned short* obj);

/* ADDRESS: GOLDTL 0x005c1090 */
/* ADDRESS: GOLDDETL 0x005a34d0 */
/* ADDRESS: GOLDDE 0x005b5610 */
void d2_OpenDuelTargetPicker(int enabled)
{
	char buf[0x90];

	if (enabled == 0) {
		return;
	}
	memset(buf, 0, 0x50);
	*(int*) (buf + 4) = 0x400;
	*(int*) (buf + 0x10) = 6;
	*(int*) (buf + 8) = (*(int*) &gm_TargetPersonTypeMask);
	*(int*) (buf + 0xc) = ((int*) &gm_TargetPersonTypeMask)[1];
	io_FormatTextBuffer(buf + 0x50, 0x190d);
	d2_OpenTargetPicker(buf, buf + 0x50, 0, (void*) d2_RunAction0x35Dialog);
	d3_EndCameraAndUiMode();
}

/* --- d2_RunSchwarzesBrettDialog.c --- */
/* Black-board ("schwarzes Brett") dialogue: lists up to four messages and
 * runs the modal click loop until the dialogue closes. */

typedef struct {
	char pad0[4];
	int handlung_id;
	char pad8[0x68];
	int action_state;
	char pad74[0x48];
	int character_entity_id;
	char padc0[1];
	unsigned char message_text_variant;
} D2_SCHWARZES_BRETT_ENTRY;

int gm_ModifyHealth(int, int);

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui_legacy.h"

#endif
/* ADDRESS: GOLDTL 0x005c1110 */
/* ADDRESS: GOLD 0x005b57e0 */
/* ADDRESS: GOLDDE 0x005b5690 */
/* ADDRESS: GOLDDETL 0x005a3550 */
void d2_RunSchwarzesBrettDialog(void)
{
	int n;
	unsigned int t;
	unsigned short* p;
	int a[4];
	int b[4];
	D2_SCHWARZES_BRETT_ENTRY* ent;
	int h;
	int k;
	int i;
	int j;
	int o;
	int r;
	int* q;

	a[0] = -1;
	a[1] = -1;
	a[2] = -1;
	a[3] = -1;
	b[0] = -1;
	b[1] = -1;
	b[2] = -1;
	b[3] = -1;
	t = gm_GameTicks;
	h = d2_LoadForm(0, 0, "misc\\pamphlet_brett");
	d2_CenterDialogWindows(h);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 0);
	io_AppendText((char*) (0x1912));
	*&d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (t <= (unsigned int) gm_GameTicks) {
			t = (unsigned int) gm_GameTicks + 0x1f4U;
			memset(b, -1, sizeof(b));
			memset(a, -1, sizeof(a));
			ent = (D2_SCHWARZES_BRETT_ENTRY*) he_StartHandlungSearch(n = 1, 0, 0x35);
			if (ent != 0) {
				i = 2;
				k = 0;
				do {
					if (k >= 0x10) {
						goto done;
					}
					if (ent->action_state > -1) {
						p = (unsigned short*) gm_LookupEntityRecordById(ent->character_entity_id);
						if (p != 0) {
							d2_SetForm(h, i - 1);
							io_AppendText("$C");
							io_AppendText((char*) (0x1913), 0x1916 + (int) ent->message_text_variant, (int) *p);
							d2_SetForm(h, i);
							io_AppendText("$C");
							*(int*) ((char*) a + k) = d2_GetWindowListItem(h, i, io_AppendText((char*) (0x1914), 2));
							*(int*) ((char*) b + k) = ent->handlung_id;
							d2_SetSlotVisibility(
								*(int*) (D2_WINDOW_FRAME_IDS +
										 *(int*) ((char*) d2_TemplatePool.d2_Forms + n * 8 + h * D2_FORM_SIZE) *
											 D2_WINDOW_SIZE),
								1
							);
							n++;
							k += 4;
							i += 2;
						}
					}
					ent = (D2_SCHWARZES_BRETT_ENTRY*) he_fn_Handlung();
				} while (ent != 0);
			}
			for (; n < 5; n++) {
				d2_SetForm(h, n * 2 - 1);
				io_AppendText("$C");
				d2_SetSlotVisibility(
					*(int*) (D2_WINDOW_FRAME_IDS +
							 *(int*) ((char*) d2_TemplatePool.d2_Forms + n * 8 + h * D2_FORM_SIZE) * D2_WINDOW_SIZE),
					0
				);
			}
		done:;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (*&d2_MouseInputTables.d2_DialogButtonAction != -1 && (r = d2_CurrentElementId) != -1) {
			for (k = 0; k < 4; k++) {
				if (a[k] == r) {
					break;
				}
			}
			if (k < 4) {
				o = (int) he_StartHandlungSearch(1, 1, b[k]);
				if (o != 0) {
					if (d2_CheckActionBlocker(
							(char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
								0x21c * (unsigned int) *&gm_LocalPlayerSlot,
							2
						) != 0) {
						*(pos14_7f4c00*) ((char*) o + 0x52) = *(pos14_7f4c00*) &gm_ClockTimestampNow;
						r = cm_SendSetHE(-1, (char*) o);
						while (r != -1 && cm_GetCommandStatus(r) == 0) {
							main_RunFrameLoop(0, 0x677c7);
						}
						if (cm_GetCommandStatus(r) == 1) {
							gm_ModifyHealth(
								*(int*) ((char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 4 +
										 0x21c * (unsigned int) *&gm_LocalPlayerSlot),
								-2
							);
						}
						t = gm_GameTicks;
					}
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunSchwarzesBrettDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
	d3_EndCameraAndUiMode();
}

/* --- d2_ShowBardPoemDialog.c --- */

BARD_EVENT* gm_GetBardEventEntry(unsigned short);
void gm_ApplyBardPoemEffect(unsigned char* entity, int a2, int a3);

/* ADDRESS: GOLDTL 0x005c1490 */
/* ADDRESS: GOLDDETL 0x005a38d0 */
/* ADDRESS: GOLDDE 0x005b5a20 */
void d2_ShowBardPoemDialog(void)
{
	int h;
	char buf[0x100];
	HE_ACTION_RECORD* elem;
	char* e2;
	BARD_EVENT* rec;
	int r;
	int idx;

	elem = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x6b);
	h = d2_LoadForm(0, 0, "special\\barde");
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_CenterDialogWindows(h);
	d2_SetOverlayAnimation(0, 0);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	d2_SetForm(h, 1);
	if (elem != 0 && elem->action_state == 2) {
		rec = gm_GetBardEventEntry(elem->f_ac.u16);
		d2_GetBardPoemTextId(elem->f_ac.u16, *(unsigned short*) (((char*) elem) + 0xae));
		e2 = (char*) he_StartHandlungSearch(3, 0, 0x11, 3, elem->serial, 2, (int) gm_LocalPlayerSlot);
		if (e2 != 0) {
			*(int*) (e2 + 0x70) = -1;
		}
		if (*(int*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[(int) gm_LocalPlayerSlot]
				 .flags_1c8 &
			0x20000) {
			io_AppendText((char*) (0x1e27));
			do {
				if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
					d2_DialogCloseRequested = 1;
				}
			} while (main_RunFrameLoop((void*) d2_ShowBardPoemDialog, 0x677c7) != 0);
			d2_DestroyForm(h);
			d3_EndCameraAndUiMode();
			return;
		}
		e2 = (char*) gm_CalcBardPoemCost((unsigned short*) ((char*) &(
			(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
		)[(int) gm_LocalPlayerSlot]));
		if (e2 == 0) {
			io_AppendText((char*) (0x1e28));
			do {
				if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
					d2_DialogCloseRequested = 1;
				}
			} while (main_RunFrameLoop((void*) d2_ShowBardPoemDialog, 0x677c7) != 0);
			d2_DestroyForm(h);
			d3_EndCameraAndUiMode();
			return;
		}
		msx_SetFadeDuration(0x3e8);
		io_AppendText((char*) (0x1e2a), (int) rec->f_c + 1, e2);
		sprintf(buf, "Gedichte_Announcement\\%s.mp3", ((char*) rec) + 0xe);
		r = 0;
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				if (d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION) {
					((void (*)(unsigned char*, int, unsigned short)) gm_ApplyBardPoemEffect)(
						(unsigned char*) ((char*) &(
							(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[(int) gm_LocalPlayerSlot]),
						(int) e2,
						elem->f_ac.u16
					);
					r = 1;
					d2_DialogCloseRequested = 1;
				}
				else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((void*) d2_ShowBardPoemDialog, 0x677c7) != 0);
		if (r == 0) {
			d2_DestroyForm(h);
			d3_EndCameraAndUiMode();
			return;
		}
		d2_DestroyForm(h);
		h = d2_LoadForm(0, 0, "special\\barde2");
		d2_SetForm(h, 0);
		d2_InitWindowBounds(d2_CurrentWindowId);
		d2_CenterDialogWindows(h);
		d2_SetOverlayAnimation(0, 0);
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		d2_SetForm(h, 1);
		io_AppendText((char*) ((int) rec->f_c));
		d2_SetForm(h, 2);
		idx = d2_CurrentWindowId;
		d2_SetForm(h, 3);
		d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, idx, 0x767);
		*(int*) (((char*) d2_FramePool.d2_Windows + 0x274) + idx * BARD_WINDOW_STRIDE) = 0x30;
		d2_SetForm(h, 2);
		io_AppendText((char*) ((int) rec->f_c + 2));
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		sprintf(buf, "gedichte\\%s.mp3", ((char*) rec) + 0xe);
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d2_ShowBardPoemDialog, 0x677c7) != 0);
		d2_SetForm(h, 3);
		io_AppendText(str_dollar_C);
		d2_SetForm(h, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) (0x1e5c));
		d2_SetForm(h, 2);
		io_AppendText(str_dollar_C);
		*(int*) (((char*) d2_FramePool.d2_Windows + 0x258) + d2_CurrentWindowId * BARD_WINDOW_STRIDE) = 0;
		if (rec->f_0 == 0) {
			io_AppendText((char*) (0x1e5e), (int) rec->f_4 + 0x16b7);
		}
		else if (rec->f_0 == 1) {
			io_AppendText((char*) (0x1e5d), (int) rec->f_4 + 0x1ee);
		}
		else {
			io_AppendText((char*) (0x1e5f));
		}
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d2_ShowBardPoemDialog, 0x677c7) != 0);
		d2_DestroyForm(h);
		d3_EndCameraAndUiMode();
		return;
	}
	io_AppendText((char*) (0x1e26));
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowBardPoemDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
	d3_EndCameraAndUiMode();
}

/* --- d2_ShowFestInvitation.c --- */

/* Reconstructed from native disassembly; frame slots follow the decompiler map. */

typedef struct {
	unsigned int ent;
	struct {
		unsigned int ent;
		int value;
	} members[4];
	unsigned int a;
	unsigned int b;
	int text;
	unsigned char count;
} FEST_PARTY_PREVIEW;
int d3_FreeObjectAnimation();
int d3_SetObjectPosition();
int d3_SetObjectAngle();

int d2_GetWindowListItem();
int d2_SetForm();

int gm_ResolveDinnerParty();

int cm_RequestChangeAttribute();

int gm_NextEntityQueryMatch();

void d3_AnimateCameraToStoredTransform(void);
void sv_ResetSelectionState(void);

int main_RunFrameLoop();

/* ADDRESS: GOLDTL 0x005c18e0 */
/* ADDRESS: GOLDDETL 0x005a3d20 */
/* ADDRESS: GOLDDE 0x005b5e80 */
void d2_ShowFestInvitation(int venue_record, int invitation_record)
{
	int form;
	int action;
	int i;
	int result;
	int first_choice;
	int second_choice;
	int has_result;
	unsigned int query[20];
	pos14_7f4c00 timer;
	FEST_PARTY_PREVIEW party;
	int buttons[2];
	int dialog_item_ids[6];
	int guests[4];
	char buttonLabelA[256];
	char buttonLabelB[256];
	char message[0xf8];

	result = 0;
	*(pos14_7f4c00*) &timer = *(pos14_7f4c00*) &gm_ClockTimestampNow;
	first_choice = 6;
	memset(query, 0, sizeof(query));
	query[4] = 6;
	guests[0] = 0;
	guests[1] = 0;
	guests[2] = 0;
	guests[3] = 0;
	second_choice = 5;
	query[1] = 0x400;
	query[2] = *(int*) &gm_TargetPersonTypeMask;
	query[3] = ((int*) &gm_TargetPersonTypeMask)[1];
	gm_AddTime(&timer, 0x18, 0, 0);
	*(short*) &timer.b = 0x14;
	*(int*) ((char*) &timer + 6) = 0;
	action = (int) he_StartHandlungSearch(1, 0, 0x37);
	while (action != 0 && *(int*) (action + 0x10) != *(int*) (venue_record + 1)) {
		action = (int) he_fn_Handlung();
	}
	has_result = gm_QueryEntities(*(int*) (venue_record + 0x5d), 1, 0, 0x18) != 0;
	if (action == 0) {
		{
			unsigned char choice;

			form = d2_LoadForm(0, 0, (char*) "locations\\wohnsitz\\fest2");
			d2_SetForm(form, 0);
			d2_InitWindowBounds(d2_CurrentWindowId);
			d2_CenterDialogWindows(form);
			d2_SetOverlayAnimation(0, 0);
			d2_MouseInputTables.d2_DialogButtonAction = -1;
			d2_SetForm(form, 1);
			io_AppendText(str_dollar_C);
			io_AppendText((char*) (0x1772));
			for (choice = 0; choice < 5; choice++) {
				dialog_item_ids[choice] =
					d2_GetWindowListItem(form, 1, io_AppendText((char*) "$L%ia[%s]$A", choice + 0x1773));
			}
			dialog_item_ids[choice] =
				d2_GetWindowListItem(form, 1, io_AppendText((char*) "$L%in[%s]", choice + 0x1773));
			d2_MouseInputTables.d2_DialogButtonAction = -1;
			do {
				if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
					result = 0;
					d2_DialogCloseRequested = 1;
				}
				if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
					for (choice = 0; choice < 6; choice++) {
						if (d2_CurrentElementId == dialog_item_ids[choice]) {
							cm_BeginPacketFieldDelta((char*) invitation_record, *(int*) (invitation_record + 2));
							cm_AppendPacketFieldDelta(1, 1, 0x2c, (char*) &choice);
							cm_RequestChangeAttribute();
							d2_DialogCloseRequested = 1;
							first_choice = choice;
							result = 1;
							break;
						}
					}
				}
			} while (main_RunFrameLoop((void*) d2_ShowFestInvitation, 0x677c7) != 0);
			if (result == 0) {
				goto done;
			}
			if (has_result != 0) {
				d2_SetForm(form, 1);
				io_AppendText(str_dollar_C);
				io_AppendText((char*) (0x1779));
				for (choice = 0; choice < 5; choice++) {
					dialog_item_ids[choice] =
						d2_GetWindowListItem(form, 1, io_AppendText((char*) "$L%ia[%s]$A", choice + 0x177a));
				}
				dialog_item_ids[choice] =
					d2_GetWindowListItem(form, 1, io_AppendText((char*) "$L%in[%s]", choice + 0x177a));
				d2_MouseInputTables.d2_DialogButtonAction = -1;
				do {
					if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
						result = 0;
						d2_DialogCloseRequested = 1;
					}
					if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
						for (choice = 0; choice < 6; choice++) {
							if (d2_CurrentElementId == dialog_item_ids[choice]) {
								cm_BeginPacketFieldDelta((char*) invitation_record, *(int*) (invitation_record + 2));
								cm_AppendPacketFieldDelta(1, 1, 0x2d, (char*) &choice);
								cm_RequestChangeAttribute();
								d2_DialogCloseRequested = 1;
								second_choice = choice;
								result = 1;
								break;
							}
						}
					}
				} while (main_RunFrameLoop((void*) d2_ShowFestInvitation, 0x677c7) != 0);
			}
			else {
				unsigned char none = 5;

				cm_BeginPacketFieldDelta((char*) invitation_record, *(int*) (invitation_record + 2));
				cm_AppendPacketFieldDelta(1, 1, 0x2d, (char*) &none);
				cm_RequestChangeAttribute();
			}
			if (result == 0) {
				goto done;
			}
		}
		{
			int rebuild;
			int summary_item;
			int commit;
			int cancel;
			int count;
			int guest;

			d2_DestroyForm(form);
			summary_item = -1;
			rebuild = 1;
			commit = -1;
			cancel = -1;
			form = d2_LoadForm(0, 0, (char*) "locations\\wohnsitz\\fest");
			d2_SetForm(form, 0);
			d2_InitWindowBounds(d2_CurrentWindowId);
			d2_CenterDialogWindows(form);
			d2_SetOverlayAnimation(0, 0);
			d2_MouseInputTables.d2_DialogButtonAction = -1;
			do {
				if (rebuild != 0) {
					rebuild = 0;
					d2_SetForm(form, 1);
					io_AppendText(str_dollar_C);
					io_AppendText((char*) (0x1769), &timer);
					party.ent = (unsigned int) gm_LocalPlayerSlot * 0x21c + FEST_PLAYER_TABLE;
					party.b = second_choice;
					party.a = first_choice;
					party.text = 0;
					count = 0;
					party.count = 0;
					for (i = 0; i < 4; i++) {
						guest = guests[i];
						if (guest != 0) {
							dialog_item_ids[i] = d2_GetWindowListItem(
								form,
								1,
								io_AppendText((char*) (0x176a), *(unsigned short*) guest)
							);
							party.members[party.count].ent = guest;
							party.count++;
							count++;
						}
						else {
							dialog_item_ids[i] = -1;
						}
					}
					gm_ResolveDinnerParty(&party, 0);
					d2_SetForm(form, 2);
					io_AppendText(str_dollar_C);
					summary_item = d2_GetWindowListItem(form, 2, io_AppendText((char*) (0x176b), party.text));
					if (count == 4) {
						d2_SetElementEnabled(summary_item, 0);
					}
					d2_SetForm(form, 3);
					io_AppendText(str_dollar_C);
					io_FormatTextBuffer(buttonLabelA, 0x176c);
					io_FormatTextBuffer(buttonLabelB, 0x176d);
					d2_CreateButtonRow(d2_CurrentWindowId, 0, buttons, 2, buttonLabelA, buttonLabelB);
					commit = buttons[0];
					cancel = buttons[1];
					if (count == 0) {
						d2_SetElementEnabled(commit, 0);
					}
				}
				if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
					if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
						result = 0;
						d2_DialogCloseRequested = 1;
					}
					if (d2_CurrentElementId == summary_item) {
						unsigned short* ids;

						memset(query + 7, 0xff, 8 * sizeof(int));
						query[5] |= 2;
						ids = (unsigned short*) (query + 7);
						for (i = 0; i < 4; i++) {
							if (guests[i] != 0) {
								*ids++ = *(unsigned short*) guests[i];
							}
						}
						guest = d2_OpenTargetPicker(query, (char*) "$ZZum Fest einladen", 0, 0);
						if (guest != 0) {
							for (i = 0; i < 4; i++) {
								if (guests[i] == 0) {
									guests[i] = guest;
									rebuild = 1;
									break;
								}
							}
						}
					}
					else if (d2_CurrentElementId == commit) {
						int empty = -1;

						((HE_MESSAGE_HEADER*) message)->f_4.u8 = 0x37;
						*(unsigned int*) (message + 0x6c) = 0;
						((HE_MESSAGE_HEADER*) message)->f_36.u8 = 2;
						((HE_MESSAGE_HEADER*) message)->f_8.u32 =
							*((unsigned int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
							  (unsigned int) gm_LocalPlayerSlot * 135);
						((HE_MESSAGE_HEADER*) message)->f_c.u32 = *(unsigned int*) (venue_record + 1);
						cm_SendCopyEntityData(message);
						count = 0;
						for (i = 0; i < 4; i++) {
							guest = guests[i];
							if (guest != 0) {
								cm_BeginPacketFieldDelta((char*) invitation_record, *(int*) (invitation_record + 2));
								cm_AppendPacketFieldDelta(4, 1, count * 4 + 0x1c, (char*) (guest + 4));
								cm_RequestChangeAttribute();
								((HE_MESSAGE_HEADER*) message)->f_4.u8 = 0x36;
								((HE_MESSAGE_HEADER*) message)->f_8.u32 = *(unsigned int*) (guest + 4);
								((HE_MESSAGE_HEADER*) message)->f_c.u32 = *(unsigned int*) (venue_record + 1);
								*(pos14_7f4c00*) (message + 0x58) = timer;
								*(unsigned int*) (message + 0x68) = 0;
								if (*(unsigned char*) (guest + 2) == 6 || *(unsigned char*) (guest + 2) == 7) {
									((HE_MESSAGE_HEADER*) message)->f_36.u8 = 9;
								}
								else {
									((HE_MESSAGE_HEADER*) message)->f_36.u8 = 1;
								}
								cm_SendCopyEntityData(message);
								count++;
							}
						}
						for (i = count; i < 4; i++) {
							cm_BeginPacketFieldDelta((char*) invitation_record, *(int*) (invitation_record + 2));
							cm_AppendPacketFieldDelta(4, 1, i * 4 + 0x1c, (char*) &empty);
							cm_RequestChangeAttribute();
						}
						result = 1;
						d2_DialogCloseRequested = 1;
					}
					else if (d2_CurrentElementId == cancel) {
						result = 0;
						d2_DialogCloseRequested = 1;
					}
					else {
						for (i = 0; i < 4; i++) {
							if (d2_CurrentElementId == dialog_item_ids[i]) {
								guests[i] = 0;
								rebuild = 1;
							}
						}
					}
				}
			} while (main_RunFrameLoop((void*) d2_ShowFestInvitation, 0x677c7) != 0);
			if (result == 0) {
				goto done;
			}
			d2_DestroyForm(form);
		}
	}
	else {
		timer = *(pos14_7f4c00*) (action + 0x52);
		for (i = 0; i < 4; i++) {
			guests[i] = (int) gm_LookupEntityRecordById(((int*) (invitation_record + 0x1c))[i]);
		}
		first_choice = *(unsigned char*) (invitation_record + 0x2c);
		second_choice = *(unsigned char*) (invitation_record + 0x2d);
	}
	party.ent = (unsigned int) gm_LocalPlayerSlot * 0x21c + FEST_PLAYER_TABLE;
	party.b = second_choice;
	party.a = first_choice;
	party.text = 0;
	form = d2_LoadForm(0, 0, (char*) "locations\\wohnsitz\\fest2");
	d2_SetForm(form, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_CenterDialogWindows(form);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(form, 1);
	io_AppendText(str_dollar_C);
	io_AppendText((char*) (0x1780), &timer);
	party.count = 0;
	for (i = 0; i < 4; i++) {
		if (guests[i] != 0) {
			party.members[party.count].ent = guests[i];
			party.count++;
			io_AppendText((char*) (0x1781), *(unsigned short*) guests[i]);
		}
	}
	io_AppendText((char*) (0x1782), first_choice + 0x1773);
	if (has_result != 0) {
		io_AppendText((char*) (0x1783), second_choice + 0x177a);
	}
	gm_ResolveDinnerParty(&party, 0);
	io_AppendText((char*) (0x1784), party.text);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowFestInvitation, 0x677c7) != 0);
done:
	d2_DestroyForm(form);
	d3_EndCameraAndUiMode();
}

/* --- d2_ShowSellGebaeudeDialog.c --- */
#if defined(REBREW_GOLD)

typedef struct {
	char pad0[4];
	unsigned char type;
	char pad5[3];
	int key;
	int owner;
	char pad10[0x26];
	unsigned char flags;
	char pad37[0x21];
	int other;
	int extra;
	char pad60[0x98];
} Msg5c23b0;

int gm_AmountToUnits(int, unsigned char);
int d2_SetForm(int, int);
int d2_GetWindowListItem(int, int, int);

void* gm_SearchTable67(int);
int d2_GetControlValue(int);
int gm_ConvertUnitsToAmount(int, char);

void d2_ShowSellGebaeudeDialog(BUILDING_RECORD* e);
/* ADDRESS: GOLD 0x005b6aa0 */
/* ADDRESS: GOLDDE 0x005b6950 */
void d2_ShowSellGebaeudeDialog(BUILDING_RECORD* e)
{
	Msg5c23b0 m;
	int id;
	int win;
	int p;
	int v;
	int h;
	void* ret;

	id = e->entity_id.s32;
	win = d2_LoadForm(0, 0, "Panel\\Gebaeude_Verkaufen_pergament");
	d2_CenterDialogWindows(win);
	p = gm_CalculateGebaeudeValue((unsigned char*) e, e->condition_percent.c);
	v = gm_AmountToUnits(p, gm_ActiveTownIndex);
	d2_SetForm(win, 2);
	h = d2_GetWindowListItem(
		win,
		2,
		io_AppendText(
			(char*) 0x17c5,
			e,
			*(unsigned short*) (gm_TownBaseBlock.gm_TownTable + 0x54 + gm_ActiveTownIndex * 0x2f4) * 2 +
				TXT_OBJEKT_NAMES
		)
	);
	d2_SetElementValue(h, (int) (v * 0.5), (int) (v * 1.5), v);
	d2_SetOverlayAnimation(0, 0);
	main_RunFrameLoop(0, 0x677c7);
	do {
		ret = gm_SearchTable67(id);
		if ((e->state_flags.u16 & 0x400) || ret == 0) {
			d2_DialogCloseRequested = 1;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == 0) {
			memset(&m, 0, sizeof(m));
			m.type = 0x1b;
			m.owner = -1;
			m.flags = 2;
			m.key = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c);
			m.other = e->entity_id.s32;
			m.extra = gm_ConvertUnitsToAmount(d2_GetControlValue(h), gm_ActiveTownIndex);
			cm_SendCopyEntityData((char*) &m);
			d2_ShowModalMessageBox((int) (int) txt_TextTable.txt_TextEntries[TXT_SELL_BUILDING_CONFIRM], 0);
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowSellGebaeudeDialog, 0x677c7) != 0);
	d2_DestroyForm(win);
}
#else

/* SIZE 0xf8 */
typedef struct {
	char pad0[4];
	unsigned char type;
	char pad5[3];
	int key;
	int owner;
	char pad10[0x26];
	unsigned char flags;
	char pad37[0x21];
	int other;

	int extra;
	char pad60[0x98];
} Msg5c23b0;

int gm_CalculateGebaeudeValue(void*, int);
int gm_AmountToUnits(int, unsigned char);
int d2_GetWindowListItem(int, int, int);
int gm_SearchTable67(int);
int d2_GetControlValue(int);
int gm_ConvertUnitsToAmount(int, char);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x5a47f0: addresses read from its body (D18) */
#define TOWN_TABLE_OBJ_NAME_BASE ((int) gm_TownBaseBlock.gm_TownTable + 0x54)
#else
#define TOWN_TABLE_OBJ_NAME_BASE ((int) &gm_TownBaseBlock.gm_TownTable + 0x54)
#endif
/* ADDRESS: GOLDTL 0x005c23b0 */
/* ADDRESS: GOLDDETL 0x005a47f0 */
void d2_ShowSellGebaeudeDialog(BUILDING_RECORD* e)
{
	Msg5c23b0 m;
	int id;

	int win;
	int p;
	int v;
	int h;
	int ret;

	id = e->entity_id.s32;
	win = d2_LoadForm(0, 0, "Panel\\Gebaeude_Verkaufen_pergament");
	d2_CenterDialogWindows(win);
	p = gm_CalculateGebaeudeValue(e, e->condition_percent.c);
	v = gm_AmountToUnits(p, gm_ActiveTownIndex);
	d2_SetForm(win, 2);
	h = d2_GetWindowListItem(
		win,
		2,
		io_AppendText(
			(char*) (0x17c5),
			e,
			*(unsigned short*) (gm_ActiveTownIndex * 0x2f4 + TOWN_TABLE_OBJ_NAME_BASE) * 2 + TXT_OBJEKT_NAMES
		)
	);
	d2_SetElementValue(h, (int) (v * 0.5), (int) (v * 1.5), v);
	d2_SetOverlayAnimation(0, 0);
	main_RunFrameLoop(0, 0x677c7);
	do {
		ret = gm_SearchTable67(id);
		if ((e->state_flags.u16 & 0x400) || ret == 0) {
			d2_DialogCloseRequested = 1;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == 2) {
			memset(&m, 0, sizeof(m));
			m.type = 0x1b;
			m.owner = -1;
			m.flags = 2;
			m.key = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c);
			m.other = e->entity_id.s32;
			m.extra = gm_ConvertUnitsToAmount(d2_GetControlValue(h), gm_ActiveTownIndex);
			cm_SendCopyEntityData(&m);
			d2_ShowModalMessageBox((int) (int) txt_TextTable.txt_TextEntries[TXT_SELL_BUILDING_CONFIRM], 0);
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowSellGebaeudeDialog, 0x677c7) != 0);
	d2_DestroyForm(win);
}
#endif

/* --- d2_ShowRenovationDialog.c --- */

char* gm_FindBuildingTreasury(char*);

int d2_CheckFundsAndNotify(char*, int, int, char);

/* Renovation order dialog of the selected building. The handler polls its dialog until the user
 * closes it and dispatches the order to the owning building or the local player entity. */
/* ADDRESS: GOLDDETL 0x005a49c0 */
/* ADDRESS: GOLDTL 0x005c2580 */
/* ADDRESS: GOLD 0x005b6c70 */
/* ADDRESS: GOLDDE 0x005b6b20 */
void d2_ShowRenovationDialog(unsigned char* eArg)
{
	char* e;
	char msg[0xf8];
	float x;
	int p;
	int n;
	int id;
	int a;
	int b;
	int c;
	int h0;
	int h1;
	int h2;
	int h3;
	int dur;
	int val;
	int win;
	int h;

	e = (char*) eArg;

	id = *(int*) (e + 1);
	p = gm_CalculateGebaeudeValue(e, 100);
	x = p;
	n = 100 - (int) e[0x5c];
	if (n <= 0) {
		d2_ShowModalMessageBox((int) txt_TextTable.txt_TextEntries[6090], 4);
		return;
	}
	x = x * 0.005f;
	if (128.0f > x) {
		x = 128.0f;
	}
	win = d2_LoadForm(0, 0, "Panel\\Gebaeude_Renovieren");
	d2_CenterDialogWindows(win);
	d2_SetForm(win, 2);
	a = (n * x);
	b = (n * x * 0.5);
	c = (n * x * 0.25);
	h = io_AppendText((char*) (0x17c8), e, c, b, a);
	h0 = d2_GetWindowListItem(win, 2, h);
	h1 = d2_GetWindowListItem(win, 2, h + 1);
	h2 = d2_GetWindowListItem(win, 2, h + 2);
	h3 = d2_GetWindowListItem(win, 2, h + 3);
	d2_SetOverlayAnimation(0, 0);
	main_RunFrameLoop(0, 0x677c7);
	do {
		p = (int) gm_SearchTable67(id);
		if ((*(const unsigned short*) (eArg + 0x5a) & 0x0400u) != 0 || p == 0) {
			d2_DialogCloseRequested = 1;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId != h0 && d2_CurrentElementId != h1 && d2_CurrentElementId != h2) {
				if (d2_CurrentElementId == h3) {
					d2_DialogCloseRequested = 1;
				}
			}
			else {
				val = 0;
				dur = 0;
				((HE_MESSAGE_HEADER*) msg)->f_4.u8 = 0x1c;
				((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
					((ENTITY_RECORD*) ((char*) (&spiel_ActorSlots
													 .gm_EntitySlotTable)))[(unsigned int) gm_LocalPlayerSlot]
						.entity_id;
				((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
				((HE_MESSAGE_HEADER*) msg)->f_36.u8 = 1;
				*(int*) (msg + 0x58) = *(int*) (e + 1);
				if (d2_CurrentElementId == h0) {
					dur = (n * 0.25);
					val = c;
				}
				else if (d2_CurrentElementId == h1) {
					dur = (n * 0.5);
					val = b;
				}
				else if (d2_CurrentElementId == h2) {
					dur = n;
					val = a;
				}
				if (*(unsigned short*) (e + 0x27) == *(unsigned short*) gm_CityEntity) {
					char* q;

					q = gm_FindBuildingTreasury(e);
					if (q != 0 && d2_CheckFundsAndNotify(q, *(int*) (q + 0x14), val, gm_ActiveTownIndex) != 0) {
						*(int*) (msg + 0x5c) = dur;
						cm_SendLogAction((int) "renovieren");
						cm_RequestMoveCredits(-1, *(int*) (q + 2), gm_ActiveTownIndex, val);
						cm_SendCopyEntityData(msg);
						cm_SendTraceEnd((int) "renovieren");
						d2_DialogCloseRequested = 1;
					}
				}
				else if (
					gm_CheckEntityStock(
						(char*) &(
							(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[(unsigned int) gm_LocalPlayerSlot],
						val,
						gm_ActiveTownIndex
					) != 0
				) {
					char* q;

					q = (char*) gm_GetEntityTableEntry((char*) &(
						(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[(unsigned int) gm_LocalPlayerSlot]);
					if (q != 0) {
						*(int*) (q + 0x44) += val;
					}
					*(int*) (msg + 0x5c) = dur;
					cm_SendLogAction((int) "renovieren");
					cm_RequestMoveCredits(
						-1,
						(
							(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[(unsigned int) gm_LocalPlayerSlot]
							.entity_id,
						gm_ActiveTownIndex,
						val
					);
					cm_SendCopyEntityData(msg);
					cm_SendTraceEnd((int) "renovieren");
					d2_DialogCloseRequested = 1;
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowRenovationDialog, 0x677c7) != 0);
	d2_DestroyForm(win);
}

/* --- d2_ShowGebaeudeSaleDialog.c --- */
void cm_RequestChangeBits(int, int, int, int, int);
void he_FreeAction(void*);

/* ADDRESS: GOLDTL 0x005c2910 */
/* ADDRESS: GOLDDETL 0x005a4d50 */
/* ADDRESS: GOLDDE 0x005b6eb0 */
void d2_ShowGebaeudeSaleDialog(char* e)
{
	int win;
	HE_ACTION_RECORD* u;
	int id;
	int saved;
	int r;

	id = ((BUILDING_RECORD*) e)->entity_id.s32;
	u = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x1b);
	while (u != 0 && u->f_ac.s32 != ((BUILDING_RECORD*) e)->entity_id.s32) {
		u = (HE_ACTION_RECORD*) he_fn_Handlung();
	}
	win = d2_LoadForm(0, 0, "Panel\\Gebaeude_Verkaufen_pergament");
	d2_CenterDialogWindows(win);
	d2_SetForm(win, 2);
	saved = d2_GetWindowListItem(win, 2, io_AppendText((char*) (0x17cc), e, u->f_b0));
	d2_SetOverlayAnimation(0, 0);
	main_RunFrameLoop((void*) 0, 0x677c7);
	do {
		r = (int) gm_SearchTable67(id);
		if ((((BUILDING_RECORD*) e)->state_flags.u16 & 0x0400) || r == 0) {
			d2_DialogCloseRequested = 1;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION) {
			if (d2_CurrentElementId == saved) {
				cm_RequestChangeBits(((BUILDING_RECORD*) e)->entity_id.s32, 0x5a, 2, 0, 2);
				he_FreeAction(u);
				d2_DialogCloseRequested = 1;
			}
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowGebaeudeSaleDialog, 0x677c7) != 0);
	d2_DestroyForm(win);
}

/* --- d2_RunRoomUpgradeDialog.c --- */

int d2_ShowTxt(D2_COORD, D2_COORD, char*, int);
void d2_ResetSelectionAndInput(void);

/* ADDRESS: GOLDTL 0x005c2a40 */
/* ADDRESS: GOLD 0x005b7130 */
/* ADDRESS: GOLDDE 0x005b6fe0 */
/* ADDRESS: GOLDDETL 0x005a4e80 */
void d2_RunRoomUpgradeDialog(unsigned char* productionBuilding)
{
	int room_slots[96];
	char msg[0x100];
	int active_upgrade_count;
	int room_count;
	int installed_room_count;
	int i;
	char* base;
	int building_id;
	int down_button_id;
	int form_id;
	int up_button_id;
	int count_label_id;
	char* r;
	unsigned short* p;
	int* slot_cursor;
	int duration_minutes;
	int room_index;
	int room_type;
	int room_button_id;
	int room_price;

	room_count = 0;
	installed_room_count = 0;
	active_upgrade_count = 0;
	building_id = ((BUILDING_RECORD*) productionBuilding)->entity_id.s32;
	slot_cursor = room_slots;
	for (i = 0x20; i != 0; i--) {
		slot_cursor[1] = -1;
		slot_cursor[2] = -1;
		slot_cursor[0] = 0;
		slot_cursor += 3;
	}
	if (he_StartHandlungSearch(2, 0, 0x1f, 3, building_id) != 0) {
		do {
			active_upgrade_count++;
		} while (he_fn_Handlung() != 0);
	}
	base = ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + (int) (*productionBuilding) * 0x24d;
	p = (unsigned short*) (base + 0x23);
	i = 0;
	while (i < 0x40) {
		if (room_count >= 0x20) {
			break;
		}
		if (*p != 0xffff) {
			room_type = *p & 0x7fff;
			r = lpObjektePROT + room_type * 0x41;
			if ((*r == 2 || *r == 6) && room_type != 0xfd) {
				room_slots[room_count * 3] = room_type;
				room_count++;
			}
		}
		i++;
		p++;
	}
	p = gm_QueryEntities(*(int*) (productionBuilding + 0x5d), 1, 5);
	while (p != 0) {
		r = lpObjektePROT + (int) (*p) * 0x41;
		if ((*r == 2 || *r == 6) && *p != 0xfd) {
			installed_room_count++;
		}
		p = (unsigned short*) gm_NextEntityQueryMatch();
	}
	form_id = d2_LoadForm(0, 0, "Panel\\Gebaeude_Raum_Erweitern");
	d2_CenterDialogWindows(form_id);
	d2_SetForm(form_id, 1);
	io_AppendText((char*) (0x17ce));
	d2_SetForm(form_id, 0);
	if (room_count > 4) {

		D2_WINDOW_SCROLLBAR(
			((D2_GUI_WINDOW*) d2_CurrentWindow)->width - 0x20,
			((D2_GUI_WINDOW*) d2_CurrentWindow)->height - 0x4c,
			d2_CurrentWindowId,
			D2_GET_FORM_WINDOW(form_id, 2),
			0x3c,
			&down_button_id,
			&up_button_id,
			&count_label_id
		);
		((D2_GUI_CONTROL*) (d2_GuiElementTable))[count_label_id].font = 0x56;
	}
	d2_SetForm(form_id, 2);
	for (room_index = 0; room_index < room_count; room_index++) {
		float price_multiplier;
		price_multiplier = ((double) gm_DifficultyLevel * 0.25 + 0.5);
		room_price = (eval_ObjektPreis2Credits(room_slots[room_index * 3], 100) * price_multiplier);
		room_button_id = d2_AddElementToWindow(
			0x10,
			room_index * 0x3c,
			(int) (room_slots[room_index * 3] + 0xdf),
			d2_CurrentWindowId
		);
		room_slots[room_index * 3 + 1] = room_button_id;
		((D2_GUI_CONTROL*) d2_GuiElementTable)[room_button_id].value_05c = 1;
		((D2_GUI_CONTROL*) d2_GuiElementTable)[room_button_id].flags_1d0 = 3;
		((D2_GUI_CONTROL*) d2_GuiElementTable)[room_button_id].overlay_sprite_resource_id = 0x520;
		((D2_GUI_CONTROL*) d2_GuiElementTable)[room_button_id].overlay_sprite_offset_x = -2;
		((D2_GUI_CONTROL*) d2_GuiElementTable)[room_button_id].overlay_sprite_offset_y = -2;
		io_FormatTextBuffer(
			msg,
			0x17d3,
			*(int*) (room_slots[room_index * 3] * 8 + ((int) txt_TextTable.txt_TextEntries + 0x26a0)),
			room_price
		);
		room_slots[room_index * 3 + 2] = d2_ShowTxt(0x60, room_index * 0x3c + 10, msg, d2_CurrentWindowId);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_ResetSelectionAndInput();
	do {
		r = (char*) gm_SearchTable67(building_id);
		if ((((BUILDING_RECORD*) productionBuilding)->state_flags.u16 & 0x400) || r == 0) {
			d2_DialogCloseRequested = 1;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 ||
			d2_MouseInputTables.d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			room_index = 0;
			if (room_count > 0) {
				slot_cursor = room_slots + 1;
				do {
					if (d2_CurrentElementId == *slot_cursor) {
						float price_multiplier;
						price_multiplier = ((double) gm_DifficultyLevel * 0.25 + 0.5);
						room_price = (eval_ObjektPreis2Credits(room_slots[room_index * 3], 100) * price_multiplier);
						if (active_upgrade_count + installed_room_count >= (int) (unsigned char) *(base + 0x21)) {
							d2_ShowModalMessageBox((int) *(int*) ((int) txt_TextTable.txt_TextEntries + 0x5f40), 0);
						}
						else if (
							gm_CheckEntityStock(
								&((char*) spiel_ActorSlots.gm_EntitySlotTable)[(int) gm_LocalPlayerSlot * 0x21c],
								room_price,
								gm_ActiveTownIndex
							) != 0
						) {
							memset(msg, 0, 0xf8);
							msg[4] = 0x1f;
							((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) &(
								(char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)
							)[(int) gm_LocalPlayerSlot * 0x21c];
							((HE_MESSAGE_HEADER*) msg)->f_c.s32 =
								((BUILDING_RECORD*) productionBuilding)->entity_id.s32;
							((HE_MESSAGE_HEADER*) msg)->game_time = *(int*) &gm_ClockTimestampNow;
							((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 =
								*(int*) ((char*) &gm_ClockTimestampNow + 0x4);
							((HE_MESSAGE_HEADER*) msg)->game_time_slice =
								(*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
							((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 =
								(*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
							msg[0x36] = 1;
							*(int*) (msg + 0x58) = ((BUILDING_RECORD*) productionBuilding)->entity_id.s32;
							*(short*) (msg + 0x5c) = room_slots[room_index * 3];
							cm_SendLogAction((int) "room_upgrade");
							cm_RequestMoveCredits(
								-1,
								*(int*) &(
									(char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4
								)[(int) gm_LocalPlayerSlot * 0x21c],
								gm_ActiveTownIndex,
								room_price
							);
							cm_SendCopyEntityData(msg);
							cm_SendTraceEnd((int) "room_upgrade");
						}
						break;
					}
					room_index++;
					slot_cursor += 3;
				} while (room_index < room_count);
			}
		}
		active_upgrade_count = 0;
		r = (char*) he_StartHandlungSearch(2, 0, 0x1f, 3, ((BUILDING_RECORD*) productionBuilding)->entity_id.s32);
		while (r != 0) {
			for (room_index = 0; room_index < room_count; room_index++) {
				((D2_GUI_CONTROL*) (d2_GuiElementTable))[room_slots[room_index * 3 + 1]].value_1f4.bits = 0;
				if ((unsigned short) *(short*) (r + 0xb0) == room_slots[room_index * 3]) {
					float duration;
					int elapsed_minutes;
					room_button_id = room_slots[room_index * 3 + 1];
					((D2_GUI_CONTROL*) (d2_GuiElementTable))[room_button_id].value_05c = 0;
					d2_SetLabelText(
						room_slots[room_index * 3 + 2],
						(char*) (*(int*) ((int) txt_TextTable.txt_TextEntries + 0x5f44))
					);
					duration_minutes = gm_GetElapsedMinutes(r + 0x44, r + 0x52);
					duration = (float) duration_minutes;
					elapsed_minutes = gm_GetElapsedMinutes(r + 0x44, (char*) &gm_ClockTimestampNow);
					((D2_GUI_CONTROL*) (d2_GuiElementTable))[room_button_id].value_1f4.real =
						(float) elapsed_minutes / duration;
					break;
				}
			}
			active_upgrade_count++;
			r = (char*) he_fn_Handlung();
		}
		installed_room_count = 0;
		for (room_index = 0; room_index < room_count; room_index++) {
			if (gm_QueryEntities(*(int*) (productionBuilding + 0x5d), 1, 0, room_slots[room_index * 3]) != 0) {
				((D2_GUI_CONTROL*) (d2_GuiElementTable))[room_slots[room_index * 3 + 1]].value_05c = 0;
				d2_SetLabelText(
					room_slots[room_index * 3 + 2],
					(char*) (*(int*) ((int) txt_TextTable.txt_TextEntries + 0x5f48))
				);
				installed_room_count++;
			}
		}
		d2_SetForm(form_id, 3);
		io_AppendText(
			(char*) (0x17cf),
			productionBuilding,
			(int) (unsigned char) *(base + 0x21) - active_upgrade_count - installed_room_count,
			0x17d4
		);
	} while (main_RunFrameLoop((void*) d2_RunRoomUpgradeDialog, 0x657c7) != 0);
	d2_DestroyForm(form_id);
}

/* --- d2_RunBuildingUpgradeDialog.c --- */

/* Message object handed to cm_SendCopyEntityData: 0xf8 bytes, same field layout the
 * other packet builders in this unit store into. */
typedef struct D2_LOOT_ACTION_MSG {
	int f0;           /* 0x00 */
	unsigned char f4; /* 0x04 */
	char pad5[3];
	int owner_entity_id;    /* 0x08 */
	int building_entity_id; /* 0x0c */
	char pad10[0x18];
	int game_time;                      /* 0x28 */
	int game_time_hour;                 /* 0x2c */
	int game_time_slice_dword;          /* 0x30 */
	unsigned short game_time_tail_word; /* 0x34 */
	unsigned char f36;                  /* 0x36 */
	char pad37[0x21];
	int building_entity_id_copy; /* 0x58 */
	char pad5c[0x9c];
} D2_LOOT_ACTION_MSG; /* SIZE 0xf8 */

/* Entity type record, stride 0x24d. */
typedef struct D2_LOOT_ENTITY_TYPE {
	char pad[0x247];
	unsigned char f247;
	unsigned char f248;
	char pad249[4];
} D2_LOOT_ENTITY_TYPE;

/* One player/house slot, stride 0x21c. */

int gm_GetBuildingTypeCategory(int);

void* gm_GetGuildHall(int);

/* ADDRESS: GOLDTL 0x005c30e0 */
/* ADDRESS: GOLD 0x005b77e0 */
/* ADDRESS: GOLDDETL 0x005a5520 */
/* ADDRESS: GOLDDE 0x005b7690 */
void d2_RunBuildingUpgradeDialog(BUILDING_RECORD* buildingEntry)
{
	int quotedCost;
	D2_LOOT_ACTION_MSG msg;
	LC_GEBAEUDE_BAUPLATZ bp;
	char buf[0x200];
	char text[0x400];
	BUILDING_PROTOTYPE* rec;
	int kind;
	int m;
	int id;
	int guildHallId;

	rec = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[buildingEntry->type.u8];
	id = buildingEntry->entity_id.s32;
	if (rec->level >= rec->level_limit) {
		io_FormatTextBuffer(buf, 0x17d7);
		d2_ShowModalMessageBox((int) buf, 0);
		return;
	}
	kind = gm_GetBuildingTypeCategory(buildingEntry->type.u8);
	if (gm_AllEntitiesControllable == 0) {
		if (kind == 1 || kind == 4 || kind == 8) {
			if (gm_CanBuildBuildingType(buildingEntry->type.u8 + 1, gm_LocalPlayerSlot) != 1) {
				io_FormatTextBuffer(buf, 0x17d6);
				d2_ShowModalMessageBox((int) buf, 0);
				return;
			}
		}
		else {
			if (gm_CanBuildBuildingType(buildingEntry->type.u8 + 1, gm_LocalPlayerSlot) != 1) {
				io_FormatTextBuffer(buf, 0x17d9);
				d2_ShowModalMessageBox((int) buf, 0);
				return;
			}
		}
	}
	lc_GetGebaeudeBauplatz(&bp, (unsigned char*) buildingEntry);
	if (bp.node != 0) {
		lc_GetBauplatzPrefix(buildingEntry->type.u8 + 1, (char*) &msg);
		if (strstr((char*) &msg, bp.node) == 0) {
			io_FormatTextBuffer(buf, 0x17d8, buildingEntry->type.u8 * 14 + 0x49c);
			d2_ShowModalMessageBox((int) buf, 0);
			return;
		}
	}
	else {
		lc_GetBauplatzPrefix(buildingEntry->type.u8 + 1, (char*) &msg);
		if (strcmpi((char*) &msg, bp.name) != 0) {
			io_FormatTextBuffer(buf, 0x17d8, buildingEntry->type.u8 * 14 + 0x49c);
			d2_ShowModalMessageBox((int) buf, 0);
			return;
		}
	}
	quotedCost = (gm_GetTypeProductValue(buildingEntry->type.u8 + 1) * 0.3);
	io_FormatTextBuffer(buf, 0x17d5, quotedCost, buildingEntry, buildingEntry->type.u8 * 14 + 0x49c);
	if (kind != 3 && kind != 5) {
		if (d2_ShowModalMessageBox((int) buf, 0x11) == 0) {
			return;
		}
		if (gm_CheckEntityStock(
				&((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
				quotedCost,
				gm_ActiveTownIndex
			) == 0) {
			return;
		}
		m = (int) gm_SearchTable67(id);
		if (buildingEntry->state_flags.u16 & 0x400) {
			return;
		}
		if (!m) {
			return;
		}
		memset(&msg, 0, sizeof msg);
		msg.f4 = 0x1e;
		msg.owner_entity_id =
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
		msg.building_entity_id = buildingEntry->entity_id.s32;
		msg.f36 = 1;
		msg.game_time = ((pos14_7f4c00*) &gm_ClockTimestampNow)->a;
		msg.game_time_hour = ((pos14_7f4c00*) &gm_ClockTimestampNow)->b;
		msg.game_time_slice_dword = ((pos14_7f4c00*) &gm_ClockTimestampNow)->c;
		msg.game_time_tail_word = ((pos14_7f4c00*) &gm_ClockTimestampNow)->d;
		msg.building_entity_id_copy = msg.building_entity_id;
		cm_SendLogAction((int) "building_upgrade");
		cm_RequestMoveCredits(
			-1,
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id,
			gm_ActiveTownIndex,
			quotedCost
		);
		cm_SendCopyEntityData((char*) &msg);
		cm_SendTraceEnd((int) "building_upgrade");
		io_FormatTextBuffer(text, 0x17da, buildingEntry->type.u8 * 14 + 0x49c);
		d2_ShowModalMessageBox((int) text, 4);
		return;
	}
	if (kind == 3) {
		m = (int) gm_GetGuildHall(1);
		m = (int) gm_QueryEntities(*(int*) (m + 0x5d), 2, 6, 0, 0x115);
		if (d2_ShowModalMessageBox((int) buf, 0x11) == 0) {
			return;
		}
		if (d2_CheckFundsAndNotify((char*) m, *(int*) (m + 0x14), quotedCost, gm_ActiveTownIndex) == 0) {
			return;
		}
		memset(&msg, 0, sizeof msg);
		msg.f4 = 0x1e;
		msg.owner_entity_id =
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
		msg.building_entity_id_copy = buildingEntry->entity_id.s32;
		msg.game_time = ((pos14_7f4c00*) &gm_ClockTimestampNow)->a;
		msg.game_time_hour = ((pos14_7f4c00*) &gm_ClockTimestampNow)->b;
		msg.game_time_slice_dword = ((pos14_7f4c00*) &gm_ClockTimestampNow)->c;
		msg.game_time_tail_word = ((pos14_7f4c00*) &gm_ClockTimestampNow)->d;
		msg.f36 = 1;
		msg.building_entity_id = msg.building_entity_id_copy;
		cm_SendLogAction((int) "building_upgrade");
		cm_RequestMoveCredits(-1, *(int*) (m + 2), gm_ActiveTownIndex, quotedCost);
		cm_SendCopyEntityData((char*) &msg);
		cm_SendTraceEnd((int) "building_upgrade");
		return;
	}
	else {
		m = (int) gm_FindBuildingTreasury((unsigned char*) buildingEntry);
		if (d2_ShowModalMessageBox((int) buf, 0x11) == 0) {
			return;
		}
		if (m == 0) {
			return;
		}
	}
	if (d2_CheckFundsAndNotify((char*) m, *(int*) (m + 0x14), quotedCost, gm_ActiveTownIndex) == 0) {
		return;
	}
	memset(&msg, 0, sizeof msg);
	msg.f4 = 0x1e;
	msg.owner_entity_id =
		((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
	msg.building_entity_id = buildingEntry->entity_id.s32;
	msg.game_time = ((pos14_7f4c00*) &gm_ClockTimestampNow)->a;
	msg.game_time_hour = ((pos14_7f4c00*) &gm_ClockTimestampNow)->b;
	msg.game_time_slice_dword = ((pos14_7f4c00*) &gm_ClockTimestampNow)->c;
	msg.f36 = 1;
	msg.game_time_tail_word = ((pos14_7f4c00*) &gm_ClockTimestampNow)->d;
	msg.building_entity_id_copy = msg.building_entity_id;
	cm_SendLogAction((int) "building_upgrade");
	cm_RequestMoveCredits(-1, *(int*) (m + 2), gm_ActiveTownIndex, quotedCost);
	cm_SendCopyEntityData((char*) &msg);
	cm_SendTraceEnd((int) "building_upgrade");
}

/* --- d2_RunSellGebaeudeDialog.c --- */
/* Dialog message loop for 0x6ac5d8: validates the click id through
   gm_CanBuildBuildingType, shows the dialog, then forwards the 0x39 packet to
   cm_SendCopyEntityData while main_RunFrameLoop keeps the loop alive. */

/* ADDRESS: GOLDTL 0x005c35d0 */
/* ADDRESS: GOLD 0x005b7cd0 */
/* ADDRESS: GOLDDE 0x005b7b80 */
/* ADDRESS: GOLDDETL 0x005a5a10 */
void d2_RunSellGebaeudeDialog(BUILDING_RECORD* e)
{
	int list_text;
	char pkt[0xf8];
	int w;
	int ctl;
	int x;
	int y;
	void* dlg;
	int id;

	id = e->entity_id.s32;
	if (gm_CanBuildBuildingType(e->type.u8, gm_LocalPlayerSlot) != 1) {
		d2_ShowModalMessageBox((int) *(int*) ((int) txt_TextTable.txt_TextEntries + 0x5f7c), 0);
		return;
	}
	dlg = (void*) d2_LoadForm(0, 0, "Panel\\Gebaeude_Verkaufen_pergament");
	d2_CenterDialogWindows((int) dlg);
	x = gm_CalculateGebaeudeValue((char*) e, e->condition_percent.s8);
	w = gm_AmountToUnits(x, gm_ActiveTownIndex);
	d2_SetForm((int) dlg, 2);
	list_text = io_AppendText((char*) (0x17de), e->owner_slot_index.u16, e, gm_ActiveTownIndex);
	ctl = d2_GetWindowListItem((int) dlg, 2, list_text);
	x = ((double) w * 10.0);
	y = ((double) w * 0.5);
	d2_SetElementValue(ctl, y, x, w);
	d2_SetOverlayAnimation(0, 0);
	main_RunFrameLoop(0, 0x677c7);
	do {
		x = (int) gm_SearchTable67(id);
		if ((e->state_flags.u16 & 0x400) != 0 || x == 0) {
			d2_DialogCloseRequested = 1;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == D2_ACTION_CONFIRM) {

			if (gm_CheckEntityStock(
					(((char*) spiel_ActorSlots.gm_EntitySlotTable) + gm_LocalPlayerSlot * 0x21c),
					gm_ConvertUnitsToAmount(d2_GetControlValue(ctl), gm_ActiveTownIndex),
					gm_ActiveTownIndex
				)) {
				pkt[4] = 0x21;
				((HE_MESSAGE_HEADER*) pkt)->f_8.s32 =
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + e->owner_slot_index.u16 * 0x21c);
				pkt[0x36] = 9;
				((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = -1;
				pkt[0x36] = 9;
				*(int*) (pkt + 0x58) = e->entity_id.s32;
				*(int*) (pkt + 0x5c) = gm_ConvertUnitsToAmount(d2_GetControlValue(ctl), gm_ActiveTownIndex);
				*(int*) (pkt + 0x60) =
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c);
				cm_SendCopyEntityData(pkt);
				cm_RequestChangeBits(e->entity_id.s32, 0x5a, 2, 0x200, 0);
			}
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunSellGebaeudeDialog, 0x677c7) != 0);
	d2_DestroyForm((int) dlg);
}

/* --- d2_ShowTechTreeEffects.c --- */

int gm_GetBuildingTechEffect(void*, int, int);
void d2_SetControlText(int, char*);

void d2_SetFormControlsEnabled(int, int);
void d2_SetElementValue(int, ...);

/* ADDRESS: GOLDTL 0x005c3820 */
/* ADDRESS: GOLD 0x005b7f20 */
/* ADDRESS: GOLDDE 0x005b7dd0 */
/* ADDRESS: GOLDDETL 0x005a5c60 */
void d2_ShowTechTreeEffects(BUILDING_RECORD* building)
{
	int table[37] = {1, 2, 0xb, 0xc, 9, 5, 6, 3, 4, 0xa, 0xd, 0xe, 0xf, 0x10, 0x11, 7, 8, 0};
	int elems[37];
	int wins[37];
	char buf[1024];
	int window;
	int elem;
	int label;
	int gauge;
	int found;
	int id;
	int step;
	int height;
	int type;
	int i;
	int count;
	int effect_value_0;
	int effect_value_1;

	id = building->entity_id.s32;
	for (i = 0; i < 0x24; i++) {
		table[i] = i + 1;
	}
	for (i = 0; i < 0x25; i++) {
		elems[i] = -1;
	}
	table[0x24] = 0;
	window = d2_LoadForm(0, 0, "techtree\\auswirkungen");
	d2_CenterDialogWindows(window);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(window, 1);
	io_AppendText((char*) (0x17e0), building);
	d2_SetForm(window, 3);
	elem = d2_GetWindowListItem(window, 3, io_AppendText((char*) (0x17e1)));
	d2_SetForm(window, 2);
	count = 0;
	for (i = 0; table[i] != 0; i++) {
		if (gm_SumBuildingComponentValues(building->type.u8, table[i]) != 0) {
			count++;
		}
	}
	step = (10.0f / count * 24.0f);
	height = (CURRENT_WINDOW_HEIGHT - step * count) / 2 + 0xe;
	count = 0;
	for (i = 0; table[i] != 0; i++) {
		if (gm_SumBuildingComponentValues(building->type.u8, table[i]) != 0) {
			label = d2_AddElementToWindow(0, height + count * step, ACCEPT_ACTION, d2_CurrentWindowId);
			wins[i] = label;
			((D2_GUI_CONTROL*) (d2_GuiElementTable))[label].flags_1d0 = 3;
			((D2_GUI_CONTROL*) (d2_GuiElementTable))[label].font = 0x55;
			io_FormatTextBuffer(buf, (int) "%s:", txt_TextTable.txt_TextEntries[table[i] * 2 + 0xf98]);
			d2_SetControlText(label, buf);
			((D2_GUI_CONTROL*) (d2_GuiElementTable))[label].value_05c = 1;
			if (table[i] == 3) {
				type = 6;
			}
			else if (table[i] == 0x24) {
				type = 4;
			}
			else {
				type = gm_SumBuildingComponentValues(building->type.u8, table[i]);
			}
			gauge = d2_AddWindowValueGauge(0x140, height + count * step, 0x82, 0, type, 0x6f, 0x56, d2_CurrentWindowId);
			elems[i] = gauge;
			d2_SetElementValue(gauge, 0, type, 0, 0);
			count++;
		}
		else {
			wins[i] = -1;
		}
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	for (;;) {
		found = (int) gm_SearchTable67(id);
		if ((building->state_flags.u16 & 0x400) != 0 || found == 0) {
			d2_DialogCloseRequested = 1;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 ||
			(d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == elem)) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			for (i = 0; table[i] != 0; i++) {
				if (wins[i] != -1 && d2_CurrentElementId == wins[i]) {
					io_FormatTextBuffer(buf, (int) "$Z$[%s$]$N%s", table[i] * 2 + 0xf98, table[i] * 2 + 0xf99);
					d2_SetFormControlsEnabled(window, 0);
					d2_ShowModalMessageBox((int) buf, 0x10);
					d2_SetFormControlsEnabled(window, 1);
				}
			}
		}
		for (i = 0; table[i] != 0; i++) {
			if (gm_SumBuildingComponentValues(building->type.u8, table[i]) != 0 && elems[i] != -1) {
				if (table[i] == 3) {
					type = 6;
				}
				else if (table[i] == 0x24) {
					type = 4;
				}
				else {
					type = gm_SumBuildingComponentValues(building->type.u8, table[i]);
				}
				gm_GetBuildingTechEffect(building, table[i], 0);
				effect_value_0 = gm_GetBuildingTechEffect(building, table[i], 0);
				effect_value_1 = gm_GetBuildingTechEffect(building, table[i], 1);
				d2_SetElementValue(elems[i], 0, type, effect_value_1, effect_value_0);
			}
		}
		if (main_RunFrameLoop((void*) d2_ShowTechTreeEffects, 0x677c7) == 0) {
			d2_DestroyForm(window);
			return;
		}
	}
}

/* --- d2_RunFireExtinguishDialog.c --- */
/* ADDRESS: GOLD 0x005b83f0 */
/* ADDRESS: GOLDDE 0x005b82a0 */
/* ADDRESS: GOLDTL 0x005c3cc0 */
/* ADDRESS: GOLDDETL 0x005a6100 */
void d2_RunFireExtinguishDialog(BUILDING_RECORD* e)
{
	int id;
	int win;
	int base;
	int h1;
	int h2;
	int h3;
	int cur;
	int n;
	float p;

	id = e->entity_id.s32;
	win = d2_LoadForm(0, 0, "Panel\\Gebaeude_Brand_loeschen");
	d2_CenterDialogWindows(win);
	d2_SetForm(win, 1);
	io_AppendText((char*) (0x17e4), e);
	d2_SetForm(win, 2);
	base = io_AppendText((char*) (0x17e5), 1, 2, 4);
	h1 = d2_GetWindowListItem(win, 2, base);
	h2 = d2_GetWindowListItem(win, 2, base + 1);
	h3 = d2_GetWindowListItem(win, 2, base + 2);
	d2_SetOverlayAnimation(0, 0);
	main_RunFrameLoop(0, 0x677c7);
	do {
		cur = (int) gm_SearchTable67(id);
		if ((e->state_flags.u16 & 0x0400) || cur == 0) {
			d2_DialogCloseRequested = 1;
		}
		n = 1;
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION) {
			if (d2_CurrentElementId == h1) {
				p = 0.2f;
			}
			else if (d2_CurrentElementId == h2) {
				p = 0.5f;
				n = 2;
			}
			else if (d2_CurrentElementId == h3) {
				p = 0.8f;
				n = 4;
			}
			else {
				goto next;
			}
#if defined(REBREW_GOLD)
			if (d2_CheckActionBlocker(
					((char*) &((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[gm_LocalPlayerSlot]),
					n
				)) {
#else
			if (d2_CheckActionBlocker(
					((char*) &((ENTITY_RECORD_VIEW*) ((char*)
														  spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]),
					n
				)) {
#endif
				gm_ModifyHealth(
					(
						(int*) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))
					)[gm_LocalPlayerSlot * 135],
					-n
				);
				d2_SetFormVisibility(win, 0);
				if ((float) gm_RandomFloat01() < p) {
					HE_ACTION_RECORD* ent;
					ent = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x4f);
					if (ent != 0) {
						do {
							if (ent->f_ac.s32 == e->entity_id.s32) {
								ent->pending_command_id = cm_SendSetHE(-1, (unsigned char*) ent);
								d2_ShowModalMessageBox((int) (int) txt_TextTable.txt_TextEntries[6135], 4);
								break;
							}
							ent = (HE_ACTION_RECORD*) he_fn_Handlung();
						} while (ent != 0);
					}
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_ShowModalMessageBox((int) (int) txt_TextTable.txt_TextEntries[6136], 4);
				}
				d2_SetFormVisibility(win, 1);
			}
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction == n) {
			d2_DialogCloseRequested = n;
		}
	next:
		if (main_RunFrameLoop((void*) d2_RunFireExtinguishDialog, 0x677c7) == 0) {
			break;
		}
	} while (1);
	d2_DestroyForm(win);
}

/* --- d2_RunGebaeudeOptionenDialog.c --- */

/* Entity action dialog for one entity record. Opens the panel, rebuilds its
 * controls while the record or the hovered slot changes, dispatches the
 * dialog message ids, then runs the close/cleanup sequence.
 * ent is the entity record: kind byte at +0, action id at +1, short at
 * +0x25 and +0x27, flags at +0x5a/+0x5b, side byte at +0x5c, byte at
 * +0x65, int at +0x69. */
typedef struct {
	int other;
	int h18;
	int h1c;
	int h20;
	int mode;
	int h28;
	char* rec;
	int h30;
	int h34;
	int h38;
	int h3c;
	int ptr;
	int h44;
	int h48;
	int h4c;
	int hover;
	int h54;
	int h58;
	int h5c;
	int prev;
	int id;
} Vars;

/* Dialog message packet, SIZE 0xf8. */
typedef struct {
	char f0[4];
	char f04;
	char f05[3];
	int f08;
	int f0c;
	char f10[0x18];
	int f28;
	int f2c;
	int f30;
	unsigned short f34;
	char f36;
	char f37[0x21];
	int f58;
	char f5c[0x9c];
} Msg;

extern int tp_d2_SelectedControl;

int gm_GetBuildingTypeCategory(int a);
void d2_CenterDialogWindows(int a);

int gm_GetEntityMood(char* ent);

void io_FormatTextBuffer(char* out, int id, ...);

void d2_SetElementEnabled(int a, int b);

void d2_DestroyForm(int a);
int d2_GetControlValue(int a);
void cm_BeginPacketFieldDelta(char* ent, int id);

void cm_SendCopyEntityData(void* msg);
void cm_SendSetGebBesitzer(int a, int b, int c);
void gm_BuyBuilding(int a, int b, int c, int d, int e);

void d2_RunTechTreeDialog(char* a0, int a1);
void d2_ShowSellGebaeudeDialog(BUILDING_RECORD* e);
void d2_RunBuildingUpgradeDialog(BUILDING_RECORD* buildingEntry);

void d2_RunFireExtinguishDialog(BUILDING_RECORD* e);

/* ADDRESS: GOLDTL 0x005c3f10 */
/* ADDRESS: GOLD 0x005b8640 */
/* ADDRESS: GOLDDETL 0x005a6350 */
/* ADDRESS: GOLDDE 0x005b84f0 */
void d2_RunGebaeudeOptionenDialog(BUILDING_RECORD* ent)
{
	int len;
	Vars v;
	Msg st;
	char name[0x80];
	char text1[0x200];
	char text2[0x200];
	char text3[0x400];
	char* s;
	char* d;
	char c;
	int changed;
	int dlg;
	int t;

	v.prev = -1;
	v.h34 = -1;
	v.h3c = -1;
	v.h1c = -1;
	v.h30 = -1;
	v.h54 = -1;
	v.h44 = -1;
	v.h20 = -1;
	v.h4c = -1;
	v.h28 = -1;
	v.h18 = -1;
	v.h38 = -1;
	v.h5c = -1;
	v.h48 = -1;
	v.h58 = -1;
	changed = 1;
	v.rec = (char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(unsigned char) ent->type.c];
	v.other = 0;
	v.hover = 0;
	v.id = ent->entity_id.s32;
	if ((ent->state_flags.u16 & 0x400) != 0) {
		return;
	}
	if (ent->owner_slot_index.u16 == gm_LocalPlayerSlot) {
		if (d2_TutorialAllowsFlag(0x100) == 0) {
			return;
		}
		if (ent->owner_slot_index.u16 == gm_LocalPlayerSlot) {
			d2_DispatchTutorialInput(0x10, (int) ent, 0, 0);
		}
	}
	else {
		if (d2_TutorialAllowsFlag(0x4000) == 0) {
			return;
		}
	}
	v.mode = gm_GetBuildingTypeCategory((unsigned char) ent->type.c);
	dlg = d2_LoadForm(0, 0, "Panel\\gebaeude_optionen_pergament");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	v.ptr = gm_CalculateGebaeudeValue((char*) ent, ent->condition_percent.c);
	gm_CanBuildBuildingType((unsigned char) ent->type.c, gm_LocalPlayerSlot);
	if ((ent->state_flags.u8[0] & 2) != 0 && ent->owner_slot_index.u16 != gm_LocalPlayerSlot) {
		v.other = (int) he_StartHandlungSearch(1, 0, 0x1b);
		while (v.other != 0 && *(int*) (v.other + 0xac) != ent->entity_id.s32) {
			v.other = (int) he_fn_Handlung();
		}
	}
	do {
		s = (char*) gm_SearchTable67(v.id);
		if ((ent->state_flags.u16 & 0x400) != 0 || s == 0) {
			d2_DialogCloseRequested = 1;
		}
		if ((unsigned short) ent->state_flags.u16 != v.prev) {
			changed = 1;
		}
		if (ent->slot_index.u16 == gm_LocalPlayerSlot) {
			s = (char*) he_StartHandlungSearch(1, 0, 0x4f);
			while (s != 0 && ((HE_ACTION_RECORD*) s)->f_ac.s32 != ent->entity_id.s32) {
				s = (char*) he_fn_Handlung();
			}
			if ((int) s != v.hover) {
				changed = 1;
				v.hover = (int) s;
			}
		}
		v.prev = (unsigned short) ent->state_flags.u16;
		if (changed) {
			v.h34 = -1;
			v.h3c = -1;
			v.h1c = -1;
			v.h30 = -1;
			v.h54 = -1;
			v.h44 = -1;
			v.h20 = -1;
			v.h4c = -1;
			v.h28 = -1;
			v.h18 = -1;
			v.h38 = -1;
			v.h48 = -1;
			v.h58 = -1;
			d2_SetForm(dlg, 1);
			len = gm_GetEntityMood((char*) ent);
			s = v.rec;
			if (ent->slot_index.u16 != gm_LocalPlayerSlot && ent->owner_slot_index.u16 != gm_LocalPlayerSlot) {
				t = 9.0f - len * 0.1f + 0.5;
				if (s[0] == 0x21) {
					io_AppendText((char*) 0x17fb, ent->owner_slot_index.u16, (int) ent, t + 0x17b1, t + 0x17bb, v.ptr);
				}
				else {
					io_AppendText((char*) 0x17a0, ent->owner_slot_index.u16, (int) ent, t + 0x17b1, t + 0x17bb, v.ptr);
				}
				if (s[0] == 1) {
					io_AppendText((char*) 0x17a2, (unsigned char) ent->f_65.c);
				}
				if (v.mode != 3 && v.mode != 5 && s[0] != 1) {
					if (v.other != 0) {
						v.h54 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x17aa));
					}
					else if (v.mode != 2 || s[0] == 0x10) {
						v.h20 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x17ad));
					}
					if ((ent->state_flags.u8[1] & 2) != 0) {
						d2_SetElementEnabled(v.h20, 0);
					}
				}
			}
			if (ent->owner_slot_index.u16 == gm_LocalPlayerSlot || ent->slot_index.u16 == gm_LocalPlayerSlot) {
				t = 9.0f - len * 0.1f + 0.5;
				if (s[0] == 0x21) {
					io_AppendText((char*) 0x17f9, (int) ent, t + 0x17b1, t + 0x17bb, v.ptr);
				}
				else {
					io_AppendText((char*) 0x179e, (int) ent, t + 0x17b1, t + 0x17bb, v.ptr);
				}
				if (ent->owner_slot_index.u16 == gm_LocalPlayerSlot) {
					if (s[0] == 0x21) {
						v.h38 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x17fc, ((char*) ent) + 5));
					}
					else {
						v.h38 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x17a1, ((char*) ent) + 5));
					}
					d2_SetBildArgument(v.h38, 0x10);
				}
				if (s[0] == 1) {
					io_AppendText((char*) 0x17a2, (unsigned char) ent->f_65.c);
				}
				if (v.mode != 2) {
					if ((ent->state_flags.u8[0] & 2) == 0) {
						v.h1c = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x17a4));
					}
					else {
						v.h44 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x17a7));
					}
				}
				else {
					v.h48 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x17af));
				}
				v.h3c = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x17a5));
				if ((ent->state_flags.u8[0] & 0x18) == 0 && v.mode != 2 && s[0] != 0x10) {
					v.h30 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x17a6));
				}
				if (s[0] != 3 && s[0] != 0x21) {
					v.h34 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x17ac));
				}
				if ((unsigned char) s[0x21] > 1) {
					v.h28 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x17a8));
				}
				else {
					v.h28 = -1;
				}
				if (v.mode != 2) {
					v.h18 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x17ab));
				}
				if (v.hover != 0) {
					v.h58 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x17b0));
				}
				if (ent->slot_index.u16 == gm_LocalPlayerSlot) {
					d2_SetForm(dlg, 1);
					if (s[0] == 2 && *(int*) ((char*) &(
												  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
											  )[(unsigned int) gm_LocalPlayerSlot]

											  + 0x170) != (int) ent) {
						v.h4c = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x17a9));
					}
				}
			}
			if (gm_AllEntitiesControllable != 0) {
				v.h5c = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x1ba7));
			}
			changed = 0;
		}
		if ((ent->state_flags.u8[0] & 4) != 0) {
			d2_SetElementEnabled(v.h34, 0);
			d2_SetElementEnabled(v.h3c, 0);
			d2_SetElementEnabled(v.h30, 0);
			d2_SetElementEnabled(v.h1c, 0);
		}
		if (v.h18 != -1 && (ent->state_flags.u8[0] & 0x40) != 0) {
			d2_SetElementEnabled(v.h18, 0);
		}
		else if (v.h18 != -1) {
			d2_SetElementEnabled(v.h18, 1);
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 && tp_d2_SelectedControl == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == v.h34) {
				d2_SetFormVisibility(dlg, 0);
				d2_RunTechTreeDialog((char*) ent, 0xfd);
				d2_SetFormVisibility(dlg, 1);
			}
			else if (d2_CurrentElementId == v.h1c && (gm_ClientModeFlags & 0x80) == 0) {
				d2_SetFormVisibility(dlg, 0);
				d2_ShowSellGebaeudeDialog((BUILDING_RECORD*) ent);
				d2_SetFormVisibility(dlg, 1);
				changed = 1;
			}
			else if (d2_CurrentElementId == v.h3c && (gm_ClientModeFlags & 0x80) == 0) {
				d2_SetFormVisibility(dlg, 0);
				d2_ShowRenovationDialog((unsigned char*) ent);
				d2_SetFormVisibility(dlg, 1);
				changed = 1;
			}
			else if (d2_CurrentElementId == v.h20 && (gm_ClientModeFlags & 0x80) == 0) {
				d2_SetFormVisibility(dlg, 0);
				d2_RunSellGebaeudeDialog((BUILDING_RECORD*) ent);
				d2_SetFormVisibility(dlg, 1);
				changed = 1;
			}
			else if (d2_CurrentElementId == v.h44 && (gm_ClientModeFlags & 0x80) == 0) {
				d2_SetFormVisibility(dlg, 0);
				d2_ShowGebaeudeSaleDialog((char*) ent);
				d2_SetFormVisibility(dlg, 1);
				changed = 1;
			}
			else if (d2_CurrentElementId == v.h28 && (gm_ClientModeFlags & 0x80) == 0) {
				d2_SetFormVisibility(dlg, 0);
				d2_RunRoomUpgradeDialog((unsigned char*) ent);
				d2_SetFormVisibility(dlg, 1);
				changed = 1;
			}
			else if (d2_CurrentElementId == v.h4c) {
				d2_SetFormVisibility(dlg, 0);
				cm_RequestSetWohnsitz(
					*(int*) ((char*) &(
								 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							 )[(unsigned int) gm_LocalPlayerSlot] +
							 4),
					ent->entity_id.s32
				);
				d2_SetFormVisibility(dlg, 1);
				changed = 1;
			}
			else if (d2_CurrentElementId == v.h18 && (gm_ClientModeFlags & 0x80) == 0) {
				d2_SetFormVisibility(dlg, 0);
				d2_RunBuildingUpgradeDialog((BUILDING_RECORD*) ent);
				d2_SetFormVisibility(dlg, 1);
				changed = 1;
			}
			else if (d2_CurrentElementId == v.h30 && (gm_ClientModeFlags & 0x80) == 0) {
				io_FormatTextBuffer(text1, 0x17c7, (int) ent);
				d2_SetFormVisibility(dlg, 0);
				if (d2_ShowModalMessageBox((int) text1, 1) != 0) {
					memset(&st, 0, sizeof(st));
					st.f08 = *(int*) ((char*) &(
										  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
									  )[(unsigned int) gm_LocalPlayerSlot] +
									  4);
					st.f28 = *(int*) &gm_ClockTimestampNow;
					st.f04 = 0x20;
					st.f36 = 1;
					st.f0c = ent->entity_id.s32;
					st.f2c = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
					st.f30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
					st.f58 = ent->entity_id.s32;
					st.f34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
					cm_SendCopyEntityData(&st);
					d2_DialogCloseRequested = 1;
				}
				d2_SetFormVisibility(dlg, 1);
				changed = 1;
			}
			else if (d2_CurrentElementId == v.h54 && (gm_ClientModeFlags & 0x80) == 0) {
				if (gm_CanBuildBuildingType((unsigned char) ent->type.c, gm_LocalPlayerSlot) != 1) {
					d2_ShowModalMessageBox((int) txt_TextTable.txt_TextEntries[6109], 0);
				}
				else {
					d2_SetFormVisibility(dlg, 0);
					if (gm_AccumulateTyped2((char*) &(
							(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[(unsigned int) gm_LocalPlayerSlot]) > *(int*) (v.other + 0xb0)) {
						io_FormatTextBuffer(
							text2,
							0x17db,
							ent->owner_slot_index.u16,
							(int) ent,
							*(int*) (v.other + 0xb0)
						);
						if (d2_ShowModalMessageBox((int) text2, 1) != 0) {
							gm_BuyBuilding(
								ent->entity_id.s32,
								*(int*) ((char*) &(
											 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
										 )[(unsigned int) gm_LocalPlayerSlot]

										 + 4),
								*(int*) (v.other + 0xb0),
								v.other,
								0
							);
						}
					}
					d2_SetFormVisibility(dlg, 1);
					changed = 1;
				}
			}
			else if (d2_CurrentElementId == -1) {
				d2_SetFormVisibility(dlg, 0);
				d2_ShowTechTreeEffects((BUILDING_RECORD*) ent);
				d2_SetFormVisibility(dlg, 1);
				changed = 1;
			}
			else if (d2_CurrentElementId == v.h5c) {
				cm_SendSetGebBesitzer(
					ent->entity_id.s32,
					*(int*) ((char*) &(
								 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							 )[(unsigned int) gm_LocalPlayerSlot] +
							 4),
					*(int*) ((char*) &(
								 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							 )[(unsigned int) gm_LocalPlayerSlot] +
							 4)
				);
				changed = 1;
			}
			else if (d2_CurrentElementId == v.h48) {
				len = ent->f_69.s32 + ent->f_65.s32;
				len = ((double) len * 0.5);
				d2_SetFormVisibility(dlg, 0);
				io_FormatTextBuffer(text3, 0x17e3, (int) ent, (int) ent, len);
				if (d2_ShowModalMessageBox((int) text3, 1) != 0) {
					cm_RequestMoveCredits(
						*(int*) ((char*) &(
									 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								 )[(unsigned int) ent->slot_index.u16]

								 + 4),
						-1,
						gm_ActiveTownIndex,
						len
					);
					cm_SendSetGebBesitzer(ent->entity_id.s32, *(int*) (gm_CityEntity + 4), *(int*) (gm_CityEntity + 4));
					cm_BeginPacketFieldDelta((char*) ent, ent->entity_id.s32);
					cm_AppendCommandSyncField(4, 1, (int) ent - (int) cm_AttrDeltaBase + 0x65, &len);
					cm_RequestChangeAttribute();
					d2_DialogCloseRequested = 1;
				}
				d2_SetFormVisibility(dlg, 1);
				changed = 1;
			}
			else if (d2_CurrentElementId == v.h58) {
				d2_SetFormVisibility(dlg, 0);
				d2_RunFireExtinguishDialog((BUILDING_RECORD*) ent);
				d2_SetFormVisibility(dlg, 1);
				changed = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunGebaeudeOptionenDialog, 0x657c7) != 0);

	if (v.h38 != -1) {
		s = (char*) d2_GetControlValue(v.h38);
		d = name;
		do {
			c = *s++;
			*d++ = c;
		} while (c != 0);
		cm_BeginPacketFieldDelta((char*) ent, ent->entity_id.s32);
		cm_AppendCommandSyncField(1, 0x20, 5, name);
		cm_SendSetAttribute();
	}
	d2_DestroyForm(dlg);
	if (ent->owner_slot_index.u16 == gm_LocalPlayerSlot) {
		d2_DispatchTutorialInput(0x10, (int) ent, 1, 0);
	}
}

/* --- d2_ShowGebaeudeOptions.c --- */

void d2_SetElementEnabled(int i, int flag);

/* ADDRESS: GOLDDETL 0x005a6e20 */
/* ADDRESS: GOLDDE 0x005b8fc0 */
void d2_ShowGebaeudeOptions(unsigned char* p)
{
	int h1;
	int h2;
	int last;
	int r;
	int h3;
	int id;
	unsigned char* tbl;
	int h4;
	int redraw;
	int d;
	int k;
	int fl;
	char* t;

	last = -1;
	redraw = 1;
	h1 = -1;
	h2 = -1;
	h3 = -1;
	h4 = -1;
	tbl = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[p[0]];
	id = *(int*) (p + 1);
	d = d2_LoadForm(0, 0, "Panel\\gebaeude_optionen_pergament");
	d2_CenterDialogWindows(d);
	d2_SetOverlayAnimation(0, 0);
	r = gm_CalculateGebaeudeValue(p, (char) p[0x5c]);
	gm_CollectGebaeudeUpgrades(p);
	do {
		t = (char*) gm_SearchTable67(id);
		if ((*(unsigned short*) (p + 0x5a) & 0x400) != 0 || t == 0) {
			d2_DialogCloseRequested = 1;
		}
		fl = *(unsigned short*) (p + 0x5a);
		if (fl != last) {
			redraw = 1;
		}
		last = fl;
		if (redraw != 0) {
			d2_SetForm(d, 1);
			k = (9 - gm_GetEntityMood(p) / 10 + 0.5);
			if (*(unsigned short*) (p + 0x27) != gm_LocalPlayerSlot &&
				*(unsigned short*) (p + 0x25) != gm_LocalPlayerSlot) {
				io_AppendText((char*) (0x17a0), *(unsigned short*) (p + 0x25), p, k + 0x17b1, k + 0x17bb, r);
				if (*tbl == 1) {
					io_AppendText((char*) (0x17a2), p[0x65]);
				}
			}
			io_AppendText((char*) (0x179e), p, k + 0x17b1, k + 0x17bb, r);
			if (*tbl == 1) {
				io_AppendText((char*) (0x17a2), p[0x65]);
			}
			h2 = d2_GetWindowListItem(d, 1, io_AppendText((char*) (0x17a5)));
			if (*tbl != 3) {
				h1 = d2_GetWindowListItem(d, 1, io_AppendText((char*) (0x17ac)));
			}
			if (tbl[0x21] > 1) {
				h3 = d2_GetWindowListItem(d, 1, io_AppendText((char*) (0x17a8)));
			}
			h4 = d2_GetWindowListItem(d, 1, io_AppendText((char*) (0x17ab)));
			redraw = 0;
		}
		if ((p[0x5a] & 4) != 0) {
			if (h1 != -1) {
				d2_SetElementEnabled(h1, 0);
			}
			if (h2 != -1) {
				d2_SetElementEnabled(h2, 0);
			}
		}
		if (h4 != -1) {
			if ((p[0x5a] & 0x40) != 0) {
				d2_SetElementEnabled(h4, 0);
			}
			else {
				d2_SetElementEnabled(h4, 1);
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == h1) {
				d2_SetFormVisibility(d, 0);
				d2_RunTechTreeDialog((char*) p, 0xfd);
				d2_SetFormVisibility(d, 1);
			}
			else if (d2_CurrentElementId == h2) {
				d2_SetFormVisibility(d, 0);
				d2_ShowRenovationDialog(p);
				d2_SetFormVisibility(d, 1);
				redraw = 1;
			}
			else if (d2_CurrentElementId == h3) {
				d2_SetFormVisibility(d, 0);
				d2_RunRoomUpgradeDialog(p);
				d2_SetFormVisibility(d, 1);
				redraw = 1;
			}
			else if (d2_CurrentElementId == h4) {
				d2_SetFormVisibility(d, 0);
				d2_RunBuildingUpgradeDialog((BUILDING_RECORD*) p);
				d2_SetFormVisibility(d, 1);
				redraw = 1;
			}
		}
	} while (main_RunFrameLoop(d2_ShowGebaeudeOptions, 0x677c7) != 0);
	d2_DestroyForm(d);
	d2_HudTreasuryCitySlot = 0;
}

/* --- d2_PopulateDealSummaryList.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#pragma intrinsic(memset)

typedef struct {
	int w;
	char* p;
} D2_DEAL_SUMMARY_BTN;
/* SIZE 0x8 */

int gm_BuildDealSummary(int, char*);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);

void d2_PopulateDealSummaryList(int win, int sub, int idx, int unused)
{
	char buf[0x220];
	int k;
	char* r;

	d2_SetForm(win, sub);
	memset(
		((D2_DEAL_SUMMARY_BTN*) inventory_Context.d2_DealSummaryButtons),
		0,
		sizeof(inventory_Context.d2_DealSummaryButtons)
	);
	gm_BuildDealSummary(idx, buf);
	io_AppendText(
		(char*) (0x1efa),
		((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].value_194
	);
	k = 0;
	while (*(int*) (buf + 0x35 + k * 0x1e) != 0 && k < 256) {
		r = buf + 0x35 + k * 0x1e;
		((D2_DEAL_SUMMARY_BTN*) inventory_Context.d2_DealSummaryButtons)[k].w =
			d2_GetWindowListItem(win, sub, io_AppendText((char*) (0x1efb), 2, *(int*) (r + 8), *(int*) (r + 0xc)));
		((D2_DEAL_SUMMARY_BTN*) inventory_Context.d2_DealSummaryButtons)[k].p = *(char**) (r + 4);
		d2_SetElementValue(
			((D2_DEAL_SUMMARY_BTN*) inventory_Context.d2_DealSummaryButtons)[k].w,
			*(int*) (((D2_DEAL_SUMMARY_BTN*) inventory_Context.d2_DealSummaryButtons)[k].p + 8)
		);
		k++;
	}
}

/* --- d2_ShowApPanel.c --- */

/* SIZE 0x8 */
void d2_CenterDialogWindows(int obj);

int d2_GetControlValue(int key);
int main_RunFrameLoop(void* handler_fn, int flags);
void d2_DestroyForm(int obj);

/* ADDRESS: GOLDTL 0x005c4dc0 */
void d2_ShowApPanel(void)
{
	int dlg;
	int i;
	int v;

	dlg = d2_LoadForm(0, 0, "Panel\\Panel_AP");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1ef9));
	d2_PopulateDealSummaryList(dlg, 0, gm_LocalPlayerSlot, 0);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == 2) {
			v = d2_CurrentElementId;
			for (i = 0; i < 0x100; i++) {
				if (((D2_DEAL_SUMMARY_BTN*) inventory_Context.d2_DealSummaryButtons)[i].p != 0 &&
					((D2_DEAL_SUMMARY_BTN*) inventory_Context.d2_DealSummaryButtons)[i].w == v) {
					*(int*) ((int) ((D2_DEAL_SUMMARY_BTN*) inventory_Context.d2_DealSummaryButtons)[i].p + 8) =
						d2_GetControlValue(((D2_DEAL_SUMMARY_BTN*) inventory_Context.d2_DealSummaryButtons)[i].w);
					d2_SetForm(dlg, 0);
					io_AppendText(str_dollar_C);
					d2_PopulateDealSummaryList(dlg, 0, gm_LocalPlayerSlot, 0);
					break;
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowApPanel, 0x657c7) != 0);
	d2_DestroyForm(dlg);
}
#endif

/* --- gm_CollectPaymentOrLiquidate.c --- */

typedef struct LiqRec {
	char type;
	char rest[0x40];
} LiqRec;

extern char* lpObjektePROT;

BUILDING_RECORD* gm_FindNextFilteredEntity(void);

int gm_GetMsgField(void*, void*);

/* ADDRESS: GOLDTL 0x005c4ec0 */
/* ADDRESS: GOLD 0x005b9430 */
/* ADDRESS: GOLDDETL 0x005a7140 */
/* ADDRESS: GOLDDE 0x005b92e0 */
int gm_CollectPaymentOrLiquidate(int receiverId, char* ownerEntity, int requestedAmount, char* outLog)
{
	char buf[0x100];
	BUILDING_RECORD* ent;
	OBJECT_INSTANCE* obj;
	OBJECT_INSTANCE* sub;
	OBJECT_PROTOTYPE* prot;
	int cat;
	int amount;
	int remaining;
	int written;
	int total;
	int found;
	int div;
	int got;

	div = 0;
	found = 0;
	written = 0;
	total = 0;
	got = gm_AccumulateTyped2(ownerEntity);
	remaining = requestedAmount;
	amount = got < remaining ? got : remaining;
	if (amount > 0) {
		cm_RequestMoveCredits(receiverId, *(int*) (ownerEntity + 4), gm_ActiveTownIndex, amount);
		remaining -= amount;
		written = amount;
	}
	while (remaining > 0) {
		if (found) {
			break;
		}
		ent = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 4, *(unsigned short*) ownerEntity);
		found = 1;
		while (ent != 0) {
			if (remaining <= 0) {
				break;
			}
			cat = gm_GetBuildingTypeCategory(ent->type.u8);
			if (cat == 1 || cat == 2 || cat == 8) {
				obj = (OBJECT_INSTANCE*) gm_QueryEntities(ent->object_list_head.s32, 2, 6, 0, 0x2a);
				if (obj == 0) {
					obj = (OBJECT_INSTANCE*) gm_QueryEntities(ent->object_list_head.s32, 2, 6, 0, 0x116);
				}
				if (obj != 0) {
					sub = (OBJECT_INSTANCE*) gm_QueryEntities(obj->children, 1, 5);
					while (sub != 0 && remaining > 0) {
						prot = &((OBJECT_PROTOTYPE*) lpObjektePROT)[sub->type.u16];
						if (prot->kind != 0x17 && prot->kind != 0x25) {
							div = (gm_GetSeasonPrice(sub->type.u16, gm_ActiveTownIndex) * 0.5);
							if (div != 0) {
								amount = remaining / div;
								if (amount <= 1) {
									amount = 1;
								}
								if (amount >= gm_GetMsgField(obj, sub)) {
									amount = gm_GetMsgField(obj, sub);
								}
								cm_SendSellObjekt(-1, obj->entity_id.s32, sub->type.u16, amount, gm_ActiveTownIndex, 0);
								remaining -= amount * div;
								total += amount * div;
								written += amount * div;
								if (amount * div != 0) {
									found = 0;
								}
							}
						}
						sub = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
					}
				}
			}
			ent = gm_FindNextFilteredEntity();
		}
		if (remaining <= 0) {
			break;
		}
	}
	found = 0;
	while (remaining > 0) {
		if (found) {
			break;
		}
		ent = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 4, *(unsigned short*) ownerEntity);
		found = 1;
		while (ent != 0) {
			if (remaining <= 0) {
				break;
			}
			cat = gm_GetBuildingTypeCategory(ent->type.u8);
			if (cat == 1 || cat == 2 || cat == 8) {
				obj = (OBJECT_INSTANCE*) gm_QueryEntities(ent->object_list_head.s32, 2, 6, 0, 0x2a);
				if (obj != 0) {
					sub = (OBJECT_INSTANCE*) gm_QueryEntities(obj->children, 1, 5);
					while (sub != 0 && remaining > 0) {
						prot = &((OBJECT_PROTOTYPE*) lpObjektePROT)[sub->type.u16];
						if (prot->kind == 0x17 || prot->kind == 0x25) {
							div = (gm_GetSeasonPrice(sub->type.u16, gm_ActiveTownIndex) * 0.5);
							if (div != 0) {
								amount = remaining / div;
								if (amount <= 1) {
									amount = 1;
								}
								if (amount >= gm_GetMsgField(obj, sub)) {
									amount = gm_GetMsgField(obj, sub);
								}
								cm_SendSellObjekt(-1, obj->entity_id.s32, sub->type.u16, amount, gm_ActiveTownIndex, 0);
								remaining -= amount * div;
								written += amount * div;
								total += amount * div;
								if (amount * div != 0) {
									found = 0;
								}
							}
						}
						sub = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
					}
				}
			}
			ent = gm_FindNextFilteredEntity();
		}
		if (remaining <= 0) {
			break;
		}
	}
	if (total != 0) {
		cm_RequestMoveCredits(receiverId, -1, gm_ActiveTownIndex, total);
		io_FormatTextBuffer(buf, 0x18eb, total);
		strcat(outLog, buf);
		return written;
	}
	if (remaining > 0) {
		cm_RequestTransferCurrencyNoKill(receiverId, *(int*) (ownerEntity + 4), gm_ActiveTownIndex, remaining);
	}
	return written;
}

/* --- ob_HandleBepflanzung.c --- */

int d2_AddElementToWindow(D2_COORD a, D2_COORD b, int c, int d);
void d2_AddToRadioGroup(int a, int b);
int d2_CreateRadioGroup(int a, ...);
int d3_PickFloorPoint(char* a, int b, int c, float d, float* out);
#if defined(REBREW_GOLD)
void d3_TransposeMatrix4x4(int* src, int* dst);
#else
/* The stock archive exports the public entry. The native dispatch body is c_D3DXMatrixTranspose. */
float* __stdcall D3DXMatrixTranspose(float* out, const float* in);
#endif

int plt_CheckZoneAvailability(int a, int b, int c, unsigned int d);

int cm_SendChainRecordLookup(
	int entity_id,
	char grid_x,
	char grid_y,
	int plant_type_id,
	char lookup_mode,
	int action_serial
);
int cm_GetCommandStatus(int a);
int cm_GetCommandResult(int a);

int init_SetPflanzenMap(int a, int b);
void d3_AnimateObjectTransform(int a, float* p, int b, int c, int d);
void d2_SelectRadioGroup(int a, int b);
int plt_FindPlantInfo(int a);

int d3_LoadObjectFile(char* path, void* stream, char* parent);
void d3_ChangeObjectTreeTransparency(int a, int p);

void d2_ClearRadioGroup(int a);
/* Pickable bit of the preview, cleared while its attachments are coloured. */
#ifdef REBREW_GOLD
void d3_UpdateObjectLighting(int object);
#endif

#if defined(REBREW_GOLD)
int d3_PickProjectedFloorPoint(char* a, int b, int c, float d, float* out);
#define d3_PickFloorPoint d3_PickProjectedFloorPoint
#endif

/* ADDRESS: GOLDTL 0x005c5310 */
/* ADDRESS: GOLD 0x005b9880 */
/* ADDRESS: GOLDDE 0x005b9730 */
/* ADDRESS: GOLDDETL 0x005a7590 */
void ob_HandleBepflanzung(char* building)
{
	int can_plant_here;

	int preview_object;
	int plant_count_or_control_id;
	int tmp;
	unsigned int texture_index_or_floor_pick;
	unsigned int plant_lookup_command_id;
	int selected_plant_index;
	int plant_radio_group_id;
	int plant_type_count;
	unsigned short* selected_plant_info;
	int texture_name_address_or_planting_fee;

	int previous_plant_index;
	unsigned int plant_grid_x;
	int radio_group_word_index;
	unsigned int plantable_texture_index;
	int plant_grid_y;
	int plant_bar_form_id;
	unsigned int plant_value_in_credits;
	unsigned short* query_item_or_plant_info;
	unsigned int building_plant_zone_table;
	int control_id;

	unsigned int plant_type_ids[8];
	int plant_control_ids[8];
	float world[4];
	float pick[4];
	float matrix[16];
	float place[4];
	unsigned char color[4];

	char preview_object_path[256];
	char load_error_message[256];

	preview_object = 0;
	pick[0] = 0.0f;
	pick[1] = 0.0f;
	pick[2] = 0.0f;
	*(int*) &pick[3] = 0;
	plant_grid_x = 0;
	plant_grid_y = 0;
	can_plant_here = 1;
	plantable_texture_index = 0;
	building_plant_zone_table = *(unsigned int*) (building + 0x71);
	previous_plant_index = -1;
	plant_radio_group_id = -1;
	selected_plant_index = 0;
	selected_plant_info = 0;
	plant_count_or_control_id = 0;
	if (!d3_CurrentFloor) {
		return;
	}
	texture_index_or_floor_pick = 0;
	do {
		if (strstr(
				(char*) (d3_CurrentFloor + FLOOR_TEXTURE_NAMES + (int) texture_index_or_floor_pick * 0x40),
				"PFLANZBAR"
			)) {
			plantable_texture_index = texture_index_or_floor_pick;
		}
		texture_index_or_floor_pick += 1;
	} while ((int) texture_index_or_floor_pick < 8);
	query_item_or_plant_info = gm_QueryEntities(*(unsigned int*) (building + 0x5d), 1, 0, 0xff);
	if (!query_item_or_plant_info) {
		return;
	}
	query_item_or_plant_info = gm_QueryEntities(*(unsigned int*) ((char*) query_item_or_plant_info + 0x14), 1, 4, 0x17);
	if (query_item_or_plant_info) {
		do {
			plant_type_ids[plant_count_or_control_id] = *query_item_or_plant_info;
			plant_count_or_control_id += 1;
			query_item_or_plant_info = (unsigned short*) gm_NextEntityQueryMatch();
		} while (query_item_or_plant_info);
	}
	plant_bar_form_id = d2_LoadForm((D2_COORD) (d2_ViewportWidth - 0x5f), 0x10a, "Misc\\PlantBar");
	if (plant_bar_form_id == -1) {
		return;
	}
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 0);
	}
	d2_SetForm(plant_bar_form_id, 1);
	tmp = 0;
	if (plant_count_or_control_id > 0) {
		do {
			control_id = d2_AddElementToWindow(0x1a, tmp * 0x32, plant_type_ids[tmp] + 0xdf, d2_CurrentWindowId);
			plant_control_ids[tmp] = control_id;
			if (plant_radio_group_id == -1) {
				plant_radio_group_id = d2_CreateRadioGroup(1, control_id);
				*(unsigned int*) (&((D2_GUI_CONTROL*) (d2_GuiElementTable))[control_id].value_038) = 1;
				*(unsigned int*) (&((D2_GUI_CONTROL*) (d2_GuiElementTable))[control_id].value_03c) = 1;
			}
			else {
				d2_AddToRadioGroup(plant_radio_group_id, control_id);
			}
			tmp += 1;
		} while (tmp < plant_count_or_control_id);
	}
	radio_group_word_index = plant_radio_group_id * 0x23;
	for (;;) {
		texture_index_or_floor_pick = d3_PickFloorPoint(
			(char*) d3_CurrentFloor,
			io_MouseTable.io_ActiveCursorX,
			(*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)),
			30.0f,
			pick
		);
		if (texture_index_or_floor_pick != 0xffffffff && preview_object) {
			plant_grid_x = texture_index_or_floor_pick & 0xffff;
			plant_grid_y = (int) texture_index_or_floor_pick >> 0x10;
#if defined(REBREW_GOLD)
			d3_TransposeMatrix4x4((int*) (d3_ActiveCamera + 0x18c), (int*) matrix);
#else
			D3DXMatrixTranspose(matrix, (float*) (d3_ActiveCamera + 0x18c));
#endif
			world[0] = matrix[0] * pick[0] + (matrix[4] * pick[1] + matrix[8] * pick[2]);
			world[1] = matrix[9] * pick[2] + matrix[5] * pick[1] + matrix[1] * pick[0];
			world[2] = matrix[10] * pick[2] + matrix[6] * pick[1] + matrix[2] * pick[0];
			world[0] += *(float*) (d3_ActiveCamera + 0x4c);
			world[1] += *(float*) (d3_ActiveCamera + 0x50);
			world[2] += *(float*) (d3_ActiveCamera + 0x54);
			d3_SetObjectPosition(preview_object, world);
			if (*(unsigned char*) (*(int*) d3_CurrentFloor * plant_grid_y + *(int*) (d3_CurrentFloor + 0x14) +
								   plant_grid_x) == plantable_texture_index &&
				plt_CheckZoneAvailability(
					building_plant_zone_table,
					plant_grid_x,
					plant_grid_y,
					(unsigned char) ((char*) selected_plant_info)[0x42]
				) != 0) {
				can_plant_here = 1;
			}
			else {
				can_plant_here = 0;
			}
#ifdef REBREW_GOLD
			d3_UpdateObjectLighting(preview_object);
#endif
		}
		if (can_plant_here) {
			d3_SetSubtreeColor((char*) preview_object, 0, 0, 0);
		}
		else {
			d3_SetSubtreeColor((char*) preview_object, 0xc0, 0x40, 0x40);
		}
		query_item_or_plant_info = selected_plant_info;
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc)) && texture_index_or_floor_pick != 0xffffffff &&
			can_plant_here) {
			plant_lookup_command_id = cm_SendChainRecordLookup(
				*(unsigned int*) (building + 1),
				plant_grid_x,
				plant_grid_y,
				*selected_plant_info,
				0,
				0xffffffff
			);
			tmp = cm_GetCommandStatus(plant_lookup_command_id);
			while (!tmp) {
				main_RunFrameLoop(0, 0x677c7);
				tmp = cm_GetCommandStatus(plant_lookup_command_id);
			}
			tmp = cm_GetCommandResult(plant_lookup_command_id);
			if (tmp) {
				plant_value_in_credits = (int) eval_ObjektPreis2Credits(*query_item_or_plant_info, 100);
				texture_name_address_or_planting_fee = ((int) plant_value_in_credits * 0.5);
				if (texture_name_address_or_planting_fee <= 0x400) {
					texture_name_address_or_planting_fee = 0x400;
				}
				cm_RequestMoveCredits(
					0xffffffff,
					*(unsigned int*) (gm_LocalPlayerSlot * 0x21c + ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)),
					gm_ActiveTownIndex,
					texture_name_address_or_planting_fee
				);
				init_SetPflanzenMap(tmp, 0);
				tmp = *(int*) ((char*) tmp + 0x14);
				if (tmp) {
					place[0] = world[0];
					place[1] = world[1] - 60.0;
					place[2] = world[2];
					d3_SetObjectPosition(tmp, place);
					d3_AnimateObjectTransform(tmp, world, tmp + 0x84, 0x32, 0x20);
#ifdef REBREW_GOLD
					d3_UpdateObjectLighting(tmp);
#endif
				}
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			d2_DialogCloseRequested = 1;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc))) {
			tmp = 0;
			if (plant_count_or_control_id > 0) {
				do {
					if (d2_CurrentElementId == plant_control_ids[tmp]) {
						selected_plant_index =
							*(int*) (radio_group_word_index * 4 +
									 (char*) ((List8c_102cbc8*) ((char*) d2_FramePool.d2_RadioGroups + 0x8)));
						break;
					}
					tmp += 1;
				} while (tmp < plant_count_or_control_id);
			}
		}
		if (io_LastKeyCode == 'N') {
			selected_plant_index += 1;
			if (selected_plant_index > plant_count_or_control_id - 1) {
				selected_plant_index = 0;
			}
			d2_SelectRadioGroup(plant_radio_group_id, selected_plant_index);
		}
		else if (io_LastKeyCode == 'J') {
			selected_plant_index -= 1;
			if (selected_plant_index < 0) {
				selected_plant_index = plant_count_or_control_id - 1;
			}
			d2_SelectRadioGroup(plant_radio_group_id, selected_plant_index);
		}
		selected_plant_index = *(int*) (radio_group_word_index * 4 +
										(char*) ((List8c_102cbc8*) ((char*) d2_FramePool.d2_RadioGroups + 0x8)));
		if (selected_plant_index != previous_plant_index) {
			query_item_or_plant_info = (unsigned short*) plt_FindPlantInfo(plant_type_ids[selected_plant_index]);
			selected_plant_info = query_item_or_plant_info;
			if (preview_object) {
				d3_DestroyObject((D3_OBJECT*) preview_object);
			}
			sprintf(preview_object_path, "%svegetation/*pfl_%s_04.ogr", d3_GroupsPath, &query_item_or_plant_info[1]);
			preview_object = d3_LoadObjectFile(preview_object_path, 0, 0);
			if (!preview_object) {
				sprintf(
					load_error_message,
					"ob_HandleBepflanzung(): Could not load 3D-Objekt-roup '%s'...",
					preview_object_path
				);
				ReportMessage(load_error_message);
				d2_DialogCloseRequested = 1;
			}
			else {
				memset(color, 0, 4);
				color[2] = 1;
				color[0] = 0xdc;
				PREVIEW_FLAGS = PREVIEW_FLAGS & (0xff & ~PREVIEW_FLAG);
				d3_ChangeObjectTreeTransparency(preview_object, (int) color);
				PREVIEW_FLAGS = PREVIEW_FLAGS | PREVIEW_FLAG;
			}
			previous_plant_index = selected_plant_index;
		}
		if (!main_RunFrameLoop((void*) ob_HandleBepflanzung, 0x677cf)) {
			if (preview_object) {
				d3_DestroyObject((D3_OBJECT*) preview_object);
			}
			d2_ClearRadioGroup(plant_radio_group_id);
			if (d2_InfoPanelFormId != -1) {
				d2_SetFormVisibility(d2_InfoPanelFormId, 1);
			}
			d2_DestroyForm(plant_bar_form_id);
			return;
		}
	}
}

/* --- d2_HandleErnten.c --- */
#pragma intrinsic(memset)

/* SIZE 0xe */

typedef struct {
	int pad0;
	int f4;
	char pad8[0x180];
	char active;
	char pad189[0x93];
} ENTITY_SLOT_VIEW;
/* SIZE 0x21c */

typedef struct {
	char* name;
	int pad;
} OBJEKT_NAME_ENTRY;
/* SIZE 0x8 */

PLANT_RECORD* plt_FindRecordByOwner(int, int);
void d2_SetMouseTooltip(char*);

/* ADDRESS: GOLDDETL 0x005a7c10 */
/* ADDRESS: GOLDDE 0x005b9db0 */
void d2_HandleErnten(char* building, int plant_table)
{
	PLANT_RECORD* entry;
	int i;

	if ((*(int*) &d2_HoveredSceneObject) == 0) {
		return;
	}
	entry = plt_FindRecordByOwner(plant_table, (*(int*) &d2_HoveredSceneObject));
	if (sv_SelectedPersonCount != 0) {
		if (entry == 0) {
			return;
		}
		if ((entry->f_d.c > 1 || gm_AllEntitiesControllable != 0) &&
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc)) != 0) {
			for (i = 0; i < 768; i++) {
				if ((*(char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].selected)) {
					char msg[0xf8];

					memset(msg, 0, sizeof(msg));
					((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
						(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
							   .entity_id);
					msg[4] = 0x28;
					((HE_MESSAGE_HEADER*) msg)->f_10 = 1;
					((HE_MESSAGE_HEADER*) msg)->f_14 = 0;
					msg[0x36] = 1;
					((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (building + 1);
					*(pos14_7f4c00*) (msg + 0x28) = *(pos14_7f4c00*) &gm_ClockTimestampNow;
					*(int*) (msg + 0x64) = entry->f_0;
					*(int*) (msg + 0x5c) =
						(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id);
					*(int*) (msg + 0x58) = *(int*) (building + 1);
					cm_SendCopyEntityData(msg);
					d3snd_PlayWorkerOrderVoice();
				}
			}
			return;
		}
	}
	if (entry == 0) {
		return;
	}
	if (entry->f_d.c > 1) {
		char text[0xf8];

		sprintf(
			text,
			txt_TextTable.txt_TextEntries[143],
			((OBJEKT_NAME_ENTRY*) &txt_TextTable.txt_TextEntries[TXT_OBJEKT_NAMES])[entry->f_a.u16].name
		);
		d2_SetMouseTooltip(text);
	}
	else {
		d2_SetMouseTooltip(txt_TextTable.txt_TextEntries[142]);
	}
}

/* --- d2_quick_slots_gelage.c --- */
#pragma intrinsic(memset)

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37[0x21];
	int x58;
	char pad5c[0x9c];
} GelagePkt;

typedef struct {
	int x0;
	int x4;
	char pad8[0x214];
} GelagePlayer;

#ifdef REBREW_GOLD
typedef struct D2_WIN {
	char pad00[0x3a0];
	char pad3a8[0x3c4 - 0x3a0];
} D2_WIN;
#endif

typedef struct {
	int id;
	int v;
} Pair;

/* ADDRESS: GOLD 0x005ba080 */
/* ADDRESS: GOLDTL 0x005c5b10 */
/* ADDRESS: GOLDDETL 0x005a7d90 */
/* ADDRESS: GOLDDE 0x005b9f30 */
void d2_RunGelageDialog(char* a)
{
/* GOLD's window record is 8 bytes shorter ahead of the four margins, and
 * its accept button reports action 0 instead of 2. */
#ifdef REBREW_GOLD
	typedef struct {
		char pad00[0x398];
		char pad3a8[0x3c4 - 0x398];
	} GELAGE_WIN;
#else
	typedef D2_WIN GELAGE_WIN;
#endif
	int btn2;
	GelagePkt pkt;
	int dlg;
	int s;
	int sl;
	int v;

	dlg = d2_LoadForm(0, 0, "special\\gelage");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	*(int*) &((GELAGE_WIN*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].pad3a8[0] = 0xe;
	*(int*) &((GELAGE_WIN*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].pad3a8[4] = 0xe;
	*(int*) &((GELAGE_WIN*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].pad3a8[8] = 0xe;
	*(int*) &((GELAGE_WIN*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].pad3a8[12] = 0xe;
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x19a9));
	d2_SetForm(dlg, 2);
	s = io_AppendText((char*) (0x19aa), gm_ActiveTownIndex);
	sl = d2_GetWindowListItem(dlg, 2, s);
	btn2 = d2_GetWindowListItem(dlg, 2, s + 1);
	v = gm_AmountToUnits(
			gm_AccumulateTyped2(&((GelagePlayer*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]),
			gm_ActiveTownIndex
		) > 1000
			? 1000
			: gm_AmountToUnits(
				  gm_AccumulateTyped2(
					  &((GelagePlayer*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
				  ),
				  gm_ActiveTownIndex
			  );
	d2_SetElementValue(sl, 0x64, v, 0x64);
	if (main_RunFrameLoop((void*) d2_RunGelageDialog, 0x677c7) != 0) {
		do {
			if (d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION) {
				if (btn2 != -1 && d2_CurrentElementId == btn2) {
					v = gm_ConvertUnitsToAmount(d2_GetControlValue(sl), gm_ActiveTownIndex);
					memset(&pkt, 0, sizeof(pkt));
					pkt.type = 0x38;
					pkt.x8 = ((GelagePlayer*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].x4;
					pkt.xc = *(int*) (a + 1);
					pkt.name = *(pos14_7f4c00*) &gm_ClockTimestampNow;
					pkt.x36 = 1;
					pkt.x58 = v;
					cm_SendLogAction((int) "party");
					cm_RequestMoveCredits(
						-1,
						((GelagePlayer*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].x4,
						gm_ActiveTownIndex,
						v
					);
					cm_SendCopyEntityData(&pkt);
					cm_SendTraceEnd((int) "party");
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d2_RunGelageDialog, 0x677c7) != 0);
	}
	d3_EndCameraAndUiMode();
	d2_DestroyForm(dlg);
}

#ifndef REBREW_GOLD /* d2_OpenEntityQuickSlots.c has the Gold version */
/* ADDRESS: GOLDTL 0x005c5da0 */
/* ADDRESS: GOLDDETL 0x005a8020 */
void d2_OpenEntityQuickSlots(int layer, int x, int y, unsigned short who, int text)
{
	int i;

	if (d2_InventoryPanelWindowId == -1) {
		for (i = 0; i < 6; i++) {
			((Pair*) d2_InventoryItemButtons)[i].id = -1;
			((Pair*) d2_InventoryItemButtons)[i].v = 0;
		}
		d2_InventoryPanelEntity = ((char*) spiel_ActorSlots.gm_EntitySlotTable) + who * 540;
		d2_InventoryPanelWindowId = d2_CreateChildWindow(x, y, 0xcd, 0xc4, 0x10, layer);
		d2_AddElementToWindow(0, 0, 0x587, d2_InventoryPanelWindowId);
		d2_CreateChildWindow(0, 0x2c, *(int*) ((char*) d2_CurrentWindow + 0xc), 0x1e, 0x110, d2_CurrentWindowId);
		((int*) ((char*) d2_FramePool.d2_Windows + 0x28c))[d2_CurrentWindowId * 243] = 0x54;
		io_AppendText((char*) (text));
	}
}
#endif

/* --- d2_UpdateActiveItemSlots.c --- */
#if defined(REBREW_GOLD)

/* ADDRESS: GOLD 0x005ba310 */
/* ADDRESS: GOLDDE 0x005ba1c0 */
void d2_OpenEntityQuickSlots(int parent, int x, int y, unsigned short index, int text)
{
	int* p;

	if (d2_InventoryPanelWindowId == -1) {
		p = (int*) ((char*) d2_InventoryItemButtons + 4);
		do {
			p[-1] = -1;
			p[0] = 0;
			p += 2;
		} while ((int) p < (int) ((char*) d2_InventoryItemButtons + 0x34));

		d2_InventoryPanelEntity = (char*) &spiel_ActorSlots.gm_EntitySlotTable[(index & 0xffff) * 135 * 4];
		d2_InventoryPanelWindowId = d2_CreateChildWindow(x, y, 0xcd, 0xc4, 0x10, parent);
		d2_AddElementToWindow(0, 0, 0x587, d2_InventoryPanelWindowId);
		d2_CreateChildWindow(0, 0x2c, *(short*) ((char*) d2_CurrentWindow + 8), 0x1e, 0x110, d2_CurrentWindowId);
		WINDOW_FONTS[d2_CurrentWindowId * 482] = 0x54;
		io_AppendText((char*) text);
	}
}

typedef struct {
	char pad[0x2ec];
} D2_CTRL_2EC;

unsigned short* gm_QueryEntities(int container_id, int arg_count, ...);
int d2_GetControlValue(int slot);
char* gm_LookupSpecialObject(int id);
int d2_AddWindowField(int x, int y, int def, int flags, int win);

int sprintf(char* buffer, const char* format, ...);
/* ADDRESS: GOLD 0x005ba3e0 */
/* ADDRESS: GOLDDE 0x005ba290 */
int d2_UpdateActiveItemSlots(void)
{
	char* container;
	unsigned int result;
	int* slot;
	int handle;
	int i;
	float* special;
	OBJECT_INSTANCE* match;

	container = d2_InventoryPanelEntity;
	result = 0;
	if (container == 0) {
		return 0;
	}

	slot = (int*) ((char*) d2_InventoryItemButtons + 4);
	while ((int) slot < (int) ((char*) d2_InventoryItemButtons + 0x34)) {
		if (*slot != 0) {
			if (gm_QueryEntities(*(int*) (container + 0x178), 1, 0, (int) *(unsigned short*) (*slot)) == 0) {
				handle = slot[-1];
				*slot = 0;
				d2_DestroyElement(handle);
				slot[-1] = -1;
			}
			else {
				handle = d2_GetControlValue(slot[-1]);
				d2_SetElementValue(slot[-1], 0, *(unsigned int*) (*slot + 0xe), handle);
				sprintf(
					(char*) (&((D2_CTRL_2EC*) d2_GuiElementTable)[slot[-1]]) + 0xbc,
					"%s~ %li %s",
					(int) txt_TextTable.txt_TextEntries[TXT_OBJEKT_NAMES + *(unsigned short*) (*slot) * 2],
					*(unsigned int*) (*slot + 0xe),
					txt_TextTable.txt_TextEntries[16361]
				);
				special = (float*) gm_LookupSpecialObject((int) *(unsigned short*) (*slot));
				if (special != 0) {
					if (*(int*) (*slot + 0x21) != 0) {
						d2_SetElementEnabled(slot[-1], 0);
						*(float*) ((char*) (&((D2_CTRL_2EC*) d2_GuiElementTable)[slot[-1]]) + 0x1e4) =
							1.0 - (float) *(int*) (*slot + 0x1c) / *(int*) ((char*) special + 4);
					}
					else {
						d2_SetElementEnabled(slot[-1], 1);
						*(int*) ((char*) (&((D2_CTRL_2EC*) d2_GuiElementTable)[slot[-1]]) + 0x50) = 0;
						*(int*) ((char*) (&((D2_CTRL_2EC*) d2_GuiElementTable)[slot[-1]]) + 0x1e4) = 0;
					}
				}
				if (handle != 0) {
					d2_SetDisplayCounter((int) *(unsigned short*) (*slot) + 0xdf, handle);
					result = 1;
				}
			}
		}
		slot += 2;
	}

	match = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (container + 0x178), 1, 5);
	while (match != 0) {
		if (lpObjektePROT[match->type.u16 * 0x41] != 9) {
			for (i = 0; i < 6; i++) {
				if (d2_InventoryItemButtons[i].item == (char*) match) {
					break;
				}
			}
			if (i >= 6) {
				for (i = 0; i < 6; i++) {
					if (d2_InventoryItemButtons[i].item == 0) {
						d2_InventoryItemButtons[i].item = (char*) match;
						handle = d2_AddWindowField(
							(i % 3) * 0x38 + 0x15,
							(i / 3) * 0x36 + 0x4a,
							(int) match->type.u16 + 0xdf,
							10,
							d2_InventoryPanelWindowId
						);
						d2_InventoryItemButtons[i].btn = handle;
						*(int*) ((char*) (&((D2_CTRL_2EC*) d2_GuiElementTable)[d2_InventoryItemButtons[i].btn]) +
								 0x1c0) = 0x23;
						*(int*) ((char*) (&((D2_CTRL_2EC*) d2_GuiElementTable)[d2_InventoryItemButtons[i].btn]) +
								 0x1cc) = -1;
						*(int*) ((char*) (&((D2_CTRL_2EC*) d2_GuiElementTable)[d2_InventoryItemButtons[i].btn]) +
								 0x1d0) = 0;
						sprintf(
							(char*) (&((D2_CTRL_2EC*) d2_GuiElementTable)[d2_InventoryItemButtons[i].btn]) + 0xbc,
							"%s~ %li St\374ck",
							(int) txt_TextTable.txt_TextEntries
								[TXT_OBJEKT_NAMES + *(unsigned short*) (d2_InventoryItemButtons[i].item) * 2],
							*(unsigned int*) (d2_InventoryItemButtons[i].item + 0xe)
						);
						special =
							(float*) gm_LookupSpecialObject((int) *(unsigned short*) (d2_InventoryItemButtons[i].item));
						if (special != 0) {
							if (*(int*) (d2_InventoryItemButtons[i].item + 0x21) != 0) {
								d2_SetElementEnabled(d2_InventoryItemButtons[i].btn, 0);
								*(float*) ((char*) (&((D2_CTRL_2EC*)
														  d2_GuiElementTable)[d2_InventoryItemButtons[i].btn]) +
										   0x1e4) = 1.0 - (float) *(int*) (d2_InventoryItemButtons[i].item + 0x1c) /
															  *(int*) ((char*) special + 4);
							}
							else {
								d2_SetElementEnabled(d2_InventoryItemButtons[i].btn, 1);
							}
						}
						break;
					}
				}
			}
		}
		match = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
	}

	return result;
}
#else

unsigned short* gm_QueryEntities(int container_id, int arg_count, ...);
void d2_DestroyElement(int id);
int d2_GetControlValue(int slot);

void d2_SetElementEnabled(int elementId, int enabled);
int d2_AddWindowField(int x, int y, int def, int flags, int win);

int sprintf(char* buffer, const char* format, ...);
/* ADDRESS: GOLDTL 0x005c5e70 */
/* ADDRESS: GOLDDETL 0x005a80f0 */
int d2_UpdateActiveItemSlots(void)
{
	char* container;
	unsigned int result;
	int* slot;
	int handle;
	int i;
	float* special;
	OBJECT_INSTANCE* match;

	container = d2_InventoryPanelEntity;
	result = 0;
	if (container == 0) {
		return 0;
	}

	slot = (int*) ((char*) d2_InventoryItemButtons + 4);
	while ((int) slot < (int) ((char*) d2_InventoryItemButtons + 0x34)) {
		if (*slot != 0) {
			if (gm_QueryEntities(*(int*) (container + 0x178), 1, 0, (int) *(unsigned short*) (*slot)) == 0) {
				handle = slot[-1];
				*slot = 0;
				d2_DestroyElement(handle);
				slot[-1] = -1;
			}
			else {
				handle = d2_GetControlValue(slot[-1]);
				d2_SetElementValue(slot[-1], 0, *(unsigned int*) (*slot + 0xe), handle);
				sprintf(
					(char*) (&((D2_CONTROL_TL*) d2_GuiElementTable)[slot[-1]]) + 0xcc,
					"%s~ %li %s",
					(int) txt_TextTable.txt_TextEntries[TXT_OBJEKT_NAMES + *(unsigned short*) (*slot) * 2],
					*(unsigned int*) (*slot + 0xe),
					txt_TextTable.txt_TextEntries[16361]
				);
				special = (float*) gm_LookupSpecialObject((int) *(unsigned short*) (*slot));
				if (special != 0) {
					if (*(int*) (*slot + 0x21) != 0) {
						d2_SetElementEnabled(slot[-1], 0);
						*(float*) ((char*) (&((D2_CONTROL_TL*) d2_GuiElementTable)[slot[-1]]) + 0x1f4) =
							1.0 - (float) *(int*) (*slot + 0x1c) / *(int*) ((char*) special + 4);
					}
					else {
						d2_SetElementEnabled(slot[-1], 1);
						*(int*) ((char*) (&((D2_CONTROL_TL*) d2_GuiElementTable)[slot[-1]]) + 0x60) = 0;
						*(int*) ((char*) (&((D2_CONTROL_TL*) d2_GuiElementTable)[slot[-1]]) + 0x1f4) = 0;
					}
				}
				if (handle != 0) {
					d2_SetDisplayCounter((int) *(unsigned short*) (*slot) + 0xdf, handle);
					result = 1;
				}
			}
		}
		slot += 2;
	}

	match = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (container + 0x178), 1, 5);
	while (match != 0) {
		if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[match->type.u16].kind) != 9) {
			for (i = 0; i < 6; i++) {
				if (d2_InventoryItemButtons[i].item == (char*) match) {
					break;
				}
			}
			if (i >= 6) {
				for (i = 0; i < 6; i++) {
					if (d2_InventoryItemButtons[i].item == 0) {
						d2_InventoryItemButtons[i].item = (char*) match;
						handle = d2_AddWindowField(
							(i % 3) * 0x38 + 0x15,
							(i / 3) * 0x36 + 0x4a,
							(int) match->type.u16 + 0xdf,
							10,
							d2_InventoryPanelWindowId
						);
						d2_InventoryItemButtons[i].btn = handle;
						*(int*) ((char*) (&((D2_CONTROL_TL*) d2_GuiElementTable)[d2_InventoryItemButtons[i].btn]) +
								 0x1d0) = 0x23;
						*(int*) ((char*) (&((D2_CONTROL_TL*) d2_GuiElementTable)[d2_InventoryItemButtons[i].btn]) +
								 0x1dc) = -1;
						*(int*) ((char*) (&((D2_CONTROL_TL*) d2_GuiElementTable)[d2_InventoryItemButtons[i].btn]) +
								 0x1e0) = 0;
						sprintf(
							(char*) (&((D2_CONTROL_TL*) d2_GuiElementTable)[d2_InventoryItemButtons[i].btn]) + 0xcc,
							"%s~ %li St\374ck",
							(int) txt_TextTable.txt_TextEntries
								[TXT_OBJEKT_NAMES + *(unsigned short*) (d2_InventoryItemButtons[i].item) * 2],
							*(unsigned int*) (d2_InventoryItemButtons[i].item + 0xe)
						);
						special =
							(float*) gm_LookupSpecialObject((int) *(unsigned short*) (d2_InventoryItemButtons[i].item));
						if (special != 0) {
							if (*(int*) (d2_InventoryItemButtons[i].item + 0x21) != 0) {
								d2_SetElementEnabled(d2_InventoryItemButtons[i].btn, 0);
								*(float*) ((char*) (&((D2_CONTROL_TL*)
														  d2_GuiElementTable)[d2_InventoryItemButtons[i].btn]) +
										   0x1f4) = 1.0 - (float) *(int*) (d2_InventoryItemButtons[i].item + 0x1c) /
															  *(int*) ((char*) special + 4);
							}
							else {
								d2_SetElementEnabled(d2_InventoryItemButtons[i].btn, 1);
							}
						}
						break;
					}
				}
			}
		}
		match = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
	}

	return result;
}
#endif

/* --- d2_CloseInventoryPanel.c --- */

/* d2_CloseInventoryPanel: ResetDisplayCounters(); d2_CloseWindow([0x6abb00]); [0x6abb00]=-1. */

/* ADDRESS: GOLDDETL 0x005a8440 */
/* ADDRESS: GOLDDE 0x005ba600 */
void d2_CloseInventoryPanel(void)
{
	ResetDisplayCounters();
	d2_CloseWindow(d2_InventoryPanelWindowId);
	d2_InventoryPanelWindowId = 0xffffffff;
}

/* --- gm_LookupSpecialObject.c --- */

/* ADDRESS: GOLDDETL 0x005a8460 */
/* ADDRESS: GOLDDE 0x005ba620 */
char* gm_LookupSpecialObject(int id)
{
	int index;
	int entryId;

	entryId = gm_SpecialObjectOffers[0].id;
	index = 0;
	while (entryId != 0) {
		if (entryId == id) {
			return (char*) &gm_SpecialObjectOffers[index];
		}
		index++;
		entryId = gm_SpecialObjectOffers[index].id;
	}
	return 0;
}

/* --- gm_LookupSpecialObjectRecord.c --- */

/* ADDRESS: GOLD 0x005ba7b0 */
/* ADDRESS: GOLDTL 0x005c6220 */
/* ADDRESS: GOLDDETL 0x005a84a0 */
/* ADDRESS: GOLDDE 0x005ba660 */
char* gm_LookupSpecialObjectRecord(int key, int* out)
{
	int n;
	int v;

	v = gm_SpecialObjectOffers[0].id;
	n = 0;
	while (v != 0) {
		if (v == key) {
			if (out != 0) {
				*out = n;
			}
			return (char*) &gm_SpecialObjectOffers[n];
		}
		n++;
		v = gm_SpecialObjectOffers[n].id;
	}
	return 0;
}

/* --- gm_HasActiveSpecialObject.c --- */

/* ADDRESS: GOLDDETL 0x005a84f0 */
/* ADDRESS: GOLDDE 0x005ba6b0 */
int gm_HasActiveSpecialObject(char* entity, int objId)
{
	OBJECT_INSTANCE* match;

	match = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (entity + 0x178), 1, 0, objId);
	if (match != 0) {
		if (gm_LookupSpecialObject(match->type.u16) != 0) {
			if (match->f_21.s32 != 0) {
				return 1;
			}
		}
	}
	return 0;
}

/* --- gm_HasActiveSpecialObjectOnEntity.c --- */

/* ADDRESS: GOLDDETL 0x005a8540 */
/* ADDRESS: GOLDDE 0x005ba700 */
int gm_HasActiveSpecialObjectOnEntity(BUILDING_RECORD* entity, int objekt_id)
{
	OBJECT_INSTANCE* obj;

	obj = (OBJECT_INSTANCE*) gm_QueryEntities(0, 2, 7, 0, objekt_id);
	if (obj != 0 && gm_LookupSpecialObject(obj->type.u16) != 0 && obj->f_21.s32 != 0 &&
		obj->f_25.s32 == entity->entity_id.s32) {
		return 1;
	}
	return 0;
}

/* --- gm_TickStampedItems.c --- */
extern unsigned short gm_LocalPlayerSlot;
extern int g_6f2f68;
extern int g_6f2f6c;
extern int g_6f2f70;
extern unsigned short g_6f2f74;
extern int g_6f2f78;
extern unsigned char gm_ActiveTownIndex;

typedef struct INV_STAMPED_ENTITY_SLOT {
	unsigned short slot_flag;
	unsigned char kind;
	unsigned char pad_03;
	int entity_id;
	unsigned char pad_08[0x170];
	int query_key;
	unsigned char pad_17c[0xa0];
} INV_STAMPED_ENTITY_SLOT;

/* ADDRESS: GOLDTL 0x005c6310 */
/* ADDRESS: GOLDDETL 0x005a8590 */
/* ADDRESS: GOLD 0x005ba8a0 */
/* ADDRESS: GOLDDE 0x005ba750 */
void gm_TickStampedItems(void)
{
	char text[0x400];
	int n;
	int off;
	void* item;
	void* obj;
	int left;
	char* stamp;

	if (gm_LocalPlayerSlot >= 0x300) {
		return;
	}
	gm_GetElapsedMinutes(&g_6f2f68, &gm_ClockTimestampNow);

	n = g_6f2f78;
	if (g_6f2f78 < g_6f2f78 + 0x20) {
		off = g_6f2f78;
		do {
			if (off * (int) sizeof(INV_STAMPED_ENTITY_SLOT) >= 0x65400) {
				break;
			}
			if (((INV_STAMPED_ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[off].slot_flag != 0xffff) {
				item = gm_QueryEntities(
					((INV_STAMPED_ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[off].query_key,
					1,
					5
				);
				while (item != 0) {
					obj = gm_LookupSpecialObject(*(unsigned short*) item);
					if (obj != 0) {
						if (*(int*) ((char*) obj + 4) > 0) {
							if (*(int*) ((char*) item + 0x21) != 0) {
								stamp = (char*) item + 0x2d;
								left =
									*(int*) ((char*) item + 0x1c) - gm_GetElapsedMinutes(stamp, &gm_ClockTimestampNow);
								*(int*) ((char*) item + 0x1c) = left;
								*(int*) stamp = ((pos14_7f4c00*) &gm_ClockTimestampNow)->a;
								*(int*) (stamp + 4) = ((pos14_7f4c00*) &gm_ClockTimestampNow)->b;
								*(int*) (stamp + 8) = ((pos14_7f4c00*) &gm_ClockTimestampNow)->c;
								*(unsigned short*) (stamp + 0xc) =
									(unsigned short) ((pos14_7f4c00*) &gm_ClockTimestampNow)->d;
								if (left < 0) {
									*(int*) ((char*) item + 0x21) = 0;
									if (((INV_STAMPED_ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[off]
											.kind == 6) {
										io_FormatTextBuffer(
											text,
											0x1bc9,
											*(unsigned short*) item * 2 + TXT_OBJEKT_NAMES
										);
										he_PostEntityMessage(
											((INV_STAMPED_ENTITY_SLOT*) ((char*) (&spiel_ActorSlots
																					   .gm_EntitySlotTable)))[off]
												.entity_id,
											-1,
											text,
											0,
											0x5ec,
											"_NACHRICHTEN_HS_37"
										);
									}
									if (*(unsigned short*) item == 0x178) {
										obj = gm_StartFilteredEntitySearch(1, 1, *(int*) ((char*) item + 0x25));
										if (obj != 0) {
											cm_RequestChangeBits(*(int*) ((char*) obj + 1), 0x5a, 2, 0, 0x20);
										}
									}
									if (gm_IsLocalSimEntity((char*) &(
											(INV_STAMPED_ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
										)[off]) != 0 &&
										((INV_STAMPED_ENTITY_SLOT*) ((char*) (&spiel_ActorSlots
																				   .gm_EntitySlotTable)))[off]
												.kind != 7) {
										cm_SendSellObjekt(
											-1,
											*(int*) ((char*) item + 6),
											*(unsigned short*) item,
											1,
											gm_ActiveTownIndex,
											0
										);
									}
								}
							}
						}
						else {
							if (*(int*) ((char*) item + 0x21) != 0) {
								*(int*) ((char*) item + 0x21) = 0;
							}
						}
					}
					item = (void*) gm_NextEntityQueryMatch();
				}
			}
			n++;
			off++;
		} while (n < g_6f2f78 + 0x20);
	}

	g_6f2f68 = ((pos14_7f4c00*) &gm_ClockTimestampNow)->a;
	g_6f2f6c = ((pos14_7f4c00*) &gm_ClockTimestampNow)->b;
	g_6f2f70 = ((pos14_7f4c00*) &gm_ClockTimestampNow)->c;
	g_6f2f74 = (unsigned short) ((pos14_7f4c00*) &gm_ClockTimestampNow)->d;
	g_6f2f78 = (n + 1) % 0x300;
}

/* --- d2_ConfirmUseObjekt.c --- */

typedef struct UseReq {
	unsigned short* s;
	int id;
	int arg;
	int dir;
	int pad;
} UseReq;
/* SIZE 0x14 */

typedef struct UseRec {
	char pad0[0x10];
	int mask;
	char pad14[4];
	unsigned short price;
} UseRec;

typedef struct Btn {
	int btn;
	unsigned short* item;
} Btn;
/* SIZE 8 */

typedef struct Ent {
	char pad0[0x1ec];
	int mask;
	char pad1f0[0x21c - 0x1f0];
} Ent;
/* SIZE 0x21c */

typedef struct UsePlayer {
	int pad0;
	int handle;
} UsePlayer;

void d2_ResetUiInputAndBounds(void);

/* ADDRESS: GOLDDETL 0x005a87c0 */
/* ADDRESS: GOLDDE 0x005ba980 */
int d2_ConfirmUseObjekt(unsigned short* item)
{
	UseReq r = {0};
	int tmp;
	char text[0x400];
	UseRec* rec;
	int dlg;
	int buy;
	int id;
	int i;

	buy = 0;
	rec = (UseRec*) gm_LookupSpecialObjectRecord(*item, &tmp);
	if (rec != 0) {
		dlg = d2_LoadForm(0, 0, "panel\\useobj");
		d2_CenterDialogWindows(dlg);
		d2_SetForm(dlg, 1);
		if ((rec->mask &
			 ((Ent*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot])
				 ->mask) == 0 &&
			gm_LookupSpecialObject(id = *item) != 0) {
			io_AppendText((char*) (0xfe3), id * 2 + TXT_OBJEKT_NAMES, rec->price, id * 2 + TXT_OBJEKT_NAMES);
		}
		else {
			io_AppendText((char*) (0xfe4), *item * 2 + TXT_OBJEKT_NAMES);
		}
		d2_SetOverlayAnimation(0, 0);
		d2_ResetUiInputAndBounds();
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
				buy = 0;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				if (d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION) {
					buy = 1;
					d2_DialogCloseRequested = 1;
				}
				else if (
					d2_MouseInputTables.d2_DialogButtonAction == 1 && ((*(char*) &gm_ClientModeFlags) & 0x80) == 0
				) {
					io_FormatTextBuffer(text, 0xfe6, *item * 2 + TXT_OBJEKT_NAMES, *item * 2 + TXT_OBJEKT_NAMES);
					d2_SetFormVisibility(dlg, 0);
					if (d2_ShowModalMessageBox((int) text, 1) != 0) {
						for (i = 0; i < 6; i++) {
							if (((Btn*) d2_InventoryItemButtons)[i].item != 0 &&
								(id = d2_GetControlValue(((Btn*) d2_InventoryItemButtons)[i].btn)) != 0) {
								cm_SendSellObjekt(
									-1,
									((UsePlayer*) d2_InventoryPanelEntity)->handle,
									*((Btn*) d2_InventoryItemButtons)[i].item,
									id,
									gm_ActiveTownIndex,
									0
								);
								d2_SetElementValue(((Btn*) d2_InventoryItemButtons)[i].btn, 0, 0x3e7, 0);
							}
						}
						ResetDisplayCounters();
					}
					d2_SetFormVisibility(dlg, 1);
					buy = 0;
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop(d2_ConfirmUseObjekt, 0x677c7) != 0);
		d2_DestroyForm(dlg);
		if (buy == 0) {
			return 0;
		}
		r.s = item;
		r.id = -1;
		r.arg = -1;
		r.dir = 0;
		r.pad = 0;
		gm_UseSpecialObject(
			((Ent*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]),
			(struct Cmd*) &r
		);
	}
	return r.dir;
}

/* --- d2_ShowInventoryDialog.c --- */
#if !defined(REBREW_GOLD)
typedef D2_ITEM_BUTTON ConfBtn;
/* SIZE 0x8 */

/* SIZE 0x3cc */

int d2_TutorialAllowsFlag(int);

void d2_SetOverlayAnimation(int, int);

int main_RunFrameLoop(void*, int);

int d2_GetControlValue(int);

/* ADDRESS: GOLDDETL 0x005a8a50 */
void d2_ShowInventoryDialog(void)
{
	int dlg;
	int i;

	if (d2_InventoryPanelWindowId != -1) {
		return;
	}
	if (d2_TutorialAllowsFlag(0x1000) == 0) {
		return;
	}
	d2_DispatchTutorialInput(0x14, 0, 0, 0);
	dlg = d2_LoadForm(
		d2_ViewportWidth - 0x158,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) - 0x108,
		"panel\\inventory_2"
	);
	d2_SetForm(dlg, 0);
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3a8[0] = 0x18;
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3a8[4] = 0x18;
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3a8[8] = 0x18;
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3a8[12] = 0x18;
	d2_SetForm(dlg, 0);
	d2_SetOverlayAnimation(0, 0);
	d2_OpenEntityQuickSlots(d2_CurrentWindowId, 0, 0, gm_LocalPlayerSlot, 0x1f3b);
	if (main_RunFrameLoop((void*) d2_ShowInventoryDialog, 0x657c7) != 0) {
		do {
			d2_UpdateActiveItemSlots();
			if (d2_MouseInputTables.d2_DialogButtonAction != -1 || CountDisplayCounters() != 0) {
				for (i = 0; i < 6; i++) {
					if (d2_InventoryItemButtons[i].item != 0 && d2_CurrentElementId == d2_InventoryItemButtons[i].btn) {
						if (gm_LookupSpecialObject(*(unsigned short*) d2_InventoryItemButtons[i].item) != 0) {
							d2_SetFormVisibility(dlg, 0);
							d2_ConfirmUseObjekt((unsigned short*) d2_InventoryItemButtons[i].item);
							d2_SetElementValue(d2_InventoryItemButtons[i].btn, 0, 0x3e7, 0);
							ResetDisplayCounters();
							d2_SetFormVisibility(dlg, 1);
						}
						else {
							d2_ShowModalMessageBox((int) (int) txt_TextTable.txt_TextEntries[4071], 0);
						}
					}
				}
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				if (CountDisplayCounters() != 0) {
					for (i = 0; i < 6; i++) {
						if (d2_InventoryItemButtons[i].item != 0 &&
							d2_GetControlValue(d2_InventoryItemButtons[i].btn) != 0) {
							d2_SetElementValue(d2_InventoryItemButtons[i].btn, 0, 0x3e7, 0);
						}
					}
					ResetDisplayCounters();
				}
				else {
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((void*) d2_ShowInventoryDialog, 0x657c7) != 0);
	}
	d2_CloseInventoryPanel();
	d2_DestroyForm(dlg);
	d2_DispatchTutorialInput(0x14, 0, 1, 0);
}
#else
int d2_TutorialAllowsFlag(int);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);
int d2_GetControlValue(int);

/* ADDRESS: GOLD 0x005bad60 */
/* ADDRESS: GOLDDE 0x005bac10 */
void d2_ShowInventoryPanel(void)
{
	int dlg;
	int i;

	if (d2_InventoryPanelWindowId != -1) {
		return;
	}
	if (d2_TutorialAllowsFlag(0x1000) == 0) {
		return;
	}
	d2_DispatchTutorialInput(0x14, 0, 0, 0);
	dlg = d2_LoadForm(d2_ViewportWidth - 0x158, d2_BoundsBlock.d2_ScreenHeight - 0x108, "panel\\inventory_2");
	d2_SetForm(dlg, 0);
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].margin[0] = 0x18;
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].margin[1] = 0x18;
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].margin[2] = 0x18;
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].margin[3] = 0x18;
	d2_SetForm(dlg, 0);
	d2_SetOverlayAnimation(0, 0);
	d2_OpenEntityQuickSlots(d2_CurrentWindowId, 0, 0, gm_LocalPlayerSlot, 0x1f3b);
	if (main_RunFrameLoop((void*) d2_ShowInventoryPanel, 0x657c7) != 0) {
		do {
			d2_UpdateActiveItemSlots();
			if (d2_MouseInputTables.d2_DialogButtonAction != -1 || CountDisplayCounters() != 0) {
				for (i = 0; i < 6; i++) {
					if (d2_InventoryItemButtons[i].item != 0 && d2_CurrentElementId == d2_InventoryItemButtons[i].btn) {
						if (gm_LookupSpecialObject(*(unsigned short*) d2_InventoryItemButtons[i].item) != 0) {
							d2_SetFormVisibility(dlg, 0);
							d2_ConfirmUseObjekt((unsigned short*) d2_InventoryItemButtons[i].item);
							d2_SetElementValue(d2_InventoryItemButtons[i].btn, 0, 0x3e7, 0);
							ResetDisplayCounters();
							d2_SetFormVisibility(dlg, 1);
						}
						else {
							d2_ShowModalMessageBox((int) txt_TextTable.txt_TextEntries[4071], 0);
						}
					}
				}
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				if (CountDisplayCounters() != 0) {
					for (i = 0; i < 6; i++) {
						if (d2_InventoryItemButtons[i].item != 0 &&
							d2_GetControlValue(d2_InventoryItemButtons[i].btn) != 0) {
							d2_SetElementValue(d2_InventoryItemButtons[i].btn, 0, 0x3e7, 0);
						}
					}
					ResetDisplayCounters();
				}
				else {
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((void*) d2_ShowInventoryPanel, 0x657c7) != 0);
	}
	d2_CloseInventoryPanel();
	d2_DestroyForm(dlg);
	d2_DispatchTutorialInput(0x14, 0, 1, 0);
}
#endif

/* --- d2_ResetTrainingRows.c --- */

/* SIZE 0x40 */

/* ADDRESS: GOLDDETL 0x005a8c50 */
/* ADDRESS: GOLDDE 0x005bae10 */
void d2_ResetTrainingRows(void)
{
	int i;
	int j;
	D2_TRAINING_ROW* r;

	for (i = 0; i < 32; i++) {
		r = inventory_Context.d2_TrainingRows + i;
		r->entity = 0;
		r->portrait_element = -1;
		r->row_element = -1;
		r->window = -1;
		for (j = 0; j < 6; j++) {
			r->item[j].button = -1;
			r->item[j].objekt_id = 0;
		}
	}
}

/* --- d2_UpdateTrainingRows.c --- */
extern int d2_TrainingRowCount;
#if defined(REBREW_GOLD)

#define TRAINING_ENTITY_LIST_END ((int) &hud_State.d3_DaylightCloudFactor)

typedef struct D2_CONTROL_TL {
	char pad00[0x28];
	int value_038;
	int value_03c;
	char pad30[0x4c - 0x30];
	int value_05c;
	char pad50[0x1c0 - 0x50];
	int flags_1d0;
	char pad1c4[0x2e8 - 0x1c4];
	void* associated_object;
} D2_CONTROL_TL;

int d2_AddWindowField(int, int, int, int, int);

void d2_SetElementFont(int, int);
int gm_MapEntityToCategorySlot(int);
void d2_AddDisplayCounter(int key, int amt);
#else
#define TRAINING_ENTITY_LIST_END ((int) hud_State.ch_ContextCharacters + 0x80)

extern char* lpObjektePROT;

int d2_AddWindowField(int, int, int, int, int);

int d2_AddElementToWindow(int, int, int, int);
int d2_CreateChildWindow(int, int, int, int, int, int);
void d2_SetElementFont(int, int);
int gm_MapEntityToCategorySlot(int);
void d2_AddDisplayCounter(int key, int amt);
float gm_GetEntityHealthRatio(char*);
#endif

/* ADDRESS: GOLD 0x005bafa0 */
/* ADDRESS: GOLDDE 0x005bae50 */
/* ADDRESS: GOLDTL 0x005c6a10 */
/* ADDRESS: GOLDDETL 0x005a8c90 */
unsigned int d2_UpdateTrainingRows(unsigned int dialog, unsigned int form)
{
	OBJECT_INSTANCE* item;
	int* list;
	int i;
	int j;
	int k;
	int h;
	int v;
	int built;
	int found;

	built = 0;
	d2_SetForm(dialog, form);
	d2_TrainingRowCount = 0;
	for (i = 0; i < 32; i++) {
		if (!inventory_Context.d2_TrainingRows[i].entity) {
			continue;
		}
		d2_TrainingRowCount++;
		found = 0;
		for (list = (int*) ((int) hud_State.ch_ContextCharacters); (int) list < TRAINING_ENTITY_LIST_END; list++) {
			if (inventory_Context.d2_TrainingRows[i].entity == *list) {
				found = 1;
				break;
			}
		}
		if (!found) {
			inventory_Context.d2_TrainingRows[i].entity = 0;
			if (inventory_Context.d2_TrainingRows[i].portrait_element != -1) {
				d2_DestroyElement(inventory_Context.d2_TrainingRows[i].portrait_element);
				inventory_Context.d2_TrainingRows[i].portrait_element = -1;
			}
			if (inventory_Context.d2_TrainingRows[i].row_element != -1) {
				d2_DestroyElement(inventory_Context.d2_TrainingRows[i].row_element);
				inventory_Context.d2_TrainingRows[i].row_element = -1;
			}
			if (inventory_Context.d2_TrainingRows[i].window != -1) {
				d2_DestroyElement(inventory_Context.d2_TrainingRows[i].window);
				inventory_Context.d2_TrainingRows[i].window = -1;
			}
			continue;
		}
		d2_CurrentWindowId = inventory_Context.d2_TrainingRows[i].window;
		for (j = 0; j < 6; j++) {
			if (inventory_Context.d2_TrainingRows[i].item[j].objekt_id != 0 &&
				!gm_QueryEntities(
					*(int*) (inventory_Context.d2_TrainingRows[i].entity + 0x178),
					1,
					0,
					inventory_Context.d2_TrainingRows[i].item[j].objekt_id
				)) {
				d2_DestroyElement(inventory_Context.d2_TrainingRows[i].item[j].button);
				inventory_Context.d2_TrainingRows[i].item[j].button = -1;
				inventory_Context.d2_TrainingRows[i].item[j].objekt_id = 0;
			}
		}
		d2_CurrentWindowId = inventory_Context.d2_TrainingRows[i].window;
		io_AppendText(
			(char*) ("$C%1N2 %i%%"),
			*(unsigned short*) inventory_Context.d2_TrainingRows[i].entity,
			(int) (gm_GetEntityHealthRatio((char*) inventory_Context.d2_TrainingRows[i].entity) * 100.0)
		);
		io_AppendText((char*) (0x16ac));
		d2_DrawSegmentedBar(0x50, 0x16, *(unsigned char*) (inventory_Context.d2_TrainingRows[i].entity + 0x83), 0x4f1);
		io_AppendText((char*) (0x16ad));
		d2_DrawSegmentedBar(0x50, 0x25, *(unsigned char*) (inventory_Context.d2_TrainingRows[i].entity + 0x82), 0x4f1);
		item = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (inventory_Context.d2_TrainingRows[i].entity + 0x178), 1, 5);
		while (item) {
#if defined(REBREW_GOLD)
			if ((char) ((OBJECT_PROTOTYPE*) lpObjektePROT)[item->type.u16].kind != '\t') {
#else
			if ((char) ((OBJECT_PROTOTYPE*) lpObjektePROT)[item->type.u16].kind != '\t') {
#endif
				for (j = 0; j < 6; j++) {
					if (inventory_Context.d2_TrainingRows[i].item[j].objekt_id == item->type.u16) {
						goto present;
					}
				}
				d2_SetForm(dialog, form);
				for (j = 0; j < 6; j++) {
					if (!inventory_Context.d2_TrainingRows[i].item[j].objekt_id) {
						goto found_item_slot;
					}
				}
				goto present;
			found_item_slot:
				inventory_Context.d2_TrainingRows[i].item[j].button =
					d2_AddWindowField(j * 0x36 + 0x50, i * 0x78 + 0x28, item->type.u16 + 0xdf, 10, d2_CurrentWindowId);
				inventory_Context.d2_TrainingRows[i].item[j].objekt_id = item->type.u16;
			present:
				v = d2_GetControlValue(inventory_Context.d2_TrainingRows[i].item[j].button);
				d2_SetElementValue(inventory_Context.d2_TrainingRows[i].item[j].button, 0, item->quantity, v);
			}
			item = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
		}
	}
	for (list = (int*) ((int) hud_State.ch_ContextCharacters); (int) list < TRAINING_ENTITY_LIST_END; list++) {
		if (!*list) {
			continue;
		}
		k = gm_MapEntityToCategorySlot(*(unsigned char*) (*list + 0x165));
		if (k < 10 || k > 12) {
			continue;
		}
		for (i = 0; i < 32; i++) {
			if (inventory_Context.d2_TrainingRows[i].entity == *list) {
				goto next_list;
			}
		}
		for (i = 0; i < 32; i++) {
			if (!inventory_Context.d2_TrainingRows[i].entity) {
				goto found_row_slot;
			}
		}
		continue;
	found_row_slot:
		d2_SetForm(dialog, form);
		inventory_Context.d2_TrainingRows[i].entity = *list;
		h = d2_AddElementToWindow(0, i * 0x78, 0x74c, d2_CurrentWindowId);
		inventory_Context.d2_TrainingRows[i].row_element = h;
		*&((D2_CONTROL_TL*) d2_GuiElementTable)[h].value_05c = 1;
		inventory_Context.d2_TrainingRows[i].portrait_element = d2_AddElementToWindow(
			0x10,
			i * 0x78 + 5,
			*(int*) (inventory_Context.d2_TrainingRows[i].entity + 0x18c),
			d2_CurrentWindowId
		);
		h = d2_CreateChildWindow(0x40, i * 0x78, 0xb4, 0x50, 0x10, d2_CurrentWindowId);
		inventory_Context.d2_TrainingRows[i].window = h;
#if defined(REBREW_GOLD)
		d2_SetElementFont(*(int*) (((unsigned char*) ((char*) d2_FramePool.d2_Windows + 0x27c)) + h * 0x3c4), 0x54);
#else
		d2_SetElementFont(*(int*) (((char*) d2_FramePool.d2_Windows + 0x27c) + h * 0x3cc), 0x54);
#endif
		io_AppendText(
			(char*) (0x16ab),
			*(unsigned short*) inventory_Context.d2_TrainingRows[i].entity,
			*(unsigned char*) (inventory_Context.d2_TrainingRows[i].entity + 0x83)
		);
	next_list:;
	}
	for (i = 0; i < 32; i++) {
		if (!inventory_Context.d2_TrainingRows[i].entity) {
			continue;
		}
		for (j = 0; j < 6; j++) {
			if (inventory_Context.d2_TrainingRows[i].item[j].button != -1 &&
				d2_GetControlValue(inventory_Context.d2_TrainingRows[i].item[j].button)) {
				d2_AddDisplayCounter(
					inventory_Context.d2_TrainingRows[i].item[j].objekt_id + 0xdf,
					d2_GetControlValue(inventory_Context.d2_TrainingRows[i].item[j].button)
				);
				built = 1;
			}
		}
	}
	return built;
}

/* --- d2_FinalizeTrainingRowsNoop.c --- */
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005c6e90 */
void d2_FinalizeTrainingRowsNoop(void)
{
}
#endif

/* --- d2_ShowTrainingDialog.c --- */

void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

/* SIZE 0xe */

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37[0x21];
	char x58;
	char pad59[3];
	int x5c;
	int x60;
	char pad64[0x94];
} ShowTrainPkt;
/* SIZE 0xf8 */

typedef struct {
	int x0;
	int x4;
	char pad8[0x180];
	unsigned char x188;
	char pad189[0x93];
} ShowTrainPlayer;
/* SIZE 0x21c */

typedef struct {
	unsigned char x0;
	char pad1[0x24c];
} ShowTrainShop;
/* SIZE 0x24d */

char* he_fn_Handlung(void);
void io_FormatTextBuffer(char*, int, ...);

void d2_InitPlayerBar(unsigned char*, int);
int d2_LoadForm(D2_COORD, D2_COORD, char*);
void d2_SetOverlayAnimation(int, int);

int main_RunFrameLoop(void*, int);

void d2_ShowTrainingDialog(unsigned char* obj, char* sceneObj, int targetId)
{
	int btn2;
	int btn1;
	int dlg;
	ShowTrainPkt pkt;
	char buf[0x800];
	int kind;
	BUILDING_PROTOTYPE* t;
	int cnt;
	char* p;
	int s;
	int n;
	int i;

	cnt = 0;
	t = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[obj[0]];
	if (t->category == 4) {
		kind = 1;
	}
	else {
		kind = t->category == 0x10 ? 0xf : 0x13;
	}
	for (p = he_StartHandlungSearch(2, 0, 0x16, 3, *(int*) (obj + 1)); p != 0; p = he_fn_Handlung()) {
		cnt++;
	}
	if (cnt >= 3) {
		io_FormatTextBuffer(buf, 0x1a4a, cnt);
		d2_ShowModalMessageBox((int) buf, 0);
		return;
	}
	d2_InitPlayerBar(obj, 1);
	dlg = d2_LoadForm(0, 0, "special\\training");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	s = io_AppendText((char*) (0x1a45), kind + 0x20d, kind + 0x20e, targetId + 0x16b7);
	btn1 = d2_GetWindowListItem(dlg, 1, s);
	btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				n = 0;
				for (i = 0; i < 768; i++) {
					if (n >= 3) {
						break;
					}
					if (((ShowTrainPlayer*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x188 != 0) {
						memset(&pkt, 0, sizeof(pkt));
						pkt.type = 0x16;
						pkt.x8 =
							((ShowTrainPlayer*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].x4;
						pkt.xc = *(int*) (obj + 1);
						pkt.name = *(pos14_7f4c00*) &gm_ClockTimestampNow;
						pkt.x36 = 1;
						if (sceneObj != 0) {
							pkt.x60 = *(int*) (sceneObj + 2);
						}
						else {
							pkt.x60 = -1;
						}
						pkt.x5c = ((ShowTrainPlayer*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x4;
						pkt.x58 = targetId;
						cm_SendCopyEntityData(&pkt);
						n++;
					}
				}
				if (n == 0) {
					d2_ShowModalMessageBox((int) txt_TextTable.txt_TextEntries[6729], 0);
				}
				else {
					d3snd_PlayWorkerOrderVoice();
					if (n > 3) {
						io_FormatTextBuffer(buf, 0x1a4a, 3);
						d2_ShowModalMessageBox((int) buf, 0);
					}
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowTrainingDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d2_RestoreHudAfterDialog();
	d3_EndCameraAndUiMode();
	sv_ClearObjectSelection();
}

/* --- d2_RunDiebesgildeTrainierenDialog.c --- */
#if !defined(REBREW_GOLD)
/* SIZE 0x40 */

int d2_GetControlValue(int);

void d2_RunDiebesgildeTrainierenDialog(int building)
{
	int dlg;
	int i;

	dlg = d2_LoadForm(0, 0, "locations\\diebesgilde\\diebesgilde_trainieren");
	d2_CenterDialogWindows(dlg);
	((void (*)(int)) d2_ResetTrainingRows)(building);
	d2_SetOverlayAnimation(0, 0);
	do {
		d2_UpdateTrainingRows(dlg, 2);
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			if (CountDisplayCounters() == 0) {
				d2_DialogCloseRequested = 1;
			}
			else {
				for (i = 0; i < 32; i++) {
					if (inventory_Context.d2_TrainingRows[i].row_element != -1 &&
						d2_GetControlValue(inventory_Context.d2_TrainingRows[i].row_element) != 0) {
						d2_SetElementValue(inventory_Context.d2_TrainingRows[i].row_element, 0);
					}
				}
				ResetDisplayCounters();
			}
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1 &&    /* NOLINT(misc-redundant-expression) */
			d2_MouseInputTables.d2_DialogButtonAction == 0x113) { /* NOLINT(misc-redundant-expression) */
			for (i = 0; i < 32; i++) {
				if (inventory_Context.d2_TrainingRows[i].row_element != -1 &&
					d2_GetControlValue(inventory_Context.d2_TrainingRows[i].row_element) != 0) {
					d2_SetElementValue(inventory_Context.d2_TrainingRows[i].row_element, 0);
				}
			}
			ResetDisplayCounters();
		}
	} while (main_RunFrameLoop((void*) d2_RunDiebesgildeTrainierenDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
#endif

/* --- gm_CheckBuildingCategoryForItem.c --- */
/* ADDRESS: GOLDTL 0x005c7270 */
/* ADDRESS: GOLDDETL 0x005a9110 */
/* ADDRESS: GOLDDE 0x005bb2d0 */
int gm_CheckBuildingCategoryForItem(ENTITY_SLOT* o, int type)
{
	unsigned char* p;
	BUILDING_PROTOTYPE* e;
	int idx;

	if (!(o == 0)) {
		p = o->home_building.up;
		if (p == 0) {
			goto fail;
		}
		idx = *p;
		e = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[idx];
		if (type == 0x172 || type == 0x174) {
			if (((signed char) e->category) != 4) {
				goto fail;
			}
		}
		if (type == 0x158 || type == 0x160) {
			if (((signed char) e->category) != 0x13) {
				goto fail;
			}
		}
		if (type == 0x16e || type == 0x176) {
			if (((signed char) e->category) != 0x10) {
				goto fail;
			}
		}
		return 1;

	fail:
		return 0;
	}
	else {
		goto fail;
	}
}

/* --- d2_RunEquipmentDialog.c --- */

int d2_GetFormWindow(int, int);
int d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
WEAPON_SPEC* gm_LookupWeaponSpec(int);
int* gm_GetEquippedCombatGear(int);

void d2_ClearSelectedControl(void);

char* itoa(int, char*, int);

#if defined(REBREW_GOLD)
#undef d2_ClearSelectedControl
#define d2_ClearSelectedControl d2_ResetSelectedControl
#endif

/* ADDRESS: GOLDTL 0x005c72f0 */
/* ADDRESS: GOLD 0x005bb4a0 */
/* ADDRESS: GOLDDE 0x005bb350 */
/* ADDRESS: GOLDDETL 0x005a9190 */
void d2_RunEquipmentDialog(int building_record)
{
	int record_index_or_result;
	int scroll_count_label;
	int scroll_up_control[1];
	int scroll_down_control[1];
	char training_count_text[256];
	int weapon_item_id;
	int inventory_grid_ready;
	int frame_loop_flags;
	int selected_worker_record;
	OBJECT_INSTANCE* equipment_container;
	char* item_definition;
	int* training_row_cursor;
	int dialog_id;

	record_index_or_result = building_record;
	inventory_grid_ready = 0;
	scroll_count_label = -1;
	if (d2_CheckOwnerBlocked((void*) building_record) != 0) {
		return;
	}
	frame_loop_flags = (hud_State.main_LoopFlags & 0x10000) != 0 ? 0x7d6c6 : 0x677c7;

	equipment_container = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (record_index_or_result + 0x5d), 2, 0, 0x2a, 6);
	if (equipment_container == 0) {
		equipment_container =
			(OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (record_index_or_result + 0x5d), 2, 0, 0x116, 6);
	}
	if (equipment_container == 0) {
		d2_ShowModalMessageBox((int) (int) txt_TextTable.txt_TextEntries[6622], 0);
		return;
	}
	dialog_id = d2_LoadForm(0, 0, "locations\\diebesgilde\\diebesgilde_equipment");
	d2_CenterDialogWindows(dialog_id);
	d2_SetForm(dialog_id, 3);
	io_AppendText((char*) (0x19db));
	((void (*)(int)) d2_ResetTrainingRows)(record_index_or_result);
	d2_SetOverlayAnimation(0, 0);
	d2_ResetBuildingUiSlots();
	d2_SetForm(dialog_id, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x72f, 0);
	d2_CreateWindowScrollbar(
		0x270,
		0x15c,
		d2_CurrentWindowId,
		d2_GetFormWindow(dialog_id, 2),
		0x78,
		scroll_down_control,
		scroll_up_control,
		&scroll_count_label
	);
	((D2_GUI_CONTROL*) (d2_GuiElementTable))[scroll_count_label].font = 0x54;
	item_definition = lpObjektePROT + (unsigned int) equipment_container->type.u16 * 0x41;
refresh_equipment_grid:
	record_index_or_result = building_record;
	if (equipment_container->type.u16 != 0x116 && *item_definition != 0x11) {
		if (*item_definition == 0x05) {
			inventory_grid_ready = d2_SyncWareProduktionSlotGrid(building_record, (int) equipment_container);
			d2_RefreshWorkshopInventoryGrids(dialog_id, 1, 1, record_index_or_result);
		}
	}
	else {
		inventory_grid_ready = d2_SyncProduktionSlotGrid(building_record, (int) equipment_container);
		d2_DrawProduktionSlotGrid(dialog_id, 1, 1, record_index_or_result, (short*) equipment_container);
	}
	if (d2_MouseInputTables.d2_DialogButtonAction != -1 && inventory_grid_ready != 0) {
		record_index_or_result = 0;
		training_row_cursor = (int*) ((int) inventory_Context.d2_TrainingRows + 0x8);
		for (;;) {
			if (training_row_cursor[-2] != 0 && *training_row_cursor == d2_CurrentElementId) {
				selected_worker_record = inventory_Context.d2_TrainingRows[record_index_or_result].entity;
				if (selected_worker_record != 0) {
					cm_BeginCommandSync();
					d2_ClearSelectedControl();
					for (record_index_or_result = 0; record_index_or_result < 16; record_index_or_result++) {
						if (((Slot_778da0*) produktion_Storage.d2_StockUiSlots)[record_index_or_result].x10 != -1 &&
							d2_GetControlValue(
								((Slot_778da0*) produktion_Storage.d2_StockUiSlots)[record_index_or_result].x10
							) != 0) {
							if (gm_LookupWeaponSpec(
									((Slot_778da0*) produktion_Storage.d2_StockUiSlots)[record_index_or_result].x0
								) != 0) {
								if (*gm_GetEquippedCombatGear(selected_worker_record) != 0) {
									d2_ShowModalMessageBox((int) (int) txt_TextTable.txt_TextEntries[6623], 4);
									continue;
								}
								weapon_item_id =
									((Slot_778da0*) produktion_Storage.d2_StockUiSlots)[record_index_or_result].x0;
								if (gm_CheckBuildingCategoryForItem((void*) selected_worker_record, weapon_item_id) !=
									0) {
									cm_SendSellObjekt(
										*(int*) (selected_worker_record + 4),
										equipment_container->entity_id.s32,
										weapon_item_id,
										1,
										gm_ActiveTownIndex,
										0
									);
									d2_SetElementValue(
										((Slot_778da0*) produktion_Storage.d2_StockUiSlots)[record_index_or_result].x10,
										0,
										((Slot_778da0*) produktion_Storage.d2_StockUiSlots)[record_index_or_result].x30,
										d2_GetControlValue((
															   (Slot_778da0*) (&produktion_Storage.d2_StockUiSlots)
										)[record_index_or_result]
															   .x10) -
											1,
										0
									);
									break;
								}
								d2_ShowModalMessageBox((int) (int) txt_TextTable.txt_TextEntries[6624], 4);
								break;
							}
							else {
								d2_ShowModalMessageBox((int) (int) txt_TextTable.txt_TextEntries[6621], 0);
								break;
							}
						}
					}
					for (record_index_or_result = 0; record_index_or_result < 8; record_index_or_result++) {
						if (((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots)[record_index_or_result].x10 != -1 &&
							d2_GetControlValue(
								((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots)[record_index_or_result].x10
							) != 0) {
							if (gm_LookupWeaponSpec(
									((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots)[record_index_or_result].x0
								) != 0) {
								weapon_item_id =
									((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots)[record_index_or_result].x0;
								if (gm_CheckBuildingCategoryForItem((void*) selected_worker_record, weapon_item_id) !=
									0) {
									cm_SendSellObjekt(
										*(int*) (selected_worker_record + 4),
										equipment_container->entity_id.s32,
										weapon_item_id,
										1,
										gm_ActiveTownIndex,
										0
									);
									d2_SetElementValue(
										(
											(Slot_778da0*) (&produktion_Storage.d2_TradeCartUiSlots)
										)[record_index_or_result]
											.x10,
										0,
										(
											(Slot_778da0*) (&produktion_Storage.d2_TradeCartUiSlots)
										)[record_index_or_result]
											.x30,
										d2_GetControlValue((
															   (Slot_778da0*) (&produktion_Storage.d2_TradeCartUiSlots)
										)[record_index_or_result]
															   .x10) -
											1,
										0
									);
									break;
								}
								d2_ShowModalMessageBox((int) (int) txt_TextTable.txt_TextEntries[6624], 0);
								break;
							}
							else {
								d2_ShowModalMessageBox((int) (int) txt_TextTable.txt_TextEntries[6621], 0);
								break;
							}
						}
					}
					cm_EndCommandSync();
					while (cm_AreQueuedCommandsDone() == 0) {
						cm_StepCommandQueue();
					}
					ch_UpdateHeldObjectAttachment((char*) selected_worker_record);
				}
				break;
			}
			training_row_cursor += 0x10;
			record_index_or_result += 1;
			if ((int) training_row_cursor >= (int) inventory_Context.d2_TrainingRows + 0x808) {
				break;
			}
		}
	}
	record_index_or_result = d2_UpdateTrainingRows(dialog_id, 2);
	if (d2_mouse_TailRegistry.d2_HoveredWindow ==
			*(int*) ((char*) d2_TemplatePool.d2_Forms + dialog_id * D2_FORM_SIZE + 8) &&
		record_index_or_result != 0 && (*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc)) != 0) {
		cm_BeginCommandSync();
		training_row_cursor = (int*) ((int) inventory_Context.d2_TrainingRows + 0x0);
		do {
			if (*training_row_cursor != 0) {
				int* q;
				int n;
				q = &training_row_cursor[4];
				n = 6;
				do {
					if (*q != -1 && d2_GetControlValue(*q) != 0) {
						cm_SendSellObjekt(
							equipment_container->entity_id.s32,
							*(int*) (*training_row_cursor + 4),
							q[1],
							1,
							gm_ActiveTownIndex,
							0
						);
					}
					q += 2;
					n -= 1;
				} while (n != 0);
			}
			training_row_cursor += 0x10;
		} while ((int) training_row_cursor < ((int) inventory_Context.d2_TrainingRows + 0x800));
		cm_EndCommandSync();
		record_index_or_result = cm_AreQueuedCommandsDone();
		while (record_index_or_result == 0) {
			cm_StepCommandQueue();
			record_index_or_result = cm_AreQueuedCommandsDone();
		}
		training_row_cursor = (int*) ((int) inventory_Context.d2_TrainingRows + 0x0);
		do {
			if (*training_row_cursor != 0) {
				ch_UpdateHeldObjectAttachment((char*) (*training_row_cursor));
			}
			training_row_cursor += 0x10;
		} while ((int) training_row_cursor < ((int) inventory_Context.d2_TrainingRows + 0x800));
	}
	itoa(d2_TrainingRowCount, training_count_text, 10);
	d2_SetLabelText(scroll_count_label, training_count_text);
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
		if (CountDisplayCounters() == 0) {
			d2_DialogCloseRequested = 1;
		}
		else {
			int* q;
			ResetDisplayCounters();
			q = (int*) ((int) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots) + 0x10);
			do {
				record_index_or_result = *q;
				if (record_index_or_result != -1 && d2_GetControlValue(record_index_or_result) != 0) {
					d2_SetElementValue(*q, 0, q[8], 0, 0);
				}
				q += 0xe;
			} while ((int) q < ((int) ((Slot_778da0*) produktion_Storage.d2_StockUiSlots) + 0x390));
			q = (int*) ((int) ((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots) + 0x10);
			do {
				record_index_or_result = *q;
				if (record_index_or_result != -1 && d2_GetControlValue(record_index_or_result) != 0) {
					d2_SetElementValue(*q, 0, q[8], 0, 0);
				}
				q += 0xe;
			} while ((int) q < ((int) ((Slot_778da0*) produktion_Storage.d2_TradeCartUiSlots) + 0x1d0));
			training_row_cursor = (int*) ((int) inventory_Context.d2_TrainingRows + 0x10);
			do {
				if (training_row_cursor[-4] != 0) {
					int* q2;
					record_index_or_result = 6;
					q2 = training_row_cursor;
					do {
						if (*q2 != -1) {
							d2_SetElementValue(*q2, 0, 0, 0);
						}
						q2 += 2;
						record_index_or_result -= 1;
					} while (record_index_or_result != 0);
				}
				training_row_cursor += 0x10;
			} while ((int) training_row_cursor < (int) inventory_Context.d2_TrainingRows + 0x810);
		}
	}
	record_index_or_result = main_RunFrameLoop((void*) d2_RunEquipmentDialog, frame_loop_flags);
	if (record_index_or_result != 0) {
		goto refresh_equipment_grid;
	}
	d2_DestroyForm(dialog_id);
	d3_EndCameraAndUiMode();
}

/* --- d2_CreateItemRowControls.c --- */

/* Fonts of the windows, one per window record. */

/* ADDRESS: GOLDDETL 0x005a9790 */
/* ADDRESS: GOLDDE 0x005bb950 */
int d2_CreateItemRowControls(int row, int id, int* out, int layer)
{
	out[1] = d2_AddElementToWindow(0, row * 120, 0x74c, layer);
	out[0] = d2_AddElementToWindow(0xd, row * 120 + 5, id, layer);
	((D2_GUI_CONTROL*) d2_GuiElementTable)[out[0]].value_05c = 1;
	((D2_GUI_CONTROL*) d2_GuiElementTable)[out[0]].flags_1d0 = 3;
	out[2] = d2_CreateChildWindow(0x40, row * 120, 0xcd, 0x57, 0x10, layer);
	WINDOW_FONTS[out[2] * (D2_WINDOW_SIZE / sizeof(WINDOW_FONTS[0]))] = 0x54;
	return out[1];
}

/* --- d2_RunWorkerTrainingDialog.c --- */
#pragma intrinsic(memset)

/* SIZE 0xe */

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37[0x21];
	int x58;
	int x5c;
	int x60;
	char pad64[0xc];
	int x70;
	char pad74[0x84];
} TrainPkt;
/* SIZE 0xf8 */

typedef struct {
	unsigned char x0;
	char pad1[0x24c];
} TrainShop;
/* SIZE 0x24d */

typedef struct {
	unsigned short x0;
	char pad2[2];
	int x4;
	char pad8[0x174];
	char* x17c;
	char pad180[8];
	unsigned char x188;
	char pad189[0x93];
} TrainPlayer;
/* SIZE 0x21c */

void d2_SetElementEnabled(int, int);

void d2_InitPlayerBar(unsigned char*, int);

/* ADDRESS: GOLDTL 0x005c79a0 */
/* ADDRESS: GOLDDETL 0x005a9840 */
/* ADDRESS: GOLD 0x005bbb50 */
/* ADDRESS: GOLDDE 0x005bba00 */
void d2_RunWorkerTrainingDialog(unsigned char* obj)
{
	unsigned char _mk_53 = 0x6c;
	int _t925;
	char buf[0x800];
	TrainPkt pkt;
	int out[9];

	int btnA;
	int btnB;
	int btnC;
	int dlg;
	unsigned int start;
	int cnt2;
	int cnt3;
	int cnt6c;
	int sum;
	int i;
	double alpha;
	int hwnd;
	BUILDING_PROTOTYPE* t;
	int j;
	HE_ACTION_RECORD* p;
	ENTITY_SLOT* e;

	btnB = 0;
	btnA = 0;
	btnC &= 0;
	t = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[obj[0]];
	dlg = d2_LoadForm(0, 0, "special\\training");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x72f, 0);
	d2_SetForm(dlg, 3);
	io_AppendText((char*) (0x1a46));
	d2_InitPlayerBar(obj, 1);
	d2_SetForm(dlg, 2);
	hwnd = d2_CurrentWindowId;
	d2_CreateItemRowControls(0, 0x762, out, hwnd);
	d2_CreateItemRowControls(1, 0x763, out + 3, hwnd);
	_t925 = (int) (out + 6);
	d2_CreateItemRowControls(2, 0x764, (int*) _t925, hwnd);
	d2_SetForm(dlg, 1);
	if (!((*t).category != 4 && t->category != 0x10)) {
		d2_SetBackgroundTexture("Training_DIEB", *(int*) d2_CurrentWindow);
	}
	else {
		d2_SetBackgroundTexture("Training_SOLDAT", *(int*) d2_CurrentWindow);
	}
	*(int*) ((char*) d2_CurrentWindow + WINDOW_FADE_OFFSET) = 0;
	start = gm_GameTicks;
	if (gm_QueryEntities(*(int*) (obj + 0x5d), 2, 6, 0, 0x35) != 0) {
		btnA = 1;
	}
	if (gm_QueryEntities(*(int*) (obj + 0x5d), 2, 6, 0, 0x34) != 0) {
		btnB = 1;
	}
	if (t->category == 4) {
		if (gm_QueryEntities(*(int*) (obj + 0x5d), 2, 6, 0, 0x5d) != 0) {
			btnC = 1;
		}
	}
	else if (t->category == 0x10) {
		if (gm_QueryEntities(*(int*) (obj + 0x5d), 2, 6, 0, 0x5e) != 0) {
			btnC = 1;
		}
	}
	else {
		btnC = 1;
	}
	if (btnA) {
		d2_SetElementEnabled(out[0], 1);
	}
	else {
		d2_SetElementEnabled(out[0], 0);
	}
	if (btnB) {
		d2_SetElementEnabled(out[3], 1);
	}
	else {
		d2_SetElementEnabled(out[3], 0);
	}
	if (btnC) {
		d2_SetElementEnabled(out[6], 1);
	}
	else {
		d2_SetElementEnabled(out[6], 0);
	}
	for (;;) {
		d2_SetForm(dlg, 1);
		i = *(int*) &gm_GameTicks - start;
		alpha = (double) (unsigned int) i * 0.0013333333333333333;
		if (!(alpha < 0.4)) {
			alpha = 0.4;
		}
		*(float*) ((char*) d2_CurrentWindow + WINDOW_FADE_OFFSET) = alpha;

		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			if (CountDisplayCounters() == 0) {
				d2_DialogCloseRequested = 1;
			}
			else {
				sv_ClearObjectSelection();
			}
		}
		cnt2 = 0;
		cnt3 = 0;
		p = (HE_ACTION_RECORD*) he_StartHandlungSearch(2, 0, 0x16, 3, *(int*) (obj + 1));
		if (p != 0) {
			while (p != 0) {
				if (p->f_ac.c == 2) {
					cnt2++;
				}
				else if (p->f_ac.c == 3) {
					cnt3++;
				}
				p = (HE_ACTION_RECORD*) he_fn_Handlung();
			}
		}
		cnt6c = 0;
		p = (HE_ACTION_RECORD*) he_StartHandlungSearch(2, 0, _mk_53, 3, *(int*) (obj + 1));
		while (p != 0) {
			cnt6c++;
			p = (HE_ACTION_RECORD*) he_fn_Handlung();
		}
		hwnd = d2_CurrentWindowId;
		d2_CurrentWindowId = out[2];
		io_AppendText(("$C %i %ii %1s$A %1S"), cnt2, 0x51e, 0x1a47, 0x16b9);
		d2_CurrentWindowId = out[5];
		io_AppendText(("$C %i %ii %1s$A %1S"), cnt3, 0x51e, 0x1a47, 0x16ba);
		d2_CurrentWindowId = out[8];
		io_AppendText(("$C %i %ii %1s"), cnt6c, 0x51e, 0x1a48);
		if (d2_MouseInputTables.d2_DialogButtonAction != -1 && CountDisplayCounters() != 0) {
			for (i = 0; i < 3; i++) {
				if (out[i * 3] != -1 && d2_CurrentElementId == out[i * 3]) {
					sum = cnt2 + cnt3;
					/* the ternary keeps VC6 from strength-reducing out[i * 3] */
					if (i != 0 ? i != 1 && 1 : 0) {
						for (j = 0; j < 0x300; j++) {
							if (sum >= 3) {
								break;
							}
							if (((TrainPlayer*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].x188 != 0) {
								pkt.type = 0x6c;
								pkt.x8 = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
												  *(unsigned short*) (obj + 0x27) * 0x21c);
								pkt.xc = *(int*) (obj + 1);
								pkt.name = *(pos14_7f4c00*) &gm_ClockTimestampNow;
								pkt.x36 = 1;
								pkt.x58 = ((TrainPlayer*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].x4;
								if (sv_SelectedBuilding != 0 && *(unsigned short*) sv_SelectedBuilding != 0xfd) {
									pkt.x70 = *(int*) (sv_SelectedBuilding + 2);
								}
								else {
									pkt.x70 = -1;
								}
								he_AssignActionSlot(
									(struct BUILDING_RECORD*) obj,
									0,
									((TrainPlayer*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].x0,
									0
								);
								cm_SendCopyEntityData(&pkt);
								sum++;
							}
						}
					}
					else {
						for (j = 0; j < 0x300; j++) {
							if (((TrainPlayer*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].x188 != 0) {
								memset(&pkt, 0, sizeof(pkt));
								if (((TrainPlayer*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].x17c != 0 &&
									*((TrainPlayer*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].x17c == 0x16) {
									sum--;
								}
								if (sum >= 3) {
									sum = 4;
									break;
								}
								pkt.type = 0x16;
								pkt.x8 = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
												  gm_LocalPlayerSlot * 0x21c);
								pkt.xc = *(int*) (obj + 1);
								pkt.name = *(pos14_7f4c00*) &gm_ClockTimestampNow;
								pkt.x36 = 1;
								if (sv_SelectedBuilding != 0) {
									pkt.x60 = *(int*) (sv_SelectedBuilding + 2);
								}
								else {
									pkt.x60 = -1;
								}
								pkt.x5c = ((TrainPlayer*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].x4;
								*(char*) &pkt.x58 = (i != 0) + 2;
								he_AssignActionSlot(
									(struct BUILDING_RECORD*) obj,
									0,
									((TrainPlayer*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].x0,
									0
								);
								cm_SendCopyEntityData(&pkt);
								sum++;
							}
						}
					}
					if (sum == 0) {
						d2_ShowModalMessageBox((int) txt_TextTable.txt_TextEntries[6729], sum);
					}
					else {
						d3snd_PlayWorkerOrderVoice();
						sv_ClearObjectSelection();
						if (sum > 3) {
							io_FormatTextBuffer(buf, 0x1a4a, 3);
							d2_ShowModalMessageBox((int) buf, 0);
						}
						break;
					}
				}
			}
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1 && CountDisplayCounters() == 0) {
			for (i = 0; i < 3; i++) {
				if (out[i * 3] != -1 && d2_CurrentElementId == out[i * 3]) {
					if (i != 2) {
						int target = (i != 0) + 2;
						for (p = (HE_ACTION_RECORD*) he_StartHandlungSearch(2, 0, 0x16, 3, *(int*) (obj + 1)); p != 0;
							 p = (HE_ACTION_RECORD*) he_fn_Handlung()) {
							if (p->f_ac.u8[0] == target) {
								e = (ENTITY_SLOT*) gm_LookupEntityRecordById(p->f_b0);
								if (e != 0) {
									e->selected = 1;
								}
							}
						}
					}
					else {
						for (p = (HE_ACTION_RECORD*) he_StartHandlungSearch(2, 0, 0x6c, 3, *(int*) (obj + 1)); p != 0;
							 p = (HE_ACTION_RECORD*) he_fn_Handlung()) {
							e = (ENTITY_SLOT*) gm_LookupEntityRecordById(p->f_ac.s32);
							if (e != 0) {
								e->selected = 1;
							}
						}
					}
					break;
				}
			}
		}
		if (main_RunFrameLoop((void*) d2_RunWorkerTrainingDialog, 0x677c7) == 0) {
			d2_RestoreHudAfterDialog();
			d2_DestroyForm(dlg);
			d3_EndCameraAndUiMode();
			sv_ClearObjectSelection();
			return;
		}
	}
}

/* --- d2_RunRightClickDismissLoop.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x005c8090 */
void d2_RunRightClickDismissLoop(void)
{
retry:
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
		d2_DialogCloseRequested = 1;
	}
	if (main_RunFrameLoop((void*) d2_RunRightClickDismissLoop, 0x677c7) != 0) {
		goto retry;
	}
}
#endif

/* --- gm_SessionInitNoop.c --- */
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005c80c0 */
void gm_SessionInitNoop(void)
{
}
#endif

/* --- d2_ClearPreviewTexture.c --- */

/* ADDRESS: GOLD 0x005bc240 */
/* ADDRESS: GOLDDE 0x005bc0f0 */
/* ADDRESS: GOLDDETL 0x005a9f30 */
void d2_ClearPreviewTexture(void)
{
#ifdef REBREW_GOLD
	if (*&d2_CityMapPreviewSurface != 0) {
		d2_ReleaseSurface((D2_BMP24_SURFACE*) *&d2_CityMapPreviewSurface);
	}
	*&d2_CityMapPreviewSurface = 0;
#else
	if (*&d2_CityMapPreviewSurface != 0) {
		((void (*)(void*, int)) d2_ReleaseSurfaceGroup)((void*) *&d2_CityMapPreviewSurface, 0);
		*&d2_CityMapPreviewSurface = 0;
	}
#endif
}

/* --- d2_ChooseWappen.c --- */
#pragma intrinsic(memset)

typedef D2_RADIO_GROUP Group;
/* SIZE 0x8c */

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x4c];
	int district;
	char pad58[0x1c4];
} House5c80;

#ifdef REBREW_GOLD
int d2_AddElementToWindow(short x, short y, int a3, int win);
#else
int d2_AddElementToWindow(int x, int y, int a3, int win);
#endif

int cm_RequestSysMessage(int, void*);

/* ADDRESS: GOLDDETL 0x005a9f50 */
/* ADDRESS: GOLDDE 0x005bc110 */
void d2_ChooseWappen(void)
{
	int back;
	int grp;
	int district;
	int d;
	int btn[8];
	int ev[0x1f];
	int j;
	House5c80* me_h;
	int i;
	int b;
	int found;
	int r;

	d = d2_LoadForm(0, 0, "misc\\choosewappen");
	d2_CenterDialogWindows(d);
	d2_SetForm(d, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(d, 1);
	io_AppendText((char*) (0x85));
	d2_SetForm(d, 2);
	grp = d2_CreateRadioGroup(0);
	for (i = 0; i < 8; i++) {
		btn[i] = d2_AddElementToWindow(i * 0x30 + 10, 0x78, i + 0x59a, d2_CurrentWindowId);
		d2_AddToRadioGroup(grp, btn[i]);
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 768; j++) {
			if (((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].id != 0xffff &&
				((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].district == 0x59a - i &&
				((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].id != gm_LocalPlayerSlot &&
				(((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].type == 6 ||
				 ((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].type == 7 ||
				 ((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].type == 5)) {
				d2_SetElementEnabled(btn[i], 0);
			}
		}
	}
	d2_SetForm(d, 3);
	back = d2_GetWindowListItem(d, 3, io_AppendText((char*) (0x7f)));
	((D2_RADIO_GROUP*) ((char*) d2_FramePool.d2_RadioGroups + 0x4))[grp].sel = -1;
	d2_ResetUiInputAndBounds();
	do {
		for (i = 0; i < 8; i++) {
			b = btn[i];
			d2_SetElementEnabled(b, 1);
			for (j = 0; j < 768; j++) {
				if (((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].id != 0xffff &&
					((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].district == i + 0x59a &&
					((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].id != gm_LocalPlayerSlot &&
					(((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].type == 6 ||
					 ((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].type == 7 ||
					 ((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].type == 5)) {
					d2_SetElementEnabled(b, 0);
				}
			}
		}
		if (((D2_RADIO_GROUP*) ((char*) d2_FramePool.d2_RadioGroups + 0x4))[grp].sel != -1) {
			d2_SetElementEnabled(back, 1);
		}
		else {
			d2_SetElementEnabled(back, 0);
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION &&
			((D2_RADIO_GROUP*) ((char*) d2_FramePool.d2_RadioGroups + 0x4))[grp].sel != -1) {
			me_h = &((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot];
			district = ((D2_RADIO_GROUP*) ((char*) d2_FramePool.d2_RadioGroups + 0x4))[grp].sel + 0x59a;
			found = 0;
			cm_BeginPacketFieldDelta((char*) me_h, me_h->handle);
			cm_AppendCommandSyncField(4, 1, (char*) me_h - cm_AttrDeltaBase + 0x54, (char*) &district);
			r = ((int (*)(void)) cm_SendSetAttribute)();
			while (cm_GetCommandStatus(r) == 0) {
				cm_StepCommandQueue();
			}
			for (i = 8; i != 0; i--) {
				for (j = 0; j < 768; j++) {
					if (((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].id != 0xffff &&
						((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].district ==
							((D2_RADIO_GROUP*) ((char*) d2_FramePool.d2_RadioGroups + 0x4))[grp].sel + 0x59a &&
						((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].id != gm_LocalPlayerSlot &&
						(((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].type == 6 ||
						 ((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].type == 7 ||
						 ((House5c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].type == 5)) {
						found = 1;
					}
				}
			}
			if (found == 0) {
				d2_DialogCloseRequested = 1;
				memset(ev, 0, sizeof(ev));
				ev[0] = gm_LocalPlayerSlot;
				cm_RequestSysMessage(0xd, ev);
			}
		}
	} while (main_RunFrameLoop(d2_ChooseWappen, 0x677c7) != 0);
	d2_ClearRadioGroup(grp);
	d2_DestroyForm(d);
}

/* --- d2_RunGeldInfoDialog.c --- */
#if defined(REBREW_GOLD)

typedef struct {
	int text;
	int icon;
	char* obj;
} Row;

typedef struct {
	int f0;
	int pad4[2];
	int fc;
	int pad10[3];
} D2_GELD_INFO_TAB;
/* SIZE 0x1c */

typedef struct {
	int bar;
	int btn;
	char* e;
} D2_GELD_INFO_LINE;
/* SIZE 0xc */

D2_GELD_INFO_TAB d2_GeldInfoSlots[16];

void d2_CenterDialogWindows(int k);
int d2_SetForm(int k, int i);
void d2_InitWindowBounds(int index);
int io_AppendText(char* format_selector, ...);
void d2_CloseWindow(int index);
void d2_DestroyElement(int slot);
int he_GetActiveKrediteByBorrower(int id, char* owner, char** out);
int d2_GetFormWindow(int form_id, int window_index);
int d2_CreateWindowScrollbar(int x, int y, int owner, int other, int arg5, int* id2, int* id1, int* id3);
int d2_AddElementToWindow(short x, short y, int image, int window);

void* gm_SearchTable67(int id);
void d2_PopulateInventoryGrid(int a, D2_GELD_INFO_TAB* b, int c, int d, int e);
/* ADDRESS: GOLD 0x005bc570 */
int d2_RunGeldInfoDialog(void)
{
	int cy;
	int id2;
	int n;
	int id1;
	int id3;
	char* list[9];
	D2_GELD_INFO_LINE lines[9];
	int h;
	int i;
	int k;
	char* r;

	id1 = -1;
	id2 = -1;
	id3 = -1;
	for (k = 0; k < 16; k++) {
		d2_GeldInfoSlots[k].f0 = -1;
		d2_GeldInfoSlots[k].fc = 0;
	}
	for (k = 0; k < 9; k++) {
		lines[k].bar = -1;
		lines[k].btn = -1;
		lines[k].e = 0;
	}
	h = d2_LoadForm(0, 0, "Panel\\geld_info_2");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x1f3e));
	d2_SetForm(h, 4);
	io_AppendText((char*) (0x1f3f));
	d2_SetForm(h, 5);
	io_AppendText((char*) (0x1f40));
	d2_SetForm(h, 1);
	d2_PopulateInventoryGrid(
		((int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x178))[gm_LocalPlayerSlot * 135],
		d2_GeldInfoSlots,
		h,
		1,
		0
	);
	for (k = 0; k < 9; k++) {
		if (lines[k].bar != -1) {
			d2_CloseWindow(lines[k].bar);
			d2_DestroyElement(lines[k].btn);
			lines[k].bar = -1;
			lines[k].btn = -1;
			lines[k].e = 0;
		}
	}
	he_GetActiveKrediteByBorrower(gm_LocalPlayerSlot, 0, list);
	n = he_GetActiveKrediteByBorrower(gm_LocalPlayerSlot, 0, list);
	d2_SetForm(h, 3);
	io_AppendText(str_dollar_C);
	if (n >= 9) {
		io_AppendText((char*) (0x18cb));
	}
	cy = *(short*) (d2_FileObjTable + 0x269d8);
	d2_SetForm(h, 0);
	d2_CreateWindowScrollbar(0x215, 0x16b, d2_CurrentWindowId, d2_GetFormWindow(h, 3), 0x6a, &id2, &id1, &id3);
	for (i = 0; i < n; i++) {
		d2_SetForm(h, 3);
		lines[i].btn = d2_AddElementToWindow(
			(*(short*) ((char*) d2_CurrentWindow + 8) - cy) >> 1,
			i * 0x6a,
			0x75a,
			d2_CurrentWindowId
		);
		lines[i].bar = d2_CreateChildWindow(
			(*(short*) ((char*) d2_CurrentWindow + 8) - cy) >> 1,
			i * 0x6a + 4,
			cy,
			0x62,
			0x10,
			d2_CurrentWindowId
		);
		lines[i].e = list[i];
		((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[lines[i].bar].font = 0x56;
		((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[lines[i].bar].text_margin[0] = 0x10;
		r = gm_SearchTable67(*(int*) (lines[i].e + 0xac));
		if (r != 0) {
			io_AppendText(
				(char*) (0x1f41),
				r,
				*(int*) (lines[i].e + 0xb4),
				*(int*) (lines[i].e + 0xc0),
				lines[i].e + 0xc4
			);
		}
	}
	return h;
}
#else
typedef struct {
	int f0;
	int pad4[2];
	int fc;
	int pad10[3];
} D2_GELD_INFO_TAB;
/* SIZE 0x1c */

typedef struct {
	int bar;
	int btn;
	char* e;
} D2_GELD_INFO_LINE;
/* SIZE 0xc */

typedef struct {
	char pad[0x178];
	int f178;
	char pad17c[0xa0];
} D2_GELD_INFO_ENTITY;
/* SIZE 0x21c */

D2_GELD_INFO_TAB d2_GeldInfoSlots[16];

void d2_InitWindowBounds(int);
void d2_PopulateInventoryGrid(int, D2_GELD_INFO_TAB*, int, int, int);
void d2_CloseWindow(int);

int d2_GetFormWindow(int, int);

int d2_AddElementToWindow(int x, int y, int id, int win);
int d2_CreateChildWindow(int x, int y, int cx, int cy, int flags, int win);

/* ADDRESS: GOLDDE 0x005bc420 */
/* ADDRESS: GOLDDETL 0x005aa260 */
int d2_RunGeldInfoDialog(void)
{
	int i;
	int id2;
	int n;
	int id1;
	int id3;
	char* list[9];
	D2_GELD_INFO_LINE lines[9];
	int h;
	int k;
	int cy;
	char* r;

	id1 = -1;
	id2 = -1;
	id3 = -1;
	for (k = 0; k < 16; k++) {
		d2_GeldInfoSlots[k].f0 = -1;
		d2_GeldInfoSlots[k].fc = 0;
	}
	for (k = 0; k < 9; k++) {
		lines[k].bar = -1;
		lines[k].btn = -1;
		lines[k].e = 0;
	}
	h = d2_LoadForm(0, 0, "Panel\\geld_info_2");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x1f3e));
	d2_SetForm(h, 4);
	io_AppendText((char*) (0x1f3f));
	d2_SetForm(h, 5);
	io_AppendText((char*) (0x1f40));
	d2_SetForm(h, 1);
	d2_PopulateInventoryGrid(
		(*(int*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
			  .object_list),
		d2_GeldInfoSlots,
		h,
		1,
		0
	);
	for (k = 0; k < 9; k++) {
		if (lines[k].bar != -1) {
			d2_CloseWindow(lines[k].bar);
			d2_DestroyElement(lines[k].btn);
			lines[k].bar = -1;
			lines[k].btn = -1;
			lines[k].e = 0;
		}
	}
	he_GetActiveKrediteByBorrower(gm_LocalPlayerSlot, 0, list);
	n = he_GetActiveKrediteByBorrower(gm_LocalPlayerSlot, 0, list);
	d2_SetForm(h, 3);
	io_AppendText((char*) ((int) str_dollar_C));
	if (n >= 9) {
		io_AppendText((char*) (0x18cb));
	}
	cy = *(short*) (d2_FileObjTable + 0x269d8);
	d2_SetForm(h, 0);
	d2_CreateWindowScrollbar(0x215, 0x16b, d2_CurrentWindowId, d2_GetFormWindow(h, 3), 0x6a, &id2, &id1, &id3);
	for (i = 0; i < n; i++) {
		d2_SetForm(h, 3);
		lines[i].btn = d2_AddElementToWindow(
			(*(int*) ((char*) d2_CurrentWindow + 0xc) - cy) >> 1,
			i * 0x6a,
			0x75a,
			d2_CurrentWindowId
		);
		lines[i].bar = d2_CreateChildWindow(
			(*(int*) ((char*) d2_CurrentWindow + 0xc) - cy) >> 1,
			i * 0x6a + 4,
			cy,
			0x62,
			0x10,
			d2_CurrentWindowId
		);
		lines[i].e = list[i];
		/* both fields through one symbol: c2 chains the two stores, which issues the bar store first */
		*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[lines[i].bar].pad280[12] = 0x56;
		*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[lines[i].bar].pad14[4] = 0x10;
		r = (char*) gm_SearchTable67(*(int*) (lines[i].e + 0xac));
		if (r != 0) {
			io_AppendText(
				(char*) (0x1f41),
				r,
				*(int*) (lines[i].e + 0xb4),
				*(int*) (lines[i].e + 0xc0),
				lines[i].e + 0xc4
			);
		}
	}
	return h;
}
#endif

/* --- d2_CreateGebaeudeListPanel.c --- */
extern int d2_PlayerStatsBuildingCount;

int d2_PopulateOwnerBuildingList(unsigned short*, int, int*);

/* ADDRESS: GOLDTL 0x005c86b0 */
/* ADDRESS: GOLDDETL 0x005aa510 */
/* ADDRESS: GOLDDE 0x005bc6d0 */
int d2_CreateGebaeudeListPanel(void)
{
	int count_label_id;
	int up_button_id;
	int down_button_id;
	int h;
	unsigned short* p;

	p = (unsigned short*) &((EntityStruct*) spiel_ActorSlots.gm_EntitySlotTable)[gm_LocalPlayerSlot];
	h = d2_LoadForm(0, 0, "panel\\geb_liste_2");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0xb2));
	d2_SetForm(h, 2);
#if defined(REBREW_GOLD)
	d2_PlayerStatsBuildingCount =
		d2_PopulateOwnerBuildingList(p, 0x80, (int*) ((int) &d2_PlayerStatsBuildingCount + 0x1d60));
#elif defined(REBREW_GOLDDETL) /* GOLDDETL body pushes 0x720ea0 = &d2_PlayerStatsBuildingCount (0x71e458) + 0x2a48 */
	d2_PlayerStatsBuildingCount =
		d2_PopulateOwnerBuildingList(p, 0x80, (int*) ((int) &d2_PlayerStatsBuildingCount + 0x2a48));
#else
	d2_PlayerStatsBuildingCount =
		d2_PopulateOwnerBuildingList(p, 0x80, (int*) ((int) &d2_PlayerStatsBuildingCount + 0x35c8));
#endif
	d2_SetForm(h, 0);
	D2_WINDOW_SCROLLBAR(
		0x206,
		0x167,
		d2_CurrentWindowId,
		D2_GET_FORM_WINDOW(h, 2),
		0x40,
		&down_button_id,
		&up_button_id,
		&count_label_id
	);
	return h;
}

/* --- d2_ShowBuildingStatsDetail.c --- */

typedef struct {
	unsigned char x0;
	char pad1[0x222];
	unsigned char x223;
	char pad224[0x29];
} BldStatShop;
/* SIZE 0x24d */

/* ADDRESS: GOLDDETL 0x005aa5d0 */
/* ADDRESS: GOLDDE 0x005bc790 */
void d2_ShowBuildingStatsDetail(unsigned char* a)
{
	int st[21];
	BUILDING_PROTOTYPE* t;
	int dlg;

	t = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[a[0]];
	dlg = d2_LoadForm(0x3c, 0, "panel\\player_stats_geb_detail");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 2);
	io_AppendText("$[%1G$]", a);
	d2_SetForm(dlg, 1);
	gm_GetBuildingTypeCategory(a[0]);
	gm_CalcBuildingRoundBalance((BUILDING_RECORD*) a, gm_LocalPlayerSlot, (BALANCE*) st);
	io_AppendText((char*) (0xa3), gm_GetEntityMood(a));
	if (st[0] != 0) {
		io_AppendText((char*) (0xa4), st[0]);
	}
	if (st[2] != 0) {
		io_AppendText((char*) (0xa5), st[2]);
	}
	if (st[6] != 0) {
		io_AppendText((char*) (0xa6), t->worker_kind[0] + 0x130, st[6]);
	}
	if (st[4] + st[5] != 0) {
		io_AppendText((char*) (0xa7), st[5] + st[4]);
	}
	if (st[8] != 0) {
		io_AppendText((char*) (0xa8), st[8]);
	}
	if (st[12] != 0) {
		io_AppendText((char*) (0xa9), st[12]);
	}
	if (st[15] != 0) {
		io_AppendText((char*) (0xaa), st[15]);
	}
	if (st[13] != 0) {
		io_AppendText((char*) (0xab), st[13]);
	}
	if (st[14] != 0) {
		io_AppendText((char*) (0xac), st[14]);
	}
	if (st[19] != 0) {
		io_AppendText((char*) (0xad), st[19]);
	}
	if (st[18] != 0) {
		if (t->category == 4 || t->category == 0x10 || t->category == 0x13) {
			io_AppendText((char*) (0xb3), st[18]);
		}
		else {
			io_AppendText((char*) (0xae), st[18]);
		}
	}
	if (st[1] != 0) {
		io_AppendText((char*) (0xaf), st[1]);
	}
	if (st[20] > 0) {
		io_AppendText((char*) (0xb0), st[20]);
	}
	else if (st[20] < 0) {
		io_AppendText((char*) (0xb1), st[20] + st[18]);
	}
	if (main_RunFrameLoop((void*) d2_ShowBuildingStatsDetail, 0x677c7) != 0) {
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d2_ShowBuildingStatsDetail, 0x677c7) != 0);
	}
	d2_DestroyForm(dlg);
}

/* --- d2_RunMeisterListeDialog.c --- */
typedef struct {
	int btn;
	int bar;
	int value_text;
	int name_text;
	int value;
	unsigned char* e;
} Row5c89;
#if !defined(REBREW_GOLD)

/* SIZE 0x18 */

typedef struct {
	char pad[0x18];
	int w;
	char pad2[0x2d8];
} Font5c89;
/* SIZE 0x2f4 */

int io_AppendText(char*, ...);
int d2_GetFormWindow(int, int);

unsigned char* gm_AddObjekt(void);

int d2_AddElementToWindow(int x, int y, int id, int win);

void d2_SetElementFont(int, int);
int gm_AmountToUnits(int, unsigned char);

/* ADDRESS: GOLDDETL 0x005aa800 */
int d2_RunMeisterListeDialog(void)
{
	int n;
	char* m;
	char buf[0x100];
	int h;
	int k;
	unsigned char* e;

	n = 0;
	h = d2_LoadForm(0, 0, "panel\\meister_liste_2");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1934));
	for (k = 0; k < 128; k++) {
		((Row5c89*) inventory_Context.d2_MeisterListeRows)[k].btn = -1;
		((Row5c89*) inventory_Context.d2_MeisterListeRows)[k].bar = -1;
		((Row5c89*) inventory_Context.d2_MeisterListeRows)[k].value_text = -1;
		((Row5c89*) inventory_Context.d2_MeisterListeRows)[k].name_text = -1;
		((Row5c89*) inventory_Context.d2_MeisterListeRows)[k].value = 0;
	}
	d2_SetForm(h, 0);
	d2_CreateWindowScrollbar(
		0x206,
		0x167,
		d2_CurrentWindowId,
		d2_GetFormWindow(h, 2),
		0x3e,
		&d2_ScrollbarDownButtonId,
		&inventory_Context.d2_ScrollbarUpButtonId,
		&inventory_Context.d2_ScrollbarCountLabelId
	);
	*(int*) (((char*) d2_FramePool.d2_Windows + 0x258) + d2_CurrentWindowId * 0x3cc + 0x160) = -1;
	*(int*) (((char*) d2_FramePool.d2_Windows + 0x258) + d2_CurrentWindowId * 0x3cc + 0x164) = -1;
	d2_SetForm(h, 3);
	io_AppendText((char*) (0x1935));
	d2_SetForm(h, 4);
	io_AppendText((char*) (0x1936));
	d2_SetForm(h, 2);
	e = gm_StartFilteredEntitySearch(1, 4, gm_LocalPlayerSlot);
	if (e != 0) {
		do {
			m = gm_FindBuildingOwner((BUILDING_RECORD*) e);
			if (m != 0 && ((ENTITY_SLOT*) m)->entity_index.u16 != gm_LocalPlayerSlot) {
				d2_SetForm(h, 2);
				((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].btn =
					d2_AddElementToWindow(0, n * 0x3e, *e + 0x427, d2_CurrentWindowId);
				io_FormatTextBuffer(buf, (int) "%s~ %s", *e * 14 + TXT_BUILDING_NAMES, e + 5);
				((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].name_text =
					d2_ShowTxt(0x40, n * 0x3e + 8, buf, d2_CurrentWindowId);
				(*&(
					   (D2_CONTROL_TL*) d2_GuiElementTable
				)[((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].name_text]
					   .width) = 0xa0;
				d2_SetElementFont(((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].name_text, 0x54);
				io_FormatTextBuffer(buf, (int) "%T", ((ENTITY_SLOT*) m)->ai_spending_budget);
				((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].value_text =
					d2_ShowTxt(0x180, n * 0x3e + 0x14, buf, d2_CurrentWindowId);
				((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].bar =
					d2_AddWindowInputIcon(0xea, n * 0x3e + 0x14, 0x40, 0x40, 0x82, d2_CurrentWindowId);
				d2_SetElementValue(
					((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].bar,
					0x3e8,
					0x2328,
					gm_AmountToUnits(((BUILDING_RECORD*) e)->ai_budget_allowance, gm_ActiveTownIndex)
				);
				((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].value =
					d2_GetControlValue(((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].bar);
				((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].e = e;
				n++;
			}
			e = (unsigned char*) gm_FindNextFilteredEntity();
		} while (e != 0);
	}
	if (n == 0) {
		d2_DestroyForm(h);
		return -1;
	}
	return h;
}
#else
typedef struct {
	char pad[0x14];
	short w;
	char pad2[0x2ec - 0x16];
} Font5c89Gold;

int io_AppendText(char*, ...);
int gm_AmountToUnits(int, unsigned char);
int d2_GetControlValue(int);

/* ADDRESS: GOLD 0x005bcb10 */
/* ADDRESS: GOLDDE 0x005bc9c0 */
int d2_RunMeisterListeDialog(void)
{
	int n;
	char* m;
	char buf[0x100];
	int h;
	int k;
	unsigned char* e;

	n = 0;
	h = d2_LoadForm(0, 0, "panel\\meister_liste_2");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1934));
	for (k = 0; k < 128; k++) {
		((Row5c89*) inventory_Context.d2_MeisterListeRows)[k].btn = -1;
		((Row5c89*) inventory_Context.d2_MeisterListeRows)[k].bar = -1;
		((Row5c89*) inventory_Context.d2_MeisterListeRows)[k].value_text = -1;
		((Row5c89*) inventory_Context.d2_MeisterListeRows)[k].name_text = -1;
		((Row5c89*) inventory_Context.d2_MeisterListeRows)[k].value = 0;
	}
	d2_SetForm(h, 0);
	D2_WINDOW_SCROLLBAR(
		0x206,
		0x167,
		d2_CurrentWindowId,
		D2_GET_FORM_WINDOW(h, 2),
		0x3e,
		&d2_ScrollbarDownButtonId,
		&inventory_Context.d2_ScrollbarUpButtonId,
		&inventory_Context.d2_ScrollbarCountLabelId
	);
	*(int*) ((char*) d2_FramePool.d2_Windows + d2_CurrentWindowId * 0x3c4 + 0x160) = -1;
	*(int*) ((char*) d2_FramePool.d2_Windows + d2_CurrentWindowId * 0x3c4 + 0x164) = -1;
	d2_SetForm(h, 3);
	io_AppendText((char*) (0x1935));
	d2_SetForm(h, 4);
	io_AppendText((char*) (0x1936));
	d2_SetForm(h, 2);
	e = gm_StartFilteredEntitySearch(1, 4, gm_LocalPlayerSlot);
	if (e != 0) {
		do {
			m = gm_FindBuildingOwner((BUILDING_RECORD*) e);
			if (m != 0 && ((ENTITY_SLOT*) m)->entity_index.u16 != gm_LocalPlayerSlot) {
				d2_SetForm(h, 2);
				((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].btn =
					d2_AddElementToWindow(0, n * 0x3e, *e + 0x427, d2_CurrentWindowId);
				io_FormatTextBuffer(buf, (int) "%s~ %s", *e * 14 + 0x48e, e + 5);
				((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].name_text =
					d2_ShowTxt(0x40, n * 0x3e + 8, buf, d2_CurrentWindowId);
				((Font5c89Gold*) d2_GuiElementTable)[((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].name_text]
					.w = 0xa0;
				d2_SetElementFont(((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].name_text, 0x54);
				io_FormatTextBuffer(buf, (int) "%T", ((ENTITY_SLOT*) m)->ai_spending_budget);
				((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].value_text =
					d2_ShowTxt(0x180, n * 0x3e + 0x14, buf, d2_CurrentWindowId);
				((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].bar =
					d2_AddWindowInputIcon(0xea, n * 0x3e + 0x14, 0x40, 0x40, 0x82, d2_CurrentWindowId);
				d2_SetElementValue(
					((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].bar,
					0x3e8,
					0x2328,
					gm_AmountToUnits(((BUILDING_RECORD*) e)->ai_budget_allowance, gm_ActiveTownIndex)
				);
				((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].value =
					d2_GetControlValue(((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].bar);
				((Row5c89*) inventory_Context.d2_MeisterListeRows)[n].e = e;
				n++;
			}
			e = (unsigned char*) gm_FindNextFilteredEntity();
		} while (e != 0);
	}
	if (n == 0) {
		d2_DestroyForm(h);
		return -1;
	}
	return h;
}
#endif

/* --- d2_OpenPlayerStats.c --- */
/*
 * Scripted scene driver, one step per frame.
 *
 * Creates a script object, runs its state through 0x4693b0 and then drives
 * the three side objects through the 0x471af0 gate while the selected slot
 * at 0x102cbc0 + index * 0x8c reports a state. The object table at 0x777d14
 * (stride 0x18) is refreshed for every entry whose stored handle no longer
 * matches the live handle, and the frame is re-run while 0x5373e0 accepts
 * this function.
 */
int d2_TutorialAllowsFlag(int);

int d2_RunGeldInfoDialog(void);
int d2_CreateGebaeudeListPanel(void);
int d2_RunMeisterListeDialog(void);
void d2_SelectRadioGroup(int, int);

void d2_ScrollWindow(int, int, int);

void cm_AppendPacketFieldValue(int, int, int, int*);

void d2_ClearRadioGroup(int);

typedef struct {
	int unknown_00;
	int control;
	int unknown_08[2];
	int amount;
	int entity;
} MEISTER_LIST_ROW;

/* ADDRESS: GOLDTL 0x005c8c40 */
/* ADDRESS: GOLDDETL 0x005aaaa0 */
/* ADDRESS: GOLDDE 0x005bcc70 */
void d2_OpenPlayerStats(void)
{
	int state;
	int t1;
	int out[3];
	int delta;
	int n;
	int i;
	int gebaeude_list_panel;
	int cur;
	int h;
	int t2;
	int meister_list_form;
	int form_id;
	int radio_off;
	int radio_grp;
	int obj;
	int firstWindow;

	if (d2_TutorialAllowsFlag(0x800) == 0) {
		return;
	}
	d2_DispatchTutorialInput(0x13, 0, 0, 0);
	radio_off = 0;
	form_id = d2_LoadForm(0, 0, "Panel\\player_stats");
	d2_CenterDialogWindows(form_id);
	d2_SetForm(form_id, 0);
	d2_InitWindowBounds(*&d2_CurrentWindowId);
	d2_SetForm(form_id, 3);
	d2_CreateButtonRow(
		*&d2_CurrentWindowId,
		0,
		out,
		3,
		*(int*) ((int) txt_TextTable.txt_TextEntries + 0xff74),
		*(int*) (((int) txt_TextTable.txt_TextEntries + 0xff74) + 4),
		*(int*) (((int) txt_TextTable.txt_TextEntries + 0xff74) + 8)
	);
	firstWindow = d2_RunGeldInfoDialog();
	gebaeude_list_panel = d2_CreateGebaeudeListPanel();
	meister_list_form = d2_RunMeisterListeDialog();
	radio_grp = d2_CreateRadioGroup(3, out[0], out[1], out[2]);
	radio_off = radio_grp * 0x8c;
	*(int*) (radio_off + (unsigned long) &d2_FramePool.d2_RadioGroups) =
		*(int*) (radio_off + (unsigned long) &d2_FramePool.d2_RadioGroups) | 1;
	d2_SelectRadioGroup(radio_grp, d2_PlayerStatsActiveTab);
	if (meister_list_form == -1) {
		d2_SetElementEnabled(out[2], 0);
	}
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		state =
			*(int*) (radio_off + (unsigned long) ((List8c_102cbc8(*)[])((char*) d2_FramePool.d2_RadioGroups + 0x8)));
		if (state == 0) {
			d2_SetFormVisibility(firstWindow, 1);
			d2_SetFormVisibility(gebaeude_list_panel, 0);
			d2_SetFormVisibility(meister_list_form, 0);
		}
		else if (state == 1) {
			d2_SetFormVisibility(gebaeude_list_panel, 1);
			d2_SetFormVisibility(firstWindow, 0);
			d2_SetFormVisibility(meister_list_form, 0);
		}
		else if (state == 2) {
			d2_SetFormVisibility(meister_list_form, 1);
			d2_SetFormVisibility(gebaeude_list_panel, 0);
			d2_SetFormVisibility(firstWindow, 0);
		}
		if (firstWindow != -1) {
			d2_SetForm(firstWindow, 1);
			d2_PopulateInventoryGrid(
				*(int*) (((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x178) +
						 (*&gm_LocalPlayerSlot) * 0x21c),
				(D2_GELD_INFO_TAB*) ((int) &d2_GeldInfoSlots),
				firstWindow,
				1,
				0
			);
		}
		if (gebaeude_list_panel != -1 && *&d2_MouseInputTables.d2_DialogButtonAction != -1) {
			for (i = 0; i < d2_PlayerStatsBuildingCount; i++) {
				if (d2_CurrentElementId == *(int*) (((int) inventory_Context.d2_GebaeudeListControlIds) + i * 4)) {
					d2_SetFormControlsEnabled(form_id, 0);
#if defined(REBREW_GOLD)
					d2_ShowBuildingStatsDetail(
						(unsigned char*) ((D2_CONTROL_GOLD*) d2_GuiElementTable)[d2_CurrentElementId].associated_object
					);
#else
					d2_ShowBuildingStatsDetail((unsigned char*) (*(int*) (&((D2_CONTROL_TL*) (*(
						int*
					) &d2_GuiElementTable))[d2_CurrentElementId]
																			   .associated_object)));
#endif
					d2_SetFormControlsEnabled(form_id, 1);
					break;
				}
			}
		}
		if (meister_list_form != -1) {
			d2_SetForm(meister_list_form, 0);
			if (*&d2_MouseInputTables.d2_DialogButtonAction != -1) {
				t1 = D2_GET_FORM_WINDOW(meister_list_form, 3);
				t2 = D2_GET_FORM_WINDOW(meister_list_form, 2);
				if (d2_CurrentElementId == d2_ScrollbarDownButtonId) {
					d2_ScrollWindow(0, 0x3e, t1);
					d2_ScrollWindow(0, 0x3e, t2);
				}
				else if (d2_CurrentElementId == inventory_Context.d2_ScrollbarUpButtonId) {
					d2_ScrollWindow(0, -0x3e, t1);
					d2_ScrollWindow(0, -0x3e, t2);
				}
			}
			for (i = 0; i < 128; i++) {
				h = ((Row5c89*) inventory_Context.d2_MeisterListeRows)[i].bar;
				if (h != -1) {
					cur = d2_GetControlValue(h);
					if (((Row5c89*) inventory_Context.d2_MeisterListeRows)[i].value != cur) {
						n = gm_ConvertUnitsToAmount(
							d2_GetControlValue(((Row5c89*) inventory_Context.d2_MeisterListeRows)[i].bar),
							gm_ActiveTownIndex
						);
						obj = (int) ((Row5c89*) inventory_Context.d2_MeisterListeRows)[i].e;
						cm_BeginPacketFieldDelta((char*) obj, *(int*) (obj + 1));
						delta = *(unsigned short*) &((Row5c89*) inventory_Context.d2_MeisterListeRows)[i].e -
								*(unsigned short*) &cm_AttrDeltaBase + 0x39;
						cm_AppendPacketFieldDelta(4, 1, delta, &n);
						cm_RequestChangeAttribute();
						t2 = (int) gm_FindBuildingOwner(
							(BUILDING_RECORD*) ((Row5c89*) inventory_Context.d2_MeisterListeRows)[i].e
						);
						n = n - *(int*) (((Row5c89*) inventory_Context.d2_MeisterListeRows)[i].e + 0x39);
						cm_BeginPacketFieldDelta((char*) t2, ((ENTITY_SLOT*) t2)->entity_id.s32);
						cm_AppendPacketFieldValue(4, 1, (t2 - *(int*) &cm_AttrDeltaBase) + 0x1b8, &n);
						cm_RequestChangeAttribute();
						((Row5c89*) inventory_Context.d2_MeisterListeRows)[i].value =
							d2_GetControlValue(((Row5c89*) inventory_Context.d2_MeisterListeRows)[i].bar);
					}
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_OpenPlayerStats, 0x657c7) != 0);
	d2_PlayerStatsActiveTab =
		*(int*) (radio_off + (unsigned long) ((List8c_102cbc8(*)[])((char*) d2_FramePool.d2_RadioGroups + 0x8)));
	d2_ClearRadioGroup(radio_grp);
	d2_DestroyForm(form_id);
	if (firstWindow != -1) {
		d2_DestroyForm(firstWindow);
	}
	if (gebaeude_list_panel != -1) {
		d2_DestroyForm(gebaeude_list_panel);
	}
	if (meister_list_form != -1) {
		d2_DestroyForm(meister_list_form);
	}
	d2_DispatchTutorialInput(0x13, 0, 1, 0);
}

/* ADDRESS: GOLDTL 0x006abb00 */
int d2_InventoryPanelWindowId = 0xffffffff;

struct Ent;
struct Cmd;

unsigned int gm_LowerTargetStandingWithPeers(ENTITY_RECORD_VIEW* actor, unsigned int* request);
int gm_ObjBefriendThreeRivals(struct Ent* ent, int* arg);
int gm_ObjBoostEntityHealth(struct Ent* ent, struct Cmd* cmd);
int gm_ObjDisruptTargetRivals(ENTITY_RECORD* obj, int* arg);

#if defined(REBREW_GOLD)
int ai_PrivilegeAction33AlwaysAllowed(void);
#define OFFER_017C_CALLBACK ai_PrivilegeAction33AlwaysAllowed
#elif defined(REBREW_GOLDDETL)
int gm_AlwaysAllowSpecialObjectUse(void);
#define OFFER_017C_CALLBACK gm_AlwaysAllowSpecialObjectUse
#else
#define OFFER_017C_CALLBACK gm_AlwaysAllowSpecialObjectUse
#endif

/*
 * Special-object offer table (65 items + zero sentinel).
 *
 * Fields (Offer in offer.h):
 *   id         - A_Obj.dat object ID
 *   reuseDelay - active duration in game minutes (gm_TickStampedItems); 0 consumes on use
 *   crimeKind  - gm_LawEntries index for gm_TryRecordCrime (-1 = legal)
 *   aiWeight   - AI desire multiplier (ai_RunUseObject*)
 *   flags      - entity +0x1ec bit blocking repeat use (bits 15 and 25 unused)
 *   run        - effect callback (0 = passive/timed effect only)
 *   textId     - use-prompt text ID (d2_ConfirmUseObjekt; result text is textId + 1)
 *   level      - item tier (1..6)
 */
#define ONCE 0
#define MINS(m) (m)
#define HRS(h) ((h) * 60)
#define DAYS(d) ((d) * 24 * 60)

#define CRIME_NONE (-1)
#define CRIME_PAMPHLET 3    /* law 3: HE_PAMPHLET (he_events.c) */
#define CRIME_PARFUEM 17    /* law 0x11: perfumes (ai_ScoreUseParfuem) */
#define CRIME_TRANK 18      /* law 0x12: potions (ai_ScoreUseTrank) */
#define CRIME_SABOTAGE 24   /* law 0x18: HE_SABOTAGE (he_actions.c) */
#define CRIME_VERFLUCHEN 28 /* law 0x1c: Verfluchen / action 0x9d (he_zigeuner.c) */

#define NO_FLAG 0u
#define FLAG(bit) (1u << (bit))
#define NO_EFFECT 0

/* ADDRESS: GOLDTL 0x006abb08 */
/* ADDRESS: GOLD 0x0062c420 */
/* ADDRESS: GOLDDETL 0x006556d8 */
/* ADDRESS: GOLDDE 0x0062c420 */
Offer gm_SpecialObjectOffers[66] = {
	/* Building line 0x29..0x2b (spiel_data.c). */
	/* Ansehen: office lvl 1..3 favor +10. */
	{0x0155, DAYS(3), CRIME_NONE, 2.0f, NO_FLAG, NO_EFFECT, 0x101a, 1},
	/* Ansehen: office lvl 4..7 favor +10. */
	{0x0157, DAYS(3), CRIME_NONE, 3.0f, NO_FLAG, NO_EFFECT, 0x101e, 2},
	/* Ansehen: office lvl 8..9 favor +7. */
	{0x0159, DAYS(3), CRIME_NONE, 4.0f, NO_FLAG, NO_EFFECT, 0x1022, 3},
	/* Sicherheit: skill 3 +1/6. */
	{0x015a, DAYS(3), CRIME_NONE, 4.0f, NO_FLAG, NO_EFFECT, 0x1024, 3},

	/* Building line 0x32..0x34 (spiel_data.c). */
	/* APS: +1 AP/round. */
	{0x015b, DAYS(4), CRIME_NONE, 3.0f, NO_FLAG, NO_EFFECT, 0x1026, 1},
	/* Sicherheit: cancels and blocks HE_PAMPHLET. */
	{0x015c, DAYS(3), CRIME_NONE, 2.5f, NO_FLAG, gm_ObjTriggerAction0x35, 0x1028, 1},
	/* Ansehen: office lvl 1..3 favor +10. */
	{0x015d, DAYS(5), CRIME_NONE, 2.5f, NO_FLAG, NO_EFFECT, 0x102a, 2},
	/* Ansehen: office lvl 4..7 favor +8. */
	{0x015f, DAYS(4), CRIME_NONE, 2.5f, NO_FLAG, NO_EFFECT, 0x102e, 3},

	/* Building line 0x2f..0x31 (spiel_data.c). */
	/* Military: halves worker level in target own building. */
	{0x0161, ONCE, CRIME_NONE, 2.0f, FLAG(0), gm_ObjHalveWorkerLevel, 0x1032, 1},
	/* Dynastie: Spinning Top (child skill 1). */
	{0x0162, ONCE, CRIME_NONE, 1.0f, FLAG(1), gm_BoostEntitySkill1, 0x1034, 1},
	/* Dynastie: Stone Soldier (child skill 3). */
	{0x0163, ONCE, CRIME_NONE, 1.0f, FLAG(2), gm_BoostEntitySkill3, 0x1036, 2},
	/* Dynastie: Slate Board (child skill 4). */
	{0x0164, ONCE, CRIME_NONE, 1.0f, FLAG(3), gm_BoostEntitySkill4, 0x1038, 2},
	/* Ansehen: office lvl 8..9 favor +7. */
	{0x0165, DAYS(3), CRIME_NONE, 5.0f, NO_FLAG, NO_EFFECT, 0x103a, 3},
	/* Ansehen: office lvl 8..9 favor +15. */
	{0x0166, DAYS(1), CRIME_NONE, 1.0f, NO_FLAG, NO_EFFECT, 0x103c, 3},

	/* Building line 0x14..0x16 (spiel_data.c). */
	/* Dynastie/Ansehen: Poem (+25 opposite-gender favor). */
	{0x0167, ONCE, CRIME_NONE, 2.0f, FLAG(4), gm_ObjGrantAffinity25, 0x103e, 1},
	/* Gemeinheit: Hasstirade / Tirade of Hatred (-40 mutual favor). */
	{0x0169, ONCE, CRIME_PAMPHLET, 6.0f, FLAG(5), (OfferEffect) gm_ObjLowerMutualAffinity, 0x1042, 2},
	/* Bildung: +1 random skill. */
	{0x0168, ONCE, CRIME_NONE, 2.5f, FLAG(6), gm_ObjBoostOneSkill, 0x1040, 1},
	/* Gemeinheit: Brief_aus_Rom / Letter from Rome (-20 favor with 3 office holders). */
	{0x016a, ONCE, CRIME_PAMPHLET, 3.5f, FLAG(7), (OfferEffect) gm_LowerTargetStandingWithPeers, 0x1044, 2},
	/* Ansehen: +7 favor from own workers. */
	{0x016b, DAYS(3), CRIME_NONE, 3.0f, NO_FLAG, NO_EFFECT, 0x1046, 3},
	/* Bildung: +2 random skills. */
	{0x016c, ONCE, CRIME_NONE, 3.8f, FLAG(8), gm_ObjBoostTwoSkills, 0x1048, 3},

	/* Building line 0x21..0x23 (spiel_data.c; law 0x11 Parfuem). */
	/* Sicherheit: 1.5x duel hit chance. */
	{0x016f, DAYS(1), CRIME_PARFUEM, 1.5f, NO_FLAG, NO_EFFECT, 0x104e, 2},
	/* Gemeinheit: Blume_der_Zwietracht / Bloom of Discord (-25 mutual favor). */
	{0x016d, ONCE, CRIME_PARFUEM, 2.0f, FLAG(18), gm_ObjCreateMutualRivalry, 0x104a, 1},
	/* Dynastie/Ansehen: Musk Scent (+20 favor with 3 opposite-gender). */
	{0x0170, ONCE, CRIME_PARFUEM, 1.5f, FLAG(9), gm_ObjBefriendThreeRivals, 0x1050, 2},
	/* Sicherheit (ai_StartUseObjectSicherheit). */
	{0x0171, DAYS(1), CRIME_PARFUEM, 1.5f, NO_FLAG, NO_EFFECT, 0x1052, 3},

	/* Building line 0x17..0x19 (spiel_data.c). */
	/* APS: +2 AP. */
	{0x0173, ONCE, CRIME_TRANK, 1.0f, FLAG(10), gm_ObjGrant2ActionPoints, 0x1056, 1},
	/* Unversehrtheit: Lebenselexir (+10% health on >= 0.66 roll). */
	{0x0175, ONCE, CRIME_TRANK, 4.0f, FLAG(11), gm_ObjBoostEntityHealth, 0x105a, 2},
	/* Gemeinheit: Kroetenschleim / Toad Slime (action 0x76 smoke, target affliction). */
	{0x0177, HRS(3), CRIME_SABOTAGE, 1.2f, FLAG(12), gm_ObjInflictTargetAffliction, 0x105e, 3},
	/* Gemeinheit: Unkendunk / Stink Bomb (halves target building output). */
	{0x0178, HRS(3), CRIME_SABOTAGE, 1.9f, FLAG(13), gm_UseSmokeOrUnkendunkEffect, 0x1060, 3},

	/* Building line 0x35..0x37 (spiel_data.c; law 0x12 Trank). */
	/* Gemeinheit: Starkbier / Strong Beer (skills 3, 2 -1/6 for 24h). */
	{0x017b, DAYS(1), CRIME_TRANK, 1.5f, FLAG(14), gm_UseSkillModifier82Stats3And2, 0x1066, 2},
	/* Sicherheit: blocks attack/robbery events (23h 20m, literally 1400 min). */
	{0x017c, MINS(1400), CRIME_TRANK, 1.5f, NO_FLAG, OFFER_017C_CALLBACK, 0x1068, 2},
	/* Gemeinheit: Schaedelbrand / Skullfire (skill 0 -1/6, skill 4 -1/3 for 24h). */
	{0x017d, DAYS(1), CRIME_TRANK, 1.5f, FLAG(16), gm_UseSkillModifier82Stats0And4, 0x106a, 3},
	/* Unversehrtheit: reduces first affliction bitfield at entity +0x2c. */
	{0x017e, ONCE, CRIME_TRANK, 1.5f, FLAG(17), gm_ObjCureFirstAffliction, 0x106c, 3},

	/* Graveyard line 0x48..0x4a (spiel_data.c). */
	/* Ansehen: +25 same-gender favor. */
	{0x0229, ONCE, CRIME_NONE, 1.5f, FLAG(19), gm_ObjBefriendSameGender, 0x106e, 1},
	/* Sicherheit: halves crime-report chance (gesetz.c). */
	{0x022a, DAYS(2), CRIME_NONE, 1.5f, NO_FLAG, NO_EFFECT, 0x1070, 1},
	/* Gemeinheit: Dunkler_Verfall / Powder of Dark Decline (skill 3 -0.35 for 48h). */
	{0x022c, DAYS(2), CRIME_NONE, 1.5f, NO_FLAG, gm_UseSkillModifier82Stats3And5, 0x1074, 2},
	/* Sicherheit: Nekromantenrobe / Necromancer's Robe (trial acquittal/sentence bonus). */
	{0x022e, DAYS(1), CRIME_NONE, 1.5f, NO_FLAG, NO_EFFECT, 0x1078, 3},
	/* Gemeinheit: Hexerdokument_I / Sorcerer's Document I (1 random crime on target). */
	{0x022b, ONCE, CRIME_NONE, 1.5f, FLAG(20), gm_ObjTriggerRandomCrime, 0x1072, 2},
	/* Gemeinheit: Hexerdokument_II / Sorcerer's Document II (2 random crimes on target). */
	{0x022d, ONCE, CRIME_NONE, 1.5f, FLAG(21), gm_ObjTriggerMultiCrimes, 0x1076, 3},

	/* Building line 0x4e..0x50 (spiel_data.c). */
	/* Bildung: skills 0, 4 +1/6 and skills 3, 2 -1/6 for 24h. */
	{0x0297, DAYS(1), CRIME_NONE, 1.5f, NO_FLAG, gm_ObjAdjustSkills, 0x107a, 1},
	/* Sets building +0x5a bit 0x1000. */
	{0x0298, ONCE, CRIME_NONE, 1.5f, FLAG(22), gm_ObjSetBuildingFlag0x1000, 0x107c, 1},
	/* Grants trade delivery to any building (inventory.c; 1.5h). */
	{0x0299, MINS(90), CRIME_NONE, 1.5f, NO_FLAG, NO_EFFECT, 0x107e, 2},
	/* Gemeinheit: Dornroeschenspindel / Sleeping Beauty Spindle (target +0x1cc bit 0x400000). */
	{0x029a, DAYS(1), CRIME_NONE, 1.5f, NO_FLAG, gm_ObjSetEntityFlag0x400000, 0x1080, 2},
	/* Timed passive item (3d). */
	{0x029b, DAYS(3), CRIME_NONE, 1.5f, NO_FLAG, NO_EFFECT, 0x1082, 3},
	/* Gemeinheit: Voodoopuppe / Voodoo Doll (action 0xa3: 4x AP drain). */
	{0x029c, DAYS(1), CRIME_VERFLUCHEN, 1.5f, NO_FLAG, gm_ObjSendTargetMsg0xa3, 0x1084, 3},

	/* Building line 0x51..0x53 (spiel_data.c). */
	/* Sets building +0x5a bit 0x2000. */
	{0x02b2, ONCE, CRIME_NONE, 1.5f, FLAG(24), gm_ObjSetBuildingFlag0x2000, 0x1086, 1},
	/* Sicherheit: -25% illness chance (he_events.c). */
	{0x02b3, DAYS(2), CRIME_NONE, 1.5f, NO_FLAG, NO_EFFECT, 0x1088, 1},
	/* Sicherheit: halves AP loss on failed action (he_actions.c). */
	{0x02b4, DAYS(5), CRIME_NONE, 1.5f, NO_FLAG, NO_EFFECT, 0x108a, 2},
	/* Sicherheit: -25% duel damage taken (cutscene.c). */
	{0x02b5, DAYS(6), CRIME_NONE, 1.5f, NO_FLAG, NO_EFFECT, 0x108c, 2},
	/* Ansehen: +5 favor with office/guild holders (spiel.c). */
	{0x02b6, DAYS(3), CRIME_NONE, 1.5f, NO_FLAG, NO_EFFECT, 0x108e, 3},
	/* Bildung: action 0xa4 random item/skill/gold reward. */
	{0x02b7, DAYS(3), CRIME_NONE, 1.5f, NO_FLAG, gm_ObjSendMsg0xa4, 0x1090, 3},

	/* Alchemy / seance items (ai_StartAlchemistryItems, d2_RunSeance; levels 4..6). */
	/* Sets target +0x1cc bit 0x100000 (-3 AP next round). */
	{0x02b8, ONCE, CRIME_NONE, 1.5f, FLAG(23), gm_ObjSetEntityFlag0x100000, 0x1092, 4},
	/* +25% combat damage (cut_combat.c). */
	{0x02b9, DAYS(1), CRIME_NONE, 1.5f, NO_FLAG, NO_EFFECT, 0x1094, 4},
	/* +25% worker productivity (he_core.c). */
	{0x02ba, DAYS(1), CRIME_TRANK, 1.5f, NO_FLAG, NO_EFFECT, 0x1096, 4},
	/* Drains target random skill by 21. */
	{0x02bb, ONCE, CRIME_NONE, 1.5f, FLAG(26), gm_ObjDrainRandomSkill, 0x1098, 4},
	/* Damages workers and owner favor at target building. */
	{0x02bc, ONCE, CRIME_NONE, 1.5f, FLAG(27), gm_ObjSabotageBuildingHealth, 0x109a, 4},
	/* Force-sells 10..30% of target building stock. */
	{0x02bd, ONCE, CRIME_NONE, 1.5f, FLAG(28), gm_ObjForceSellBuildingStock, 0x109c, 5},
	/* +0.2 office-vote favor bonus (ai_privilegien.c). */
	{0x02be, DAYS(1), CRIME_PARFUEM, 1.5f, NO_FLAG, NO_EFFECT, 0x109e, 5},
	/* Hurts target health and shifts favor with 3 office holders. */
	{0x02bf, ONCE, CRIME_PARFUEM, 1.5f, FLAG(29), gm_ObjDisruptTargetRivals, 0x10a0, 5},
	/* Blocks sabotage and attack, costs attacker 1 AP (he_actions.c). */
	{0x02c0, DAYS(2), CRIME_PARFUEM, 1.5f, NO_FLAG, NO_EFFECT, 0x10a2, 5},
	/* Spends 3 AP now for +6 AP next round (main_loop.c). */
	{0x02c1, DAYS(1), CRIME_TRANK, 1.5f, NO_FLAG, gm_ObjSpendThreeActionPoints, 0x10a4, 5},
	/* Sets target +0x1cc bit 0x200000. */
	{0x02c2, ONCE, CRIME_NONE, 1.5f, FLAG(30), gm_ObjSetEntityFlag0x200000, 0x10a6, 6},
	/* Blocks target character via cm_SendBlockCharacter. */
	{0x02c3, ONCE, CRIME_NONE, 1.5f, FLAG(31), gm_ObjApplyAction0x5b, 0x10a8, 6},
	/* Antidote: halves skill debuffs, mitigates 0x177/0x2c3 and +0x1cc bit 0x100000. */
	{0x02c4, DAYS(2), CRIME_NONE, 1.5f, NO_FLAG, NO_EFFECT, 0x10aa, 6},
	/* Doubles social/pamphlet/crime-document effects (he_events.c, useobject.c). */
	{0x02c5, DAYS(2), CRIME_NONE, 1.5f, NO_FLAG, NO_EFFECT, 0x10ac, 6},
	/* Halves indulgence (Ablass) cost (produktion.c, ai_methoden.c). */
	{0x02c6, DAYS(1), CRIME_TRANK, 1.5f, NO_FLAG, NO_EFFECT, 0x10ae, 6},

	/* Zero sentinel terminating gm_LookupSpecialObject scans. */
	{0x0000, ONCE, CRIME_NONE, 0.0f, NO_FLAG, NO_EFFECT, 0x0000, 0},
};
#undef NO_EFFECT
#undef FLAG
#undef NO_FLAG
#undef CRIME_VERFLUCHEN
#undef CRIME_SABOTAGE
#undef CRIME_TRANK
#undef CRIME_PARFUEM
#undef CRIME_PAMPHLET
#undef CRIME_NONE
#undef DAYS
#undef HRS
#undef MINS
#undef ONCE
#undef OFFER_017C_CALLBACK

/* ADDRESS: GOLDTL 0x006ac240 */
/* ADDRESS: GOLD 0x0062cb58 */
/* ADDRESS: GOLDDETL 0x00655e10 */
/* ADDRESS: GOLDDE 0x0062cb58 */
int gm_SpecialObjectOfferCount = sizeof(gm_SpecialObjectOffers) / sizeof(gm_SpecialObjectOffers[0]);

/* Unreferenced 9x9 modifier table present in all 4 client originals. */
signed char gm_SpecialObjectModifierTable[9][9] = {
	{0, 0, -1, 0, 1, 1, -1, 1, -1},
	{-1, 0, 0, 1, 2, 0, -1, 1, -1},
	{-1, 1, -1, 0, 3, 1, 0, 0, -1},
	{-1, 1, -1, 1, 4, 0, -1, 0, 0},
	{-1, 1, 0, 1, 5, 0, 0, 0, 0},
	{0, 1, -1, 0, 6, 1, 0, 0, 0},
	{0, 0, 0, -1, 7, 0, 1, 1, 0},
	{0, 0, 0, 0, 8, 1, 0, 1, -1},
	{0, 0, 0, 0, 8, 1, 1, 1, 1},
};
