/* clang-format off */
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004c2d50 */
/* ADDRESS: GOLDDETL 0x004b0800 */
/* ADDRESS: GOLD 0x004c2480 */
/* ADDRESS: GOLDDE 0x004c2480 */
void msx_RestoreMusicVolume(void)
{
	msx_MusicOverrideActive = 0;
	d3snd_AmbientEnabled = (unsigned char) msx_SavedTrackState;
	if (msx_MusicEnabled != 0 && tp_msx_CurrentTrack != tp_msx_MusicTrack) {
		msx_FadeMasterVolumeIfTrackActive(1.0f, 3000);
	}
}
