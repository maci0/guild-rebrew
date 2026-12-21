/* clang-format off */
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

typedef struct {
	char pad0[0x10];
	int x10;
	int x14;
	char pad18[0x20];
} Item;

int d2_ClearAndScrollSubform(int, int, int);
void d2_ShowCenteredText(int, int, int, int, int);
void d2_DrawPersonCard(int, int, int, int, Item*, int);
void d2_EnableDialogItems(unsigned int, Item*);
extern char* txt_TextEntries[];

/* ADDRESS: GOLD 0x005c0420 */
/* ADDRESS: GOLDDE 0x005c02d0 */
int d2_LayoutAlternatePersonCandidates(int dialog, int selectedForm, int alternateForm, unsigned int n, Item* items)
{
	int y;
	int half;
	unsigned int i;

	if (n == 0) {
		return 0;
	}
	y = d2_ClearAndScrollSubform(dialog, selectedForm, alternateForm);
	half = d2_Windows[d2_CurrentWindowId].width / 2;
	d2_ShowCenteredText((int) txt_TextEntries[5789], half, 8, half * 2, 0x55);
	for (i = 0; i < n; i++) {
		items[i].x10 = (d2_Windows[d2_CurrentWindowId].width - *(short*) (d2_FileObjTable + 0x1ebd8)) / 2;
		items[i].x14 = i * 0x70 + 0x28;
		d2_DrawPersonCard(items[i].x10, i * 0x70 + 0x28, d2_CurrentWindowId, 0x56, &items[i], 1);
	}
	d2_EnableDialogItems(n, items);
	d2_Windows[d2_CurrentWindowId].scroll = y;
	d2_Windows[d2_CurrentWindowId].step = 0x70;
	return 1;
}
