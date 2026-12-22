#include "Develop/Units/vfs/vfs.h"

/* ADDRESS: GOLD 0x0044f330 */
/* ADDRESS: GOLDTL 0x0044dc60 */
/* ADDRESS: GOLDDETL 0x004439a0 */
/* ADDRESS: GOLDDE 0x0044f390 */
int d3_ReadMatUOffset(int stream, char* material_context)
{
	return vfs_ReadDword(
		(void*) stream,
		(void*) (*(int*) (material_context + 8) * 224 + *(int*) (material_context + 0x10) + 0xd4)
	);
}
