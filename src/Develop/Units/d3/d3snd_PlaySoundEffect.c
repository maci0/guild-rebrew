#include "Develop/DieGildeAddOn/game/game_data.h"
extern float d3snd_VoiceVolumeScale;
extern float flt_127_0;

int d3snd_PrepareVoiceSample(int code, int bank, char* text, int variation);
void sb_StartVoice(int, int, int);
void sb_SetVoiceVolume(int, int);

/* ADDRESS: GOLDDETL 0x004b0ae0 */
/* ADDRESS: GOLDDE 0x004c2760 */
int d3snd_PlaySoundEffect(int sound_code, int sample_bank, int sample_text, int variation)
{
	int voice_handle;

	if (d3snd_SoundEnabled == 0) {
		return 0;
	}
	if (d3snd_TrackedVoiceListHead != 0 && *(int*) (d3snd_TrackedVoiceListHead + 8) != 0) {
		return 0;
	}
	voice_handle = d3snd_PrepareVoiceSample(sound_code, sample_bank, (char*) sample_text, variation);
	if (voice_handle != 0) {
		sb_StartVoice(voice_handle, 0, 0);
		sb_SetVoiceVolume(voice_handle, (flt_127_0 * d3snd_VoiceVolumeScale));
	}
	return voice_handle;
}
