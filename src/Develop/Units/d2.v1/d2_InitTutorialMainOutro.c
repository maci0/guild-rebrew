extern char str_FTInitMainOutro[];
extern char str_TUTORIAL_MAIN_OUTRO[];

#include "Develop/Units/m_alloc/m_alloc.h"
void d2_FreeTutorialNodes(char* node);

#pragma optimize("y", off)
/* ADDRESS: GOLD 0x0057ba10 */
/* ADDRESS: GOLDTL 0x00584010 */
/* ADDRESS: GOLDDETL 0x00569d80 */
/* ADDRESS: GOLDDE 0x0057b750 */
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
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (fdest);
		int fill_len_ = (int) (flen);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, fdest       ; edi = destination
		mov ebx, flen        ; ebx = byte count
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
