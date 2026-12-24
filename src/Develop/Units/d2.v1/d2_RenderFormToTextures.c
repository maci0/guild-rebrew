#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"

extern D2_FORM_RECORD d2_Forms[];
#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char s_67d7a0[];

void ReportMessage(char* text);
void d2_ClearOwnerDirtyRects(char* base);
void d2_DrawField(int idx, int surf);
void d2_DrawValueGauge(int idx, int surf);
void d2_DrawWordWrappedText(int x, int y, int w, int h, char* surf, char* text, int flags);
void d2_DrawWindow(int idx, char* surf);
int d2_GetElementResourceSize(int slot, int* w, int* h);
void d2_SelectFont(int idx);
int d2_BlitBufferToSurface(int x, int y, int w, int h, char* src, int sx, int sy, char* t);
void d2_SetClipRect(int left, int top, int right, int bottom);
void d2_FlushQueuedQuads(int a, int b, char* surf);
#if defined(REBREW_GOLD)
void d2_DrawSpriteFromSet(int x, int y, int surf, char* font, unsigned char index);
#else
void d2_DrawSpriteFromSet(int x, int y, int surf, char* font, int c);
#endif
void d2_DrawHighlightSprite(int x, int y, int surf, char* font, int c);
void d2_DrawAnimationSlot(int idx, int surf);
#include "Develop/Units/d2.v1/d2_gui.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"

/* Form record fields */
#define FORM_WINDOW(form, i) (((int*) ((form) + 4))[i])
#define FORM_WINDOW_COUNT(form) (*(int*) ((form) + 0x184))
#define FORM_ORIGIN_X(form) (*(int*) ((form) + 0x188))
#define FORM_ORIGIN_Y(form) (*(int*) ((form) + 0x18c))
#define FORM_SURFACE(form) (*(int*) ((form) + 0x1a4))
#define FORM_UPPER_TEXTURE(form) ((form) + 0x1ac)
#define FORM_LOWER_TEXTURE(form) ((form) + 0x1ec)

extern unsigned char g_5fe71c;
extern int d2_CurrentFont;
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;

void d2_RestoreOwnerDirtyRects(char* form);
int d2_LockSurface(int surface);
int d2_UnlockSurface(int surface);
void d2_QueueDirtyRect(int x, int y, int w, int h, char* form);
int shp_ShowShapeFromBankMode2(int x, int y, int surface, char* bank, unsigned char index);
char* d3_FindTextureByName(char* name);
int d2_BlitSurfaceClipped(int x, int y, int w, int h, char* s, int sx, int sy, int* dds);

/* ADDRESS: GOLD 0x00474e70 */
/* ADDRESS: GOLDDE 0x00474e80 */
void d2_RenderFormToTextures(int slot)
{
	char* form;
	GOLD_GUI_WINDOW* win;
	D2_CONTROL_GOLD* obj;
	char* upper;
	char* lower;
	char* text;
	int surf;
	int row;
	int col;
	int x;
	int y;
	int w;
	int h;
	int flags;
	int width;
	int font;

	form = (char*) &((GuiObj*) d2_Forms)[slot];
	if (*(int*) (form + 0x190) == 0) {
		return;
	}
	if (*(int*) (form + 0x198) == 0) {
		return;
	}
	d2_RestoreOwnerDirtyRects(form);
	surf = FORM_SURFACE(form);
	d2_LockSurface(surf);
	for (row = 0; row < FORM_WINDOW_COUNT(form); row++) {
		win = &((GOLD_GUI_WINDOW*) d2_Windows)[FORM_WINDOW(form, row)];
		d2_DrawWindow(FORM_WINDOW(form, row), (char*) surf);
		if (((D2_CONTROL_GOLD*) d2_Controls)[win->id].parent == 0) {
			d2_QueueDirtyRect(
				win->x - FORM_ORIGIN_X(form),
				win->y - FORM_ORIGIN_Y(form),
				win->width,
				win->height,
				form
			);
		}
		for (col = 0; col < win->count; col++) {
			obj = &((D2_CONTROL_GOLD*) d2_Controls)[win->list[col]];
			x = obj->x - FORM_ORIGIN_X(form);
			y = obj->y - FORM_ORIGIN_Y(form);
			if (obj->used != 0) {
				d2_SetClipRect(obj->clip_left, obj->clip_top, obj->clip_right, obj->clip_bottom);
				switch (obj->kind) {
				case 1:
					d2_DrawSpriteFromSet(x, y, surf, (char*) obj->data, 0);
					if (obj->value_02c != 0) {
						d2_DrawShapeFrameHighlighted(x, y, surf, (char*) obj->data, 0);
					}
					if (obj->parent == 0) {
						d2_QueueDirtyRect(x, y, d2_LastDrawnShapeWidth, d2_LastDrawnShapeHeight, form);
					}
					break;
				case 0x11:
					if (obj->mode > 0 && g_5fe71c != 1) {
						obj->mode--;
					}
					break;
				case 4:
					d2_DrawAnimSlotFrame(obj->value_078, surf);
					if (obj->parent == 0) {
						d2_QueueDirtyRect(x, y, d2_LastDrawnShapeWidth, d2_LastDrawnShapeHeight, form);
					}
					break;
				case 5:
				case 8:
					if (obj->flags_1c0 & 2) {
						if (&((D2_CONTROL_GOLD*) d2_Controls)[d2_CurrentElementId] == obj || obj->value_028 != 0) {
							if (obj->flags_1c0 & 1) {
								obj->value_02c = 1;
							}
						}
						else if (obj->flags_1c0 & 1) {
							obj->value_02c = 0;
						}
					}
					if (*(int*) obj->unk_044 != 0) {
						shp_ShowShapeFromBankMode2(
							x + 8,
							y + 8,
							surf,
							(char*) obj->data,
							(unsigned char) obj->value_078
						);
					}
					d2_DrawSpriteFromSet(x, y, surf, (char*) obj->data, (unsigned char) obj->value_078);
					if (obj->value_02c != 0) {
						d2_DrawShapeFrameHighlighted(x, y, surf, (char*) obj->data, (unsigned char) obj->value_078);
					}
					if (obj->parent == 0) {
						if (*(int*) obj->unk_044 != 0) {
							d2_QueueDirtyRect(x, y, d2_LastDrawnShapeWidth + 8, d2_LastDrawnShapeHeight + 8, form);
						}
						else {
							d2_QueueDirtyRect(x, y, d2_LastDrawnShapeWidth, d2_LastDrawnShapeHeight, form);
						}
					}
					text = (char*) obj->payload;
					if (*text == 0) {
						break;
					}
					if (obj->font != 0) {
						d2_SelectFont(obj->font);
					}
					flags = 0;
					if (obj->value_02c != 0) {
						flags = 2;
					}
					else if (*(int*) obj->unk_050 != 0) {
						flags = 1;
					}
					if (obj->value_05c != 0) {
						flags |= 8;
					}
					if (*(int*) obj->unk_060 != 0) {
						flags |= 0x10;
					}
					d2_QueryElementResourceSize(obj->value_000, &w, &h);
					if (obj->value_1cc == -1) {
						x = obj->x + w + 6;
						width = obj->width + w * 3;
					}
					else {
						x = obj->value_1cc;
						width = obj->width;
					}
					if (obj->value_1d0 == -1) {
						y = obj->y - 1;
					}
					else {
						y = obj->value_1d0;
					}
					d2_DrawWordWrappedText(x, y, width, obj->height, (char*) surf, text, flags);
					break;
				case 0x41:
					d2_DrawField(obj->value_078, surf);
					break;
				case 0x43:
					if (obj->mode > 0) {
						d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
						font = d2_CurrentFont;
						d2_SelectFont(obj->font);
						flags = 0;
						if (obj->value_02c != 0) {
							flags = 2;
						}
						else if (*(int*) obj->unk_050 != 0) {
							flags = 1;
						}
						if (obj->value_05c != 0) {
							flags |= 8;
						}
						d2_DrawWordWrappedText(
							obj->x,
							obj->y,
							obj->width,
							obj->height,
							(char*) surf,
							(char*) obj->value_078,
							flags
						);
						d2_SelectFont(font);
					}
					break;
				case 0x45:
					d2_SetClipRect(obj->clip_left, obj->clip_top, obj->clip_right, obj->clip_bottom);
					if (obj->parent != 0) {
						d2_SetSurfaceClipRectGold(
							obj->clip_left,
							obj->clip_top,
							((GOLD_GUI_WINDOW*) obj->parent)->width,
							((GOLD_GUI_WINDOW*) obj->parent)->height,
							(char*) surf
						);
					}
					d2_DrawValueGauge(obj->value_000, surf);
					if (obj->parent == 0) {
						d2_QueueDirtyRect(obj->x, obj->y - 4, obj->width, obj->height + 8, form);
					}
					d2_SetSurfaceClipRectGold(0, 0, ((int*) surf)[1], ((int*) surf)[2], (char*) surf);
					break;
				}
			}
			d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		}
	}
	d2_UnlockSurface(surf);
	if (*FORM_UPPER_TEXTURE(form) != 0 || *FORM_LOWER_TEXTURE(form) != 0) {
		if (*FORM_UPPER_TEXTURE(form) != 0) {
			upper = d3_FindTextureByName(FORM_UPPER_TEXTURE(form));
			if (upper != 0) {
				d2_BlitSurfaceClipped(
					0,
					0,
					*(int*) (upper + 0x74),
					*(int*) (upper + 0x74),
					(char*) FORM_SURFACE(form),
					0,
					0,
					*(int**) (upper + 0x60)
				);
			}
		}
		if (*FORM_LOWER_TEXTURE(form) != 0) {
			lower = d3_FindTextureByName(FORM_LOWER_TEXTURE(form));
			if (lower != 0) {
				d2_BlitSurfaceClipped(
					0,
					*(int*) (upper + 0x74),
					*(int*) (lower + 0x74),
					((int*) FORM_SURFACE(form))[2] - *(int*) (upper + 0x74),
					(char*) FORM_SURFACE(form),
					0,
					0,
					*(int**) (lower + 0x60)
				);
			}
		}
	}
}
#else
/* ADDRESS: GOLDTL 0x00471490 */
/* ADDRESS: GOLDDETL 0x00464990 */
void d2_RenderFormToTextures(int k)
{
	char* base;
	int page;
	int ybase;
	char* surf;
	char* texture;
	int surfInt;
	int saved;
	int v;
	int flags;
	int col;
	register D2_WIN* win;
	int row;
	int w;
	int h;
	D2_CONTROL_TL* obj;
	int sx;
	int sy;
	int top;
	int ctop;
	int cright;
	int cleft;
	int cw;
	char* txt;
	int oh1;
	int oh2 = 0;
	int tflags;

	saved = d2_QueuedQuadCount;
	base = (char*) &d2_Forms[k];
	if (*(int*) (base + 0x190) == 0) {
		return;
	}
	if (*(int*) (base + 0x198) == 0) {
		return;
	}
	d2_ClearOwnerDirtyRects(base);
	for (page = 0; page < 2; page++) {
		ybase = page * -256;
		surf = ((char**) (base + 0x1a4))[page];
		if ((*(unsigned char*) surf & 0x10) == 0) {
			ReportMessage(s_67d7a0);
			return;
		}
		texture = ((char**) (base + 0x1ac))[page];
		d2_BlitBufferToSurface(
			0,
			0,
			*(int*) (texture + 4),
			*(int*) (texture + 8),
			*(char**) (texture + 0x20),
			0,
			0,
			surf
		);
		for (row = 0; row < *(int*) (base + 0x184); row++) {
			win = &((D2_WIN*) d2_Windows)[((int*) (base + 4))[row]];
			oh1 = win->left;
			oh2 = win->top;
			win->top = ybase + oh2;
			d2_DrawWindow(((int*) (base + 4))[row], surf);
			win->left = oh1;
			win->top = oh2;
			for (col = 0; col < win->count; col++) {
				obj = &((D2_CONTROL_TL*) d2_Controls)[win->children[col]];
				sx = ((D2_CONTROL_TL*) d2_Controls)[win->children[col]].x - *(int*) (base + 0x188);
				sy = ybase - *(int*) (base + 0x18c) + (*obj).y;
				if ((*obj).value_004 != 0) {
					ctop = (*obj).clip_bottom + ybase < 0x100 ? (*obj).clip_bottom + ybase : 0x100;
					cright = (*obj).clip_right < 0x100 ? (*obj).clip_right : 0x100;
					cleft = (*obj).clip_top + ybase;
					cleft = cleft <= 0 ? 0 : cleft;
					cw = (*obj).clip_left < 0 ? 0 : (*obj).clip_left;
					d2_SetClipRect(cw, cleft, cright, ctop);
					switch ((*obj).kind) {
					case 1:
						if ((*obj).value_03c) {
							d2_DrawHighlightSprite(sx, sy, (int) surf, *(char**) (&(*obj).data), 0);
						}
						else {
							d2_DrawSpriteFromSet(sx, sy, (int) surf, *(char**) (&(*obj).data), 0);
						}
						break;
					case 4:
						d2_DrawAnimationSlot((*obj).value_088, (int) surf);
						break;
					case 5:
					case 8:
						if ((*obj).flags_1d0 & 2) {
							if ((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId] == ((char*) obj) ||
								(*obj).value_038 != 0) {
								if ((*obj).flags_1d0 & 1) {
									(*obj).value_03c = 1;
								}
							}
							else {
								if ((*obj).flags_1d0 & 1) {
									(*obj).value_03c = 0;
								}
							}
						}
						if ((*obj).value_03c) {
							d2_DrawHighlightSprite(sx, sy, (int) surf, *(char**) (&(*obj).data), (*obj).value_088);
						}
						else {
							d2_DrawSpriteFromSet(sx, sy, (int) surf, *(char**) (&(*obj).data), (*obj).value_088);
						}
						if (*(unsigned char*) (&(*obj).payload.fields.value_08c) == 0) {
							break;
						}
						if ((*obj).font != 0) {
							d2_SelectFont((*obj).font);
						}
						tflags = 0;
						if ((*obj).value_03c) {
							tflags = 2;
						}
						else if ((*obj).value_060) {
							tflags = 1;
						}
						if ((*obj).value_06c) {
							tflags |= 8;
						}
						if ((*obj).value_070) {
							tflags |= 0x10;
						}
						d2_GetElementResourceSize(obj->value_000, &w, &h);
						if ((*obj).value_1dc != -1) {
							sx = (*obj).value_1dc - *(int*) (base + 0x188);
							top = (*obj).width;
						}
						else {
							sx = w - *(int*) (base + 0x188);
							sx = sx + (*obj).x + 6;
							top = w + w * 2 + (*obj).width;
						}
						if ((*obj).value_1e0 != -1) {
							sy = ybase - *(int*) (base + 0x18c);
							sy = sy + (*obj).value_1e0;
						}
						else {
							sy = ybase - *(int*) (base + 0x18c);
							sy = sy + (*obj).y - 1;
						}
						txt = ((char*) obj) + 0x8c;
						d2_DrawWordWrappedText(sx, sy, top, (*obj).height, surf, txt, tflags);
						break;
					case 0x41:
						d2_DrawField((*obj).value_088, (int) surf);
						break;
					case 0x43:
						if ((*obj).mode > 0) {
							d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
							surfInt = d2_CurrentFont;
							d2_SelectFont((*obj).font);
							flags = 0;
							if ((*obj).value_03c) {
								flags = 2;
							}
							else if ((*obj).value_060) {
								flags = 1;
							}
							if ((*obj).value_06c) {
								flags |= 8;
							}
							d2_DrawWordWrappedText(
								sx,
								sy,
								(*obj).width,
								(*obj).height,
								surf,
								*(char**) (&(*obj).value_088),
								flags
							);
							d2_SelectFont(surfInt);
						}
						break;
					case 0x45:
						oh1 = (*obj).x;
						oh2 = (*obj).y;
						(*obj).x = oh1 - *(int*) (base + 0x188);
						v = ybase - *(int*) (base + 0x18c);
						v = v + oh2;
						(*obj).y = v;
						d2_DrawValueGauge(obj->value_000, (int) surf);
						(*obj).x = oh1;
						(*obj).y = oh2;
						break;
					}
				}
				d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
			}
		}
		d2_FlushQueuedQuads(saved, d2_RenderToSurface, surf);
	}
}
#endif
