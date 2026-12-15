#include "Develop/Units/Msx/msx.h"
#include "Develop/client_types.h"

typedef SOUND_VOICE Voice;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDTL 0x004258d0 */
int msx_CountActiveVoices(void)
{
	int count;
	int i;

	count = 0;
	if (sb_Voices != 0) {
		for (i = 0; i < sb_VoiceCount; i++) {
			if (((Voice*) sb_Voices)[i].sample != 0) {
				if (msx_GetSampleStatus(((Voice*) sb_Voices)[i].sample_handle) ==
					4) { /* NOLINT(bugprone-branch-clone): keep native branch layout. */
					count++;
				}
				else if (
					((Voice*) sb_Voices)[i].repeat_interval != 0 && ((Voice*) sb_Voices)[i].loop_count != 1 &&
					(((Voice*) sb_Voices)[i].playback_flags & 0xe) == 0
				) {
					count++;
				}
				else if ((((Voice*) sb_Voices)[i].playback_flags & 0x10) != 0) {
					count++;
				}
			}
		}
	}
	return count;
}
