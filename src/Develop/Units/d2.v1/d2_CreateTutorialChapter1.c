#include "Develop/Units/Msx/msx.h"
extern char str_CHAPTER_1_OUTRO[];
extern char str_CHAPTER_1_J_DONE[];
extern char str_CHAPTER_1_J_REMIND[];
extern char str_CHAPTER_1_J_MAIN[];
extern char str_FTInitChapter1Outro[];
extern char str_CHAPTER_1_I_DONE[];
extern char str_CHAPTER_1_I_REMIND[];
extern char str_CHAPTER_1_I_MAIN[];
extern char str_FTInitChapter1Step10[];
extern char str_CHAPTER_1_H_DONE[];
extern char str_CHAPTER_1_H_REMIND[];
extern char str_CHAPTER_1_H_MAIN[];
extern char str_FTInitChapter1Step9[];
extern char str_CHAPTER_1_G_DONE[];
extern char str_CHAPTER_1_G_REMIND[];
extern char str_CHAPTER_1_G_MAIN[];
extern char str_FTInitChapter1Step8[];
extern char str_CHAPTER_1_F_MAIN[];
extern char str_FTInitChapter1Step7[];
extern char str_CHAPTER_1_E_DONE[];
extern char str_Chapter_1_E_Aux[];
extern char str_CHAPTER_1_E_REMIND[];
extern char str_CHAPTER_1_E_MAIN[];
extern char str_FTInitChapter1Step6[];
extern char str_CHAPTER_1_D_DONE[];
extern char str_Chapter_1_D_Aux[];
extern char str_CHAPTER_1_D_REMIND[];
extern char str_CHAPTER_1_D_MAIN[];
extern char str_FTInitChapter1Step5[];
extern char str_CHAPTER_1_C_DONE[];
extern char str_Chapter_1_C_Aux[];
extern char str_CHAPTER_1_C_REMIND[];
extern char str_CHAPTER_1_C_MAIN[];
extern char str_FTInitChapter1Step4[];
extern char str_CHAPTER_1_A_DONE[];
extern char str_CHAPTER_1_A_REMIND[];
extern char str_CHAPTER_1_A_MAIN[];
extern char str_FTInitChapter1Step3[];
extern char str_CHAPTER_1_INTRO[];
extern char str_FTInitChapter1Step1[];
extern char str_FTInitChapter1Intro[];

extern char str_TUTORIAL_CHAPTER_1_sbf[];
int* m_alloc(int size, char* tag);
void d2_FreeTutorialNodes(int*);
void d2_IsTutorialStepAllowed(void);
void d2_UpdateTutCh1FocusStep(void);
#include "Develop/Units/d2.v1/d2_gui.h"

/* ADDRESS: GOLD 0x00578830 */
/* ADDRESS: GOLDTL 0x00580e20 */
/* ADDRESS: GOLDDETL 0x00566b90 */
/* ADDRESS: GOLDDE 0x00578570 */
int* d2_CreateTutorialChapter1(void)
{
	int* first;
	int* p;

	first = 0;
	p = m_alloc(0x74, str_FTInitChapter1Intro);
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
	p[0x0] = 1;
	p[0x1] = 0x6e747231;
	p[0x2] = 0;
	p[0x3] = 0x3f2a;
	p[0x4] = (int) str_CHAPTER_1_INTRO;
	p[0x5] = 0;
	p[0x6] = 0;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0xb] = -1;
	p[0xc] = 0x8e;
	p[0xf] = (int) d2_IsTutorialStepAllowed;
	p[0xd] = 0;
	p[0xe] = 0;
	p[0x10] = 0;
	p[0x11] = 0;
	p[0x12] = 0xb;
	p[0x1a] = 0;
	p[0x1b] = 0;
	p[0x1c] = 0;
	first = p;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter1Step1);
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
	p[0x1] = 0x63317341;
	p[0x2] = 1;
	p[0x3] = 0x3f2c;
	p[0x4] = (int) str_CHAPTER_1_A_MAIN;
	p[0x5] = 0x3f2e;
	p[0x6] = (int) str_CHAPTER_1_A_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f2f;
	p[0xa] = (int) str_CHAPTER_1_A_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x163;
	p[0xf] = (int) d2_IsTutorialStepAllowed;
	p[0xd] = 0;
	p[0xe] = 0;
	p[0x10] = 0x16;
	p[0x11] = 0;
	p[0x12] = 0xb;
	p[0x1a] = 0;
	p[0x1b] = 0;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter1Step3);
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
	p[0x1] = 0x63317343;
	p[0x2] = 2;
	p[0x3] = 0x3f30;
	p[0x4] = (int) str_CHAPTER_1_C_MAIN;
	p[0x5] = 0x3f33;
	p[0x6] = (int) str_CHAPTER_1_C_REMIND;
	p[0x7] = 0x3f32;
	p[0x8] = (int) str_Chapter_1_C_Aux;
	p[0x9] = 0x3f34;
	p[0xa] = (int) str_CHAPTER_1_C_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xf] = (int) d2_IsTutorialStepAllowed;
	p[0xd] = 0;
	p[0xe] = 0;
	p[0x10] = 6;
	p[0x11] = 0x2148;
	p[0x12] = 9;
	p[0x1a] = 1;
	p[0x1b] = 0;
	p[0x13] = 7;
	p[0x14] = 0;
	p[0x15] = 0;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter1Step4);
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
	p[0x1] = 0x63317344;
	p[0x2] = 2;
	p[0x3] = 0x3f35;
	p[0x4] = (int) str_CHAPTER_1_D_MAIN;
	p[0x5] = 0x3f38;
	p[0x6] = (int) str_CHAPTER_1_D_REMIND;
	p[0x7] = 0x3f37;
	p[0x8] = (int) str_Chapter_1_D_Aux;
	p[0x9] = 0x3f39;
	p[0xa] = (int) str_CHAPTER_1_D_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xf] = (int) d2_IsTutorialStepAllowed;
	p[0xd] = 0;
	p[0xe] = 0;
	p[0x10] = 8;
	p[0x11] = 0x2148;
	p[0x12] = 9;
	p[0x1a] = 3;
	p[0x1b] = 0;
	p[0x13] = 9;
	p[0x14] = 0;
	p[0x15] = 0;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter1Step5);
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
	p[0x0] = 1;
	p[0x1] = 0x63317345;
	p[0x2] = 2;
	p[0x3] = 0x3f3a;
	p[0x4] = (int) str_CHAPTER_1_E_MAIN;
	p[0x5] = 0x3f3d;
	p[0x6] = (int) str_CHAPTER_1_E_REMIND;
	p[0x7] = 0x3f3c;
	p[0x8] = (int) str_Chapter_1_E_Aux;
	p[0x9] = 0x3f3e;
	p[0xa] = (int) str_CHAPTER_1_E_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xf] = (int) d2_IsTutorialStepAllowed;
	p[0xd] = 0;
	p[0xe] = (int) d2_UpdateTutCh1FocusStep;
	p[0x10] = 1;
	p[0x11] = 0x2148;
	p[0x12] = 9;
	p[0x1a] = 7;
	p[0x1b] = 0;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter1Step6);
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
			jle short L5         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L5:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	p[0x0] = 1;
	p[0x1] = 0x63317346;
	p[0x2] = 1;
	p[0x3] = 0x3f3f;
	p[0x4] = (int) str_CHAPTER_1_F_MAIN;
	p[0x5] = 0;
	p[0x6] = 0;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0xb] = 0x429;
	p[0xc] = 0x47;
	p[0xf] = (int) d2_IsTutorialStepAllowed;
	p[0xd] = 0;
	p[0xe] = 0;
	p[0x10] = 3;
	p[0x11] = 0x47;
	p[0x12] = 0xb;
	p[0x1a] = 7;
	p[0x1b] = 0;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter1Step7);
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
			jle short L6         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L6:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	p[0x0] = 1;
	p[0x1] = 0x63317347;
	p[0x2] = 1;
	p[0x3] = 0x3f41;
	p[0x4] = (int) str_CHAPTER_1_G_MAIN;
	p[0x5] = 0x3f43;
	p[0x6] = (int) str_CHAPTER_1_G_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f44;
	p[0xa] = (int) str_CHAPTER_1_G_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xf] = (int) d2_IsTutorialStepAllowed;
	p[0xd] = 0;
	p[0xe] = 0;
	p[0x10] = 0xc;
	p[0x11] = 0x2148;
	p[0x12] = 0xa;
	p[0x1a] = 0x17;
	p[0x1b] = 0;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter1Step8);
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
			jle short L7         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L7:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	p[0x0] = 1;
	p[0x1] = 0x63317348;
	p[0x2] = 1;
	p[0x3] = 0x3f45;
	p[0x4] = (int) str_CHAPTER_1_H_MAIN;
	p[0x5] = 0x3f47;
	p[0x6] = (int) str_CHAPTER_1_H_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f48;
	p[0xa] = (int) str_CHAPTER_1_H_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xf] = (int) d2_IsTutorialStepAllowed;
	p[0xd] = 0;
	p[0xe] = 0;
	p[0x10] = 0x13;
	p[0x11] = 0x2148;
	p[0x12] = 0xa;
	p[0x1a] = 0x817;
	p[0x1b] = 0;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter1Step9);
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
			jle short L8         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L8:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	p[0x0] = 1;
	p[0x1] = 0x63317349;
	p[0x2] = 1;
	p[0x3] = 0x3f49;
	p[0x4] = (int) str_CHAPTER_1_I_MAIN;
	p[0x5] = 0x3f4b;
	p[0x6] = (int) str_CHAPTER_1_I_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f4c;
	p[0xa] = (int) str_CHAPTER_1_I_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xf] = (int) d2_IsTutorialStepAllowed;
	p[0xd] = 0;
	p[0xe] = 0;
	p[0x10] = 0x14;
	p[0x11] = 0x2148;
	p[0x12] = 0xa;
	p[0x1a] = 0x1817;
	p[0x1b] = 0;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter1Step10);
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
			jle short L9         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L9:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	p[0x0] = 1;
	p[0x1] = 0x6331734a;
	p[0x2] = 1;
	p[0x3] = 0x3f4d;
	p[0x4] = (int) str_CHAPTER_1_J_MAIN;
	p[0x5] = 0x3f4f;
	p[0x6] = (int) str_CHAPTER_1_J_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f50;
	p[0xa] = (int) str_CHAPTER_1_J_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x163;
	p[0xf] = (int) d2_IsTutorialStepAllowed;
	p[0xd] = 0;
	p[0xe] = (int) d2_UpdateTutCh1Cat0aStep;
	p[0x10] = 0xd;
	p[0x11] = 0x2148;
	p[0x12] = 0xa;
	p[0x1a] = 0x1837;
	p[0x1b] = 0;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter1Outro);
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
			jle short L10        ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L10:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	p[0x0] = 1;
	p[0x1] = 0x75747231;
	p[0x2] = 3;
	p[0x3] = 0x3f51;
	p[0x4] = (int) str_CHAPTER_1_OUTRO;
	p[0x5] = 0;
	p[0x6] = 0;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0xb] = -1;
	p[0xc] = 0x163;
	p[0xf] = (int) d2_IsTutorialStepAllowed;
	p[0xd] = 0;
	p[0xe] = 0;
	p[0x10] = 0;
	p[0x11] = 0;
	p[0x12] = 0xb;
	p[0x1a] = 0x1837;
	p[0x1b] = 0;
	p[0x1c] = 0;
	d2_TutorialSampleBanks[1] = sb_LoadLocalizedSampleBank(str_TUTORIAL_CHAPTER_1_sbf, 0);
	return first;
fail:
	d2_FreeTutorialNodes(first);
	return 0;
}
