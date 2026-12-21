#include "Develop/Units/vfs/vfs.h"
typedef struct {
	char pad00[0xc0];
	char alpha_type;
	char padc1[0xe0 - 0xc1];
} D3_BIN_MAT_ALPHA_REC;
/* SIZE 0xe0 */

typedef struct {
	int pad00[2];
	int material_index;
	int pad0c;
	D3_BIN_MAT_ALPHA_REC* materials;
} D3_BIN_MAT_ALPHA_CTX;
/* SIZE 0x14 */

/* ADDRESS: GOLD 0x0044f100 */
/* ADDRESS: GOLDTL 0x0044da30 */
/* ADDRESS: GOLDDETL 0x00443770 */
/* ADDRESS: GOLDDE 0x0044f160 */
void d3_ReadMatAlphaType(void* stream, D3_BIN_MAT_ALPHA_CTX* ctx)
{
	vfs_ReadByte(stream, &ctx->materials[ctx->material_index].alpha_type);
}
