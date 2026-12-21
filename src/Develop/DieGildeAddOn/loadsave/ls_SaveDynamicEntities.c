/* clang-format off */
#include "Develop/DieGildeAddOn/loadsave/dynamic_entity_save.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned int vfs_fwrite(void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x00508440 */
/* ADDRESS: GOLDDE 0x0051a1a0 */
int ls_SaveDynamicEntities(void* stream)
{
	int i;

	for (i = 0; i < 16; i++) {
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f00, 2, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(ls_DynamicEntitySaveEntries[i].f02, 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f14, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f28, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f1c, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f20, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f2c, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f30, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f34, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f38, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f40, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f44, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f48, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f4c, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f50, 4, 1, stream) <= 0) {
			return 0;
		}
		if (ls_SaveVersion >= 0x10014) {
			if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f54, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f58, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f5c, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f3c, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f64, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f68, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f6c, 4, 1, stream) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f60, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(ls_DynamicEntitySaveEntries[i].f74, 0x11, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f88, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(ls_DynamicEntitySaveEntries[i].f8c, 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(ls_DynamicEntitySaveEntries[i].f9c, 0xc, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].fa8, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ls_DynamicEntitySaveEntries[i].f70, 4, 1, stream) <= 0) {
			return 0;
		}
	}
	return 1;
}
