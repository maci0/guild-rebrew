/* SIZE 0xc */
typedef struct {
	float x;
	float y;
	float z;
} StockVec3;

/* SIZE 0x10 */
typedef struct {
	float a;
	float b;
	float c;
	float d;
} StockPlane;

/* SIZE 0x18 */
typedef struct {
	StockVec3 pos;
	StockVec3 n;
} StockVertex;

/* SIZE 0x18 */
typedef struct {
	int uv[6];
} StockUv;

/* SIZE 0x38 */
typedef struct {
	StockUv uv;
	int idx[3];
	int mat;
	int tex;
	StockVec3 n;
} StockFace;

/* SIZE 0x70 */
typedef struct {
	char pad0[0x54];
	unsigned char flags;
	char pad55[0x1b];
} StockMaterial;

/* SIZE 0x2a4 */
typedef struct {
	char pad0[0x40];
	StockVertex* verts;
	int nverts;
	StockFace* faces;
	int nfaces;
	char pad50[0x1e4 - 0x50];
	int ntex;
	char pad1e8[0x204 - 0x1e8];
	StockVec3 box[8];
	int f264;
	int f268;
	StockPlane plane;
	char pad27c[8];
	StockMaterial** texmat;
	int* facemat;
	StockUv* uvs;
	char pad290[0x2a1 - 0x290];
	unsigned char flags;
	char pad2a2[2];
} StockObjectData;

#include "Develop/Units/d3/client_scene_resources.h"

void d3_RecalculateObjectBounds(StockObjectData* m);
void d3_RecalculateMeshNormals(StockObjectData* m);
int d3_BuildStockObjectMesh(StockObjectData* m);
void d3_GenerateVertexExpandedMesh(StockObjectData* m);
#include "Develop/Units/m_alloc/m_alloc.h"
StockPlane* __stdcall D3DXPlaneFromPoints(StockPlane* out, StockVec3* a, StockVec3* b, StockVec3* c);
StockPlane* __stdcall D3DXPlaneNormalize(StockPlane* out, StockPlane* in);

#if defined(REBREW_GOLDDETL)
void d3_CalculateMeshNormals(StockObjectData* m);
#define d3_RecalculateMeshNormals d3_CalculateMeshNormals
#endif

/* ADDRESS: GOLDTL 0x0044a770 */
/* ADDRESS: GOLDDETL 0x00440d50 */
void d3_FinalizeStockObjectMesh(StockObjectData* mesh, char recalculateNormals)
{
	StockVec3 planePoints[3];
	int i;
	int j;
	int k;

	d3_RecalculateObjectBounds(mesh);
	if (recalculateNormals) {
		d3_RecalculateMeshNormals(mesh);
	}
	for (i = 0; i < 8; i++) {
		mesh->box[i].x = mesh->verts[mesh->nverts + i].pos.x;
		mesh->box[i].y = mesh->verts[mesh->nverts + i].pos.y;
		mesh->box[i].z = mesh->verts[mesh->nverts + i].pos.z;
	}
	mesh->f264 = d3_BuildStockObjectMesh(mesh);
	mesh->f268 = 0;
	if (mesh->flags & 2) {
		d3_GenerateVertexExpandedMesh(mesh);
	}
	mesh->flags &= ~4;
	for (i = 0; i < mesh->nfaces; i++) {
		if (mesh->faces[i].mat >= 0 && (((StockMaterial*) d3_TextureBank)[mesh->faces[i].mat].flags & 0x10)) {
			for (k = 0; k < 3; k++) {
				planePoints[k].x = mesh->verts[mesh->faces[i].idx[k]].pos.x;
				planePoints[k].y = mesh->verts[mesh->faces[i].idx[k]].pos.y;
				planePoints[k].z = mesh->verts[mesh->faces[i].idx[k]].pos.z;
			}
			D3DXPlaneFromPoints(&mesh->plane, &planePoints[0], &planePoints[1], &planePoints[2]);
			D3DXPlaneNormalize(&mesh->plane, &mesh->plane);
			mesh->flags |= 4;
			break;
		}
	}
	mesh->texmat = m_alloc(mesh->ntex * 4, "d3io:StockObjectTextures");
	for (i = 0; i < mesh->ntex; i++) {
		for (j = 0; j < mesh->nfaces; j++) {
			if (mesh->faces[j].tex == i && mesh->faces[j].mat >= 0) {
				mesh->texmat[i] = &((StockMaterial*) d3_TextureBank)[mesh->faces[j].mat];
				break;
			}
		}
	}
	mesh->facemat = m_alloc(mesh->nfaces * 4, "d3io:StockObjectMaterials");
	mesh->uvs = m_alloc(mesh->nfaces * 24, "d3io:StockObjectUVs");
	for (i = 0; i < mesh->nfaces; i++) {
		mesh->facemat[i] = mesh->faces[i].tex;
		for (k = 0; k < 6; k++) {
			mesh->uvs[i].uv[k] = mesh->faces[i].uv.uv[k];
		}
	}
	m_FreeTracked(mesh->verts);
	mesh->verts = 0;
	m_FreeTracked(mesh->faces);
	mesh->faces = 0;
}
