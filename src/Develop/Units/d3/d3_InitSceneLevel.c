/* SIZE 0xc */
typedef struct {
	float x;
	float y;
	float z;
} Vec3;

/* SIZE 0xc */
typedef struct {
	int color;
	float f4;
	float f8;
} Pal;

/* SIZE 0x60 */
typedef struct {
	Vec3 a;
	Vec3 b;
	Pal pal[6];
} Slot;

/* SIZE 0x218 */
typedef struct {
	char p0[0x1f4];
	void* next;
	void* prev;
	char p1fc[0x10];
	void* level;
	char p210[4];
	unsigned char flags;
	char p215[3];
} Ent;

/* SIZE 0x3dc */
typedef struct {
	char p0[0x80];
	Ent* e80;
	Ent* e84;
	Ent* e88;
	Vec3 pos;
	Vec3 rot;
	void* xa4;
	void* xa8;
	int xac;
	int xb0;
	int xb4;
	int xb8;
	Vec3 amb;
	Vec3 dir;
	Pal tmpl;
	Pal pal[6];
	Slot slots[7];
	char p3c8[4];
	int x3cc;
	int x3d0;
	char p3d4[4];
	int x3d8;
} Level;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char d3_SceneObjectHeadSentinel;
extern char d3_SceneRenderListHeadSentinel[];

Ent* d3_SpawnObject(int, const char*);
void d3_SetNodePosition(Ent*, Vec3*);
void d3_SetObjectRotation(Ent*, Vec3*);

/* ADDRESS: GOLDTL 0x00443030 */
/* ADDRESS: GOLDDETL 0x0043b480 */
char d3_InitSceneLevel(Level* lv)
{
	Ent* e;
	int i;
	char* d;
	char* s;
	int n;

	if (lv == 0 || lv->e80 != 0 || lv->xa4 != 0) {
		return 0;
	}
	e = d3_SpawnObject(3, "MegaCam");
	lv->pos.x = 0.0f;
	lv->pos.y = 0.0f;
	lv->pos.z = -256.0f;
	d3_SetNodePosition(e, &lv->pos);
	lv->rot.y = 0.0f;
	lv->rot.x = 0.0f;
	lv->rot.z = 0.0f;
	d3_SetObjectRotation(e, &lv->rot);
	e->level = lv;
	e->flags |= 3;
	e->next = &(*d3_SceneRootSentinel);
	e->prev = &d3_SceneObjectHeadSentinel;
	lv->amb.x = 200.0f;
	lv->amb.y = 200.0f;
	lv->amb.z = 200.0f;
	lv->e88 = e;
	lv->e84 = e;
	lv->e80 = e;
	lv->xa4 = &(*d3_SceneRenderListTailSentinel);
	lv->xa8 = &(*d3_SceneRenderListHeadSentinel);
	lv->x3d8 = 0;
	lv->xac = 0;
	lv->xb8 = 0;
	lv->xb4 = 0;
	lv->xb0 = 0;
	lv->dir.x = 0.0f;
	lv->dir.y = 0.0f;
	lv->dir.z = 0.0f;
	lv->tmpl.color = 0;
	lv->tmpl.f8 = 0.0f;
	lv->tmpl.f4 = 0.0f;
	for (i = 0; i < 6; i++) {
		lv->pal[i].color = lv->tmpl.color;
		lv->pal[i].f4 = lv->tmpl.f4;
		lv->pal[i].f8 = lv->tmpl.f8;
	}
	n = 0x48;
	s = (char*) lv->pal;
	for (i = 0; i < 7; i++) {
		lv->slots[i].a.x = lv->amb.x;
		lv->slots[i].a.y = lv->amb.y;
		lv->slots[i].a.z = lv->amb.z;
		lv->slots[i].b.x = lv->dir.x;
		lv->slots[i].b.y = lv->dir.y;
		lv->slots[i].b.z = lv->dir.z;
		d = (char*) lv->slots[i].pal;
		/*
		 * TODO: replace this inline-asm copy with proper C once a spelling is
		 * found; recorded C copy probes did not emit the prelude
		 * (archived docs/codegen-walls.md section 6b).
		 */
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
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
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
	lv->x3cc = 4;
	lv->x3d0 = 0xf;
	return 1;
}
