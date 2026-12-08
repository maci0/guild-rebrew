#include "Develop/DieGildeAddOn/game/game_data.h"
extern float d3snd_VoiceVolumeScale;

int d3snd_PrepareVoiceSample(int code, int bank, char* text, int variation);
int sb_SetVoiceVolume(int*, int);
int d3snd_TrackQueuedVoice(char* a0, int a1);


/* ADDRESS: GOLDTL 0x004c30a0 */
/* ADDRESS: GOLDDE 0x004b0b50 */
int* d3snd_QueueSound(int code, int arg2, int text, int variation, int delay)
{
	int* p;

	if (d3snd_SoundEnabled == 0)
		return 0;
	p = (int*) d3snd_PrepareVoiceSample(code, arg2, (char*) text, variation);
	if (p != 0) {
		sb_SetVoiceVolume(p, (d3snd_VoiceVolumeScale * 127.0f));
		d3snd_TrackQueuedVoice((char*) p, delay);
	}
	return p;
}
