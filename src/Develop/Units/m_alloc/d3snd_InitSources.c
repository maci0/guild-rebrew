#include "Develop/Units/m_alloc/m_alloc.h"
extern char str_d3snd_Init[];
#include "Develop/Units/Msx/client_sound.h"

#include <string.h>

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00418bc0 */
/* ADDRESS: GOLDDETL 0x00416950 */
int d3snd_InitSources(int requestedSourceCount)
{
	int result;
	unsigned int allocationBytes;

	result = 0;
	if (tp_SoundSources == 0) {
		if (requestedSourceCount != 0) {
			d3snd_SourceCount = requestedSourceCount;
		}
		else {
			requestedSourceCount = d3snd_SourceCount;
		}
		allocationBytes = (unsigned int) requestedSourceCount * 0x54;
		tp_SoundSources = m_alloc(allocationBytes, (const char*) &str_d3snd_Init);
		if (tp_SoundSources != 0) {
			requestedSourceCount = d3snd_SourceCount * 0x54;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (tp_SoundSources);
				int fill_len_ = (int) (requestedSourceCount);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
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
		mov edi, tp_SoundSources      ; edi = destination
		mov ebx, requestedSourceCount ; ebx = byte count
		xor eax, eax                  ; fill value 0
		lea ecx, [edi+edi*2]          ; ecx = 3 * destination
		and ecx, 3                    ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                  ; bytes left after the head
		jle short L418bc0fill         ; too short for the aligned path: do it all bytewise
		rep stosb                     ; fill one byte at a time
		mov ecx, ebx                  ; ecx = bytes after the head
		and ebx, 3                    ; ebx = tail bytes
		shr ecx, 2                    ; ecx = whole dwords
		rep stosd                     ; fill four bytes at a time
	L418bc0fill:
		add ecx, ebx                  ; ecx = remaining bytes
		rep stosb                     ; fill one byte at a time
			}
			/* clang-format on */
#endif
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}
#pragma optimize("", on)
