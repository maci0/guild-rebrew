/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"


#include "Develop/DieGildeAddOn/game/ch_motion.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004d1420 */
char* cut_CreateCharacterAtPosition(char* resource, float* position)
{
	if (*&cut_SkipMode != 0) {
		return 0;
	}
	return ch_CreateAtPosition(resource, position);
}
