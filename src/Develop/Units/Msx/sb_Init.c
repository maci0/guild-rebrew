#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
extern char* sb_DummyVoice_sample;
extern char sb_VoicePoolBase[];
extern char str_sb_Init[];
extern char str_sblib_successfully_initialzied[];
int msx_AllocateSampleHandle(int h, char* slot);

/* ADDRESS: GOLD 0x00425bc0 */
/* ADDRESS: GOLDTL 0x00421fe0 */
/* ADDRESS: GOLDDETL 0x0041eeb0 */
/* ADDRESS: GOLDDE 0x00425bc0 */
int sb_Init(int id, int count, int channels, int bits, int rate)
{
	int r;
	int i;
	int n;

	r = 0;
	if (sb_WaveDriver != 0) {
		goto fail;
	}
	sb_DummyVoice_sample = sb_VoicePoolBase;
	if (msx_OpenDigOutput(&sb_WaveDriver, channels, bits, rate) != 0) {
		goto fail;
	}
	sb_MaxSampleMemory = id;
	if (id == 0) {
		sb_MaxSampleMemory = 0x1fffcc;
	}
	sb_VoiceCount = count;
	sb_Voices = m_alloc(count * 0x30, str_sb_Init);
	if (sb_Voices != 0) {
		n = sb_VoiceCount * 0x30;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (sb_Voices);
			int fill_len_ = (int) (n);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, sb_Voices   ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
		for (i = 0; i < sb_VoiceCount; i++) {
			if (msx_AllocateSampleHandle(sb_WaveDriver, sb_Voices + i * 0x30) == -1) {
				r = -1;
			}
		}
		srand(time(0));
		sprintf(sb_LogBuffer, str_sblib_successfully_initialzied, id);
		return r;
	}
fail:
	return -1;
}
