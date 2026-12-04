// vfs_SkipInt — vfs_ReadDword(arg, &x) with x=0.

#include "Develop/Units/vfs/vfs.h"

void __cdecl vfs_SkipInt(void* a)
{
	int x;
	x = 0;
	vfs_ReadDword(a, &x);
}
