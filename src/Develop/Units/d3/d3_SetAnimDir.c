#include "Develop/Units/vfs/vfs.h"
extern int d3_ObjectBasePathDir;
struct VFS_DIR* vfs_FindPathNode(char* path, struct VFS_DIR* root);
void d3_SetAnimDir(int a)
{
	*(void**) &d3_ObjectBasePathDir = vfs_FindPathNode((char*) a, vfs_RootDir);
}
