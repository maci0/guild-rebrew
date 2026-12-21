/* SIZE 0x18 */
/* clang-format off */
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */
typedef struct Vert {
	float x;
	float y;
	float z;
	float rest[3];
} Vert;

/* ADDRESS: GOLDDETL 0x00443d10 */
/* ADDRESS: GOLDDE 0x0044f700 */
void d3_ReadMeshVertices(void* r, char* o)
{
	int i;

	for (i = 0; i < *(int*) (o + 0x24); i++) {
		vfs_ReadDword(r, &(*(Vert**) (o + 0x30))[*(int*) (o + 0x28)].x);
		vfs_ReadDword(r, &(*(Vert**) (o + 0x30))[*(int*) (o + 0x28)].y);
		vfs_ReadDword(r, &(*(Vert**) (o + 0x30))[*(int*) (o + 0x28)].z);
		(*(int*) (o + 0x28))++;
	}
}
