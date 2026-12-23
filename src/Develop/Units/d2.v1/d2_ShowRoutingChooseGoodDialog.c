extern int g_90d520[];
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
extern unsigned char* g_entity_type_table;
extern int d2_CurrentWindowId;
extern Control* d2_Controls;
extern int gm_CollectedTradeItemIds[];
extern unsigned short gm_CollectedTradeItemCount;
extern char* txt_TextEntries[];
extern int io_RightButtonReleased;
extern int d2_DialogCloseRequested;
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
int d2_LoadForm(short x, short y, char* name);
void d2_CenterDialogWindows(int k);
int d2_SetForm(int k, int i);
int io_AppendText(char* format_selector, ...);
int d2_GetWindowListItem(int group, int item, int index);
unsigned short* gm_QueryEntities(int container_id, int arg_count, ...);
int d2_AddElementToWindow(short x, short y, int image, int window);
void* gm_NextEntityQueryMatch(void);
int gm_CollectTradeItemsByKind(unsigned char* p);
int sprintf(char* buffer, const char* format, ...);
int main_RunFrameLoop(int a0, unsigned int flags);
void d2_DestroyForm(int index);
void io_ClearInputState(void);
/* ADDRESS: GOLDDE 0x004bdcd0 */
/* ADDRESS: GOLD 0x004bdcd0 */
unsigned int d2_ShowRoutingChooseGoodDialog(unsigned char* building, int a1, unsigned int a2)
{
	unsigned char* src;
	int k;
	unsigned short* q;
	unsigned short* e;
	int t;
	int n;
	int i;
	unsigned int ret;
	int items[10];
	ret = a2;
	src = g_entity_type_table + (unsigned char) *building * 0x24d;
	k = d2_LoadForm(0, 0, "misc\\routing_choose_good_enhanced");
	d2_CenterDialogWindows(k);
	d2_SetForm(k, 4);
	d2_GetWindowListItem(k, 4, io_AppendText((char*) 0x7d));
	d2_SetForm(k, 2);
	if (*src == 0x1c) {
		q = gm_QueryEntities(*(int*) (building + 0x5d), 2, 0, 0x1dc, 6);
		n = 0;
		if (q) {
			e = gm_QueryEntities(*(int*) ((unsigned char*) q + 0x14), 1, 5);
			while (e) {
				if (*(int*) ((unsigned char*) e + 0xe) > 1) {
					t = d2_AddElementToWindow((n % 4) * 0x40, (n / 4) * 0x40, *e + 0xdf, d2_CurrentWindowId);
					items[n] = t;
					d2_Controls[t].f_4c = 1;
					d2_Controls[t].f_1c0 = 3;
					d2_Controls[t].f_1d4 = 0x525;
					gm_CollectedTradeItemIds[n] = *e;
					n++;
				}
				e = (unsigned short*) gm_NextEntityQueryMatch();
			}
		}
		gm_CollectedTradeItemCount = n;
	}
	else if (*src == 9) {
		q = gm_QueryEntities(*(int*) (building + 0x5d), 2, 0, 0x116, 6);
		n = 0;
		if (q) {
			e = gm_QueryEntities(*(int*) ((unsigned char*) q + 0x14), 1, 5);
			while (e) {
				if (*(int*) ((unsigned char*) e + 0xe) >= 1) {
					t = d2_AddElementToWindow((n % 4) * 0x40, (n / 4) * 0x40, *e + 0xdf, d2_CurrentWindowId);
					items[n] = t;
					d2_Controls[t].f_4c = 1;
					d2_Controls[t].f_1c0 = 3;
					d2_Controls[t].f_1d4 = 0x525;
					gm_CollectedTradeItemIds[n] = *e;
					n++;
				}
				e = (unsigned short*) gm_NextEntityQueryMatch();
			}
		}
		gm_CollectedTradeItemCount = n;
	}
	else {
		gm_CollectTradeItemsByKind(building);
		q = gm_QueryEntities(*(int*) (building + 0x5d), 2, 0, 0xff, 6);
		n = 0;
		for (i = 0; i < gm_CollectedTradeItemCount; i++) {
			e = gm_QueryEntities(*(int*) ((unsigned char*) q + 0x14), 1, 0, gm_CollectedTradeItemIds[n]);
			if (e && *(int*) ((unsigned char*) e + 0xe) > 1) {
				t = d2_AddElementToWindow(
					(n % 4) * 0x40,
					(n / 4) * 0x40,
					gm_CollectedTradeItemIds[n] + 0xdf,
					d2_CurrentWindowId
				);
				items[n] = t;
				d2_Controls[t].f_4c = 1;
				d2_Controls[t].f_1c0 = 0x23;
				d2_Controls[t].f_1d4 = 0x525;
				d2_Controls[t].f_1cc = 4;
				d2_Controls[t].f_1d0 = 15;
				sprintf(d2_Controls[t].name, "%s", txt_TextEntries[2472 + gm_CollectedTradeItemIds[n] * 2]);
				n++;
			}
		}
		gm_CollectedTradeItemCount = n;
	}
	gm_CollectedTradeItemIds[n] = 0;
	t = d2_AddElementToWindow((n % 4) * 0x40 + 7, (n / 4) * 0x40 + 7, 0x527, d2_CurrentWindowId);
	items[n] = t;
	d2_Controls[t].f_4c = 1;
	d2_Controls[t].f_1c0 = 3;
	while (main_RunFrameLoop(((int) d2_ShowRoutingChooseGoodDialog), 0x657c7)) {
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			for (t = 0; t < gm_CollectedTradeItemCount + 1; t++) {
				if (d2_CurrentElementId == items[t]) {
					ret = gm_CollectedTradeItemIds[t];
					d2_DialogCloseRequested = 1;
					break;
				}
			}
		}
	}
	d2_DestroyForm(k);
	io_ClearInputState();
	return ret;
}
#else
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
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
/* Route one enhanced-building selection through the query engine: build the
 * window, walk the candidate query, spawn one icon record per hit, then keep
 * dispatching until the master loop closes the dialog. */
extern char str_misc_routing_choose_good_enhanced[34];
unsigned int d2_ShowRoutingChooseGoodDialog(BUILDING_RECORD* building, int a1, unsigned int a2);
#define ADDR_6816E8 ((int) str_misc_routing_choose_good_enhanced)
#define ROUTE_CALLBACK ((int) d2_ShowRoutingChooseGoodDialog)
#define ROUTE_VALUE(t, field, offset) (*(unsigned int*) &((D2_CONTROL_TL*) d2_Controls)[t].field)
#define ROUTE_NAME(t) ((char*) &((D2_CONTROL_TL*) d2_Controls)[t] + 0xcc)
/* ADDRESS: GOLDTL 0x004be560 */
/* ADDRESS: GOLDDETL 0x004ac0e0 */
unsigned int d2_ShowRoutingChooseGoodDialog(void* buildingArg, int a1, unsigned int a2)
{
	BUILDING_RECORD* building = (BUILDING_RECORD*) buildingArg;
#if defined(REBREW_GOLD)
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
				ROUTE_VALUE(t, flags_1d0, 0x1c0) = 3;
				ROUTE_VALUE(t, overlay_sprite_resource_id, 0x1d4) = 0x525;
				items[n] = t;
				ROUTE_VALUE(t, value_05c, 0x4c) = one;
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
				ROUTE_VALUE(t, flags_1d0, 0x1c0) = 0x23;
				ROUTE_VALUE(t, overlay_sprite_resource_id, 0x1d4) = 0x525;
				ROUTE_VALUE(t, value_05c, 0x4c) = one;
				ROUTE_VALUE(t, value_1e0, 0x1d0) = 0xf;
				ROUTE_VALUE(t, value_1dc, 0x1cc) = 4;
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
#else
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
		if (q) {
			e = gm_QueryEntities(q->children, 1, 5);
			while (e) {
				if (e->quantity > 1) {
					t = d2_AddElementToWindow((n % 4) * 0x40, (n / 4) * 0x40, e->type.u16 + 0xdf, d2_CurrentWindowId);
					items[n] = t;
					ROUTE_VALUE(t, value_05c, 0x4c) = 1;
					ROUTE_VALUE(t, flags_1d0, 0x1c0) = 3;
					ROUTE_VALUE(t, overlay_sprite_resource_id, 0x1d4) = 0x525;
					g_90d520[n++] = e->type.u16;
				}
				e = gm_NextEntityQueryMatch();
			}
		}
		gm_CollectedTradeItemCount = n;
	}
	else if ((((BUILDING_PROTOTYPE*) src)->category) == 9) {
		q = gm_QueryEntities(building->object_list_head.s32, 2, 0, 0x116, 6);
		n = 0;
		if (q) {
			e = gm_QueryEntities(q->children, 1, 5);
			while (e) {
				if (e->quantity >= 1) {
					t = d2_AddElementToWindow((n % 4) * 0x40, (n / 4) * 0x40, e->type.u16 + 0xdf, d2_CurrentWindowId);
					items[n] = t;
					ROUTE_VALUE(t, value_05c, 0x4c) = 1;
					ROUTE_VALUE(t, flags_1d0, 0x1c0) = 3;
					ROUTE_VALUE(t, overlay_sprite_resource_id, 0x1d4) = 0x525;
					g_90d520[n] = e->type.u16;
					n++;
				}
				e = gm_NextEntityQueryMatch();
			}
		}
		gm_CollectedTradeItemCount = n;
	}
	else {
		gm_CollectTradeItemsByKind((unsigned char*) building);
		q = gm_QueryEntities(building->object_list_head.s32, 2, 0, 0xff, 6);
		n = 0;
		for (i = 0; i < gm_CollectedTradeItemCount; i++) {
			e = gm_QueryEntities(q->children, 1, 0, g_90d520[n]);
			if (e && e->quantity > 1) {
				t = d2_AddElementToWindow(
					(n % 4) * 0x40,
					(n / 4) * 0x40,
					g_90d520[n] + 0xdf,
					d2_CurrentWindowId
				);
				items[n] = t;
				ROUTE_VALUE(t, value_05c, 0x4c) = 1;
				ROUTE_VALUE(t, flags_1d0, 0x1c0) = 0x23;
				ROUTE_VALUE(t, overlay_sprite_resource_id, 0x1d4) = 0x525;
				ROUTE_VALUE(t, value_1dc, 0x1cc) = 4;
				ROUTE_VALUE(t, value_1e0, 0x1d0) = 0xf;
				sprintf(ROUTE_NAME(t), "%s", d2_ObjektNameTable[g_90d520[n] * 2]);
				n++;
			}
		}
		gm_CollectedTradeItemCount = n;
	}
	g_90d520[n] = 0;
	t = d2_AddElementToWindow((n % 4) * 0x40 + 7, (n / 4) * 0x40 + 7, 0x527, d2_CurrentWindowId);
	items[n] = t;
	ROUTE_VALUE(t, value_05c, 0x4c) = 1;
	ROUTE_VALUE(t, flags_1d0, 0x1c0) = 3;
	while (main_RunFrameLoop(ROUTE_CALLBACK, 0x657c7)) {
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			for (t = 0; t < gm_CollectedTradeItemCount + 1; t++) {
				if (d2_CurrentElementId == items[t]) {
					ret = g_90d520[t];
					d2_DialogCloseRequested = 1;
					break;
				}
			}
		}
	}
	d2_DestroyForm(win);
	io_ClearInputState();
	return ret;
#endif
}
#endif
