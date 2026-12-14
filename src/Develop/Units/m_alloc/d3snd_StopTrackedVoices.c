#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
typedef struct TRACKED_VOICE_NODE TRACKED_VOICE_NODE;
struct TRACKED_VOICE_NODE {
	char** f0;
	int f4;
	int f8;
	TRACKED_VOICE_NODE* next;
};
/* SIZE 0x10 */

#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x004c01b0 */
/* ADDRESS: GOLDTL 0x004c09b0 */
/* ADDRESS: GOLDDE 0x004ae530 */
void d3snd_StopTrackedVoices(void)
{
	TRACKED_VOICE_NODE* next;

	if (d3snd_FanfareActive != 0) {
		d3snd_FanfareActive = 0;
		msx_FadeMasterVolumeIfTrackActive(1.0f, 2000);
	}
	while ((*(TRACKED_VOICE_NODE**) &d3snd_TrackedVoiceListHead) != 0) {
		next = (*(TRACKED_VOICE_NODE**) &d3snd_TrackedVoiceListHead)->next;
		d3snd_SetVoiceFlag0x10((int*) (*(TRACKED_VOICE_NODE**) &d3snd_TrackedVoiceListHead)->f0, 0);
		m_FreeTracked((*(TRACKED_VOICE_NODE**) &d3snd_TrackedVoiceListHead));
		(*(TRACKED_VOICE_NODE**) &d3snd_TrackedVoiceListHead) = next;
	}
}
