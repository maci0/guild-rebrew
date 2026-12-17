#include "Develop/Units/d3/d3_mesh.h"

void* d3_CreateObjectMesh(char* e);
void d3_BlendMeshVertices(char* a0, int* a1, int a2, int* a3);

/* ADDRESS: GOLDTL 0x00436930 */
/* ADDRESS: GOLDDETL 0x0042fe50 */
void* d3_GetObjectMesh(char* sceneObject, int* out)
{
	char* mesh_layout;
	char* blended_mesh;
	void* r;
	int buf;

	r = 0;
	if (out != 0) {
		*out = 0;
	}
	if (sceneObject == 0) {
		goto done;
	}
	mesh_layout = *(char**) (sceneObject + 0x318);
	if (mesh_layout == 0) {
		goto done;
	}
	if (sceneObject[0x4a0] != 0) {
		if (((D3_MESH*) mesh_layout)->originalMesh != 0 && (((D3_MESH*) mesh_layout)->flags & 2) != 0 &&
			((D3_MESH*) mesh_layout)->blendedMesh == 0) {
			((D3_MESH*) *(char**) (sceneObject + 0x318))->blendedMesh = d3_CreateObjectMesh(mesh_layout);
		}
		if (sceneObject[0x4a0] != 0) {
			mesh_layout = *(char**) (sceneObject + 0x318);
			blended_mesh = (char*) ((D3_MESH*) mesh_layout)->blendedMesh;
			if (blended_mesh != 0) {
				if (((int(__stdcall*)(void*, int, void**)) *
					 (void**) (*(int*) blended_mesh + 0x38))(blended_mesh, 0x2000, (void**) &buf) >= 0) {
					d3_BlendMeshVertices(sceneObject, (int*) ((D3_MESH*) mesh_layout)->cellVertexCounts, buf, out);
					((void(__stdcall*)(void*)) * (void**) (*(int*) blended_mesh + 0x3c))(blended_mesh);
				}
				r = blended_mesh;
				goto done;
			}
		}
	}
	return ((D3_MESH*) *(char**) (sceneObject + 0x318))->originalMesh;
done:
	return r;
}
