/* clang-format off */
#include "Develop/Units/d2.v1/gold_window.h"
/* clang-format on */

/* SIZE 0x3c4 */

typedef struct {
	char pad0[0x10];
	int x10;
	int x14;
	char pad18[0x14];
	int x2c;
	char pad30[4];
	int x34;
} Item;
/* SIZE 0x38 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"

int d2_ClearAndScrollSubform(int, int, int);
void io_FormatTextBuffer(void*, int, ...);
void d2_ShowCenteredText(int, int, int, int, int);
void d2_DrawPersonCard(int, int, int, int, Item*, int);
void d2_EnableDialogItems(unsigned int, Item*);

/* ADDRESS: GOLDDE 0x005c0650 */
int d2_LayoutScrolledItemDialog(int dialogId, int formId, int altFormId, unsigned int n, Item* items)
{
	int y;
	char buf[0x200];
	int half;
	unsigned int i;

	if (n == 0) {
		return 0;
	}
	y = d2_ClearAndScrollSubform(dialogId, formId, altFormId);
	half = d2_Windows[d2_CurrentWindowId].width / 2;
	io_FormatTextBuffer(buf, 0x16a7, items[0].x34 + 0x253);
	d2_ShowCenteredText((int) buf, half, 8, half * 2, 0x55);
	for (i = 0; i < n; i++) {
		items[i].x10 = 0x4b;
		items[i].x14 = i * 0x70 + 0x28;
		d2_DrawPersonCard(0x4b, i * 0x70 + 0x28, d2_CurrentWindowId, 0x56, &items[i], 1);
		d2_CreateRightAlignedText((int) txt_TextEntries[5800 + items[i].x2c], 0x14a, i * 0x70 + 0x28 + 0x1e, 200, 0x55);
	}
	d2_EnableDialogItems(n, items);
	d2_Windows[d2_CurrentWindowId].scroll = y;
	d2_Windows[d2_CurrentWindowId].step = 0x70;
	return 1;
}
