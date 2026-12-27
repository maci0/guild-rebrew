/* clang-format off */

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gauge_calls.h"
#endif
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Units/units_storage.h"
#include "Units/d3/d3_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/route_point.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_radio_slot.h"
#include "Develop/Units/d2.v1/d2_route_state.h"
#include <stdio.h>
#include <stddef.h>
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

#if defined(REBREW_GOLDDETL)
/* German twins GOLDDETL 0x4ad980: paired native operands (D18) */
#define ADDR_102CBC8 ((int) d2_FramePool.d2_RadioGroups + 0x8)
#else
#define ADDR_102CBC8 ((int) ((List8c_102cbc8*) ((char*) &d2_FramePool.d2_RadioGroups + 0x8)))
#endif

#if defined(REBREW_GOLD)
#define POINT_FIELD(index, field, offset) (*(int*) ((char*) &d2_GuiElementTable[index] + (offset)))
#define POINT_WIDTH(index) (*(unsigned short*) &d2_GuiElementTable[index].w)
#define ROUTE_NAME(entry) ((char*) &((D2_CONTROL_GOLD*) d2_GuiElementTable)[entry] + 0xbc)
#define ROUTE_ENABLED(entry) (((D2_CONTROL_GOLD*) d2_GuiElementTable)[entry].value_04c)
#define ROUTE_STYLE(entry) (((D2_CONTROL_GOLD*) d2_GuiElementTable)[entry].flags_1c0)
#define ROUTE_VALUE(entry) (((D2_CONTROL_GOLD*) d2_GuiElementTable)[entry].overlay_sprite_resource_id)
#else
#define POINT_FIELD(index, field, offset) (((D2_CONTROL_TL*) d2_GuiElementTable)[index].field)
#define POINT_WIDTH(index) (((D2_CONTROL_TL*) d2_GuiElementTable)[index].width)
#define ROUTE_FIELD(entry, tl_offset, gold_offset)                                                                     \
	(*(int*) ((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[entry] + (tl_offset)))
#define ROUTE_NAME(entry) ((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[entry] + 0xcc)
#define ROUTE_ENABLED(entry) ROUTE_FIELD(entry, 0x5c, 0x4c)
#define ROUTE_STYLE(entry) ROUTE_FIELD(entry, 0x1d0, 0x1c0)
#define ROUTE_VALUE(entry) ROUTE_FIELD(entry, 0x1e4, 0x1d4)
#endif

/* Inferred text-resource roles; the indices agree in all four clients. */
enum {
	d2_TEXT_ROUTE_POINT_UPPER_LABEL = 17114,
	d2_TEXT_ROUTE_POINT_LOWER_LABEL = 17115,
	d2_TEXT_ROUTE_POINT_CLOSE = 17119,
	d2_TEXT_ROUTE_POINT_REMOVE = 17121,
	d2_TEXT_ROUTE_CLEAR = 17123,
	d2_TEXT_ROUTE_GAUGE_STEPS = 17125,
	d2_TEXT_ROUTE_SWITCH = 17134
};

typedef struct MapPos {
	int f0;
	int f4;
	int col;
	int row;
	float x;
	float y;
} MapPos;

#if defined(REBREW_GOLD)
typedef struct Control {
	unsigned char pad_0[0x4c];
	int f_4c;
	unsigned char pad_50[0x6c];
	char name[0x104];
	int f_1c0;
	unsigned char pad_1c4[8];
	int f_1cc;
	int f_1d0;
	int f_1d4;
	unsigned char pad_1d8[0x114];
} Control;

#endif
typedef struct D2_ROUTE_ITEM {
	int value;  /* 0x00 */
	int weight; /* 0x04 */
} D2_ROUTE_ITEM;

typedef struct D2_ROUTE_NODE {
	char pad_00[0x08];
	D2_ROUTE_ITEM items[3]; /* 0x08 */
	char pad_20[0x1c];
	struct D2_ROUTE_NODE* next; /* 0x3c */
} D2_ROUTE_NODE;

enum {
	d2_ROUTE_POINT_IMAGE_BASE = 0x7bb
};

/* SIZE 0x18 */
struct CITY_MAP_SLOT {
	int id;
	char* obj;
	char pad8[0x10];
};

/* SIZE 0x27a8 */
struct CITY_MAP_PANEL {
	char pad0[0xdc];
	struct CITY_MAP_SLOT slots[412];
	char pad277c[0x28];
	int count;
};

typedef struct Slots {
	int v[0x2d];
	char* obj;
} Slots;

typedef struct LS_SAVED_ROUTE_POINT {
	int owner_entity_id;
	int target_table_id;
	ROUTE_POINT_WARE_LIST upper_ware_slots;
	ROUTE_POINT_WARE_LIST lower_ware_slots;
	int reserved_tail[2];
} LS_SAVED_ROUTE_POINT;

/* Opt in only after verifying the current translation unit's declaration. */
#if !defined(REBREW_GOLD)
extern int d2_CityScrollMapDragEnabled;
#endif
#if !defined(REBREW_GOLD)
#if !defined(REBREW_GOLD)
void cm_AppendCommandSyncField(int, int, int, char*);
#endif
#endif
#if !defined(REBREW_GOLD)
#if !defined(REBREW_GOLD)
void cm_SendSetObjektRoute(int, void*);
#endif
#endif
#if !defined(REBREW_GOLD)
void cm_SendClearObjektResources(int);
#endif
#if !defined(REBREW_GOLD)
void d2_LayoutCenteredButtonRow(int, int, void*, int, int, int, int);
#endif
#if !defined(REBREW_GOLD)
void d2_BuildCityScrollMap(void*);
#endif
int d2_InitLandkarteDialog(void*);
void d2_UpdateCityScrollMap(void*);
void* gm_SearchTable67(int);
char* gm_FindRecordById(int);
int d2_AddElementToWindow(int, int, int, int);
void d2_CreateButtonRow(int, int, int*, int, ...);
char* gm_QueryEntities(int, int, int, ...);
int gm_GetStorageSlotCapacity(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
int d2_AddWindowField(int, int, int, int, int);
void d2_SetElementFont(int, int);

#if defined(REBREW_GOLD)
extern int d2_CityMapPreviewSurface;
int* d2_CloneSurface(int* surface);
void d2_ReleaseSurface(int* surface);
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int* src, int dst_x, int dst_y, int* dst);
void d2_DestroyControlPanel(void* dialog);
#endif
int d2_CreateRadioGroup(int n, ...);
int gm_CollectTradeItemsByKind(unsigned char* p);
void d3_TransformPoint(char*, float*, float*);
char d3sm_3D2SuperMap(char*, float*, int*, int*, float*);

#if defined(REBREW_GOLD)
void* gm_NextEntityQueryMatch(void);
#endif

#if !defined(REBREW_GOLD)
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
unsigned int d2_ShowRoutingChooseGoodDialog(void* buildingArg, int a1, unsigned int a2);
#endif
void d2_SetControlText(int, int);
extern void d2_RunRoutingSettingsDialog(char* p, int* town);
int gm_CollectBuildingStock(char*, Slots*, int);
int gm_CalcEntityInventoryStats(char*, Slots*);
char* gm_FindCityItemHolder(int);
int gm_GetMsgField(char*, char*);
int gm_eval_SlotVoll(char*, int, int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int ls_ReadVfsDataChecked(void* dst, int size, int count, int fileHandle);

/* ADDRESS: GOLD 0x00602a70 */
/* ADDRESS: GOLDTL 0x006816d8 */
/* ADDRESS: GOLDDETL 0x0062bd28 */
/* ADDRESS: GOLDDE 0x00602a90 */
int d2_RouteRadioGroupId = -1;

#if defined(REBREW_GOLD)
/* Copy of the city map preview, restored when the editor closes. */
/* ADDRESS: GOLD 0x006f074c */
/* ADDRESS: GOLDDE 0x006f074c */
int* d2_RouteMapBackup = 0;
#endif
/* No code names these 4 bytes of .bss in any client. */
int d2_RoutesUnused1 = 0;
/* ADDRESS: GOLD 0x006f0750 */
/* ADDRESS: GOLDTL 0x00772900 */
/* ADDRESS: GOLDDETL 0x0071bc20 */
/* ADDRESS: GOLDDE 0x006f0750 */
int d2_RouteRadioSlotCount = 0;
/* ADDRESS: GOLD 0x006f0754 */
/* ADDRESS: GOLDTL 0x00772904 */
/* ADDRESS: GOLDDETL 0x0071bc24 */
/* ADDRESS: GOLDDE 0x006f0754 */
char* d2_SelectedRoutePointObj = 0;
/* ADDRESS: GOLD 0x006f0758 */
/* ADDRESS: GOLDTL 0x00772908 */
/* ADDRESS: GOLDDETL 0x0071bc28 */
/* ADDRESS: GOLDDE 0x006f0758 */
ROUTING_NODE* d2_ActiveRouteListHead = 0;
/* ADDRESS: GOLD 0x00f812a0 */
/* ADDRESS: GOLDTL 0x010058a0 */
/* ADDRESS: GOLDDETL 0x00fad460 */
/* ADDRESS: GOLDDE 0x00f812a0 */
D2_RADIO_SLOT d2_RadioSlots[8];
int g_aux_entity_count;

/* ADDRESS: GOLD 0x004bd950 */
/* ADDRESS: GOLDTL 0x004be1f0 */
/* ADDRESS: GOLDDETL 0x004abd70 */
/* ADDRESS: GOLDDE 0x004bd950 */
ROUTING_NODE* rt_AllocRoutePoint(ROUTING_NODE* head)
{
	int routePointCount;
	ROUTING_NODE* lastPoint;
	ROUTING_NODE* currentPoint;
	ROUTING_NODE* newPoint;

	routePointCount = 0;
	lastPoint = 0;
	for (currentPoint = head; currentPoint != 0; currentPoint = currentPoint->next) {
		lastPoint = currentPoint;
		routePointCount++;
	}
	if (head != 0 && routePointCount >= 8) {
		return 0;
	}
	newPoint = m_alloc(0x40, "rt_point");
	memset(newPoint, 0, sizeof(*newPoint));
	if (lastPoint != 0) {
		lastPoint->next = newPoint;
	}
	newPoint->prev = lastPoint;
	newPoint->target_table_id = -1;
	return newPoint;
}

/* ADDRESS: GOLD 0x004bd9b0 */
/* ADDRESS: GOLDTL 0x004be250 */
/* ADDRESS: GOLDDETL 0x004abdd0 */
/* ADDRESS: GOLDDE 0x004bd9b0 */
int m_UnlinkAndFreeNode(char* a)
{
	char* p;
	char* q;
	p = *(char**) (a + 0x38);
	if (p != 0) {
		*(char**) (p + 0x3c) = *(char**) (a + 0x3c);
	}
	q = *(char**) (a + 0x3c);
	if (q != 0) {
		*(char**) (q + 0x38) = *(char**) (a + 0x38);
	}
	m_FreeTracked(a);
	return 1;
}

/* ADDRESS: GOLDDETL 0x004abe00 */
/* ADDRESS: GOLDDE 0x004bd9e0 */
void rt_FreeRoutePoints(char* head)
{
	ROUTING_NODE* point;

	while (head != 0) {
		point = (ROUTING_NODE*) head;
		head = (char*) point->next;
		m_FreeTracked(point);
	}
}

/* ADDRESS: GOLD 0x004bda00 */
/* ADDRESS: GOLDTL 0x004be2a0 */
/* ADDRESS: GOLDDETL 0x004abe20 */
/* ADDRESS: GOLDDE 0x004bda00 */
ROUTING_NODE* rt_CloneRoutePoints(ROUTING_NODE* source)
{
	ROUTING_NODE* cloned_point;
	ROUTING_NODE* head;

	cloned_point = 0;
	head = 0;
	for (; source != 0; source = source->next) {
		cloned_point = rt_AllocRoutePoint(cloned_point);
		if (head == 0) {
			head = cloned_point;
		}
		cloned_point->upper_ware_slots = source->upper_ware_slots;
		cloned_point->target_table_id = source->target_table_id;
		cloned_point->lower_ware_slots = source->lower_ware_slots;
		cloned_point->owner_entity_id = source->owner_entity_id;
	}
	return head;
}

/* ADDRESS: GOLD 0x004bda60 */
/* ADDRESS: GOLDTL 0x004be300 */
/* ADDRESS: GOLDDETL 0x004abe80 */
/* ADDRESS: GOLDDE 0x004bda60 */
int d2_FindLinkedRecordIndex(char* p, char* target)
{
	int n;

	for (n = 0; p != 0; n++) {
		if (target == p) {
			return n;
		}
		p = *(char**) (p + 0x3c);
	}
	return n;
}

/* ADDRESS: GOLD 0x004bda80 */
/* ADDRESS: GOLDTL 0x004be320 */
/* ADDRESS: GOLDDETL 0x004abea0 */
/* ADDRESS: GOLDDE 0x004bda80 */
void gm_GetChainNodeAtIndex(char* p, int count)
{
	int i;

	i = 0;
	while (p != 0 && count != i) {
		p = *(char**) (p + 0x3c);
		i++;
	}
}

/* ADDRESS: GOLD 0x004bdaa0 */
/* ADDRESS: GOLDTL 0x004be340 */
/* ADDRESS: GOLDDETL 0x004abec0 */
/* ADDRESS: GOLDDE 0x004bdaa0 */
int rt_CountRoutePoints(char* head)
{
	ROUTING_NODE* point = (ROUTING_NODE*) head;
	int count;

	count = 0;
	while (point != 0) {
		point = point->next;
		count++;
	}
	return count;
}

/* ADDRESS: GOLDDETL 0x004abee0 */
/* ADDRESS: GOLDDE 0x004bdac0 */
void d2_ResetRouteRadioGroup(void)
{
	if (*&d2_RouteRadioGroupId != -1) {
		d2_ClearRadioGroup(*&d2_RouteRadioGroupId);
	}
	*&d2_RouteRadioGroupId = -1;
}

/* ADDRESS: GOLDTL 0x004be380 */
/* ADDRESS: GOLDDETL 0x004abf00 */
/* ADDRESS: GOLDDE 0x004bdae0 */
void d2_BuildRadioGroupFromSlots(void)
{
	int i;

	for (i = 0; i < 8; i++) {
		if (d2_RadioSlots[i].id != -1) {
			if (d2_RouteRadioGroupId == -1) {
				d2_RouteRadioGroupId = d2_CreateRadioGroup(1, d2_RadioSlots[i].id);
			}
			else {
				d2_AddToRadioGroup(d2_RouteRadioGroupId, d2_RadioSlots[i].id);
			}
		}
	}
}

/* ADDRESS: GOLDTL 0x004be3d0 */
/* ADDRESS: GOLDDETL 0x004abf50 */
/* ADDRESS: GOLDDE 0x004bdb30 */
int d2_AddRoutePointMarker(int* town, char* building, char* routeHead, char* point)
{
	float out[4];
	MapPos p;
	char* rec;
	char* obj;
	int idx;
	int a;
	int b;
	int v;
	int n;
	char* map;

	idx = gm_ActiveTownIndex;
	idx = (idx << 6) - idx;
	map = (*(char**) ((char*) d3_SceneCtxData.d3_Universes + 0xb0));
	rec = point;
	idx = idx * 12;
	a = *(int*) ((int) ((char (*)[])((char*) gm_TownBaseBlock.gm_TownTable + 0x2ec)) + idx);
	b = *(int*) (((int) ((char (*)[])((char*) gm_TownBaseBlock.gm_TownTable + 0x2ec)) + 0x4) + idx);
	obj = gm_SearchTable67(*(unsigned int*) (rec + 4));
	if (obj == 0) {
		return -1;
	}
	obj = *(char**) (obj + 0x61);
	d3_TransformPoint(obj, (float*) (obj + 0x4c), out);
	/* The native fourth argument slot also holds the height output. */
	if (!d3sm_3D2SuperMap(map, out, &p.col, &p.row, (float*) &point)) {
		return -1;
	}
	d2_ProjectMapCoordToScreen((char*) &p, a, b);
	v = d2_FindLinkedRecordIndex(routeHead, rec) + 0x7bb;
	v = d2_AddElementToWindow((int) p.x - 0x20, (int) p.y - 0x20, v, town[2]);
	n = d2_RouteRadioSlotCount;
	d2_RadioSlots[n].id = v;
#if defined(REBREW_GOLD)
	d2_GuiElementTable[v].dirty = 1;
#else
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[v].value_058)) = 1;
#endif
	if (d2_RouteRadioGroupId == -1) {
		d2_RouteRadioGroupId = d2_CreateRadioGroup(1, d2_RadioSlots[d2_RouteRadioSlotCount].id);
	}
	else {
		d2_AddToRadioGroup(d2_RouteRadioGroupId, d2_RadioSlots[d2_RouteRadioSlotCount].id);
	}
	n = d2_RouteRadioSlotCount;
	d2_RadioSlots[n].b = (int) rec;
	v = d2_RadioSlots[n].id;
	d2_RouteRadioSlotCount++;
	return v;
}

/* ADDRESS: GOLD 0x004bdc90 */
/* ADDRESS: GOLDTL 0x004be520 */
/* ADDRESS: GOLDDETL 0x004ac0a0 */
/* ADDRESS: GOLDDE 0x004bdc90 */
void d2_PollRadioSlotControl(int* p)
{
	d2_GetControlValue(*p);
}

/* ADDRESS: GOLD 0x004bdca0 */
/* ADDRESS: GOLDTL 0x004be530 */
/* ADDRESS: GOLDDETL 0x004ac0b0 */
/* ADDRESS: GOLDDE 0x004bdca0 */
void d2_PollRadioSlots(void)
{
	D2_RADIO_SLOT* tp_eintrag;

	/* The native bound comparison uses signed 32-bit addresses. */
	for (tp_eintrag = d2_RadioSlots; (int) tp_eintrag < (int) (d2_RadioSlots + 8); tp_eintrag++) {
		if (tp_eintrag->id != -1) {
			d2_PollRadioSlotControl(&tp_eintrag->id);
		}
	}
}

/* Asks which good the wagon loads at a building: one icon for each good in its
 * stock and an empty slot. Returns the good, or default_good when the player cancels. */
/* ADDRESS: GOLD 0x004bdcd0 */
/* ADDRESS: GOLDDE 0x004bdcd0 */
/* ADDRESS: GOLDTL 0x004be560 */
/* ADDRESS: GOLDDETL 0x004ac0e0 */
unsigned int d2_ShowRoutingChooseGoodDialog(void* buildingArg, int unused, unsigned int default_good)
{
	BUILDING_RECORD* building = buildingArg;
	int items[10];
	unsigned char* src;
	OBJECT_INSTANCE* q;
	OBJECT_INSTANCE* e;
	int win;
	int t;
	int n;
	int i;
	unsigned int ret;

	(void) unused;
	ret = default_good;
	src =
		(unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(unsigned char) building->type.c];
	default_good = (int) d2_LoadForm(0, 0, "misc\\routing_choose_good_enhanced");
	d2_CenterDialogWindows(default_good);
	d2_SetForm(default_good, 4);
	d2_GetWindowListItem(default_good, 4, io_AppendText((char*) (0x7d)));
	d2_SetForm(default_good, 2);
	win = default_good;
	if ((((BUILDING_PROTOTYPE*) src)->category) == 0x1c) {
		q = (OBJECT_INSTANCE*) gm_QueryEntities(building->object_list_head.s32, 2, 0, 0x1dc, 6);
		n = 0;
		if (q) {
			e = (OBJECT_INSTANCE*) gm_QueryEntities(q->children, 1, 5);
			while (e) {
				if (e->quantity > 1) {
					t = ((
						int (*)(short, short, int, int)
					) d2_AddElementToWindow)((n % 4) * 0x40, (n / 4) * 0x40, e->type.u16 + 0xdf, d2_CurrentWindowId);
					items[n] = t;
					POINT_FIELD(t, value_05c, 0x4c) = 1;
					POINT_FIELD(t, flags_1d0, 0x1c0) = 3;
					POINT_FIELD(t, overlay_sprite_resource_id, 0x1d4) = 0x525;
					spiel_DiplomacyRecords.gm_CollectedTradeItemIds[n++] = e->type.u16;
				}
				e = gm_NextEntityQueryMatch();
			}
		}
		gm_CollectedTradeItemCount = n;
	}
	else if ((((BUILDING_PROTOTYPE*) src)->category) == 9) {
		q = (OBJECT_INSTANCE*) gm_QueryEntities(building->object_list_head.s32, 2, 0, 0x116, 6);
		n = 0;
		if (q) {
			e = (OBJECT_INSTANCE*) gm_QueryEntities(q->children, 1, 5);
			while (e) {
				if (e->quantity >= 1) {
					t = ((
						int (*)(short, short, int, int)
					) d2_AddElementToWindow)((n % 4) * 0x40, (n / 4) * 0x40, e->type.u16 + 0xdf, d2_CurrentWindowId);
					items[n] = t;
					POINT_FIELD(t, value_05c, 0x4c) = 1;
					POINT_FIELD(t, flags_1d0, 0x1c0) = 3;
					POINT_FIELD(t, overlay_sprite_resource_id, 0x1d4) = 0x525;
					spiel_DiplomacyRecords.gm_CollectedTradeItemIds[n] = e->type.u16;
					n++;
				}
				e = gm_NextEntityQueryMatch();
			}
		}
		gm_CollectedTradeItemCount = n;
	}
	else {
		gm_CollectTradeItemsByKind((unsigned char*) building);
		q = (OBJECT_INSTANCE*) gm_QueryEntities(building->object_list_head.s32, 2, 0, 0xff, 6);
		n = 0;
		for (i = 0; i < gm_CollectedTradeItemCount; i++) {
			e = (OBJECT_INSTANCE*)
				gm_QueryEntities(q->children, 1, 0, spiel_DiplomacyRecords.gm_CollectedTradeItemIds[n]);
			if (e && e->quantity > 1) {
				t = ((int (*)(short, short, int, int)) d2_AddElementToWindow)(
					(n % 4) * 0x40,
					(n / 4) * 0x40,
					spiel_DiplomacyRecords.gm_CollectedTradeItemIds[n] + 0xdf,
					d2_CurrentWindowId
				);
				items[n] = t;
				POINT_FIELD(t, value_05c, 0x4c) = 1;
				POINT_FIELD(t, flags_1d0, 0x1c0) = 0x23;
				POINT_FIELD(t, overlay_sprite_resource_id, 0x1d4) = 0x525;
				POINT_FIELD(t, value_1dc, 0x1cc) = 4;
				POINT_FIELD(t, value_1e0, 0x1d0) = 0xf;
				sprintf(
					ROUTE_NAME(t),
					"%s",
					(int) txt_TextTable
						.txt_TextEntries[TXT_OBJEKT_NAMES + spiel_DiplomacyRecords.gm_CollectedTradeItemIds[n] * 2]
				);
				n++;
			}
		}
		gm_CollectedTradeItemCount = n;
	}
	spiel_DiplomacyRecords.gm_CollectedTradeItemIds[n] = 0;
	t = ((int (*)(short, short, int, int))
			 d2_AddElementToWindow)((n % 4) * 0x40 + 7, (n / 4) * 0x40 + 7, 0x527, d2_CurrentWindowId);
	items[n] = t;
	POINT_FIELD(t, value_05c, 0x4c) = 1;
	POINT_FIELD(t, flags_1d0, 0x1c0) = 3;
	while (main_RunFrameLoop((int) d2_ShowRoutingChooseGoodDialog, 0x657c7)) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			for (t = 0; t < gm_CollectedTradeItemCount + 1; t++) {
				if (d2_CurrentElementId == items[t]) {
					ret = spiel_DiplomacyRecords.gm_CollectedTradeItemIds[t];
					d2_DialogCloseRequested = 1;
					break;
				}
			}
		}
	}
	d2_DestroyForm(win);
	io_ClearInputState();
	return ret;
}

/* Builds the "choose good routing" dialog (one button per routed target of every list node, plus
 * OK), then pumps the frame delay until the dialog closes and returns the picked target. */
/* ADDRESS: GOLDTL 0x004bea00 */
/* ADDRESS: GOLDDETL 0x004ac580 */
/* ADDRESS: GOLDDE 0x004be180 */
int d2_RunChooseRoutingGoodDialog(char* ctx, D2_ROUTE_NODE* list)
{
	D2_ROUTE_NODE* node;
	int entries[10];
	int values[24];
	int result;
	int count;
	int i;
	int menu;
	int entry;
	int active;

	D2_ROUTE_ITEM* item;

	result = 0;
	count = 0;
	(void) ctx;
	for (node = list; node != 0; node = node->next) {
		i = 3;
		item = node->items;
		do {
			if (item->value != 0 && item->weight > 0) {
				values[count] = item->value;
				count++;
			}
			item++;
		} while (--i);
	}
	menu = d2_LoadForm(0, 0, "misc\\routing_choose_good_enhanced");
	d2_CenterDialogWindows(menu);
	d2_SetForm(menu, 4);
	active = d2_GetWindowListItem(menu, 4, io_AppendText((char*) (0x7d)));
	d2_SetForm(menu, 2);
	for (i = 0; i < count; i++) {
		entry = d2_AddElementToWindow((i % 4) << 6, (i / 4) << 6, values[i] + 0xdf, d2_CurrentWindowId);
		entries[i] = entry;

		ROUTE_ENABLED(entry) = 1;
		ROUTE_STYLE(entry) = 3;
		ROUTE_VALUE(entry) = 0x525;
	}
	values[i] = 0;
	entry = d2_AddElementToWindow((i % 4) * 0x40 + 7, (i / 4) * 0x40 + 7, 0x527, d2_CurrentWindowId);
	entries[i] = entry;

	ROUTE_ENABLED(entry) = 1;
	ROUTE_STYLE(entry) = 3;

	while (main_RunFrameLoop((int) d2_RunChooseRoutingGoodDialog, 0x657c7) != 0) {

		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || result != 0 ||
			(d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == active)) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			for (i = 0; i < count + 1; i++) {
				if (d2_CurrentElementId == entries[i]) {
					result = values[i];
					break;
				}
			}
		}
	}
	d2_DestroyForm(menu);
	io_ClearInputState();
	return result;
}

/* ADDRESS: GOLDTL 0x004bec20 */
/* ADDRESS: GOLD 0x004be3b0 */
/* ADDRESS: GOLDDE 0x004be3b0 */
/* ADDRESS: GOLDDETL 0x004ac7a0 */
unsigned int d2_ChooseRoutingGood(BUILDING_RECORD* route_building, int unused, unsigned int current_good_type)
{
	int k;
	int n;
	unsigned int selection;
	int previous_radio_selection;
	int refresh_selection_list;
	int closeButton;
	int g;
	int control_id_or_category_object;
	unsigned int category_entity;
	int i;
	char* p;
	OBJECT_INSTANCE* p2;
	int ids[7];
	int list[0x30];
	int items[0x30];
	int handles[0x4c];

	selection = current_good_type;
	refresh_selection_list = 1;
	previous_radio_selection = -1;
	ids[0] = 0x95;
	ids[1] = 0x92;
	ids[2] = 0x93;
	ids[3] = 0x94;
	ids[4] = 0x97;
	ids[5] = 0x96;
	ids[6] = 0x2db;
	g = d2_LoadForm(0, 0, "misc\\routing_choose_good_enhanced");
	d2_CenterDialogWindows(g);
	d2_SetForm(g, 1);
	io_AppendText("$Z%2N3$A%1G", route_building->slot_index.u16, route_building);
	d2_SetForm(g, 4);
	closeButton = d2_GetWindowListItem(g, 4, io_AppendText((char*) (0x7d)));
	d2_SetForm(g, 3);
	k = d2_CreateRadioGroup(0);
	n = 4;
	i = 0;
	do {
		control_id_or_category_object =
			d2_CreateWindowTextButton(0, n, (int) txt_TextTable.txt_TextEntries[TXT_ROUTING_CATEGORY_LABELS + i]);
		handles[i] = control_id_or_category_object;
		category_entity = (unsigned int) gm_QueryEntities(route_building->object_list_head.s32, 2, 6, 0, ids[i]);
		*(int*) (&((D2_GUI_CONTROL*) (d2_GuiElementTable))[control_id_or_category_object].associated_object) =
			category_entity;
		d2_AddToRadioGroup(k, control_id_or_category_object);
		n += 0x1e;
		i++;
	} while (n < 0xd6);
	d2_SelectRadioGroup(k, 0);
	d2_ResetSelectionAndInput();
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || selection != 0 ||
			(d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == closeButton)) {
			d2_DialogCloseRequested = 1;
		}
		if (((int*) ((List8c_102cbc8*) ((char*) d2_FramePool.d2_RadioGroups + 0x8)))[k * 0x23] !=
				previous_radio_selection ||
			refresh_selection_list != 0) {
			d2_SetForm(g, 2);
			d2_ClearWindowChildren(d2_GetFormWindow(g, 2), 0);
			memset(list, 0xff, sizeof(list));
			i = 0;
			control_id_or_category_object = *(int*) (&(
														  (D2_GUI_CONTROL*) (d2_GuiElementTable)
			)[handles[((int*) ((List8c_102cbc8*) ((char*) d2_FramePool.d2_RadioGroups + 0x8)))[k * 0x23]]]
														  .associated_object);
			if (control_id_or_category_object) {
				p = gm_QueryEntities(*(unsigned int*) (control_id_or_category_object + 0x14), 1, 0, 0xff);
			}
			else {
				p = gm_QueryEntities(route_building->object_list_head.u32, 1, 0, 0xff);
			}
			if (p) {
				p2 = (OBJECT_INSTANCE*) gm_QueryEntities(*(unsigned int*) (p + 0x14), 1, 5);
				if (p2) {
					do {
						control_id_or_category_object = d2_AddElementToWindow(
							(i % 4) * 0x40,
							(i / 4) * 0x40,
							p2->type.u16 + 0xdf,
							d2_CurrentWindowId
						);
						list[i] = control_id_or_category_object;
						((D2_GUI_CONTROL*) (d2_GuiElementTable))[control_id_or_category_object].value_05c = 1;
						((D2_GUI_CONTROL*) (d2_GuiElementTable))[control_id_or_category_object].flags_1d0 = 3;
						((D2_GUI_CONTROL*) (d2_GuiElementTable))[control_id_or_category_object]
							.overlay_sprite_resource_id = 0x525;
						items[i] = p2->type.u16;
						p2 = gm_NextEntityQueryMatch();
						i++;
					} while (p2);
				}
			}
			items[i] = 0;
			control_id_or_category_object =
				d2_AddElementToWindow((i % 4) * 0x40 + 7, (i / 4) * 0x40 + 7, 0x527, d2_CurrentWindowId);
			list[i] = control_id_or_category_object;
			refresh_selection_list = 0;
			((D2_GUI_CONTROL*) (d2_GuiElementTable))[control_id_or_category_object].value_05c = 1;
			((D2_GUI_CONTROL*) (d2_GuiElementTable))[control_id_or_category_object].flags_1d0 = 3;
			previous_radio_selection =
				((int*) ((List8c_102cbc8*) ((char*) d2_FramePool.d2_RadioGroups + 0x8)))[k * 0x23];
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			for (i = 0; i < 0x30; i++) {
				if (d2_CurrentElementId == list[i]) {
					selection = items[i];
					break;
				}
			}
		}
	} while (main_RunFrameLoop((int) d2_ChooseRoutingGood, 0x657c7));
	d2_ClearRadioGroup(k);
	d2_DestroyForm(g);
	io_ClearInputState();
	return selection;
}

/* ADDRESS: GOLDTL 0x004bf000 */
/* ADDRESS: GOLDDETL 0x004acb80 */
/* ADDRESS: GOLDDE 0x004be790 */
int d2_CreateRouteWareSlot(
	unsigned short* cart,
	int slot_count,
	int ware_id,
	int col,
	int x,
	int y,
	int layer,
	int* out
)
{
	int tbl[3][3] = {{0x51, 0, 0}, {0x30, 0x71, 0}, {0x11, 0x52, 0x93}};
	int k;
	int r;
	int id;
	int px;
	int py;

	k = gm_GetStorageSlotCapacity(slot_count, ware_id);
	px = tbl[*cart - 0x134][col] + x + 0x6e;
	py = y + 0x22;
	r = d2_AddWindowValueGauge(px - 8, py - 5, 0x2f, 0, k, 0x6a, 0x2d, layer);
	id = d2_AddWindowField(px, py, ware_id + 0xdf, 0x8a, layer);
	d2_SetElementFont(id, 0x54);
	out[0] = -1;
	out[1] = id;
	out[2] = r;
#if defined(REBREW_GOLD)
	((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].flags_1c0 = 0x22;
	((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].value_1cc = 4;
	((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].value_1d0 = 0xf;
	sprintf(
		((char*) &((D2_CONTROL_GOLD*) d2_GuiElementTable)[id] + 0xbc),
		"%s",
		(&txt_TextTable.txt_TextEntries[TXT_OBJEKT_NAMES])[ware_id * 2]
	);
#else
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[id].flags_1d0)) = 0x22;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_1dc)) = 4;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_1e0)) = 0xf;
	sprintf(
		((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[id] + 0x0cc),
		"%s",
		(&txt_TextTable.txt_TextEntries[TXT_OBJEKT_NAMES])[ware_id * 2]
	);
#endif
	return id;
}

/* ADDRESS: GOLDTL 0x004bf150 */
/* ADDRESS: GOLDDETL 0x004accd0 */
/* ADDRESS: GOLDDE 0x004be8e0 */
void d2_DestroyElementTriple(int* p)
{
	if (p[0] != -1) {
		d2_DestroyElement(p[0]);
	}
	if (p[1] != -1) {
		d2_DestroyElement(p[1]);
	}
	if (p[2] != -1) {
		d2_DestroyElement(p[2]);
	}
	p[0] = -1;
	p[1] = -1;
	p[2] = -1;
}

/* ADDRESS: GOLD 0x004be930 */
/* ADDRESS: GOLDTL 0x004bf1a0 */
/* ADDRESS: GOLDDETL 0x004acd20 */
/* ADDRESS: GOLDDE 0x004be930 */
void d2_ResetElementTriple(char* obj)
{
	*(int*) obj = -1;
	*(int*) (obj + 4) = -1;
	*(int*) (obj + 8) = -1;
}

/* The position of one register reload (GOLDTL 0x004bf800) depends on the number of names declared above, modulo 64. */
/* ADDRESS: GOLDTL 0x004bf1b0 */
/* ADDRESS: GOLDDETL 0x004acd30 */
/* ADDRESS: GOLDDE 0x004be940 */
void d2_EditRoutePointDialog(ROUTING_NODE* route_point, int* ui_context)
{
	int counts[3] = {1, 2, 3};
	int icons[3];
	int iconTypes[3][3];
	int labels[3];
	int nodeA[3][3];
	int nodeB[3][3];
	int ids[8];
	int* selected_ware_id;
	int* node;
	char* rec;
	char* tbl;
	char* types;
	char* item;
	int h;
	int first;
	int value;
	int selA;
	int selB;
	int kind;
	int n;
	int i;
	int k;

	selected_ware_id = 0;
	node = 0;
	tbl = gm_SearchTable67(route_point->target_table_id);
	rec = gm_FindRecordById(route_point->owner_entity_id);
	if (rec == 0 || tbl == 0) {
		return;
	}
	d2_SetFormControlsEnabled(ui_context[0], 0);
	types = (char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) tbl];
	h = d2_LoadForm(0, 0, "misc/routing_edit_point");
	d2_CenterDialogWindows(h);
	first = d2_GetFormWindow(h, 2);
	d2_GetFormWindow(h, 1);
	d2_SetForm(h, 1);
	io_AppendText("$Z%2N3$A%1G", *(unsigned short*) (tbl + 0x27), tbl);
	d2_SetForm(h, 3);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		ids,
		2,
		txt_TextTable.txt_TextEntries[d2_TEXT_ROUTE_POINT_CLOSE],
		txt_TextTable.txt_TextEntries[d2_TEXT_ROUTE_POINT_REMOVE]
	);
	selA = ids[0];
	selB = ids[1];

	n = counts[*(unsigned short*) rec - 0x134];
	item = gm_QueryEntities(*(int*) (rec + 0x14), 1, 0, 0x1dd);
	value = gm_GetStorageSlotCapacity((int) item, 0);
	memset(icons, -1, sizeof(icons));
	memset(labels, -1, sizeof(labels));
	for (k = 0; k < 3; k++) {
		d2_ResetElementTriple((char*) &nodeA[k][0]);
		d2_ResetElementTriple((char*) &nodeB[k][0]);
	}
	d2_AddElementToWindow(0x6e, 0x1a, *(unsigned short*) rec + 0x4ae, first);
	i = d2_ShowTxt(0x6e, 2, txt_TextTable.txt_TextEntries[d2_TEXT_ROUTE_POINT_UPPER_LABEL], first);
	POINT_FIELD(i, value_06c, 0x5c) = 1;
	POINT_WIDTH(i) = 0xcd;
	d2_AddElementToWindow(0x6e, 0x88, *(unsigned short*) rec + 0x4ae, first);
	i = d2_ShowTxt(0x6e, 0x70, txt_TextTable.txt_TextEntries[d2_TEXT_ROUTE_POINT_LOWER_LABEL], first);
	POINT_FIELD(i, value_06c, 0x5c) = 1;
	POINT_WIDTH(i) = 0xcd;
	if (n > 0) {
		iconTypes[0][0] = 0x51;
		iconTypes[0][1] = 0;
		iconTypes[0][2] = 0;
		iconTypes[1][0] = 0x30;
		iconTypes[1][1] = 0x71;
		iconTypes[1][2] = 0;
		iconTypes[2][0] = 0x11;
		iconTypes[2][1] = 0x52;
		iconTypes[2][2] = 0x93;
		for (i = 0; i < n; i++) {
			k = iconTypes[*(unsigned short*) rec - 0x134][i] + 0x6e;
			icons[i] = d2_AddElementToWindow(k, 0x22, 0x525, first);
			POINT_FIELD(icons[i], value_05c, 0x4c) = 1;
			POINT_FIELD(icons[i], flags_1d0, 0x1c0) = 3;
			labels[i] = d2_AddElementToWindow(k, 0x90, 0x525, first);
			POINT_FIELD(labels[i], value_05c, 0x4c) = 1;
			POINT_FIELD(labels[i], flags_1d0, 0x1c0) = 3;
		}
	}
	if (main_RunFrameLoop((int) d2_EditRoutePointDialog, 0x657c7) != 0) {
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 ||
				(d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == selA)) {
				d2_DialogCloseRequested = 1;
			}
			if (d2_ActiveRouteListHead != 0 && selB != -1 && rt_CountRoutePoints((char*) d2_ActiveRouteListHead) <= 1) {
				d2_SetElementEnabled(selB, 0);
			}
			else {
				d2_SetElementEnabled(selB, 1);
			}
			for (i = 0; i < 3; i++) {
				if (nodeA[i][1] == -1 && route_point->upper_ware_slots.slots[i].ware_id != 0) {
					d2_CreateRouteWareSlot(
						(unsigned short*) rec,
						(int) item,
						route_point->upper_ware_slots.slots[i].ware_id,
						i,
						0,
						0,
						first,
						&nodeA[i][0]
					);
					d2_SetElementValue(
						nodeA[i][1],
						1,
						value,
						route_point->upper_ware_slots.slots[i].quantity < 1
							? 1
							: route_point->upper_ware_slots.slots[i].quantity
					);
				}
				if (nodeA[i][2] != -1) {
					d2_SetElementValue(nodeA[i][2], 0, value, d2_GetControlValue(nodeA[i][1]));
				}
			}
			for (i = 0; i < 3; i++) {
				if (nodeB[i][1] == -1 && route_point->lower_ware_slots.slots[i].ware_id != 0) {
					d2_CreateRouteWareSlot(
						(unsigned short*) rec,
						(int) item,
						route_point->lower_ware_slots.slots[i].ware_id,
						i,
						0,
						0x6e,
						first,
						&nodeB[i][0]
					);
					d2_SetElementValue(
						nodeB[i][1],
						1,
						value,
						route_point->lower_ware_slots.slots[i].quantity < 1
							? 1
							: route_point->lower_ware_slots.slots[i].quantity
					);
				}
				if (nodeB[i][2] != -1) {
					d2_SetElementValue(nodeB[i][2], 0, value, d2_GetControlValue(nodeB[i][1]));
				}
			}
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				kind = 0;
				for (i = 0; i < 3; i++) {
					if (icons[i] != -1 && icons[i] == d2_CurrentElementId) {
						selected_ware_id = &route_point->upper_ware_slots.slots[i].ware_id;
						node = &nodeA[i][0];
						kind = 1;
					}
				}
				for (i = 0; i < 3; i++) {
					if (labels[i] != -1 && labels[i] == d2_CurrentElementId) {
						selected_ware_id = &route_point->lower_ware_slots.slots[i].ware_id;
						node = &nodeB[i][0];
						kind = 2;
					}
				}
				if (selected_ware_id != 0) {
					d2_SetFormControlsEnabled(h, 0);
					if (kind == 1) {
						n = *selected_ware_id;
						if (*types == 0x0a) {
							k = d2_ChooseRoutingGood((BUILDING_RECORD*) tbl, 1, n);
						}
						else {
							k = d2_ShowRoutingChooseGoodDialog(tbl, 1, n);
						}
						*selected_ware_id = k;
						if (n != k) {
							d2_DestroyElementTriple(node);
						}
					}
					else {
						*selected_ware_id = d2_RunChooseRoutingGoodDialog(rec, (D2_ROUTE_NODE*) d2_ActiveRouteListHead);
					}
					d2_SetFormControlsEnabled(h, 1);
					selected_ware_id = 0;
				}
				if (d2_CurrentElementId == selB) {
					k = d2_FindRadioSlotByValue((int) route_point);
					if (k != -1) {
						d2_ClearRoutePointSlot(k);
					}
					d2_ResetRouteRadioGroup();
					d2_BuildRadioGroupFromSlots();
					if (route_point == d2_ActiveRouteListHead) {
						d2_ActiveRouteListHead = route_point->next;
					}
					m_UnlinkAndFreeNode((char*) route_point);
					for (i = 0; i < 8; i++) {
						if (d2_RadioSlots[i].id != -1) {
							d2_ClearRoutePointSlot(i);
						}
					}
					d2_RouteRadioSlotCount = 0;
					d2_ResetRouteRadioGroup();
					route_point = d2_ActiveRouteListHead;
					while (route_point != 0) {
						d2_AddRoutePointMarker(ui_context, rec, (void*) d2_ActiveRouteListHead, (void*) route_point);
						route_point = route_point->next;
					}
					d2_SelectRadioGroup(d2_RouteRadioGroupId, 0);
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((int) d2_EditRoutePointDialog, 0x657c7) != 0);
	}
	if (route_point != 0) {
		for (i = 0; i < 3; i++) {
			if (nodeA[i][1] != -1) {
				route_point->upper_ware_slots.slots[i].quantity = d2_GetControlValue(nodeA[i][1]);
			}
		}
		for (i = 0; i < 3; i++) {
			if (nodeB[i][1] != -1) {
				route_point->lower_ware_slots.slots[i].quantity = d2_GetControlValue(nodeB[i][1]);
			}
		}
	}
	d2_DestroyForm(h);
	d2_SetFormControlsEnabled(ui_context[0], 1);
}
#if defined(REBREW_GOLD)
void cm_AppendCommandSyncField(int, int, int, char*);
void cm_SendSetObjektRoute(int, void*);
extern int d2_CityScrollMapDragEnabled;
void cm_AppendCommandSyncField(int, int, int, char*);
void cm_SendSetObjektRoute(int, void*);
void cm_SendClearObjektResources(int);
void d2_LayoutCenteredButtonRow(int, int, void*, int, int, int, int);
void d2_BuildCityScrollMap(void*);
#endif

/* ADDRESS: GOLD 0x004bf080 */
/* ADDRESS: GOLDTL 0x004bf8e0 */
/* ADDRESS: GOLDDETL 0x004ad460 */
/* ADDRESS: GOLDDE 0x004bf080 */
void d2_RunRoutingSettingsDialog(char* p, int* town)
{
	int ids[10];
	int ok;
	int clear;
	int flip;
	int dlg;
	int list;
	int i;

	dlg = d2_LoadForm(0, 0, "misc\\routing_settings");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x42e2));
	list = d2_GetWindowListItem(dlg, 2, 0);
	d2_SetForm(dlg, 4);
	io_AppendText((char*) (*(unsigned char*) (p + 0x33) + 0x42ec));
	d2_SetForm(dlg, 3);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		ids,
		3,
		(int) txt_TextTable.txt_TextEntries[d2_TEXT_ROUTE_POINT_CLOSE],
		(int) txt_TextTable.txt_TextEntries[d2_TEXT_ROUTE_CLEAR],
		(int) txt_TextTable.txt_TextEntries[d2_TEXT_ROUTE_SWITCH + *(unsigned char*) (p + 0x33)]
	);
	ok = ids[0];
	clear = ids[1];
	flip = ids[2];
	d2_SetControlText(flip, (int) txt_TextTable.txt_TextEntries[d2_TEXT_ROUTE_SWITCH + *(unsigned char*) (p + 0x33)]);
	d2_SetElementValue(list, 0, 4, *(unsigned char*) (p + 0x31));
	d2_SetValueGaugeFlags(list, 0x82);
	d2_SetValueGaugeStepLabels(
		list,
		5,
		(int) txt_TextTable.txt_TextEntries[d2_TEXT_ROUTE_GAUGE_STEPS],
		(int) txt_TextTable.txt_TextEntries[d2_TEXT_ROUTE_GAUGE_STEPS + 1],
		(int) txt_TextTable.txt_TextEntries[d2_TEXT_ROUTE_GAUGE_STEPS + 2],
		(int) txt_TextTable.txt_TextEntries[d2_TEXT_ROUTE_GAUGE_STEPS + 3],
		(int) txt_TextTable.txt_TextEntries[d2_TEXT_ROUTE_GAUGE_STEPS + 4]
	);
	while (main_RunFrameLoop((int) d2_RunRoutingSettingsDialog, 0x657c7) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 ||
			(d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == ok)) {
			d2_DialogCloseRequested = 1;
		}
		d2_SetForm(dlg, 4);
		io_AppendText((char*) (*(unsigned char*) (p + 0x33) + 0x42ec));
		d2_SetControlText(
			flip,
			(int) txt_TextTable.txt_TextEntries[d2_TEXT_ROUTE_SWITCH + *(unsigned char*) (p + 0x33)]
		);
		if (d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == clear) {
			if (d2_ActiveRouteListHead != 0) {
				rt_FreeRoutePoints((char*) d2_ActiveRouteListHead);
			}
			for (i = 0; i < 8; i++) {
				if (d2_RadioSlots[i].id != -1) {
					d2_ClearRoutePointSlot(i);
				}
			}
			d2_RouteRadioSlotCount = 0;
			d2_ResetRouteRadioGroup();
			d2_ActiveRouteListHead = rt_AllocRoutePoint(0);
			d2_ActiveRouteListHead->target_table_id = *(int*) (p + 0x1c);
			d2_ActiveRouteListHead->owner_entity_id = *(int*) (p + 2);
			d2_AddRoutePointMarker(town, p, (char*) d2_ActiveRouteListHead, (char*) d2_ActiveRouteListHead);
			d2_SelectRadioGroup(d2_RouteRadioGroupId, 0);
			d2_DialogCloseRequested = 2;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == flip) {
			unsigned char b;

			b = *(unsigned char*) (p + 0x33) == 0;
			cm_BeginPacketFieldDelta(p, *(int*) (p + 2));
			cm_AppendCommandSyncField(1, 1, (p + 0x33 - cm_AttrDeltaBase), &b);
			cm_SendSetAttribute();
		}
	}
	if (d2_GetControlValue(list) != *(unsigned char*) (p + 0x31)) {
		unsigned char b;

		b = d2_GetControlValue(list);
		cm_BeginPacketFieldDelta(p, *(int*) (p + 2));
		cm_AppendCommandSyncField(1, 1, (p + 0x31 - cm_AttrDeltaBase), &b);
		cm_SendSetAttribute();
	}
	d2_DestroyForm(dlg);
	io_ClearInputState();
}

/* ADDRESS: GOLDTL 0x004bfbc0 */
/* ADDRESS: GOLDDETL 0x004ad740 */
/* ADDRESS: GOLDDE 0x004bf360 */
void d2_UpdateRoutePointImage(D2_RADIO_SLOT* slot)
{
	int n;

	n = d2_FindLinkedRecordIndex((char*) d2_ActiveRouteListHead, (char*) slot->b);
	if (((D2_GUI_ITEM*) d2_GuiElementTable)[slot->id].f08 != n + d2_ROUTE_POINT_IMAGE_BASE) {
		d2_SetElementImage(slot->id, n + d2_ROUTE_POINT_IMAGE_BASE);
	}
}

/* ADDRESS: GOLD 0x004bf3b0 */
/* ADDRESS: GOLDDE 0x004bf3b0 */
/* ADDRESS: GOLDTL 0x004bfc10 */
/* ADDRESS: GOLDDETL 0x004ad790 */
void d2_UpdateAllRoutePointImages(void)
{
	D2_RADIO_SLOT* slot;

	for (slot = d2_RadioSlots; (int) slot < (int) (d2_RadioSlots + 8); slot++) {
		if (slot->id != -1) {
			d2_UpdateRoutePointImage(slot);
		}
	}
}

/* ADDRESS: GOLD 0x004bf3e0 */
/* ADDRESS: GOLDTL 0x004bfc40 */
/* ADDRESS: GOLDDETL 0x004ad7c0 */
/* ADDRESS: GOLDDE 0x004bf3e0 */
int d2_FindRadioSlotByValue(int value)
{
	int i;
	for (i = 0; i < 8; i++) {
		if (d2_RadioSlots[i].id != -1 && d2_RadioSlots[i].b == value) {
			return i;
		}
	}
	return -1;
}

/* d2_ClearRoutePointSlot: release the entry's handle and clear the pair. */
/* ADDRESS: GOLDTL 0x004bfc70 */
/* ADDRESS: GOLDDETL 0x004ad7f0 */
/* ADDRESS: GOLDDE 0x004bf410 */
void d2_ClearRoutePointSlot(int index)
{
	d2_DestroyElement(d2_RadioSlots[index].id);
	d2_RadioSlots[index].id = -1;
	d2_RadioSlots[index].b = 0;
}

/* ADDRESS: GOLDTL 0x004bfca0 */
/* ADDRESS: GOLDDETL 0x004ad820 */
/* ADDRESS: GOLDDE 0x004bf440 */
void d2_UpdateRouteMapControlStates(char* list, struct CITY_MAP_PANEL* panel)
{
	char* out[8];
	char** p;
	char* n;
	int i;

	for (i = 0; i < panel->count; i++) {
		if (panel->slots[i].obj != 0) {
			if (panel->slots[i].obj != d2_SelectedRoutePointObj) {
#ifdef REBREW_GOLD
				d2_GuiElementTable[panel->slots[i].id].flags |= 1;
				d2_GuiElementTable[panel->slots[i].id].f2c = 0;
#else
				*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[panel->slots[i].id].flags_1d0)) |= 1;
				*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[panel->slots[i].id].value_03c)) = 0;
#endif
			}
			else {
#ifdef REBREW_GOLD
				d2_GuiElementTable[panel->slots[i].id].flags &= ~1;
				d2_GuiElementTable[panel->slots[i].id].f2c = 1;
#else
				*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[panel->slots[i].id].flags_1d0)) &= ~1;
				*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[panel->slots[i].id].value_03c)) = 1;
#endif
			}
		}
	}
	n = list;
	if (n != 0) {
		p = out;
		do {
			for (i = 0; i < panel->count; i++) {
				if (panel->slots[i].obj != 0 && *(int*) (panel->slots[i].obj + 1) == *(int*) (n + 4)) {
#ifdef REBREW_GOLD
					d2_GuiElementTable[panel->slots[i].id].f2c = 1;
					d2_GuiElementTable[panel->slots[i].id].flags &= ~1;
#else
					*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[panel->slots[i].id].value_03c)) = 1;
					*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[panel->slots[i].id].flags_1d0)) &= ~1;
#endif
					*p++ = panel->slots[i].obj;
					break;
				}
			}
			n = *(char**) (n + 0x3c);
		} while (n != 0);
	}
}

/* ADDRESS: GOLDTL 0x004bfe00 */
/* ADDRESS: GOLD 0x004bf5b0 */
/* ADDRESS: GOLDDE 0x004bf5b0 */
/* ADDRESS: GOLDDETL 0x004ad980 */
void d2_RunTradeRouteEditor(char* obj)
{
	char town[0x27ac];
	int forms[9];
	char changed;

	char* p;
	int head;
	int i;
	int j;
	int n;
	int v;
	int form0, form1, form2;

	d2_SelectedRoutePointObj = 0;
	if (obj == 0) {
		return;
	}
	d2_ActiveRouteListHead = rt_CloneRoutePoints(*(void**) (obj + 0x29));
	memset(town + 0xc, 0, 0x50);
	p = *(char**) ((int) &txt_TextTable.txt_TextEntries[TXT_TRADE_ROUTE_DEFAULT_NAME]);
	*(int*) (town + 0x10) = 0x400;
	*(int*) (town + 0x1c) = 0;
	*(int*) (town + 0x18) = 0x40000001;
	*(int*) (town + 0x14) = 0xb07d7fb0;
	*(int*) (town + 0x4) = 0x10;
	*(int*) (town + 0x58) = 0x723;
	strcpy(town + 0x5c, p);
	d2_InitLandkarteDialog(town);
	d2_BuildCityScrollMap(town);
#ifdef REBREW_GOLD
	d2_RouteMapBackup = d2_CloneSurface((void*) d2_CityMapPreviewSurface);
#endif
	d2_RouteRadioSlotCount = 0;
	for (i = 0; i < 8; i++) {
		d2_RadioSlots[i].id = -1;
		d2_RadioSlots[i].b = 0;
	}
	if (d2_ActiveRouteListHead == 0) {
		changed = 1;
		cm_BeginPacketFieldDelta(obj, *(int*) (obj + 2));
		cm_AppendCommandSyncField(1, 1, (obj - cm_AttrDeltaBase) + 0x33, &changed);
		cm_SendSetAttribute();
		d2_ActiveRouteListHead = rt_AllocRoutePoint(0);
		d2_ActiveRouteListHead->target_table_id = *(int*) (obj + 0x1c);
		d2_ActiveRouteListHead->owner_entity_id = *(int*) (obj + 2);
		d2_AddRoutePointMarker((int*) town, obj, (void*) d2_ActiveRouteListHead, (void*) d2_ActiveRouteListHead);
		d2_SelectRadioGroup(d2_RouteRadioGroupId, 0);
		d2_SelectedRoutePointObj = 0;
	}
	else {
		p = (char*) d2_ActiveRouteListHead;
		while (p != 0) {
			d2_AddRoutePointMarker((int*) town, obj, (void*) d2_ActiveRouteListHead, p);
			p = (char*) ((ROUTING_NODE*) p)->next;
		}
	}
	d2_SetForm(*(int*) town, 2);
	n = *(int*) ((int) ((char*) &txt_TextTable.txt_TextEntries[TXT_TRADE_ROUTE_DEFAULT_NAME] + 0x14));
	j = *(int*) ((int) ((char*) &txt_TextTable.txt_TextEntries[TXT_TRADE_ROUTE_DEFAULT_NAME] + 0x10));
	i = *(int*) ((int) ((char*) &txt_TextTable.txt_TextEntries[TXT_TRADE_ROUTE_DEFAULT_NAME] + 0x0c));
	d2_LayoutCenteredButtonRow(d2_CurrentWindowId, 5, forms, 3, i, j, n);
	form0 = forms[0];
	form1 = forms[1];
	form2 = forms[2];
	while (main_RunFrameLoop((int) d2_RunTradeRouteEditor, 0x657c7) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		d2_CityScrollMapDragEnabled = (tp_d2_SelectedControl == 0);
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == form2) {
				d2_RunRoutingSettingsDialog(obj, (int*) town);
			}
			else if (d2_CurrentElementId == form0) {
				if (d2_RouteRadioGroupId != -1) {
					v = *(int*) (d2_RouteRadioGroupId * 35 * 4 + ADDR_102CBC8);
					if (v != -1) {
						d2_EditRoutePointDialog((ROUTING_NODE*) d2_RadioSlots[v].b, (int*) town);
					}
				}
			}
			else if (d2_CurrentElementId == form1 && d2_SelectedRoutePointObj != 0) {
				p = (char*) rt_AllocRoutePoint(d2_ActiveRouteListHead);
				*(int*) (p + 4) = *(int*) (d2_SelectedRoutePointObj + 1);
				*(int*) p = *(int*) (obj + 2);
				d2_AddRoutePointMarker((int*) town, obj, (void*) d2_ActiveRouteListHead, p);
				d2_SelectRadioGroup(d2_RouteRadioGroupId, d2_RouteRadioSlotCount - 1);
				d2_SelectedRoutePointObj = 0;
			}
		}
		d2_UpdateCityScrollMap(town);
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0 && d2_CurrentElementId != -1) {
			i = 0;
			n = *(int*) (town + 0x27a4);
			while (i < n) {
				if (*(int*) (town + 0xdc + i * 0x18) == d2_CurrentElementId) {
					d2_SelectedRoutePointObj = (char*) *(int*) (town + 0xdc + i * 0x18 + 4);
					for (j = 0; j < 8; j++) {
						v = d2_RadioSlots[j].b;
						if (v != 0 && (v = *(int*) (v + 4)) != -1 &&
							(int) d2_SelectedRoutePointObj == (int) gm_SearchTable67(v)) {
							d2_SelectRadioGroup(d2_RouteRadioGroupId, j);
							d2_SelectedRoutePointObj = 0;
						}
					}
					break;
				}
				i++;
			}
		}
		if (d2_SelectedRoutePointObj != 0) {
			d2_SetElementEnabled(form1, 1);
			d2_SetElementEnabled(form0, 0);
		}
		else {
			d2_SetElementEnabled(form1, 0);
			d2_SetElementEnabled(form0, 1);
		}
		d2_UpdateRouteMapControlStates((void*) d2_ActiveRouteListHead, (struct CITY_MAP_PANEL*) town);
		d2_UpdateAllRoutePointImages();
		d2_PollRadioSlots();
	}
	head = (int) d2_ActiveRouteListHead;
	if (rt_CountRoutePoints((void*) head) > 1) {
		cm_SendSetObjektRoute((int) obj, (void*) head);
	}
	else {
		changed = 0;
		cm_SendClearObjektResources((int) obj);
		cm_BeginPacketFieldDelta(obj, *(int*) (obj + 2));
		cm_AppendCommandSyncField(1, 1, (obj - cm_AttrDeltaBase) + 0x33, &changed);
		cm_SendSetAttribute();
	}
#ifdef REBREW_GOLD
	d2_DestroyControlPanel(town);
	{
		void* backup;

		backup = d2_RouteMapBackup;
		if (backup != 0) {
			d2_BlitSurfaceToSurface(
				0,
				0,
				((int*) d2_CityMapPreviewSurface)[1],
				((int*) d2_CityMapPreviewSurface)[2],
				backup,
				0,
				0,
				(void*) d2_CityMapPreviewSurface
			);
			d2_ReleaseSurface(d2_RouteMapBackup);
			d2_RouteMapBackup = 0;
		}
	}
#else
	d2_DestroyMapDialog((int*) town);
#endif
	if (d2_RouteRadioGroupId != -1) {
		d2_ClearRadioGroup(d2_RouteRadioGroupId);
		d2_RouteRadioGroupId = -1;
	}
	rt_FreeRoutePoints((void*) d2_ActiveRouteListHead);
}

/* ADDRESS: GOLDTL 0x004c0240 */
/* ADDRESS: GOLDDETL 0x004addc0 */
/* ADDRESS: GOLDDE 0x004bfa40 */
void he_UnloadTransportCargoAtStop(OBJECT_INSTANCE* transport, int town_index)
{
	char* route_cursor;
	char* building_prototype;
	char* transport_owner;
	BUILDING_RECORD* stop_building;
	char* destination_container;
	char* cargo_item;
	int available_quantity;
	int fitting_quantity;
	int orders_remaining;
	int unit_price;
	Slots building_stock;
	Slots transport_inventory;

	if (transport->route_points.s32 == 0) {
		return;
	}
	route_cursor = (char*) ((int* (*)(int, int) ) gm_GetChainNodeAtIndex)(
		transport->route_points.s32,
		transport->transport_route_index.s32
	);
	stop_building = gm_SearchTable67(*(int*) (route_cursor + 4));
	if (stop_building == 0) {
		return;
	}
	building_prototype = (char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[stop_building->type.u8];
	if ((((char) (((BUILDING_PROTOTYPE*) building_prototype)->category)) != 0xa &&
		 ((char) (((BUILDING_PROTOTYPE*) building_prototype)->category)) != 0x1c) &&
		gm_CollectBuildingStock((char*) stop_building, &building_stock, 0) == 0) {
		return;
	}
	transport_owner = (char*) gm_ResolveParentEntity((short*) transport);
	if (gm_CalcEntityInventoryStats((char*) transport, &transport_inventory) == 0) {
		return;
	}
	route_cursor += 0x20;
	for (orders_remaining = 3; orders_remaining != 0; orders_remaining--) {
		if (*(int*) route_cursor != 0) {
			if (((char) (((BUILDING_PROTOTYPE*) building_prototype)->category)) == 0xa) {
				destination_container = gm_FindCityItemHolder(*(int*) route_cursor);
			}
			else if (((char) (((BUILDING_PROTOTYPE*) building_prototype)->category)) == 0x1c) {
				destination_container = gm_QueryEntities(stop_building->object_list_head.s32, 2, 0, 0x1db, 6);
			}
			else {
				destination_container = building_stock.obj;
			}
			cargo_item = gm_QueryEntities(*(int*) (transport_inventory.obj + 0x14), 1, 0, *(int*) route_cursor);
			if (cargo_item != 0) {
				available_quantity = *(int*) (route_cursor + 4);
				if (!(available_quantity < gm_GetMsgField(transport_inventory.obj, cargo_item))) {
					available_quantity = gm_GetMsgField(transport_inventory.obj, cargo_item);
				}
				fitting_quantity = gm_eval_SlotVoll(destination_container, *(int*) route_cursor, available_quantity);
				if (fitting_quantity > 0) {
					unit_price = 0;
					if (stop_building->slot_index.u16 != ((ENTITY_SLOT*) transport_owner)->entity_index.u16) {
						if (((char) (((BUILDING_PROTOTYPE*) building_prototype)->category)) == 0xa) {
							unit_price =
								(gm_GetSeasonPrice(((OBJECT_INSTANCE*) cargo_item)->type.u16, gm_ActiveTownIndex) *
								 1.1f);
						}
						else {
							unit_price =
								(gm_GetSeasonPrice(((OBJECT_INSTANCE*) cargo_item)->type.u16, gm_ActiveTownIndex) *
								 stop_building->trade_price_multiplier.f32);
						}
					}
					if (((int (*)(char*, int)) gm_GetSeasonTreasury)(transport_owner, town_index) >=
						unit_price * fitting_quantity) {
						cm_SendSellObjekt(
							*(int*) (destination_container + 2),
							*(int*) (transport_inventory.obj + 2),
							*(int*) route_cursor,
							fitting_quantity,
							town_index,
							unit_price
						);
					}
				}
			}
		}
		route_cursor += 8;
	}
}

/* ADDRESS: GOLD 0x004bfc60 */
/* ADDRESS: GOLDTL 0x004c0460 */
/* ADDRESS: GOLDDETL 0x004adfe0 */
/* ADDRESS: GOLDDE 0x004bfc60 */
void he_BuyTransportCargoAtStop(OBJECT_INSTANCE* transport, char town_index)
{
	int* cargo_order;
	BUILDING_RECORD* stop_building;
	char* transport_owner;
	int orders_remaining;
	BUILDING_PROTOTYPE* building_prototype;
	Slots building_stock = {0};
	Slots transport_inventory = {0};
	char name[0x80];
	char text[0x400];
	char* stock_container;
	char* stock_item;
	int available_quantity;
	int fitting_quantity;
	int unit_price;
	int* route_stop;

	if (transport->route_points.s32 == 0) {
		return;
	}
	route_stop = ((int* (*)(int, int) )
					  gm_GetChainNodeAtIndex)(transport->route_points.s32, transport->transport_route_index.s32);
	transport_owner = (char*) gm_ResolveParentEntity((short*) transport);
	stop_building = gm_SearchTable67(route_stop[1]);
	if (stop_building == 0) {
		return;
	}
	building_prototype = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[stop_building->type.u8];
	if (building_prototype->category != 10 && building_prototype->category != 0x1c) {
		if (gm_CollectBuildingStock((char*) stop_building, &building_stock, 0) == 0) {
			return;
		}
	}
	if (gm_CalcEntityInventoryStats((char*) transport, &transport_inventory) == 0) {
		return;
	}
	for (orders_remaining = 3, cargo_order = route_stop + 2; orders_remaining != 0;
		 orders_remaining--, cargo_order += 2) {
		if (cargo_order[0] == 0) {
			continue;
		}
		unit_price = 0;
		if (building_prototype->category == 10) {
			stock_container = gm_FindCityItemHolder(cargo_order[0]);
		}
		else if (building_prototype->category == 0x1c) {
			stock_container = gm_QueryEntities(stop_building->object_list_head.s32, 2, 0, 0x1dc, 6);
		}
		else {
			stock_container = building_stock.obj;
		}
		stock_item = gm_QueryEntities(*(int*) (stock_container + 0x14), 1, 0, cargo_order[0]);
		if (stock_item == 0) {
			continue;
		}
		available_quantity = cargo_order[1];
		if (available_quantity >= gm_GetMsgField(stock_container, stock_item)) {
			available_quantity = gm_GetMsgField(stock_container, stock_item);
		}
		fitting_quantity = gm_eval_SlotVoll(transport_inventory.obj, cargo_order[0], available_quantity);
		if (stop_building->slot_index.s16 != ((ENTITY_SLOT*) transport_owner)->entity_index.s16) {
			if (building_prototype->category == 10) {
				unit_price = (gm_GetSeasonPrice(((OBJECT_INSTANCE*) stock_item)->type.u16, gm_ActiveTownIndex) * 1.1f);
			}
			else if (building_prototype->category == 0x1c) {
				unit_price =
					(gm_GetSeasonPrice(((OBJECT_INSTANCE*) stock_item)->type.u16, stop_building->f_65.c) * 1.1f);
			}
			else {
				unit_price =
					(gm_GetSeasonPrice(((OBJECT_INSTANCE*) stock_item)->type.u16, gm_ActiveTownIndex) *
					 stop_building->trade_price_multiplier.f32);
			}
		}
		if (fitting_quantity > 0) {
			if (gm_GetSeasonTreasury((short*) transport_owner, town_index) < fitting_quantity * unit_price) {
				txt_GetCitySelectInfo(gm_TownBaseBlock.gm_TownTable + town_index * 756, name);
				io_FormatTextBuffer(text, 0x42f0, name, 0xc14, name, town_index);
				he_PostEntityMessage(((ENTITY_SLOT*) transport_owner)->entity_id.s32, -1, text, 0, 0x5ef, "");
			}
			cm_SendSellObjekt(
				*(int*) (transport_inventory.obj + 2),
				*(int*) (stock_container + 2),
				cargo_order[0],
				fitting_quantity,
				town_index,
				unit_price
			);
		}
	}
}

/* ADDRESS: GOLD 0x004bff40 */
/* ADDRESS: GOLDTL 0x004c0740 */
/* ADDRESS: GOLDDETL 0x004ae2c0 */
/* ADDRESS: GOLDDE 0x004bff40 */
int ls_SaveRoutes(void* stream)
{
	int count;
	OBJECT_INSTANCE* owner;
	ROUTING_NODE* point;

	count = 0;
	for (owner = (OBJECT_INSTANCE*) gm_QueryEntities(0, 2, 7, 4, 0x1d); owner != 0; owner = gm_NextEntityQueryMatch()) {
		if (owner->route_points.p != 0) {
			count += rt_CountRoutePoints(owner->route_points.p);
		}
	}
	if (!(vfs_fwrite(&count, 4, 1, stream) > 0)) {
		return 0;
	}
	for (owner = (OBJECT_INSTANCE*) gm_QueryEntities(0, 2, 7, 4, 0x1d); owner != 0; owner = gm_NextEntityQueryMatch()) {
		if (owner->route_points.p != 0) {
			for (point = (ROUTING_NODE*) owner->route_points.p; point != 0; point = point->next) {
				if (!(vfs_fwrite(&point->owner_entity_id, 4, 1, stream) > 0)) {
					return 0;
				}
				if (!(vfs_fwrite(&point->target_table_id, 4, 1, stream) > 0)) {
					return 0;
				}
				if (!(vfs_fwrite(&point->upper_ware_slots, sizeof(point->upper_ware_slots), 1, stream) > 0)) {
					return 0;
				}
				if (!(vfs_fwrite(&point->lower_ware_slots, sizeof(point->lower_ware_slots), 1, stream) > 0)) {
					return 0;
				}
			}
		}
	}
	return 1;
}

/* Reads a table of 0x40-byte records and appends each record to its owner list. */
/* ADDRESS: GOLD 0x004c0040 */
/* ADDRESS: GOLDTL 0x004c0840 */
/* ADDRESS: GOLDDETL 0x004ae3c0 */
/* ADDRESS: GOLDDE 0x004c0040 */
int ls_LoadRoutePoints(int streamHandle)
{
	LS_SAVED_ROUTE_POINT* routeRecord;
	LS_SAVED_ROUTE_POINT* savedRouteRecords;
	OBJECT_INSTANCE* ownerEntity;
	ROUTING_NODE* routePointNode;
	int fileHandle;
	int recordIndex;
	int recordCount;

	fileHandle = streamHandle;
	if (ls_ReadVfsDataChecked(&recordCount, 4, 1, fileHandle) == 0) {
		return 0;
	}
	savedRouteRecords = m_alloc(recordCount * sizeof(LS_SAVED_ROUTE_POINT), "rt_load");
	for (recordIndex = 0; recordIndex < recordCount; recordIndex++) {
		if (ls_ReadVfsDataChecked(&savedRouteRecords[recordIndex].owner_entity_id, 4, 1, fileHandle) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&savedRouteRecords[recordIndex].target_table_id, 4, 1, fileHandle) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&savedRouteRecords[recordIndex].upper_ware_slots, 0x18, 1, fileHandle) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&savedRouteRecords[recordIndex].lower_ware_slots, 0x18, 1, fileHandle) == 0) {
			return 0;
		}
	}
	recordIndex = 0;
	while (recordIndex < recordCount) {
		routeRecord = &savedRouteRecords[recordIndex];
		ownerEntity = (OBJECT_INSTANCE*) gm_FindRecordById(routeRecord->owner_entity_id);
		ownerEntity->route_points.s32 = 0;
		do {
			routePointNode = rt_AllocRoutePoint((ROUTING_NODE*) ownerEntity->route_points.s32);
			if (ownerEntity->route_points.s32 == 0) {
				ownerEntity->route_points.s32 = (int) routePointNode;
			}
			routePointNode->target_table_id = routeRecord->target_table_id;
			routePointNode->owner_entity_id = routeRecord->owner_entity_id;
			routePointNode->upper_ware_slots = routeRecord->upper_ware_slots;
			routePointNode->lower_ware_slots = routeRecord->lower_ware_slots;
			recordIndex++;
			if (recordIndex < recordCount) {
				routeRecord = &savedRouteRecords[recordIndex];
			}
			else {
				routeRecord = 0;
			}
		} while (routeRecord != 0 && ownerEntity->entity_id.s32 == routeRecord->owner_entity_id);
	}
	m_FreeTracked(savedRouteRecords);
	return 1;
}
