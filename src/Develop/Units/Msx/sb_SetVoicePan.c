#include "Develop/Units/Msx/msx.h"

int msx_SetSamplePan(int sampleHandle, int pan);

/* ADDRESS: GOLDDETL 0x004205e0 */
/* ADDRESS: GOLD 0x004272f0 */
/* ADDRESS: GOLDTL 0x00423850 */
/* ADDRESS: GOLDDE 0x004272f0 */
int sb_SetVoicePan(int* voice, int pan)
{
	SOUND_VOICE* voiceState;
	int driverStatus;

	driverStatus = sb_WaveDriver;
	if (driverStatus != 0) {
		if (voice != 0) {
			voiceState = (SOUND_VOICE*) voice;
			if (pan >= 0 && pan <= 0x7f) {
				if (voiceState->pan != pan) {
					voiceState->pan = pan;
					return msx_SetSamplePan(voiceState->sample_handle, pan);
				}
				return pan;
			}
			return pan;
		}
	}
	return driverStatus;
}
