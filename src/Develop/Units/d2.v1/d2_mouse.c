/* clang-format off */
#include <stdio.h>
#include "Units/units_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include <stdlib.h>
#include <string.h>

#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_hud_rect_slot.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/anim_slot.h"
#include "Develop/Units/d2.v1/client_cursor.h"
#include "Develop/Units/d2.v1/d2_window.h"
#else
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d2.v1/d2_win.h"
#endif
/* clang-format on */

typedef DISPLAY_COUNTER Pair0c;

#if !defined(REBREW_GOLD)
struct D2_DISPLAY_COUNTER_SLOT {
	int key;
	int count;
	int extra;
};

#endif
typedef struct Tag {
	int id;
	int val;
	int pad;
} Tag;

#if !defined(REBREW_GOLD)
/* SIZE 0xc */
typedef struct {
	int id;
	int value;
	int p8;
} Item;

/* SIZE 0x14 */
typedef struct {
	char p0[0xe];
	short x;
	short y;
	char p12[2];
} Slot;

/* SIZE 0x54 */
typedef struct {
	char p0[0x50];
	short x50;
	char p52[2];
} Cls;

/* SIZE 0xc */
typedef struct {
	char p0[4];
	int w;
	int h;
} Ctx;

#endif

#ifdef REBREW_GOLD
typedef struct {
	int id;
	char pad_004[8];
	int window_flags;
	char pad_010[0x250 - 0x10];
	int scroll;
	char pad_254[0x260 - 0x254];
	unsigned char scroll_limit;
	char pad_261[3];
	int step;
	char pad_268[0x27c - 0x268];
	short font;
	char pad_27e[2];
	int active;
	char pad_284[0x3a8 - 0x284];
	int down_btn;
	int up_btn;
	char pad_3b0[0x3c4 - 0x3b0];
} Win;

typedef struct {
	char pad_000[0x1e0];
	int value_1e0;
	char pad_1e4[0x2ec - 0x1e4];
} Control;

#else
typedef struct Win {
	int id;
	char pad4[0x14 - 4];
	int style;
	char pad18[0x260 - 0x18];
	int scroll;
	char pad264[0x270 - 0x264];
	unsigned char scroll_max;
	char pad271[3];
	int step;
	char pad278[0x28c - 0x278];
	int tip;
	int tip_on;
	char pad294[0x3b8 - 0x294];
	int down_btn;
	int up_btn;
	char pad3c0[0x3cc - 0x3c0];
} Win;

#endif
typedef struct TexDesc {
	int pad0;
	int w;
	int h;
#if defined(REBREW_GOLD)
	int rest[0xd];
#else
	int rest[0x14];
#endif
} TexDesc;

typedef struct TexSlot {
	int a;
	int b;
	void* tex;
} TexSlot;

typedef struct Spin {
	char pad0[0x18];
	int max;
	int min;
	char pad20[0x28 - 0x20];
	unsigned char flags;
	char pad29[3];
	char text[0x100];
	int value;
} Spin;

typedef struct Glyph {
#if defined(REBREW_GOLD)
	short pad0[3];
#else
	short pad0;
#endif
	unsigned short w;
	short pad4;
	unsigned short h;
} Glyph;

typedef struct Owner {
	char pad0[0x198];
	int captured;
} Owner;

#ifdef REBREW_GOLD
typedef D2_CONTROL_GOLD SliderControl;

#else

typedef D2_CONTROL_TL SliderControl;

#endif
typedef struct Combo {
	char pad0[4];
	int caret_base_x_offset; /* +0x04 */
	int caret_y;             /* +0x08 */
	char pad0c[0x18 - 0x0c];
	int max_len;             /* +0x18 */
	int min_len;             /* +0x1c */
	int pos;                 /* +0x20 */
	int non_text_max_length; /* +0x24 */
	unsigned char flags;     /* +0x28 */
	char pad29[0x2c - 0x29];
	char text[0x100]; /* +0x2c */
	int text_len;     /* +0x12c */
	char pad130[0x134 - 0x130];
	int sel;     /* +0x134 */
	int text_px; /* +0x138 */
	char pad13c[0x15c - 0x13c];
	int scroll; /* +0x15c */
} Combo;

#ifdef REBREW_GOLD
typedef struct ComboList {
	char pad0[0x18];
	int* items;  /* +0x18 */
	short count; /* +0x1c */
} ComboList;

#else
typedef struct ComboList {
	char pad0[0x28];
	int* items; /* +0x28 */
	int count;  /* +0x2c */
} ComboList;

#endif

#ifdef REBREW_GOLD
typedef struct D2_SLIDER_STATE {
	char pad0[0x18];
	int max;
	int min;
	int pos;
	char pad24[0x28 - 0x24];
	unsigned char flags;
	char pad29[0x12c - 0x29];
	int value;
} D2_SLIDER_STATE;

#else
typedef struct Spin_d2_UpdateSelectedControlDrag {
	char pad0[0x18];
	int max;
	int min;
	int pos;
	char pad24[0x28 - 0x24];
	unsigned char flags;
	char pad29[0x12c - 0x29];
	int value;
} Spin_d2_UpdateSelectedControlDrag;

#endif

#ifdef REBREW_GOLD
typedef struct List {
	char pad0[0x18];
	int* ids;
	short count;
} List;

typedef struct Item {
	int pad0;
	int x;
	int y;
	char padc[0xc];
	int f18;
	int f1c;
	char pad20[8];
	unsigned char flags;
	char pad29[3];
	char text[0x100];
	int f12c;
	char pad130[4];
	int slot;
	int font;
} Item;

typedef struct Slot {
	char pad0[0xc];
	Item* item;
	char pad10[0x1c];
	int active;
	List* parent;
	char pad34[0x2b8];
} Slot;

typedef struct Pair {
	int count;
	Item* item;
} Pair;

#else
typedef struct D2_DROPDOWN_ID_LIST {
	char pad0[0x28];
	int* ids;
	int count;
} D2_DROPDOWN_ID_LIST;

typedef struct D2_DROPDOWN_ITEM {
	int pad0;
	int x;
	int y;
	char padc[0xc];
	int x18;
	int x1c;
	char pad20[8];
	unsigned char flags;
	char pad29[3];
	char text[0x100];
	int x12c;
	char pad130[4];
	int slot;
	int font;
} D2_DROPDOWN_ITEM;

typedef struct D2_DROPDOWN_PAIR {
	int count;
	D2_DROPDOWN_ITEM* item;
} D2_DROPDOWN_PAIR;

typedef struct D2_DROPDOWN_SLOT {
	char pad0[0xc];
	D2_DROPDOWN_ITEM* item;
	char pad10[0x2c];
	int active;
	D2_DROPDOWN_ID_LIST* list;
	char pad44[0x2b0];
} D2_DROPDOWN_SLOT;

#endif

#ifdef REBREW_GOLD
typedef struct {
	short a;
	short b;
	short c;
	short d;
	int pad8;
	int used;
} MouseRect;

#else
typedef D2_HUD_RECT_SLOT MouseRect;

#endif

#if defined(REBREW_GOLD)
typedef struct {
	short a;
	short b;
	short c;
	short d;
	int e;
	int used;
} GoldHudRectSlot;

#endif

void d2_SetMouseTooltip(char* text);
extern int d2_ExtraSymbolsResourceId;
extern int d2_MouseCursorResourceId;
void shp_SetClipping(int, int, int, int);
int d2_FindResourceByName(const char* name);
int shp_OpenAnimation(short x, short y, void* img, int flag);
extern int d2_HoverWheelWindow;
void gfx_KillSurface(void* p);
extern int d2_HitWindowResult;
#ifdef REBREW_GOLD
void d2_PositionControl(short x, short y, int id);
int d2_CreateElement(short x, short y, int type);
int d2_MeasureTextWidth(const char* text, int font);
extern int d2_HeadlineGoldBigResourceId;
int gfx_LockSurface(char*);
int d2_DrawSpriteFromSet(int, int, int, char*, unsigned char);
int gfx_UnlockSurface(void*);
int d2_SelectFont(int);
int d2_DrawWordWrappedText(int, int, int, int, char*, char*, int);
extern int tb_AnimationTicks;
int gfx_CreateSurface(int* descriptor, int flags);
int shp_GetShapePointer(int bank, unsigned int index);
extern char* d2_MouseSoundBank;
void d2_NoOp(int);
int d2_UpdateSelectedControl(void);
SOUND_VOICE* sb_PlayByName(char* bank, const char* name, int loop, int pan, int vol, int a, int b);
#else
void d2_PositionControl(int x, int y, int slot);
void d2_SetFieldTextId(int a, int b);
int d2_MeasureTextWidth(void* p, int a);
extern SHP_ANIM_SLOT shp_Animation[0x30];
void d2_DrawSpriteFromSet(int, int, Ctx*, int, int);
void d2_SelectFont(int);
void d2_DrawWordWrappedText(int, int, int, int, Ctx*, char*, int);
extern volatile int tb_AnimationTicks;
void* gfx_CreateSurface(TexDesc* d, int fmt);
Glyph* d2_GetBankEntry(char* font, int c);
extern int d2_MouseSoundBank;
void sb_PlayByName(int handle, char* text, int a, int b, int c, int d, int e);
void d2_WindowScrollChangedNoop(int index);
#endif

int d2_OverlayAnimSlotId = -1;

#if defined(REBREW_GOLD)
int d2_TextCursorOffsetY = -7;
#endif
int d2_MousePressedRectId = -1;
int sv_ActiveSceneDialogId = -1;
int d2_ReservedActiveSceneSlot = -1; /* unreferenced 4-byte slot in all 4 clients */

#ifdef REBREW_GOLD
int d2_GoldHoverAnchorX = -1;
int d2_GoldHoverAnchorY = -1;
int d2_GoldSelectionHoverAnchorY = -1;
#else
int d2_HoverTextEnabled = 1;
int d2_HoverAnchorX = -1;
int d2_HoverAnchorY = -1;
int d2_SelectedControlMouseClip = -1;
#endif
int d2_TextCaretElementId = -1;

#if defined(REBREW_GOLD)
int d2_DraggedSliderId = -1;
#endif
int d2_SliderDragStartValue = 0;
int sv_HoverHighlightEnabled = 0;

#ifdef REBREW_GOLD
void* d2_CursorShapeBank = 0;
#else
char* d2_CursorShapeBank = 0;
#endif
short d2_CursorStateId = 0;
int d2_SuppressOverlay = 0;
/* No code names these 4 bytes of .bss in any client. */
int d2_MouseUnused1 = 0;

int tp_d2_SelectedControl = 0;
/* No code names these 4 bytes of .bss in any client. */
int d2_MouseUnused2 = 0;
int d2_HoverPendingFlag = 0;
int d2_SliderDragStartMouseX = 0;
int d2_SliderDragStartMouseY = 0;
int d2_ActiveButtonLatch = 0;
int d2_ActiveDragState = 0;

#if defined(REBREW_GOLD)
D2_MOUSE_STATE d2_MouseState;
short d2_CursorScreenY;
short d2_CursorScreenX;
#else
#if !defined(REBREW_GOLDDETL)
D2_MOUSEINPUTTABLES d2_MouseInputTables;
#endif
int d2_CursorScreenX;
int d2_CursorScreenY;
D2_MOUSE_TAILREGISTRY d2_mouse_TailRegistry;
#endif

#if !defined(REBREW_GOLD)
DISPLAY_COUNTER d2_DisplayCounters[6];
#endif

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x00476b60 */
/* ADDRESS: GOLDDE 0x00476b70 */
void d2_ResetSelectionAndInput(void)
{
	d2_MouseInputTables.d2_DialogButtonAction = 0xffffffff;
	ctr_ClearMouseButtons();
	io_LastKeyCode = 0;
}

#else
/* ADDRESS: GOLDTL 0x00473660 */
/* ADDRESS: GOLDDETL 0x004663c0 */
void d2_ResetSelectionAndInput(void)
{
	*&d2_MouseInputTables.d2_DialogButtonAction = 0xffffffff;
	ctr_ClearMouseButtons();
	*(char*) &io_LastKeyCode = 0;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00473680 */
void d2_SetMouseCursor(short cursor)
{
	d2_CursorStateId = cursor;
}

#endif
/* SIZE 0xc */
/* ADDRESS: GOLDTL 0x00473690 */
/* ADDRESS: GOLDDETL 0x004663e0 */
/* ADDRESS: GOLDDE 0x00476b90 */
void d2_AddDisplayCounter(int key, int amt)
{
	int i;
	int a;

	if (amt == 0) {
		return;
	}
	for (i = 0, a = (int) d2_DisplayCounters; a < (int) (d2_DisplayCounters + 6); a += 0xc, i++) {
		if (*(int*) a == key) {
			break;
		}
	}
	if (i == 6) {
		for (i = 0, a = (int) d2_DisplayCounters; a < (int) (d2_DisplayCounters + 6); a += 0xc, i++) {
			if (*(int*) a == -1) {
				break;
			}
		}
		if (i == 6) {
			return;
		}
	}
	d2_DisplayCounters[i].key = key;
	d2_DisplayCounters[i].val += amt;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00473700 */
void d2_SubDisplayCounter(int key, int n)
{
	int i;

	for (i = 0; i < 6; i++) {
		if (((struct D2_DISPLAY_COUNTER_SLOT*) d2_DisplayCounters)[i].key == key) {
			break;
		}
	}
	if (i != 6) {
		((struct D2_DISPLAY_COUNTER_SLOT*) d2_DisplayCounters)[i].count -= n;
		if (((struct D2_DISPLAY_COUNTER_SLOT*) d2_DisplayCounters)[i].count == 0) {
			((struct D2_DISPLAY_COUNTER_SLOT*) d2_DisplayCounters)[i].count = 0;
			((struct D2_DISPLAY_COUNTER_SLOT*) d2_DisplayCounters)[i].key = -1;
		}
	}
}

#endif
/* ADDRESS: GOLD 0x00476bf0 */
/* ADDRESS: GOLDTL 0x00473750 */
/* ADDRESS: GOLDDETL 0x00466450 */
/* ADDRESS: GOLDDE 0x00476c00 */
void d2_SetDisplayCounter(int id, int val)
{
	int i;

	for (i = 0; i < 6; i++) {
		if (((Tag*) d2_DisplayCounters)[i].id == id) {
			break;
		}
	}
	if (i == 6) {
		for (i = 0; i < 6; i++) {
			if (((Tag*) d2_DisplayCounters)[i].id == -1) {
				break;
			}
		}
		if (i == 6) {
			return;
		}
	}
	((Tag*) d2_DisplayCounters)[i].id = id;
	((Tag*) d2_DisplayCounters)[i].val = val;
	if (!val) {
		((Tag*) d2_DisplayCounters)[i].val = 0;
		((Tag*) d2_DisplayCounters)[i].id = -1;
	}
}

/* ADDRESS: GOLDDETL 0x004664c0 */
/* ADDRESS: GOLDDE 0x00476c70 */
void ResetDisplayCounters(void)
{
	int i;
	for (i = 0; i < 6; i++) {
		d2_DisplayCounters[i].val = 0;
		d2_DisplayCounters[i].key = -1;
	}
}

/* ADDRESS: GOLDDETL 0x004664e0 */
/* ADDRESS: GOLDDE 0x00476c90 */
int CountDisplayCounters(void)
{
	int i;
	int n;
	n = 0;
	for (i = 0; i < 6; i++) {
		if (d2_DisplayCounters[i].key != -1) {
			n++;
		}
	}
	return n;
}

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x00476ca0 */
/* ADDRESS: GOLDDE 0x00476cb0 */
void d2_DrawSpriteGridSlot(char* obj, int x, int y)
{
	int had_surface;
	int old_x;
	int old_y;
	int old_width;
	int old_height;
	int old_font;
	int index;
	int px;
	int py;
	int font;
	char* resource;
	int* entry;
	char* cur;
	char label[64];

	if (d2_SuppressOverlay != 0) {
		return;
	}
	had_surface = *(int*) (obj + 0x34);
	if (had_surface == 0 && gfx_LockSurface(obj) == 0) {
		return;
	}
	old_x = d2_ClipLeft;
	old_y = d2_ClipTop;
	old_width = d2_ClipRight;
	old_height = d2_ClipBottom;
	shp_SetClipping(0, 0, *(int*) (obj + 4), *(int*) (obj + 8));
	if (d2_OverlayAnimSlotId == -1) {
		d2_DrawSpriteFromSet(x, y, (int) obj, d2_CursorShapeBank, (unsigned char) d2_CursorStateId);
	}
	else {
		shp_Animation[d2_OverlayAnimSlotId].x = x;
		shp_Animation[d2_OverlayAnimSlotId].y = y;
		shp_UpdateAnimation(d2_OverlayAnimSlotId, (int) obj);
	}
	old_font = d2_CurrentFont;
	d2_SelectFont(d2_DefaultFontId + 1);
	index = 0;
	cur = (char*) d2_DisplayCounters;
	for (;;) {
		entry = (int*) cur;
		if (*entry != -1) {
			px = x + *(short*) (d2_FileObjTable + d2_MouseCursorResourceId * 84 + 80) + index % 3 * 26;
			py = (d2_LineMetricSpan + 26) * (index / 3) + y;
			resource = (char*) d2_GetResourceData(*entry);
			if (shp_ShowShapeScaled(px, py, obj, resource, d2_ResourceOffset, -2, 0)) {
				font = entry[1];
				if (*entry >= 0xdf && *entry < 0x3bb) {
					if (font != -1) {
						sprintf(label, "%i", font);
					}
					else {
						char* src;
						char* s;
						char c;
						src = txt_TextTable.txt_TextEntries[215];
						s = src;
						do {
							c = *s;
							s[label - src] = c;
							s++;
						} while (c != '\0');
					}
				}
				else {
					sprintf(label, "%i", font);
				}
				d2_DrawWordWrappedText(px - 8, py + 24, 40, d2_LineMetricSpan, obj, label, 8);
			}
			index++;
		}
		cur += 12;
		if ((int) cur >= ((int) &d2_DisplayCounters + 0x48)) {
			break;
		}
	}
	d2_AddDirtyRect(x, y, 128, 128);
	d2_SelectFont(old_font);
	shp_SetClipping(old_x, old_y, old_width, old_height);
	if (had_surface == 0) {
		gfx_UnlockSurface(obj);
	}
}

#else
/* ADDRESS: GOLDTL 0x00473800 */
/* ADDRESS: GOLDDETL 0x00466500 */
void d2_DrawCursorAndCounters(Ctx* c, int x, int y)
{
	Item* p;
	int old;
	int y1;
	int x1;
	int y0;
	int x0;
	char buf[0x40];
	int k;
	int i;
	int px;
	int py;
	int h;
	int id;
	int v;

	if (d2_SuppressOverlay != 0) {
		return;
	}
	x0 = d2_ClipLeft;
	y0 = d2_ClipTop;
	x1 = d2_ClipRight;
	y1 = d2_ClipBottom;
	shp_SetClipping(0, 0, c->w, c->h);
	if (d2_OverlayAnimSlotId == -1) {
		d2_DrawSpriteFromSet(x, y, c, (*(int*) &d2_CursorShapeBank), (*(int*) &d2_CursorStateId) & 0xffff);
	}
	else {
		((Slot*) shp_Animation)[d2_OverlayAnimSlotId].x = x;
		((Slot*) shp_Animation)[d2_OverlayAnimSlotId].y = y;
		d2_DrawAnimationSlot(d2_OverlayAnimSlotId, (int) c);
	}
	old = d2_CurrentFont;
	d2_SelectFont(d2_DefaultFontId + 1);
	k = 0;
	for (i = 0; i < 6; i++) {
		p = &((Item*) d2_DisplayCounters)[i];
		if (p->id != -1) {
			px = x + ((Cls*) d2_FileObjTable)[d2_MouseCursorResourceId].x50 + k % 3 * 0x1a;
			py = (d2_LineMetricSpan + 0x1a) * (k / 3) + y;
			h = (int) d2_GetResourceData(p->id);
			if (d2_DrawScaledSpriteQuad(px, py, (int) c, (void*) h, d2_ResourceOffset, 0.5f, 0)) {
				v = p->value;
				id = p->id;
				if (id >= 0xdf && id < 0x3bb) {
					if (v != -1) {
						sprintf(buf, "%i", v);
					}
					else {
						strcpy(buf, txt_TextTable.txt_TextEntries[215]);
					}
				}
				else {
					sprintf(buf, "%i", v);
				}
				d2_DrawWordWrappedText(px - 8, py + 0x18, 0x28, d2_LineMetricSpan, c, buf, 8);
			}
			k++;
		}
	}
	d2_SelectFont(old);
	shp_SetClipping(x0, y0, x1, y1);
}

#endif
/* ADDRESS: GOLDTL 0x00473a10 */
/* ADDRESS: GOLDDETL 0x00466710 */
/* ADDRESS: GOLDDE 0x00476f00 */
int d2_DrawMouseCursor(int x, int y)
{
	int px;
	int py;
	int a;
	int b;

	a = 6;
	b = 6;
#ifdef REBREW_GOLD
	px = d2_CursorScreenX + x;
	py = d2_CursorScreenY + y;
	if (!((char*) d2_CursorShapeBank)) {
		d2_CursorShapeBank = (char*) ((int (*)(int)) d2_GetResourceData)(d2_FindResourceByName("_MOUSE_CURSOR"));
	}
#else
	px = d2_CursorScreenX + x;
	py = d2_CursorScreenY + y;
	if (!d2_CursorShapeBank) {
		d2_CursorShapeBank = ((char* (*)(int) ) d2_GetResourceData)(d2_FindResourceByName("_MOUSE_CURSOR"));
	}
#endif
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10))) {
		px--;
		py++;
		a = 7;
		b = 5;
	}
#ifdef REBREW_GOLD
	((void (*)(int, int, int, int, int)) d2_DrawSpriteGridSlot)(d2_ScreenSurface, px, py, a, b);
#else
	((void (*)(int, int, int, int, int)) d2_DrawCursorAndCounters)(d2_ScreenSurface, px, py, a, b);
#endif
	return 1;
}

/* ADDRESS: GOLDTL 0x00473a90 */
/* ADDRESS: GOLDDETL 0x00466790 */
/* ADDRESS: GOLDDE 0x00476f80 */
void d2_SetOverlayAnimation(int unused_arg, int resource_id)
{
	if (resource_id) {
		if (d2_OverlayAnimSlotId != -1) {
			shp_CloseAnimation(d2_OverlayAnimSlotId);
			d2_OverlayAnimSlotId = -1;
		}
		d2_OverlayAnimSlotId =
			shp_OpenAnimation(d2_CursorScreenX, d2_CursorScreenY, d2_GetResourceData(resource_id), 0);
	}
	else {
		if (d2_OverlayAnimSlotId != -1) {
			shp_CloseAnimation(d2_OverlayAnimSlotId);
			d2_OverlayAnimSlotId = -1;
		}
		d2_CursorStateId = 0;
	}
}

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x00476ff0 */
/* ADDRESS: GOLDDE 0x00477000 */
void io_WindowHandler(void)
{
	register int ay;
	int sel;
	Win* w;
	int d;
	int i;

	sel = -1;
	if (d2_mouse_TailRegistry.d2_HoveredControlId != d2_mouse_TailRegistry.d2_HoverPreviousControlId ||
		d2_CursorScreenX < d2_GoldHoverAnchorX - 5 || d2_CursorScreenY < (ay = d2_GoldHoverAnchorY) - 5 ||
		d2_CursorScreenX > d2_GoldHoverAnchorX + 5 || d2_CursorScreenY > ay + 5 ||
		(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) != 0) {
		d2_mouse_TailRegistry.d2_HoverLatchedFlag = -1;
		d2_MouseInputTables.d2_HoverStartTime = tb_AnimationTicks;
		d2_HoverPendingFlag = 0;
		d2_GoldHoverAnchorX = d2_CursorScreenX;
		d2_GoldHoverAnchorY = d2_CursorScreenY;
	}
	if (d2_mouse_TailRegistry.d2_HoverLatchedFlag == -1) {
		if (d2_mouse_TailRegistry.d2_HoveredControlId == -1 ||
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x28)) == 0) {
			goto done;
		}
		d2_mouse_TailRegistry.d2_HoverLatchedFlag = d2_mouse_TailRegistry.d2_HoveredControlId;
		d2_GoldHoverAnchorX = d2_CursorScreenX;
		d2_GoldHoverAnchorY = d2_CursorScreenY;
		d2_HoverPendingFlag = 1;
	}
	else if (d2_HoverPendingFlag == 0) {
		goto done;
	}
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x28)) == 0) {
		d2_mouse_TailRegistry.d2_HoverLatchedFlag = -1;
		d2_MouseInputTables.d2_HoverStartTime = tb_AnimationTicks;
		d2_GoldHoverAnchorX = d2_CursorScreenX;
		d2_GoldHoverAnchorY = d2_CursorScreenY;
		d2_HoverPendingFlag = 0;
		io_ClearInputButtonFlags(0x10);
	}
done:
	d2_mouse_TailRegistry.d2_HoverPreviousControlId = d2_mouse_TailRegistry.d2_HoveredControlId;
	d2_MouseInputTables.d2_HoverPreviousX = d2_CursorScreenX;
	d2_MouseInputTables.d2_HoverPreviousY = d2_CursorScreenY;
	if (d2_CurrentFont != -1) {
		sel = d2_CurrentFont;
	}
	for (i = 0; i < 0x60; i++) {
		if ((((Win*) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows))[i].window_flags & 0x200) != 0 &&
			((Win*) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows))[i].active == 1 &&
			((Win*) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows))[i].font != 0) {
			d2_SelectFont(((Win*) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows))[i].font);
		}
	}
	if (d2_mouse_TailRegistry.d2_HoveredWindow != -1 &&
		(w = &((Win*) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows))[d2_mouse_TailRegistry.d2_HoveredWindow]) != 0 &&
		(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) != 0 && w->up_btn != -1 && w->down_btn != -1 &&
		tp_d2_SelectedControl == 0) {
		if (d2_CurrentElementId == w->up_btn) {
			w = &(
				(Win*) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)
			)[((Control*) d2_GuiElementTable)[w->up_btn].value_1e0];
			if (w->scroll == w->scroll_limit || w->scroll == 0) {
				d = w->step;
				d2_ScrollWindow(0, d, w->id);
			}
		}
		else if (d2_CurrentElementId == w->down_btn) {
			w = &(
				(Win*) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)
			)[((Control*) d2_GuiElementTable)[w->down_btn].value_1e0];
			if (w->scroll == w->scroll_limit || w->scroll == 0) {
				d = -w->step;
				d2_ScrollWindow(0, d, w->id);
			}
		}
	}
	if (d2_HoverWheelWindow != -1 &&
		(w = &((Win*) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows))[d2_HoverWheelWindow]) != 0 &&
		(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x44)) -
				(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x40)) !=
			0 &&
		(d = w->step) != 0 && tp_d2_SelectedControl == 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x44)) != 0) {
			d2_ScrollWindow(0, -d, w->id);
		}
		else if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x40)) != 0) {
			d2_ScrollWindow(0, d, w->id);
		}
	}
	if (sel != -1) {
		d2_SelectFont(sel);
	}
}

#else
/* ADDRESS: GOLDDETL 0x00466810 */
void io_WindowHandler(void)
{
	int sel;
	int btn;
	Win* w;
	int d;
	int i;

	btn = (*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x28));
	sel = -1;
	if (d2_mouse_TailRegistry.d2_HoveredControlId != d2_mouse_TailRegistry.d2_HoverPreviousControlId ||
		d2_CursorScreenX < d2_HoverAnchorX - 5 || d2_CursorScreenY < d2_HoverAnchorY - 5 ||
		d2_CursorScreenX > d2_HoverAnchorX + 5 || d2_CursorScreenY > d2_HoverAnchorY + 5 ||
		(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) != 0) {
		d2_mouse_TailRegistry.d2_HoverLatchedFlag = -1;
		d2_MouseInputTables.d2_HoverStartTime = (*(int*) &tb_AnimationTicks);
		d2_HoverAnchorX = d2_CursorScreenX;
		d2_HoverAnchorY = d2_CursorScreenY;
		d2_HoverPendingFlag = 0;
	}
	if (d2_mouse_TailRegistry.d2_HoverLatchedFlag == -1) {
		if (d2_mouse_TailRegistry.d2_HoveredControlId == -1 || btn == 0) {
			goto done;
		}
		d2_mouse_TailRegistry.d2_HoverLatchedFlag = d2_mouse_TailRegistry.d2_HoveredControlId;
		d2_HoverAnchorX = d2_CursorScreenX;
		d2_HoverAnchorY = d2_CursorScreenY;
		d2_HoverPendingFlag = 1;
	}
	else if (d2_HoverPendingFlag == 0) {
		goto done;
	}
	if (btn == 0) {
		d2_mouse_TailRegistry.d2_HoverLatchedFlag = -1;
		d2_MouseInputTables.d2_HoverStartTime = (*(int*) &tb_AnimationTicks);
		d2_HoverAnchorX = d2_CursorScreenX;
		d2_HoverAnchorY = d2_CursorScreenY;
		d2_HoverPendingFlag = 0;
		io_ClearInputButtonFlags(0x10);
	}
done:
	d2_MouseInputTables.d2_HoverPreviousX = d2_CursorScreenX;
	d2_mouse_TailRegistry.d2_HoverPreviousControlId = d2_mouse_TailRegistry.d2_HoveredControlId;
	d2_MouseInputTables.d2_HoverPreviousY = d2_CursorScreenY;
	if (d2_CurrentFont != -1) {
		sel = d2_CurrentFont;
	}
	for (i = 0; i < 0x60; i++) {
		if ((((&(((Win*) ((D2_WINDOW_ENTRY_VIEW*) d2_FramePool.d2_Windows))[i]))->style) & 0x200) != 0 &&
			((&(((Win*) ((D2_WINDOW_ENTRY_VIEW*) d2_FramePool.d2_Windows))[i]))->tip_on) == 1 &&
			((&(((Win*) ((D2_WINDOW_ENTRY_VIEW*) d2_FramePool.d2_Windows))[i]))->tip) != 0) {
			((char* (*)(int) ) d2_SelectFont)(
				((&(((Win*) ((D2_WINDOW_ENTRY_VIEW*) d2_FramePool.d2_Windows))[i]))->tip)
			);
		}
	}
	if (d2_mouse_TailRegistry.d2_HoveredWindow != -1 &&
		(w = &(((Win*) ((D2_WINDOW_ENTRY_VIEW*) d2_FramePool.d2_Windows))[d2_mouse_TailRegistry.d2_HoveredWindow])) !=
			0 &&
		(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) != 0 && ((w)->up_btn) != -1 &&
		((w)->down_btn) != -1 && tp_d2_SelectedControl == 0) {
		if (d2_CurrentElementId == ((w)->up_btn)) {
			w = &((
				(Win*) ((D2_WINDOW_ENTRY_VIEW*) d2_FramePool.d2_Windows)
			)[(*(int*) &((D2_CONTROL_TL*) d2_GuiElementTable)[((w)->up_btn)].value_1f0)]);
			if (((w)->scroll) == ((w)->scroll_max) || ((w)->scroll) == 0) {
				d = w->step;
				d2_ScrollWindow(0, d, ((w)->id));
			}
		}
		else if (d2_CurrentElementId == ((w)->down_btn)) {
			w = &((
				(Win*) ((D2_WINDOW_ENTRY_VIEW*) d2_FramePool.d2_Windows)
			)[(*(int*) &((D2_CONTROL_TL*) d2_GuiElementTable)[((w)->down_btn)].value_1f0)]);
			if (((w)->scroll) == ((w)->scroll_max) || ((w)->scroll) == 0) {
				d = -w->step;
				d2_ScrollWindow(0, d, ((w)->id));
			}
		}
	}
	if (d2_HoverWheelWindow != -1 &&
		(w = &(((Win*) ((D2_WINDOW_ENTRY_VIEW*) d2_FramePool.d2_Windows))[d2_HoverWheelWindow])) != 0 &&
		(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x44)) -
				(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x40)) !=
			0 &&
		(d = w->step) != 0 && tp_d2_SelectedControl == 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x44)) != 0) {
			d2_ScrollWindow(0, -d, ((w)->id));
		}
		else if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x40)) != 0) {
			d2_ScrollWindow(0, d, ((w)->id));
		}
	}
	if (sel != -1) {
		((char* (*)(int) ) d2_SelectFont)(sel);
	}
}

#endif
/* ADDRESS: GOLDTL 0x00473df0 */
/* ADDRESS: GOLDDETL 0x00466af0 */
/* ADDRESS: GOLDDE 0x00477320 */
void io_Open(void)
{
	TexDesc d;
	int i;

	(*(void**) &d2_CursorShapeBank) = 0;
#ifdef REBREW_GOLD
	(*(short*) &d2_CursorStateId) = 0;
	d2_TextCursorOffsetY = (d2_HeadlineGoldBigResourceId == d2_ExtraSymbolsResourceId) ? -7 : 0;
#else
	d2_CursorStateId = 0;
#endif
	memset(&d, 0, sizeof(d));
	d.w = 0x40;
	d.h = 0x40;
#ifdef REBREW_GOLD
	d2_mouse_TailRegistry.d2_OverlayCursorSurface = (void*) gfx_CreateSurface((int*) &d, 1);
#else
	d2_mouse_TailRegistry.d2_OverlayCursorSurface = gfx_CreateSurface(&d, 1);
#endif
	for (i = 0; i < 3; i++) {
		memset(&d, 0, sizeof(d));
		((TexSlot*) d2_mouse_TailRegistry.d2_OverlayTexSlots)[i].a = -1;
		((TexSlot*) d2_mouse_TailRegistry.d2_OverlayTexSlots)[i].b = -1;
		d.w = 0x80;
		d.h = 0x80;
#ifdef REBREW_GOLD
		((TexSlot*) d2_mouse_TailRegistry.d2_OverlayTexSlots)[i].tex = (void*) gfx_CreateSurface((int*) &d, 3);
#else
		((TexSlot*) d2_mouse_TailRegistry.d2_OverlayTexSlots)[i].tex = gfx_CreateSurface(&d, 3);
#endif
	}
	memset(&d, 0, sizeof(d));
	(*(TexSlot*) (&d2_mouse_TailRegistry.d2_OverlayLargeTexSlot)).a = -1;
	(*(TexSlot*) (&d2_mouse_TailRegistry.d2_OverlayLargeTexSlot)).b = -1;
	d.w = 0x100;
	d.h = 0x100;
#ifdef REBREW_GOLD
	(*(TexSlot*) (&d2_mouse_TailRegistry.d2_OverlayLargeTexSlot)).tex = (void*) gfx_CreateSurface((int*) &d, 3);
#else
	(*(TexSlot*) (&d2_mouse_TailRegistry.d2_OverlayLargeTexSlot)).tex = gfx_CreateSurface(&d, 3);
#endif
	for (i = 0; i < 6; i++) {
		((Tag*) d2_DisplayCounters)[i].id = -1;
		((Tag*) d2_DisplayCounters)[i].val = 0;
	}
}

/* ADDRESS: GOLD 0x00477410 */
/* ADDRESS: GOLDTL 0x00473ed0 */
/* ADDRESS: GOLDDETL 0x00466bd0 */
/* ADDRESS: GOLDDE 0x00477420 */
void io_Close(void)
{
	int i;

	if (d2_mouse_TailRegistry.d2_OverlayCursorSurface) {
		gfx_KillSurface(d2_mouse_TailRegistry.d2_OverlayCursorSurface);
		d2_mouse_TailRegistry.d2_OverlayCursorSurface = 0;
	}
	for (i = 0; i < 3; i++) {
		if (((TexSlot*) d2_mouse_TailRegistry.d2_OverlayTexSlots)[i].tex) {
			gfx_KillSurface(((TexSlot*) d2_mouse_TailRegistry.d2_OverlayTexSlots)[i].tex);
			((TexSlot*) d2_mouse_TailRegistry.d2_OverlayTexSlots)[i].tex = 0;
			((TexSlot*) d2_mouse_TailRegistry.d2_OverlayTexSlots)[i].a = -1;
			((TexSlot*) d2_mouse_TailRegistry.d2_OverlayTexSlots)[i].b = -1;
		}
	}
	gfx_KillSurface((*(TexSlot*) (&d2_mouse_TailRegistry.d2_OverlayLargeTexSlot)).tex);
	(*(TexSlot*) (&d2_mouse_TailRegistry.d2_OverlayLargeTexSlot)).a = -1;
	(*(TexSlot*) (&d2_mouse_TailRegistry.d2_OverlayLargeTexSlot)).b = -1;
	(*(TexSlot*) (&d2_mouse_TailRegistry.d2_OverlayLargeTexSlot)).tex = 0;
}

/* ADDRESS: GOLDTL 0x00473f50 */
/* ADDRESS: GOLDDETL 0x00466c50 */
/* ADDRESS: GOLDDE 0x004774a0 */
void io_GetDigitInputValue(Spin* p, int start_value, int start_mouse_y, int current_mouse_y)
{
	int step;

	step = d2_GetValueStep((char*) p);
	p->value = start_value - step * ((current_mouse_y - start_mouse_y) / 4);
	if (p->value > p->max) {
		p->value = p->max;
	}
	else if (p->value < p->min) {
		if ((p->flags & 0x40) && p->value == -1 && p->min == 0 && p->max == 0) {
			p->value = p->value;
		}
		else {
			p->value = p->min;
		}
	}
	itoa(p->value, p->text, 10);
}

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x00477520 */
/* ADDRESS: GOLDDE 0x00477530 */
void d2_ResetSelectedControl(void)
{
	int control_index;

	if (((void*) tp_d2_SelectedControl) != 0) {
		control_index = *(int*) ((char*) ((void*) tp_d2_SelectedControl) + 0x134);
		*(int*) (((char*) d2_GuiElementTable) + control_index * 187 * 4 + 0x2c) = 0;
		(*(void**) &tp_d2_SelectedControl) = 0;
		if (d2_GoldSelectionHoverAnchorY != -1) {
			d2_GoldSelectionHoverAnchorY = -1;
			io_MouseBottomBound = d2_MouseInputTables.d2_SavedMouseBottomBound;
			io_MouseTopBound = d2_MouseInputTables.d2_SavedMouseTopBound;
		}
	}
}

#else
/* ADDRESS: GOLDTL 0x00473fe0 */
/* ADDRESS: GOLDDETL 0x00466ce0 */
void d2_ClearSelectedControl(void)
{
	if ((*(char**) &tp_d2_SelectedControl) != 0) {
		((D2_CONTROL_TL*) d2_GuiElementTable)[*(int*) ((*(char**) &tp_d2_SelectedControl) + 0x134)].highlighted = 0;
		(*(char**) &tp_d2_SelectedControl) = 0;
		if (d2_SelectedControlMouseClip != -1) {
			d2_SelectedControlMouseClip = -1;
			io_MouseBottomBound = d2_MouseInputTables.d2_SavedMouseBottomBound;
			io_MouseTopBound = d2_MouseInputTables.d2_SavedMouseTopBound;
		}
	}
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00477580 */
/* ADDRESS: GOLDDE 0x00477590 */
void d2_HandleTextInput(void)
{
	int saved;

	saved = io_CursorYGold;
	if (io_LastKeyCode == 0) {
		return;
	}
	switch ((unsigned char) io_LastKeyCode) {
	case 14: {
		int len;

		len = strlen((*(Combo**) &tp_d2_SelectedControl)->text);
		if (len > 0) {
			((char*) (*(Combo**) &tp_d2_SelectedControl))[len + 0x2b] = 0;
		}
		io_LastKeyCode = 0;
		goto common_tail;
	}
	case 28:
		((D2_CONTROL_GOLD*) d2_GuiElementTable)[(*(Combo**) &tp_d2_SelectedControl)->sel].highlighted = 0;
		(*(Combo**) &tp_d2_SelectedControl) = 0;
		d2_ActiveButtonLatch = 0;
		if (d2_TextCaretElementId != -1) {
			d2_DestroyElement(d2_TextCaretElementId);
			d2_TextCaretElementId = -1;
		}
		/* fall through */
	case 1:
	case 59:
	case 60:
	case 61:
	case 62:
	case 63:
	case 64:
	case 65:
	case 66:
	case 67:
	case 68:
	case 87:
	case 88:
	common_tail:
		if ((*(Combo**) &tp_d2_SelectedControl) == 0) {
			return;
		}
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & 2) {
			(*(Combo**) &tp_d2_SelectedControl)->text_len = atoi((*(Combo**) &tp_d2_SelectedControl)->text);
		}
		d2_mouse_TailRegistry.d2_EditCursorPosX = d2_MeasureTextWidth(
													  (*(Combo**) &tp_d2_SelectedControl)->text,
													  (*(Combo**) &tp_d2_SelectedControl)->text_px
												  ) +
												  (*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset;
		if (d2_TextCaretElementId != -1) {
			d2_PositionControl(
				d2_mouse_TailRegistry.d2_EditCursorPosX,
				d2_mouse_TailRegistry.d2_EditCursorPosY - 7,
				d2_TextCaretElementId
			);
		}
		return;
	case 15: {
		ComboList* list;
		int i;

		list = (ComboList*) *(int*) (&((D2_CONTROL_GOLD*) d2_GuiElementTable)[(*(Combo**) &tp_d2_SelectedControl)->sel]
										  .parent);
		if (((char*) control_QueueBuffers.ctr_KeyDown + 0x36)[0] == 0 &&
			((char*) control_QueueBuffers.ctr_KeyDown + 0x2a)[0] == 0) {
			if (d2_MouseInputTables.d2_ComboCycleIndex >= list->count - 1) {
				d2_MouseInputTables.d2_ComboCycleIndex = -1;
			}
			for (i = d2_MouseInputTables.d2_ComboCycleIndex + 1; i < list->count; i++) {
				if (((D2_CONTROL_GOLD*) d2_GuiElementTable)[list->items[i]].kind == 0x41 &&
					((D2_CONTROL_GOLD*) d2_GuiElementTable)[list->items[i]].invisible == 0) {
					d2_MouseInputTables.d2_ComboCycleIndex = i;
					((D2_CONTROL_GOLD*) d2_GuiElementTable)[(*(Combo**) &tp_d2_SelectedControl)->sel].highlighted = 0;
					(*(Combo**) &tp_d2_SelectedControl) =
						(Combo*) *(int*) (&((D2_CONTROL_GOLD*) d2_GuiElementTable)[list->items[i]].data);
					((D2_CONTROL_GOLD*) d2_GuiElementTable)[(*(Combo**) &tp_d2_SelectedControl)->sel].highlighted = 1;
					d2_MouseInputTables.d2_ActiveSliderOffsetY = io_MouseBottomBound - saved;
					d2_mouse_TailRegistry.d2_ActiveControlMaxLen = (*(Combo**) &tp_d2_SelectedControl)->text_len;
					d2_mouse_TailRegistry.d2_ActiveControlIdleState = 0;
					break;
				}
			}
		}
		else {
			if (d2_MouseInputTables.d2_ComboCycleIndex == 0) {
				d2_MouseInputTables.d2_ComboCycleIndex = list->count;
			}
			for (i = d2_MouseInputTables.d2_ComboCycleIndex - 1; i >= 0; i--) {
				if (((D2_CONTROL_GOLD*) d2_GuiElementTable)[list->items[i]].kind == 0x41 &&
					((D2_CONTROL_GOLD*) d2_GuiElementTable)[list->items[i]].invisible == 0) {
					d2_MouseInputTables.d2_ComboCycleIndex = i;
					((D2_CONTROL_GOLD*) d2_GuiElementTable)[(*(Combo**) &tp_d2_SelectedControl)->sel].highlighted = 0;
					(*(Combo**) &tp_d2_SelectedControl) =
						(Combo*) *(int*) (&((D2_CONTROL_GOLD*) d2_GuiElementTable)[list->items[i]].data);
					((D2_CONTROL_GOLD*) d2_GuiElementTable)[(*(Combo**) &tp_d2_SelectedControl)->sel].highlighted = 1;
					d2_MouseInputTables.d2_ActiveSliderOffsetY = io_MouseBottomBound - saved;
					d2_mouse_TailRegistry.d2_ActiveControlMaxLen = (*(Combo**) &tp_d2_SelectedControl)->text_len;
					d2_mouse_TailRegistry.d2_ActiveControlIdleState = 0;
					break;
				}
			}
		}
		if (d2_TextCaretElementId != -1) {
			d2_DestroyElement(d2_TextCaretElementId);
			d2_TextCaretElementId = -1;
		}
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & 1) {
			d2_mouse_TailRegistry.d2_EditCursorPosX = d2_MeasureTextWidth(
														  (*(Combo**) &tp_d2_SelectedControl)->text,
														  (*(Combo**) &tp_d2_SelectedControl)->text_px
													  ) +
													  (*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset;
			d2_mouse_TailRegistry.d2_EditCursorPosY = (*(Combo**) &tp_d2_SelectedControl)->caret_y;
			if (d2_TextCaretElementId == -1) {
				d2_TextCaretElementId = d2_CreateElement(
					d2_mouse_TailRegistry.d2_EditCursorPosX,
					d2_mouse_TailRegistry.d2_EditCursorPosY - 7,
					d2_ExtraSymbolsResourceId + 8
				);
			}
			else {
				d2_PositionControl(
					d2_mouse_TailRegistry.d2_EditCursorPosX,
					d2_mouse_TailRegistry.d2_EditCursorPosY - 7,
					d2_TextCaretElementId
				);
			}
		}
		io_LastKeyCode = 0;
	}
		goto common_tail;
	default: {
		int len;
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & 2) {
			if ((unsigned char) io_LastKeyCode >= 2 && (unsigned char) io_LastKeyCode <= 0xb &&
				((char*) control_QueueBuffers.ctr_KeyDown + 0x36)[0] == 0 &&
				((char*) control_QueueBuffers.ctr_KeyDown + 0x2a)[0] == 0) {
				itoa((*(Combo**) &tp_d2_SelectedControl)->text_len, (*(Combo**) &tp_d2_SelectedControl)->text, 10);
			}
			else {
				goto common_tail;
			}
		}
		len = strlen((*(Combo**) &tp_d2_SelectedControl)->text);
		if (len < (((*(Combo**) &tp_d2_SelectedControl)->flags & 1)
					   ? (*(Combo**) &tp_d2_SelectedControl)->max_len
					   : (unsigned char) (*(Combo**) &tp_d2_SelectedControl)->non_text_max_length)) {
			if ((*(Combo**) &tp_d2_SelectedControl)->scroll == 0 ||
				d2_mouse_TailRegistry.d2_EditCursorPosX <= (*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset +
															   (*(Combo**) &tp_d2_SelectedControl)->scroll) {
				if (((char*) control_QueueBuffers.ctr_KeyDown + 0x36)[0] == 0 &&
					((char*) control_QueueBuffers.ctr_KeyDown + 0x2a)[0] == 0) {
					(*(Combo**) &tp_d2_SelectedControl)->text[len] = ctr_GetASCII(0, 0, 0, io_LastKeyCode);
				}
				else {
					(*(Combo**) &tp_d2_SelectedControl)->text[len] = ctr_GetASCII(1, 0, 0, io_LastKeyCode);
				}
				(*(Combo**) &tp_d2_SelectedControl)->text[len + 1] = 0;
			}
		}
		io_LastKeyCode = 0;
	}
		goto common_tail;
	}
}

/* ADDRESS: GOLD 0x00477a60 */
/* ADDRESS: GOLDDE 0x00477a70 */
void d2_HandleSliderDrag(void)
{
	int step;
	D2_SLIDER_STATE* spin;

	if (((D2_SLIDER_STATE*) tp_d2_SelectedControl) == 0 || !(((D2_SLIDER_STATE*) tp_d2_SelectedControl)->flags & 2)) {
		return;
	}
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x1c)) != 0 &&
		((D2_SLIDER_STATE*) tp_d2_SelectedControl)->value < ((D2_SLIDER_STATE*) tp_d2_SelectedControl)->max) {
		((D2_SLIDER_STATE*) tp_d2_SelectedControl)->value = ((D2_SLIDER_STATE*) tp_d2_SelectedControl)->max;
	}
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) == 0 ||
		((D2_SLIDER_STATE*) tp_d2_SelectedControl)->value == -1) {
		return;
	}
	if (d2_ActiveDragState == 0) {
		step = d2_GetValueStep((char*) ((D2_SLIDER_STATE*) tp_d2_SelectedControl));
		d2_ActiveDragState = 1;
		d2_MouseInputTables.d2_SavedMouseBottomBound = io_MouseBottomBound;
		d2_MouseInputTables.d2_SavedMouseTopBound = io_MouseTopBound;
		spin = ((D2_SLIDER_STATE*) tp_d2_SelectedControl);
		d2_SliderDragStartValue = spin->value;
		d2_SliderDragStartMouseX = io_CursorXGold;
		d2_SliderDragStartMouseY = io_CursorYGold;
		if (spin->flags & 0x80) {
			io_MouseBottomBound = (d2_SliderDragStartValue - spin->min) * 4 / step + d2_SliderDragStartMouseY;
			io_MouseTopBound = (d2_SliderDragStartValue - spin->max) * 4 / step + d2_SliderDragStartMouseY;
		}
		spin->pos = (d2_SliderDragStartValue - spin->min) * 4 / step + d2_SliderDragStartMouseY;
	}
	io_GetDigitInputValue(
		(Spin*) ((D2_SLIDER_STATE*) tp_d2_SelectedControl),
		d2_SliderDragStartValue,
		d2_SliderDragStartMouseY,
		io_CursorYGold
	);
}

#endif

/* ADDRESS: GOLD 0x00477b90 */
/* ADDRESS: GOLDDETL 0x00466d40 */
/* ADDRESS: GOLDDE 0x00477ba0 */
void d2_HandleSliderInput(void)
{
	int flags;
	Glyph* g;
	int my;
	int range;
	int page;
	int min;
	int limit;
	int pos;
	D2_GUI_CONTROL* s;
	char* font;
	Glyph* bar;
	int mx;
	int max;
#if defined(REBREW_GOLD)
	int held;

	held = (*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10));
	if (held && d2_DraggedSliderId != -1) {
		d2_CurrentElementId = d2_DraggedSliderId;
	}
	else {
		d2_DraggedSliderId = -1;
	}
#endif
	if (d2_CurrentElementId == -1) {
		return;
	}
	s = &(((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId]);
	if (s->kind != 0x45 || (((s)->payload.fields.value_098) & 0x40) != 0) {
		return;
	}
	if (((Owner*) (s)->owner_form) != 0 && ((Owner*) (s)->owner_form)->captured != 0) {
		mx = d2_CaptureOfs.d2_SliderCaptureX;
		my = d2_CaptureOfs.d2_SliderCaptureY;
	}
	else {
#ifdef REBREW_GOLD
		mx = io_CursorXGold;
		my = io_CursorYGold;
#else
		mx = io_MouseTable.io_ActiveCursorX;
		my = (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2));
#endif
	}
#if defined(REBREW_GOLD)
	if (held != 0) {
#else
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) != 0) {
#endif
		font = (*(char**) &s->data);
#ifdef REBREW_GOLD
		g = (Glyph*) shp_GetShapePointer((int) font, 0);
		shp_GetShapePointer((int) font, 1);
		shp_GetShapePointer((int) font, 3);
		bar = (Glyph*) shp_GetShapePointer((int) font, 6);
#else
		g = d2_GetBankEntry(font, 0);
		d2_GetBankEntry(font, 1);
		d2_GetBankEntry(font, 3);
		bar = d2_GetBankEntry(font, 6);
#endif
		s = &(((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId]);
		flags = ((s)->payload.fields.value_098);
		max = ((s)->payload.fields.value_094);
		min = ((s)->payload.fields.value_090);
		page = ((s)->payload.fields.value_09c);
		limit = ((s)->payload.fields.value_0a0);
		range = max - min;
#ifdef REBREW_GOLD
		d2_DraggedSliderId = d2_CurrentElementId;
		if ((flags & 0x48) == 0) {
#else
		if ((flags & 0x48) == 0 && mx > s->x + bar->w && mx < s->width - bar->w + s->x) {
#endif
#if defined(REBREW_GOLD)
			if ((flags & 2) != 0 && mx > s->x + bar->w && mx < s->width - bar->w + s->x) {
				pos = ((mx - g->w - s->x) * ((double) range / page) + min + 0.5);
			}
			else if (
				(flags & 1) != 0 && my > (((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId]).y + bar->h &&
				my < (((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId]).y +
						 (((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId]).height - bar->h
			) {
				pos =
					(((((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId]).y +
					  (((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId]).height - g->h - my) *
						 ((double) range / page) +
					 min + 0.5);
			}
			else {
				goto keyboard;
			}
#else
			if ((flags & 2) != 0) {
				pos = ((mx - g->w - s->x) * ((float) range / page) + min + 0.5f);
			}
			else if ((flags & 1) != 0) {
				pos = ((s->height - g->h + s->y - my) * ((float) range / page) + min + 0.5f);
			}
#endif
			if (pos < min) {
				pos = min;
			}
			else if ((flags & 0x10) != 0 && pos > limit) {
				pos = limit;
			}
			else if (pos > max) {
				pos = max;
			}
			((s)->show_value_label) = 1;
			((&(((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId]))->payload.fields.value_08c) = pos;
		}
	}
#if defined(REBREW_GOLD)
keyboard:;
#endif
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0 ||
		((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x14)) != 0 &&
		 ((&(((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId]))->payload.fields.value_094) >= 100)) {
		s = &(((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId]);
		pos = ((s)->payload.fields.value_08c);
		max = ((s)->payload.fields.value_094);
		min = ((s)->payload.fields.value_090);
#if defined(REBREW_GOLD)
		if ((flags & 2) != 0) {
			if ((((D2_CONTROL_GOLD*) (s))->direction_2e0) != 0) {
				pos--;
			}
			else if ((((D2_CONTROL_GOLD*) (s))->direction_2e1) != 0) {
				pos++;
			}
		}
		else {
			if ((((D2_CONTROL_GOLD*) (s))->direction_2e0) != 0) {
				pos++;
			}
			else if ((((D2_CONTROL_GOLD*) (s))->direction_2e1) != 0) {
				pos--;
			}
		}
#else
		if (s->value_2ec != 0) {
			pos--;
		}
		else if (s->value_2ed != 0) {
			pos++;
		}
#endif
		if (pos < min) {
			pos = min;
		}
		else if ((flags & 0x10) != 0 && pos > limit) {
			pos = limit;
		}
		else if (pos > max) {
			pos = max;
		}
		((s)->show_value_label) = 1;
		((&(((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId]))->payload.fields.value_08c) = pos;
	}
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x00467000 */
/* ADDRESS: GOLDTL 0x00474300 */
void d2_HandleTextInput(void)
{
	int saved;

	saved = (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2));
	if (io_LastKeyCode == 0) {
		return;
	}
	switch ((unsigned char) io_LastKeyCode) {
	case 14: {
		int len;

		len = strlen((*(Combo**) &tp_d2_SelectedControl)->text);
		if (len > 0) {
			((char*) (*(Combo**) &tp_d2_SelectedControl))[len + 0x2b] = 0;
		}
		io_LastKeyCode = 0;
		goto common_tail;
	}
	case 28:
		((D2_CONTROL_TL*) d2_GuiElementTable)[(*(Combo**) &tp_d2_SelectedControl)->sel].highlighted = 0;
		(*(Combo**) &tp_d2_SelectedControl) = 0;
		d2_ActiveButtonLatch = 0;
		if (d2_TextCaretElementId != -1) {
			d2_DestroyElement(d2_TextCaretElementId);
			d2_TextCaretElementId = -1;
		}
		/* fall through */
	case 1:
	case 59:
	case 60:
	case 61:
	case 62:
	case 63:
	case 64:
	case 65:
	case 66:
	case 67:
	case 68:
	case 87:
	case 88:
	common_tail:
		if ((*(Combo**) &tp_d2_SelectedControl) == 0) {
			return;
		}
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & 2) {
			(*(Combo**) &tp_d2_SelectedControl)->text_len = atoi((*(Combo**) &tp_d2_SelectedControl)->text);
		}
		d2_mouse_TailRegistry.d2_EditCursorPosX = ((int (*)(char*, int)) d2_MeasureTextWidth)(
													  (*(Combo**) &tp_d2_SelectedControl)->text,
													  (*(Combo**) &tp_d2_SelectedControl)->text_px
												  ) +
												  (*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset;
		if (d2_TextCaretElementId != -1) {
			d2_PositionControl(
				d2_mouse_TailRegistry.d2_EditCursorPosX,
				d2_mouse_TailRegistry.d2_EditCursorPosY - 7,
				d2_TextCaretElementId
			);
		}
		return;
	case 15: {
		ComboList* list;
		int i;
		D2_CONTROL_TL* controls;

		list = (ComboList*) *(int*) (&((D2_CONTROL_TL*) d2_GuiElementTable)[(*(Combo**) &tp_d2_SelectedControl)->sel]
										  .parent);
		if ((*(char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0x36)) == 0 &&
			(*(unsigned char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0x2a)) == 0) {
			if (d2_MouseInputTables.d2_ComboCycleIndex >= list->count - 1) {
				d2_MouseInputTables.d2_ComboCycleIndex = -1;
			}
			for (i = d2_MouseInputTables.d2_ComboCycleIndex + 1; i < list->count; i++) {
				if (((D2_CONTROL_TL*) d2_GuiElementTable)[list->items[i]].kind == 0x41 &&
					((D2_CONTROL_TL*) d2_GuiElementTable)[list->items[i]].invisible == 0) {
					d2_MouseInputTables.d2_ComboCycleIndex = i;
					((D2_CONTROL_TL*) d2_GuiElementTable)[(*(Combo**) &tp_d2_SelectedControl)->sel].highlighted = 0;
					controls = (D2_CONTROL_TL*) d2_GuiElementTable;
					(*(Combo**) &tp_d2_SelectedControl) = (Combo*) *(int*) (&controls[list->items[i]].data);
					controls[(*(Combo**) &tp_d2_SelectedControl)->sel].highlighted = 1;
					d2_MouseInputTables.d2_ActiveSliderOffsetY = io_MouseBottomBound - saved;
					d2_mouse_TailRegistry.d2_ActiveControlMaxLen = (*(Combo**) &tp_d2_SelectedControl)->text_len;
					d2_mouse_TailRegistry.d2_ActiveControlIdleState = 0;
					break;
				}
			}
		}
		else {
			if (d2_MouseInputTables.d2_ComboCycleIndex == 0) {
				d2_MouseInputTables.d2_ComboCycleIndex = list->count;
			}
			for (i = d2_MouseInputTables.d2_ComboCycleIndex - 1; i >= 0; i--) {
				if (((D2_CONTROL_TL*) d2_GuiElementTable)[list->items[i]].kind == 0x41 &&
					((D2_CONTROL_TL*) d2_GuiElementTable)[list->items[i]].invisible == 0) {
					d2_MouseInputTables.d2_ComboCycleIndex = i;
					((D2_CONTROL_TL*) d2_GuiElementTable)[(*(Combo**) &tp_d2_SelectedControl)->sel].highlighted = 0;
					controls = (D2_CONTROL_TL*) d2_GuiElementTable;
					(*(Combo**) &tp_d2_SelectedControl) = (Combo*) *(int*) (&controls[list->items[i]].data);
					controls[(*(Combo**) &tp_d2_SelectedControl)->sel].highlighted = 1;
					d2_MouseInputTables.d2_ActiveSliderOffsetY = io_MouseBottomBound - saved;
					d2_mouse_TailRegistry.d2_ActiveControlMaxLen = (*(Combo**) &tp_d2_SelectedControl)->text_len;
					d2_mouse_TailRegistry.d2_ActiveControlIdleState = 0;
					break;
				}
			}
		}
		if (d2_TextCaretElementId != -1) {
			d2_DestroyElement(d2_TextCaretElementId);
			d2_TextCaretElementId = -1;
		}
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & 1) {
			d2_mouse_TailRegistry.d2_EditCursorPosX = ((int (*)(char*, int)) d2_MeasureTextWidth)(
														  (*(Combo**) &tp_d2_SelectedControl)->text,
														  (*(Combo**) &tp_d2_SelectedControl)->text_px
													  ) +
													  (*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset;
			d2_mouse_TailRegistry.d2_EditCursorPosY = (*(Combo**) &tp_d2_SelectedControl)->caret_y;
			if (d2_TextCaretElementId == -1) {
				d2_TextCaretElementId = d2_CreateElement(
					(short) d2_mouse_TailRegistry.d2_EditCursorPosX,
					(short) (d2_mouse_TailRegistry.d2_EditCursorPosY - 7),
					d2_ExtraSymbolsResourceId + 8
				);
			}
			else {
				d2_PositionControl(
					d2_mouse_TailRegistry.d2_EditCursorPosX,
					d2_mouse_TailRegistry.d2_EditCursorPosY - 7,
					d2_TextCaretElementId
				);
			}
		}
		io_LastKeyCode = 0;
	}
		goto common_tail;
	default: {
		int len;
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & 2) {
			if ((unsigned char) io_LastKeyCode >= 2 && (unsigned char) io_LastKeyCode <= 0xb &&
				(*(char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0x36)) == 0 &&
				(*(unsigned char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0x2a)) == 0) {
				itoa((*(Combo**) &tp_d2_SelectedControl)->text_len, (*(Combo**) &tp_d2_SelectedControl)->text, 10);
			}
			else {
				goto common_tail;
			}
		}
		len = strlen((*(Combo**) &tp_d2_SelectedControl)->text);
		if (len < (((*(Combo**) &tp_d2_SelectedControl)->flags & 1)
					   ? (*(Combo**) &tp_d2_SelectedControl)->max_len
					   : (unsigned char) (*(Combo**) &tp_d2_SelectedControl)->non_text_max_length)) {
			if ((*(Combo**) &tp_d2_SelectedControl)->scroll == 0 ||
				d2_mouse_TailRegistry.d2_EditCursorPosX <= (*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset +
															   (*(Combo**) &tp_d2_SelectedControl)->scroll) {
				if ((*(char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0x36)) == 0 &&
					(*(unsigned char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0x2a)) == 0) {
					(*(Combo**) &tp_d2_SelectedControl)->text[len] = ctr_GetASCII(0, 0, 0, io_LastKeyCode);
				}
				else {
					(*(Combo**) &tp_d2_SelectedControl)->text[len] = ctr_GetASCII(1, 0, 0, io_LastKeyCode);
				}
				(*(Combo**) &tp_d2_SelectedControl)->text[len + 1] = 0;
			}
		}
		io_LastKeyCode = 0;
	}
		goto common_tail;
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x00467480 */
int d2_UpdateSelectedControlDrag(void)
{
	int step;
	Spin_d2_UpdateSelectedControlDrag* p;

	if ((*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl) == 0 ||
		!((*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl)->flags & 2)) {
		return 0;
	}
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x1c)) != 0 &&
		(*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl)->value <
			(*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl)->max) {
		(*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl)->value =
			(*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl)->max;
	}
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) == 0 ||
		(*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl)->value == -1) {
		return 0;
	}
	if (d2_ActiveDragState == 0) {
		step = d2_GetValueStep((char*) (*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl));
		d2_ActiveDragState = 1;
		d2_MouseInputTables.d2_SavedMouseBottomBound = io_MouseBottomBound;
		d2_MouseInputTables.d2_SavedMouseTopBound = io_MouseTopBound;
		p = (*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl);
		d2_SliderDragStartValue = p->value;
		d2_SliderDragStartMouseX = io_MouseTable.io_ActiveCursorX;
		d2_SliderDragStartMouseY = (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2));
		if (p->flags & 0x80) {
			io_MouseBottomBound = (d2_SliderDragStartValue - p->min) * 4 / step + d2_SliderDragStartMouseY;
			io_MouseTopBound = (d2_SliderDragStartValue - p->max) * 4 / step + d2_SliderDragStartMouseY;
		}
		p->pos = (d2_SliderDragStartValue - p->min) * 4 / step + d2_SliderDragStartMouseY;
	}
	io_GetDigitInputValue(
		(Spin*) (*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl),
		d2_SliderDragStartValue,
		d2_SliderDragStartMouseY,
		(*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2))
	);
	return 1;
}

#endif
/* ADDRESS: GOLD 0x00477ec0 */
/* ADDRESS: GOLDTL 0x004748b0 */
/* ADDRESS: GOLDDETL 0x004675b0 */
/* ADDRESS: GOLDDE 0x00477ed0 */
int d2_UpdateSelectedControl(void)
{
	int mouseYOrCtrl;
	int i;
	int one;
	int minusOne;
	int zero;
	int ctrlPtr;
	unsigned int* candidateControl;
	zero = 0;
	if (d2_ActiveDragState && !(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x1c))) {
		if (!(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10))) {
			goto resetDrag;
		}
		if ((*(unsigned int**) &tp_d2_SelectedControl) == (unsigned int*) zero) {
			goto resetDrag;
		}
		if ((*(unsigned char*) ((char*) (*(unsigned int**) &tp_d2_SelectedControl) + 0x28) & 2)) {
			goto haveSelection;
		}
	resetDrag:
		d2_ActiveDragState = zero;
		io_MouseBottomBound = d2_MouseInputTables.d2_SavedMouseBottomBound;
		io_MouseTopBound = d2_MouseInputTables.d2_SavedMouseTopBound;
#ifdef REBREW_GOLD
		d2_ResetSelectedControl();
#else
		d2_ClearSelectedControl();
#endif
	}
haveSelection:
	mouseYOrCtrl = ((short) *(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2));
	if (!(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10))) {
		d2_ActiveButtonLatch = zero;
	}
	minusOne = -1;
	if ((*(unsigned int**) &tp_d2_SelectedControl) == (unsigned int*) zero && d2_TextCaretElementId != minusOne) {
		d2_DestroyElement(d2_TextCaretElementId);
		d2_TextCaretElementId = minusOne;
	}
	one = 1;
	if (d2_CurrentElementId != minusOne) {
		ctrlPtr = (int) &(((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId]);
		if (((D2_GUI_CONTROL*) ctrlPtr)->kind == 0x41) {
			candidateControl = *(unsigned int**) (ctrlPtr + 0xc);
			if (d2_CurrentElementId == (int) candidateControl[0x4d]) {
				if (!(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10))) {
					goto update_repeating_selection;
				}
				if ((*(unsigned int**) &tp_d2_SelectedControl) == candidateControl || d2_ActiveButtonLatch) {
					goto check_button_latch;
				}
				if ((*(unsigned int**) &tp_d2_SelectedControl) != (unsigned int*) zero) {
					(((D2_GUI_CONTROL*) d2_GuiElementTable)[(*(unsigned int**) &tp_d2_SelectedControl)[0x4d]]
						 .highlighted) = zero;
				}
				(*(unsigned int**) &tp_d2_SelectedControl) = candidateControl;
				(((D2_GUI_CONTROL*) d2_GuiElementTable)[candidateControl[0x4d]].highlighted) = one;
				d2_MouseInputTables.d2_ActiveSliderOffsetY = io_MouseBottomBound - mouseYOrCtrl;
				d2_mouse_TailRegistry.d2_ActiveControlMaxLen = candidateControl[0x4b];
				d2_mouse_TailRegistry.d2_ActiveControlIdleState = zero;
				ctrlPtr =
					*(int*) &(((D2_GUI_CONTROL*) d2_GuiElementTable)[(*(unsigned int**) &tp_d2_SelectedControl)[0x4d]])
						 .parent;
				i = zero;
				if (ctrlPtr != zero) {
					while (1) {
#ifdef REBREW_GOLD
						if (i >= *(short*) (ctrlPtr + 0x1c)) {
#else
						if (i >= *(int*) (ctrlPtr + 0x2c)) {
#endif
							break;
						}
#ifdef REBREW_GOLD
						if ((int) (one = (*(int**) (ctrlPtr + 0x18))[i]) == (int) candidateControl[0x4d]) {
#else
						if ((int) (one = (*(int**) (ctrlPtr + 0x28))[i]) == (int) candidateControl[0x4d]) {
#endif
							d2_MouseInputTables.d2_ComboCycleIndex = i;
						}
						i++;
						one = 1;
					}
				}
				if ((*(unsigned char*) ((char*) (*(unsigned int**) &tp_d2_SelectedControl) + 0x28) & 0x40) &&
					!(*(unsigned int**) &tp_d2_SelectedControl)[6] && !(*(unsigned int**) &tp_d2_SelectedControl)[7] &&
					!CountDisplayCounters() && !(*(unsigned int**) &tp_d2_SelectedControl)[0x4b]) {
					(*(unsigned int**) &tp_d2_SelectedControl)[0x4b] = minusOne;
				}
				if (*(unsigned char*) ((char*) (*(unsigned int**) &tp_d2_SelectedControl) + 0x28) & one) {
					ctrlPtr = d2_MeasureTextWidth(
						(char*) (*(unsigned int**) &tp_d2_SelectedControl) + 0x2c,
						(*(unsigned int**) &tp_d2_SelectedControl)[0x4e]
					);
					ctrlPtr += (*(unsigned int**) &tp_d2_SelectedControl)[1];
					d2_mouse_TailRegistry.d2_EditCursorPosX = ctrlPtr;
					d2_mouse_TailRegistry.d2_EditCursorPosY = (*(unsigned int**) &tp_d2_SelectedControl)[2];
					if (d2_TextCaretElementId == minusOne) {
#ifdef REBREW_GOLD
						d2_TextCaretElementId = d2_CreateElement(
							ctrlPtr,
							d2_mouse_TailRegistry.d2_EditCursorPosY - d2_TextCursorOffsetY,
							d2_HeadlineGoldBigResourceId
						);
#else
						mouseYOrCtrl = d2_mouse_TailRegistry.d2_EditCursorPosY - 7;
						d2_TextCaretElementId =
							d2_CreateElement((short) ctrlPtr, (short) mouseYOrCtrl, d2_ExtraSymbolsResourceId + 8);
#endif
					}
					else {
#ifdef REBREW_GOLD
						d2_PositionControl(
							ctrlPtr,
							d2_mouse_TailRegistry.d2_EditCursorPosY - d2_TextCursorOffsetY,
							d2_TextCaretElementId
						);
#else
						mouseYOrCtrl = d2_mouse_TailRegistry.d2_EditCursorPosY - 7;
						d2_PositionControl(ctrlPtr, mouseYOrCtrl, d2_TextCaretElementId);
#endif
					}
				}
				else if (d2_TextCaretElementId != minusOne) {
					d2_DestroyElement(d2_TextCaretElementId);
					d2_TextCaretElementId = minusOne;
				}
			}
		}
	}
check_button_latch:
	if (!(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10))) {
		goto update_repeating_selection;
	}
	if ((*(unsigned int**) &tp_d2_SelectedControl) == (unsigned int*) zero) {
		goto handle_selection_release;
	}
	d2_ActiveButtonLatch = one;
update_repeating_selection:
	if ((*(unsigned int**) &tp_d2_SelectedControl) != (unsigned int*) zero &&
		d2_CurrentElementId == (int) (*(unsigned int**) &tp_d2_SelectedControl)[0x4d] &&
		(*(unsigned char*) ((char*) (*(unsigned int**) &tp_d2_SelectedControl) + 0x28) & 2) &&
		(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18))) {
		if ((int) (*(unsigned int**) &tp_d2_SelectedControl)[6] >
				(int) (*(unsigned int**) &tp_d2_SelectedControl)[0x4b] &&
			(*(unsigned int**) &tp_d2_SelectedControl)[0x4b] != minusOne &&
			(*(unsigned int**) &tp_d2_SelectedControl)[0x4f] != minusOne) {
			(*(unsigned int**) &tp_d2_SelectedControl)[0x4b] +=
				d2_GetValueStep((char*) (*(unsigned int**) &tp_d2_SelectedControl));
		}
		if (!(*(unsigned int**) &tp_d2_SelectedControl)[6] && !(*(unsigned int**) &tp_d2_SelectedControl)[7] &&
			!CountDisplayCounters() && !(*(unsigned int**) &tp_d2_SelectedControl)[0x4b] &&
			(*(unsigned char*) ((char*) (*(unsigned int**) &tp_d2_SelectedControl) + 0x28) & 0x40)) {
			(*(unsigned int**) &tp_d2_SelectedControl)[0x4b] = minusOne;
		}
	}
handle_selection_release:
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
		if ((*(unsigned int**) &tp_d2_SelectedControl) == (unsigned int*) zero) {
			goto handle_slider_and_tooltip;
		}
		if (*(unsigned char*) ((char*) (*(unsigned int**) &tp_d2_SelectedControl) + 0x28) & one) {
			io_ClearInputButtonFlags(0x10);
		}
		(((D2_GUI_CONTROL*) d2_GuiElementTable)[(*(unsigned int**) &tp_d2_SelectedControl)[0x4d]].highlighted) = zero;
		(*(unsigned int**) &tp_d2_SelectedControl) = (unsigned int*) zero;
		d2_ActiveButtonLatch = zero;
		if (d2_TextCaretElementId == minusOne) {
			goto handle_slider_and_tooltip;
		}
		d2_DestroyElement(d2_TextCaretElementId);
		d2_TextCaretElementId = minusOne;
	}
	if ((*(unsigned int**) &tp_d2_SelectedControl) != (unsigned int*) zero) {
		if (!(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10))) {
			d2_mouse_TailRegistry.d2_ActiveControlIdleState = one;
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) = zero;
		}
		d2_HandleTextInput();
#if defined(REBREW_GOLD)
		d2_HandleSliderDrag();
#else
		if (d2_UpdateSelectedControlDrag()) {
			return one;
		}
#endif
		if ((*(unsigned int**) &tp_d2_SelectedControl) != (unsigned int*) zero &&
			(*(unsigned char*) ((char*) (*(unsigned int**) &tp_d2_SelectedControl) + 0x28) & 0x10) &&
			d2_CurrentElementId == (int) (*(unsigned int**) &tp_d2_SelectedControl)[0x4d] &&
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18))) {
			mouseYOrCtrl = (*(unsigned int**) &tp_d2_SelectedControl)[0x53] + 1;
			(*(unsigned int**) &tp_d2_SelectedControl)[0x53] = mouseYOrCtrl;
			if ((int) (*(unsigned int**) &tp_d2_SelectedControl)[0x53] >
				(int) ((*(unsigned int**) &tp_d2_SelectedControl)[0x54] +
					   (*(unsigned int**) &tp_d2_SelectedControl)[0x52] - 1)) {
				(*(unsigned int**) &tp_d2_SelectedControl)[0x53] = (*(unsigned int**) &tp_d2_SelectedControl)[0x52];
			}
#ifdef REBREW_GOLD
			d2_SetFieldEntryText(
				(*(unsigned int**) &tp_d2_SelectedControl)[0],
				(*(unsigned int**) &tp_d2_SelectedControl)[0x53]
			);
#else
			d2_SetFieldTextId(
				(*(unsigned int**) &tp_d2_SelectedControl)[0],
				(*(unsigned int**) &tp_d2_SelectedControl)[0x53]
			);
#endif
		}
	}
handle_slider_and_tooltip:
	d2_HandleSliderInput();
	if (d2_CurrentElementId != minusOne) {
		mouseYOrCtrl = (int) &(((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId]);
#ifdef REBREW_GOLD
		if (*(unsigned char*) (mouseYOrCtrl + 0x1c0) & 0x40) {
			d2_SetMouseTooltip((char*) (mouseYOrCtrl + 0xbc));
		}
#else
		if (*(unsigned char*) (mouseYOrCtrl + 0x1d0) & 0x40) {
			d2_SetMouseTooltip((char*) (mouseYOrCtrl + 0xcc));
		}
#endif
	}
	return 0;
}

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x00478310 */
/* ADDRESS: GOLDDE 0x00478320 */
void io_SetCurrentInput(int slot)
{
	Item* it;
	Item* cur;
	List* list;
	Pair pair;
	int i;

	it = (*(Slot**) &d2_GuiElementTable)[slot].item;
	if ((*(Item**) &tp_d2_SelectedControl) == it) {
		return;
	}
	if ((*(Item**) &tp_d2_SelectedControl) != 0) {
		(*(Slot**) &d2_GuiElementTable)[(*(Item**) &tp_d2_SelectedControl)->slot].active = 0;
	}
	(*(Item**) &tp_d2_SelectedControl) = it;
	(*(Slot**) &d2_GuiElementTable)[it->slot].active = 1;
	cur = (*(Item**) &tp_d2_SelectedControl);
	list = (*(Slot**) &d2_GuiElementTable)[cur->slot].parent;
	i = 0;
	if (list != 0) {
		while (1) {
			if (i >= list->count) {
				break;
			}
			if (list->ids[i] == it->slot) {
				d2_MouseInputTables.d2_ComboCycleIndex = i;
			}
			i++;
		}
	}
	if ((cur->flags & 0x40) && cur->f18 == 0 && cur->f1c == 0) {
		pair = ((Pair (*)(void)) CountDisplayCounters)();
		cur = pair.item;
		if (pair.count == 0 && cur->f12c == 0) {
			cur->f12c = -1;
			cur = (*(Item**) &tp_d2_SelectedControl);
		}
	}
	if ((cur->flags & 2) && cur->f18 != 0) {
		cur->f12c = 1;
		cur = (*(Item**) &tp_d2_SelectedControl);
	}
	if (cur->flags & 1) {
		d2_mouse_TailRegistry.d2_EditCursorPosX =
			d2_MeasureTextWidth(cur->text, cur->font) + (*(Item**) &tp_d2_SelectedControl)->x;
		d2_mouse_TailRegistry.d2_EditCursorPosY = (*(Item**) &tp_d2_SelectedControl)->y;
		if (d2_TextCaretElementId == -1) {
			d2_TextCaretElementId = ((int (*)(int, int, int)) d2_CreateElement)(
				d2_mouse_TailRegistry.d2_EditCursorPosX,
				d2_mouse_TailRegistry.d2_EditCursorPosY - d2_TextCursorOffsetY,
				d2_HeadlineGoldBigResourceId
			);
			return;
		}
		((void (*)(int, int, int)) d2_PositionControl)(
			d2_mouse_TailRegistry.d2_EditCursorPosX,
			d2_mouse_TailRegistry.d2_EditCursorPosY - d2_TextCursorOffsetY,
			d2_TextCaretElementId
		);
		return;
	}
	if (d2_TextCaretElementId != -1) {
		d2_DestroyElement(d2_TextCaretElementId);
		d2_TextCaretElementId = -1;
	}
}

#else
/* Selects one GUI pool record */
/* ADDRESS: GOLDTL 0x00474cf0 */
/* ADDRESS: GOLDDETL 0x004679f0 */
void io_SetCurrentInput(int slot)
{
	D2_DROPDOWN_ITEM* it;
	D2_DROPDOWN_ITEM* p;
	D2_DROPDOWN_ID_LIST* list;
	int i;
	D2_DROPDOWN_PAIR pair;

	it = (((*(D2_DROPDOWN_SLOT**) &d2_GuiElementTable)[slot]).item);
	if ((*(D2_DROPDOWN_ITEM**) &tp_d2_SelectedControl) == it) {
		return;
	}
	if ((*(D2_DROPDOWN_ITEM**) &tp_d2_SelectedControl) != 0) {
		(((*(D2_DROPDOWN_SLOT**) &d2_GuiElementTable)[(*(D2_DROPDOWN_ITEM**) &tp_d2_SelectedControl)->slot]).active) =
			0;
	}
	(*(D2_DROPDOWN_ITEM**) &tp_d2_SelectedControl) = it;
	(((*(D2_DROPDOWN_SLOT**) &d2_GuiElementTable)[it->slot]).active) = 1;
	p = (*(D2_DROPDOWN_ITEM**) &tp_d2_SelectedControl);
	list = (((*(D2_DROPDOWN_SLOT**) &d2_GuiElementTable)[p->slot]).list);
	i = 0;
	while (list != 0 && i < list->count) {
		if (list->ids[i] == it->slot) {
			d2_MouseInputTables.d2_ComboCycleIndex = i;
		}
		i++;
	}
	if ((p->flags & 0x40) != 0 && p->x18 == 0 && p->x1c == 0) {
		pair = ((D2_DROPDOWN_PAIR (*)(void)) CountDisplayCounters)();
		p = pair.item;
		if (pair.count == 0 && p->x12c == 0) {
			p->x12c = -1;
			p = (*(D2_DROPDOWN_ITEM**) &tp_d2_SelectedControl);
		}
	}
	if ((p->flags & 2) != 0 && p->x18 != 0) {
		p->x12c = 1;
		p = (*(D2_DROPDOWN_ITEM**) &tp_d2_SelectedControl);
	}
	if ((p->flags & 1) != 0) {
		d2_mouse_TailRegistry.d2_EditCursorPosX = ((int (*)(char*, int)) d2_MeasureTextWidth)(p->text, p->font) +
												  (*(D2_DROPDOWN_ITEM**) &tp_d2_SelectedControl)->x;
		d2_mouse_TailRegistry.d2_EditCursorPosY = (*(D2_DROPDOWN_ITEM**) &tp_d2_SelectedControl)->y;
		if (d2_TextCaretElementId == -1) {
			d2_TextCaretElementId = d2_CreateElement(
				(short) d2_mouse_TailRegistry.d2_EditCursorPosX,
				(short) (d2_mouse_TailRegistry.d2_EditCursorPosY - 7),
				(d2_ExtraSymbolsResourceId + 8)
			);
			return;
		}
		d2_PositionControl(
			d2_mouse_TailRegistry.d2_EditCursorPosX,
			d2_mouse_TailRegistry.d2_EditCursorPosY - 7,
			d2_TextCaretElementId
		);
		return;
	}
	if (d2_TextCaretElementId != -1) {
		d2_DestroyElement(d2_TextCaretElementId);
		d2_TextCaretElementId = -1;
	}
}

#endif
#ifdef REBREW_GOLD
#define M_OFF(g, t) (g)
typedef short M_DIM_T;
typedef GOLD_GUI_WINDOW M_WIN_T;
#define M_RECTS ((MouseRect*) d2_mouse_TailRegistry.d2_HudRectSlots)
#define M_RADIO ((D2_RADIO_GROUP*) ((char*) d2_FramePool.d2_RadioGroups + 0x4))
#define M_SCROLL_CB d2_NoOp
#define M_FORM_ID d2_mouse_TailRegistry.he_ActivePromptActorId
#define M_X mouse_x
#define M_Y mouse_y
#else
#define M_OFF(g, t) (t)
typedef int M_DIM_T;
typedef D2_WIN M_WIN_T;
#define M_RECTS d2_mouse_TailRegistry.d2_HudRectSlots
#define M_RADIO ((D2_RADIO_GROUP*) ((char*) &d2_FramePool.d2_RadioGroups + 0x4))
#define M_SCROLL_CB d2_WindowScrollChangedNoop
#define M_FORM_ID d2_mouse_TailRegistry.he_ActivePromptActorId
#define M_X d2_CursorScreenX
#define M_Y d2_CursorScreenY
#endif
/* ADDRESS: GOLDTL 0x00474e80 */
/* ADDRESS: GOLDDETL 0x00467b80 */
/* ADDRESS: GOLD 0x004784b0 */
/* ADDRESS: GOLDDE 0x004784c0 */
void d2_ProcessMouseInput(void)
{
	int idxOrCtrl;
	int ctrlId;
	int innerIdxOrSpan;
	int radioIdxOrWin;
	int radioOrTop;
	int radio_group_matched;
	unsigned int* form_record;
	int* hitWindow;
	MouseRect* rect;
#if defined(REBREW_GOLD)
	short mouse_y;
	short mouse_x;
#endif

#if !defined(REBREW_GOLD)
	if (CursorOsBypass != 0) {
		M_X = *(short*) control_QueueBuffers.ctr_MouseIntern;
		M_Y = (*(short*) ((char*) control_QueueBuffers.ctr_MouseIntern + 0x2));
	}
#endif
#ifdef REBREW_GOLD
	d2_mouse_TailRegistry.d2_HoveredControlId =
		((int (*)(short, short)) d2_HitTestGui)(d2_CursorScreenX, d2_CursorScreenY);
#else
	d2_mouse_TailRegistry.d2_HoveredControlId = d2_HitTestGui(d2_CursorScreenX, d2_CursorScreenY);
#endif
#ifdef REBREW_GOLD
	d2_UpdateSelectedControl();
#else
	((void (*)(void)) d2_UpdateSelectedControl)();
#endif
	if (d2_HitWindowResult != -1) {
		d2_mouse_TailRegistry.d2_HoveredWindow = d2_HitWindowResult;
		d2_mouse_TailRegistry.d2_MouseChildIndex = -1;
		hitWindow = (int*) &(((M_WIN_T*) ((D2_WINDOW_ENTRY_VIEW*) d2_FramePool.d2_Windows))[d2_HitWindowResult]);
		for (idxOrCtrl = 0; idxOrCtrl < (*(M_DIM_T*) (((int) hitWindow) + (M_OFF(0x1c, 0x2c)))); idxOrCtrl++) {
			if (((int*) (*(int*) (((int) hitWindow) + (M_OFF(0x18, 0x28)))))[idxOrCtrl] == d2_CurrentElementId) {
				d2_mouse_TailRegistry.d2_MouseChildIndex = idxOrCtrl;
				break;
			}
		}
	}
	else {
		d2_mouse_TailRegistry.d2_HoveredWindow = -1;
	}
	io_WindowHandler();
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0) {
		ctrlId = d2_CurrentElementId;
		if (d2_mouse_TailRegistry.d2_HoveredControlId != -1) {
			idxOrCtrl = (int) &(((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId]);
			if (((*(int*) ((idxOrCtrl) + (M_OFF(0x48, 0x58)))) != 0 ||
				 (*(int*) ((idxOrCtrl) + (M_OFF(0x4c, 0x5c)))) != 0) &&
				(*(int*) ((idxOrCtrl) + (M_OFF(0x18, 0x20)))) != 0x45) {
				d2_MouseInputTables.d2_DialogButtonAction = d2_mouse_TailRegistry.d2_HoveredControlId;
				io_MessageBoxClickPending = 1;
				form_record = (unsigned int*) (*(int*) ((idxOrCtrl) + (M_OFF(0x40, 0x50))));
				if (form_record != 0) {
					if (form_record[0x67] != 0 && form_record[0x66] == 0) {
						M_FORM_ID = *form_record;
					}
				}
				else {
					M_FORM_ID = -1;
				}
				if ((*(int*) ((idxOrCtrl) + (M_OFF(0x48, 0x58)))) != 0) {
					(*(int*) ((idxOrCtrl) + (M_OFF(0x28, 0x38)))) = (*(int*) ((idxOrCtrl) + (M_OFF(0x28, 0x38)))) ^ 1;
					(((((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId])).highlighted) =
						(((((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CurrentElementId])).focused);
					sb_PlayByName(d2_MouseSoundBank, "MausclickLinks_s_01", 1, 0x3f, 0x7f, 0, 0);
				}
				else if (d2_mouse_TailRegistry.d2_HoveredControlId == 1) {
					sb_PlayByName(d2_MouseSoundBank, "MausclickRechts_s_01", 1, 0x3f, 0x7f, 0, 0);
				}
				else {
					sb_PlayByName(d2_MouseSoundBank, "MausclickLinks_s_01", 1, 0x3f, 0x7f, 0, 0);
				}
				ctrlId = d2_CurrentElementId;
				radio_group_matched = 0;
				idxOrCtrl = 0;
				do {
					if (radio_group_matched != 0) {
						break;
					}
					for (innerIdxOrSpan = 0; innerIdxOrSpan < M_RADIO[idxOrCtrl].count; innerIdxOrSpan++) {
						if (M_RADIO[idxOrCtrl].ids[innerIdxOrSpan] == ctrlId) {
							for (radioIdxOrWin = 0; radioIdxOrWin < M_RADIO[idxOrCtrl].count; radioIdxOrWin++) {
								radioOrTop = M_RADIO[idxOrCtrl].ids[radioIdxOrWin];
								if (radioOrTop != ctrlId) {
									d2_SetElementValue(radioOrTop, 0);
								}
								else {
									d2_SetElementValue(radioOrTop, 1);
									M_RADIO[idxOrCtrl].sel = radioIdxOrWin;
								}
								ctrlId = d2_CurrentElementId;
							}
							radio_group_matched = 1;
						}
					}
					idxOrCtrl += 1;
				} while (idxOrCtrl < 8);
				if (d2_MouseInputTables.d2_DialogButtonAction != d2_mouse_TailRegistry.d2_MousePreviousButton) {
					d2_mouse_TailRegistry.d2_MousePreviousButton = d2_MouseInputTables.d2_DialogButtonAction;
				}
				d2_MouseInputTables.d2_MousePressedChildId = d2_mouse_TailRegistry.d2_MouseChildIndex;
			}
		}
		if (ctrlId != -1) {
			d2_MouseInputTables.tp_d2_HoveredControl = (int) &(((D2_GUI_CONTROL*) d2_GuiElementTable)[ctrlId]);
		}
	}
	else {
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		d2_MouseInputTables.tp_d2_HoveredControl = 0;
		d2_MouseInputTables.d2_MousePressedChildId = -1;
	}
#if defined(REBREW_GOLD)
	mouse_y = *(volatile short*) &d2_CursorScreenY;
	mouse_x = *(volatile short*) &d2_CursorScreenX;
#endif
	d2_MousePressedRectId = -1;
	sv_ActiveSceneDialogId = -1;
#if !defined(REBREW_GOLD)
	{
		int mx = M_X;
		int my = M_Y;
		for (ctrlId = 0; ctrlId < 32; ctrlId++) {
			rect = &M_RECTS[ctrlId];
			if (mx >= rect->a && mx <= rect->a + rect->c && my >= rect->b && my <= rect->b + rect->d &&
				rect->used != 0) {
				sv_ActiveSceneDialogId = ctrlId;
				if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0) {
					d2_MousePressedRectId = ctrlId;
				}
				break;
			}
		}
	}
#else
	for (ctrlId = 0; ctrlId < 32; ctrlId++) {
		rect = &M_RECTS[ctrlId];
		if (M_X >= rect->a && M_X <= rect->a + rect->c && M_Y >= rect->b && M_Y <= rect->b + rect->d &&
			rect->used != 0) {
			sv_ActiveSceneDialogId = ctrlId;
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0) {
				d2_MousePressedRectId = ctrlId;
			}
			break;
		}
	}
#endif
	radioIdxOrWin = d2_mouse_TailRegistry.d2_HoveredWindow;
	if (radioIdxOrWin != -1) {
		idxOrCtrl = (int) &(((M_WIN_T*) ((D2_WINDOW_ENTRY_VIEW*) d2_FramePool.d2_Windows))[radioIdxOrWin]);
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) != 0 &&
			(((unsigned char) (*(int*) ((idxOrCtrl) + (M_OFF(0xc, 0x14))))) & 0x20) != 0 &&
			M_X > (*(M_DIM_T*) ((idxOrCtrl) + (M_OFF(8, 0xc)))) + (*(M_DIM_T*) ((idxOrCtrl) + (M_OFF(4, 4)))) - 0xc) {
			radioOrTop = (*(M_DIM_T*) ((idxOrCtrl) + (M_OFF(6, 8))));
			if (M_Y > radioOrTop + 0xa) {
				if (M_Y < radioOrTop + (*(M_DIM_T*) ((idxOrCtrl) + (M_OFF(0xa, 0x10)))) - 0xa) {
					innerIdxOrSpan = (*(M_DIM_T*) ((idxOrCtrl) + (M_OFF(0xa, 0x10)))) - 0x18;
					ctrlId =
						((M_Y - radioOrTop - 0xc) * (*(int*) ((idxOrCtrl) + (M_OFF(0x244, 0x254))))) / innerIdxOrSpan;
					(*(int*) ((idxOrCtrl) + (M_OFF(0x248, 0x258)))) = ctrlId + 4;
					ctrlId += 4;
					radioOrTop = ctrlId / d2_LineMetricSpan;
					(*(int*) ((idxOrCtrl) + (M_OFF(0x238, 0x248)))) = radioOrTop;
					(*(int*) ((idxOrCtrl) + (M_OFF(0x34, 0x44)))) =
						(*(int*) ((idxOrCtrl) + (M_OFF(0x38 + radioOrTop * 4, 0x48 + radioOrTop * 4))));
					if (ctrlId != (*(int*) ((idxOrCtrl) + (M_OFF(0x24c, 0x25c))))) {
						M_SCROLL_CB(radioIdxOrWin);
					}
				}
			}
		}
	}
}

#undef M_OFF
#undef M_RECTS
#undef M_RADIO
#undef M_SCROLL_CB
#undef M_FORM_ID
#undef M_X
#undef M_Y
/* ADDRESS: GOLD 0x00478860 */
/* ADDRESS: GOLDTL 0x00475220 */
/* ADDRESS: GOLDDETL 0x00467f20 */
/* ADDRESS: GOLDDE 0x00478870 */
void d2_SetMouseTooltip(char* text)
{
	strcpy(d2_mouse_TailRegistry.d2_HoverTextBuffer, text);
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00475240 */
void d2_DrawHoverText(int fontId)
{
	if (d2_mouse_TailRegistry.d2_HoverTextBuffer[0] != 0 && d2_HoverTextEnabled != 0) {
		d2_SelectFont(fontId);
		d2_DrawWordWrappedText(
			d2_CursorScreenX - 0x36,
			d2_CursorScreenY + 0x34,
			0xa0,
			0x60,
			(Ctx*) d2_ScreenSurface,
			d2_mouse_TailRegistry.d2_HoverTextBuffer,
			0xa8
		);
	}
}

#endif
/* ADDRESS: GOLD 0x00478880 */
/* ADDRESS: GOLDTL 0x00475290 */
/* ADDRESS: GOLDDETL 0x00467f40 */
/* ADDRESS: GOLDDE 0x00478890 */
int io_OpenMouseWatch(int a, int b, int c, int d, int e)
{
	int n;
#ifdef REBREW_GOLD
	GoldHudRectSlot* p;
#else
	D2_HUD_RECT_SLOT* p;
#endif

	n = d2_mouse_TailRegistry.d2_HudRectSlotCount + 1;
	d2_mouse_TailRegistry.d2_HudRectSlotCount = n;
	sv_ActiveSceneDialogId = n;
	if (n > 0x40) {
		return 0;
	}
#ifdef REBREW_GOLD
	p = &((GoldHudRectSlot*) d2_mouse_TailRegistry.d2_HudRectSlots)[n];
#else
	p = &d2_mouse_TailRegistry.d2_HudRectSlots[n];
#endif
	p->a = a;
	p->b = b;
	p->c = c;
	p->d = d;
	p->e = e;
	p->used = 1;
	return n;
}

/* ADDRESS: GOLD 0x004788e0 */
/* ADDRESS: GOLDTL 0x004752e0 */
/* ADDRESS: GOLDDETL 0x00467f90 */
/* ADDRESS: GOLDDE 0x004788f0 */
void io_CloseMouseWatch(int i)
{
	if (d2_mouse_TailRegistry.d2_HudRectSlotCount >= 1 && i >= 0) {
#ifdef REBREW_GOLD
		memset(&((GoldHudRectSlot*) d2_mouse_TailRegistry.d2_HudRectSlots)[i], 0, sizeof(GoldHudRectSlot));
#else
		memset(&d2_mouse_TailRegistry.d2_HudRectSlots[i], 0, sizeof(d2_mouse_TailRegistry.d2_HudRectSlots[i]));
#endif
		d2_mouse_TailRegistry.d2_HudRectSlotCount--;
	}
}
