extern char g_6816e8[];
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
int __cdecl d2_SetForm(int, int);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl d2_AddElementToWindow(int, int, int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_DestroyForm(int);
void __cdecl io_ClearInputState(void);
int __cdecl main_RunFrameLoop(int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* d2_Controls;
extern int d2_CurrentWindowId;
extern int io_RightButtonReleased;
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
#include "Develop/Units/d2.v1/client_dialog_state.h"
#if defined(REBREW_GOLD)
#define ROUTE_FORM ((char*)0x602a80)
#define ROUTE_ENABLED(entry) (((D2_CONTROL_GOLD*)g_00f8f080)[entry].value_04c)
#define ROUTE_STYLE(entry) (((D2_CONTROL_GOLD*)g_00f8f080)[entry].flags_1c0)
#define ROUTE_VALUE(entry) (((D2_CONTROL_GOLD*)g_00f8f080)[entry].value_1d4)
#else
#define ROUTE_FORM ((char*)&g_6816e8)
#define ROUTE_FIELD(entry, tl_offset, gold_offset) (*(int*)((char*)&((D2_CONTROL_TL*)d2_Controls)[entry] + (tl_offset)))
#endif
#if !defined(REBREW_GOLD)
#define ROUTE_ENABLED(entry) ROUTE_FIELD(entry, 0x5c, 0x4c)
#define ROUTE_STYLE(entry) ROUTE_FIELD(entry, 0x1d0, 0x1c0)
#define ROUTE_VALUE(entry) ROUTE_FIELD(entry, 0x1e4, 0x1d4)
#endif

typedef struct D2_ROUTE_ITEM {
	int value;                  /* 0x00 */
	int weight;                 /* 0x04 */
} D2_ROUTE_ITEM;

typedef struct D2_ROUTE_NODE {
	char pad_00[0x08];
	D2_ROUTE_ITEM items[3];         /* 0x08 */
	char pad_20[0x1c];
	struct D2_ROUTE_NODE* next;     /* 0x3c */
} D2_ROUTE_NODE;

/* Builds the "choose good routing" dialog: one button per routed target of
 * every list node, plus an OK button, then pumps the frame delay until the
 * dialog closes and returns the picked target. */

/* ADDRESS: GOLDTL 0x004bea00 */
/* ADDRESS: GOLDDE 0x004ac580 */
int __cdecl d2_RunChooseRoutingGoodDialog(int ctx, D2_ROUTE_NODE* list)
{
	D2_ROUTE_NODE* node;
	int entries[10];
	int values[24];
	int result;
	int count;
	int i;
	int menu;
	int entry;
	int active;

	D2_ROUTE_ITEM* item;


	result = 0;
	count = 0;
	(void) ctx;
	for (node = list; node != 0; node = node->next) {
		i = 3; item = node->items; do {
			if (item->value != 0 && item->weight > 0) {
				values[count] = item->value;
				count++;
			}
			item++; } while (--i);
	}
	menu = d2_LoadForm(0, 0, ROUTE_FORM);
	d2_CenterDialogWindows(menu);
	d2_SetForm(menu, 4);
	active = d2_GetWindowListItem(menu, 4, io_AppendText((char*) (0x7d)));
	d2_SetForm(menu, 2);
	for (i = 0; i < count; i++) {
		entry = d2_AddElementToWindow((i % 4) << 6, (i / 4) << 6, values[i] + 0xdf,
			d2_CurrentWindowId);
		entries[i] = entry;

		ROUTE_ENABLED(entry) = 1;
		ROUTE_STYLE(entry) = 3;
		ROUTE_VALUE(entry) = 0x525;
	}
	values[i] = 0;
	entry = d2_AddElementToWindow((i % 4) * 0x40 + 7, (i / 4) * 0x40 + 7, 0x527,
		d2_CurrentWindowId);
	entries[i] = entry;

	ROUTE_ENABLED(entry) = 1;
	ROUTE_STYLE(entry) = 3;

	while (main_RunFrameLoop((int) d2_RunChooseRoutingGoodDialog, 0x657c7) != 0) {


		if (io_RightButtonReleased != 0 || result != 0) {
			d2_DialogCloseRequested = 1;
		} else if (d2_DialogButtonAction != -1 && d2_CurrentElementId == active) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			for (i = 0; i < count + 1; i++) {
				if (d2_CurrentElementId == entries[i]) {
					result = values[i];
					break;
				}
			}
		}
	}
	d2_DestroyForm(menu);
	io_ClearInputState();
	return result;
}
