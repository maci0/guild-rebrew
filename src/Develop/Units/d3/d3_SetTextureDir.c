#include "Develop/Units/vfs/vfs.h"
extern int d3_TextureRootDir;
struct VFS_DIR* vfs_FindPathNode(char* path, struct VFS_DIR* root);
/* ADDRESS: GOLDDE 0x0045fb30 */
void d3_SetTextureDir(int a)
{
	*(void**) &d3_TextureRootDir = vfs_FindPathNode((char*) a, vfs_RootDir);
}
