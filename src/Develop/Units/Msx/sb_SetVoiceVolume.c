#include "Develop/Units/Msx/msx.h"

int msx_SetSampleVolume(int sampleHandle, int volume);

/* ADDRESS: GOLDDE 0x00420620 */
/* ADDRESS: GOLD 0x00427330 */
/* ADDRESS: GOLDTL 0x00423890 */
int sb_SetVoiceVolume(int* voice, int volume)
{
	int driverStatus;

	driverStatus = sb_WaveDriver;
	if (driverStatus != 0) {
		if (voice != 0) {
			if (volume >= 0 && volume <= 0x7f) {
				if (voice[9] != volume) {
					voice[9] = volume;
					return msx_SetSampleVolume(voice[0], volume);
				}
				return volume;
			}
			return volume;
		}
	}
	return driverStatus;
}
