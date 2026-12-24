/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* SIZE 0x3cc */

typedef struct {
	unsigned short* x0;
	char pad4[0xc];
	int x10;
	int x14;
	char pad18[0x14];
	int x2c;
	char pad30[8];
} Item;
/* SIZE 0x38 */

extern Win_1015f40 d2_Windows[0x60];
#include "Develop/Units/vfs/txt_text_ids.h"

int d2_ClearAndScrollSubform(int, int, int);
void io_FormatTextBuffer(void*, int, ...);
void d2_ShowCenteredText(int, int, int, int, int);
void d2_DrawPersonCard(int, int, int, int, Item*, int);
void d2_EnableDialogItems(unsigned int, Item*);

/* ADDRESS: GOLDDETL 0x005ae1b0 */
int d2_LayoutTrialCandidateList(int dialogId, int formId, int altFormId, unsigned int n, Item* items)
{
	int y;
	char buf[0x100];
	int half;
	unsigned int i;

	if (n == 0) {
		return 0;
	}
	y = d2_ClearAndScrollSubform(dialogId, formId, altFormId);
	half = ((D2_WIN*) d2_Windows)[d2_CurrentWindowId].width / 2;
	io_FormatTextBuffer(buf, (int) "%1N3", *items[0].x0);
	d2_ShowCenteredText((int) buf, half, 8, half * 2, 0x55);
	d2_ShowCenteredText((int) txt_TextEntries[5790], half, 0x20, half * 2, 0x55);
	io_FormatTextBuffer(buf, (int) "%1N3", *items[1].x0);
	d2_ShowCenteredText((int) buf, half, 0x38, half * 2, 0x55);
	for (i = 0; i < n; i++) {
		items[i].x10 = 0x4b;
		items[i].x14 = i * 0x70 + 0x52;
		d2_DrawPersonCard(0x4b, i * 0x70 + 0x52, d2_CurrentWindowId, 0x56, &items[i], 1);
		d2_CreateRightAlignedText((int) txt_TextEntries[5791 + items[i].x2c], 0x14a, i * 0x70 + 0x52 + 0x1e, 200, 0x55);
	}
	d2_EnableDialogItems(n, items);
	*(int*) &((D2_WIN*) d2_Windows)[d2_CurrentWindowId].pad3c[0x21c] = y;
	*(int*) &((D2_WIN*) d2_Windows)[d2_CurrentWindowId].pad3c[0x238] = 0x70;
	return 1;
}
