/* Save counterpart of ahm_AllocAhmInfo (GOLDTL 0x4eee40). */

/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
unsigned int vfs_fwrite(void* p, int size, int n, int file);

/* ADDRESS: GOLDDETL 0x004db0e0 */
/* ADDRESS: GOLDDE 0x004ecf10 */
int ahm_fio_SaveAhmInfo(int file, BUILDING_RECORD* obj)
{
	char buf[0x3c];
	char* data;
	int i;

	data = obj->f_65.p;
	memset(buf, 0, 0x3c);
	*(int*) buf = -1;
	if (data == 0) {
		data = buf;
	}
	if (vfs_fwrite(data, 4, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(data + 4, 4, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(data + 8, 1, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(data + 9, 1, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(data + 0xa, 1, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(data + 0xb, 1, 1, file) <= 0) {
		return 0;
	}
	for (i = 0; i < 6; i++) {
		if (vfs_fwrite(data + 0xc + i * 8, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(data + 0x10 + i * 8, 4, 1, file) <= 0) {
			return 0;
		}
	}
	return 1;
}
