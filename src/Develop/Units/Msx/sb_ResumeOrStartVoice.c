#include "Develop/Units/Msx/msx.h"

void sb_StartVoice(int*, int, int);

/* ADDRESS: GOLDDE 0x00420300 */
/* ADDRESS: GOLD 0x00427010 */
/* ADDRESS: GOLDTL 0x00423550 */
void sb_ResumeOrStartVoice(int* voice)
{
	if (sb_WaveDriver != 0 && voice[0] != 0) {
		if (*(int*) (voice[1] + 0x38) == 0) {
			sb_StartVoice(voice, 0, 0);
			return;
		}
		msx_ResumeSample(voice[0]);
	}
}
