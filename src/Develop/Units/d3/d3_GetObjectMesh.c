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
		if (((D3_MESH*) v1)->originalMesh != 0 && (((D3_MESH*) v1)->flags & 2) != 0 &&
			((D3_MESH*) v1)->blendedMesh == 0) {
			((D3_MESH*) *(char**) (sceneObject + 0x318))->blendedMesh = d3_CreateObjectMesh(v1);
		}
		if (sceneObject[0x4a0] != 0) {
			v1 = *(char**) (sceneObject + 0x318);
			v2 = (char*) ((D3_MESH*) v1)->blendedMesh;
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
	return ((D3_MESH*) *(char**) (sceneObject + 0x318))->originalMesh;
done:
	return r;
}
