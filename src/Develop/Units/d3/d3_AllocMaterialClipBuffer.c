#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

typedef struct D3_CLIP_PLANE {
	float x;
	float y;
	float z;
	float distance;
} D3_CLIP_PLANE;

/* SIZE 0x68 */
typedef struct D3_CLIP_PLANE_SET {
	unsigned int count;
	unsigned char owned;
	char pad05[3];
	D3_CLIP_PLANE planes[6];
} D3_CLIP_PLANE_SET;

/* SIZE 0x28 */
typedef struct D3_CLIP_FACE {
	float* vertices[3];
	char pad0c[8];
	char* material;
	char pad18[0x0c];
	unsigned char flags;
	char pad25[3];
} D3_CLIP_FACE;

extern D3_CLIP_PLANE_SET d3_FrustumPlaneSets[64];
extern float d3_ZeroVec4[4];

void d3_CalculateTriangleNormal(float* a, float* b, float* c, float* n);
unsigned char d3_CreateOutline(float** points, unsigned int count, unsigned int* out_count, float*** out_points);

/* Builds the clip planes through the outline of the visible mirror faces that use
 * material, followed by the view frustum planes those faces cross. The caller frees
 * the set. Returns 0 when no usable outline remains. */
/* ADDRESS: GOLD 0x00454bd0 */
/* ADDRESS: GOLDDE 0x00454be0 */
void* d3_AllocMaterialClipBuffer(char* object, char* material)
{
	char* mesh;
	D3_CLIP_FACE* face;
	D3_CLIP_FACE** faces;
	float** points;
	float** unique;
	float** outline;
	D3_CLIP_PLANE_SET* frustum;
	D3_CLIP_PLANE_SET* set;
	unsigned int face_count;
	unsigned int visible_count;
	unsigned int point_count;
	unsigned int unique_count;
	unsigned int outline_count;
	unsigned int i;
	unsigned int k;
	unsigned char clip_mask;
	unsigned char a;
	unsigned char b;
	unsigned char c;

	if (object == 0) {
		return 0;
	}
	mesh = *(char**) (object + 0x1cc);
	if (mesh == 0 || material == 0) {
		return 0;
	}
	face_count = *(unsigned int*) (mesh + 0xc);
	face = *(D3_CLIP_FACE**) (mesh + 4);
	visible_count = 0;
	for (i = 0; i < face_count; i++, face++) {
		if (face->material == material) {
			visible_count++;
		}
	}
	if (visible_count == 0) {
		return 0;
	}
	faces = m_alloc(visible_count * sizeof(*faces), "d3_mir:CrClippingPolys");
	face = *(D3_CLIP_FACE**) (mesh + 4);
	visible_count = 0;
	for (i = 0; i < face_count; i++, face++) {
		if (face->material == material && (face->flags & 0x80)) {
			faces[visible_count++] = face;
		}
	}
	points = m_alloc(visible_count * 6 * sizeof(*points), "d3_mir:CrClippingPoints");
	unique = points + visible_count * 3;
	clip_mask = 0;
	point_count = 0;
	for (i = 0; i < visible_count; i++) {
		a = *((unsigned char*) faces[i]->vertices[0] + 0x4c);
		b = *((unsigned char*) faces[i]->vertices[1] + 0x4c);
		c = *((unsigned char*) faces[i]->vertices[2] + 0x4c);
		if (!(a & b & c & 0x3f)) {
			clip_mask |= (a | b | c) & 0x3f;
			for (k = 0; k < 3; k++) {
				points[point_count++] = faces[i]->vertices[k];
			}
		}
	}
	m_FreeTracked(faces);
	unique_count = 0;
	for (i = 0; i < point_count; i++) {
		for (k = 0; k < point_count; k++) {
			if (unique[k] == 0 || unique[k] == points[i] ||
				CompareVector3WithinTolerance(unique[k], points[i], 0.001f)) {
				break;
			}
		}
		if (k < point_count && unique[k] == 0) {
			unique[k] = points[i];
			unique_count++;
		}
	}
	if (unique_count < 3) {
		m_FreeTracked(points);
		return 0;
	}
	if (!d3_CreateOutline(unique, unique_count, &outline_count, &outline)) {
		m_FreeTracked(points);
		return 0;
	}
	if (outline_count < 6) {
		m_FreeTracked(outline);
		m_FreeTracked(points);
		return 0;
	}
	m_FreeTracked(points);
	outline_count >>= 1;
	frustum = &d3_FrustumPlaneSets[clip_mask & 0x3f];
	set = m_alloc((frustum->count + outline_count) * sizeof(D3_CLIP_PLANE) + 8, "d3_mir:CrClippingPlanesFinal");
	set->count = frustum->count + outline_count;
	set->owned = 1;
	for (i = 0; i < outline_count; i++) {
		d3_CalculateTriangleNormal(d3_ZeroVec4, outline[i * 2], outline[i * 2 + 1], &set->planes[i].x);
		set->planes[i].distance =
			-(set->planes[i].x * outline[i * 2][0] + outline[i * 2][1] * set->planes[i].y +
			  outline[i * 2][2] * set->planes[i].z);
	}
	m_FreeTracked(outline);
	memcpy(&set->planes[outline_count], frustum->planes, frustum->count * sizeof(D3_CLIP_PLANE));
	return set;
}
