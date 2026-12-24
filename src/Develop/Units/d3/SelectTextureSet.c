#include <stdio.h>
#if defined(REBREW_GOLD)
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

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

#else
#include "Develop/Units/d3/client_scene_loader.h"

/* SIZE 0x40 */
typedef struct {
	char used;
	char p1[0x3f];
} Cell;

/* SIZE 0x204 */
typedef struct {
	char p0[0x1e4];
	int count;
	int levels;
	char p1ec[0x14];
	Cell* cells;
} Mesh;

/* SIZE 0x5c */
typedef struct {
	char p0[0x58];
	int x58;
} Tex;

/* SIZE 0x4a2 */
typedef struct {
	char p0[0x318];
	Mesh* mesh;
	Tex** tex;
	char p320[0x181];
	unsigned char lod;
} Obj;

/* SIZE 0x215 */
typedef struct {
	char p0[0x1ec];
	int x1ec;
	char p1f0[0x24];
	unsigned char flags;
} Ent;

Tex* d3_LoadOrReuseTexture(Cell* name, int style, int flags, int control);
void d3_LoadTextureSurface(Tex* texture);
void d3_ReleaseTexture(Tex*);

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00446f30 */
/* ADDRESS: GOLDDE 0x00446f30 */
char SelectTextureSet(SelectTexEnt* e, SelectTexObj* o, unsigned char lod, char refresh)
{
	char ok;
	unsigned int control;
	unsigned int flags;
	SCENE_RESOURCE* r;
	char buf1[0x100];
	char buf2[0x100];
	SelectTexMesh* m;
	SelectTexCell* d;
	SCENE_RESOURCE* t;
	int i;
	int k;
	SelectTexPoly* poly;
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
					d3_PackTextureFlags((unsigned char*) t, (unsigned char*) &flags, (unsigned char*) &control);
					r = d3_LoadOrReuseTexture(d->name, *(unsigned int*) ((char*) t + 0x6c), flags, control);
					if (r != 0) {
						found = 0;
						if (refresh) {
							d3_LoadTextureSurface(r, 0);
						}
						o->tex[i] = r;
						for (k = 0, poly = o->polys; k < o->poly_count; k++, poly++) {
							if (poly->face->slot == i) {
								poly->tex = r;
								found++;
							}
						}
						if (found == 0) {
							sprintf(buf1, "SelectTextureSet: no polys w/ %s found to replace w/ %s in %s", t, d, e);
						}
						d3_ReleaseTexture(t);
					}
					else {
						sprintf(buf2, "SelectTextureSet: cannot replace %s with %s (new not found) in %s", t, d, e);
						ok = 0;
					}
				}
			}
		}
	}
	else {
		ok = 0;
	}
	return ok;
}

#else
/* ADDRESS: GOLDTL 0x00442a30 */
/* ADDRESS: GOLDDETL 0x0043ae80 */
char SelectTextureSet(Ent* e, Obj* o, unsigned char lod, char refresh)
{
	char ok;
	int flags;
	int control;
	Tex* r;
	char buf[0x100];
	Mesh* m;
	Cell* d;
	Tex* t;
	int i;

	ok = 1;
	if (e == 0 || e->x1ec == 0 || o == 0) {
		return 0;
	}
	if (lod == o->lod) {
		return 1;
	}
	e->flags |= 4;
	m = o->mesh;
	if (lod < m->levels) {
		for (i = 0; i < m->count; i++) {
			o->lod = lod;
			d = &m->cells[m->count * lod + i];
			if (d->used != 0) {
				t = o->tex[i];
				if (t != 0) {
					d3_PackTextureFlags(t, (unsigned char*) &flags, (unsigned char*) &control);
					r = d3_LoadOrReuseTexture(d, t->x58, flags, control);
					if (r != 0) {
						if (refresh) {
							d3_LoadTextureSurface(r);
						}
						o->tex[i] = r;
						o->tex[m->count + i] = r;
						d3_ReleaseTexture(t);
					}
					else {
						sprintf(buf, "SelectTextureSet: cannot replace %s with %s (new not found) in %s", t, d, e);
						ok = 0;
					}
				}
			}
		}
	}
	else {
		ok = 0;
	}
	return ok;
}

#endif
