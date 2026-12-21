#include "Develop/Units/Msx/msx.h"

int msx_SetSampleVolume(int sampleHandle, int volume);

/* ADDRESS: GOLDDETL 0x00420620 */
/* ADDRESS: GOLD 0x00427330 */
/* ADDRESS: GOLDTL 0x00423890 */
/* ADDRESS: GOLDDE 0x00427330 */
int sb_SetVoiceVolume(int* voice, int volume)
{
	SOUND_VOICE* voiceState;
	int driverStatus;

	driverStatus = sb_WaveDriver;
	if (driverStatus != 0) {
		if (voice != 0) {
			voiceState = (SOUND_VOICE*) voice;
			if (volume >= 0 && volume <= 0x7f) {
				if (voiceState->vol != volume) {
					voiceState->vol = volume;
					return msx_SetSampleVolume(voiceState->sample_handle, volume);
				}
				return volume;
			}
			return volume;
		}
	}
	return driverStatus;
}
