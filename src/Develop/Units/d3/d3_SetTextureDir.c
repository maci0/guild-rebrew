#include "Develop/Units/vfs/vfs.h"
extern struct VFS_DIR* vfs_RootDir;
struct VFS_DIR* vfs_FindPathNode(char* path, struct VFS_DIR* root);
void d3_SetTextureDir(int a)
{
	*(void**) 0xfb91b8 = vfs_FindPathNode((char*) a, vfs_RootDir);
}
