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
		__asm {
			mov edi, sb_Voices
			mov ebx, n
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
		for (i = 0; i < sb_VoiceCount; i++)
		{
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
