#include "Develop/DieGildeAddOn/game/game_data.h"
extern float d3snd_VoiceVolumeScale;

int d3snd_PrepareVoiceSample(int code, int bank, char* sample_name, int variation);
int sb_SetVoiceVolume(int*, int);
int d3snd_TrackQueuedVoice(char* voice, int queue_delay);

/* ADDRESS: GOLDTL 0x004c30a0 */
/* ADDRESS: GOLDDETL 0x004b0b50 */
/* ADDRESS: GOLDDE 0x004c27d0 */
int* d3snd_QueueSound(int code, int bank, int sample_name, int variation, int delay)
{
	int* voice;

	if (d3snd_SoundEnabled == 0) {
		return 0;
	}
	voice = (int*) d3snd_PrepareVoiceSample(code, bank, (char*) sample_name, variation);
	if (voice != 0) {
		sb_SetVoiceVolume(voice, (d3snd_VoiceVolumeScale * 127.0f));
		d3snd_TrackQueuedVoice((char*) voice, delay);
	}
	return voice;
}
