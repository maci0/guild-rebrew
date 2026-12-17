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
			__asm {
		mov edi, tp_SoundSources
		mov ebx, requestedSourceCount
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L418bc0fill
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L418bc0fill:
		add ecx, ebx
		rep stosb
			}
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
