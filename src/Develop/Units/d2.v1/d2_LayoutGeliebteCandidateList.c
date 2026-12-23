/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"
#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/d2.v1/gold_window.h"
/* clang-format on */
#define GELIEBTE_WINDOWS d2_Windows
#define GELIEBTE_TITLE ((int) txt_TextEntries[5788])
#else
#define GELIEBTE_WINDOWS ((D2_WIN*) d2_Windows)
#define GELIEBTE_TITLE ((int) txt_TextEntries[TXT_GELIEBTE_TITLE])
#endif
/* SIZE 0x3cc */

typedef struct {
	char pad0[0x10];
	int x10;
	int x14;
	char pad18[0x20];
} Item;
/* SIZE 0x38 */

#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#endif

int d2_ClearAndScrollSubform(int, int, int);
void d2_ShowCenteredText(int, int, int, int, int);
void d2_DrawPersonCard(int, int, int, int, Item*, int);
void d2_EnableDialogItems(unsigned int, Item*);

/* ADDRESS: GOLDDETL 0x005ae0b0 */
/* ADDRESS: GOLDDE 0x005c01c0 */
int d2_LayoutGeliebteCandidateList(int dialog, int selectedForm, int alternateForm, unsigned int n, Item* items)
{
	int y;
	int half;
	unsigned int i;

	if (n == 0) {
		return 0;
	}
	y = d2_ClearAndScrollSubform(dialog, selectedForm, alternateForm);
	half = GELIEBTE_WINDOWS[d2_CurrentWindowId].width / 2;
	d2_ShowCenteredText(GELIEBTE_TITLE, half, 8, half * 2, 0x55);
	for (i = 0; i < n; i++) {
		items[i].x10 = (GELIEBTE_WINDOWS[d2_CurrentWindowId].width - *(short*) (d2_FileObjTable + 0x1ebd8)) / 2;
		items[i].x14 = i * 0x70 + 0x28;
		d2_DrawPersonCard(items[i].x10, i * 0x70 + 0x28, d2_CurrentWindowId, 0x56, &items[i], 1);
	}
	d2_EnableDialogItems(n, items);
#if defined(REBREW_GOLD)
	d2_Windows[d2_CurrentWindowId].scroll = y;
	d2_Windows[d2_CurrentWindowId].step = 0x70;
#else
	*(int*) &((D2_WIN*) d2_Windows)[d2_CurrentWindowId].pad3c[0x21c] = y;
	*(int*) &((D2_WIN*) d2_Windows)[d2_CurrentWindowId].pad3c[0x238] = 0x70;
#endif
	return 1;
}
