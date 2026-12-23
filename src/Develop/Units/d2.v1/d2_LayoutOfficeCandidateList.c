/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_win.h"
/* clang-format on */
/* SIZE 0x3cc */

typedef struct {
	char pad0[0x10];
	int x10;
	int x14;
	char pad18[0x1c];
	int x34;
} Item;
/* SIZE 0x38 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#endif
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
#include "Develop/DieGildeAddOn/game/aemter.h"
/* clang-format on */
#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/d2.v1/gold_window.h"
/* clang-format on */
#define OFFICE_WINDOWS d2_Windows
#define OFFICE_TITLE ((int) txt_TextEntries[5802])
#define OFFICE_NAMES (&txt_TextEntries[TXT_OFFICE_NAMES])
#else
#define OFFICE_WINDOWS ((D2_WIN*) d2_Windows)
#define OFFICE_TITLE ((int) txt_TextEntries[TXT_OFFICE_TITLE])
#define OFFICE_NAMES (&txt_TextEntries[TXT_OFFICE_NAMES])
#endif

int d2_ClearAndScrollSubform(int, int, int);
void d2_ShowCenteredText(int, int, int, int, int);
void d2_DrawPersonCard(int, int, int, int, Item*, int);
void d2_EnableDialogItems(unsigned int, Item*);

/* ADDRESS: GOLDDETL 0x005ae560 */
/* ADDRESS: GOLDDE 0x005c0790 */
int d2_LayoutOfficeCandidateList(int dialog, int selectedForm, int alternateForm, unsigned int n, Item* items)
{
	int y;
	int half;
	int pos;
	int cat;
	unsigned int i;

	if (n == 0) {
		return 0;
	}
	y = d2_ClearAndScrollSubform(dialog, selectedForm, alternateForm);
	half = OFFICE_WINDOWS[d2_CurrentWindowId].width / 2;
	d2_ShowCenteredText(OFFICE_TITLE, half, 8, half * 2, 0x55);
	pos = 0x28;
	cat = 0x28;
	for (i = 0; i < n; i++) {
		if (items[i].x34 != cat) {
			cat = items[i].x34;
			d2_ShowCenteredText((int) OFFICE_NAMES[cat], half, pos, half * 2, 0x55);
			pos += 0x19;
		}
		items[i].x10 = 0x4b;
		items[i].x14 = pos;
		d2_DrawPersonCard(0x4b, pos, d2_CurrentWindowId, 0x56, &items[i], 1);
		pos += 0x70;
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
