

extern struct VFS_DIR* vfs_RootDir;
#include "Develop/DieGildeAddOn/game/game_data.h"

void* __cdecl vfs_Tfopen(const char* name, const char* mode, struct VFS_DIR* root);
int __cdecl vfs_ReadData(char* buf, int size, int count, char* stream);
int __cdecl vfs_ReadStreamToken(void*);
int __cdecl fcn_004011f0(void* stream, void* dst);
int __cdecl vfs_fseek(void*, int, int);
#include "Develop/Units/vfs/vfs.h"

#if defined(REBREW_GOLD)
/* GOLD 0x4507dc/0x4507e7/0x45081a call 0x4011d0, not 0x4011f0. */
int __cdecl vfs_ReadDword(void*, void*);
#define fcn_004011f0 vfs_ReadDword
#define FAST_CHUNK_MODE ((char*) 0x5f1084)
#define FAST_CHUNK_ROOT (*(struct VFS_DIR**) 0x6333fc)
#else
#define FAST_CHUNK_MODE g_6750e8
#define FAST_CHUNK_ROOT vfs_RootDir
#endif

/* ADDRESS: GOLDDE 0x00444db0 */
void* __cdecl vfs_OpenFastChunk(char* name)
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
			fcn_004011f0(h, &size);
			fcn_004011f0(h, &id);
			if (id == 0xfab50005) {
				return h;
			}
			vfs_fseek(h, size - 4, 1);
		} else {
			if (t == 0x2b) {
				CloseVfsStream(h);
				return 0;
			}
			fcn_004011f0(h, &size);
			vfs_fseek(h, size, 1);
		}
	}
}
