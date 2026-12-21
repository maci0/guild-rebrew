/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"

#include "Develop/Units/Msx/client_sound.h"
/* clang-format on */

void sb_StopVoice(char*, int);
int sb_CheckVoicePlaying(char*);

#ifdef REBREW_GOLD
enum {
	d3snd_OBJEKT_SCENE_OFFSET = 0x208
};
#else
enum {
	d3snd_OBJEKT_SCENE_OFFSET = 0x20c
};
#endif

/* ADDRESS: GOLD 0x00417840 */

/* Updates the positional sound sources: silences the ones outside the
 * current room, pans the others and releases finished voices. */
/* ADDRESS: GOLDDETL 0x00416b40 */
/* ADDRESS: GOLDDE 0x00417840 */
void d3snd_UpdateSoundSources(void)
{
	int i;

	if (tp_SoundSources == 0) {
		return;
	}
	for (i = 0; i < d3snd_SourceCount; i++) {
		if (tp_SoundSources[i].objekt == 0) {
			continue;
		}
		if (*(char**) (tp_SoundSources[i].objekt + d3snd_OBJEKT_SCENE_OFFSET) != ((char*) d3_ActiveScene)) {
			if (tp_SoundSources[i].voice == 0) {
				continue;
			}
			sb_StopVoice(tp_SoundSources[i].voice, 0);
			*(unsigned int*) (tp_SoundSources[i].voice + 0x14) |= 8;
			if (tp_SoundSources[i].keepVoice == 0) {
				d3snd_SetVoiceFlag0x10((int*) tp_SoundSources[i].voice, 0);
				tp_SoundSources[i].voice = 0;
			}
			continue;
		}
		d3_UpdateSoundSourceVolume(&tp_SoundSources[i]);
		d3_UpdateSoundSourcePan(&tp_SoundSources[i]);
		if (tp_SoundSources[i].voice == 0 || sb_CheckVoicePlaying(tp_SoundSources[i].voice) != 0) {
			continue;
		}
		tp_SoundSources[i].idleCounter++;
		if (tp_SoundSources[i].idleCounter > 500 && tp_SoundSources[i].keepVoice == 0) {
			if (tp_SoundSources[i].playbackControl != 0) {
				d3snd_StopSourceVoice(&tp_SoundSources[i]);
			}
			else {
				d3snd_SetVoiceFlag0x10((int*) tp_SoundSources[i].voice, 0);
				*(unsigned int*) (tp_SoundSources[i].voice + 0x14) |= 8;
				tp_SoundSources[i].voice = 0;
			}
		}
	}
}
