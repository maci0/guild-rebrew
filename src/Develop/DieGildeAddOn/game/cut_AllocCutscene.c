/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


#include <string.h>
/* clang-format on */

#pragma intrinsic(memcpy, memset)

/* clang-format off */
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004d3330 */
/* ADDRESS: GOLDDE 0x004e5150 */
char* cut_AllocCutscene(void* src)
{
	char* p;

	p = cut_FindFreeCutscene();
	if (p != 0) {
		memcpy(p, src, 0x114);
		*(int*) p = cut_NextCutsceneId;
		if (p[0x31] == 0) {
			p[0x31] = 8;
		}
	}
	return p;
}
