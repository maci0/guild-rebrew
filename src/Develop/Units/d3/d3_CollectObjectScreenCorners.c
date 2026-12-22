#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_mesh.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern float d3_ProjectionMatrix[];

extern void d3_UpdateObjectCameraTransform(int scene, char* data, int flag);
extern void d3_BlendMeshVertices(int device, unsigned int* flags, void* bbox, int mode);
extern void __stdcall D3DXVec3TransformCoord(float* dst, unsigned int* src, void* ctx);
extern void __stdcall D3DXVec3Project(float* dst, unsigned int* src, char* a, float* b, float* c, void* ctx);

/* ADDRESS: GOLDTL 0x00444ff0 */
/* ADDRESS: GOLDDETL 0x0043cd80 */
unsigned char d3_CollectObjectScreenCorners(int sceneObject, int* selectionBounds)
{
	int* selectionBounds_local = selectionBounds;
	char* holder;
	char* model;
	float* verts;
	float* bbox;
	unsigned int* flags;
	unsigned int src[3];
	float view[16];
	float* f;
	int count;
	int index;
	int i;
	int m;
	int j;
	int px;
	int py;
	int idx;
	int off;
	int* sp;
	unsigned int* bp;

	int bound;
	int val;
	int mo;
	int offo;

	if (*(int*) (sceneObject + 0x1ec) == 0) {
		return 1;
	}
	holder = *(char**) (sceneObject + 0x1cc);
	if (holder == 0) {
		return 1;
	}
	model = *(char**) (holder + 0x318);
	if (model == 0) {
		return 1;
	}
	count = *(int*) (model + 0x1e4);
	{
		int* ids;
		int target;
		ids = (int*) ((D3_MESH*) model)->textures;
		sp = ids;
		target = *selectionBounds_local;
		for (index = 0; index < count; index++) {
			if (target == *sp) {
				break;
			}
			sp++;
		}
	}
	if (index >= count) {
		return 1;
	}
	view[14] = 0.0f;
	view[13] = 0.0f;
	view[12] = 0.0f;
	view[11] = 0.0f;
	view[9] = 0.0f;
	view[8] = 0.0f;
	view[7] = 0.0f;
	view[6] = 0.0f;
	view[4] = 0.0f;
	view[3] = 0.0f;
	view[2] = 0.0f;
	view[1] = 0.0f;
	view[15] = 1.0f;
	view[10] = 1.0f;
	view[5] = 1.0f;
	view[0] = 1.0f;
	d3_UpdateObjectCameraTransform(sceneObject, d3_ActiveCamera, 0);
	verts = m_alloc(*(int*) (model + 0x44) * 0x18, "!d3:TransformedPoints");
	if (*(char*) (*(int*) (sceneObject + 0x1cc) + 0x4a0) != 0 && (*(unsigned char*) (model + 0x2a1) & 2) != 0) {
		bbox = m_alloc(*(int*) (model + 0x44) << 5, "!d3int:GetTextureBBoxVertices");
		flags = m_alloc(*(int*) (model + 0x44) << 2, "!d3int:GetTextureBBoxRepeat");
		for (i = 0; i < *(int*) (model + 0x44); i++) {
			flags[i] = 1;
		}
		d3_BlendMeshVertices(*(unsigned int*) (sceneObject + 0x1cc), flags, bbox, 0);
		m_FreeTracked(flags);
		bp = (unsigned int*) bbox + 2;
		f = verts + 3;
		for (i = 0; i < *(int*) (model + 0x44); i++) {
			src[0] = bp[-2];
			src[1] = bp[-1];
			src[2] = bp[0];
			D3DXVec3TransformCoord(f, src, (void*) (*(int*) (sceneObject + 0x1ec) + 0x48));
			f[-3] = d3_ProjectionDist * (flt_1_0 / f[2]) * f[0] + d3_ViewportCenterX;
			f[-2] = d3_ProjectionScaleY * f[1] * (flt_1_0 / f[2]) + d3_ViewportCenterY;
			bp += 8;
			f += 6;
		}
		m_FreeTracked(bbox);
	}
	else {
		f = verts;
		off = 0;
		for (i = 0; *(int*) (model + 0x44) > i; i++) {
			sp = (int*) ((char*) *(int*) (model + 0x27c) + off);
			src[0] = (unsigned int) sp[0];
			src[1] = (unsigned int) sp[1];
			src[2] = (unsigned int) sp[2];
			D3DXVec3Project(
				f,
				src,
				d3_D3DViewport,
				d3_ProjectionMatrix,
				view,
				(void*) (*(int*) (sceneObject + 0x1ec) + 0x48)
			);
			D3DXVec3TransformCoord(f + 3, src, (void*) (*(int*) (sceneObject + 0x1ec) + 0x48));
			off += 12;
			f += 6;
		}
	}
	mo = 0;
	offo = 0;
	for (i = 0; i < *(int*) (model + 0x4c); i++) {
		if (((int*) ((D3_MESH*) model)->faceTextureIndices)[i] == index) {
			*(char*) (selectionBounds_local + 0x21) = 1;
			j = 3;
			m = mo;
			off = offo;
			do {
				idx = *(unsigned short*) ((char*) *(int*) (model + 0x280) + off);
				idx += idx;
				f = verts + idx * 3;
				px = f[0];
				py = f[1];
				bound = selectionBounds_local[0x1a] + selectionBounds_local[0x19];
				if (px + py < bound) {
					selectionBounds_local[0x19] = px;
					selectionBounds_local[0x1a] = py;
					selectionBounds_local[0x11] = *(int*) ((char*) ((D3_MESH*) model)->faceCornerUVs + m);
					selectionBounds_local[0x12] = *(int*) ((char*) ((D3_MESH*) model)->faceCornerUVs + m + 4);
					selectionBounds_local[1] = *(int*) (verts + idx * 3 + 3);
					selectionBounds_local[2] = *(int*) (f + 4);
					selectionBounds_local[3] = *(int*) (f + 5);
				}
				bound = (selectionBounds_local[0x1c] - selectionBounds_local[0x1b]) + d3_ScreenWidth - 1;
				val = (d3_ScreenWidth - px) + py - 1;
				if ((unsigned int) val < (unsigned int) bound) {
					selectionBounds_local[0x1b] = px;
					selectionBounds_local[0x1c] = py;
					selectionBounds_local[0x13] = *(int*) ((char*) ((D3_MESH*) model)->faceCornerUVs + m);
					selectionBounds_local[0x14] = *(int*) ((char*) ((D3_MESH*) model)->faceCornerUVs + m + 4);
					selectionBounds_local[5] = *(int*) (verts + idx * 3 + 3);
					selectionBounds_local[6] = *(int*) (f + 4);
					selectionBounds_local[7] = *(int*) (f + 5);
				}
				bound = (selectionBounds_local[0x1d] - selectionBounds_local[0x1e]) + d3_ScreenHeight - 1;
				val = (d3_ScreenHeight - py) + px - 1;
				if ((unsigned int) bound > (unsigned int) val) {
					selectionBounds_local[0x1d] = px;
					selectionBounds_local[0x1e] = py;
					selectionBounds_local[0x15] = *(int*) ((char*) ((D3_MESH*) model)->faceCornerUVs + m);
					selectionBounds_local[0x16] = *(int*) ((char*) ((D3_MESH*) model)->faceCornerUVs + m + 4);
					selectionBounds_local[9] = *(int*) (verts + idx * 3 + 3);
					selectionBounds_local[10] = *(int*) (f + 4);
					selectionBounds_local[0x0b] = *(int*) (f + 5);
				}
				bound = ((d3_ScreenHeight - selectionBounds_local[0x20]) - selectionBounds_local[0x1f]) +
						d3_ScreenWidth - 2;
				val = ((d3_ScreenHeight - py) - px) + d3_ScreenWidth - 2;
				if ((unsigned int) val < (unsigned int) bound) {
					selectionBounds_local[0x1f] = px;
					selectionBounds_local[0x20] = py;
					selectionBounds_local[0x17] = *(int*) ((char*) ((D3_MESH*) model)->faceCornerUVs + m);
					selectionBounds_local[0x18] = *(int*) ((char*) ((D3_MESH*) model)->faceCornerUVs + m + 4);
					selectionBounds_local[0x0d] = *(int*) (verts + idx * 3 + 3);
					selectionBounds_local[0x0e] = *(int*) (f + 4);
					selectionBounds_local[0x0f] = *(int*) (f + 5);
				}
				off += 2;
				m += 8;
			} while (--j != 0);
		}
		mo += 24;
		offo += 6;
	}
	m_FreeTracked(verts);
	return 1;
}
