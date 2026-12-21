#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
typedef struct D3SND_VOICE_NODE D3SND_VOICE_NODE;
struct D3SND_VOICE_NODE {
	char** voice;
	unsigned int delay;
	int started;
	D3SND_VOICE_NODE* next;
};
/* SIZE 0x10 */

#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x004c01b0 */
/* ADDRESS: GOLDTL 0x004c09b0 */
/* ADDRESS: GOLDDETL 0x004ae530 */
/* ADDRESS: GOLDDE 0x004c01b0 */
void d3snd_StopTrackedVoices(void)
{
	D3SND_VOICE_NODE* next;

	if (d3snd_FanfareActive != 0) {
		d3snd_FanfareActive = 0;
		msx_FadeMasterVolumeIfTrackActive(1.0f, 2000);
	}
	while ((*(D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead) != 0) {
		next = (*(D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead)->next;
		d3snd_SetVoiceFlag0x10((int*) (*(D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead)->voice, 0);
		m_FreeTracked((*(D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead));
		(*(D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead) = next;
	}
}
