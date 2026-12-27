#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "Units/units_storage.h"

#include <string.h>

/* SIZE 0x6 */
typedef struct {
	char c[6];
} Name6;

/* SIZE 0x5 */
typedef struct {
	char c[5];
} Name5;

extern int* const d2_TutorialState;
extern int d2_CompletedTutorialFlags[5];

#pragma intrinsic(strcpy)

void d2_FreeTutorialNodes(char* node);
void d2_UpdateTutCh4Cat12Msg10Step(void);
void d2_GrantTutorialGold(void);
void d2_FocusTutorialBuilding0x12(void);
void d2_GrantTutorialLumber(void);
void d2_FocusTutorialBuilding0x02(void);
void d2_SendTutorialTownMsgA0(void);
int gm_FindHeadIconIndex(char*);
Name6 gm_GetStatRecord(int);

#if defined(REBREW_GOLD)
int d2_CreateElement(short, short, int);
void d2_PositionControl(short, short, int);
#else
void d2_PositionControl(int, int, int);
#endif

/* ADDRESS: GOLD 0x0057ad40 */
/* ADDRESS: GOLDTL 0x00583330 */
/* ADDRESS: GOLDDETL 0x005690a0 */
/* ADDRESS: GOLDDE 0x0057aa80 */
int* d2_CreateTutorialChapter4(void)
{
	int* first;
	int* p;

	first = 0;
	p = m_alloc(0x74, "FTInitChapter4Intro");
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
	p[0x0] = 3;
	p[0x1] = 0x6e747234;
	p[0x2] = 0;
	p[0x3] = 0x3fa2;
	p[0x4] = (int) "CHAPTER_4_INTRO";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter4Step4");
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
	p[0x1] = 0x63347334;
	p[0x2] = 2;
	p[0x3] = 0x3fa4;
	p[0x4] = (int) "CHAPTER_4_D_MAIN";
	p[0x5] = 0x3fa7;
	p[0x6] = (int) "CHAPTER_4_D_REMIND";
	p[0x7] = 0x3fa6;
	p[0x8] = (int) "Chapter_4_D_Aux";
	p[0x9] = 0x3fa8;
	p[0xa] = (int) "CHAPTER_4_D_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter4Step2");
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
	p[0x1] = 0x63347332;
	p[0x2] = 2;
	p[0x3] = 0x3fa9;
	p[0x4] = (int) "CHAPTER_4_B_MAIN";
	p[0x5] = 0x3fac;
	p[0x6] = (int) "CHAPTER_4_B_REMIND";
	p[0x7] = 0x3fab;
	p[0x8] = (int) "Chapter_4_B_Aux";
	p[0x9] = 0x3fad;
	p[0xa] = (int) "CHAPTER_4_B_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter4Step5");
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
	p[0x1] = 0x63347335;
	p[0x2] = 2;
	p[0x3] = 0x3fae;
	p[0x4] = (int) "CHAPTER_4_E_MAIN";
	p[0x5] = 0x3fb1;
	p[0x6] = (int) "CHAPTER_4_E_REMIND";
	p[0x7] = 0x3fb0;
	p[0x8] = (int) "Chapter_4_E_Aux";
	p[0x9] = 0x3fb2;
	p[0xa] = (int) "CHAPTER_4_E_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter4Outro");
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
	p[0x0] = 4;
	p[0x1] = 0x75747234;
	p[0x2] = 3;
	p[0x3] = 0x3fb3;
	p[0x4] = (int) "CHAPTER_4_OUTRO";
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
	d2_TutorialSampleBanks[4] = sb_LoadLocalizedSampleBank("TUTORIAL_CHAPTER_4.sbf", 0);
	return first;
fail:
	d2_FreeTutorialNodes((char*) first);
	return 0;
}

/* ADDRESS: GOLDDETL 0x005694d0 */
/* ADDRESS: GOLDDE 0x0057aeb0 */
int* d2_CreateTutorialChapter5(void)
{
	int* first;
	int* p;

	first = 0;
	p = m_alloc(0x74, "FTInitChapter5Intro");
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
	p[0x0] = 5;
	p[0x1] = 0x6e747235;
	p[0x2] = 0;
	p[0x3] = 0x3fb5;
	p[0x4] = (int) "CHAPTER_5_INTRO";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter5Step1");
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
	p[0x0] = 5;
	p[0x1] = 0x63357331;
	p[0x2] = 1;
	p[0x3] = 0x3fb7;
	p[0x4] = (int) "CHAPTER_5_B_MAIN";
	p[0x5] = 0x3fb9;
	p[0x6] = (int) "CHAPTER_5_B_REMIND";
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3fba;
	p[0xa] = (int) "CHAPTER_5_B_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter5Step3");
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
	p[0x0] = 5;
	p[0x1] = 0x63357333;
	p[0x2] = 1;
	p[0x3] = 0x3fc5;
	p[0x4] = (int) "CHAPTER_5_D_MAIN";
	p[0x5] = 0x3fc7;
	p[0x6] = (int) "CHAPTER_5_D_REMIND";
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3fc8;
	p[0xa] = (int) "CHAPTER_5_D_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter5Step2");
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
	p[0x0] = 5;
	p[0x1] = 0x63357332;
	p[0x2] = 2;
	p[0x3] = 0x3fbb;
	p[0x4] = (int) "CHAPTER_5_C_MAIN";
	p[0x5] = 0x3fbe;
	p[0x6] = (int) "CHAPTER_5_C_REMIND";
	p[0x7] = 0x3fbd;
	p[0x8] = (int) "Chapter_5_C_Step_Aux";
	p[0x9] = 0x3fbf;
	p[0xa] = (int) "CHAPTER_5_C_DONE";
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
	p[0x19] = (int) m_alloc(0x58, "FTInitAnimChapter5Step2");
	if (p[0x19] == 0) {
		goto fail;
	}
#if defined(REBREW_GOLD)
	if ((*(unsigned short*) &d2_ViewportWidth) == 800) {
		((float*) p[0x19])[0] = 140.0f;
		((float*) p[0x19])[1] = 170.0f;
		((float*) p[0x19])[2] = 250.0f;
		((float*) p[0x19])[3] = 290.0f;
		((float*) p[0x19])[4] = 450.0f;
		((float*) p[0x19])[5] = 290.0f;
		((float*) p[0x19])[6] = 600.0f;
		((float*) p[0x19])[7] = 305.0f;
	}
	else if ((*(unsigned short*) &d2_ViewportWidth) == 1024) {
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
	if ((*(unsigned short*) &d2_ViewportWidth) == 800) {
		((float*) p[0x19])[11] = 700.0f;
		((float*) p[0x19])[12] = 310.0f;
		((float*) p[0x19])[13] = 700.0f;
		((float*) p[0x19])[14] = 310.0f;
		((float*) p[0x19])[15] = 700.0f;
		((float*) p[0x19])[16] = 310.0f;
		((float*) p[0x19])[17] = 700.0f;
		((float*) p[0x19])[18] = 310.0f;
	}
	else if ((*(unsigned short*) &d2_ViewportWidth) == 1024) {
#else
	if (d2_ViewportWidth == 800) {
		((float*) p[0x19])[0] = 140.0f;
		((float*) p[0x19])[1] = 170.0f;
		((float*) p[0x19])[2] = 250.0f;
		((float*) p[0x19])[3] = 290.0f;
		((float*) p[0x19])[4] = 450.0f;
		((float*) p[0x19])[5] = 290.0f;
		((float*) p[0x19])[6] = 600.0f;
		((float*) p[0x19])[7] = 305.0f;
	}
	else if (d2_ViewportWidth == 1024) {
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
	if (d2_ViewportWidth == 800) {
		((float*) p[0x19])[11] = 700.0f;
		((float*) p[0x19])[12] = 310.0f;
		((float*) p[0x19])[13] = 700.0f;
		((float*) p[0x19])[14] = 310.0f;
		((float*) p[0x19])[15] = 700.0f;
		((float*) p[0x19])[16] = 310.0f;
		((float*) p[0x19])[17] = 700.0f;
		((float*) p[0x19])[18] = 310.0f;
	}
	else if (d2_ViewportWidth == 1024) {
#endif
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter5Step2");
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
	p[0x0] = 5;
	p[0x1] = 0x63357332;
	p[0x2] = 2;
	p[0x3] = 0x3fc0;
	p[0x4] = (int) "CHAPTER_5_C1_MAIN";
	p[0x5] = 0x3fc3;
	p[0x6] = (int) "CHAPTER_5_C1_REMIND";
	p[0x7] = 0x3fc2;
	p[0x8] = (int) "Chapter_5_C1_Step_Aux";
	p[0x9] = 0x3fc4;
	p[0xa] = (int) "CHAPTER_5_C1_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter5Step4");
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
	p[0x0] = 5;
	p[0x1] = 0x63357334;
	p[0x2] = 1;
	p[0x3] = 0x3fc9;
	p[0x4] = (int) "CHAPTER_5_E_MAIN";
	p[0x5] = 0x3fcb;
	p[0x6] = (int) "CHAPTER_5_E_REMIND";
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3fcc;
	p[0xa] = (int) "CHAPTER_5_E_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter5Step5");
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
	p[0x0] = 5;
	p[0x1] = 0x63357335;
	p[0x2] = 1;
	p[0x3] = 0x3fcd;
	p[0x4] = (int) "CHAPTER_5_F_MAIN";
	p[0x5] = 0x3fcf;
	p[0x6] = (int) "CHAPTER_5_F_REMIND";
	p[0x7] = 0;
	p[0x8] = 0;
	p[0x9] = 0x3fd0;
	p[0xa] = (int) "CHAPTER_5_F_DONE";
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
	p[0x1c] = (int) m_alloc(0x74, "FTInitChapter5Step5");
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
	p[0x0] = 6;
	p[0x1] = 0x63357336;
	p[0x2] = 1;
	p[0x3] = 0x3fd1;
	p[0x4] = (int) "CHAPTER_5_G_MAIN";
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
	d2_TutorialSampleBanks[5] = sb_LoadLocalizedSampleBank("TUTORIAL_CHAPTER_5.sbf", 0);
	return first;
fail:
	d2_FreeTutorialNodes((char*) first);
	return 0;
}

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

	p = (int*) m_alloc(0x74, "FTInitMainOutro");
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
	p[4] = (int) "TUTORIAL_MAIN_OUTRO";
	p[0xb] = -1;
	p[0x12] = 0xb;
	p[0x1a] = -9;
	return p;
}
#pragma optimize("", on)

/* ADDRESS: GOLDTL 0x005840d0 */
/* ADDRESS: GOLDDETL 0x00569e40 */
/* ADDRESS: GOLDDE 0x0057b810 */
void d2_EvalCubicBezier2D(float* a, float* b, float* c, float* d, float t, float* out)
{
	float u;
	float u3;
	float t3;

	u = 1.0f - t;
	u3 = u * u * u;
	t3 = t * t * t;
	out[0] = (u * b[0] + t * c[0]) * u * t * 3.0f + u3 * a[0] + t3 * d[0];
	out[1] = (u * b[1] + t * c[1]) * u * t * 3.0f + u3 * a[1] + t3 * d[1];
}

/* ADDRESS: GOLDTL 0x00584160 */
/* ADDRESS: GOLDDETL 0x00569ed0 */
/* ADDRESS: GOLDDE 0x0057b8a0 */
void d2_UpdateTutorialArrow(int mode)
{
	char* o;
	char* hdr;
	char* frame;
	int handle;

	if (!d2_TutorialActive) {
		return;
	}
	o = (char*) d2_TutorialState;
	hdr = *(char**) (o + 0x18);
	if (*(int*) (hdr + 0x64) == 0) {
		return;
	}
	if (*(int*) (hdr + 0x5c) < 1) {
		return;
	}

	{
		int (*cb)(int);
		cb = *(int (**)(int))(hdr + 0x60);
		if (cb != 0) {
			int selection;
			selection = cb(mode);
			o = (char*) d2_TutorialState;
			if (selection <= -1) {
				mode = 2;
			}
			else if (
				selection >= 0 && selection < *(int*) (*(char**) (o + 0x18) + 0x5c) && selection != *(int*) (o + 0x54)
			) {
				*(int*) (o + 0x58) = 2;
				*(unsigned int*) ((char*) d2_TutorialState + 0x5c) = gm_GameTicks;
				*(int*) ((char*) d2_TutorialState + 0x54) = selection;
				o = (char*) d2_TutorialState;
			}
		}
	}

	o = (char*) d2_TutorialState;
	handle = *(int*) (o + 0x60);
	if (handle != -1) {
		d2_ReorderControlStack(handle);
		o = (char*) d2_TutorialState;
		if (*(int*) (o + 0x64) != main_FrameLoopDepth) {
			d2_SetSlotVisibility(*(int*) (o + 0x60), 0);
		}
		else {
			d2_SetSlotVisibility(*(int*) (o + 0x60), 1);
		}
		o = (char*) d2_TutorialState;
	}

	if (mode == 0) {
		*(int*) (o + 0x64) = main_FrameLoopDepth;
		*(unsigned int*) ((char*) d2_TutorialState + 0x5c) = gm_GameTicks;
		*(int*) ((char*) d2_TutorialState + 0x58) = 2;
		o = (char*) d2_TutorialState;
		if (*(int*) (o + 0x60) == -1) {
			frame = *(char**) (*(char**) (o + 0x18) + 0x64) + *(int*) (o + 0x54) * 0x2c;
			*(int*) ((char*) d2_TutorialState + 0x60) =
				d2_CreateElement((short) *(float*) frame, (short) *(float*) (frame + 4), 0x1d);
			o = (char*) d2_TutorialState;
		}
		frame = *(char**) (*(char**) (o + 0x18) + 0x64) + *(int*) (o + 0x54) * 0x2c;
		d2_PositionControl((short) *(float*) frame, (short) *(float*) (frame + 4), *(int*) (o + 0x60));
		return;
	}

	if (mode == 1) {
		if (*(int*) (o + 0x58) == 2) {
			if ((float) *(unsigned int*) (o + 0x5c) +
					*(float*) (*(char**) (*(char**) (o + 0x18) + 0x64) + *(int*) (o + 0x54) * 0x2c + 0x20) >
				(float) (unsigned int) gm_GameTicks) {
				return;
			}
			*(int*) (o + 0x58) = 3;
			*(unsigned int*) ((char*) d2_TutorialState + 0x5c) = gm_GameTicks;
			o = (char*) d2_TutorialState;
		}
		if (*(int*) (o + 0x58) == 3) {
			frame = *(char**) (*(char**) (o + 0x18) + 0x64) + *(int*) (o + 0x54) * 0x2c;
			if ((float) *(unsigned int*) (o + 0x5c) + *(float*) (frame + 0x24) > (float) (unsigned int) gm_GameTicks) {
				float point[2];
				float f;
				f = ((double) ((unsigned int) gm_GameTicks - *(unsigned int*) (o + 0x5c)) / *(float*) (frame + 0x24));
				d2_EvalCubicBezier2D(
					(float*) frame,
					(float*) (frame + 8),
					(float*) (frame + 0x10),
					(float*) (frame + 0x18),
					f,
					point
				);
				d2_PositionControl((short) point[0], (short) point[1], *(int*) (o + 0x60));
				return;
			}
			*(int*) (o + 0x58) = 4;
			*(unsigned int*) ((char*) d2_TutorialState + 0x5c) = gm_GameTicks;
			frame = *(char**) (*(char**) ((char*) d2_TutorialState + 0x18) + 0x64) +
					*(int*) ((char*) d2_TutorialState + 0x54) * 0x2c;
			d2_PositionControl(
				(short) *(float*) (frame + 0x18),
				(short) *(float*) (frame + 0x1c),
				*(int*) ((char*) d2_TutorialState + 0x60)
			);
			o = (char*) d2_TutorialState;
		}
		if (*(int*) (o + 0x58) == 4) {
			if ((float) *(unsigned int*) (o + 0x5c) +
					*(float*) (*(char**) (*(char**) (o + 0x18) + 0x64) + *(int*) (o + 0x54) * 0x2c + 0x28) >
				(float) (unsigned int) gm_GameTicks) {
				return;
			}
			*(int*) (o + 0x58) = 2;
			*(unsigned int*) ((char*) d2_TutorialState + 0x5c) = gm_GameTicks;
			frame = *(char**) (*(char**) ((char*) d2_TutorialState + 0x18) + 0x64) +
					*(int*) ((char*) d2_TutorialState + 0x54) * 0x2c;
			d2_PositionControl(
				(short) *(float*) frame,
				(short) *(float*) (frame + 4),
				*(int*) ((char*) d2_TutorialState + 0x60)
			);
			return;
		}
	}
	else if (mode == 2) {
		handle = *(int*) (o + 0x60);
		if (handle != -1) {
			d2_DestroyElement(handle);
			o = (char*) d2_TutorialState;
		}
		*(int*) (o + 0x60) = -1;
		*(int*) ((char*) d2_TutorialState + 0x58) = 1;
	}
	/* Gold's block layout (shared PositionControl tail at 0x57be96) needs this return. */
	return;
}

/* ADDRESS: GOLDDETL 0x0056a2a0 */
/* ADDRESS: GOLDDE 0x0057bc30 */
void d2_InitDefaultMenueProfile(void)
{
	Name6 r;

	(*(unsigned char*) d2_NewGameSlots.d2_MenuPlayerSetup) = 0x4b;
	d2_NewGameSlots.d2_MenuPlayerSetup[1] = 0x18;
	(*(unsigned char*) &(*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x3))) = 0x33;
	d2_NewGameSlots.d2_MenuPlayerSetup[2] = 0x10;
	(*(int*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x4)) = 0x59a;
	(*(unsigned char*) &(*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x8))) = 0;
	(*(unsigned char*) &(*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x9))) = 0;
	(*(int*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x88)) = gm_FindHeadIconIndex("patrizier_MANN2") + 0x639;
	strcpy(((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0xa), txt_TextTable.txt_TextEntries[16162]);
	strcpy(((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x2a), txt_TextTable.txt_TextEntries[16163]);
	r = gm_GetStatRecord((*(unsigned char*) &(*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x3))));
	*(Name5*) (d2_NewGameSlots.d2_MenuPlayerSetup + 0x50) = *(Name5*) &r;
}

#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x28];
	int value_038;
	char pad2c[0x48 - 0x2c];
	int value_058;
	char pad4c[0x1c0 - 0x4c];
	int flags_1d0;
	char pad1c4[0x2ec - 0x1c4];
} D2_CONTROL_TL;
#endif

/* ADDRESS: GOLDTL 0x005845e0 */
/* ADDRESS: GOLDDETL 0x0056a350 */
/* ADDRESS: GOLDDE 0x0057bce0 */
int d2_ChooseTutorial(void)
{
	char* menu;
	char* item;
	int ids[5];
	int i;
	int k;
	int n;
	int index;
	int result;
	int result2;
	int flag;

	i = 0;
	flag = 0;
	menu = (char*) d2_LoadForm(0, 0, "tutorial\\CHOOSE_tutorial");
	d2_CenterDialogWindows((int) menu);
	d2_SetForm((int) menu, 1);
	io_AppendText("$Z%s", 0x3f1a);
	d2_SetForm((int) menu, 2);
	for (; i < 5; i++) {
		item = (char*) io_AppendText("%ia[%s]$N", 0x3f1b + i);
		item = (char*) d2_GetWindowListItem((int) menu, 2, (int) item);
		ids[i] = (int) item;
		index = (int) item;
		(*&((D2_CONTROL_TL*) ((char*) d2_GuiElementTable))[index].value_058) = 1;
		(*&((D2_CONTROL_TL*) ((char*) d2_GuiElementTable))[index].value_038) = d2_CompletedTutorialFlags[i];
		(*&((D2_CONTROL_TL*) ((char*) d2_GuiElementTable))[index].flags_1d0) &= -3;
	}
	item = (char*) io_AppendText("%ia[%s]$N", 0x3f20);
	result = d2_GetWindowListItem((int) menu, 2, (int) item);
	item = (char*) io_AppendText("%ia[%s]$N", 0x3f21);
	result2 = d2_GetWindowListItem((int) menu, 2, (int) item);
	d2_SetForm((int) menu, 2);

	if (main_RunFrameLoop((int) d2_ChooseTutorial, 0x86) != 0) {
		do {
			n = k = 0;
			for (; k < 5; k++) {
				index = ids[k];
#if defined(REBREW_GOLD)
				index *= 0x2ec;
#else
				index = index * 0x40 - index;
				index = index * 0xc;
#endif
				if (*&((D2_CONTROL_TL*) (((char*) d2_GuiElementTable) + index))->value_038 != 0) {
					d2_SetElementEnabled(result, 1);
					break;
				}
				n++;
			}
			if (n == 5) {
				d2_SetElementEnabled(result, 0);
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || io_LastKeyCode == 1 ||
				d2_MouseInputTables.d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == result2) {
					d2_DialogCloseRequested = 1;
				}
				else if (d2_CurrentElementId == result) {
					d2_DialogCloseRequested = 1;
					n = 0;
					for (k = 0; k < 5; k++) {
						index = ids[k];
#if defined(REBREW_GOLD)
						index *= 0x2ec;
#else
						index = index * 0x40 - index;
						index = index * 0xc;
#endif
						if (*&((D2_CONTROL_TL*) (((char*) d2_GuiElementTable) + index))->value_038 != 0) {
							n++;
							d2_CompletedTutorialFlags[k] = 1;
						}
						else {
							d2_CompletedTutorialFlags[k] = 0;
						}
					}
					if (n != 0) {
						flag = 1;
					}
				}
			}
		} while (main_RunFrameLoop((int) d2_ChooseTutorial, 0x86) != 0);
	}
	d2_DestroyForm((int) menu);
	return flag;
}

extern char* d2_TutorialExecStateNames[13];
extern char* d2_TutorialAnimStateNames[5];

void d2_RenderTutorialDebugInfo(void)
{
	if (d2_TutorialActive == 0) {
		io_AppendText("Tutorial Framework is not running");
		return;
	}
	io_AppendText("Cur exec state     : %s$A", d2_TutorialExecStateNames[d2_TutorialState[0]]);
	io_AppendText("Cur exec goal state: %s$A", d2_TutorialExecStateNames[d2_TutorialState[1]]);
	io_AppendText("Cur anim           : %i$A", d2_TutorialState[21]);
	io_AppendText("Cur anim state     : %s$A", d2_TutorialAnimStateNames[d2_TutorialState[22]]);
	io_AppendText("Cur anim start time: %i$A", d2_TutorialState[23]);
	io_AppendText("Cur anim obj       : %i$A", d2_TutorialState[24]);
}
