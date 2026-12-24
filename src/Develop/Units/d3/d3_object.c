#include "d3_object.h"

#include "../m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_sorted_triangles.h"
#include "d3_camera.h"
#include "d3_float_to_int.h"
extern char d3_ClipVertices[];
extern unsigned int d3_ClipInputCount;
extern unsigned int d3_ClipOutputCount;

typedef struct D3_RELEASE_COL {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} D3_RELEASE_COL;

typedef struct D3_RELEASE_SLOT {
	char* name;
	int rest[30];
} D3_RELEASE_SLOT;

typedef void (*D3_MODEL_RELEASE_FN)(char*);

void d3_ChangeObjectTransparency(int, char*, D3_RELEASE_COL);
void d3_ReleaseObjectResources(char*);

/* Offsets in the drawing data of an object part and in its mesh. */
#ifdef REBREW_GOLD
#define PART_MESH 0x10
#define PART_TEXTURES 0x14
#define PART_MATERIAL 0x18
#define PART_ANIMS 0x84
#define PART_ALPHA 0x190
#define MESH_TEXTURE_COUNT 0x1e0
#define MESH_RELEASE 0x1e8
#else
#define PART_MESH 0x318
#define PART_TEXTURES 0x31c
#define PART_MATERIAL 0x320
#define PART_ANIMS 0x390
#define PART_ALPHA 0x49c
#define MESH_TEXTURE_COUNT 0x1e4
#define MESH_RELEASE 0x1ec
#endif

#ifdef REBREW_GOLD
int d3_DisposeObject(int);
int d3_ClipVertexList(unsigned int*);
#else
void d3_DisposeObject(char*);
#endif

#ifdef REBREW_GOLD
typedef struct D3_CLIP_VERTEX {
	float x;
	float y;
	float z;
	float w;
	char pad10[0x1c];
	float f2c;
	char pad30[0x10];
	unsigned char b40;
	unsigned char b41;
	unsigned char b42;
	unsigned char b43;
	char pad44[0xb];
	unsigned char b4f;
} D3_CLIP_VERTEX;

/* Clips the vertex list in the first list buffer against the planes of a0
 * (Sutherland-Hodgman), alternating the two list buffers at 0xfc4c60. */
/* ADDRESS: GOLD 0x00439c90 */
/* ADDRESS: GOLDDE 0x00439c90 */
int d3_ClipVertexList(unsigned int* a0)
{
	float t;
	unsigned int k;
	float* pl;
	D3_CLIP_VERTEX* tmp;
	D3_CLIP_VERTEX** cur;
	D3_CLIP_VERTEX** out;
	D3_CLIP_VERTEX* v;
	D3_CLIP_VERTEX* n;
	unsigned int pi;
	float dn;
	float delta[4];
	float alpha_delta;
	int inside;
	int next_inside;
	int channel;
	int* r1;
	int* r2;
	int* r3;
	int* r4;
	int* r5;
	float dc;

	*(int*) &d3_ClipOutputCount = 0;
	if (((unsigned int) a0 + 8 | *a0 | (unsigned int) a0) == 0) {
		return 0;
	}
	tmp = (D3_CLIP_VERTEX*) d3_ClipVertices;
	pi = 0;
	if (pi < *a0) {
		pl = (float*) &a0[3];
		do {
			*(int*) &d3_ClipOutputCount = 0;
			cur = (D3_CLIP_VERTEX**) ((pi & 1) * 0x200 + ((int) d3_ClipVertexLists));
			v = cur[0];
			dc = v->z * pl[1] + v->y * pl[0] + v->x * pl[-1];
			cur[*(int*) &d3_ClipInputCount] = v;
			out = (D3_CLIP_VERTEX**) (((pi - 1) & 1) * 0x200 + ((int) d3_ClipVertexLists));
			inside = dc >= pl[2];
			k = 0;
			if (k < d3_ClipInputCount) {
				do {
					v = cur[0];
					n = cur[1];
					dn = (n->y) * pl[0] + (n->x * (pl[-1]) + (n->z) * pl[1]);
					next_inside = dn >= pl[2] ? 1 : 0;
					if (inside) {
						*out++ = v;
						*(int*) &d3_ClipOutputCount = *(int*) &d3_ClipOutputCount + 1;
					}
					if (inside != next_inside) {
						t = (pl[2] - dc) / (dn - dc);
						delta[0] = (n->x) - (v->x);
						delta[1] = (n->y) - v->y;
						delta[2] = (n->z) - (v->z);
						delta[3] = (n->w) - (v->w);
						tmp->x = delta[0] * t + v->x;
						tmp->y = delta[1] * t + v->y;
						tmp->z = delta[2] * t + v->z;
						tmp->w = delta[3] * t + v->w;
						tmp->f2c = (n->f2c - v->f2c) * t + v->f2c;
						delta[0] = (float) ((int) n->b40 - (int) v->b40);
						delta[1] = (float) ((int) n->b41 - (int) v->b41);
						delta[2] = (float) ((int) n->b42 - (int) v->b42);
						delta[3] = (float) ((int) n->b43 - (int) v->b43);
						alpha_delta = (float) ((int) n->b4f - (int) v->b4f);
						r1 = &channel;
						d3_FloatToInt(r1, delta[0] * t + v->b40);
						tmp->b40 = (unsigned char) channel;
						r2 = &channel;
						d3_FloatToInt(r2, delta[1] * t + v->b41);
						tmp->b41 = (unsigned char) channel;
						r3 = &channel;
						d3_FloatToInt(r3, delta[2] * t + v->b42);
						tmp->b42 = (unsigned char) channel;
						r4 = &channel;
						d3_FloatToInt(r4, delta[3] * t + v->b43);
						tmp->b43 = (unsigned char) channel;
						r5 = &channel;
						d3_FloatToInt(r5, alpha_delta * t + v->b4f);
						tmp->b4f = (unsigned char) channel;
						*out++ = tmp;
						*(int*) &d3_ClipOutputCount = *(int*) &d3_ClipOutputCount + 1;
						tmp++;
					}
					dc = dn;
					inside = next_inside;
					k++;
					cur++;
				} while (k < d3_ClipInputCount);
			}
			*(int*) &d3_ClipInputCount = *(int*) &d3_ClipOutputCount;
			pi++;
			pl += 4;
		} while (pi < *a0);
	}
	return ((pi & 1) * 0x200 + ((int) d3_ClipVertexLists));
}
#endif

/* Inferred name and placement; this removes a list node, not its hierarchy. */
/* ADDRESS: GOLDDETL 0x00432a40 */
/* ADDRESS: GOLDDE 0x0043cab0 */
void d3_RemoveObjectFromList(D3_OBJECT* object)
{
	switch (object->art) {
	case 3:
		if (d3_ActiveCamera == (char*) object) {
			d3_ActiveCamera = 0;
		}
	case 1:
	case 2:
	case 4:
	case 5:
	case 6:
	case 7:
	case 8:
		object->naechstes->voriges = object->voriges;
		object->voriges->naechstes = object->naechstes;
		break;
	}
	object->flags0 &= ~2;
}

/* ADDRESS: GOLD 0x0043cc90 */
/* ADDRESS: GOLDTL 0x00439c90 */
/* ADDRESS: GOLDDETL 0x00432ba0 */
/* ADDRESS: GOLDDE 0x0043cc90 */
void d3_ReleaseObjectResources(char* part)
{
	D3_RELEASE_COL color;
	D3_RELEASE_SLOT* anims;
	int i;

	if (*(unsigned char*) (part + PART_ALPHA) < 0xff || (part[PART_ALPHA + 2] & 1) != 0) {
		*(int*) &color = 0;
		color.c = 0;
		color.a = 0xff;
		d3_ChangeObjectTransparency(*(int*) (part + PART_MATERIAL), part, color);
	}
#ifdef REBREW_GOLD
	if (*(int*) (part + 8) > 0 && *(void**) part != 0) {
		m_FreeTracked(*(void**) part);
		*(void**) part = 0;
		*(int*) (part + 8) = 0;
	}
	if (*(int*) (part + 0xc) > 0 && *(void**) (part + 4) != 0) {
		m_FreeTracked(*(void**) (part + 4));
		*(void**) (part + 4) = 0;
		*(int*) (part + 0xc) = 0;
	}
#else
	*(int*) (part + 0x310) = 0;
	*(int*) (part + 0x314) = 0;
#endif
	if (*(int**) (part + PART_TEXTURES) != 0) {
		if (*(char**) (part + PART_MESH) != 0) {
			for (i = 0; i < *(int*) (*(char**) (part + PART_MESH) + MESH_TEXTURE_COUNT); i++) {
				if ((*(int**) (part + PART_TEXTURES))[i] != 0) {
					d3_ReleaseTexture((*(int**) (part + PART_TEXTURES))[i]);
				}
			}
		}
		m_FreeTracked(*(int**) (part + PART_TEXTURES));
		*(int**) (part + PART_TEXTURES) = 0;
	}
	if (*(char**) (part + PART_MESH) != 0) {
		(*(D3_MODEL_RELEASE_FN*) (*(char**) (part + PART_MESH) + MESH_RELEASE))(*(char**) (part + PART_MESH));
		*(char**) (part + PART_MESH) = 0;
	}
	anims = (D3_RELEASE_SLOT*) (part + PART_ANIMS);
	for (i = 0; i < 3; i++) {
		if (anims[i].name != 0) {
			d3_ReleaseAnim(anims[i].name, 0);
			anims[i].name = 0;
		}
	}
}

/* Inferred name and placement; native draw-part providers remain separate. */
/* ADDRESS: GOLDDETL 0x00432c90 */
/* ADDRESS: GOLDDE 0x0043cd80 */
void d3_CleanupObjectDrawData(D3_OBJECT* object)
{
	int i;

	if (object->zeichendaten != 0) {
		for (i = 0; i < object->zeichendaten->teile_anzahl; i++) {
			d3_ReleaseObjectResources((char*) &object->zeichendaten->teile[i]);
		}
		d3_ReleaseObjectResources((char*) &object->zeichendaten->teile[3]);
		object->zeichendaten->teile_anzahl = 0;
		m_FreeTracked(object->zeichendaten);
		object->zeichendaten = 0;
	}
	object->kontext = 0;
}

/* ADDRESS: GOLDDETL 0x00432fb0 */
/* ADDRESS: GOLDDE 0x0043d0e0 */
void d3_UnlinkObject(D3_OBJECT* object)
{
	if (object->naechstes != 0) {
		object->naechstes->voriges = object->voriges;
		if (object->voriges != 0) {
			object->voriges->naechstes = object->naechstes;
		}
		else if (object->eltern->kinder == object) {
			object->eltern->kinder = object->naechstes;
		}
	}
	else {
		if (object->voriges != 0) {
			object->voriges->naechstes = 0;
		}
		else if (object->eltern->kinder == object) {
			object->eltern->kinder = 0;
		}
	}
	object->eltern = 0;
	object->voriges = 0;
	object->naechstes = 0;
	object->flags0 &= ~2;
}

/* ADDRESS: GOLDDETL 0x0043b030 */
/* ADDRESS: GOLDDE 0x00447190 */
char d3_DestroyObject(D3_OBJECT* object)
{
	if (object != 0) {
		d3_UnlinkObject(object);
#ifdef REBREW_GOLD
		d3_DisposeObject((int) object);
#else
		d3_DisposeObject((char*) object);
#endif
		return 1;
	}
	return 0;
}

/* Inferred auxiliary cleanup; per-record providers retain their native identities. */
#ifdef REBREW_GOLD
void d3_ReleaseMeshSlotTextures(char*);
#endif
/* ADDRESS: GOLDDETL 0x0044c340 */
/* ADDRESS: GOLDDE 0x0045ccd0 */
void d3_CleanupObjectAuxSlots(D3_OBJECT* object)
{
	int i;
	if (object->zusatz_flag && object->zeichendaten != 0) {
		for (i = 0; i < 4; i++) {
			if (object->zeichendaten->zusatz[i].unbekannt_000 != 0) {
				d3_ReleaseMeshSlotTextures((char*) &object->zeichendaten->zusatz[i]);
				object->zeichendaten->zusatz[i].objekt = 0;
				object->zeichendaten->zusatz[i].unbekannt_a = 0;
				object->zeichendaten->zusatz[i].unbekannt_b = 0;
				object->zeichendaten->zusatz[i].unbekannt_c = 0;
			}
		}
	}
}
