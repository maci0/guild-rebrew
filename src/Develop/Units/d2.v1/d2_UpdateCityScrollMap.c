#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern int d2_HoverLatchedFlag;
#include "Develop/Units/d2.v1/d2_gui.h"
extern char d3_Universes[];
extern char tp_ch_PathGrid[];
extern int io_MiddleButtonHeld;
extern char io_UpKeyDown;
extern char io_LeftKeyDown;
extern char io_RightKeyDown;
extern char io_DownKeyDown;
extern int d2_CurrentElementId;
extern int d2_SceneTooltipFormId;
extern int d2_CityScrollMapDragEnabled;
extern float flt_5_33;
extern volatile int gm_GameTicks;
extern int d2_CurrentWindowId;
extern char* d2_CurrentWindow;
extern int d2_CityMapHeight;
extern int d2_CityMapWidth;

int __cdecl d2_UpdateWindowDrag(char*);
void __cdecl d2_RunPersonDialog(char*);
void __cdecl d3_TransformPoint(char*, char*, float*);
int __cdecl d2_CreateElement(int, int, int);
void __cdecl d2_PositionControl(int, int, int);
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
#define ADDR_1038140 0xfb1020
#define ADDR_14D0C20 0x14696e0
#define tp_ch_PathGrid ((char*) 0xfd7c50)
#define d2_HoverLatchedFlag (*(int*) 0xf8aac8)
#define io_MiddleButtonHeld (*(int*) 0x14673a8)
#define io_UpKeyDown (*(char*) 0x1468288)
#define io_LeftKeyDown (*(char*) 0x146828b)
#define io_RightKeyDown (*(char*) 0x146828d)
#define io_DownKeyDown (*(char*) 0x1468290)
#define d2_CurrentElementId (*(int*) 0x5fe710)
#define d2_SceneTooltipFormId (*(int*) 0x62a8cc)
#define d2_CityScrollMapDragEnabled (*(int*) 0x62c26c)
#define flt_5_33 (*(float*) 0x62c270)
#define gm_GameTicks (*(volatile int*) 0x6333cc)
#define d2_CurrentWindowId (*(int*) 0x6ed938)
#define d2_CurrentWindow (*(char**) 0x6ed980)
#define d2_CityMapHeight (*(int*) 0x6f4ee4)
#define d2_CityMapWidth (*(int*) 0x6f4ee8)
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
#define MAP_CLIP_LEFT (((D2_CONTROL_GOLD*) d2_Controls)[*slot].clip_left)
#define MAP_CLIP_RIGHT (((D2_CONTROL_GOLD*) d2_Controls)[*slot].clip_right)
#define MAP_CLIP_TOP (((D2_CONTROL_GOLD*) d2_Controls)[*slot].clip_top)
#define MAP_CLIP_BOTTOM (((D2_CONTROL_GOLD*) d2_Controls)[*slot].clip_bottom)
#define MAP_FORM (*(char**) &((D2_CONTROL_GOLD*) d2_Controls)[*slot].value_040)
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x595bf0: addresses read from its body (D18) */
#define ADDR_86834C 0x8103ec
#define ADDR_868350 0x8103f0
#define ADDR_1015F40 0xfbb3a0
#define ADDR_7F4CA2 0x79cd42
#define ADDR_7F4CF4 0x79cd94
#define ADDR_7F4CA0 0x79cd40
#define ADDR_14D0020 0x1474f20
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
	if (d2_CityScrollMapDragEnabled) {
		state[0x9e7] = 0;
		state[0x9e7] = d2_UpdateWindowDrag((char*) (state[2] * MAP_WINDOW_STRIDE + ADDR_1015F40));
		state[0x9e7] |= MAP_SCROLL((char*) (state[2] * MAP_WINDOW_STRIDE + ADDR_1015F40));
		if (state[0x9e7] != 0) {
			state[0x9e8] = gm_GameTicks;
		}
	}
	if (d2_HoverLatchedFlag != -1 && (unsigned int) gm_GameTicks > (unsigned int) (state[0x9e8] + 0x4b)
	    && io_MiddleButtonHeld && d2_SceneTooltipFormId == -1 && state[0x9e9] > 0) {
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
		if (*(int*) (obj + 0x88) != (int) d3_Universes) {
			goto check;
		}
		e = *(char**) (obj + 0x34);
		d3_TransformPoint(e, e + 0x4c, pos);
		x = (((double) pos[0] - *(float*) t) / *(float*) (t + 0x10)
		    - *(int*) (view + 0x20) * 0.5);
		x = x * flt_5_33;
		y = (((double) pos[2] - *(float*) (t + 8)) / *(float*) (t + 0x18)
		    - *(int*) (view + 0x20) * 0.5);
		y = y * flt_5_33;
		q = (fabs(x) / (d2_CityMapWidth * 0.5f));
		qy = (fabs(y) / (d2_CityMapHeight * 0.5f));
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
		sy = ((float) (d2_CityMapHeight / 2) + (float) oy + y);
		sx = ((float) (d2_CityMapWidth / 2) + (float) ox + x);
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
		        || *(int*) (obj + 0x88) != (int) d3_Universes)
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
	if (io_UpKeyDown) {
		d2_ScrollWindow(0, -4, d2_CurrentWindowId);
		return;
	}
	if (io_DownKeyDown) {
		d2_ScrollWindow(0, 4, d2_CurrentWindowId);
		return;
	}
	if (io_LeftKeyDown) {
		d2_ScrollWindow(-4, 0, d2_CurrentWindowId);
		return;
	}
	if (io_RightKeyDown) {
		d2_ScrollWindow(4, 0, d2_CurrentWindowId);
	}
}
