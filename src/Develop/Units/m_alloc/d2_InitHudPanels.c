#include <string.h>

/* SIZE 0x5c */
typedef struct {
	int flags;
	int width;
	int height;
	char padc[0x1c];
	int format;
	char pad2c[0x30];
} D2_SURFACE_DESC_HUD;

/* SIZE 0xc */
typedef struct {
	int handle;
	int width;
	int height;
} D2_SURFACE_HUD;

/* SIZE 0x10 */
typedef struct {
	int left;
	int top;
	int right;
	int bottom;
} D2_RECT_HUD;

#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#include "Develop/Units/d3/d3_object.h"
extern int d2_HudClockRectSlot;
extern int d2_HudRightBarSurface;
extern int d2_HudBottomRightSurface;
extern int d2_HudTopBarSurface;
extern int d2_HudTopBarXOffsets[3];
extern int d2_GroundplanElements[15];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int tp_d2_GroundplanSurface;
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"

void d2_SetClipRect(int, int, int, int);
int d2_CreateWindow(int, int, int, int, int);
D2_SURFACE_HUD* d2_CreateSurface(D2_SURFACE_DESC_HUD*, int);
int d2_LockSurface(D2_SURFACE_HUD*);
void d2_DrawShapeToArgbSurface(int, int, char*, D2_SURFACE_HUD*);
void d2_UnlockSurface(D2_SURFACE_HUD*);
int d2_CreateTiledSurface(int, int, int, int, D2_SURFACE_HUD*, int);
void d2_ReleaseSurface(D2_SURFACE_HUD*);
void d2_ClearSurface(D2_SURFACE_HUD*);
int d2_CreateElement(int, int, int);
void d2_SetSlotVisibility(int, int);

/* ADDRESS: GOLDTL 0x00526db0 */
/* ADDRESS: GOLDDETL 0x00510060 */
void d2_InitHudPanels(char* name)
{
	D2_SURFACE_DESC_HUD desc2;
	D2_SURFACE_DESC_HUD desc;
	int descriptorSize;
	D2_SURFACE_DESC_HUD* surfaceDescriptor;
	char* themeResourceData;
	D2_SURFACE_HUD* surface;

	d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	d2_HudClockRectSlot = d2_AllocHudRectSlot(d2_ViewportWidth - 0x50, 0x11, 0x30, 0x30, 0);
	d2_HudTopBarWindowId = d2_CreateWindow(4, 0xa, 0x288, 0x30, 0);
	d2_CenterWindow(d2_HudTopBarWindowId, 1);
	themeResourceData = d2_LoadObj((int) name, 0);
	descriptorSize = sizeof(desc);
	surfaceDescriptor = &desc;
	/*
	 * The reference zero-fills with the hand-written block-fill prelude no
	 * msvc6 C spelling emits (archived docs/codegen-walls.md 6b).
	 */
	__asm {
		mov edi, surfaceDescriptor
		mov ebx, descriptorSize
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L1
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L1:
		add ecx, ebx
		rep stosb
	}
	desc.width = d3_ScreenWidth;
	desc.height = d3_ScreenHeight;
	desc.format = 0x15;
	surface = d2_CreateSurface(&desc, 0x20);
	if (surface != 0) {
		if (d2_LockSurface(surface) != 0) {
			d2_DrawShapeToArgbSurface(0, 0, themeResourceData + *(int*) (themeResourceData + 0x45), surface);
			d2_UnlockSurface(surface);
		}
		d2_HudRightBarSurface =
			d2_CreateTiledSurface(surface->width - 0x80, 0, 0x80, surface->height - 0x80, surface, 0);
		d2_HudBottomRightSurface =
			d2_CreateTiledSurface(surface->width - 0x100, surface->height - 0x80, 0x100, 0x80, surface, 0);
		d2_HudTopBarSurface =
			d2_CreateTiledSurface(d2_HudTopBarXOffsets[main_ResolutionIndex], 0, 0x288, 0x40, surface, 0);
		d2_ReleaseSurface(surface);
	}
	m_FreeTracked(themeResourceData);
	memset(d2_GroundplanElements, 0xff, sizeof(d2_GroundplanElements));
	(*(char**) &d2_HudThemeResourceId) = name;
	((D2_RECT_HUD*) &d2_DirtyMaxX)->right = ((D2_RECT_HUD*) &d3_ViewportLeft_2)->right;
	((D2_RECT_HUD*) &d2_DirtyMaxX)->left = ((D2_RECT_HUD*) &d3_ViewportLeft_2)->left;
	((D2_RECT_HUD*) &d2_DirtyMaxX)->top = ((D2_RECT_HUD*) &d3_ViewportLeft_2)->top;
	((D2_RECT_HUD*) &d2_DirtyMaxX)->bottom = ((D2_RECT_HUD*) &d3_ViewportLeft_2)->bottom;
	memset(&desc2, 0, sizeof(desc2));
	desc2.width = 0x68;
	desc2.height = 0x6e;
	desc2.format = 0x15;
	(*(D2_SURFACE_HUD**) &tp_d2_GroundplanSurface) = d2_CreateSurface(&desc2, 3);
	d2_ClearSurface((*(D2_SURFACE_HUD**) &tp_d2_GroundplanSurface));
	d2_EventBarToggleButtonId = d2_CreateElement(0x286, 0x23c, 0x544);
	((D2_CONTROL_TL*) d2_Controls)[d2_EventBarToggleButtonId].value_05c = 1;
	d2_SetSlotVisibility(d2_EventBarToggleButtonId, 0);
}
