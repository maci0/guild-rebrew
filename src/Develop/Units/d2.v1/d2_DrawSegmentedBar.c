/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

#ifdef REBREW_GOLD
int d2_AddElementToWindow(short x, short y, int id, int win);
#else
void d2_AddElementToWindow(int, int, int, int);
#endif

/* ADDRESS: GOLDDETL 0x0051ca50 */
/* ADDRESS: GOLDDE 0x0052eaa0 */
void d2_DrawSegmentedBar(int x0, int y, int len, int t)
{
	int w;
	int n;
	int rem;
	int i;

	w = *(short*) (d2_FileObjTable + t * 0x54 + 0x50) + 2;
	n = (len * 0.04761905f);
	rem = n % 2;
	n /= 2;
	for (i = 0; i < n; i++) {
		d2_AddElementToWindow(x0 + i * w, y, t, d2_CurrentWindowId);
	}
	if (rem != 0) {
		d2_AddElementToWindow(x0 + i * w, y, t + 1, d2_CurrentWindowId);
	}
}
