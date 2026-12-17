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
/* SIZE 0x10 */

#include "Develop/DieGildeAddOn/game/game_data.h"

int sb_StartVoice(char**, int, int);
int sb_CheckVoicePlaying(char**);
void d3snd_SetVoiceFlag0x10(char**, int);
void m_FreeTracked(struct D3SND_VOICE_NODE*);

/* ADDRESS: GOLD 0x004c02e0 */
/* ADDRESS: GOLDTL 0x004c0b40 */
/* ADDRESS: GOLDDETL 0x004ae660 */
void d3snd_UpdateVoiceQueue(void)
{
	struct D3SND_VOICE_NODE* current_voice_node;
	struct D3SND_VOICE_NODE* next_voice_node;
	unsigned int queue_clock_tick;
	int started_flag;

	if (d3snd_VoiceQueuePaused != 0) {
		return;
	}
	queue_clock_tick = gm_GameTicks + (gm_GameTicks + gm_GameTicks * 2) * 4;
	current_voice_node = (*(struct D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead);
	if (current_voice_node == 0) {
		return;
	}
	if (current_voice_node->started == 0) {
		if (current_voice_node->delay < queue_clock_tick - d3snd_VoiceQueueLastTick) {
			if (current_voice_node->voice != 0 && current_voice_node->voice[1] != 0) {
				started_flag = 1;
				if (strstr(current_voice_node->voice[1] + 4, "Fanfare") != 0 && d3snd_FanfareActive == 0) {
					msx_FadeMasterVolumeIfTrackActive(0.0f, 0x7d0);
					d3snd_FanfareActive = started_flag;
				}
				sb_StartVoice((*(struct D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead)->voice, 0, 0);
				(*(struct D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead)->started = started_flag;
				d3snd_VoiceQueueLastTick = queue_clock_tick;
				return;
			}
			current_voice_node->started = 1;
			d3snd_VoiceQueueLastTick = queue_clock_tick;
			return;
		}
	}
	if (current_voice_node->started == 0) {
		return;
	}
	if (sb_CheckVoicePlaying(current_voice_node->voice) != 0) {
		return;
	}
	next_voice_node = (*(struct D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead)->next;
	d3snd_SetVoiceFlag0x10((*(struct D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead)->voice, 0);
	m_FreeTracked((*(struct D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead));
	(*(struct D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead) = next_voice_node;
	d3snd_VoiceQueueLastTick = queue_clock_tick;
	if (next_voice_node != 0 && next_voice_node->voice != 0 && next_voice_node->voice[1] != 0 &&
		d3snd_FanfareActive != 0 && strstr(next_voice_node->voice[1] + 4, "MausclickLinks") != 0) {
		next_voice_node = (*(struct D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead)->next;
		d3snd_SetVoiceFlag0x10((*(struct D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead)->voice, 0);
		m_FreeTracked((*(struct D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead));
		(*(struct D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead) = next_voice_node;
		msx_FadeMasterVolumeIfTrackActive(1.0f, 0x7d0);
		d3snd_FanfareActive = 0;
	}
}
