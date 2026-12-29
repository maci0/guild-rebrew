#ifndef SRC_DEVELOP_UNITS_D2_V1_D2_STORAGE_H
#define SRC_DEVELOP_UNITS_D2_V1_D2_STORAGE_H

#include "Units/d2.v1/d2_entered_building.h"
#include "Units/d2.v1/d2_hud_rect_slot.h"
#include "Units/d2.v1/d2_win.h"
#include "Units/d2.v1/rgb.h"
#include "client_types.h"

#include <stddef.h>
#if defined(REBREW_GOLD)
#include "Units/d2.v1/d2_gui.h"
#endif

#ifndef D2_STORAGE_SKIP_SHP_BLIT_DATA
#if defined(REBREW_GOLDDETL)
typedef struct SHP_BLIT_DATA {
	int d2_RleSpriteRowSkip;
	int d2_RleSpriteDataOffset;
	int d2_RleSpriteRows;
} SHP_BLIT_DATA;
typedef char check_shp_blit_Data_size[sizeof(SHP_BLIT_DATA) == 12 ? 1 : -1];
typedef char check_shp_blit_Data_d2_RleSpriteRowSkip_off[offsetof(SHP_BLIT_DATA, d2_RleSpriteRowSkip) == 0 ? 1 : -1];
typedef char
	check_shp_blit_Data_d2_RleSpriteDataOffset_off[offsetof(SHP_BLIT_DATA, d2_RleSpriteDataOffset) == 4 ? 1 : -1];
typedef char check_shp_blit_Data_d2_RleSpriteRows_off[offsetof(SHP_BLIT_DATA, d2_RleSpriteRows) == 8 ? 1 : -1];
#elif defined(REBREW_GOLD)
#pragma pack(push, 2)
typedef struct SHP_BLIT_DATA {
	struct {
		int x;
		int y;
	} d2_RleClipPos;
	int d2_RleClipStartX;
	int d2_RleSpriteRowSkip;
	int d2_RleSpriteRows;
	unsigned short shp_HalfPixelMask16;
} SHP_BLIT_DATA;
#pragma pack(pop)
typedef char check_shp_blit_Data_size[sizeof(SHP_BLIT_DATA) == 22 ? 1 : -1];
typedef char check_shp_blit_Data_d2_RleClipPos_off[offsetof(SHP_BLIT_DATA, d2_RleClipPos) == 0 ? 1 : -1];
typedef char check_shp_blit_Data_d2_RleClipStartX_off[offsetof(SHP_BLIT_DATA, d2_RleClipStartX) == 8 ? 1 : -1];
typedef char check_shp_blit_Data_d2_RleSpriteRowSkip_off[offsetof(SHP_BLIT_DATA, d2_RleSpriteRowSkip) == 12 ? 1 : -1];
typedef char check_shp_blit_Data_d2_RleSpriteRows_off[offsetof(SHP_BLIT_DATA, d2_RleSpriteRows) == 16 ? 1 : -1];
typedef char check_shp_blit_Data_shp_HalfPixelMask16_off[offsetof(SHP_BLIT_DATA, shp_HalfPixelMask16) == 20 ? 1 : -1];
#else
#pragma pack(push, 2)
typedef struct SHP_BLIT_DATA {
	int d2_RleSpriteRowSkip;
	int d2_RleSpriteDataOffset;
	int d2_RleSpriteRows;
	unsigned short shp_HalfPixelMask16;
} SHP_BLIT_DATA;
#pragma pack(pop)
typedef char check_shp_blit_Data_size[sizeof(SHP_BLIT_DATA) == 14 ? 1 : -1];
typedef char check_shp_blit_Data_d2_RleSpriteRowSkip_off[offsetof(SHP_BLIT_DATA, d2_RleSpriteRowSkip) == 0 ? 1 : -1];
typedef char
	check_shp_blit_Data_d2_RleSpriteDataOffset_off[offsetof(SHP_BLIT_DATA, d2_RleSpriteDataOffset) == 4 ? 1 : -1];
typedef char check_shp_blit_Data_d2_RleSpriteRows_off[offsetof(SHP_BLIT_DATA, d2_RleSpriteRows) == 8 ? 1 : -1];
typedef char check_shp_blit_Data_shp_HalfPixelMask16_off[offsetof(SHP_BLIT_DATA, shp_HalfPixelMask16) == 12 ? 1 : -1];
#endif
extern SHP_BLIT_DATA shp_blit_Data;
#endif

#if defined(REBREW_GOLDDETL)
typedef struct SHP_STORAGE {
	unsigned short shp_HalfPixelMask16;
	unsigned char reserved_2[2];
	int shp_SuppressDraw;
	RGB_COLOR shp_KeyColor;
	unsigned char reserved_b[1];
	int d2_ActiveTextColorPacked16;
	RGB_COLOR d2_ActiveTextColorRgb;
	unsigned char reserved_13[1];
	int shp_ShapeBlendMode;
	int d2_HoverPreviousX;
	int d2_HoverPreviousY;
	int d2_HoverStartTime;
	int d2_ComboCycleIndex;
	int d2_MousePressedChildId;
	int d2_ActiveSliderOffsetY;
	int d2_SavedMouseBottomBound;
	int d2_DialogButtonAction;
	int d2_SavedMouseTopBound;
	int tp_d2_HoveredControl;
} SHP_STORAGE;
typedef char check_shp_Storage_size[sizeof(SHP_STORAGE) == 64 ? 1 : -1];
typedef char check_shp_Storage_shp_HalfPixelMask16_off[offsetof(SHP_STORAGE, shp_HalfPixelMask16) == 0 ? 1 : -1];
typedef char check_shp_Storage_shp_SuppressDraw_off[offsetof(SHP_STORAGE, shp_SuppressDraw) == 4 ? 1 : -1];
typedef char check_shp_Storage_shp_KeyColor_off[offsetof(SHP_STORAGE, shp_KeyColor) == 8 ? 1 : -1];
typedef char
	check_shp_Storage_d2_ActiveTextColorPacked16_off[offsetof(SHP_STORAGE, d2_ActiveTextColorPacked16) == 12 ? 1 : -1];
typedef char check_shp_Storage_d2_ActiveTextColorRgb_off[offsetof(SHP_STORAGE, d2_ActiveTextColorRgb) == 16 ? 1 : -1];
typedef char check_shp_Storage_shp_ShapeBlendMode_off[offsetof(SHP_STORAGE, shp_ShapeBlendMode) == 20 ? 1 : -1];
typedef char check_shp_Storage_d2_HoverPreviousX_off[offsetof(SHP_STORAGE, d2_HoverPreviousX) == 24 ? 1 : -1];
typedef char check_shp_Storage_d2_HoverPreviousY_off[offsetof(SHP_STORAGE, d2_HoverPreviousY) == 28 ? 1 : -1];
typedef char check_shp_Storage_d2_HoverStartTime_off[offsetof(SHP_STORAGE, d2_HoverStartTime) == 32 ? 1 : -1];
typedef char check_shp_Storage_d2_ComboCycleIndex_off[offsetof(SHP_STORAGE, d2_ComboCycleIndex) == 36 ? 1 : -1];
typedef char check_shp_Storage_d2_MousePressedChildId_off[offsetof(SHP_STORAGE, d2_MousePressedChildId) == 40 ? 1 : -1];
typedef char check_shp_Storage_d2_ActiveSliderOffsetY_off[offsetof(SHP_STORAGE, d2_ActiveSliderOffsetY) == 44 ? 1 : -1];
typedef char
	check_shp_Storage_d2_SavedMouseBottomBound_off[offsetof(SHP_STORAGE, d2_SavedMouseBottomBound) == 48 ? 1 : -1];
typedef char check_shp_Storage_d2_DialogButtonAction_off[offsetof(SHP_STORAGE, d2_DialogButtonAction) == 52 ? 1 : -1];
typedef char check_shp_Storage_d2_SavedMouseTopBound_off[offsetof(SHP_STORAGE, d2_SavedMouseTopBound) == 56 ? 1 : -1];
typedef char check_shp_Storage_tp_d2_HoveredControl_off[offsetof(SHP_STORAGE, tp_d2_HoveredControl) == 60 ? 1 : -1];
extern SHP_STORAGE shp_Storage;
#define SHP_KEY_COLOR shp_Storage.shp_KeyColor
#define d2_MouseInputTables shp_Storage
#elif defined(REBREW_GOLD)
typedef struct SHP_STORAGE {
	int shp_SuppressDraw;
	int d2_DarkenRectWidth;
	unsigned int shp_FillColor32;
	unsigned int shp_BlitHeight;
	unsigned int shp_HalfPixelMask32;
	unsigned short* shp_PaletteLookup16;
	unsigned char shp_BlitMode;
	unsigned char reserved_19[3];
	int shp_ShapeBlendMode;
} SHP_STORAGE;
typedef char check_shp_Storage_size[sizeof(SHP_STORAGE) == 32 ? 1 : -1];
typedef char check_shp_Storage_shp_SuppressDraw_off[offsetof(SHP_STORAGE, shp_SuppressDraw) == 0 ? 1 : -1];
typedef char check_shp_Storage_d2_DarkenRectWidth_off[offsetof(SHP_STORAGE, d2_DarkenRectWidth) == 4 ? 1 : -1];
typedef char check_shp_Storage_shp_FillColor32_off[offsetof(SHP_STORAGE, shp_FillColor32) == 8 ? 1 : -1];
typedef char check_shp_Storage_shp_BlitHeight_off[offsetof(SHP_STORAGE, shp_BlitHeight) == 12 ? 1 : -1];
typedef char check_shp_Storage_shp_HalfPixelMask32_off[offsetof(SHP_STORAGE, shp_HalfPixelMask32) == 16 ? 1 : -1];
typedef char check_shp_Storage_shp_PaletteLookup16_off[offsetof(SHP_STORAGE, shp_PaletteLookup16) == 20 ? 1 : -1];
typedef char check_shp_Storage_shp_BlitMode_off[offsetof(SHP_STORAGE, shp_BlitMode) == 24 ? 1 : -1];
typedef char check_shp_Storage_shp_ShapeBlendMode_off[offsetof(SHP_STORAGE, shp_ShapeBlendMode) == 28 ? 1 : -1];
extern SHP_STORAGE shp_Storage;
extern RGB_COLOR shp_KeyColor;
#define SHP_KEY_COLOR shp_KeyColor

typedef struct D2_MOUSEINPUTTABLES {
	short d2_HoverPreviousX;
	short d2_HoverPreviousY;
	int d2_HoverStartTime;
	int d2_ComboCycleIndex;
	int d2_MousePressedChildId;
	int d2_ActiveSliderOffsetY;
	int d2_SavedMouseBottomBound;
	int d2_DialogButtonAction;
	int d2_SavedMouseTopBound;
	int tp_d2_HoveredControl;
} D2_MOUSEINPUTTABLES;
typedef char check_d2_MouseInputTables_size[sizeof(D2_MOUSEINPUTTABLES) == 36 ? 1 : -1];
typedef char
	check_d2_MouseInputTables_d2_HoverPreviousX_off[offsetof(D2_MOUSEINPUTTABLES, d2_HoverPreviousX) == 0 ? 1 : -1];
typedef char
	check_d2_MouseInputTables_d2_HoverPreviousY_off[offsetof(D2_MOUSEINPUTTABLES, d2_HoverPreviousY) == 2 ? 1 : -1];
typedef char
	check_d2_MouseInputTables_d2_HoverStartTime_off[offsetof(D2_MOUSEINPUTTABLES, d2_HoverStartTime) == 4 ? 1 : -1];
typedef char
	check_d2_MouseInputTables_d2_ComboCycleIndex_off[offsetof(D2_MOUSEINPUTTABLES, d2_ComboCycleIndex) == 8 ? 1 : -1];
typedef char check_d2_MouseInputTables_d2_MousePressedChildId_off
	[offsetof(D2_MOUSEINPUTTABLES, d2_MousePressedChildId) == 12 ? 1 : -1];
typedef char check_d2_MouseInputTables_d2_ActiveSliderOffsetY_off
	[offsetof(D2_MOUSEINPUTTABLES, d2_ActiveSliderOffsetY) == 16 ? 1 : -1];
typedef char check_d2_MouseInputTables_d2_SavedMouseBottomBound_off
	[offsetof(D2_MOUSEINPUTTABLES, d2_SavedMouseBottomBound) == 20 ? 1 : -1];
typedef char check_d2_MouseInputTables_d2_DialogButtonAction_off
	[offsetof(D2_MOUSEINPUTTABLES, d2_DialogButtonAction) == 24 ? 1 : -1];
typedef char check_d2_MouseInputTables_d2_SavedMouseTopBound_off
	[offsetof(D2_MOUSEINPUTTABLES, d2_SavedMouseTopBound) == 28 ? 1 : -1];
typedef char check_d2_MouseInputTables_tp_d2_HoveredControl_off
	[offsetof(D2_MOUSEINPUTTABLES, tp_d2_HoveredControl) == 32 ? 1 : -1];
#else
typedef struct SHP_STORAGE {
	RGB_COLOR shp_KeyColor;
	unsigned char reserved_3[5];
	int d2_ActiveTextColorPacked16;
	unsigned char reserved_c[4];
	unsigned int shp_HalfPixelMask32;
	int shp_LoadedPalettePointer;
	RGB_COLOR d2_ActiveTextColorRgb;
	unsigned char reserved_1b[1];
	int shp_ShapeBlendMode;
} SHP_STORAGE;
typedef char check_shp_Storage_size[sizeof(SHP_STORAGE) == 32 ? 1 : -1];
typedef char check_shp_Storage_shp_KeyColor_off[offsetof(SHP_STORAGE, shp_KeyColor) == 0 ? 1 : -1];
typedef char
	check_shp_Storage_d2_ActiveTextColorPacked16_off[offsetof(SHP_STORAGE, d2_ActiveTextColorPacked16) == 8 ? 1 : -1];
typedef char check_shp_Storage_shp_HalfPixelMask32_off[offsetof(SHP_STORAGE, shp_HalfPixelMask32) == 16 ? 1 : -1];
typedef char
	check_shp_Storage_shp_LoadedPalettePointer_off[offsetof(SHP_STORAGE, shp_LoadedPalettePointer) == 20 ? 1 : -1];
typedef char check_shp_Storage_d2_ActiveTextColorRgb_off[offsetof(SHP_STORAGE, d2_ActiveTextColorRgb) == 24 ? 1 : -1];
typedef char check_shp_Storage_shp_ShapeBlendMode_off[offsetof(SHP_STORAGE, shp_ShapeBlendMode) == 28 ? 1 : -1];
extern SHP_STORAGE shp_Storage;
#define SHP_KEY_COLOR shp_Storage.shp_KeyColor

typedef struct D2_MOUSEINPUTTABLES {
	int d2_HoverPreviousX;
	int d2_HoverPreviousY;
	int d2_HoverStartTime;
	int d2_ComboCycleIndex;
	int d2_MousePressedChildId;
	int d2_ActiveSliderOffsetY;
	int d2_SavedMouseBottomBound;
	int d2_DialogButtonAction;
	int d2_SavedMouseTopBound;
	int tp_d2_HoveredControl;
} D2_MOUSEINPUTTABLES;
typedef char check_d2_MouseInputTables_size[sizeof(D2_MOUSEINPUTTABLES) == 40 ? 1 : -1];
typedef char
	check_d2_MouseInputTables_d2_HoverPreviousX_off[offsetof(D2_MOUSEINPUTTABLES, d2_HoverPreviousX) == 0 ? 1 : -1];
typedef char
	check_d2_MouseInputTables_d2_HoverPreviousY_off[offsetof(D2_MOUSEINPUTTABLES, d2_HoverPreviousY) == 4 ? 1 : -1];
typedef char
	check_d2_MouseInputTables_d2_HoverStartTime_off[offsetof(D2_MOUSEINPUTTABLES, d2_HoverStartTime) == 8 ? 1 : -1];
typedef char
	check_d2_MouseInputTables_d2_ComboCycleIndex_off[offsetof(D2_MOUSEINPUTTABLES, d2_ComboCycleIndex) == 12 ? 1 : -1];
typedef char check_d2_MouseInputTables_d2_MousePressedChildId_off
	[offsetof(D2_MOUSEINPUTTABLES, d2_MousePressedChildId) == 16 ? 1 : -1];
typedef char check_d2_MouseInputTables_d2_ActiveSliderOffsetY_off
	[offsetof(D2_MOUSEINPUTTABLES, d2_ActiveSliderOffsetY) == 20 ? 1 : -1];
typedef char check_d2_MouseInputTables_d2_SavedMouseBottomBound_off
	[offsetof(D2_MOUSEINPUTTABLES, d2_SavedMouseBottomBound) == 24 ? 1 : -1];
typedef char check_d2_MouseInputTables_d2_DialogButtonAction_off
	[offsetof(D2_MOUSEINPUTTABLES, d2_DialogButtonAction) == 28 ? 1 : -1];
typedef char check_d2_MouseInputTables_d2_SavedMouseTopBound_off
	[offsetof(D2_MOUSEINPUTTABLES, d2_SavedMouseTopBound) == 32 ? 1 : -1];
typedef char check_d2_MouseInputTables_tp_d2_HoveredControl_off
	[offsetof(D2_MOUSEINPUTTABLES, tp_d2_HoveredControl) == 36 ? 1 : -1];
extern D2_MOUSEINPUTTABLES d2_MouseInputTables;
#endif

#if defined(REBREW_GOLD)
extern short d2_CursorScreenY;
typedef char check_d2_CursorScreenY_size[sizeof(d2_CursorScreenY) == 2 ? 1 : -1];

extern short d2_CursorScreenX;
typedef char check_d2_CursorScreenX_size[sizeof(d2_CursorScreenX) == 2 ? 1 : -1];
#else
extern int d2_CursorScreenX;
typedef char check_d2_CursorScreenX_size[sizeof(d2_CursorScreenX) == 4 ? 1 : -1];

extern int d2_CursorScreenY;
typedef char check_d2_CursorScreenY_size[sizeof(d2_CursorScreenY) == 4 ? 1 : -1];
#endif

#if defined(REBREW_GOLD)
typedef struct D2_MOUSE_TAILREGISTRY {
	unsigned char d2_HudRectSlots[1024];
	int d2_MouseChildIndex;
	int d2_HudRectSlotCount;
	unsigned char reserved_408[8];
	unsigned char d2_OverlayLargeTexSlot[12];
	int d2_MousePreviousButton;
	unsigned char d2_OverlayTexSlots[36];
	int he_ActivePromptActorId;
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
} D2_MOUSE_TAILREGISTRY;
typedef char check_d2_mouse_TailRegistry_size[sizeof(D2_MOUSE_TAILREGISTRY) == 1260 ? 1 : -1];
typedef char
	check_d2_mouse_TailRegistry_d2_HudRectSlots_off[offsetof(D2_MOUSE_TAILREGISTRY, d2_HudRectSlots) == 0 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_MouseChildIndex_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_MouseChildIndex) == 1024 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HudRectSlotCount_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HudRectSlotCount) == 1028 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_OverlayLargeTexSlot_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_OverlayLargeTexSlot) == 1040 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_MousePreviousButton_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_MousePreviousButton) == 1052 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_OverlayTexSlots_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_OverlayTexSlots) == 1056 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_he_ActivePromptActorId_off
	[offsetof(D2_MOUSE_TAILREGISTRY, he_ActivePromptActorId) == 1092 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HoverLatchedFlag_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HoverLatchedFlag) == 1096 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HoveredControlId_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HoveredControlId) == 1100 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HoveredWindow_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HoveredWindow) == 1104 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_EditCursorPosX_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_EditCursorPosX) == 1108 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_EditCursorPosY_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_EditCursorPosY) == 1112 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_OverlayCursorSurface_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_OverlayCursorSurface) == 1116 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HoverTextBuffer_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HoverTextBuffer) == 1120 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_ActiveControlMaxLen_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_ActiveControlMaxLen) == 1248 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HoverPreviousControlId_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HoverPreviousControlId) == 1252 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_ActiveControlIdleState_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_ActiveControlIdleState) == 1256 ? 1 : -1];
#elif defined(REBREW_GOLDDETL)
typedef struct D2_MOUSE_TAILREGISTRY {
	D2_HUD_RECT_SLOT d2_HudRectSlots[64];
	int d2_MouseChildIndex;
	int d2_HudRectSlotCount;
	unsigned char reserved_608[8];
	unsigned char d2_OverlayLargeTexSlot[12];
	int d2_MousePreviousButton;
	unsigned char d2_OverlayTexSlots[36];
	int he_ActivePromptActorId;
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
	unsigned char reserved_6ec[20];
} D2_MOUSE_TAILREGISTRY;
typedef char check_d2_mouse_TailRegistry_size[sizeof(D2_MOUSE_TAILREGISTRY) == 1792 ? 1 : -1];
typedef char
	check_d2_mouse_TailRegistry_d2_HudRectSlots_off[offsetof(D2_MOUSE_TAILREGISTRY, d2_HudRectSlots) == 0 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_MouseChildIndex_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_MouseChildIndex) == 1536 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HudRectSlotCount_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HudRectSlotCount) == 1540 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_OverlayLargeTexSlot_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_OverlayLargeTexSlot) == 1552 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_MousePreviousButton_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_MousePreviousButton) == 1564 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_OverlayTexSlots_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_OverlayTexSlots) == 1568 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_he_ActivePromptActorId_off
	[offsetof(D2_MOUSE_TAILREGISTRY, he_ActivePromptActorId) == 1604 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HoverLatchedFlag_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HoverLatchedFlag) == 1608 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HoveredControlId_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HoveredControlId) == 1612 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HoveredWindow_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HoveredWindow) == 1616 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_EditCursorPosX_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_EditCursorPosX) == 1620 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_EditCursorPosY_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_EditCursorPosY) == 1624 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_OverlayCursorSurface_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_OverlayCursorSurface) == 1628 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HoverTextBuffer_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HoverTextBuffer) == 1632 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_ActiveControlMaxLen_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_ActiveControlMaxLen) == 1760 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HoverPreviousControlId_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HoverPreviousControlId) == 1764 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_ActiveControlIdleState_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_ActiveControlIdleState) == 1768 ? 1 : -1];
#else
typedef struct D2_MOUSE_TAILREGISTRY {
	D2_HUD_RECT_SLOT d2_HudRectSlots[64];
	int d2_MouseChildIndex;
	int d2_HudRectSlotCount;
	unsigned char reserved_608[56];
	unsigned char d2_OverlayLargeTexSlot[12];
	int d2_MousePreviousButton;
	unsigned char reserved_650[16];
	unsigned char d2_OverlayTexSlots[36];
	int he_ActivePromptActorId;
	int d2_HoverLatchedFlag;
	unsigned char reserved_68c[4];
	int d2_HoveredControlId;
	int d2_HoveredWindow;
	int d2_EditCursorPosX;
	int d2_EditCursorPosY;
	void* d2_OverlayCursorSurface;
	unsigned char reserved_6a4[28];
	char d2_HoverTextBuffer[128];
	int d2_ActiveControlMaxLen;
	int d2_HoverPreviousControlId;
	unsigned char reserved_748[8];
	int d2_ActiveControlIdleState;
	unsigned char reserved_754[8236];
} D2_MOUSE_TAILREGISTRY;
typedef char check_d2_mouse_TailRegistry_size[sizeof(D2_MOUSE_TAILREGISTRY) == 10112 ? 1 : -1];
typedef char
	check_d2_mouse_TailRegistry_d2_HudRectSlots_off[offsetof(D2_MOUSE_TAILREGISTRY, d2_HudRectSlots) == 0 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_MouseChildIndex_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_MouseChildIndex) == 1536 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HudRectSlotCount_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HudRectSlotCount) == 1540 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_OverlayLargeTexSlot_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_OverlayLargeTexSlot) == 1600 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_MousePreviousButton_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_MousePreviousButton) == 1612 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_OverlayTexSlots_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_OverlayTexSlots) == 1632 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_he_ActivePromptActorId_off
	[offsetof(D2_MOUSE_TAILREGISTRY, he_ActivePromptActorId) == 1668 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HoverLatchedFlag_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HoverLatchedFlag) == 1672 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HoveredControlId_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HoveredControlId) == 1680 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HoveredWindow_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HoveredWindow) == 1684 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_EditCursorPosX_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_EditCursorPosX) == 1688 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_EditCursorPosY_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_EditCursorPosY) == 1692 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_OverlayCursorSurface_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_OverlayCursorSurface) == 1696 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HoverTextBuffer_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HoverTextBuffer) == 1728 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_ActiveControlMaxLen_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_ActiveControlMaxLen) == 1856 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_HoverPreviousControlId_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_HoverPreviousControlId) == 1860 ? 1 : -1];
typedef char check_d2_mouse_TailRegistry_d2_ActiveControlIdleState_off
	[offsetof(D2_MOUSE_TAILREGISTRY, d2_ActiveControlIdleState) == 1872 ? 1 : -1];
#endif
#if defined(REBREW_GOLD)
typedef struct D2_MOUSE_STATE {
	D2_MOUSEINPUTTABLES input_tables;
	D2_MOUSE_TAILREGISTRY tail_registry;
	DISPLAY_COUNTER display_counters[6];
	int xfade_ptr;
} D2_MOUSE_STATE;
typedef char check_d2_MouseState_size[sizeof(D2_MOUSE_STATE) == 1372 ? 1 : -1];
typedef char check_d2_MouseState_input_tables_off[offsetof(D2_MOUSE_STATE, input_tables) == 0 ? 1 : -1];
typedef char check_d2_MouseState_tail_registry_off[offsetof(D2_MOUSE_STATE, tail_registry) == 36 ? 1 : -1];
typedef char check_d2_MouseState_display_counters_off[offsetof(D2_MOUSE_STATE, display_counters) == 1296 ? 1 : -1];
extern D2_MOUSE_STATE d2_MouseState;
#define d2_MouseInputTables d2_MouseState.input_tables
#define d2_mouse_TailRegistry d2_MouseState.tail_registry
#define d2_DisplayCounters d2_MouseState.display_counters
#else
extern D2_MOUSE_TAILREGISTRY d2_mouse_TailRegistry;
#endif

#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLD)
typedef struct D2_PATHTABLES {
	int d2_MainHwnd;
	unsigned char reserved_4[28];
	char d2_HitTextureName[128];
	char d2_ResourceBaseDir[256];
} D2_PATHTABLES;
typedef char check_d2_PathTables_size[sizeof(D2_PATHTABLES) == 416 ? 1 : -1];
typedef char check_d2_PathTables_d2_MainHwnd_off[offsetof(D2_PATHTABLES, d2_MainHwnd) == 0 ? 1 : -1];
typedef char check_d2_PathTables_d2_HitTextureName_off[offsetof(D2_PATHTABLES, d2_HitTextureName) == 32 ? 1 : -1];
typedef char check_d2_PathTables_d2_ResourceBaseDir_off[offsetof(D2_PATHTABLES, d2_ResourceBaseDir) == 160 ? 1 : -1];
#else
typedef struct D2_PATHTABLES {
	int d2_MainHwnd;
	unsigned char reserved_4[28];
	char d2_HitTextureName[128];
	unsigned char reserved_a0[32];
	char d2_ResourceBaseDir[256];
} D2_PATHTABLES;
typedef char check_d2_PathTables_size[sizeof(D2_PATHTABLES) == 448 ? 1 : -1];
typedef char check_d2_PathTables_d2_MainHwnd_off[offsetof(D2_PATHTABLES, d2_MainHwnd) == 0 ? 1 : -1];
typedef char check_d2_PathTables_d2_HitTextureName_off[offsetof(D2_PATHTABLES, d2_HitTextureName) == 32 ? 1 : -1];
typedef char check_d2_PathTables_d2_ResourceBaseDir_off[offsetof(D2_PATHTABLES, d2_ResourceBaseDir) == 192 ? 1 : -1];
#endif
extern D2_PATHTABLES d2_PathTables;

#if defined(REBREW_GOLD)
extern GuiEnt* d2_GuiElementTable;
#else
extern char* d2_GuiElementTable;
#endif
typedef char check_d2_GuiElementTable_size[sizeof(d2_GuiElementTable) == 4 ? 1 : -1];
extern int d2_LineMetricSpan;
typedef char check_d2_LineMetricSpan_size[sizeof(d2_LineMetricSpan) == 4 ? 1 : -1];

extern char* d2_IconTable[32];
typedef char check_d2_IconTable_size[sizeof(d2_IconTable) == 128 ? 1 : -1];
typedef char check_d2_IconTable_count[sizeof(d2_IconTable) / sizeof(d2_IconTable[0]) == 32 ? 1 : -1];
typedef struct D2_VIEWMIDGROUP {
	int d2_DialogCenterY;
	int d2_ScreenHalfWidth;
} D2_VIEWMIDGROUP;
typedef char check_d2_ViewMidGroup_size[sizeof(D2_VIEWMIDGROUP) == 8 ? 1 : -1];
typedef char check_d2_ViewMidGroup_d2_DialogCenterY_off[offsetof(D2_VIEWMIDGROUP, d2_DialogCenterY) == 0 ? 1 : -1];
typedef char check_d2_ViewMidGroup_d2_ScreenHalfWidth_off[offsetof(D2_VIEWMIDGROUP, d2_ScreenHalfWidth) == 4 ? 1 : -1];
extern D2_VIEWMIDGROUP d2_ViewMidGroup;

#if defined(REBREW_GOLD)
typedef struct D2_FRAMEPOOL {
	unsigned char d2_Windows[92544];
	char d2_RadioGroups[1120];
} D2_FRAMEPOOL;
typedef char check_d2_FramePool_size[sizeof(D2_FRAMEPOOL) == 93664 ? 1 : -1];
typedef char check_d2_FramePool_d2_Windows_off[offsetof(D2_FRAMEPOOL, d2_Windows) == 0 ? 1 : -1];
typedef char check_d2_FramePool_d2_RadioGroups_off[offsetof(D2_FRAMEPOOL, d2_RadioGroups) == 92544 ? 1 : -1];
#else
typedef struct D2_FRAMEPOOL {
	unsigned char d2_Windows[93312];
	char d2_RadioGroups[1120];
} D2_FRAMEPOOL;
typedef char check_d2_FramePool_size[sizeof(D2_FRAMEPOOL) == 94432 ? 1 : -1];
typedef char check_d2_FramePool_d2_Windows_off[offsetof(D2_FRAMEPOOL, d2_Windows) == 0 ? 1 : -1];
typedef char check_d2_FramePool_d2_RadioGroups_off[offsetof(D2_FRAMEPOOL, d2_RadioGroups) == 93312 ? 1 : -1];
#endif
extern D2_FRAMEPOOL d2_FramePool;

extern int d2_CursorLayoutHoriz;
typedef char check_d2_CursorLayoutHoriz_size[sizeof(d2_CursorLayoutHoriz) == 4 ? 1 : -1];
extern int d2_CursorPtTop;
typedef char check_d2_CursorPtTop_size[sizeof(d2_CursorPtTop) == 4 ? 1 : -1];

typedef struct D2_CAPTUREOFS {
	int d2_SliderCaptureX;
	int d2_SliderCaptureY;
} D2_CAPTUREOFS;
typedef char check_d2_CaptureOfs_size[sizeof(D2_CAPTUREOFS) == 8 ? 1 : -1];
typedef char check_d2_CaptureOfs_d2_SliderCaptureX_off[offsetof(D2_CAPTUREOFS, d2_SliderCaptureX) == 0 ? 1 : -1];
typedef char check_d2_CaptureOfs_d2_SliderCaptureY_off[offsetof(D2_CAPTUREOFS, d2_SliderCaptureY) == 4 ? 1 : -1];
extern D2_CAPTUREOFS d2_CaptureOfs;
extern char d2_InputPath[256];
typedef char check_d2_InputPath_size[sizeof(d2_InputPath) == 256 ? 1 : -1];
typedef char check_d2_InputPath_elem[sizeof(d2_InputPath[0]) == 1 ? 1 : -1];

typedef struct D2_FIELDDATA {
	UI_FIELD d2_UiFields[128];
} D2_FIELDDATA;
typedef char check_d2_FieldData_size[sizeof(D2_FIELDDATA) == 45056 ? 1 : -1];
typedef char check_d2_FieldData_d2_UiFields_off[offsetof(D2_FIELDDATA, d2_UiFields) == 0 ? 1 : -1];
extern D2_FIELDDATA d2_FieldData;

#if defined(REBREW_GOLD)
typedef struct D2_TEMPLATEPOOL {
	unsigned char d2_Forms[32832];
} D2_TEMPLATEPOOL;
typedef char check_d2_TemplatePool_size[sizeof(D2_TEMPLATEPOOL) == 32832 ? 1 : -1];
typedef char check_d2_TemplatePool_d2_Forms_off[offsetof(D2_TEMPLATEPOOL, d2_Forms) == 0 ? 1 : -1];
#else
typedef struct D2_TEMPLATEPOOL {
	D2_FORM_RECORD d2_Forms[48];
} D2_TEMPLATEPOOL;
typedef char check_d2_TemplatePool_size[sizeof(D2_TEMPLATEPOOL) == 33600 ? 1 : -1];
typedef char check_d2_TemplatePool_d2_Forms_off[offsetof(D2_TEMPLATEPOOL, d2_Forms) == 0 ? 1 : -1];
#endif
extern D2_TEMPLATEPOOL d2_TemplatePool;

#if defined(REBREW_GOLD)
#pragma pack(push, 2)
typedef struct D2_BOUNDSBLOCK {
	int d2_DirtyMaxX;
	int d2_DirtyMaxY;
	int d2_DirtyMinX;
	int d2_DirtyMinY;
	short d2_ScreenHeight;
} D2_BOUNDSBLOCK;
#pragma pack(pop)
typedef char check_d2_BoundsBlock_size[sizeof(D2_BOUNDSBLOCK) == 18 ? 1 : -1];
#else
typedef struct D2_BOUNDSBLOCK {
	int d2_DirtyMaxX;
	int d2_DirtyMaxY;
	int d2_DirtyMinX;
	int d2_DirtyMinY;
	int d2_ScreenHeight;
} D2_BOUNDSBLOCK;
typedef char check_d2_BoundsBlock_size[sizeof(D2_BOUNDSBLOCK) == 20 ? 1 : -1];
#endif
typedef char check_d2_BoundsBlock_d2_DirtyMaxX_off[offsetof(D2_BOUNDSBLOCK, d2_DirtyMaxX) == 0 ? 1 : -1];
typedef char check_d2_BoundsBlock_d2_DirtyMaxY_off[offsetof(D2_BOUNDSBLOCK, d2_DirtyMaxY) == 4 ? 1 : -1];
typedef char check_d2_BoundsBlock_d2_DirtyMinX_off[offsetof(D2_BOUNDSBLOCK, d2_DirtyMinX) == 8 ? 1 : -1];
typedef char check_d2_BoundsBlock_d2_DirtyMinY_off[offsetof(D2_BOUNDSBLOCK, d2_DirtyMinY) == 12 ? 1 : -1];
typedef char check_d2_BoundsBlock_d2_ScreenHeight_off[offsetof(D2_BOUNDSBLOCK, d2_ScreenHeight) == 16 ? 1 : -1];
extern D2_BOUNDSBLOCK d2_BoundsBlock;

#endif /* SRC_DEVELOP_UNITS_D2_V1_D2_STORAGE_H */
