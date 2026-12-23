/* clang-format off */
#include <string.h>
#include "Develop/Units/d3/client_scene_loader.h"
/* clang-format on */

/* SIZE 0x4 */
typedef struct {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} Bytes4;

/* SIZE 0xc */
typedef struct {
	float x;
	float y;
	float z;
} V3;

#if defined(REBREW_GOLD)
/* SIZE 0xcc */
typedef struct {
	V3 pos;
	float h;
	int p[4];
	int pad20;
	int mode;
	char pad28[0xc8 - 0x28];
	int kind;
} System;
#else
/* SIZE 0xd4 */
typedef struct {
	V3 pos;
	float h;
	int p[4];
	int pad20;
	int mode;
	char pad28[0xd0 - 0x28];
	int kind;
} System;
#endif

#if defined(REBREW_GOLD)
#define D3_OBJECT_SUBSYSTEM_OFFSET 0x10
#else
#define D3_OBJECT_SUBSYSTEM_OFFSET 0x318
#endif

extern const float d3_ZeroVec4[4];
System* d3_CreateParticleSystem(int n, const char* name, Bytes4 f, int a, char* e, void (*cb)(void));
void d3_SetEffectPosition(System* s, float* pos);
/* ADDRESS: GOLD 0x00415ad0 */
/* ADDRESS: GOLDDE 0x00415ad0 */
/* ADDRESS: GOLDDETL 0x00415580 */
void * d3_CreateObjectParticleEffect(char* e, const char* name, unsigned char flag, int kind, void* posArg, int n, int unused, float aArg, float p0Arg, float p1Arg, float p2Arg, float p3Arg)
{
	V3* pos = (V3*) posArg;
	System* s;
	Bytes4 f;

	s = 0;
	if (e != 0 && *(char**) (e + 0x1cc) != 0 && *(char**) (*(char**) (e + 0x1cc) + D3_OBJECT_SUBSYSTEM_OFFSET) != 0) {
		memset(&f, 0, sizeof(f));
		f.a = 0x7f;
		f.c = (flag & 1) | 2;
#if defined(REBREW_GOLD)
		s = d3_CreateParticleSystem(n, name, f, (*(int*) &aArg), e, (void (*)(void))0x004156a0);
#else
		s = d3_CreateParticleSystem(n, name, f, (*(int*) &aArg), e, d3_UpdateParticleSystem);
#endif
		if (s != 0) {
			d3_SetEffectPosition(s, (float*) d3_ZeroVec4);
			s->pos.x = pos->x;
			s->pos.y = pos->y;
			s->pos.z = pos->z;
			s->mode = 2;
			s->h = *(float*) (*(char**) (*(char**) (e + 0x1cc) + D3_OBJECT_SUBSYSTEM_OFFSET) + 0x1d4);
			s->pos.y = s->h + s->pos.y;
			s->p[0] = (*(int*) &p0Arg);
			s->p[1] = (*(int*) &p1Arg);
			s->p[2] = (*(int*) &p2Arg);
			s->p[3] = (*(int*) &p3Arg);
			s->kind = kind;
			s->h = s->h * 0.75f;
		}
	}
	return s;
}
