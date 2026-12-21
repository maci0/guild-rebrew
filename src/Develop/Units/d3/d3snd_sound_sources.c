#include "Develop/Units/Msx/client_sound.h"

#include <string.h>

#if defined(REBREW_GOLD)
#define sound_objekt_link_offset 0x20c
#else
#define sound_objekt_link_offset 0x210
#endif

/* ADDRESS: GOLD 0x00417710 */
/* ADDRESS: GOLDDETL 0x00416a10 */
/* ADDRESS: GOLDDE 0x00417710 */
SOUND_SOURCE* d3snd_AttachSoundSource(char* voice, char* objekt, int volume, float range)
{
	SOUND_SOURCE* source = 0;
	double scaled;

	if (voice != 0 && objekt != 0 && *(SOUND_SOURCE**) (objekt + sound_objekt_link_offset) == 0) {
		source = d3snd_FindFreeSource();
		if (source != 0 && *(char**) (voice + 4) != 0) {
			d3snd_SetVoiceFlag0x10((int*) voice, 1);
			strncpy(source->name, *(char**) (voice + 4) + 4, 50);
			scaled = range * dbl_0_0254;
			source->objekt = objekt;
			*(SOUND_SOURCE**) (objekt + sound_objekt_link_offset) = source;
			source->voice = voice;
			source->volume = volume;
			source->range = scaled;
			source->keepVoice = 1;
			d3_UpdateSoundSourceVolume(source);
			d3_UpdateSoundSourcePan(source);
			source->keepVoice = 0;
			source->idleCounter = 0;
		}
	}
	return source;
}

/* ADDRESS: GOLDDETL 0x00416b00 */
/* ADDRESS: GOLDDE 0x00417800 */
SOUND_SOURCE* d3snd_FindFreeSource(void)
{
	int source_index = 0;
	SOUND_SOURCE* free_source = 0;
	SOUND_SOURCE* sound_source_table;
	int sound_source_count;

	sound_source_table = (tp_SoundSources);
	if (sound_source_table != 0) {
		sound_source_count = d3snd_SourceCount;
		for (; source_index < sound_source_count; source_index++) {
			if (sound_source_table[source_index].objekt == 0) {
				free_source = &sound_source_table[source_index];
				break;
			}
		}
	}
	return free_source;
}
