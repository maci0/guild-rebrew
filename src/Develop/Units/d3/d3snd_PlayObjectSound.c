/* clang-format off */
#include "Develop/Units/Msx/client_sound.h"
/* clang-format on */

void sb_StartVoice(char* obj, int a, int b);

/* ADDRESS: GOLDDETL 0x00417130 */
/* ADDRESS: GOLDDE 0x00417e30 */
int d3snd_PlayObjectSound(char* voice, void* object, int volume, float range)
{
	SOUND_SOURCE req;
	double scaled;

	if (voice == 0 || object == 0) {
		return 0;
	}
	scaled = range * dbl_0_0254;
	req.objekt = object;
	req.playbackControl = 1;
	req.voice = voice;
	*(int*) (voice + 0xc) = 1;
	*(int*) (voice + 0x14) = 0;
	req.volume = volume;
	req.range = scaled;
	d3_UpdateSoundSourcePan(&req);
	d3_UpdateSoundSourceVolume(&req);
	if (*(int*) (voice + 0x24) == 0) {
		return 0;
	}
	sb_StartVoice(voice, 0, 0);
	return 1;
}
