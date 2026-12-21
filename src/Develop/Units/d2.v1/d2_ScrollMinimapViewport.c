/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_CityMapScrollX;
extern int d2_CityMapScrollY;

/* ADDRESS: GOLDDE 0x005a7bc0 */
int d2_ScrollMinimapViewport(char* widget)
{
	int r;
	int x;
	int y;

	r = 0;
	x = *(int*) (widget + 0x258);
	d2_CityMapScrollX = x;
	y = *(int*) (widget + 0x248);
	if (io_ActiveCursorX <= io_MouseLeftBound) {
		x -= 10;
	}
	else if (io_ActiveCursorX >= d2_MouseRightBoundary) {
		x += 10;
	}
	if (io_ActiveCursorY <= d2_MouseTopBoundary) {
		y -= 10;
	}
	else if (io_ActiveCursorY >= d2_MouseBottomBoundary) {
		y += 10;
	}
	if (io_UpKeyDown != 0) {
		y -= 10;
	}
	else if (io_DownKeyDown != 0) {
		y += 10;
	}
	else if (io_LeftKeyDown != 0) {
		x -= 10;
	}
	else if (io_RightKeyDown != 0) {
		x += 10;
	}
	d2_CityMapScrollX = x < 0 ? 0 : x;
	if (d2_CityMapWidth - 0x200 < d2_CityMapScrollX) {
		d2_CityMapScrollX = d2_CityMapWidth - 0x200;
	}
	d2_CityMapScrollY = y < 0 ? 0 : y;
	if (d2_CityMapHeight - 0x168 < d2_CityMapScrollY) {
		d2_CityMapScrollY = d2_CityMapHeight - 0x168;
	}
	if (d2_CityMapScrollX != *(int*) (widget + 0x258) || d2_CityMapScrollY != *(int*) (widget + 0x248)) {
		*(int*) (widget + 0x258) = d2_CityMapScrollX;
		*(int*) (widget + 0x248) = d2_CityMapScrollY;
		r = 1;
	}
	return r;
}
