#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/client_types.h"
/* ADDRESS: GOLDTL 0x00425940 */
int sb_CountFlaggedVoices(void)
{
	int count;
	int remaining_voices;
	int voice_table_address;
	SOUND_VOICE* voice_cursor;

	count = 0;
	voice_table_address = *(int*) &sb_Voices;
	if (voice_table_address != 0) {
		remaining_voices = sb_VoiceCount;
		if (remaining_voices > 0) {
			voice_cursor = (SOUND_VOICE*) voice_table_address;
			for (; remaining_voices != 0; remaining_voices--) {
				if (voice_cursor->playback_flags & 0x10) {
					count++;
				}
				voice_cursor++;
			}
		}
	}
	return count;
}
