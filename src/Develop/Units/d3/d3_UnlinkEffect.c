/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char d3_SceneRenderListHeadSentinel[788];
/* clang-format on */
extern int g_fb9598;

/* ADDRESS: GOLD 0x004556d0 */
/* ADDRESS: GOLDDE 0x004556e0 */
void d3_UnlinkEffect(char* node)
{
	char* prev;
	char* owner;

	prev = *(char**) (node + 0x318);
	owner = *(char**) (node + 0x2f0);
	if (prev == (char*) d3_SceneRenderListHeadSentinel) {
		*(int*) (owner + 0xa4) = *(int*) (node + 0x314);
	}
	else {
		*(int*) (prev + 0x314) = *(int*) (node + 0x314);
	}
	prev = *(char**) (node + 0x314);
	if (prev == (char*) d3_SceneRenderListTailSentinel) {
		*(int*) (owner + 0xa8) = *(int*) (node + 0x318);
	}
	else {
		*(int*) (prev + 0x318) = *(int*) (node + 0x318);
	}
	if (owner == d3_ActiveScene) {
		d3_SceneRenderListHead = *(char**) (owner + 0xa4);
		g_fb9598 = *(int*) (owner + 0xa8);
	}
}
