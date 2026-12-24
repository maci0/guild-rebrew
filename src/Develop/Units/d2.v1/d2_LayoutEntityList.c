#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>
extern char* d2_CurrentWindow;
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/vfs/txt_text_ids.h"
void d2_PositionControl(D2_COORD, D2_COORD, int);
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#define CONTROL_X(id) (d2_Controls[id].x)
#define WINDOW_Y (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->y)
#else
#define CONTROL_X(id) (((D2_CONTROL_TL*) d2_Controls)[id].x)
#define WINDOW_Y (*(int*) (d2_CurrentWindow + 8))
#endif

#include "Develop/Units/d2.v1/d2_entity_row.h"

/* Sorts the used rows by object name (the active town's own key first, empty
 * keys last) and stacks their icon and label controls down the window. */
/* ADDRESS: GOLDTL 0x005a51c0 */
/* ADDRESS: GOLD 0x0059bfe0 */
/* ADDRESS: GOLDDE 0x0059be90 */
/* ADDRESS: GOLDDETL 0x00589ed0 */
void d2_LayoutEntityList(D2_ENTITY_ROW* rows)
{
	int count;
	int i;
	int j;
	int y;
	D2_ENTITY_ROW tmp;
	char name_b[0x80];
	char name_a[0x80];

	count = 0;
	for (i = 15; i >= 0; i--) {
		if (rows[i].key != 0 && rows[i].icon != -1) {
			count = i + 1;
			break;
		}
	}
	for (i = 0; i < count; i++) {
		for (j = i + 1; j < count; j++) {
			if (rows[i].key == *(unsigned short*) (((char (*)[0x2f4]) gm_TownTable)[gm_ActiveTownIndex] + 0x54)) {
				strcpy(name_a, "AAAAAAAAA");
			}
			else if (rows[i].key == 0) {
				strcpy(name_a, "ZZZZZZZZZ");
			}
			else {
				strcpy(name_a, *(char**) &txt_TextEntries[TXT_OBJEKT_NAMES + rows[i].key * 2]);
			}
			if (rows[j].key == *(unsigned short*) (((char (*)[0x2f4]) gm_TownTable)[gm_ActiveTownIndex] + 0x54)) {
				strcpy(name_b, "AAAAAAAAA");
			}
			else if (rows[j].key == 0) {
				strcpy(name_b, "ZZZZZZZZZ");
			}
			else {
				strcpy(name_b, *(char**) &txt_TextEntries[TXT_OBJEKT_NAMES + rows[j].key * 2]);
			}
			/* NOLINTNEXTLINE(bugprone-suspicious-string-compare): native compares with 1 */
			if (strcmp(name_a, name_b) == 1) {
				tmp = rows[i];
				rows[i] = rows[j];
				rows[j] = tmp;
			}
		}
	}
	y = 0;
	for (i = 0; i < count; i++) {
		if (rows[i].icon != -1) {
			d2_PositionControl(CONTROL_X(rows[i].icon), WINDOW_Y + y * 76, rows[i].icon);
			d2_PositionControl(CONTROL_X(rows[i].label), WINDOW_Y + y * 76 + 0x30, rows[i].label);
			y++;
		}
	}
}
