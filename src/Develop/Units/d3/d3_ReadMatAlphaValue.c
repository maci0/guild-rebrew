#include "Develop/Units/vfs/vfs.h"
typedef struct {
	int f0;
	int f4;
	int material_index;
	int fc;
	int materials;
} D3_BIN_MAT_ALPHA_VAL_CTX;

/* ADDRESS: GOLD 0x0044f130 */
/* ADDRESS: GOLDTL 0x0044da60 */
/* ADDRESS: GOLDDETL 0x004437a0 */
/* ADDRESS: GOLDDE 0x0044f190 */
int d3_ReadMatAlphaValue(void* stream, D3_BIN_MAT_ALPHA_VAL_CTX* material_context)
{
	return vfs_ReadByte(
		stream,
		(void*) (((material_context->material_index * 7) << 5) + material_context->materials + 0xc1)
	);
}
