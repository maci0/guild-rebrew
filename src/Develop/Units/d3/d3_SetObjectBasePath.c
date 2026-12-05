#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/vfs.h"
extern struct VFS_DIR* vfs_RootDir;
struct VFS_DIR* vfs_FindPathNode(char* path, struct VFS_DIR* root);

/* ADDRESS: GOLDDE 0x00440180 */
void d3_SetObjectBasePath(int path)
{
	d3_ObjectBasePathDir = (int) vfs_FindPathNode((char*) path, vfs_RootDir);
}
