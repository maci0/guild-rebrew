#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"
/* SIZE 0x3cc */

typedef struct {
	char pad0[0x10];
	int card_x;
	int card_y;
	char pad18[0x20];
} Item;
/* SIZE 0x38 */

extern Win_1015f40 d2_Windows[0x60];
#include "Develop/Units/vfs/txt_text_ids.h"

int d2_ClearAndScrollSubform(int, int, int);
void d2_ShowCenteredText(int, int, int, int, int);
void d2_DrawPersonCard(int, int, int, int, Item*, int);
void d2_EnableDialogItems(unsigned int, Item*);

/* ADDRESS: GOLDDETL 0x005adfb0 */
int d2_LayoutDialogItemGrid(int dialogId, int stage, int textStage, unsigned int item_count, Item* items)
{
	int scroll_limit;
	int half_width;
	unsigned int i;

	if (item_count == 0) {
		return 0;
	}
	scroll_limit = d2_ClearAndScrollSubform(dialogId, stage, textStage);
	half_width = ((D2_WIN*) d2_Windows)[d2_CurrentWindowId].width / 2;
	d2_ShowCenteredText((int) txt_TextEntries[5788], half_width, 8, half_width * 2, 0x55);
	for (i = 0; i < item_count; i++) {
		items[i].card_x =
			(((D2_WIN*) d2_Windows)[d2_CurrentWindowId].width - *(short*) (d2_FileObjTable + 0x1ebd8)) / 2;
		items[i].card_y = i * 0x70 + 0x28;
		d2_DrawPersonCard(items[i].card_x, i * 0x70 + 0x28, d2_CurrentWindowId, 0x56, &items[i], 1);
	}
	d2_EnableDialogItems(item_count, items);
	*(int*) &((D2_WIN*) d2_Windows)[d2_CurrentWindowId].pad3c[0x21c] = scroll_limit;
	*(int*) &((D2_WIN*) d2_Windows)[d2_CurrentWindowId].pad3c[0x238] = 0x70;
	return 1;
}
