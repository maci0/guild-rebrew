#include "Develop/Units/vfs/vfs.h"
extern int d3_TextureRootDir;
struct VFS_DIR* vfs_FindPathNode(char* path, struct VFS_DIR* root);

/* ADDRESS: GOLDDETL 0x00451010 */
void d3_SetTextureRootPath(int path)
{
	d3_TextureRootDir = (int) vfs_FindPathNode((char*) path, vfs_RootDir);
}
