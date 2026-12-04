#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_win.h"

extern D2_FORM_RECORD d2_Forms[];
extern Win_1015f40 d2_Windows[0x60];
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
#ifndef REBREW_GOLD
extern int d2_ScreenHeight;
#endif
#ifndef REBREW_GOLD
extern int d2_ViewportWidth;
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char s_67d7a0[];

void __cdecl ReportClientMessage(char* text);
void __cdecl d2_ClearOwnerDirtyRects(char* base);
void __cdecl d2_DrawField(int idx, int surf);
void __cdecl d2_DrawValueGauge(int idx, int surf);
void __cdecl d2_DrawWordWrappedText(int x, int y, int w, int h, char* surf, char* text, int flags);
void __cdecl d2_DrawWindow(int idx, char* surf);
int __cdecl d2_GetElementResourceSize(int slot, int* w, int* h);
void __cdecl d2_SelectFont(int idx);
int __cdecl d2_BlitBufferToSurface(int x, int y, int w, int h, char* src, int sx, int sy, char* t);
void __cdecl d2_SetClipRect(int left, int top, int right, int bottom);
void __cdecl d2_FlushQueuedQuads(int a, int b, char* surf);
void __cdecl d2_DrawSpriteFromSet(int x, int y, int surf, char* font, int c);
void __cdecl d2_DrawHighlightSprite(int x, int y, int surf, char* font, int c);
void __cdecl d2_DrawAnimationSlot(int idx, int surf);
#include "Develop/Units/d2.v1/d2_gui.h"

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00474e70 */
void __cdecl d2_RenderFormToTextures(int slot)
{
	/* Stub: native provider identity restored; body not recovered. */
}
#else
/* ADDRESS: GOLDTL 0x00471490 */
/* ADDRESS: GOLDDE 0x00464990 */
void __cdecl d2_RenderFormToTextures(int k)
{
	char** pp;
	int saved;
	char* base;
	int v;
	int flags;
	int ybase;
	int col;
	D2_WIN* win;
	int row;
	int w;
	int right;
	int h;
	char* surf;
	D2_CONTROL_TL* obj;
	int sx;
	int sy;
	int top, left;
	int oh1;
	int oh2;

	saved = d2_QueuedQuadCount;
	base = ((char*) d2_Forms) + k * 0x2bc;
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
			win = &((D2_WIN*)d2_Windows)[((int*) (base + 4))[row]];
			oh2 = win->top;
			oh1 = win->left;
			win->top = ybase + oh2;
			d2_DrawWindow(((int*) (base + 4))[row], surf);
			win->left = oh1;
			win->top = oh2;
			for (col = 0; col < win->count; col++) {
				obj = &((D2_CONTROL_TL*) d2_Controls)[win->children[col]];
				sx = (*obj).x - *(int*) (base + 0x188);
				sy = ybase - *(int*) (base + 0x18c) + (*obj).y;
				if ((*obj).value_004 != 0) {
					v = (*obj).clip_bottom + ybase;
					if (v >= 0x100) {
						v = 0x100;
					}
					right = (*obj).clip_right;
					if (right >= 0x100) {
						right = 0x100;
					}
					top = (*obj).clip_top + ybase;
					left = (*obj).clip_left;
					d2_SetClipRect(left & ((left < 0) - 1), top & ((top <= 0) - 1), right, v);
					switch ((*obj).kind) {
					case 1:
						if ((*obj).value_03c) {
							d2_DrawHighlightSprite(sx, sy, (int) surf, *(char**) (&(*obj).data), 0);
						} else {
							d2_DrawSpriteFromSet(sx, sy, (int) surf, *(char**) (&(*obj).data), 0);
						}
						break;
					case 4:
						d2_DrawAnimationSlot((*obj).value_088, (int) surf);
						break;
					case 5:
					case 8:
						if ((*obj).flags_1d0 & 2) {
							if ((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId] == ((char *) obj) || (*obj).value_038 != 0) {
								if ((*obj).flags_1d0 & 1) {
									(*obj).value_03c = 1;
								}
							} else {
								if ((*obj).flags_1d0 & 1) {
									(*obj).value_03c = 0;
								}
							}
						}
						if ((*obj).value_03c) {
							d2_DrawHighlightSprite(sx, sy, (int) surf, *(char**) (&(*obj).data), (*obj).value_088);
						} else {
							d2_DrawSpriteFromSet(sx, sy, (int) surf, *(char**) (&(*obj).data), (*obj).value_088);
						}
						if (*(unsigned char*) (&(*obj).payload.fields.value_08c) == 0) {
							break;
						}
						if ((*obj).font != 0) {
							d2_SelectFont((*obj).font);
						}
						flags = 0;
						if ((*obj).value_03c) {
							flags = 2;
						} else if ((*obj).value_060) {
							flags = 1;
						}
						if ((*obj).value_06c) {
							flags |= 8;
						}
						if ((*obj).value_070) {
							flags |= 0x10;
						}
						d2_GetElementResourceSize(obj->value_000, &w, &h);
						if ((*obj).value_1dc != -1) {
							sx = (*obj).value_1dc - *(int*) (base + 0x188);
							top = (*obj).width;
						} else {
							sx = w - *(int*) (base + 0x188) + (*obj).x + 6;
							top = w * 3 + (*obj).width;
						}
						if ((*obj).value_1e0 != -1) {
							sy = ybase - *(int*) (base + 0x18c) + (*obj).value_1e0;
						} else {
							sy = ybase - *(int*) (base + 0x18c) + (*obj).y - 1;
						}
						d2_DrawWordWrappedText(sx, sy, top, (*obj).height, surf,
						             ((char *) obj) + 0x8c, flags);
						break;
					case 0x41:
						d2_DrawField((*obj).value_088, (int) surf);
						break;
					case 0x43:
						if ((*obj).mode > 0) {
							d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
							d2_SelectFont((*obj).font);
							flags = 0;
							if ((*obj).value_03c) {
								flags = 2;
							} else if ((*obj).value_060) {
								flags = 1;
							}
							if ((*obj).value_06c) {
								flags |= 8;
							}
							if ((*obj).value_070) {
								flags |= 0x10;
							}
							d2_DrawWordWrappedText(sx, sy, (*obj).width, (*obj).height,
							             surf, *(char**) (&(*obj).value_088), flags);
							d2_SelectFont(d2_CurrentFont);
						}
						break;
					case 0x45:
						sx = (*obj).x;
						sy = (*obj).y;
						(*obj).x = sx - *(int*) (base + 0x188);
						(*obj).y = ybase - *(int*) (base + 0x18c) + sy;
						d2_DrawValueGauge(obj->value_000, (int) surf);
						(*obj).x = sx;
						(*obj).y = sy;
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
