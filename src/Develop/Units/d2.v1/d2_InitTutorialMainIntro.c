#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern int d2_TutorialSampleBanks[6];

void d2_FreeTutorialNodes(int);

#pragma optimize("y", off)
/* ADDRESS: GOLD 0x00578760 */
/* ADDRESS: GOLDTL 0x00580d50 */
/* ADDRESS: GOLDDETL 0x00566ac0 */
/* ADDRESS: GOLDDE 0x005784a0 */
int* d2_InitTutorialMainIntro(void)
{
	int* intro;
	char* fdest;
	int flen;

	intro = m_alloc(0x74, "FTInitMainIntro");
	fdest = (char*) intro;
	if (intro == 0) {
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
	intro[0] = 0;
	intro[1] = 0x494e5452;
	intro[2] = 4;
	intro[3] = 0x3f24;
	intro[4] = (int) "TUTORIAL_MAIN_INTRO";
	intro[5] = 0;
	intro[6] = 0;
	intro[7] = 0;
	intro[8] = 0;
	intro[0xb] = -1;
	intro[0xc] = 0x8e;
	intro[0xd] = 0;
	intro[0xe] = 0;
	intro[0x10] = 0;
	intro[0x11] = 0;
	intro[0x12] = 0xb;
	intro[0x1a] = 0;
	intro[0x1b] = 0;
	intro[0x1c] = 0;
	(*d2_TutorialSampleBanks) = sb_LoadLocalizedSampleBank("TUTORIAL_INTRO_OUTRO.sbf", 0);
	return intro;
}
#pragma optimize("", on)
