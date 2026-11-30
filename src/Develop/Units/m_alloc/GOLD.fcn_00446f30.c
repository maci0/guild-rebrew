#include <stdio.h>
#include "Develop/Units/d3/client_scene_resources.h"

typedef struct {
	char pad[0x28];
	int slot;
} SelectTexFace;

typedef struct {
	char pad0[0x10];
	SelectTexFace* face;
	SCENE_RESOURCE* tex;
	char pad18[0x10];
} SelectTexPoly;

typedef struct {
	char name[0x40];
} SelectTexCell;

typedef struct {
	char pad0[0x1e0];
	int count;
	int levels;
	char pad1e8[0x1c];
	SelectTexCell* cells;
} SelectTexMesh;

typedef struct {
	char pad0[0x04];
	SelectTexPoly* polys;
	char pad8[0x04];
	int poly_count;
	SelectTexMesh* mesh;
	SCENE_RESOURCE** tex;
	char pad18[0x17d];
	unsigned char lod;
} SelectTexObj;

typedef struct {
	char pad0[0x1ec];
	char* x1ec;
	char pad1f0[0x20];
	unsigned char flags;
} SelectTexEnt;

void __cdecl m_FreeTracked(void* p);
void __cdecl d3_EncodeTextureFlags(unsigned char* s, unsigned char* p, unsigned char* q);

char __cdecl fcn_00446f30(SelectTexEnt* e, SelectTexObj* o, unsigned char lod, char refresh)
{
	char ok;
	unsigned int v24;
	unsigned int v28;
	SCENE_RESOURCE* r;
	char buf1[0x100];
	char buf2[0x100];
	SelectTexMesh* m;
	SelectTexCell* d;
	SCENE_RESOURCE* t;
	int i;
	int k;
	int found;

	ok = 1;
	if (e == 0 || e->x1ec == 0 || o == 0) {
		return 0;
	}
	if (lod == o->lod) {
		return 1;
	}
	e->flags |= 4;
	*(int*) (e->x1ec + 0x968) = 0;
	if (*(void**) (e->x1ec + 0x960) != 0) {
		m_FreeTracked(*(void**) (e->x1ec + 0x960));
		*(int*) (e->x1ec + 0x960) = 0;
	}
	if (*(void**) (e->x1ec + 0x964) != 0) {
		m_FreeTracked(*(void**) (e->x1ec + 0x964));
		*(int*) (e->x1ec + 0x964) = 0;
	}
	m = o->mesh;
	if ((int) lod < m->levels) {
		for (i = 0; i < m->count; i++) {
			o->lod = lod;
			d = &m->cells[m->count * (int) lod + i];
			if (d->name[0] != 0) {
				t = o->tex[i];
				if (t != 0) {
					d3_EncodeTextureFlags((unsigned char*) t, (unsigned char*) &v28, (unsigned char*) &v24);
					r = d3_LoadTexture(d->name, *(unsigned int*) ((char*) t + 0x6c), (unsigned char) v28, (unsigned char) v24);
					if (r != 0) {
						found = 0;
						if (refresh) {
							d3_LoadTextureSurface(r, 0);
						}
						o->tex[i] = r;
						for (k = 0; k < o->poly_count; k++) {
							if (o->polys[k].face->slot == i) {
								o->polys[k].tex = r;
								found++;
							}
						}
						if (found == 0) {
							sprintf(buf1, "SelectTextureSet: no polys w/ %s found to replace w/ %s in %s", t, d, e);
						}
						d3_ReleaseSceneResourceRef(t);
					} else {
						sprintf(buf2, "SelectTextureSet: cannot replace %s with %s (new not found) in %s", t, d, e);
						ok = 0;
					}
				}
			}
		}
	} else {
		ok = 0;
	}
	return ok;
}
