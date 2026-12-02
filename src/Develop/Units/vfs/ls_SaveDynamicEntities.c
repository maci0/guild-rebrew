


#include "Develop/DieGildeAddOn/loadsave/dynamic_entity_save.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

unsigned int __cdecl vfs_fwrite(void*, int, int, void*);

/* ADDRESS: GOLDDE 0x00508440 */
int __cdecl ls_SaveDynamicEntities(void* stream)
{
	int i;

	for (i = 0; i < 16; i++) {
		if (vfs_fwrite(&g_85a0a0[i].f00, 2, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(g_85a0a0[i].f02, 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].f14, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].f28, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].f1c, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].f20, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].f2c, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].f30, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].f34, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].f38, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].f40, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].f44, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].f48, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].f4c, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].f50, 4, 1, stream) <= 0) {
			return 0;
		}
		if (ls_SaveVersion >= 0x10014) {
			if (vfs_fwrite(&g_85a0a0[i].f54, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&g_85a0a0[i].f58, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&g_85a0a0[i].f5c, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&g_85a0a0[i].f3c, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&g_85a0a0[i].f64, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&g_85a0a0[i].f68, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&g_85a0a0[i].f6c, 4, 1, stream) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(&g_85a0a0[i].f60, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(g_85a0a0[i].f74, 0x11, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].f88, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(g_85a0a0[i].f8c, 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(g_85a0a0[i].f9c, 0xc, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].fa8, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&g_85a0a0[i].f70, 4, 1, stream) <= 0) {
			return 0;
		}
	}
	return 1;
}
