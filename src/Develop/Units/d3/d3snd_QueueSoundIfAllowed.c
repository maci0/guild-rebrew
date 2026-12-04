#include "Develop/DieGildeAddOn/game/game_data.h"


int __cdecl d3snd_QueueSound(void);

/* ADDRESS: GOLDDE 0x004d14c0 */
int __cdecl d3snd_QueueSoundIfAllowed(void)
{
	if (*&cut_SkipMode != 0) {
		return 0;
	}
	return d3snd_QueueSound();
}
