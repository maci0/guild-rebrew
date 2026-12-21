#include "Develop/DieGildeAddOn/game/entity.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int d2_PlayerStatsBuildingCount;

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_PopulateOwnerBuildingList(unsigned short*, int, int*);
#include "Develop/Units/d2.v1/d2_form_window.h"
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"

/* ADDRESS: GOLDTL 0x005c86b0 */
/* ADDRESS: GOLDDETL 0x005aa510 */
/* ADDRESS: GOLDDE 0x005bc6d0 */
int d2_CreateGebaeudeListPanel(void)
{
	int count_label_id;
	int up_button_id;
	int down_button_id;
	int h;
	unsigned short* p;

	p = (unsigned short*) &((EntityStruct*) g_slot_table)[gm_LocalPlayerSlot];
	h = d2_LoadForm(0, 0, "panel\\geb_liste_2");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0xb2));
	d2_SetForm(h, 2);
#if defined(REBREW_GOLD)
	d2_PlayerStatsBuildingCount =
		d2_PopulateOwnerBuildingList(p, 0x80, (int*) ((int) &d2_PlayerStatsBuildingCount + 0x1d60));
#elif defined(REBREW_GOLDDETL) /* GOLDDETL body pushes 0x720ea0 = &d2_PlayerStatsBuildingCount (0x71e458) + 0x2a48 */
	d2_PlayerStatsBuildingCount =
		d2_PopulateOwnerBuildingList(p, 0x80, (int*) ((int) &d2_PlayerStatsBuildingCount + 0x2a48));
#else
	d2_PlayerStatsBuildingCount =
		d2_PopulateOwnerBuildingList(p, 0x80, (int*) ((int) &d2_PlayerStatsBuildingCount + 0x35c8));
#endif
	d2_SetForm(h, 0);
	D2_WINDOW_SCROLLBAR(
		0x206,
		0x167,
		d2_CurrentWindowId,
		D2_GET_FORM_WINDOW(h, 2),
		0x40,
		&down_button_id,
		&up_button_id,
		&count_label_id
	);
	return h;
}
