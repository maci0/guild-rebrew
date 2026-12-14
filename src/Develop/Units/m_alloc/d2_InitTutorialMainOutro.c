


extern char str_FTInitMainOutro[];
extern char str_TUTORIAL_MAIN_OUTRO[];

#include "Develop/Units/m_alloc/m_alloc.h"
void d2_FreeTutorialNodes(char* node);

#pragma optimize("y", off)
/* ADDRESS: GOLD 0x0057ba10 */
/* ADDRESS: GOLDTL 0x00584010 */
/* ADDRESS: GOLDDE 0x00569d80 */
int* d2_InitTutorialMainOutro(void)
{
	int* p;
	char* fdest;
	int flen;

	p = (int*) m_alloc(0x74, str_FTInitMainOutro);
	fdest = (char*) p;
	if (p == 0) {
		d2_FreeTutorialNodes(0);
		return 0;
	}
	flen = 0x74;
	__asm {
		mov edi, fdest
		mov ebx, flen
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
	p[5] = 0;
	p[6] = 0;
	p[7] = 0;
	p[8] = 0;
	p[0xc] = 0;
	p[0xd] = 0;
	p[0xe] = 0;
	p[0x10] = 0;
	p[0x11] = 0;
	p[0x1c] = 0;
	p[0] = 7;
	p[1] = 0x4f555452;
	p[2] = 5;
	p[3] = 0x3f27;
	p[4] = (int) str_TUTORIAL_MAIN_OUTRO;
	p[0xb] = -1;
	p[0x12] = 0xb;
	p[0x1a] = -9;
	return p;
}
#pragma optimize("", on)
