#include "Develop/DieGildeAddOn/game/game_data.h"
static int s_MouseRightBound;
static int s_MouseBottomBound;
static int s_MouseTopBound;
static int s_MouseLeftBound;

/* ADDRESS: GOLDTL 0x004127a0 */
void d2_ToggleMouseClipBounds(int save)
{
	int a;
	int b;
	int c;
	int d;

	if (save == 0) {
		a = d2_MouseRightBoundary;
		b = d2_MouseBottomBoundary;
		c = io_MouseLeftBound;
		s_MouseRightBound = a;
		s_MouseBottomBound = b;
		s_MouseTopBound = c;
		s_MouseLeftBound = d2_MouseTopBoundary;
		d2_MouseRightBoundary = 0x7d00;
		d2_MouseBottomBoundary = 0x7d00;
		d2_MouseTopBoundary = 0xffff8300;
		io_MouseLeftBound = 0xffff8300;
	}
	else {
		a = s_MouseRightBound;
		b = s_MouseBottomBound;
		c = s_MouseLeftBound;
		d = s_MouseTopBound;
		d2_MouseRightBoundary = a;
		d2_MouseBottomBoundary = b;
		io_MouseLeftBound = c;
		d2_MouseTopBoundary = d;
	}
}
