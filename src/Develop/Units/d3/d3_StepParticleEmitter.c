#include "Develop/Units/d3/d3_emitter_particle.h"
#include "Develop/Units/d3/d3_particle_emitter.h"

#include <math.h>
#include <stdlib.h>
#define STRIDE_453D80 0x54
#define RAND_UNIT_453D80 0.000030518f
#define TWO_PI_F_453D80 6.2831855f
#define TWO_PI_D_453D80 6.283185307179586
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Emitter update: integrate every particle slot by the elapsed time, retire
   expired slots, replenish the pool up to the wanted count and write the
   transformed positions. Returns 0 once the slot budget is filled. */
/* ADDRESS: GOLDTL 0x00453d80 */
/* ADDRESS: GOLDDE 0x00449630 */
unsigned char d3_StepParticleEmitter(void* emitterArg, unsigned int tick)
{
	D3_PARTICLE_EMITTER* emitter;
	char* particle;
	int i;
	int cnt;
	int n;
	int wanted;
	int age;
	float dt;
	float fade;
	float r;
	float s1;
	float s2;
	float s3;
	float s4;
	float s[4];
	float t;
	float u;
	float v;
	float w;
	float x;
	float y;
	float z;

	emitter = emitterArg;
	cnt = 1;
	if (emitter->tickOrColor.s32 == tick) {
		return 1;
	}
	if (emitter->f_d4 & 0x80) {
		wanted = ((float) emitter->particleCapacity * emitter->f_b4);
	}
	else {
		wanted = emitter->particleCapacity;
	}
	if (emitter->f_dc != 0 && *(unsigned char*) (emitter->f_dc + 0x5c) > 0) {
		cnt = *(unsigned char*) (emitter->f_dc + 0x5c);
	}
	emitter->fadeInReciprocal = 1.0f / (float) emitter->fadeInEndAge;
	emitter->fadeOutReciprocal = 1.0f / (float) (emitter->lifetimeEndAge - emitter->fadeOutStartAge);
	particle = emitter->particles;
	n = 0;
	i = 0;
	while (i < emitter->particleCapacity) {
		if (!(((D3_EMITTER_PARTICLE*) particle)->flags & 1)) {
			if (n < wanted && (!(emitter->f_d4 & 0x80) || emitter->f_d5 & 2)) {
				n++;
				((D3_EMITTER_PARTICLE*) particle)->f10 = TWO_PI_F_453D80 * ((float) rand() * RAND_UNIT_453D80);
				((D3_EMITTER_PARTICLE*) particle)->f14 = TWO_PI_F_453D80 * ((float) rand() * RAND_UNIT_453D80);
				((D3_EMITTER_PARTICLE*) particle)->f18 = TWO_PI_F_453D80 * ((float) rand() * RAND_UNIT_453D80);
				((D3_EMITTER_PARTICLE*) particle)->f1c = TWO_PI_F_453D80 * ((float) rand() * RAND_UNIT_453D80);
				((D3_EMITTER_PARTICLE*) particle)->f0c = TWO_PI_F_453D80 * ((float) rand() * RAND_UNIT_453D80);
				((D3_EMITTER_PARTICLE*) particle)->f50 = (i % cnt);
				((D3_EMITTER_PARTICLE*) particle)->f4e =
					(unsigned char) (rand() & emitter->f_d0.u8[3]) + emitter->f_d0.u8[2];
				((D3_EMITTER_PARTICLE*) particle)->f4d =
					(unsigned char) (rand() & emitter->f_d0.u8[3]) + emitter->f_d0.u8[1];
				((D3_EMITTER_PARTICLE*) particle)->f4c =
					(unsigned char) (rand() & emitter->f_d0.u8[3]) + emitter->f_d0.u8[0];
				((D3_EMITTER_PARTICLE*) particle)->f4f.u8 = 0;
				((D3_EMITTER_PARTICLE*) particle)->f30 = tick;
				s[0] = 2.0f * ((float) rand() * RAND_UNIT_453D80) - 1.0f;
				s[1] = 2.0f * ((float) rand() * RAND_UNIT_453D80) - 1.0f;
				s[2] = 2.0f * ((float) rand() * RAND_UNIT_453D80) - 1.0f;
				((D3_EMITTER_PARTICLE*) particle)->f20 = s[0] * emitter->f_68;
				((D3_EMITTER_PARTICLE*) particle)->f24 = s[1] * emitter->f_6c;
				((D3_EMITTER_PARTICLE*) particle)->f28 = s[2] * emitter->f_70;
				if (emitter->f_d4 & 0x40) {
					r = (float) rand() * RAND_UNIT_453D80;
					((D3_EMITTER_PARTICLE*) particle)->f34.s32 = ((float) tick - r * (float) emitter->lifetimeEndAge);
				}
				else {
					((D3_EMITTER_PARTICLE*) particle)->f34.u32 = tick;
				}
				((D3_EMITTER_PARTICLE*) particle)->f00 = (float) rand() * RAND_UNIT_453D80;
				((D3_EMITTER_PARTICLE*) particle)->f04 = (float) rand() * RAND_UNIT_453D80;
				((D3_EMITTER_PARTICLE*) particle)->f08 = (float) rand() * RAND_UNIT_453D80;
				((D3_EMITTER_PARTICLE*) particle)->f00 *= emitter->initialVelocityRangeX;
				((D3_EMITTER_PARTICLE*) particle)->f04 *= emitter->initialVelocityRangeY;
				((D3_EMITTER_PARTICLE*) particle)->f08 *= emitter->initialVelocityRangeZ;
				((D3_EMITTER_PARTICLE*) particle)->flags |= 1;
			}
		}
		else {
			dt = (tick - ((D3_EMITTER_PARTICLE*) particle)->f30);
			if (dt > 150.0f) {
				((D3_EMITTER_PARTICLE*) particle)->f34.u32 += tick - ((D3_EMITTER_PARTICLE*) particle)->f30;
				dt = 0.0f;
			}
			((D3_EMITTER_PARTICLE*) particle)->f30 = tick;
			if (emitter->f_d4 & 0x1f) {
				((D3_EMITTER_PARTICLE*) particle)->f50 =
					((int) (tick - ((D3_EMITTER_PARTICLE*) particle)->f34.u32) / (emitter->f_d4 & 0x1f) % cnt);
			}
			((D3_EMITTER_PARTICLE*) particle)->f10 += dt * emitter->f_58;
			((D3_EMITTER_PARTICLE*) particle)->f14 += dt * emitter->f_5c;
			((D3_EMITTER_PARTICLE*) particle)->f18 += dt * emitter->f_60;
			((D3_EMITTER_PARTICLE*) particle)->f1c += dt * emitter->f_64;
			t = ((D3_EMITTER_PARTICLE*) particle)->f10 = fmod(((D3_EMITTER_PARTICLE*) particle)->f10, TWO_PI_D_453D80);
			u = ((D3_EMITTER_PARTICLE*) particle)->f14 = fmod(((D3_EMITTER_PARTICLE*) particle)->f14, TWO_PI_D_453D80);
			v = ((D3_EMITTER_PARTICLE*) particle)->f18 = fmod(((D3_EMITTER_PARTICLE*) particle)->f18, TWO_PI_D_453D80);
			w = ((D3_EMITTER_PARTICLE*) particle)->f1c = fmod(((D3_EMITTER_PARTICLE*) particle)->f1c, TWO_PI_D_453D80);
			((D3_EMITTER_PARTICLE*) particle)->f0c =
				fmod(((D3_EMITTER_PARTICLE*) particle)->f0c + dt * emitter->f_bc, TWO_PI_D_453D80);
			((D3_EMITTER_PARTICLE*) particle)->f00 += dt * emitter->accelerationX;
			((D3_EMITTER_PARTICLE*) particle)->f04 += dt * emitter->accelerationY;
			((D3_EMITTER_PARTICLE*) particle)->f08 += dt * emitter->accelerationZ;
			s[0] = emitter->baseVelocityX + ((D3_EMITTER_PARTICLE*) particle)->f00;
			s[1] = emitter->baseVelocityY + ((D3_EMITTER_PARTICLE*) particle)->f04;
			s[2] = emitter->baseVelocityZ + ((D3_EMITTER_PARTICLE*) particle)->f08;
			((D3_EMITTER_PARTICLE*) particle)->f20 += dt * s[0];
			((D3_EMITTER_PARTICLE*) particle)->f24 += dt * s[1];
			((D3_EMITTER_PARTICLE*) particle)->f28 += dt * s[2];
			s[0] = sin(t);
			s[1] = sin(u);
			s[2] = sin(v);
			s[3] = sin(w);
			((D3_EMITTER_PARTICLE*) particle)->f38 = emitter->f_48 * s[0] + ((D3_EMITTER_PARTICLE*) particle)->f20;
			((D3_EMITTER_PARTICLE*) particle)->f3c = emitter->f_4c * s[1] + ((D3_EMITTER_PARTICLE*) particle)->f24;
			((D3_EMITTER_PARTICLE*) particle)->f40.f32 = emitter->f_50 * s[2] + ((D3_EMITTER_PARTICLE*) particle)->f28;
			((D3_EMITTER_PARTICLE*) particle)->f48 = emitter->f_54 * s[3] + emitter->f_e4.f32;
			((D3_EMITTER_PARTICLE*) particle)->f44 =
				emitter->f_b8 * (float) sin(((D3_EMITTER_PARTICLE*) particle)->f0c) + emitter->f_c0;
			if ((emitter->f_b0.f32 < 0.0f && ((D3_EMITTER_PARTICLE*) particle)->f40.f32 < emitter->f_b0.f32) ||
				(emitter->f_b0.f32 > 0.0f && ((D3_EMITTER_PARTICLE*) particle)->f40.f32 > emitter->f_b0.f32)) {
				((D3_EMITTER_PARTICLE*) particle)->f40.s32 = emitter->f_b0.s32;
				((D3_EMITTER_PARTICLE*) particle)->f00 *= emitter->limitVelocityScaleX;
				((D3_EMITTER_PARTICLE*) particle)->f04 *= emitter->limitVelocityScaleY;
				((D3_EMITTER_PARTICLE*) particle)->f08 *= emitter->limitVelocityScaleZ;
			}
			age = (tick - ((D3_EMITTER_PARTICLE*) particle)->f34.u32);
			if (age < emitter->fadeInEndAge) {
				fade = 1.0f - (float) (emitter->fadeInEndAge - age) * emitter->fadeInReciprocal;
				particle[0x4f] = (char) MAX(0.0f, MIN(255.0f, fade * *(float*) (particle + 0x44)));
			}
			else if (age < emitter->fadeOutStartAge) {
				particle[0x4f] = (char) MAX(0.0f, MIN(255.0f, *(float*) (particle + 0x44)));
			}
			else if (age < emitter->lifetimeEndAge) {
				fade = (float) (emitter->lifetimeEndAge - age) * emitter->fadeOutReciprocal;
				particle[0x4f] = (char) MAX(0.0f, MIN(255.0f, fade * *(float*) (particle + 0x44)));
			}
			else {
				((D3_EMITTER_PARTICLE*) particle)->flags &= 0xfe;
				(emitter->f_20.s32)++;
			}
		}
		i++;
		particle += STRIDE_453D80;
	}
	if (emitter->f_d4 & 0x20) {
		emitter->f_d4 &= 0xdf;
	}
	if (emitter->f_d5 & 2) {
		emitter->f_d5 &= 0xfd;
	}
	emitter->tickOrColor.u32 = tick;
	return (emitter->f_d5 & 1) && emitter->f_20.s32 >= wanted ? 0 : 1;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
