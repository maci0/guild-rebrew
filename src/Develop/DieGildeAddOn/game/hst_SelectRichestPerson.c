/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	char pad0[2];
	int key;
	unsigned char active;
	unsigned char side;
	char pad1[0x15c];
	unsigned char kind;
	char pad2[2];
	unsigned char grade;
	char pad3[0xb2];
} Rec21c;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

Rec21c* gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(void*, int, ...);
int atoi(char*);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

#pragma optimize("y", off)
/* ADDRESS: GOLD 0x4aef10 */
/* ADDRESS: GOLDDETL 0x0049d370 */
/* ADDRESS: GOLDDE 0x004aef10 */
int hst_SelectRichestPerson(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	int best;
	int want;
	int n;
	int sel;
	int i;
	int v;
	Rec21c* r;

	best = -10000000;
	want = 0;
	n = 0x200;
	/* Block scope lets the fill pointer and the parse position share the
	 * reference's [ebp-8] slot (same shape as hst_HandleRndReich). */
	{
		int dst;

		dst = (int) buf;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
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
		mov edi, dst         ; edi = destination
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
	}
	{
		int p;
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
		if (rest != 1) {
			return 0;
		}
		sel = atoi(text + p);
	}
	if (sel < 0 || sel > 2) {
		return 0;
	}
	n = 1;
	if (sel == 0) {
		n = 0;
	}
	else {
		want = sel != 1;
	}
	if (mode == 2) {
		return 0;
	}
	r = 0;
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0) {
			return 0;
		}
		goto send;
	}
	for (i = 0; i < 768; i++) {
		if (gm_IsSlotActivePerson(i) != 0 &&
			(n == 0 || (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].gender) == want)) {
			v = gm_CalcPersonWealth(i);
			if (v > best && hst_IsCandidateUnlisted((*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id)) != 0) {
				best = v;
				r = ((Rec21c*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
			}
		}
	}
	if (r == 0) {
		return 0;
	}
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, (int) buf, r->id);
	return 1;
}
#pragma optimize("", on)
