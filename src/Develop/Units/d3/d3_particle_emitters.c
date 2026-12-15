#include "Develop/Units/d3/d3_emitter_particle.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_particle_emitter.h"
extern const float flt_0_0;
#include <math.h>

#define GOLDTL_MIN(a, b) ((a) < (b) ? (a) : (b))
#define GOLDTL_MAX(a, b) ((a) > (b) ? (a) : (b))

int rand(void);

typedef struct EMITTER_PARTICLE {
	float velocityX;
	float velocityY;
	float velocityZ;
	float opacityPhase;
	float positionPhaseX;
	float positionPhaseY;
	float positionPhaseZ;
	float sizePhase;
	float positionX;
	float positionY;
	float positionZ;
	float f2c;
	unsigned int lastUpdateTick;
	unsigned int birthTick;
	float renderPositionX;
	float renderPositionY;
	float renderPositionZ;
	float opacity;
	float f48;
	char f4c;
	char f4d;
	char f4e;
	char f4f;
	char animationFrame;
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
	float positionAmplitudeX;
	float positionAmplitudeY;
	float positionAmplitudeZ;
	float sizeAmplitude;
	float positionPhaseRateX;
	float positionPhaseRateY;
	float positionPhaseRateZ;
	float sizePhaseRate;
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
	float positionLimitZ;
	float particleCapacityFraction;
	float opacityAmplitude;
	float opacityPhaseRate;
	float baseOpacity;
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
	lim = (e->d4 & 0x80) ? (int) (e->count * e->particleCapacityFraction) : e->count;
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
			p->positionPhaseX = (float) rand() * *(float*) ADDR_662A18 * *(float*) d3_TwoPi;
			p->positionPhaseY = (float) rand() * *(float*) ADDR_662A18 * *(float*) d3_TwoPi;
			p->positionPhaseZ = (float) rand() * *(float*) ADDR_662A18 * *(float*) d3_TwoPi;
			p->sizePhase = (float) rand() * *(float*) ADDR_662A18 * *(float*) d3_TwoPi;
			p->opacityPhase = (float) rand() * *(float*) ADDR_662A18 * *(float*) d3_TwoPi;
			p->animationFrame = (i % den);
			p->f4e = ((rand() & e->d3) + e->d2);
			p->f4d = ((rand() & e->d3) + e->d1);
			p->f4c = ((rand() & e->d3) + e->d0);
			p->f4f = 0;
			p->lastUpdateTick = t;
			v[0] = (float) rand() * *(float*) ADDR_662A18 - 0.5f;
			v[1] = (float) rand() * *(float*) ADDR_662A18 - 0.5f;
			v[2] = (float) rand() * *(float*) ADDR_662A18 - 0.5f;
			d3_NormalizeVector(v);
			if (!(e->d4 & 0x60)) {
				p->birthTick = t;
				p->positionX = v[0] * (e->f68 * 1.0f);
				p->positionY = v[1] * (e->f68 * 1.0f);
				p->positionZ = v[2] * (e->f68 * 1.0f);
			}
			else {
				r = (float) rand() * *(float*) ADDR_662A18;
				p->birthTick = (int) ((double) t - e->lifetimeEndAge * r);
				lo = GOLDTL_MIN(e->f68, e->f6c);
				hi = GOLDTL_MAX(e->f68, e->f6c);
				r = lo + (hi - lo) * r;
				p->positionX = v[0] * r;
				p->positionY = v[1] * r;
				p->positionZ = v[2] * r;
			}
			p->velocityX = v[0] * len;
			p->velocityY = v[1] * len;
			p->velocityZ = v[2] * len;
			v[0] = (float) rand() * *(float*) ADDR_662A18;
			v[1] = (float) rand() * *(float*) ADDR_662A18;
			v[2] = (float) rand() * *(float*) ADDR_662A18;
			v[0] *= e->f8c;
			v[1] *= e->f90;
			v[2] *= e->f94;
			p->velocityX += v[0];
			p->velocityY += v[1];
			p->velocityZ += v[2];
			v[0] = sin(p->positionPhaseX);
			v[1] = sin(p->positionPhaseY);
			v[2] = sin(p->positionPhaseZ);
			v[3] = sin(p->sizePhase);
			p->renderPositionX = v[0] * e->positionAmplitudeX + p->positionX;
			p->renderPositionY = v[1] * e->positionAmplitudeY + p->positionY;
			p->renderPositionZ = v[2] * e->positionAmplitudeZ + p->positionZ;
			p->f48 = v[3] * e->sizeAmplitude + e->fe4;
			p->flags = p->flags | 1;
		}
		else {
			unsigned int d;

			d = t - p->lastUpdateTick;
			dt = d;
			if (dt > 150.0f) {
				p->birthTick += t - p->lastUpdateTick;
				dt = 0.0f;
			}
			age = (t - p->birthTick);
			p->lastUpdateTick = t;
			if (e->d4 & 0x1f) {
				p->animationFrame = ((age / (e->d4 & 0x1f)) % den);
			}
			p->positionPhaseX += dt * e->positionPhaseRateX;
			p->positionPhaseY += dt * e->positionPhaseRateY;
			p->positionPhaseZ += dt * e->positionPhaseRateZ;
			p->sizePhase += dt * e->sizePhaseRate;
			p->positionPhaseX = fmod(p->positionPhaseX, 6.283185307179586);
			p->positionPhaseY = fmod(p->positionPhaseY, 6.283185307179586);
			p->positionPhaseZ = fmod(p->positionPhaseZ, 6.283185307179586);
			p->sizePhase = fmod(p->sizePhase, 6.283185307179586);
			p->opacityPhase = fmod(p->opacityPhase + dt * e->opacityPhaseRate, 6.283185307179586);
			p->velocityX += dt * e->f98;
			p->velocityY += dt * e->f9c;
			p->velocityZ += dt * e->fa0;
			v[0] = e->f80 + p->velocityX;
			v[1] = e->f84 + p->velocityY;
			v[2] = e->f88 + p->velocityZ;
			p->positionX += dt * v[0];
			p->positionY += dt * v[1];
			p->positionZ += dt * v[2];
			v[0] = sin(p->positionPhaseX);
			v[1] = sin(p->positionPhaseY);
			v[2] = sin(p->positionPhaseZ);
			v[3] = sin(p->sizePhase);
			p->renderPositionX = v[0] * e->positionAmplitudeX + p->positionX;
			p->renderPositionY = v[1] * e->positionAmplitudeY + p->positionY;
			p->renderPositionZ = v[2] * e->positionAmplitudeZ + p->positionZ;
			p->f48 = v[3] * e->sizeAmplitude + e->fe4;
			p->opacity = (float) sin(p->opacityPhase) * e->opacityAmplitude + e->baseOpacity;
			if ((e->positionLimitZ < flt_0_0 && p->renderPositionZ < e->positionLimitZ) ||
				(e->positionLimitZ > flt_0_0 && p->renderPositionZ > e->positionLimitZ)) {
				p->renderPositionZ = e->positionLimitZ;
				p->velocityX *= e->fa4;
				p->velocityY *= e->fa8;
				p->velocityZ *= e->fac;
			}
			if (age < e->fadeInEndAge) {
				p->f4f = (char) GOLDTL_MAX(
					0.0f,
					GOLDTL_MIN(255.0f, (1.0f - (float) (e->fadeInEndAge - age) * e->fadeInReciprocal) * p->opacity)
				);
			}
			else if (age < e->fadeOutStartAge) {
				p->f4f = (char) GOLDTL_MAX(0.0f, GOLDTL_MIN(255.0f, p->opacity));
			}
			else if (age < e->lifetimeEndAge) {
				r = (float) (e->lifetimeEndAge - age) * p->opacity;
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
char d3_UpdateDriftEmitter(void* emitter_arg, unsigned int tick)
{
	char* emitter;
	char* particle;
	int spawned_count;
	int frame_count;
	int slot_index;
	int spawn_limit;
	int age;
	float elapsed_ticks;
	float drift_speed;
	float spawn_scale;
	float direction_length;
	float scratch_vector[4];

	emitter = emitter_arg;
	frame_count = 1;
	if (((D3_PARTICLE_EMITTER*) emitter)->tickOrColor.s32 == tick) {
		return 1;
	}
	direction_length = sqrt(
		((D3_PARTICLE_EMITTER*) emitter)->f_74 * ((D3_PARTICLE_EMITTER*) emitter)->f_74 +
		((D3_PARTICLE_EMITTER*) emitter)->f_78 * ((D3_PARTICLE_EMITTER*) emitter)->f_78 +
		((D3_PARTICLE_EMITTER*) emitter)->f_7c * ((D3_PARTICLE_EMITTER*) emitter)->f_7c
	);
	drift_speed = direction_length;
	if (((D3_PARTICLE_EMITTER*) emitter)->f_d4 & 0x80) {
		spawn_limit =
			((float) ((D3_PARTICLE_EMITTER*) emitter)->particleCapacity *
			 ((D3_PARTICLE_EMITTER*) emitter)->particleCapacityFraction);
	}
	else {
		spawn_limit = ((D3_PARTICLE_EMITTER*) emitter)->particleCapacity;
	}
	if ((int) ((D3_PARTICLE_EMITTER*) emitter)->f_dc != 0 &&
		*(unsigned char*) ((int) ((D3_PARTICLE_EMITTER*) emitter)->f_dc + 0x5c) > 0) {
		frame_count = *(unsigned char*) ((int) ((D3_PARTICLE_EMITTER*) emitter)->f_dc + 0x5c);
	}
	((D3_PARTICLE_EMITTER*) emitter)->fadeInReciprocal = 1.0f / (float) ((D3_PARTICLE_EMITTER*) emitter)->fadeInEndAge;
	((D3_PARTICLE_EMITTER*) emitter)->fadeOutReciprocal =
		1.0f /
		(float) (((D3_PARTICLE_EMITTER*) emitter)->lifetimeEndAge - ((D3_PARTICLE_EMITTER*) emitter)->fadeOutStartAge);
	((D3_PARTICLE_EMITTER*) emitter)->f_40 = 1.0f / ((D3_PARTICLE_EMITTER*) emitter)->f_70;
	((D3_PARTICLE_EMITTER*) emitter)->f_44 =
		((D3_PARTICLE_EMITTER*) emitter)->f_6c / ((D3_PARTICLE_EMITTER*) emitter)->f_68;
	particle = ((D3_PARTICLE_EMITTER*) emitter)->particles;
	spawned_count = 0;
	for (slot_index = 0; slot_index < ((D3_PARTICLE_EMITTER*) emitter)->particleCapacity;
		 slot_index++, particle += STRIDE_453470) {
		if (!(((D3_EMITTER_PARTICLE*) particle)->flags & 1)) {
			if (spawned_count >= spawn_limit) {
				continue;
			}
			if (((D3_PARTICLE_EMITTER*) emitter)->f_d4 & 0x80 && !(((D3_PARTICLE_EMITTER*) emitter)->f_d5 & 2)) {
				continue;
			}
			spawned_count++;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseX = (float) rand() * RAND_UNIT_453470 * TWO_PI_F_453470;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseY = (float) rand() * RAND_UNIT_453470 * TWO_PI_F_453470;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ = (float) rand() * RAND_UNIT_453470 * TWO_PI_F_453470;
			((D3_EMITTER_PARTICLE*) particle)->sizePhase = (float) rand() * RAND_UNIT_453470 * TWO_PI_F_453470;
			((D3_EMITTER_PARTICLE*) particle)->opacityPhase = (float) rand() * RAND_UNIT_453470 * TWO_PI_F_453470;
			((D3_EMITTER_PARTICLE*) particle)->animationFrame = (slot_index % frame_count);
			((D3_EMITTER_PARTICLE*) particle)->f4e =
				(unsigned char) (rand() & ((D3_PARTICLE_EMITTER*) emitter)->f_d0.u8[3]) +
				((D3_PARTICLE_EMITTER*) emitter)->f_d0.u8[2];
			((D3_EMITTER_PARTICLE*) particle)->f4d =
				(unsigned char) (rand() & ((D3_PARTICLE_EMITTER*) emitter)->f_d0.u8[3]) +
				((D3_PARTICLE_EMITTER*) emitter)->f_d0.u8[1];
			((D3_EMITTER_PARTICLE*) particle)->f4c =
				(unsigned char) (rand() & ((D3_PARTICLE_EMITTER*) emitter)->f_d0.u8[3]) +
				((D3_PARTICLE_EMITTER*) emitter)->f_d0.u8[0];
			((D3_EMITTER_PARTICLE*) particle)->f4f.u8 = 0;
			((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick = tick;
			scratch_vector[0] = (float) rand() * RAND_UNIT_453470 - 0.5f;
			scratch_vector[1] = (float) rand() * RAND_UNIT_453470 - 0.5f;
			scratch_vector[2] = 0.0f;
			d3_NormalizeVector(scratch_vector);
			if (!(((D3_PARTICLE_EMITTER*) emitter)->f_d4 & 0x60)) {
				((D3_EMITTER_PARTICLE*) particle)->birthTick.u32 = tick;
				spawn_scale = (float) rand() * RAND_UNIT_453470 * ((D3_PARTICLE_EMITTER*) emitter)->f_68;
				((D3_EMITTER_PARTICLE*) particle)->positionX = scratch_vector[0] * spawn_scale;
				((D3_EMITTER_PARTICLE*) particle)->positionY = scratch_vector[1] * spawn_scale;
				((D3_EMITTER_PARTICLE*) particle)->positionZ = scratch_vector[2] * spawn_scale;
				if (((D3_PARTICLE_EMITTER*) emitter)->f_68 != flt_0_0) {
					spawn_scale = spawn_scale * ((D3_PARTICLE_EMITTER*) emitter)->f_44;
				}
				else {
					((D3_EMITTER_PARTICLE*) particle)->positionX = 0.0f;
					((D3_EMITTER_PARTICLE*) particle)->positionY = 0.0f;
					((D3_EMITTER_PARTICLE*) particle)->positionZ = 0.0f;
					spawn_scale = (float) rand() * RAND_UNIT_453470 * ((D3_PARTICLE_EMITTER*) emitter)->f_6c;
				}
				scratch_vector[0] = scratch_vector[0] * spawn_scale;
				scratch_vector[1] = scratch_vector[1] * spawn_scale;
				scratch_vector[2] = ((D3_PARTICLE_EMITTER*) emitter)->f_70;
				scratch_vector[0] -= ((D3_EMITTER_PARTICLE*) particle)->positionX;
				scratch_vector[1] -= ((D3_EMITTER_PARTICLE*) particle)->positionY;
				scratch_vector[2] -= ((D3_EMITTER_PARTICLE*) particle)->positionZ;
				d3_NormalizeVector(scratch_vector);
				((D3_EMITTER_PARTICLE*) particle)->velocityX = scratch_vector[0] * drift_speed;
				((D3_EMITTER_PARTICLE*) particle)->velocityY = scratch_vector[1] * drift_speed;
				((D3_EMITTER_PARTICLE*) particle)->velocityZ = scratch_vector[2] * drift_speed;
			}
			else {
				if (((D3_PARTICLE_EMITTER*) emitter)->f_68 != flt_0_0) {
					spawn_scale = (float) rand() * RAND_UNIT_453470 * ((D3_PARTICLE_EMITTER*) emitter)->f_68;
					((D3_EMITTER_PARTICLE*) particle)->positionX = scratch_vector[0] * spawn_scale;
					((D3_EMITTER_PARTICLE*) particle)->positionY = scratch_vector[1] * spawn_scale;
					((D3_EMITTER_PARTICLE*) particle)->positionZ = scratch_vector[2] * spawn_scale;
					spawn_scale = spawn_scale * ((D3_PARTICLE_EMITTER*) emitter)->f_44;
				}
				else {
					((D3_EMITTER_PARTICLE*) particle)->positionX = 0.0f;
					((D3_EMITTER_PARTICLE*) particle)->positionY = 0.0f;
					((D3_EMITTER_PARTICLE*) particle)->positionZ = 0.0f;
					spawn_scale = (float) rand() * RAND_UNIT_453470 * ((D3_PARTICLE_EMITTER*) emitter)->f_6c;
				}
				scratch_vector[0] = scratch_vector[0] * spawn_scale;
				scratch_vector[1] = scratch_vector[1] * spawn_scale;
				scratch_vector[2] = ((D3_PARTICLE_EMITTER*) emitter)->f_70;
				scratch_vector[0] -= ((D3_EMITTER_PARTICLE*) particle)->positionX;
				scratch_vector[1] -= ((D3_EMITTER_PARTICLE*) particle)->positionY;
				scratch_vector[2] -= ((D3_EMITTER_PARTICLE*) particle)->positionZ;
				d3_NormalizeVector(scratch_vector);
				spawn_scale = (float) rand() * RAND_UNIT_453470;
				((D3_EMITTER_PARTICLE*) particle)->birthTick.s32 =
					((double) tick - (float) ((D3_PARTICLE_EMITTER*) emitter)->lifetimeEndAge * spawn_scale);
				spawn_scale = spawn_scale * ((D3_PARTICLE_EMITTER*) emitter)->f_70;
				((D3_EMITTER_PARTICLE*) particle)->positionX += scratch_vector[0] * spawn_scale;
				((D3_EMITTER_PARTICLE*) particle)->positionY += scratch_vector[1] * spawn_scale;
				((D3_EMITTER_PARTICLE*) particle)->positionZ += scratch_vector[2] * spawn_scale;
				((D3_EMITTER_PARTICLE*) particle)->velocityX = scratch_vector[0] * drift_speed;
				((D3_EMITTER_PARTICLE*) particle)->velocityY = scratch_vector[1] * drift_speed;
				((D3_EMITTER_PARTICLE*) particle)->velocityZ = scratch_vector[2] * drift_speed;
			}
			scratch_vector[0] = (float) rand() * RAND_UNIT_453470;
			scratch_vector[1] = (float) rand() * RAND_UNIT_453470;
			scratch_vector[2] = (float) rand() * RAND_UNIT_453470;
			scratch_vector[0] *= ((D3_PARTICLE_EMITTER*) emitter)->initialVelocityRangeX;
			scratch_vector[1] *= ((D3_PARTICLE_EMITTER*) emitter)->initialVelocityRangeY;
			scratch_vector[2] *= ((D3_PARTICLE_EMITTER*) emitter)->initialVelocityRangeZ;
			((D3_EMITTER_PARTICLE*) particle)->velocityX += scratch_vector[0];
			((D3_EMITTER_PARTICLE*) particle)->velocityY += scratch_vector[1];
			((D3_EMITTER_PARTICLE*) particle)->velocityZ += scratch_vector[2];
			scratch_vector[0] = sin(((D3_EMITTER_PARTICLE*) particle)->positionPhaseX);
			scratch_vector[1] = sin(((D3_EMITTER_PARTICLE*) particle)->positionPhaseY);
			scratch_vector[2] = sin(((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ);
			scratch_vector[3] = sin(((D3_EMITTER_PARTICLE*) particle)->sizePhase);
			((D3_EMITTER_PARTICLE*) particle)->renderPositionX =
				scratch_vector[0] * ((D3_PARTICLE_EMITTER*) emitter)->positionAmplitudeX +
				((D3_EMITTER_PARTICLE*) particle)->positionX;
			((D3_EMITTER_PARTICLE*) particle)->renderPositionY =
				scratch_vector[1] * ((D3_PARTICLE_EMITTER*) emitter)->positionAmplitudeY +
				((D3_EMITTER_PARTICLE*) particle)->positionY;
			((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.f32 =
				scratch_vector[2] * ((D3_PARTICLE_EMITTER*) emitter)->positionAmplitudeZ +
				((D3_EMITTER_PARTICLE*) particle)->positionZ;
			((D3_EMITTER_PARTICLE*) particle)->f48 =
				scratch_vector[3] * ((D3_PARTICLE_EMITTER*) emitter)->sizeAmplitude +
				((D3_PARTICLE_EMITTER*) emitter)->f_e4.f32;
			((D3_EMITTER_PARTICLE*) particle)->flags |= 1;
		}
		else {
			unsigned int tick_delta;

			tick_delta = tick - ((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick;
			elapsed_ticks = tick_delta;
			if (elapsed_ticks > 150.0f) {
				((D3_EMITTER_PARTICLE*) particle)->birthTick.u32 +=
					tick - ((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick;
				elapsed_ticks = 0.0f;
			}
			age = (tick - ((D3_EMITTER_PARTICLE*) particle)->birthTick.u32);
			((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick = tick;
			if (((D3_PARTICLE_EMITTER*) emitter)->f_d4 & 0x1f) {
				((D3_EMITTER_PARTICLE*) particle)->animationFrame =
					((age / (((D3_PARTICLE_EMITTER*) emitter)->f_d4 & 0x1f)) % frame_count);
			}
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseX +=
				elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->positionPhaseRateX;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseY +=
				elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->positionPhaseRateY;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ +=
				elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->positionPhaseRateZ;
			((D3_EMITTER_PARTICLE*) particle)->sizePhase +=
				elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->sizePhaseRate;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseX =
				fmod(((D3_EMITTER_PARTICLE*) particle)->positionPhaseX, 6.2831854820251465);
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseY =
				fmod(((D3_EMITTER_PARTICLE*) particle)->positionPhaseY, 6.2831854820251465);
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ =
				fmod(((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ, 6.2831854820251465);
			((D3_EMITTER_PARTICLE*) particle)->sizePhase =
				fmod(((D3_EMITTER_PARTICLE*) particle)->sizePhase, 6.2831854820251465);
			((D3_EMITTER_PARTICLE*) particle)->opacityPhase = fmod(
				((D3_EMITTER_PARTICLE*) particle)->opacityPhase +
					elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->opacityPhaseRate,
				6.2831854820251465
			);
			((D3_EMITTER_PARTICLE*) particle)->velocityX +=
				elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->accelerationX;
			((D3_EMITTER_PARTICLE*) particle)->velocityY +=
				elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->accelerationY;
			((D3_EMITTER_PARTICLE*) particle)->velocityZ +=
				elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->accelerationZ;
			scratch_vector[0] =
				((D3_PARTICLE_EMITTER*) emitter)->baseVelocityX + ((D3_EMITTER_PARTICLE*) particle)->velocityX;
			scratch_vector[1] =
				((D3_PARTICLE_EMITTER*) emitter)->baseVelocityY + ((D3_EMITTER_PARTICLE*) particle)->velocityY;
			scratch_vector[2] =
				((D3_PARTICLE_EMITTER*) emitter)->baseVelocityZ + ((D3_EMITTER_PARTICLE*) particle)->velocityZ;
			((D3_EMITTER_PARTICLE*) particle)->positionX += elapsed_ticks * scratch_vector[0];
			((D3_EMITTER_PARTICLE*) particle)->positionY += elapsed_ticks * scratch_vector[1];
			((D3_EMITTER_PARTICLE*) particle)->positionZ += elapsed_ticks * scratch_vector[2];
			scratch_vector[0] = sin(((D3_EMITTER_PARTICLE*) particle)->positionPhaseX);
			scratch_vector[1] = sin(((D3_EMITTER_PARTICLE*) particle)->positionPhaseY);
			scratch_vector[2] = sin(((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ);
			scratch_vector[3] = sin(((D3_EMITTER_PARTICLE*) particle)->sizePhase);
			((D3_EMITTER_PARTICLE*) particle)->renderPositionX =
				scratch_vector[0] * ((D3_PARTICLE_EMITTER*) emitter)->positionAmplitudeX +
				((D3_EMITTER_PARTICLE*) particle)->positionX;
			((D3_EMITTER_PARTICLE*) particle)->renderPositionY =
				scratch_vector[1] * ((D3_PARTICLE_EMITTER*) emitter)->positionAmplitudeY +
				((D3_EMITTER_PARTICLE*) particle)->positionY;
			((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.f32 =
				scratch_vector[2] * ((D3_PARTICLE_EMITTER*) emitter)->positionAmplitudeZ +
				((D3_EMITTER_PARTICLE*) particle)->positionZ;
			((D3_EMITTER_PARTICLE*) particle)->f48 =
				scratch_vector[3] * ((D3_PARTICLE_EMITTER*) emitter)->sizeAmplitude +
				((D3_PARTICLE_EMITTER*) emitter)->f_e4.f32;
			((D3_EMITTER_PARTICLE*) particle)->opacity =
				((D3_PARTICLE_EMITTER*) emitter)->opacityAmplitude *
					(float) sin(((D3_EMITTER_PARTICLE*) particle)->opacityPhase) +
				((D3_PARTICLE_EMITTER*) emitter)->baseOpacity;
			if ((((D3_PARTICLE_EMITTER*) emitter)->positionLimitZ.f32 < 0.0f &&
				 ((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.f32 <
					 ((D3_PARTICLE_EMITTER*) emitter)->positionLimitZ.f32) ||
				(((D3_PARTICLE_EMITTER*) emitter)->positionLimitZ.f32 > 0.0f &&
				 ((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.f32 >
					 ((D3_PARTICLE_EMITTER*) emitter)->positionLimitZ.f32)) {
				((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.s32 =
					((D3_PARTICLE_EMITTER*) emitter)->positionLimitZ.s32;
				((D3_EMITTER_PARTICLE*) particle)->velocityX *= ((D3_PARTICLE_EMITTER*) emitter)->limitVelocityScaleX;
				((D3_EMITTER_PARTICLE*) particle)->velocityY *= ((D3_PARTICLE_EMITTER*) emitter)->limitVelocityScaleY;
				((D3_EMITTER_PARTICLE*) particle)->velocityZ *= ((D3_PARTICLE_EMITTER*) emitter)->limitVelocityScaleZ;
			}
			if (age < ((D3_PARTICLE_EMITTER*) emitter)->fadeInEndAge) {
				particle[0x4f] = (char) MAX(
					0.0f,
					MIN(255.0f,
						(1.0f - (float) (*(int*) (emitter + 0xc4) - age) * *(float*) (emitter + 0x38)) *
							*(float*) (particle + 0x44))
				);
			}
			else if (age < ((D3_PARTICLE_EMITTER*) emitter)->fadeOutStartAge) {
				particle[0x4f] = (char) MAX(0.0f, MIN(255.0f, *(float*) (particle + 0x44)));
			}
			else if (age < ((D3_PARTICLE_EMITTER*) emitter)->lifetimeEndAge) {
				particle[0x4f] = (char) MAX(
					0.0f,
					MIN(255.0f,
						(float) (*(int*) (emitter + 0xcc) - age) * *(float*) (particle + 0x44) *
							*(float*) (emitter + 0x3c))
				);
			}
			else {
				((D3_EMITTER_PARTICLE*) particle)->flags &= 0xfe;
				(((D3_PARTICLE_EMITTER*) emitter)->f_20.s32)++;
			}
		}
	}
	if (((D3_PARTICLE_EMITTER*) emitter)->f_d4 & 0x20) {
		((D3_PARTICLE_EMITTER*) emitter)->f_d4 &= 0xdf;
	}
	if (((D3_PARTICLE_EMITTER*) emitter)->f_d5 & 2) {
		((D3_PARTICLE_EMITTER*) emitter)->f_d5 &= 0xfd;
	}
	((D3_PARTICLE_EMITTER*) emitter)->tickOrColor.u32 = tick;
	return (((D3_PARTICLE_EMITTER*) emitter)->f_d5 & 1) && ((D3_PARTICLE_EMITTER*) emitter)->f_20.s32 >= spawn_limit
			   ? 0
			   : 1;
}
