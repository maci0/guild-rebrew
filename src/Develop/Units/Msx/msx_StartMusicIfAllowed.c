/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern int cut_SkipMode;

void msx_OverrideMusicTrack(void);

/* ADDRESS: GOLDDETL 0x004d1810 */
/* ADDRESS: GOLDDE 0x004e3620 */
void msx_StartMusicIfAllowed(void)
{
	if (cut_SkipMode == 0) {
		d3snd_StopTrackedVoices();
		msx_OverrideMusicTrack();
	}
}
