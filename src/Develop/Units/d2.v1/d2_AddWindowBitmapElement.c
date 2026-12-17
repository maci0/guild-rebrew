/* clang-format off */
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004692c0 */
/* ADDRESS: GOLDDETL 0x0045cc40 */
int d2_AddWindowBitmapElement(int dx, int dy, int width, int height, int src, int win)
{
	int r;

	r = d2_CreateBitmapElement(
		((D2_WIN*) d2_Windows)[win].left + dx,
		((D2_WIN*) d2_Windows)[win].top + dy,
		width,
		height,
		(char*) src
	);
	d2_AddWindowChild(r, win);
	return r;
}
