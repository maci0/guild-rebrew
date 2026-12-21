#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/Msx/msx.h"

#include <stdio.h>

int sb_StartVoice(char* o, int a, int b);

/* ADDRESS: GOLDDETL 0x00416ff0 */
/* ADDRESS: GOLDDE 0x00417cf0 */
void d3snd_PlaySource(char* source, int fade_in, int loop_count, int repeat_interval)
{
	char diagnostic_text[0x100];
	SOUND_SOURCE* sound_source = (SOUND_SOURCE*) source;

	if (source == 0 || sound_source->voice == 0) {
		return;
	}
	if (((SOUND_VOICE*) sound_source->voice)->sample == 0) {
		sprintf(diagnostic_text, "Entry-Handle missing for %s", source);
		sprintf(diagnostic_text, "3dSound-Handle is attached to %s", sound_source->objekt);
		return;
	}
	((SOUND_VOICE*) sound_source->voice)->loop_count = loop_count;
	sound_source->playbackControl = loop_count;
	sb_SetVoiceLoopCount((int*) sound_source->voice, loop_count);
	sound_source->replay = repeat_interval;
	if (sound_source->keepVoice == 0) {
		sb_StartVoice(sound_source->voice, fade_in, repeat_interval);
		sound_source->idleCounter = 0;
		return;
	}
	sb_ResumeOrStartVoice((int*) sound_source->voice);
	sound_source->idleCounter = 0;
}
