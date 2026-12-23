/* clang-format off */
#include <string.h>
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

#ifdef REBREW_GOLD
#include "Develop/Units/d3/client_scene_resources.h"

#include <stdio.h>

typedef struct D3_PART_VERTEX D3_PART_VERTEX;

/* SIZE 0x38 */
typedef struct {
	char p0[0x18];
	int vertex_index[3];
	int texture_id;
	int texture_slot;
	char p2c[0x0c];
} D3_MODEL_FACE;

/* SIZE 0x18 */
typedef struct {
	char p0[0x18];
} D3_MODEL_VERTEX;

typedef struct {
	char name[0x40];
	D3_MODEL_VERTEX* vertices;
	int vertex_count;
	D3_MODEL_FACE* faces;
	int face_count;
	char p50[0x18c];
	int refs;
	int count;
	char p1e4[0x20];
	char (*texture_names)[0x40];
} Mesh;

/* SIZE 0x50 */
struct D3_PART_VERTEX {
	char p0[0x40];
	int diffuse;
	int specular;
	D3_MODEL_VERTEX* source;
	unsigned char flags;
	unsigned char translucent;
	char p4e[2];
};

/* SIZE 0x28 */
typedef struct {
	D3_PART_VERTEX* vertices[3];
	char pc[4];
	D3_MODEL_FACE* source;
	SCENE_RESOURCE* texture;
	int x18;
	int x1c;
	int x20;
	char x24;
	char p25;
	unsigned char hidden : 1;
	unsigned char unused : 2;
	unsigned char translucent : 1;
	unsigned char rest : 4;
	char p27;
} D3_PART_FACE;

/* SIZE 0x198 */
typedef struct {
	D3_PART_VERTEX* vertices;
	D3_PART_FACE* faces;
	int vertex_count;
	int face_count;
	Mesh* mesh;
	SCENE_RESOURCE** cur;
	char p18[0x17c];
	char b194;
	char b195;
	char p196[2];
} Obj;

typedef struct {
	char p0[0xf4];
	Obj subs[3];
	Obj obj;
	char p754[0x218];
	unsigned char count;
} Set;

typedef struct {
	char p0[0x1cc];
	void* cur;
	char p1d0[0x1c];
	Set* set;
	char p1f0[0x24];
	int x214;
} Ent;

void d3_AddRefTexture(void* texture, char all);
void d3_AllocObjectGeometry(int part);
void* d3_SelectObjectLod(Ent*);

/* ADDRESS: GOLD 0x0044c610 */
/* ADDRESS: GOLDDE 0x0044c610 */
void d3_AttachModelPart(Ent* e, Obj* o, int id)
{
	char buf[0x100];
	Mesh* m;
	D3_PART_FACE* face;
	SCENE_RESOURCE* texture;
	unsigned char color[4];
	int i;
	int j;
	int k;

	m = (Mesh*) d3_FindCachedModel((char*) id);
	if (m == 0) {
		return;
	}
	o->vertex_count = m->vertex_count;
	o->face_count = m->face_count;
	o->mesh = m;
	o->b194 = 0;
	d3_AllocObjectGeometry((int) o);
	*(int*) color = -1;
	if (o->vertex_count > 0) {
		for (i = 0; i < o->vertex_count + 8; i++) {
			o->vertices[i].source = &m->vertices[i];
			o->vertices[i].flags = 0;
			o->vertices[i].diffuse = -1;
			o->vertices[i].specular = -1;
		}
	}
	face = o->faces;
	for (i = 0; i < o->face_count; i++, face++) {
		face->hidden = 0;
		face->x20 = 0;
		face->x1c = 0;
		face->x18 = 0;
		face->source = &m->faces[i];
		for (k = 0; k < 3; k++) {
			face->vertices[k] = &o->vertices[face->source->vertex_index[k]];
			face->vertices[k]->flags |= 0x80;
		}
		face->x24 = 0;
		if (face->source->texture_id >= 0) {
			texture = face->texture = &d3_TextureBank[face->source->texture_id];
			if (texture->alpha < 0xff || (texture->color_flags & 3)) {
				color[3] = texture->alpha;
				if (texture->color_flags & 1) {
					color[0] = texture->alpha;
					color[1] = texture->alpha;
					color[2] = texture->alpha;
				}
				else {
					color[0] = 0xff;
					color[1] = 0xff;
					color[2] = 0xff;
				}
				for (j = 0; j < 3; j++) {
					face->vertices[j]->diffuse = *(int*) color;
					face->vertices[j]->specular = *(int*) color;
				}
			}
			face->translucent = texture->flags;
			for (k = 0; k < 3; k++) {
				face->vertices[k]->translucent = texture->flags & 1;
			}
		}
		else {
			face->texture = 0;
		}
	}
	o->b195 = 0;
	o->cur = m_alloc(m->count * 4, "d3_io:CurTexSet");
	for (i = 0; i < m->count; i++) {
		for (k = 0; k < o->face_count; k++) {
			if (o->faces[k].source != 0 && o->faces[k].source->texture_slot == i) {
				if (o->faces[k].texture != 0) {
					o->cur[i] = o->faces[k].texture;
					d3_AddRefTexture(o->cur[i], 1);
				}
				else {
					sprintf(buf, "stock object %s, texture %s not found", m->name, m->texture_names[i]);
				}
				break;
			}
		}
	}
	for (i = 0; i < m->count; i++) {
		if (o->cur[i] == 0) {
			strcpy(buf, "Error attaching Stock-Object \"");
			strcat(buf, m->name);
			strcat(buf, "\": Not all Textures used/found!");
			break;
		}
	}
	if (o != &e->set->obj) {
		e->set->count++;
		e->x214 = 4;
		if (e->cur == 0) {
			e->cur = d3_SelectObjectLod(e);
			if (e->cur == 0) {
				for (i = 0; e->cur == 0 && i < 3; i++) {
					if (e->set->subs[i].face_count > 0 && e->set->subs[i].vertex_count > 0 &&
						e->set->subs[i].mesh != 0) {
						e->cur = &e->set->subs[i];
					}
				}
			}
		}
	}
	m->refs++;
}
#else
/* SIZE 0x288 */
typedef struct {
	char name[0x44];
	int x44;
	char p48[4];
	int x4c;
	char p50[0x190];
	int refs;
	int count;
	char p1e8[0x9c];
	int* tex;
} Mesh;

/* SIZE 0x4a4 */
typedef struct {
	char p0[0x310];
	int x310;
	int x314;
	Mesh* mesh;
	int* cur;
	char p320[0x180];
	char b4a0;
	char b4a1;
} Obj;

/* SIZE 0x4a4 */
typedef struct {
	char p0[0xf4];
	char xf4[0x310];
	int x404;
	int x408;
	void* x40c;
	char p410[0x94];
} Sub;

/* SIZE 0x163d */
typedef struct {
	Sub subs[3];
	char pdec[0xf4];
	Obj obj;
	char p1384[0x2b8];
	unsigned char count;
} Set;

/* SIZE 0x1f0 */
typedef struct {
	char p0[0x1cc];
	void* cur;
	char p1d0[0x1c];
	Set* set;
} Ent;

void d3_AddRefTexture(int, int);
void* d3_SelectObjectLod(Ent*);

/*
 * TODO: replace this inline-asm copy with proper C once a spelling is
 * found; recorded C copy probes did not emit the prelude
 * (archived docs/codegen-walls.md section 6b).
 */
__inline static void copy0(void* dst, void* src, int size)
{
	void* d;
	void* s;
	int n;

	n = size;
	s = src;
	d = dst;
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (d);
		const char* copy_src_ = (const char*) (s);
		int copy_len_ = (int) (n);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
	 * destination boundary, then dwords, then the tail. Inputs: edi
	 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and edi;
	 * the compiler saves the ebx, esi and edi it sees used. Asm because the
	 * original likely used an inline asm copy macro, and no MSVC 6 memcpy
	 * spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, d           ; edi = destination
		mov esi, s           ; esi = source
		mov ebx, n           ; ebx = byte count
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep movsb            ; copy one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep movsd            ; copy four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep movsb            ; copy one byte at a time
	}
	/* clang-format on */
#endif
}

/* ADDRESS: GOLDTL 0x00449ba0 */
/* ADDRESS: GOLDDETL 0x00440280 */
void d3_AttachModelPart(Ent* e, Obj* o, int id)
{
	char buf[0x100];
	Mesh* m;
	int i;

	m = d3_FindCachedModel(id);
	if (m == 0) {
		return;
	}
	o->x310 = m->x44;
	o->x314 = m->x4c;
	o->mesh = m;
	o->b4a0 = 0;
	o->b4a1 = 0;
	o->cur = m_alloc(m->count * 8, "d3_io:CurTexSet");
	for (i = 0; i < m->count; i++) {
		o->cur[i] = m->tex[i];
		if (o->cur[i] != 0) {
			d3_AddRefTexture(o->cur[i], 1);
		}
	}
	copy0(o->cur + m->count, o->cur, m->count * 4);
	for (i = 0; i < m->count; i++) {
		if (o->cur[i] == 0) {
			strcpy(buf, "Error attaching Stock-Object \"");
			strcat(buf, m->name);
			strcat(buf, "\": Not all Textures used/found!");
			break;
		}
	}
	if (o != &e->set->obj) {
		e->set->count++;
		if (e->cur == 0) {
			e->cur = d3_SelectObjectLod(e);
			if (e->cur == 0) {
				for (i = 0; e->cur == 0 && i < 3; i++) {
					if (e->set->subs[i].x408 > 0 && e->set->subs[i].x404 > 0 && e->set->subs[i].x40c != 0) {
						e->cur = e->set->subs[i].xf4;
					}
				}
			}
		}
	}
	m->refs++;
}
#endif
