#include "Develop/Units/d2.v1/d2_route_state.h"
#include "Develop/Units/d2.v1/d2_radio_slot.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_CityScrollMapDragEnabled;
extern char* d2_SelectedRoutePointObj;
#include <string.h>

void *rt_CloneRoutePoints(void *);
void *rt_AllocRoutePoint(void *);
int rt_CountRoutePoints(void *);
void rt_FreeRoutePoints(void *);
void d2_AddRoutePointMarker(void *, void *, void *, void *);
void d2_PollRadioSlots(void);
void d2_EditRoutePointDialog(int, void *);
void d2_RunRoutingSettingsDialog(void *, void *);
void d2_UpdateAllRoutePointImages(void);
void d2_UpdateRouteMapControlStates(void *, void *);
int d2_ClearRadioGroup(int);
void d2_SelectRadioGroup(int, int);
void d2_SetElementEnabled(int, int);
void d2_SetForm(int, int);
void cm_AppendCommandSyncField(int, int, int, char *);
void cm_SendSetObjektRoute(int, void *);
void cm_SendClearObjektResources(int);
int gm_SearchTable67(int);
void d2_LayoutCenteredButtonRow(int, int, void *, int, int, int, int);
int main_RunFrameLoop(void *, int);
void d2_BuildCityScrollMap(void *);
int d2_InitLandkarteDialog(void *);
void d2_UpdateCityScrollMap(void *);
void d2_DestroyMapDialog(void *);

#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x4ad980: paired native operands (D18) */
#define ADDR_102CBC8 0xfd2028
#define ADDR_14B5E84 0x145ade4
#define ADDR_14B5E90 0x145adf0
#define ADDR_14B5E94 0x145adf4
#define ADDR_14B5E98 0x145adf8
#else
#define ADDR_102CBC8 0x102cbc8
#define ADDR_14B5E84 0x14b5e84
#define ADDR_14B5E90 0x14b5e90
#define ADDR_14B5E94 0x14b5e94
#define ADDR_14B5E98 0x14b5e98
#endif
/* ADDRESS: GOLDTL 0x004bfe00 */
/* ADDRESS: GOLDDE 0x004ad980 */
int d2_RunTradeRouteEditor(char* obj)
{
	char town[0x27ac];
	int forms[9];
	char changed;

	char* p;
	char* q;
	char c;
	int* slot;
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
	*(int*) (town + 0x10) = 0x400;
	*(int*) (town + 0x1c) = 0;
	*(int*) (town + 0x18) = 0x40000001;
	*(int*) (town + 0x14) = 0xb07d7fb0;
	*(int*) (town + 0x4) = 0x10;
	*(int*) (town + 0x58) = 0x723;
	q = *(char**) ADDR_14B5E84;
	p = (char*) ((int) (town + 0x5c) - (int) q);
	do {
		c = *q;
		*(p + (int) q) = c;
		q++;
	} while (c != 0);
	d2_InitLandkarteDialog(town);
	d2_BuildCityScrollMap(town);
	d2_RouteRadioSlotCount = 0;
	for (slot = (int*) 0x10058a4; (int) slot < 0x10058e0; slot += 2) {
		slot[-1] = -1;
		*slot = 0;
	}
	head = (int) d2_ActiveRouteListHead;
	if (head == 0) {
		changed = 1;
		cm_BeginPacketFieldDelta(obj, *(int*) (obj + 2));
		cm_AppendCommandSyncField(1, 1, (obj - cm_PacketDeltaBase) + 0x33, &changed);
		cm_SendSetAttribute();
		head = (int) rt_AllocRoutePoint(0);
		d2_ActiveRouteListHead = (ROUTING_NODE*) head;
		*(int*) ((int) d2_ActiveRouteListHead + 4) = *(int*) (obj + 0x1c);
		*(int*) d2_ActiveRouteListHead = *(int*) (obj + 2);
		d2_AddRoutePointMarker(town, obj, (void*) d2_ActiveRouteListHead, (void*) d2_ActiveRouteListHead);
		d2_SelectRadioGroup(d2_RouteRadioGroupId, 0);
		d2_SelectedRoutePointObj = 0;
	}
	else {
		p = (char*) d2_ActiveRouteListHead;
		if (p != 0) {
			do {
				d2_AddRoutePointMarker(town, obj, (void*) d2_ActiveRouteListHead, p);
				p = *(char**) (p + 0x3c);
			} while (p != 0);
		}
	}
	d2_SetForm(*(int*) town, 2);
	d2_LayoutCenteredButtonRow(
		d2_CurrentWindowId,
		5,
		forms,
		3,
		*(int*) ADDR_14B5E90,
		*(int*) ADDR_14B5E94,
		*(int*) ADDR_14B5E98
	);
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
					v = *(int*) (d2_RouteRadioGroupId * 0x8c + ADDR_102CBC8);
					if (v != -1) {
						d2_EditRoutePointDialog(*(int*) (v * 8 + 0x10058a4), town);
					}
				}
			}
			else if (d2_CurrentElementId == form1 && d2_SelectedRoutePointObj != 0) {
				p = rt_AllocRoutePoint((void*) d2_ActiveRouteListHead);
				*(int*) (p + 4) = *(int*) (d2_SelectedRoutePointObj + 1);
				*(int*) p = *(int*) (obj + 2);
				d2_AddRoutePointMarker(town, obj, (void*) d2_ActiveRouteListHead, p);
				d2_SelectRadioGroup(d2_RouteRadioGroupId, d2_RouteRadioSlotCount - 1);
				d2_SelectedRoutePointObj = 0;
			}
		}
		d2_UpdateCityScrollMap(town);
		if (io_LeftButtonPressed != 0 && d2_CurrentElementId != -1) {
			n = *(int*) (town + 0x27a4);
			i = 0;
			if (n <= 0) {
				goto L_done_search;
			}
			p = town + 0xdc;
			while (i < n) {
				if (*(int*) p == d2_CurrentElementId) {
					d2_SelectedRoutePointObj = (char*) *(int*) (town + 0xdc + i * 0x18 + 4);
					for (j = 0; j < 8; j++) {
						v = *(int*) (j * 8 + 0x10058a4);
						if (v != 0 && (v = *(int*) (v + 4)) != -1 &&
							(int) d2_SelectedRoutePointObj == gm_SearchTable67(v)) {
							d2_SelectRadioGroup(d2_RouteRadioGroupId, j);
							d2_SelectedRoutePointObj = 0;
						}
					}
					break;
				}
				i++;
				p += 0x18;
			}
		L_done_search:;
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
		d2_UpdateAllRoutePointImages();
		d2_PollRadioSlots();
	}
	v = (int) d2_ActiveRouteListHead;
	n = rt_CountRoutePoints((void*) v);
	if (n > 1) {
		cm_SendSetObjektRoute((int) obj, (void*) v);
	}
	else {
		changed = 0;
		cm_SendClearObjektResources((int) obj);
		cm_BeginPacketFieldDelta(obj, *(int*) (obj + 2));
		cm_AppendCommandSyncField(1, 1, (obj - cm_PacketDeltaBase) + 0x33, &changed);
		cm_SendSetAttribute();
	}
	d2_DestroyMapDialog(town);
	if (d2_RouteRadioGroupId != -1) {
		d2_ClearRadioGroup(d2_RouteRadioGroupId);
		d2_RouteRadioGroupId = -1;
	}
	rt_FreeRoutePoints((void*) d2_ActiveRouteListHead);
}
