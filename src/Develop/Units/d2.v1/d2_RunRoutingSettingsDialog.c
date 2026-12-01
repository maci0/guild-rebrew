#include "Develop/Units/d2.v1/d2_radio_slot.h"

// SIZE 0x40
typedef struct ROUTING_NODE {
	int f0;
	int f4;
	char pad8[0x38];
} ROUTING_NODE;

extern char s_681730[];
extern int d2_CurrentWindowId;
extern int g_14b5e9c;
extern int g_14b5eac;
extern int g_14b5ed8[];
extern int g_14b5eb4;
extern int g_14b5eb8;
extern int g_14b5ebc;
extern int g_14b5ec0;
extern int g_14b5ec4;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_DialogButtonAction;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern ROUTING_NODE* d2_ActiveRouteListHead;
extern D2_RADIO_SLOT d2_RadioSlots[8];
extern int g_772900;
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
void __cdecl d2_CreateButtonRow(int, int, int*, int, ...);
void __cdecl d2_SetControlText(int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
void __cdecl d2_SetValueGaugeFlags(int, int);
void __cdecl d2_SetValueGaugeStepLabels(int, int, int, int, int, int, int);
int __cdecl main_RunFrameLoop(void*, int);
#include "Develop/DieGildeAddOn/game/spiel.h"

#ifdef REBREW_GOLD
#define VA_4BF8E0 0x4bf080
#else
#define VA_4BF8E0 0x4bf8e0
#endif

void __cdecl d2_ClearRoutePointSlot(int);
void __cdecl d2_ResetRouteRadioGroup(void);
ROUTING_NODE* __cdecl rt_AllocRoutePoint(ROUTING_NODE*);
void __cdecl d2_AddRoutePointMarker(int, char*, ROUTING_NODE*, ROUTING_NODE*);
void __cdecl d2_SelectRadioGroup(int, int);

int __cdecl cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
void __cdecl cm_SendSetAttribute(void);
int __cdecl d2_GetControlValue(int);
void __cdecl d2_DestroyForm(int);
void __cdecl io_ClearInputState(void);

/* ADDRESS: GOLD 0x004bf080 */
/* ADDRESS: GOLDTL 0x004bf8e0 */
/* ADDRESS: GOLDDE 0x004ad460 */
void __cdecl d2_RunRoutingSettingsDialog(char* p, int arg)
{
	int ids[10];
	int ok;
	int clear;
	int flip;
	int dlg;
	int list;
	int i;

	dlg = d2_LoadForm(0, 0, s_681730);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x42e2));
	list = d2_GetWindowListItem(dlg, 2, 0);
	d2_SetForm(dlg, 4);
	io_AppendText((char*) (*(unsigned char*) (p + 0x33) + 0x42ec));
	d2_SetForm(dlg, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, ids, 3, g_14b5e9c, g_14b5eac, g_14b5ed8[*(unsigned char*) (p + 0x33)]);
	ok = ids[0];
	clear = ids[1];
	flip = ids[2];
	d2_SetControlText(flip, g_14b5ed8[*(unsigned char*) (p + 0x33)]);
	d2_SetElementValue(list, 0, 4, *(unsigned char*) (p + 0x31));
	d2_SetValueGaugeFlags(list, 0x82);
	d2_SetValueGaugeStepLabels(list, 5, g_14b5eb4, g_14b5eb8, g_14b5ebc, g_14b5ec0, g_14b5ec4);
	while (main_RunFrameLoop(d2_RunRoutingSettingsDialog, 0x657c7) != 0) {
		if (io_RightButtonReleased != 0 || (d2_DialogButtonAction != -1 && d2_CurrentElementId == ok)) {
			d2_DialogCloseRequested = 1;
		}
		d2_SetForm(dlg, 4);
		io_AppendText((char*) (*(unsigned char*) (p + 0x33) + 0x42ec));
		d2_SetControlText(flip, g_14b5ed8[*(unsigned char*) (p + 0x33)]);
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == clear) {
			if (d2_ActiveRouteListHead != 0) {
				rt_FreeRoutePoints((char*) d2_ActiveRouteListHead);
			}
			for (i = 0; i < 8; i++) {
				if (d2_RadioSlots[i].id != -1) {
					d2_ClearRoutePointSlot(i);
				}
			}
			g_772900 = 0;
			d2_ResetRouteRadioGroup();
			d2_ActiveRouteListHead = rt_AllocRoutePoint(0);
			d2_ActiveRouteListHead->f4 = *(int*) (p + 0x1c);
			d2_ActiveRouteListHead->f0 = *(int*) (p + 2);
			d2_AddRoutePointMarker(arg, p, d2_ActiveRouteListHead, d2_ActiveRouteListHead);
			d2_SelectRadioGroup(d2_RouteRadioGroupId, 0);
			d2_DialogCloseRequested = 2;
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == flip) {
			unsigned char b;

			b = *(unsigned char*) (p + 0x33) == 0;
			cm_BeginPacketFieldDelta(p, *(int*) (p + 2));
			cm_AppendCommandSyncField(1, 1, (short) (p + 0x33 - cm_PacketDeltaBase), &b);
			cm_SendSetAttribute();
		}
	}
	if (d2_GetControlValue(list) != *(unsigned char*) (p + 0x31)) {
		unsigned char b;

		b = d2_GetControlValue(list);
		cm_BeginPacketFieldDelta(p, *(int*) (p + 2));
		cm_AppendCommandSyncField(1, 1, (short) (p + 0x31 - cm_PacketDeltaBase), &b);
		cm_SendSetAttribute();
	}
	d2_DestroyForm(dlg);
	io_ClearInputState();
}
