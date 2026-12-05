#include "Develop/Units/vfs/vfs.h"
extern int d3_TextureRootDir;
extern struct VFS_DIR* vfs_RootDir;
struct VFS_DIR* vfs_FindPathNode(char* path, struct VFS_DIR* root);

/* ADDRESS: GOLDDE 0x00451010 */
void d3_SetTextureRootPath(int path)
{
	d3_TextureRootDir = (int) vfs_FindPathNode((char*) path, vfs_RootDir);
}
