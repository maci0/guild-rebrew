/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <math.h>
/* clang-format on */

extern unsigned short d3sndw_SlotCount;
extern char str_d3sndw_Init[];

/* ADDRESS: GOLD 0x00417ec0 */
/* ADDRESS: GOLDTL 0x00419480 */
/* ADDRESS: GOLDDETL 0x004171c0 */
/* ADDRESS: GOLDDE 0x00417ec0 */
int d3sndw_Init(unsigned short n)
{
	int cnt;
	int len;
	int len2;
	float a;
	float step;
	int size;
	unsigned short i;

	if (n > 4) {
		d3sndw_SlotCount = n;
		cnt = n;
		size = n * 4;
		d3snd_ProbeSinTable = m_alloc(size, str_d3sndw_Init);
		if (d3snd_ProbeSinTable != 0) {
			d3sndw_SlotWaterIds = m_alloc(size, str_d3sndw_Init);
			if (d3sndw_SlotWaterIds != 0) {
				len = size;
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (d3sndw_SlotWaterIds);
					int fill_len_ = (int) (len);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: zero (or, for the value variant, fill with the
				 * low byte of eax) the ebx bytes at edi: bytewise up to a
				 * 4-byte boundary, then dwords, then the tail. Inputs: edi
				 * destination, ebx byte count. Clobbers eax, ebx, ecx and edi;
				 * the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no
				 * MSVC 6 memset spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, d3sndw_SlotWaterIds ; edi = destination
					mov ebx, len                 ; ebx = byte count
					xor eax, eax                 ; fill value 0
					lea ecx, [edi+edi*2]         ; ecx = 3 * destination
					and ecx, 3                   ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx                 ; bytes left after the head
					jle short L1                 ; too short for the aligned path: do it all bytewise
					rep stosb                    ; fill one byte at a time
					mov ecx, ebx                 ; ecx = bytes after the head
					and ebx, 3                   ; ebx = tail bytes
					shr ecx, 2                   ; ecx = whole dwords
					rep stosd                    ; fill four bytes at a time
				L1:
					add ecx, ebx                 ; ecx = remaining bytes
					rep stosb                    ; fill one byte at a time
				}
				/* clang-format on */
#endif
				d3sndw_SlotStates = m_alloc(size, str_d3sndw_Init);
				if (d3sndw_SlotStates != 0) {
					a = 0;
					step = 6.2831855f / (float) cnt;
					len2 = size;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (d3sndw_SlotStates);
						int fill_len_ = (int) (len2);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: zero (or, for the value variant, fill with
					 * the low byte of eax) the ebx bytes at edi: bytewise up
					 * to a 4-byte boundary, then dwords, then the tail.
					 * Inputs: edi destination, ebx byte count. Clobbers eax,
					 * ebx, ecx and edi; the compiler saves the ebx and edi it
					 * sees used. Asm because the original likely used an
					 * inline asm fill macro, and no MSVC 6 memset spelling
					 * emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, d3sndw_SlotStates ; edi = destination
						mov ebx, len2              ; ebx = byte count
						xor eax, eax               ; fill value 0
						lea ecx, [edi+edi*2]       ; ecx = 3 * destination
						and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx               ; bytes left after the head
						jle short L2               ; too short for the aligned path: do it all bytewise
						rep stosb                  ; fill one byte at a time
						mov ecx, ebx               ; ecx = bytes after the head
						and ebx, 3                 ; ebx = tail bytes
						shr ecx, 2                 ; ecx = whole dwords
						rep stosd                  ; fill four bytes at a time
					L2:
						add ecx, ebx               ; ecx = remaining bytes
						rep stosb                  ; fill one byte at a time
					}
					/* clang-format on */
#endif
					for (i = 0; i < n; i++) {
						d3snd_ProbeSinTable[i] = sin(a);
						a += step;
					}
					return 1;
				}
				m_FreeTracked(d3sndw_SlotWaterIds);
				d3sndw_SlotWaterIds = 0;
				m_FreeTracked(d3snd_ProbeSinTable);
				d3sndw_SlotWaterIds = 0;
				d3snd_ProbeSinTable = 0;
				return 0;
			}
			m_FreeTracked(d3snd_ProbeSinTable);
			d3snd_ProbeSinTable = 0;
		}
	}
	return 0;
}
