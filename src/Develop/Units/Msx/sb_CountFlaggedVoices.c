#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/client_types.h"
/* ADDRESS: GOLDTL 0x00425940 */
int sb_CountFlaggedVoices(void)
{
	int count;
	int i;
	int base;
	SOUND_VOICE* voiceRecord;

	count = 0;
	base = *(int*) &sb_Voices;
	if (base != 0) {
		i = sb_VoiceCount;
		if (i > 0) {
			voiceRecord = (SOUND_VOICE*) base;
			for (; i != 0; i--) {
				if (voiceRecord->playback_flags & 0x10) {
					count++;
				}
				voiceRecord++;
			}
		}
	}
	return count;
}
