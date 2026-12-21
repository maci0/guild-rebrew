#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/d2.v1/d2_gui.h"

extern char str_CHAPTER_4_OUTRO[];
extern char str_TUTORIAL_CHAPTER_4_sbf[];
extern char str_CHAPTER_4_E_DONE[];
extern char str_Chapter_4_E_Aux[];
extern char str_CHAPTER_4_E_REMIND[];
extern char str_CHAPTER_4_E_MAIN[];
extern char str_FTInitChapter4Outro[];
extern char str_CHAPTER_4_B_DONE[];
extern char str_Chapter_4_B_Aux[];
extern char str_CHAPTER_4_B_REMIND[];
extern char str_CHAPTER_4_B_MAIN[];
extern char str_FTInitChapter4Step5[];
extern char str_CHAPTER_4_D_DONE[];
extern char str_Chapter_4_D_Aux[];
extern char str_CHAPTER_4_D_REMIND[];
extern char str_CHAPTER_4_D_MAIN[];
extern char str_FTInitChapter4Step2[];
extern char str_CHAPTER_4_INTRO[];
extern char str_FTInitChapter4Step4[];
extern char str_FTInitChapter4Intro[];

int* m_alloc(int size, char* tag);
void d2_FreeTutorialNodes(int*);
void d2_UpdateTutCh4Cat12Msg10Step(void);
void d2_GrantTutorialGold(void);
void d2_FocusTutorialBuilding0x12(void);

/* ADDRESS: GOLD 0x0057ad40 */
/* ADDRESS: GOLDTL 0x00583330 */
/* ADDRESS: GOLDDETL 0x005690a0 */
/* ADDRESS: GOLDDE 0x0057aa80 */
int* d2_CreateTutorialChapter4(void)
{
	int* first;
	int* p;

	first = 0;
	p = m_alloc(0x74, str_FTInitChapter4Intro);
	if (p == 0) {
		goto fail;
	}
	{
		int flen;

		flen = 0x74;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (flen);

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
			mov edi, p           ; edi = destination
			mov ebx, flen        ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L0         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L0:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	p[0x0] = 3;
	p[0x1] = 0x6e747234;
	p[0x2] = 0;
	p[0x3] = 0x3fa2;
	p[0x4] = (int) str_CHAPTER_4_INTRO;
	p[0x5] = 0;
	p[0x6] = 0;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0xb] = -1;
	p[0xc] = 0x8e;
	p[0xd] = (int) d2_FocusTutorialBuilding0x12;
	p[0xe] = 0;
	p[0x10] = 0;
	p[0x11] = 0;
	p[0x12] = 0xb;
	p[0x1a] = 0x5837;
	p[0x1b] = 0x1f70;
	p[0x1c] = 0;
	first = p;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter4Step4);
	if (p[0x1c] == 0) {
		goto fail;
	}
	p = (int*) p[0x1c];
	{
		int flen;

		flen = 0x74;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (flen);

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
			mov edi, p           ; edi = destination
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
	}
	p[0x0] = 1;
	p[0x1] = 0x63347334;
	p[0x2] = 2;
	p[0x3] = 0x3fa4;
	p[0x4] = (int) str_CHAPTER_4_D_MAIN;
	p[0x5] = 0x3fa7;
	p[0x6] = (int) str_CHAPTER_4_D_REMIND;
	p[0x7] = 0x3fa6;
	p[0x8] = (int) str_Chapter_4_D_Aux;
	p[0x9] = 0x3fa8;
	p[0xa] = (int) str_CHAPTER_4_D_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xd] = (int) d2_GrantTutorialGold;
	p[0xf] = (int) d2_CheckTutCh4Cat12Action78Gate;
	p[0xe] = (int) d2_UpdateTutCh4Cat12Msg11Step;
	p[0x10] = 1;
	p[0x11] = 0x2148;
	p[0x12] = 0xa;
	p[0x1a] = 0x5a37;
	p[0x1b] = 0x1f70;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter4Step2);
	if (p[0x1c] == 0) {
		goto fail;
	}
	p = (int*) p[0x1c];
	{
		int flen;

		flen = 0x74;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (flen);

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
			mov edi, p           ; edi = destination
			mov ebx, flen        ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	p[0x0] = 1;
	p[0x1] = 0x63347332;
	p[0x2] = 2;
	p[0x3] = 0x3fa9;
	p[0x4] = (int) str_CHAPTER_4_B_MAIN;
	p[0x5] = 0x3fac;
	p[0x6] = (int) str_CHAPTER_4_B_REMIND;
	p[0x7] = 0x3fab;
	p[0x8] = (int) str_Chapter_4_B_Aux;
	p[0x9] = 0x3fad;
	p[0xa] = (int) str_CHAPTER_4_B_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xd] = (int) d2_GrantTutorialGold;
	p[0xe] = (int) d2_UpdateTutCh4Cat12Msg10Step;
	p[0xf] = (int) d2_CheckTutCh4Cat12Action0cGate;
	p[0x10] = 1;
	p[0x11] = 0x2148;
	p[0x12] = 0xa;
	p[0x1a] = 0x5b77;
	p[0x1b] = 0x1f70;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter4Step5);
	if (p[0x1c] == 0) {
		goto fail;
	}
	p = (int*) p[0x1c];
	{
		int flen;

		flen = 0x74;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (flen);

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
			mov edi, p           ; edi = destination
			mov ebx, flen        ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L3         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L3:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	p[0x0] = 1;
	p[0x1] = 0x63347335;
	p[0x2] = 2;
	p[0x3] = 0x3fae;
	p[0x4] = (int) str_CHAPTER_4_E_MAIN;
	p[0x5] = 0x3fb1;
	p[0x6] = (int) str_CHAPTER_4_E_REMIND;
	p[0x7] = 0x3fb0;
	p[0x8] = (int) str_Chapter_4_E_Aux;
	p[0x9] = 0x3fb2;
	p[0xa] = (int) str_CHAPTER_4_E_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xd] = (int) d2_GrantTutorialGold;
	p[0xf] = (int) d2_CheckTutCh4Cat02ActionGate;
	p[0xe] = (int) d2_UpdateTutCh4Cat02Msg10Step;
	p[0x10] = 1;
	p[0x11] = 0x2148;
	p[0x12] = 0xa;
	p[0x1a] = 0x5f77;
	p[0x1b] = 0x1f70;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter4Outro);
	if (p[0x1c] == 0) {
		goto fail;
	}
	p = (int*) p[0x1c];
	{
		int flen;

		flen = 0x74;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (flen);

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
			mov edi, p           ; edi = destination
			mov ebx, flen        ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L4         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L4:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	p[0x0] = 4;
	p[0x1] = 0x75747234;
	p[0x2] = 3;
	p[0x3] = 0x3fb3;
	p[0x4] = (int) str_CHAPTER_4_OUTRO;
	p[0x5] = 0;
	p[0x6] = 0;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0xb] = -1;
	p[0xc] = 0x163;
	p[0xd] = 0;
	p[0xe] = 0;
	p[0x10] = 0;
	p[0x11] = 0;
	p[0x12] = 0xb;
	p[0x1a] = 0x1837;
	p[0x1b] = 0x1f70;
	p[0x1c] = 0;
	d2_TutorialSampleBanks[4] = sb_LoadLocalizedSampleBank(str_TUTORIAL_CHAPTER_4_sbf, 0);
	return first;
fail:
	d2_FreeTutorialNodes(first);
	return 0;
}
