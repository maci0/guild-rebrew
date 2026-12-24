#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gold_gauge_calls.h"
#endif
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_radio_slot.h"
#include "Develop/Units/d2.v1/d2_route_state.h"
#include "Develop/Units/vfs/txt_text_ids.h"

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_CreateButtonRow(int, int, int*, int, ...);
void d2_SetControlText(int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifndef REBREW_GOLD
void d2_SetValueGaugeStepLabels(int slot, int labelCount, int label1, int label2, int label3, int label4, int label5);
#endif
int main_RunFrameLoop(void*, int);
#include "Develop/DieGildeAddOn/game/spiel.h"
extern void d2_RunRoutingSettingsDialog(char* p, int arg);

#ifdef REBREW_GOLD
#define VA_4BF8E0 ((int) d2_RunRoutingSettingsDialog)
#else
#define VA_4BF8E0 ((int) d2_RunRoutingSettingsDialog)
#endif

void d2_AddRoutePointMarker(int, char*, ROUTING_NODE*, ROUTING_NODE*);

int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
int d2_GetControlValue(int);
void d2_DestroyForm(int);

/* ADDRESS: GOLD 0x004bf080 */
/* ADDRESS: GOLDTL 0x004bf8e0 */
/* ADDRESS: GOLDDETL 0x004ad460 */
/* ADDRESS: GOLDDE 0x004bf080 */
void d2_RunRoutingSettingsDialog(char* p, int arg)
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
		(int) txt_TextEntries[17119],
		(int) txt_TextEntries[17123],
		(int) txt_TextEntries[17134 + *(unsigned char*) (p + 0x33)]
	);
	ok = ids[0];
	clear = ids[1];
	flip = ids[2];
	d2_SetControlText(flip, (int) txt_TextEntries[17134 + *(unsigned char*) (p + 0x33)]);
	d2_SetElementValue(list, 0, 4, *(unsigned char*) (p + 0x31));
	d2_SetValueGaugeFlags(list, 0x82);
	d2_SetValueGaugeStepLabels(
		list,
		5,
		(int) txt_TextEntries[17125],
		(int) txt_TextEntries[17126],
		(int) txt_TextEntries[17127],
		(int) txt_TextEntries[17128],
		(int) txt_TextEntries[17129]
	);
	while (main_RunFrameLoop(d2_RunRoutingSettingsDialog, 0x657c7) != 0) {
		if (io_RightButtonReleased != 0 || (d2_DialogButtonAction != -1 && d2_CurrentElementId == ok)) {
			d2_DialogCloseRequested = 1;
		}
		d2_SetForm(dlg, 4);
		io_AppendText((char*) (*(unsigned char*) (p + 0x33) + 0x42ec));
		d2_SetControlText(flip, (int) txt_TextEntries[17134 + *(unsigned char*) (p + 0x33)]);
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == clear) {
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
			d2_AddRoutePointMarker(arg, p, d2_ActiveRouteListHead, d2_ActiveRouteListHead);
			d2_SelectRadioGroup(d2_RouteRadioGroupId, 0);
			d2_DialogCloseRequested = 2;
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == flip) {
			unsigned char b;

			b = *(unsigned char*) (p + 0x33) == 0;
			cm_BeginPacketFieldDelta(p, *(int*) (p + 2));
			cm_AppendCommandSyncField(1, 1, (p + 0x33 - cm_PacketDeltaBase), &b);
			cm_SendSetAttribute();
		}
	}
	if (d2_GetControlValue(list) != *(unsigned char*) (p + 0x31)) {
		unsigned char b;

		b = d2_GetControlValue(list);
		cm_BeginPacketFieldDelta(p, *(int*) (p + 2));
		cm_AppendCommandSyncField(1, 1, (p + 0x31 - cm_PacketDeltaBase), &b);
		cm_SendSetAttribute();
	}
	d2_DestroyForm(dlg);
	io_ClearInputState();
}
