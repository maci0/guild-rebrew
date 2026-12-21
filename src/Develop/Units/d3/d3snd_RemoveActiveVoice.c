typedef struct ACTIVE_VOICE_NODE ACTIVE_VOICE_NODE;
struct ACTIVE_VOICE_NODE {
	int* voiceKey;
	int f4;
	int f8;
	ACTIVE_VOICE_NODE* next;
};
/* SIZE 0x10 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDTL 0x004c0a10 */
void d3snd_RemoveActiveVoice(int* voiceKey)
{
	ACTIVE_VOICE_NODE* previousVoice;
	ACTIVE_VOICE_NODE* currentVoice;

	previousVoice = 0;
	for (currentVoice = (*(ACTIVE_VOICE_NODE**) &d3snd_TrackedVoiceListHead); currentVoice != 0;
		 currentVoice = currentVoice->next) {
		if (currentVoice->voiceKey == voiceKey) {
			if (previousVoice != 0) {
				previousVoice->next = currentVoice->next;
			}
			else {
				(*(ACTIVE_VOICE_NODE**) &d3snd_TrackedVoiceListHead) = currentVoice->next;
			}
			d3snd_SetVoiceFlag0x10(currentVoice->voiceKey, 0);
			m_FreeTracked(currentVoice);
			return;
		}
		previousVoice = currentVoice;
	}
}
