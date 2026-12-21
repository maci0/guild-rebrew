/* clang-format off */
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

void vfs_WriteByte(void*, int);

char d3_WriteSceneObjectCallback(void* node, void* stream)
{
	int saved;

	vfs_WriteByte(stream, 1);
	saved = *(int*) ((char*) node + 0x1f4);
	*(int*) ((char*) node + 0x1f4) = 0;
	d3_WriteSceneNodeTree(stream, node);
	*(int*) ((char*) node + 0x1f4) = saved;
	return 1;
}
