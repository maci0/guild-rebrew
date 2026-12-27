/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

extern int* const d2_TutorialState;
extern char* d2_TutorialNodeList;

void d2_FreeTutorialNodes(char* node);
void d2_IsTutorialStepAllowed(void);
void d2_UpdateTutCh1FocusStep(void);

void d2_CheckTutCh2RathausGate(void);
void d2_CheckTutCh2RathausAction110(void);
void d2_CheckTutorialStep0x1a(void);
void d2_AllowTutCh2RathausMsg19(void);
void d2_AllowTutCh2Cat0fOr02Msg19(void);
void d2_AllowTutCh2Cat0fOr02Or12Msg19(void);
void d2_CheckTutCh2Step2Done(void);

/* ADDRESS: GOLDDETL 0x00566990 */
/* ADDRESS: GOLDDE 0x00578370 */
void d2_ShutdownTutorial(void)
{
	int i;

	for (i = 0; i < 6; i++) {
		if (d2_TutorialSampleBanks[i] != 0) {
			sb_ReleaseSampleBank((char*) d2_TutorialSampleBanks[i]);
		}
	}
	d2_FreeTutorialNodes(d2_TutorialNodeList);
	(*(int*) &d2_TutorialNodeList) = 0;
	d2_TutorialState[0] = 0;
	d2_TutorialState[2] = 0;
	d2_TutorialState[3] = 0;
	d2_TutorialState[4] = 0;
	d2_TutorialState[5] = 0;
	d2_TutorialState[6] = 0;
	d2_TutorialState[7] = 0;
	d2_TutorialState[8] = -1;
	d2_DestroyForm(d2_TutorialState[9]);
	d2_TutorialState[9] = -1;
	d2_DestroyForm(d2_TutorialState[13]);
	d2_TutorialState[13] = -1;
	d2_TutorialState[5] = 0;
	d2_TutorialActive = 0;
	d2_TutorialPaused = 0;
}

/* ADDRESS: GOLD 0x00578700 */
/* ADDRESS: GOLDTL 0x00580cf0 */
/* ADDRESS: GOLDDETL 0x00566a60 */
/* ADDRESS: GOLDDE 0x00578440 */
void d2_FreeTutorialNodes(char* node)
{
	if (node != 0) {
		if (*(char**) (node + 0x70) != 0) {
			d2_FreeTutorialNodes(*(char**) (node + 0x70));
		}
		if (*(void**) (node + 0x58) != 0) {
			m_FreeTracked(*(void**) (node + 0x58));
			*(void**) (node + 0x58) = 0;
		}
		if (*(void**) (node + 0x64) != 0) {
			m_FreeTracked(*(void**) (node + 0x64));
			*(void**) (node + 0x64) = 0;
		}
		m_FreeTracked(node);
	}
}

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
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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

/* ADDRESS: GOLD 0x00578830 */
/* ADDRESS: GOLDTL 0x00580e20 */
/* ADDRESS: GOLDDETL 0x00566b90 */
/* ADDRESS: GOLDDE 0x00578570 */
int* d2_CreateTutorialChapter1(void)
{
	int* first;
	int* p;

	first = 0;
	p = m_alloc(0x74, "FTInitChapter1Intro");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_1_INTRO";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter1Step1");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_1_A_MAIN";
	p[0x5] = 0x3f2e;
	p[0x6] = (int) "CHAPTER_1_A_REMIND";
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f2f;
	p[0xa] = (int) "CHAPTER_1_A_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter1Step3");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_1_C_MAIN";
	p[0x5] = 0x3f33;
	p[0x6] = (int) "CHAPTER_1_C_REMIND";
	p[0x7] = 0x3f32;
	p[0x8] = (int) "Chapter_1_C_Aux";
	p[0x9] = 0x3f34;
	p[0xa] = (int) "CHAPTER_1_C_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter1Step4");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_1_D_MAIN";
	p[0x5] = 0x3f38;
	p[0x6] = (int) "CHAPTER_1_D_REMIND";
	p[0x7] = 0x3f37;
	p[0x8] = (int) "Chapter_1_D_Aux";
	p[0x9] = 0x3f39;
	p[0xa] = (int) "CHAPTER_1_D_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter1Step5");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_1_E_MAIN";
	p[0x5] = 0x3f3d;
	p[0x6] = (int) "CHAPTER_1_E_REMIND";
	p[0x7] = 0x3f3c;
	p[0x8] = (int) "Chapter_1_E_Aux";
	p[0x9] = 0x3f3e;
	p[0xa] = (int) "CHAPTER_1_E_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter1Step6");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_1_F_MAIN";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter1Step7");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_1_G_MAIN";
	p[0x5] = 0x3f43;
	p[0x6] = (int) "CHAPTER_1_G_REMIND";
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f44;
	p[0xa] = (int) "CHAPTER_1_G_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter1Step8");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_1_H_MAIN";
	p[0x5] = 0x3f47;
	p[0x6] = (int) "CHAPTER_1_H_REMIND";
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f48;
	p[0xa] = (int) "CHAPTER_1_H_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter1Step9");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_1_I_MAIN";
	p[0x5] = 0x3f4b;
	p[0x6] = (int) "CHAPTER_1_I_REMIND";
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f4c;
	p[0xa] = (int) "CHAPTER_1_I_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter1Step10");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_1_J_MAIN";
	p[0x5] = 0x3f4f;
	p[0x6] = (int) "CHAPTER_1_J_REMIND";
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f50;
	p[0xa] = (int) "CHAPTER_1_J_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter1Outro");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_1_OUTRO";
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
	d2_TutorialSampleBanks[1] = sb_LoadLocalizedSampleBank("TUTORIAL_CHAPTER_1.sbf", 0);
	return first;
fail:
	d2_FreeTutorialNodes((char*) first);
	return 0;
}

void d2_CheckTutCh2Step3Done(void);
void d2_CheckTutCh2RathausStepDone(void);
void d2_UpdateTutCh2Cat0dStep(void);
void d2_InitTutCh2GildeStep(int mode);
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
	p = m_alloc(0x74, "FTInitChapter2Intro");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_2_INTRO";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter2Step1");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_2_A_MAIN";
	p[0x5] = 0x3f57;
	p[0x6] = (int) "CHAPTER_2_A_REMIND";
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f58;
	p[0xa] = (int) "CHAPTER_2_A_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter2Step2");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_2_B_MAIN";
	p[0x5] = 0x3f5b;
	p[0x6] = (int) "CHAPTER_2_B_REMIND";
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f5c;
	p[0xa] = (int) "CHAPTER_2_B_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter2Step3");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_2_C_MAIN";
	p[0x5] = 0x3f5f;
	p[0x6] = (int) "CHAPTER_2_C_REMIND";
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f60;
	p[0xa] = (int) "CHAPTER_2_C_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter2Step4");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_2_C1_MAIN";
	p[0x5] = 0x3f63;
	p[0x6] = (int) "CHAPTER_2_C1_REMIND";
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f64;
	p[0xa] = (int) "CHAPTER_2_C1_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter2Step5");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_2_D_MAIN";
	p[0x5] = 0x3f67;
	p[0x6] = (int) "CHAPTER_2_D_REMIND";
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f68;
	p[0xa] = (int) "CHAPTER_2_D_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter2Step6");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_2_E_MAIN";
	p[0x5] = 0x3f6b;
	p[0x6] = (int) "CHAPTER_2_E_REMIND";
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3f6c;
	p[0xa] = (int) "CHAPTER_2_E_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter2Step7");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_2_F_MAIN";
	p[0x5] = 0x3f6f;
	p[0x6] = (int) "CHAPTER_2_F_REMIND";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter2Outro");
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	p[0x4] = (int) "CHAPTER_2_OUTRO";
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
	d2_TutorialSampleBanks[2] = sb_LoadLocalizedSampleBank("TUTORIAL_CHAPTER_2.sbf", 0);
	return first;
fail:
	d2_FreeTutorialNodes((char*) first);
	return 0;
}
