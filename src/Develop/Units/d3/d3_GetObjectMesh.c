#include "Develop/Units/d3/d3_mesh.h"

void* d3_CreateObjectMesh(char* e);
void d3_BlendMeshVertices(char* a0, int* a1, int a2, int* a3);

/* ADDRESS: GOLDTL 0x00436930 */
/* ADDRESS: GOLDDE 0x0042fe50 */
void* d3_GetObjectMesh(char* sceneObject, int* out)
{
	char* v1;
	char* v2;
	void* r;
	int buf;

	r = 0;
	if (out != 0) {
		*out = 0;
	}
	if (sceneObject == 0) {
		goto done;
	}
	v1 = *(char**) (sceneObject + 0x318);
	if (v1 == 0) {
		goto done;
	}
	if (sceneObject[0x4a0] != 0) {
		if (*(int*) (v1 + 0x264) != 0 && (*(unsigned char*) (v1 + 0x2a1) & 2) != 0 && *(int*) (v1 + 0x268) == 0) {
			*(int*) (*(int*) (sceneObject + 0x318) + 0x268) = (int) d3_CreateObjectMesh(v1);
		}
		if (sceneObject[0x4a0] != 0) {
			v1 = *(char**) (sceneObject + 0x318);
			v2 = *(char**) (v1 + 0x268);
			if (v2 != 0) {
				if (((int(__stdcall*)(void*, int, void**)) * (void**) (*(int*) v2 + 0x38))(v2, 0x2000, (void**) &buf) >=
					0) {
					d3_BlendMeshVertices(sceneObject, (int*) ((D3_MESH*) v1)->cellVertexCounts, buf, out);
					((void(__stdcall*)(void*)) * (void**) (*(int*) v2 + 0x3c))(v2);
				}
				r = v2;
				goto done;
			}
		}
	}
	return *(void**) (*(int*) (sceneObject + 0x318) + 0x264);
done:
	return r;
}
