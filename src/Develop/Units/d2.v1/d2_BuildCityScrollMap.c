#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/client_table_names.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d2_CityScrollMapObjects;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float d2_CityMapScale;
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
typedef struct CityScrollMap {
	char unk_000[0xdc];
	ScrollSlot slots[256]; /* 0xdc */
} CityScrollMap;
#define CITY_SLOTS (((CityScrollMap*) town)->slots)
#define CITY_SLOT_KIND(i) (*(unsigned short*) (CITY_SLOTS[i].ent + 0x27))
#define g_entity_type(t) ((unsigned char*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(t)]))
#include "Develop/Units/d2.v1/d2_gui.h"

#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/gold_window.h"
char d3sm_3D2SuperMap(float*, float*, int*, int*, float*);
void d2_PositionControl(short, short, int);
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
#define CITY_GRID tp_ch_PathGrid
#define CITY_BASE_X (int) (gm_TownTable + 0x2ec)
#define CITY_BASE_Y (int) (gm_TownTable + 0x2f0)
#define CITY_SCALE d2_CityMapScale
#define CITY_TOWNS gm_TownTable
#define CITY_ENTITY(i) ((ENTITY_RECORD*) (gm_EntitySlotTable + (i) * 0x21c))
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
#define CITY_OBJECTS d2_CityScrollMapObjects
#define CITY_VISITED d2_VisitedBuilding
#define CITY_INTERIOR d2_InteriorBuilding
#define CITY_CAMERA d3_ActiveCamera
#define CITY_MAP_WIDTH d2_CityMapWidth
#define CITY_MAP_HEIGHT d2_CityMapHeight
#define CITY_SAMPLE d3sm_3D2SuperMap
#define CITY_POSITION d2_PositionControl
#define CITY_FORMAT d2_FormatCityScrollEntryText
#define CITY_FIND d3_FindSceneObject
#define CITY_DIR_WIDTH(i) d2_Windows[i].width
#define CITY_DIR_HEIGHT(i) d2_Windows[i].height
#define CITY_SET_SCROLL_X(w) (*(int*) ((w) + 0x258))
#define CITY_SET_SCROLL_Y(w) (*(int*) ((w) + 0x248))
#else
#define CITY_DIR_WIDTH(i) (*(int*) (CITY_WINDOW(i) + 0xc))
#define CITY_DIR_HEIGHT(i) (*(int*) (CITY_WINDOW(i) + 0x10))
#define CITY_SET_SCROLL_X(w) (*(int*) ((w) + 0x268))
#define CITY_SET_SCROLL_Y(w) (*(int*) ((w) + 0x258))
#define CITY_GRID tp_ch_PathGrid
#if defined(REBREW_GOLDDETL)
#define CITY_BASE_X ((int) gm_TownTable + 0x2ec)
#define CITY_BASE_Y ((int) gm_TownTable + 0x2f0)
#else
#define CITY_BASE_X ((int) &gm_TownTable + 0x2ec)
#define CITY_BASE_Y ((int) &gm_TownTable + 0x2f0)
#endif
#define CITY_SCALE d2_CityMapScale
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

	idx = gm_ActiveTownIndex * 0x2f4;
	base_x = *(int*) (idx + CITY_BASE_X);
	base_y = *(int*) (idx + CITY_BASE_Y);

	for (i = 0; i < 0x100; i++) {
		CITY_SLOTS[i].handle = -1;
		CITY_SLOTS[i].ent = 0;
	}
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
	if (ent != 0) {
		do {
			if (count >= 0x100) {
				break;
			}
			if (*ent != 'D' && *ent != 'E' && !(ent[0x5a] & 1) && (*ent != 'G' || p != 0)) {
				CITY_SLOTS[count].ent = (char*) ent;
				count++;
			}
			ent = gm_FindNextFilteredEntity();
			g_town_count(town) = count;
		} while (ent != 0);
	}

	dir = g_town_dir(town);
	g_cur_dir = dir;
	for (i = 0; i < g_town_count(town); i++) {
		if (*(char**) (CITY_SLOTS[i].ent + 0x61) != 0) {
			p = CITY_SLOTS[i].ent;
			d3_TransformPoint(*(char**) (p + 0x61), (float*) (*(char**) (p + 0x61) + 0x4c), pos);
			CITY_SAMPLE((float*) tex, pos, &bld_x, &bld_y, &height);
			slot = &CITY_SLOTS[i];
			slot->x = bld_x;
			slot->y = bld_y;
			d2_ProjectMapCoordToScreen((char*) slot, base_x, base_y);
			continue;
		}
		{
			g_cur_dir = g_town_dir(town);
			g_cur_building = CITY_WINDOW(g_cur_dir);
			if (*CITY_SLOTS[i].ent == 'G') {
				bld_x = (int) (((float) *(int*) (tex + 0x20) *
								(float) offs[2 * (unsigned char) CITY_SLOTS[i].ent[0x34]] * CITY_SCALE * 0.48f) +
							   ((float) *(int*) (tex + 0x20) * CITY_SCALE * 0.5f));
				bld_y = (int) (((float) *(int*) (tex + 0x20) *
								(float) offs[2 * (unsigned char) CITY_SLOTS[i].ent[0x34] + 1] * CITY_SCALE * 0.48f) +
							   ((float) *(int*) (tex + 0x20) * CITY_SCALE * 0.5f));
			}
			else {
				bld_x = (int) (((float) *(int*) (tex + 0x20) *
								(float) offs[2 * (unsigned char) CITY_SLOTS[i].ent[0x34]] * CITY_SCALE * 0.435f) +
							   ((float) *(int*) (tex + 0x20) * CITY_SCALE * 0.5f));
				bld_y = (int) (((float) *(int*) (tex + 0x20) *
								(float) offs[2 * (unsigned char) CITY_SLOTS[i].ent[0x34] + 1] * CITY_SCALE * 0.435f) +
							   ((float) *(int*) (tex + 0x20) * CITY_SCALE * 0.5f));
			}
			CITY_SLOTS[i].handle =
				d2_AddElementToWindow(bld_x, bld_y, (unsigned char) *CITY_SLOTS[i].ent + 0x47f, g_cur_dir);
			CITY_VISIBLE(CITY_SLOTS[i].handle) = 1;
			CITY_FLAGS(CITY_SLOTS[i].handle) = 0x43;
			CITY_MODE(CITY_SLOTS[i].handle) = 0x56;
			bld_x = bld_x + -(CITY_WIDTH(CITY_SLOTS[i].handle) / 2);
			bld_y = bld_y + -(CITY_HEIGHT(CITY_SLOTS[i].handle) / 2);
			CITY_SLOTS[i].x = bld_x;
			CITY_SLOTS[i].y = bld_y;
			bld_x = CITY_SLOTS[i].x;
			bld_y = CITY_SLOTS[i].y;
			CITY_POSITION(CITY_X + bld_x, CITY_Y + bld_y, CITY_SLOTS[i].handle);
			if (*CITY_SLOTS[i].ent == 'G') {
				p = (*(int*) (CITY_SLOTS[i].ent + 0x65) * 0x2f4 + CITY_TOWNS);
				next = (unsigned char*) CITY_TEXT(CITY_SLOTS[i].handle);
				do {
					copied = *p++;
					*next++ = copied;
				} while (copied != 0);
			}
			else {
				CITY_FORMAT((int) CITY_SLOTS[i].ent, (int) CITY_TEXT(CITY_SLOTS[i].handle));
			}
			kind = CITY_SLOT_KIND(i);
			if (CITY_SLOT_KIND(i) != 0xffff) {
				ent = (unsigned char*) (gm_EntitySlotTable + CITY_SLOT_KIND(i) * 0x21c);
				if (ent[2] == 5 || ent[2] == 6 || ent[2] == 7) {
					d2_AddElementToWindow(bld_x - 8, bld_y - 8, *(int*) (ent + 0x54), g_cur_dir);
				}
			}
		}
	}

	for (i = 0; i < g_town_count(town) - 1; i++) {
		for (j = i + 1; j < g_town_count(town); j++) {
			if (((ScrollSlot*) (town + 0xdc))[j].y < ((ScrollSlot*) (town + 0xdc))[i].y) {
				tmp = ((ScrollSlot*) (town + 0xdc))[i];
				((ScrollSlot*) (town + 0xdc))[i] = ((ScrollSlot*) (town + 0xdc))[j];
				((ScrollSlot*) (town + 0xdc))[j] = tmp;
			}
		}
	}

	g_cur_dir = g_town_dir(town);
	win = CITY_WINDOW(g_cur_dir);
	g_cur_building = win;
	for (i = 0; i < g_town_count(town); i++) {
		bld_x = CITY_SLOTS[i].fx;
		bld_y = CITY_SLOTS[i].fy;
		if (CITY_SLOTS[i].handle == -1) {
			CITY_SLOTS[i].handle =
				d2_AddElementToWindow(bld_x, bld_y, (unsigned char) *CITY_SLOTS[i].ent + 0x47f, g_cur_dir);
			CITY_VISIBLE(CITY_SLOTS[i].handle) = 1;
			CITY_FIRST(CITY_SLOTS[i].handle) = -1;
			CITY_SECOND(CITY_SLOTS[i].handle) = -1;
			CITY_FLAGS(CITY_SLOTS[i].handle) = 0x43;
			CITY_MODE(CITY_SLOTS[i].handle) = 0x56;
			if (*CITY_SLOTS[i].ent == 'G') {
				p = (*(int*) (CITY_SLOTS[i].ent + 0x65) * 0x2f4 + CITY_TOWNS);
				next = (unsigned char*) CITY_TEXT(CITY_SLOTS[i].handle);
				do {
					copied = *p++;
					*next++ = copied;
				} while (copied != 0);
			}
			else {
				CITY_FORMAT((int) CITY_SLOTS[i].ent, (int) CITY_TEXT(CITY_SLOTS[i].handle));
			}
			bld_x = bld_x + -(CITY_WIDTH(CITY_SLOTS[i].handle) / 2);
			bld_y = bld_y + -(CITY_HEIGHT(CITY_SLOTS[i].handle) / 2);
			CITY_SLOTS[i].x = bld_x;
			CITY_SLOTS[i].y = bld_y;
			bld_x = CITY_SLOTS[i].x;
			bld_y = CITY_SLOTS[i].y;
			CITY_POSITION(CITY_X + bld_x, CITY_Y + bld_y, CITY_SLOTS[i].handle);
			if (!gm_IsActionAllowedForEntity(
					(unsigned short*) ((char*) CITY_ENTITY(gm_LocalPlayerSlot)),
					(int*) (town + 0xc),
					(unsigned char*) CITY_SLOTS[i].ent
				)) {
				CITY_VISIBLE(CITY_SLOTS[i].handle) = 0;
				CITY_FLAGS(CITY_SLOTS[i].handle) = 0;
			}
		}
	}

	for (i = 0; i < g_town_count(town); i++) {
		if (CITY_SLOTS[i].handle != -1) {
			kind = *(unsigned short*) (CITY_SLOTS[i].ent + 0x27);
			if (kind != 0xffff) {
				ent = (unsigned char*) ((char*) gm_EntitySlotTable + kind * 0x21c);
				if (ent[2] == 5 || ent[2] == 6 || ent[2] == 7) {
					d2_AddElementToWindow(CITY_SLOTS[i].x - 8, CITY_SLOTS[i].y - 8, *(int*) (ent + 0x54), g_cur_dir);
				}
			}
		}
	}

	if (g_town_flags(town) & 4) {
		mode = CITY_CONTEXT;
		d3_SelectSceneContext(0, 1);
		g_cur_dir = g_town_dir(town);
		g_cur_building = CITY_WINDOW(g_cur_dir);
		for (i = 0; i < 0x10; i++) {
			((int*) (town + 0x26dc))[i] = -1;
		}
		tab = (int*) (town + 0x26dc);
		for (i = 0; i < 8; i++) {
			obj = CITY_FIND(0, 0x100, 0, g_AmbushLocationNames[i]);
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
		}
		d3_SelectSceneContext(mode, 1);
	}

	if (g_town_flags(town) & 8) {
		g_cur_dir = g_town_dir(town);
		tab = (int*) (town + 0x24dc);
#if defined(REBREW_GOLD)
		for (i = 0; i < 0x100; i++) {
			obj = ((char**) CITY_OBJECTS)[i];
#else
		for (count = 0; count < 0x400; count += 4) {
			obj = *(char**) (CITY_OBJECTS + count);
#endif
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
		obj = (char*) CITY_INTERIOR;
	}
	if (obj == 0 && dir == 0) {
		return;
	}
	if (obj != 0 && *(int*) (obj + 0x61) != 0) {
		handle = *(int*) (obj + 0x61);
		d3_TransformPoint((char*) handle, (float*) (handle + 0x4c), pos);
	}
	else {
		d3_TransformPoint((char*) dir, (float*) (dir + 0x4c), pos);
	}

	CITY_SAMPLE((float*) tex, pos, &bld_x, &bld_y, &height);
	tmp.x = bld_x;
	tmp.y = bld_y;
	d2_ProjectMapCoordToScreen((char*) &tmp, base_x, base_y);
	g_cur_dir = g_town_dir(town);
	bld_x = (int) tmp.fx - CITY_DIR_WIDTH(g_cur_dir) / 2;
	bld_y = (int) tmp.fy - CITY_DIR_HEIGHT(g_cur_dir) / 2;
	bld_x = bld_x < 0 ? 0 : bld_x;
	if (CITY_MAP_WIDTH - 0x200 < bld_x) {
		bld_x = CITY_MAP_WIDTH - 0x200;
	}
	bld_y = bld_y < 0 ? 0 : bld_y;
	if (CITY_MAP_HEIGHT - 0x168 < bld_y) {
		bld_y = CITY_MAP_HEIGHT - 0x168;
	}
	CITY_SET_SCROLL_X(win) = bld_x;
	CITY_SET_SCROLL_Y(win) = bld_y;
	d2_UpdateWindowScroll(*(int*) win);
}
