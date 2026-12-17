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
void d2_SetGroupVisibility(int, int);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
int d2_GetControlValue(int);
void d2_SetElementEnabled(int, int);
void d2_SetForm(int, int);
int d2_GetFormWindow(int, int);
int d2_AddElementToWindow(int, int, int, int);
void d2_SelectRadioGroup(int, int);
int io_AppendText(char*, ...);
void d2_CreateButtonRow(int, int, int*, int, ...);
char* gm_QueryEntities(int, int, int, ...);
int gm_GetStorageSlotCapacity(int, int);
void d2_SetElementValue(int, ...);
int main_RunFrameLoop(void*, int);
int d2_CreateRouteWareSlot(unsigned short*, int, int, int, int, int, int, int*);
void d2_DestroyElementTriple(int*);
void d2_ResetElementTriple(char*);
int m_UnlinkAndFreeNode(char*);
int rt_CountRoutePoints(char*);
void d2_ResetRouteRadioGroup(void);
void d2_BuildRadioGroupFromSlots(void);
void d2_AddRoutePointMarker(int*, char*, int, int);
int d2_RunChooseRoutingGoodDialog(char*, int);
unsigned int d2_ShowRoutingChooseGoodDialog(char*, int, unsigned int);
unsigned int d2_ChooseRoutingGood(char*, int, unsigned int);
void d2_ClearRoutePointSlot(int);
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
int d2_GetWindowChildByIndex(int, int);
void d2_SetFormVisible(int, int);
void d2_ClearRouteMarkerSlot(int);
#define POINT_FORM_WINDOW d2_GetWindowChildByIndex
#define POINT_VISIBILITY d2_SetFormVisible
#define POINT_CLEAR_SLOT d2_ClearRouteMarkerSlot
#define POINT_CLEAR_GROUP d2_ClearRouteMarkerGroup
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
void d2_EditRoutePointDialog(ROUTING_NODE* route_point, int* ui_context)
{
	int counts[3] = {1, 2, 3};
	int icons[3];
	int iconTypes[3][3];
	int labels[3];
	int nodeA[3][3];
	int nodeB[3][3];
	int ids[8];
	int currentId;
	int enabled;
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
	icons[0] = -1;
	value = gm_GetStorageSlotCapacity((int) item, 0);
	icons[1] = -1;
	icons[2] = -1;
	labels[0] = -1;
	labels[1] = -1;
	labels[2] = -1;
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
			enabled = 1;
			if (d2_ActiveRouteListHead != 0 && selB != -1 && rt_CountRoutePoints((char*) d2_ActiveRouteListHead) <= 1) {
				enabled = 0;
			}
			d2_SetElementEnabled(selB, enabled);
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
				currentId = d2_CurrentElementId;
				for (i = 0; i < 3; i++) {
					if (icons[i] != -1 && icons[i] == currentId) {
						selected_ware_id = &route_point->upper_ware_slots.slots[i].ware_id;
						node = &nodeA[i][0];
						kind = 1;
					}
				}
				for (i = 0; i < 3; i++) {
					if (labels[i] != -1 && labels[i] == currentId) {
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
						d2_AddRoutePointMarker(ui_context, rec, (int) d2_ActiveRouteListHead, (int) route_point);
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
