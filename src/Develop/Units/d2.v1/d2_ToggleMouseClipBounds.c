#include "Develop/DieGildeAddOn/game/game_data.h"
static int s_MouseRightBound;
static int s_MouseBottomBound;
static int s_MouseTopBound;
static int s_MouseLeftBound;

/* ADDRESS: GOLDTL 0x004127a0 */
void d2_ToggleMouseClipBounds(int save)
{
	if (save == 0) {
		s_MouseRightBound = d2_MouseRightBoundary;
		s_MouseBottomBound = d2_MouseBottomBoundary;
		s_MouseTopBound = d2_MouseTopBoundary;
		s_MouseLeftBound = io_MouseLeftBound;
		d2_MouseRightBoundary = 0x7d00;
		d2_MouseBottomBoundary = 0x7d00;
		d2_MouseTopBoundary = 0xffff8300;
		io_MouseLeftBound = 0xffff8300;
	} else {
		d2_MouseRightBoundary = s_MouseRightBound;
		d2_MouseBottomBoundary = s_MouseBottomBound;
		d2_MouseTopBoundary = s_MouseTopBound;
		io_MouseLeftBound = s_MouseLeftBound;
	}
}
