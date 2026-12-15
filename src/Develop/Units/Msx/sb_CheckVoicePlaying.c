#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLDDE 0x00420210 */
/* ADDRESS: GOLD 0x00426f20 */
/* ADDRESS: GOLDTL 0x00423460 */
int sb_CheckVoicePlaying(int* voice)
{
	int status;

	status = 0;
	if (sb_WaveDriver == 0) {
		return 1;
	}
	if (voice != 0 && *voice != 0 && msx_GetSampleStatus(*voice) == 4) {
		status = -1;
	}
	return status;
}
