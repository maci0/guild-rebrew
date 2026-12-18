/* clang-format off */
#include <string.h>
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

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
