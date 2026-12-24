#include "Develop/Units/d2.v1/d2_gui.h"
extern char gm_TownRegionTable[];
extern char gm_EntitySlotTable[];
extern int io_RightButtonReleased;
extern int d2_PendingTradeCartCostDelta;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#include "Develop/DieGildeAddOn/game/client_actions.h"
extern char gm_TownTable[];
void* d2_LoadForm(short a, short b, char* c);
void d2_CenterDialogWindows(int a);
void d2_SetForm(int a, int b);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int a, int b, int c);
int gm_AmountToUnits(int a, unsigned char b);
int gm_ConvertUnitsToAmount(int a, unsigned char index);
void d2_SetOverlayAnimation(int a, int b);
int main_RunFrameLoop(void* handler_fn, int flags);
int d2_GetControlValue(int a);
int gm_QueryEntitySum(int a, unsigned char b);
int gm_AccumulateTyped2(int a);
void d2_CreateWindow(int a, ...);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
void cm_BeginPacketFieldDelta(void* a, int b);
void cm_AppendPacketFieldDelta(int a, int b, int c, void* d);
void cm_RequestChangeAttribute(void);
void d2_DestroyForm(int a);

#if defined(REBREW_GOLD)
#define FREIGABE_FORM "locations\\geldleihe\\geldleihe_KreditFreigabe"
#define FREIGABE_REGIONS ((int) gm_TownTable + 0x54)
#define FREIGABE_PENDING d2_PendingTradeCartCostDelta
#define FREIGABE_ACCEPT 0
#define FREIGABE_CONTROL d2_SetElementValue
#define FREIGABE_ENTITIES ((int) gm_EntitySlotTable)
#else
#define FREIGABE_FORM "locations\\geldleihe\\geldleihe_KreditFreigabe"
#define FREIGABE_REGIONS ((int) &gm_TownRegionTable)
#define FREIGABE_PENDING d2_PendingTradeCartCostDelta
#define FREIGABE_ACCEPT 2
#define FREIGABE_CONTROL d2_CreateWindow
#define FREIGABE_ENTITIES ((int) &gm_EntitySlotTable)
#endif
void* d2_LoadForm(short a, short b, char* c);
void d2_CenterDialogWindows(int a);
void d2_SetForm(int a, int b);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int a, int b, int c);
int gm_AmountToUnits(int a, unsigned char b);
int gm_ConvertUnitsToAmount(int a, unsigned char index);
void d2_SetOverlayAnimation(int a, int b);
int main_RunFrameLoop(void* handler_fn, int flags);
int d2_GetControlValue(int a);
int gm_QueryEntitySum(int a, unsigned char b);
int gm_AccumulateTyped2(int a);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
void cm_BeginPacketFieldDelta(void* a, int b);
void cm_AppendPacketFieldDelta(int a, int b, int c, void* d);
void cm_RequestChangeAttribute(void);
void d2_DestroyForm(int a);

#if defined(REBREW_GOLD)
#define FREIGABE_FORM "locations\\geldleihe\\geldleihe_KreditFreigabe"
#define FREIGABE_REGIONS ((int) gm_TownTable + 0x54)
#define FREIGABE_PENDING d2_PendingTradeCartCostDelta
#define FREIGABE_ACCEPT 0
#define FREIGABE_CONTROL d2_SetElementValue
#define FREIGABE_ENTITIES ((int) gm_EntitySlotTable)
#else
#define FREIGABE_FORM "locations\\geldleihe\\geldleihe_KreditFreigabe"
#define FREIGABE_REGIONS ((int) &gm_TownRegionTable)
#define FREIGABE_PENDING d2_PendingTradeCartCostDelta
#define FREIGABE_ACCEPT 2
#define FREIGABE_CONTROL d2_SetElementValue
#define FREIGABE_ENTITIES ((int) &gm_EntitySlotTable)
#endif

/* ADDRESS: GOLD 0x0059b9d0 */
/* ADDRESS: GOLDTL 0x005a4bb0 */
/* ADDRESS: GOLDDETL 0x005898c0 */
/* ADDRESS: GOLDDE 0x0059b880 */
void d2_RunKreditFreigabeDialog(char* o)
{
	char* dlg;
	int have;
	int r;
	int txt;
	int it1;
	int it2;
	int sval;
	int v;
	int d;

	dlg = d2_LoadForm(0, 0, FREIGABE_FORM);
	d2_CenterDialogWindows((int) dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText((void*) 0x18e5);
	have = gm_QueryEntitySum(*(int*) (o + 0x5d), gm_ActiveTownIndex);
	d2_SetForm((int) dlg, 2);
	txt = io_AppendText((void*) 0x18e6, (void*) (2 * *(u16*) (gm_ActiveTownIndex * 0x2f4 + FREIGABE_REGIONS) + 0x9a8));
	it1 = d2_GetWindowListItem((int) dlg, 2, txt);
	it2 = d2_GetWindowListItem((int) dlg, 2, txt + 1);
	FREIGABE_CONTROL(it1, 5, 0x28, *(int*) (o + 0x65));
	sval = gm_AccumulateTyped2(*(u16*) (o + 0x27) * 0x21c + FREIGABE_ENTITIES);
	FREIGABE_CONTROL(it2, 0, gm_AmountToUnits(sval, gm_ActiveTownIndex), gm_AmountToUnits(have, gm_ActiveTownIndex));
	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop((void*) d2_RunKreditFreigabeDialog, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		v = gm_ConvertUnitsToAmount(d2_GetControlValue(it2), gm_ActiveTownIndex);
		FREIGABE_PENDING = have - v;
		if (d2_DialogButtonAction == FREIGABE_ACCEPT) {
			r = gm_ConvertUnitsToAmount(d2_GetControlValue(it2), gm_ActiveTownIndex);
			if (have < r) {
				d = r - have;
				cm_RequestMoveCredits(
					*(int*) (o + 1),
					*(int*) ((FREIGABE_ENTITIES + 0x4) + *(u16*) (o + 0x27) * 0x21c),
					gm_ActiveTownIndex,
					d
				);
			}
			else {
				d = have - r;
				cm_RequestMoveCredits(
					*(int*) ((FREIGABE_ENTITIES + 0x4) + *(u16*) (o + 0x27) * 0x21c),
					*(int*) (o + 1),
					gm_ActiveTownIndex,
					d
				);
			}
			r = d2_GetControlValue(it1);
			cm_BeginPacketFieldDelta(o, *(int*) (o + 1));
			cm_AppendPacketFieldDelta(4, 1, 0x65, &r);
			cm_RequestChangeAttribute();
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm((int) dlg);
	FREIGABE_PENDING = 0;
}
