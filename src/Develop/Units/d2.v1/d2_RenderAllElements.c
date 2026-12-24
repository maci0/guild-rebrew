#include "Develop/Units/d2.v1/d2_control_view_gold.h"
#if defined(REBREW_GOLD)
/* Gold's function has no parameter. The prototype in d2_gui.h stays: other files' register choice depends on it. */
#define d2_RenderAllElements d2_RenderAllElementsTl
#endif
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
#undef d2_RenderAllElements
void d2_RenderAllElements(void);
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

void d2_SetClipRect(int left, int top, int right, int bottom);
void d2_DrawSpriteFromSet(int x, int y, int surf, char* font, unsigned char c);
int shp_ShowShapeFromBankMode2(int x, int y, int surface, void* bank, int idx);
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
	char buf[40];
	char* ent;
	char* child;
	char* e2;
	char* font;
	int i;
	int dx;
	int dy;
	int left;
	int right;
	int top;
	int bottom;
	int bx;
	int by;
	int t;
	int flags;
	int v;
	int y2;
	int w2;
	int h2;
	int surf;
	float f;
	char* bank;
	char* entry;

	i = 0;
	d2_TooltipTargetElemId = 0;
	d2_TooltipTargetElement = 0;
	d2_UpdateAnimations();
	if (!*(char**) d2_ZOrderStack) {
		goto done_loop;
	}
	while (1) {
		if (i >= 0x2fe) {
			goto done_loop;
		}
		ent = ((char**) d2_ZOrderStack)[i];
		dx = ((D2_CONTROL_VIEW_GOLD*) ent)->x;
		dy = ((D2_CONTROL_VIEW_GOLD*) ent)->y;
		if ((!((D2_CONTROL_VIEW_GOLD*) ent)->f_40.s32 || !*(int*) (((D2_CONTROL_VIEW_GOLD*) ent)->f_40.p + 0x198)) &&
			((D2_CONTROL_VIEW_GOLD*) ent)->used && !((D2_CONTROL_VIEW_GOLD*) ent)->f_38) {
			top = ((D2_CONTROL_VIEW_GOLD*) ent)->clip_top;
			left = ((D2_CONTROL_VIEW_GOLD*) ent)->clip_left;
			right = ((D2_CONTROL_VIEW_GOLD*) ent)->clip_right;
			bottom = ((D2_CONTROL_VIEW_GOLD*) ent)->clip_bottom;
			child = ((D2_CONTROL_VIEW_GOLD*) ent)->parent.p;
			while (child) {
				bx = 0;
				by = 0;
				if ((*(unsigned char*) (child + 0x0c) & 4) && !ent[0x6e]) {
					bank = d2_GetResourceData(*(int*) (child + 0x278));
					entry = (char*) d2_GetResourceBankEntry((int) bank, 4);
					by = ((SHP_SHAPE_HEADER*) entry)->f_a.u16;
					entry = (char*) d2_GetResourceBankEntry((int) bank, 6);
					bx = ((SHP_SHAPE_HEADER*) entry)->f_6.u16;
				}
				e2 = (char*) d2_Controls + *(int*) (child + 0x26c) * 0x2ec;
				if (left <= ((D2_CONTROL_VIEW_GOLD*) e2)->clip_left + bx) {
					left = ((D2_CONTROL_VIEW_GOLD*) e2)->clip_left + bx;
				}
				if (right >= ((D2_CONTROL_VIEW_GOLD*) e2)->clip_right - bx) {
					right = ((D2_CONTROL_VIEW_GOLD*) e2)->clip_right - bx;
				}
				if (top <= ((D2_CONTROL_VIEW_GOLD*) e2)->clip_top + by) {
					top = ((D2_CONTROL_VIEW_GOLD*) e2)->clip_top + by;
				}
				if (bottom >= ((D2_CONTROL_VIEW_GOLD*) e2)->clip_bottom - by) {
					bottom = ((D2_CONTROL_VIEW_GOLD*) e2)->clip_bottom - by;
				}
				child = ((D2_CONTROL_VIEW_GOLD*) e2)->parent.p;
			}
			if (d2_TooltipTargetElement && (((D2_CONTROL_VIEW_GOLD*) ent)->parent.s32 != d2_TooltipTargetElemId ||
											!*(int*) (((char*) d2_TooltipTargetElement) + 0x30))) {
				d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
				d2_DrawElementTooltip(((char*) d2_TooltipTargetElement));
				d2_TooltipTargetElemId = ((D2_CONTROL_VIEW_GOLD*) ent)->parent.s32;
				d2_TooltipTargetElement = 0;
			}
			d2_SetClipRect(left, top, right, bottom);
			surf = d2_ScreenSurface;
			switch (((D2_CONTROL_VIEW_GOLD*) ent)->kind) {
			case 1:
				if (((D2_CONTROL_VIEW_GOLD*) ent)->overlay_sprite_resource_id != -1) {
					font = d2_GetResourceData(((D2_CONTROL_VIEW_GOLD*) ent)->overlay_sprite_resource_id);
					d2_DrawSpriteFromSet(
						dx + ((D2_CONTROL_VIEW_GOLD*) ent)->overlay_sprite_offset_x,
						dy + ((D2_CONTROL_VIEW_GOLD*) ent)->overlay_sprite_offset_y,
						surf,
						font,
						*(unsigned char*) &d2_ResourceOffset
					);
				}
				if (((D2_CONTROL_VIEW_GOLD*) ent)->flags & 2) {
					if ((char*) d2_Controls + d2_CurrentElementId * 0x2ec == ent ||
						!((D2_CONTROL_VIEW_GOLD*) ent)->f_28) {
						if (!((D2_CONTROL_VIEW_GOLD*) ent)->hidden) {
							if (((D2_CONTROL_VIEW_GOLD*) ent)->flags & 1) {
								((D2_CONTROL_VIEW_GOLD*) ent)->f_2c = 1;
							}
						}
						else if (((D2_CONTROL_VIEW_GOLD*) ent)->flags & 1) {
							((D2_CONTROL_VIEW_GOLD*) ent)->f_2c = 0;
						}
					}
					else if (((D2_CONTROL_VIEW_GOLD*) ent)->flags & 1) {
						((D2_CONTROL_VIEW_GOLD*) ent)->f_2c = 0;
					}
				}
				v = ((D2_CONTROL_VIEW_GOLD*) ent)->scale;
				if (v != 0 && v != 1 && v != -1) {
					if (((D2_CONTROL_VIEW_GOLD*) ent)->f_2c) {
						d2_DrawOrMeasureSpriteFrame(
							dx,
							dy,
							(char*) surf,
							((D2_CONTROL_VIEW_GOLD*) ent)->data.p,
							0,
							v,
							1
						);
					}
					else {
						d2_DrawOrMeasureSpriteFrame(
							dx,
							dy,
							(char*) surf,
							((D2_CONTROL_VIEW_GOLD*) ent)->data.p,
							0,
							v,
							0
						);
					}
				}
				else {
					if (!((D2_CONTROL_VIEW_GOLD*) ent)->f_58) {
						d2_DrawSpriteFromSet(dx, dy, surf, ((D2_CONTROL_VIEW_GOLD*) ent)->data.p, 0);
					}
					if (((D2_CONTROL_VIEW_GOLD*) ent)->f_2c) {
						d2_DrawShapeFrameHighlighted(dx, dy, surf, ((D2_CONTROL_VIEW_GOLD*) ent)->data.p, 0);
					}
					else if (((D2_CONTROL_VIEW_GOLD*) ent)->f_58) {
						d2_DrawShapeFrameDispatch(dx, dy, (void*) surf, ((D2_CONTROL_VIEW_GOLD*) ent)->data.vp, 0);
					}
					else if (((D2_CONTROL_VIEW_GOLD*) ent)->f_50) {
						shp_ShowShapeFromBankMode2(dx, dy, surf, ((D2_CONTROL_VIEW_GOLD*) ent)->data.vp, 0);
					}
				}
				break;
			case 4:
				d2_DrawAnimSlotFrame(((D2_CONTROL_VIEW_GOLD*) ent)->f_78.s32, surf);
				break;
			case 5:
			case 8:
				if (((D2_CONTROL_VIEW_GOLD*) ent)->overlay_sprite_resource_id != -1) {
					font = d2_GetResourceData(((D2_CONTROL_VIEW_GOLD*) ent)->overlay_sprite_resource_id);
					d2_DrawSpriteFromSet(
						dx + ((D2_CONTROL_VIEW_GOLD*) ent)->overlay_sprite_offset_x,
						dy + ((D2_CONTROL_VIEW_GOLD*) ent)->overlay_sprite_offset_y,
						surf,
						font,
						*(unsigned char*) &d2_ResourceOffset
					);
				}
				if ((char*) d2_Controls + d2_CurrentElementId * 0x2ec != ent && ((D2_CONTROL_VIEW_GOLD*) ent)->f_28) {
					if (((D2_CONTROL_VIEW_GOLD*) ent)->flags & 1) {
						((D2_CONTROL_VIEW_GOLD*) ent)->f_2c = 0;
					}
				}
				else if (((D2_CONTROL_VIEW_GOLD*) ent)->flags & 1) {
					((D2_CONTROL_VIEW_GOLD*) ent)->f_2c = 1;
				}
				v = ((D2_CONTROL_VIEW_GOLD*) ent)->scale;
				if (v != 0 && v != 1 && v != -1) {
					if (((D2_CONTROL_VIEW_GOLD*) ent)->f_2c) {
						d2_DrawOrMeasureSpriteFrame(
							dx,
							dy,
							(char*) surf,
							((D2_CONTROL_VIEW_GOLD*) ent)->data.p,
							((D2_CONTROL_VIEW_GOLD*) ent)->f_78.s32,
							v,
							1
						);
					}
					else {
						d2_DrawOrMeasureSpriteFrame(
							dx,
							dy,
							(char*) surf,
							((D2_CONTROL_VIEW_GOLD*) ent)->data.p,
							((D2_CONTROL_VIEW_GOLD*) ent)->f_78.s32,
							v,
							0
						);
					}
				}
				else if (((D2_CONTROL_VIEW_GOLD*) ent)->f_2c) {
					d2_DrawShapeFrameHighlighted(
						dx,
						dy,
						surf,
						((D2_CONTROL_VIEW_GOLD*) ent)->data.p,
						((D2_CONTROL_VIEW_GOLD*) ent)->f_78.s32
					);
				}
				else if (((D2_CONTROL_VIEW_GOLD*) ent)->f_58) {
					d2_DrawShapeFrameDispatch(
						dx,
						dy,
						(void*) surf,
						((D2_CONTROL_VIEW_GOLD*) ent)->data.vp,
						((D2_CONTROL_VIEW_GOLD*) ent)->f_78.s32
					);
				}
				else if (!(!((D2_CONTROL_VIEW_GOLD*) ent)->f_50)) {
					if (((D2_CONTROL_VIEW_GOLD*) ent)->f_1e4 == 0.0f) {
						shp_ShowShapeFromBankMode2(
							dx,
							dy,
							surf,
							((D2_CONTROL_VIEW_GOLD*) ent)->data.vp,
							((D2_CONTROL_VIEW_GOLD*) ent)->f_78.s32
						);
					}
					else {
						d2_DrawSpriteFromSet(
							dx,
							dy,
							surf,
							((D2_CONTROL_VIEW_GOLD*) ent)->data.p,
							((D2_CONTROL_VIEW_GOLD*) ent)->f_78.s32
						);
					}
				}
				else {
					d2_DrawSpriteFromSet(
						dx,
						dy,
						surf,
						((D2_CONTROL_VIEW_GOLD*) ent)->data.p,
						((D2_CONTROL_VIEW_GOLD*) ent)->f_78.s32
					);
				}
				if (((D2_CONTROL_VIEW_GOLD*) ent)->f_1e4 != 0.0f) {
					y2 = (int) ((1.0f - ((D2_CONTROL_VIEW_GOLD*) ent)->f_1e4) *
								(float) ((D2_CONTROL_VIEW_GOLD*) ent)->height) +
						 dy;
					if (bottom <= y2 - 1) {
						y2 = bottom;
					}
					d2_SetClipRect(left, top, right, y2);
					shp_ShowShapeFromBankMode2(
						dx,
						dy,
						surf,
						((D2_CONTROL_VIEW_GOLD*) ent)->data.vp,
						((D2_CONTROL_VIEW_GOLD*) ent)->f_78.s32
					);
					d2_SetClipRect(left, top, right, bottom);
					if (d2_CurrentElementId != ((D2_CONTROL_VIEW_GOLD*) ent)->id) {
						f = ((D2_CONTROL_VIEW_GOLD*) ent)->f_1e4 > 0.99f ? 0.99f : ((D2_CONTROL_VIEW_GOLD*) ent)->f_1e4;
						sprintf(buf, "%d%%", (int) (f * 100.0));
						d2_SelectFont(d2_DefaultFontId + 1);
						d2_DrawWordWrappedText(
							dx,
							dy + ((D2_CONTROL_VIEW_GOLD*) ent)->height - 0xf,
							*(unsigned short*) (((D2_CONTROL_VIEW_GOLD*) ent)->data.p + 6),
							((D2_CONTROL_VIEW_GOLD*) ent)->height,
							surf,
							buf,
							0x28
						);
					}
				}
				if (ent[0x7c]) {
					if (((D2_CONTROL_VIEW_GOLD*) ent)->font) {
						d2_SelectFont(((D2_CONTROL_VIEW_GOLD*) ent)->font);
					}
					if (((D2_CONTROL_VIEW_GOLD*) ent)->parent.s32) {
						d2_SetClipRect(left, top, right, bottom);
					}
					else {
						d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
					}
					flags = 0;
					if (((D2_CONTROL_VIEW_GOLD*) ent)->f_2c) {
						flags = 2;
					}
					else if (((D2_CONTROL_VIEW_GOLD*) ent)->f_50) {
						flags = 1;
					}
					if (((D2_CONTROL_VIEW_GOLD*) ent)->f_5c) {
						flags |= 8;
					}
					if (((D2_CONTROL_VIEW_GOLD*) ent)->f_60) {
						flags |= 0x10;
					}
					d2_QueryElementResourceSize(((D2_CONTROL_VIEW_GOLD*) ent)->id, &w2, &h2);
					if (((D2_CONTROL_VIEW_GOLD*) ent)->f_1cc != -1) {
						t = dx + ((D2_CONTROL_VIEW_GOLD*) ent)->f_1cc;
					}
					else {
						t = w2 + dx + 6;
					}
					if (((D2_CONTROL_VIEW_GOLD*) ent)->f_1d0 != -1) {
						v = dy + ((D2_CONTROL_VIEW_GOLD*) ent)->f_1d0;
					}
					else {
						v = dy - 1;
					}
					d2_DrawWordWrappedText(
						t,
						v,
						((D2_CONTROL_VIEW_GOLD*) ent)->width,
						((D2_CONTROL_VIEW_GOLD*) ent)->height,
						surf,
						ent + 0x7c,
						flags
					);
				}
				if (ent[0xbc]) {
					if ((char*) d2_Controls + d2_CurrentElementId * 0x2ec == ent && !tp_d2_SelectedControl &&
						!(((D2_CONTROL_VIEW_GOLD*) ent)->flags & 0x40) && !((D2_CONTROL_VIEW_GOLD*) ent)->hidden) {
						d2_TooltipTargetElement = ent;
						d2_TooltipTargetElemId = ((D2_CONTROL_VIEW_GOLD*) ent)->parent.s32;
					}
				}
				break;
			case 9:
				d2_DrawTextButton(((D2_CONTROL_VIEW_GOLD*) ent)->id, surf);
				break;
			case 0x11:
				if (((D2_CONTROL_VIEW_GOLD*) ent)->mode > 0) {
					((void (*)(int, int, int, int)) d2_NoOp)(dx, dy, surf, ((D2_CONTROL_VIEW_GOLD*) ent)->data.s32);
				}
				break;
			case 0x40:
				if (((D2_CONTROL_VIEW_GOLD*) ent)->mode <= 0) {
					break;
				}
				if (((D2_CONTROL_VIEW_GOLD*) ent)->parent.s32) {
					child = ((D2_CONTROL_VIEW_GOLD*) ent)->parent.p;
					d2_SetSurfaceClipRectGold(
						((D2_CONTROL_VIEW_GOLD*) ent)->clip_left,
						((D2_CONTROL_VIEW_GOLD*) ent)->clip_top,
						*(short*) (child + 8),
						*(short*) (child + 0x0a),
						(char*) surf
					);
				}
				d2_DrawWindow(((D2_CONTROL_VIEW_GOLD*) ent)->f_78.s32, surf);
				d2_AddDirtyRect(dx, dy, ((D2_CONTROL_VIEW_GOLD*) ent)->width, ((D2_CONTROL_VIEW_GOLD*) ent)->height);
				d2_SetSurfaceClipRectGold(0, 0, d2_ViewportWidth, d2_ScreenHeight, (char*) surf);
				break;
			case 0x41:
				d2_DrawField(((D2_CONTROL_VIEW_GOLD*) ent)->f_78.s32, surf);
				break;
			case 0x43:
				if (((D2_CONTROL_VIEW_GOLD*) ent)->mode <= 0 || ((D2_CONTROL_VIEW_GOLD*) ent)->f_68) {
					break;
				}
				if (((D2_CONTROL_VIEW_GOLD*) ent)->flags & 2) {
					if ((char*) d2_Controls + d2_CurrentElementId * 0x2ec == ent ||
						((D2_CONTROL_VIEW_GOLD*) ent)->f_28) {
						if (((D2_CONTROL_VIEW_GOLD*) ent)->flags & 1) {
							((D2_CONTROL_VIEW_GOLD*) ent)->f_2c = 1;
						}
					}
					else if (((D2_CONTROL_VIEW_GOLD*) ent)->flags & 1) {
						((D2_CONTROL_VIEW_GOLD*) ent)->f_2c = 0;
					}
				}
				if (((D2_CONTROL_VIEW_GOLD*) ent)->mode == 2) {
					((D2_CONTROL_VIEW_GOLD*) ent)->mode = 1;
				}
				d2_SelectFont(((D2_CONTROL_VIEW_GOLD*) ent)->font);
				flags = 0;
				if (((D2_CONTROL_VIEW_GOLD*) ent)->f_2c) {
					flags = 2;
				}
				else if (((D2_CONTROL_VIEW_GOLD*) ent)->f_50) {
					flags = 1;
				}
				if (((D2_CONTROL_VIEW_GOLD*) ent)->f_5c) {
					flags |= 8;
				}
				if (((D2_CONTROL_VIEW_GOLD*) ent)->f_60) {
					flags |= 0x10;
				}
				if (((D2_CONTROL_VIEW_GOLD*) ent)->f_44) {
					flags |= 4;
				}
				if (((D2_CONTROL_VIEW_GOLD*) ent)->flags & 0x80) {
					d2_SetTextColor(
						((D2_CONTROL_VIEW_GOLD*) ent)->f_1e0,
						((D2_CONTROL_VIEW_GOLD*) ent)->f_1e1,
						((D2_CONTROL_VIEW_GOLD*) ent)->f_1e2
					);
				}
				d2_DrawWordWrappedText(
					dx,
					dy,
					((D2_CONTROL_VIEW_GOLD*) ent)->width,
					((D2_CONTROL_VIEW_GOLD*) ent)->height,
					surf,
					((D2_CONTROL_VIEW_GOLD*) ent)->f_78.p,
					flags
				);
				d2_AddDirtyRect(
					dx,
					((D2_CONTROL_VIEW_GOLD*) ent)->y,
					((D2_CONTROL_VIEW_GOLD*) ent)->width,
					((D2_CONTROL_VIEW_GOLD*) ent)->height
				);
				d2_SelectFont(d2_DefaultFontId);
				break;
			case 0x44:
				d2_StepFadeOverlay(((D2_CONTROL_VIEW_GOLD*) ent)->data.vp);
				break;
			case 0x45:
				if (((D2_CONTROL_VIEW_GOLD*) ent)->parent.s32) {
					child = ((D2_CONTROL_VIEW_GOLD*) ent)->parent.p;
					d2_SetSurfaceClipRectGold(
						((D2_CONTROL_VIEW_GOLD*) ent)->clip_left,
						((D2_CONTROL_VIEW_GOLD*) ent)->clip_top,
						*(short*) (child + 8),
						*(short*) (child + 0x0a),
						(char*) surf
					);
				}
				d2_DrawValueGauge(((D2_CONTROL_VIEW_GOLD*) ent)->id, surf);
				d2_AddDirtyRect(dx, dy, ((D2_CONTROL_VIEW_GOLD*) ent)->width, ((D2_CONTROL_VIEW_GOLD*) ent)->height);
				d2_SetSurfaceClipRectGold(0, 0, d2_ViewportWidth, d2_ScreenHeight, (char*) surf);
				break;
			case 0x47:
				((D2_CONTROL_VIEW_GOLD*) ent)->clip_top = top;
				((D2_CONTROL_VIEW_GOLD*) ent)->clip_bottom = bottom;
				d2_DrawBitmapElement(((D2_CONTROL_VIEW_GOLD*) ent)->id, surf);
				d2_AddDirtyRect(dx, dy, ((D2_CONTROL_VIEW_GOLD*) ent)->width, ((D2_CONTROL_VIEW_GOLD*) ent)->height);
				break;
			}
		}
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		i++;
		if (!((char**) d2_ZOrderStack)[i]) {
			break;
		}
	}
done_loop:
	if (d2_TooltipTargetElement) {
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		d2_DrawElementTooltip(((char*) d2_TooltipTargetElement));
		d2_TooltipTargetElemId = 0;
		d2_TooltipTargetElement = 0;
	}
	if (tp_d2_SelectedControl && (*(unsigned char*) (tp_d2_SelectedControl + 0x28) & 0x80) &&
		*(int*) (tp_d2_SelectedControl + 0x12c) != -1 &&
		*(int*) (tp_d2_SelectedControl + 0x18) > *(int*) (tp_d2_SelectedControl + 0x1c) && io_LeftButtonDoubleClicked) {
		d2_DrawFieldSliderPopup((char*) tp_d2_SelectedControl, d2_ScreenSurface);
	}
	d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	*(int*) &d2_CurrentFontBank = (int) d2_GetResourceData(d2_FindResourceByName("_FONT"));
	d2_FontHeight = 0x18;
	(d2_RenderedFrameCounter)++;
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
