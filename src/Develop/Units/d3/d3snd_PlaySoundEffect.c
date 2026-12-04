


#include "Develop/DieGildeAddOn/game/game_data.h"
extern float d3snd_VoiceVolumeScale;
extern float flt_127_0;

int __cdecl d3snd_PrepareVoiceSample(int, int, int, int);
void __cdecl sb_StartVoice(int, int, int);
void __cdecl sb_SetVoiceVolume(int, int);

/* ADDRESS: GOLDDE 0x004b0ae0 */
int __cdecl d3snd_PlaySoundEffect(int a, int b, int c, int d)
{
	int h;

	if (d3snd_SoundEnabled == 0)
		return 0;
	if (d3snd_TrackedVoiceListHead != 0 && *(int*) (d3snd_TrackedVoiceListHead + 8) != 0)
		return 0;
	h = d3snd_PrepareVoiceSample(a, b, c, d);
	if (h != 0) {
		sb_StartVoice(h, 0, 0);
		sb_SetVoiceVolume(h, (d3snd_VoiceVolumeScale * flt_127_0));
	}
	return h;
}
