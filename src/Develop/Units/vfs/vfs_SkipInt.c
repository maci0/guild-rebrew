/* vfs_SkipInt -- vfs_ReadDword(arg, &x) with x=0. */

#include "Develop/Units/vfs/vfs.h"

/* ADDRESS: GOLDDE 0x0044f010 */
void vfs_SkipInt(void* a)
{
	int x;
	x = 0;
	vfs_ReadDword(a, &x);
}
