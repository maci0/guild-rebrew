#include "Develop/Units/vfs/vfs.h"
typedef struct {
	char pad0000[0xc9];
	char scroll_y;
	char pad00ca[0xe0 - 0xca];
} D3_MAT_CHUNK_REC;
/* SIZE 0xe0 */

typedef struct {
	int pad000;
	int pad004;
	int material_index;
	int pad00c;
	D3_MAT_CHUNK_REC* materials;
} D3_MAT_CHUNK_CTX;
/* SIZE 0x14 */

/* ADDRESS: GOLD 0x0044f2a0 */
/* ADDRESS: GOLDTL 0x0044dbd0 */
/* ADDRESS: GOLDDETL 0x00443910 */
/* ADDRESS: GOLDDE 0x0044f300 */
int d3_ReadMatScrollY(void* stream, D3_MAT_CHUNK_CTX* c)
{
	return vfs_ReadByte(stream, &c->materials[c->material_index].scroll_y);
}
