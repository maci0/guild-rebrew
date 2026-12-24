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
	struct {
		D2_RENDER_CLIP_RECT screen;
		float uv[2];
	} loc;
	union {
		D2_RENDER_CLIP_RECT clip[2];
		char buf[40];
	} u;
	char* ent;
	char* child;
	char* e2;
	char* font;
	int i;
	int n;
	int dx;
	int dy;
	int left;
	int right;
	int top;
	int bottom;
	int t;
	int flags;
	int v;
	int y2;
	int w2;
	int h2;
	float f;

	i = 0;
	d2_TooltipTargetElemId = 0;
	d2_TooltipTargetElement = 0;
	d2_UpdateAnimations();
	loc.screen.left = 0;
	loc.screen.top = 0;
	loc.screen.right = d2_ViewportWidth;
	loc.screen.bottom = d2_ScreenHeight;
	loc.uv[0] = 0.0f;
	loc.uv[1] = 1.0f;
	(*(void(__stdcall**)(void*, void*))((int) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0xa0))(
		d3_Direct3DDevice8,
		&loc.screen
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
		n = 0;
		if (g_1052be4 > 0) {
			u.clip[0].left = 0;
			u.clip[0].right = d2_ViewportWidth;
			u.clip[0].top = 0;
			u.clip[0].bottom = g_1052be4;
			n = 1;
		}
		if (g_1052bec < d2_ScreenHeight - g_1052be4) {
			u.clip[n].left = 0;
			u.clip[n].right = d2_ViewportWidth;
			u.clip[n].top = g_1052bec + g_1052be4;
			u.clip[n].bottom = d2_ScreenHeight;
			n++;
		}
		if (n) {
			(*(void(__stdcall**)(void*, int, void*, int, int, float, int))((int) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0x90))(
				d3_Direct3DDevice8,
				n,
				u.clip,
				1,
				0,
				1.0f,
				0
			);
		}
	}
	if ((*(int*) &d2_BackdropSurface)) {
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		d2_DrawSpriteFromSet(0, 0, d2_ScreenSurface, (char*) (*(int*) &d2_BackdropSurface), 0);
	}
	if (!*(char**) d2_ZOrderStack) {
		goto draw_target_tooltip;
	}
	while (1) {
		if (i >= 0x3fe) {
			goto draw_target_tooltip;
		}
		ent = *(char**) ((char*) d2_ZOrderStack + i * 4);
		dy = ((D2_CONTROL_TL*) ent)->y;
		dx = ((D2_CONTROL_TL*) ent)->x;
		if ((!((D2_CONTROL_TL*) ent)->value_050 || !*(int*) (((D2_CONTROL_TL*) ent)->value_050 + 0x198)) &&
			((D2_CONTROL_TL*) ent)->value_004 && !((D2_CONTROL_TL*) ent)->value_048) {
			right = ((D2_CONTROL_TL*) ent)->clip_right;
			top = ((D2_CONTROL_TL*) ent)->clip_top;
			child = *(char**) &((D2_CONTROL_TL*) ent)->parent;
			left = ((D2_CONTROL_TL*) ent)->clip_left;
			bottom = ((D2_CONTROL_TL*) ent)->clip_bottom;
			if (child) {
				do {
					e2 = ((char*) &((D2_CONTROL_TL*) d2_Controls)[*(int*) (child + 0x27c)]);
					child = e2;
					if ((*(D2_CONTROL_TL*) e2).clip_left > left) {
						left = (*(D2_CONTROL_TL*) e2).clip_left;
					}
					if ((*(D2_CONTROL_TL*) e2).clip_top > top) {
						top = (*(D2_CONTROL_TL*) e2).clip_top;
					}
					if ((*(D2_CONTROL_TL*) e2).clip_right < right) {
						right = (*(D2_CONTROL_TL*) e2).clip_right;
					}
					if ((*(D2_CONTROL_TL*) e2).clip_bottom < bottom) {
						bottom = (*(D2_CONTROL_TL*) e2).clip_bottom;
					}
				} while (child = *(char**) (&(*(D2_CONTROL_TL*) e2).parent));
			}
			if (d2_TooltipTargetElement && (*(int*) &((D2_CONTROL_TL*) ent)->parent != d2_TooltipTargetElemId ||
											!*(int*) (d2_TooltipTargetElement + 0x40))) {
				d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
				d2_DrawElementTooltip((char*) d2_TooltipTargetElement);
				d2_TooltipTargetElemId = *(int*) &((D2_CONTROL_TL*) ent)->parent;
				d2_TooltipTargetElement = 0;
			}
			d2_SetClipRect(left, top, right, bottom);
			switch (((D2_CONTROL_TL*) ent)->kind) {
			case 1:
				if (((D2_CONTROL_TL*) ent)->overlay_sprite_resource_id != -1) {
					font = d2_GetResourceData(((D2_CONTROL_TL*) ent)->overlay_sprite_resource_id);
					d2_DrawSpriteFromSet(
						((D2_CONTROL_TL*) ent)->overlay_sprite_offset_x + (*(int*) (ent + 0x10)),
						((D2_CONTROL_TL*) ent)->overlay_sprite_offset_y + (*(int*) (ent + 0x14)),
						d2_ScreenSurface,
						font,
						d2_ResourceOffset
					);
				}
				if (((D2_CONTROL_TL*) ent)->flags_1d0 & 2) {
					if (((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId]) == ent ||
						((D2_CONTROL_TL*) ent)->value_038) {
						if (!((D2_CONTROL_TL*) ent)->disabled) {
							if (((D2_CONTROL_TL*) ent)->flags_1d0 & 1) {
								((D2_CONTROL_TL*) ent)->value_03c = 1;
							}
						}
						else if (((D2_CONTROL_TL*) ent)->flags_1d0 & 1) {
							((D2_CONTROL_TL*) ent)->value_03c = 0;
						}
					}
					else if (((D2_CONTROL_TL*) ent)->flags_1d0 & 1) {
						((D2_CONTROL_TL*) ent)->value_03c = 0;
					}
				}
				v = ((D2_CONTROL_TL*) ent)->value_080;
				if (v != 0 && v != 1 && v != -1) {
					f = d2_SpriteQuadScaleTable[v];
					if (((D2_CONTROL_TL*) ent)->value_03c) {
						d2_DrawScaledSpriteQuad(dx, dy, d2_ScreenSurface, ((D2_CONTROL_TL*) ent)->data, 0, f, 1);
					}
					else {
						d2_DrawScaledSpriteQuad(dx, dy, d2_ScreenSurface, ((D2_CONTROL_TL*) ent)->data, 0, f, 0);
					}
				}
				else {
					if (!((D2_CONTROL_TL*) ent)->value_068) {
						d2_DrawSpriteFromSet(dx, dy, d2_ScreenSurface, *(char**) &((D2_CONTROL_TL*) ent)->data, 0);
					}
					if (((D2_CONTROL_TL*) ent)->value_03c) {
						d2_DrawHighlightSprite(dx, dy, d2_ScreenSurface, *(char**) &((D2_CONTROL_TL*) ent)->data, 0);
					}
					else if (((D2_CONTROL_TL*) ent)->value_068) {
						d2_DrawSpriteFromSet(dx, dy, d2_ScreenSurface, *(char**) &((D2_CONTROL_TL*) ent)->data, 0);
					}
					else if (((D2_CONTROL_TL*) ent)->value_060) {
						d2_DrawDimmedSpriteFrame(dx, dy, d2_ScreenSurface, *(char**) &((D2_CONTROL_TL*) ent)->data, 0);
					}
				}
				break;
			case 4:
				d2_DrawAnimationSlot(((D2_CONTROL_TL*) ent)->value_088, d2_ScreenSurface);
				break;
			case 5:
			case 8:
				if (((D2_CONTROL_TL*) ent)->overlay_sprite_resource_id != -1) {
					font = d2_GetResourceData(((D2_CONTROL_TL*) ent)->overlay_sprite_resource_id);
					d2_DrawSpriteFromSet(
						((D2_CONTROL_TL*) ent)->overlay_sprite_offset_x + (*(int*) (ent + 0x10)),
						((D2_CONTROL_TL*) ent)->overlay_sprite_offset_y + (*(int*) (ent + 0x14)),
						d2_ScreenSurface,
						font,
						d2_ResourceOffset
					);
				}
				if (((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId]) != ent &&
					!((D2_CONTROL_TL*) ent)->value_038) {
					if (((D2_CONTROL_TL*) ent)->flags_1d0 & 1) {
						((D2_CONTROL_TL*) ent)->value_03c = 0;
					}
				}
				else if (((D2_CONTROL_TL*) ent)->flags_1d0 & 1) {
					((D2_CONTROL_TL*) ent)->value_03c = 1;
				}
				v = ((D2_CONTROL_TL*) ent)->value_080;
				if (v != 0 && v != 1 && v != -1) {
					f = d2_SpriteQuadScaleTable[v];
					if (((D2_CONTROL_TL*) ent)->value_03c) {
						d2_DrawScaledSpriteQuad(
							dx,
							dy,
							d2_ScreenSurface,
							((D2_CONTROL_TL*) ent)->data,
							((D2_CONTROL_TL*) ent)->value_088,
							f,
							1
						);
					}
					else {
						d2_DrawScaledSpriteQuad(
							dx,
							dy,
							d2_ScreenSurface,
							((D2_CONTROL_TL*) ent)->data,
							((D2_CONTROL_TL*) ent)->value_088,
							f,
							0
						);
					}
					goto draw_caption;
				}
				if (((D2_CONTROL_TL*) ent)->value_03c) {
					d2_DrawHighlightSprite(
						dx,
						dy,
						d2_ScreenSurface,
						*(char**) &((D2_CONTROL_TL*) ent)->data,
						((D2_CONTROL_TL*) ent)->value_088
					);
					goto draw_dimmed_progress_overlay;
				}
				else if (!(((D2_CONTROL_TL*) ent)->value_060)) {
					d2_DrawSpriteFromSet(
						dx,
						dy,
						d2_ScreenSurface,
						*(char**) &((D2_CONTROL_TL*) ent)->data,
						((D2_CONTROL_TL*) ent)->value_088
					);
				}
				else {
					if (((D2_CONTROL_TL*) ent)->value_1f4.real == flt_0_0) {
						d2_DrawDimmedSpriteFrame(
							dx,
							dy,
							d2_ScreenSurface,
							*(char**) &((D2_CONTROL_TL*) ent)->data,
							((D2_CONTROL_TL*) ent)->value_088
						);
						goto draw_dimmed_progress_overlay;
					}
					else {
						d2_DrawSpriteFromSet(
							dx,
							dy,
							d2_ScreenSurface,
							*(char**) &((D2_CONTROL_TL*) ent)->data,
							((D2_CONTROL_TL*) ent)->value_088
						);
					}
				}
			draw_dimmed_progress_overlay:
				if (((D2_CONTROL_TL*) ent)->value_1f4.real != flt_0_0) {
					y2 = (int) ((1.0f - ((D2_CONTROL_TL*) ent)->value_1f4.real) *
								(float) ((D2_CONTROL_TL*) ent)->height) +
						 dy;
					if (bottom < y2) {
						y2 = bottom;
					}
					d2_SetClipRect(left, top, right, y2);
					d2_DrawDimmedSpriteFrame(
						dx,
						dy,
						d2_ScreenSurface,
						*(char**) &((D2_CONTROL_TL*) ent)->data,
						((D2_CONTROL_TL*) ent)->value_088
					);
					d2_SetClipRect(left, top, right, bottom);
					if (d2_CurrentElementId != ((D2_CONTROL_TL*) ent)->value_000) {
						child = *(char**) &((D2_CONTROL_TL*) ent)->data;
						f = ((D2_CONTROL_TL*) ent)->value_1f4.real > 1.0 ? 1.0 : ((D2_CONTROL_TL*) ent)->value_1f4.real;
						sprintf(u.buf, "%i%%", (int) (f * 100.0));
						d2_SelectFont(d2_DefaultFont + 1);
						d2_DrawWordWrappedText(
							dx,
							dy + ((D2_CONTROL_TL*) ent)->height - 0xf,
							*(unsigned short*) (child + 6),
							((D2_CONTROL_TL*) ent)->height,
							d2_ScreenSurface,
							u.buf,
							0x28
						);
					}
				}
			draw_caption:
				if (ent[0x8c]) {
					if (((D2_CONTROL_TL*) ent)->font) {
						d2_SelectFont(((D2_CONTROL_TL*) ent)->font);
					}
					if (e2) {
						d2_SetClipRect(left, top, right, bottom);
					}
					else {
						d2_SetClipRect(0, 0, 0x320, 0x258);
					}
					flags = 0;
					if (((D2_CONTROL_TL*) ent)->value_03c) {
						flags = 2;
					}
					else if (((D2_CONTROL_TL*) ent)->value_060) {
						flags = 1;
					}
					if (((D2_CONTROL_TL*) ent)->value_06c) {
						flags |= 8;
					}
					if (((D2_CONTROL_TL*) ent)->value_070) {
						flags |= 0x10;
					}
					d2_GetElementResourceSize(((D2_CONTROL_TL*) ent)->value_000, &w2, &h2);
					if (((D2_CONTROL_TL*) ent)->value_1dc != -1) {
						t = dx + ((D2_CONTROL_TL*) ent)->value_1dc;
					}
					else {
						t = w2 + dx + 6;
					}
					if (((D2_CONTROL_TL*) ent)->value_1e0 != -1) {
						v = dy + ((D2_CONTROL_TL*) ent)->value_1e0;
					}
					else {
						v = dy - 1;
					}
					d2_DrawWordWrappedText(
						t,
						v,
						((D2_CONTROL_TL*) ent)->width,
						((D2_CONTROL_TL*) ent)->height,
						d2_ScreenSurface,
						ent + 0x8c,
						flags
					);
				}
				if (ent[0xcc]) {
					if (((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId]) == ent &&
						!tp_d2_SelectedControl && !(((D2_CONTROL_TL*) ent)->flags_1d0 & 0x40) &&
						!((D2_CONTROL_TL*) ent)->disabled) {
						d2_TooltipTargetElement = (int) ent;
						d2_TooltipTargetElemId = *(int*) &((D2_CONTROL_TL*) ent)->parent;
					}
				}
				break;
			case 9:
				d2_DrawTextButton(((D2_CONTROL_TL*) ent)->value_000, d2_ScreenSurface);
				break;
			case 0x40:
				if (((D2_CONTROL_TL*) ent)->mode <= 0) {
					break;
				}
				d2_DrawWindow(((D2_CONTROL_TL*) ent)->value_088, d2_ScreenSurface);
				break;
			case 0x41:
				d2_DrawField(((D2_CONTROL_TL*) ent)->value_088, d2_ScreenSurface);
				break;
			case 0x43:
				if (((D2_CONTROL_TL*) ent)->mode <= 0) {
					break;
				}
				if (((D2_CONTROL_TL*) ent)->value_078) {
					break;
				}
				if (((D2_CONTROL_TL*) ent)->flags_1d0 & 2) {
					if (((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId]) == ent ||
						((D2_CONTROL_TL*) ent)->value_038) {
						if (((D2_CONTROL_TL*) ent)->flags_1d0 & 1) {
							((D2_CONTROL_TL*) ent)->value_03c = 1;
						}
					}
					else if (((D2_CONTROL_TL*) ent)->flags_1d0 & 1) {
						((D2_CONTROL_TL*) ent)->value_03c = 0;
					}
				}
				if (((D2_CONTROL_TL*) ent)->mode == 2) {
					((D2_CONTROL_TL*) ent)->mode = 1;
				}
				t = d2_CurrentFont;
				d2_SelectFont(((D2_CONTROL_TL*) ent)->font);
				flags = 0;
				if (((D2_CONTROL_TL*) ent)->value_03c) {
					flags = 2;
				}
				else if (((D2_CONTROL_TL*) ent)->value_060) {
					flags = 1;
				}
				if (((D2_CONTROL_TL*) ent)->value_06c) {
					flags |= 8;
				}
				if (((D2_CONTROL_TL*) ent)->value_070) {
					flags |= 0x10;
				}
				if (((D2_CONTROL_TL*) ent)->value_054) {
					flags |= 4;
				}
				d2_DrawWordWrappedText(
					dx,
					dy,
					((D2_CONTROL_TL*) ent)->width,
					((D2_CONTROL_TL*) ent)->height,
					d2_ScreenSurface,
					(char*) ((D2_CONTROL_TL*) ent)->value_088,
					flags
				);
				((D2_CONTROL_TL*) ent)->height = d2_LastTextHeight;
				d2_SelectFont(t);
				break;
			case 0x45:
				if (*(int*) &((D2_CONTROL_TL*) ent)->parent) {
					child = *(char**) &((D2_CONTROL_TL*) ent)->parent;
					d2_SetSurfaceClipRect(
						((D2_CONTROL_TL*) ent)->clip_left,
						((D2_CONTROL_TL*) ent)->clip_top,
						*(int*) (child + 0xc),
						*(int*) (child + 0x10),
						(char*) d2_ScreenSurface
					);
				}
				d2_DrawValueGauge(((D2_CONTROL_TL*) ent)->value_000, d2_ScreenSurface);
				d2_SetSurfaceClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight, (char*) d2_ScreenSurface);
				break;
			case 0x47:
				((D2_CONTROL_TL*) ent)->clip_top = top;
				((D2_CONTROL_TL*) ent)->clip_bottom = bottom;
				d2_DrawBitmapElement(((D2_CONTROL_TL*) ent)->value_000, d2_ScreenSurface);
				break;
			}
		}
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		i++;
		if (!*(char**) ((char*) d2_ZOrderStack + i * 4)) {
			break;
		}
	}
draw_target_tooltip:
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
