typedef struct Pair {
	int entity_id;
	int context_index;
} Pair;

typedef struct Slot {
	int enabled;
	Pair p[4];
	char pad24[0x20];
} Slot;
/* SIZE 0x44 */

typedef struct Text {
	char name[0x60];
	int x60;
	int x64;
	int x68;
	char pad6c[8];
} Text;
/* SIZE 0x74 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/vfs.h"
extern int hst_DueEventEndOffset;
extern char hst_HistoryTextActive;

int sprintf(char* buf, const char* fmt, ...);

/* ADDRESS: GOLD 0x004b1d20 */
/* ADDRESS: GOLDTL 0x004b1e60 */
/* ADDRESS: GOLDDETL 0x004a0180 */
void hst_LoadHistoryText(void)
{
	char buf[0x40];
	int n;
	int i;
	int j;

	for (i = 0; i < 4; i++) {
		((Slot*) hst_HistoryGroups)[i].enabled = 0;
		for (j = 0; j < 4; j++) {
			((Slot*) hst_HistoryGroups)[i].p[j].entity_id = -1;
			((Slot*) hst_HistoryGroups)[i].p[j].context_index = 0xffff;
		}
	}
	hst_HistoryTextBase = -1;
	hst_HistoryTextSize = -1;
	sprintf(buf, "historie\\text_H_%s", ((char (*)[0x2f4]) gm_TownTable)[gm_ActiveTownIndex]);
	if (((Text*) txt_TextBanks)[txt_FindTextBank(buf)].x68 == 0 && txt_ReloadTextFile(buf) == 0) {
		hst_HistoryTextActive = 0;
		return;
	}
	i = txt_FindTextBank(buf);
	n = 0x10;
	hst_HistoryTextBase = ((Text*) txt_TextBanks)[i].x60;
	hst_HistoryTextSize = ((Text*) txt_TextBanks)[i].x64;
	hst_HistoryTextCursor = ((Text*) txt_TextBanks)[i].x60;
	/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (&hst_EventHistoryFlags);
		int fill_len_ = (int) (n);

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
		mov edi, offset hst_EventHistoryFlags ; edi = destination
		mov ebx, n                            ; ebx = byte count
		xor eax, eax                          ; fill value 0
		lea ecx, [edi+edi*2]                  ; ecx = 3 * destination
		and ecx, 3                            ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                          ; bytes left after the head
		jle short L1                          ; too short for the aligned path: do it all bytewise
		rep stosb                             ; fill one byte at a time
		mov ecx, ebx                          ; ecx = bytes after the head
		and ebx, 3                            ; ebx = tail bytes
		shr ecx, 2                            ; ecx = whole dwords
		rep stosd                             ; fill four bytes at a time
	L1:
		add ecx, ebx                          ; ecx = remaining bytes
		rep stosb                             ; fill one byte at a time
	}
	/* clang-format on */
#endif
	hst_DueEventStartOffset = -1;
	hst_DueEventEndOffset = -1;
}
