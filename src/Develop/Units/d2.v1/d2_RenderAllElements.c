#include "Develop/Units/d2.v1/d2_control_view_gold.h"
#if defined(REBREW_GOLD)
/* Gold's function has no parameter. The prototype in d2_gui.h stays: other files' register choice depends on it. */
#define d2_RenderAllElements d2_RenderAllElementsTl
/* Gold passes the frame index of the shape helpers as a byte. */
#define d2_DrawShapeFrameDispatch d2_DrawShapeFrameDispatchInt
#endif
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
#undef d2_RenderAllElements
#undef d2_DrawShapeFrameDispatch
void d2_RenderAllElements(void);
int d2_DrawShapeFrameDispatch(int x, int y, void* surf, void* bank, unsigned char frameIdx);
#include "Develop/Units/d2.v1/anim_slot.h"
#include "Develop/Units/d2.v1/gold_window.h"
#endif
#include "Develop/Units/d2.v1/shp_shape_header.h"

#include <stdio.h>

typedef struct {
	int left;
	int top;
	int right;
	int bottom;
} D2_RENDER_CLIP_RECT;
/* SIZE 0x10 */

#if !defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_capacity.h"
#include "Develop/Units/d2.v1/d2_win_view_tl.h"

/* Layout of D3DVIEWPORT8. */
typedef struct {
	int x;
	int y;
	int width;
	int height;
	float min_z;
	float max_z;
} D2_CLIENT_VIEWPORT;
/* SIZE 0x18 */
#endif

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
extern char* d2_CurrentFontBank;
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

extern int tp_d2_SelectedControl;
extern int d2_RenderedFrameCounter;
extern int d2_TooltipTargetElemId;
extern void* d2_TooltipTargetElement;
extern void** d2_ZOrderStack;
extern int d2_GoldUiDrawingSurface;
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;
extern int d2_LastTextHeight;
extern unsigned char g_5fe71c;

void d2_SetClipRect(int left, int top, int right, int bottom);
void d2_DrawSpriteFromSet(int x, int y, int surf, char* font, unsigned char c);
int shp_ShowShapeFromBankMode2(int x, int y, int surface, void* bank, unsigned char idx);
int d2_GetResourceBankEntry(int obj, unsigned int idx);
int d2_FindResourceByName(const char* name);
int d2_SelectFont(int font);
void d2_SetTextColor(unsigned char r, unsigned char g, unsigned char b);
int d2_DrawWordWrappedText();
void d2_AddDirtyRect();
void d2_DrawWindow(int a0, int a1);
void d2_StepFadeOverlay(void* s);
#else
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

extern unsigned g_1052be4;
extern unsigned g_1052bec;
extern int d2_RenderedFrameCounter;
extern char* d2_CurrentFontBank;
extern int d2_ZOrderStack;
extern int d2_LastTextHeight;
extern int d2_CursorHotspotOffsetX;
extern int d2_CursorHotspotOffsetY;
extern int d2_TooltipTargetElemId;
extern int d2_TooltipTargetElement;
extern void* d2_BackdropSurface;
extern float d2_SpriteQuadScaleTable[];

void d2_SetClipRect(int left, int top, int right, int bottom);
void d2_DrawSpriteFromSet(int x, int y, int surf, char* font, int c);
void d2_DrawDimmedSpriteFrame(int x, int y, int surf, char* font, int c);
void d2_DrawHighlightSprite(int x, int y, int surf, char* font, int c);
int d2_FindResourceByName(const char* name);
void d2_FlushQueuedQuads(int a, int b, int c);
void d2_SelectFont(int font);
void d2_DrawWordWrappedText(int x, int y, int w, int h, int surf, char* text, int flags);
void d2_DrawWindow(int a0, int a1);
void d2_GetElementResourceSize(int a, int* w, int* h);
#endif

extern void d2_NoOp();
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0046d3c0 */
/* ADDRESS: GOLDDE 0x0046d3d0 */
void d2_RenderAllElements(void)
{
	char buf[64];
	D2_CONTROL_VIEW_GOLD* e;
	D2_CONTROL_VIEW_GOLD* frame;
	GOLD_GUI_WINDOW* win;
	char* bank;
	char* data;
	int i;
	int x;
	int y;
	int left;
	int right;
	int top;
	int bottom;
	int bx;
	int width;
	int by;
	int tx;
	int ty;
	int flags;
	int font;
	int split;
	int w2;
	int h2;

	i = 0;
	d2_TooltipTargetElemId = 0;
	d2_TooltipTargetElement = 0;
	d2_UpdateAnimations();
	for (; d2_ZOrderStack[i] && i < 0x2fe; i++) {
		e = (D2_CONTROL_VIEW_GOLD*) d2_ZOrderStack[i];
		x = e->x;
		y = e->y;
		if ((!e->f_40.s32 || !*(int*) (e->f_40.p + 0x198)) && e->used && !e->f_38) {
			left = e->clip_left;
			right = e->clip_right;
			top = e->clip_top;
			bottom = e->clip_bottom;
			for (win = (GOLD_GUI_WINDOW*) e->parent.p; win; win = (GOLD_GUI_WINDOW*) frame->parent.p) {
				bx = 0;
				by = 0;
				if ((win->window_flags & 4) && !e->f_6e) {
					bank = d2_GetResourceData(*(int*) &win->unk_270[8]);
					by = ((SHP_SHAPE_HEADER*) d2_GetResourceBankEntry((int) bank, 4))->f_a.u16;
					bx = ((SHP_SHAPE_HEADER*) d2_GetResourceBankEntry((int) bank, 6))->f_6.u16;
				}
				/* Stays unset for an element without a parent; the text clip below tests it. */
				if (left <= ((D2_CONTROL_VIEW_GOLD*) d2_Controls)[win->id].clip_left + bx) {
					left = ((D2_CONTROL_VIEW_GOLD*) d2_Controls)[win->id].clip_left + bx;
				}
				if (right >= ((D2_CONTROL_VIEW_GOLD*) d2_Controls)[win->id].clip_right - bx) {
					right = ((D2_CONTROL_VIEW_GOLD*) d2_Controls)[win->id].clip_right - bx;
				}
				if (top <= ((D2_CONTROL_VIEW_GOLD*) d2_Controls)[win->id].clip_top + by) {
					top = ((D2_CONTROL_VIEW_GOLD*) d2_Controls)[win->id].clip_top + by;
				}
				if (bottom >= ((D2_CONTROL_VIEW_GOLD*) d2_Controls)[win->id].clip_bottom - by) {
					bottom = ((D2_CONTROL_VIEW_GOLD*) d2_Controls)[win->id].clip_bottom - by;
				}
				frame = &((D2_CONTROL_VIEW_GOLD*) d2_Controls)[win->id];
			}
			if (d2_TooltipTargetElement &&
				(e->parent.s32 != d2_TooltipTargetElemId || !*(int*) (((char*) d2_TooltipTargetElement) + 0x30))) {
				d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
				d2_DrawElementTooltip((char*) d2_TooltipTargetElement);
				d2_TooltipTargetElemId = e->parent.s32;
				d2_TooltipTargetElement = 0;
			}
			d2_SetClipRect(left, top, right, bottom);
			switch (e->kind) {
			case 1:
				if (e->overlay_sprite_resource_id != -1) {
					data = d2_GetResourceData(e->overlay_sprite_resource_id);
					d2_DrawSpriteFromSet(
						e->x + e->overlay_sprite_offset_x,
						e->y + e->overlay_sprite_offset_y,
						d2_ScreenSurface,
						data,
						*(unsigned char*) &d2_ResourceOffset
					);
				}
				if (e->flags & 2) {
					if ((&((D2_CONTROL_VIEW_GOLD*) d2_Controls)[d2_CurrentElementId] == e || e->f_28) && !e->hidden) {
						if (e->flags & 1) {
							e->f_2c = 1;
						}
					}
					else if (e->flags & 1) {
						e->f_2c = 0;
					}
				}
				if (e->scale != 0 && e->scale != 1 && e->scale != -1) {
					if (e->f_2c) {
						d2_DrawOrMeasureSpriteFrame(x, y, (char*) d2_ScreenSurface, e->data.p, 0, e->scale, 1);
					}
					else {
						d2_DrawOrMeasureSpriteFrame(x, y, (char*) d2_ScreenSurface, e->data.p, 0, e->scale, 0);
					}
				}
				else {
					if (e->f_44) {
						shp_ShowShapeFromBankMode2(x + e->pad_6c[0], y + e->pad_6c[1], d2_ScreenSurface, e->data.vp, 0);
					}
					if (!e->f_58) {
						d2_DrawSpriteFromSet(x, y, d2_ScreenSurface, e->data.p, 0);
					}
					if (e->f_2c) {
						d2_DrawShapeFrameHighlighted(x, y, d2_ScreenSurface, e->data.p, 0);
					}
					else if (e->f_58) {
						d2_DrawShapeFrameDispatch(x, y, (void*) d2_ScreenSurface, e->data.vp, 0);
					}
					else if (e->f_50) {
						shp_ShowShapeFromBankMode2(x, y, d2_ScreenSurface, e->data.vp, 0);
					}
				}
				if (!e->parent.s32) {
					d2_AddDirtyRect(x, y, d2_LastDrawnShapeWidth, d2_LastDrawnShapeHeight);
				}
				break;
			case 0x11:
				if (e->mode > 0) {
					((void (*)(int, int, int, int)) d2_NoOp)(x, y, d2_ScreenSurface, e->data.s32);
					if (e->mode == 2 && g_5fe71c != 1) {
						((void (*)(int, int, int, int)) d2_NoOp)(x, y, d2_GoldUiDrawingSurface, e->data.s32);
					}
					if (g_5fe71c != 1) {
						e->mode--;
					}
				}
				break;
			case 4:
				d2_DrawAnimSlotFrame(e->f_78.s32, d2_ScreenSurface);
				if (!e->parent.s32) {
					if (d2_AnimationSlots[e->f_78.s32].looping) {
						d2_AddDirtyRect(x, y, e->width + 8, e->height + 8);
					}
					else {
						d2_AddDirtyRect(x, y, e->width, e->height);
					}
				}
				break;
			case 5:
			case 8:
				if (e->overlay_sprite_resource_id != -1) {
					data = d2_GetResourceData(e->overlay_sprite_resource_id);
					d2_DrawSpriteFromSet(
						e->x + e->overlay_sprite_offset_x,
						e->y + e->overlay_sprite_offset_y,
						d2_ScreenSurface,
						data,
						*(unsigned char*) &d2_ResourceOffset
					);
				}
				if (&((D2_CONTROL_VIEW_GOLD*) d2_Controls)[d2_CurrentElementId] != e && !e->f_28) {
					if (e->flags & 1) {
						e->f_2c = 0;
					}
				}
				else if (e->flags & 1) {
					e->f_2c = 1;
				}
				if (e->scale != 0 && e->scale != 1 && e->scale != -1) {
					if (e->f_2c) {
						d2_DrawOrMeasureSpriteFrame(
							x,
							y,
							(char*) d2_ScreenSurface,
							e->data.p,
							e->f_78.s32,
							e->scale,
							1
						);
					}
					else {
						d2_DrawOrMeasureSpriteFrame(
							x,
							y,
							(char*) d2_ScreenSurface,
							e->data.p,
							e->f_78.s32,
							e->scale,
							0
						);
					}
				}
				else {
					if (e->f_44) {
						shp_ShowShapeFromBankMode2(
							x + e->pad_6c[0],
							y + e->pad_6c[1],
							d2_ScreenSurface,
							e->data.vp,
							e->f_78.s32
						);
					}
					if (!e->f_58) {
						d2_DrawSpriteFromSet(x, y, d2_ScreenSurface, e->data.p, e->f_78.s32);
					}
					if (e->f_2c) {
						if (e->flags & 0x80) {
							d2_DrawSpriteFromSet(x, y, d2_ScreenSurface, e->data.p, e->f_78.s32 + 1);
						}
						else {
							d2_DrawShapeFrameHighlighted(x, y, d2_ScreenSurface, e->data.p, e->f_78.s32);
						}
					}
					else if (e->f_58) {
						d2_DrawShapeFrameDispatch(x, y, (void*) d2_ScreenSurface, e->data.vp, e->f_78.s32);
					}
					else if (e->f_50 && e->f_1e4 == 0.0f) {
						shp_ShowShapeFromBankMode2(x, y, d2_ScreenSurface, e->data.vp, e->f_78.s32);
					}
					if (e->f_1e4 != 0.0f) {
						data = e->data.p;
						split = (int) ((1.0f - e->f_1e4) * e->height + y);
						if (bottom < split) {
							split = bottom;
						}
						d2_SetClipRect(left, top, right, split);
						shp_ShowShapeFromBankMode2(x, y, d2_ScreenSurface, data, e->f_78.s32);
						d2_SetClipRect(left, top, right, bottom);
						if (d2_CurrentElementId != e->id) {
							sprintf(buf, "%i%%", (int) ((e->f_1e4 > 1.0 ? 1.0 : e->f_1e4) * 100.0));
							d2_SelectFont(d2_DefaultFontId + 1);
							d2_DrawWordWrappedText(
								e->x,
								e->y + e->height - 0xf,
								*(unsigned short*) (data + 0x2c),
								e->height,
								d2_ScreenSurface,
								buf,
								0x28
							);
						}
					}
				}
				if (e->f_7c.c) {
					if (e->font) {
						d2_SelectFont(e->font);
					}
					if (frame) {
						d2_SetClipRect(left, top, right, bottom);
					}
					else {
						d2_SetClipRect(0, 0, 800, 600);
					}
					flags = 0;
					if (e->f_2c) {
						flags = 2;
					}
					else if (e->f_50) {
						flags = 1;
					}
					if (e->f_5c) {
						flags |= 8;
					}
					if (e->f_60) {
						flags |= 0x10;
					}
					d2_QueryElementResourceSize(e->id, &w2, &h2);
					if (e->f_1cc != -1) {
						tx = e->x + e->f_1cc;
						width = e->width;
					}
					else {
						tx = e->x + w2 + 6;
						width = e->width;
					}
					if (e->f_1d0 != -1) {
						ty = e->y + e->f_1d0;
					}
					else {
						ty = e->y - 1;
					}
					d2_DrawWordWrappedText(tx, ty, width, e->height, d2_ScreenSurface, &e->f_7c.c, flags);
				}
				if (e->f_bc) {
					if (&((D2_CONTROL_VIEW_GOLD*) d2_Controls)[d2_CurrentElementId] == e && !tp_d2_SelectedControl &&
						!(e->flags & 0x40)) {
						d2_TooltipTargetElement = e;
						d2_TooltipTargetElemId = e->parent.s32;
					}
				}
				if (!e->parent.s32) {
					if (e->f_44) {
						d2_AddDirtyRect(x, y, d2_LastDrawnShapeWidth + 8, d2_LastDrawnShapeHeight + 8);
					}
					else {
						d2_AddDirtyRect(x, y, d2_LastDrawnShapeWidth, d2_LastDrawnShapeHeight);
					}
				}
				break;
			case 0x40:
				if (e->mode > 0) {
					d2_SetSurfaceClipRectGold(left, top, right - left, bottom - top, (char*) d2_ScreenSurface);
					d2_DrawWindow(e->f_78.s32, d2_ScreenSurface);
					if ((d2_Windows[e->f_78.s32].window_flags & 0x1000) &&
						*(short*) d2_Windows[e->f_78.s32].unk_268 == 1) {
						d2_DrawWindow(e->f_78.s32, d2_GoldUiDrawingSurface);
					}
					if (!e->parent.s32) {
						if (d2_Windows[e->f_78.s32].window_flags & 0x8000) {
							d2_AddDirtyRect(e->x - 2, e->y - 2, e->width + 4, e->height + 4);
						}
						else {
							d2_AddDirtyRect(e->x, e->y, e->width, e->height);
						}
					}
					d2_SetSurfaceClipRectGold(0, 0, d2_ViewportWidth, d2_ScreenHeight, (char*) d2_ScreenSurface);
				}
				break;
			case 0x41:
				d2_DrawField(e->f_78.s32, d2_ScreenSurface);
				break;
			case 0x43:
				if (e->mode > 0 && !e->f_68) {
					if (e->flags & 2) {
						if (&((D2_CONTROL_VIEW_GOLD*) d2_Controls)[d2_CurrentElementId] != e && !e->f_28) {
							if (e->flags & 1) {
								e->f_2c = 0;
							}
						}
						else if (e->flags & 1) {
							e->f_2c = 1;
						}
					}
					if (e->mode == 2) {
						e->mode = 1;
					}
					font = d2_CurrentFont;
					d2_SelectFont(e->font);
					flags = 0;
					if (e->f_2c) {
						flags = 2;
					}
					else if (e->f_50) {
						flags = 1;
					}
					if (e->f_5c) {
						flags |= 8;
					}
					if (e->f_60) {
						flags |= 0x10;
					}
					if (e->f_44) {
						flags |= 4;
					}
					if (e->f_7c.c) {
						d2_SetTextColor(
							((unsigned char*) e)[0x7d],
							((unsigned char*) e)[0x7e],
							((unsigned char*) e)[0x7f]
						);
						d2_DrawWordWrappedText(
							e->x,
							e->y,
							e->width,
							e->height,
							d2_ScreenSurface,
							e->f_78.p,
							flags | 0x40
						);
					}
					else {
						d2_DrawWordWrappedText(e->x, e->y, e->width, e->height, d2_ScreenSurface, e->f_78.p, flags);
					}
					e->height = d2_LastTextHeight;
					if (!e->parent.s32) {
						d2_AddDirtyRect(e->x, e->y, e->width, e->height);
					}
					d2_SelectFont(font);
				}
				break;
			case 0x44:
				d2_StepFadeOverlay(e->data.vp);
				break;
			case 0x45:
				if (e->parent.s32) {
					d2_SetSurfaceClipRectGold(
						e->clip_left,
						e->clip_top,
						((GOLD_GUI_WINDOW*) e->parent.p)->width,
						((GOLD_GUI_WINDOW*) e->parent.p)->height,
						(char*) d2_ScreenSurface
					);
				}
				d2_DrawValueGauge(e->id, d2_ScreenSurface);
				if (!e->parent.s32) {
					d2_AddDirtyRect(e->x, e->y - 4, e->width, e->height + 8);
				}
				d2_SetSurfaceClipRectGold(0, 0, d2_ViewportWidth, d2_ScreenHeight, (char*) d2_ScreenSurface);
				break;
			case 9:
				d2_DrawTextButton(e->id, d2_ScreenSurface);
				if (!e->parent.s32) {
					d2_AddDirtyRect(e->x, e->y, e->width, e->height);
				}
				break;
			case 0x47:
				e->clip_top = top;
				e->clip_bottom = bottom;
				d2_DrawBitmapElement(e->id, d2_ScreenSurface);
				if (!e->parent.s32) {
					d2_AddDirtyRect(e->x, e->y, e->width, e->height);
				}
				break;
			}
		}
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	}
	if (d2_TooltipTargetElement) {
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		d2_DrawElementTooltip((char*) d2_TooltipTargetElement);
		d2_TooltipTargetElemId = 0;
		d2_TooltipTargetElement = 0;
	}
	if (tp_d2_SelectedControl && (*(unsigned char*) (tp_d2_SelectedControl + 0x28) & 0x80) &&
		*(int*) (tp_d2_SelectedControl + 0x12c) != -1 &&
		*(int*) (tp_d2_SelectedControl + 0x18) > *(int*) (tp_d2_SelectedControl + 0x1c) && io_LeftButtonDoubleClicked) {
		d2_DrawFieldSliderPopup((char*) tp_d2_SelectedControl, d2_ScreenSurface);
	}
	d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	d2_CurrentFontBank = d2_GetResourceData(d2_FindResourceByName("_FONT"));
	d2_FontHeight = 0x18;
	d2_RenderedFrameCounter++;
}
#else
/* ADDRESS: GOLDTL 0x0046a110 */
/* ADDRESS: GOLDDETL 0x0045d900 */
void d2_RenderAllElements(int clearAll)
{
	D2_CLIENT_VIEWPORT viewport;
	D2_CONTROL_TL* e;
	D2_CONTROL_TL* frame;
	D2_WIN_VIEW_TL* win;
	char* data;
	int i;
	int n;
	int x;
	int y;
	int left;
	int right;
	int top;
	int bottom;
	int tx;
	int ty;
	int width;
	int flags;
	int font;
	int split;
	int w2;
	int h2;

	i = 0;
	d2_TooltipTargetElemId = 0;
	d2_TooltipTargetElement = 0;
	d2_UpdateAnimations();
	viewport.x = 0;
	viewport.y = 0;
	viewport.width = d2_ViewportWidth;
	viewport.height = d2_ScreenHeight;
	viewport.min_z = 0.0f;
	viewport.max_z = 1.0f;
	(*(void(__stdcall**)(void*, void*))((int) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0xa0))(
		d3_Direct3DDevice8,
		&viewport
	);
	if (clearAll) {
		(*(void(__stdcall**)(void*, int, void*, int, int, float, int))((int) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0x90))(
			d3_Direct3DDevice8,
			0,
			0,
			1,
			0,
			1.0f,
			0
		);
	}
	else {
		D2_RENDER_CLIP_RECT borders[2];

		n = 0;
		if (g_1052be4 > 0) {
			borders[0].left = 0;
			borders[0].right = d2_ViewportWidth;
			borders[0].top = 0;
			borders[0].bottom = g_1052be4;
			n = 1;
		}
		if (g_1052bec < d2_ScreenHeight - g_1052be4) {
			borders[n].left = 0;
			borders[n].right = d2_ViewportWidth;
			borders[n].top = g_1052bec + g_1052be4;
			borders[n].bottom = d2_ScreenHeight;
			n++;
		}
		if (n) {
			(*(void(__stdcall**)(void*, int, void*, int, int, float, int))((int) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0x90))(
				d3_Direct3DDevice8,
				n,
				borders,
				1,
				0,
				1.0f,
				0
			);
		}
	}
	if (d2_BackdropSurface) {
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		d2_DrawSpriteFromSet(0, 0, d2_ScreenSurface, (char*) d2_BackdropSurface, 0);
	}
	for (; ((D2_CONTROL_TL**) d2_ZOrderStack)[i] && i < d2_ELEMENT_CAPACITY - 2; i++) {
		e = ((D2_CONTROL_TL**) d2_ZOrderStack)[i];
		x = e->x;
		y = e->y;
		if ((!e->value_050 || !*(int*) (e->value_050 + 0x198)) && e->value_004 && !e->value_048) {
			left = e->clip_left;
			right = e->clip_right;
			top = e->clip_top;
			bottom = e->clip_bottom;
			/* Stays unset for an element without a parent; the text clip below tests it. */
			for (win = (D2_WIN_VIEW_TL*) e->parent; win; win = (D2_WIN_VIEW_TL*) frame->parent) {
				frame = &((D2_CONTROL_TL*) d2_Controls)[win->slot];
				if (frame->clip_left > left) {
					left = frame->clip_left;
				}
				if (frame->clip_right < right) {
					right = frame->clip_right;
				}
				if (frame->clip_top > top) {
					top = frame->clip_top;
				}
				if (frame->clip_bottom < bottom) {
					bottom = frame->clip_bottom;
				}
			}
			if (d2_TooltipTargetElement &&
				((int) e->parent != d2_TooltipTargetElemId || !*(int*) (d2_TooltipTargetElement + 0x40))) {
				d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
				d2_DrawElementTooltip((char*) d2_TooltipTargetElement);
				d2_TooltipTargetElemId = (int) e->parent;
				d2_TooltipTargetElement = 0;
			}
			d2_SetClipRect(left, top, right, bottom);
			switch (e->kind) {
			case 1:
				if (e->overlay_sprite_resource_id != -1) {
					data = d2_GetResourceData(e->overlay_sprite_resource_id);
					d2_DrawSpriteFromSet(
						e->x + e->overlay_sprite_offset_x,
						e->y + e->overlay_sprite_offset_y,
						d2_ScreenSurface,
						data,
						d2_ResourceOffset
					);
				}
				if (e->flags_1d0 & 2) {
					if ((&((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId] == e || e->value_038) && !e->disabled) {
						if (e->flags_1d0 & 1) {
							e->value_03c = 1;
						}
					}
					else if (e->flags_1d0 & 1) {
						e->value_03c = 0;
					}
				}
				if (e->value_080 != 0 && e->value_080 != 1 && e->value_080 != -1) {
					float scale = d2_SpriteQuadScaleTable[e->value_080];

					if (e->value_03c) {
						d2_DrawScaledSpriteQuad(x, y, d2_ScreenSurface, e->data, 0, scale, 1);
					}
					else {
						d2_DrawScaledSpriteQuad(x, y, d2_ScreenSurface, e->data, 0, scale, 0);
					}
				}
				else {
					if (!e->value_068) {
						d2_DrawSpriteFromSet(x, y, d2_ScreenSurface, e->data, 0);
					}
					if (e->value_03c) {
						d2_DrawHighlightSprite(x, y, d2_ScreenSurface, e->data, 0);
					}
					else if (e->value_068) {
						d2_DrawSpriteFromSet(x, y, d2_ScreenSurface, e->data, 0);
					}
					else if (e->value_060) {
						d2_DrawDimmedSpriteFrame(x, y, d2_ScreenSurface, e->data, 0);
					}
				}
				break;
			case 4:
				d2_DrawAnimationSlot(e->value_088, d2_ScreenSurface);
				break;
			case 5:
			case 8:
				if (e->overlay_sprite_resource_id != -1) {
					data = d2_GetResourceData(e->overlay_sprite_resource_id);
					d2_DrawSpriteFromSet(
						e->x + e->overlay_sprite_offset_x,
						e->y + e->overlay_sprite_offset_y,
						d2_ScreenSurface,
						data,
						d2_ResourceOffset
					);
				}
				if (&((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId] != e && !e->value_038) {
					if (e->flags_1d0 & 1) {
						e->value_03c = 0;
					}
				}
				else if (e->flags_1d0 & 1) {
					e->value_03c = 1;
				}
				if (e->value_080 != 0 && e->value_080 != 1 && e->value_080 != -1) {
					float scale = d2_SpriteQuadScaleTable[e->value_080];

					if (e->value_03c) {
						d2_DrawScaledSpriteQuad(x, y, d2_ScreenSurface, e->data, e->value_088, scale, 1);
					}
					else {
						d2_DrawScaledSpriteQuad(x, y, d2_ScreenSurface, e->data, e->value_088, scale, 0);
					}
				}
				else {
					if (e->value_03c) {
						d2_DrawHighlightSprite(x, y, d2_ScreenSurface, e->data, e->value_088);
					}
					else if (e->value_060 && e->value_1f4.real == 0.0f) {
						d2_DrawDimmedSpriteFrame(x, y, d2_ScreenSurface, e->data, e->value_088);
					}
					else {
						d2_DrawSpriteFromSet(x, y, d2_ScreenSurface, e->data, e->value_088);
					}
					if (e->value_1f4.real != 0.0f) {
						data = e->data;
						split = (int) ((1.0f - e->value_1f4.real) * e->height) + y;
						if (bottom < split) {
							split = bottom;
						}
						d2_SetClipRect(left, top, right, split);
						d2_DrawDimmedSpriteFrame(x, y, d2_ScreenSurface, data, e->value_088);
						d2_SetClipRect(left, top, right, bottom);
						if (d2_CurrentElementId != e->value_000) {
							char buf[64];

							sprintf(buf, "%i%%", (int) ((e->value_1f4.real > 1.0 ? 1.0 : e->value_1f4.real) * 100.0));
							d2_SelectFont(d2_DefaultFont + 1);
							d2_DrawWordWrappedText(
								e->x,
								e->y + e->height - 0xf,
								*(unsigned short*) (data + 6),
								e->height,
								d2_ScreenSurface,
								buf,
								0x28
							);
						}
					}
				}
				if (e->payload.bytes[0]) {
					if (e->font) {
						d2_SelectFont(e->font);
					}
					if (frame) {
						d2_SetClipRect(left, top, right, bottom);
					}
					else {
						d2_SetClipRect(0, 0, 800, 600);
					}
					flags = 0;
					if (e->value_03c) {
						flags = 2;
					}
					else if (e->value_060) {
						flags = 1;
					}
					if (e->value_06c) {
						flags |= 8;
					}
					if (e->value_070) {
						flags |= 0x10;
					}
					d2_GetElementResourceSize(e->value_000, &w2, &h2);
					if (e->value_1dc != -1) {
						tx = e->x + e->value_1dc;
						width = e->width;
					}
					else {
						tx = e->x + w2 + 6;
						width = e->width;
					}
					if (e->value_1e0 != -1) {
						ty = e->y + e->value_1e0;
					}
					else {
						ty = e->y - 1;
					}
					d2_DrawWordWrappedText(tx, ty, width, e->height, d2_ScreenSurface, (char*) e->payload.bytes, flags);
				}
				if (e->payload.fields.value_0cc) {
					if (&((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId] == e && !tp_d2_SelectedControl &&
						!(e->flags_1d0 & 0x40) && !e->disabled) {
						d2_TooltipTargetElement = (int) e;
						d2_TooltipTargetElemId = (int) e->parent;
					}
				}
				break;
			case 0x40:
				if (e->mode > 0) {
					d2_DrawWindow(e->value_088, d2_ScreenSurface);
				}
				break;
			case 0x41:
				d2_DrawField(e->value_088, d2_ScreenSurface);
				break;
			case 0x43:
				if (e->mode > 0 && !e->value_078) {
					if (e->flags_1d0 & 2) {
						if (&((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId] != e && !e->value_038) {
							if (e->flags_1d0 & 1) {
								e->value_03c = 0;
							}
						}
						else if (e->flags_1d0 & 1) {
							e->value_03c = 1;
						}
					}
					if (e->mode == 2) {
						e->mode = 1;
					}
					font = d2_CurrentFont;
					d2_SelectFont(e->font);
					flags = 0;
					if (e->value_03c) {
						flags = 2;
					}
					else if (e->value_060) {
						flags = 1;
					}
					if (e->value_06c) {
						flags |= 8;
					}
					if (e->value_070) {
						flags |= 0x10;
					}
					if (e->value_054) {
						flags |= 4;
					}
					d2_DrawWordWrappedText(
						e->x,
						e->y,
						e->width,
						e->height,
						d2_ScreenSurface,
						(char*) e->value_088,
						flags
					);
					e->height = d2_LastTextHeight;
					d2_SelectFont(font);
				}
				break;
			case 0x45:
				if (e->parent) {
					d2_SetSurfaceClipRect(
						e->clip_left,
						e->clip_top,
						((D2_WIN_VIEW_TL*) e->parent)->width,
						((D2_WIN_VIEW_TL*) e->parent)->height,
						(char*) d2_ScreenSurface
					);
				}
				d2_DrawValueGauge(e->value_000, d2_ScreenSurface);
				d2_SetSurfaceClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight, (char*) d2_ScreenSurface);
				break;
			case 9:
				d2_DrawTextButton(e->value_000, d2_ScreenSurface);
				break;
			case 0x47:
				e->clip_top = top;
				e->clip_bottom = bottom;
				d2_DrawBitmapElement(e->value_000, d2_ScreenSurface);
				break;
			}
		}
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	}
	if (d2_TooltipTargetElement) {
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		d2_DrawElementTooltip((char*) d2_TooltipTargetElement);
		d2_TooltipTargetElemId = 0;
		d2_TooltipTargetElement = 0;
	}
	if (tp_d2_SelectedControl && (*(signed char*) (tp_d2_SelectedControl + 0x28) & 0x80) &&
		*(int*) (tp_d2_SelectedControl + 0x12c) != -1 &&
		*(int*) (tp_d2_SelectedControl + 0x18) > *(int*) (tp_d2_SelectedControl + 0x1c) && io_LeftButtonDoubleClicked) {
		d2_DrawFieldSliderPopup((char*) tp_d2_SelectedControl, d2_ScreenSurface);
	}
	d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	d2_DrawMouseCursor(d2_CursorHotspotOffsetX, d2_CursorHotspotOffsetY);
	d2_FlushQueuedQuads(0, 0, 0);
	d2_UpdateAllScreenFades();
	d2_CurrentFontBank = (char*) d2_GetResourceData(d2_FindResourceByName("_FONT"));
	d2_FontHeight = 0x18;
	d2_RenderedFrameCounter++;
}
#endif
