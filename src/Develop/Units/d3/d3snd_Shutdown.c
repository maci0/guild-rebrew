#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDDETL 0x0041efd0 */
/* ADDRESS: GOLDDE 0x00425ce0 */
void d3snd_Shutdown(void)
{
	snd_ReleaseAllSampleBanks();
	if ((*(int*) &sb_Voices) != 0) {
		m_FreeTracked((*(int*) &sb_Voices));
		(*(int*) &sb_Voices) = 0;
	}
	if (sb_WaveDriver != 0) {
		msx_ReleaseWaveDriver((int*) sb_WaveDriver);
		sb_WaveDriver = 0;
	}
}
