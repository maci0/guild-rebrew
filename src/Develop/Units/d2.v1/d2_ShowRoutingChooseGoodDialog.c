#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern unsigned short gm_CollectedTradeItemCount;
extern int gm_CollectedTradeItemIds[];
extern int d2_ObjektNameTable[];
#include "Develop/DieGildeAddOn/game/building_prototype.h"
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void gm_CollectTradeItemsByKind(int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int d2_AddElementToWindow(int, int, int, int);
int sprintf(char*, const char*, ...);
int main_RunFrameLoop(int, int);
void d2_DestroyForm(int);
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* g_entity_type_table;
/* Route one enhanced-building selection through the query engine: build the
 * window, walk the candidate query, spawn one icon record per hit, then keep
 * dispatching until the master loop closes the dialog. */
extern char str_misc_routing_choose_good_enhanced[34];
unsigned int d2_ShowRoutingChooseGoodDialog(BUILDING_RECORD* building, int a1, unsigned int a2);
#define ADDR_6816E8 ((int) str_misc_routing_choose_good_enhanced)
#define ROUTE_CALLBACK ((int) d2_ShowRoutingChooseGoodDialog)
#if defined(REBREW_GOLD)
#define lpGebaeudePROT (*(unsigned char**) &g_entity_type_table)
#define gm_CollectedTradeItemIds ((int*) 0x889400)
#define d2_ObjektNameTable ((int*) 0x143c860)
#define ROUTE_VALUE(t, field, offset) (*(unsigned int*) (*(char**) 0xf8f080 + (t) * 0x2ec + (offset)))
#define ROUTE_NAME(t) (*(char**) 0xf8f080 + (t) * 0x2ec + 0xbc)
#else
#define ROUTE_VALUE(t, field, offset) (*(unsigned int*) &((D2_CONTROL_TL*) d2_Controls)[t].field)
#define ROUTE_NAME(t) ((char*) &((D2_CONTROL_TL*) d2_Controls)[t] + 0xcc)
#endif
/* ADDRESS: GOLDTL 0x004be560 */
/* ADDRESS: GOLDDETL 0x004ac0e0 */
unsigned int d2_ShowRoutingChooseGoodDialog(BUILDING_RECORD* building, int a1, unsigned int a2)
{
	int one;
	int items[10];
	unsigned char* src;
	OBJECT_INSTANCE* q;
	OBJECT_INSTANCE* e;
	int win;
	int t;
	int n;
	int i;
	unsigned int ret;

	ret = a2;
	src = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) building->type.c];
	a2 = d2_LoadForm(0, 0, (char*) ADDR_6816E8);
	d2_CenterDialogWindows(a2);
	d2_SetForm(a2, 4);
	d2_GetWindowListItem(a2, 4, io_AppendText((char*) (0x7d)));
	d2_SetForm(a2, 2);
	win = a2;
	if ((((BUILDING_PROTOTYPE*) src)->category) == 0x1c) {
		q = gm_QueryEntities(building->object_list_head.s32, 2, 0, 0x1dc, 6);
		n = 0;
		one = 1;
		if (!q) {
			goto tail;
		}
		e = gm_QueryEntities(q->children, one, 5);
		if (!e) {
			goto tail;
		}
		do {
			if (e->quantity > one) {
				t = d2_AddElementToWindow((n % 4) * 0x40, (n / 4) * 0x40, e->type.u16 + 0xdf, d2_CurrentWindowId);
				items[n] = t;
				ROUTE_VALUE(t, value_05c, 0x4c) = one;
				ROUTE_VALUE(t, flags_1d0, 0x1c0) = 3;
				n++;
				ROUTE_VALUE(t, overlay_sprite_resource_id, 0x1d4) = 0x525;
				gm_CollectedTradeItemIds[n - one] = e->type.u16;
			}
			e = gm_NextEntityQueryMatch();
		} while (e);
	}
	else if ((((BUILDING_PROTOTYPE*) src)->category) == 9) {
		q = gm_QueryEntities(building->object_list_head.s32, 2, 0, 0x116, 6);
		n = 0;
		one = 1;
		if (!q) {
			goto tail;
		}
		e = gm_QueryEntities(q->children, one, 5);
		if (!e) {
			goto tail;
		}
		do {
			if (e->quantity >= one) {
				t = d2_AddElementToWindow((n % 4) * 0x40, (n / 4) * 0x40, e->type.u16 + 0xdf, d2_CurrentWindowId);
				items[n] = t;
				ROUTE_VALUE(t, value_05c, 0x4c) = one;
				ROUTE_VALUE(t, flags_1d0, 0x1c0) = 3;
				ROUTE_VALUE(t, overlay_sprite_resource_id, 0x1d4) = 0x525;
				gm_CollectedTradeItemIds[n] = e->type.u16;
				n++;
			}
			e = gm_NextEntityQueryMatch();
		} while (e);
	}
	else {
		gm_CollectTradeItemsByKind((int) building);
		q = gm_QueryEntities(building->object_list_head.s32, 2, 0, 0xff, 6);
		n = 0;
		one = 1;
		for (i = 0; i < gm_CollectedTradeItemCount; i++) {
			e = gm_QueryEntities(q->children, one, 0, gm_CollectedTradeItemIds[n]);
			if (e && e->quantity > one) {
				t = d2_AddElementToWindow(
					(n % 4) * 0x40,
					(n / 4) * 0x40,
					gm_CollectedTradeItemIds[n] + 0xdf,
					d2_CurrentWindowId
				);
				items[n] = t;
				ROUTE_VALUE(t, value_05c, 0x4c) = one;
				ROUTE_VALUE(t, flags_1d0, 0x1c0) = 0x23;
				ROUTE_VALUE(t, overlay_sprite_resource_id, 0x1d4) = 0x525;
				ROUTE_VALUE(t, value_1dc, 0x1cc) = 4;
				ROUTE_VALUE(t, value_1e0, 0x1d0) = 0xf;
				sprintf(ROUTE_NAME(t), "%s", d2_ObjektNameTable[gm_CollectedTradeItemIds[n] * 2]);
				n++;
			}
		}
	}
tail:
	gm_CollectedTradeItemCount = n;
	gm_CollectedTradeItemIds[n] = 0;
	t = d2_AddElementToWindow((n % 4) * 0x40 + 7, (n / 4) * 0x40 + 7, 0x527, d2_CurrentWindowId);
	items[n] = t;
	ROUTE_VALUE(t, value_05c, 0x4c) = one;
	ROUTE_VALUE(t, flags_1d0, 0x1c0) = 3;
	while (main_RunFrameLoop(ROUTE_CALLBACK, 0x657c7)) {
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = one;
		}
		if (d2_DialogButtonAction != -1) {
			for (t = 0; t < gm_CollectedTradeItemCount + 1; t++) {
				if (d2_CurrentElementId == items[t]) {
					ret = gm_CollectedTradeItemIds[t];
					d2_DialogCloseRequested = one;
					break;
				}
			}
		}
	}
	d2_DestroyForm(win);
	io_ClearInputState();
	return ret;
}
