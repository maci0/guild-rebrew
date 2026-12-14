/* Picker screen arm for the supplier/slot dialog.
 *
 * Body shape: creates the dialog context with d2_LoadForm(0, 0, 0x6a969c),
 * registers the eight widget rows (d2_SetForm 0,1,2,3,6,4,5,7), feeds the
 * title through the io_AppendText markup expander, fills the local dialog block
 * through the three widget ctors (d2_InitGraveyardSelectionList selection list, d2_PopulateBuildingSlotList
 * slot rows, d2_PopulateHireCandidateRows trade rows), then loops while
 * main_RunFrameLoop(0x58bb10, 0x677c7) asks for another pass. Each pass rescans the
 * focus handle at 0x67d370 against the three candidate tables, rebuilds only
 * the groups whose dirty bits are set, and hands the focus change to the
 * per-case callback while gating with d2_SetFormVisibility. The selection result goes
 * to arg1.
 *
 * Native extent 0x58bb10-0x58bfc4 (0x4b4 bytes): frame 0x1dc, one ret, 334
 * instructions, 31 calls, 70 pushes, one indirect call through the callback
 * argument. The three caller arms (0x58fa20, 0x58fb60, 0x58fba0) forward
 * (0, entity, table pointer, selector, callback) and each ends with a jump to
 * 0x532ef0. */

#include "Develop/Units/d2.v1/d2_gui.h"
typedef struct {
	int btn;                        /* 0x00 focus widget handle */
	char* item;                     /* 0x04 */
	int id;                         /* 0x08 */
	char kind;                      /* 0x0c */
	char pad0d[3];
} DialogEntry;                          /* SIZE 0x10 */

typedef struct {
	int handle;                     /* 0x000 */
	int filter;                     /* 0x004 */
	int slot;                       /* 0x008 */
	int trade_form; int font;
	int owner;                      /* 0x014 */
	int form5; int form7; int ids[4];               /* 0x018, overlays SelDlg::ids */
	int type;                       /* 0x030 */
	DialogEntry entries[16];        /* 0x034 */
	int selected;                   /* 0x134 */
	int button; int rows[8][3];     /* 0x138, 0x13c */
	int row;                        /* 0x19c */
} DialogState;                          /* SIZE 0x1a0 */

typedef struct {
	int dlg;                        /* 0x00 */
	char pad4[0x0c];
	int font;                       /* 0x10 */
	char pad14[0x0c];
	int ids[4];                     /* 0x20 */
	int sel;                        /* 0x30 */
} SelDlg;                               /* SIZE 0x34 */

typedef struct {
	char* item;                     /* 0x00 */
	int value;                      /* 0x04 */
	unsigned char kind;             /* 0x08 */
	char pad09[3];
	char* item2;                    /* 0x0c */
	int value2;                     /* 0x10 */
} PickResult;                           /* SIZE 0x14 */

void d2_RunGraveyardPickerDialog(PickResult*, char*, int, int, void (*)(char*, PickResult*));
#define GRAVEYARD_PICKER_CALLBACK ((int) d2_RunGraveyardPickerDialog)

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#if defined(REBREW_GOLD)
extern volatile int gm_GameTicks;
#endif
extern char str_Locations_Friedhof_Graves[];

int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
void d2_InitGraveyardSelectionList(char*, SelDlg*);
void d2_PopulateBuildingSlotList(char*, DialogState*, unsigned int);
char gm_GetEntitySlotIndex(int, void*);
void d2_SetFormVisibility(int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDTL 0x0058bb10 */
/* ADDRESS: GOLD 0x00583500 */
/* ADDRESS: GOLDDE 0x005717d0 */
void d2_RunGraveyardPickerDialog(
	PickResult* result,
	char* graveyard,
	int titleId,
	int mode,
	void (*callback)(char*, PickResult*)
)
{

	DialogState st;

	PickResult rec;
	PickResult rec1;

	unsigned int deadline = gm_GameTicks;
	int dlg;
	int* ip;
	DialogEntry* ep;
	int* rp;
	int saved;
	int cur;
	int selft;
	int i;
	int flags;
	int found;

	if (result != 0) {
		result->item = 0;
		result->item2 = 0;
	}
	dlg = d2_LoadForm(0, 0, str_Locations_Friedhof_Graves);
	st.handle = dlg;

	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	st.filter = d2_CurrentWindowId;

	io_AppendText((char*) ((int) str_CZ_s), titleId);
	d2_SetForm(dlg, 2);
	st.slot = d2_CurrentWindowId;
	d2_SetForm(dlg, 3);
	st.trade_form = d2_CurrentWindowId;
	d2_SetForm(dlg, 6);
	st.font = d2_CurrentWindowId;
	d2_SetForm(dlg, 4);
	st.owner = d2_CurrentWindowId;
	d2_SetForm(dlg, 5);
	st.form5 = d2_CurrentWindowId;
	d2_SetForm(dlg, 7);
	st.form7 = d2_CurrentWindowId;

	st.type = 0;
	st.selected = 0;
	st.row = 0;
	d2_InitGraveyardSelectionList(graveyard, (SelDlg*) &st);
	d2_PopulateBuildingSlotList(graveyard, &st, 0xffffffff);
	d2_PopulateHireCandidateRows((unsigned int) graveyard, (unsigned int*) &st, -1, mode);
	d2_DialogButtonAction = -1;
	deadline += 0x96;
	selft = st.selected;
	flags = 0;

	for (;;) {
		flags = 0;
		cur = selft;
		saved = st.type;
		found = 0;
		if ((unsigned int) gm_GameTicks > deadline) {
			flags = 7;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			for (i = 0, ip = st.ids; !found && i < 4; i++, ip++) {
				if (*ip == d2_CurrentElementId && i != st.type) {
					selft = 0;
					st.type = i;
					st.selected = 0;
					cur = -1;
					found = 1;
					flags |= 7;
				}
			}
			for (i = 0, ep = st.entries; !found && i < 16; i++, ep++) {
				if (ep->btn == d2_CurrentElementId && i != selft) {
					selft = i;
					st.selected = i;
					flags |= 3;
					found = 1;
				}
			}
			if (mode == 0) {
				for (i = 0, rp = &st.rows[0][1]; !found && i < 8; i++, rp += 3) {
					if (*(rp - 1) == d2_CurrentElementId) {
						st.row = i;
						found = 1;
						if (result != 0) {
							result->item = st.entries[selft].item;
							result->value = *(int*) result->item;
							result->kind = gm_GetEntitySlotIndex(*(int*) (graveyard + 0x65), result->item);
							result->item2 = (char*) *rp;
							result->value2 = *(int*) result->item2;
						}
						if (callback != 0) {
							rec.item = st.entries[selft].item;
							rec.value = *(int*) rec.item;
							rec.kind = gm_GetEntitySlotIndex(*(int*) (graveyard + 0x65), rec.item);
							rec.item2 = (char*) *rp;
							rec.value2 = *(int*) rec.item2;
							d2_SetFormVisibility(st.handle, 0);
							callback(graveyard, &rec);
							d2_SetFormVisibility(st.handle, 1);
						}
						else if (result != 0) {
							d2_DialogCloseRequested = 1;
						}
					}
				}
			}
			else if (mode == 1 && st.button == d2_CurrentElementId) {
				if (result != 0) {
					result->item = st.entries[selft].item;
					result->value = *(int*) result->item;
					result->kind = gm_GetEntitySlotIndex(*(int*) (graveyard + 0x65), result->item);
					result->item2 = 0;
					result->value2 = -1;
				}
				if (callback != 0) {
					rec1.item = st.entries[selft].item;
					rec1.value = *(int*) rec1.item;
					rec1.kind = gm_GetEntitySlotIndex(*(int*) (graveyard + 0x65), rec1.item);
					rec1.item2 = 0;
					rec1.value2 = -1;
					d2_SetFormVisibility(st.handle, 0);
					callback(graveyard, &rec1);
					d2_SetFormVisibility(st.handle, 1);
				}
				else if (result != 0) {
					d2_DialogCloseRequested = 1;
				}
			}
		}
		if (flags & 4) {
			d2_InitGraveyardSelectionList(graveyard, (SelDlg*) &st);
			selft = st.selected;
		}
		if (flags & 2) {
			d2_PopulateBuildingSlotList(graveyard, &st, saved);
			selft = st.selected;
		}
		if (flags & 1) {
			d2_PopulateHireCandidateRows((unsigned int) graveyard, (unsigned int*) &st, cur, mode);
			selft = st.selected;
		}
		if (main_RunFrameLoop((void*) GRAVEYARD_PICKER_CALLBACK, 0x677c7) == 0) {
			d2_DestroyForm(st.handle);
			return;
		}
	}
}
