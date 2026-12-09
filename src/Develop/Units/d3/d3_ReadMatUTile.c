#include "Develop/Units/vfs/vfs.h"

/* ADDRESS: GOLD 0x0044f2d0 */
/* ADDRESS: GOLDTL 0x0044dc00 */
/* ADDRESS: GOLDDE 0x00443940 */
int d3_ReadMatUTile(int a, int* b)
{
	return vfs_ReadDword((void*) a, (void*) (b[2] * 224 + b[4] + 0xcc));
}
