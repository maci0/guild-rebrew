typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[15];
} Req;
/* SIZE 0x50 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

#include "Develop/Units/vfs/txt_text_ids.h"
extern char str_empty[];

void d2_ShowModalMessageBox(int, int);
int d2_CheckActionBlocker(ENTITY_RECORD*, int);
int d2_OpenTargetPicker(Req*, char*, char*, void*);
void d2_ShowSchneidereiPlauschDialog(void);

/* The request's zero-fill is the original's hand-written block-fill
 * prelude; recorded C memset probes did not emit it (archived docs/codegen-walls.md
 * section 6b). */
/* ADDRESS: GOLDDETL 0x005c63f0 */
/* ADDRESS: GOLDDE 0x005d8360 */
void d2_SelectPlauschTarget(void)
{
	Req req;
	Req* p;
	int n;

	if ((*(int*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].flags_1cc) & 0x20000) {
		d2_ShowModalMessageBox((int) txt_TextEntries[16936], 4);
		return;
	}
	if (d2_CheckActionBlocker(((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]), 1)) {
		n = 0x50;
		p = &req;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (n);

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
			mov ebx, n           ; ebx = byte count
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
		req.a = 1;
		req.size = 0x400;
		req.kind = 6;
		d2_OpenTargetPicker(&req, txt_TextEntries[16938], str_empty, d2_ShowSchneidereiPlauschDialog);
	}
	d3_EndCameraAndUiMode();
}
