/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int d3snd_PlaySoundEffect(void);

/* ADDRESS: GOLDDETL 0x004d14a0 */
int d3snd_PlaySoundEffectIfAllowed(void)
{
	if (*&cut_SkipMode != 0) {
		return 0;
	}
	return d3snd_PlaySoundEffect();
}
