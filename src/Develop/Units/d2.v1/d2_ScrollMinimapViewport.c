#include "Develop/Units/d3/d3_object.h"
extern short io_ActiveCursorX;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_774a58;
extern int g_774a4c;

int __cdecl d2_ScrollMinimapViewport(char* widget)
{
	int r;
	int x;
	int y;

	r = 0;
	x = *(int*) (widget + 0x258);
	g_774a58 = x;
	y = *(int*) (widget + 0x248);
	if (io_ActiveCursorX <= g_6b5c80) {
		x -= 10;
	} else if (io_ActiveCursorX >= d2_MouseRightBoundary) {
		x += 10;
	}
	if (io_ActiveCursorY <= d2_MouseTopBoundary) {
		y -= 10;
	} else if (io_ActiveCursorY >= d2_MouseBottomBoundary) {
		y += 10;
	}
	if (g_14cf7c8 != 0) {
		y -= 10;
	} else if (g_14cf7d0 != 0) {
		y += 10;
	} else if (g_14cf7cb != 0) {
		x -= 10;
	} else if (g_14cf7cd != 0) {
		x += 10;
	}
	g_774a58 = x < 0 ? 0 : x;
	if (g_778d24 - 0x200 < g_774a58) {
		g_774a58 = g_778d24 - 0x200;
	}
	g_774a4c = y < 0 ? 0 : y;
	if (g_778d20 - 0x168 < g_774a4c) {
		g_774a4c = g_778d20 - 0x168;
	}
	if (g_774a58 != *(int*) (widget + 0x258) || g_774a4c != *(int*) (widget + 0x248)) {
		*(int*) (widget + 0x258) = g_774a58;
		*(int*) (widget + 0x248) = g_774a4c;
		r = 1;
	}
	return r;
}
