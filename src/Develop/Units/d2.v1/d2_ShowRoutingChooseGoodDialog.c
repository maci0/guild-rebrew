extern int d2_CurrentWindowId;
extern char* d2_Controls;
extern unsigned char* lpGebaeudePROT;
extern int d2_DialogButtonAction;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int io_RightButtonReleased;
extern int d2_CurrentElementId;
extern unsigned short g_7f3ee4;
extern int g_90d520[];
extern int d2_ObjektNameTable[];
extern char str_fmt_s[];
#include "Develop/DieGildeAddOn/game/building_prototype.h"
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
int __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
void __cdecl gm_CollectTradeItemsByKind(int);
int __cdecl gm_QueryEntities(int, int, ...);
unsigned short* __cdecl gm_NextEntityQueryMatch(void);
int __cdecl d2_AddElementToWindow(int, int, int, int);
int __cdecl sprintf(char*, const char*, ...);
int __cdecl main_RunFrameLoop(int, int);
void __cdecl d2_DestroyForm(int);
void __cdecl io_ClearInputState(void);
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* g_entity_type_table;
/* Route one enhanced-building selection through the query engine: build the
 * window, walk the candidate query, spawn one icon record per hit, then keep
 * dispatching until the master loop closes the dialog. */
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4ac0e0: addresses read from its body (D18) */
#define ADDR_6816E8 0x62bd38
#else
#define ADDR_6816E8 0x6816e8
#endif
#if defined(REBREW_GOLD)
#undef ADDR_6816E8
#define ADDR_6816E8 0x602a80
#define lpGebaeudePROT (*(unsigned char**) &g_entity_type_table)
#define g_7f3ee4 (*(unsigned short*)0x76fdc4)
#define g_90d520 ((int*)0x889400)
#define d2_ObjektNameTable ((int*)0x143c860)
#define ROUTE_VALUE(t, field, offset) (*(unsigned int*)(*(char**)0xf8f080 + (t)*0x2ec + (offset)))
#define ROUTE_NAME(t) (*(char**)0xf8f080 + (t)*0x2ec + 0xbc)
#define ROUTE_CALLBACK 0x4bdcd0
#else
#define ROUTE_VALUE(t, field, offset) (*(unsigned int*)&((D2_CONTROL_TL*)d2_Controls)[t].field)
#define ROUTE_NAME(t) ((char*)&((D2_CONTROL_TL*)d2_Controls)[t] + 0xcc)
#define ROUTE_CALLBACK 0x4be560
#endif
/* ADDRESS: GOLDTL 0x004be560 */
/* ADDRESS: GOLDDE 0x004ac0e0 */
unsigned int __cdecl d2_ShowRoutingChooseGoodDialog(char* building, int a1, unsigned int a2)
{
	int items[10];
	unsigned char* src;
	char* q;
	char* e;
	int win;
	int t;
	int n;
	int i;
	unsigned int ret;

	ret = a2;
	src = (unsigned char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[(unsigned char) *building];
	a2 = d2_LoadForm(0, 0, (char*) ADDR_6816E8);
	d2_CenterDialogWindows(a2);
	d2_SetForm(a2, 4);
	d2_GetWindowListItem(a2, 4, io_AppendText((char*) (0x7d)));
	d2_SetForm(a2, 2);
	win = a2;
	if ((((BUILDING_PROTOTYPE*)src)->category) == 0x1c) {
		q = (char*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 0, 0x1dc, 6);
		n = 0;
		if (!q) {
			goto tail;
		}
		e = (char*) gm_QueryEntities(*(int*) (q + 0x14), 1, 5);
		if (!e) {
			goto tail;
		}
		do {
			if (*(int*) (e + 0xe) > 1) {
				t = d2_AddElementToWindow((n % 4) * 0x40, (n / 4) * 0x40,
					*(unsigned short*) e + 0xdf, d2_CurrentWindowId);
				items[n] = t;
				ROUTE_VALUE(t, value_05c, 0x4c) = 1;
				ROUTE_VALUE(t, flags_1d0, 0x1c0) = 3;
				ROUTE_VALUE(t, value_1e4, 0x1d4) = 0x525;
				g_90d520[n] = *(unsigned short*) e;
				n++;
			}
			e = (char*) gm_NextEntityQueryMatch();
		} while (e);
	} else if ((((BUILDING_PROTOTYPE*)src)->category) == 9) {
		q = (char*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 0, 0x116, 6);
		n = 0;
		if (!q) {
			goto tail;
		}
		e = (char*) gm_QueryEntities(*(int*) (q + 0x14), 1, 5);
		if (!e) {
			goto tail;
		}
		do {
			if (*(int*) (e + 0xe) >= 1) {
				t = d2_AddElementToWindow((n % 4) * 0x40, (n / 4) * 0x40,
					*(unsigned short*) e + 0xdf, d2_CurrentWindowId);
				items[n] = t;
				ROUTE_VALUE(t, value_05c, 0x4c) = 1;
				ROUTE_VALUE(t, flags_1d0, 0x1c0) = 3;
				ROUTE_VALUE(t, value_1e4, 0x1d4) = 0x525;
				g_90d520[n] = *(unsigned short*) e;
				n++;
			}
			e = (char*) gm_NextEntityQueryMatch();
		} while (e);
	} else {
		gm_CollectTradeItemsByKind((int) building);
		q = (char*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 0, 0xff, 6);
		n = 0;
		for (i = 0; i < g_7f3ee4; i++) {
			e = (char*) gm_QueryEntities(*(int*) (q + 0x14), 1, 0, g_90d520[n]);
			if (e && *(int*) (e + 0xe) > 1) {
				t = d2_AddElementToWindow((n % 4) * 0x40, (n / 4) * 0x40,
					g_90d520[n] + 0xdf, d2_CurrentWindowId);
				items[n] = t;
				ROUTE_VALUE(t, value_05c, 0x4c) = 1;
				ROUTE_VALUE(t, flags_1d0, 0x1c0) = 0x23;
				ROUTE_VALUE(t, value_1e4, 0x1d4) = 0x525;
				ROUTE_VALUE(t, value_1dc, 0x1cc) = 4;
				ROUTE_VALUE(t, value_1e0, 0x1d0) = 0xf;
				sprintf(ROUTE_NAME(t),
					"%s", d2_ObjektNameTable[g_90d520[n] * 2]);
				n++;
			}
		}
	}
tail:
	g_7f3ee4 = n;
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
			for (t = 0; t < g_7f3ee4 + 1; t++) {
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
}
