#include "Develop/Units/Msx/msx.h"
#ifdef REBREW_GOLD
#define fcn_004c3140 fcn_00423a50
#endif
#define RED(c) ((unsigned char) (c))
#define GREEN(c) ((unsigned char) (((unsigned short) (c)) >> 8))
#define BLUE(c) ((unsigned char) ((c) >> 16))
#define ALPHA(c) ((unsigned char) ((c) >> 24))

extern unsigned char msx_AudioVolumeSettings[4];
extern unsigned char msx_AudioExtraSettings[4];
extern float d3snd_VoiceVolumeScale;
extern float msx_MusicFrequency;

void __cdecl SetMasterVolume(int);
void __cdecl msx_SetAmbientVolume(int);

/* ADDRESS: GOLDDE 0x005c3af0 */
void __cdecl msx_ApplyAudioSettings(void)
{
	float s;

	s = RED((*(unsigned long*)msx_AudioVolumeSettings)) * (1.0f / 127.0f);
	sb_SetMasterVolume((int) (GREEN((*(unsigned long*)msx_AudioVolumeSettings)) * s));
	SetMasterVolume((BLUE((*(unsigned long*)msx_AudioVolumeSettings)) * s));
	msx_SetAmbientVolume((GREEN((*(unsigned long*)msx_AudioVolumeSettings)) * s));
	d3snd_VoiceVolumeScale = ALPHA((*(unsigned long*)msx_AudioVolumeSettings)) * (1.0f / 127.0f);
	msx_MusicFrequency = RED((*(unsigned long*)msx_AudioExtraSettings)) * 0.25f;
}
