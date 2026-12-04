#include "Develop/DieGildeAddOn/game/game_data.h"


int __cdecl d3snd_PlaySoundEffect(void);

/* ADDRESS: GOLDDE 0x004d14a0 */
int __cdecl d3snd_PlaySoundEffectIfAllowed(void)
{
	if (*&cut_SkipMode != 0) {
		return 0;
	}
	return d3snd_PlaySoundEffect();
}
