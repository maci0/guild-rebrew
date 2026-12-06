#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#define DYNASTY_WINDOWS d2_Windows
#define DYNASTY_TITLE (*(int*)0x0143fc00)
#define DYNASTY_LABELS ((int*)0x0143fc04)
#else
#define DYNASTY_WINDOWS ((D2_WIN*)d2_Windows)
#define DYNASTY_TITLE d2_DynastyTitleText
#define DYNASTY_LABELS d2_DynastyLabelsText
#endif
/* SIZE 0x3cc */

typedef struct
{
	char pad0[0x10];
	int x10;
	int x14;
	char pad18[0x14];
	int x2c;
	char pad30[8];
} Item;
/* SIZE 0x38 */

#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#endif
extern int d2_DynastyTitleText;
extern int d2_DynastyLabelsText[];

int d2_ClearAndScrollSubform(int, int, int);
void d2_ShowCenteredText(int, int, int, int, int);
void d2_DrawPersonCard(int, int, int, int, Item*, int);
void d2_EnableDialogItems(unsigned int, Item*);

/* ADDRESS: GOLDDE 0x005addb0 */
int d2_LayoutDynastyCandidateList(int a1, int a2, int a3, unsigned int n, Item* items)
{
	int y;
	int half;
	unsigned int i;

	if (n == 0) {
		return 0;
	}
	y = d2_ClearAndScrollSubform(a1, a2, a3);
	half = DYNASTY_WINDOWS[d2_CurrentWindowId].width / 2;
	d2_ShowCenteredText(DYNASTY_TITLE, half, 8, half * 2, 0x55);
	for (i = 0; i < n; i++) {
		items[i].x10 = 0x4b;
		items[i].x14 = i * 0x70 + 0x28;
		d2_DrawPersonCard(0x4b, i * 0x70 + 0x28, d2_CurrentWindowId, 0x56, &items[i], 1);
		d2_CreateRightAlignedText(DYNASTY_LABELS[items[i].x2c], 0x14a, i * 0x70 + 0x28 + 0x1e, 200, 0x55);
	}
	d2_EnableDialogItems(n, items);
#if defined(REBREW_GOLD)
	d2_Windows[d2_CurrentWindowId].scroll = y;
	d2_Windows[d2_CurrentWindowId].step = 0x70;
#else
	*(int*) &((D2_WIN*)d2_Windows)[d2_CurrentWindowId].pad3c[0x21c] = y;
	*(int*) &((D2_WIN*)d2_Windows)[d2_CurrentWindowId].pad3c[0x238] = 0x70;
#endif
	return 1;
}
