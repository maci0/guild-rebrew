#include "Develop/DieGildeAddOn/game/game_data.h"
/* ADDRESS: GOLDTL 0x004127a0 */
void __cdecl d2_ToggleMouseClipBounds(int save)
{
	int a;
	int b;
	int c;

	if (save == 0) {
		a = d2_MouseRightBoundary;
		b = d2_MouseBottomBoundary;
		c = io_MouseLeftBound;
		*(int*) 0x6b5c64 = a;
		*(int*) 0x6b5c6c = b;
		*(int*) 0x6b5c70 = d2_MouseTopBoundary;
		d2_MouseRightBoundary = 0x7d00;
		d2_MouseBottomBoundary = 0x7d00;
		*(int*) 0x6b5c74 = c;
		d2_MouseTopBoundary = 0xffff8300;
		io_MouseLeftBound = 0xffff8300;
	} else {
		c = *(int*) 0x6b5c74;
		a = *(int*) 0x6b5c64;
		b = *(int*) 0x6b5c6c;
		d2_MouseRightBoundary = a;
		d2_MouseBottomBoundary = b;
		d2_MouseTopBoundary = *(int*) 0x6b5c70;
		io_MouseLeftBound = c;
	}
}
