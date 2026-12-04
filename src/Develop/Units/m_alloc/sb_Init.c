#include "Develop/Units/Msx/msx.h"
extern char* g_14cbbe4;
extern char g_14cbc20[];
extern int sb_MaxSampleMemory;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* sb_Voices;
extern char str_sb_Init[];
extern char str_sblib_successfully_initialzied[];
extern char sb_LogBuffer[];
int __cdecl msx_OpenDigOutput(int* h, int a, int b, int c);
char* __cdecl m_alloc(int size, char* tag);
int __cdecl msx_AllocateSampleHandle(int h, char* slot);
long __cdecl time(long* t);
void __cdecl srand(unsigned int seed);
int __cdecl sprintf(char* buf, char* fmt, ...);

/* ADDRESS: GOLDDE 0x0041eeb0 */
int __cdecl sb_Init(int id, int count, int a, int b, int c)
{
	int r;
	int i;
	int n;

	r = 0;
	if (sb_WaveDriver != 0) {
		goto fail;
	}
	g_14cbbe4 = g_14cbc20;
	if (msx_OpenDigOutput(&sb_WaveDriver, a, b, c) != 0) {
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
