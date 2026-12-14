#include "Develop/Units/Msx/msx.h"
extern char* sb_Voices;

void snd_ReleaseAllSampleBanks(void);
void m_FreeTracked(int);
int msx_ReleaseWaveDriver(int*);

/* ADDRESS: GOLDDE 0x0041efd0 */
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
