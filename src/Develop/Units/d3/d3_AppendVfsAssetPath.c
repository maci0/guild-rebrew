/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct VFS_DIR VFS_DIR;
extern VFS_DIR* vfs_RootDir;
extern char d3_ResolvedAssetPath[];

int vfs_ResolvePath(char*, int, int, char*);

/* ADDRESS: GOLDDETL 0x004401a0 */
/* ADDRESS: GOLDDE 0x0044c530 */
void d3_AppendVfsAssetPath(char* a, char* b)
{
	char buf[0x100];

	strcpy(buf, "*");
	strcat(buf, a);
	strcat(buf, b);
	vfs_ResolvePath(buf, d3_ObjectBasePathDir, (int) vfs_RootDir, d3_ResolvedAssetPath);
}
