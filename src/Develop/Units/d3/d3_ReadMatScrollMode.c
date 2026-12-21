#include "Develop/Units/vfs/vfs.h"
typedef struct {
	char pad00[0xc8];
	char scroll_mode;
	char padc9[0xe0 - 0xc9];
} D3_BIN_MAT_SCROLL_REC;
/* SIZE 0xe0 */

typedef struct {
	int pad00[2];
	int material_index;
	int pad0c;
	D3_BIN_MAT_SCROLL_REC* materials;
} D3_BIN_MAT_SCROLL_CTX;
/* SIZE 0x14 */

/* ADDRESS: GOLD 0x0044f270 */
/* ADDRESS: GOLDTL 0x0044dba0 */
/* ADDRESS: GOLDDETL 0x004438e0 */
/* ADDRESS: GOLDDE 0x0044f2d0 */
void d3_ReadMatScrollMode(void* stream, D3_BIN_MAT_SCROLL_CTX* ctx)
{
	vfs_ReadByte(stream, &ctx->materials[ctx->material_index].scroll_mode);
}
