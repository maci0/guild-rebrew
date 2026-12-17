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
			/* clang-format off */
		__asm {
			mov edi, d
			mov esi, s
			mov ebx, n
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		L1:
			add ecx, ebx
			rep movsb
		}
			/* clang-format on */
		}
		{
			char* d;
			char* s;
			int n;

			n = 0xf0;
			s = src->body;
			d = o->body;
			/* clang-format off */
		__asm {
			mov edi, d
			mov esi, s
			mov ebx, n
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L2
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		L2:
			add ecx, ebx
			rep movsb
		}
			/* clang-format on */
		}
		{
			unsigned char* d;
			unsigned char* s;
			int n;

			n = sizeof(o->flags);
			s = src->flags;
			d = p = o->flags;
			/* clang-format off */
		__asm {
			mov edi, d
			mov esi, s
			mov ebx, n
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L3
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		L3:
			add ecx, ebx
			rep movsb
		}
			/* clang-format on */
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
