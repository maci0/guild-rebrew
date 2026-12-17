#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"

extern D2_FORM_RECORD d2_Forms[];
extern Win_1015f40 d2_Windows[0x60];
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char s_67d7a0[];

void ReportClientMessage(char* text);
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
void d2_DrawSpriteFromSet(int x, int y, int surf, char* font, int c);
void d2_DrawHighlightSprite(int x, int y, int surf, char* font, int c);
void d2_DrawAnimationSlot(int idx, int surf);
#include "Develop/Units/d2.v1/d2_gui.h"

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00474e70 */
void d2_RenderFormToTextures(int slot)
{
	/* Stub: native provider identity restored; body not recovered. */
}
#else
/* ADDRESS: GOLDTL 0x00471490 */
/* ADDRESS: GOLDDETL 0x00464990 */
void d2_RenderFormToTextures(int k)
{
	char* base;
	register char** pp;
	int ybase;
	register char* surf;
	int surfInt;
	int saved;
	int v;
	int flags;
	int col;
	register D2_WIN* win;
	int row;
	int w;
	int right;
	int h;
	D2_CONTROL_TL* obj;
	int sx;
	int sy;
	int top, left;
	int ctop;
	int cright;
	int cleft;
	int cw;
	char* txt;
	int oh1;
	int oh2;
	volatile int tflags;

	saved = d2_QueuedQuadCount;
	base = (char*) &d2_Forms[k];
	if (*(int*) (base + 0x190) == 0) {
		return;
	}
	if (*(int*) (base + 0x198) == 0) {
		return;
	}
	d2_ClearOwnerDirtyRects(base);
	ybase = 0;
	pp = (char**) (base + 0x1ac);
	do {
		surf = pp[-2];
		if ((*(unsigned char*) surf & 0x10) == 0) {
			ReportClientMessage(s_67d7a0);
			return;
		}
		d2_BlitBufferToSurface(0, 0, *(int*) (pp[0] + 4), *(int*) (pp[0] + 8), *(int*) (pp[0] + 0x20), 0, 0, surf);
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
				sx = (*obj).x - *(int*) (base + 0x188);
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
							tflags = tflags | 8;
						}
						if ((*obj).value_070) {
							tflags = tflags | 0x10;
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
		ybase -= 0x100;
		pp++;
	} while (ybase > -0x200);
}
#endif
