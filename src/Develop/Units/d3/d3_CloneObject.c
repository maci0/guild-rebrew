/* clang-format off */
#include <string.h>
/* clang-format on */

typedef struct V8 {
	float v[8];
} V8;

typedef struct V6 {
	float v[6];
} V6;

typedef struct Obj {
	char name[0x4c];
	V8 a;
	V6 b;
	V6 c;
	char body[0xf0];
	char pad18c[0x1cc - 0x18c];
	int f1cc;
	int f1d0;
	char pad1d4[0x1e8 - 0x1d4];
	char* light;
	char* ext;
#ifdef REBREW_GOLD
	char pad1f0[0x210 - 0x1f0];
	unsigned char flags[0x18];
#else
	char pad1f0[0x214 - 0x1f0];
	unsigned char flags[0x14];
#endif
} Obj;
/* SIZE 0x228 */

void* m_alloc(int size, char* tag);
void d3_InitSceneObject(Obj* o);
void d3_AddObjectDrawData(Obj* o);
void d3_SetNodePosition(Obj* o, V8* v);
void d3_SetObjectRotation(Obj* o, V6* v);

#ifdef REBREW_GOLD
#define CLONE_EXT_A 0x954
#define CLONE_EXT_B 0x958
#define CLONE_EXT_PARTS 0x96c
#define CLONE_EXT_MODEL 0x104
#define CLONE_FLAG1_MASK 0x9f
#define d3_AttachCachedModelParts d3_AssignObjectMesh
#else
#define CLONE_EXT_A 0x15f4
#define CLONE_EXT_B 0x15f8
#define CLONE_EXT_PARTS 0x163c
#define CLONE_EXT_MODEL 0x40c
#define CLONE_FLAG1_MASK 0xef
#endif
void d3_AttachCachedModelParts(Obj* o, int a, int id);

/* ADDRESS: GOLD 0x0043d180 */
/* ADDRESS: GOLDTL 0x0043a140 */
/* ADDRESS: GOLDDETL 0x00433050 */
/* ADDRESS: GOLDDE 0x0043d180 */
Obj* d3_CloneObject(Obj* src)
{
	Obj* o = 0;
	Obj* r;
	unsigned char* p;

	r = 0;
	if (src) {
		o = m_alloc(0x228, "d3:CloneObject");
		if (*(int*) ((char*) src + 0x218) >= 5) {
			o->light = m_alloc(0x1ac, "d3:CloneObject(lightinfo)");
		}
		d3_InitSceneObject(o);
		strcpy(o->name, src->name);
		strcat(o->name, "_");
		o->a.v[0] = src->a.v[0];
		o->a.v[1] = src->a.v[1];
		o->a.v[2] = src->a.v[2];
		o->a.v[3] = src->a.v[3];
		o->a.v[4] = src->a.v[4];
		o->a.v[5] = src->a.v[5];
		o->a.v[6] = src->a.v[6];
		o->a.v[7] = src->a.v[7];
		o->c.v[0] = src->c.v[0];
		o->c.v[1] = src->c.v[1];
		o->c.v[2] = src->c.v[2];
		o->c.v[3] = src->c.v[3];
		o->c.v[4] = src->c.v[4];
		o->c.v[5] = src->c.v[5];
		o->b.v[0] = src->b.v[0];
		o->b.v[1] = src->b.v[1];
		o->b.v[2] = src->b.v[2];
		o->b.v[3] = src->b.v[3];
		o->b.v[4] = src->b.v[4];
		o->b.v[5] = src->b.v[5];
		o->f1d0 = 0;
		o->f1cc = 0;
		if (src->light) {
			char* d;
			char* s;
			int n;

			n = 0x188;
			s = src->light;
			d = o->light;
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
		{
			char* d;
			char* s;
			int n;

			n = 0xf0;
			s = src->body;
			d = o->body;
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
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
		/* clang-format on */
#endif
		}
		{
			unsigned char* d;
			unsigned char* s;
			int n;

			n = sizeof(o->flags);
			s = src->flags;
			d = p = o->flags;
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
			jle short L3         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L3:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
		/* clang-format on */
#endif
		}
		if (src->ext) {
			d3_AddObjectDrawData(o);
			*(int*) (o->ext + CLONE_EXT_A) = *(int*) (src->ext + CLONE_EXT_A);
			*(int*) (o->ext + CLONE_EXT_B) = *(int*) (src->ext + CLONE_EXT_B);
			if (*(unsigned char*) (src->ext + CLONE_EXT_PARTS) > 0) {
				d3_AttachCachedModelParts(o, 0, *(int*) (src->ext + CLONE_EXT_MODEL));
			}
		}
		{
			unsigned char a;
			unsigned char b;

			a = p[0];
			b = o->flags[1];
			o->flags[1] = b & CLONE_FLAG1_MASK;
			p[0] = (a & 0xfc) | 4;
		}
		d3_SetNodePosition(o, &o->a);
		d3_SetObjectRotation(o, &o->c);
		r = o;
	}
	return r;
}
