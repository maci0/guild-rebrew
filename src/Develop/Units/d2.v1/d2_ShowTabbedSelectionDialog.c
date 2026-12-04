extern char g_14aad40[];
#include "Develop/DieGildeAddOn/game/game_player.h"
extern unsigned int d2_SelectionDialogActiveTab;
extern int d2_CurrentWindowId;
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
extern int io_RightButtonReleased;
extern int io_MiddleButtonHeld;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern volatile unsigned int gm_GameTicks;
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"

/* Private layout views inferred from native accesses; they allocate no
 * storage and are visible only to this translation unit. */

// SIZE 0x38
typedef struct {
	void* ent;
	int key1;
	int key2;
	char pad0c[0x2c];
} SelRow_5ccca0;

// SIZE 0x14
typedef struct {
	int bild;
	unsigned int count;
	int element;
	int (__cdecl *create)(void*, int, void*, void*);
	void (__cdecl *present)(int, int, int, int, void*);
} TabRec_5ccca0;

extern TabRec_5ccca0 d2_SelectionDialogTabs[];
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/d2_win.h"
int __cdecl d2_AddWindowTextButton(int, int, int, int, int);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetFormVisibility(int, int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_DestroyForm(int);
void __cdecl d2_SetElementEnabled(int, int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_ClearAndScrollSubform(int, int, int);
void __cdecl d2_UpdateMatchAttitudeBars(int, int, void*);
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
#define D2_TAB_WIN_IDLE(w) (*(int*) ((char*)&((GuiWin*)d2_Windows)[(w)] + 0x250) == 0)
#else
#define D2_TAB_WIN_IDLE(w) (*(int*) &((D2_WIN*)d2_Windows)[(w)].pad3c[0x224] == 0)
#endif

/* ADDRESS: GOLDTL 0x005ccca0 */
/* ADDRESS: GOLDDE 0x005ae730 */
int __cdecl d2_ShowTabbedSelectionDialog(void* ent, char* name, int tab, int callback)
{
	SelRow_5ccca0 rows[16];
	void* cur;
	int h;
	int i;
	int n;
	int old;

	int y;
	int step;
	int rem;
	int state;
	int result;
	unsigned int time0;
	int sel;
	int win;

	sel = 0;
	time0 = gm_GameTicks;
	d2_ClearTabGroups();
	if (tab > -1 && tab < 8) {
		d2_SelectionDialogActiveTab = tab;
	}
	if (d2_SelectionDialogActiveTab >= 8) {
		d2_SelectionDialogActiveTab = 0;
	}
	for (i = 0; i < 8; i++) {
		d2_SelectionDialogTabs[i].count = d2_SelectionDialogTabs[i].create(
				(char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot], 0, rows, ent);
	}
	if (d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count == 0) {
		d2_SelectionDialogActiveTab = 8;
		for (i = 0; i < 8; i++) {
			if (d2_SelectionDialogTabs[i].count != 0) {
				d2_SelectionDialogActiveTab = i;
				break;
			}
		}
	}
	h = d2_LoadForm(0, 0, "panel\\geb_liste");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 2);
	win = d2_CurrentWindowId;
	d2_SetForm(h, 1);
	io_AppendText((name));
	d2_SetForm(h, 4);
#if defined(REBREW_GOLD)
	rem = ((GuiWin*)d2_Windows)[d2_CurrentWindowId].height - 0x107;
#else
	rem = ((D2_WIN*)d2_Windows)[d2_CurrentWindowId].height - 0x107;
#endif
	step = rem / 7;
	rem = rem % 7;
	y = 0;
	for (i = 0; i < 8;) {
#if defined(REBREW_GOLD)
		d2_SelectionDialogTabs[i].element = d2_AddWindowTextButton(
				(((GuiWin*)d2_Windows)[d2_CurrentWindowId].width - 0xb9) / 2, y, 0xbf,
				*(int*) ((int) &g_14aad40 + d2_SelectionDialogTabs[i].bild * 4), d2_CurrentWindowId);
#else
		d2_SelectionDialogTabs[i].element = d2_AddWindowTextButton(
				(((D2_WIN*)d2_Windows)[d2_CurrentWindowId].width - 0xb9) / 2, y, 0xbf,
				*(int*) ((int) &g_14aad40 + d2_SelectionDialogTabs[i].bild * 4), d2_CurrentWindowId);
#endif
		d2_SetElementWidth(d2_SelectionDialogTabs[i].element, 0xb9);
		i++;
		y += 0x21 + step + (--rem >= 0);
	}
	if (d2_SelectionDialogActiveTab < 8) {
		d2_SetForm(h, 2);
		d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count = d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].create(
				(char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot], 0x10, rows, ent);
		d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].present(h, 2, 3, d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count, rows);
	}
	d2_DialogButtonAction = -1;
	state = 3;
	cur = (char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot];
	do {
		if (state == 3) {
			old = -1;
			if (d2_SelectionDialogActiveTab >= 8) {
				d2_SelectionDialogActiveTab = 0;
			} else {
				old = d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count;
			}
			for (i = 0; i < 8; i++) {
				d2_SelectionDialogTabs[i].count = d2_SelectionDialogTabs[i].create(
						(char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot], 0, rows, ent);
			}
			if (d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count == 0) {
				d2_SelectionDialogActiveTab = 8;
				for (i = 0; i < 8; i++) {
					if (d2_SelectionDialogTabs[i].count != 0) {
						d2_SelectionDialogActiveTab = i;
						break;
					}
				}
			}
			for (i = 0; i < 8; i++) {
				d2_SetElementEnabled(d2_SelectionDialogTabs[i].element, d2_SelectionDialogTabs[i].count > 0);
#if defined(REBREW_GOLD)
				d2_Controls[d2_SelectionDialogTabs[i].element].f28 = i == d2_SelectionDialogActiveTab;
#else
				*(int*) ((char*)&((D2_CONTROL_TL*)d2_Controls)[d2_SelectionDialogTabs[i].element] + 0x38) =
						i == d2_SelectionDialogActiveTab;
#endif
			}
			if (d2_SelectionDialogActiveTab < 8) {
				n = d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].create(
						(char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot], 0x10, rows, ent);
				d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count = n;
				if (n != old) {
					d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].present(h, 2, 3, n, rows);
				} else {
					d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].present(h, 2, -1, n, rows);
				}
				d2_UpdateMatchAttitudeBars(cur, d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count, rows);
			} else {
				d2_ClearAndScrollSubform(h, 2, 3);
				cur = (char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot];
			}
		} else if (state == 1) {
			i = d2_SelectionDialogTabs[sel].create(
					(char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot], 0, 0, ent);
			d2_SelectionDialogTabs[sel].count = i;
			if (i != 0) {
#if defined(REBREW_GOLD)
				d2_Controls[d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].element].f28 = 0;
				d2_SelectionDialogActiveTab = sel;
				d2_Controls[d2_SelectionDialogTabs[sel].element].f28 = 1;
#else
				*(int*) ((char*)&((D2_CONTROL_TL*)d2_Controls)[d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].element] + 0x38) = 0;
				d2_SelectionDialogActiveTab = sel;
				*(int*) ((char*)&((D2_CONTROL_TL*)d2_Controls)[d2_SelectionDialogTabs[sel].element] + 0x38) = 1;
#endif
				n = d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].create(
						(char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot], 0x10, rows, ent);
				d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count = n;
				d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].present(h, 2, 3, n, rows);
			} else {
				d2_SetElementEnabled(d2_SelectionDialogTabs[sel].element, 0);
			}
		} else if (state == 4) {
			d2_UpdateMatchAttitudeBars(cur, d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count, rows);
		} else if (state == 2) {
			time0 = 0;
		}
		result = 0;
		state = 0;
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		} else if (io_MiddleButtonHeld != 0) {
			if (cur == (void*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot])) {
				result = 0;
				cur = 0;
				for (i = 0; i < d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count; i++) {
					if (rows[i].key2 == d2_CurrentElementId) {
						if (i > -1 && i < d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count) {
							if (rows[i].ent != 0 &&
									*(unsigned short*) rows[i].ent != 0xffff) {
								state = 4;
								cur = rows[i].ent;
							}
						}
						break;
					}
				}
				goto after;
			}
			goto hit;
		} else {
			if (cur != (void*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot])) {
				state = 4;
				cur = (char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot];
			} else {
				goto hit;
			}
		}
		goto after;
	hit:
		if (d2_DialogButtonAction != -1) {
			for (i = 0; i < 8; i++) {
				if (d2_SelectionDialogTabs[i].element == d2_CurrentElementId) {
					state = 1;
					sel = i;
					goto after;
				}
			}
			for (i = 0; i < d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count; i++) {
				if (rows[i].key1 == d2_CurrentElementId) {
					state = 2;
					sel = i;
					if (callback == 0) {
						result = (int) rows[i].ent;
						d2_DialogCloseRequested = 1;
					} else {
						d2_SetFormVisibility(h, 0);
						if (((int (__cdecl*) (void*, int)) callback)(
									rows[i].ent, 0) != 0) {
							result = (int) rows[i].ent;
						} else {
							result = 0;
						}
						d2_SetFormVisibility(h, 1);
					}
				}
			}
		} else if (time0 <= gm_GameTicks && D2_TAB_WIN_IDLE(win)) {
			state = 3;
			time0 = gm_GameTicks + 0xd8;
		}
	after:
		if (main_RunFrameLoop((void*) d2_ShowTabbedSelectionDialog, 0x657c7) == 0) {
			break;
		}
	} while (1);
	d2_DestroyForm(h);
	return result;
}
