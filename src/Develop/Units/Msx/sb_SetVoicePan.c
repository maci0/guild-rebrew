#include "Develop/Units/Msx/msx.h"

int msx_SetSamplePan(int sampleHandle, int pan);

/* ADDRESS: GOLDDE 0x004205e0 */
/* ADDRESS: GOLD 0x004272f0 */
/* ADDRESS: GOLDTL 0x00423850 */
int sb_SetVoicePan(int* voice, int pan)
{
	int driverStatus;

	driverStatus = sb_WaveDriver;
	if (driverStatus != 0) {
		if (voice != 0) {
			if (pan >= 0 && pan <= 0x7f) {
				if (voice[0xa] != pan) {
					voice[0xa] = pan;
					return msx_SetSamplePan(voice[0], pan);
				}
				return pan;
			}
			return pan;
		}
	}
	return driverStatus;
}
