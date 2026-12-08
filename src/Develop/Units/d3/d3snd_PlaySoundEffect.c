


#include "Develop/DieGildeAddOn/game/game_data.h"
extern float d3snd_VoiceVolumeScale;
extern float flt_127_0;

int d3snd_PrepareVoiceSample(int code, int bank, char* text, int variation);
void sb_StartVoice(int, int, int);
void sb_SetVoiceVolume(int, int);

/* ADDRESS: GOLDDE 0x004b0ae0 */
int d3snd_PlaySoundEffect(int a, int b, int c, int d)
{
	int h;

	if (d3snd_SoundEnabled == 0)
		return 0;
	if (d3snd_TrackedVoiceListHead != 0 && *(int*) (d3snd_TrackedVoiceListHead + 8) != 0)
		return 0;
	h = d3snd_PrepareVoiceSample(a, b, (char*) c, d);
	if (h != 0) {
		sb_StartVoice(h, 0, 0);
		sb_SetVoiceVolume(h, (flt_127_0 * d3snd_VoiceVolumeScale));
	}
	return h;
}
