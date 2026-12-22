#include "Develop/Units/vfs/vfs.h"

/* ADDRESS: GOLD 0x0044f2d0 */
/* ADDRESS: GOLDTL 0x0044dc00 */
/* ADDRESS: GOLDDETL 0x00443940 */
/* ADDRESS: GOLDDE 0x0044f330 */
int d3_ReadMatUTile(int stream, int* material_context)
{
	return vfs_ReadDword((void*) stream, (void*) (material_context[2] * 224 + material_context[4] + 0xcc));
}
