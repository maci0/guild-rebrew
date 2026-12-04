#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_CursorHotspotOffsetX;
extern int d2_CursorHotspotOffsetY;


#if defined(REBREW_GOLD)
int __cdecl d2_DrawMouseCursor(int, int);
#endif

/* ADDRESS: GOLDTL 0x00526b70 */
/* ADDRESS: GOLDDE 0x0050fe20 */
void __cdecl d2_UpdateMouseCursorOffset(void)
{
	int a;
	int b;

	a = 0;
	b = 0;
	if (d2_CursorStateId == 1) {
		b = -0x30;
	} else if (d2_CursorStateId == 3) {
		a = -0x28;
	} else if (d2_CursorStateId == 6) {
		a = -0x28;
	} else if (d2_CursorStateId == 8) {
		a = -0x28;
		b = -0x30;
	} else if (d2_CursorStateId == 7) {
		b = -0x30;
	}
#if defined(REBREW_GOLD)
	d2_DrawMouseCursor(a, b);
#else
	d2_CursorHotspotOffsetX = a;
	d2_CursorHotspotOffsetY = b;
#endif
}
