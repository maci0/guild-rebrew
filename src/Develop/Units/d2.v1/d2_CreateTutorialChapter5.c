#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"

extern char str_CHAPTER_5_G_MAIN[];
extern char str_CHAPTER_5_F_DONE[];
extern char str_CHAPTER_5_F_REMIND[];
extern char str_CHAPTER_5_F_MAIN[];
extern char str_CHAPTER_5_E_DONE[];
extern char str_CHAPTER_5_E_REMIND[];
extern char str_CHAPTER_5_E_MAIN[];
extern char str_FTInitChapter5Step5[];
extern char str_CHAPTER_5_C1_DONE[];
extern char str_Chapter_5_C1_Step_Aux[];
extern char str_CHAPTER_5_C1_REMIND[];
extern char str_CHAPTER_5_C1_MAIN[];
extern char str_FTInitChapter5Step4[];
extern char str_CHAPTER_5_C_DONE[];
extern char str_Chapter_5_C_Step_Aux[];
extern char str_CHAPTER_5_C_REMIND[];
extern char str_CHAPTER_5_C_MAIN[];
extern char str_FTInitAnimChapter5Step2[];
extern char str_CHAPTER_5_D_DONE[];
extern char str_CHAPTER_5_D_REMIND[];
extern char str_CHAPTER_5_D_MAIN[];
extern char str_FTInitChapter5Step2[];
extern char str_CHAPTER_5_B_DONE[];
extern char str_CHAPTER_5_B_REMIND[];
extern char str_CHAPTER_5_B_MAIN[];
extern char str_FTInitChapter5Step3[];
extern char str_CHAPTER_5_INTRO[];
extern char str_FTInitChapter5Step1[];
extern char str_FTInitChapter5Intro[];

extern char str_TUTORIAL_CHAPTER_5_sbf[];
extern int d2_TutorialSampleBanks[6];
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/Units/m_alloc/m_alloc.h"
void d2_FreeTutorialNodes(int*);
void d2_GrantTutorialLumber(void);
void d2_FocusTutorialBuilding0x02(void);
void d2_SendTutorialTownMsgA0(void);

#if defined(REBREW_GOLD)
#define TUTORIAL_SCREEN_WIDTH (*(unsigned short*) &d2_ViewportWidth)
#else
#define TUTORIAL_SCREEN_WIDTH d2_ViewportWidth
#endif

/* ADDRESS: GOLDDETL 0x005694d0 */
/* ADDRESS: GOLDDE 0x0057aeb0 */
int* d2_CreateTutorialChapter5(void)
{
	int* first;
	int* p;

	first = 0;
	p = m_alloc(0x74, str_FTInitChapter5Intro);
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
	p[0x0] = 5;
	p[0x1] = 0x6e747235;
	p[0x2] = 0;
	p[0x3] = 0x3fb5;
	p[0x4] = (int) str_CHAPTER_5_INTRO;
	p[0x5] = 0;
	p[0x6] = 0;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0xb] = -1;
	p[0xc] = 0x8e;
	p[0xd] = (int) d2_FocusTutorialBuilding0x02;
	p[0xe] = 0;
	p[0x10] = 0;
	p[0x11] = 0;
	p[0x12] = 0xb;
	p[0x1a] = 0x5f77;
	p[0x1b] = 0x1f70;
	p[0x1c] = 0;
	first = p;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter5Step1);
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
	p[0x0] = 5;
	p[0x1] = 0x63357331;
	p[0x2] = 1;
	p[0x3] = 0x3fb7;
	p[0x4] = (int) str_CHAPTER_5_B_MAIN;
	p[0x5] = 0x3fb9;
	p[0x6] = (int) str_CHAPTER_5_B_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3fba;
	p[0xa] = (int) str_CHAPTER_5_B_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x163;
	p[0xd] = 0;
	p[0xe] = 0;
	p[0x10] = 0x2c;
	p[0x11] = 0x1aa;
	p[0x12] = 0xb;
	p[0x1a] = 0x1877;
	p[0x1b] = 0x1f78;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter5Step3);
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
	p[0x0] = 5;
	p[0x1] = 0x63357333;
	p[0x2] = 1;
	p[0x3] = 0x3fc5;
	p[0x4] = (int) str_CHAPTER_5_D_MAIN;
	p[0x5] = 0x3fc7;
	p[0x6] = (int) str_CHAPTER_5_D_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3fc8;
	p[0xa] = (int) str_CHAPTER_5_D_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xd] = 0;
	p[0xe] = 0;
	p[0x10] = 0xf;
	p[0x11] = 0x2148;
	p[0x12] = 0xa;
	p[0x1a] = 0x18f7;
	p[0x1b] = 0x1f78;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter5Step2);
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
	p[0x0] = 5;
	p[0x1] = 0x63357332;
	p[0x2] = 2;
	p[0x3] = 0x3fbb;
	p[0x4] = (int) str_CHAPTER_5_C_MAIN;
	p[0x5] = 0x3fbe;
	p[0x6] = (int) str_CHAPTER_5_C_REMIND;
	p[0x7] = 0x3fbd;
	p[0x8] = (int) str_Chapter_5_C_Step_Aux;
	p[0x9] = 0x3fbf;
	p[0xa] = (int) str_CHAPTER_5_C_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0xd5;
	p[0xe] = 0;
	p[0xd] = (int) d2_GrantTutorialLumber;
	p[0xf] = (int) d2_CheckTutCh5Msg29Node155Gate;
	p[0x10] = 0x17;
	p[0x11] = 0x58c;
	p[0x12] = 9;
	p[0x1a] = 0x1877;
	p[0x13] = 0x29;
	p[0x14] = 0;
	p[0x15] = 0;
	p[0x17] = 2;
	p[0x18] = (int) d2_GetTutCh5SubStep;
	p[0x19] = (int) m_alloc(0x58, str_FTInitAnimChapter5Step2);
	if (p[0x19] == 0) {
		goto fail;
	}
	if (TUTORIAL_SCREEN_WIDTH == 800) {
		((float*) p[0x19])[0] = 140.0f;
		((float*) p[0x19])[1] = 170.0f;
		((float*) p[0x19])[2] = 250.0f;
		((float*) p[0x19])[3] = 290.0f;
		((float*) p[0x19])[4] = 450.0f;
		((float*) p[0x19])[5] = 290.0f;
		((float*) p[0x19])[6] = 600.0f;
		((float*) p[0x19])[7] = 305.0f;
	}
	else if (TUTORIAL_SCREEN_WIDTH == 1024) {
		((float*) p[0x19])[0] = 250.0f;
		((float*) p[0x19])[1] = 255.0f;
		((float*) p[0x19])[2] = 400.0f;
		((float*) p[0x19])[3] = 400.0f;
		((float*) p[0x19])[4] = 600.0f;
		((float*) p[0x19])[5] = 450.0f;
		((float*) p[0x19])[6] = 710.0f;
		((float*) p[0x19])[7] = 390.0f;
	}
	else {
		((float*) p[0x19])[0] = 626.0f;
		((float*) p[0x19])[1] = 350.0f;
		((float*) p[0x19])[2] = 636.0f;
		((float*) p[0x19])[3] = 430.0f;
		((float*) p[0x19])[4] = 376.0f;
		((float*) p[0x19])[5] = 440.0f;
		((float*) p[0x19])[6] = 336.0f;
		((float*) p[0x19])[7] = 320.0f;
	}
	((float*) p[0x19])[8] = 35.0f;
	((float*) p[0x19])[9] = 177.0f;
	((float*) p[0x19])[10] = 106.0f;
	if (TUTORIAL_SCREEN_WIDTH == 800) {
		((float*) p[0x19])[11] = 700.0f;
		((float*) p[0x19])[12] = 310.0f;
		((float*) p[0x19])[13] = 700.0f;
		((float*) p[0x19])[14] = 310.0f;
		((float*) p[0x19])[15] = 700.0f;
		((float*) p[0x19])[16] = 310.0f;
		((float*) p[0x19])[17] = 700.0f;
		((float*) p[0x19])[18] = 310.0f;
	}
	else if (TUTORIAL_SCREEN_WIDTH == 1024) {
		((float*) p[0x19])[11] = 924.0f;
		((float*) p[0x19])[12] = 310.0f;
		((float*) p[0x19])[13] = 924.0f;
		((float*) p[0x19])[14] = 310.0f;
		((float*) p[0x19])[15] = 924.0f;
		((float*) p[0x19])[16] = 310.0f;
		((float*) p[0x19])[17] = 924.0f;
		((float*) p[0x19])[18] = 310.0f;
	}
	else {
		((float*) p[0x19])[11] = 560.0f;
		((float*) p[0x19])[12] = 420.0f;
		((float*) p[0x19])[13] = 710.0f;
		((float*) p[0x19])[14] = 370.0f;
		((float*) p[0x19])[15] = 860.0f;
		((float*) p[0x19])[16] = 320.0f;
		((float*) p[0x19])[17] = 1020.0f;
		((float*) p[0x19])[18] = 310.0f;
	}
	((float*) p[0x19])[19] = 0.0f;
	((float*) p[0x19])[20] = 7.0f;
	((float*) p[0x19])[21] = 21.0f;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter5Step2);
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
	p[0x0] = 5;
	p[0x1] = 0x63357332;
	p[0x2] = 2;
	p[0x3] = 0x3fc0;
	p[0x4] = (int) str_CHAPTER_5_C1_MAIN;
	p[0x5] = 0x3fc3;
	p[0x6] = (int) str_CHAPTER_5_C1_REMIND;
	p[0x7] = 0x3fc2;
	p[0x8] = (int) str_Chapter_5_C1_Step_Aux;
	p[0x9] = 0x3fc4;
	p[0xa] = (int) str_CHAPTER_5_C1_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0xd5;
	p[0xe] = 0;
	p[0x10] = 0x14;
	p[0x11] = 0x2148;
	p[0x12] = 9;
	p[0x1a] = 0x1877;
	p[0x13] = 0x2d;
	p[0x14] = 0;
	p[0x15] = 0;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter5Step4);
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
	p[0x0] = 5;
	p[0x1] = 0x63357334;
	p[0x2] = 1;
	p[0x3] = 0x3fc9;
	p[0x4] = (int) str_CHAPTER_5_E_MAIN;
	p[0x5] = 0x3fcb;
	p[0x6] = (int) str_CHAPTER_5_E_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3fcc;
	p[0xa] = (int) str_CHAPTER_5_E_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x163;
	p[0xd] = (int) d2_GrantTutorialCh5Reward;
	p[0xe] = 0;
	p[0x10] = 0x2e;
	p[0x11] = 0x2148;
	p[0x12] = 0xa;
	p[0x1a] = 0x18f7;
	p[0x1b] = 0x3f78;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter5Step5);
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
	p[0x0] = 5;
	p[0x1] = 0x63357335;
	p[0x2] = 1;
	p[0x3] = 0x3fcd;
	p[0x4] = (int) str_CHAPTER_5_F_MAIN;
	p[0x5] = 0x3fcf;
	p[0x6] = (int) str_CHAPTER_5_F_REMIND;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3fd0;
	p[0xa] = (int) str_CHAPTER_5_F_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0xd5;
	p[0xd] = (int) d2_RunTutorialOfficeStep;
	p[0xe] = 0;
	p[0x10] = 0x2f;
	p[0x11] = 0x2148;
	p[0x12] = 0xa;
	p[0x1a] = 0x18f7;
	p[0x1b] = 0xbf78;
	p[0x1c] = 0;
	p[0x1c] = (int) m_alloc(0x74, str_FTInitChapter5Step5);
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
	p[0x0] = 6;
	p[0x1] = 0x63357336;
	p[0x2] = 1;
	p[0x3] = 0x3fd1;
	p[0x4] = (int) str_CHAPTER_5_G_MAIN;
	p[0x5] = 0;
	p[0x6] = 0;
	p[0x7] = 0;
	p[0x8] = 0;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xd] = (int) d2_SendTutorialTownMsgA0;
	p[0xe] = 0;
	p[0x10] = 0x30;
	p[0x11] = 0;
	p[0x12] = 0xb;
	p[0x1a] = 0x18f7;
	p[0x1b] = 0xbf78;
	p[0x1c] = 0;
	d2_TutorialSampleBanks[5] = sb_LoadLocalizedSampleBank(str_TUTORIAL_CHAPTER_5_sbf, 0);
	return first;
fail:
	d2_FreeTutorialNodes(first);
	return 0;
}
