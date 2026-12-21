/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
/* clang-format on */

void d3_BuildViewMatrix(char*, char*, int, float*);

/* Inferred name: view-space normals in native 0x50-byte vertex records. */
/* ADDRESS: GOLD 0x004598c0 */
/* ADDRESS: GOLDDE 0x004598d0 */
void d3_TransformMeshNormalsToView(char* object, char* mesh)
{
	float matrix[16];
	char* vertex;
	float* source;
	int i;

	d3_BuildViewMatrix(object, (*(unsigned char*) (object + 0x210) & 0x80) ? 0 : d3_ActiveCamera, 0, matrix);
	vertex = *(char**) mesh;
	for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
		source = *(float**) (vertex + 0x48);
		*(float*) (vertex + 0x20) = matrix[0] * source[3] + matrix[4] * source[4] + matrix[8] * source[5];
		*(float*) (vertex + 0x24) = matrix[1] * source[3] + matrix[5] * source[4] + matrix[9] * source[5];
		*(float*) (vertex + 0x28) = matrix[2] * source[3] + matrix[6] * source[4] + matrix[10] * source[5];
	}
}
