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
		wanted = ((float) emitter->particleCapacity * emitter->particleCapacityFraction);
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
				((D3_EMITTER_PARTICLE*) particle)->positionPhaseX =
					TWO_PI_F_453D80 * ((float) rand() * RAND_UNIT_453D80);
				((D3_EMITTER_PARTICLE*) particle)->positionPhaseY =
					TWO_PI_F_453D80 * ((float) rand() * RAND_UNIT_453D80);
				((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ =
					TWO_PI_F_453D80 * ((float) rand() * RAND_UNIT_453D80);
				((D3_EMITTER_PARTICLE*) particle)->sizePhase = TWO_PI_F_453D80 * ((float) rand() * RAND_UNIT_453D80);
				((D3_EMITTER_PARTICLE*) particle)->opacityPhase = TWO_PI_F_453D80 * ((float) rand() * RAND_UNIT_453D80);
				((D3_EMITTER_PARTICLE*) particle)->animationFrame = (i % cnt);
				((D3_EMITTER_PARTICLE*) particle)->f4e =
					(unsigned char) (rand() & emitter->f_d0.u8[3]) + emitter->f_d0.u8[2];
				((D3_EMITTER_PARTICLE*) particle)->f4d =
					(unsigned char) (rand() & emitter->f_d0.u8[3]) + emitter->f_d0.u8[1];
				((D3_EMITTER_PARTICLE*) particle)->f4c =
					(unsigned char) (rand() & emitter->f_d0.u8[3]) + emitter->f_d0.u8[0];
				((D3_EMITTER_PARTICLE*) particle)->f4f.u8 = 0;
				((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick = tick;
				s[0] = 2.0f * ((float) rand() * RAND_UNIT_453D80) - 1.0f;
				s[1] = 2.0f * ((float) rand() * RAND_UNIT_453D80) - 1.0f;
				s[2] = 2.0f * ((float) rand() * RAND_UNIT_453D80) - 1.0f;
				((D3_EMITTER_PARTICLE*) particle)->positionX = s[0] * emitter->f_68;
				((D3_EMITTER_PARTICLE*) particle)->positionY = s[1] * emitter->f_6c;
				((D3_EMITTER_PARTICLE*) particle)->positionZ = s[2] * emitter->f_70;
				if (emitter->f_d4 & 0x40) {
					r = (float) rand() * RAND_UNIT_453D80;
					((D3_EMITTER_PARTICLE*) particle)->birthTick.s32 =
						((float) tick - r * (float) emitter->lifetimeEndAge);
				}
				else {
					((D3_EMITTER_PARTICLE*) particle)->birthTick.u32 = tick;
				}
				((D3_EMITTER_PARTICLE*) particle)->velocityX = (float) rand() * RAND_UNIT_453D80;
				((D3_EMITTER_PARTICLE*) particle)->velocityY = (float) rand() * RAND_UNIT_453D80;
				((D3_EMITTER_PARTICLE*) particle)->velocityZ = (float) rand() * RAND_UNIT_453D80;
				((D3_EMITTER_PARTICLE*) particle)->velocityX *= emitter->initialVelocityRangeX;
				((D3_EMITTER_PARTICLE*) particle)->velocityY *= emitter->initialVelocityRangeY;
				((D3_EMITTER_PARTICLE*) particle)->velocityZ *= emitter->initialVelocityRangeZ;
				((D3_EMITTER_PARTICLE*) particle)->flags |= 1;
			}
		}
		else {
			dt = (tick - ((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick);
			if (dt > 150.0f) {
				((D3_EMITTER_PARTICLE*) particle)->birthTick.u32 +=
					tick - ((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick;
				dt = 0.0f;
			}
			((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick = tick;
			if (emitter->f_d4 & 0x1f) {
				((D3_EMITTER_PARTICLE*) particle)->animationFrame =
					((int) (tick - ((D3_EMITTER_PARTICLE*) particle)->birthTick.u32) / (emitter->f_d4 & 0x1f) % cnt);
			}
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseX += dt * emitter->positionPhaseRateX;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseY += dt * emitter->positionPhaseRateY;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ += dt * emitter->positionPhaseRateZ;
			((D3_EMITTER_PARTICLE*) particle)->sizePhase += dt * emitter->sizePhaseRate;
			t = ((D3_EMITTER_PARTICLE*) particle)->positionPhaseX =
				fmod(((D3_EMITTER_PARTICLE*) particle)->positionPhaseX, TWO_PI_D_453D80);
			u = ((D3_EMITTER_PARTICLE*) particle)->positionPhaseY =
				fmod(((D3_EMITTER_PARTICLE*) particle)->positionPhaseY, TWO_PI_D_453D80);
			v = ((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ =
				fmod(((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ, TWO_PI_D_453D80);
			w = ((D3_EMITTER_PARTICLE*) particle)->sizePhase =
				fmod(((D3_EMITTER_PARTICLE*) particle)->sizePhase, TWO_PI_D_453D80);
			((D3_EMITTER_PARTICLE*) particle)->opacityPhase =
				fmod(((D3_EMITTER_PARTICLE*) particle)->opacityPhase + dt * emitter->opacityPhaseRate, TWO_PI_D_453D80);
			((D3_EMITTER_PARTICLE*) particle)->velocityX += dt * emitter->accelerationX;
			((D3_EMITTER_PARTICLE*) particle)->velocityY += dt * emitter->accelerationY;
			((D3_EMITTER_PARTICLE*) particle)->velocityZ += dt * emitter->accelerationZ;
			s[0] = emitter->baseVelocityX + ((D3_EMITTER_PARTICLE*) particle)->velocityX;
			s[1] = emitter->baseVelocityY + ((D3_EMITTER_PARTICLE*) particle)->velocityY;
			s[2] = emitter->baseVelocityZ + ((D3_EMITTER_PARTICLE*) particle)->velocityZ;
			((D3_EMITTER_PARTICLE*) particle)->positionX += dt * s[0];
			((D3_EMITTER_PARTICLE*) particle)->positionY += dt * s[1];
			((D3_EMITTER_PARTICLE*) particle)->positionZ += dt * s[2];
			s[0] = sin(t);
			s[1] = sin(u);
			s[2] = sin(v);
			s[3] = sin(w);
			((D3_EMITTER_PARTICLE*) particle)->renderPositionX =
				emitter->positionAmplitudeX * s[0] + ((D3_EMITTER_PARTICLE*) particle)->positionX;
			((D3_EMITTER_PARTICLE*) particle)->renderPositionY =
				emitter->positionAmplitudeY * s[1] + ((D3_EMITTER_PARTICLE*) particle)->positionY;
			((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.f32 =
				emitter->positionAmplitudeZ * s[2] + ((D3_EMITTER_PARTICLE*) particle)->positionZ;
			((D3_EMITTER_PARTICLE*) particle)->f48 = emitter->sizeAmplitude * s[3] + emitter->f_e4.f32;
			((D3_EMITTER_PARTICLE*) particle)->opacity =
				emitter->opacityAmplitude * (float) sin(((D3_EMITTER_PARTICLE*) particle)->opacityPhase) +
				emitter->baseOpacity;
			if ((emitter->positionLimitZ.f32 < 0.0f &&
				 ((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.f32 < emitter->positionLimitZ.f32) ||
				(emitter->positionLimitZ.f32 > 0.0f &&
				 ((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.f32 > emitter->positionLimitZ.f32)) {
				((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.s32 = emitter->positionLimitZ.s32;
				((D3_EMITTER_PARTICLE*) particle)->velocityX *= emitter->limitVelocityScaleX;
				((D3_EMITTER_PARTICLE*) particle)->velocityY *= emitter->limitVelocityScaleY;
				((D3_EMITTER_PARTICLE*) particle)->velocityZ *= emitter->limitVelocityScaleZ;
			}
			age = (tick - ((D3_EMITTER_PARTICLE*) particle)->birthTick.u32);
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
