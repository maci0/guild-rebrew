#include "Develop/Units/d3/d3_emitter_particle.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_particle_emitter.h"
extern const float flt_0_0;
#include <math.h>

#define GOLDTL_MIN(a, b) ((a) < (b) ? (a) : (b))
#define GOLDTL_MAX(a, b) ((a) > (b) ? (a) : (b))

int rand(void);

typedef struct EMITTER_PARTICLE {
	float f00;
	float f04;
	float f08;
	float f0c;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
	unsigned int f30;
	unsigned int f34;
	float f38;
	float f3c;
	float f40;
	float f44;
	float f48;
	char f4c;
	char f4d;
	char f4e;
	char f4f;
	char f50;
	char flags;
	char pad52[2];
} EMITTER_PARTICLE;

typedef struct PARTICLE_EMITTER {
	char pad00[0x20];
	int f20;
	int lastUpdateTick;
	EMITTER_PARTICLE* particles;
	char pad2c[0x0c];
	float fadeInReciprocal;
	float fadeOutReciprocal;
	float f40;
	char pad44[4];
	float f48;
	float f4c;
	float f50;
	float f54;
	float f58;
	float f5c;
	float f60;
	float f64;
	float f68;
	float f6c;
	char pad70[4];
	float f74;
	float f78;
	float f7c;
	float f80;
	float f84;
	float f88;
	float f8c;
	float f90;
	float f94;
	float f98;
	float f9c;
	float fa0;
	float fa4;
	float fa8;
	float fac;
	float fb0;
	float fb4;
	float fb8;
	float fbc;
	float fc0;
	int fadeInEndAge;
	int fadeOutStartAge;
	int lifetimeEndAge;
	char d0;
	char d1;
	char d2;
	char d3;
	char d4;
	char d5;
	char padD6[2];
	int count;
	void* sub;
	char padE0[4];
	float fe4;
} PARTICLE_EMITTER;

typedef struct EMITTER_TEXTURE_INFO {
	char pad00[0x5c];
	unsigned char n;
} EMITTER_TEXTURE_INFO;

#pragma data_seg(".text")
#include <stdlib.h>
extern char d3_TwoPi[];

#define STRIDE_453470 0x54
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x448510 / 0x448d20: addresses read from its body */
#define ADDR_662A18 0x615938
#define ADDR_6628C8 0x6157e8
#else
#define ADDR_662A18 0x662a18
#define ADDR_6628C8 0x6628c8
#endif
#define RAND_UNIT_453470 (*(float*) ADDR_662A18)
#define TWO_PI_F_453470 (*(float*) ADDR_6628C8)

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

#pragma data_seg(".text")

/* ADDRESS: GOLDTL 0x00452c60 */
/* ADDRESS: GOLDDE 0x00448510 */
unsigned char d3_UpdateDirectedEmitter(PARTICLE_EMITTER* e, unsigned int t)
{
	EMITTER_PARTICLE* p;
	int cnt;
	int den;
	int i;
	int lim;
	int age;
	float len;
	float dt;
	float r;
	float lo;
	float hi;
	float v[4];
	float w;

	den = 1;
	if (e->lastUpdateTick == t) {
		return 1;
	}
	w = sqrt(e->f74 * e->f74 + e->f78 * e->f78 + e->f7c * e->f7c);
	len = w;
	if (e->f68 > e->f6c) {
		len = -len;
	}
	lim = (e->d4 & 0x80) ? (int) (e->count * e->fb4) : e->count;
	if (e->sub != 0 && ((EMITTER_TEXTURE_INFO*) e->sub)->n > 0) {
		den = ((EMITTER_TEXTURE_INFO*) e->sub)->n;
	}
	e->fadeInReciprocal = 1.0f / e->fadeInEndAge;
	e->fadeOutReciprocal = 1.0f / (e->lifetimeEndAge - e->fadeOutStartAge);
	e->f40 = 1.0f / (float) fabs(e->f6c - e->f68);
	p = e->particles;
	cnt = 0;
	for (i = 0; i < e->count; i++, p++) {
		if (!(p->flags & 1)) {
			if (cnt >= lim) {
				continue;
			}
			if ((e->d4 & 0x80) && !(e->d5 & 2)) {
				continue;
			}
			cnt++;
			p->f10 = (float) rand() * *(float*) ADDR_662A18 * *(float*) d3_TwoPi;
			p->f14 = (float) rand() * *(float*) ADDR_662A18 * *(float*) d3_TwoPi;
			p->f18 = (float) rand() * *(float*) ADDR_662A18 * *(float*) d3_TwoPi;
			p->f1c = (float) rand() * *(float*) ADDR_662A18 * *(float*) d3_TwoPi;
			p->f0c = (float) rand() * *(float*) ADDR_662A18 * *(float*) d3_TwoPi;
			p->f50 = (i % den);
			p->f4e = ((rand() & e->d3) + e->d2);
			p->f4d = ((rand() & e->d3) + e->d1);
			p->f4c = ((rand() & e->d3) + e->d0);
			p->f4f = 0;
			p->f30 = t;
			v[0] = (float) rand() * *(float*) ADDR_662A18 - 0.5f;
			v[1] = (float) rand() * *(float*) ADDR_662A18 - 0.5f;
			v[2] = (float) rand() * *(float*) ADDR_662A18 - 0.5f;
			d3_NormalizeVector(v);
			if (!(e->d4 & 0x60)) {
				p->f34 = t;
				p->f20 = v[0] * (e->f68 * 1.0f);
				p->f24 = v[1] * (e->f68 * 1.0f);
				p->f28 = v[2] * (e->f68 * 1.0f);
			}
			else {
				r = (float) rand() * *(float*) ADDR_662A18;
				p->f34 = (int) ((double) t - e->lifetimeEndAge * r);
				lo = GOLDTL_MIN(e->f68, e->f6c);
				hi = GOLDTL_MAX(e->f68, e->f6c);
				r = lo + (hi - lo) * r;
				p->f20 = v[0] * r;
				p->f24 = v[1] * r;
				p->f28 = v[2] * r;
			}
			p->f00 = v[0] * len;
			p->f04 = v[1] * len;
			p->f08 = v[2] * len;
			v[0] = (float) rand() * *(float*) ADDR_662A18;
			v[1] = (float) rand() * *(float*) ADDR_662A18;
			v[2] = (float) rand() * *(float*) ADDR_662A18;
			v[0] *= e->f8c;
			v[1] *= e->f90;
			v[2] *= e->f94;
			p->f00 += v[0];
			p->f04 += v[1];
			p->f08 += v[2];
			v[0] = sin(p->f10);
			v[1] = sin(p->f14);
			v[2] = sin(p->f18);
			v[3] = sin(p->f1c);
			p->f38 = v[0] * e->f48 + p->f20;
			p->f3c = v[1] * e->f4c + p->f24;
			p->f40 = v[2] * e->f50 + p->f28;
			p->f48 = v[3] * e->f54 + e->fe4;
			p->flags = p->flags | 1;
		}
		else {
			unsigned int d;

			d = t - p->f30;
			dt = d;
			if (dt > 150.0f) {
				p->f34 += t - p->f30;
				dt = 0.0f;
			}
			age = (t - p->f34);
			p->f30 = t;
			if (e->d4 & 0x1f) {
				p->f50 = ((age / (e->d4 & 0x1f)) % den);
			}
			p->f10 += dt * e->f58;
			p->f14 += dt * e->f5c;
			p->f18 += dt * e->f60;
			p->f1c += dt * e->f64;
			p->f10 = fmod(p->f10, 6.283185307179586);
			p->f14 = fmod(p->f14, 6.283185307179586);
			p->f18 = fmod(p->f18, 6.283185307179586);
			p->f1c = fmod(p->f1c, 6.283185307179586);
			p->f0c = fmod(p->f0c + dt * e->fbc, 6.283185307179586);
			p->f00 += dt * e->f98;
			p->f04 += dt * e->f9c;
			p->f08 += dt * e->fa0;
			v[0] = e->f80 + p->f00;
			v[1] = e->f84 + p->f04;
			v[2] = e->f88 + p->f08;
			p->f20 += dt * v[0];
			p->f24 += dt * v[1];
			p->f28 += dt * v[2];
			v[0] = sin(p->f10);
			v[1] = sin(p->f14);
			v[2] = sin(p->f18);
			v[3] = sin(p->f1c);
			p->f38 = v[0] * e->f48 + p->f20;
			p->f3c = v[1] * e->f4c + p->f24;
			p->f40 = v[2] * e->f50 + p->f28;
			p->f48 = v[3] * e->f54 + e->fe4;
			p->f44 = (float) sin(p->f0c) * e->fb8 + e->fc0;
			if ((e->fb0 < flt_0_0 && p->f40 < e->fb0) || (e->fb0 > flt_0_0 && p->f40 > e->fb0)) {
				p->f40 = e->fb0;
				p->f00 *= e->fa4;
				p->f04 *= e->fa8;
				p->f08 *= e->fac;
			}
			if (age < e->fadeInEndAge) {
				p->f4f = (char) GOLDTL_MAX(
					0.0f,
					GOLDTL_MIN(255.0f, (1.0f - (float) (e->fadeInEndAge - age) * e->fadeInReciprocal) * p->f44)
				);
			}
			else if (age < e->fadeOutStartAge) {
				p->f4f = (char) GOLDTL_MAX(0.0f, GOLDTL_MIN(255.0f, p->f44));
			}
			else if (age < e->lifetimeEndAge) {
				r = (float) (e->lifetimeEndAge - age) * p->f44;
				p->f4f = (char) GOLDTL_MAX(0.0f, GOLDTL_MIN(255.0f, r * e->fadeOutReciprocal));
			}
			else {
				p->flags = p->flags & 0xfe;
				e->f20++;
			}
		}
	}
	if (e->d4 & 0x20) {
		e->d4 = e->d4 & 0xdf;
	}
	if (e->d5 & 2) {
		e->d5 = e->d5 & 0xfd;
	}
	e->lastUpdateTick = t;
	return ((e->d5 & 1) && e->f20 >= lim) ? 0 : 1;
}

/* Emitter update, drift variant: spawn random-angle particles aimed along a
   random direction, integrate live slots by the elapsed time, fade and retire
   expired slots. Returns 0 once the slot budget is filled. */
/* ADDRESS: GOLDTL 0x00453470 */
/* ADDRESS: GOLDDE 0x00448d20 */
char d3_UpdateDriftEmitter(void* a1, unsigned int tick)
{
	char* e;
	char* p;
	int n;
	int cnt;
	int i;
	int wanted;
	int age;
	float dt;
	float len;
	float r;
	float t;
	float v[4];

	e = a1;
	cnt = 1;
	if (((D3_PARTICLE_EMITTER*) e)->tickOrColor.s32 == tick) {
		return 1;
	}
	t = sqrt(
		((D3_PARTICLE_EMITTER*) e)->f_74 * ((D3_PARTICLE_EMITTER*) e)->f_74 +
		((D3_PARTICLE_EMITTER*) e)->f_78 * ((D3_PARTICLE_EMITTER*) e)->f_78 +
		((D3_PARTICLE_EMITTER*) e)->f_7c * ((D3_PARTICLE_EMITTER*) e)->f_7c
	);
	len = t;
	if (((D3_PARTICLE_EMITTER*) e)->f_d4 & 0x80) {
		wanted = ((float) ((D3_PARTICLE_EMITTER*) e)->particleCapacity * ((D3_PARTICLE_EMITTER*) e)->f_b4);
	}
	else {
		wanted = ((D3_PARTICLE_EMITTER*) e)->particleCapacity;
	}
	if ((int) ((D3_PARTICLE_EMITTER*) e)->f_dc != 0 &&
		*(unsigned char*) ((int) ((D3_PARTICLE_EMITTER*) e)->f_dc + 0x5c) > 0) {
		cnt = *(unsigned char*) ((int) ((D3_PARTICLE_EMITTER*) e)->f_dc + 0x5c);
	}
	((D3_PARTICLE_EMITTER*) e)->fadeInReciprocal = 1.0f / (float) ((D3_PARTICLE_EMITTER*) e)->fadeInEndAge;
	((D3_PARTICLE_EMITTER*) e)->fadeOutReciprocal =
		1.0f / (float) (((D3_PARTICLE_EMITTER*) e)->lifetimeEndAge - ((D3_PARTICLE_EMITTER*) e)->fadeOutStartAge);
	((D3_PARTICLE_EMITTER*) e)->f_40 = 1.0f / ((D3_PARTICLE_EMITTER*) e)->f_70;
	((D3_PARTICLE_EMITTER*) e)->f_44 = ((D3_PARTICLE_EMITTER*) e)->f_6c / ((D3_PARTICLE_EMITTER*) e)->f_68;
	p = ((D3_PARTICLE_EMITTER*) e)->particles;
	n = 0;
	for (i = 0; i < ((D3_PARTICLE_EMITTER*) e)->particleCapacity; i++, p += STRIDE_453470) {
		if (!(((D3_EMITTER_PARTICLE*) p)->flags & 1)) {
			if (n >= wanted) {
				continue;
			}
			if (((D3_PARTICLE_EMITTER*) e)->f_d4 & 0x80 && !(((D3_PARTICLE_EMITTER*) e)->f_d5 & 2)) {
				continue;
			}
			n++;
			((D3_EMITTER_PARTICLE*) p)->f10 = (float) rand() * RAND_UNIT_453470 * TWO_PI_F_453470;
			((D3_EMITTER_PARTICLE*) p)->f14 = (float) rand() * RAND_UNIT_453470 * TWO_PI_F_453470;
			((D3_EMITTER_PARTICLE*) p)->f18 = (float) rand() * RAND_UNIT_453470 * TWO_PI_F_453470;
			((D3_EMITTER_PARTICLE*) p)->f1c = (float) rand() * RAND_UNIT_453470 * TWO_PI_F_453470;
			((D3_EMITTER_PARTICLE*) p)->f0c = (float) rand() * RAND_UNIT_453470 * TWO_PI_F_453470;
			((D3_EMITTER_PARTICLE*) p)->f50 = (i % cnt);
			((D3_EMITTER_PARTICLE*) p)->f4e = (unsigned char) (rand() & ((D3_PARTICLE_EMITTER*) e)->f_d0.u8[3]) +
											  ((D3_PARTICLE_EMITTER*) e)->f_d0.u8[2];
			((D3_EMITTER_PARTICLE*) p)->f4d = (unsigned char) (rand() & ((D3_PARTICLE_EMITTER*) e)->f_d0.u8[3]) +
											  ((D3_PARTICLE_EMITTER*) e)->f_d0.u8[1];
			((D3_EMITTER_PARTICLE*) p)->f4c = (unsigned char) (rand() & ((D3_PARTICLE_EMITTER*) e)->f_d0.u8[3]) +
											  ((D3_PARTICLE_EMITTER*) e)->f_d0.u8[0];
			((D3_EMITTER_PARTICLE*) p)->f4f.u8 = 0;
			((D3_EMITTER_PARTICLE*) p)->f30 = tick;
			v[0] = (float) rand() * RAND_UNIT_453470 - 0.5f;
			v[1] = (float) rand() * RAND_UNIT_453470 - 0.5f;
			v[2] = 0.0f;
			d3_NormalizeVector(v);
			if (!(((D3_PARTICLE_EMITTER*) e)->f_d4 & 0x60)) {
				((D3_EMITTER_PARTICLE*) p)->f34.u32 = tick;
				r = (float) rand() * RAND_UNIT_453470 * ((D3_PARTICLE_EMITTER*) e)->f_68;
				((D3_EMITTER_PARTICLE*) p)->f20 = v[0] * r;
				((D3_EMITTER_PARTICLE*) p)->f24 = v[1] * r;
				((D3_EMITTER_PARTICLE*) p)->f28 = v[2] * r;
				if (((D3_PARTICLE_EMITTER*) e)->f_68 != flt_0_0) {
					r = r * ((D3_PARTICLE_EMITTER*) e)->f_44;
				}
				else {
					((D3_EMITTER_PARTICLE*) p)->f20 = 0.0f;
					((D3_EMITTER_PARTICLE*) p)->f24 = 0.0f;
					((D3_EMITTER_PARTICLE*) p)->f28 = 0.0f;
					r = (float) rand() * RAND_UNIT_453470 * ((D3_PARTICLE_EMITTER*) e)->f_6c;
				}
				v[0] = v[0] * r;
				v[1] = v[1] * r;
				v[2] = ((D3_PARTICLE_EMITTER*) e)->f_70;
				v[0] -= ((D3_EMITTER_PARTICLE*) p)->f20;
				v[1] -= ((D3_EMITTER_PARTICLE*) p)->f24;
				v[2] -= ((D3_EMITTER_PARTICLE*) p)->f28;
				d3_NormalizeVector(v);
				((D3_EMITTER_PARTICLE*) p)->f00 = v[0] * len;
				((D3_EMITTER_PARTICLE*) p)->f04 = v[1] * len;
				((D3_EMITTER_PARTICLE*) p)->f08 = v[2] * len;
			}
			else {
				if (((D3_PARTICLE_EMITTER*) e)->f_68 != flt_0_0) {
					r = (float) rand() * RAND_UNIT_453470 * ((D3_PARTICLE_EMITTER*) e)->f_68;
					((D3_EMITTER_PARTICLE*) p)->f20 = v[0] * r;
					((D3_EMITTER_PARTICLE*) p)->f24 = v[1] * r;
					((D3_EMITTER_PARTICLE*) p)->f28 = v[2] * r;
					r = r * ((D3_PARTICLE_EMITTER*) e)->f_44;
				}
				else {
					((D3_EMITTER_PARTICLE*) p)->f20 = 0.0f;
					((D3_EMITTER_PARTICLE*) p)->f24 = 0.0f;
					((D3_EMITTER_PARTICLE*) p)->f28 = 0.0f;
					r = (float) rand() * RAND_UNIT_453470 * ((D3_PARTICLE_EMITTER*) e)->f_6c;
				}
				v[0] = v[0] * r;
				v[1] = v[1] * r;
				v[2] = ((D3_PARTICLE_EMITTER*) e)->f_70;
				v[0] -= ((D3_EMITTER_PARTICLE*) p)->f20;
				v[1] -= ((D3_EMITTER_PARTICLE*) p)->f24;
				v[2] -= ((D3_EMITTER_PARTICLE*) p)->f28;
				d3_NormalizeVector(v);
				r = (float) rand() * RAND_UNIT_453470;
				((D3_EMITTER_PARTICLE*) p)->f34.s32 =
					((double) tick - (float) ((D3_PARTICLE_EMITTER*) e)->lifetimeEndAge * r);
				r = r * ((D3_PARTICLE_EMITTER*) e)->f_70;
				((D3_EMITTER_PARTICLE*) p)->f20 += v[0] * r;
				((D3_EMITTER_PARTICLE*) p)->f24 += v[1] * r;
				((D3_EMITTER_PARTICLE*) p)->f28 += v[2] * r;
				((D3_EMITTER_PARTICLE*) p)->f00 = v[0] * len;
				((D3_EMITTER_PARTICLE*) p)->f04 = v[1] * len;
				((D3_EMITTER_PARTICLE*) p)->f08 = v[2] * len;
			}
			v[0] = (float) rand() * RAND_UNIT_453470;
			v[1] = (float) rand() * RAND_UNIT_453470;
			v[2] = (float) rand() * RAND_UNIT_453470;
			v[0] *= ((D3_PARTICLE_EMITTER*) e)->initialVelocityRangeX;
			v[1] *= ((D3_PARTICLE_EMITTER*) e)->initialVelocityRangeY;
			v[2] *= ((D3_PARTICLE_EMITTER*) e)->initialVelocityRangeZ;
			((D3_EMITTER_PARTICLE*) p)->f00 += v[0];
			((D3_EMITTER_PARTICLE*) p)->f04 += v[1];
			((D3_EMITTER_PARTICLE*) p)->f08 += v[2];
			v[0] = sin(((D3_EMITTER_PARTICLE*) p)->f10);
			v[1] = sin(((D3_EMITTER_PARTICLE*) p)->f14);
			v[2] = sin(((D3_EMITTER_PARTICLE*) p)->f18);
			v[3] = sin(((D3_EMITTER_PARTICLE*) p)->f1c);
			((D3_EMITTER_PARTICLE*) p)->f38 = v[0] * ((D3_PARTICLE_EMITTER*) e)->f_48 + ((D3_EMITTER_PARTICLE*) p)->f20;
			((D3_EMITTER_PARTICLE*) p)->f3c = v[1] * ((D3_PARTICLE_EMITTER*) e)->f_4c + ((D3_EMITTER_PARTICLE*) p)->f24;
			((D3_EMITTER_PARTICLE*) p)->f40.f32 =
				v[2] * ((D3_PARTICLE_EMITTER*) e)->f_50 + ((D3_EMITTER_PARTICLE*) p)->f28;
			((D3_EMITTER_PARTICLE*) p)->f48 =
				v[3] * ((D3_PARTICLE_EMITTER*) e)->f_54 + ((D3_PARTICLE_EMITTER*) e)->f_e4.f32;
			((D3_EMITTER_PARTICLE*) p)->flags |= 1;
		}
		else {
			unsigned int d;

			d = tick - ((D3_EMITTER_PARTICLE*) p)->f30;
			dt = d;
			if (dt > 150.0f) {
				((D3_EMITTER_PARTICLE*) p)->f34.u32 += tick - ((D3_EMITTER_PARTICLE*) p)->f30;
				dt = 0.0f;
			}
			age = (tick - ((D3_EMITTER_PARTICLE*) p)->f34.u32);
			((D3_EMITTER_PARTICLE*) p)->f30 = tick;
			if (((D3_PARTICLE_EMITTER*) e)->f_d4 & 0x1f) {
				((D3_EMITTER_PARTICLE*) p)->f50 = ((age / (((D3_PARTICLE_EMITTER*) e)->f_d4 & 0x1f)) % cnt);
			}
			((D3_EMITTER_PARTICLE*) p)->f10 += dt * ((D3_PARTICLE_EMITTER*) e)->f_58;
			((D3_EMITTER_PARTICLE*) p)->f14 += dt * ((D3_PARTICLE_EMITTER*) e)->f_5c;
			((D3_EMITTER_PARTICLE*) p)->f18 += dt * ((D3_PARTICLE_EMITTER*) e)->f_60;
			((D3_EMITTER_PARTICLE*) p)->f1c += dt * ((D3_PARTICLE_EMITTER*) e)->f_64;
			((D3_EMITTER_PARTICLE*) p)->f10 = fmod(((D3_EMITTER_PARTICLE*) p)->f10, 6.2831854820251465);
			((D3_EMITTER_PARTICLE*) p)->f14 = fmod(((D3_EMITTER_PARTICLE*) p)->f14, 6.2831854820251465);
			((D3_EMITTER_PARTICLE*) p)->f18 = fmod(((D3_EMITTER_PARTICLE*) p)->f18, 6.2831854820251465);
			((D3_EMITTER_PARTICLE*) p)->f1c = fmod(((D3_EMITTER_PARTICLE*) p)->f1c, 6.2831854820251465);
			((D3_EMITTER_PARTICLE*) p)->f0c =
				fmod(((D3_EMITTER_PARTICLE*) p)->f0c + dt * ((D3_PARTICLE_EMITTER*) e)->f_bc, 6.2831854820251465);
			((D3_EMITTER_PARTICLE*) p)->f00 += dt * ((D3_PARTICLE_EMITTER*) e)->accelerationX;
			((D3_EMITTER_PARTICLE*) p)->f04 += dt * ((D3_PARTICLE_EMITTER*) e)->accelerationY;
			((D3_EMITTER_PARTICLE*) p)->f08 += dt * ((D3_PARTICLE_EMITTER*) e)->accelerationZ;
			v[0] = ((D3_PARTICLE_EMITTER*) e)->baseVelocityX + ((D3_EMITTER_PARTICLE*) p)->f00;
			v[1] = ((D3_PARTICLE_EMITTER*) e)->baseVelocityY + ((D3_EMITTER_PARTICLE*) p)->f04;
			v[2] = ((D3_PARTICLE_EMITTER*) e)->baseVelocityZ + ((D3_EMITTER_PARTICLE*) p)->f08;
			((D3_EMITTER_PARTICLE*) p)->f20 += dt * v[0];
			((D3_EMITTER_PARTICLE*) p)->f24 += dt * v[1];
			((D3_EMITTER_PARTICLE*) p)->f28 += dt * v[2];
			v[0] = sin(((D3_EMITTER_PARTICLE*) p)->f10);
			v[1] = sin(((D3_EMITTER_PARTICLE*) p)->f14);
			v[2] = sin(((D3_EMITTER_PARTICLE*) p)->f18);
			v[3] = sin(((D3_EMITTER_PARTICLE*) p)->f1c);
			((D3_EMITTER_PARTICLE*) p)->f38 = v[0] * ((D3_PARTICLE_EMITTER*) e)->f_48 + ((D3_EMITTER_PARTICLE*) p)->f20;
			((D3_EMITTER_PARTICLE*) p)->f3c = v[1] * ((D3_PARTICLE_EMITTER*) e)->f_4c + ((D3_EMITTER_PARTICLE*) p)->f24;
			((D3_EMITTER_PARTICLE*) p)->f40.f32 =
				v[2] * ((D3_PARTICLE_EMITTER*) e)->f_50 + ((D3_EMITTER_PARTICLE*) p)->f28;
			((D3_EMITTER_PARTICLE*) p)->f48 =
				v[3] * ((D3_PARTICLE_EMITTER*) e)->f_54 + ((D3_PARTICLE_EMITTER*) e)->f_e4.f32;
			((D3_EMITTER_PARTICLE*) p)->f44 =
				((D3_PARTICLE_EMITTER*) e)->f_b8 * (float) sin(((D3_EMITTER_PARTICLE*) p)->f0c) +
				((D3_PARTICLE_EMITTER*) e)->f_c0;
			if ((((D3_PARTICLE_EMITTER*) e)->f_b0.f32 < 0.0f &&
				 ((D3_EMITTER_PARTICLE*) p)->f40.f32 < ((D3_PARTICLE_EMITTER*) e)->f_b0.f32) ||
				(((D3_PARTICLE_EMITTER*) e)->f_b0.f32 > 0.0f &&
				 ((D3_EMITTER_PARTICLE*) p)->f40.f32 > ((D3_PARTICLE_EMITTER*) e)->f_b0.f32)) {
				((D3_EMITTER_PARTICLE*) p)->f40.s32 = ((D3_PARTICLE_EMITTER*) e)->f_b0.s32;
				((D3_EMITTER_PARTICLE*) p)->f00 *= ((D3_PARTICLE_EMITTER*) e)->limitVelocityScaleX;
				((D3_EMITTER_PARTICLE*) p)->f04 *= ((D3_PARTICLE_EMITTER*) e)->limitVelocityScaleY;
				((D3_EMITTER_PARTICLE*) p)->f08 *= ((D3_PARTICLE_EMITTER*) e)->limitVelocityScaleZ;
			}
			if (age < ((D3_PARTICLE_EMITTER*) e)->fadeInEndAge) {
				p[0x4f] = (char) MAX(
					0.0f,
					MIN(255.0f,
						(1.0f - (float) (*(int*) (e + 0xc4) - age) * *(float*) (e + 0x38)) * *(float*) (p + 0x44))
				);
			}
			else if (age < ((D3_PARTICLE_EMITTER*) e)->fadeOutStartAge) {
				p[0x4f] = (char) MAX(0.0f, MIN(255.0f, *(float*) (p + 0x44)));
			}
			else if (age < ((D3_PARTICLE_EMITTER*) e)->lifetimeEndAge) {
				p[0x4f] = (char) MAX(
					0.0f,
					MIN(255.0f, (float) (*(int*) (e + 0xcc) - age) * *(float*) (p + 0x44) * *(float*) (e + 0x3c))
				);
			}
			else {
				((D3_EMITTER_PARTICLE*) p)->flags &= 0xfe;
				(((D3_PARTICLE_EMITTER*) e)->f_20.s32)++;
			}
		}
	}
	if (((D3_PARTICLE_EMITTER*) e)->f_d4 & 0x20) {
		((D3_PARTICLE_EMITTER*) e)->f_d4 &= 0xdf;
	}
	if (((D3_PARTICLE_EMITTER*) e)->f_d5 & 2) {
		((D3_PARTICLE_EMITTER*) e)->f_d5 &= 0xfd;
	}
	((D3_PARTICLE_EMITTER*) e)->tickOrColor.u32 = tick;
	return (((D3_PARTICLE_EMITTER*) e)->f_d5 & 1) && ((D3_PARTICLE_EMITTER*) e)->f_20.s32 >= wanted ? 0 : 1;
}
