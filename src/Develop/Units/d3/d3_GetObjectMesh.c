#include "Develop/Units/d3/d3_mesh.h"

typedef struct D3_MESH_INTERFACE D3_MESH_INTERFACE;

typedef struct {
	void* methods[14];
	long(__stdcall* LockVertexBuffer)(D3_MESH_INTERFACE* mesh, int flags, void** data); /* 0x38 */
	long(__stdcall* UnlockVertexBuffer)(D3_MESH_INTERFACE* mesh);                       /* 0x3c */
} D3_MESH_VERTEX_METHODS;

struct D3_MESH_INTERFACE {
	D3_MESH_VERTEX_METHODS* methods;
};

#define OBJECT_MESH(object) (*(D3_MESH**) ((object) + 0x318))

void* d3_CreateObjectMesh(char* e);
void d3_BlendMeshVertices(char* a0, int* a1, int a2, int* a3);

/* Returns the mesh to draw: the blended copy when the object is morphed, else the original. */
/* ADDRESS: GOLDTL 0x00436930 */
/* ADDRESS: GOLDDETL 0x0042fe50 */
void* d3_GetObjectMesh(char* sceneObject, int* out)
{
	D3_MESH* mesh;
	D3_MESH_INTERFACE* result;
	int vertices;

	result = 0;
	if (out != 0) {
		*out = 0;
	}
	if (sceneObject == 0) {
		goto done;
	}
	mesh = OBJECT_MESH(sceneObject);
	if (mesh == 0) {
		goto done;
	}
	if (sceneObject[0x4a0] != 0) {
		if (mesh->originalMesh != 0 && (mesh->flags & 2) != 0 && mesh->blendedMesh == 0) {
			OBJECT_MESH(sceneObject)->blendedMesh = d3_CreateObjectMesh((char*) mesh);
		}
		if (sceneObject[0x4a0] != 0) {
			if (OBJECT_MESH(sceneObject)->blendedMesh != 0) {
				mesh = OBJECT_MESH(sceneObject);
				result = (D3_MESH_INTERFACE*) mesh->blendedMesh;
				if (result->methods->LockVertexBuffer(result, 0x2000, (void**) &vertices) >= 0) {
					d3_BlendMeshVertices(sceneObject, (int*) mesh->cellVertexCounts, vertices, out);
					result->methods->UnlockVertexBuffer(result);
				}
				goto done;
			}
		}
	}
	result = (D3_MESH_INTERFACE*) OBJECT_MESH(sceneObject)->originalMesh;
done:
	return result;
}
