extern char str_CHAPTER_2_OUTRO[];
extern char str_CHAPTER_2_F_REMIND[];
extern char str_CHAPTER_2_F_MAIN[];
extern char str_FTInitChapter2Outro[];
extern char str_CHAPTER_2_E_DONE[];
extern char str_CHAPTER_2_E_REMIND[];
extern char str_CHAPTER_2_E_MAIN[];
extern char str_FTInitChapter2Step7[];
extern char str_CHAPTER_2_D_DONE[];
extern char str_CHAPTER_2_D_REMIND[];
extern char str_CHAPTER_2_D_MAIN[];
extern char str_FTInitChapter2Step6[];
extern char str_CHAPTER_2_C1_DONE[];
extern char str_CHAPTER_2_C1_REMIND[];
extern char str_CHAPTER_2_C1_MAIN[];
extern char str_FTInitChapter2Step5[];
extern char str_CHAPTER_2_C_DONE[];
extern char str_CHAPTER_2_C_REMIND[];
extern char str_CHAPTER_2_C_MAIN[];
extern char str_FTInitChapter2Step4[];
extern char str_CHAPTER_2_B_DONE[];
extern char str_CHAPTER_2_B_REMIND[];
extern char str_CHAPTER_2_B_MAIN[];
extern char str_FTInitChapter2Step3[];
extern char str_CHAPTER_2_A_DONE[];
extern char str_CHAPTER_2_A_REMIND[];
extern char str_CHAPTER_2_A_MAIN[];
extern char str_FTInitChapter2Step2[];
extern char str_CHAPTER_2_INTRO[];
extern char str_FTInitChapter2Step1[];
extern char str_FTInitChapter2Intro[];

extern char str_TUTORIAL_CHAPTER_2_sbf[];
#if !defined(REBREW_GOLDDETL)
extern int d2_TutorialSampleBanks[6];
#endif
int sb_LoadLocalizedSampleBank(char*, int);
int* m_alloc(int size, char* tag);
void d2_FreeTutorialNodes(int*);
void d2_IsTutorialStepAllowed(void);
void d2_CheckTutCh2RathausGate(void);
void d2_CheckTutCh2RathausAction110(void);
void d2_CheckTutorialStep0x1a(void);
void d2_AllowTutCh2RathausMsg19(void);
void d2_AllowTutCh2Cat0fOr02Msg19(void);
void d2_AllowTutCh2Cat0fOr02Or12Msg19(void);
void d2_CheckTutCh2Step2Done(void);
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
void d2_CheckTutCh2Step3Done(void);
void d2_CheckTutCh2RathausStepDone(void);
void d2_UpdateTutCh2Cat0dStep(void);
void d2_InitTutCh2GildeStep(int mode);
#include "Develop/Units/d2.v1/d2_gui.h"
void d2_FocusTutorialBuilding0x0a(int step);
void d2_UpdateTutCh2Node74Step(void);

/* ADDRESS: GOLD 0x00579100 */
/* ADDRESS: GOLDTL 0x005816f0 */
/* ADDRESS: GOLDDETL 0x00567460 */
/* ADDRESS: GOLDDE 0x00578e40 */
int* d2_CreateTutorialChapter2(void)
{
	int* first;
	int* p;

	first = 0;
	p = m_alloc(0x74, str_FTInitChapter2Intro);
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
	p[0x0] = 2;
	p[0x1] = 0x6e747232;
	p[0x2] = 0;
	p[0x3] = 0x3f53;
	p[0x4] = (int) str_CHAPTER_2_INTRO;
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
	p[0x1a] = 0x1837;
	p[0x1b] = 0;
	p[0x1c] = 0;
	first = p;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter2Step1);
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
	p[0x0] = 2;
	p[0x1] = 0x63327341;
	p[0x2] = 1;
	p[0x3] = 0x3f55;
	p[0x4] = (int) str_CHAPTER_2_A_MAIN;
	p[0x5] = 0x3f57;
	p[0x6] = (int) str_CHAPTER_2_A_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f58;
	p[0xa] = (int) str_CHAPTER_2_A_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xf] = (int) d2_IsTutorialStepAllowed;
	p[0xd] = 0;
	p[0xe] = (int) d2_CheckTutCh2Step2Done;
	p[0x10] = 1;
	p[0x11] = 0x2148;
	p[0x12] = 0xa;
	p[0x1a] = 0x1837;
	p[0x1b] = 0;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter2Step2);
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
	p[0x0] = 2;
	p[0x1] = 0x63327342;
	p[0x2] = 1;
	p[0x3] = 0x3f59;
	p[0x4] = (int) str_CHAPTER_2_B_MAIN;
	p[0x5] = 0x3f5b;
	p[0x6] = (int) str_CHAPTER_2_B_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f5c;
	p[0xa] = (int) str_CHAPTER_2_B_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0xd5;
	p[0xf] = (int) d2_CheckTutCh2RathausGate;
	p[0xd] = (int) d2_InitTutCh2RathausStep;
	p[0xe] = (int) d2_CheckTutCh2Step3Done;
	p[0x10] = 1;
	p[0x11] = 0x2148;
	p[0x12] = 0xb;
	p[0x1a] = 0x5837;
	p[0x1b] = 0;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter2Step3);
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
	p[0x0] = 2;
	p[0x1] = 0x63327343;
	p[0x2] = 1;
	p[0x3] = 0x3f5d;
	p[0x4] = (int) str_CHAPTER_2_C_MAIN;
	p[0x5] = 0x3f5f;
	p[0x6] = (int) str_CHAPTER_2_C_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f60;
	p[0xa] = (int) str_CHAPTER_2_C_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xf] = (int) d2_CheckTutCh2RathausAction110;
	p[0xd] = 0;
	p[0xe] = (int) d2_CheckTutCh2RathausStepDone;
	p[0x10] = 1;
	p[0x11] = 0x2148;
	p[0x12] = 0xa;
	p[0x1a] = 0x5837;
	p[0x1b] = 0xe00;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter2Step4);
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
	p[0x0] = 2;
	p[0x1] = 0x63327344;
	p[0x2] = 1;
	p[0x3] = 0x3f61;
	p[0x4] = (int) str_CHAPTER_2_C1_MAIN;
	p[0x5] = 0x3f63;
	p[0x6] = (int) str_CHAPTER_2_C1_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f64;
	p[0xa] = (int) str_CHAPTER_2_C1_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xd] = 0;
	p[0xf] = (int) d2_CheckTutorialStep0x1a;
	p[0xe] = (int) d2_UpdateTutCh2Action110Step;
	p[0x10] = 1;
	p[0x11] = 0x2148;
	p[0x12] = 0xa;
	p[0x1a] = 0x5837;
	p[0x1b] = 0x1e00;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter2Step5);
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
	p[0x0] = 2;
	p[0x1] = 0x63327345;
	p[0x2] = 1;
	p[0x3] = 0x3f65;
	p[0x4] = (int) str_CHAPTER_2_D_MAIN;
	p[0x5] = 0x3f67;
	p[0x6] = (int) str_CHAPTER_2_D_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f68;
	p[0xa] = (int) str_CHAPTER_2_D_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xf] = (int) d2_AllowTutCh2RathausMsg19;
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	p[0xd] = (int) d2_FocusTutorialBuilding0x0a;
#else
	p[0xd] = (int) d2_InitTutCh2GildeStep;
#endif
	p[0xe] = (int) d2_UpdateTutCh2Cat0dStep;
	p[0x10] = 1;
	p[0x11] = 0x2148;
	p[0x12] = 0xa;
	p[0x1a] = 0x5837;
	p[0x1b] = 0x1e00;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter2Step6);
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
	p[0x0] = 2;
	p[0x1] = 0x63327346;
	p[0x2] = 1;
	p[0x3] = 0x3f69;
	p[0x4] = (int) str_CHAPTER_2_E_MAIN;
	p[0x5] = 0x3f6b;
	p[0x6] = (int) str_CHAPTER_2_E_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f6c;
	p[0xa] = (int) str_CHAPTER_2_E_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xf] = (int) d2_AllowTutCh2Cat0fOr02Msg19;
	p[0xd] = (int) d2_FocusTutorialBuilding0x0a;
	p[0xe] = (int) d2_UpdateTutCh2Node13Step;
	p[0x10] = 1;
	p[0x11] = 0x2148;
	p[0x12] = 0xa;
	p[0x1a] = 0x5837;
	p[0x1b] = 0x1e00;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter2Step7);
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
	p[0x0] = 2;
	p[0x1] = 0x63327347;
	p[0x2] = 1;
	p[0x3] = 0x3f6d;
	p[0x4] = (int) str_CHAPTER_2_F_MAIN;
	p[0x5] = 0x3f6f;
	p[0x6] = (int) str_CHAPTER_2_F_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xf] = (int) d2_AllowTutCh2Cat0fOr02Or12Msg19;
	p[0xd] = 0;
	p[0xe] = (int) d2_UpdateTutCh2Node74Step;
	p[0x10] = 1;
	p[0x11] = 0x429;
	p[0x12] = 0xa;
	p[0x1a] = 0x5837;
	p[0x1b] = 0x1e00;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter2Outro);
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
	p[0x0] = 2;
	p[0x1] = 0x75747232;
	p[0x2] = 3;
	p[0x3] = 0x3f70;
	p[0x4] = (int) str_CHAPTER_2_OUTRO;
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
	p[0x1a] = 0x5837;
	p[0x1b] = 0x1e00;
	p[0x1c] = 0;
	d2_TutorialSampleBanks[2] = sb_LoadLocalizedSampleBank(str_TUTORIAL_CHAPTER_2_sbf, 0);
	return first;
fail:
	d2_FreeTutorialNodes(first);
	return 0;
}
