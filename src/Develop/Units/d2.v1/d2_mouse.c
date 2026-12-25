/* clang-format off */
#include <stdio.h>
#include <stdlib.h>

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/anim_slot.h"
#include "Develop/Units/d2.v1/client_cursor.h"
#endif
#include "Develop/Units/d2.v1/d2_gui.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

#if !defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/client_data.h"
#endif
#include "Develop/Units/d2.v1/d2_hud_rect_slot.h"
#include <string.h>
#include "Develop/Units/vfs/txt_text_ids.h"

#if !defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d2.v1/d2_win.h"
#endif
/* clang-format on */

#if defined(REBREW_GOLD)
#define ACTIVE_CONTROL(i) (((D2_CONTROL_GOLD*) d2_Controls)[i])
#define ACTIVE_CONTROL_MARK(i) (ACTIVE_CONTROL(i).value_02c)
#define ACTIVE_CONTROL_KIND 0x18
#define ACTIVE_TOOLTIP_FLAG 0x1c0
#define ACTIVE_TOOLTIP_TEXT 0xbc
#define ACTIVE_CHILD_COUNT(w) (*(short*) ((w) + 0x1c))
#define ACTIVE_CHILDREN(w) (*(int**) ((w) + 0x18))
#define ACTIVE_TOOLTIP_OFFSET d2_TextCursorOffsetY
#define ACTIVE_TOOLTIP_IMAGE d2_HeadlineGoldBigResourceId
#define ACTIVE_RESET d2_ResetSelectedControl
#endif
#define ACTIVE_DESTROY d2_DestroyElement
#define ACTIVE_MOVE d2_PositionControl
#define ACTIVE_CREATE d2_CreateElement

#if defined(REBREW_GOLD)
#define ACTIVE_SET_FIELD d2_SetFieldEntryText
#endif
#define ACTIVE_CLEAR_BUTTON io_ClearInputButtonFlags
#define ACTIVE_MEASURE d2_MeasureTextWidth
#define ACTIVE_SELECTION (*(unsigned int**) &tp_d2_SelectedControl)
#define ACTIVE_ID (d2_CurrentElementId)
#define ACTIVE_DRAG (d2_ActiveDragState)
#define ACTIVE_DRAG_LOCK (io_LeftButtonDragLock)
#define ACTIVE_BUTTON (io_LeftButtonHeld)
#define ACTIVE_BOTTOM (io_MouseBottomBound)
#define ACTIVE_TOP (io_MouseTopBound)
#define ACTIVE_SAVED_BOTTOM (d2_SavedMouseBottomBound)
#define ACTIVE_SAVED_TOP (d2_SavedMouseTopBound)
#define ACTIVE_MOUSE_Y ((short) *(short*) &io_ActiveCursorY)
#define ACTIVE_BUTTON_LATCH (d2_ActiveButtonLatch)
#define ACTIVE_CURSOR_ID (d2_TextCaretElementId)
#define ACTIVE_VALUE (d2_ActiveControlMaxLen)
#define ACTIVE_IDLE (d2_ActiveControlIdleState)
#define ACTIVE_RELATIVE_Y (d2_ActiveSliderOffsetY)
#define ACTIVE_CHILD_INDEX (d2_ComboCycleIndex)
#define ACTIVE_TEXT_X (d2_EditCursorPosX)
#define ACTIVE_TEXT_Y (d2_EditCursorPosY)
#define ACTIVE_REPEAT (io_LeftButtonPressed)
#define ACTIVE_RELEASE (io_RightButtonReleased)

#if !defined(REBREW_GOLD)
#define ACTIVE_CONTROL(i) (((D2_CONTROL_TL*) *(int*) &d2_Controls)[i])
#define ACTIVE_CONTROL_MARK(i) (ACTIVE_CONTROL(i).value_03c)
#define ACTIVE_CONTROL_KIND 0x20
#define ACTIVE_TOOLTIP_FLAG 0x1d0
#define ACTIVE_TOOLTIP_TEXT 0xcc
#define ACTIVE_CHILD_COUNT(w) (*(int*) ((w) + 0x2c))
#define ACTIVE_CHILDREN(w) (*(int**) ((w) + 0x28))
#define ACTIVE_TOOLTIP_OFFSET 7
#define ACTIVE_TOOLTIP_IMAGE (d2_ExtraSymbolsResourceId + 8)
#define ACTIVE_RESET d2_ClearSelectedControl
#define ACTIVE_SET_FIELD d2_SetFieldTextId
#endif

#if defined(REBREW_GOLD)
#define CURSOR_X (*(short*) &d2_MouseX)
#define CURSOR_Y (*(short*) ((char*) &d2_MouseX + 0x2))
#define CURSOR_BANK ((char*) d2_CursorShapeBank)
#endif
#define CURSOR_BANK_NAME "_MOUSE_CURSOR"
#define CURSOR_MODE io_LeftButtonHeld
#define CURSOR_SURFACE d2_ScreenSurface

#if defined(REBREW_GOLD)
#define CURSOR_DRAW d2_DrawSpriteGridSlot
#endif

#if !defined(REBREW_GOLD)
#define CURSOR_X d2_MouseX
#define CURSOR_Y d2_MouseY
#define CURSOR_BANK d2_CursorShapeBank
#define CURSOR_DRAW d2_DrawCursorAndCounters
#endif

#if defined(REBREW_GOLD)
#define Slot_d2_UpdateMouseHoverAndScroll Slot
#endif

#if !defined(REBREW_GOLD)
#define HOVER_WINDOW(i) (((Win*) d2_Windows)[i])
#define HOVER_CLEAR_BUTTON io_ClearInputButtonFlags
#define HOVER_SELECT_FONT d2_SelectFont
#define HOVER_WINDOW_STYLE(w) ((w)->style)
#define HOVER_WINDOW_TIP(w) ((w)->tip)
#define HOVER_WINDOW_ACTIVE(w) ((w)->tip_on)
#define HOVER_UP(w) ((w)->up_btn)
#define HOVER_DOWN(w) ((w)->down_btn)
#define HOVER_SCROLL(w) ((w)->scroll)
#define HOVER_SCROLL_LIMIT(w) ((w)->scroll_max)
#define HOVER_CONTROL_WINDOW(i) (*(int*) &((D2_CONTROL_TL*) d2_Controls)[i].value_1f0)
#define HOVER_BUTTON btn
#define HOVER_CURRENT d2_HoveredControlId
#define HOVER_PREVIOUS d2_HoverPreviousControlId
#define HOVER_MOUSE_X d2_MouseX
#define HOVER_MOUSE_Y d2_MouseY
#define HOVER_ANCHOR_X d2_HoverAnchorX
#define HOVER_ANCHOR_Y d2_HoverAnchorY
#define HOVER_MODE io_LeftButtonHeld
#define HOVER_LATCHED d2_HoverLatchedFlag
#define HOVER_TIME d2_HoverStartTime
#define HOVER_TICK (*(int*) &tb_AnimationTicks)
#define HOVER_PENDING d2_HoverPendingFlag
#define HOVER_PREVIOUS_X d2_HoverPreviousX
#define HOVER_PREVIOUS_Y d2_HoverPreviousY
#define HOVER_FONT d2_CurrentFont
#define HOVER_ACTIVE_WINDOW d2_HoveredWindow
#define HOVER_SELECTION tp_d2_SelectedControl
#define HOVER_ELEMENT d2_CurrentElementId
#define HOVER_WHEEL_WINDOW d2_HoverWheelWindow
#define HOVER_WHEEL_DOWN io_MouseWheelDown
#define HOVER_WHEEL_UP io_MouseWheelUp
#define HOVER_WINDOW_ID(w) ((w)->id)
#endif
#define OVERLAY_BANK (*(void**) &d2_CursorShapeBank)

#if defined(REBREW_GOLD)
#define OVERLAY_CURSOR_STATE (*(short*) &d2_CursorStateId)
#endif
#define OVERLAY_CURSOR_SURFACE d2_OverlayCursorSurface
#define OVERLAY_SLOTS d2_OverlayTexSlots
#define OVERLAY_LARGE_SLOT d2_OverlayLargeTexSlot

#if defined(REBREW_GOLD)
#define OVERLAY_CREATE(desc, fmt) ((void*) d2_CreateSurface((int*) (desc), (fmt)))
#endif

#if !defined(REBREW_GOLD)
#define OVERLAY_CURSOR_STATE d2_CursorStateId
#define OVERLAY_CREATE d2_CreateSurface
#endif

#if defined(REBREW_GOLD)
#define Slot_d2_HandleSliderInput Slot
#endif
#define SLIDER_CONTROL(i) (((SliderControl*) d2_Controls)[i])

#if defined(REBREW_GOLD)
#define SLIDER_VALUE(s, offset, member) (*(int*) ((char*) (s) + (offset)))
#define SLIDER_OWNER(s) ((Owner*) (s)->value_040)
#define SLIDER_DIRTY(s) (*(int*) ((char*) (s) + 0x64))
#define SLIDER_UP(s) ((s)->direction_2e0)
#define SLIDER_DOWN(s) ((s)->direction_2e1)
#define SLIDER_ENTRY(font, i) ((Glyph*) d2_GetResourceBankEntry((int) (font), (i)))
#endif
#define SLIDER_SELECTED d2_CurrentElementId
#define SLIDER_CAPTURE_X d2_SliderCaptureX
#define SLIDER_CAPTURE_Y d2_SliderCaptureY

#if defined(REBREW_GOLD)
#define SLIDER_MOUSE_X io_CursorXGold
#define SLIDER_MOUSE_Y io_CursorYGold
#endif
#define SLIDER_DRAG io_LeftButtonHeld
#define SLIDER_STEP_ON io_LeftButtonPressed
#define SLIDER_STEP_LARGE io_LeftButtonDoubleClicked

#if defined(REBREW_GOLD)
#define SLIDER_DRAG_ALLOWED ((flags & 0x48) == 0)
#endif

#if !defined(REBREW_GOLD)
#define SLIDER_VALUE(s, offset, member) ((s)->payload.fields.member)
#define SLIDER_OWNER(s) (*(Owner**) &(s)->value_050)
#define SLIDER_DIRTY(s) ((s)->value_074)
#define SLIDER_UP(s) (*(char*) &(s)->value_2ec)
#define SLIDER_DOWN(s) (*(char*) &(s)->value_2ed)
#define SLIDER_ENTRY d2_GetBankEntry
#define SLIDER_MOUSE_X io_ActiveCursorX
#define SLIDER_MOUSE_Y io_ActiveCursorY
#define SLIDER_DRAG_ALLOWED ((flags & 0x48) == 0 && mx > s->x + bar->w && mx < s->width - bar->w + s->x)
#endif
#define COMBO_FLAG_TEXT_ENTRY 1
#define COMBO_FLAG_NUMERIC_ENTRY 2
#define EXTRA_SYMBOL_CARET_INDEX 8

#if defined(REBREW_GOLD)
#define D2_CTRL_VIEW D2_CONTROL_GOLD
#define D2_CTRL_FLAG value_02c
#define D2_CTRL_HIDDEN value_038
#endif

#if !defined(REBREW_GOLD)
#define D2_CTRL_VIEW D2_CONTROL_TL
#define D2_CTRL_FLAG value_03c
#define D2_CTRL_HIDDEN value_048
#define SELECT_SLOTS (*(Slot0474cf0**) &d2_Controls)
#define SELECT_CURRENT (*(Item0474cf0**) &tp_d2_SelectedControl)
#define SELECT_ITEM(s) ((s).item)
#define SELECT_ACTIVE(s) ((s).active)
#define SELECT_LIST(s) ((s).list)
#define SELECT_CHILD_INDEX d2_ComboCycleIndex
#define SELECT_TEXT_X d2_EditCursorPosX
#define SELECT_TEXT_Y d2_EditCursorPosY
#define SELECT_CURSOR_SLOT d2_TextCaretElementId
#define SELECT_CURSOR_OFFSET 7
#define SELECT_CURSOR_IMAGE (d2_ExtraSymbolsResourceId + 8)
#define SELECT_MEASURE d2_MeasureTextWidth
#define SELECT_DESTROY d2_DestroyElement
#define SELECT_CREATE d2_CreateElement
#define SELECT_MOVE d2_PositionControl
#endif

#if defined(REBREW_GOLD)
#define MOUSE_RECT_TABLE ((MouseRect*) d2_MouseRects)
#define MOUSE_RADIO g_00fa5aa4
#define MOUSE_CONTROL(i) (((D2_CONTROL_GOLD*) d2_Controls)[i])
#define MOUSE_WINDOW(i) (((GOLD_GUI_WINDOW*) d2_Windows)[i])
#define MOUSE_CHILDREN(w) ((w).list)
#define MOUSE_CONTROL_TOGGLE(s) ((s).value_028)
#define MOUSE_CONTROL_STATE(s) ((s).value_02c)
#define MOUSE_FIELD(v, gold, tl) (*(int*) ((v) + (gold)))
#define MOUSE_DIMENSION(v, gold, tl) (*(short*) ((v) + (gold)))
#endif
#define MOUSE_SET_RADIO d2_SetElementValue

#if defined(REBREW_GOLD)
#define MOUSE_SCROLL_CHANGED d2_NoOp
#define MOUSE_X g_f8a674
#define MOUSE_Y g_f8a676
#define MOUSE_ACTION d2_HoveredControlId
#define MOUSE_HIT_WINDOW d2_HitWindowResult
#define MOUSE_WINDOW_ID d2_HoveredWindow
#define MOUSE_CHILD_INDEX d2_MouseChildIndex
#define MOUSE_CONTROL_ID d2_CurrentElementId
#define MOUSE_CLICK io_LeftButtonPressed
#define MOUSE_DOWN io_LeftButtonHeld
#define MOUSE_BUTTON d2_DialogButtonAction
#define MOUSE_HANDLED io_MessageBoxClickPending
#define MOUSE_FORM_ID d2_ActiveFormId
#define MOUSE_SOUND_BANK d2_MouseSoundBank
#define MOUSE_CLICK_SOUND "MausclickLinks_s_01"
#endif
#define MOUSE_ALTERNATE_SOUND "MausclickRechts_s_01"

#if defined(REBREW_GOLD)
#define MOUSE_PREVIOUS_BUTTON d2_MousePreviousButton
#define MOUSE_PRESSED_CHILD d2_MousePressedChildId
#define MOUSE_HOVERED_CONTROL tp_d2_HoveredControl
#define MOUSE_PRESSED_RECT d2_MousePressedRectId
#define MOUSE_HOVERED_RECT sv_ActiveSceneDialogId
#define MOUSE_FONT_HEIGHT d2_FontHeight
#endif

#if !defined(REBREW_GOLD)
#define MOUSE_RECT_TABLE d2_HudRectSlots
#define MOUSE_RADIO g_102cbc4
#define MOUSE_CONTROL(i) (((D2_CONTROL_TL*) d2_Controls)[i])
#define MOUSE_WINDOW(i) (((D2_WIN*) d2_Windows)[i])
#define MOUSE_CHILDREN(w) ((w).children)
#define MOUSE_CONTROL_TOGGLE(s) ((s).value_038)
#define MOUSE_CONTROL_STATE(s) ((s).value_03c)
#define MOUSE_FIELD(v, gold, tl) (*(int*) ((v) + (tl)))
#define MOUSE_DIMENSION(v, gold, tl) (*(int*) ((v) + (tl)))
#define MOUSE_SCROLL_CHANGED d2_WindowScrollChangedNoop
#define MOUSE_X (d2_MouseX)
#define MOUSE_Y (d2_MouseY)
#define MOUSE_ACTION (d2_HoveredControlId)
#define MOUSE_HIT_WINDOW (d2_HitWindowResult)
#define MOUSE_WINDOW_ID (d2_HoveredWindow)
#define MOUSE_CHILD_INDEX (d2_MouseChildIndex)
#define MOUSE_CONTROL_ID (d2_CurrentElementId)
#define MOUSE_CLICK (io_LeftButtonPressed)
#define MOUSE_DOWN (io_LeftButtonHeld)
#define MOUSE_BUTTON (d2_DialogButtonAction)
#define MOUSE_HANDLED (io_MessageBoxClickPending)
#define MOUSE_FORM_ID (he_ActivePromptActorId)
#define MOUSE_SOUND_BANK (d2_MouseSoundBank)
#define MOUSE_CLICK_SOUND ("MausclickLinks_s_01")
#define MOUSE_PREVIOUS_BUTTON (d2_MousePreviousButton)
#define MOUSE_PRESSED_CHILD (d2_MousePressedChildId)
#define MOUSE_HOVERED_CONTROL (tp_d2_HoveredControl)
#define MOUSE_PRESSED_RECT (d2_MousePressedRectId)
#define MOUSE_HOVERED_RECT (sv_ActiveSceneDialogId)
#define MOUSE_FONT_HEIGHT (d2_FontHeight)
#endif

#if defined(REBREW_GOLD)
#define HUD_RECT_SLOT GoldHudRectSlot
#endif
#define HUD_RECT_TABLE d2_HudRectSlots
#define HUD_RECT_COUNT d2_HudRectSlotCount
#define HUD_RECT_HOVERED sv_ActiveSceneDialogId

#if !defined(REBREW_GOLD)
#define HUD_RECT_SLOT D2_HUD_RECT_SLOT
#endif

typedef DISPLAY_COUNTER Pair0c;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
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

#if defined(REBREW_GOLD)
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

#endif

#if !defined(REBREW_GOLD)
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

/* SIZE 0x3cc */
typedef struct Slot_d2_UpdateMouseHoverAndScroll {
	char pad0[0x1f0];
	int win;
	char pad1f4[0x2f4 - 0x1f4];
} Slot_d2_UpdateMouseHoverAndScroll;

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

typedef struct TexDesc_d2_ShutdownOverlayState {
	int pad0;
	int w;
	int h;
	int rest[0x14];
} TexDesc_d2_ShutdownOverlayState;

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

#if defined(REBREW_GOLD)
typedef D2_CONTROL_GOLD SliderControl;

#endif

#if !defined(REBREW_GOLD)
typedef struct Slot_d2_HandleSliderInput {
	char pad0[0xc];
	char* font;
	int x;
	int y;
	int w;
	int h;
	int type;
	char pad24[0x50 - 0x24];
	Owner* owner;
	char pad54[0x74 - 0x54];
	int dirty;
	char pad78[0x8c - 0x78];
	int pos;
	int min;
	int max;
	int flags;
	int page;
	int limit;
	char pada4[0x2ec - 0xa4];
	char up;
	char down;
	char pad2ee[0x2f4 - 0x2ee];
} Slot_d2_HandleSliderInput;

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

#if defined(REBREW_GOLD)
typedef struct ComboList {
	char pad0[0x18];
	int* items;  /* +0x18 */
	short count; /* +0x1c */
} ComboList;

#endif

#if !defined(REBREW_GOLD)
typedef struct ComboList {
	char pad0[0x28];
	int* items; /* +0x28 */
	int count;  /* +0x2c */
} ComboList;

#endif

#if defined(REBREW_GOLD)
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

#endif

#if !defined(REBREW_GOLD)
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

#if defined(REBREW_GOLD)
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

#endif

#if !defined(REBREW_GOLD)
typedef struct List0474cf0 {
#if defined(REBREW_GOLD)
	char pad0[0x18];
	int* ids;
	short count;
#else
	char pad0[0x28];
	int* ids;
	int count;
#endif
} List0474cf0;

typedef struct Item0474cf0 {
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
} Item0474cf0;

typedef struct Pair0474cf0 {
	int count;
	Item0474cf0* item;
} Pair0474cf0;

typedef struct Slot0474cf0 {
	char pad0[0xc];
	Item0474cf0* item;
	char pad10[0x2c];
	int active;
	List0474cf0* list;
	char pad44[0x2b0];
} Slot0474cf0;

#endif

#if defined(REBREW_GOLD)
typedef struct {
	short a;
	short b;
	short c;
	short d;
	int pad8;
	int used;
} MouseRect;

#endif

#if !defined(REBREW_GOLD)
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

#if defined(REBREW_GOLD)
extern char io_LastKeyScancode[];
void d2_PositionControl(short x, short y, int id);
int d2_CreateElement(short x, short y, int type);
#endif
void d2_SetMouseTooltip(char* text);

#if defined(REBREW_GOLD)
int d2_MeasureTextWidth(const char* text, int font);
extern int d2_HeadlineGoldBigResourceId;
extern int tp_d2_SelectedControl;
#endif
extern int d2_ActiveDragState;
extern int d2_SavedMouseBottomBound;
extern int d2_SavedMouseTopBound;
extern int d2_ActiveButtonLatch;
extern int d2_ActiveControlMaxLen;
extern int d2_ActiveControlIdleState;
extern int d2_ActiveSliderOffsetY;
extern int d2_ComboCycleIndex;
extern int d2_EditCursorPosX;
extern int d2_EditCursorPosY;

#if !defined(REBREW_GOLD)
extern void d2_PositionControl(int x, int y, int slot);
extern void d2_SetFieldTextId(int a, int b);
extern int d2_MeasureTextWidth(void* p, int a);
#endif
extern int d2_ExtraSymbolsResourceId;

#if defined(REBREW_GOLD)
extern int g_6ed9d4;
extern int g_6f045c;
extern int g_6f0458;
extern char* g_6ed9cc;
extern unsigned char g_6ed9d0;
#endif
extern int d2_MouseCursorResourceId;

#if defined(REBREW_GOLD)
extern char* g_6ed918;
extern int g_f8f084;
extern unsigned char g_6ed98c;
int d2_LockSurface(char*);
#endif
void d2_SetClipRect(int, int, int, int);

#if defined(REBREW_GOLD)
int d2_DrawSpriteFromSet(int, int, int, char*, unsigned char);
int d2_UnlockSurface(void*);
int d2_SelectFont(int);
int d2_DrawWordWrappedText(int, int, int, int, char*, char*, int);
#endif

#if !defined(REBREW_GOLD)
extern char* d2_CursorShapeBank;
extern Anim_100e7a0 d2_AnimationSlots[0x30];
void d2_DrawSpriteFromSet(int, int, Ctx*, int, int);
void d2_SelectFont(int);
void d2_DrawWordWrappedText(int, int, int, int, Ctx*, char*, int);
#endif
int d2_FindResourceByName(const char* name);

#if defined(REBREW_GOLD)
extern void* d2_CursorShapeBank;
#endif
int d2_AllocAnimationSlot(short x, short y, void* img, int a4);
extern int d2_HoveredControlId;
extern int d2_HoverPreviousControlId;

#if defined(REBREW_GOLD)
extern short g_f8a674;
extern short g_f8a676;
extern int g_14673a8;
#endif
extern int d2_HoverLatchedFlag;
extern int d2_HoverStartTime;

#if defined(REBREW_GOLD)
extern int g_6333d0;
#endif
extern int d2_HoverPendingFlag;

#if defined(REBREW_GOLD)
extern short d2_HoverPreviousX;
extern short d2_HoverPreviousY;
extern int tp_d2_GoldSelectedControl;
#endif
extern int d2_HoverWheelWindow;

#if defined(REBREW_GOLD)
extern Control* d2_GoldControlTable;
#endif

#if !defined(REBREW_GOLD)
extern volatile int tb_AnimationTicks;
extern int d2_HoverPreviousX;
extern int d2_HoverPreviousY;
#endif
extern void* d2_OverlayCursorSurface;
extern TexSlot d2_OverlayTexSlots[3];
extern TexSlot d2_OverlayLargeTexSlot;

#if defined(REBREW_GOLD)
int d2_CreateSurface(int* descriptor, int flags);
#endif

#if !defined(REBREW_GOLD)
void* d2_CreateSurface(TexDesc* d, int fmt);
#endif
void d2_ReleaseSurface(void* p);

#if defined(REBREW_GOLD)
extern int d2_GoldSavedMouseBottomBound;
extern int d2_GoldSavedMouseTopBound;
#endif
extern int d2_SliderCaptureX;
extern int d2_SliderCaptureY;

#if defined(REBREW_GOLD)
int d2_GetResourceBankEntry(int bank, unsigned int index);
#endif

#if !defined(REBREW_GOLD)
Glyph* d2_GetBankEntry(char* font, int c);
#endif

#if defined(REBREW_GOLD)
extern char io_ShiftKeyDown[];
extern char g_14681f6;
extern int g_f8ab68;
#endif

#if !defined(REBREW_GOLD)
extern unsigned char io_ShiftKeyDown;
#endif
extern int d2_SliderDragStartValue;
/* 0x006ed9c4 */
extern int d2_SliderDragStartMouseX;
/* 0x006ed9e8 */
extern int d2_SliderDragStartMouseY;
extern char d2_MouseRects[];
extern int d2_MouseChildIndex;
extern int d2_HitWindowResult;

#if defined(REBREW_GOLD)
extern char* d2_MouseSoundBank;
#endif
extern int d2_MousePreviousButton;
extern int d2_MousePressedChildId;
extern int tp_d2_HoveredControl;

#if defined(REBREW_GOLD)
extern int d2_ActiveFormId;
void d2_NoOp(int);
int d2_UpdateSelectedControl(void);
SOUND_VOICE* sb_PlayVoice(char* bank, const char* name, int loop, int pan, int vol, int a, int b);
extern D2_RADIO_GROUP g_00fa5aa4[8];
#endif

#if !defined(REBREW_GOLD)
extern D2_RADIO_GROUP g_102cbc4[8];
extern D2_HUD_RECT_SLOT d2_HudRectSlots[];
extern int d2_MouseSoundBank;
void sb_PlayVoice(int handle, char* text, int a, int b, int c, int d, int e);
void d2_WindowScrollChangedNoop(int index);
#endif
extern int d2_HudRectSlotCount;

#if defined(REBREW_GOLD)
extern GoldHudRectSlot d2_HudRectSlots[];
#endif

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
char str_ellipsis[4] = "...";
#endif
int d2_OverlayAnimSlotId = -1;

#if defined(REBREW_GOLD)
int d2_TextCursorOffsetY = -7;
#endif
int d2_MousePressedRectId = -1;
int sv_ActiveSceneDialogId = -1;

#if defined(REBREW_GOLD)
int d2_GoldHoverAnchorX = -1;
int d2_GoldHoverAnchorY = -1;
int d2_GoldSelectionHoverAnchorY = -1;
#endif

#if !defined(REBREW_GOLD)
int d2_HoverTextEnabled = 1;
int d2_HoverAnchorX = -1;
int d2_HoverAnchorY = -1;
int g_67d8e8 = -1;
#endif
int d2_TextCaretElementId = -1;

#if defined(REBREW_GOLD)
int d2_DraggedSliderId = -1;
#endif
int d2_SliderDragStartValue = 0;
int sv_HoverHighlightEnabled = 0;

#if defined(REBREW_GOLD)
void* d2_CursorShapeBank = 0;
#endif

#if !defined(REBREW_GOLD)
char* d2_CursorShapeBank = 0;
#endif
short d2_CursorStateId = 0;
int d2_SuppressOverlay = 0;

#if defined(REBREW_GOLD)
int tp_d2_GoldSelectedControl = 0;
#endif

#if !defined(REBREW_GOLD)
int tp_d2_SelectedControl = 0;
#endif
int d2_HoverPendingFlag = 0;
int d2_SliderDragStartMouseX = 0;
int d2_SliderDragStartMouseY = 0;
int d2_ActiveButtonLatch = 0;
int d2_ActiveDragState = 0;

#if defined(REBREW_GOLD)
short d2_HoverPreviousX;
#endif

#if !defined(REBREW_GOLD)
int d2_HoverPreviousX;
#endif

#if defined(REBREW_GOLD)
short d2_HoverPreviousY;
#endif

#if !defined(REBREW_GOLD)
int d2_HoverPreviousY;
#endif
int d2_HoverStartTime;
int d2_ComboCycleIndex;
int d2_MousePressedChildId;
int d2_ActiveSliderOffsetY;

#if defined(REBREW_GOLD)
int d2_GoldSavedMouseBottomBound;
#endif

#if !defined(REBREW_GOLD)
int d2_SavedMouseBottomBound;
#endif
int d2_DialogButtonAction;

#if defined(REBREW_GOLD)
int d2_GoldSavedMouseTopBound;
#endif

#if !defined(REBREW_GOLD)
int d2_SavedMouseTopBound;
#endif
int tp_d2_HoveredControl;
int d2_MouseX;
int d2_MouseY;

#if !defined(REBREW_GOLD)
D2_HUD_RECT_SLOT d2_HudRectSlots[64];
#endif
int d2_MouseChildIndex;
int d2_HudRectSlotCount;
TexSlot d2_OverlayLargeTexSlot;
int d2_MousePreviousButton;
TexSlot d2_OverlayTexSlots[3];

#if defined(REBREW_GOLD)
int d2_ActiveFormId;
#endif

#if !defined(REBREW_GOLD)
int he_ActivePromptActorId;
#endif
int d2_HoverLatchedFlag;
int d2_HoveredControlId;
int d2_HoveredWindow;
int d2_EditCursorPosX;
int d2_EditCursorPosY;
void* d2_OverlayCursorSurface;
char d2_HoverTextBuffer[128];
int d2_ActiveControlMaxLen;
int d2_HoverPreviousControlId;
int d2_ActiveControlIdleState;
DISPLAY_COUNTER d2_DisplayCounters[6];

#if defined(REBREW_GOLD)
#if !defined(REBREW_GOLD)
#define io_LastKeyScancode (*(char (*)[1]) & io_LastKeyScancode)
#endif
/* ADDRESS: GOLD 0x00476b60 */
/* ADDRESS: GOLDDE 0x00476b70 */
void d2_ResetSelectionAndInput(void)
{
	d2_DialogButtonAction = 0xffffffff;
	io_ClearInputState();
	io_LastKeyScancode[0] = 0;
}
#if !defined(REBREW_GOLD)
#undef io_LastKeyScancode
#endif

#endif

#if !defined(REBREW_GOLD)
#if !defined(REBREW_GOLD)
#define io_LastKeyScancode (*(char (*)[1]) & io_LastKeyScancode)
#endif
/* ADDRESS: GOLDTL 0x00473660 */
/* ADDRESS: GOLDDETL 0x004663c0 */
void d2_ResetSelectionAndInput(void)
{
	*&d2_DialogButtonAction = 0xffffffff;
	io_ClearInputState();
	*(char*) &io_LastKeyScancode = 0;
}
#if !defined(REBREW_GOLD)
#undef io_LastKeyScancode
#endif

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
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

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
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

#if defined(REBREW_GOLD)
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

	if (g_6ed9d4 != 0) {
		return;
	}
	had_surface = *(int*) (obj + 0x34);
	if (had_surface == 0 && d2_LockSurface(obj) == 0) {
		return;
	}
	old_x = g_6f0458;
	old_y = g_6f045c;
	old_width = d2_ClipRight;
	old_height = d2_ClipBottom;
	d2_SetClipRect(0, 0, *(int*) (obj + 4), *(int*) (obj + 8));
	if (d2_OverlayAnimSlotId == -1) {
		d2_DrawSpriteFromSet(x, y, (int) obj, g_6ed9cc, g_6ed9d0);
	}
	else {
		d2_AnimationSlots[d2_OverlayAnimSlotId].x = x;
		d2_AnimationSlots[d2_OverlayAnimSlotId].y = y;
		d2_DrawAnimSlotFrame(d2_OverlayAnimSlotId, (int) obj);
	}
	old_font = d2_CurrentFont;
	d2_SelectFont(d2_DefaultFontId + 1);
	index = 0;
	cur = (char*) d2_DisplayCounters;
	for (;;) {
		entry = (int*) cur;
		if (*entry != -1) {
			px = x + *(short*) (g_6ed918 + d2_MouseCursorResourceId * 84 + 80) + index % 3 * 26;
			py = (g_f8f084 + 26) * (index / 3) + y;
			resource = (char*) d2_GetResourceData(*entry);
			if (d2_DrawOrMeasureSpriteFrame(px, py, obj, resource, g_6ed98c, -2, 0)) {
				font = entry[1];
				if (*entry >= 0xdf && *entry < 0x3bb) {
					if (font != -1) {
						sprintf(label, "%i", font);
					}
					else {
						char* src;
						char* s;
						char c;
						src = txt_TextEntries[215];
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
				d2_DrawWordWrappedText(px - 8, py + 24, 40, g_f8f084, obj, label, 8);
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
	d2_SetClipRect(old_x, old_y, old_width, old_height);
	if (had_surface == 0) {
		d2_UnlockSurface(obj);
	}
}

#endif

#if !defined(REBREW_GOLD)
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
	d2_SetClipRect(0, 0, c->w, c->h);
	if (d2_OverlayAnimSlotId == -1) {
		d2_DrawSpriteFromSet(x, y, c, (*(int*) &d2_CursorShapeBank), (*(int*) &d2_CursorStateId) & 0xffff);
	}
	else {
		((Slot*) d2_AnimationSlots)[d2_OverlayAnimSlotId].x = x;
		((Slot*) d2_AnimationSlots)[d2_OverlayAnimSlotId].y = y;
		d2_DrawAnimationSlot(d2_OverlayAnimSlotId, c);
	}
	old = d2_CurrentFont;
	d2_SelectFont(d2_DefaultFontId + 1);
	k = 0;
	for (i = 0; i < 6; i++) {
		p = &((Item*) d2_DisplayCounters)[i];
		if (p->id != -1) {
			px = x + ((Cls*) d2_FileObjTable)[d2_MouseCursorResourceId].x50 + k % 3 * 0x1a;
			py = (d2_FontHeight + 0x1a) * (k / 3) + y;
			h = d2_GetResourceData(p->id);
			if (d2_DrawScaledSpriteQuad(px, py, c, h, d2_ResourceOffset, 0.5f, 0)) {
				v = p->value;
				id = p->id;
				if (id >= 0xdf && id < 0x3bb) {
					if (v != -1) {
						sprintf(buf, "%i", v);
					}
					else {
						strcpy(buf, txt_TextEntries[215]);
					}
				}
				else {
					sprintf(buf, "%i", v);
				}
				d2_DrawWordWrappedText(px - 8, py + 0x18, 0x28, d2_FontHeight, c, buf, 8);
			}
			k++;
		}
	}
	d2_SelectFont(old);
	d2_SetClipRect(x0, y0, x1, y1);
}

#endif
#if defined(REBREW_GOLD)
#define d2_GetResourceData ((int (*)(int)) d2_GetResourceData)
#endif
#if defined(REBREW_GOLD)
#define d2_DrawSpriteGridSlot ((void (*)(int, int, int, int, int)) d2_DrawSpriteGridSlot)
#endif
#if !defined(REBREW_GOLD)
#define d2_GetResourceData ((char* (*)(int) ) d2_GetResourceData)
#endif
#if !defined(REBREW_GOLD)
#define d2_DrawCursorAndCounters ((void (*)(int, int, int, int, int)) d2_DrawCursorAndCounters)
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
	px = CURSOR_X + x;
	py = CURSOR_Y + y;
	if (!CURSOR_BANK) {
		CURSOR_BANK = (char*) d2_GetResourceData(d2_FindResourceByName(CURSOR_BANK_NAME));
	}
	if (CURSOR_MODE) {
		px--;
		py++;
		a = 7;
		b = 5;
	}
	CURSOR_DRAW(CURSOR_SURFACE, px, py, a, b);
	return 1;
}
#if !defined(REBREW_GOLD)
#undef d2_DrawCursorAndCounters
#endif
#if !defined(REBREW_GOLD)
#undef d2_GetResourceData
#endif
#if defined(REBREW_GOLD)
#undef d2_DrawSpriteGridSlot
#endif
#if defined(REBREW_GOLD)
#undef d2_GetResourceData
#endif

/* ADDRESS: GOLDTL 0x00473a90 */
/* ADDRESS: GOLDDETL 0x00466790 */
/* ADDRESS: GOLDDE 0x00476f80 */
void d2_SetOverlayAnimation(int unused_arg, int resource_id)
{
	if (resource_id) {
		if (d2_OverlayAnimSlotId != -1) {
			d2_ClearAnimationSlot(d2_OverlayAnimSlotId);
			d2_OverlayAnimSlotId = -1;
		}
		d2_OverlayAnimSlotId = d2_AllocAnimationSlot(d2_MouseX, d2_MouseY, d2_GetResourceData(resource_id), 0);
	}
	else {
		if (d2_OverlayAnimSlotId != -1) {
			d2_ClearAnimationSlot(d2_OverlayAnimSlotId);
			d2_OverlayAnimSlotId = -1;
		}
		d2_CursorStateId = 0;
	}
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_Windows (*(Win(*)[1]) d2_Windows)
#endif
#if !defined(REBREW_GOLD)
#define d2_SelectFont ((char* (*)(int) ) d2_SelectFont)
#endif
/* ADDRESS: GOLD 0x00476ff0 */
/* ADDRESS: GOLDDE 0x00477000 */
void d2_UpdateMouseHoverAndScroll(void)
{
	register int ay;
	int sel;
	Win* w;
	int d;
	int i;

	sel = -1;
	if (d2_HoveredControlId != d2_HoverPreviousControlId || g_f8a674 < d2_GoldHoverAnchorX - 5 ||
		g_f8a676 < (ay = d2_GoldHoverAnchorY) - 5 || g_f8a674 > d2_GoldHoverAnchorX + 5 || g_f8a676 > ay + 5 ||
		io_LeftButtonHeld != 0) {
		d2_HoverLatchedFlag = -1;
		d2_HoverStartTime = g_6333d0;
		d2_HoverPendingFlag = 0;
		d2_GoldHoverAnchorX = g_f8a674;
		d2_GoldHoverAnchorY = g_f8a676;
	}
	if (d2_HoverLatchedFlag == -1) {
		if (d2_HoveredControlId == -1 || g_14673a8 == 0) {
			goto done;
		}
		d2_HoverLatchedFlag = d2_HoveredControlId;
		d2_GoldHoverAnchorX = g_f8a674;
		d2_GoldHoverAnchorY = g_f8a676;
		d2_HoverPendingFlag = 1;
	}
	else if (d2_HoverPendingFlag == 0) {
		goto done;
	}
	if (g_14673a8 == 0) {
		d2_HoverLatchedFlag = -1;
		d2_HoverStartTime = g_6333d0;
		d2_GoldHoverAnchorX = g_f8a674;
		d2_GoldHoverAnchorY = g_f8a676;
		d2_HoverPendingFlag = 0;
		io_ClearInputButtonFlags(0x10);
	}
done:
	d2_HoverPreviousControlId = d2_HoveredControlId;
	d2_HoverPreviousX = g_f8a674;
	d2_HoverPreviousY = g_f8a676;
	if (d2_CurrentFont != -1) {
		sel = d2_CurrentFont;
	}
	for (i = 0; i < 0x60; i++) {
		if ((d2_Windows[i].window_flags & 0x200) != 0 && d2_Windows[i].active == 1 && d2_Windows[i].font != 0) {
			d2_SelectFont(d2_Windows[i].font);
		}
	}
	if (d2_HoveredWindow != -1 && (w = &d2_Windows[d2_HoveredWindow]) != 0 && io_LeftButtonHeld != 0 &&
		w->up_btn != -1 && w->down_btn != -1 && tp_d2_GoldSelectedControl == 0) {
		if (d2_CurrentElementId == w->up_btn) {
			w = &d2_Windows[d2_GoldControlTable[w->up_btn].value_1e0];
			if (w->scroll == w->scroll_limit || w->scroll == 0) {
				d = w->step;
				d2_ScrollWindow(0, d, w->id);
			}
		}
		else if (d2_CurrentElementId == w->down_btn) {
			w = &d2_Windows[d2_GoldControlTable[w->down_btn].value_1e0];
			if (w->scroll == w->scroll_limit || w->scroll == 0) {
				d = -w->step;
				d2_ScrollWindow(0, d, w->id);
			}
		}
	}
	if (d2_HoverWheelWindow != -1 && (w = &d2_Windows[d2_HoverWheelWindow]) != 0 &&
		io_MouseWheelDown - io_MouseWheelUp != 0 && (d = w->step) != 0 && tp_d2_GoldSelectedControl == 0) {
		if (io_MouseWheelDown != 0) {
			d2_ScrollWindow(0, -d, w->id);
		}
		else if (io_MouseWheelUp != 0) {
			d2_ScrollWindow(0, d, w->id);
		}
	}
	if (sel != -1) {
		d2_SelectFont(sel);
	}
}
#if !defined(REBREW_GOLD)
#undef d2_SelectFont
#endif
#if defined(REBREW_GOLD)
#undef d2_Windows
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_Windows (*(Win(*)[1]) d2_Windows)
#endif
#if !defined(REBREW_GOLD)
#define d2_SelectFont ((char* (*)(int) ) d2_SelectFont)
#endif
/* ADDRESS: GOLDDETL 0x00466810 */
void d2_UpdateMouseHoverAndScroll(void)
{
	int sel;
	int btn;
	Win* w;
	int d;
	int i;

	btn = io_MiddleButtonHeld;
	sel = -1;
	if (HOVER_CURRENT != HOVER_PREVIOUS || HOVER_MOUSE_X < HOVER_ANCHOR_X - 5 || HOVER_MOUSE_Y < HOVER_ANCHOR_Y - 5 ||
		HOVER_MOUSE_X > HOVER_ANCHOR_X + 5 || HOVER_MOUSE_Y > HOVER_ANCHOR_Y + 5 || HOVER_MODE != 0) {
		HOVER_LATCHED = -1;
		HOVER_TIME = HOVER_TICK;
		HOVER_ANCHOR_X = HOVER_MOUSE_X;
		HOVER_ANCHOR_Y = HOVER_MOUSE_Y;
		HOVER_PENDING = 0;
	}
	if (HOVER_LATCHED == -1) {
		if (HOVER_CURRENT == -1 || HOVER_BUTTON == 0) {
			goto done;
		}
		HOVER_LATCHED = HOVER_CURRENT;
		HOVER_ANCHOR_X = HOVER_MOUSE_X;
		HOVER_ANCHOR_Y = HOVER_MOUSE_Y;
		HOVER_PENDING = 1;
	}
	else if (HOVER_PENDING == 0) {
		goto done;
	}
	if (HOVER_BUTTON == 0) {
		HOVER_LATCHED = -1;
		HOVER_TIME = HOVER_TICK;
		HOVER_ANCHOR_X = HOVER_MOUSE_X;
		HOVER_ANCHOR_Y = HOVER_MOUSE_Y;
		HOVER_PENDING = 0;
		HOVER_CLEAR_BUTTON(0x10);
	}
done:
	HOVER_PREVIOUS_X = HOVER_MOUSE_X;
	HOVER_PREVIOUS = HOVER_CURRENT;
	HOVER_PREVIOUS_Y = HOVER_MOUSE_Y;
	if (HOVER_FONT != -1) {
		sel = HOVER_FONT;
	}
	for (i = 0; i < 0x60; i++) {
		if ((HOVER_WINDOW_STYLE(&HOVER_WINDOW(i)) & 0x200) != 0 && HOVER_WINDOW_ACTIVE(&HOVER_WINDOW(i)) == 1 &&
			HOVER_WINDOW_TIP(&HOVER_WINDOW(i)) != 0) {
			HOVER_SELECT_FONT(HOVER_WINDOW_TIP(&HOVER_WINDOW(i)));
		}
	}
	if (HOVER_ACTIVE_WINDOW != -1 && (w = &HOVER_WINDOW(HOVER_ACTIVE_WINDOW)) != 0 && HOVER_MODE != 0 &&
		HOVER_UP(w) != -1 && HOVER_DOWN(w) != -1 && HOVER_SELECTION == 0) {
		if (HOVER_ELEMENT == HOVER_UP(w)) {
			w = &HOVER_WINDOW(HOVER_CONTROL_WINDOW(HOVER_UP(w)));
			if (HOVER_SCROLL(w) == HOVER_SCROLL_LIMIT(w) || HOVER_SCROLL(w) == 0) {
				d = w->step;
				d2_ScrollWindow(0, d, HOVER_WINDOW_ID(w));
			}
		}
		else if (HOVER_ELEMENT == HOVER_DOWN(w)) {
			w = &HOVER_WINDOW(HOVER_CONTROL_WINDOW(HOVER_DOWN(w)));
			if (HOVER_SCROLL(w) == HOVER_SCROLL_LIMIT(w) || HOVER_SCROLL(w) == 0) {
				d = -w->step;
				d2_ScrollWindow(0, d, HOVER_WINDOW_ID(w));
			}
		}
	}
	if (HOVER_WHEEL_WINDOW != -1 && (w = &HOVER_WINDOW(HOVER_WHEEL_WINDOW)) != 0 &&
		HOVER_WHEEL_DOWN - HOVER_WHEEL_UP != 0 && (d = w->step) != 0 && HOVER_SELECTION == 0) {
		if (HOVER_WHEEL_DOWN != 0) {
			d2_ScrollWindow(0, -d, HOVER_WINDOW_ID(w));
		}
		else if (HOVER_WHEEL_UP != 0) {
			d2_ScrollWindow(0, d, HOVER_WINDOW_ID(w));
		}
	}
	if (sel != -1) {
		HOVER_SELECT_FONT(sel);
	}
}
#if !defined(REBREW_GOLD)
#undef d2_SelectFont
#endif
#if defined(REBREW_GOLD)
#undef d2_Windows
#endif

#endif
#if defined(REBREW_GOLD)
#define d2_CursorShapeBank (*(char**) &d2_CursorShapeBank)
#endif
/* ADDRESS: GOLDTL 0x00473df0 */
/* ADDRESS: GOLDDETL 0x00466af0 */
/* ADDRESS: GOLDDE 0x00477320 */
void d2_InitOverlayState(void)
{
	TexDesc d;
	int i;

	OVERLAY_BANK = 0;
	OVERLAY_CURSOR_STATE = 0;
#if defined(REBREW_GOLD)
	d2_TextCursorOffsetY = (d2_HeadlineGoldBigResourceId == d2_ExtraSymbolsResourceId) ? -7 : 0;
#endif
	memset(&d, 0, sizeof(d));
	d.w = 0x40;
	d.h = 0x40;
	OVERLAY_CURSOR_SURFACE = OVERLAY_CREATE(&d, 1);
	for (i = 0; i < 3; i++) {
		memset(&d, 0, sizeof(d));
		OVERLAY_SLOTS[i].a = -1;
		OVERLAY_SLOTS[i].b = -1;
		d.w = 0x80;
		d.h = 0x80;
		OVERLAY_SLOTS[i].tex = OVERLAY_CREATE(&d, 3);
	}
	memset(&d, 0, sizeof(d));
	OVERLAY_LARGE_SLOT.a = -1;
	OVERLAY_LARGE_SLOT.b = -1;
	d.w = 0x100;
	d.h = 0x100;
	OVERLAY_LARGE_SLOT.tex = OVERLAY_CREATE(&d, 3);
	for (i = 0; i < 6; i++) {
		((Tag*) d2_DisplayCounters)[i].id = -1;
		((Tag*) d2_DisplayCounters)[i].val = 0;
	}
}
#if defined(REBREW_GOLD)
#undef d2_CursorShapeBank
#endif

/* ADDRESS: GOLD 0x00477410 */
/* ADDRESS: GOLDTL 0x00473ed0 */
/* ADDRESS: GOLDDETL 0x00466bd0 */
/* ADDRESS: GOLDDE 0x00477420 */
void d2_ShutdownOverlayState(void)
{
	int i;

	if (d2_OverlayCursorSurface) {
		d2_ReleaseSurface(d2_OverlayCursorSurface);
		d2_OverlayCursorSurface = 0;
	}
	for (i = 0; i < 3; i++) {
		if (d2_OverlayTexSlots[i].tex) {
			d2_ReleaseSurface(d2_OverlayTexSlots[i].tex);
			d2_OverlayTexSlots[i].tex = 0;
			d2_OverlayTexSlots[i].a = -1;
			d2_OverlayTexSlots[i].b = -1;
		}
	}
	d2_ReleaseSurface(d2_OverlayLargeTexSlot.tex);
	d2_OverlayLargeTexSlot.a = -1;
	d2_OverlayLargeTexSlot.b = -1;
	d2_OverlayLargeTexSlot.tex = 0;
}

/* ADDRESS: GOLDTL 0x00473f50 */
/* ADDRESS: GOLDDETL 0x00466c50 */
/* ADDRESS: GOLDDE 0x004774a0 */
void d2_UpdateSpinValue(Spin* p, int v, int a3, int a4)
{
	int step;

	step = d2_GetValueStep((char*) p);
	p->value = v - step * ((a4 - a3) / 4);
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

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00477520 */
/* ADDRESS: GOLDDE 0x00477530 */
void d2_ResetSelectedControl(void)
{
	int control_index;

	if (((void*) tp_d2_GoldSelectedControl) != 0) {
		control_index = *(int*) ((char*) ((void*) tp_d2_GoldSelectedControl) + 0x134);
		*(int*) (((char*) d2_GoldControlTable) + control_index * 187 * 4 + 0x2c) = 0;
		(*(void**) &tp_d2_GoldSelectedControl) = 0;
		if (d2_GoldSelectionHoverAnchorY != -1) {
			d2_GoldSelectionHoverAnchorY = -1;
			io_MouseBottomBound = d2_GoldSavedMouseBottomBound;
			io_MouseTopBound = d2_GoldSavedMouseTopBound;
		}
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00473fe0 */
/* ADDRESS: GOLDDETL 0x00466ce0 */
void d2_ClearSelectedControl(void)
{
	if ((*(char**) &tp_d2_SelectedControl) != 0) {
		((D2_CONTROL_TL*) d2_Controls)[*(int*) ((*(char**) &tp_d2_SelectedControl) + 0x134)].value_03c = 0;
		(*(char**) &tp_d2_SelectedControl) = 0;
		if (g_67d8e8 != -1) {
			g_67d8e8 = -1;
			io_MouseBottomBound = d2_SavedMouseBottomBound;
			io_MouseTopBound = d2_SavedMouseTopBound;
		}
	}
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
	SliderControl* s;
	char* font;
	Glyph* bar;
	int mx;
	int max;
#if defined(REBREW_GOLD)
	int held;

	held = SLIDER_DRAG;
	if (held && d2_DraggedSliderId != -1) {
		SLIDER_SELECTED = d2_DraggedSliderId;
	}
	else {
		d2_DraggedSliderId = -1;
	}
#endif
	if (SLIDER_SELECTED == -1) {
		return;
	}
	s = &SLIDER_CONTROL(SLIDER_SELECTED);
	if (s->kind != 0x45 || (SLIDER_VALUE(s, 0x88, value_098) & 0x40) != 0) {
		return;
	}
	if (SLIDER_OWNER(s) != 0 && SLIDER_OWNER(s)->captured != 0) {
		mx = SLIDER_CAPTURE_X;
		my = SLIDER_CAPTURE_Y;
	}
	else {
		mx = SLIDER_MOUSE_X;
		my = SLIDER_MOUSE_Y;
	}
#if defined(REBREW_GOLD)
	if (held != 0) {
#else
	if (SLIDER_DRAG != 0) {
#endif
		font = (*(char**) &s->data);
		g = SLIDER_ENTRY(font, 0);
		SLIDER_ENTRY(font, 1);
		SLIDER_ENTRY(font, 3);
		bar = SLIDER_ENTRY(font, 6);
		s = &SLIDER_CONTROL(SLIDER_SELECTED);
		flags = SLIDER_VALUE(s, 0x88, value_098);
		max = SLIDER_VALUE(s, 0x84, value_094);
		min = SLIDER_VALUE(s, 0x80, value_090);
		page = SLIDER_VALUE(s, 0x8c, value_09c);
		limit = SLIDER_VALUE(s, 0x90, value_0a0);
		range = max - min;
#if defined(REBREW_GOLD)
		d2_DraggedSliderId = SLIDER_SELECTED;
#endif
		if (SLIDER_DRAG_ALLOWED) {
#if defined(REBREW_GOLD)
			if ((flags & 2) != 0 && mx > s->x + bar->w && mx < s->width - bar->w + s->x) {
				pos = ((mx - g->w - s->x) * ((double) range / page) + min + 0.5);
			}
			else if (
				(flags & 1) != 0 && my > SLIDER_CONTROL(SLIDER_SELECTED).y + bar->h &&
				my < SLIDER_CONTROL(SLIDER_SELECTED).y + SLIDER_CONTROL(SLIDER_SELECTED).height - bar->h
			) {
				pos =
					((SLIDER_CONTROL(SLIDER_SELECTED).y + SLIDER_CONTROL(SLIDER_SELECTED).height - g->h - my) *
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
			SLIDER_DIRTY(s) = 1;
			SLIDER_VALUE(&SLIDER_CONTROL(SLIDER_SELECTED), 0x7c, value_08c) = pos;
		}
	}
#if defined(REBREW_GOLD)
keyboard:;
#endif
	if (SLIDER_STEP_ON != 0 ||
		(SLIDER_STEP_LARGE != 0 && SLIDER_VALUE(&SLIDER_CONTROL(SLIDER_SELECTED), 0x84, value_094) >= 100)) {
		s = &SLIDER_CONTROL(SLIDER_SELECTED);
		pos = SLIDER_VALUE(s, 0x7c, value_08c);
		max = SLIDER_VALUE(s, 0x84, value_094);
		min = SLIDER_VALUE(s, 0x80, value_090);
#if defined(REBREW_GOLD)
		if ((flags & 2) != 0) {
			if (SLIDER_UP(s) != 0) {
				pos--;
			}
			else if (SLIDER_DOWN(s) != 0) {
				pos++;
			}
		}
		else {
			if (SLIDER_UP(s) != 0) {
				pos++;
			}
			else if (SLIDER_DOWN(s) != 0) {
				pos--;
			}
		}
#else
		if (SLIDER_UP(s) != 0) {
			pos--;
		}
		else if (SLIDER_DOWN(s) != 0) {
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
		SLIDER_DIRTY(s) = 1;
		SLIDER_VALUE(&SLIDER_CONTROL(SLIDER_SELECTED), 0x7c, value_08c) = pos;
	}
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define io_LastKeyScancode (*(char*) io_LastKeyScancode)
#endif
#if !defined(REBREW_GOLD)
#define d2_MeasureTextWidth ((int (*)(char*, int)) d2_MeasureTextWidth)
#endif
/* ADDRESS: GOLD 0x00477580 */
void d2_HandleTextInput(void)
{
	int saved;

	saved = io_CursorYGold;
	if (io_LastKeyScancode == 0) {
		return;
	}
	switch ((unsigned char) io_LastKeyScancode) {
	case 14: {
		int len;

		len = strlen((*(Combo**) &tp_d2_SelectedControl)->text);
		if (len > 0) {
			((char*) (*(Combo**) &tp_d2_SelectedControl))[len + 0x2b] = 0;
		}
		io_LastKeyScancode = 0;
		goto common_tail;
	}
	case 28:
		((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 0;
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
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_NUMERIC_ENTRY) {
			(*(Combo**) &tp_d2_SelectedControl)->text_len = atoi((*(Combo**) &tp_d2_SelectedControl)->text);
		}
		d2_EditCursorPosX = d2_MeasureTextWidth(
								(*(Combo**) &tp_d2_SelectedControl)->text,
								(*(Combo**) &tp_d2_SelectedControl)->text_px
							) +
							(*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset;
		if (d2_TextCaretElementId != -1) {
			d2_PositionControl(d2_EditCursorPosX, d2_EditCursorPosY - 7, d2_TextCaretElementId);
		}
		return;
	case 15: {
		ComboList* list;
		int i;

		list = (ComboList*) *(int*) (&((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].parent);
		if (g_14681f6 == 0 && io_ShiftKeyDown[0] == 0) {
			if (d2_ComboCycleIndex >= list->count - 1) {
				d2_ComboCycleIndex = -1;
			}
			for (i = d2_ComboCycleIndex + 1; i < list->count; i++) {
				if (((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].kind == 0x41 &&
					((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].D2_CTRL_HIDDEN == 0) {
					d2_ComboCycleIndex = i;
					((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 0;
					(*(Combo**) &tp_d2_SelectedControl) =
						(Combo*) *(int*) (&((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].data);
					((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 1;
					d2_ActiveSliderOffsetY = io_MouseBottomBound - saved;
					d2_ActiveControlMaxLen = (*(Combo**) &tp_d2_SelectedControl)->text_len;
					g_f8ab68 = 0;
					break;
				}
			}
		}
		else {
			if (d2_ComboCycleIndex == 0) {
				d2_ComboCycleIndex = list->count;
			}
			for (i = d2_ComboCycleIndex - 1; i >= 0; i--) {
				if (((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].kind == 0x41 &&
					((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].D2_CTRL_HIDDEN == 0) {
					d2_ComboCycleIndex = i;
					((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 0;
					(*(Combo**) &tp_d2_SelectedControl) =
						(Combo*) *(int*) (&((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].data);
					((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 1;
					d2_ActiveSliderOffsetY = io_MouseBottomBound - saved;
					d2_ActiveControlMaxLen = (*(Combo**) &tp_d2_SelectedControl)->text_len;
					g_f8ab68 = 0;
					break;
				}
			}
		}
		if (d2_TextCaretElementId != -1) {
			d2_DestroyElement(d2_TextCaretElementId);
			d2_TextCaretElementId = -1;
		}
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_TEXT_ENTRY) {
			d2_EditCursorPosX = d2_MeasureTextWidth(
									(*(Combo**) &tp_d2_SelectedControl)->text,
									(*(Combo**) &tp_d2_SelectedControl)->text_px
								) +
								(*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset;
			d2_EditCursorPosY = (*(Combo**) &tp_d2_SelectedControl)->caret_y;
			if (d2_TextCaretElementId == -1) {
				d2_TextCaretElementId = d2_CreateElement(
					d2_EditCursorPosX,
					d2_EditCursorPosY - 7,
					d2_ExtraSymbolsResourceId + EXTRA_SYMBOL_CARET_INDEX
				);
			}
			else {
				d2_PositionControl(d2_EditCursorPosX, d2_EditCursorPosY - 7, d2_TextCaretElementId);
			}
		}
		io_LastKeyScancode = 0;
	}
		goto common_tail;
	default: {
		int len;
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_NUMERIC_ENTRY) {
			if ((unsigned char) io_LastKeyScancode >= 2 && (unsigned char) io_LastKeyScancode <= 0xb &&
				g_14681f6 == 0 && io_ShiftKeyDown[0] == 0) {
				itoa((*(Combo**) &tp_d2_SelectedControl)->text_len, (*(Combo**) &tp_d2_SelectedControl)->text, 10);
			}
			else {
				goto common_tail;
			}
		}
		len = strlen((*(Combo**) &tp_d2_SelectedControl)->text);
		if (len < (((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_TEXT_ENTRY)
					   ? (*(Combo**) &tp_d2_SelectedControl)->max_len
					   : (unsigned char) (*(Combo**) &tp_d2_SelectedControl)->non_text_max_length)) {
			if ((*(Combo**) &tp_d2_SelectedControl)->scroll == 0 ||
				d2_EditCursorPosX <= (*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset +
										 (*(Combo**) &tp_d2_SelectedControl)->scroll) {
				if (g_14681f6 == 0 && io_ShiftKeyDown[0] == 0) {
					(*(Combo**) &tp_d2_SelectedControl)->text[len] = io_TranslateKeyCode(0, 0, 0, io_LastKeyScancode);
				}
				else {
					(*(Combo**) &tp_d2_SelectedControl)->text[len] = io_TranslateKeyCode(1, 0, 0, io_LastKeyScancode);
				}
				(*(Combo**) &tp_d2_SelectedControl)->text[len + 1] = 0;
			}
		}
		io_LastKeyScancode = 0;
	}
		goto common_tail;
	}
}
#if !defined(REBREW_GOLD)
#undef d2_MeasureTextWidth
#endif
#if defined(REBREW_GOLD)
#undef io_LastKeyScancode
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define io_LastKeyScancode (*(char*) io_LastKeyScancode)
#endif
#if !defined(REBREW_GOLD)
#define d2_MeasureTextWidth ((int (*)(char*, int)) d2_MeasureTextWidth)
#endif
/* ADDRESS: GOLDDETL 0x00467000 */
/* ADDRESS: GOLDTL 0x00474300 */
/* ADDRESS: GOLDDE 0x00477590 */
void d2_HandleTextInput(void)
{
	int saved;

	saved = io_ActiveCursorY;
	if (io_LastKeyScancode == 0) {
		return;
	}
	switch ((unsigned char) io_LastKeyScancode) {
	case 14: {
		int len;

		len = strlen((*(Combo**) &tp_d2_SelectedControl)->text);
		if (len > 0) {
			((char*) (*(Combo**) &tp_d2_SelectedControl))[len + 0x2b] = 0;
		}
		io_LastKeyScancode = 0;
		goto common_tail;
	}
	case 28:
		((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 0;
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
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_NUMERIC_ENTRY) {
			(*(Combo**) &tp_d2_SelectedControl)->text_len = atoi((*(Combo**) &tp_d2_SelectedControl)->text);
		}
		d2_EditCursorPosX = d2_MeasureTextWidth(
								(*(Combo**) &tp_d2_SelectedControl)->text,
								(*(Combo**) &tp_d2_SelectedControl)->text_px
							) +
							(*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset;
		if (d2_TextCaretElementId != -1) {
			d2_PositionControl(d2_EditCursorPosX, d2_EditCursorPosY - 7, d2_TextCaretElementId);
		}
		return;
	case 15: {
		ComboList* list;
		int i;
		D2_CTRL_VIEW* controls;

		list = (ComboList*) *(int*) (&((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].parent);
		if (io_RightShiftKeyDown == 0 && io_ShiftKeyDown == 0) {
			if (d2_ComboCycleIndex >= list->count - 1) {
				d2_ComboCycleIndex = -1;
			}
			for (i = d2_ComboCycleIndex + 1; i < list->count; i++) {
				if (((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].kind == 0x41 &&
					((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].D2_CTRL_HIDDEN == 0) {
					d2_ComboCycleIndex = i;
					((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 0;
					controls = (D2_CTRL_VIEW*) d2_Controls;
					(*(Combo**) &tp_d2_SelectedControl) = (Combo*) *(int*) (&controls[list->items[i]].data);
					controls[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 1;
					d2_ActiveSliderOffsetY = io_MouseBottomBound - saved;
					d2_ActiveControlMaxLen = (*(Combo**) &tp_d2_SelectedControl)->text_len;
					d2_ActiveControlIdleState = 0;
					break;
				}
			}
		}
		else {
			if (d2_ComboCycleIndex == 0) {
				d2_ComboCycleIndex = list->count;
			}
			for (i = d2_ComboCycleIndex - 1; i >= 0; i--) {
				if (((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].kind == 0x41 &&
					((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].D2_CTRL_HIDDEN == 0) {
					d2_ComboCycleIndex = i;
					((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 0;
					controls = (D2_CTRL_VIEW*) d2_Controls;
					(*(Combo**) &tp_d2_SelectedControl) = (Combo*) *(int*) (&controls[list->items[i]].data);
					controls[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 1;
					d2_ActiveSliderOffsetY = io_MouseBottomBound - saved;
					d2_ActiveControlMaxLen = (*(Combo**) &tp_d2_SelectedControl)->text_len;
					d2_ActiveControlIdleState = 0;
					break;
				}
			}
		}
		if (d2_TextCaretElementId != -1) {
			d2_DestroyElement(d2_TextCaretElementId);
			d2_TextCaretElementId = -1;
		}
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_TEXT_ENTRY) {
			d2_EditCursorPosX = d2_MeasureTextWidth(
									(*(Combo**) &tp_d2_SelectedControl)->text,
									(*(Combo**) &tp_d2_SelectedControl)->text_px
								) +
								(*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset;
			d2_EditCursorPosY = (*(Combo**) &tp_d2_SelectedControl)->caret_y;
			if (d2_TextCaretElementId == -1) {
				d2_TextCaretElementId = d2_CreateElement(
					(short) d2_EditCursorPosX,
					(short) (d2_EditCursorPosY - 7),
					d2_ExtraSymbolsResourceId + EXTRA_SYMBOL_CARET_INDEX
				);
			}
			else {
				d2_PositionControl(d2_EditCursorPosX, d2_EditCursorPosY - 7, d2_TextCaretElementId);
			}
		}
		io_LastKeyScancode = 0;
	}
		goto common_tail;
	default: {
		int len;
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_NUMERIC_ENTRY) {
			if ((unsigned char) io_LastKeyScancode >= 2 && (unsigned char) io_LastKeyScancode <= 0xb &&
				io_RightShiftKeyDown == 0 && io_ShiftKeyDown == 0) {
				itoa((*(Combo**) &tp_d2_SelectedControl)->text_len, (*(Combo**) &tp_d2_SelectedControl)->text, 10);
			}
			else {
				goto common_tail;
			}
		}
		len = strlen((*(Combo**) &tp_d2_SelectedControl)->text);
		if (len < (((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_TEXT_ENTRY)
					   ? (*(Combo**) &tp_d2_SelectedControl)->max_len
					   : (unsigned char) (*(Combo**) &tp_d2_SelectedControl)->non_text_max_length)) {
			if ((*(Combo**) &tp_d2_SelectedControl)->scroll == 0 ||
				d2_EditCursorPosX <= (*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset +
										 (*(Combo**) &tp_d2_SelectedControl)->scroll) {
				if (io_RightShiftKeyDown == 0 && io_ShiftKeyDown == 0) {
					(*(Combo**) &tp_d2_SelectedControl)->text[len] = io_TranslateKeyCode(0, 0, 0, io_LastKeyScancode);
				}
				else {
					(*(Combo**) &tp_d2_SelectedControl)->text[len] = io_TranslateKeyCode(1, 0, 0, io_LastKeyScancode);
				}
				(*(Combo**) &tp_d2_SelectedControl)->text[len + 1] = 0;
			}
		}
		io_LastKeyScancode = 0;
	}
		goto common_tail;
	}
}
#if !defined(REBREW_GOLD)
#undef d2_MeasureTextWidth
#endif
#if defined(REBREW_GOLD)
#undef io_LastKeyScancode
#endif

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x00477a70 */
void d2_HandleSliderDrag(void)
{
	int step;
	D2_SLIDER_STATE* spin;

	if (((D2_SLIDER_STATE*) tp_d2_SelectedControl) == 0 || !(((D2_SLIDER_STATE*) tp_d2_SelectedControl)->flags & 2)) {
		return;
	}
	if (io_LeftButtonDragLock != 0 &&
		((D2_SLIDER_STATE*) tp_d2_SelectedControl)->value < ((D2_SLIDER_STATE*) tp_d2_SelectedControl)->max) {
		((D2_SLIDER_STATE*) tp_d2_SelectedControl)->value = ((D2_SLIDER_STATE*) tp_d2_SelectedControl)->max;
	}
	if (io_LeftButtonHeld == 0 || ((D2_SLIDER_STATE*) tp_d2_SelectedControl)->value == -1) {
		return;
	}
	if (d2_ActiveDragState == 0) {
		step = d2_GetValueStep((char*) ((D2_SLIDER_STATE*) tp_d2_SelectedControl));
		d2_ActiveDragState = 1;
		d2_SavedMouseBottomBound = io_MouseBottomBound;
		d2_SavedMouseTopBound = io_MouseTopBound;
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
	d2_UpdateSpinValue(
		((D2_SLIDER_STATE*) tp_d2_SelectedControl),
		d2_SliderDragStartValue,
		d2_SliderDragStartMouseY,
		io_CursorYGold
	);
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
	if (io_LeftButtonDragLock != 0 && (*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl)->value <
										  (*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl)->max) {
		(*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl)->value =
			(*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl)->max;
	}
	if (io_LeftButtonHeld == 0 || (*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl)->value == -1) {
		return 0;
	}
	if (d2_ActiveDragState == 0) {
		step = d2_GetValueStep((char*) (*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl));
		d2_ActiveDragState = 1;
		d2_SavedMouseBottomBound = io_MouseBottomBound;
		d2_SavedMouseTopBound = io_MouseTopBound;
		p = (*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl);
		d2_SliderDragStartValue = p->value;
		d2_SliderDragStartMouseX = io_ActiveCursorX;
		d2_SliderDragStartMouseY = io_ActiveCursorY;
		if (p->flags & 0x80) {
			io_MouseBottomBound = (d2_SliderDragStartValue - p->min) * 4 / step + d2_SliderDragStartMouseY;
			io_MouseTopBound = (d2_SliderDragStartValue - p->max) * 4 / step + d2_SliderDragStartMouseY;
		}
		p->pos = (d2_SliderDragStartValue - p->min) * 4 / step + d2_SliderDragStartMouseY;
	}
	d2_UpdateSpinValue(
		(*(Spin_d2_UpdateSelectedControlDrag**) &tp_d2_SelectedControl),
		d2_SliderDragStartValue,
		d2_SliderDragStartMouseY,
		io_ActiveCursorY
	);
	return 1;
}

#endif
#if !defined(REBREW_GOLD)
#define d2_SetMouseTooltip ((void (*)(void*)) d2_SetMouseTooltip)
#endif
#if !defined(REBREW_GOLD)
#define io_ClearInputButtonFlags ((void (*)(int)) io_ClearInputButtonFlags)
#endif
/* ADDRESS: GOLD 0x00477ec0 */
/* ADDRESS: GOLDTL 0x004748b0 */
/* ADDRESS: GOLDDETL 0x004675b0 */
/* ADDRESS: GOLDDE 0x00477ed0 */
int d2_UpdateSelectedControl(void)
{
	int v7;
	int i;
	int one;
	int minusOne;
	int zero;
	int v8;
	unsigned int* candidateControl;
	zero = 0;
	if (ACTIVE_DRAG && !ACTIVE_DRAG_LOCK) {
		if (!ACTIVE_BUTTON) {
			goto resetDrag;
		}
		if (ACTIVE_SELECTION == zero) {
			goto resetDrag;
		}
		if ((*(unsigned char*) ((char*) ACTIVE_SELECTION + 0x28) & 2)) {
			goto haveSelection;
		}
	resetDrag:
		ACTIVE_DRAG = zero;
		ACTIVE_BOTTOM = ACTIVE_SAVED_BOTTOM;
		ACTIVE_TOP = ACTIVE_SAVED_TOP;
		ACTIVE_RESET();
	}
haveSelection:
	v7 = ACTIVE_MOUSE_Y;
	if (!ACTIVE_BUTTON) {
		ACTIVE_BUTTON_LATCH = zero;
	}
	minusOne = -1;
	if (ACTIVE_SELECTION == zero && ACTIVE_CURSOR_ID != minusOne) {
		ACTIVE_DESTROY(ACTIVE_CURSOR_ID);
		ACTIVE_CURSOR_ID = minusOne;
	}
	one = 1;
	if (ACTIVE_ID != minusOne) {
		v8 = (int) &ACTIVE_CONTROL(ACTIVE_ID);
		if (*(int*) (v8 + ACTIVE_CONTROL_KIND) == 0x41) {
			candidateControl = *(unsigned int**) (v8 + 0xc);
			if (ACTIVE_ID == (int) candidateControl[0x4d]) {
				if (!ACTIVE_BUTTON) {
					goto update_repeating_selection;
				}
				if (ACTIVE_SELECTION == candidateControl || ACTIVE_BUTTON_LATCH) {
					goto check_button_latch;
				}
				if (ACTIVE_SELECTION != zero) {
					ACTIVE_CONTROL_MARK(ACTIVE_SELECTION[0x4d]) = zero;
				}
				ACTIVE_SELECTION = candidateControl;
				ACTIVE_CONTROL_MARK(candidateControl[0x4d]) = one;
				ACTIVE_RELATIVE_Y = ACTIVE_BOTTOM - v7;
				ACTIVE_VALUE = candidateControl[0x4b];
				ACTIVE_IDLE = zero;
				v8 = *(int*) &ACTIVE_CONTROL(ACTIVE_SELECTION[0x4d]).parent;
				i = zero;
				if (v8 != zero) {
					while (1) {
						if (i >= ACTIVE_CHILD_COUNT(v8)) {
							break;
						}
						if ((int) (one = ACTIVE_CHILDREN(v8)[i]) == (int) candidateControl[0x4d]) {
							ACTIVE_CHILD_INDEX = i;
						}
						i++;
						one = 1;
					}
				}
				if ((*(unsigned char*) ((char*) ACTIVE_SELECTION + 0x28) & 0x40) && !ACTIVE_SELECTION[6] &&
					!ACTIVE_SELECTION[7] && !CountDisplayCounters() && !ACTIVE_SELECTION[0x4b]) {
					ACTIVE_SELECTION[0x4b] = minusOne;
				}
				if (*(unsigned char*) ((char*) ACTIVE_SELECTION + 0x28) & one) {
					v8 = ACTIVE_MEASURE((char*) ACTIVE_SELECTION + 0x2c, ACTIVE_SELECTION[0x4e]);
					v8 += ACTIVE_SELECTION[1];
					ACTIVE_TEXT_X = v8;
					ACTIVE_TEXT_Y = ACTIVE_SELECTION[2];
					if (ACTIVE_CURSOR_ID == minusOne) {
#if defined(REBREW_GOLD)
						ACTIVE_CURSOR_ID = ((
							int (*)(int, int, int)
						) ACTIVE_CREATE)(v8, ACTIVE_TEXT_Y - ACTIVE_TOOLTIP_OFFSET, ACTIVE_TOOLTIP_IMAGE);
#else
						v7 = ACTIVE_TEXT_Y - ACTIVE_TOOLTIP_OFFSET;
						ACTIVE_CURSOR_ID = ACTIVE_CREATE((short) v8, (short) v7, ACTIVE_TOOLTIP_IMAGE);
#endif
					}
					else {
#if defined(REBREW_GOLD)
						((void (*)(int, int, int))
							 ACTIVE_MOVE)(v8, ACTIVE_TEXT_Y - ACTIVE_TOOLTIP_OFFSET, ACTIVE_CURSOR_ID);
#else
						v7 = ACTIVE_TEXT_Y - ACTIVE_TOOLTIP_OFFSET;
						ACTIVE_MOVE(v8, v7, ACTIVE_CURSOR_ID);
#endif
					}
				}
				else if (ACTIVE_CURSOR_ID != minusOne) {
					ACTIVE_DESTROY(ACTIVE_CURSOR_ID);
					ACTIVE_CURSOR_ID = minusOne;
				}
			}
		}
	}
check_button_latch:
	if (!ACTIVE_BUTTON) {
		goto update_repeating_selection;
	}
	if (ACTIVE_SELECTION == zero) {
		goto handle_selection_release;
	}
	ACTIVE_BUTTON_LATCH = one;
update_repeating_selection:
	if (ACTIVE_SELECTION != zero && ACTIVE_ID == (int) ACTIVE_SELECTION[0x4d] &&
		(*(unsigned char*) ((char*) ACTIVE_SELECTION + 0x28) & 2) && ACTIVE_REPEAT) {
		if ((int) ACTIVE_SELECTION[6] > (int) ACTIVE_SELECTION[0x4b] && ACTIVE_SELECTION[0x4b] != minusOne &&
			ACTIVE_SELECTION[0x4f] != minusOne) {
			ACTIVE_SELECTION[0x4b] += d2_GetValueStep((char*) ACTIVE_SELECTION);
		}
		if (!ACTIVE_SELECTION[6] && !ACTIVE_SELECTION[7] && !CountDisplayCounters() && !ACTIVE_SELECTION[0x4b] &&
			(*(unsigned char*) ((char*) ACTIVE_SELECTION + 0x28) & 0x40)) {
			ACTIVE_SELECTION[0x4b] = minusOne;
		}
	}
handle_selection_release:
	if (ACTIVE_RELEASE) {
		if (ACTIVE_SELECTION == zero) {
			goto handle_slider_and_tooltip;
		}
		if (*(unsigned char*) ((char*) ACTIVE_SELECTION + 0x28) & one) {
			ACTIVE_CLEAR_BUTTON(0x10);
		}
		ACTIVE_CONTROL_MARK(ACTIVE_SELECTION[0x4d]) = zero;
		ACTIVE_SELECTION = zero;
		ACTIVE_BUTTON_LATCH = zero;
		if (ACTIVE_CURSOR_ID == minusOne) {
			goto handle_slider_and_tooltip;
		}
		ACTIVE_DESTROY(ACTIVE_CURSOR_ID);
		ACTIVE_CURSOR_ID = minusOne;
	}
	if (ACTIVE_SELECTION != zero) {
		if (!ACTIVE_BUTTON) {
			ACTIVE_IDLE = one;
			ACTIVE_REPEAT = zero;
		}
		d2_HandleTextInput();
#if defined(REBREW_GOLD)
		d2_HandleSliderDrag();
#else
		if (d2_UpdateSelectedControlDrag()) {
			return one;
		}
#endif
		if (ACTIVE_SELECTION != zero && (*(unsigned char*) ((char*) ACTIVE_SELECTION + 0x28) & 0x10) &&
			ACTIVE_ID == (int) ACTIVE_SELECTION[0x4d] && ACTIVE_REPEAT) {
			v7 = ACTIVE_SELECTION[0x53] + 1;
			ACTIVE_SELECTION[0x53] = v7;
			if ((int) ACTIVE_SELECTION[0x53] > (int) (ACTIVE_SELECTION[0x54] + ACTIVE_SELECTION[0x52] - 1)) {
				ACTIVE_SELECTION[0x53] = ACTIVE_SELECTION[0x52];
			}
			ACTIVE_SET_FIELD(ACTIVE_SELECTION[0], ACTIVE_SELECTION[0x53]);
		}
	}
handle_slider_and_tooltip:
	d2_HandleSliderInput();
	if (ACTIVE_ID != minusOne) {
		v7 = (int) &ACTIVE_CONTROL(ACTIVE_ID);
		if (*(unsigned char*) (v7 + ACTIVE_TOOLTIP_FLAG) & 0x40) {
			d2_SetMouseTooltip((char*) (v7 + ACTIVE_TOOLTIP_TEXT));
		}
	}
	return 0;
}
#if !defined(REBREW_GOLD)
#undef io_ClearInputButtonFlags
#endif
#if !defined(REBREW_GOLD)
#undef d2_SetMouseTooltip
#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_Controls (*(Slot**) &d2_Controls)
#endif
#if defined(REBREW_GOLD)
#define tp_d2_SelectedControl (*(Item**) &tp_d2_SelectedControl)
#endif
#if defined(REBREW_GOLD)
#define CountDisplayCounters ((Pair (*)(void)) CountDisplayCounters)
#endif
#if defined(REBREW_GOLD)
#define d2_CreateElement ((int (*)(int, int, int)) d2_CreateElement)
#endif
#if defined(REBREW_GOLD)
#define d2_PositionControl ((void (*)(int, int, int)) d2_PositionControl)
#endif
#if !defined(REBREW_GOLD)
#define CountDisplayCounters ((Pair0474cf0 (*)(void)) CountDisplayCounters)
#endif
#if !defined(REBREW_GOLD)
#define d2_MeasureTextWidth ((int (*)(char*, int)) d2_MeasureTextWidth)
#endif
/* ADDRESS: GOLD 0x00478310 */
/* ADDRESS: GOLDDE 0x00478320 */
void d2_SelectControl(int slot)
{
	Item* it;
	Item* cur;
	List* list;
	Pair pair;
	int i;

	it = d2_Controls[slot].item;
	if (tp_d2_SelectedControl == it) {
		return;
	}
	if (tp_d2_SelectedControl != 0) {
		d2_Controls[tp_d2_SelectedControl->slot].active = 0;
	}
	tp_d2_SelectedControl = it;
	d2_Controls[it->slot].active = 1;
	cur = tp_d2_SelectedControl;
	list = d2_Controls[cur->slot].parent;
	i = 0;
	if (list != 0) {
		while (1) {
			if (i >= list->count) {
				break;
			}
			if (list->ids[i] == it->slot) {
				d2_ComboCycleIndex = i;
			}
			i++;
		}
	}
	if ((cur->flags & 0x40) && cur->f18 == 0 && cur->f1c == 0) {
		pair = CountDisplayCounters();
		cur = pair.item;
		if (pair.count == 0 && cur->f12c == 0) {
			cur->f12c = -1;
			cur = tp_d2_SelectedControl;
		}
	}
	if ((cur->flags & 2) && cur->f18 != 0) {
		cur->f12c = 1;
		cur = tp_d2_SelectedControl;
	}
	if (cur->flags & 1) {
		d2_EditCursorPosX = d2_MeasureTextWidth(cur->text, cur->font) + tp_d2_SelectedControl->x;
		d2_EditCursorPosY = tp_d2_SelectedControl->y;
		if (d2_TextCaretElementId == -1) {
			d2_TextCaretElementId = d2_CreateElement(
				d2_EditCursorPosX,
				d2_EditCursorPosY - d2_TextCursorOffsetY,
				d2_HeadlineGoldBigResourceId
			);
			return;
		}
		d2_PositionControl(d2_EditCursorPosX, d2_EditCursorPosY - d2_TextCursorOffsetY, d2_TextCaretElementId);
		return;
	}
	if (d2_TextCaretElementId != -1) {
		d2_DestroyElement(d2_TextCaretElementId);
		d2_TextCaretElementId = -1;
	}
}
#if !defined(REBREW_GOLD)
#undef d2_MeasureTextWidth
#endif
#if !defined(REBREW_GOLD)
#undef CountDisplayCounters
#endif
#if defined(REBREW_GOLD)
#undef d2_PositionControl
#endif
#if defined(REBREW_GOLD)
#undef d2_CreateElement
#endif
#if defined(REBREW_GOLD)
#undef CountDisplayCounters
#endif
#if defined(REBREW_GOLD)
#undef tp_d2_SelectedControl
#endif
#if defined(REBREW_GOLD)
#undef d2_Controls
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_Controls (*(Slot**) &d2_Controls)
#endif
#if defined(REBREW_GOLD)
#define tp_d2_SelectedControl (*(Item**) &tp_d2_SelectedControl)
#endif
#if defined(REBREW_GOLD)
#define CountDisplayCounters ((Pair (*)(void)) CountDisplayCounters)
#endif
#if defined(REBREW_GOLD)
#define d2_CreateElement ((int (*)(int, int, int)) d2_CreateElement)
#endif
#if defined(REBREW_GOLD)
#define d2_PositionControl ((void (*)(int, int, int)) d2_PositionControl)
#endif
#if !defined(REBREW_GOLD)
#define CountDisplayCounters ((Pair0474cf0 (*)(void)) CountDisplayCounters)
#endif
#if !defined(REBREW_GOLD)
#define d2_MeasureTextWidth ((int (*)(char*, int)) d2_MeasureTextWidth)
#endif
/* Selects one GUI pool record */
/* ADDRESS: GOLDTL 0x00474cf0 */
/* ADDRESS: GOLDDETL 0x004679f0 */
void d2_SelectControl(int slot)
{
	Item0474cf0* it;
	Item0474cf0* p;
	List0474cf0* list;
	int i;
	Pair0474cf0 pair;

	it = SELECT_ITEM(SELECT_SLOTS[slot]);
	if (SELECT_CURRENT == it) {
		return;
	}
	if (SELECT_CURRENT != 0) {
		SELECT_ACTIVE(SELECT_SLOTS[SELECT_CURRENT->slot]) = 0;
	}
	SELECT_CURRENT = it;
	SELECT_ACTIVE(SELECT_SLOTS[it->slot]) = 1;
	p = SELECT_CURRENT;
	list = SELECT_LIST(SELECT_SLOTS[p->slot]);
	i = 0;
	while (list != 0 && i < list->count) {
		if (list->ids[i] == it->slot) {
			SELECT_CHILD_INDEX = i;
		}
		i++;
	}
	if ((p->flags & 0x40) != 0 && p->x18 == 0 && p->x1c == 0) {
		pair = CountDisplayCounters();
		p = pair.item;
		if (pair.count == 0 && p->x12c == 0) {
			p->x12c = -1;
			p = SELECT_CURRENT;
		}
	}
	if ((p->flags & 2) != 0 && p->x18 != 0) {
		p->x12c = 1;
		p = SELECT_CURRENT;
	}
	if ((p->flags & 1) != 0) {
		SELECT_TEXT_X = SELECT_MEASURE(p->text, p->font) + SELECT_CURRENT->x;
		SELECT_TEXT_Y = SELECT_CURRENT->y;
		if (SELECT_CURSOR_SLOT == -1) {
			SELECT_CURSOR_SLOT = SELECT_CREATE(
				(short) SELECT_TEXT_X,
				(short) (SELECT_TEXT_Y - SELECT_CURSOR_OFFSET),
				SELECT_CURSOR_IMAGE
			);
			return;
		}
		SELECT_MOVE(SELECT_TEXT_X, SELECT_TEXT_Y - SELECT_CURSOR_OFFSET, SELECT_CURSOR_SLOT);
		return;
	}
	if (SELECT_CURSOR_SLOT != -1) {
		SELECT_DESTROY(SELECT_CURSOR_SLOT);
		SELECT_CURSOR_SLOT = -1;
	}
}
#if !defined(REBREW_GOLD)
#undef d2_MeasureTextWidth
#endif
#if !defined(REBREW_GOLD)
#undef CountDisplayCounters
#endif
#if defined(REBREW_GOLD)
#undef d2_PositionControl
#endif
#if defined(REBREW_GOLD)
#undef d2_CreateElement
#endif
#if defined(REBREW_GOLD)
#undef CountDisplayCounters
#endif
#if defined(REBREW_GOLD)
#undef tp_d2_SelectedControl
#endif
#if defined(REBREW_GOLD)
#undef d2_Controls
#endif

#endif
#if defined(REBREW_GOLD)
#define d2_HitTestGui ((int (*)(short, short)) d2_HitTestGui)
#endif
#if !defined(REBREW_GOLD)
#define d2_UpdateSelectedControl ((void (*)(void)) d2_UpdateSelectedControl)
#endif
/* ADDRESS: GOLDTL 0x00474e80 */
/* ADDRESS: GOLDDETL 0x00467b80 */
/* ADDRESS: GOLD 0x004784b0 */
/* ADDRESS: GOLDDE 0x004784c0 */
void d2_ProcessMouseInput(void)
{
	int v4;
	int v7;
	int v6;
	int v8;
	int v2;
	int radio_group_matched;
	unsigned int* form_record;
	int* v5;
	MouseRect* rect;

#if !defined(REBREW_GOLD)
	if (CursorOsBypass != 0) {
		MOUSE_X = *(short*) io_PolledCursorState;
		MOUSE_Y = io_PolledCursorY;
	}
#endif
	MOUSE_ACTION = d2_HitTestGui(MOUSE_X, MOUSE_Y);
	d2_UpdateSelectedControl();
	if (MOUSE_HIT_WINDOW != -1) {
		MOUSE_WINDOW_ID = MOUSE_HIT_WINDOW;
		MOUSE_CHILD_INDEX = -1;
		v5 = (int*) &MOUSE_WINDOW(MOUSE_HIT_WINDOW);
		for (v4 = 0; v4 < MOUSE_DIMENSION((int) v5, 0x1c, 0x2c); v4++) {
			if (((int*) MOUSE_FIELD((int) v5, 0x18, 0x28))[v4] == MOUSE_CONTROL_ID) {
				MOUSE_CHILD_INDEX = v4;
				break;
			}
		}
	}
	else {
		MOUSE_WINDOW_ID = -1;
	}
	d2_UpdateMouseHoverAndScroll();
	if (MOUSE_CLICK != 0) {
		v7 = MOUSE_CONTROL_ID;
		if (MOUSE_ACTION != -1) {
			v4 = (int) &MOUSE_CONTROL(MOUSE_CONTROL_ID);
			if ((MOUSE_FIELD(v4, 0x48, 0x58) != 0 || MOUSE_FIELD(v4, 0x4c, 0x5c) != 0) &&
				MOUSE_FIELD(v4, 0x18, 0x20) != 0x45) {
				MOUSE_BUTTON = MOUSE_ACTION;
				MOUSE_HANDLED = 1;
				form_record = (unsigned int*) MOUSE_FIELD(v4, 0x40, 0x50);
				if (form_record != 0) {
					if (form_record[0x67] != 0 && form_record[0x66] == 0) {
						MOUSE_FORM_ID = *form_record;
					}
				}
				else {
					MOUSE_FORM_ID = -1;
				}
				if (MOUSE_FIELD(v4, 0x48, 0x58) != 0) {
					MOUSE_FIELD(v4, 0x28, 0x38) = MOUSE_FIELD(v4, 0x28, 0x38) ^ 1;
					MOUSE_CONTROL_STATE(MOUSE_CONTROL(MOUSE_CONTROL_ID)) =
						MOUSE_CONTROL_TOGGLE(MOUSE_CONTROL(MOUSE_CONTROL_ID));
					sb_PlayVoice(MOUSE_SOUND_BANK, MOUSE_CLICK_SOUND, 1, 0x3f, 0x7f, 0, 0);
				}
				else if (MOUSE_ACTION == 1) {
					sb_PlayVoice(MOUSE_SOUND_BANK, MOUSE_ALTERNATE_SOUND, 1, 0x3f, 0x7f, 0, 0);
				}
				else {
					sb_PlayVoice(MOUSE_SOUND_BANK, MOUSE_CLICK_SOUND, 1, 0x3f, 0x7f, 0, 0);
				}
				v7 = MOUSE_CONTROL_ID;
				radio_group_matched = 0;
				v4 = 0;
				do {
					if (radio_group_matched != 0) {
						break;
					}
					for (v6 = 0; v6 < MOUSE_RADIO[v4].count; v6++) {
						if (MOUSE_RADIO[v4].ids[v6] == v7) {
							for (v8 = 0; v8 < MOUSE_RADIO[v4].count; v8++) {
								v2 = MOUSE_RADIO[v4].ids[v8];
								if (v2 != v7) {
									MOUSE_SET_RADIO(v2, 0);
								}
								else {
									MOUSE_SET_RADIO(v2, 1);
									MOUSE_RADIO[v4].sel = v8;
								}
								v7 = MOUSE_CONTROL_ID;
							}
							radio_group_matched = 1;
						}
					}
					v4 += 1;
				} while (v4 < 8);
				if (MOUSE_BUTTON != MOUSE_PREVIOUS_BUTTON) {
					MOUSE_PREVIOUS_BUTTON = MOUSE_BUTTON;
				}
				MOUSE_PRESSED_CHILD = MOUSE_CHILD_INDEX;
			}
		}
		if (v7 != -1) {
			MOUSE_HOVERED_CONTROL = (int) &MOUSE_CONTROL(v7);
		}
	}
	else {
		MOUSE_BUTTON = -1;
		MOUSE_HOVERED_CONTROL = 0;
		MOUSE_PRESSED_CHILD = -1;
	}
	MOUSE_PRESSED_RECT = -1;
	MOUSE_HOVERED_RECT = -1;
	for (v7 = 0; v7 < 32; v7++) {
		rect = &MOUSE_RECT_TABLE[v7];
		if (MOUSE_X >= rect->a && MOUSE_X <= rect->a + rect->c && MOUSE_Y >= rect->b && MOUSE_Y <= rect->b + rect->d &&
			rect->used != 0) {
			MOUSE_HOVERED_RECT = v7;
			if (MOUSE_CLICK != 0) {
				MOUSE_PRESSED_RECT = v7;
			}
			break;
		}
	}
	v8 = MOUSE_WINDOW_ID;
	if (v8 != -1) {
		v4 = (int) &MOUSE_WINDOW(v8);
		if (MOUSE_DOWN != 0 && (((unsigned char) MOUSE_FIELD(v4, 0xc, 0x14)) & 0x20) != 0 &&
			MOUSE_X > MOUSE_DIMENSION(v4, 8, 0xc) + MOUSE_DIMENSION(v4, 4, 4) - 0xc) {
			v2 = MOUSE_DIMENSION(v4, 6, 8);
			if (MOUSE_Y > v2 + 0xa) {
				if (MOUSE_Y < v2 + MOUSE_DIMENSION(v4, 0xa, 0x10) - 0xa) {
					v6 = MOUSE_DIMENSION(v4, 0xa, 0x10) - 0x18;
					v7 = ((MOUSE_Y - v2 - 0xc) * MOUSE_FIELD(v4, 0x244, 0x254)) / v6;
					MOUSE_FIELD(v4, 0x248, 0x258) = v7 + 4;
					v7 += 4;
					v2 = v7 / MOUSE_FONT_HEIGHT;
					MOUSE_FIELD(v4, 0x238, 0x248) = v2;
					MOUSE_FIELD(v4, 0x34, 0x44) = MOUSE_FIELD(v4, 0x38 + v2 * 4, 0x48 + v2 * 4);
					if (v7 != MOUSE_FIELD(v4, 0x24c, 0x25c)) {
						MOUSE_SCROLL_CHANGED(v8);
					}
				}
			}
		}
	}
}
#if !defined(REBREW_GOLD)
#undef d2_UpdateSelectedControl
#endif
#if defined(REBREW_GOLD)
#undef d2_HitTestGui
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00478860 */
/* ADDRESS: GOLDDE 0x00478870 */
void d2_SetMouseTooltip(char* text)
{
	strcpy(d2_HoverTextBuffer, text);
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00475220 */
/* ADDRESS: GOLDDETL 0x00467f20 */
void d2_SetMouseTooltip(char* text)
{
	strcpy(d2_HoverTextBuffer, text);
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00475240 */
void d2_DrawHoverText(int fontId)
{
	if (d2_HoverTextBuffer[0] != 0 && d2_HoverTextEnabled != 0) {
		d2_SelectFont(fontId);
		d2_DrawWordWrappedText(
			d2_MouseX - 0x36,
			d2_MouseY + 0x34,
			0xa0,
			0x60,
			d2_ScreenSurface,
			d2_HoverTextBuffer,
			0xa8
		);
	}
}

#endif
/* ADDRESS: GOLD 0x00478880 */
/* ADDRESS: GOLDTL 0x00475290 */
/* ADDRESS: GOLDDETL 0x00467f40 */
/* ADDRESS: GOLDDE 0x00478890 */
int d2_AllocHudRectSlot(int a, int b, int c, int d, int e)
{
	int n;
	HUD_RECT_SLOT* p;

	n = HUD_RECT_COUNT + 1;
	HUD_RECT_COUNT = n;
	HUD_RECT_HOVERED = n;
	if (n > 0x40) {
		return 0;
	}
	p = &HUD_RECT_TABLE[n];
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
void d2_FreeHudRectSlot(int i)
{
	if (HUD_RECT_COUNT >= 1 && i >= 0) {
		memset(&HUD_RECT_TABLE[i], 0, sizeof(HUD_RECT_TABLE[i]));
		HUD_RECT_COUNT--;
	}
}
