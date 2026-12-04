#include "Develop/Units/m_alloc/m_alloc.h"
extern int cut_SkipMode;


void __cdecl msx_OverrideMusicTrack(void);

/* ADDRESS: GOLDDE 0x004d1810 */
void __cdecl msx_StartMusicIfAllowed(void)
{
	if (cut_SkipMode == 0) {
		d3snd_StopTrackedVoices();
		msx_OverrideMusicTrack();
	}
}
