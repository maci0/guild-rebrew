/* Handler control block handed to the privilege callbacks. */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
typedef struct Query {
	int kind;              /* 0x000 */
	char pad4[0x10];       /* 0x004 */
	char name[0x208];      /* 0x014 */
	char* p;               /* 0x21c */
} Query;
// SIZE 0x220

/* House record in the g_7f4ca0 slot table. */
typedef struct House {
	char pad0[4];                /* 0x000 */
	int f4;                      /* 0x004 */
	char pad8[0x1b1 - 8];        /* 0x008 */
	unsigned char f1b1;          /* 0x1b1 */
	char pad1b2[0x1c8 - 0x1b2];  /* 0x1b2 */
	int f1c8;                    /* 0x1c8 */
	char pad1cc[0x21c - 0x1cc];  /* 0x1cc */
} House;
// SIZE 0x21c

/* Display record in the g_1015ea0 table. */
typedef struct Slot {
	char pad0[0x4c];             /* 0x000 */
	int f4c;                     /* 0x04c */
	char pad50[0x60 - 0x50];     /* 0x050 */
	int f60;                     /* 0x060 */
	char pad64[0x2f4 - 0x64];    /* 0x064 */
} Slot;
// SIZE 0x2f4

extern char gm_EntitySlotTable[];
extern char* d2_Controls;
extern char str_dollar_C[];
extern char g_68b300[];
#include "Develop/DieGildeAddOn/game/game_player.h"
extern volatile int gm_GameTicks;
extern int d2_CurrentWindowId;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
extern int io_RightButtonReleased;

int __cdecl d2_TutorialAllowsFlag(int);
void __cdecl d2_DispatchTutorialInput(int, int, int, int);
char* __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl gm_CheckPrivilege(int, char*, Query*);
void __cdecl d2_ShowPrivilegMessage(char*, int, int);
void __cdecl d2_SetFormVisibility(int, int);
void __cdecl d2_DestroyForm(int);
void __cdecl d2_AddWindowScrollButtons(int, int, int, int, int);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, ...);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl main_RunFrameLoop(void*, int);
#include "Develop/Units/d2.v1/d2_gui.h"
extern char g_6811b0[];
extern char str_dollar_A[3];
#if defined(REBREW_GOLD)
#define ADDR_1016198 0xf8f368
#define PRIV_WINDOW_STRIDE 0x3c4
#define PRIV_WINDOW_FIRST 0xf8f364
#define PRIV_MESSAGE (*(char**) 0x144153c)
#define PRIV_FORM ((char*) 0x62d480)
#define str_dollar_C g_6811b0
#define g_68b300 str_dollar_A
#define PRIV_DISABLED (*(int*) (d2_Controls + h * 0x2ec + 0x3c))
#define PRIV_VALUE (*(int*) (d2_Controls + h * 0x2ec + 0x50))
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5b6280: addresses read from its body (D18) */
#define ADDR_1016198 0xfbb5f8
#define PRIV_WINDOW_FIRST 0xfbb5f4
#define PRIV_MESSAGE (*(char**) 0x14515fc)
#else
#define ADDR_1016198 0x1016198
#define PRIV_WINDOW_FIRST 0x1016194
#define PRIV_MESSAGE (*(char**) 0x14ac69c)
#endif
#if !defined(REBREW_GOLD)
#define PRIV_WINDOW_STRIDE 0x3cc
#define PRIV_FORM "panel\\privilegien"
#define PRIV_DISABLED (((D2_CONTROL_TL*) d2_Controls)[h].disabled)
#define PRIV_VALUE (((D2_CONTROL_TL*) d2_Controls)[h].value_060)
#endif
/* ADDRESS: GOLDTL 0x005d4a20 */
/* ADDRESS: GOLDDE 0x005b6280 */
void __cdecl d2_ShowPrivilegien(void)
{
	ENTITY_SLOT* ptr;
	int changed;
	int sel;
	unsigned now;
	char fmt[8] = "%ia[%s]";
	Query q;
	int state[0x3a];
	int keys[0x3a];
	char* dlg;
	HE_ACTION_RECORD* e;
	int i;
	int count;
	char* prev;
	int r;
	int h;
	int win;
	int mode;

	sel = -1;
	mode = 2;
	ptr = 0;
	if (((House*) gm_EntitySlotTable)[gm_LocalPlayerSlot].f1b1 != 0) {
		d2_ShowPrivilegMessage(PRIV_MESSAGE, 0, 0x657c7);
		return;
	}
	if (!d2_TutorialAllowsFlag(2)) {
		return;
	}
	d2_DispatchTutorialInput(8, 0, 0, 0);
	for (i = 0; i < 0x88; i++) {
		((int*) &q)[i] = 0;
	}
	q.kind = 1;
	dlg = d2_LoadForm(0, 0, PRIV_FORM);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows((int) dlg);
	changed = 1;
	for (i = 0; i < 0x3a; i++) {
		state[i] = 1;
	}
	now = gm_GameTicks;
	d2_DialogButtonAction = -1;
	do {
		count = 0;
		if (now <= (unsigned) gm_GameTicks || changed) {
			now = (unsigned)gm_GameTicks + 500;
			prev = ptr;
			if (((((House*) gm_EntitySlotTable)[gm_LocalPlayerSlot].f1c8) & 0x100) != 0 || ptr != 0) {
				e = he_StartHandlungSearch(1, 0, 0x45);
				while (e != 0) {
					if (e->f_ac.s32 == ((House*) gm_EntitySlotTable)[gm_LocalPlayerSlot].f4) {
						ptr = gm_LookupEntityRecordById(e->f_b0);
						goto have;
					}
					e = he_fn_Handlung();
				}
				ptr = 0;
			}
		have:
			q.p = (char *) ptr;
			if (ptr != prev || (ptr == 0 && (q.kind == 2 || sel != -1))) {
				changed = 1;
				mode = 2;
				q.kind = 1;
			} else if (mode == 2) {
				q.kind = 1;
			} else {
				q.kind = 2;
			}
			for (i = 0; i < 0x3a; i++) {
				r = gm_CheckPrivilege(i, (char*) &((House*) gm_EntitySlotTable)[gm_LocalPlayerSlot], &q);
				if (r != state[i]) {
					changed = 1;
				}
				state[i] = r;
			}
			if (changed) {
				changed = 0;
				d2_SetForm((int) dlg, 2);
				io_AppendText((char*) ((int) str_dollar_C));
				sel = -1;
				*(int*) (d2_CurrentWindowId * PRIV_WINDOW_STRIDE + PRIV_WINDOW_FIRST) = 0;
				*(int*) (d2_CurrentWindowId * PRIV_WINDOW_STRIDE + ADDR_1016198) = 0;
				if (mode == 2) {
					d2_SetForm((int) dlg, 1);
					io_AppendText((char*) (0x1cdd));
					if (ptr != 0) {
						d2_SetForm((int) dlg, 3);
						sel = d2_GetWindowListItem((int) dlg, 3,
							io_AppendText((char*) (0x1cdc), ptr->entity_index.u16));
					}
				} else if (mode == 10) {
					if (ptr != 0) {
						d2_SetForm((int) dlg, 1);
						io_AppendText((char*) (0x1cde));
						d2_SetForm((int) dlg, 3);
						sel = d2_GetWindowListItem((int) dlg, 3,
							io_AppendText((char*) (0x1cdb), ptr->entity_index.u16));
					} else {
						d2_SetForm((int) dlg, 1);
						io_AppendText((char*) (0x1cdd));
						mode = 2;
					}
				}
				d2_SetForm((int) dlg, 2);
				q.kind = mode == 2 ? 1 : 2;
				for (i = 0; i < 0x3a; i++) {
					keys[i] = -1;
					r = gm_CheckPrivilege(i, (char*) &((House*) gm_EntitySlotTable)[gm_LocalPlayerSlot], &q);
					state[i] = r;
					if (r == mode) {
						if (count) {
							io_AppendText((char*) ((int) g_68b300));
						}
						keys[i] = d2_GetWindowListItem((int) dlg, 2,
							io_AppendText((char*) ((int) fmt), q.name));
						count++;
					} else if (mode == 2 && r == 9) {
						if (count) {
							io_AppendText((char*) ((int) g_68b300));
						}
						h = d2_GetWindowListItem((int) dlg, 2,
							io_AppendText((char*) ((int) fmt), q.name));
						keys[i] = -1;
						PRIV_DISABLED = 1;
						PRIV_VALUE = 1;
						count++;
					}
				}
				if (count > 9) {
					d2_SetForm((int) dlg, 2);
					win = d2_CurrentWindowId;
					d2_SetForm((int) dlg, 4);
					io_AppendText((char*) ((int) str_dollar_C));
					d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, win, 0x767);
				} else {
					d2_SetForm((int) dlg, 4);
					io_AppendText((char*) ((int) str_dollar_C));
				}
			}
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == sel) {
				changed = 1;
				mode = (mode == 2) ? 10 : 2;
			} else {
				for (i = 0; i < 0x3a; i++) {
					if (d2_CurrentElementId == keys[i]) {
						d2_SetFormVisibility((int) dlg, 0);
						q.kind = mode == 2 ? 3 : 4;
						r = gm_CheckPrivilege(i, (char*) &((House*) gm_EntitySlotTable)[gm_LocalPlayerSlot], &q);
						if (r & 0x80) {
							changed = 1;
							state[i] = r & 0xa;
						}
						q.kind = mode == 2 ? 1 : 2;
						d2_SetFormVisibility((int) dlg, 1);
						break;
					}
				}
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowPrivilegien, 0x657c7) != 0);
	d2_DestroyForm((int) dlg);
	d2_DispatchTutorialInput(8, 0, 1, 0);
}
