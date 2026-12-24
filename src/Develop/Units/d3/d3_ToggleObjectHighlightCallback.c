/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d3_InvalidateSubTreeFlags(char* object, int flags);
#ifdef REBREW_GOLD
void d3_FreeObjectLightNodes(char* object, int flags);
#endif

/* ADDRESS: GOLD 0x0043e110 */
/* ADDRESS: GOLDTL 0x0043ac80 */
/* ADDRESS: GOLDDETL 0x00433a40 */
/* ADDRESS: GOLDDE 0x0043e110 */
char d3_ToggleObjectHighlightCallback(char* object, char on)
{
	if (on) {
		if (*(int*) (object + 0x218) == 5 && *object == 'r') {
			*(int*) (object + 0x218) = 6;
			*(int*) (object + 0x40) = gm_GameTicks;
			d3_InvalidateSubTreeFlags(object, 0);
			return 1;
		}
	}
	else if (*(int*) (object + 0x218) == 6) {
		*(int*) (object + 0x218) = 5;
#ifdef REBREW_GOLD
		d3_FreeObjectLightNodes(object, 0);
#endif
		d3_InvalidateSubTreeFlags(object, 0);
	}
	return 1;
}
