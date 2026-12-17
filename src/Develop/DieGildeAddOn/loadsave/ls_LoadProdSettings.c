#include "Develop/DieGildeAddOn/loadsave/hp_prod_entry.h"

extern char s_6ab408[];

void ls_FreeProdSettings(void);
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
char* m_alloc(int, char*);

/* The record zero-fill is the original's hand-written block-fill prelude;
 * recorded C memset probes did not emit it (archived docs/codegen-walls.md section 6b). */
/* ADDRESS: GOLD 0x005a8b70 */
/* ADDRESS: GOLDTL 0x005b1ff0 */
/* ADDRESS: GOLDDETL 0x005969f0 */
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
		__asm {
			mov edi, newEntry
			mov ebx, blockFillByteCount
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L1:
			add ecx, ebx
			rep stosb
		}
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
