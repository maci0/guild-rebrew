/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/client_table_names.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#endif
#include "Develop/Units/d2.v1/d2_surface.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/client_types.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
/* clang-format on */

#define g_town_flags(t) (((unsigned char*) (t))[4])
#define g_town_dir(t) (*(int*) ((t) + 8))
#define g_town_count(t) (*(int*) ((t) + 0x27a4))
#define CITY_SLOTS (((CityScrollMap*) town)->slots)
#define CITY_SLOT_KIND(i) (*(unsigned short*) (CITY_SLOTS[i].ent + 0x27))
#define g_entity_type(t) ((unsigned char*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(t)]))
#define CITY_GRID tp_ch_PathGrid

#if defined(REBREW_GOLD)
#define CITY_BASE_X (int) (gm_TownTable + 0x2ec)
#define CITY_BASE_Y (int) (gm_TownTable + 0x2f0)
#endif
#define CITY_SCALE d2_CityMapScale
#define CITY_TOWNS gm_TownTable

#if defined(REBREW_GOLD)
#define CITY_ENTITY(i) ((ENTITY_RECORD*) (gm_EntitySlotTable + (i) * 0x21c))
#define CITY_KIND(i) (((ENTITY_SLOT*) CITY_ENTITY(i))->grade.u8)
#endif
#define CITY_WINDOW(i) ((char*) &d2_Windows[i])
#define g_cur_dir d2_CurrentWindowId
#define g_cur_building d2_CurrentWindow

#if defined(REBREW_GOLD)
#define CITY_CONTROL(i) (((D2_CONTROL_GOLD*) d2_Controls)[i])
#define CITY_VISIBLE(i) CITY_CONTROL(i).value_04c
#define CITY_FLAGS(i) CITY_CONTROL(i).flags_1c0
#define CITY_MODE(i) (*(int*) &CITY_CONTROL(i).payload[0x140])
#define CITY_FIRST(i) CITY_CONTROL(i).value_1cc
#define CITY_SECOND(i) CITY_CONTROL(i).value_1d0
#endif
#define CITY_WIDTH(i) CITY_CONTROL(i).width
#define CITY_HEIGHT(i) CITY_CONTROL(i).height

#if defined(REBREW_GOLD)
#define CITY_TEXT(i) ((char*) &CITY_CONTROL(i).payload[0x40])
#define CITY_OBJECT(i) (*(int*) CITY_CONTROL(i).unknown_2e8)
#define CITY_X (((GOLD_GUI_WINDOW*) g_cur_building)->x)
#define CITY_Y (((GOLD_GUI_WINDOW*) g_cur_building)->y)
#define CITY_WIN_WIDTH (((GOLD_GUI_WINDOW*) g_cur_building)->width)
#define CITY_WIN_HEIGHT (((GOLD_GUI_WINDOW*) g_cur_building)->height)
#define CITY_SCROLL_X (*(int*) &((GOLD_GUI_WINDOW*) g_cur_building)->scroll_state[0x0c])
#define CITY_SCROLL_Y (((GOLD_GUI_WINDOW*) g_cur_building)->scroll)
#endif
#define CITY_CONTEXT d3_CurrentContextIndex

#if defined(REBREW_GOLD)
#define CITY_AMBUSH "sp_AUFLAUERLEGEN_NORDEN"
#define CITY_AMBUSH_END "HE_NULL"
#endif
#define CITY_OBJECTS d2_CityScrollMapObjects
#define CITY_VISITED d2_VisitedBuilding
#define CITY_INTERIOR d2_InteriorBuilding
#define CITY_CAMERA d3_ActiveCamera
#define CITY_MAP_WIDTH d2_CityMapWidth
#define CITY_MAP_HEIGHT d2_CityMapHeight
#define CITY_SAMPLE d3sm_3D2SuperMap
#define CITY_POSITION d2_PositionControl

#if defined(REBREW_GOLD)
#define CITY_FORMAT d2_FormatCityScrollEntryText
#endif
#define CITY_FIND d3_FindSceneObject

#if defined(REBREW_GOLD)
#define CITY_DIR_WIDTH(i) d2_Windows[i].width
#define CITY_DIR_HEIGHT(i) d2_Windows[i].height
#define CITY_SET_SCROLL_X(w) (*(int*) ((w) + 0x258))
#define CITY_SET_SCROLL_Y(w) (*(int*) ((w) + 0x248))
#endif

#if !defined(REBREW_GOLD)
#define CITY_DIR_WIDTH(i) (*(int*) (CITY_WINDOW(i) + 0xc))
#define CITY_DIR_HEIGHT(i) (*(int*) (CITY_WINDOW(i) + 0x10))
#define CITY_SET_SCROLL_X(w) (*(int*) ((w) + 0x268))
#define CITY_SET_SCROLL_Y(w) (*(int*) ((w) + 0x258))
#endif

#if defined(REBREW_GOLDDETL)
#define CITY_BASE_X ((int) gm_TownTable + 0x2ec)
#define CITY_BASE_Y ((int) gm_TownTable + 0x2f0)
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define CITY_BASE_X ((int) &gm_TownTable + 0x2ec)
#define CITY_BASE_Y ((int) &gm_TownTable + 0x2f0)
#endif

#if !defined(REBREW_GOLD)
#define CITY_ENTITY(i) (&((ENTITY_RECORD*) gm_EntitySlotTable)[i])
#define CITY_KIND(i) gm_SlotTableKindView[i].kind
#define CITY_CONTROL(i) (((D2_CONTROL_TL*) d2_Controls)[i])
#define CITY_VISIBLE(i) CITY_CONTROL(i).value_05c
#define CITY_FLAGS(i) CITY_CONTROL(i).flags_1d0
#define CITY_MODE(i) CITY_CONTROL(i).value_1cc
#define CITY_FIRST(i) CITY_CONTROL(i).value_1dc
#define CITY_SECOND(i) CITY_CONTROL(i).value_1e0
#define CITY_TEXT(i) ((char*) &CITY_CONTROL(i) + 0xcc)
#define CITY_OBJECT(i) (*(int*) &CITY_CONTROL(i).associated_object)
#define CITY_X (*(int*) (g_cur_building + 4))
#define CITY_Y (*(int*) (g_cur_building + 8))
#define CITY_WIN_WIDTH (*(int*) (g_cur_building + 0xc))
#define CITY_WIN_HEIGHT (*(int*) (g_cur_building + 0x10))
#define CITY_SCROLL_X (*(int*) (g_cur_building + 0x268))
#define CITY_SCROLL_Y (*(int*) (g_cur_building + 0x258))
#define CITY_AMBUSH g_AmbushLocationNames[0]
#define CITY_AMBUSH_END ((char*) (g_AmbushLocationNames + 8))
#define CITY_FORMAT d2_FormatPriceText
#endif
#define LANDKARTE_FORM "Misc\\Landkarte2"
#define LANDKARTE_WINDOW d2_CurrentWindowId

#if defined(REBREW_GOLD)
#define LANDKARTE_CONTEXT (*(int*) &d2_WhiteSurface)
#define LANDKARTE_MAP_CONTEXT (d2_CityMapPreviewSurface)
#define LANDKARTE_WINDOW_MODE (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->map_preview_enabled)
#endif

#if !defined(REBREW_GOLD)
#define LANDKARTE_WINDOW_MODE (*(int*) (d2_CurrentWindow + 0x3c8))
#endif

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#define ADDR_86834C ((int) gm_TownTable + 0x2ec)
#define ADDR_868350 ((int) gm_TownTable + 0x2f0)
#endif
#define ADDR_1015F40 ((int) d2_Windows)
#define ADDR_7F4CA2 ((int) gm_EntitySlotTable + 0x2)
#define ADDR_7F4CF4 ((int) gm_EntitySlotTable + 0x54)
#define ADDR_1038140 ((int) d2_Forms)

#if defined(REBREW_GOLD)
#define MAP_WINDOW_STRIDE 0x3c4
#define MAP_FORM_STRIDE 684
#define MAP_RELATED_OFFSET 0x200
#define MAP_SCROLL d2_ScrollMinimapViewport
#define MAP_PERSON ShowPersonTooltip
#endif
#define MAP_CREATE d2_CreateElement
#define MAP_MOVE d2_PositionControl
#define MAP_DESTROY d2_DestroyElement

#if defined(REBREW_GOLD)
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
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define ADDR_86834C ((int) &gm_TownTable + 0x2ec)
#define ADDR_868350 ((int) &gm_TownTable + 0x2f0)
#endif

#if !defined(REBREW_GOLD)
#define MAP_WINDOW_STRIDE 0x3cc
#define MAP_FORM_STRIDE 700
#define MAP_RELATED_OFFSET 0x204
#define MAP_SCROLL d2_ScrollMapViewport
#define MAP_PERSON d2_RunPersonDialog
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

typedef struct ScrollSlot {
	int handle; /* 0x00 */
	char* ent;  /* 0x04 */
	int x;      /* 0x08 */
	int y;      /* 0x0c */
	float fx;   /* 0x10 */
	float fy;   /* 0x14 */
} ScrollSlot;

typedef struct CityScrollMap {
	char unk_000[0xdc];
	ScrollSlot slots[256]; /* 0xdc */
} CityScrollMap;

typedef struct {
	int dlg;
	int flags;
	int win;
	char pad0c[0x4c];
	int msg;
	char text[4];
#if defined(REBREW_GOLD)
	char map_state[0x2748];
	int saved_context;
#endif
} MsgBox;

#if !defined(REBREW_GOLD)
void io_FormatTextBuffer(int, int, int);
#endif
extern char tp_ch_PathGrid[];
int d2_AddElementToWindow(int, int, int, int);
extern char* d2_CityScrollMapObjects;
extern char* d2_CurrentWindow;
unsigned char* gm_StartFilteredEntitySearch(int, ...);
unsigned char* gm_FindNextFilteredEntity(void);
void d3_TransformPoint(char*, float*, float*);

#if !defined(REBREW_GOLD)
void d2_PositionControl(int, int, int);
#endif
void d3_SelectSceneContext(int, int);

#if defined(REBREW_GOLD)
void d2_PositionControl(short, short, int);
#endif
extern int d2_CityMapPreviewSurface;
int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
void d2_SetForm(int, int);
int d2_CreateChildWindow(int, int, int, int, int, int);
int io_AppendText(char*, ...);

#if defined(REBREW_GOLD)
extern int io_MiddleButtonHeld;
extern short io_CursorXGold;
extern short io_CursorYGold;
extern short io_PolledCursorX;
extern short g_14683c2;
extern int d2_GoldWindowDragActive;
extern int d2_GoldDragStartCursorX;
extern int d2_GoldDragStartCursorY;
extern int d2_GoldDragStartWindowX;
extern int d2_GoldDragStartWindowY;
extern int d2_GoldDragSavedMouseRightBound;
extern int d2_GoldDragSavedMouseBottomBound;
extern int d2_GoldDragSavedMouseLeftBound;
extern int d2_GoldDragSavedMouseTopBound;
extern int g_6f4ee4;
extern int g_6f4ee8;
extern short g_f8a674;
extern short g_f8a676;
#endif
void io_SetMouseCursorPos(int x, int y);

#if !defined(REBREW_GOLD)
extern int io_MiddleButtonHeld;
extern short io_ActiveCursorX;
extern short io_ActiveCursorY;
extern short io_PolledCursorY;
extern int d2_WindowDragActive;
extern int d2_WindowDragStartMouseX;
extern int d2_WindowDragStartMouseY;
extern int d2_WindowDragStartWindowX;
extern int d2_WindowDragStartWindowY;
extern int d2_WindowDragSavedRightBound;
extern int d2_WindowDragSavedBottomBound;
extern int d2_WindowDragSavedLeftBound;
extern int d2_WindowDragSavedTopBound;
extern int io_MouseLeftBound;
extern int io_MouseTopBound;
extern int g_778d20;
extern int g_778d24;
extern int g_100f1e8;
extern int g_100f1ec;
#endif
extern int d2_CityMapScrollX;
extern int d2_CityMapScrollY;
extern int d2_HoverLatchedFlag;
extern D2_FORM_RECORD d2_Forms[];
extern char d3_Universes[];
extern int d2_SceneTooltipFormId;
int d2_UpdateWindowDrag(char*);
void d2_RunPersonDialog(char*);

#if defined(REBREW_GOLD)
void ShowPersonTooltip(char*);
int d2_CreateElement(short x, short y, int type);
#endif

int d2_CityScrollMapDragEnabled = 1;
/* Screen units per map unit; the wide maps use 7.5. */
float d2_CityMapScale = 5.33f;
const __int64 gm_TargetPersonTypeMask = 0x1a7fdfbb6i64;
const int gm_ResidenceBuildingMaskLo = 0xe07d43b0;
const int gm_ResidenceBuildingMaskHi = 1;
const unsigned int gm_ActionClassMaskLo = 0xf82806f;
const unsigned int gm_ActionClassMaskHi = 2;

#if defined(REBREW_GOLD)
int d2_GoldDragSavedMouseBottomBound = 0;
int d2_GoldDragSavedMouseTopBound = 0;
#endif

#if !defined(REBREW_GOLD)
int d2_WindowDragSavedBottomBound = 0;
int d2_WindowDragSavedTopBound = 0;
#endif
int d2_CityMapScrollY = 0;

#if defined(REBREW_GOLD)
int d2_GoldDragSavedMouseRightBound = 0;
int d2_GoldDragSavedMouseLeftBound = 0;
#endif

#if !defined(REBREW_GOLD)
int d2_WindowDragSavedRightBound = 0;
int d2_WindowDragSavedLeftBound = 0;
#endif
int d2_CityMapScrollX = 0;

#if defined(REBREW_GOLD)
int d2_GoldDragStartWindowX = 0;
int d2_GoldDragStartWindowY = 0;
#endif

#if !defined(REBREW_GOLD)
int d2_WindowDragStartWindowX = 0;
int d2_WindowDragStartWindowY = 0;
#endif
int d2_CityMapPreviewSurface = 0;
char* d2_CityScrollMapObjects = 0;

#if defined(REBREW_GOLD)
int d2_GoldDragStartCursorX = 0;
int d2_GoldDragStartCursorY = 0;
int d2_GoldWindowDragActive = 0;
#endif

#if !defined(REBREW_GOLD)
int d2_WindowDragStartMouseX = 0;
int d2_WindowDragStartMouseY = 0;
int d2_WindowDragActive = 0;
#endif
int d2_CityMapHeight;
int d2_CityMapWidth;

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x00594ad0 */
void d2_FormatPriceText(int price, int output)
{
	io_FormatTextBuffer(output, (int) "%1G", price);
}

#endif
/* ADDRESS: GOLDTL 0x005b00f0 */
/* ADDRESS: GOLD 0x005a6cc0 */
/* ADDRESS: GOLDDETL 0x00594af0 */
/* ADDRESS: GOLDDE 0x005a6b70 */
void d2_ProjectMapCoordToScreen(char* obj, int offsetX, int offsetY)
{
	double mapCenter;
	float a;
	float b;
	float v;
	float w;

	mapCenter = (double) *(int*) (*(char**) tp_ch_PathGrid + 0x20) * 0.5;
	a = ((*(int*) (obj + 8) - mapCenter) * d2_CityMapScale);
	b = (float) (*(int*) (obj + 0xc) - mapCenter) * d2_CityMapScale;
	v = fabs(a) / ((float) d2_CityMapWidth * 0.5f);
	w = (float) fabs(b) / ((float) d2_CityMapHeight * 0.5f);
	if (a < 0.0f) {
		v = a - v * 51.0f;
	}
	else {
		v = v * 51.0f + a;
	}
	if (b < 0.0f) {
		w = b - w * 51.0f;
	}
	else {
		w = w * 51.0f + b;
	}
	*(float*) (obj + 0x10) = (float) offsetX + (float) d2_CityMapWidth * 0.5f + v;
	*(float*) (obj + 0x14) = (float) d2_CityMapHeight * 0.5f + (float) offsetY + w;
}

/* ADDRESS: GOLDDETL 0x00594bc0 */
/* ADDRESS: GOLDDE 0x005a6c40 */
void d2_AddWindowFrame(int layer, int id)
{
	d2_ReorderControlStack(d2_AddElementToWindow(0, 0, id, layer));
	d2_ReorderControlStack(d2_AddElementToWindow(0, 0x1a2, id + 1, layer));
	d2_ReorderControlStack(d2_AddElementToWindow(0, 0x78, id + 2, layer));
	d2_ReorderControlStack(d2_AddElementToWindow(0x243, 0x78, id + 3, layer));
}

#if !defined(REBREW_GOLD)
#define d3sm_3D2SuperMap ((int (*)(float*, float*, int*, int*, float*)) d3sm_3D2SuperMap)
#endif
#if defined(REBREW_GOLD)
#define d2_AddElementToWindow ((int (*)(short, short, int, int)) d2_AddElementToWindow)
#endif
#define tp_ch_PathGrid (*(char**) tp_ch_PathGrid)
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
#undef tp_ch_PathGrid
#if defined(REBREW_GOLD)
#undef d2_AddElementToWindow
#endif
#if !defined(REBREW_GOLD)
#undef d3sm_3D2SuperMap
#endif

/* ADDRESS: GOLDDETL 0x005957d0 */
/* ADDRESS: GOLD 0x005a79f0 */
/* ADDRESS: GOLDDE 0x005a78a0 */
int d2_InitLandkarteDialog(MsgBox* m)
{
#if defined(REBREW_GOLD)
	m->saved_context = LANDKARTE_CONTEXT;
	LANDKARTE_CONTEXT = LANDKARTE_MAP_CONTEXT;
#endif
	m->dlg = d2_LoadForm(0, 0, LANDKARTE_FORM);
	d2_CenterForm(m->dlg, 3);
	d2_SetForm(m->dlg, 0);
	m->win = d2_CreateChildWindow(0x4a, 0x4c, 0x206, 0x164, 0, LANDKARTE_WINDOW);
	LANDKARTE_WINDOW = m->win;
#if defined(REBREW_GOLD)
	LANDKARTE_WINDOW_MODE = 1;
#else
	LANDKARTE_WINDOW_MODE = d2_CityMapPreviewSurface;
#endif
	d2_SetForm(m->dlg, 0);
	if (m->msg == 0) {
		if (m->flags & 4) {
			d2_AddWindowFrame(LANDKARTE_WINDOW, 0x727);
		}
		else if (m->flags & 2) {
			d2_AddWindowFrame(LANDKARTE_WINDOW, 0x72b);
		}
		else if ((m->flags & 1) && m->text != 0) {
			d2_AddWindowFrame(LANDKARTE_WINDOW, 0x723);
		}
		else if ((m->flags & 8) && m->text != 0) {
			d2_AddWindowFrame(LANDKARTE_WINDOW, 0x723);
		}
		else {
			d2_AddWindowFrame(LANDKARTE_WINDOW, 0x71f);
		}
	}
	else {
		d2_AddWindowFrame(LANDKARTE_WINDOW, m->msg);
	}
	if (m->text != 0) {
		d2_SetForm(m->dlg, 1);
		d2_BringWindowToFront(LANDKARTE_WINDOW);
		io_AppendText(m->text);
	}
	if (m->flags & 0x10) {
		d2_SetForm(m->dlg, 2);
		d2_BringWindowToFront(LANDKARTE_WINDOW);
	}
	return m->dlg;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x005a7b30 */
/* ADDRESS: GOLDDE 0x005a79e0 */
int d2_UpdateWindowDrag(char* w)
{
	int dx;
	int dy;
	int r;

	r = 0;
	if (io_MiddleButtonHeld != 0 && d2_GoldWindowDragActive == 0) {
		CursorOsBypass = 0;
		d2_GoldWindowDragActive = 1;
		d2_GoldDragStartCursorX = (int) io_CursorXGold;
		d2_GoldDragStartCursorY = (int) io_CursorYGold;
		d2_GoldDragStartWindowX = *(int*) (w + 0x258);
		d2_GoldDragStartWindowY = *(int*) (w + 0x248);
		d2_GoldDragSavedMouseRightBound = io_MouseRightBound;
		d2_GoldDragSavedMouseBottomBound = io_MouseBottomBound;
		d2_GoldDragSavedMouseLeftBound = io_MouseLeftBound;
		d2_GoldDragSavedMouseTopBound = io_MouseTopBound;
		io_MouseLeftBound = d2_GoldDragStartCursorX - d2_GoldDragStartWindowX;
		io_MouseRightBound = g_6f4ee8 - d2_GoldDragStartWindowX - 0x200 + d2_GoldDragStartCursorX;
		io_MouseTopBound = d2_GoldDragStartCursorY - d2_GoldDragStartWindowY;
		io_MouseBottomBound = g_6f4ee4 - d2_GoldDragStartWindowY - 0x168 + d2_GoldDragStartCursorY;
	}
	else if (io_MiddleButtonHeld == 0) {
		if (d2_GoldWindowDragActive != 0) {
			io_MouseRightBound = d2_GoldDragSavedMouseRightBound;
			io_MouseBottomBound = d2_GoldDragSavedMouseBottomBound;
			io_MouseLeftBound = d2_GoldDragSavedMouseLeftBound;
			d2_GoldDragStartCursorX = 0;
			d2_GoldDragStartCursorY = 0;
			io_MouseTopBound = d2_GoldDragSavedMouseTopBound;
			CursorOsBypass = 1;
			io_SetMouseCursorPos(g_f8a674, g_f8a676);
			d2_GoldWindowDragActive = 0;
			return 0;
		}
		goto done;
	}
	dx = (int) (float) (io_PolledCursorX - d2_GoldDragStartCursorX);
	dy = (int) (float) (g_14683c2 - d2_GoldDragStartCursorY);
	if (*(int*) (w + 0x258) != d2_GoldDragStartWindowX + dx || *(int*) (w + 0x248) != d2_GoldDragStartWindowY + dy) {
		r = 1;
	}
	*(int*) (w + 0x258) = d2_GoldDragStartWindowX + dx;
	*(int*) (w + 0x248) = d2_GoldDragStartWindowY + dy;
done:
	return r;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005b0f00 */
/* ADDRESS: GOLDDETL 0x00595900 */
int d2_UpdateWindowDrag(char* w)
{
	int dx;
	int dy;
	int r;

	r = 0;
	if (io_MiddleButtonHeld != 0 && d2_WindowDragActive == 0) {
		CursorOsBypass = 0;
		d2_WindowDragActive = 1;
		d2_WindowDragStartMouseX = (int) io_ActiveCursorX;
		d2_WindowDragStartMouseY = (int) io_ActiveCursorY;
		d2_WindowDragStartWindowX = *(int*) (w + 0x268);
		d2_WindowDragStartWindowY = *(int*) (w + 0x258);
		d2_WindowDragSavedRightBound = io_MouseRightBound;
		d2_WindowDragSavedBottomBound = io_MouseBottomBound;
		d2_WindowDragSavedLeftBound = io_MouseLeftBound;
		d2_WindowDragSavedTopBound = io_MouseTopBound;
		io_MouseLeftBound = d2_WindowDragStartMouseX - d2_WindowDragStartWindowX;
		io_MouseRightBound = g_778d24 - d2_WindowDragStartWindowX - 0x200 + d2_WindowDragStartMouseX;
		io_MouseTopBound = d2_WindowDragStartMouseY - d2_WindowDragStartWindowY;
		io_MouseBottomBound = g_778d20 - d2_WindowDragStartWindowY - 0x168 + d2_WindowDragStartMouseY;
	}
	else if (io_MiddleButtonHeld == 0) {
		if (d2_WindowDragActive != 0) {
			io_MouseRightBound = d2_WindowDragSavedRightBound;
			io_MouseBottomBound = d2_WindowDragSavedBottomBound;
			io_MouseLeftBound = d2_WindowDragSavedLeftBound;
			d2_WindowDragStartMouseX = 0;
			d2_WindowDragStartMouseY = 0;
			io_MouseTopBound = d2_WindowDragSavedTopBound;
			CursorOsBypass = 1;
			io_SetMouseCursorPos(g_100f1e8, g_100f1ec);
			d2_WindowDragActive = 0;
			return 0;
		}
		goto done;
	}
	dx = (int) (float) (*(short*) io_PolledCursorState - d2_WindowDragStartMouseX);
	dy = (int) (float) (io_PolledCursorY - d2_WindowDragStartMouseY);
	if (*(int*) (w + 0x268) != d2_WindowDragStartWindowX + dx ||
		*(int*) (w + 0x258) != d2_WindowDragStartWindowY + dy) {
		r = 1;
	}
	*(int*) (w + 0x268) = d2_WindowDragStartWindowX + dx;
	*(int*) (w + 0x258) = d2_WindowDragStartWindowY + dy;
done:
	return r;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x005a7bc0 */
int d2_ScrollMinimapViewport(char* widget)
{
	int r;
	int x;
	int y;

	r = 0;
	x = *(int*) (widget + 0x258);
	d2_CityMapScrollX = x;
	y = *(int*) (widget + 0x248);
	if (io_ActiveCursorX <= io_MouseLeftBound) {
		x -= 10;
	}
	else if (io_ActiveCursorX >= io_MouseRightBound) {
		x += 10;
	}
	if (io_ActiveCursorY <= io_MouseTopBound) {
		y -= 10;
	}
	else if (io_ActiveCursorY >= io_MouseBottomBound) {
		y += 10;
	}
	if (io_UpKeyDown != 0) {
		y -= 10;
	}
	else if (io_DownKeyDown != 0) {
		y += 10;
	}
	else if (io_LeftKeyDown != 0) {
		x -= 10;
	}
	else if (io_RightKeyDown != 0) {
		x += 10;
	}
	d2_CityMapScrollX = x < 0 ? 0 : x;
	if (d2_CityMapWidth - 0x200 < d2_CityMapScrollX) {
		d2_CityMapScrollX = d2_CityMapWidth - 0x200;
	}
	d2_CityMapScrollY = y < 0 ? 0 : y;
	if (d2_CityMapHeight - 0x168 < d2_CityMapScrollY) {
		d2_CityMapScrollY = d2_CityMapHeight - 0x168;
	}
	if (d2_CityMapScrollX != *(int*) (widget + 0x258) || d2_CityMapScrollY != *(int*) (widget + 0x248)) {
		*(int*) (widget + 0x258) = d2_CityMapScrollX;
		*(int*) (widget + 0x248) = d2_CityMapScrollY;
		r = 1;
	}
	return r;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x00595ae0 */
int d2_ScrollMapViewport(char* w)
{
	int r;
	int x;
	int y;

	r = 0;
	x = *(int*) (w + 0x268);
	d2_CityMapScrollX = x;
	y = *(int*) (w + 0x258);
	if (io_ActiveCursorX <= io_MouseLeftBound) {
		x -= 10;
	}
	else if (io_ActiveCursorX >= io_MouseRightBound) {
		x += 10;
	}
	if (io_ActiveCursorY <= io_MouseTopBound) {
		y -= 10;
	}
	else if (io_ActiveCursorY >= io_MouseBottomBound) {
		y += 10;
	}
	if (io_UpKeyDown != 0) {
		y -= 10;
	}
	else if (io_DownKeyDown != 0) {
		y += 10;
	}
	else if (io_LeftKeyDown != 0) {
		x -= 10;
	}
	else if (io_RightKeyDown != 0) {
		x += 10;
	}
	d2_CityMapScrollX = x < 0 ? 0 : x;
	if (d2_CityMapWidth - 0x200 < d2_CityMapScrollX) {
		d2_CityMapScrollX = d2_CityMapWidth - 0x200;
	}
	d2_CityMapScrollY = y < 0 ? 0 : y;
	if (d2_CityMapHeight - 0x168 < d2_CityMapScrollY) {
		d2_CityMapScrollY = d2_CityMapHeight - 0x168;
	}
	if (d2_CityMapScrollX != *(int*) (w + 0x268) || d2_CityMapScrollY != *(int*) (w + 0x258)) {
		*(int*) (w + 0x268) = d2_CityMapScrollX;
		*(int*) (w + 0x258) = d2_CityMapScrollY;
		r = 1;
	}
	return r;
}

#endif
#if !defined(REBREW_GOLD)
#define d2_Windows (*(GOLD_GUI_WINDOW(*)[1]) d2_Windows)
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
		x = x * d2_CityMapScale;
		y =
			(((double) pos[2] - *(float*) (view + 8)) / *(float*) (view + 0x18) -
			 *(int*) (*(char**) tp_ch_PathGrid + 0x20) * 0.5);
		y = y * d2_CityMapScale;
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
#if !defined(REBREW_GOLD)
#undef d2_Windows
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x005a8440 */
/* ADDRESS: GOLDDE 0x005a82f0 */
void d2_DestroyControlPanel(int obj)
{
	int* p;
	int n;

	*(int*) &d2_WhiteSurface = *(int*) (obj + 0x27a8);
	d2_DestroyForm(*(int*) obj);
	p = (int*) (obj + 0x18dc);
	for (n = 0x300; n != 0; n--) {
		if (*p != -1) {
			d2_DestroyElement(*p);
			*p = -1;
		}
		p++;
	}
	*(int*) obj = -1;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x005962c0 */
void d2_DestroyMapDialog(int* obj)
{
	int i;

	d2_DestroyForm(*obj);
	for (i = 0; i < 0x300; i++) {
		if (obj[0x637 + i] != -1) {
			d2_DestroyElement(obj[0x637 + i]);
			obj[0x637 + i] = -1;
		}
	}
	*obj = -1;
}

#endif
