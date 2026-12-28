/* clang-format off */
#include <stdio.h>
#include "Units/units_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/DieGildeAddOn/game/gv_slot_entry.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_89.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_message_88.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d3/d3_object.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gauge_calls.h"
#include "Develop/Units/d2.v1/d2_window.h"
#endif
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */

#if defined(REBREW_GOLD)
#define HIRE_ROW_LIMIT rowCount
#define HIRE_WIDTH(n) (((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[(n)].width)
#define HIRE_HEIGHT(n) (((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[(n)].height)
#define HIRE_SCROLL(n) (((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[(n)].scroll)
#define CARD_SCROLL_POSITION_BASE ((int) d2_FramePool.d2_Windows + 0x248)
#define CARD_WINDOW_HEIGHT_BASE ((int) d2_FramePool.d2_Windows + 0xa)
#define CARD_WINDOW_STRIDE 0x3c4
#define CARD_ROW_HEIGHT(w) (*(short*) ((w) * CARD_WINDOW_STRIDE + CARD_WINDOW_HEIGHT_BASE))
#define CARD_WINDOW_WIDTH(w)                                                                                           \
	(*(short*) ((w) * CARD_WINDOW_STRIDE + (int) ((s_1015f4c*) ((char*) &d2_FramePool.d2_Windows + 0xc))))
#define CARD_CONTROL_WIDTH(id) (((D2_CONTROL_TL_d2_RenderCandidateStatCards*) d2_GuiElementTable)[id].width)
#else
#define HIRE_ROW_LIMIT count
#define HIRE_WIDTH(n) (*(int*) ((n) * 0x3cc + (char*) ((char*) &d2_FramePool.d2_Windows + 0xc)))
#define HIRE_HEIGHT(n) (*(int*) ((n) * 0x3cc + (char*) ((char*) &d2_FramePool.d2_Windows + 0xc) + 4))
#define HIRE_SCROLL(n) (*(unsigned int*) ((n) * 0x3cc + (char*) ((char*) &d2_FramePool.d2_Windows + 0xc) + 0x24c))
#define D2_CONTROL_TL_d2_RenderCandidateStatCards D2_CONTROL_TL
#define CARD_SCROLL_POSITION_BASE ((int) ((D2_WIN*) (&d2_FramePool.d2_Windows)) + 0x258)
#define CARD_WINDOW_HEIGHT_BASE ((int) ((Win_1015f40*) (&d2_FramePool.d2_Windows)) + 0x10)
#define CARD_WINDOW_STRIDE 0x3cc
#define CARD_ROW_HEIGHT(w) (*(int*) ((w) * CARD_WINDOW_STRIDE + CARD_WINDOW_HEIGHT_BASE))
#define CARD_WINDOW_WIDTH(w)                                                                                           \
	(*(int*) ((w) * CARD_WINDOW_STRIDE + (int) ((s_1015f4c*) ((char*) &d2_FramePool.d2_Windows + 0xc))))
#define CARD_CONTROL_WIDTH(id)                                                                                         \
	(*(int*) (((char*) &((D2_CONTROL_TL_d2_RenderCandidateStatCards*) d2_GuiElementTable)[id].width)))
#define D2_CONTROL_TL_d2_RefreshRentAGraveOptions D2_CONTROL_TL
#endif
#define HIRE_CONTROL_WIDTH(n) (((D2_CONTROL_TL*) d2_GuiElementTable)[(n)].width)
/* The reference frame keeps EBP; /O2 /Gd omits the frame pointer, so restore
 * it here instead of overriding the locked CFLAGS. */

#if defined(REBREW_GOLD)
/* Gold view of a control record; the member names follow the T&L record. */
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width; /* 0x014 */
	char pad16[0x28 - 0x16];
	int value_038; /* 0x028 */
	int value_03c; /* 0x02c */
	char pad30[0x4c - 0x30];
	int value_05c; /* 0x04c */
	char pad50[0x5c - 0x50];
	int value_06c; /* 0x05c */
	char pad60[0x1c0 - 0x60];
	int flags_1d0; /* 0x1c0 */
	char pad1c4[0x2e8 - 0x1c4];
	void* associated_object; /* 0x2e8 */
} D2_CONTROL_TL;

#endif
/* SIZE 0x2ec */
typedef struct SlotItem {
	int id;
	int flag;
} SlotItem;

typedef struct DialogEntry {
	int btn; /* 0x00 focus widget handle */
	SlotItem* item;
	int id;
	unsigned char kind;
	char pad_0d[3];
} DialogEntry;

/* SIZE 0x10 */
typedef struct DialogRow {
	int btn; /* 0x00 focus widget handle */
	char* item;
	int id;
} DialogRow;

/* SIZE 0x0c */
/* State of the picker, filled by the three populate functions. */
typedef struct DialogState {
	int handle; /* 0x000 */
	int title_window;
	int slot; /* 0x008 */
	int trade_window;
	int font;  /* 0x010 */
	int owner; /* 0x014 */
	int trade_scrollbar;
	int detail_window;
	int ids[4];              /* 0x020 */
	int type;                /* 0x030 */
	DialogEntry entries[16]; /* 0x034 */
	int selected;            /* 0x134 */
	int button;              /* 0x138 */
	DialogRow rows[8];       /* 0x13c */
	int row;                 /* 0x19c */
} DialogState;

/* SIZE 0x1a0 */
/* A chosen object with its id. */
typedef struct {
	char* item;
	int id;
} PickRef;

typedef struct {
	PickRef first;      /* 0x00 building slot */
	unsigned char kind; /* 0x08 slot index of the first object */
	char pad09[3];
	PickRef second; /* 0x0c hire candidate, or none with id -1 */
} PickResult;

#if defined(REBREW_GOLD)
typedef struct SpinWindow {
	int scroll_position;
	char pad_04[24];
	int scroll_step;
	char pad_20[932];
} SpinWindow;

typedef struct D2_CONTROL_TL_d2_RenderCandidateStatCards {
	char pad00[0x14];
	short width;
	char pad16[0x4c - 0x16];
	int value_05c;
	char pad50[0x5c - 0x50];
	int value_06c;
	char pad60[0x1c0 - 0x60];
	int flags_1d0;
	char pad1c4[0x2ec - 0x1c4];
} D2_CONTROL_TL_d2_RenderCandidateStatCards;

#endif
/* SIZE 0x2f4 */
struct gadget {
	char pad0[0x38];
	int focus;
	int hot;
	char pad40[0x1c];
	int visible;
	char pad60[0x170];
	int mode;
	char pad1d4[0x11c];
	char* image;
};

/* SIZE 0x41 */
struct icon {
	char pad[0x41];
};

#if defined(REBREW_GOLD)
typedef struct D2_CONTROL_TL_d2_RefreshRentAGraveOptions {
	char pad00[0x28];
	int value_038;
	int value_03c;
	char pad30[0xc];
	int disabled;
	char pad40[0xc];
	int value_05c;
	char pad50[0x1c0 - 0x50];
	int flags_1d0;
	char pad1c4[0x2e8 - 0x1c4];
	void* associated_object;
} D2_CONTROL_TL_d2_RefreshRentAGraveOptions;

#endif
typedef struct {
	int x0;
	char pad4[0x14];
	int x18;
	int* x1c;
	int x20;
	unsigned char x24;
} Req;

struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	pos14_7f4c00 when;
	unsigned char code;
	char pad37;
	int field;
	char pad3c[0x20];
	int who;
	unsigned char slot;
	char pad61[0x97];
};

typedef struct {
	int* x0;
	int x4;
	unsigned char x8;
	int* xc;
	int x10;
} Req_d2_ShowFriedhofGehilfenDialog;

/* SIZE 0xf8 */
typedef struct {
	char pad0[4];
	unsigned char kind; /* +0x04 */
	char pad5[3];
	unsigned int owner; /* +0x08 */
	unsigned int self;  /* +0x0c */
	char pad10[0x18];
	int date0;            /* +0x28 */
	int date1;            /* +0x2c */
	int date2;            /* +0x30 */
	unsigned short date3; /* +0x34 */
	unsigned char flag;   /* +0x36 */
	char pad37;
	unsigned int list[4]; /* +0x38 */
	char pad48[0x10];
	unsigned short good; /* +0x58 */
	char pad5a[0x9e];
} RAW_MAT_SEARCH_REQ;

struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x1c4];
	unsigned char flags;
	char pad1cd[0x4f];
};

/* SIZE 0x44 */
struct rec44 {
	int v[0x11];
};

/* SIZE 0x58 */
struct result {
	int kind;
	int cost;
	int f8;
	unsigned char fc;
	char padd[3];
	int f10;
	struct rec44 rec;
};

typedef struct {
	char pad0[9];
	unsigned char b9;
	char pada[0x164 - 0xa];
	unsigned char b164;
	char pad165[0x21c - 0x165];
} d2_RunSeance_Ent;

typedef struct {
	char pad[0x48];
	int x48;
	int x4c;
} S58;

typedef struct house_d2_RunSeanceTreasureDialog house_d2_RunSeanceTreasureDialog;

/* SIZE 0x21c */
struct house_d2_RunSeanceTreasureDialog {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x214];
};

/* SIZE 0x10 */
struct offer {
	int id;
	int taken;
	int pad8;
	int padc;
};

/* SIZE 0xc */
struct level {
	int n;
	int total;
	int x;
};

typedef struct {
	int v[0x11];
} SEANCE_TARGET_REC;

typedef struct {
	int kind;
	int cost;
	int f8;
	unsigned char fc;
	char padd[3];
	int f10;
	SEANCE_TARGET_REC rec;
} Result_58ee70;

typedef struct {
	int dlg;
	int w1;
	int w2;
	int w3;
	int w4;
	int w5;
	int w6;
	char* rec;
	int rec_id;
	unsigned char rec_state;
	char pad25[3];
	char entries[0x60];
	int selected;
} Dialog_58ee70;

typedef struct F8 {
	int mask;
	int b;
} F8;

struct f8_s {
	int mask;
	int b;
};

struct entry_s {
	unsigned char data[0x21c];
};

struct msg_s {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	pos14_7f4c00 when;
	unsigned char code;
	char pad37;
	int f_38;
	char pad3c[0x1c];
	int f_58;
	int f_5c;
	int f_60;
	int f_64;
	char pad68[0x90];
};

struct hand_s {
	unsigned char pad[0x16c];
	void* a16c;
	void* a170;
};

typedef struct PickResult_d2_RunLiegeplanDialog PickResult_d2_RunLiegeplanDialog;

typedef struct View {
	int x0;
	char pad4[0x18];
	int x1c;
	int x20;
	unsigned char x24;
	char pad25[0x67];
} View;

typedef struct Elem {
	int kind;
	char pad[0x10];
} Elem;

typedef struct PickResult_d2_StartGrabpflege PickResult_d2_StartGrabpflege;

typedef struct PickResult_d2_OpenFriedhofGehilfenDialog PickResult_d2_OpenFriedhofGehilfenDialog;

struct D2_DEATH_PACT_MSG {
	char pad0[4];
	unsigned char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 stamp;
	unsigned char b36;
	char pad37;
	int f38;
	char pad3c[0x1c];
	int f58;
	char pad5c[0x9c];
};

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
	char pad64[0x94];
} Packet;

void d2_SetElementFont(int, int);
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void d2_SetOverlayAnimation(int, int);
void d2_SetFormVisibility(int, int);

#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
void* gv_FindSlotEntryFiltered(
	void* predicate_context,
	void* building_record,
	void* slot_cursor,
	int (*predicate)(void*, void*),
	int kind
);
#else
int d2_AddElementToWindow(int, int, int, int);
void* gv_FindSlotEntryFiltered(void*, void*, void*, void*, int);
#endif
void gv_SendSetGraveOwner(int, int, int, int);
int gm_CheckEntityStock(void*, int, char);
int gv_SendMoveSlotEntry(void*, int, char*, int, int, int);
int d2_ShowModalMessageBox(char*, int);
void d2_CreateButtonRow(int, int, int*, int, ...);
int gv_RequestRentGrave(ENTITY_RECORD*, char*, int, int, int);
void d2_ShowGreenMessageBox(int, int, int);
void d2_InitPlayerBar(char*, int);
int cm_SendCopyEntityData(void*);
int gv_CanHireGraveyardWorker(int, int*);
char* cm_GetCommandResult(int);
int evt_LoadGfxScript(char*);
void evt_CallScriptFunction(int, int, char*);
int gm_QueryEntities(int, int, ...);
int d2_CheckOwnerBlocked(int);
int he_StartHandlungSearch(int, int, int, int, int);
int he_fn_Handlung(void);
void d2_ResetBuildingUiSlots(void);
void d2_SetControlText(int, int);
void d2_SyncWareProduktionSlotGrid(int, int);
void d2_RefreshWorkshopInventoryGrids(int, int, int, int);

#if defined(REBREW_GOLD)
#endif
void d3snd_QueueSound(int, int, char*, int, int);
int d2_RunCityScrollMapDialog(int, int*, int, int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);

#if !defined(REBREW_GOLD)
void d2_SetValueGaugeLabel(int, int);
#endif
int d2_CheckActionBlocker(int, int);
char* gm_FindOrAllocHeadSet(int, int);
void evt_RunScriptLine(int, char*);
int sb_IsSamplePlaying(int);
unsigned short gm_RandomMod(int);
unsigned short* gm_FindMostWantedCrimeTarget(void* actor, int cap, int* out, int* out_count);
float gm_RandomFloat01(void);
void gm_IncreaseEntityStat(ENTITY_RECORD*, int);
void cm_RequestMoveCredits(int, int, unsigned char, int);
void evt_RequestScriptExit(char*);
void gm_CheckEntityObjectSlots(ENTITY_RECORD*, int, struct offer*, struct level*);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int d3snd_PlaySoundEffect(int, int, char*, int);
void cm_RequestChangeBits(int, int, int, int, int);
void gm_ModifyHealth(int, int);
int gm_SameEntityId(void);
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
extern int gm_AllEntitiesControllable;
int RegisterStatusText(char*, int, int);
void d2_OpenTransportPanel(int);
void* d2_OpenTargetPicker(void*, char*, int, int);
/* SIZE 0x8 */
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
int gv_FindEntityGraveSlot(int a, unsigned char** out1, void** out2);
int d2_ShowFriedhofGehilfenDialog();
extern void d2_RunFriedhofKapelleMenu(char* e);
unsigned int d2_RunProduktionDialog();
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
void d2_OpenMeisterbriefDialog(char*);
int gm_GetSeason(pos14_7f4c00*);
int gm_MapBuildingCatToGuildSlot(int);
char* gm_FindBuildingOwner(int);
int evt_FindScriptById(int);

#if !defined(REBREW_GOLD)
void d2_PopulateBuildingSlotList(char* building, DialogState* st, unsigned int type);
#endif

unsigned int d3_FriedhofChatLastTick = 0xffffffff;
const int d2_GraveSlotIconIds[4] = {725, 728, 732, 736};
const int d2_GraveyardActiveSlotIcons[4] = {2010, 2011, 2012, 2013};
const int he_GraveSlotTextIds[4] = {3476, 3482, 3490, 3498};
const int d2_GraveSlotObjektIds[4] = {502, 505, 509, 513};

/* ADDRESS: GOLDTL 0x0058b030 */
/* ADDRESS: GOLD 0x005829f0 */
/* ADDRESS: GOLDDETL 0x00570cf0 */
/* ADDRESS: GOLDDE 0x00582730 */
void d2_InitGraveyardSelectionList(char* a, DialogState* d)
{
	char* s;
	int i;

	s = *(char**) (a + 0x65);
	d2_SetForm(d->handle, 6);
	io_AppendText(str_dollar_C);
	for (i = 0; i < 4; i++) {
		d->ids[i] = d2_AddElementToWindow(6 + i * 0x6c, 0, d2_GraveSlotIconIds[i], d->font);
		((D2_CONTROL_TL*) d2_GuiElementTable)[d->ids[i]].value_05c = 1;
		((D2_CONTROL_TL*) d2_GuiElementTable)[d->ids[i]].flags_1d0 = 3;
		((D2_CONTROL_TL*) d2_GuiElementTable)[d->ids[i]].associated_object =
			(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[d2_GraveSlotObjektIds[i]];
	}
	d2_SetElementEnabled(d->ids[1], (unsigned char) s[0x19]);
	d2_SetElementEnabled(d->ids[2], (unsigned char) s[0x1a]);
	d2_SetElementEnabled(d->ids[3], (unsigned char) s[0x1b]);
	if (d->type == 3 && s[0x1b] == 1) {
		((D2_CONTROL_TL*) d2_GuiElementTable)[d->ids[3]].value_03c = 1;
	}
	else if (d->type == 2 && s[0x1a] == 1) {
		((D2_CONTROL_TL*) d2_GuiElementTable)[d->ids[2]].value_03c = 1;
	}
	else if (d->type == 1 && s[0x19] == 1) {
		((D2_CONTROL_TL*) d2_GuiElementTable)[d->ids[1]].value_03c = 1;
	}
	else {
		((D2_CONTROL_TL*) d2_GuiElementTable)[d->ids[0]].value_03c = 1;
		d->type = 0;
	}
	((D2_CONTROL_TL*) d2_GuiElementTable)[d->ids[d->type]].value_038 = 1;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00582b80 */
/* ADDRESS: GOLDDE 0x005828c0 */
void d2_PopulateBuildingSlotList(char* building, DialogState* st, int type)
{
	int saved;
	int id1;
	int id2;
	int count;
	SlotItem* item;
	DialogEntry* de;

	saved = 0;
	if (type == st->type) {
		saved = ((SpinWindow*) ((char*) d2_FramePool.d2_Windows + 0x248))[st->slot].scroll_position;
	}
	d2_SetForm(st->handle, 2);
	io_AppendText("$C");
	d2_SetForm(st->handle, 4);
	io_AppendText("$C");
	d2_CreateWindowScrollbar(0, 0, st->owner, st->slot, 0x35, &id2, &id1, &type);
	item = (SlotItem*) gv_FindSlotEntryFiltered(0, building, 0, 0, st->type);
	count = 0;
	if (item != 0) {
		de = st->entries;
		do {
			de->item = item;
			de->id = item->id;
			de->kind = gm_GetEntitySlotIndex(*(int*) (building + 0x65), item);
			if (item->flag == -1) {
				de->btn = d2_AddElementToWindow(1, count * 0x35 + 2, d2_GraveSlotIconIds[st->type], st->slot);
			}
			else {
				de->btn = d2_AddElementToWindow(1, count * 0x35 + 2, d2_GraveyardActiveSlotIcons[st->type], st->slot);
			}
			if (he_HasActiveGrabpflege(building, item->id, de->kind)) {
				d2_AddElementToWindow(0xf, count * 0x35 + 9, 0x7de, st->slot);
			}
			((D2_CONTROL_TL*) d2_GuiElementTable)[de->btn].value_05c = 1;
			((D2_CONTROL_TL*) d2_GuiElementTable)[de->btn].flags_1d0 = 3;
			item = (SlotItem*) gv_FindSlotEntryFiltered(0, building, item, 0, st->type);
			count++;
			de++;
		} while (item != 0);
	}
	if (st->selected >= count) {
		st->selected = 0;
	}
	((D2_CONTROL_TL*) d2_GuiElementTable)[st->selected].value_03c = 1;
	((D2_CONTROL_TL*) d2_GuiElementTable)[st->entries[st->selected].btn].value_038 = 1;
	if (count < 16) {
		int* clear_p;
		int clear_n;
		clear_p = &st->entries[count].id;
		clear_n = 16 - count;
		do {
			clear_p[-1] = 0;
			*clear_p = 0xff;
			*(unsigned char*) (clear_p + 1) = 0xff;
			clear_p[-2] = -1;
			clear_p += 4;
			clear_n--;
		} while (clear_n != 0);
	}
	((SpinWindow*) ((char*) d2_FramePool.d2_Windows + 0x248))[st->slot].scroll_position = saved;
	((SpinWindow*) ((char*) d2_FramePool.d2_Windows + 0x248))[st->slot].scroll_step = 0x35;
	d2_UpdateWindowScroll(st->slot);
}

#else
/* ADDRESS: GOLDTL 0x0058b1f0 */
/* ADDRESS: GOLDDETL 0x00570eb0 */
void d2_PopulateBuildingSlotList(char* building, DialogState* st, unsigned int type)
{
	int saved;
	int id1;
	int id2;
	int i;
	int count = 0;
	SlotItem* item;
	DialogEntry* de;

	saved = 0;
	if (type == st->type) {
		saved = ((Win_1015f40*) d2_FramePool.d2_Windows)[st->slot].x258;
	}
	d2_SetForm(st->handle, 2);
	io_AppendText(str_dollar_C);
	d2_SetForm(st->handle, 4);
	io_AppendText(str_dollar_C);
	d2_CreateWindowScrollbar(0, 0, st->owner, st->slot, 0x35, &id2, &id1, (int*) &type);
	for (item = gv_FindSlotEntryFiltered(0, building, 0, 0, st->type), count = 0; item != 0;
		 item = gv_FindSlotEntryFiltered(0, building, item, 0, st->type), count++) {
		st->entries[count].item = item;
		st->entries[count].id = item->id;
		st->entries[count].kind = gm_GetEntitySlotIndex(*(int*) (building + 0x65), (int*) item);
		if (item->flag == -1) {
			st->entries[count].btn =
				d2_AddElementToWindow(1, count * 0x35 + 2, d2_GraveSlotIconIds[st->type], st->slot);
		}
		else {
			st->entries[count].btn =
				d2_AddElementToWindow(1, count * 0x35 + 2, d2_GraveyardActiveSlotIcons[st->type], st->slot);
		}
		if (he_HasActiveGrabpflege(building, item->id, st->entries[count].kind)) {
			d2_AddElementToWindow(0xf, count * 0x35 + 9, 0x7de, st->slot);
		}
		((D2_CONTROL_TL*) d2_GuiElementTable)[st->entries[count].btn].value_05c = 1;
		((D2_CONTROL_TL*) d2_GuiElementTable)[st->entries[count].btn].flags_1d0 = 3;
	}
	if (st->selected >= count) {
		st->selected = 0;
	}
	((D2_CONTROL_TL*) d2_GuiElementTable)[st->selected].value_03c = 1;
	((D2_CONTROL_TL*) d2_GuiElementTable)[st->entries[st->selected].btn].value_038 = 1;
	for (i = count; i < 16; i++) {
		de = &st->entries[i];
		de->item = 0;
		de->id = 0xff;
		de->kind = 0xff;
		de->btn = -1;
	}
	((Win_1015f40*) d2_FramePool.d2_Windows)[st->slot].x258 = saved;
	((Win_1015f40*) d2_FramePool.d2_Windows)[st->slot].x274 = 0x35;
	d2_UpdateWindowScroll(st->slot);
}

#endif
/* ADDRESS: GOLD 0x00582e00 */
/* ADDRESS: GOLDTL 0x0058b440 */
/* ADDRESS: GOLDDETL 0x00571100 */
/* ADDRESS: GOLDDE 0x00582b40 */
void d2_PopulateHireCandidateRows(
	unsigned int unused_graveyard,
	unsigned int* dialog_state,
	int previous_group_index,
	int picker_mode
)
{
	char scroll_down_control[4];
	char scroll_up_control[4];
	char scroll_count_label[4];
	int* selected_group;
	int rowIndex;
	unsigned int saved_scroll;
	int rowCount;
	int candidate_control_value;
	int* candidate_row_record_slot;
	unsigned int* state;
	unsigned int* candidate_row_cursor;
	unsigned int action_button_id;
	int window_control_or_row_index;
	int text_y;
	int row_x_or_label_id;
	int i;
#if !defined(REBREW_GOLD)
	int count;
#endif
	ENTITY_SLOT* linked_entity;

	state = dialog_state;
	saved_scroll = 0;
	selected_group = (int*) dialog_state[dialog_state[0x4d] * 4 + 0xe];
	HIRE_ROW_LIMIT = ((int*) gm_PowerOfTwoMasks)[*selected_group];
	text_y = 0;
	for (rowIndex = 0; rowIndex < HIRE_ROW_LIMIT; rowIndex++) {
		if (*(int*) (selected_group[4] + rowIndex * 0x44) != -1) {
			dialog_state[text_y * 3 + 0x50] = selected_group[4] + rowIndex * 0x44;
			dialog_state[text_y * 3 + 0x51] = *(unsigned int*) (selected_group[4] + rowIndex * 0x44);
			dialog_state[text_y * 3 + 0x4f] = 0xffffffff;
			text_y++;
		}
	}
	rowCount = text_y;
	for (i = text_y; i < 8; i++) {
		dialog_state[i * 3 + 0x50] = 0;
		dialog_state[i * 3 + 0x51] = 0xffffffff;
		dialog_state[i * 3 + 0x4f] = 0xffffffff;
	}
	dialog_state[0x4e] = 0xffffffff;
	if (previous_group_index == (int) dialog_state[0x4d]) {
		saved_scroll = HIRE_SCROLL(dialog_state[3]);
	}
	d2_SetForm(*dialog_state, 3);
	io_AppendText(str_dollar_C);
	d2_SetForm(*state, 5);
	io_AppendText(str_dollar_C);
	d2_SetForm(*state, 7);
	io_AppendText(str_dollar_C);
	d2_CreateWindowScrollbar(
		0,
		0,
		state[6],
		state[3],
		HIRE_HEIGHT(state[3]),
		(int*) scroll_down_control,
		(int*) scroll_up_control,
		(int*) scroll_count_label
	);
	d2_SetForm(*state, 3);
	rowIndex = 0;
	if (rowCount > 0) {
		char display_text[256];
		char candidate_role_text[256];

		candidate_control_value = picker_mode == 0;
		candidate_row_record_slot = (int*) &state[0x50];
		do {
			window_control_or_row_index = state[3];
			text_y = (HIRE_WIDTH(window_control_or_row_index) - (int) *(short*) ((int) d2_FileObjTable + 0x2399c)) / 2;
			candidate_row_record_slot[-1] = d2_AddElementToWindow(
				text_y,
				HIRE_HEIGHT(window_control_or_row_index) * rowIndex + 2,
				0x6c7,
				window_control_or_row_index
			);
			window_control_or_row_index = d2_AddElementToWindow(
				text_y + 2,
				HIRE_HEIGHT(state[3]) * rowIndex + 4,
				*(unsigned int*) (*candidate_row_record_slot + 0x3c),
				state[3]
			);
			candidate_row_record_slot[-1] = window_control_or_row_index;
			*(unsigned int*) (&((D2_CONTROL_TL*) ((int) d2_GuiElementTable))[window_control_or_row_index].value_05c) =
				candidate_control_value;
			*(unsigned int*) (&((D2_CONTROL_TL*) ((int) d2_GuiElementTable))[candidate_row_record_slot[-1]].flags_1d0) =
				3;
			d2_FormatWorkerFullName((void*) *candidate_row_record_slot, display_text);
			d2_FormatCandidateRolePair((char*) *candidate_row_record_slot, candidate_role_text);
			text_y = HIRE_HEIGHT(state[3]) * rowIndex + 0x38;
			window_control_or_row_index = d2_ShowTxt(0, text_y, display_text, state[3]);
			*(unsigned int*) (&((D2_CONTROL_TL*) ((int) d2_GuiElementTable))[window_control_or_row_index].value_06c) =
				1;
			HIRE_CONTROL_WIDTH(window_control_or_row_index) = HIRE_WIDTH(state[3]);
			d2_SetElementFont(window_control_or_row_index, 0x54);
			text_y += 0xd;
			window_control_or_row_index = d2_ShowTxt(0, text_y, candidate_role_text, state[3]);
			*(unsigned int*) (&((D2_CONTROL_TL*) ((int) d2_GuiElementTable))[window_control_or_row_index].value_06c) =
				1;
			HIRE_CONTROL_WIDTH(window_control_or_row_index) = HIRE_WIDTH(state[3]);
			d2_SetElementFont(window_control_or_row_index, 0x54);
			text_y += 0x12;
			i = 0;
			do {
				io_FormatTextBuffer(display_text, (int) "%s:", i + 0x16b7);
				row_x_or_label_id = d2_ShowTxt(0x28, text_y, display_text, state[3]);
				HIRE_CONTROL_WIDTH(row_x_or_label_id) = 300;
				d2_SetElementFont(row_x_or_label_id, 0x54);
				d2_DrawSegmentedBar(0xa0, text_y, *(unsigned char*) (*candidate_row_record_slot + 0x24 + i), 0x4df);
				i++;
				text_y += 0xd;
			} while (i < 5);
			rowIndex += 1;
			candidate_row_record_slot = &candidate_row_record_slot[3];
		} while (rowIndex < rowCount);
	}
	HIRE_SCROLL(state[3]) = saved_scroll;
	d2_SetForm(*state, 7);
	io_AppendText(str_dollar_C);
	if (selected_group[1] == -1) {
		char display_text[256];

		display_text[0] = 0;
		io_FormatTextBuffer(display_text, 0x4100, *(int*) (*selected_group * 4 + (char*) he_GraveSlotTextIds));
		io_AppendText("$Z%s", (int) display_text);
	}
	else {
		char display_text[256];

		linked_entity = gm_LookupEntityRecordById(selected_group[1]);
		display_text[0] = 0;
		if (linked_entity) {
			io_FormatTextBuffer(display_text, (int) "%1N3", linked_entity->entity_index.u16);
		}
		else {
			window_control_or_row_index = 0;
			if (rowCount > 0) {
				candidate_row_cursor = &state[0x50];
				do {
					if (*(int*) *candidate_row_cursor == selected_group[1]) {
						d2_FormatWorkerFullName((void*) state[window_control_or_row_index * 3 + 0x50], display_text);
						break;
					}
					window_control_or_row_index += 1;
					candidate_row_cursor = &candidate_row_cursor[3];
				} while (window_control_or_row_index < rowCount);
			}
		}
		io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4101, (int) display_text);
		io_FormatTextBuffer(display_text, (int) "AD %i", *(unsigned short*) ((char*) selected_group + 10) + 0x578);
		io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4102, (int) display_text);
		io_FormatTextBuffer(
			display_text,
			(int) "%i %%",
			(int) (((float) *(unsigned char*) ((char*) selected_group + 0xc) / 255.0f) * 100.0f)
		);
		io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4103, (int) display_text);
		if (picker_mode == 1) {
			window_control_or_row_index = d2_CurrentWindowId;
			action_button_id = d2_AddWindowTextButton(
				(HIRE_WIDTH(window_control_or_row_index) - 0xb4) / 2,
				HIRE_HEIGHT(window_control_or_row_index) - 0x21,
				0xbf,
				*(int*) ((int) txt_TextTable.txt_TextEntries + 0x10bc4),
				window_control_or_row_index
			);
			state[0x4e] = action_button_id;
			d2_SetElementWidth(action_button_id, 0xb4);
		}
	}
	HIRE_SCROLL(state[3]) = saved_scroll;
	d2_UpdateWindowScroll(state[3]);
	return;
}
#if !defined(REBREW_GOLD)
#endif

/* ADDRESS: GOLDDETL 0x00571680 */
/* ADDRESS: GOLDDE 0x005830f0 */
void d2_FormatWorkerFullName(void* record, void* output)
{
	if (*(int*) ((char*) record + 0x2c) != 0) {
		if (*(int*) ((char*) record + 0x38) == 0) {
			io_FormatTextBuffer(
				output,
				(int) "%s %s %s",
				*(int*) ((char*) record + 0x2c) + 0x253,
				(char*) record + 4,
				(char*) record + 0x14
			);
		}
		else {
			io_FormatTextBuffer(
				output,
				(int) "%s %s %s",
				*(int*) ((char*) record + 0x2c) + 0x27b,
				(char*) record + 4,
				(char*) record + 0x14
			);
		}
	}
	else {
		io_FormatTextBuffer(output, (int) "%s %s", (char*) record + 4, (char*) record + 0x14);
	}
}

/* ADDRESS: GOLDDETL 0x005716e0 */
/* ADDRESS: GOLDDE 0x00583150 */
void d2_FormatCandidateRolePair(char* o, char* buf)
{
	if (*(int*) (o + 0x30) != 0 && *(int*) (o + 0x34) != 0) {
		if (*(int*) (o + 0x38) == 0) {
			io_FormatTextBuffer(buf, (int) "%s, %s", *(int*) (o + 0x30) + 0x114, *(int*) (o + 0x34) + 0x130);
		}
		else {
			io_FormatTextBuffer(buf, (int) "%s, %s", *(int*) (o + 0x30) + 0x11e, *(int*) (o + 0x34) + 0x18f);
		}
	}
	else if (*(int*) (o + 0x30) != 0) {
		if (*(int*) (o + 0x38) == 0) {
			io_FormatTextBuffer(buf, (int) "%s", *(int*) (o + 0x30) + 0x114);
		}
		else {
			io_FormatTextBuffer(buf, (int) "%s", *(int*) (o + 0x30) + 0x11e);
		}
	}
	else if (*(int*) (o + 0x34) != 0) {
		if (*(int*) (o + 0x38) == 0) {
			io_FormatTextBuffer(buf, (int) "%s", *(int*) (o + 0x34) + 0x130);
		}
		else {
			io_FormatTextBuffer(buf, (int) "%s", *(int*) (o + 0x34) + 0x18f);
		}
	}
	else {
		buf[0] = 0;
	}
}

/* Stores an object and its id in the first (place 0) or second place of the
 * result. Inferred: the clients hold no separate copy, but choosing the place by
 * an inline argument gives the native code of both result blocks. */
__inline static void d2_SetPick(PickResult* result, int place, char* item)
{
	PickRef* ref = place ? &result->second : &result->first;

	ref->item = item;
	ref->id = *(int*) item;
}

/* ADDRESS: GOLDTL 0x0058bb10 */
/* ADDRESS: GOLD 0x00583500 */
/* ADDRESS: GOLDDETL 0x005717d0 */
/* ADDRESS: GOLDDE 0x00583240 */
void d2_RunGraveyardPickerDialog(
	PickResult* result,
	char* graveyard,
	int titleId,
	int mode,
	void (*callback)(char*, PickResult*)
)
{
	DialogState st;
	PickResult rec;
	PickResult rec1;
	unsigned int start;
	unsigned int deadline;
	int dlg;
	int saved;
	int cur;
	int i;
	int refresh; /* 4: grave types, 2: building slots, 1: candidates */
	int found;
	int* ip;
	start = gm_GameTicks;
	if (result != 0) {
		result->first.item = 0;
		result->second.item = 0;
	}
	dlg = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\Graves");
	st.handle = dlg;
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	st.title_window = d2_CurrentWindowId;
	io_AppendText("$C$Z%s", titleId);
	d2_SetForm(dlg, 2);
	st.slot = d2_CurrentWindowId;
	d2_SetForm(dlg, 3);
	st.trade_window = d2_CurrentWindowId;
	d2_SetForm(dlg, 6);
	st.font = d2_CurrentWindowId;
	d2_SetForm(dlg, 4);
	st.owner = d2_CurrentWindowId;
	d2_SetForm(dlg, 5);
	st.trade_scrollbar = d2_CurrentWindowId;
	d2_SetForm(dlg, 7);
	st.detail_window = d2_CurrentWindowId;
	st.type = 0;
	st.selected = 0;
	st.row = 0;
	d2_InitGraveyardSelectionList(graveyard, &st);
	d2_PopulateBuildingSlotList(graveyard, &st, -1);
	d2_PopulateHireCandidateRows((unsigned int) graveyard, (unsigned int*) &st, -1, mode);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	deadline = start + 0x96;
	do {
		refresh = 0;
		found = 0;
		saved = st.type;
		cur = st.selected;
		if ((unsigned int) gm_GameTicks > deadline) {
			refresh = 7;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			for (i = 0, ip = st.ids; !found && i < 4; i++, ip++) {
				if (d2_CurrentElementId == *ip && i != st.type) {
					st.type = i;
					st.selected = 0;
					cur = -1;
					found = 1;
					refresh |= 7;
				}
			}
			for (i = 0; !found && i < 16; i++) {
				if (d2_CurrentElementId == st.entries[i].btn && i != st.selected) {
					st.selected = i;
					found = 1;
					refresh |= 3;
				}
			}
			if (mode == 0) {
				for (i = 0; !found && i < 8; i++) {
					if (d2_CurrentElementId == st.rows[i].btn) {
						st.row = i;
						found = 1;
						if (result != 0) {
							d2_SetPick(result, 0, (char*) st.entries[st.selected].item);
							result->kind = gm_GetEntitySlotIndex(*(int*) (graveyard + 0x65), result->first.item);
							d2_SetPick(result, 1, st.rows[i].item);
						}
						if (callback != 0) {
							d2_SetPick(&rec, 0, (char*) st.entries[st.selected].item);
							rec.kind = gm_GetEntitySlotIndex(*(int*) (graveyard + 0x65), rec.first.item);
							d2_SetPick(&rec, 1, st.rows[i].item);
							d2_SetFormVisibility(st.handle, 0);
							callback(graveyard, &rec);
							d2_SetFormVisibility(st.handle, 1);
						}
						else if (result != 0) {
							d2_DialogCloseRequested = 1;
						}
					}
				}
			}
			else if (mode == 1 && d2_CurrentElementId == st.button) {
				if (result != 0) {
					d2_SetPick(result, 0, (char*) st.entries[st.selected].item);
					result->kind = gm_GetEntitySlotIndex(*(int*) (graveyard + 0x65), result->first.item);
					result->second.item = 0;
					result->second.id = -1;
				}
				if (callback != 0) {
					d2_SetPick(&rec1, 0, (char*) st.entries[st.selected].item);
					rec1.kind = gm_GetEntitySlotIndex(*(int*) (graveyard + 0x65), rec1.first.item);
					rec1.second.item = 0;
					rec1.second.id = -1;
					d2_SetFormVisibility(st.handle, 0);
					callback(graveyard, &rec1);
					d2_SetFormVisibility(st.handle, 1);
				}
				else if (result != 0) {
					d2_DialogCloseRequested = 1;
				}
			}
		}
		if (refresh & 4) {
			d2_InitGraveyardSelectionList(graveyard, &st);
		}
		if (refresh & 2) {
			d2_PopulateBuildingSlotList(graveyard, &st, saved);
		}
		if (refresh & 1) {
			d2_PopulateHireCandidateRows((unsigned int) graveyard, (unsigned int*) &st, cur, mode);
		}
	} while (main_RunFrameLoop((int) d2_RunGraveyardPickerDialog, 0x677c7) != 0);
	d2_DestroyForm(st.handle);
}

#if defined(REBREW_GOLD)
#endif
/* ADDRESS: GOLD 0x005839c0 */
/* ADDRESS: GOLDTL 0x0058bfd0 */
/* ADDRESS: GOLDDETL 0x00571c90 */
/* ADDRESS: GOLDDE 0x00583700 */
void d2_RenderCandidateStatCards(int* ctx)
{
	int i;
	int saved_scroll;
	int candidate_count;
	int* candidate_group;
	int down_button_id;
	int count_label_id;
	int up_button_id;
	char display_text[256];
	char role_text[256];
	int limit;
	int stat_index;
	int h;
	int y;
	int* row_cursor;
	int n;

	candidate_group = (int*) ctx[7];
	limit = gm_PowerOfTwoMasks[candidate_group[0]];
	y = 0;
	for (i = 0; i < limit; i++) {
		if (*(int*) (candidate_group[4] + i * 0x44) != -1) {
			ctx[y * 3 + 0xb] = candidate_group[4] + i * 0x44;
			ctx[y * 3 + 0xc] = *(int*) (candidate_group[4] + i * 0x44);
			ctx[y * 3 + 0xa] = -1;
			y++;
		}
	}
	candidate_count = y;
	for (n = y; n < 8; n++) {
		ctx[n * 3 + 0xb] = 0;
		ctx[n * 3 + 0xc] = -1;
		ctx[n * 3 + 0xa] = -1;
	}
	saved_scroll = *(int*) (ctx[2] * CARD_WINDOW_STRIDE + CARD_SCROLL_POSITION_BASE);
	d2_SetForm(ctx[0], 2);
	io_AppendText(str_dollar_C);
	d2_SetForm(ctx[0], 3);
	io_AppendText(str_dollar_C);
	d2_SetForm(ctx[0], 5);
	io_AppendText(str_dollar_C);
	D2_WINDOW_SCROLLBAR(0, 0, ctx[4], ctx[2], CARD_ROW_HEIGHT(ctx[2]), &down_button_id, &up_button_id, &count_label_id);
	d2_SetForm(ctx[0], 2);
	i = 0;
	if (candidate_count > 0) {
		row_cursor = ctx + 0xb;
		do {
			h = CARD_WINDOW_WIDTH(ctx[2]);
			y = (h - *(short*) (d2_FileObjTable + 0x2399c)) / 2;
			row_cursor[-1] = d2_AddElementToWindow(y, CARD_ROW_HEIGHT(ctx[2]) * i + 2, 0x6c7, ctx[2]);
			h = d2_AddElementToWindow(y + 2, CARD_ROW_HEIGHT(ctx[2]) * i + 4, *(int*) (*row_cursor + 0x3c), ctx[2]);
			row_cursor[-1] = h;
			((D2_CONTROL_TL_d2_RenderCandidateStatCards*) d2_GuiElementTable)[h].value_05c = 1;
			((D2_CONTROL_TL_d2_RenderCandidateStatCards*) d2_GuiElementTable)[row_cursor[-1]].flags_1d0 = 3;
			d2_FormatWorkerFullName((void*) *row_cursor, display_text);
			d2_FormatCandidateRolePair((char*) *row_cursor, role_text);
			y = CARD_ROW_HEIGHT(ctx[2]) * i + 0x38;
			h = d2_ShowTxt(0, y, display_text, ctx[2]);
			((D2_CONTROL_TL_d2_RenderCandidateStatCards*) d2_GuiElementTable)[h].value_06c = 1;
			CARD_CONTROL_WIDTH(h) = CARD_WINDOW_WIDTH(ctx[2]);
			d2_SetElementFont(h, 0x54);
			y += 0xd;
			h = d2_ShowTxt(0, y, role_text, ctx[2]);
			((D2_CONTROL_TL_d2_RenderCandidateStatCards*) d2_GuiElementTable)[h].value_06c = 1;
			CARD_CONTROL_WIDTH(h) = CARD_WINDOW_WIDTH(ctx[2]);
			d2_SetElementFont(h, 0x54);
			y += 0x12;
			stat_index = 0;
			do {
				io_FormatTextBuffer(display_text, (int) "%s:", 0x16b7 + stat_index);
				h = d2_ShowTxt(0x28, y, display_text, ctx[2]);
				CARD_CONTROL_WIDTH(h) = 0x12c;
				d2_SetElementFont(h, 0x54);
				d2_DrawSegmentedBar(0xa0, y, *(unsigned char*) (*row_cursor + 0x24 + stat_index), 0x4df);
				stat_index++;
				y += 0xd;
			} while (stat_index < 5);
			i++;
			row_cursor += 3;
		} while (i < candidate_count);
	}
	*(int*) (ctx[2] * CARD_WINDOW_STRIDE + CARD_SCROLL_POSITION_BASE) = saved_scroll;
	d2_SetForm(ctx[0], 5);
	io_AppendText(str_dollar_C);
	io_FormatTextBuffer(
		display_text,
		(int) "%1N3",
		*(unsigned short*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + (unsigned int) gm_LocalPlayerSlot * 0x21c)
	);
	io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4101, display_text);
	io_FormatTextBuffer(display_text, (int) "AD %i", *(unsigned short*) ((char*) candidate_group + 0xa) + 0x578);
	io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4102, display_text);
	io_FormatTextBuffer(
		display_text,
		(int) "%i %%",
		(int) (((float) *(unsigned char*) ((char*) candidate_group + 0xc) * 0.003921569f) * 100.0f)
	);
	io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4103, display_text);
}
#if defined(REBREW_GOLD)
#endif

/* ADDRESS: GOLDDETL 0x005720d0 */
/* ADDRESS: GOLDDE 0x00583b70 */
int d2_CreateRentAGraveDialog(int* dialogState, int locationText)
{
	if (dialogState[7] == 0) {
		return 0;
	}
	dialogState[0] = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\RentAGrave2");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dialogState[0]);
	d2_SetForm(dialogState[0], 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dialogState[0], 1);
	dialogState[1] = d2_CurrentWindowId;
	io_AppendText("$C$Z%s", locationText);
	d2_SetForm(dialogState[0], 2);
	dialogState[2] = d2_CurrentWindowId;
	d2_SetForm(dialogState[0], 3);
	dialogState[4] = d2_CurrentWindowId;
	d2_SetForm(dialogState[0], 5);
	dialogState[5] = d2_CurrentWindowId;
	d2_SetForm(dialogState[0], 4);
	dialogState[6] = d2_CurrentWindowId;
	io_AppendText(str_dollar_C);
	d2_RenderCandidateStatCards(dialogState);
	return 1;
}

/* ADDRESS: GOLDDETL 0x005721b0 */
/* ADDRESS: GOLDDE 0x00583c50 */
void d2_RefreshRentAGraveOptions(char* a, int dlg, int mode, int* ids, int* sel)
{
	char* s;
	int i;

	s = *(char**) (a + 0x65);
	d2_SetForm(dlg, mode);
	io_AppendText((char*) ((int) str_dollar_C));
	for (i = 0; i < 4; i++) {
		ids[i] = d2_AddElementToWindow(6 + i * 0x6c, 0, d2_GraveSlotIconIds[i], d2_CurrentWindowId);
		((D2_CONTROL_TL_d2_RefreshRentAGraveOptions*) d2_GuiElementTable)[ids[i]].value_05c = 1;
		((D2_CONTROL_TL_d2_RefreshRentAGraveOptions*) d2_GuiElementTable)[ids[i]].flags_1d0 = 3;
		((D2_CONTROL_TL_d2_RefreshRentAGraveOptions*) d2_GuiElementTable)[ids[i]].associated_object =
			(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[d2_GraveSlotObjektIds[i]];
	}
	d2_SetElementEnabled(ids[1], (unsigned char) s[0x19]);
	d2_SetElementEnabled(ids[2], (unsigned char) s[0x1a]);
	d2_SetElementEnabled(ids[3], (unsigned char) s[0x1b]);
	if (*sel == 3 && s[0x1b] == 1) {
		((D2_CONTROL_TL_d2_RefreshRentAGraveOptions*) d2_GuiElementTable)[ids[3]].value_03c = 1;
	}
	else if (*sel == 2 && s[0x1a] == 1) {
		((D2_CONTROL_TL_d2_RefreshRentAGraveOptions*) d2_GuiElementTable)[ids[2]].value_03c = 1;
	}
	else if (*sel == 1 && s[0x19] == 1) {
		((D2_CONTROL_TL_d2_RefreshRentAGraveOptions*) d2_GuiElementTable)[ids[1]].value_03c = 1;
	}
	else {
		((D2_CONTROL_TL_d2_RefreshRentAGraveOptions*) d2_GuiElementTable)[ids[0]].value_03c = 1;
		*sel = 0;
	}
	((D2_CONTROL_TL_d2_RefreshRentAGraveOptions*) d2_GuiElementTable)[ids[*sel]].value_038 = 1;
}

/* ADDRESS: GOLDDETL 0x00572330 */
/* ADDRESS: GOLDDE 0x00583de0 */
int d2_ShowGraveyardConfirm(int building, int itemId, unsigned char slotIndex)
{
	int dlg;
	int id;
	int ok;
	int cancel;
	int r;

	r = 0;
	dlg = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\Friedhof");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x410f), 0x410e);
	d2_SetForm(dlg, 2);
	id = io_AppendText((char*) (0x4111));
	ok = d2_GetWindowListItem(dlg, 2, id);
	cancel = d2_GetWindowListItem(dlg, 2, id + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				gv_SendSetGraveOwner(0, building, itemId, slotIndex);
				r = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_ShowGraveyardConfirm, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}

/* ADDRESS: GOLDDETL 0x00572440 */
/* ADDRESS: GOLDDE 0x00583ef0 */
int d2_UpdateRentGraveOptions(char* building, int unlockedCount, int unused, int* controlIds, int* selectedIndex)
{
	int r;
	int sel;
	int i;

	r = 0;
	sel = -1;
	for (i = 0; i < unlockedCount + 1; i++) {
		d2_SetElementEnabled(controlIds[i], 0);
		((D2_CONTROL_TL_d2_RefreshRentAGraveOptions*) d2_GuiElementTable)[controlIds[i]].value_038 = 0;
	}
	for (i = unlockedCount + 1; i < 4; i++) {
		if (gv_CheckSlotActive(*(void**) (building + 0x65), i)) {
			r = 1;
			d2_SetElementEnabled(controlIds[i], 1);
			if (sel == -1) {
				sel = i;
			}
		}
		else {
			d2_SetElementEnabled(controlIds[i], 0);
			((D2_CONTROL_TL_d2_RefreshRentAGraveOptions*) d2_GuiElementTable)[controlIds[i]].value_038 = 0;
		}
	}
	if (((D2_CONTROL_TL_d2_RefreshRentAGraveOptions*) d2_GuiElementTable)[controlIds[*selectedIndex]].disabled != 0 &&
		sel != -1) {
		*selectedIndex = sel;
		((D2_CONTROL_TL_d2_RefreshRentAGraveOptions*) d2_GuiElementTable)[controlIds[sel]].value_038 = 1;
	}
	return r;
}

/* ADDRESS: GOLDDETL 0x00572550 */
/* ADDRESS: GOLDDE 0x00584010 */
int d2_RunFriedhofDialog(char* entity, int unlockedCount, unsigned char unused, int choice)
{
	int r;
	int ok;
	int cancel;
	char buf[0x200];
	int dlg;
	int cost;
	int id;
	int h;
	int s;

	r = 0;
	cost = *(unsigned short*) (entity + 0x27) != gm_LocalPlayerSlot ? 16000 : 0;
	dlg = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\Friedhof");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	if (*(unsigned short*) (entity + 0x27) == gm_LocalPlayerSlot) {
		io_AppendText((char*) (0x4115), 0x4112, entity, he_GraveSlotTextIds[choice]);
	}
	else {
		io_AppendText((char*) (0x4114), 0x4112, he_GraveSlotTextIds[choice], cost);
	}
	d2_SetForm(dlg, 2);
	id = io_AppendText((char*) (0x4116));
	ok = d2_GetWindowListItem(dlg, 2, id);
	cancel = d2_GetWindowListItem(dlg, 2, id + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				if (cost == 0 || gm_CheckEntityStock(
									 ((char*) &(
										 (ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
									 )[gm_LocalPlayerSlot]),
									 cost,
									 ((char) gm_ActiveTownIndex)
								 ) != 0) {
					h = gv_SendMoveSlotEntry(
						((char*) &(
							(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[gm_LocalPlayerSlot]),
						choice,
						entity,
						unlockedCount,
						unused,
						cost
					);
					while (h != -1 && (s = cm_GetCommandStatus(h)) == 0) {
						main_RunFrameLoop(s, 0x20007);
					}
					hud_State.main_LoopFlags = 0x677c7;
					if (cm_GetCommandStatus(h) == 2) {
						io_FormatTextBuffer(buf, 0x411b, 0x4112, he_GraveSlotTextIds[choice]);
						d2_ShowModalMessageBox(buf, 0x100);
					}
					else {
						d2_DialogCloseRequested = 1;
						r = 1;
					}
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_RunFriedhofDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}

/* ADDRESS: GOLDTL 0x0058cae0 */
/* ADDRESS: GOLD 0x00584520 */
/* ADDRESS: GOLDDETL 0x005727a0 */
/* ADDRESS: GOLDDE 0x00584260 */
int d2_RunRentGraveDialog(char* p, int unlockedCount, int unused)
{
	int sel;
	int res;
	int ids[4];
	int d;
	int back;
	int i;

	sel = 0;
	res = 0;
	d = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\RentAGrave");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(d);
	d2_SetForm(d, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(d, 1);
	io_AppendText((char*) (0x4113), 0x4112);
	d2_RefreshRentAGraveOptions(p, d, 2, ids, &sel);
	d2_SetForm(d, 3);
	back = d2_GetWindowListItem(d, 3, io_AppendText("%ia[%s]", 0x4119));
	d2_SetElementEnabled(back, d2_UpdateRentGraveOptions(p, unlockedCount, unused, ids, &sel));
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == back) {
				d2_SetFormVisibility(d, 0);
				if (d2_RunFriedhofDialog(p, unlockedCount, unused, sel) == 1) {
					res = 1;
					d2_DialogCloseRequested = 1;
				}
				d2_SetFormVisibility(d, 1);
			}
			else {
				for (i = 0; i < 4; i++) {
					if (d2_CurrentElementId == ids[i] && i != sel) {
						goto found;
					}
				}
				continue;
			found:
				sel = i;
				d2_RefreshRentAGraveOptions(p, d, 2, ids, &sel);
				d2_SetElementEnabled(back, d2_UpdateRentGraveOptions(p, unlockedCount, unused, ids, &sel));
			}
		}
	} while (main_RunFrameLoop((int) d2_RunRentGraveDialog, 0x677c7) != 0);
	d2_DestroyForm(d);
	return res;
}

/* ADDRESS: GOLDDETL 0x00572950 */
/* ADDRESS: GOLDDE 0x00584410 */
void d2_RunRentAGraveMenu(char* input, Req* s)
{
	int ids[2];
	int ok;
	int cancel;

	d2_CreateButtonRow(
		s->x18,
		0,
		ids,
		2,
		(int) txt_TextTable.txt_TextEntries[16664],
		(int) txt_TextTable.txt_TextEntries[16665]
	);
	ok = ids[0];
	cancel = ids[1];
	if (*s->x1c == 3) {
		d2_SetElementEnabled(cancel, 0);
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				d2_SetFormVisibility(s->x0, 0);
				if (d2_ShowGraveyardConfirm((int) input, s->x20, s->x24) == 1) {
					d2_DialogCloseRequested = 1;
				}
				d2_SetFormVisibility(s->x0, 1);
			}
			else if (d2_CurrentElementId == cancel) {
				d2_SetFormVisibility(s->x0, 0);
				if (((int (*)(char*, int, unsigned char)) d2_RunRentGraveDialog)(input, s->x20, s->x24) == 1) {
					d2_DialogCloseRequested = 1;
				}
				d2_SetFormVisibility(s->x0, 1);
			}
		}
	} while (main_RunFrameLoop((int) d2_RunRentAGraveMenu, 0x677c7) != 0);
}

/* ADDRESS: GOLDDETL 0x00572a60 */
/* ADDRESS: GOLDDE 0x00584520 */
int d2_ConfirmRentAGrave(char* who, int k)
{
	int h;
	int r;
	int ok;
	int cancel;
	int got;
	char buf[0x200];
	int x;
	int s;
	int id;

	r = 0;
	if (*(unsigned short*) (who + 0x27) == gm_LocalPlayerSlot) {
		x = 0;
	}
	else {
		x = gv_CalcGravePrice(
			(int) ((ENTITY_RECORD*) &(
				(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			)[gm_LocalPlayerSlot]),
			0xff,
			k,
			1,
			&got
		);
	}
	h = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\Friedhof");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	if (*(unsigned short*) (who + 0x27) == gm_LocalPlayerSlot) {
		io_AppendText((char*) (0x410c), 0x4109, who, he_GraveSlotTextIds[k]);
	}
	else {
		io_AppendText((char*) (0x410b), 0x4108, he_GraveSlotTextIds[k], x);
	}
	d2_SetForm(h, 2);
	s = io_AppendText((char*) (0x410d));
	ok = d2_GetWindowListItem(h, 2, s);
	cancel = d2_GetWindowListItem(h, 2, s + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				if (x == 0 || gm_CheckEntityStock(
								  ((ENTITY_RECORD*) &(
									  (ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								  )[gm_LocalPlayerSlot]),
								  x,
								  gm_ActiveTownIndex
							  ) != 0) {
					id = gv_RequestRentGrave(
						((ENTITY_RECORD*) &(
							(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[gm_LocalPlayerSlot]),
						who,
						k,
						10,
						x
					);
					while (id != -1 && cm_GetCommandStatus(id) == 0) {
						main_RunFrameLoop(0, 0x20007);
					}
					hud_State.main_LoopFlags = 0x677c7;
					if (cm_GetCommandStatus(id) == 2) {
						io_FormatTextBuffer(
							buf,
							0x411b,
							(*(unsigned short*) (who + 0x27) == gm_LocalPlayerSlot) + 0x4108,
							he_GraveSlotTextIds[k]
						);
						d2_ShowModalMessageBox(buf, 0x100);
					}
					else {
						d2_DialogCloseRequested = 1;
						r = 1;
					}
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_ConfirmRentAGrave, 0x677c7) != 0);
	d2_DestroyForm(h);
	return r;
}

/* ADDRESS: GOLDTL 0x0058d020 */
/* ADDRESS: GOLDDETL 0x00572ce0 */
/* ADDRESS: GOLDDE 0x005847a0 */
void d2_OpenRentAGraveDialog(unsigned char* buildingArg)
{
	char* building;
	int sel;
	int selected;
	int ids[4];
	int dlg;
	int task;
	int i;

	building = (char*) buildingArg;

	sel = 0;
	dlg = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\RentAGrave");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x410a), 0x4108);
	d2_RefreshRentAGraveOptions(building, dlg, 2, ids, &sel);
	d2_SetForm(dlg, 3);
	task = d2_GetWindowListItem(dlg, 3, io_AppendText("%ia[%s]", 0x4117));
	selected = sel;
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == task) {
				d2_SetFormVisibility(dlg, 0);
				if (d2_ConfirmRentAGrave(building, selected) == 1) {
					d2_DialogCloseRequested = 1;
				}
				d2_SetFormVisibility(dlg, 1);
			}
			else {
				for (i = 0; i < 4; i++) {
					if (d2_CurrentElementId == ids[i] && i != selected) {
						sel = i;
						d2_RefreshRentAGraveOptions(building, dlg, 2, ids, &sel);
						selected = sel;
						break;
					}
				}
			}
		}
	} while (main_RunFrameLoop((int) d2_OpenRentAGraveDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
}

/* ADDRESS: GOLDDETL 0x00572e40 */
/* ADDRESS: GOLDDE 0x00584900 */
int d2_ConfirmGrabpflege(char* who, char* request)
{
	int r;
	int ok;
	int cancel;
	struct msg m;
	int h;
	int s;
	int i;
	int id;
	ENTITY_RECORD* hh;

	r = 0;
	if (he_HasActiveGrabpflege(who, *(int*) (request + 4), *(unsigned char*) (request + 8)) != 0) {
		d2_ShowGreenMessageBox(
			(int) txt_TextTable.txt_TextEntries[TXT_GRABPFLEGE_TITLE],
			(int) txt_TextTable.txt_TextEntries[16671],
			0
		);
		return 0;
	}
	d2_InitPlayerBar(who, 0);
	h = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\Friedhof");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x4120), 0x411e, 0x228);
	d2_SetForm(h, 2);
	s = io_AppendText((char*) (0x4121));
	ok = d2_GetWindowListItem(h, 2, s);
	cancel = d2_GetWindowListItem(h, 2, s + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				hh = 0;
				for (i = 0; i < 768; i++) {
					if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].selected != 0) {
						hh = ((ENTITY_RECORD*) &(
							(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[i]);
						break;
					}
				}
				if (hh == 0) {
					d2_ShowModalMessageBox(txt_TextTable.txt_TextEntries[16531], 0);
				}
				else {
					memset(&m, 0, sizeof(m));
					m.kind = 0x8d;
					m.code = 1;
					m.owner =
						((ENTITY_RECORD_VIEW*) ((char*) (&spiel_ActorSlots
															  .gm_EntitySlotTable)))[*(unsigned short*) (who + 0x27)]
							.entity_id;
					m.target = *(int*) (who + 1);
					m.when = gm_ClockTimestampNow;
					m.who = *(int*) (request + 4);
					m.slot = request[8];
					m.field = hh->entity_id;
					id = cm_SendCopyEntityData(&m);
					while (id != -1 && cm_GetCommandStatus(id) == 0) {
						main_RunFrameLoop(0, 0x20007);
					}
					r = 1;
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_ConfirmGrabpflege, 0x677c7) != 0);
	d2_DestroyForm(h);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
	return r;
}

/* ADDRESS: GOLDDETL 0x005730b0 */
/* ADDRESS: GOLDDE 0x00584b70 */
int d2_ShowFriedhofGehilfenDialog(int building, Req_d2_ShowFriedhofGehilfenDialog* request)
{
	int cancel;
	int info;
	int ok;
	char line[0x40];
	char buf[0x200];
	int result;
	int status;
	int dlg;
	int id;
	int h;
	char* p;

	result = 0;
	status = gv_CanHireGraveyardWorker(building, &info);
	if (status != 1) {
		if (status == 0) {
			io_FormatTextBuffer(buf, 0x4135, info, 0x229, building);
			d2_ShowModalMessageBox(buf, 0);
		}
		return 0;
	}
	dlg = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\Friedhof");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x4132), 0x4131, 0x229);
	d2_SetForm(dlg, 2);
	id = io_AppendText((char*) (0x4133));
	ok = d2_GetWindowListItem(dlg, 2, id);
	cancel = d2_GetWindowListItem(dlg, 2, id + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				if (*request->xc == -1) {
					d2_DialogCloseRequested = 1;
				}
				else {
					h = gv_SendAllocGraveyardWorker((char*) building, *request->x0, request->x8, request->x10, 0x1c);
					while (h != -1 && (status = cm_GetCommandStatus(h)) == 0) {
						main_RunFrameLoop(status, 0x20007);
					}
					p = cm_GetCommandResult(h);
					if (p != 0) {
						sprintf(line, "sp_%u", *(int*) (p + 4));
						id = evt_LoadGfxScript("LOCATIONS\\FRIEDHOF\\Gehilfen_erschaffen_FRIEDHOF.esc");
						evt_CallScriptFunction(id, 1, line);
					}
					result = 1;
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_ShowFriedhofGehilfenDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}

#if !defined(REBREW_GOLD)
#endif
/* ADDRESS: GOLD 0x00585030 */
/* ADDRESS: GOLDTL 0x0058d5f0 */
/* ADDRESS: GOLDDETL 0x005732b0 */
/* ADDRESS: GOLDDE 0x00584d70 */
void d2_RunRohstoffsuchenDialog(unsigned char* gebaeude)
{
	RAW_MAT_SEARCH_REQ req;
	int ids[3] = {0x225, 0x226, 0x227};
	int counts[3];
	int handles[3];
	char text[256];
	unsigned char* p;
	BUILDING_PROTOTYPE* ents;
	int* q;
	int h;
	int i;
	int j;
	int n;
	int menu;
	int sel;
	int count;
	int storage;

	storage = gm_QueryEntities(*(unsigned int*) (gebaeude + 0x5d), 2, 6, 0, 0x2a);
	ents = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(unsigned int) *gebaeude];
	if (ents->category == 0x1f) {
		ids[0] = 0x293;
		ids[1] = 0x294;
		n = 2;
		if (ents->level >= 2) {
			ids[2] = 0x295;
			n = 3;
		}
	}
	else {
		ids[0] = 0x225;
		ids[1] = 0x226;
		n = 2;
		if (ents->level >= 2) {
			ids[2] = 0x227;
			n = 3;
		}
	}
	if (d2_CheckOwnerBlocked((int) gebaeude)) {
		return;
	}
	memset(counts, 0, sizeof(counts));
	h = he_StartHandlungSearch(2, 0, 0x8c, 3, *(unsigned int*) (gebaeude + 1));
	while (h) {
		int action = *(unsigned short*) (h + 0xac);
		j = 0;
		do {
			if (action == *(int*) ((char*) ids + j)) {
				q = (int*) (h + 0x8c);
				for (i = 4; i != 0; i--) {
					if (*q != -1) {
						(*(int*) ((char*) counts + j))++;
					}
					q++;
				}
			}
			j += 4;
		} while (j < 0xc);
		h = he_fn_Handlung();
	}
	menu = (int) d2_LoadForm(0, 0, "HANDEL\\HANDEL_SUCHEN");
	d2_CenterDialogWindows(menu);
	d2_SetForm(menu, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70f, 0x741);
	d2_SetForm(menu, 3);
	if (ents->category == 0x1f) {
		io_AppendText((char*) (0x421e));
	}
	else {
		io_AppendText((char*) (0x4128));
	}
	d2_InitPlayerBar((char*) gebaeude, 0);
	d2_ResetBuildingUiSlots();
	d2_CenterDialogWindows(menu);
	d2_SetForm(menu, 2);
#if defined(REBREW_GOLD)
	i = ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].width / 2 - 0xa8;
#else
	i = ((D2_GUI_WINDOW*) &((Win_1015f40*) d2_FramePool.d2_Windows)[d2_CurrentWindowId])->width / 2 - 0xa8;
#endif
	for (count = 0; count < n; count++) {
		h = d2_AddElementToWindow((i + 0x28), (count * 0x50 + 0x19), ids[count] + 0xdf, d2_CurrentWindowId);
		((D2_GUI_CONTROL*) d2_GuiElementTable)[h].value_05c = 1;
		((D2_GUI_CONTROL*) d2_GuiElementTable)[h].flags_1d0 = 3;
		((D2_GUI_CONTROL*) d2_GuiElementTable)[h].value_1dc = 100;
		((D2_GUI_CONTROL*) d2_GuiElementTable)[h].value_1e0 = 0x10;
		((D2_GUI_CONTROL*) d2_GuiElementTable)[h].font = 0x54;
		d2_SetControlText(h, *(int*) ((char*) &txt_TextTable.txt_TextEntries[TXT_OBJEKT_NAMES] + ids[count] * 8));
		handles[count] = h;
		d2_SetElementEnabled(h, 1);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_SyncWareProduktionSlotGrid((int) gebaeude, storage);
	d2_RefreshWorkshopInventoryGrids(menu, 1, 0, (int) gebaeude);
	while (main_RunFrameLoop((int) d2_RunRohstoffsuchenDialog, 0x677c7)) {
		d2_SyncWareProduktionSlotGrid((int) gebaeude, storage);
		d2_RefreshWorkshopInventoryGrids(menu, 1, 0, (int) gebaeude);
		memset(counts, 0, sizeof(counts));
		h = he_StartHandlungSearch(2, 0, 0x8c, 3, *(unsigned int*) (gebaeude + 1));
		while (h) {
			int action = *(unsigned short*) (h + 0xac);
			j = 0;
			do {
				if (action == *(int*) ((char*) ids + j)) {
					q = (int*) (h + 0x8c);
					for (i = 4; i != 0; i--) {
						if (*q != -1) {
							(*(int*) ((char*) counts + j))++;
						}
						q++;
					}
				}
				j += 4;
			} while (j < 0xc);
			h = he_fn_Handlung();
		}
		d2_SetForm(menu, 2);
		for (i = 0; i < n; i++) {
			d2_SetElementEnabled(handles[i], 1);
			if (ents->category == 0x1f) {
				if (counts[i] == 1) {
					io_FormatTextBuffer(text, 0x421f, 0x22d, ids[i] * 2 + 0x9a8);
				}
				else if (counts[i] > 1) {
					io_FormatTextBuffer(text, 0x4220, counts[i], 0x22d, ids[i] * 2 + 0x9a8);
				}
				else {
					io_FormatTextBuffer(text, (int) str_fmt_s, ids[i] * 2 + 0x9a8);
				}
			}
			else {
				if (counts[i] == 1) {
					io_FormatTextBuffer(text, 0x4129, 0x228, ids[i] * 2 + 0x9a8);
				}
				else if (counts[i] > 1) {
					io_FormatTextBuffer(text, 0x412a, counts[i], 0x228, ids[i] * 2 + 0x9a8);
				}
				else {
					io_FormatTextBuffer(text, (int) str_fmt_s, ids[i] * 2 + 0x9a8);
				}
			}
			d2_SetControlText(handles[i], (int) text);
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < n; i++) {
				if (handles[i] == d2_CurrentElementId) {
					sel = i;
					break;
				}
			}
			if (sel != -1) {
				memset(&req, 0, sizeof(req));
				req.kind = 0x8c;
				req.flag = 1;
				req.owner = *(unsigned int*) (*(unsigned short*) (gebaeude + 0x27) * 0x21c +
											  (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)));
				req.self = *(unsigned int*) (gebaeude + 1);
				req.date0 = (*(int*) &gm_ClockTimestampNow);
				req.date1 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
				req.date2 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
				req.date3 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
				req.good = ids[sel];
				j = 0;
				p = (unsigned char*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4));
				do {
					if (j >= 4) {
						break;
					}
					if (p[0x184]) {
						req.list[j] = *(unsigned int*) p;
						j++;
					}
					p += 0x21c;
				} while ((int) p < (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + 0x65400);
				for (i = j; i < 4; i += 2) {
					req.list[i] = 0xffffffff;
				}
				if (j) {
					h = cm_SendCopyEntityData(&req);
					if (h != -1) {
						while (1) {
							if (cm_GetCommandStatus(h)) {
								break;
							}
							main_RunFrameLoop(0, 0x20007);
						}
					}
					hud_State.main_LoopFlags = 0x677c7;
					sv_ClearObjectSelection();
				}
				else {
					d2_ShowModalMessageBox(txt_TextTable.txt_TextEntries[TXT_NO_WORKER_SELECTED], 4);
					sv_ClearObjectSelection();
				}
			}
		}
		else if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			d2_DialogCloseRequested = 1;
		}
	}
	sv_ClearObjectSelection();
	d2_RestoreHudAfterDialog();
	d2_DestroyForm(menu);
	d3_EndCameraAndUiMode();
}
#if !defined(REBREW_GOLD)
#endif

/* ADDRESS: GOLDTL 0x0058dbe0 */
/* ADDRESS: GOLDDETL 0x005738a0 */
/* ADDRESS: GOLDDE 0x00585380 */
void d2_OpenFriedhofFogDialog(int building)
{
	int query[0x14];
	char text[1024];
	int req[0x3e];
	int dialogId;
	int firstControl;
	int secondControl;
	int local_slot;
	int cost;
	int idx;
	int ok_btn;
	int rec;
	int cancel_btn;
	int fill_n;
	char* fill;

	io_FormatTextBuffer(text, 0x40c8, 0x40b6);
	if (he_StartHandlungSearch(2, 0, 0x90, 3, *(int*) (building + 1))) {
		d3snd_QueueSound(0xffffffff, 0, (char*) "_NACHRICHTEN_FRIEDHOF_14", 0, 100);
		d2_ShowModalMessageBox(text, 0);
		return;
	}
	fill_n = 0x50;
	fill = (char*) query;
	/*
	 * The reference zero-fills with the hand-written block-fill prelude no
	 * msvc6 C spelling emits (archived docs/codegen-walls.md 6b).
	 */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (fill);
		int fill_len_ = (int) (fill_n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, fill        ; edi = destination
		mov ebx, fill_n      ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
	query[0] = 1;
	query[1] = -1;
	query[4] = 6;
	query[2] = 0xa07c43b4;
	query[3] = 1;
	query[0x13] = 0x727;
	rec = d2_RunCityScrollMapDialog(1, query, (int) txt_TextTable.txt_TextEntries[16566], 0, 0);
	if (!rec) {
		d3_EndCameraAndUiMode();
		return;
	}
	dialogId = (int) d2_LoadForm(0, 0, (char*) "Locations\\Friedhof\\Fog");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dialogId);
	d2_SetForm(dialogId, 0);
	d2_InitWindowBounds(*&d2_CurrentWindowId);
	d2_SetForm(dialogId, 1);
	io_AppendText((char*) (0x40b7), 0x40b6, ((BUILDING_RECORD*) rec)->slot_index.u16, rec);
	firstControl = d2_AddWindowValueGauge(100, 0xa0, 200, 0, 2, 0x7b, 0x82, *&d2_CurrentWindowId);
	d2_SetElementValue(firstControl, 0, 2, 0);
	d2_SetValueGaugeFlags(firstControl, 0x82);
	d2_SetValueGaugeLabel(firstControl, *(int*) ((int) txt_TextTable.txt_TextEntries + 0x102fc));
	d2_SetValueGaugeStepLabels(
		firstControl,
		3,
		*(int*) ((int) txt_TextTable.txt_TextEntries + 0x10300),
		*(int*) ((int) txt_TextTable.txt_TextEntries + 0x10304),
		*(int*) ((int) txt_TextTable.txt_TextEntries + 0x10308)
	);
	secondControl = d2_AddWindowValueGauge(100, 0xbe, 200, 0, 2, 0x7b, 0x82, *&d2_CurrentWindowId);
	d2_SetElementValue(secondControl, 0, 2, 0);
	d2_SetValueGaugeFlags(secondControl, 0x82);
	d2_SetValueGaugeLabel(secondControl, *(int*) ((int) txt_TextTable.txt_TextEntries + 0x1030c));
	d2_SetValueGaugeStepLabels(
		secondControl,
		3,
		*(int*) ((int) txt_TextTable.txt_TextEntries + 0x10310),
		*(int*) ((int) txt_TextTable.txt_TextEntries + 0x10314),
		*(int*) ((int) txt_TextTable.txt_TextEntries + 0x10318)
	);
	d2_SetForm(dialogId, 2);
	cancel_btn = io_AppendText((char*) (0x40be));
	ok_btn = d2_GetWindowListItem(dialogId, 2, cancel_btn);
	cancel_btn = d2_GetWindowListItem(dialogId, 2, cancel_btn + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		d2_SetForm(dialogId, 3);
		io_AppendText((char*) ((int) str_dollar_C));
		cost = (d2_GetControlValue(secondControl) + 2) * (d2_GetControlValue(firstControl) + 2);
		io_AppendText((char*) (0x40b9));
		io_AppendText((char*) (0x40ba), cost);
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			goto request_dialog_close;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok_btn) {
				local_slot = gm_LocalPlayerSlot;
				if (d2_CheckActionBlocker(
						(int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + local_slot * 0x21c),
						cost
					) == 1) {
					for (idx = 0; idx < 0x3e; idx++) {
						req[idx] = 0;
					}
					((char*) req)[4] = 0x90;
					((char*) req)[0x36] = 2;
					((HE_MESSAGE_HEADER*) req)->f_8.s32 =
						*(int*) (gm_LocalPlayerSlot * 0x21c +
								 (unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)));
					((HE_MESSAGE_HEADER*) req)->f_c.s32 = *(int*) (building + 1);
					*(pos14_7f4c00*) ((char*) req + 0x28) = gm_ClockTimestampNow;
					*(int*) ((char*) req + 0x5c) = d2_GetControlValue(firstControl);
					*(int*) ((char*) req + 0x60) = d2_GetControlValue(secondControl);
					*(int*) ((char*) req + 0x58) = ((BUILDING_RECORD*) rec)->entity_id.s32;
					cm_SendCopyEntityData(req);
				request_dialog_close:
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == cancel_btn) {
				goto request_dialog_close;
			}
		}
	} while (main_RunFrameLoop((int) d2_OpenFriedhofFogDialog, 0x677c7));
	d2_DestroyForm(dialogId);
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLDDETL 0x00573c70 */
/* ADDRESS: GOLDDE 0x00585750 */
int d2_OpenSeanceDialog(int unused, char* s, struct result* out)
{
	int b8;
	int price[3];
	int r;
	int h;
	int b4;
	int b6;
	int cancel;
	int k;
	struct rec44* p;

	(void) unused;

	r = 0;
	out->cost = 0;
	out->kind = 0;
	out->f8 = *(int*) (s + 0x20);
	out->fc = s[0x24];
	price[0] = 4;
	price[1] = 6;
	price[2] = 8;
	out->f10 = **(int**) (s + 0x2c + *(int*) (s + 0x88) * 0xc);
	p = *(struct rec44**) (s + 0x2c + *(int*) (s + 0x88) * 0xc);
	out->rec = *p;
	if ((((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].flags & 8) != 0) {
		d2_ShowGreenMessageBox(
			(int) txt_TextTable.txt_TextEntries[16588],
			(int) txt_TextTable.txt_TextEntries[16589],
			0
		);
		return 0;
	}
	h = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\Seance");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x40ce), 0x40cc);
	d2_SetForm(h, 2);
	b4 = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x40cf), 4));
	b6 = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x40d0), 6));
	b8 = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x40d1), 8));
	cancel = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x40d2)));
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
			else {
				if (d2_CurrentElementId == b4) {
					k = d2_CheckActionBlocker(
						(int) &((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
						4
					);
				}
				else if (d2_CurrentElementId == b6) {
					k = d2_CheckActionBlocker(
							(int) &((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
							6
						) *
						2;
				}
				else if (d2_CurrentElementId == b8) {
					k = d2_CheckActionBlocker(
							(int) &((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
							8
						) *
						3;
				}
				else {
					continue;
				}
				if (k != 0) {
					out->kind = k;
					out->cost = price[k - 1];
					r = 1;
					d2_DialogCloseRequested = 1;
				}
			}
		}
	} while (main_RunFrameLoop((int) d2_OpenSeanceDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
	return r;
}

/* ADDRESS: GOLDTL 0x0058e220 */
/* ADDRESS: GOLDDETL 0x00573ee0 */
/* ADDRESS: GOLDDE 0x005859c0 */
char* d2_RunSeance(char* unused, char* scriptSubjectArg)
{
	int h;
	unsigned int wait[9];
	int snd[8];
	int ids[8];
	char name[0x100];
	char text[0x400];
	int w;
	char* p;
	char* q;
	unsigned int t0;
	int i;
	int j;
	int k;
	int* subjectFields;

	d2_RollSeanceAudioPairs(8, snd, ids, 0x40d7);
	w = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\Seance2");
	d2_SetOverlayAnimation(0, 0);
	d2_PositionFormWindows(w, 1);
	d2_SetForm(w, 0);
	h = evt_LoadGfxScript("LOCATIONS\\KRYPTA\\SEANCE_KRYPTA.esc");
	if (h != 0) {
		subjectFields = &((S58*) scriptSubjectArg)->x48;
		p = gm_FindOrAllocHeadSet(
			((d2_RunSeance_Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].b9,
			((d2_RunSeance_Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].b164
		);
		if (p == 0) {
			gm_FindOrAllocHeadSet(
				((d2_RunSeance_Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].b9,
				0
			);
		}
		q = gm_FindOrAllocHeadSet(subjectFields[1], subjectFields[0]);
		if (q == 0) {
			q = gm_FindOrAllocHeadSet(subjectFields[1], 0);
		}
		sprintf(text, "%s %s", p + 4, q + 4);
		evt_RunScriptLine(h, text);
	}
	k = sbs_IsInitialized();
	i = 0;
	if (k != 0) {
		for (; i < 8; i++) {
			k = snd[i] - 0x40d7;
			sprintf(name, "_SEANCE_FORMEL_PART_%i_0%i", k / 6 + 1, k % 6);
			wait[i] = ((int (*)(int, int, char*, int, int)) d3snd_QueueSound)(-7, 0, name, -1, 0x64);
		}
		for (j = 0; j < 8; j++) {
			while (sb_IsSamplePlaying(wait[j]) == 0) {
				main_RunFrameLoop(0, 0x743c7);
			}
			d2_SetForm(w, 0);
			io_AppendText((char*) (snd[j]));
			while (sb_IsSamplePlaying(wait[j]) != 0) {
				main_RunFrameLoop(0, 0x743c7);
			}
		}
	}
	else {
		t0 = ((unsigned int) gm_GameTicks);
		wait[0] = 0x47;
		wait[1] = 0xf8;
		wait[2] = 0xf8;
		wait[3] = 0xf8;
		wait[4] = 0xf8;
		wait[5] = 0xf8;
		wait[6] = 0xf8;
		wait[7] = 0xf8;
		wait[8] = 0xf8;
		do {
			if (wait[i] + t0 < ((unsigned int) gm_GameTicks)) {
				t0 = ((unsigned int) gm_GameTicks);
				d2_SetForm(w, 0);
				if (i >= 8) {
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_SetForm(w, 0);
					io_AppendText((char*) (snd[i]));
					i++;
				}
			}
		} while (main_RunFrameLoop((int) d2_RunSeance, 0x743c7) != 0);
	}
	d2_DestroyForm(w);
	return (char*) h;
}

/* ADDRESS: GOLDDETL 0x00574160 */
/* ADDRESS: GOLDDE 0x00585c40 */
void d2_RollSeanceAudioPairs(int n, int* a, int* b, int base)
{
	int i;
	int v;

	for (i = 0; i < n; i += 2) {
		v = gm_RandomMod(3);
		b[i] = v;
		b[i + 1] = v;
		a[i] = v + base;
		a[i + 1] = b[i] + base + 3;
		base += 6;
	}
}

/* ADDRESS: GOLDDETL 0x005741d0 */
/* ADDRESS: GOLDDE 0x00585cb0 */
void d2_RunSeanceDialog(char* e, char* res)
{
	char* m;
	int list[4];
	unsigned short* p;
	int b;
	int h;
	int t;
	int i;
	int v;
	int cnt;
	float f;

	d3snd_SelectVoiceCode(*(int*) (res + 0x14), *(int*) (res + 0x4c));
	m = d2_RunSeance(e, res);
	p = gm_FindMostWantedCrimeTarget(
		((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]),
		4,
		list,
		&cnt
	);
	b = p == 0;
	f = gv_CalcSeanceBonus(e);
	if (gm_RandomFloat01() + f - 0.1f < 1.0f) {
		b = 2;
	}
	h = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\Friedhof");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	d2_SetForm(h, 1);
	t = d3snd_SelectVoiceCode(*(int*) (res + 0x14), *(int*) (res + 0x4c));
	if (b == 0) {
		for (i = 0; i < cnt; i++) {
			cm_RequestLinkEvidence(
				list[i],
				((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id
			);
		}
		gm_IncreaseEntityStat(
			((ENTITY_RECORD*) &(
				(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			)[gm_LocalPlayerSlot]),
			1
		);
		io_AppendText((char*) (0x40ef), 0x40cc, *p);
		d3snd_QueueSound(t, 0, "GEIST_KOMMT", gm_RandomMod(8), 0xfa);
	}
	else if (b == 1) {
		v = (gm_RandomMod(0x200) + 0x200) << 5;
		cm_RequestMoveCredits(
			((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id,
			-1,
			gm_ActiveTownIndex,
			v
		);
		io_AppendText((char*) (0x40f0), 0x40cc, v);
		d3snd_QueueSound(t, 0, "GEIST_KOMMT", gm_RandomMod(8), 0xfa);
	}
	else {
		io_AppendText((char*) (0x40d3), 0x40cc);
		d3snd_QueueSound(t, 0, "GEIST_KOMMT_NICHT", gm_RandomMod(8), 0xfa);
	}
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_RunSeanceDialog, 0x777c7) != 0);
	d2_DestroyForm(h);
	if (m != 0) {
		evt_RequestScriptExit(m);
	}
}

/* ADDRESS: GOLDDETL 0x00574450 */
/* ADDRESS: GOLDDE 0x00585f30 */
void d2_RunSeanceTreasureDialog(char* e, char* res)
{
	float f;
	int t;
	char* m;
	int mode;
	int amt;
	int h;

	amt = 0;
	mode = 0;
	t = d3snd_SelectVoiceCode(*(int*) (res + 0x14), *(int*) (res + 0x4c));
	m = d2_RunSeance(e, res);
	f = gv_CalcSeanceBonus(e);
	if (gm_RandomFloat01() + f - 0.4f < 1.0f) {
		mode = 2;
	}
	else {
		char ev[0xf8];

		amt = ((((int) (gm_CalcPersonWealth(gm_LocalPlayerSlot) * 0.25f) > 0x27100)
					? (int) (gm_CalcPersonWealth(gm_LocalPlayerSlot) * 0.25f)
					: 0x27100) < 0xc3500)
				  ? (((int) (gm_CalcPersonWealth(gm_LocalPlayerSlot) * 0.25f) > 0x27100)
						 ? (int) (gm_CalcPersonWealth(gm_LocalPlayerSlot) * 0.25f)
						 : 0x27100)
				  : 0xc3500;
		cm_RequestMoveCredits(
			(
				(struct house_d2_RunSeanceTreasureDialog*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			)[gm_LocalPlayerSlot]
				.handle,
			-1,
			gm_ActiveTownIndex,
			amt
		);
		memset(ev, 0, sizeof(ev));
		ev[4] = 0x8e;
		((HE_MESSAGE_HEADER*) ev)->f_8.s32 =
			((struct house_d2_RunSeanceTreasureDialog*) ((char*) (&spiel_ActorSlots
																	   .gm_EntitySlotTable)))[gm_LocalPlayerSlot]
				.handle;
		((HE_MESSAGE_HEADER*) ev)->f_c.s32 = *(int*) (e + 1);
		((HE_MESSAGE_HEADER*) ev)->game_time = (*(int*) &gm_ClockTimestampNow);
		((HE_MESSAGE_HEADER*) ev)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
		((HE_MESSAGE_HEADER*) ev)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		((HE_MESSAGE_HEADER*) ev)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		ev[0x36] = 1;
		*(int*) (ev + 0x58) = amt;
		cm_SendCopyEntityData(ev);
		gm_IncreaseEntityStat(
			(ENTITY_RECORD*) &(
				(struct house_d2_RunSeanceTreasureDialog*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			)[gm_LocalPlayerSlot],
			3
		);
	}
	h = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\Friedhof");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	d2_SetForm(h, 1);
	if (mode == 0) {
		d3snd_QueueSound(t, 0, "GEIST_KOMMT", gm_RandomMod(8), 0xfa);
		io_AppendText((char*) (0x40f1), 0x40cc, amt);
	}
	else {
		d3snd_QueueSound(t, 0, "GEIST_KOMMT_NICHT", gm_RandomMod(8), 0xfa);
		io_AppendText((char*) (0x40d3), 0x40cc);
	}
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_RunSeanceTreasureDialog, 0x777c7) != 0);
	d2_DestroyForm(h);
	if (m != 0) {
		evt_RequestScriptExit(m);
	}
}

/* ADDRESS: GOLDDETL 0x00574720 */
/* ADDRESS: GOLDDE 0x00586200 */
void d2_RunSeanceItemsDialog(char* e, char* res)
{
	char* m;
	float f;
	struct level lv;
	struct offer list[15];
	int mode;
	int id;
	int t;
	int h;
	int i;
	int v;

	id = 0;
	t = d3snd_SelectVoiceCode(*(int*) (res + 0x14), *(int*) (res + 0x4c));
	m = d2_RunSeance(e, res);
	memset(list, 0, sizeof(list));
	list[0].id = 0x2b8;
	list[1].id = 0x2bb;
	list[2].id = 0x2bc;
	list[3].id = 0x2bf;
	list[4].id = 0x2c2;
	list[5].id = 0x2c3;
	list[6].id = 0x2bd;
	list[7].id = 0x2c1;
	list[8].id = 0x2c4;
	list[9].id = 0x2c5;
	list[10].id = 0x2c6;
	list[11].id = 0x2ba;
	list[12].id = 0x2c0;
	list[13].id = 0x2be;
	list[14].id = 0x2b9;
	gm_CheckEntityObjectSlots(
		((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]),
		0xf,
		list,
		&lv
	);
	if ((lv.n == 6 && lv.x == 0) || lv.total == 0xf) {
		mode = 1;
	}
	else {
		i = gm_RandomMod(0xf);
		while (list[i].taken != 0) {
			i = (i + 1) % 0xf;
		}
		id = list[i].id;
		mode = 0;
	}
	f = gv_CalcSeanceBonus(e);
	if (gm_RandomFloat01() + f - 0.2f < 1.0f) {
		mode = 2;
	}
	h = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\Friedhof");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	d2_SetForm(h, 1);
	if (mode == 0) {
		cm_SendSellObjekt(
			((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id,
			-1,
			id,
			1,
			gm_ActiveTownIndex,
			0
		);
		gm_IncreaseEntityStat(
			((ENTITY_RECORD*) &(
				(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			)[gm_LocalPlayerSlot]),
			2
		);
		io_AppendText((char*) (0x40f2), 0x40cc, id * 2 + 0x9a8);
		d3snd_PlaySoundEffect(t, 0, "GEIST_KOMMT", gm_RandomMod(8));
	}
	else if (mode == 1) {
		v = (gm_RandomMod(0x400) + 1000) << 5;
		cm_RequestMoveCredits(
			((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id,
			-1,
			gm_ActiveTownIndex,
			v
		);
		io_AppendText((char*) (0x40f3), 0x40cc, v);
		d3snd_PlaySoundEffect(t, 0, "GEIST_KOMMT", gm_RandomMod(8));
	}
	else {
		io_AppendText((char*) (0x40d3), 0x40cc);
		d3snd_PlaySoundEffect(t, 0, "GEIST_KOMMT_NICHT", gm_RandomMod(8));
	}
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_RunSeanceItemsDialog, 0x777c7) != 0);
	d2_DestroyForm(h);
	if (m != 0) {
		evt_RequestScriptExit(m);
	}
}

/* ADDRESS: GOLDDETL 0x00574a80 */
/* ADDRESS: GOLDDE 0x00586560 */
int d2_RunSeanceMenu(int entity, char* s, int resultOut)
{
	int r;
	int i;

	r = 0;
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			for (i = 0; i < 8; i++) {
				if (d2_CurrentElementId == *(int*) (s + 0x28 + i * 0xc)) {
					*(int*) (s + 0x88) = i;
					d2_SetFormVisibility(*(int*) s, 0);
					r = d2_OpenSeanceDialog(entity, s, (struct result*) resultOut);
					d2_SetFormVisibility(*(int*) s, 1);
					break;
				}
			}
			if (r != 0) {
				r = 1;
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_RunSeanceMenu, 0x677c7) != 0);
	return r;
}

/* ADDRESS: GOLD 0x005868d0 */
/* ADDRESS: GOLDTL 0x0058ee70 */
/* ADDRESS: GOLDDETL 0x00574b30 */
/* ADDRESS: GOLDDE 0x00586610 */
void d2_RunSeanceAction(char* e)
{
	Result_58ee70 result;
	unsigned char text[0x100];
	GV_SLOT_ENTRY* rec;
	int r;
	unsigned char v;

	rec = gv_FindSlotEntryFiltered(
		(unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + gm_LocalPlayerSlot * 0x21c,
		e,
		0,
		(void*) ((int) gm_SameEntityId),
		0xff
	);
	if (rec != 0) {
		Dialog_58ee70 dlg;
		dlg.rec = (char*) rec;
		dlg.rec_id = rec->f_0;
		v = gm_GetEntitySlotIndex(*(int*) (e + 0x65), rec);
		dlg.rec_state = v;
		io_FormatTextBuffer(text, 0x4107, he_GraveSlotTextIds[rec->f_0]);
		if (!d2_CreateRentAGraveDialog((int*) &dlg, (int) txt_TextTable.txt_TextEntries[16588])) {
			d3_EndCameraAndUiMode();
			return;
		}
		r = d2_RunSeanceMenu((int) e, (char*) &dlg, (int) &result);
		d2_DestroyForm(dlg.dlg);
		if (r != 0) {
			cm_RequestChangeBits(
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + gm_LocalPlayerSlot * 0x21c + 4),
				0x1cc,
				4,
				0x800000,
				0
			);
			if (result.cost != 0) {
				gm_ModifyHealth(
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + gm_LocalPlayerSlot * 0x21c + 4),
					-result.cost
				);
			}
			switch (result.kind) {
			case 1:
				d2_RunSeanceDialog(e, (char*) &result);
				break;
			case 2:
				d2_RunSeanceItemsDialog(e, (char*) &result);
				break;
			case 3:
				d2_RunSeanceTreasureDialog(e, (char*) &result);
				break;
			}
		}
		d3_EndCameraAndUiMode();
	}
	else {
		d2_ShowModalMessageBox(txt_TextTable.txt_TextEntries[16597], 0);
	}
}

/* ADDRESS: GOLDDETL 0x00574ce0 */
/* ADDRESS: GOLDDE 0x005867c0 */
void he_DispatchEntityInteractReturn(void)
{
	char* r;

	if (sv_HoveredCharacter != 0 && (sv_HoveredCharacter[0x1b4] & 1) &&
		(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc)) != 0) {
		he_SetEntityScriptFlag(sv_HoveredCharacter, 0);
		cm_RequestCopyEntityData(
			((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id,
			*(int*) (sv_HoveredCharacter + 4),
			-5,
			0
		);
		r = ch_AttachEntityGfxScript(sv_HoveredCharacter, (int) "locations/friedhof/schlag_FRIEDHOF.esc");
		if (r != 0) {
			*(int*) (r + 0xc8c) = 1;
		}
	}
}

/* ADDRESS: GOLDDETL 0x00574d60 */
/* ADDRESS: GOLDDE 0x00586840 */
void d2_RunFriedhofActions(int arg)
{
	int graveCareAction;
	int createHelperAction;
	int insuranceAction;
	int burialPlanAction;
	int transportAction;
	int ageAction;
	int hauntAction;
	int ingredientAction;
	int rentGraveAction;

	ageAction = 0;
	hauntAction = 0;
	burialPlanAction = 0;
	ingredientAction = 0;
	createHelperAction = 0;
	graveCareAction = 0;
	insuranceAction = 0;
	transportAction = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((int) d2_RunFriedhofActions, 0x67fff) != 0) {
		((void (*)(int)) d3_TriggerFriedhofChatScript)(arg);
		if ((d2_SelectedEntityUiFlags & 0x200) != 0) {
			ageAction = RegisterStatusText("contact_ALTERN_LASSEN", (int) txt_TextTable.txt_TextEntries[16544], 0x2f);
			hauntAction = RegisterStatusText("contact_HEIMSUCHUNG", (int) txt_TextTable.txt_TextEntries[16532], 0x29);
			ingredientAction =
				RegisterStatusText("contact_ZUTATEN_SUCHEN", (int) txt_TextTable.txt_TextEntries[16679], 0x13);
			graveCareAction =
				RegisterStatusText("contact_GRAEBER_PFLEGEN", (int) txt_TextTable.txt_TextEntries[16669], 0x2a);
			createHelperAction =
				RegisterStatusText("contact_GEHILFEN_ERSCHAFFEN", (int) txt_TextTable.txt_TextEntries[16688], 0x28);
			insuranceAction =
				RegisterStatusText("contact_VERSICHERUNG", (int) txt_TextTable.txt_TextEntries[16628], 0x2b);
			burialPlanAction =
				RegisterStatusText("contact_LIEGEPLAN", (int) txt_TextTable.txt_TextEntries[16644], 0x13);
			transportAction = RegisterStatusText(
				"contact_TRANSPORT",
				(int) txt_TextTable.txt_TextEntries[TXT_CONTACT_TRANSPORT],
				0x15
			);
		}
		rentGraveAction = RegisterStatusText("contact_GRAB_MIETEN", (int) txt_TextTable.txt_TextEntries[16645], 0x16);
		if (sv_ClickedObjekt != 0) {
			if ((d2_SelectedEntityUiFlags & 0x200) != 0) {
				((void (*)(int)) he_DispatchEntityInteractReturn)(arg);
				if (sv_ClickedObjekt == ageAction) {
					d2_RunAlternLassenDialog((const unsigned char*) arg);
				}
				else if (sv_ClickedObjekt == hauntAction) {
					d2_ShowHauntingDialog((char*) arg);
				}
				else if (sv_ClickedObjekt == ingredientAction) {
					d2_RunRohstoffsuchenDialog((unsigned char*) arg);
				}
				else if (sv_ClickedObjekt == graveCareAction) {
					d2_StartGrabpflege(arg);
				}
				else if (sv_ClickedObjekt == createHelperAction) {
					d2_OpenFriedhofGehilfenDialog((char*) arg);
				}
				else if (sv_ClickedObjekt == insuranceAction) {
					d2_RunDeathPactDialog((char*) arg);
				}
				else if (sv_ClickedObjekt == burialPlanAction) {
					d2_RunLiegeplanDialog(arg);
				}
				else if (sv_ClickedObjekt == transportAction) {
					d2_OpenTransportPanel(arg);
				}
			}
			if ((d2_SelectedEntityUiFlags & 0x80) != 0 && sv_ClickedObjekt == rentGraveAction) {
				d2_RunGraveyardDialog((unsigned char*) arg);
			}
		}
		else if (gm_AllEntitiesControllable != 0) {
			if ((*(unsigned char*) &io_LastKeyCode) == 0x1e) {
				d2_RunAlternLassenDialog((const unsigned char*) arg);
			}
			else if ((*(unsigned char*) &io_LastKeyCode) == 0x2f) {
				d2_RunDeathPactDialog((char*) arg);
			}
			else if ((*(unsigned char*) &io_LastKeyCode) == 0x22) {
				d2_OpenFriedhofFogDialog(arg);
			}
			else if ((*(unsigned char*) &io_LastKeyCode) == 0x23) {
				d2_ShowHauntingDialog((char*) arg);
			}
			else if ((*(unsigned char*) &io_LastKeyCode) == 0x19) {
				d2_StartGrabpflege(arg);
			}
			else if ((*(unsigned char*) &io_LastKeyCode) == 0x16) {
				d2_RunGraveyardDialog((unsigned char*) arg);
			}
			else if ((*(unsigned char*) &io_LastKeyCode) == 0x11) {
				d2_OpenFriedhofGehilfenDialog((char*) arg);
			}
		}
		d3_UpdateBuildingInteriorState();
	}
}

#define d2_SetElementValue ((void (*)(int, int, int, int)) d2_SetElementValue)
/* ADDRESS: GOLDTL 0x0058f310 */
/* ADDRESS: GOLDDETL 0x00574fd0 */
/* ADDRESS: GOLDDE 0x00586ab0 */
void d2_ShowHauntingDialog(char* subject)
{
	int q[20];
	char req[0xf8];
	int flag;
	int b1;
	int b2;
	int b3;
	int n;

	int i;

	int id;
	int h;
	char* v;
	ENTITY_SLOT* hh;

	for (i = 0; i < 20; i++) {
		q[i] = 0;
	}
	for (i = 7; i < 15; i++) {
		q[i] = -1;
	}
	q[0] = 1;
	q[1] = 0x400;
	q[4] = 6;
	v = d2_OpenTargetPicker(q, txt_TextTable.txt_TextEntries[16533], 0, 0);
	if (v == 0) {
		d3_EndCameraAndUiMode();
		return;
	}
	d2_InitPlayerBar(subject, 0);
	h = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\Friedhof");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	n = io_AppendText(
		(char*) (0x4098),
		0x4097,
		((ENTITY_SLOT*) v)->entity_index.u16,
		((ENTITY_SLOT*) v)->entity_index.u16
	);
	b1 = d2_GetWindowListItem(h, 1, n);
	d2_SetForm(h, 2);
	n = io_AppendText((char*) (0x4099));
	b2 = d2_GetWindowListItem(h, 2, n);
	b3 = d2_GetWindowListItem(h, 2, n + 1);
	d2_SetElementValue(b1, 4, 0xc, 4);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == b2) {
				flag = 0;
				n = d2_GetControlValue(b1);

				if (d2_CheckActionBlocker(
						(int) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
						n
					) == 0) {
					flag = 1;
				}
				hh = 0;
				for (i = 0; i < 768; i++) {
					if (*(unsigned char*) ((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]
											   .unk_17c[0xc]) != 0) {
						hh = ((ENTITY_SLOT*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]);
						break;
					}
				}
				if (hh == 0) {
					d2_ShowModalMessageBox(txt_TextTable.txt_TextEntries[16531], 0);
				}
				else if (flag == 0) {
					for (i = 0; i < 0x3e; i++) {
						*(int*) (req + i * 4) = 0;
					}
					req[4] = 0x88;
					req[0x36] = 2;
					((HE_MESSAGE_88*) req)->f_64 = n;
					((HE_MESSAGE_HEADER*) req)->f_8.s32 =
						*&((ENTITY_RECORD*) ((((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) -
											 4))[*(unsigned short*) (subject + 0x27)]
							  .entity_id;
					((HE_MESSAGE_HEADER*) req)->f_c.s32 = *(int*) (subject + 1);
					((HE_MESSAGE_HEADER*) req)->game_time = (*(int*) &gm_ClockTimestampNow);
					((HE_MESSAGE_HEADER*) req)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
					((HE_MESSAGE_HEADER*) req)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
					((HE_MESSAGE_HEADER*) req)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
					((HE_MESSAGE_88*) req)->f_5c = ((ENTITY_SLOT*) v)->entity_id.s32;
					((HE_MESSAGE_88*) req)->f_60 = hh->entity_id.s32;
					((HE_MESSAGE_HEADER*) req)->f_38 = hh->entity_id.s32;
					if (((ENTITY_SLOT*) v)->current_building.s32 != 0) {
						((HE_MESSAGE_88*) req)->f_58 = *(int*) (((ENTITY_SLOT*) v)->current_building.s32 + 1);
					}
					else if (((ENTITY_SLOT*) v)->home_building.s32 != 0) {
						((HE_MESSAGE_88*) req)->f_58 = *(int*) (((ENTITY_SLOT*) v)->home_building.s32 + 1);
					}
					else {
						F8 f;
						flag = -1;
						f.mask = 0x7b4c4a0;
						f.b = 0;
						((int (*)(char*, int, F8, int, float, int*)) ai_FindEntityInFavorRange)(
							((char*) &(
								(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							)[gm_LocalPlayerSlot]),
							0,
							f,
							0,
							100.0f,
							&flag
						);
						((HE_MESSAGE_88*) req)->f_58 = flag;
					}
					id = cm_SendCopyEntityData(req);
					while (id != -1 && cm_GetCommandStatus(id) == 0) {
						main_RunFrameLoop(0, 0x20007);
					}
					hud_State.main_LoopFlags = 0x677c7;
					d2_DialogCloseRequested = 1;
					d2_ShowModalMessageBox(txt_TextTable.txt_TextEntries[16538], 0);
				}
			}
			else if (d2_CurrentElementId == b3) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_ShowHauntingDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
	d3_EndCameraAndUiMode();
}
#undef d2_SetElementValue

/* ADDRESS: GOLDTL 0x0058f6a0 */
/* ADDRESS: GOLDDETL 0x00575360 */
/* ADDRESS: GOLDDE 0x00586e40 */
void d2_RunAlternLassenDialog(const unsigned char* entity)
{
	unsigned long query[20];
	char text[0x200];
	struct hand_s* hdl;
	struct entry_s* found;
	int dlg;
	int ok;
	int cancel;
	int selected;
	int r;
	int i;
	int denied;
	unsigned char* pe;
	struct f8_s f;

	memset(query, 0, sizeof(query));
	memset(query + 7, 0xff, 8 * sizeof(*query));
	query[0] = 1;
	query[1] = 0x400;
	query[4] = 6;
	hdl = (struct hand_s*)
		d2_OpenTargetPicker((char*) query, txt_TextTable.txt_TextEntries[TXT_ALTERN_LASSEN_TITLE], 0, 0);
	if (hdl == 0) {
		d3_EndCameraAndUiMode();
		return;
	}
	d2_InitPlayerBar((char*) entity, 0);
	dlg = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\Friedhof");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) 0x40a4, 0x40a3, *(unsigned short*) hdl, 4);
	d2_SetForm(dlg, 2);
	r = io_AppendText((char*) 0x40a5);
	ok = d2_GetWindowListItem(dlg, 2, r);
	cancel = d2_GetWindowListItem(dlg, 2, r + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				denied = 0;
				found = 0;
				r = d2_CheckActionBlocker(
					(int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + gm_LocalPlayerSlot * 0x21c,
					4
				);
				if (r == 0) {
					denied = 1;
				}
				i = 0;
				pe = (unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x188;
				do {
					if (*pe != 0) {
						found = (struct entry_s*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + i * 0x21c);
						break;
					}
					i++;
					pe += 0x21c;
				} while ((int) pe < ((int) spiel_ActorSlots.g_entity_base + 0x188));
				if (denied == 0) {
					if (found == 0) {
						d2_ShowModalMessageBox(txt_TextTable.txt_TextEntries[16531], 0);
					}
					else {
						struct msg_s msg;

						memset(&msg, 0, sizeof(msg));
						msg.kind = 0x89;
						msg.code = 1;
						msg.f_64 = 4;
						msg.owner = *(int*) ((((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) +
											 *(unsigned short*) (entity + 0x27) * 0x21c);
						msg.target = *(int*) (entity + 1);
						msg.when = gm_ClockTimestampNow;
						msg.f_5c = *(int*) (hdl->pad + 4);
						msg.f_60 = *(int*) (found->data + 4);
						msg.f_38 = *(int*) (found->data + 4);
						if (hdl->a170 != 0) {
							msg.f_58 = *(int*) ((char*) hdl->a170 + 1);
						}
						else if (hdl->a16c != 0) {
							msg.f_58 = *(int*) ((char*) hdl->a16c + 1);
						}
						else {
							selected = -1;
							f.mask = 0x7b4c4a0;
							f.b = 0;
							((int (*)(unsigned short*, int, struct f8_s, int, float, int*)) ai_FindEntityInFavorRange)(
								(unsigned short*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) +
												   gm_LocalPlayerSlot * 0x21c),
								0,
								f,
								0,
								100.0f,
								&selected
							);
							msg.f_58 = selected;
						}
						r = cm_SendCopyEntityData((char*) &msg);
						while (r != -1 && cm_GetCommandStatus(r) == 0) {
							main_RunFrameLoop(0, 0x20007);
						}
						hud_State.main_LoopFlags = 0x677c7;
						io_FormatTextBuffer(text, 0x40a7, *(unsigned short*) found->data);
						d2_ShowModalMessageBox(text, 0);
						d2_DialogCloseRequested = 1;
					}
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_RunAlternLassenDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLD 0x00587480 */
/* ADDRESS: GOLDTL 0x0058fa20 */
/* ADDRESS: GOLDDETL 0x005756e0 */
/* ADDRESS: GOLDDE 0x005871c0 */
void d2_RunLiegeplanDialog(int p)
{
	d2_RunGraveyardPickerDialog(0, (char*) p, (int) txt_TextTable.txt_TextEntries[16644], 0, 0);
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLD 0x005874a0 */
/* ADDRESS: GOLDTL 0x0058fa40 */
/* ADDRESS: GOLDDETL 0x00575700 */
/* ADDRESS: GOLDDE 0x005871e0 */
void d2_RunGraveyardDialog(unsigned char* input)
{
	unsigned char text[0x100];
	View view;
	unsigned char* rec;
	void* obj;

	obj = gv_FindSlotEntryFiltered(
		(void*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
				 (*(unsigned short*) &gm_LocalPlayerSlot) * 0x21c),
		input,
		0,
		(void*) gm_SameEntityId,
		0xff
	);
	if (obj != 0) {
		view.x20 = *(int*) obj;
		view.x1c = (int) obj;
		view.x24 = gm_GetEntitySlotIndex(*(int*) (input + 0x65), obj);
		io_FormatTextBuffer(text, 0x4107, ((char**) &he_GraveSlotTextIds)[*(int*) obj]);
		if (d2_CreateRentAGraveDialog((int*) &view, (int) text) != 0) {
			d2_RunRentAGraveMenu((char*) input, (Req*) &view);
			d2_DestroyForm(view.x0);
			d3_EndCameraAndUiMode();
			return;
		}
		return;
	}
	if (gv_FindEntityGraveSlot(
			((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
			 (*(unsigned short*) &gm_LocalPlayerSlot) * 0x21c),
			&rec,
			&obj
		) == 0) {
		d2_OpenRentAGraveDialog(input);
		d3_EndCameraAndUiMode();
		return;
	}
	d2_ShowModalMessageBox(txt_TextTable.txt_TextEntries[17144], 0);
}

/* ADDRESS: GOLDDETL 0x00575820 */
/* ADDRESS: GOLDDE 0x00587300 */
void d2_StartGrabpflege(int a)
{
	if (d2_CheckOwnerBlocked(a) == 0) {
		d2_RunGraveyardPickerDialog(
			0,
			(char*) a,
			(int) txt_TextTable.txt_TextEntries[TXT_GRABPFLEGE_TITLE],
			1,
			(void (*)(char*, PickResult*)) d2_ConfirmGrabpflege
		);
		d3_EndCameraAndUiMode();
	}
}

/* ADDRESS: GOLD 0x00587600 */
/* ADDRESS: GOLDDETL 0x00575860 */
/* ADDRESS: GOLDDE 0x00587340 */
void d2_OpenFriedhofGehilfenDialog(char* e)
{
	if (d2_CheckOwnerBlocked((int) e) == 0) {
		d2_RunGraveyardPickerDialog(
			0,
			e,
			(int) txt_TextTable.txt_TextEntries[16689],
			0,
			(void (*)(char*, PickResult*)) d2_ShowFriedhofGehilfenDialog
		);
	}
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLDTL 0x0058fbd0 */
/* ADDRESS: GOLDDETL 0x00575890 */
/* ADDRESS: GOLDDE 0x00587370 */
/* ADDRESS: GOLD 0x00587630 */
void d2_RunDeathPactDialog(char* gebaeude)
{
	int id1;
	struct D2_DEATH_PACT_MSG m;
	int id2;
	int dlg;
	int i;
	int one;
	int sel;

	d2_InitPlayerBar(gebaeude, 0);
	dlg = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\Friedhof");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	one = 1;
	d2_SetForm(dlg, one);
	io_AppendText((char*) (0x40f6), 0x40f5, 0x228);
	d2_SetForm(dlg, 2);
	i = io_AppendText((char*) (0x40f7));
	id1 = d2_GetWindowListItem(dlg, 2, i);
	id2 = d2_GetWindowListItem(dlg, 2, i + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = one;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			sel = d2_CurrentElementId;
			if (sel == id1) {
				char* p;
				ENTITY_SLOT* h;

				i = 0;
				p = (char*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x188);
				h = 0;
				do {
					if (*p != 0) {
						h = ((ENTITY_SLOT*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + i * 0x21c));
						break;
					}
					p += 0x21c;
					i++;
				} while ((int) p < ((int) spiel_ActorSlots.g_entity_base + 0x188));
				if (h == 0) {
					d2_ShowModalMessageBox(*(char**) ((int) txt_TextTable.txt_TextEntries + 0x1024c), 0);
				}
				else {
					memset(&m, 0, sizeof(m));
					m.b4 = 0x8a;
					m.b36 = 1;
					m.f8 = *(int*) (*(unsigned short*) (gebaeude + 0x27) * 0x21c +
									(((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)));
					m.fc = *(int*) (gebaeude + 1);
					m.stamp = gm_ClockTimestampNow;
					m.f58 = h->entity_id.s32;
					m.f38 = h->entity_id.s32;
					cm_SendCopyEntityData(&m);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (sel == id2) {
				d2_DialogCloseRequested = one;
			}
		}
	} while (main_RunFrameLoop((int) d2_RunDeathPactDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLD 0x00587820 */
/* ADDRESS: GOLDTL 0x0058fdc0 */
/* ADDRESS: GOLDDETL 0x00575a80 */
/* ADDRESS: GOLDDE 0x00587560 */
void d2_RunFriedhofKapelleMenu(char* e)
{
	int r1;
	int r2;
	int r3;
	int r4;
	int r5;

	r1 = 0;
	r2 = 0;
	r3 = 0;
	r4 = 0;
	r5 = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((int) d2_RunFriedhofKapelleMenu, 0x67fff) != 0) {
		((void (*)(char*)) d3_TriggerFriedhofChatScript)(e);
		if (d2_SelectedEntityUiFlags & 0x200) {
			r1 = RegisterStatusText(
				"contact_PRODUKTION_FRIEDHOFSKAPELLE",
				(int) txt_TextTable.txt_TextEntries[16725],
				0x13
			);
			r2 = RegisterStatusText(
				"contact_TRANSPORT",
				(int) txt_TextTable.txt_TextEntries[TXT_CONTACT_TRANSPORT],
				0x15
			);
			r3 = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextTable.txt_TextEntries[TXT_MEISTERBRIEF], 0xc);
			r4 = RegisterStatusText("ob_GEHILFENBUCH", (int) txt_TextTable.txt_TextEntries[TXT_PERSONALBUCH], 0xc);
			r5 = RegisterStatusText("contact_LAGER", (int) txt_TextTable.txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			((void (*)(char*)) he_DispatchEntityInteractReturn)(e);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == r1) {
				d2_RunProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == r2) {
				d2_OpenTransportPanel((int) e);
			}
			else if (sv_ClickedObjekt == r3) {
				d2_OpenMeisterbriefDialog(e);
			}
			else if (sv_ClickedObjekt == r4) {
				d2_RunPersonalbuchDialog(e, "ob_GEHILFENBUCH");
			}
			else if (sv_ClickedObjekt == r5) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x00575bc0 */
/* ADDRESS: GOLD 0x00587960 */
/* ADDRESS: GOLDDE 0x005876a0 */
void d2_RunFriedhofSeanceMenu(int a)
{
	int v;

	while (main_RunFrameLoop((int) d2_RunFriedhofSeanceMenu, 0x67fff)) {
		v = RegisterStatusText("contact_SEANCE", (int) txt_TextTable.txt_TextEntries[16745], 0x16);
		if (*(int*) &sv_ClickedObjekt != 0 && *(int*) &sv_ClickedObjekt == v) {
			d2_RunSeanceAction((char*) a);
		}
	}
}

/* ADDRESS: GOLDDETL 0x00575c20 */
/* ADDRESS: GOLDDE 0x00587700 */
int d2_SendFriedhofUpgradeWorkerCmd(char* building, unsigned short* worker, int level)
{
	Packet pkt;
	char buf[0x400];
	OBJECT_INSTANCE* entry;

	io_FormatTextBuffer(buf, 0x413a, *worker);
	if (d2_ShowModalMessageBox(buf, 1) != 0) {
		entry = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, 0x211);
		memset(&pkt, 0, sizeof(pkt));
		pkt.type = 0x8f;
		pkt.x36 = 1;
		pkt.x8 = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + gm_LocalPlayerSlot * 540 + 4);
		pkt.xc = *(int*) (building + 1);
		pkt.name = (*&gm_ClockTimestampNow);
		if (entry != 0) {
			pkt.x60 = entry->entity_id.s32;
		}
		else {
			pkt.x60 = -1;
		}
		pkt.x58 = ((ENTITY_SLOT*) worker)->entity_id.s32;
		pkt.x5c = level;
		cm_SendCopyEntityData(&pkt);
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00575d30 */
/* ADDRESS: GOLDDE 0x00587810 */
void d2_RunFriedhofUpgradeWorkerDialog(char* who)
{
	int b2;
	char buf[0x400];
	ENTITY_RECORD* hh;
	int st;
	int h;
	int s;
	int b1;
	int b4;
	int i;
	int k;

	hh = 0;
	st = gm_GetSeason(&gm_ClockTimestampNow);
	if (d2_CheckOwnerBlocked((int) who) != 0) {
		return;
	}
	if (gm_AllEntitiesControllable == 0 && st != 2) {
		io_FormatTextBuffer(buf, 0x413b);
		d2_ShowModalMessageBox(buf, 4);
		d3_EndCameraAndUiMode();
		return;
	}
	if (he_StartHandlungSearch(2, 0, 0x8f, 3, *(int*) (who + 1)) != 0) {
		io_FormatTextBuffer(buf, 0x413c);
		d2_ShowModalMessageBox(buf, 4);
		d3_EndCameraAndUiMode();
		return;
	}
	h = (int) d2_LoadForm(0, 0, "Locations\\Friedhof\\UpgradeWorker");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x4138));
	d2_SetForm(h, 3);
	s = io_AppendText((char*) (0x4139), 0x228);
	b1 = d2_GetWindowListItem(h, 3, s);
	b2 = d2_GetWindowListItem(h, 3, s + 1);
	b4 = d2_GetWindowListItem(h, 3, s + 2);
	d2_InitPlayerBar(who, 0);
	while (main_RunFrameLoop((int) d2_RunFriedhofUpgradeWorkerDialog, 0x677c7) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		for (i = 0; i < 768; i++) {
			if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].selected != 0) {
				hh = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]);
				break;
			}
		}
		if (hh != 0) {
			if (gm_GetEntitySkill((char*) hh, 1) >= 1.0) {
				d2_SetElementEnabled(b1, 0);
			}
			else {
				d2_SetElementEnabled(b1, 1);
			}
			if (gm_GetEntitySkill((char*) hh, 2) >= 1.0) {
				d2_SetElementEnabled(b2, 0);
			}
			else {
				d2_SetElementEnabled(b2, 1);
			}
			if (gm_GetEntitySkill((char*) hh, 4) >= 1.0) {
				d2_SetElementEnabled(b4, 0);
			}
			else {
				d2_SetElementEnabled(b4, 1);
			}
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == b1) {
				k = 1;
			}
			else if (d2_CurrentElementId == b2) {
				k = 2;
			}
			else if (d2_CurrentElementId == b4) {
				k = 4;
			}
			else {
				continue;
			}
			if (hh == 0) {
				d2_ShowModalMessageBox(txt_TextTable.txt_TextEntries[16531], 0);
			}
			else if (d2_SendFriedhofUpgradeWorkerCmd(who, (unsigned short*) hh, k) != 0) {
				d2_DialogCloseRequested = 1;
			}
		}
	}
	d2_DestroyForm(h);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLDDETL 0x00575ff0 */
/* ADDRESS: GOLDDE 0x00587ad0 */
void d2_RunFriedhofInteriorHud(int a)
{
	int x;
	int y;

	x = 0;
	y = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((int) d2_RunFriedhofInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			x = RegisterStatusText("contact_GEHILFEN_VERBESSERN", (int) txt_TextTable.txt_TextEntries[16695], 0x28);
			y = RegisterStatusText("contact_NEBEL_DES_GRAUENS", (int) txt_TextTable.txt_TextEntries[16564], 0x13);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_RunFriedhofUpgradeWorkerDialog((char*) a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_OpenFriedhofFogDialog(a);
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x00576090 */
/* ADDRESS: GOLDDE 0x00587b70 */
int gm_GetBuildingUiFlags(unsigned short* who, unsigned char* p, short* cmd)
{
	unsigned char* t;
	int lvl;
	int flags;
	int i;

	t = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*p];
	lvl = gm_CheckStatLevel(*who, gm_MapBuildingCatToGuildSlot((((BUILDING_PROTOTYPE*) t)->category)));
	flags = 0x81;
	if (*(unsigned short*) (p + 0x25) == *who) {
		flags |= 0x103c;
	}
	if (cmd != 0 && (*cmd == 0x211 || *cmd == 0x205)) {
		flags &= ~1;
	}
	if (*(unsigned short*) (p + 0x27) == *who) {
		flags |= 0x4461;
		for (i = 0; i < 6; i++) {
			if (((BUILDING_PROTOTYPE*) t)->worker_kind[i] == 0) {
				break;
			}
			if (lvl == ((BUILDING_PROTOTYPE*) t)->worker_kind[i]) {
				flags |= 0x2200;
				break;
			}
		}
	}
	if (cmd != 0 && *cmd == 0x21b) {
		flags |= 0x5000;
	}
	if (gm_AllEntitiesControllable != 0) {
		flags = -1;
	}
	return flags;
}

/* ADDRESS: GOLDDETL 0x00576160 */
/* ADDRESS: GOLDDE 0x00587c40 */
void he_SetEntityScriptFlag(char* obj, unsigned int flag)
{
	int id;
	int h;

#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLDDE)
	/* The German build has no owner check. */
	if (*(int*) (obj + 0x16c) != 0 && obj == gm_FindBuildingOwner(*(int*) (obj + 0x16c))) {
		return;
	}
#endif
	id = *(int*) (*(char**) (obj + 0x184) + 0x28);
	if (id != -1) {
		h = evt_FindScriptById(id);
		if (h != 0) {
			evt_RequestScriptExit((char*) h);
		}
	}
	*(unsigned int*) (obj + 0x1b4) ^= (*(unsigned int*) (obj + 0x1b4) ^ flag) & 1;
}

/* ADDRESS: GOLDDETL 0x005761b0 */
/* ADDRESS: GOLDDE 0x00587c90 */
void d3_TriggerFriedhofChatScript(void)
{
	int va;
	char* list[32];
	int n;
	int vb;
	int i;
	int k;
	int s;
	char* e;
	char* e1;
	char* e2;

	e2 = 0;
	n = 0;
	vb = -1;
	va = 0;
	if ((unsigned int) gm_GameTicks < d3_FriedhofChatLastTick + 4500) {
		return;
	}
	d3_FriedhofChatLastTick = gm_GameTicks;
	if (gm_AllEntitiesControllable == 0 && (float) gm_RandomFloat01() < 0.9f) {
		return;
	}
	for (i = 0; i < 32; i++) {
		e = hud_State.ch_ContextCharacters[i];
		if (e != 0 && e[2] == 0x14 && *(char**) (e + 0x184) != 0 &&
			*(int*) (*(char**) (e + 0x184) + 0x88) == d3_ActiveScene) {
			list[n++] = e;
		}
	}
	if (n == 0) {
		return;
	}
	e1 = list[gm_RandomMod(n)];
	if (n > 1) {
		k = gm_RandomMod(n);
		e2 = list[k];
		if (e2 == e1) {
			e2 = list[(k + 1) % n];
		}
	}
	if (e1 != 0) {
		if (e1[9] == 1) {
			va = (*(unsigned int*) (e1 + 4) & 1) + 3;
		}
		else {
			va = *(unsigned int*) (e1 + 4) % 3;
		}
	}
	if (e2 != 0) {
		if (e2[9] == 1) {
			vb = (*(unsigned int*) (e2 + 4) & 1) + 3;
		}
		else {
			vb = *(unsigned int*) (e2 + 4) % 3;
		}
	}
	s = evt_LoadGfxScript("locations\\friedhof\\gespraeche.esc");
	if (s != 0) {
		((void (*)(int, int, int, int, int)) evt_CallScriptFunction)(s, 3, *(int*) (e1 + 0x184), va, vb);
	}
}
