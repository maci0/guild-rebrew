extern int g_100f888;
#include "Develop/Units/d2.v1/d2_gui.h"
extern char tp_ch_PathGrid[];
extern int g_14ce8e8;
extern char g_14cf7c8;
extern char g_14cf7cb;
extern char g_14cf7cd;
extern char g_14cf7d0;
extern int d2_CurrentElementId;
extern int g_6a99e8;
extern int g_6ab3dc;
extern float g_6ab3e0;
extern volatile int gm_GameTicks;
extern int d2_CurrentWindowId;
extern char* d2_CurrentWindow;
extern unsigned char gm_ActiveTownIndex;
extern int g_778d20;
extern int g_778d24;
extern char gm_EntitySlotTable[];

int __cdecl d2_UpdateWindowDrag(char*);
int __cdecl d2_ScrollMapViewport(char*);
void __cdecl d2_RunPersonDialog(char*);
void __cdecl d3_TransformPoint(char*, char*, float*);
int __cdecl d2_CreateElement(int, int, int);
void __cdecl d2_PositionControl(int, int, int);
void __cdecl d2_DestroyElement(int);
void __cdecl d2_ScrollWindow(int, int, int);
char* __cdecl fcn_0050d490(char*);

#if defined(REBREW_GOLD)
#include <math.h>
#include "Develop/Units/d2.v1/gold_window.h"
int __cdecl d2_ScrollMinimapViewport(char*);
void __cdecl ShowPersonTooltip(char*);
int __cdecl d2_CreateElementAt(short, short, int);
void __cdecl d2_MoveElement(short, short, int);
void __cdecl d2_DestroyGuiElement(int);
short* __cdecl gm_ResolveParentEntity(short*);
#define ADDR_86834C 0x7e422c
#define ADDR_868350 0x7e4230
#define ADDR_1015F40 0xf8f120
#define ADDR_7F4CA2 0x770b82
#define ADDR_7F4CF4 0x770bd4
#define ADDR_7F4CA0 0x770b80
#define ADDR_14D0020 0x1468ae0
#define ADDR_10432C0 0xfd7ba0
#define ADDR_1038140 0xfb1020
#define ADDR_14D0C20 0x14696e0
#define tp_ch_PathGrid ((char*) 0xfd7c50)
#define g_100f888 (*(int*) 0xf8aac8)
#define g_14ce8e8 (*(int*) 0x14673a8)
#define g_14cf7c8 (*(char*) 0x1468288)
#define g_14cf7cb (*(char*) 0x146828b)
#define g_14cf7cd (*(char*) 0x146828d)
#define g_14cf7d0 (*(char*) 0x1468290)
#define d2_CurrentElementId (*(int*) 0x5fe710)
#define g_6a99e8 (*(int*) 0x62a8cc)
#define g_6ab3dc (*(int*) 0x62c26c)
#define g_6ab3e0 (*(float*) 0x62c270)
#define gm_GameTicks (*(volatile int*) 0x6333cc)
#define d2_CurrentWindowId (*(int*) 0x6ed938)
#define d2_CurrentWindow (*(char**) 0x6ed980)
#define g_778d20 (*(int*) 0x6f4ee4)
#define g_778d24 (*(int*) 0x6f4ee8)
#define MAP_WINDOW_STRIDE 0x3c4
#define MAP_FORM_STRIDE 684
#define MAP_RELATED_OFFSET 0x200
#define MAP_SCROLL d2_ScrollMinimapViewport
#define MAP_PERSON ShowPersonTooltip
#define MAP_CREATE d2_CreateElementAt
#define MAP_MOVE d2_MoveElement
#define MAP_DESTROY d2_DestroyGuiElement
#define MAP_RESOLVE(p) ((char*) gm_ResolveParentEntity((short*) (p)))
#define MAP_WIN_X (((GOLD_GUI_WINDOW*)d2_CurrentWindow)->x)
#define MAP_WIN_Y (((GOLD_GUI_WINDOW*)d2_CurrentWindow)->y)
#define MAP_WIN_WIDTH (((GOLD_GUI_WINDOW*)d2_CurrentWindow)->width)
#define MAP_WIN_HEIGHT (((GOLD_GUI_WINDOW*)d2_CurrentWindow)->height)
#define MAP_SCROLL_X (*(short*) &((GOLD_GUI_WINDOW*)d2_CurrentWindow)->unk_24c[0x0c])
#define MAP_SCROLL_Y (*(short*) &((GOLD_GUI_WINDOW*)t)->scroll)
#define MAP_CLIP_LEFT (((D2_CONTROL_GOLD*) g_00f8f080)[*slot].clip_left)
#define MAP_CLIP_RIGHT (((D2_CONTROL_GOLD*) g_00f8f080)[*slot].clip_right)
#define MAP_CLIP_TOP (((D2_CONTROL_GOLD*) g_00f8f080)[*slot].clip_top)
#define MAP_CLIP_BOTTOM (((D2_CONTROL_GOLD*) g_00f8f080)[*slot].clip_bottom)
#define MAP_FORM (*(char**) &((D2_CONTROL_GOLD*) g_00f8f080)[*slot].value_040)
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x595bf0: addresses read from its body (D18) */
#define ADDR_86834C 0x8103ec
#define ADDR_868350 0x8103f0
#define ADDR_1015F40 0xfbb3a0
#define ADDR_7F4CA2 0x79cd42
#define ADDR_7F4CF4 0x79cd94
#define ADDR_7F4CA0 0x79cd40
#define ADDR_14D0020 0x1474f20
#define ADDR_10432C0 0xfe81c0
#define ADDR_1038140 0xfdd5a0
#define ADDR_14D0C20 0x1475b20
#else
#define ADDR_86834C 0x86834c
#define ADDR_868350 0x868350
#define ADDR_1015F40 0x1015f40
#define ADDR_7F4CA2 0x7f4ca2
#define ADDR_7F4CF4 0x7f4cf4
#define ADDR_7F4CA0 0x7f4ca0
#define ADDR_14D0020 0x14d0020
#define ADDR_10432C0 0x10432c0
#define ADDR_1038140 0x1038140
#define ADDR_14D0C20 0x14d0c20
#endif
#if !defined(REBREW_GOLD)
#define MAP_WINDOW_STRIDE 0x3cc
#define MAP_FORM_STRIDE 700
#define MAP_RELATED_OFFSET 0x204
#define MAP_SCROLL d2_ScrollMapViewport
#define MAP_PERSON d2_RunPersonDialog
#define MAP_CREATE d2_CreateElement
#define MAP_MOVE d2_PositionControl
#define MAP_DESTROY d2_DestroyElement
#define MAP_RESOLVE(p) fcn_0050d490(p)
#define MAP_WIN_X (*(int*) (d2_CurrentWindow + 4))
#define MAP_WIN_Y (*(int*) (d2_CurrentWindow + 8))
#define MAP_WIN_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#define MAP_WIN_HEIGHT (*(int*) (d2_CurrentWindow + 0x10))
#define MAP_SCROLL_X (*(int*) (d2_CurrentWindow + 0x268))
#define MAP_SCROLL_Y (*(int*) (t + 0x258))
#define MAP_CLIP_LEFT (((D2_CONTROL_TL*)d2_Controls)[*slot].clip_left)
#define MAP_CLIP_RIGHT (((D2_CONTROL_TL*)d2_Controls)[*slot].clip_right)
#define MAP_CLIP_TOP (((D2_CONTROL_TL*)d2_Controls)[*slot].clip_top)
#define MAP_CLIP_BOTTOM (((D2_CONTROL_TL*)d2_Controls)[*slot].clip_bottom)
#define MAP_FORM (*(char**) &((D2_CONTROL_TL*)d2_Controls)[*slot].value_050)
#endif
/* ADDRESS: GOLDTL 0x005b11f0 */
/* ADDRESS: GOLDDE 0x00595bf0 */
/* ADDRESS: GOLD 0x005a7e20 */
void __cdecl d2_UpdateCityScrollMap(int* state)
{
	char* view;
	char* t;
	char* e;
	char* p;
	float pos[4];
	float x;
	float y;
	float q;
	float qy;
	int i;
	int n;
	int ox;
	int oy;
	int id;
	int sx;
	int sy;
	int* slot;
	int list;
	int obj;
	unsigned short w;
	unsigned char kind;

	view = *(char**) tp_ch_PathGrid;
	ox = *(int*) (gm_ActiveTownIndex * 0x2f4 + ADDR_86834C);
	oy = *(int*) (gm_ActiveTownIndex * 0x2f4 + ADDR_868350);
	d2_CurrentWindowId = state[2];
	d2_CurrentWindow = (char*) (state[2] * MAP_WINDOW_STRIDE + ADDR_1015F40);
	t = d2_CurrentWindow;
	if (g_6ab3dc) {
		state[0x9e7] = 0;
		state[0x9e7] = d2_UpdateWindowDrag((char*) (state[2] * MAP_WINDOW_STRIDE + ADDR_1015F40));
		state[0x9e7] |= MAP_SCROLL((char*) (state[2] * MAP_WINDOW_STRIDE + ADDR_1015F40));
		if (state[0x9e7] != 0) {
			state[0x9e8] = gm_GameTicks;
		}
	}
	if (g_100f888 != -1 && (unsigned int) gm_GameTicks > (unsigned int) (state[0x9e8] + 0x4b)
	    && g_14ce8e8 && g_6a99e8 == -1 && state[0x9e9] > 0) {
		n = 0;
		p = (char*) (state + 0x38);
		i = d2_CurrentElementId;
		do {
			if (i != -1 && i == *(int*) (p - 4)) {
				w = *(unsigned short*) (*(int*) p + 0x27);
				if (w != 0xffff
				    && *(unsigned char*) (w * 0x21c + ADDR_7F4CA2) < 10) {
					MAP_PERSON((char*) (w * 0x21c + ADDR_7F4CA0));
					i = d2_CurrentElementId;
				}
			}
			n += 1;
			p += 6 * 4;
		} while (n < state[0x9e9]);
	}
	d2_CurrentWindowId = state[2];
	list = ADDR_14D0020;
	slot = state + 0x637;
	for (;;) {
		obj = *(int*) list;
		if (obj == 0) {
			goto next;
		}
		if (*(int*) (obj + 0x88) != ADDR_10432C0) {
			goto check;
		}
		e = *(char**) (obj + 0x34);
		d3_TransformPoint(e, e + 0x4c, pos);
		x = (((double) pos[0] - *(float*) t) / *(float*) (t + 0x10)
		    - *(int*) (view + 0x20) * 0.5);
		x = x * g_6ab3e0;
		y = (((double) pos[2] - *(float*) (t + 8)) / *(float*) (t + 0x18)
		    - *(int*) (view + 0x20) * 0.5);
		y = y * g_6ab3e0;
		q = (fabs(x) / (g_778d24 * 0.5f));
		qy = (fabs(y) / (g_778d20 * 0.5f));
		if (x < 0) {
			x = x - q * 51.0f;
		} else {
			x = q * 51.0f + x;
		}
		if (y < 0) {
			y = y - qy * 51.0f;
		} else {
			y = qy * 51.0f + y;
		}
		sy = ((float) (g_778d20 / 2) + (float) oy + y);
		sx = ((float) (g_778d24 / 2) + (float) ox + x);
		if (*slot == -1) {
			e = *(char**) (obj + 0x34);
			if (*(int*) (e + 0x218) == 1 && *(int*) (obj + 0x124) == 0) {
				goto check;
			}
			id = *(int*) (e + MAP_RELATED_OFFSET);
			if (id != 0 && *(int*) (obj + 0x124) == 0) {
				if (*(int*) (id + 0x16c) == 0) {
					goto check;
				}
				w = *(unsigned short*) (*(int*) (id + 0x16c) + 0x27);
				if (w == 0xffff) {
					goto check;
				}
				kind = *(unsigned char*) (w * 0x21c + ADDR_7F4CA2);
				if (kind == 6 || kind == 7 || kind == 5) {
					n = MAP_CREATE(MAP_WIN_X + sx, MAP_WIN_Y + sy,
					    *(int*) (w * 0x21c + ADDR_7F4CF4) - 0x53);
					*slot = n;
					if (n == -1) {
						goto next;
					}
					MAP_CLIP_LEFT = MAP_WIN_X;
					MAP_CLIP_RIGHT = MAP_WIN_WIDTH + MAP_WIN_X;
					MAP_CLIP_TOP = MAP_WIN_Y;
					MAP_CLIP_BOTTOM = MAP_WIN_HEIGHT + MAP_WIN_Y;
					MAP_FORM = (char*) (state[0] * MAP_FORM_STRIDE + ADDR_1038140);
					goto check;
				}
				goto check;
			}
			if (id != 0 && *(int*) (obj + 0x124) != 0) {
				p = MAP_RESOLVE((char*) id);
				if (p == 0) {
					goto check;
				}
				kind = p[2];
				if (kind != 6 && kind != 7 && kind != 5) {
					goto check;
				}
				n = MAP_CREATE(MAP_WIN_X + sx, MAP_WIN_Y + sy,
				    *(int*) (p + 0x54) - 0x53);
				*slot = n;
				if (n == -1) {
					goto next;
				}
				MAP_CLIP_LEFT = MAP_WIN_X;
				MAP_CLIP_RIGHT = MAP_WIN_WIDTH + MAP_WIN_X;
				MAP_CLIP_TOP = MAP_WIN_Y;
				MAP_CLIP_BOTTOM = MAP_WIN_HEIGHT + MAP_WIN_Y;
				MAP_FORM = (char*) (state[0] * MAP_FORM_STRIDE + ADDR_1038140);
			}
		} else {
			e = *(char**) (obj + 0x34);
			if (*(int*) (e + 0x218) == 1 && *(int*) (obj + 0x124) == 0) {
				goto check;
			}
			MAP_MOVE(MAP_WIN_X - MAP_SCROLL_X + sx,
			    MAP_WIN_Y - MAP_SCROLL_Y + sy, *slot);
			MAP_CLIP_LEFT = MAP_WIN_X;
			MAP_CLIP_RIGHT = MAP_WIN_WIDTH + MAP_WIN_X;
			MAP_CLIP_TOP = MAP_WIN_Y;
			MAP_CLIP_BOTTOM = MAP_WIN_HEIGHT + MAP_WIN_Y;
		}

check:
		if (*slot != -1
		    && (*(int*) (*(int*) (obj + 0x34) + 0x218) == 1
		        || *(int*) (obj + 0x88) != ADDR_10432C0)
		    && *(int*) (obj + 0x124) == 0) {
			MAP_DESTROY(*slot);
			*slot = -1;
		}
next:
		slot += 1;
		list += 4;
		if (list >= ADDR_14D0C20) {
			break;
		}
	}
	if (g_14cf7c8) {
		d2_ScrollWindow(0, -4, d2_CurrentWindowId);
		return;
	}
	if (g_14cf7d0) {
		d2_ScrollWindow(0, 4, d2_CurrentWindowId);
		return;
	}
	if (g_14cf7cb) {
		d2_ScrollWindow(-4, 0, d2_CurrentWindowId);
		return;
	}
	if (g_14cf7cd) {
		d2_ScrollWindow(4, 0, d2_CurrentWindowId);
	}
}
