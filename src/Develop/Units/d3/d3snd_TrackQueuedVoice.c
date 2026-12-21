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
/* ADDRESS: GOLDDE 0x004c0230 */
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
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (queued_voice_node);
				int fill_len_ = (int) (clear_size_bytes);

				while (fill_len_-- > 0) {
					*fill_dst_++ = (char) (fill_byte);
				}
			}
#else
			/* Block fill: zero (or, for the value variant, fill with the low
			 * byte of eax) the ebx bytes at edi: bytewise up to a 4-byte
			 * boundary, then dwords, then the tail. Inputs: edi destination,
			 * ebx byte count. Clobbers eax, ebx, ecx and edi; the compiler
			 * saves the ebx and edi it sees used. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset
			 * spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
			mov edi, queued_voice_node ; edi = destination
			mov eax, fill_byte         ; eax = fill value
			mov ebx, clear_size_bytes  ; ebx = byte count
			mov ah, al                 ; replicate the fill byte into ah
			shl eax, 16
			mov ecx, eax               ; copy them
			shr ecx, 16
			add eax, ecx               ; eax = fill byte in all four bytes
			lea ecx, [edi+edi*2]       ; ecx = 3 * destination
			and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx               ; bytes left after the head
			jle short L1               ; too short for the aligned path: do it all bytewise
			rep stosb                  ; fill one byte at a time
			mov ecx, ebx               ; ecx = bytes after the head
			and ebx, 3                 ; ebx = tail bytes
			shr ecx, 2                 ; ecx = whole dwords
			rep stosd                  ; fill four bytes at a time
		L1:
			add ecx, ebx               ; ecx = remaining bytes
			rep stosb                  ; fill one byte at a time
			}
			/* clang-format on */
#endif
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
