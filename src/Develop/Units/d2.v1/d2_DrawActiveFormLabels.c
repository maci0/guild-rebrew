/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
/* clang-format on */
extern char d2_FormPageWindows[];
int d2_SelectFont(int);
int d2_DrawWordWrappedText(int, int, int, int, int, int, int);

/* ADDRESS: GOLDTL 0x00532b40 */
void d2_DrawActiveFormLabels(void)
{
	int rec;
	int idx;
	int v;
	int* tbl;

	d2_SelectFont(0x54);
	for (rec = (int) d2_FormPageWindows; rec < ((int) d2_FormPageWindows + 0x8340); rec += 0x2bc) {
		if (*(int*) (rec + 0x18c) != 1) {
			continue;
		}
		idx = *(int*) rec * 972;
		v = *(int*) (d2_WindowElementIdView + idx);
		tbl = (int*) *(int*) &d2_Controls;
		if (tbl[v * 189 + 18] != 0) {
			continue;
		}
		d2_DrawWordWrappedText(
			*(int*) (((int) d2_Windows + 0x4) + idx),
			*(int*) (((int) d2_Windows + 0x8) + idx) - 0x14,
			0xa0,
			0x60,
			d2_ScreenSurface,
			rec + 0x230,
			0x20
		);
	}
}
