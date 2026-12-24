#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d3/d3_object.h"
#define RED(c) ((unsigned char) (c))
#define GREEN(c) ((unsigned char) (((unsigned short) (c)) >> 8))
#define BLUE(c) ((unsigned char) ((c) >> 16))
#define ALPHA(c) ((unsigned char) ((c) >> 24))

extern unsigned char msx_AudioVolumeSettings[4];

void msx_SetAmbientVolume(int);

/* ADDRESS: GOLDDETL 0x005c3af0 */
/* ADDRESS: GOLD 0x005d6060 */
/* ADDRESS: GOLDTL 0x005e2590 */
/* ADDRESS: GOLDDE 0x005d5f10 */
void msx_ApplyAudioSettings(void)
{
	float master_volume_scale;

	master_volume_scale = RED((*(unsigned long*) msx_AudioVolumeSettings)) * (1.0f / 127.0f);
	sb_SetMasterVolume((int) (GREEN((*(unsigned long*) msx_AudioVolumeSettings)) * master_volume_scale));
	SetMasterVolume((BLUE((*(unsigned long*) msx_AudioVolumeSettings)) * master_volume_scale));
	msx_SetAmbientVolume((GREEN((*(unsigned long*) msx_AudioVolumeSettings)) * master_volume_scale));
	d3snd_VoiceVolumeScale = ALPHA((*(unsigned long*) msx_AudioVolumeSettings)) * (1.0f / 127.0f);
	msx_MusicFrequency = RED((*(unsigned long*) msx_AudioExtraSettings)) * 0.25f;
}
