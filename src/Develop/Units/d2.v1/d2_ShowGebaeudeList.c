/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

typedef struct {
	int out0;
	int out1;
	int out2;
	int ids[32];
	char tail[0x180];
} Rec_5c9850;

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_InitWindowBounds(int);
int d2_PopulateOwnerBuildingList(char*, int, int*);
int d2_GetFormWindow(int, int);
void d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x005c9850 */
void d2_ShowGebaeudeList(void)
{
	Rec_5c9850 rec;
	char* table;
	int obj;
	int n;
	int j;

	table = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot];
	obj = d2_LoadForm(0, 0, "panel\\geb_liste");
	d2_CenterDialogWindows(obj);
	d2_SetForm(obj, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(obj, 1);
	io_AppendText((char*) (0xb2));
	d2_SetForm(obj, 2);
	n = d2_PopulateOwnerBuildingList(table, 0x80, rec.ids);
	d2_SetForm(obj, 0);
	d2_CreateWindowScrollbar(
		0x206,
		0x167,
		d2_CurrentWindowId,
		d2_GetFormWindow(obj, 2),
		0x100,
		&rec.out1,
		&rec.out0,
		&rec.out2
	);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			for (j = 0; j < n; j++) {
				if (d2_CurrentElementId == rec.ids[j]) {
					d2_ShowBuildingTurnSummary((
						unsigned char*
					) *(int*) (&((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId].associated_object));
				}
			}
		}
	} while (main_RunFrameLoop(d2_ShowGebaeudeList, 0x657c7) != 0);
	d2_DestroyForm(obj);
}
