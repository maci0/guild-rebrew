#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>

/*
 * Tutorial chapter 3 task graph construction.
 *
 * Allocates task nodes, clears them and fills each node header with the
 * chapter id, the name pointer, the handler entry and the layout numbers.
 * Nine float blocks are selected by the current chapter value; a failed
 * allocation frees the root and returns 0.
 */

typedef struct TaskNode {
	int f[0x74 / 4];
} TaskNode;

#include "Develop/Units/m_alloc/m_alloc.h"
extern int d2_CheckTutCh3Action155Gate(int* m);
void d2_FreeTutorialNodes(int*);

#pragma optimize("y", off)

#if defined(REBREW_GOLD)
#define TUTORIAL_ALLOC_CHAPTER_2INTRO 0x62998c
#define TUTORIAL_ALLOC_CHAPTER_3STEP_1 0x629e2c
#define TUTORIAL_KEY_CHAPTER_3_INTRO 0x629e1c
#define TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_1 0x629e00
#define TUTORIAL_KEY_CHAPTER_3_A_MAIN 0x629dec
#define TUTORIAL_KEY_CHAPTER_3_A_REMIND 0x629dd8
#define TUTORIAL_KEY_CHAPTER_3_A_DONE 0x629dc4
#define TUTORIAL_ALLOC_CHAPTER_3STEP_2 0x629db0
#define TUTORIAL_KEY_CHAPTER_3_A_STEP_RIGHT 0x629d98
#define TUTORIAL_KEY_CHAPTER_3_A_STEP_LEFT 0x629d80
#define TUTORIAL_KEY_CHAPTER_3_A_STEP_TOP 0x629d68
#define TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_2 0x629d4c
#define TUTORIAL_KEY_CHAPTER_3_B_MAIN 0x629d38
#define TUTORIAL_KEY_CHAPTER_3_B_REMIND 0x629d24
#define TUTORIAL_KEY_CHAPTER_3_B_STEP_AUX 0x629d0c
#define TUTORIAL_KEY_CHAPTER_3_B_DONE 0x629cf8
#define TUTORIAL_ALLOC_ANIM_CHAPTER_3STEP_2 0x629ce0
#define TUTORIAL_KEY_CHAPTER_3_B_STEP_RIGHT 0x629cc8
#define TUTORIAL_KEY_CHAPTER_3_B_STEP_LEFT 0x629cb0
#define TUTORIAL_ALLOC_CHAPTER_3STEP_4 0x629c9c
#define TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_4 0x629c80
#define TUTORIAL_KEY_CHAPTER_3_D_MAIN 0x629c6c
#define TUTORIAL_KEY_CHAPTER_3_D_REMIND 0x629c58
#define TUTORIAL_KEY_CHAPTER_3_D_AUX 0x629c48
#define TUTORIAL_KEY_CHAPTER_3_D_DONE 0x629c34
#define TUTORIAL_ALLOC_CHAPTER_3STEP_6 0x629c20
#define TUTORIAL_KEY_CHAPTER_3_D_STEP_RIGHT 0x629c08
#define TUTORIAL_KEY_CHAPTER_3_D_STEP_LEFT 0x629bf0
#define TUTORIAL_KEY_CHAPTER_3_D_STEP_NEXT_LEFT 0x629bd4
#define TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_6 0x629bb8
#define TUTORIAL_KEY_CHAPTER_3_E_MAIN 0x629ba4
#define TUTORIAL_KEY_CHAPTER_3_E_REMIND 0x629b90
#define TUTORIAL_KEY_CHAPTER_3_E_STEP_AUX 0x629b78
#define TUTORIAL_KEY_CHAPTER_3_E_DONE 0x629b64
#define TUTORIAL_ALLOC_ANIM_CHAPTER_3STEP_6 0x629b4c
#define TUTORIAL_KEY_CHAPTER_3_E_STEP_RIGHT 0x629b34
#define TUTORIAL_KEY_CHAPTER_3_E_STEP_LEFT 0x629b1c
#define TUTORIAL_KEY_CHAPTER_3_E_STEP_TOP 0x629b04
#define TUTORIAL_ALLOC_CHAPTER_3STEP_7 0x629af0
#define TUTORIAL_ALLOC_CHAPTER_3STEP_8 0x629adc
#define TUTORIAL_KEY_CHAPTER_3_F_MAIN 0x629ac8
#define TUTORIAL_ALLOC_ANIM_CHAPTER_3STEP_8 0x629ab0
#define TUTORIAL_KEY_CHAPTER_3_G_MAIN 0x629a9c
#define TUTORIAL_KEY_CHAPTER_3_G_REMIND 0x629a88
#define TUTORIAL_KEY_CHAPTER_3_G_STEP_AUX 0x629a70
#define TUTORIAL_KEY_CHAPTER_3_G_DONE 0x629a5c
#define TUTORIAL_ALLOC_CHAPTER_3STEP_9 0x629a48
#define TUTORIAL_ALLOC_CHAPTER_3STEP_10 0x629a30
#define TUTORIAL_KEY_CHAPTER_3_H_MAIN 0x629a1c
#define TUTORIAL_KEY_CHAPTER_3_I_MAIN 0x629a08
#define TUTORIAL_KEY_CHAPTER_3_I_STEP_AUX 0x6299f0
#define TUTORIAL_KEY_CHAPTER_3_I_DONE 0x6299dc
#define TUTORIAL_ALLOC_CHAPTER_3OUTRO 0x6299c8
#define TUTORIAL_CHAPTER_3_SAMPLE_BANK 0x6299b0
#define TUTORIAL_KEY_CHAPTER_3_OUTRO 0x6299a0
#elif defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x567b90: addresses read from its body (D18) */
#define TUTORIAL_ALLOC_CHAPTER_2INTRO "FTInitChapter2Intro"
#define TUTORIAL_ALLOC_CHAPTER_3STEP_1 "FTInitChapter3Step1"
#define TUTORIAL_KEY_CHAPTER_3_INTRO "CHAPTER_3_INTRO"
#define TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_1 "FTInitScriptChapter3Step1"
#define TUTORIAL_KEY_CHAPTER_3_A_MAIN "CHAPTER_3_A_MAIN"
#define TUTORIAL_KEY_CHAPTER_3_A_REMIND "CHAPTER_3_A_REMIND"
#define TUTORIAL_KEY_CHAPTER_3_A_DONE "CHAPTER_3_A_DONE"
#define TUTORIAL_ALLOC_CHAPTER_3STEP_2 "FTInitChapter3Step2"
#define TUTORIAL_KEY_CHAPTER_3_A_STEP_RIGHT "CHAPTER_3_A_STEP_RIGHT"
#define TUTORIAL_KEY_CHAPTER_3_A_STEP_LEFT "CHAPTER_3_A_STEP_LEFT"
#define TUTORIAL_KEY_CHAPTER_3_A_STEP_TOP "CHAPTER_3_A_STEP_TOP"
#define TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_2 "FTInitScriptChapter3Step2"
#define TUTORIAL_KEY_CHAPTER_3_B_MAIN "CHAPTER_3_B_MAIN"
#define TUTORIAL_KEY_CHAPTER_3_B_REMIND "CHAPTER_3_B_REMIND"
#define TUTORIAL_KEY_CHAPTER_3_B_STEP_AUX "Chapter_3_B_Step_Aux"
#define TUTORIAL_KEY_CHAPTER_3_B_DONE "CHAPTER_3_B_DONE"
#define TUTORIAL_ALLOC_ANIM_CHAPTER_3STEP_2 "FTInitAnimChapter3Step2"
#define TUTORIAL_KEY_CHAPTER_3_B_STEP_RIGHT "CHAPTER_3_B_STEP_RIGHT"
#define TUTORIAL_KEY_CHAPTER_3_B_STEP_LEFT "CHAPTER_3_B_STEP_LEFT"
#define TUTORIAL_ALLOC_CHAPTER_3STEP_4 "FTInitChapter3Step4"
#define TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_4 "FTInitScriptChapter3Step4"
#define TUTORIAL_KEY_CHAPTER_3_D_MAIN "CHAPTER_3_D_MAIN"
#define TUTORIAL_KEY_CHAPTER_3_D_REMIND "CHAPTER_3_D_REMIND"
#define TUTORIAL_KEY_CHAPTER_3_D_AUX "Chapter_3_D_Aux"
#define TUTORIAL_KEY_CHAPTER_3_D_DONE "CHAPTER_3_D_DONE"
#define TUTORIAL_ALLOC_CHAPTER_3STEP_6 "FTInitChapter3Step6"
#define TUTORIAL_KEY_CHAPTER_3_D_STEP_RIGHT "CHAPTER_3_D_STEP_RIGHT"
#define TUTORIAL_KEY_CHAPTER_3_D_STEP_LEFT "CHAPTER_3_D_STEP_LEFT"
#define TUTORIAL_KEY_CHAPTER_3_D_STEP_NEXT_LEFT "CHAPTER_3_D_STEP_NEXT_LEFT"
#define TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_6 "FTInitScriptChapter3Step6"
#define TUTORIAL_KEY_CHAPTER_3_E_MAIN "CHAPTER_3_E_MAIN"
#define TUTORIAL_KEY_CHAPTER_3_E_REMIND "CHAPTER_3_E_REMIND"
#define TUTORIAL_KEY_CHAPTER_3_E_STEP_AUX "Chapter_3_E_Step_Aux"
#define TUTORIAL_KEY_CHAPTER_3_E_DONE "CHAPTER_3_E_DONE"
#define TUTORIAL_ALLOC_ANIM_CHAPTER_3STEP_6 "FTInitAnimChapter3Step6"
#define TUTORIAL_KEY_CHAPTER_3_E_STEP_RIGHT "CHAPTER_3_E_STEP_RIGHT"
#define TUTORIAL_KEY_CHAPTER_3_E_STEP_LEFT "CHAPTER_3_E_STEP_LEFT"
#define TUTORIAL_KEY_CHAPTER_3_E_STEP_TOP "CHAPTER_3_E_STEP_TOP"
#define TUTORIAL_ALLOC_CHAPTER_3STEP_7 "FTInitChapter3Step7"
#define TUTORIAL_ALLOC_CHAPTER_3STEP_8 "FTInitChapter3Step8"
#define TUTORIAL_KEY_CHAPTER_3_F_MAIN "CHAPTER_3_F_MAIN"
#define TUTORIAL_ALLOC_ANIM_CHAPTER_3STEP_8 "FTInitAnimChapter3Step8"
#define TUTORIAL_KEY_CHAPTER_3_G_MAIN "CHAPTER_3_G_MAIN"
#define TUTORIAL_KEY_CHAPTER_3_G_REMIND "CHAPTER_3_G_REMIND"
#define TUTORIAL_KEY_CHAPTER_3_G_STEP_AUX "Chapter_3_G_Step_Aux"
#define TUTORIAL_KEY_CHAPTER_3_G_DONE "CHAPTER_3_G_DONE"
#define TUTORIAL_ALLOC_CHAPTER_3STEP_9 "FTInitChapter3Step9"
#define TUTORIAL_ALLOC_CHAPTER_3STEP_10 "FTInitChapter3Step10"
#define TUTORIAL_KEY_CHAPTER_3_H_MAIN "CHAPTER_3_H_MAIN"
#define TUTORIAL_KEY_CHAPTER_3_I_MAIN "CHAPTER_3_I_MAIN"
#define TUTORIAL_KEY_CHAPTER_3_I_STEP_AUX "Chapter_3_I_Step_Aux"
#define TUTORIAL_KEY_CHAPTER_3_I_DONE "CHAPTER_3_I_DONE"
#define TUTORIAL_ALLOC_CHAPTER_3OUTRO "FTInitChapter3Outro"
#define TUTORIAL_CHAPTER_3_SAMPLE_BANK "TUTORIAL_CHAPTER_3.sbf"
#define TUTORIAL_KEY_CHAPTER_3_OUTRO "CHAPTER_3_OUTRO"
#else
#define TUTORIAL_ALLOC_CHAPTER_2INTRO 0x6a89dc
#define TUTORIAL_ALLOC_CHAPTER_3STEP_1 0x6a8e7c
#define TUTORIAL_KEY_CHAPTER_3_INTRO ((int) "CHAPTER_3_INTRO")
#define TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_1 ((int) "FTInitScriptChapter3Step1")
#define TUTORIAL_KEY_CHAPTER_3_A_MAIN ((int) "CHAPTER_3_A_MAIN")
#define TUTORIAL_KEY_CHAPTER_3_A_REMIND ((int) "CHAPTER_3_A_REMIND")
#define TUTORIAL_KEY_CHAPTER_3_A_DONE 0x6a8e14
#define TUTORIAL_ALLOC_CHAPTER_3STEP_2 ((int) "FTInitChapter3Step2")
#define TUTORIAL_KEY_CHAPTER_3_A_STEP_RIGHT ((int) "CHAPTER_3_A_STEP_RIGHT")
#define TUTORIAL_KEY_CHAPTER_3_A_STEP_LEFT ((int) "CHAPTER_3_A_STEP_LEFT")
#define TUTORIAL_KEY_CHAPTER_3_A_STEP_TOP ((int) "CHAPTER_3_A_STEP_TOP")
#define TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_2 ((int) "FTInitScriptChapter3Step2")
#define TUTORIAL_KEY_CHAPTER_3_B_MAIN ((int) "CHAPTER_3_B_MAIN")
#define TUTORIAL_KEY_CHAPTER_3_B_REMIND ((int) "CHAPTER_3_B_REMIND")
#define TUTORIAL_KEY_CHAPTER_3_B_STEP_AUX ((int) "Chapter_3_B_Step_Aux")
#define TUTORIAL_KEY_CHAPTER_3_B_DONE ((int) "CHAPTER_3_B_DONE")
#define TUTORIAL_ALLOC_ANIM_CHAPTER_3STEP_2 ((int) "FTInitAnimChapter3Step2")
#define TUTORIAL_KEY_CHAPTER_3_B_STEP_RIGHT ((int) "CHAPTER_3_B_STEP_RIGHT")
#define TUTORIAL_KEY_CHAPTER_3_B_STEP_LEFT ((int) "CHAPTER_3_B_STEP_LEFT")
#define TUTORIAL_ALLOC_CHAPTER_3STEP_4 ((int) "FTInitChapter3Step4")
#define TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_4 ((int) "FTInitScriptChapter3Step4")
#define TUTORIAL_KEY_CHAPTER_3_D_MAIN 0x6a8cbc
#define TUTORIAL_KEY_CHAPTER_3_D_REMIND 0x6a8ca8
#define TUTORIAL_KEY_CHAPTER_3_D_AUX 0x6a8c98
#define TUTORIAL_KEY_CHAPTER_3_D_DONE 0x6a8c84
#define TUTORIAL_ALLOC_CHAPTER_3STEP_6 ((int) "FTInitChapter3Step6")
#define TUTORIAL_KEY_CHAPTER_3_D_STEP_RIGHT 0x6a8c58
#define TUTORIAL_KEY_CHAPTER_3_D_STEP_LEFT 0x6a8c40
#define TUTORIAL_KEY_CHAPTER_3_D_STEP_NEXT_LEFT 0x6a8c24
#define TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_6 ((int) "FTInitScriptChapter3Step6")
#define TUTORIAL_KEY_CHAPTER_3_E_MAIN 0x6a8bf4
#define TUTORIAL_KEY_CHAPTER_3_E_REMIND 0x6a8be0
#define TUTORIAL_KEY_CHAPTER_3_E_STEP_AUX 0x6a8bc8
#define TUTORIAL_KEY_CHAPTER_3_E_DONE 0x6a8bb4
#define TUTORIAL_ALLOC_ANIM_CHAPTER_3STEP_6 ((int) "FTInitAnimChapter3Step6")
#define TUTORIAL_KEY_CHAPTER_3_E_STEP_RIGHT 0x6a8b84
#define TUTORIAL_KEY_CHAPTER_3_E_STEP_LEFT 0x6a8b6c
#define TUTORIAL_KEY_CHAPTER_3_E_STEP_TOP 0x6a8b54
#define TUTORIAL_ALLOC_CHAPTER_3STEP_7 ((int) "FTInitChapter3Step7")
#define TUTORIAL_ALLOC_CHAPTER_3STEP_8 ((int) "FTInitChapter3Step8")
#define TUTORIAL_KEY_CHAPTER_3_F_MAIN 0x6a8b18
#define TUTORIAL_ALLOC_ANIM_CHAPTER_3STEP_8 ((int) "FTInitAnimChapter3Step8")
#define TUTORIAL_KEY_CHAPTER_3_G_MAIN 0x6a8aec
#define TUTORIAL_KEY_CHAPTER_3_G_REMIND 0x6a8ad8
#define TUTORIAL_KEY_CHAPTER_3_G_STEP_AUX 0x6a8ac0
#define TUTORIAL_KEY_CHAPTER_3_G_DONE 0x6a8aac
#define TUTORIAL_ALLOC_CHAPTER_3STEP_9 0x6a8a98
#define TUTORIAL_ALLOC_CHAPTER_3STEP_10 0x6a8a80
#define TUTORIAL_KEY_CHAPTER_3_H_MAIN 0x6a8a6c
#define TUTORIAL_KEY_CHAPTER_3_I_MAIN 0x6a8a58
#define TUTORIAL_KEY_CHAPTER_3_I_STEP_AUX 0x6a8a40
#define TUTORIAL_KEY_CHAPTER_3_I_DONE 0x6a8a2c
#define TUTORIAL_ALLOC_CHAPTER_3OUTRO ((int) "FTInitChapter3Outro")
#define TUTORIAL_CHAPTER_3_SAMPLE_BANK 0x6a8a00
#define TUTORIAL_KEY_CHAPTER_3_OUTRO 0x6a89f0
#endif
#if defined(REBREW_GOLD)
#define TUTORIAL_CALLBACK_FOCUS_BUILDING_0X12_VA 0x577790
#define TUTORIAL_CALLBACK_CHECK_MSG_1A_NOT_CAT_12_NODE_74_VA ((int) d2_CheckTutMsg1aNotCat12Node74)
#define TUTORIAL_CALLBACK_RETURN_PLAYER_TO_BUILDING_VA 0x5773d0
#define TUTORIAL_CALLBACK_CHECK_ACTION_155_GATE_VA ((int) d2_CheckTutCh3Action155Gate)
#define TUTORIAL_CALLBACK_ADVANCE_BOOK_CUE_VA 0x577750
#define TUTORIAL_CALLBACK_CHECK_CAT_0A_BUILD_GATE_VA 0x577470
#define TUTORIAL_CALLBACK_GET_TUTORIAL_SUBSTEP_INDEX_VA 0x5775e0
#define TUTORIAL_CALLBACK_CHECK_CAT_12_BUY_GATE_VA 0x5775f0
#define TUTORIAL_CALLBACK_GET_CHAPTER_3_SUBSTEP_VA 0x5776b0
#define TUTORIAL_CALLBACK_IS_TUTORIAL_STEP_ALLOWED_VA 0x576750
#define TUTORIAL_CALLBACK_CHECK_MSG_26_NODE_1D0_GATE_VA 0x577710
#elif defined(REBREW_GOLDDETL)
#define TUTORIAL_CALLBACK_FOCUS_BUILDING_0X12_VA 0x565b00
#define TUTORIAL_CALLBACK_CHECK_MSG_1A_NOT_CAT_12_NODE_74_VA 0x564ae0
#define TUTORIAL_CALLBACK_RETURN_PLAYER_TO_BUILDING_VA 0x565740
#define TUTORIAL_CALLBACK_CHECK_ACTION_155_GATE_VA 0x565710
#define TUTORIAL_CALLBACK_ADVANCE_BOOK_CUE_VA 0x565ac0
#define TUTORIAL_CALLBACK_CHECK_CAT_0A_BUILD_GATE_VA 0x5657e0
#define TUTORIAL_CALLBACK_GET_TUTORIAL_SUBSTEP_INDEX_VA 0x565950
#define TUTORIAL_CALLBACK_CHECK_CAT_12_BUY_GATE_VA 0x565960
#define TUTORIAL_CALLBACK_GET_CHAPTER_3_SUBSTEP_VA 0x565a20
#define TUTORIAL_CALLBACK_IS_TUTORIAL_STEP_ALLOWED_VA 0x564ac0
#define TUTORIAL_CALLBACK_CHECK_MSG_26_NODE_1D0_GATE_VA 0x565a80
#else
#define TUTORIAL_CALLBACK_FOCUS_BUILDING_0X12_VA 0x57fd60
#define TUTORIAL_CALLBACK_CHECK_MSG_1A_NOT_CAT_12_NODE_74_VA 0x57ed10
#define TUTORIAL_CALLBACK_RETURN_PLAYER_TO_BUILDING_VA 0x57f9a0
#define TUTORIAL_CALLBACK_CHECK_ACTION_155_GATE_VA 0x57f970
#define TUTORIAL_CALLBACK_ADVANCE_BOOK_CUE_VA 0x57fd20
#define TUTORIAL_CALLBACK_CHECK_CAT_0A_BUILD_GATE_VA 0x57fa40
#define TUTORIAL_CALLBACK_GET_TUTORIAL_SUBSTEP_INDEX_VA 0x57fbb0
#define TUTORIAL_CALLBACK_CHECK_CAT_12_BUY_GATE_VA 0x57fbc0
#define TUTORIAL_CALLBACK_GET_CHAPTER_3_SUBSTEP_VA 0x57fc80
#define TUTORIAL_CALLBACK_IS_TUTORIAL_STEP_ALLOWED_VA 0x57ecf0
#define TUTORIAL_CALLBACK_CHECK_MSG_26_NODE_1D0_GATE_VA 0x57fce0
#endif

/* ADDRESS: GOLD 0x00579830 */
/* ADDRESS: GOLDTL 0x00581e20 */
/* ADDRESS: GOLDDETL 0x00567b90 */
/* ADDRESS: GOLDDE 0x00579570 */
TaskNode* d2_CreateTutorialChapter3(void)
{
	int* first;
	int* p;

	first = 0;
	p = m_alloc(0x74, (const char*) TUTORIAL_ALLOC_CHAPTER_2INTRO);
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

	p[0x0] = 0x3;
	p[0x1] = 0x6e747233;
	p[0x2] = 0x0;
	p[0x3] = 0x3f72;
	p[0x4] = TUTORIAL_KEY_CHAPTER_3_INTRO;
	p[0x5] = 0x0;
	p[0x6] = 0x0;
	p[0x7] = 0x0;
	p[0x8] = 0x0;
	p[0xb] = 0xffffffff;
	p[0xc] = 0x8e;
	p[0xd] = TUTORIAL_CALLBACK_FOCUS_BUILDING_0X12_VA;
	p[0xe] = 0x0;
	p[0x10] = 0x0;
	p[0x11] = 0x0;
	p[0x12] = 0xb;
	p[0x1a] = 0x5837;
	p[0x1b] = 0x1e00;
	p[0x1c] = 0x0;
	first = p;

	p[0x1c] = (int) m_alloc(0x74, (const char*) TUTORIAL_ALLOC_CHAPTER_3STEP_1);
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

	p[0x0] = 0x3;
	p[0x1] = 0x63337331;
	p[0x2] = 0x2;
	p[0x3] = 0x3f74;
	p[0x4] = TUTORIAL_KEY_CHAPTER_3_A_MAIN;
	p[0x5] = 0x3f7a;
	p[0x6] = TUTORIAL_KEY_CHAPTER_3_A_REMIND;
	p[0x9] = 0x3f79;
	p[0xa] = TUTORIAL_KEY_CHAPTER_3_A_DONE;
	p[0x7] = 0x0;
	p[0x8] = 0x0;
	p[0xb] = 0x429;
	p[0xc] = 0xd5;
	p[0xf] = TUTORIAL_CALLBACK_CHECK_MSG_1A_NOT_CAT_12_NODE_74_VA;
	p[0xd] = 0x0;
	p[0xe] = 0x0;
	p[0x10] = 0x1d;
	p[0x11] = 0x58c;
	p[0x12] = 0xb;
	p[0x1a] = 0x5837;
	p[0x1b] = 0x1e10;
	p[0x13] = 0x0;
	p[0x14] = 0x3;
	p[0x15] = 0x0;
	p[0x16] = (int) m_alloc(0x30, (const char*) TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_1);
	if (p[0x16] == 0) {
		goto fail;
	}

	((int*) p[0x16])[0x0] = 0x2c6;
	((int*) p[0x16])[0x1] = 0x1;
	((int*) p[0x16])[0x2] = 0x3f76;
	((int*) p[0x16])[0x3] = TUTORIAL_KEY_CHAPTER_3_A_STEP_RIGHT;
	((int*) p[0x16])[0x4] = 0x2c6;
	((int*) p[0x16])[0x5] = 0x0;
	((int*) p[0x16])[0x6] = 0x3f77;
	((int*) p[0x16])[0x7] = TUTORIAL_KEY_CHAPTER_3_A_STEP_LEFT;
	((int*) p[0x16])[0x8] = 0x2c6;
	((int*) p[0x16])[0x9] = 0x2;
	((int*) p[0x16])[0xa] = 0x3f78;
	((int*) p[0x16])[0xb] = TUTORIAL_KEY_CHAPTER_3_A_STEP_TOP;
	p[0x1c] = 0x0;
	p[0x1c] = (int) m_alloc(0x74, (const char*) TUTORIAL_ALLOC_CHAPTER_3STEP_2);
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

	p[0x0] = 0x3;
	p[0x1] = 0x63337332;
	p[0x2] = 0x2;
	p[0x3] = 0x3f7b;
	p[0x4] = TUTORIAL_KEY_CHAPTER_3_B_MAIN;
	p[0x5] = 0x3f80;
	p[0x6] = TUTORIAL_KEY_CHAPTER_3_B_REMIND;
	p[0x7] = 0x3f7f;
	p[0x8] = TUTORIAL_KEY_CHAPTER_3_B_STEP_AUX;
	p[0x9] = 0x3f81;
	p[0xa] = TUTORIAL_KEY_CHAPTER_3_B_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0xd5;
	p[0xd] = TUTORIAL_CALLBACK_RETURN_PLAYER_TO_BUILDING_VA;
	p[0xe] = 0x0;
	p[0xf] = TUTORIAL_CALLBACK_CHECK_ACTION_155_GATE_VA;
	p[0x10] = 0x1f;
	p[0x11] = 0x58c;
	p[0x12] = 0x9;
	p[0x1a] = 0x5837;
	p[0x1b] = 0x1e30;
	p[0x13] = 0x20;
	p[0x14] = 0x2;
	p[0x15] = 0x0;
	p[0x16] = (int) m_alloc(0x20, (const char*) TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_2);
	if (p[0x16] == 0) {
		goto fail;
	}

	((int*) p[0x16])[0x0] = 0x2c6;
	((int*) p[0x16])[0x1] = 0x1;
	((int*) p[0x16])[0x2] = 0x3f7d;
	((int*) p[0x16])[0x3] = TUTORIAL_KEY_CHAPTER_3_B_STEP_RIGHT;
	((int*) p[0x16])[0x4] = 0x2c6;
	((int*) p[0x16])[0x5] = 0x0;
	((int*) p[0x16])[0x6] = 0x3f7e;
	((int*) p[0x16])[0x7] = TUTORIAL_KEY_CHAPTER_3_B_STEP_LEFT;
	p[0x17] = 0x1;
	p[0x19] = (int) m_alloc(0x2c, (const char*) TUTORIAL_ALLOC_ANIM_CHAPTER_3STEP_2);
	if (p[0x19] == 0) {
		goto fail;
	}

	if (d2_ViewportWidth == 0x320) {
		((int*) p[0x19])[0x0] = 0x442dc000;
		((int*) p[0x19])[0x1] = 0x43960000;
		((int*) p[0x19])[0x2] = 0x441c8000;
		((int*) p[0x19])[0x3] = 0x43c80000;
		((int*) p[0x19])[0x4] = 0x43b70000;
		((int*) p[0x19])[0x5] = 0x43be0000;
		((int*) p[0x19])[0x6] = 0x43bc0000;
		((int*) p[0x19])[0x7] = 0x43908000;
	}
	else if (d2_ViewportWidth == 0x400) {
		((int*) p[0x19])[0x0] = 0x44660000;
		((int*) p[0x19])[0x1] = 0x43960000;
		((int*) p[0x19])[0x2] = 0x44538000;
		((int*) p[0x19])[0x3] = 0x43dc0000;
		((int*) p[0x19])[0x4] = 0x44010000;
		((int*) p[0x19])[0x5] = 0x43e10000;
		((int*) p[0x19])[0x6] = 0x43f00000;
		((int*) p[0x19])[0x7] = 0x43bb8000;
	}
	else {
		((int*) p[0x19])[0x0] = 0x44804000;
		((int*) p[0x19])[0x1] = 0x43a00000;
		((int*) p[0x19])[0x2] = 0x44768000;
		((int*) p[0x19])[0x3] = 0x43dc0000;
		((int*) p[0x19])[0x4] = 0x44240000;
		((int*) p[0x19])[0x5] = 0x44160000;
		((int*) p[0x19])[0x6] = 0x44038000;
		((int*) p[0x19])[0x7] = 0x43dc0000;
	}

	((int*) p[0x19])[0x9] = 0x430e0000;
	((int*) p[0x19])[0x8] = 0x420c0000;
	((int*) p[0x19])[0xa] = 0x428e0000;
	p[0x1c] = 0x0;
	p[0x1c] = (int) m_alloc(0x74, (const char*) TUTORIAL_ALLOC_CHAPTER_3STEP_4);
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

	p[0x0] = 0x3;
	p[0x1] = 0x63337334;
	p[0x2] = 0x2;
	p[0x3] = 0x3f82;
	p[0x4] = TUTORIAL_KEY_CHAPTER_3_D_MAIN;
	p[0x5] = 0x3f88;
	p[0x6] = TUTORIAL_KEY_CHAPTER_3_D_REMIND;
	p[0x7] = 0x3f87;
	p[0x8] = TUTORIAL_KEY_CHAPTER_3_D_AUX;
	p[0x9] = 0x3f89;
	p[0xa] = TUTORIAL_KEY_CHAPTER_3_D_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0x8e;
	p[0xf] = TUTORIAL_CALLBACK_CHECK_MSG_1A_NOT_CAT_12_NODE_74_VA;
	p[0xd] = 0x0;
	p[0xe] = 0x0;
	p[0x10] = 0x21;
	p[0x11] = 0x58c;
	p[0x12] = 0xa;
	p[0x1a] = 0x5837;
	p[0x1b] = 0x1e70;
	p[0x13] = 0x22;
	p[0x14] = 0x3;
	p[0x15] = TUTORIAL_CALLBACK_ADVANCE_BOOK_CUE_VA;
	p[0x16] = (int) m_alloc(0x30, (const char*) TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_4);
	if (p[0x16] == 0) {
		goto fail;
	}

	((int*) p[0x16])[0x0] = 0x2c6;
	((int*) p[0x16])[0x1] = 0x1;
	((int*) p[0x16])[0x2] = 0x3f84;
	((int*) p[0x16])[0x3] = TUTORIAL_KEY_CHAPTER_3_D_STEP_RIGHT;
	((int*) p[0x16])[0x4] = 0x2c6;
	((int*) p[0x16])[0x5] = 0x0;
	((int*) p[0x16])[0x6] = 0x3f85;
	((int*) p[0x16])[0x7] = TUTORIAL_KEY_CHAPTER_3_D_STEP_LEFT;
	((int*) p[0x16])[0x8] = 0x2c6;
	((int*) p[0x16])[0x9] = 0x0;
	((int*) p[0x16])[0xa] = 0x3f86;
	((int*) p[0x16])[0xb] = TUTORIAL_KEY_CHAPTER_3_D_STEP_NEXT_LEFT;
	p[0x1c] = 0x0;
	p[0x1c] = (int) m_alloc(0x74, (const char*) TUTORIAL_ALLOC_CHAPTER_3STEP_6);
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

	p[0x0] = 0x3;
	p[0x1] = 0x63337336;
	p[0x2] = 0x2;
	p[0x3] = 0x3f8a;
	p[0x4] = TUTORIAL_KEY_CHAPTER_3_E_MAIN;
	p[0x5] = 0x3f90;
	p[0x6] = TUTORIAL_KEY_CHAPTER_3_E_REMIND;
	p[0x7] = 0x3f8f;
	p[0x8] = TUTORIAL_KEY_CHAPTER_3_E_STEP_AUX;
	p[0x9] = 0x3f91;
	p[0xa] = TUTORIAL_KEY_CHAPTER_3_E_DONE;
	p[0xb] = 0x58c;
	p[0xc] = 0xd5;
	p[0xd] = 0x0;
	p[0xe] = 0x0;
	p[0xf] = TUTORIAL_CALLBACK_CHECK_CAT_0A_BUILD_GATE_VA;
	p[0x10] = 0x23;
	p[0x11] = 0x58c;
	p[0x12] = 0x9;
	p[0x1a] = 0x5837;
	p[0x1b] = 0x1f70;
	p[0x13] = 0x24;
	p[0x14] = 0x3;
	p[0x15] = 0x0;
	p[0x16] = (int) m_alloc(0x30, (const char*) TUTORIAL_ALLOC_SCRIPT_CHAPTER_3STEP_6);
	if (p[0x16] == 0) {
		goto fail;
	}

	((int*) p[0x16])[0x0] = 0x2c6;
	((int*) p[0x16])[0x1] = 0x1;
	((int*) p[0x16])[0x2] = 0x3f8c;
	((int*) p[0x16])[0x3] = TUTORIAL_KEY_CHAPTER_3_E_STEP_RIGHT;
	((int*) p[0x16])[0x4] = 0x2c6;
	((int*) p[0x16])[0x5] = 0x0;
	((int*) p[0x16])[0x6] = 0x3f8d;
	((int*) p[0x16])[0x7] = TUTORIAL_KEY_CHAPTER_3_E_STEP_LEFT;
	((int*) p[0x16])[0x8] = 0x2c6;
	((int*) p[0x16])[0x9] = 0x0;
	((int*) p[0x16])[0xa] = 0x3f8e;
	((int*) p[0x16])[0xb] = TUTORIAL_KEY_CHAPTER_3_E_STEP_TOP;
	p[0x17] = 0x2;
	p[0x18] = TUTORIAL_CALLBACK_GET_TUTORIAL_SUBSTEP_INDEX_VA;
	p[0x19] = (int) m_alloc(0x58, (const char*) TUTORIAL_ALLOC_ANIM_CHAPTER_3STEP_6);
	if (p[0x19] == 0) {
		goto fail;
	}

	if (d2_ViewportWidth == 0x320) {
		((int*) p[0x19])[0x0] = 0x43080000;
		((int*) p[0x19])[0x1] = 0x43d70000;
		((int*) p[0x19])[0x2] = 0x43a80000;
		((int*) p[0x19])[0x3] = 0x43e10000;
		((int*) p[0x19])[0x4] = 0x43e90000;
		((int*) p[0x19])[0x5] = 0x43870000;
		((int*) p[0x19])[0x6] = 0x43e88000;
		((int*) p[0x19])[0x7] = 0x43430000;
	}
	else if (d2_ViewportWidth == 0x400) {
		((int*) p[0x19])[0x0] = 0x437a0000;
		((int*) p[0x19])[0x1] = 0x4400c000;
		((int*) p[0x19])[0x2] = 0x43e90000;
		((int*) p[0x19])[0x3] = 0x44070000;
		((int*) p[0x19])[0x4] = 0x440d8000;
		((int*) p[0x19])[0x5] = 0x43be0000;
		((int*) p[0x19])[0x6] = 0x440fc000;
		((int*) p[0x19])[0x7] = 0x43898000;
	}
	else {
		((int*) p[0x19])[0x0] = 0x43990000;
		((int*) p[0x19])[0x1] = 0x44110000;
		((int*) p[0x19])[0x2] = 0x43e40000;
		((int*) p[0x19])[0x3] = 0x44160000;
		((int*) p[0x19])[0x4] = 0x441a0000;
		((int*) p[0x19])[0x5] = 0x44020000;
		((int*) p[0x19])[0x6] = 0x441c8000;
		((int*) p[0x19])[0x7] = 0x43af0000;
	}

	((int*) p[0x19])[0xa] = 0x428e0000;
	((int*) p[0x19])[0x9] = 0x430e0000;
	((int*) p[0x19])[0x8] = 0x420c0000;
	if (d2_ViewportWidth == 0x320) {
		((int*) p[0x19])[0xb] = 0x43e88000;
		((int*) p[0x19])[0xc] = 0x43430000;
		((int*) p[0x19])[0xd] = 0x438f0000;
		((int*) p[0x19])[0xe] = 0x43910000;
		((int*) p[0x19])[0xf] = 0x43cb0000;
		((int*) p[0x19])[0x10] = 0x44048000;
		((int*) p[0x19])[0x11] = 0x42e60000;
		((int*) p[0x19])[0x12] = 0x43ff0000;
	}
	else if (d2_ViewportWidth == 0x400) {
		((int*) p[0x19])[0xb] = 0x440fc000;
		((int*) p[0x19])[0xc] = 0x43898000;
		((int*) p[0x19])[0xd] = 0x43da0000;
		((int*) p[0x19])[0xe] = 0x43aa0000;
		((int*) p[0x19])[0xf] = 0x44060000;
		((int*) p[0x19])[0x10] = 0x441b0000;
		((int*) p[0x19])[0x11] = 0x43620000;
		((int*) p[0x19])[0x12] = 0x44148000;
	}
	else {
		((int*) p[0x19])[0xb] = 0x441c8000;
		((int*) p[0x19])[0xc] = 0x43af0000;
		((int*) p[0x19])[0xd] = 0x43ee0000;
		((int*) p[0x19])[0xe] = 0x43c30000;
		((int*) p[0x19])[0xf] = 0x44150000;
		((int*) p[0x19])[0x10] = 0x44250000;
		((int*) p[0x19])[0x11] = 0x438f0000;
		((int*) p[0x19])[0x12] = 0x44228000;
	}

	((int*) p[0x19])[0x15] = 0x428e0000;
	((int*) p[0x19])[0x14] = 0x430e0000;
	((int*) p[0x19])[0x13] = 0x420c0000;
	p[0x1c] = 0x0;
	p[0x1c] = (int) m_alloc(0x74, (const char*) TUTORIAL_ALLOC_CHAPTER_3STEP_7);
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

	p[0x0] = 0x3;
	p[0x1] = 0x63337337;
	p[0x2] = 0x1;
	p[0x3] = 0x3f92;
	p[0x4] = TUTORIAL_KEY_CHAPTER_3_F_MAIN;
	p[0x5] = 0x0;
	p[0x6] = 0x0;
	p[0x7] = 0x0;
	p[0x8] = 0x0;
	p[0xb] = 0x58c;
	p[0xc] = 0x47;
	p[0xf] = TUTORIAL_CALLBACK_CHECK_MSG_1A_NOT_CAT_12_NODE_74_VA;
	p[0xd] = 0x0;
	p[0xe] = 0x0;
	p[0x10] = 0x3;
	p[0x11] = 0x1aa;
	p[0x12] = 0xb;
	p[0x1a] = 0x5837;
	p[0x1b] = 0x1f70;
	p[0x1c] = 0x0;
	p[0x1c] = (int) m_alloc(0x74, (const char*) TUTORIAL_ALLOC_CHAPTER_3STEP_8);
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

	p[0x0] = 0x3;
	p[0x1] = 0x63337338;
	p[0x2] = 0x2;
	p[0x3] = 0x3f94;
	p[0x4] = TUTORIAL_KEY_CHAPTER_3_G_MAIN;
	p[0x5] = 0x3f97;
	p[0x6] = TUTORIAL_KEY_CHAPTER_3_G_REMIND;
	p[0x7] = 0x3f96;
	p[0x8] = TUTORIAL_KEY_CHAPTER_3_G_STEP_AUX;
	p[0x9] = 0x3f98;
	p[0xa] = TUTORIAL_KEY_CHAPTER_3_G_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0xd5;
	p[0xd] = 0x0;
	p[0xe] = 0x0;
	p[0xf] = TUTORIAL_CALLBACK_CHECK_CAT_12_BUY_GATE_VA;
	p[0x10] = 0x17;
	p[0x11] = 0x58c;
	p[0x12] = 0x9;
	p[0x1a] = 0x5837;
	p[0x1b] = 0x1f70;
	p[0x13] = 0x24;
	p[0x14] = 0x0;
	p[0x15] = 0x0;
	p[0x17] = 0x5;
	p[0x18] = TUTORIAL_CALLBACK_GET_CHAPTER_3_SUBSTEP_VA;
	p[0x19] = (int) m_alloc(0xdc, (const char*) TUTORIAL_ALLOC_ANIM_CHAPTER_3STEP_8);
	if (p[0x19] == 0) {
		goto fail;
	}

	if (d2_ViewportWidth == 0x320) {
		((int*) p[0x19])[0x0] = 0x43e88000;
		((int*) p[0x19])[0x1] = 0x43430000;
		((int*) p[0x19])[0x2] = 0x44060000;
		((int*) p[0x19])[0x3] = 0x43dc0000;
		((int*) p[0x19])[0x4] = 0x43b20000;
		((int*) p[0x19])[0x5] = 0x43d20000;
		((int*) p[0x19])[0x6] = 0x430c0000;
		((int*) p[0x19])[0x7] = 0x432a0000;
	}
	else if (d2_ViewportWidth == 0x400) {
		((int*) p[0x19])[0x0] = 0x440fc000;
		((int*) p[0x19])[0x1] = 0x43898000;
		((int*) p[0x19])[0x2] = 0x43f30000;
		((int*) p[0x19])[0x3] = 0x43c30000;
		((int*) p[0x19])[0x4] = 0x43f80000;
		((int*) p[0x19])[0x5] = 0x440c0000;
		((int*) p[0x19])[0x6] = 0x43750000;
		((int*) p[0x19])[0x7] = 0x437f0000;
	}
	else {
		((int*) p[0x19])[0x0] = 0x441c8000;
		((int*) p[0x19])[0x1] = 0x43af0000;
		((int*) p[0x19])[0x2] = 0x43cb0000;
		((int*) p[0x19])[0x3] = 0x43910000;
		((int*) p[0x19])[0x4] = 0x43300000;
		((int*) p[0x19])[0x5] = 0x43910000;
		((int*) p[0x19])[0x6] = 0x42fc0000;
		((int*) p[0x19])[0x7] = 0x43340000;
	}

	((int*) p[0x19])[0x8] = 0x420c0000;
	((int*) p[0x19])[0x9] = 0x430e0000;
	((int*) p[0x19])[0xa] = 0x428e0000;
	if (d2_ViewportWidth == 0x320) {
		((int*) p[0x19])[0xb] = 0x42960000;
		((int*) p[0x19])[0xc] = 0x432a0000;
		((int*) p[0x19])[0xd] = 0x434e0000;
		((int*) p[0x19])[0xe] = 0x43960000;
		((int*) p[0x19])[0xf] = 0x43d50000;
		((int*) p[0x19])[0x10] = 0x43820000;
		((int*) p[0x19])[0x11] = 0x43e88000;
		((int*) p[0x19])[0x12] = 0x43430000;
	}
	else if (d2_ViewportWidth == 0x400) {
		((int*) p[0x19])[0xb] = 0x43340000;
		((int*) p[0x19])[0xc] = 0x437f0000;
		((int*) p[0x19])[0xd] = 0x43620000;
		((int*) p[0x19])[0xe] = 0x43c30000;
		((int*) p[0x19])[0xf] = 0x440d8000;
		((int*) p[0x19])[0x10] = 0x43be0000;
		((int*) p[0x19])[0x11] = 0x440fc000;
		((int*) p[0x19])[0x12] = 0x43898000;
	}
	else {
		((int*) p[0x19])[0xb] = 0x43620000;
		((int*) p[0x19])[0xc] = 0x43a00000;
		((int*) p[0x19])[0xd] = 0x438a0000;
		((int*) p[0x19])[0xe] = 0x43cd0000;
		((int*) p[0x19])[0xf] = 0x441c8000;
		((int*) p[0x19])[0x10] = 0x43e10000;
		((int*) p[0x19])[0x11] = 0x441c8000;
		((int*) p[0x19])[0x12] = 0x43aa0000;
	}

	((int*) p[0x19])[0x13] = 0x420c0000;
	((int*) p[0x19])[0x14] = 0x430e0000;
	((int*) p[0x19])[0x15] = 0x428e0000;
	if (d2_ViewportWidth == 0x320) {
		((int*) p[0x19])[0x16] = 0x43e88000;
		((int*) p[0x19])[0x17] = 0x43430000;
		((int*) p[0x19])[0x18] = 0x438f0000;
		((int*) p[0x19])[0x19] = 0x43910000;
		((int*) p[0x19])[0x1a] = 0x43cb0000;
		((int*) p[0x19])[0x1b] = 0x44048000;
		((int*) p[0x19])[0x1c] = 0x42e60000;
		((int*) p[0x19])[0x1d] = 0x43ff0000;
	}
	else if (d2_ViewportWidth == 0x400) {
		((int*) p[0x19])[0x16] = 0x440fc000;
		((int*) p[0x19])[0x17] = 0x43898000;
		((int*) p[0x19])[0x18] = 0x43da0000;
		((int*) p[0x19])[0x19] = 0x43aa0000;
		((int*) p[0x19])[0x1a] = 0x44060000;
		((int*) p[0x19])[0x1b] = 0x441b0000;
		((int*) p[0x19])[0x1c] = 0x43620000;
		((int*) p[0x19])[0x1d] = 0x44148000;
	}
	else {
		((int*) p[0x19])[0x16] = 0x441c8000;
		((int*) p[0x19])[0x17] = 0x43af0000;
		((int*) p[0x19])[0x18] = 0x43ee0000;
		((int*) p[0x19])[0x19] = 0x43c30000;
		((int*) p[0x19])[0x1a] = 0x44150000;
		((int*) p[0x19])[0x1b] = 0x44250000;
		((int*) p[0x19])[0x1c] = 0x438f0000;
		((int*) p[0x19])[0x1d] = 0x44228000;
	}

	((int*) p[0x19])[0x1e] = 0x420c0000;
	((int*) p[0x19])[0x1f] = 0x430e0000;
	((int*) p[0x19])[0x20] = 0x428e0000;
	if (d2_ViewportWidth == 0x320) {
		((int*) p[0x19])[0x21] = 0x442f0000;
		((int*) p[0x19])[0x22] = 0x439b0000;
		((int*) p[0x19])[0x23] = 0x442f0000;
		((int*) p[0x19])[0x24] = 0x439b0000;
		((int*) p[0x19])[0x25] = 0x442f0000;
		((int*) p[0x19])[0x26] = 0x439b0000;
		((int*) p[0x19])[0x27] = 0x442f0000;
		((int*) p[0x19])[0x28] = 0x439b0000;
	}
	else if (d2_ViewportWidth == 0x400) {
		((int*) p[0x19])[0x21] = 0x44670000;
		((int*) p[0x19])[0x22] = 0x439b0000;
		((int*) p[0x19])[0x23] = 0x44670000;
		((int*) p[0x19])[0x24] = 0x439b0000;
		((int*) p[0x19])[0x25] = 0x44670000;
		((int*) p[0x19])[0x26] = 0x439b0000;
		((int*) p[0x19])[0x27] = 0x44670000;
		((int*) p[0x19])[0x28] = 0x439b0000;
	}
	else {
		((int*) p[0x19])[0x21] = 0x440c0000;
		((int*) p[0x19])[0x22] = 0x43d20000;
		((int*) p[0x19])[0x23] = 0x44318000;
		((int*) p[0x19])[0x24] = 0x43b90000;
		((int*) p[0x19])[0x25] = 0x44570000;
		((int*) p[0x19])[0x26] = 0x43a00000;
		((int*) p[0x19])[0x27] = 0x447f0000;
		((int*) p[0x19])[0x28] = 0x439b0000;
	}

	((int*) p[0x19])[0x29] = 0x0;
	((int*) p[0x19])[0x2a] = 0x40e00000;
	((int*) p[0x19])[0x2b] = 0x41a80000;
	if (d2_ViewportWidth == 0x320) {
		((int*) p[0x19])[0x2c] = 0x442f0000;
		((int*) p[0x19])[0x2d] = 0x438c0000;
		((int*) p[0x19])[0x2e] = 0x442f0000;
		((int*) p[0x19])[0x2f] = 0x438c0000;
		((int*) p[0x19])[0x30] = 0x442f0000;
		((int*) p[0x19])[0x31] = 0x438c0000;
		((int*) p[0x19])[0x32] = 0x442f0000;
		((int*) p[0x19])[0x33] = 0x438c0000;
	}
	else if (d2_ViewportWidth == 0x400) {
		((int*) p[0x19])[0x2c] = 0x44670000;
		((int*) p[0x19])[0x2d] = 0x438c0000;
		((int*) p[0x19])[0x2e] = 0x44670000;
		((int*) p[0x19])[0x2f] = 0x438c0000;
		((int*) p[0x19])[0x30] = 0x44670000;
		((int*) p[0x19])[0x31] = 0x438c0000;
		((int*) p[0x19])[0x32] = 0x44670000;
		((int*) p[0x19])[0x33] = 0x438c0000;
	}
	else {
		((int*) p[0x19])[0x2c] = 0x440c0000;
		((int*) p[0x19])[0x2d] = 0x43d20000;
		((int*) p[0x19])[0x2e] = 0x44318000;
		((int*) p[0x19])[0x2f] = 0x43b90000;
		((int*) p[0x19])[0x30] = 0x44570000;
		((int*) p[0x19])[0x31] = 0x43a00000;
		((int*) p[0x19])[0x32] = 0x447f0000;
		((int*) p[0x19])[0x33] = 0x438c0000;
	}

	((int*) p[0x19])[0x34] = 0x0;
	((int*) p[0x19])[0x35] = 0x40e00000;
	((int*) p[0x19])[0x36] = 0x41a80000;
	p[0x1c] = 0x0;
	p[0x1c] = (int) m_alloc(0x74, (const char*) TUTORIAL_ALLOC_CHAPTER_3STEP_9);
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

	p[0x0] = 0x3;
	p[0x1] = 0x63337339;
	p[0x2] = 0x1;
	p[0x3] = 0x3f99;
	p[0x4] = TUTORIAL_KEY_CHAPTER_3_H_MAIN;
	p[0x5] = 0x0;
	p[0x6] = 0x0;
	p[0x7] = 0x0;
	p[0x8] = 0x0;
	p[0xf] = TUTORIAL_CALLBACK_IS_TUTORIAL_STEP_ALLOWED_VA;
	p[0xb] = 0x429;
	p[0xc] = 0x47;
	p[0xd] = 0x0;
	p[0xe] = 0x0;
	p[0x10] = 0x3;
	p[0x11] = 0x163;
	p[0x12] = 0xb;
	p[0x1a] = 0x5837;
	p[0x1b] = 0x1f70;
	p[0x1c] = 0x0;
	p[0x1c] = (int) m_alloc(0x74, (const char*) TUTORIAL_ALLOC_CHAPTER_3STEP_10);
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

	p[0x0] = 0x3;
	p[0x1] = 0x63337341;
	p[0x2] = 0x2;
	p[0x3] = 0x3f9b;
	p[0x4] = TUTORIAL_KEY_CHAPTER_3_I_MAIN;
	p[0x5] = 0x0;
	p[0x6] = 0x0;
	p[0x7] = 0x3f9d;
	p[0x8] = TUTORIAL_KEY_CHAPTER_3_I_STEP_AUX;
	p[0x9] = 0x3f9f;
	p[0xa] = TUTORIAL_KEY_CHAPTER_3_I_DONE;
	p[0xb] = 0x429;
	p[0xc] = 0xd5;
	p[0xd] = 0x0;
	p[0xe] = 0x0;
	p[0xf] = TUTORIAL_CALLBACK_CHECK_MSG_26_NODE_1D0_GATE_VA;
	p[0x10] = 0x12;
	p[0x11] = 0x58c;
	p[0x12] = 0x9;
	p[0x1a] = 0x5c37;
	p[0x1b] = 0x1e70;
	p[0x13] = 0x26;
	p[0x14] = 0x0;
	p[0x15] = 0x0;
	p[0x17] = 0x1;
	p[0x19] = (int) m_alloc(0x2c, (const char*) TUTORIAL_ALLOC_ANIM_CHAPTER_3STEP_8);
	if (p[0x19] == 0) {
		goto fail;
	}

	if (d2_ViewportWidth == 0x320) {
		((int*) p[0x19])[0x0] = 0x43e88000;
		((int*) p[0x19])[0x1] = 0x43430000;
		((int*) p[0x19])[0x2] = 0x43e40000;
		((int*) p[0x19])[0x3] = 0x43960000;
		((int*) p[0x19])[0x4] = 0x43580000;
		((int*) p[0x19])[0x5] = 0x438c0000;
		((int*) p[0x19])[0x6] = 0x43260000;
		((int*) p[0x19])[0x7] = 0x432a0000;
	}
	else if (d2_ViewportWidth == 0x400) {
		((int*) p[0x19])[0x0] = 0x440fc000;
		((int*) p[0x19])[0x1] = 0x43898000;
		((int*) p[0x19])[0x2] = 0x440d8000;
		((int*) p[0x19])[0x3] = 0x43b90000;
		((int*) p[0x19])[0x4] = 0x43ad0000;
		((int*) p[0x19])[0x5] = 0x43cd0000;
		((int*) p[0x19])[0x6] = 0x438c0000;
		((int*) p[0x19])[0x7] = 0x437f0000;
	}
	else {
		((int*) p[0x19])[0x0] = 0x441c8000;
		((int*) p[0x19])[0x1] = 0x43af0000;
		((int*) p[0x19])[0x2] = 0x441f0000;
		((int*) p[0x19])[0x3] = 0x43d70000;
		((int*) p[0x19])[0x4] = 0x43bc0000;
		((int*) p[0x19])[0x5] = 0x43dc0000;
		((int*) p[0x19])[0x6] = 0x43a80000;
		((int*) p[0x19])[0x7] = 0x43a00000;
	}

	((int*) p[0x19])[0x8] = 0x420c0000;
	((int*) p[0x19])[0x9] = 0x432a0000;
	((int*) p[0x19])[0xa] = 0x42d40000;
	p[0x1c] = 0x0;
	p[0x1c] = (int) m_alloc(0x74, (const char*) TUTORIAL_ALLOC_CHAPTER_3OUTRO);
	if (p[0x1c] == 0) {
	fail:
		d2_FreeTutorialNodes(first);
		return 0;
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

	p[0x0] = 0x3;
	p[0x1] = 0x75747233;
	p[0x2] = 0x3;
	p[0x3] = 0x3fa0;
	p[0x4] = TUTORIAL_KEY_CHAPTER_3_OUTRO;
	p[0x5] = 0x0;
	p[0x6] = 0x0;
	p[0x7] = 0x0;
	p[0x8] = 0x0;
	p[0xb] = 0xffffffff;
	p[0xc] = 0x163;
	p[0xd] = 0x0;
	p[0xe] = 0x0;
	p[0x10] = 0x0;
	p[0x11] = 0x0;
	p[0x12] = 0xb;
	p[0x1a] = 0x5837;
	p[0x1b] = 0x1f70;
	p[0x1c] = 0x0;
	*(int*) ((char*) d2_TutorialSampleBanks + 0xc) =
		sb_LoadLocalizedSampleBank((char*) TUTORIAL_CHAPTER_3_SAMPLE_BANK, 0x0);
	return (TaskNode*) first;
}
