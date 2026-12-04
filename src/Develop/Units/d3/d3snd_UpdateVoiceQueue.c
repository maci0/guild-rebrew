#include "Develop/Units/Msx/msx.h"
#include <string.h>
extern int d3snd_VoiceQueuePaused;
extern volatile int gm_GameTicks;
extern int d3snd_FanfareActive;
extern unsigned int d3snd_VoiceQueueLastTick;

struct D3SND_VOICE_NODE {
	char** voice;
	unsigned int delay;
	int started;
	struct D3SND_VOICE_NODE* next;
};
// SIZE 0x10

#include "Develop/DieGildeAddOn/game/game_data.h"

int __cdecl sb_StartVoice(char**, int, int);
int __cdecl sb_CheckVoicePlaying(char**);
void __cdecl d3snd_SetVoiceFlag0x10(char**, int);
void __cdecl m_FreeTracked(struct D3SND_VOICE_NODE*);


/* ADDRESS: GOLD 0x004c02e0 */
/* ADDRESS: GOLDTL 0x004c0b40 */
/* ADDRESS: GOLDDE 0x004ae660 */
void __cdecl d3snd_UpdateVoiceQueue(void)
{
	struct D3SND_VOICE_NODE* cur;
	struct D3SND_VOICE_NODE* next;
	unsigned int now;
	int one;

	if (d3snd_VoiceQueuePaused != 0)
		return;
	now = gm_GameTicks + (gm_GameTicks + gm_GameTicks * 2) * 4;
	cur = (*(struct D3SND_VOICE_NODE**)&d3snd_TrackedVoiceListHead);
	if (cur == 0)
		return;
	if (cur->started == 0) {
		if (cur->delay < now - d3snd_VoiceQueueLastTick) {
			if (cur->voice != 0 && cur->voice[1] != 0) {
				one = 1;
				if (strstr(cur->voice[1] + 4, "Fanfare") != 0 && d3snd_FanfareActive == 0) {
					msx_FadeMasterVolumeIfTrackActive(0.0f, 0x7d0);
					d3snd_FanfareActive = one;
				}
				sb_StartVoice((*(struct D3SND_VOICE_NODE**)&d3snd_TrackedVoiceListHead)->voice, 0, 0);
				(*(struct D3SND_VOICE_NODE**)&d3snd_TrackedVoiceListHead)->started = one;
				d3snd_VoiceQueueLastTick = now;
				return;
			}
			cur->started = 1;
			d3snd_VoiceQueueLastTick = now;
			return;
		}
	}
	if (cur->started == 0)
		return;
	if (sb_CheckVoicePlaying(cur->voice) != 0)
		return;
	next = (*(struct D3SND_VOICE_NODE**)&d3snd_TrackedVoiceListHead)->next;
	d3snd_SetVoiceFlag0x10((*(struct D3SND_VOICE_NODE**)&d3snd_TrackedVoiceListHead)->voice, 0);
	m_FreeTracked((*(struct D3SND_VOICE_NODE**)&d3snd_TrackedVoiceListHead));
	(*(struct D3SND_VOICE_NODE**)&d3snd_TrackedVoiceListHead) = next;
	d3snd_VoiceQueueLastTick = now;
	if (next != 0 && next->voice != 0 && next->voice[1] != 0 && d3snd_FanfareActive != 0
	    && strstr(next->voice[1] + 4, "MausclickLinks") != 0) {
		next = (*(struct D3SND_VOICE_NODE**)&d3snd_TrackedVoiceListHead)->next;
		d3snd_SetVoiceFlag0x10((*(struct D3SND_VOICE_NODE**)&d3snd_TrackedVoiceListHead)->voice, 0);
		m_FreeTracked((*(struct D3SND_VOICE_NODE**)&d3snd_TrackedVoiceListHead));
		(*(struct D3SND_VOICE_NODE**)&d3snd_TrackedVoiceListHead) = next;
		msx_FadeMasterVolumeIfTrackActive(1.0f, 0x7d0);
		d3snd_FanfareActive = 0;
	}
}
