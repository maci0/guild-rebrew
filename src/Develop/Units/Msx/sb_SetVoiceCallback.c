#include "Develop/Units/Msx/msx.h"
/* ADDRESS: GOLDTL 0x00423590 */
void sb_SetVoiceCallback(int voice, int callback)
{
	if (sb_WaveDriver != 0 && voice != 0) {
		*(int*) (voice + 0x2c) = callback;
	}
}
