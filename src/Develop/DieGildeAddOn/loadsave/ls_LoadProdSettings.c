#include "Develop/Units/m_alloc/hp_prod_entry.h"

extern char s_6ab408[];

void ls_FreeProdSettings(void);
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
char* m_alloc(int, char*);

/* The record zero-fill is the original's hand-written block-fill prelude;
 * recorded C memset probes did not emit it (archived docs/codegen-walls.md section 6b). */
/* ADDRESS: GOLD 0x005a8b70 */
/* ADDRESS: GOLDTL 0x005b1ff0 */
/* ADDRESS: GOLDDETL 0x005969f0 */
/* ADDRESS: GOLDDE 0x005a8a20 */
int ls_LoadProdSettings(void* fh)
{
	int listEntryCount;
	int allocatedEntryIndex;
	char* listEntry;
	int settingIndex;

	ls_FreeProdSettings();
	if (ls_ReadVfsDataChecked(&listEntryCount, 4, 1, fh) == 0) {
		return 0;
	}
	for (allocatedEntryIndex = 0; allocatedEntryIndex < listEntryCount; allocatedEntryIndex++) {
		char* newEntry;
		int blockFillByteCount;

		newEntry = m_alloc(0x4c, s_6ab408);
		if (newEntry == 0) {
			goto fail;
		}
		blockFillByteCount = 0x4c;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (newEntry);
			int fill_len_ = (int) (blockFillByteCount);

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
			mov edi, newEntry           ; edi = destination
			mov ebx, blockFillByteCount ; ebx = byte count
			xor eax, eax                ; fill value 0
			lea ecx, [edi+edi*2]        ; ecx = 3 * destination
			and ecx, 3                  ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                ; bytes left after the head
			jle short L1                ; too short for the aligned path: do it all bytewise
			rep stosb                   ; fill one byte at a time
			mov ecx, ebx                ; ecx = bytes after the head
			and ebx, 3                  ; ebx = tail bytes
			shr ecx, 2                  ; ecx = whole dwords
			rep stosd                   ; fill four bytes at a time
		L1:
			add ecx, ebx                ; ecx = remaining bytes
			rep stosb                   ; fill one byte at a time
		}
		/* clang-format on */
#endif
		*(int*) newEntry = -1;
		if (hp_ProdEntryList != 0) {
			*(char**) (newEntry + 0x48) = (char*) hp_ProdEntryList;
		}
		hp_ProdEntryList = (HP_PROD_ENTRY*) newEntry;
	}
	for (listEntry = (char*) hp_ProdEntryList; listEntry != 0; listEntry = *(char**) (listEntry + 0x48)) {
		if (ls_ReadVfsDataChecked(listEntry, 4, 1, fh) == 0) {
			goto fail;
		}
		if (ls_ReadVfsDataChecked(listEntry + 4, 4, 1, fh) == 0) {
			goto fail;
		}
		if (ls_ReadVfsDataChecked(listEntry + 0x44, 4, 1, fh) == 0) {
			goto fail;
		}
		for (settingIndex = 0; settingIndex < 7; settingIndex++) {
			if (ls_ReadVfsDataChecked(listEntry + 0xc + settingIndex * 8, 4, 1, fh) == 0) {
				goto fail;
			}
			if (ls_ReadVfsDataChecked(listEntry + 0x10 + settingIndex * 8, 1, 1, fh) == 0) {
				goto fail;
			}
		}
	}
	return 1;
fail:
	ls_FreeProdSettings();
	return 0;
}
