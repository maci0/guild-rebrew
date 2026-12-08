

extern struct VFS_DIR* vfs_RootDir;
#include "Develop/DieGildeAddOn/game/game_data.h"

int vfs_ReadData(char* buf, int size, int count, char* stream);
int vfs_ReadStreamToken(void*);
int vfs_ReadDwordTL(void* stream, void* dst);
int vfs_fseek(void*, int, int);
#include "Develop/Units/vfs/vfs.h"
extern char str_rb[3];

#if defined(REBREW_GOLD)
/* GOLD 0x4507dc/0x4507e7/0x45081a call 0x4011d0 (vfs_ReadDword), not 0x4011f0. */
int vfs_ReadDword(void*, void*);
#define vfs_ReadDwordTL vfs_ReadDword
#endif
#define FAST_CHUNK_MODE str_rb
#define FAST_CHUNK_ROOT vfs_RootDir

/* ADDRESS: GOLDDE 0x00444db0 */
void* vfs_OpenFastChunk(char* name)
{
	int magic;
	int id;
	int size;
	int t;
	void* h;

	h = vfs_Tfopen(name, FAST_CHUNK_MODE, FAST_CHUNK_ROOT);
	if (h == 0) {
		return 0;
	}
	vfs_ReadData((char*) &magic, 4, 1, h);
	for (;;) {
		t = vfs_ReadStreamToken(h);
		if (t == 0x2d) {
			vfs_ReadDwordTL(h, &size);
			vfs_ReadDwordTL(h, &id);
			if (id == 0xfab50005) {
				return h;
			}
			vfs_fseek(h, size - 4, 1);
		} else {
			if (t == 0x2b) {
				CloseVfsStream(h);
				return 0;
			}
			vfs_ReadDwordTL(h, &size);
			vfs_fseek(h, size, 1);
		}
	}
}
