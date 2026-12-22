#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern int d2_HoverLatchedFlag;
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern D2_FORM_RECORD d2_Forms[];
extern char d3_Universes[];
extern char tp_ch_PathGrid[];
extern int d2_SceneTooltipFormId;
extern int d2_CityScrollMapDragEnabled;
extern float flt_5_33;
extern char* d2_CurrentWindow;

int d2_UpdateWindowDrag(char*);
void d2_RunPersonDialog(char*);
void d3_TransformPoint(char*, char*, float*);
#ifndef REBREW_GOLD
void d2_PositionControl(int, int, int);
#endif

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"

#include <math.h>
void ShowPersonTooltip(char*);
void d2_PositionControl(short, short, int);
int d2_CreateElement(short x, short y, int type);
#define ADDR_86834C 0x7e422c
#define ADDR_868350 0x7e4230
#define ADDR_1015F40 ((int) d2_Windows)
#define ADDR_7F4CA2 ((int) gm_EntitySlotTable + 0x2)
#define ADDR_7F4CF4 ((int) gm_EntitySlotTable + 0x54)
#define ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#define ADDR_14D0020 ((int) ch_CharacterSlots)
#define ADDR_1038140 ((int) d2_Forms)
#define ADDR_14D0C20 0x14696e0
#define MAP_WINDOW_STRIDE 0x3c4
#define MAP_FORM_STRIDE 684
#define MAP_RELATED_OFFSET 0x200
#define MAP_SCROLL d2_ScrollMinimapViewport
#define MAP_PERSON ShowPersonTooltip
#define MAP_CREATE d2_CreateElement
#define MAP_MOVE d2_PositionControl
#define MAP_DESTROY d2_DestroyElement
#define MAP_WIN_X (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->x)
#define MAP_WIN_Y (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->y)
#define MAP_WIN_WIDTH (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->width)
#define MAP_WIN_HEIGHT (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->height)
#define MAP_SCROLL_X (*(short*) &((GOLD_GUI_WINDOW*) d2_CurrentWindow)->scroll_state[0x0c])
#define MAP_SCROLL_Y (*(short*) &((GOLD_GUI_WINDOW*) t)->scroll)
#define MAP_CLIP_LEFT (((D2_CONTROL_GOLD*) d2_Controls)[*slot].clip_left)
#define MAP_CLIP_RIGHT (((D2_CONTROL_GOLD*) d2_Controls)[*slot].clip_right)
#define MAP_CLIP_TOP (((D2_CONTROL_GOLD*) d2_Controls)[*slot].clip_top)
#define MAP_CLIP_BOTTOM (((D2_CONTROL_GOLD*) d2_Controls)[*slot].clip_bottom)
#define MAP_FORM (*(char**) &((D2_CONTROL_GOLD*) d2_Controls)[*slot].value_040)
#elif defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x595bf0: addresses read from its body (D18) */
#define ADDR_86834C 0x8103ec
#define ADDR_868350 0x8103f0
#define ADDR_1015F40 0xfbb3a0
#define ADDR_7F4CA2 ((int) gm_EntitySlotTable + 0x2)
#define ADDR_7F4CF4 ((int) gm_EntitySlotTable + 0x54)
#define ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#define ADDR_14D0020 ((int) ch_CharacterSlots)
#define ADDR_1038140 ((int) d2_Forms)
#define ADDR_14D0C20 0x1475b20
#else
#define ADDR_86834C 0x86834c
#define ADDR_868350 0x868350
#define ADDR_1015F40 0x1015f40
#define ADDR_7F4CA2 ((int) gm_EntitySlotTable + 0x2)
#define ADDR_7F4CF4 ((int) gm_EntitySlotTable + 0x54)
#define ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#define ADDR_14D0020 ((int) ch_CharacterSlots)
#define ADDR_1038140 ((int) d2_Forms)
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
#define MAP_WIN_X (*(int*) (d2_CurrentWindow + 4))
#define MAP_WIN_Y (*(int*) (d2_CurrentWindow + 8))
#define MAP_WIN_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#define MAP_WIN_HEIGHT (*(int*) (d2_CurrentWindow + 0x10))
#define MAP_SCROLL_X (*(int*) (d2_CurrentWindow + 0x268))
#define MAP_SCROLL_Y (*(int*) (t + 0x258))
#define MAP_CLIP_LEFT (((D2_CONTROL_TL*) d2_Controls)[*slot].clip_left)
#define MAP_CLIP_RIGHT (((D2_CONTROL_TL*) d2_Controls)[*slot].clip_right)
#define MAP_CLIP_TOP (((D2_CONTROL_TL*) d2_Controls)[*slot].clip_top)
#define MAP_CLIP_BOTTOM (((D2_CONTROL_TL*) d2_Controls)[*slot].clip_bottom)
#define MAP_FORM (*(char**) &((D2_CONTROL_TL*) d2_Controls)[*slot].value_050)
#endif
/* ADDRESS: GOLDTL 0x005b11f0 */
/* ADDRESS: GOLDDETL 0x00595bf0 */
/* ADDRESS: GOLD 0x005a7e20 */
/* ADDRESS: GOLDDE 0x005a7cd0 */
void d2_UpdateCityScrollMap(int* state)
{
	BOOL tmp;
	char* view;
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
	char* t;
	int id;
	int sx;
	int sy;
	int* slot;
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
	if (d2_HoverLatchedFlag != -1 && (unsigned int) gm_GameTicks > (unsigned int) (state[0x9e8] + 0x4b) &&
		io_MiddleButtonHeld && d2_SceneTooltipFormId == -1 && state[0x9e9] > 0) {
		n ^= n;
		p = (char*) (state + 0x38);
		i = d2_CurrentElementId;
		do {
			if (i != -1 && i == *(int*) (p - 4)) {
				w = *(unsigned short*) (*(int*) p + 0x27);
				if (w != 0xffff && *(unsigned char*) (w * 0x21c + ADDR_7F4CA2) < 10) {
					MAP_PERSON(gm_EntitySlotTable + w * 0x21c);
					i = d2_CurrentElementId;
				}
			}
			n += 1;
			p += 6 * 4;
		} while (n < state[0x9e9]);
	}
	d2_CurrentWindowId = state[2];
	for (i = 0; i < 0x300; i++) {
		slot = state + 0x637 + i;
		obj = (int) ch_CharacterSlots[i];
		if (obj == 0) {
			goto next;
		}
		if (*(int*) (obj + 0x88) != (int) d3_Universes) {
			goto check;
		}
		e = *(char**) (obj + 0x34);
		d3_TransformPoint(e, e + 0x4c, pos);
		x =
			(((double) pos[0] - *(float*) view) / *(float*) (view + 0x10) -
			 *(int*) (*(char**) tp_ch_PathGrid + 0x20) * 0.5);
		x = x * flt_5_33;
		y =
			(((double) pos[2] - *(float*) (view + 8)) / *(float*) (view + 0x18) -
			 *(int*) (*(char**) tp_ch_PathGrid + 0x20) * 0.5);
		y = y * flt_5_33;
		q = (fabs(x) / (d2_CityMapWidth * 0.5f));
		qy = (fabs(y) / (d2_CityMapHeight * 0.5f));
		if (x < 0) {
			x = x - q * 51.0f;
		}
		else {
			x = q * 51.0f + x;
		}
		if (y < 0) {
			y = y - qy * 51.0f;
		}
		else {
			y = qy * 51.0f + y;
		}
		sx = ((float) (d2_CityMapWidth / 2) + (float) ox + x);
		sy = ((float) (d2_CityMapHeight / 2) + (float) oy + y);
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
					n = *(int*) (w * 0x21c + ADDR_7F4CF4) - 0x53;
					tmp = MAP_CREATE(MAP_WIN_X + sx, MAP_WIN_Y + sy, n);
					n = tmp;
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
			id = *(int*) (e + MAP_RELATED_OFFSET);
			if (id != 0 && *(int*) (obj + 0x124) != 0) {
				p = (char*) gm_ResolveParentEntity((short*) id);
				if (p == 0) {
					goto check;
				}
				kind = p[2];
				if (kind != 6 && kind != 7 && kind != 5) {
					goto check;
				}
				n = *(int*) (p + 0x54) - 0x53;
				n = MAP_CREATE(MAP_WIN_X + sx, MAP_WIN_Y + sy, n);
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
		}
		else {
			e = *(char**) (obj + 0x34);
			if (*(int*) (e + 0x218) == 1 && *(int*) (obj + 0x124) == 0) {
				goto check;
			}
			MAP_MOVE(MAP_WIN_X - MAP_SCROLL_X + sx, MAP_WIN_Y - MAP_SCROLL_Y + sy, *slot);
			MAP_CLIP_LEFT = MAP_WIN_X;
			MAP_CLIP_RIGHT = MAP_WIN_WIDTH + MAP_WIN_X;
			MAP_CLIP_TOP = MAP_WIN_Y;
			MAP_CLIP_BOTTOM = MAP_WIN_HEIGHT + MAP_WIN_Y;
		}

	check:
		if (*slot != -1 &&
			(*(int*) (*(int*) (obj + 0x34) + 0x218) == 1 || *(int*) (obj + 0x88) != (int) d3_Universes) &&
			*(int*) (obj + 0x124) == 0) {
			MAP_DESTROY(*slot);
			*slot = -1;
		}
	next:;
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
