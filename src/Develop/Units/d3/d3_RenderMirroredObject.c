/* clang-format off */
#include <string.h>
#include "Develop/Units/d3/client_scene_resources.h"
/* clang-format on */

void* m_alloc(int size, char* tag);
void m_FreeTracked(void* block);
unsigned char d3_IsMirroredObjectVisible(char* object, unsigned int resource);

extern unsigned int d3_CurrentTick;
extern float flt_1em7;
extern char* g_633448;
extern int* g_fc2dc8;
extern int g_fc2dcc;
extern float g_fc5338;
extern int g_fe73f8;

/* SIZE 0x28 */
typedef struct {
	char* vertices[3];
	int material;
	int* indices;
	SCENE_RESOURCE* resource;
	char pad18[0x0e];
	unsigned char flags;
	char pad27;
} D3_MIRROR_FACE;

/* Inferred: draws one object in the mirror plane described by context. */
/* ADDRESS: GOLD 0x004550d0 */
/* ADDRESS: GOLDDE 0x004550e0 */
char d3_RenderMirroredObject(char* object, char* context)
{
	char* mesh;
	char* bounds;
	char* source;
	char* target;
	D3_MIRROR_FACE* face;
	SCENE_RESOURCE* mirror_resource;
	SCENE_RESOURCE* resource;
	char *a, *b, *c;
	unsigned char refresh;
	int count;
	int size;
	int i;
	int k;

	mesh = *(char**) (object + 0x1cc);
	if (mesh == 0 || object == g_633448) {
		return 1;
	}
	object[0x211] ^= ((d3_IsMirroredObjectVisible(object, (unsigned int) context) << 6) ^ object[0x211]) & 0x40;
	if (!(object[0x211] & 0x40)) {
		return 1;
	}
	refresh = (context[0x28] & 2) || (object[0x210] & 8);
	if (*(char**) (*(char**) (object + 0x1ec) + 0x968) != mesh) {
		if (*(char**) (*(char**) (object + 0x1ec) + 0x968) != 0) {
			m_FreeTracked(*(void**) (*(char**) (object + 0x1ec) + 0x960));
			*(void**) (*(char**) (object + 0x1ec) + 0x960) = 0;
			m_FreeTracked(*(void**) (*(char**) (object + 0x1ec) + 0x964));
			*(void**) (*(char**) (object + 0x1ec) + 0x964) = 0;
		}
		*(char**) (*(char**) (object + 0x1ec) + 0x968) = mesh;
		target = m_alloc(*(int*) (mesh + 8) * 0x50, "d3_mir:MirroredPoints");
		*(char**) (*(char**) (object + 0x1ec) + 0x960) = target;
		target = m_alloc(*(int*) (mesh + 0xc) * 0x28, "d3_mir:MirroredPolys");
		*(char**) (*(char**) (object + 0x1ec) + 0x964) = target;
		size = *(int*) (mesh + 0xc) * 0x28;
		memcpy(*(void**) (*(char**) (object + 0x1ec) + 0x964), *(void**) (mesh + 4), size);
		face = *(D3_MIRROR_FACE**) (*(char**) (object + 0x1ec) + 0x964);
		for (i = 0; i < *(int*) (mesh + 0xc); i++, face++) {
			for (k = 0; k < 3; k++) {
				face->vertices[k] = *(char**) (*(char**) (object + 0x1ec) + 0x960) + face->indices[6 + k] * 0x50;
			}
		}
		refresh = 1;
	}
	if ((object[0x210] & 0x10) || ((*(char**) (object + 0x1ec))[0x96d] & 0x40)) {
		(*(void (**)(char*, char*, char*))(*(char**) (mesh + 0x10) + 0x1f0))(
			object,
			mesh,
			*(char**) (object + 0x1ec) + 0x48
		);
		object[0x210] &= 0xef;
		refresh = 1;
	}
	if (refresh) {
		size = *(int*) (mesh + 8) * 0x50;
		memcpy(*(void**) (*(char**) (object + 0x1ec) + 0x960), *(void**) mesh, size);
		(*(void (**)(char*, int, int))(context + 0x14))(
			*(char**) (*(char**) (object + 0x1ec) + 0x960),
			*(int*) (mesh + 8),
			0
		);
	}
	else {
		bounds = *(char**) (object + 0x1ec);
		target = *(char**) (bounds + 0x960);
		source = *(char**) mesh;
		for (i = *(int*) (mesh + 8); i > 0; i--) {
			*(int*) (target + 0x40) = *(int*) (source + 0x40);
			if (!(*(float*) (target + 8) < g_fc5338)) {
				g_fc5338 = *(float*) (target + 8);
			}
			source += 0x50;
			target += 0x50;
		}
	}
	count = g_fe73f8 - g_fc2dcc;
	if (*(int*) (mesh + 0xc) < count) {
		count = *(int*) (mesh + 0xc);
	}
	mirror_resource = *(SCENE_RESOURCE**) (context + 0xc);
	face = *(D3_MIRROR_FACE**) (*(char**) (object + 0x1ec) + 0x964);
	for (; count > 0; count--, face++) {
		a = face->vertices[0];
		b = face->vertices[1];
		c = face->vertices[2];
		resource = face->resource;
		if (resource == mirror_resource) {
			continue;
		}
		if (!(*(float*) (a + 0x1c) < flt_1em7) && !(*(float*) (b + 0x1c) < flt_1em7) &&
			!(*(float*) (c + 0x1c) < flt_1em7)) {
			continue;
		}
		if (!(face->flags & 4) &&
			!((*(float*) (a + 0x14) - *(float*) (b + 0x14)) * (*(float*) (a + 0x10) - *(float*) (c + 0x10)) >
			  (*(float*) (a + 0x10) - *(float*) (b + 0x10)) * (*(float*) (a + 0x14) - *(float*) (c + 0x14)))) {
			continue;
		}
		g_fc2dc8[1] = (int) face;
		if (resource) {
			*g_fc2dc8 = resource - d3_TextureBank + 1;
			*(unsigned int*) &resource->pad54[0] = d3_CurrentTick;
		}
		else {
			*g_fc2dc8 = 0;
		}
		face->material = *(int*) (context + 8);
		g_fc2dc8 += 2;
		g_fc2dcc++;
	}
	return 1;
}
