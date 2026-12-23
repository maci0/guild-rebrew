#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_radio_slot.h"
#include "Develop/Units/d2.v1/d2_route_state.h"
extern int d2_CityScrollMapDragEnabled;
extern char* d2_SelectedRoutePointObj;
#include <string.h>
extern int d2_RadioGroupItems[1];

void rt_FreeRoutePoints(void*);
void d2_AddRoutePointMarker(void*, void*, void*, void*);
void d2_PollRadioSlots(void);
void d2_RunRoutingSettingsDialog(void*, void*);
void d2_UpdateAllRoutePointImages(void);
void d2_UpdateRouteMapControlStates(void*, void*);
int d2_ClearRadioGroup(int);
void d2_SelectRadioGroup(int, int);
void d2_SetElementEnabled(int, int);
void d2_SetForm(int, int);
void cm_AppendCommandSyncField(int, int, int, char*);
void cm_SendSetObjektRoute(int, void*);
void cm_SendClearObjektResources(int);
int gm_SearchTable67(int);
void d2_LayoutCenteredButtonRow(int, int, void*, int, int, int, int);
int main_RunFrameLoop(void*, int);
void d2_BuildCityScrollMap(void*);
int d2_InitLandkarteDialog(void*);
void d2_UpdateCityScrollMap(void*);
void d2_DestroyMapDialog(void*);

extern char* d2_TradeRouteDefaultName;
#define ADDR_14B5E84 ((int) &d2_TradeRouteDefaultName)
#define ADDR_14B5E90 ((int) ((char*) &d2_TradeRouteDefaultName + 0x0c))
#define ADDR_14B5E94 ((int) ((char*) &d2_TradeRouteDefaultName + 0x10))
#define ADDR_14B5E98 ((int) ((char*) &d2_TradeRouteDefaultName + 0x14))
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x4ad980: paired native operands (D18) */
#define ADDR_102CBC8 0xfd2028
#else
#define ADDR_102CBC8 ((int) d2_RadioGroupItems)
#endif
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

#ifdef REBREW_GOLD
/* Copy of the city map preview, restored when the editor closes. */
#define ROUTE_MAP_BACKUP (*(int**) 0x6f074c)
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
							(int) d2_SelectedRoutePointObj == gm_SearchTable67(v)) {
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
	d2_DestroyMapDialog(town);
#endif
	if (d2_RouteRadioGroupId != -1) {
		d2_ClearRadioGroup(d2_RouteRadioGroupId);
		d2_RouteRadioGroupId = -1;
	}
	rt_FreeRoutePoints((void*) d2_ActiveRouteListHead);
}
