/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int d3snd_QueueSound(void);

/* ADDRESS: GOLDDETL 0x004d14c0 */
int d3snd_QueueSoundIfAllowed(void)
{
	if (*&cut_SkipMode != 0) {
		return 0;
	}
	return d3snd_QueueSound();
}
