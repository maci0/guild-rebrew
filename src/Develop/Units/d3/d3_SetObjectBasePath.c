#include "Develop/DieGildeAddOn/game/game_data.h"
extern char vfs_RootDir[];


int __cdecl vfs_FindPathNode(int, int);

/* ADDRESS: GOLDDE 0x00440180 */
void __cdecl d3_SetObjectBasePath(int path)
{
	*&d3_ObjectBasePathDir = vfs_FindPathNode(path, *(int*) &vfs_RootDir);
}
