#include "Develop/Units/vfs/vfs.h"
typedef struct D3_MAT_V_TILE_CTX D3_MAT_V_TILE_CTX;

struct D3_MAT_V_TILE_CTX {
	int f0;
	int f4;
	int material_index;
	int f12;
	char* materials;
};

/* ADDRESS: GOLD 0x0044f300 */
/* ADDRESS: GOLDTL 0x0044dc30 */
/* ADDRESS: GOLDDETL 0x00443970 */
/* ADDRESS: GOLDDE 0x0044f360 */
int d3_ReadMatVTile(void* stream, D3_MAT_V_TILE_CTX* ctx)
{
	return vfs_ReadDword(stream, ctx->materials + ctx->material_index * 224 + 0xd0);
}
