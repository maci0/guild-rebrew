#include <string.h>

#pragma optimize("y", off)

extern char s_689d24[];
#include "Develop/DieGildeAddOn/game/game_data.h"

void* m_alloc(int, char*);
void d3snd_SetVoiceFlag0x10(char*, int);
void* d3snd_GetLastTrackedVoice(void);

/* ADDRESS: GOLDTL 0x004c0a80 */
/* ADDRESS: GOLD 0x004c0230 */
/* ADDRESS: GOLDDETL 0x004ae5b0 */
int d3snd_TrackQueuedVoice(char* voice, int queue_delay)
{
	char* queued_voice_node;
	void* last_queued_voice_node;
	int clear_size_bytes;
	int fill_byte;

	if (voice != 0) {
		queued_voice_node = m_alloc(0x10, s_689d24);
		if (queued_voice_node != 0) {
			clear_size_bytes = 0x10;
			fill_byte = 0;
			/* Reviewed native fill core at 0x004c0aba-0x004c0ae7. */
			__asm {
			mov edi, queued_voice_node
			mov eax, fill_byte
			mov ebx, clear_size_bytes
			mov ah, al
			shl eax, 16
			mov ecx, eax
			shr ecx, 16
			add eax, ecx
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L1:
			add ecx, ebx
			rep stosb
			}
			d3snd_SetVoiceFlag0x10(voice, 1);
			*(char**) queued_voice_node = voice;
			*(int*) (queued_voice_node + 4) = queue_delay;
			last_queued_voice_node = d3snd_GetLastTrackedVoice();
			if (last_queued_voice_node != 0) {
				*(void**) ((char*) last_queued_voice_node + 0xc) = queued_voice_node;
				return 1;
			}
			d3snd_TrackedVoiceListHead = queued_voice_node;
			return 1;
		}
	}
	return 0;
}

#pragma optimize("", on)
