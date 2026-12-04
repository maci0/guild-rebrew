#include <stdio.h>
#include "Develop/Units/d2.v1/d2_gui.h"

typedef struct
{
	int left;
	int top;
	int right;
	int bottom;
} D2_RENDER_CLIP_RECT;
/* SIZE 0x10 */

#include "Develop/Units/d8_vesa/d3d_device_view.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_77250c;
#if defined(REBREW_GOLD)
extern short g_00fb9070;
extern short g_00fb9072;
extern int tp_d2_SelectedControl;
extern int d2_CurrentElementId;

void __cdecl d2_UpdateAnimations(void);
void __cdecl d2_SetClipRect(int left, int top, int right, int bottom);
void __cdecl d2_DrawShapeFrame(int x, int y, int surf, char* font, unsigned char c);
int __cdecl d2_DrawShapeFrameHighlighted(int a, int b, int c, char* p, unsigned char index);
int __cdecl d2_DrawShapeFrameDispatch(int x, int y, void* surf, void* bank, unsigned int frameIdx);
int __cdecl shp_ShowShapeFromBankMode2(int x, int y, int surface, void* bank, int idx);
int __cdecl d2_DrawOrMeasureSpriteFrame(int x, int y, char* context, char* h, unsigned char idx, char scale, int alt);
void* __cdecl d2_GetResourceData(int idx);
int __cdecl d2_GetResourceBankEntry(int obj, unsigned int idx);
int __cdecl d2_FindResourceByName(const char* name);
void __cdecl d2_DrawFieldSliderPopup(char* f, int surf);
void __cdecl d2_DrawElementTooltip(char* e);
int __cdecl d2_SetCurrentFont(int font);
void __cdecl d2_SetTextColor(unsigned char r, unsigned char g, unsigned char b);
int __cdecl d2_RenderWrappedText();
void __cdecl d2_AddDirtyRect();
void __cdecl fcn_00479cc0(int a, int b, int c, int d, char* e);
void __cdecl d2_DrawValueGauge(int a0, int a1);
void __cdecl d2_DrawTextButton(int a0, int a1);
void __cdecl d2_DrawField(int idx, int surf);
void __cdecl d2_DrawWindow(int a0, int a1);
void __cdecl d2_DrawBitmapElement(int idx, int surf);
void __cdecl d2_DrawAnimSlotFrame(int slot, int dst);
int __cdecl d2_QueryElementResourceSize(int id, int* out, int* out2);
void __cdecl d2_StepFadeOverlay(void* s);
#else
extern int d2_ScreenHeight;
extern int g_1040494;
extern unsigned g_1052be4;
extern unsigned g_1052bec;
extern int g_77251c;
extern int d2_CurrentFontBank;
extern int d2_ZOrderStack;
extern int g_772548;
extern int d2_ResourceOffset;
extern int g_772570;
extern int g_772574;
extern int g_7725a0;
extern int g_7725a4;
extern void* g_7725a8;
extern int tp_d2_SelectedControl;
extern float flt_0_0;
extern double g_6629c8;
extern float g_67d3c0[];

void __cdecl d2_UpdateAnimations(void);
void __cdecl d2_SetClipRect(int left, int top, int right, int bottom);
void __cdecl d2_DrawSpriteFromSet(int x, int y, int surf, char* font, int c);
void __cdecl d2_DrawDimmedSpriteFrame(int x, int y, int surf, char* font, int c);
void __cdecl d2_DrawHighlightSprite(int x, int y, int surf, char* font, int c);
int __cdecl d2_DrawScaledSpriteQuad(int x, int y, int surf, void* s, int idx, float scale, int tint);
void* __cdecl d2_GetResourceData(int idx);
int __cdecl d2_FindResourceByName(const char* name);
void __cdecl d2_DrawFieldSliderPopup(char* f, int surf);
void __cdecl d2_DrawElementTooltip(char* e);
int __cdecl d2_DrawMouseCursor(int x, int y);
void __cdecl d2_FlushQueuedQuads(int a, int b, int c);
void __cdecl d2_UpdateAllScreenFades(void);
void __cdecl d2_SelectFont(int font);
void __cdecl d2_DrawWordWrappedText(int x, int y, int w, int h, int surf, char* text, int flags);
void __cdecl d2_SetSurfaceClipRect(int a, int b, int c, int d, char* e);
void __cdecl d2_DrawValueGauge(int a0, int a1);
void __cdecl d2_DrawTextButton(int a0, int a1);
void __cdecl d2_DrawField(int idx, int surf);
void __cdecl d2_DrawWindow(int a0, int a1);
void __cdecl d2_DrawBitmapElement(int idx, int surf);
void __cdecl d2_DrawAnimationSlot(int i, int tex);
void __cdecl d2_GetElementResourceSize(int a, int* w, int* h);
#endif

/* ADDRESS: GOLD 0x0046d3c0 */
/* ADDRESS: GOLDTL 0x0046a110 */
/* ADDRESS: GOLDDE 0x0045d900 */
void __cdecl d2_RenderAllElements(int clearAll)
{
#if defined(REBREW_GOLD)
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

	(void) clearAll;
	i = 0;
	*(int*) 0x6ed9b8 = 0;
	*(int*) 0x6ed9bc = 0;
	d2_UpdateAnimations();
	if (!**(char***) 0x6ed964)
		goto done_loop;
	while (1) {
		if (i >= 0x2fe)
			goto done_loop;
		ent = (*(char***) 0x6ed964)[i];
		dx = *(short*) (ent + 0x10);
		dy = *(short*) (ent + 0x12);
		if ((!*(int*) (ent + 0x40) || !*(int*) (*(char**) (ent + 0x40) + 0x198))
		    && *(int*) (ent + 4) && !*(int*) (ent + 0x38)) {
			left = *(short*) (ent + 0x1e);
			right = *(short*) (ent + 0x20);
			top = *(short*) (ent + 0x22);
			bottom = *(short*) (ent + 0x24);
			child = *(char**) (ent + 0x30);
			while (child) {
				bx = 0;
				by = 0;
				if ((*(unsigned char*) (child + 0x0c) & 4) && !*(char*) (ent + 0x6e)) {
					bank = (char*) d2_GetResourceData(*(int*) (child + 0x278));
					entry = (char*) d2_GetResourceBankEntry((int) bank, 4);
					by = *(unsigned short*) (entry + 0x0a);
					entry = (char*) d2_GetResourceBankEntry((int) bank, 6);
					bx = *(unsigned short*) (entry + 0x06);
				}
				e2 = (char*) g_00f8f080 + *(int*) (child + 0x26c) * 0x2ec;
				if (left <= *(short*) (e2 + 0x1e) + bx)
					left = *(short*) (e2 + 0x1e) + bx;
				if (right >= *(short*) (e2 + 0x20) - bx)
					right = *(short*) (e2 + 0x20) - bx;
				if (top <= *(short*) (e2 + 0x22) + by)
					top = *(short*) (e2 + 0x22) + by;
				if (bottom >= *(short*) (e2 + 0x24) - by)
					bottom = *(short*) (e2 + 0x24) - by;
				child = *(char**) (e2 + 0x30);
			}
			if (*(int*) 0x6ed9bc && (*(int*) (ent + 0x30) != *(int*) 0x6ed9b8 || !*(int*) (*(char**) 0x6ed9bc + 0x30))) {
				d2_SetClipRect(0, 0, g_00fb9072, g_00fb9070);
				d2_DrawElementTooltip(*(char**) 0x6ed9bc);
				*(int*) 0x6ed9b8 = *(int*) (ent + 0x30);
				*(int*) 0x6ed9bc = 0;
			}
			d2_SetClipRect(left, top, right, bottom);
			surf = g_77250c;
			switch (*(int*) (ent + 0x18)) {
			case 1:
				if (*(int*) (ent + 0x1d4) != -1) {
					font = (char*) d2_GetResourceData(*(int*) (ent + 0x1d4));
					d2_DrawShapeFrame(dx + *(int*) (ent + 0x1d8), dy + *(int*) (ent + 0x1dc),
					                  surf, font, *(unsigned char*) &d2_ResourceOffset);
				}
				if (*(int*) (ent + 0x1c0) & 2) {
					if ((char*) g_00f8f080 + d2_CurrentElementId * 0x2ec == ent || !*(int*) (ent + 0x28)) {
						if (!*(int*) (ent + 0x3c)) {
							if (*(int*) (ent + 0x1c0) & 1)
								*(int*) (ent + 0x2c) = 1;
						}
						else if (*(int*) (ent + 0x1c0) & 1)
							*(int*) (ent + 0x2c) = 0;
					}
					else if (*(int*) (ent + 0x1c0) & 1)
						*(int*) (ent + 0x2c) = 0;
				}
				v = *(int*) (ent + 0x70);
				if (v != 0 && v != 1 && v != -1) {
					d2_DrawOrMeasureSpriteFrame(dx, dy, (char*) surf, *(char**) (ent + 0x0c), 0, (char) v, *(int*) (ent + 0x2c) ? 1 : 0);
				}
				else {
					if (!*(int*) (ent + 0x58))
						d2_DrawShapeFrame(dx, dy, surf, *(char**) (ent + 0x0c), 0);
					if (*(int*) (ent + 0x2c))
						d2_DrawShapeFrameHighlighted(dx, dy, surf, *(char**) (ent + 0x0c), 0);
					else if (*(int*) (ent + 0x58))
						d2_DrawShapeFrameDispatch(dx, dy, (void*) surf, *(void**) (ent + 0x0c), 0);
					else if (*(int*) (ent + 0x50))
						shp_ShowShapeFromBankMode2(dx, dy, surf, *(void**) (ent + 0x0c), 0);
				}
				break;
			case 4:
				d2_DrawAnimSlotFrame(*(int*) (ent + 0x78), surf);
				break;
			case 5:
			case 8:
				if (*(int*) (ent + 0x1d4) != -1) {
					font = (char*) d2_GetResourceData(*(int*) (ent + 0x1d4));
					d2_DrawShapeFrame(dx + *(int*) (ent + 0x1d8), dy + *(int*) (ent + 0x1dc),
					                  surf, font, *(unsigned char*) &d2_ResourceOffset);
				}
				if ((char*) g_00f8f080 + d2_CurrentElementId * 0x2ec != ent && *(int*) (ent + 0x28)) {
					if (*(int*) (ent + 0x1c0) & 1)
						*(int*) (ent + 0x2c) = 0;
				}
				else if (*(int*) (ent + 0x1c0) & 1)
					*(int*) (ent + 0x2c) = 1;
				v = *(int*) (ent + 0x70);
				if (v != 0 && v != 1 && v != -1) {
					d2_DrawOrMeasureSpriteFrame(dx, dy, (char*) surf, *(char**) (ent + 0x0c), (unsigned char) *(int*) (ent + 0x78), (char) v, *(int*) (ent + 0x2c) ? 1 : 0);
				}
				else if (*(int*) (ent + 0x2c))
					d2_DrawShapeFrameHighlighted(dx, dy, surf, *(char**) (ent + 0x0c), (unsigned char) *(int*) (ent + 0x78));
				else if (*(int*) (ent + 0x58))
					d2_DrawShapeFrameDispatch(dx, dy, (void*) surf, *(void**) (ent + 0x0c), *(int*) (ent + 0x78));
				else if (*(int*) (ent + 0x50)) {
					if (*(float*) (ent + 0x1e4) == 0.0f)
						shp_ShowShapeFromBankMode2(dx, dy, surf, *(void**) (ent + 0x0c), *(int*) (ent + 0x78));
					else
						d2_DrawShapeFrame(dx, dy, surf, *(char**) (ent + 0x0c), (unsigned char) *(int*) (ent + 0x78));
				}
				else
					d2_DrawShapeFrame(dx, dy, surf, *(char**) (ent + 0x0c), (unsigned char) *(int*) (ent + 0x78));
				if (*(float*) (ent + 0x1e4) != 0.0f) {
					y2 = (int) ((1.0f - *(float*) (ent + 0x1e4)) * (float) *(short*) (ent + 0x16)) + dy;
					if (bottom < y2)
						y2 = bottom;
					d2_SetClipRect(left, top, right, y2);
					shp_ShowShapeFromBankMode2(dx, dy, surf, *(void**) (ent + 0x0c), *(int*) (ent + 0x78));
					d2_SetClipRect(left, top, right, bottom);
					if (d2_CurrentElementId != *(int*) ent) {
						f = *(float*) (ent + 0x1e4);
						if (f > 0.99f)
							f = 0.99f;
						sprintf(buf, "%d%%", (int) (f * 100.0));
						d2_SetCurrentFont(*(int*) 0x5fe73c + 1);
						d2_RenderWrappedText(dx, dy + *(short*) (ent + 0x16) - 0xf,
						                     *(unsigned short*) (*(char**) (ent + 0x0c) + 6),
						                     *(short*) (ent + 0x16), surf, buf, 0x28);
					}
				}
				if (*(char*) (ent + 0x7c)) {
					if (*(short*) (ent + 0x74))
						d2_SetCurrentFont(*(short*) (ent + 0x74));
					if (*(int*) (ent + 0x30))
						d2_SetClipRect(left, top, right, bottom);
					else
						d2_SetClipRect(0, 0, g_00fb9072, g_00fb9070);
					flags = 0;
					if (*(int*) (ent + 0x2c))
						flags = 2;
					else if (*(int*) (ent + 0x50))
						flags = 1;
					if (*(int*) (ent + 0x5c))
						flags |= 8;
					if (*(int*) (ent + 0x60))
						flags |= 0x10;
					d2_QueryElementResourceSize(*(int*) ent, &w2, &h2);
					if (*(int*) (ent + 0x1cc) != -1)
						t = dx + *(int*) (ent + 0x1cc);
					else
						t = w2 + dx + 6;
					if (*(int*) (ent + 0x1d0) != -1)
						v = dy + *(int*) (ent + 0x1d0);
					else
						v = dy - 1;
					d2_RenderWrappedText(t, v, *(short*) (ent + 0x14), *(short*) (ent + 0x16),
					                     surf, ent + 0x7c, flags);
				}
				if (*(char*) (ent + 0xbc)) {
					if ((char*) g_00f8f080 + d2_CurrentElementId * 0x2ec == ent && !tp_d2_SelectedControl
					    && !(*(int*) (ent + 0x1c0) & 0x40) && !*(int*) (ent + 0x3c)) {
						*(int*) 0x6ed9bc = (int) ent;
						*(int*) 0x6ed9b8 = *(int*) (ent + 0x30);
					}
				}
				break;
			case 9:
				d2_DrawTextButton(*(int*) ent, surf);
				break;
			case 0x11:
				if (*(short*) (ent + 0x1c) > 0) {
					((void (__cdecl *)(int, int, int, int)) 0x541cb0)(dx, dy, surf, *(int*) (ent + 0x0c));
				}
				break;
			case 0x40:
				if (*(short*) (ent + 0x1c) <= 0)
					break;
				if (*(int*) (ent + 0x30)) {
					child = *(char**) (ent + 0x30);
					fcn_00479cc0(*(short*) (ent + 0x1e), *(short*) (ent + 0x22), *(short*) (child + 8), *(short*) (child + 0x0a), (char*) surf);
				}
				d2_DrawWindow(*(int*) (ent + 0x78), surf);
				d2_AddDirtyRect(dx, dy, *(short*) (ent + 0x14), *(short*) (ent + 0x16));
				fcn_00479cc0(0, 0, g_00fb9072, g_00fb9070, (char*) surf);
				break;
			case 0x41:
				d2_DrawField(*(int*) (ent + 0x78), surf);
				break;
			case 0x43:
				if (*(short*) (ent + 0x1c) <= 0 || *(int*) (ent + 0x68))
					break;
				if (*(int*) (ent + 0x1c0) & 2) {
					if ((char*) g_00f8f080 + d2_CurrentElementId * 0x2ec == ent || *(int*) (ent + 0x28)) {
						if (*(int*) (ent + 0x1c0) & 1)
							*(int*) (ent + 0x2c) = 1;
					}
					else if (*(int*) (ent + 0x1c0) & 1)
						*(int*) (ent + 0x2c) = 0;
				}
				if (*(short*) (ent + 0x1c) == 2)
					*(short*) (ent + 0x1c) = 1;
				d2_SetCurrentFont(*(short*) (ent + 0x74));
				flags = 0;
				if (*(int*) (ent + 0x2c))
					flags = 2;
				else if (*(int*) (ent + 0x50))
					flags = 1;
				if (*(int*) (ent + 0x5c))
					flags |= 8;
				if (*(int*) (ent + 0x60))
					flags |= 0x10;
				if (*(int*) (ent + 0x44))
					flags |= 4;
				if (*(int*) (ent + 0x1c0) & 0x80)
					d2_SetTextColor(*(unsigned char*) (ent + 0x1e0), *(unsigned char*) (ent + 0x1e1), *(unsigned char*) (ent + 0x1e2));
				d2_RenderWrappedText(dx, dy, *(short*) (ent + 0x14), *(short*) (ent + 0x16),
				                     surf, *(char**) (ent + 0x78), flags);
				d2_AddDirtyRect(dx, dy, *(short*) (ent + 0x14), *(short*) (ent + 0x16));
				d2_SetCurrentFont(*(int*) 0x5fe73c);
				break;
			case 0x44:
				d2_StepFadeOverlay(*(void**) (ent + 0x0c));
				break;
			case 0x45:
				if (*(int*) (ent + 0x30)) {
					child = *(char**) (ent + 0x30);
					fcn_00479cc0(*(short*) (ent + 0x1e), *(short*) (ent + 0x22), *(short*) (child + 8), *(short*) (child + 0x0a), (char*) surf);
				}
				d2_DrawValueGauge(*(int*) ent, surf);
				d2_AddDirtyRect(dx, dy, *(short*) (ent + 0x14), *(short*) (ent + 0x16));
				fcn_00479cc0(0, 0, g_00fb9072, g_00fb9070, (char*) surf);
				break;
			case 0x47:
				*(short*) (ent + 0x22) = (short) top;
				*(short*) (ent + 0x24) = (short) bottom;
				d2_DrawBitmapElement(*(int*) ent, surf);
				d2_AddDirtyRect(dx, dy, *(short*) (ent + 0x14), *(short*) (ent + 0x16));
				break;
			}
		}
		d2_SetClipRect(0, 0, g_00fb9072, g_00fb9070);
		i++;
		if (!(*(char***) 0x6ed964)[i])
			break;
	}
done_loop:
	if (*(int*) 0x6ed9bc) {
		d2_SetClipRect(0, 0, g_00fb9072, g_00fb9070);
		d2_DrawElementTooltip(*(char**) 0x6ed9bc);
		*(int*) 0x6ed9b8 = 0;
		*(int*) 0x6ed9bc = 0;
	}
	if (tp_d2_SelectedControl && *(signed char*) (tp_d2_SelectedControl + 0x28) < 0
	    && *(int*) (tp_d2_SelectedControl + 0x12c) != -1
	    && *(int*) (tp_d2_SelectedControl + 0x1c) < *(int*) (tp_d2_SelectedControl + 0x18)
	    && *(int*) 0x1467394)
		d2_DrawFieldSliderPopup((char*) tp_d2_SelectedControl, g_77250c);
	d2_SetClipRect(0, 0, g_00fb9072, g_00fb9070);
	*(int*) 0x6ed948 = (int) d2_GetResourceData(d2_FindResourceByName((char*) 0x5fe800));
	*(int*) 0xf8f084 = 0x18;
	(*(int*) 0x6ed940)++;
#else
	struct { D2_RENDER_CLIP_RECT screen; float uv[2]; } loc;
	union { D2_RENDER_CLIP_RECT clip[2]; char buf[40]; } u;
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
	g_7725a0 = 0;
	g_7725a4 = 0;
	d2_UpdateAnimations();
	loc.screen.left = 0;
	loc.screen.top = 0;
	loc.screen.right = g_1040494;
	loc.screen.bottom = d2_ScreenHeight;
	loc.uv[0] = 0.0f;
	loc.uv[1] = 1.0f;
	(*(void (__stdcall **)(void*, void*)) ((int) ((D3D_DEVICE_VIEW*)g_6b5de0)->vtbl + 0xa0))(g_6b5de0, &loc.screen);
	if (clearAll) {
		(*(void (__stdcall **)(void*, int, void*, int, int, float, int)) ((int) ((D3D_DEVICE_VIEW*)g_6b5de0)->vtbl + 0x90))(g_6b5de0, 0, 0, 1, 0, 1.0f, 0);
	}
	else {
		n = 0;
		if (g_1052be4 > 0) {
			u.clip[0].left = 0;
			u.clip[0].top = 0;
			u.clip[0].right = g_1040494;
			u.clip[0].bottom = g_1052be4;
			n = 1;
		}
		if (g_1052bec < d2_ScreenHeight - g_1052be4) {
			u.clip[n].left = 0;
			u.clip[n].top = g_1052bec + g_1052be4;
			u.clip[n].right = g_1040494;
			u.clip[n].bottom = d2_ScreenHeight;
			n++;
		}
		if (n) {
			(*(void (__stdcall **)(void*, int, void*, int, int, float, int)) ((int) ((D3D_DEVICE_VIEW*)g_6b5de0)->vtbl + 0x90))(g_6b5de0, n, u.clip, 1, 0, 1.0f, 0);
		}
	}
	if ((*(int *)&g_7725a8)) {
		d2_SetClipRect(0, 0, g_1040494, d2_ScreenHeight);
		d2_DrawSpriteFromSet(0, 0, d2_ScreenSurface, (char*) (*(int *)&g_7725a8), 0);
	}
	if (!*(char**) d2_ZOrderStack)
		goto label_46aadd;
	while (1) {
		if (i >= 0x3fe)
			goto label_46aadd;
		ent = *(char**) ((char*) d2_ZOrderStack + i * 4);
		if ((!((D2_CONTROL_TL*) ent)->value_050 || !*(int*) (((D2_CONTROL_TL*) ent)->value_050 + 0x198))
		    && ((D2_CONTROL_TL*) ent)->value_004 && !((D2_CONTROL_TL*) ent)->value_048) {
			dx = ((D2_CONTROL_TL*) ent)->x;
			dy = ((D2_CONTROL_TL*) ent)->y;
			left = ((D2_CONTROL_TL*) ent)->clip_left;
			top = ((D2_CONTROL_TL*) ent)->clip_top;
			right = ((D2_CONTROL_TL*) ent)->clip_right;
			bottom = ((D2_CONTROL_TL*) ent)->clip_bottom;
			child = *(char**) &((D2_CONTROL_TL*) ent)->parent;
			if (child) {
				do {
					e2 = (char*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[*(int*) (child + 0x27c)]);
					if (left < (*(D2_CONTROL_TL*) e2).clip_left)
						left = (*(D2_CONTROL_TL*) e2).clip_left;
					if ((*(D2_CONTROL_TL*) e2).clip_right < right)
						right = (*(D2_CONTROL_TL*) e2).clip_right;
					if (top < (*(D2_CONTROL_TL*) e2).clip_top)
						top = (*(D2_CONTROL_TL*) e2).clip_top;
					if ((*(D2_CONTROL_TL*) e2).clip_bottom < bottom)
						bottom = (*(D2_CONTROL_TL*) e2).clip_bottom;
					child = *(char**) (&(*(D2_CONTROL_TL*) e2).parent);
				} while (child);
			}
			if (g_7725a4 && (*(int*) &((D2_CONTROL_TL*) ent)->parent != g_7725a0 || !*(int*) (g_7725a4 + 0x40))) {
				d2_SetClipRect(0, 0, g_1040494, d2_ScreenHeight);
				d2_DrawElementTooltip((char*) g_7725a4);
				g_7725a0 = *(int*) &((D2_CONTROL_TL*) ent)->parent;
				g_7725a4 = 0;
			}
			d2_SetClipRect(left, top, right, bottom);
			switch (((D2_CONTROL_TL*) ent)->kind) {
			case 1:
				if (((D2_CONTROL_TL*) ent)->value_1e4 != -1) {
					font = (char*) d2_GetResourceData(((D2_CONTROL_TL*) ent)->value_1e4);
					d2_DrawSpriteFromSet(((D2_CONTROL_TL*) ent)->value_1e8 + dx, ((D2_CONTROL_TL*) ent)->value_1ec + dy,
					             d2_ScreenSurface, font, d2_ResourceOffset);
				}
				if (((D2_CONTROL_TL*) ent)->flags_1d0 & 2) {
					if ((char*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId]) == ent || !((D2_CONTROL_TL*) ent)->value_038) {
						if (!((D2_CONTROL_TL*) ent)->disabled) {
							if (((D2_CONTROL_TL*) ent)->flags_1d0 & 1)
								((D2_CONTROL_TL*) ent)->value_03c = 1;
						}
						else if (((D2_CONTROL_TL*) ent)->flags_1d0 & 1)
							((D2_CONTROL_TL*) ent)->value_03c = 0;
					}
					else if (((D2_CONTROL_TL*) ent)->flags_1d0 & 1)
						((D2_CONTROL_TL*) ent)->value_03c = 0;
				}
				v = ((D2_CONTROL_TL*) ent)->value_080;
				if (v != 0 && v != 1 && v != -1) {
					f = g_67d3c0[v];
					if (((D2_CONTROL_TL*) ent)->value_03c)
						d2_DrawScaledSpriteQuad(dx, dy, d2_ScreenSurface, ((D2_CONTROL_TL*) ent)->data, 0, f, 1);
					else
						d2_DrawScaledSpriteQuad(dx, dy, d2_ScreenSurface, ((D2_CONTROL_TL*) ent)->data, 0, f, 0);
				}
				else {
					if (!((D2_CONTROL_TL*) ent)->value_068)
						d2_DrawSpriteFromSet(dx, dy, d2_ScreenSurface, *(char**) &((D2_CONTROL_TL*) ent)->data, 0);
					if (((D2_CONTROL_TL*) ent)->value_03c)
						d2_DrawHighlightSprite(dx, dy, d2_ScreenSurface, *(char**) &((D2_CONTROL_TL*) ent)->data, 0);
					else if (((D2_CONTROL_TL*) ent)->value_068)
						d2_DrawSpriteFromSet(dx, dy, d2_ScreenSurface, *(char**) &((D2_CONTROL_TL*) ent)->data, 0);
					else if (((D2_CONTROL_TL*) ent)->value_060)
						d2_DrawDimmedSpriteFrame(dx, dy, d2_ScreenSurface, *(char**) &((D2_CONTROL_TL*) ent)->data, 0);
				}
				break;
			case 4:
				d2_DrawAnimationSlot(((D2_CONTROL_TL*) ent)->value_088, d2_ScreenSurface);
				break;
			case 5:
			case 8:
				if (((D2_CONTROL_TL*) ent)->value_1e4 != -1) {
					font = (char*) d2_GetResourceData(((D2_CONTROL_TL*) ent)->value_1e4);
					d2_DrawSpriteFromSet(((D2_CONTROL_TL*) ent)->value_1e8 + dx, ((D2_CONTROL_TL*) ent)->value_1ec + dy,
					             d2_ScreenSurface, font, d2_ResourceOffset);
				}
				if ((char*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId]) != ent && ((D2_CONTROL_TL*) ent)->value_038) {
					if (((D2_CONTROL_TL*) ent)->flags_1d0 & 1)
						((D2_CONTROL_TL*) ent)->value_03c = 0;
				}
				else if (((D2_CONTROL_TL*) ent)->flags_1d0 & 1)
					((D2_CONTROL_TL*) ent)->value_03c = 1;
				v = ((D2_CONTROL_TL*) ent)->value_080;
				if (v != 0 && v != 1 && v != -1) {
					f = g_67d3c0[v];
					if (((D2_CONTROL_TL*) ent)->value_03c)
						d2_DrawScaledSpriteQuad(dx, dy, d2_ScreenSurface, ((D2_CONTROL_TL*) ent)->data, ((D2_CONTROL_TL*) ent)->value_088, f, 1);
					else
						d2_DrawScaledSpriteQuad(dx, dy, d2_ScreenSurface, ((D2_CONTROL_TL*) ent)->data, ((D2_CONTROL_TL*) ent)->value_088, f, 0);
					goto label_46a7ab;
				}
				if (((D2_CONTROL_TL*) ent)->value_03c)
					d2_DrawHighlightSprite(dx, dy, d2_ScreenSurface, *(char**) &((D2_CONTROL_TL*) ent)->data, ((D2_CONTROL_TL*) ent)->value_088);
				else if (((D2_CONTROL_TL*) ent)->value_060) {
					if (((D2_CONTROL_TL*) ent)->value_1f4.real == flt_0_0)
						d2_DrawDimmedSpriteFrame(dx, dy, d2_ScreenSurface, *(char**) &((D2_CONTROL_TL*) ent)->data, ((D2_CONTROL_TL*) ent)->value_088);
					else
						d2_DrawSpriteFromSet(dx, dy, d2_ScreenSurface, *(char**) &((D2_CONTROL_TL*) ent)->data, ((D2_CONTROL_TL*) ent)->value_088);
				}
				else
					d2_DrawSpriteFromSet(dx, dy, d2_ScreenSurface, *(char**) &((D2_CONTROL_TL*) ent)->data, ((D2_CONTROL_TL*) ent)->value_088);
label_46a7ab:
				if (((D2_CONTROL_TL*) ent)->value_1f4.real != flt_0_0) {
					y2 = (int) ((flt_1_0 - ((D2_CONTROL_TL*) ent)->value_1f4.real) * (float) ((D2_CONTROL_TL*) ent)->height) + dy;
					if (bottom < y2)
						y2 = bottom;
					d2_SetClipRect(left, top, right, y2);
					d2_DrawDimmedSpriteFrame(dx, dy, d2_ScreenSurface, *(char**) &((D2_CONTROL_TL*) ent)->data, ((D2_CONTROL_TL*) ent)->value_088);
					d2_SetClipRect(left, top, right, bottom);
					if (d2_CurrentElementId != ((D2_CONTROL_TL*) ent)->value_000) {
						f = ((D2_CONTROL_TL*) ent)->value_1f4.real;
						if (f > g_6629c8)
							f = (float) g_6629c8;
						sprintf(u.buf, (char*) 0x67d43c, (int) (f * 100.0));
						d2_SelectFont(d2_DefaultFont + 1);
						d2_DrawWordWrappedText(dx, dy + ((D2_CONTROL_TL*) ent)->height - 0xf,
						             *(unsigned short*) (*(char**) &((D2_CONTROL_TL*) ent)->data + 6),
						             ((D2_CONTROL_TL*) ent)->height, d2_ScreenSurface, u.buf, 0x28);
					}
				}
				if (*(char*) (ent + 0x8c)) {
					if (((D2_CONTROL_TL*) ent)->font)
						d2_SelectFont(((D2_CONTROL_TL*) ent)->font);
					if (*(int*) &((D2_CONTROL_TL*) ent)->parent)
						d2_SetClipRect(left, top, right, bottom);
					else
						d2_SetClipRect(0, 0, 0x320, 0x258);
					flags = 0;
					if (((D2_CONTROL_TL*) ent)->value_03c)
						flags = 2;
					else if (((D2_CONTROL_TL*) ent)->value_060)
						flags = 1;
					if (((D2_CONTROL_TL*) ent)->value_06c)
						flags |= 8;
					if (((D2_CONTROL_TL*) ent)->value_070)
						flags |= 0x10;
					d2_GetElementResourceSize(((D2_CONTROL_TL*) ent)->value_000, &w2, &h2);
					if (((D2_CONTROL_TL*) ent)->value_1dc != -1)
						t = dx + ((D2_CONTROL_TL*) ent)->value_1dc;
					else
						t = w2 + dx + 6;
					if (((D2_CONTROL_TL*) ent)->value_1e0 != -1)
						v = dy + ((D2_CONTROL_TL*) ent)->value_1e0;
					else
						v = dy - 1;
					d2_DrawWordWrappedText(t, v, ((D2_CONTROL_TL*) ent)->width, ((D2_CONTROL_TL*) ent)->height,
					             d2_ScreenSurface, ent + 0x8c, flags);
				}
				if (*(char*) (ent + 0xcc)) {
					if ((char*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId]) == ent && !tp_d2_SelectedControl
					    && !(((D2_CONTROL_TL*) ent)->flags_1d0 & 0x40) && !((D2_CONTROL_TL*) ent)->disabled) {
						g_7725a4 = (int) ent;
						g_7725a0 = *(int*) &((D2_CONTROL_TL*) ent)->parent;
					}
				}
				break;
			case 9:
				d2_DrawTextButton(((D2_CONTROL_TL*) ent)->value_000, d2_ScreenSurface);
				break;
			case 0x40:
				if (((D2_CONTROL_TL*) ent)->mode <= 0)
					break;
				d2_DrawWindow(((D2_CONTROL_TL*) ent)->value_088, d2_ScreenSurface);
				break;
			case 0x41:
				d2_DrawField(((D2_CONTROL_TL*) ent)->value_088, d2_ScreenSurface);
				break;
			case 0x43:
				if (((D2_CONTROL_TL*) ent)->mode <= 0)
					break;
				if (((D2_CONTROL_TL*) ent)->value_078)
					break;
				if (((D2_CONTROL_TL*) ent)->flags_1d0 & 2) {
					if ((char*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId]) == ent || ((D2_CONTROL_TL*) ent)->value_038) {
						if (((D2_CONTROL_TL*) ent)->flags_1d0 & 1)
							((D2_CONTROL_TL*) ent)->value_03c = 1;
					}
					else if (((D2_CONTROL_TL*) ent)->flags_1d0 & 1)
						((D2_CONTROL_TL*) ent)->value_03c = 0;
				}
				if (((D2_CONTROL_TL*) ent)->mode == 2)
					((D2_CONTROL_TL*) ent)->mode = 1;
				d2_SelectFont(((D2_CONTROL_TL*) ent)->font);
				flags = 0;
				if (((D2_CONTROL_TL*) ent)->value_03c)
					flags = 2;
				else if (((D2_CONTROL_TL*) ent)->value_060)
					flags = 1;
				if (((D2_CONTROL_TL*) ent)->value_06c)
					flags |= 8;
				if (((D2_CONTROL_TL*) ent)->value_070)
					flags |= 0x10;
				if (((D2_CONTROL_TL*) ent)->value_054)
					flags |= 4;
				d2_DrawWordWrappedText(dx, dy, ((D2_CONTROL_TL*) ent)->width, ((D2_CONTROL_TL*) ent)->height,
				             d2_ScreenSurface, (char*) ((D2_CONTROL_TL*) ent)->value_088, flags);
				((D2_CONTROL_TL*) ent)->height = g_772548;
				d2_SelectFont(d2_CurrentFont);
				break;
			case 0x45:
				if (*(int*) &((D2_CONTROL_TL*) ent)->parent) {
					child = *(char**) &((D2_CONTROL_TL*) ent)->parent;
					d2_SetSurfaceClipRect(((D2_CONTROL_TL*) ent)->clip_left, ((D2_CONTROL_TL*) ent)->clip_top,
					             *(int*) (child + 0xc), *(int*) (child + 0x10),
					             (char*) d2_ScreenSurface);
				}
				d2_DrawValueGauge(((D2_CONTROL_TL*) ent)->value_000, d2_ScreenSurface);
				d2_SetSurfaceClipRect(0, 0, g_1040494, d2_ScreenHeight, (char*) d2_ScreenSurface);
				break;
			case 0x47:
				((D2_CONTROL_TL*) ent)->clip_top = top;
				((D2_CONTROL_TL*) ent)->clip_bottom = bottom;
				d2_DrawBitmapElement(((D2_CONTROL_TL*) ent)->value_000, d2_ScreenSurface);
				break;
			}
		}
		d2_SetClipRect(0, 0, g_1040494, d2_ScreenHeight);
		i++;
		if (!*(char**) ((char*) d2_ZOrderStack + i * 4))
			break;
	}
label_46aadd:
	if (g_7725a4) {
		d2_SetClipRect(0, 0, g_1040494, d2_ScreenHeight);
		d2_DrawElementTooltip((char*) g_7725a4);
		g_7725a0 = 0;
		g_7725a4 = 0;
	}
	if (tp_d2_SelectedControl && *(signed char*) (tp_d2_SelectedControl + 0x28) < 0 && *(int*) (tp_d2_SelectedControl + 0x12c) != -1
	    && *(int*) (tp_d2_SelectedControl + 0x1c) < *(int*) (tp_d2_SelectedControl + 0x18) && g_14ce8d4)
		d2_DrawFieldSliderPopup((char*) tp_d2_SelectedControl, d2_ScreenSurface);
	d2_SetClipRect(0, 0, g_1040494, d2_ScreenHeight);
	d2_DrawMouseCursor(g_772570, g_772574);
	d2_FlushQueuedQuads(0, 0, 0);
	d2_UpdateAllScreenFades();
	d2_CurrentFontBank = (int) d2_GetResourceData(d2_FindResourceByName((char*) 0x67d474));
	d2_FontHeight = 0x18;
	g_77251c++;
#endif
}
