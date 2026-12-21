#include "Develop/DieGildeAddOn/game/spiel.h"

/* Callees of this translation unit; see src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c, the
 * sibling in the same address family. */

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
int gm_CalculateGebaeudeValue(void*, int);
void io_FormatTextBuffer(void*, int, ...);

/* The reference builds a frame (push ebp; mov ebp,esp; sub esp,0x204) and
 * addresses the 0x200 scratch buffer off ebp; section 13 of
 * archived docs/msvc6-c-shapes.md. */
#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049d4f0 */
/* ADDRESS: GOLDDE 0x004af090 */
int hst_HandleBestesWirtshaus(int mode, int tbl, int idx, char* token_text, int text_out)
{
	char buf[0x200];
	BUILDING_RECORD* entity = 0;
	int bestScore = -1;
	BUILDING_RECORD* e;

	if (mode == 2) {
		return 0;
	}
	if (mode == 1) {
		gm_ResolveEntityById((void**) (&entity), 0, 0, *(int*) ((char*) tbl + idx * 8 + 4));
		if (entity == 0) {
			return 0;
		}
	}
	else {
		int score;

		e = gm_StartFilteredEntitySearch(1, 5, 0x16);
		while (e != 0) {
			score = gm_CalculateGebaeudeValue(e, e->condition_percent.s8);
			if (score > bestScore) {
				entity = e;
				bestScore = score;
			}
			e = gm_FindNextFilteredEntity();
		}
		if (entity == 0) {
			return 0;
		}
		if (mode == 0) {
			*(int*) ((char*) tbl + idx * 8 + 4) = entity->entity_id.s32;
		}
	}
	/* The original keeps the scratch buffer pointer and its length in the
	 * dead a2/a3 argument homes ([ebp+0xc], [ebp+0x10]) and passes their
	 * addresses to gm_IsSlotNpcPerson, which is why no extra frame slot is
	 * allocated here; with separate locals msvc6 spills them instead
	 * (object 0x208 frame instead of 0x204). */
	tbl = (int) buf;
	idx = 0x200;
	/* The original's zero-fill is the 24-byte hand-written block-fill prelude
	 * (archived docs/msvc6-c-shapes.md section 11, archived docs/codegen-walls.md section 6b);
	 * recorded C probes did not emit it.  Reproduced as a block-fill with ordinary
	 * named operands. */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (tbl);
		int fill_len_ = (int) (idx);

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
		mov edi, tbl         ; edi = destination
		mov ebx, idx         ; ebx = byte count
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
	hst_SplitFormatPrefix(token_text, buf, &tbl, &idx);
	io_FormatTextBuffer((void*) text_out, (int) buf, entity);
	return 1;
}
