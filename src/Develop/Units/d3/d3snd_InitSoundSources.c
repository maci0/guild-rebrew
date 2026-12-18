/* clang-format off */
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

/* ADDRESS: GOLD 0x00417650 */
int d3snd_InitSoundSources(int count)
{
	int rc;

	rc = 0;
	if (tp_SoundSources != 0) {
		goto fail;
	}
	if (count != 0) {
		d3snd_SourceCount = count;
	}
	tp_SoundSources = m_alloc(d3snd_SourceCount * sizeof(SOUND_SOURCE), "d3snd_Init");
	if (tp_SoundSources != 0) {
		count = d3snd_SourceCount * sizeof(SOUND_SOURCE);
#ifdef NOASM
        {
        	char* fill_dst_ = (char*) (tp_SoundSources);
        	int fill_len_ = (int) (count);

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
            mov edi, tp_SoundSources ; edi = destination
            mov ebx, count           ; ebx = byte count
            xor eax, eax             ; fill value 0
            lea ecx, [edi+edi*2]     ; ecx = 3 * destination
            and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
            sub ebx, ecx             ; bytes left after the head
            jle short L1             ; too short for the aligned path: do it all bytewise
            rep stosb                ; fill one byte at a time
            mov ecx, ebx             ; ecx = bytes after the head
            and ebx, 3               ; ebx = tail bytes
            shr ecx, 2               ; ecx = whole dwords
            rep stosd                ; fill four bytes at a time
        L1:
            add ecx, ebx             ; ecx = remaining bytes
            rep stosb                ; fill one byte at a time
        }
        /* clang-format on */
#endif
		goto done;
	}
fail:
	rc = -1;
done:
	return rc;
}
