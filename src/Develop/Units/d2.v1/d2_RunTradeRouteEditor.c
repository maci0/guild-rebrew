#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_radio_slot.h"
#include "Develop/Units/d2.v1/d2_route_state.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern int d2_CityScrollMapDragEnabled;
extern char* d2_SelectedRoutePointObj;
#include <stdio.h>
#include <string.h>
extern int* d2_RouteMapBackup;
extern int d2_RadioGroupItems[1];

void rt_FreeRoutePoints(void*);
void d2_AddRoutePointMarker(void*, void*, void*, void*);
void d2_PollRadioSlots(void);
void d2_RunRoutingSettingsDialog(void*, void*);
void d2_UpdateAllRoutePointImages(void);
void d2_UpdateRouteMapControlStates(void*, void*);
void d2_ClearRadioGroup(int);
void d2_SelectRadioGroup(int, int);
void d2_SetElementEnabled(int, int);
void d2_SetForm(int, int);
void cm_AppendCommandSyncField(int, int, int, char*);
void cm_SendSetObjektRoute(int, void*);
void cm_SendClearObjektResources(int);
void d2_LayoutCenteredButtonRow(int, int, void*, int, int, int, int);
int main_RunFrameLoop(void*, int);
void d2_BuildCityScrollMap(void*);
int d2_InitLandkarteDialog(void*);
void d2_UpdateCityScrollMap(void*);
void d2_DestroyMapDialog(int*);
int gm_GetStorageSlotCapacity(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
int d2_AddWindowField(int, int, int, int, int);
void d2_SetElementFont(int, int);
int d2_CreateRadioGroup(int n, ...);

#include "Develop/Units/vfs/txt_text_ids.h"
#define ADDR_14B5E84 ((int) &txt_TextEntries[TXT_TRADE_ROUTE_DEFAULT_NAME])
#define ADDR_14B5E90 ((int) ((char*) &txt_TextEntries[TXT_TRADE_ROUTE_DEFAULT_NAME] + 0x0c))
#define ADDR_14B5E94 ((int) ((char*) &txt_TextEntries[TXT_TRADE_ROUTE_DEFAULT_NAME] + 0x10))
#define ADDR_14B5E98 ((int) ((char*) &txt_TextEntries[TXT_TRADE_ROUTE_DEFAULT_NAME] + 0x14))
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x4ad980: paired native operands (D18) */
#define ADDR_102CBC8 ((int) d2_RadioGroups + 0x8)
#else
#define ADDR_102CBC8 ((int) d2_RadioGroupItems)
#endif
/* Unlink a node from the chain at 0x38 and 0x3c and free it; returns 1. */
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

/* ADDRESS: GOLDTL 0x004bf000 */
/* ADDRESS: GOLDDETL 0x004acb80 */
/* ADDRESS: GOLDDE 0x004be790 */
int d2_CreateRouteWareSlot(unsigned short* a1, int a2, int a3, int col, int x, int y, int layer, int* out)
{
	int tbl[3][3] = {{0x51, 0, 0}, {0x30, 0x71, 0}, {0x11, 0x52, 0x93}};
	int k;
	int r;
	int id;
	int px;
	int py;

	k = gm_GetStorageSlotCapacity(a2, a3);
	px = tbl[*a1 - 0x134][col] + x + 0x6e;
	py = y + 0x22;
	r = d2_AddWindowValueGauge(px - 8, py - 5, 0x2f, 0, k, 0x6a, 0x2d, layer);
	id = d2_AddWindowField(px, py, a3 + 0xdf, 0x8a, layer);
	d2_SetElementFont(id, 0x54);
	out[0] = -1;
	out[1] = id;
	out[2] = r;
#if defined(REBREW_GOLD)
	((D2_CONTROL_GOLD*) d2_Controls)[id].flags_1c0 = 0x22;
	((D2_CONTROL_GOLD*) d2_Controls)[id].value_1cc = 4;
	((D2_CONTROL_GOLD*) d2_Controls)[id].value_1d0 = 0xf;
	sprintf(
		((char*) &((D2_CONTROL_GOLD*) d2_Controls)[id] + 0xbc),
		"%s",
		((char**) &txt_TextEntries[TXT_OBJEKT_NAMES])[a3 * 2]
	);
#else
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].flags_1d0)) = 0x22;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].value_1dc)) = 4;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].value_1e0)) = 0xf;
	sprintf(
		((char*) &((D2_CONTROL_TL*) d2_Controls)[id] + 0x0cc),
		"%s",
		((char**) &txt_TextEntries[TXT_OBJEKT_NAMES])[a3 * 2]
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

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_radio_slot.h"
#include "Develop/Units/d2.v1/d2_route_state.h"
#include "Develop/Units/vfs/txt_text_entries.h" /* NOLINT(readability-duplicate-include): MSVC needs the text table declaration. */
#ifdef REBREW_GOLD
#define BUILDING_PROTOTYPE_ENTITY_CHAR
#endif
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"

/* Inferred text-resource roles; indices agree in all three clients. */
enum {
	d2_TEXT_ROUTE_POINT_UPPER_LABEL = 17114,
	d2_TEXT_ROUTE_POINT_LOWER_LABEL = 17115,
	d2_TEXT_ROUTE_POINT_CLOSE = 17119,
	d2_TEXT_ROUTE_POINT_REMOVE = 17121
};

void* gm_SearchTable67(int);
char* gm_FindRecordById(int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
int d2_GetControlValue(int);
int d2_AddElementToWindow(int, int, int, int);
int io_AppendText(char*, ...);
void d2_CreateButtonRow(int, int, int*, int, ...);
char* gm_QueryEntities(int, int, int, ...);
void d2_SetElementValue(int, ...);
int d2_RunChooseRoutingGoodDialog(char*, int);
unsigned int d2_ShowRoutingChooseGoodDialog(char*, int, unsigned int);
unsigned int d2_ChooseRoutingGood(char*, int, unsigned int);
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
#define POINT_FORM_WINDOW d2_GetFormWindow
#define POINT_VISIBILITY d2_SetGroupVisibility
#define POINT_CLEAR_SLOT d2_ClearRoutePointSlot
#define POINT_CLEAR_GROUP d2_ResetRouteRadioGroup
#define POINT_BUILDING_TABLE g_entity_type_table
#define POINT_FIELD(index, field, offset) (*(int*) ((char*) &d2_Controls[index] + (offset)))
#define POINT_WIDTH(index) (*(unsigned short*) &d2_Controls[index].w)
#else
#define POINT_BUILDING_TABLE lpGebaeudePROT
#define POINT_FORM_WINDOW d2_GetFormWindow
#define POINT_VISIBILITY d2_SetGroupVisibility
#define POINT_CLEAR_SLOT d2_ClearRoutePointSlot
#define POINT_CLEAR_GROUP d2_ResetRouteRadioGroup
#define POINT_FIELD(index, field, offset) (((D2_CONTROL_TL*) d2_Controls)[index].field)
#define POINT_WIDTH(index) (((D2_CONTROL_TL*) d2_Controls)[index].width)
#endif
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
	POINT_VISIBILITY(ui_context[0], 0);
	types = (char*) &((BUILDING_PROTOTYPE*) POINT_BUILDING_TABLE)[*(unsigned char*) tbl];
	h = d2_LoadForm(0, 0, "misc/routing_edit_point");
	d2_CenterDialogWindows(h);
	first = POINT_FORM_WINDOW(h, 2);
	POINT_FORM_WINDOW(h, 1);
	d2_SetForm(h, 1);
	io_AppendText("$Z%2N3$A%1G", *(unsigned short*) (tbl + 0x27), tbl);
	d2_SetForm(h, 3);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		ids,
		2,
		txt_TextEntries[d2_TEXT_ROUTE_POINT_CLOSE],
		txt_TextEntries[d2_TEXT_ROUTE_POINT_REMOVE]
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
	i = d2_ShowTxt(0x6e, 2, txt_TextEntries[d2_TEXT_ROUTE_POINT_UPPER_LABEL], first);
	POINT_FIELD(i, value_06c, 0x5c) = 1;
	POINT_WIDTH(i) = 0xcd;
	d2_AddElementToWindow(0x6e, 0x88, *(unsigned short*) rec + 0x4ae, first);
	i = d2_ShowTxt(0x6e, 0x70, txt_TextEntries[d2_TEXT_ROUTE_POINT_LOWER_LABEL], first);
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
	if (main_RunFrameLoop(d2_EditRoutePointDialog, 0x657c7) != 0) {
		do {
			if (io_RightButtonReleased != 0 || (d2_DialogButtonAction != -1 && d2_CurrentElementId == selA)) {
				d2_DialogCloseRequested = 1;
			}
			if (d2_ActiveRouteListHead != 0 && selB != -1 && rt_CountRoutePoints((char*) d2_ActiveRouteListHead) <= 1) {
				d2_SetElementEnabled(selB, 0);
			}
			else {
				d2_SetElementEnabled(selB, 1);
			}
			for (i = 0; i < 3; i++) {
				n = nodeA[i][1];
				if (n == -1 && route_point->upper_ware_slots.slots[i].ware_id != 0) {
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
					k = route_point->upper_ware_slots.slots[i].quantity < 1
							? 1
							: route_point->upper_ware_slots.slots[i].quantity;
					n = nodeA[i][1];
					d2_SetElementValue(n, 1, value, k);
				}
				if (nodeA[i][2] != -1) {
					d2_SetElementValue(nodeA[i][2], 0, value, d2_GetControlValue(n));
				}
			}
			for (i = 0; i < 3; i++) {
				n = nodeB[i][1];
				if (n == -1 && route_point->lower_ware_slots.slots[i].ware_id != 0) {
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
					k = route_point->lower_ware_slots.slots[i].quantity < 1
							? 1
							: route_point->lower_ware_slots.slots[i].quantity;
					n = nodeB[i][1];
					d2_SetElementValue(n, 1, value, k);
				}
				if (nodeB[i][2] != -1) {
					d2_SetElementValue(nodeB[i][2], 0, value, d2_GetControlValue(n));
				}
			}
			if (d2_DialogButtonAction != -1) {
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
					POINT_VISIBILITY(h, 0);
					if (kind == 1) {
						n = *selected_ware_id;
						if (*types == 0x0a) {
							k = d2_ChooseRoutingGood(tbl, 1, n);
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
						*selected_ware_id = d2_RunChooseRoutingGoodDialog(rec, (int) d2_ActiveRouteListHead);
					}
					POINT_VISIBILITY(h, 1);
					selected_ware_id = 0;
				}
				if (d2_CurrentElementId == selB) {
					k = d2_FindRadioSlotByValue((int) route_point);
					if (k != -1) {
						POINT_CLEAR_SLOT(k);
					}
					POINT_CLEAR_GROUP();
					d2_BuildRadioGroupFromSlots();
					if (route_point == d2_ActiveRouteListHead) {
						d2_ActiveRouteListHead = route_point->next;
					}
					m_UnlinkAndFreeNode((char*) route_point);
					for (i = 0; i < 8; i++) {
						if (d2_RadioSlots[i].id != -1) {
							POINT_CLEAR_SLOT(i);
						}
					}
					d2_RouteRadioSlotCount = 0;
					POINT_CLEAR_GROUP();
					route_point = d2_ActiveRouteListHead;
					while (route_point != 0) {
						d2_AddRoutePointMarker(ui_context, rec, (void*) d2_ActiveRouteListHead, (void*) route_point);
						route_point = route_point->next;
					}
					d2_SelectRadioGroup(d2_RouteRadioGroupId, 0);
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop(d2_EditRoutePointDialog, 0x657c7) != 0);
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
	POINT_VISIBILITY(ui_context[0], 1);
}
unsigned char _dpad_772908[1032];

#ifdef REBREW_GOLD
/* Copy of the city map preview, restored when the editor closes. */
#define ROUTE_MAP_BACKUP (d2_RouteMapBackup)
extern int* d2_CityMapPreviewSurface;
int* d2_CloneSurface(int* surface);
void d2_ReleaseSurface(int* surface);
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int* src, int dst_x, int dst_y, int* dst);
void d2_UpdateActiveSlotImages(void);
void d2_DestroyControlPanel(void* dialog);
#endif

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
	p = *(char**) ADDR_14B5E84;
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
	ROUTE_MAP_BACKUP = d2_CloneSurface((void*) d2_CityMapPreviewSurface);
#endif
	d2_RouteRadioSlotCount = 0;
	for (i = 0; i < 8; i++) {
		d2_RadioSlots[i].id = -1;
		d2_RadioSlots[i].b = 0;
	}
	if (d2_ActiveRouteListHead == 0) {
		changed = 1;
		cm_BeginPacketFieldDelta(obj, *(int*) (obj + 2));
		cm_AppendCommandSyncField(1, 1, (obj - cm_PacketDeltaBase) + 0x33, &changed);
		cm_SendSetAttribute();
		d2_ActiveRouteListHead = (ROUTING_NODE*) rt_AllocRoutePoint(0);
		d2_ActiveRouteListHead->target_table_id = *(int*) (obj + 0x1c);
		d2_ActiveRouteListHead->owner_entity_id = *(int*) (obj + 2);
		d2_AddRoutePointMarker(town, obj, (void*) d2_ActiveRouteListHead, (void*) d2_ActiveRouteListHead);
		d2_SelectRadioGroup(d2_RouteRadioGroupId, 0);
		d2_SelectedRoutePointObj = 0;
	}
	else {
		p = (char*) d2_ActiveRouteListHead;
		while (p != 0) {
			d2_AddRoutePointMarker(town, obj, (void*) d2_ActiveRouteListHead, p);
			p = (char*) ((ROUTING_NODE*) p)->next;
		}
	}
	d2_SetForm(*(int*) town, 2);
	n = *(int*) ADDR_14B5E98;
	j = *(int*) ADDR_14B5E94;
	i = *(int*) ADDR_14B5E90;
	d2_LayoutCenteredButtonRow(d2_CurrentWindowId, 5, forms, 3, i, j, n);
	form0 = forms[0];
	form1 = forms[1];
	form2 = forms[2];
	while (main_RunFrameLoop((void*) d2_RunTradeRouteEditor, 0x657c7) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		d2_CityScrollMapDragEnabled = (tp_d2_SelectedControl == 0);
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == form2) {
				d2_RunRoutingSettingsDialog(obj, town);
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
				d2_AddRoutePointMarker(town, obj, (void*) d2_ActiveRouteListHead, p);
				d2_SelectRadioGroup(d2_RouteRadioGroupId, d2_RouteRadioSlotCount - 1);
				d2_SelectedRoutePointObj = 0;
			}
		}
		d2_UpdateCityScrollMap(town);
		if (io_LeftButtonPressed != 0 && d2_CurrentElementId != -1) {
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
		d2_UpdateRouteMapControlStates((void*) d2_ActiveRouteListHead, town);
#ifdef REBREW_GOLD
		d2_UpdateActiveSlotImages();
#else
		d2_UpdateAllRoutePointImages();
#endif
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
		cm_AppendCommandSyncField(1, 1, (obj - cm_PacketDeltaBase) + 0x33, &changed);
		cm_SendSetAttribute();
	}
#ifdef REBREW_GOLD
	d2_DestroyControlPanel(town);
	{
		void* backup;

		backup = (void*) ROUTE_MAP_BACKUP;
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
			d2_ReleaseSurface(ROUTE_MAP_BACKUP);
			ROUTE_MAP_BACKUP = 0;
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
