/* clang-format off */
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004b0770 */
/* ADDRESS: GOLD 0x004c23f0 */
/* ADDRESS: GOLDTL 0x004c2c50 */
/* ADDRESS: GOLDDE 0x004c23f0 */
void msx_OverrideMusicTrack(char* snd)
{
	if (msx_MusicOverrideActive == 0) {
		msx_SavedTrackState = *(int*) &d3snd_AmbientEnabled & 0xff;
		*(char*) &d3snd_AmbientEnabled = 0;
		msx_MusicOverrideActive = 1;
	}
	if (msx_MusicEnabled != 0 && msx_MusicFrequency != flt_0_0) {
		if (snd != 0) {
			if (tp_msx_CurrentTrack != 0) {
				msx_StopTrack(tp_msx_CurrentTrack, 1);
			}
			tp_msx_CurrentTrack = tp_msx_MusicTrack = msx_StartTrack(snd, 0);
		}
		else {
			msx_FadeMasterVolumeIfTrackActive(0.4f, 2000);
		}
	}
}
