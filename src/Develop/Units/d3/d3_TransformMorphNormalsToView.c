#include "Develop/Units/d3/d3_camera.h"

/* SIZE 0x50 */
typedef struct D3_LIT_VERTEX {
	char pad00[0x20];
	float nx;
	float ny;
	float nz;
	char pad2c[0x24];
} D3_LIT_VERTEX;

void d3_BuildViewMatrix(char* source, char* view, int flags, float* out);

/* Writes the view-space vertex normals of mesh from the packed normals of morph_frame,
 * or through the model's own routine when there is no morph frame. */
/* ADDRESS: GOLD 0x00459970 */
/* ADDRESS: GOLDDE 0x00459980 */
void d3_TransformMorphNormalsToView(char* object, char* mesh, char* morph_frame)
{
	D3_LIT_VERTEX* vertex;
	float x;
	float y;
	float z;
	int i;
	float m[16];

	if (morph_frame == 0) {
		(*(void (**)(char*, char*))(*(char**) (mesh + 0x10) + 0x1ec))(object, mesh);
		return;
	}
	d3_BuildViewMatrix(object, (object[0x210] & 0x80) ? 0 : d3_ActiveCamera, 1, m);
	vertex = *(D3_LIT_VERTEX**) mesh;
	for (i = 0; i < *(int*) (mesh + 8); i++) {
		x = ((*(unsigned char**) (morph_frame + 0xb8))[3 * i] - 128.0f) * (1.0f / 127.5f);
		y = ((*(unsigned char**) (morph_frame + 0xb8))[3 * i + 1] - 128.0f) * (1.0f / 127.5f);
		z = ((*(unsigned char**) (morph_frame + 0xb8))[3 * i + 2] - 128.0f) * (1.0f / 127.5f);
		vertex->nx = x * m[0] + y * m[4] + z * m[8];
		vertex->ny = x * m[1] + y * m[5] + z * m[9];
		vertex->nz = x * m[2] + y * m[6] + z * m[10];
		vertex++;
	}
}
