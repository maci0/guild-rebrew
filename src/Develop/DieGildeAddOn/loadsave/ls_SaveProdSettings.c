#include "Develop/Units/m_alloc/hp_prod_entry.h"

int vfs_fwrite(void*, int, int, int);

/* ADDRESS: GOLD 0x005a8a90 */
/* ADDRESS: GOLDTL 0x005b1f10 */
/* ADDRESS: GOLDDETL 0x00596910 */
/* ADDRESS: GOLDDE 0x005a8940 */
int ls_SaveProdSettings(int fh)
{
	int listEntryCount;
	char* listEntry;
	int settingIndex;

	listEntryCount = 0;
	for (listEntry = (char*) hp_ProdEntryList; listEntry != 0; listEntryCount++) {
		listEntry = *(char**) (listEntry + 0x48);
	}
	if (vfs_fwrite(&listEntryCount, 4, 1, fh) == 0) {
		return 0;
	}
	for (listEntry = (char*) hp_ProdEntryList; listEntry != 0; listEntry = *(char**) (listEntry + 0x48)) {
		if (vfs_fwrite(listEntry, 4, 1, fh) == 0) {
			return 0;
		}
		if (vfs_fwrite(listEntry + 4, 4, 1, fh) == 0) {
			return 0;
		}
		if (vfs_fwrite(listEntry + 0x44, 4, 1, fh) == 0) {
			return 0;
		}
		for (settingIndex = 0; settingIndex < 7; settingIndex++) {
			if (vfs_fwrite(listEntry + 0xc + settingIndex * 8, 4, 1, fh) == 0) {
				return 0;
			}
			if (vfs_fwrite(listEntry + 0x10 + settingIndex * 8, 1, 1, fh) == 0) {
				return 0;
			}
		}
	}
	return 1;
}
