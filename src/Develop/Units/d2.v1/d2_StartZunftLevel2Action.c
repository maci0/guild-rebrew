/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct {
	char b[0x21c];
} ZUNFT_UPGRADE_ENTITY_VIEW;
/* SIZE 0x21c */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"

int amt_CanUpgradeBuildingTier2(ZUNFT_UPGRADE_ENTITY_VIEW* e);
void d2_ShowModalMessageBox(int, int);
void d2_CheckActionBlocker(ZUNFT_UPGRADE_ENTITY_VIEW* e, int);
void d2_RunCityScrollMapDialog(int, char*, int, void (*)(void), int);

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0058eea0 */
/* ADDRESS: GOLDDE 0x005a0f10 */
void d2_StartZunftLevel2Action(void)
{
	char buf[0x50];
	char* fdest;
	int flen;
	int r;

	r = amt_CanUpgradeBuildingTier2(&((ZUNFT_UPGRADE_ENTITY_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
	if (r != 1) {
		if (r == -1) {
			d2_ShowModalMessageBox((int) txt_TextEntries[TXT_ACTION_FAILED_MESSAGE], 0);
			return;
		}
		d2_CheckActionBlocker(&((ZUNFT_UPGRADE_ENTITY_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 5);
		return;
	}
	flen = 0x50;
	fdest = buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (fdest);
		int fill_len_ = (int) (flen);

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
	*(int*) (buf + 0) = 1;
	*(int*) (buf + 4) = -1;
	*(int*) (buf + 0x10) = 6;
	*(int*) (buf + 8) = 0x7d4190;
	*(int*) (buf + 0xc) = 1;
	*(int*) (buf + 0x4c) = 0x727;
	d2_RunCityScrollMapDialog(1, buf, (int) txt_TextEntries[5727], (void (*)(void)) d2_RunZunftLevel2Dialog, 0);
}
#pragma optimize("", on)
