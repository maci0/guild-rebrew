#include "Develop/Units/vfs/vfs.h"

/* ADDRESS: GOLD 0x0044f620 */
/* ADDRESS: GOLDDE 0x0044f650 */
void d3_ReadBgiHeaderValue(void* a, char* b)
{
	vfs_ReadDword(a, b + 4);
}
