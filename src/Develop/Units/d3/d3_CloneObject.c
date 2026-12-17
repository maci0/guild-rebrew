extern char str_d3_CloneObject[15];
extern char str_d3_CloneObject_lightinfo[26];
#ifdef REBREW_GOLD
/* clang-format off */
#include <string.h>
#include "Develop/Units/m_alloc/m_alloc.h"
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
	char pad1f0[0x210 - 0x1f0];
	unsigned char flags[0x18];
} Obj;

void d3_InitSceneObject(char* o);
void d3_AddObjectDrawData(char* o);
void d3_SetNodePosition(char* o, int* v);
void d3_SetObjectRotation(char* o, int* v);

/* ADDRESS: GOLD 0x0043d180 */
char* d3_CloneObject(char* object)
{
	Obj* src;
	Obj* o;
	Obj* volatile saved;
	unsigned char* volatile p;
	int* volatile pa;
	int* volatile pc;
	char* r;
	volatile int z;

	src = (Obj*) object;
	r = (char*) 0;
	if (src) {
		{
			o = m_alloc(0x228, str_d3_CloneObject);
			saved = o;
			if (*(int*) ((char*) src + 0x218) >= 5) {
				o->light = m_alloc(0x1ac, str_d3_CloneObject_lightinfo);
			}
			d3_InitSceneObject((char*) o);
			strcpy(o->name, src->name);
			strcat(o->name, "_");
			pa = (int*) &o->a;
			o->a.v[0] = src->a.v[0];
			o->a.v[1] = src->a.v[1];
			o->a.v[2] = src->a.v[2];
			o->a.v[3] = src->a.v[3];
			o->a.v[4] = src->a.v[4];
			o->a.v[5] = src->a.v[5];
			o->a.v[6] = src->a.v[6];
			o->a.v[7] = src->a.v[7];
			pc = (int*) &o->c;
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
			z = 0;
			o->f1d0 = z;
			o->f1cc = z;
			if (src->light) {
				char* volatile d;
				char* volatile s;
				volatile int n;

				*(volatile int*) &n = 0x188;
				s = src->light;
				d = o->light;
				memcpy((char*) d, (char*) s, n);
			}
			o = saved;
			{
				char* volatile d;
				char* volatile s;
				volatile int n;

				*(volatile int*) &n = 0xf0;
				s = ((Obj*) object)->body;
				d = o->body;
				memcpy((char*) d, (char*) s, n);
			}
			o = saved;
			{
				unsigned char* volatile d;
				char* volatile s;
				volatile int n;

				*(volatile int*) &n = 0x18;
				s = ((Obj*) object)->flags;
				d = p = o->flags;
				memcpy((char*) d, (char*) s, n);
			}
			o = saved;
			if (((Obj*) object)->ext) {
				d3_AddObjectDrawData((char*) o);
				*(int*) (saved->ext + 0x954) = *(int*) (((Obj*) object)->ext + 0x954);
				*(int*) (saved->ext + 0x958) = *(int*) (((Obj*) object)->ext + 0x958);
				if (*(unsigned char*) (((Obj*) object)->ext + 0x96c) > 0) {
					((void (*)(char*, int, int)) 0x44cbb0)((char*) o, 0, *(int*) (((Obj*) object)->ext + 0x104));
				}
			}
			o = saved;
			{
				unsigned char a;
				unsigned char b;

				a = p[0];
				b = o->flags[1];
				o->flags[1] = b & 0x9f;
				p[0] = (a & 0xfc) | 4;
			}
			o = saved;
			d3_SetNodePosition((char*) o, pa);
			d3_SetObjectRotation((char*) o, pc);
			r = (char*) o;
		}
	}
	return r;
}

#else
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
	char pad1f0[0x214 - 0x1f0];
	unsigned char flags[0x14];
} Obj;
/* SIZE 0x228 */

void* m_alloc(int size, char* tag);
void d3_InitSceneObject(Obj* o);
void d3_AddObjectDrawData(Obj* o);
void d3_SetNodePosition(Obj* o, V8* v);
void d3_SetObjectRotation(Obj* o, V6* v);
void d3_AttachCachedModelParts(Obj* o, int a, int id);

/* ADDRESS: GOLDTL 0x0043a140 */
/* ADDRESS: GOLDDETL 0x00433050 */
Obj* d3_CloneObject(Obj* src)
{
	Obj* o;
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

			n = 0x14;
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
			*(int*) (o->ext + 0x15f4) = *(int*) (src->ext + 0x15f4);
			*(int*) (o->ext + 0x15f8) = *(int*) (src->ext + 0x15f8);
			if (*(unsigned char*) (src->ext + 0x163c) > 0) {
				d3_AttachCachedModelParts(o, 0, *(int*) (src->ext + 0x40c));
			}
		}
		{
			unsigned char a;
			unsigned char b;

			a = p[0];
			b = o->flags[1];
			o->flags[1] = b & 0xef;
			p[0] = (a & 0xfc) | 4;
		}
		d3_SetNodePosition(o, &o->a);
		d3_SetObjectRotation(o, &o->c);
		r = o;
	}
	return r;
}

#endif
