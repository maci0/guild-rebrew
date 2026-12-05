#include "Develop/Units/vfs/vfs.h"
typedef struct VFS_FILE VFS_FILE;
typedef struct VFS_DIR VFS_DIR;
extern VFS_DIR* vfs_RootDir;
VFS_FILE* vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);

/* ADDRESS: GOLDDE 0x00401090 */
int vfs_FileExists(char* path)
{
	/* Native code reuses the argument slot for the resolved directory. */
	return vfs_LookupPath(path, vfs_RootDir, (VFS_DIR**) &path) != 0;
}
