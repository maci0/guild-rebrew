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
				/* clang-format off */
				__asm {
					mov edi, d3sndw_SlotWaterIds
					mov ebx, len
					xor eax, eax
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
				/* clang-format on */
				d3sndw_SlotStates = m_alloc(size, str_d3sndw_Init);
				if (d3sndw_SlotStates != 0) {
					a = 0;
					step = 6.2831855f / (float) cnt;
					len2 = size;
					/* clang-format off */
					__asm {
						mov edi, d3sndw_SlotStates
						mov ebx, len2
						xor eax, eax
						lea ecx, [edi+edi*2]
						and ecx, 3
						sub ebx, ecx
						jle short L2
						rep stosb
						mov ecx, ebx
						and ebx, 3
						shr ecx, 2
						rep stosd
					L2:
						add ecx, ebx
						rep stosb
					}
					/* clang-format on */
					for (i = 0; i < n; i++)
					{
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
