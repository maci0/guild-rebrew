#include "Develop/Units/d3/d3_object.h"

extern float g_fc5338;

typedef struct D3_MIRROR_PLANE {
	float x;
	float y;
	float z;
	float distance;
} D3_MIRROR_PLANE;

typedef struct D3_CLIP_PLANE_SET {
	unsigned int count;
	unsigned char owned;
	char pad05[3];
	D3_MIRROR_PLANE planes[1];
} D3_CLIP_PLANE_SET;

/* SIZE 0x50 */
typedef struct D3_BOX_VERTEX {
	float x;
	float y;
	float z;
	char pad0c[0x44];
} D3_BOX_VERTEX;

typedef struct D3_VEC4 {
	float x;
	float y;
	float z;
	float w;
} D3_VEC4;

/* Reflects the object's bounding box in the mirror plane of context and tests it
 * against the mirror's clip planes. A visible box widens the frame depth range. */
/* ADDRESS: GOLD 0x00454f60 */
/* ADDRESS: GOLDDE 0x00454f70 */
unsigned char d3_IsMirroredObjectVisible(char* object, char* context)
{
	char* mesh;
	char* model;
	D3_CLIP_PLANE_SET* clip;
	D3_BOX_VERTEX* box;
	D3_MIRROR_PLANE* plane;
	float offset;
	unsigned int i;
	unsigned int k;
	D3_VEC4 corners[8];

	if (object == 0) {
		return 0;
	}
	mesh = *(char**) (object + 0x1cc);
	if (mesh == 0) {
		return 0;
	}
	model = *(char**) (mesh + 0x10);
	if (model == 0 || context == 0) {
		return 0;
	}
	clip = *(D3_CLIP_PLANE_SET**) (context + 8);
	if (clip == 0) {
		return 0;
	}
	if (object[0x210] & 0x10) {
		box =
			(*(D3_BOX_VERTEX *
			   (**) (char*, char*, char*) )(model + 0x1f4))(object, mesh, *(char**) (object + 0x1ec) + 0x48);
	}
	else {
		box = *(D3_BOX_VERTEX**) mesh + *(int*) (mesh + 8);
	}
	plane = (D3_MIRROR_PLANE*) (context + 0x18);
	for (i = 0; i < 8; i++, box++) {
		offset = (plane->x * box->x + box->y * plane->y + plane->z * box->z - plane->distance) * -2.0f;
		corners[i].x = offset * plane->x + box->x;
		corners[i].y = offset * plane->y + box->y;
		corners[i].z = offset * plane->z + box->z;
	}
	for (i = 0; i < clip->count; i++) {
		for (k = 0; k < 8; k++) {
			if (clip->planes[i].y * corners[k].y + corners[k].x * clip->planes[i].x +
					corners[k].z * clip->planes[i].z >=
				clip->planes[i].distance) {
				break;
			}
		}
		if (k >= 8) {
			return 0;
		}
	}
	for (i = 0; i < 8; i++) {
		d3_FrameMinDepth = corners[i].z > d3_FrameMinDepth ? d3_FrameMinDepth : corners[i].z;
		g_fc5338 = corners[i].z < g_fc5338 ? g_fc5338 : corners[i].z;
	}
	return 1;
}
