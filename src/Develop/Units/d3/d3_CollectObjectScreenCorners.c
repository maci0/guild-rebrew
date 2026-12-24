#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_mesh.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

typedef struct Vec3 {
	float x;
	float y;
	float z;
} Vec3;

/* One blended mesh vertex: position first, 0x20 bytes. */
typedef struct BlendVertex {
	Vec3 pos;
	float rest[5];
} BlendVertex;

typedef struct Mat4 {
	float m[4][4];
} Mat4;

/* Search context of d3_PickObjectSurfaceUV: the four extreme screen corners of one texture. */
typedef struct pick_ctx {
	int texture;     /* 0x00 */
	float pos[4][4]; /* 0x04 */
	float uv[4][2];  /* 0x44 */
	struct {
		int x;
		int y;
	} edge[4];  /* 0x64 */
	char found; /* 0x84 */
} pick_ctx;

extern float d3_ProjectionMatrix[];

extern void d3_UpdateObjectCameraTransform(int scene, char* data, int flag);
extern void d3_BlendMeshVertices(int device, int* flags, void* bbox, int mode);
extern void* __stdcall D3DXVec3TransformCoord(void* dst, void* src, Mat4* m);
extern void* __stdcall D3DXVec3Project(void* dst, void* src, void* vp, Mat4* proj, Mat4* view, Mat4* world);

/* d3dx8math.inl */
__inline static Mat4* D3DXMatrixIdentity(Mat4* out)
{
	out->m[0][1] = out->m[0][2] = out->m[0][3] = out->m[1][0] = out->m[1][2] = out->m[1][3] = out->m[2][0] =
		out->m[2][1] = out->m[2][3] = out->m[3][0] = out->m[3][1] = out->m[3][2] = 0.0f;
	out->m[0][0] = out->m[1][1] = out->m[2][2] = out->m[3][3] = 1.0f;
	return out;
}

/* ADDRESS: GOLDTL 0x00444ff0 */
/* ADDRESS: GOLDDETL 0x0043cd80 */
unsigned char d3_CollectObjectScreenCorners(int sceneObject, int* selectionBounds)
{
	pick_ctx* ctx;
	D3_MESH* mesh;
	float* verts;
	BlendVertex* bbox;
	int* flags;
	Mat4 view;
	float* p;
	double rhw;
	double scale;
	int index;
	int i;
	int j;
	int idx;
	int px;
	int py;
	int val;
	int count;

	ctx = *(pick_ctx**) &selectionBounds;
	if (*(int*) (*(char**) &sceneObject + 0x1ec) != 0 && *(char**) (sceneObject + 0x1cc) != 0) {
		mesh = *(D3_MESH**) (*(char**) (sceneObject + 0x1cc) + 0x318);
		if (mesh != 0) {
			for (index = 0; index < mesh->f_1e4; index++) {
				if (((int*) mesh->textures)[index] == ctx->texture) {
					break;
				}
			}
			if (index < mesh->f_1e4) {
				D3DXMatrixIdentity(&view);
				d3_UpdateObjectCameraTransform(sceneObject, d3_ActiveCamera, 0);
				verts = m_alloc(mesh->vertexCount * 6 * sizeof(float), "!d3:TransformedPoints");
				if (*(char*) (*(int*) (sceneObject + 0x1cc) + 0x4a0) != 0 && (mesh->flags & 2) != 0) {
					bbox = m_alloc(mesh->vertexCount * sizeof(*bbox), "!d3int:GetTextureBBoxVertices");
					flags = m_alloc(mesh->vertexCount * sizeof(int), "!d3int:GetTextureBBoxRepeat");
					for (i = 0; i < mesh->vertexCount; i++) {
						flags[i] = 1;
					}
					d3_BlendMeshVertices(*(int*) (sceneObject + 0x1cc), flags, bbox, 0);
					m_FreeTracked(flags);
					for (i = 0; i < mesh->vertexCount; i++) {
						Vec3 pos = {bbox[i].pos.x, bbox[i].pos.y, bbox[i].pos.z};

						D3DXVec3TransformCoord(
							&((Vec3*) verts)[i * 2 + 1],
							&pos,
							(Mat4*) (*(int*) (sceneObject + 0x1ec) + 0x48)
						);
						rhw = 1.0f / ((Vec3*) verts)[i * 2 + 1].z;
						scale = d3_ProjectionDist * rhw;
						((Vec3*) verts)[i * 2].x = scale * ((Vec3*) verts)[i * 2 + 1].x + d3_ViewportCenterX;
						((Vec3*) verts)[i * 2].y =
							d3_ProjectionScaleY * ((Vec3*) verts)[i * 2 + 1].y * rhw + d3_ViewportCenterY;
					}
					m_FreeTracked(bbox);
				}
				else {
					for (i = 0; i < mesh->vertexCount; i++) {
						Vec3 pos = {
							((Vec3*) mesh->vertexPositions)[i].x,
							((Vec3*) mesh->vertexPositions)[i].y,
							((Vec3*) mesh->vertexPositions)[i].z
						};

						D3DXVec3Project(
							&verts[i * 6],
							&pos,
							d3_D3DViewport,
							(Mat4*) d3_ProjectionMatrix,
							&view,
							(Mat4*) (*(int*) (sceneObject + 0x1ec) + 0x48)
						);
						D3DXVec3TransformCoord(&verts[i * 6 + 3], &pos, (Mat4*) (*(int*) (sceneObject + 0x1ec) + 0x48));
					}
				}
				for (i = 0; i < mesh->triangleCount; i++) {
					if (((int*) mesh->faceTextureIndices)[i] == index) {
						ctx->found = 1;
						for (j = 0; j < 3; j++) {
							idx = ((unsigned short (*)[3]) mesh->triangleIndices)[i][j] * 2;
							p = verts + idx * 3;
							px = p[0];
							py = p[1];
							count = ctx->edge[0].x + ctx->edge[0].y;
							if (px + py < count) {
								ctx->edge[0].x = px;
								ctx->edge[0].y = py;
								ctx->uv[0][0] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][0];
								ctx->uv[0][1] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][1];
								ctx->pos[0][0] = verts[idx * 3 + 3];
								ctx->pos[0][1] = p[4];
								ctx->pos[0][2] = p[5];
							}
							if (py + ((unsigned int) d3_ScreenWidth - 1 - px) <
								selectionBounds[0x1c] + ((unsigned int) d3_ScreenWidth - 1 - selectionBounds[0x1b])) {
								ctx->edge[1].x = px;
								ctx->edge[1].y = py;
								ctx->uv[1][0] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][0];
								ctx->uv[1][1] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][1];
								ctx->pos[1][0] = verts[idx * 3 + 3];
								ctx->pos[1][1] = p[4];
								ctx->pos[1][2] = p[5];
							}
							if (px + ((unsigned int) d3_ScreenHeight - 1 - py) <
								ctx->edge[2].x + ((unsigned int) d3_ScreenHeight - 1 - ctx->edge[2].y)) {
								ctx->edge[2].x = px;
								ctx->edge[2].y = py;
								ctx->uv[2][0] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][0];
								ctx->uv[2][1] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][1];
								ctx->pos[2][0] = verts[idx * 3 + 3];
								ctx->pos[2][1] = p[4];
								ctx->pos[2][2] = p[5];
							}
							if (((unsigned int) d3_ScreenWidth - 1 - px) + ((unsigned int) d3_ScreenHeight - 1 - py) <
								((unsigned int) d3_ScreenWidth - 1 - ctx->edge[3].x) +
									((unsigned int) d3_ScreenHeight - 1 - ctx->edge[3].y)) {
								ctx->edge[3].x = px;
								ctx->edge[3].y = py;
								ctx->uv[3][0] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][0];
								ctx->uv[3][1] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][1];
								ctx->pos[3][0] = verts[idx * 3 + 3];
								ctx->pos[3][1] = p[4];
								ctx->pos[3][2] = p[5];
							}
						}
					}
				}
				m_FreeTracked(verts);
			}
		}
	}
	return 1;
}
