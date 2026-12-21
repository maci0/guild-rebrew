#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_CursorHotspotOffsetX;
extern int d2_CursorHotspotOffsetY;

#if defined(REBREW_GOLD)
int d2_DrawMouseCursor(int, int);
#endif

/* ADDRESS: GOLDTL 0x00526b70 */
/* ADDRESS: GOLDDETL 0x0050fe20 */
/* ADDRESS: GOLDDE 0x00521ba0 */
void d2_UpdateMouseCursorOffset(void)
{
	int hotspot_x_offset;
	int hotspot_y_offset;

	hotspot_x_offset = 0;
	hotspot_y_offset = 0;
	if (d2_CursorStateId == 1) { /* NOLINT(bugprone-branch-clone): preserve native cursor state branch order. */
		hotspot_y_offset = -0x30;
	}
	else if (d2_CursorStateId == 3) { /* NOLINT(bugprone-branch-clone): preserve native cursor state branch order. */
		hotspot_x_offset = -0x28;
	}
	else if (d2_CursorStateId == 6) {
		hotspot_x_offset = -0x28;
	}
	else if (d2_CursorStateId == 8) {
		hotspot_x_offset = -0x28;
		hotspot_y_offset = -0x30;
	}
	else if (d2_CursorStateId == 7) {
		hotspot_y_offset = -0x30;
	}
#if defined(REBREW_GOLD)
	d2_DrawMouseCursor(hotspot_x_offset, hotspot_y_offset);
#else
	d2_CursorHotspotOffsetX = hotspot_x_offset;
	d2_CursorHotspotOffsetY = hotspot_y_offset;
#endif
}
