#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>
extern char* d2_CurrentWindow;
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_ObjektNameTable[];
void d2_PositionControl(int, int, int);

/* One 0x1c-byte inventory row; d2_PopulateInventoryGrid passes 16 of them. */
typedef struct {
	int icon;
	int label;
	int pad8;
	int key;
	int pad10;
	int ent;
	int count;
} D2_ENTITY_ROW;

/* Sorts the used rows by object name (the active town's own key first, empty
 * keys last) and stacks their icon and label controls down the window. */
/* ADDRESS: GOLDTL 0x005a51c0 */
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
				strcpy(name_a, *(char**) &d2_ObjektNameTable[rows[i].key * 2]);
			}
			if (rows[j].key == *(unsigned short*) (((char (*)[0x2f4]) gm_TownTable)[gm_ActiveTownIndex] + 0x54)) {
				strcpy(name_b, "AAAAAAAAA");
			}
			else if (rows[j].key == 0) {
				strcpy(name_b, "ZZZZZZZZZ");
			}
			else {
				strcpy(name_b, *(char**) &d2_ObjektNameTable[rows[j].key * 2]);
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
			d2_PositionControl(
				((D2_CONTROL_TL*) d2_Controls)[rows[i].icon].x,
				*(int*) (d2_CurrentWindow + 8) + y,
				rows[i].icon
			);
			d2_PositionControl(
				((D2_CONTROL_TL*) d2_Controls)[rows[i].label].x,
				*(int*) (d2_CurrentWindow + 8) + y + 0x30,
				rows[i].label
			);
			y += 0x4c;
		}
	}
}
