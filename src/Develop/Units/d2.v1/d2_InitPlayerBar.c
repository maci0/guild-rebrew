/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* Offsets of the scroll step and of the two scroll controls of a window. */
#ifdef REBREW_GOLD
#define WINDOW_SCROLL_STEP 0x264
#define WINDOW_SCROLL_CONTROLS 0x3a8
#else
#define WINDOW_SCROLL_STEP 0x274
#define WINDOW_SCROLL_CONTROLS 0x3b8
#endif

/* SIZE 0x28 */
typedef struct WORKER_SLOT {
	int a;
	int pad4;
	int b;
	int c;
	int d;
	int e;
	int f;
	int g;
	char pad20[8];
} WORKER_SLOT;

extern int d2_PlayerBarFormId;
extern char d2_PlayerBarEntityFilterMode;
extern WORKER_SLOT d2_PlayerBarWorkerSlots[32];

int d2_LoadForm(D2_COORD x, int y, char* name);
void d2_SetForm(int form, int mode);
int d2_GetWindowListItem(int form, int window, int item);
void d2_SetFormVisibility(int form, int visible);

/* ADDRESS: GOLDDETL 0x005132d0 */
/* ADDRESS: GOLDDE 0x00525220 */
void d2_InitPlayerBar(int unused, char arg)
{
	int owner;
	int id;
	int i;

	if (d2_PlayerBarFormId == -1) {
		d2_PlayerBarEntityFilterMode = arg;
		if (main_ResolutionIndex == 0) {
			d2_PlayerBarFormId = d2_LoadForm(d2_ViewportWidth - 0x68, 0x106, "Misc\\PlayerBar");
		}
		else {
			d2_PlayerBarFormId = d2_LoadForm(d2_ViewportWidth - 0x68, 0x106, "Misc\\PlayerBar_1");
		}
		d2_SetForm(d2_PlayerBarFormId, 1);
		owner = d2_CurrentWindowId;
		d2_SetForm(d2_PlayerBarFormId, 2);
		id = d2_GetWindowListItem(d2_PlayerBarFormId, 2, 0);
		((D2_GUI_CONTROL*) d2_Controls)[id].flags_1d0 = 3;
		((int*) ((char*) &d2_Windows[d2_CurrentWindowId] + WINDOW_SCROLL_CONTROLS))[0] = id;
		((D2_GUI_CONTROL*) d2_Controls)[id].value_1f0 = owner;
		id = d2_GetWindowListItem(d2_PlayerBarFormId, 2, 1);
		((D2_GUI_CONTROL*) d2_Controls)[id].flags_1d0 = 3;
		((int*) ((char*) &d2_Windows[d2_CurrentWindowId] + WINDOW_SCROLL_CONTROLS))[1] = id;
		((D2_GUI_CONTROL*) d2_Controls)[id].value_1f0 = owner;
		*(int*) ((char*) &d2_Windows[owner] + WINDOW_SCROLL_STEP) = 0x4e;
		if (d2_PlayerBarFormId != -1) {
			if (d2_InfoPanelFormId != -1) {
				d2_SetFormVisibility(d2_InfoPanelFormId, 0);
			}
			d2_SetForm(d2_PlayerBarFormId, 1);
			for (i = 0; i < 32; i++) {
				d2_PlayerBarWorkerSlots[i].a = -1;
				d2_PlayerBarWorkerSlots[i].b = -1;
				d2_PlayerBarWorkerSlots[i].c = -1;
				d2_PlayerBarWorkerSlots[i].d = 0xffff;
				d2_PlayerBarWorkerSlots[i].e = -1;
				d2_PlayerBarWorkerSlots[i].f = -1;
				d2_PlayerBarWorkerSlots[i].g = 0;
			}
			d2_SetForm(d2_PlayerBarFormId, 2);
			id = d2_AddWindowImage(0x11, 4, 0x51d, d2_CurrentWindowId, -2);
			((D2_GUI_CONTROL*) d2_Controls)[id].value_05c = 1;
			((D2_GUI_CONTROL*) d2_Controls)[id].flags_1d0 = 3;
			for (i = 0; i < 768; i++) {
				if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected != 0 &&
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].stat_category != 0) {
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected = 0;
				}
			}
		}
	}
}
