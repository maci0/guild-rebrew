/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char d3_SceneRenderListHeadSentinel[];

/* ADDRESS: GOLD 0x004556d0 */
/* ADDRESS: GOLDDETL 0x00447c50 */
/* ADDRESS: GOLDDE 0x004556e0 */
void d3_UnlinkFromRenderList(char* node)
{
	char* owner;

#ifdef REBREW_GOLD
	owner = *(char**) (node + 0x2f0);
#else
	owner = *(char**) (node + 0x2f4);
#endif
	if (*(char**) (node + 0x318) == d3_SceneRenderListHeadSentinel) {
		*(char**) (owner + 0xa4) = *(char**) (node + 0x314);
	}
	else {
		*(char**) (*(char**) (node + 0x318) + 0x314) = *(char**) (node + 0x314);
	}
	if (*(char**) (node + 0x314) == d3_SceneRenderListTailSentinel) {
		*(char**) (owner + 0xa8) = *(char**) (node + 0x318);
	}
	else {
		*(char**) (*(char**) (node + 0x314) + 0x318) = *(char**) (node + 0x318);
	}
	if (owner == ((char*) d3_ActiveScene)) {
		d3_SceneRenderListHead = *(char**) (owner + 0xa4);
		d3_SceneRenderListTail = *(char**) (owner + 0xa8);
	}
}
