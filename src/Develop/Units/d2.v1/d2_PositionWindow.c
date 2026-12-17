/* One call after both if/else pairs: msvc6 duplicates the call tail into */
/* each arm of the second test, as the reference does. */

/* clang-format off */
#include "Develop/Units/d2.v1/d2_window_view.h"
/* clang-format on */

/* SIZE 0x3cc */

/* clang-format off */
#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d2_PositionControl(int x, int y, int slot);

/* ADDRESS: GOLDDETL 0x00465100 */
void d2_PositionWindow(int k, unsigned char center)
{
	D2_WIN* w;
	int x;
	int y;

	w = &((D2_WIN*) d2_Windows)[k];
	if (center & 1) {
		x = d2_CenterX - w->width / 2;
	}
	else {
		x = w->left;
	}
	if (center & 2) {
		y = d2_DialogCenterY - w->height / 2;
	}
	else {
		y = w->top;
	}
	d2_PositionControl(x, y, w->slot);
}
