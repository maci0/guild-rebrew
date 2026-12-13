#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern float flt_1_0;
extern int d3_ScreenWidth;
extern int d3_ScreenHeight;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float d3_ProjectionMatrix[];

extern void d3_UpdateObjectCameraTransform(int scene, char* data, int flag);
extern void d3_BlendMeshVertices(int device, unsigned int* flags, void* bbox, int mode);
extern void __stdcall D3DXVec3TransformCoordDispatch(float* dst, unsigned int* src, void* ctx);
extern void __stdcall D3DXVec3ProjectDispatch(float* dst, unsigned int* src, char* a, float* b,
	float* c, void* ctx);

/* ADDRESS: GOLDTL 0x00444ff0 */
/* ADDRESS: GOLDDE 0x0043cd80 */
unsigned char d3_CollectObjectScreenCorners(int sceneObject, int* selectionBounds)
{
	char* holder;
	char* model;
	float* verts;
	float* bbox;
	unsigned int* flags;
	unsigned int src[3];
	float view[16];
	float* f;
	int count;
	int total;
	int index;
	int i;
	int m;
	int triB;
	int triI;
	int rem;
	int v;
	float inv;
	float tmp;
	unsigned short idx;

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
	index = 0;
	if (count > 0) {
		int* ids;
		ids = *(int**) (model + 0x284);
		do {
			if (*ids == *selectionBounds) {
				break;
			}
			index++;
			ids++;
		} while (index < count);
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
		i = 0;
		if (*(int*) (model + 0x44) > 0) {
			char* b;
			float* p;
			unsigned int s0;
			unsigned int s1;
			unsigned int s2;
			b = (char*) bbox + 8;
			p = verts + 3;
			do {
				s0 = *(unsigned int*) (b - 8);
				s1 = *(unsigned int*) (b - 4);
				s2 = *(unsigned int*) b;
				src[0] = s0;
				src[1] = s1;
				src[2] = s2;
				D3DXVec3TransformCoordDispatch(p, src, (void*) (*(int*) (sceneObject + 0x1ec) + 0x48));
				inv = flt_1_0 / p[2];
				tmp = d3_ProjectionDist * inv;
				p[-3] = tmp * p[0] + d3_ViewportCenterX;
				tmp = d3_ProjectionScaleY * p[1];
				p[-2] = tmp * inv + d3_ViewportCenterY;
				b += 0x20;
				p += 6;
			} while (++i < *(int*) (model + 0x44));
		}
		m_FreeTracked(bbox);
	}
	else {
		i = 0;
		if (*(int*) (model + 0x44) > 0) {
			float* p;
			int off;
			char* s;
			char* t;
			off = 0;
			p = verts;
			do {
				s = *(char**) (model + 0x27c);
				t = s + off;
				src[0] = *(unsigned int*) t;
				src[1] = *(unsigned int*) (t + 4);
				src[2] = *(unsigned int*) (t + 8);
				D3DXVec3ProjectDispatch(
					p,
					src,
					d3_D3DViewport,
					d3_ProjectionMatrix,
					view,
					(void*) (*(int*) (sceneObject + 0x1ec) + 0x48)
				);
				D3DXVec3TransformCoordDispatch(p + 3, src, (void*) (*(int*) (sceneObject + 0x1ec) + 0x48));
				off += 0xc;
				p += 6;
			} while (++i < *(int*) (model + 0x44));
		}
	}
	for (i = 0, triB = 0, triI = 0; i < *(int*) (model + 0x4c); i++, triB += 0x18, triI += 6) {
		if (*(int*) (*(int*) (model + 0x288) + i * 4) != index) {
			continue;
		}
		*(char*) (selectionBounds + 0x21) = 1;
		m = triB;
		total = triI;
		rem = 3;
		do {
			int px;
			int py;
			idx = *(unsigned short*) (*(int*) (model + 0x280) + total);
			v = idx;
			v += v;
			f = verts + v * 3;
			px = f[0];
			py = f[1];
			if (py + px < selectionBounds[0x1a] + selectionBounds[0x19]) {
				selectionBounds[0x19] = px;
				selectionBounds[0x1a] = py;
				selectionBounds[0x11] = *(int*) (*(int*) (model + 0x28c) + m);
				selectionBounds[0x12] = *(int*) (*(int*) (model + 0x28c) + m + 4);
				selectionBounds[1] = *(int*) (verts + v * 3 + 3);
				selectionBounds[2] = *(int*) (f + 4);
				selectionBounds[3] = *(int*) (f + 5);
			}
			if ((unsigned int) ((d3_ScreenWidth - px + py) - 1) <
				(unsigned int) ((selectionBounds[0x1c] - selectionBounds[0x1b] + d3_ScreenWidth) - 1)) {
				selectionBounds[0x1b] = px;
				selectionBounds[0x1c] = py;
				selectionBounds[0x13] = *(int*) (*(int*) (model + 0x28c) + m);
				selectionBounds[0x14] = *(int*) (*(int*) (model + 0x28c) + m + 4);
				selectionBounds[5] = *(int*) (verts + v * 3 + 3);
				selectionBounds[6] = *(int*) (f + 4);
				selectionBounds[7] = *(int*) (f + 5);
			}
			if ((unsigned int) ((d3_ScreenHeight - py + px) - 1) <
				(unsigned int) ((selectionBounds[0x1d] - selectionBounds[0x1e] + d3_ScreenHeight) - 1)) {
				selectionBounds[0x1d] = px;
				selectionBounds[0x1e] = py;
				selectionBounds[0x15] = *(int*) (*(int*) (model + 0x28c) + m);
				selectionBounds[0x16] = *(int*) (*(int*) (model + 0x28c) + m + 4);
				selectionBounds[9] = *(int*) (verts + v * 3 + 3);
				selectionBounds[10] = *(int*) (f + 4);
				selectionBounds[0x0b] = *(int*) (f + 5);
			}
			if ((unsigned int) (((d3_ScreenHeight - py) - px) + d3_ScreenWidth - 2) <
				(unsigned int) (((d3_ScreenHeight - selectionBounds[0x20]) - selectionBounds[0x1f]) + d3_ScreenWidth - 2
				)) {
				selectionBounds[0x1f] = px;
				selectionBounds[0x20] = py;
				selectionBounds[0x17] = *(int*) (*(int*) (model + 0x28c) + m);
				selectionBounds[0x18] = *(int*) (*(int*) (model + 0x28c) + m + 4);
				selectionBounds[0x0d] = *(int*) (verts + v * 3 + 3);
				selectionBounds[0x0e] = *(int*) (f + 4);
				selectionBounds[0x0f] = *(int*) (f + 5);
			}
			total += 2;
			m += 8;
		} while (--rem != 0);
	}
	m_FreeTracked(verts);
	return 1;
}
