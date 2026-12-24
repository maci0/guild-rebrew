#ifdef REBREW_GOLD
void d3_InvalidateSubTreeFlags(int, int);
void d3_FreeObjectLightNodes(int, int);

extern volatile int gm_GameTicks;
/* ADDRESS: GOLD 0x0043e110 */
/* ADDRESS: GOLDDE 0x0043e110 */
unsigned char d3_ToggleObjectHighlightCallback(int obj, unsigned char flag)
{
	if (flag != 0) {
		if (*(int*) (obj + 0x218) == 5 && *(unsigned char*) obj == 0x72) {
			*(int*) (obj + 0x218) = 6;
			*(int*) (obj + 0x40) = gm_GameTicks;
			d3_InvalidateSubTreeFlags(obj, 0);
			return 1;
		}
	}
	else if (*(int*) (obj + 0x218) == 6) {
		*(int*) (obj + 0x218) = 5;
		d3_FreeObjectLightNodes(obj, 0);
		d3_InvalidateSubTreeFlags(obj, 0);
	}
	return 1;
}
#else
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d3_InvalidateSubTreeFlags(char* p, int a);

/* ADDRESS: GOLDTL 0x0043ac80 */
/* ADDRESS: GOLDDETL 0x00433a40 */
char d3_ToggleObjectHighlightCallback(char* a, char on)
{
	if (on) {
		if (*(int*) (a + 0x218) == 5 && *a == 'r') {
			*(int*) (a + 0x218) = 6;
			*(int*) (a + 0x40) = gm_GameTicks;
			d3_InvalidateSubTreeFlags(a, 0);
			return 1;
		}
	}
	else if (*(int*) (a + 0x218) == 6) {
		*(int*) (a + 0x218) = 5;
		d3_InvalidateSubTreeFlags(a, 0);
	}
	return 1;
}
#endif
