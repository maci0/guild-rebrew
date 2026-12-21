#include <string.h>

extern int d3_TextureRootDir;
typedef struct VFS_DIR VFS_DIR;
extern VFS_DIR* vfs_RootDir;
extern char d3_ResolvedTexturePathBuf[];

int vfs_ResolvePath(char*, int, int, char*);

/* ADDRESS: GOLDDETL 0x00450f00 */
/* ADDRESS: GOLDDE 0x0045f9f0 */
void d3_ResolveTexturePath(char* name)
{
	char buf[0x100];

	strcpy(buf, "*");
	strcat(buf, name);
	strcat(buf, ".BMP");
	vfs_ResolvePath(buf, d3_TextureRootDir, (int) vfs_RootDir, d3_ResolvedTexturePathBuf);
}
