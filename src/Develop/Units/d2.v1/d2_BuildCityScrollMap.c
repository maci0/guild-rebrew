#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/client_table_names.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d2_CityScrollMapObjects;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_5_33;
extern char* tp_ch_PathGrid;
extern char* d2_CurrentWindow;
unsigned char* gm_StartFilteredEntitySearch(int, ...);
unsigned char* gm_FindNextFilteredEntity(void);
void d3_TransformPoint(char*, float*, float*);
#if !defined(REBREW_GOLD)
int d3sm_3D2SuperMap(float*, float*, int*, int*, float*);
#endif
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
void d2_ProjectMapCoordToScreen(char*, int, int);
void d2_FormatPriceText(int, int);
#if !defined(REBREW_GOLD)
void d2_PositionControl(int, int, int);
#endif
#if !defined(REBREW_GOLD)
char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
#endif
void d3_SelectSceneContext(int, int);
void d2_UpdateWindowScroll(int);

typedef struct ScrollSlot {
	int handle; /* 0x00 */
	char* ent;  /* 0x04 */
	int x;      /* 0x08 */
	int y;      /* 0x0c */
	float fx;   /* 0x10 */
	float fy;   /* 0x14 */
} ScrollSlot;

#define g_town_flags(t) (((unsigned char*) (t))[4])
#define g_town_dir(t) (*(int*) ((t) + 8))
#define g_town_count(t) (*(int*) ((t) + 0x27a4))
#define g_entity_type(t) ((unsigned char*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(t)]))
#include "Develop/Units/d2.v1/d2_gui.h"

#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/gold_window.h"
char d3sm_3D2SuperMap(float*, float*, int*, int*, float*);
void d2_PositionControl(short, short, int);
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
#define CITY_GRID (tp_ch_PathGrid)
#define CITY_BASE_X 0x7e422c
#define CITY_BASE_Y 0x7e4230
#define CITY_SCALE (flt_5_33)
#define CITY_TOWNS ((char*) gm_TownTable)
#define CITY_ENTITY(i) ((ENTITY_RECORD*) (((int) gm_EntitySlotTable) + (i) * 0x21c))
#define CITY_KIND(i) (((ENTITY_SLOT*) CITY_ENTITY(i))->grade.u8)
#define CITY_WINDOW(i) ((char*) &d2_Windows[i])
#define g_cur_dir d2_CurrentWindowId
#define g_cur_building d2_CurrentWindow
#define CITY_CONTROL(i) (((D2_CONTROL_GOLD*) d2_Controls)[i])
#define CITY_VISIBLE(i) CITY_CONTROL(i).value_04c
#define CITY_FLAGS(i) CITY_CONTROL(i).flags_1c0
#define CITY_MODE(i) (*(int*) &CITY_CONTROL(i).payload[0x140])
#define CITY_FIRST(i) CITY_CONTROL(i).value_1cc
#define CITY_SECOND(i) CITY_CONTROL(i).value_1d0
#define CITY_WIDTH(i) CITY_CONTROL(i).width
#define CITY_HEIGHT(i) CITY_CONTROL(i).height
#define CITY_TEXT(i) ((char*) &CITY_CONTROL(i).payload[0x40])
#define CITY_OBJECT(i) (*(int*) CITY_CONTROL(i).unknown_2e8)
#define CITY_X (((GOLD_GUI_WINDOW*) g_cur_building)->x)
#define CITY_Y (((GOLD_GUI_WINDOW*) g_cur_building)->y)
#define CITY_WIN_WIDTH (((GOLD_GUI_WINDOW*) g_cur_building)->width)
#define CITY_WIN_HEIGHT (((GOLD_GUI_WINDOW*) g_cur_building)->height)
#define CITY_SCROLL_X (*(int*) &((GOLD_GUI_WINDOW*) g_cur_building)->scroll_state[0x0c])
#define CITY_SCROLL_Y (((GOLD_GUI_WINDOW*) g_cur_building)->scroll)
#define CITY_CONTEXT d3_CurrentContextIndex
#define CITY_AMBUSH "sp_AUFLAUERLEGEN_NORDEN"
#define CITY_AMBUSH_END "HE_NULL"
#define CITY_OBJECTS (*(char**) 0x6f26b0)
#define CITY_VISITED (d2_VisitedBuilding)
#define CITY_INTERIOR (*(char**) &d2_InteriorBuilding)
#define CITY_CAMERA d3_ActiveCamera
#define CITY_MAP_WIDTH (d2_CityMapWidth)
#define CITY_MAP_HEIGHT (d2_CityMapHeight)
#define CITY_SAMPLE d3sm_3D2SuperMap
#define CITY_POSITION d2_PositionControl
#define CITY_FORMAT d2_FormatCityScrollEntryText
#define CITY_FIND d3_FindSceneObject
#else
#define CITY_GRID tp_ch_PathGrid
#if defined(REBREW_GOLDDETL)
#define CITY_BASE_X 0x8103ec
#define CITY_BASE_Y 0x8103f0
#else
#define CITY_BASE_X 0x86834c
#define CITY_BASE_Y 0x868350
#endif
#define CITY_SCALE flt_5_33
#define CITY_TOWNS gm_TownTable
#define CITY_ENTITY(i) (&((ENTITY_RECORD*) gm_EntitySlotTable)[i])
#define CITY_KIND(i) gm_SlotTableKindView[i].kind
#define CITY_WINDOW(i) ((char*) &d2_Windows[i])
#define g_cur_dir d2_CurrentWindowId
#define g_cur_building d2_CurrentWindow
#define CITY_CONTROL(i) (((D2_CONTROL_TL*) d2_Controls)[i])
#define CITY_VISIBLE(i) CITY_CONTROL(i).value_05c
#define CITY_FLAGS(i) CITY_CONTROL(i).flags_1d0
#define CITY_MODE(i) CITY_CONTROL(i).value_1cc
#define CITY_FIRST(i) CITY_CONTROL(i).value_1dc
#define CITY_SECOND(i) CITY_CONTROL(i).value_1e0
#define CITY_WIDTH(i) CITY_CONTROL(i).width
#define CITY_HEIGHT(i) CITY_CONTROL(i).height
#define CITY_TEXT(i) ((char*) &CITY_CONTROL(i) + 0xcc)
#define CITY_OBJECT(i) (*(int*) &CITY_CONTROL(i).associated_object)
#define CITY_X (*(int*) (g_cur_building + 4))
#define CITY_Y (*(int*) (g_cur_building + 8))
#define CITY_WIN_WIDTH (*(int*) (g_cur_building + 0xc))
#define CITY_WIN_HEIGHT (*(int*) (g_cur_building + 0x10))
#define CITY_SCROLL_X (*(int*) (g_cur_building + 0x268))
#define CITY_SCROLL_Y (*(int*) (g_cur_building + 0x258))
#define CITY_CONTEXT d3_CurrentContextIndex
#define CITY_AMBUSH g_AmbushLocationNames[0]
#define CITY_AMBUSH_END ((char*) (g_AmbushLocationNames + 8))
#define CITY_OBJECTS d2_CityScrollMapObjects
#define CITY_VISITED d2_VisitedBuilding
#define CITY_INTERIOR d2_InteriorBuilding
#define CITY_CAMERA d3_ActiveCamera
#define CITY_MAP_WIDTH d2_CityMapWidth
#define CITY_MAP_HEIGHT d2_CityMapHeight
#define CITY_SAMPLE d3sm_3D2SuperMap
#define CITY_POSITION d2_PositionControl
#define CITY_FORMAT d2_FormatPriceText
#define CITY_FIND d3_FindSceneObject
#endif
#if defined(REBREW_GOLD)
extern int d2_CurrentWindowId;
extern char* d2_CurrentWindow;
extern int d3_CurrentContextIndex;
extern char* d3_ActiveCamera;
#endif

/* ADDRESS: GOLDTL 0x005b0230 */
/* ADDRESS: GOLDDETL 0x00594c30 */
/* ADDRESS: GOLD 0x005a6e00 */
/* ADDRESS: GOLDDE 0x005a6cb0 */
void d2_BuildCityScrollMap(char* town)
{
	ScrollSlot* slot;
	ScrollSlot tmp;
	unsigned char* ent;
	unsigned char* list;
	unsigned char* next;
	char* obj;
	char* p;
	int* tab;
	int offs[16];
	int tex;
	int base_x;
	int base_y;
	int bld_x;
	int bld_y;
	int dir;
	int mode;
	int handle;
	int count;
	int idx;
	int i;
	int j;
	unsigned char kind_type;
	unsigned short kind;
	float pos[4];
	float height;
	unsigned char copied;
	ScrollSlot* candidate;
	char* win;

	tex = (int) CITY_GRID;
	idx = gm_ActiveTownIndex * 0x2f4;
	base_x = *(int*) (idx + CITY_BASE_X);
	base_y = *(int*) (idx + CITY_BASE_Y);

	offs[0] = 0;
	offs[1] = -1;
	offs[2] = 1;
	offs[3] = 0;
	offs[4] = 1;
	offs[5] = 0;
	offs[6] = 1;
	offs[7] = 1;
	offs[8] = 0;
	offs[9] = 1;
	offs[10] = -1;
	offs[11] = 1;
	offs[12] = -1;
	offs[13] = 0;
	offs[14] = -1;
	offs[15] = -1;

	slot = (ScrollSlot*) (town + 0xe0);
	i = 0x100;
	do {
		*(int*) ((char*) slot - 4) = -1;
		*(char**) slot = 0;
		slot = (ScrollSlot*) ((char*) slot + 0x18);
	} while (--i);
	tab = (int*) (town + 0x24dc);
	for (i = 0; i < 0x80; i++) {
		*tab++ = -1;
	}
	tab = (int*) (town + 0x18dc);
	for (i = 0; i < 0x300; i++) {
		*tab++ = -1;
	}
	g_town_count(town) = 0;

	p = (char*) gm_StartFilteredEntitySearch(2, 5, 9, 4, (unsigned short) gm_LocalPlayerSlot);
	ent = gm_StartFilteredEntitySearch(1, 6);
	count = 0;
	candidate = (ScrollSlot*) (town + 0xe0);
	if (ent != 0) {
		do {
			if (count >= 0x100) {
				break;
			}
			if (*ent != 'D' && *ent != 'E' && !(ent[0x5a] & 1) && (*ent != 'G' || p != 0)) {
				candidate->ent = (char*) ent;
				count++;
				candidate++;
			}
			ent = gm_FindNextFilteredEntity();
			g_town_count(town) = count;
		} while (ent != 0);
	}

	dir = g_town_dir(town);
	g_cur_dir = dir;
	i = 0;
	slot = (ScrollSlot*) (town + 0xe0);
	if (g_town_count(town) > 0) {
		do {
			obj = *(char**) slot;
			handle = *(int*) (obj + 0x61);
			if (handle != 0) {
				d3_TransformPoint((char*) handle, (float*) (handle + 0x4c), pos);
				CITY_SAMPLE((float*) tex, pos, &bld_x, &bld_y, &height);
				*(int*) ((char*) slot + 4) = bld_x;
				*(int*) ((char*) slot + 8) = bld_y;
				d2_ProjectMapCoordToScreen((char*) ((char*) slot - 4), base_x, base_y);
			}
			else {
				g_cur_dir = g_town_dir(town);
				g_cur_building = CITY_WINDOW(g_cur_dir);
				if (**((char**) slot) == 'G') {
					bld_x = (int) (((float) *(int*) (tex + 0x20) *
									(float) offs[2 * (unsigned char) (*(char**) slot)[0x34]] * CITY_SCALE * 0.48f) +
								   ((float) *(int*) (tex + 0x20) * CITY_SCALE * 0.5f));
					bld_y = (int) (((float) *(int*) (tex + 0x20) *
									(float) offs[2 * (unsigned char) (*(char**) slot)[0x34] + 1] * CITY_SCALE * 0.48f) +
								   ((float) *(int*) (tex + 0x20) * CITY_SCALE * 0.5f));
				}
				else {
					bld_x = (int) (((float) *(int*) (tex + 0x20) *
									(float) offs[2 * (unsigned char) (*(char**) slot)[0x34]] * CITY_SCALE * 0.435f) +
								   ((float) *(int*) (tex + 0x20) * CITY_SCALE * 0.5f));
					bld_y =
						(int) (((float) *(int*) (tex + 0x20) *
								(float) offs[2 * (unsigned char) (*(char**) slot)[0x34] + 1] * CITY_SCALE * 0.435f) +
							   ((float) *(int*) (tex + 0x20) * CITY_SCALE * 0.5f));
				}
				*(int*) ((char*) slot - 4) =
					d2_AddElementToWindow(bld_x, bld_y, (unsigned char) **((char**) slot) + 0x47f, g_cur_dir);
				CITY_VISIBLE(*(int*) ((char*) slot - 4)) = 1;
				CITY_FLAGS(*(int*) ((char*) slot - 4)) = 0x43;
				CITY_MODE(*(int*) ((char*) slot - 4)) = 0x56;
				bld_x = bld_x + -(CITY_WIDTH(*(int*) ((char*) slot - 4)) / 2);
				bld_y = bld_y - CITY_HEIGHT(*(int*) ((char*) slot - 4)) / 2;
				*(int*) ((char*) slot + 4) = bld_x;
				*(int*) ((char*) slot + 8) = bld_y;
#if defined(REBREW_GOLD)
				bld_x = *(int*) ((char*) slot + 4);
				bld_y = *(int*) ((char*) slot + 8);
#endif
				CITY_POSITION(CITY_X + bld_x, CITY_Y + bld_y, *(int*) ((char*) slot - 4));
				if (**((char**) slot) == 'G') {
					p = (*(int*) ((*(char**) slot) + 0x65) * 0x2f4 + CITY_TOWNS);
					next = (unsigned char*) CITY_TEXT(*(int*) ((char*) slot - 4));
					do {
						copied = *p++;
						*next++ = copied;
					} while (copied != 0);
				}
				else {
					CITY_FORMAT((int) *(char**) slot, (int) CITY_TEXT(*(int*) ((char*) slot - 4)));
				}
				kind = *(unsigned short*) ((*(char**) slot) + 0x27);
				if (kind != 0xffff) {
					ent = (unsigned char*) ((char*) gm_EntitySlotTable + kind * 0x21c);
					kind_type = *(unsigned char*) ((char*) gm_SlotTableKindView + kind * 4);
					if (kind_type == 5 || kind_type == 6 || kind_type == 7) {
						d2_AddElementToWindow(bld_x - 8, bld_y - 8, *(int*) (ent + 0x54), g_cur_dir);
					}
				}
			}
			i++;
			slot++;
		} while (i < g_town_count(town));
	}

	if (g_town_count(town) - 1 > 0) {
		for (i = 1; i < g_town_count(town); i++) {
			slot = (ScrollSlot*) (town + 0xdc) + i;
			candidate = slot;
			for (j = i; j < g_town_count(town); j++) {
				if (slot->y < (candidate + 1)->y) {
					tmp = *slot;
					*slot = *(candidate + 1);
					*(candidate + 1) = tmp;
				}
				candidate++;
			}
		}
	}

	g_cur_dir = g_town_dir(town);
	win = CITY_WINDOW(g_cur_dir);
	i = 0;
	tab = (int*) (town + 0x26dc);
	g_cur_building = win;
	if (g_town_count(town) > 0) {
		slot = (ScrollSlot*) (town + 0xdc);
		do {
			bld_x = slot->fx;
			bld_y = slot->fy;
			if (slot->handle == -1) {
				slot->handle = d2_AddElementToWindow(bld_x, bld_y, (unsigned char) *slot->ent + 0x47f, g_cur_dir);
				CITY_VISIBLE(slot->handle) = 1;
				CITY_FIRST(slot->handle) = -1;
				CITY_SECOND(slot->handle) = -1;
				CITY_FLAGS(slot->handle) = 0x43;
				CITY_MODE(slot->handle) = 0x56;
				if (*slot->ent == 'G') {
					p = (*(int*) (slot->ent + 0x65) * 0x2f4 + CITY_TOWNS);
					next = (unsigned char*) CITY_TEXT(slot->handle);
					do {
						copied = *p++;
						*next++ = copied;
					} while (copied != 0);
				}
				else {
					CITY_FORMAT((int) slot->ent, (int) CITY_TEXT(slot->handle));
				}
				bld_x = bld_x + -(CITY_WIDTH(slot->handle) / 2);
				bld_y = bld_y - CITY_HEIGHT(slot->handle) / 2;
				slot->x = bld_x;
				slot->y = bld_y;
#if defined(REBREW_GOLD)
				bld_x = slot->x;
				bld_y = slot->y;
#endif
				CITY_POSITION(CITY_X + bld_x, CITY_Y + bld_y, slot->handle);
				if (!gm_IsActionAllowedForEntity(
						(unsigned short*) ((char*) CITY_ENTITY(gm_LocalPlayerSlot)),
						(int*) (town + 0xc),
						(unsigned char*) slot->ent
					)) {
					CITY_VISIBLE(slot->handle) = 0;
					CITY_FLAGS(slot->handle) = 0;
				}
			}
			i++;
			slot++;
		} while (i < g_town_count(town));
	}

	i = 0;
	slot = (ScrollSlot*) (town + 0xe0);
	if (g_town_count(town) > 0) {
		do {
			if (*(int*) ((char*) slot - 4) != -1) {
				kind = *(unsigned short*) ((*(char**) slot) + 0x27);
				if (kind != 0xffff) {
					ent = (unsigned char*) ((char*) gm_EntitySlotTable + kind * 0x21c);
					kind_type = *(unsigned char*) ((char*) gm_SlotTableKindView + kind * 4);
					if (kind_type == 5 || kind_type == 6 || kind_type == 7) {
						d2_AddElementToWindow(
							*(int*) ((char*) slot + 4) - 8,
							*(int*) ((char*) slot + 8) - 8,
							*(int*) (ent + 0x54),
							g_cur_dir
						);
					}
				}
			}
			i++;
			slot++;
		} while (i < g_town_count(town));
	}

	if (g_town_flags(town) & 4) {
		mode = CITY_CONTEXT;
		d3_SelectSceneContext(0, 1);
		g_cur_dir = g_town_dir(town);
		g_cur_building = CITY_WINDOW(g_town_dir(town));
		for (i = 0x10; i != 0; i--) {
			*tab++ = -1;
		}
		tab = (int*) (town + 0x26dc);
		p = CITY_AMBUSH;
		next = (unsigned char*) CITY_AMBUSH_END;
		do {
			obj = CITY_FIND(0, 0x100, 0, p);
			if (obj != 0) {
				d3_TransformPoint(obj, (float*) (obj + 0x4c), pos);
				CITY_SAMPLE((float*) tex, pos, &bld_x, &bld_y, &height);
				tmp.x = bld_x;
				tmp.y = bld_y;
				d2_ProjectMapCoordToScreen((char*) &tmp, base_x, base_y);
				bld_x = tmp.fx;
				bld_y = tmp.fy;
				handle = d2_AddElementToWindow(bld_x, bld_y, 0x550, g_cur_dir);
				CITY_VISIBLE(handle) = 1;
				CITY_FLAGS(handle) = 0x43;
				CITY_MODE(handle) = 0x56;
				CITY_OBJECT(handle) = (int) obj;
				*tab = handle;
				tab++;
			}
			p += 0x20;
		} while (p < (char*) next);
		d3_SelectSceneContext(mode, 1);
	}

	if (g_town_flags(town) & 8) {
		g_cur_dir = g_town_dir(town);
		tab = (int*) (town + 0x24dc);
		list = (unsigned char*) CITY_OBJECTS;
		for (i = 0; i < 0x100; i++) {
			obj = (char*) *(int*) ((char*) CITY_OBJECTS + i * 4);
			if (obj != 0) {
				d3_TransformPoint(obj, (float*) (obj + 0x4c), pos);
				CITY_SAMPLE((float*) tex, pos, &bld_x, &bld_y, &height);
				tmp.x = bld_x;
				tmp.y = bld_y;
				d2_ProjectMapCoordToScreen((char*) &tmp, base_x, base_y);
				bld_x = tmp.fx;
				bld_y = tmp.fy;
				*tab = d2_AddElementToWindow(bld_x, bld_y, 0x54f, g_cur_dir);
				CITY_VISIBLE(*tab) = 1;
				CITY_FLAGS(*tab) = 0x43;
			}
			tab++;
		}
	}

	obj = CITY_VISITED;
	dir = (int) CITY_CAMERA;
	if (obj == 0) {
		obj = CITY_INTERIOR;
		if (obj == 0) {
			if (dir == 0) {
				return;
			}
			handle = dir;
		}
		else {
			handle = *(int*) ((int) obj + 0x61);
			if (handle == 0) {
				handle = dir;
			}
		}
	}
	else {
		handle = *(int*) ((int) obj + 0x61);
		if (handle == 0) {
			handle = dir;
		}
	}

	d3_TransformPoint((char*) handle, (float*) (handle + 0x4c), pos);
	CITY_SAMPLE((float*) tex, pos, &bld_x, &bld_y, &height);
	tmp.x = bld_x;
	tmp.y = bld_y;
	d2_ProjectMapCoordToScreen((char*) &tmp, base_x, base_y);
	g_cur_dir = g_town_dir(town);
	g_cur_building = CITY_WINDOW(g_town_dir(town));
	bld_x = (int) tmp.fx - *(int*) (win + 0xc) / 2;
	bld_x = bld_x < 0 ? 0 : bld_x;
	bld_y = (int) tmp.fy - *(int*) (win + 0x10) / 2;
	if (CITY_MAP_WIDTH - 0x200 < bld_x) {
		bld_x = CITY_MAP_WIDTH - 0x200;
	}
	bld_y = bld_y < 0 ? 0 : bld_y;
	if (CITY_MAP_HEIGHT - 0x168 < bld_y) {
		bld_y = CITY_MAP_HEIGHT - 0x168;
	}
	*(int*) (win + 0x268) = bld_x;
	*(int*) (win + 0x258) = bld_y;
	d2_UpdateWindowScroll(*(int*) g_cur_building);
}
