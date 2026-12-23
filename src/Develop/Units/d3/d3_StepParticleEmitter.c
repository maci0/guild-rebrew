#include "Develop/Units/d3/d3_emitter_particle.h"
#include "Develop/Units/d3/d3_particle_emitter.h"

#include <math.h>
#include <stdlib.h>
#define PARTICLE_STRIDE 0x54
#ifdef REBREW_GOLD
#define TEXTURE_FRAME_COUNT 0x70
#else
#define TEXTURE_FRAME_COUNT 0x5c
#endif
#define RAND_TO_UNIT_FLOAT 0.000030518509447574615f
#define TWO_PI_FLOAT 6.2831855f
#define TWO_PI_DOUBLE 6.2831854820251465
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Emitter update: integrate every particle slot by the elapsed time, retire
   expired slots, replenish the pool up to the wanted count and write the
   transformed positions. Returns 0 once the slot budget is filled. */
/* ADDRESS: GOLDTL 0x00453d80 */
/* ADDRESS: GOLD 0x00457450 */
/* ADDRESS: GOLDDE 0x00457460 */
/* ADDRESS: GOLDDETL 0x00449630 */
unsigned char d3_StepParticleEmitter(void* emitterArg, unsigned int tick)
{
	D3_PARTICLE_EMITTER* emitter;
	char* particle;
	int slot_index;
	int frame_count;
	int spawned_count;
	int spawn_limit;
	int age;
	float elapsed_ticks;
	float fade_factor;
	float random_age_fraction;

	float scratch_vector[4];
	float phase_x;
	float phase_y;
	float phase_z;
	float size_phase;

	emitter = emitterArg;
	frame_count = 1;
	if (emitter->tickOrColor.s32 == tick) {
		return 1;
	}
	if (emitter->f_d4 & 0x80) {
		spawn_limit = ((float) emitter->particleCapacity * emitter->particleCapacityFraction);
	}
	else {
		spawn_limit = emitter->particleCapacity;
	}
	if (emitter->f_dc != 0 && *(unsigned char*) (emitter->f_dc + TEXTURE_FRAME_COUNT) > 0) {
		frame_count = *(unsigned char*) (emitter->f_dc + TEXTURE_FRAME_COUNT);
	}
	emitter->fadeInReciprocal = 1.0f / (float) emitter->fadeInEndAge;
	emitter->fadeOutReciprocal = 1.0f / (float) (emitter->lifetimeEndAge - emitter->fadeOutStartAge);
	particle = emitter->particles;
	spawned_count = 0;
	slot_index = 0;
	while (slot_index < emitter->particleCapacity) {
		if (!(((D3_EMITTER_PARTICLE*) particle)->flags & 1)) {
			if (spawned_count < spawn_limit && (!(emitter->f_d4 & 0x80) || emitter->f_d5 & 2)) {
				spawned_count++;
				((D3_EMITTER_PARTICLE*) particle)->positionPhaseX =
					TWO_PI_FLOAT * ((float) rand() * RAND_TO_UNIT_FLOAT);
				((D3_EMITTER_PARTICLE*) particle)->positionPhaseY =
					TWO_PI_FLOAT * ((float) rand() * RAND_TO_UNIT_FLOAT);
				((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ =
					TWO_PI_FLOAT * ((float) rand() * RAND_TO_UNIT_FLOAT);
				((D3_EMITTER_PARTICLE*) particle)->sizePhase = TWO_PI_FLOAT * ((float) rand() * RAND_TO_UNIT_FLOAT);
				((D3_EMITTER_PARTICLE*) particle)->opacityPhase = TWO_PI_FLOAT * ((float) rand() * RAND_TO_UNIT_FLOAT);
				((D3_EMITTER_PARTICLE*) particle)->animationFrame = (slot_index % frame_count);
				((D3_EMITTER_PARTICLE*) particle)->red =
					(unsigned char) (rand() & emitter->colorBaseAndRandomMask.u8[3]) +
					emitter->colorBaseAndRandomMask.u8[2];
				((D3_EMITTER_PARTICLE*) particle)->green =
					(unsigned char) (rand() & emitter->colorBaseAndRandomMask.u8[3]) +
					emitter->colorBaseAndRandomMask.u8[1];
				((D3_EMITTER_PARTICLE*) particle)->blue =
					(unsigned char) (rand() & emitter->colorBaseAndRandomMask.u8[3]) +
					emitter->colorBaseAndRandomMask.u8[0];
				((D3_EMITTER_PARTICLE*) particle)->alpha.u8 = 0;
				((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick = tick;
				scratch_vector[0] = 2.0f * ((float) rand() * RAND_TO_UNIT_FLOAT) - 1.0f;
				scratch_vector[1] = 2.0f * ((float) rand() * RAND_TO_UNIT_FLOAT) - 1.0f;
				scratch_vector[2] = 2.0f * ((float) rand() * RAND_TO_UNIT_FLOAT) - 1.0f;
				((D3_EMITTER_PARTICLE*) particle)->positionX = scratch_vector[0] * emitter->f_68;
				((D3_EMITTER_PARTICLE*) particle)->positionY = scratch_vector[1] * emitter->f_6c;
				((D3_EMITTER_PARTICLE*) particle)->positionZ = scratch_vector[2] * emitter->f_70;
				if (emitter->f_d4 & 0x40) {
					random_age_fraction = (float) rand() * RAND_TO_UNIT_FLOAT;
					((D3_EMITTER_PARTICLE*) particle)->birthTick.s32 =
						((float) tick - random_age_fraction * (float) emitter->lifetimeEndAge);
				}
				else {
					((D3_EMITTER_PARTICLE*) particle)->birthTick.u32 = tick;
				}
				((D3_EMITTER_PARTICLE*) particle)->velocityX = (float) rand() * RAND_TO_UNIT_FLOAT;
				((D3_EMITTER_PARTICLE*) particle)->velocityY = (float) rand() * RAND_TO_UNIT_FLOAT;
				((D3_EMITTER_PARTICLE*) particle)->velocityZ = (float) rand() * RAND_TO_UNIT_FLOAT;
				((D3_EMITTER_PARTICLE*) particle)->velocityX *= emitter->initialVelocityRangeX;
				((D3_EMITTER_PARTICLE*) particle)->velocityY *= emitter->initialVelocityRangeY;
				((D3_EMITTER_PARTICLE*) particle)->velocityZ *= emitter->initialVelocityRangeZ;
				((D3_EMITTER_PARTICLE*) particle)->flags |= 1;
			}
		}
		else {
			elapsed_ticks = (tick - ((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick);
			if (elapsed_ticks > 150.0f) {
				((D3_EMITTER_PARTICLE*) particle)->birthTick.u32 +=
					tick - ((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick;
				elapsed_ticks = 0.0f;
			}
			((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick = tick;
			if (emitter->f_d4 & 0x1f) {
				((D3_EMITTER_PARTICLE*) particle)->animationFrame =
					((int) (tick - ((D3_EMITTER_PARTICLE*) particle)->birthTick.u32) / (emitter->f_d4 & 0x1f) %
					 frame_count);
			}
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseX += elapsed_ticks * emitter->positionPhaseRateX;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseY += elapsed_ticks * emitter->positionPhaseRateY;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ += elapsed_ticks * emitter->positionPhaseRateZ;
			((D3_EMITTER_PARTICLE*) particle)->sizePhase += elapsed_ticks * emitter->sizePhaseRate;
			phase_x = ((D3_EMITTER_PARTICLE*) particle)->positionPhaseX =
				fmod(((D3_EMITTER_PARTICLE*) particle)->positionPhaseX, TWO_PI_DOUBLE);
			phase_y = ((D3_EMITTER_PARTICLE*) particle)->positionPhaseY =
				fmod(((D3_EMITTER_PARTICLE*) particle)->positionPhaseY, TWO_PI_DOUBLE);
			phase_z = ((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ =
				fmod(((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ, TWO_PI_DOUBLE);
			size_phase = ((D3_EMITTER_PARTICLE*) particle)->sizePhase =
				fmod(((D3_EMITTER_PARTICLE*) particle)->sizePhase, TWO_PI_DOUBLE);
			((D3_EMITTER_PARTICLE*) particle)->opacityPhase = fmod(
				((D3_EMITTER_PARTICLE*) particle)->opacityPhase + elapsed_ticks * emitter->opacityPhaseRate,
				TWO_PI_DOUBLE
			);
			((D3_EMITTER_PARTICLE*) particle)->velocityX += elapsed_ticks * emitter->accelerationX;
			((D3_EMITTER_PARTICLE*) particle)->velocityY += elapsed_ticks * emitter->accelerationY;
			((D3_EMITTER_PARTICLE*) particle)->velocityZ += elapsed_ticks * emitter->accelerationZ;
			scratch_vector[0] = emitter->baseVelocityX + ((D3_EMITTER_PARTICLE*) particle)->velocityX;
			scratch_vector[1] = emitter->baseVelocityY + ((D3_EMITTER_PARTICLE*) particle)->velocityY;
			scratch_vector[2] = emitter->baseVelocityZ + ((D3_EMITTER_PARTICLE*) particle)->velocityZ;
			((D3_EMITTER_PARTICLE*) particle)->positionX += elapsed_ticks * scratch_vector[0];
			((D3_EMITTER_PARTICLE*) particle)->positionY += elapsed_ticks * scratch_vector[1];
			((D3_EMITTER_PARTICLE*) particle)->positionZ += elapsed_ticks * scratch_vector[2];
			scratch_vector[0] = sin(phase_x);
			scratch_vector[1] = sin(phase_y);
			scratch_vector[2] = sin(phase_z);
			scratch_vector[3] = sin(size_phase);
			((D3_EMITTER_PARTICLE*) particle)->renderPositionX =
				emitter->positionAmplitudeX * scratch_vector[0] + ((D3_EMITTER_PARTICLE*) particle)->positionX;
			((D3_EMITTER_PARTICLE*) particle)->renderPositionY =
				emitter->positionAmplitudeY * scratch_vector[1] + ((D3_EMITTER_PARTICLE*) particle)->positionY;
			((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.f32 =
				emitter->positionAmplitudeZ * scratch_vector[2] + ((D3_EMITTER_PARTICLE*) particle)->positionZ;
			((D3_EMITTER_PARTICLE*) particle)->pointSize =
				emitter->sizeAmplitude * scratch_vector[3] + emitter->f_e4.f32;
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
				fade_factor = 1.0f - (float) (emitter->fadeInEndAge - age) * emitter->fadeInReciprocal;
				particle[0x4f] = (char) MAX(0.0f, MIN(255.0f, fade_factor * *(float*) (particle + 0x44)));
			}
			else if (age < emitter->fadeOutStartAge) {
				particle[0x4f] = (char) MAX(0.0f, MIN(255.0f, *(float*) (particle + 0x44)));
			}
			else if (age < emitter->lifetimeEndAge) {
				fade_factor = (float) (emitter->lifetimeEndAge - age) * emitter->fadeOutReciprocal;
				particle[0x4f] = (char) MAX(0.0f, MIN(255.0f, fade_factor * *(float*) (particle + 0x44)));
			}
			else {
				((D3_EMITTER_PARTICLE*) particle)->flags &= 0xfe;
				(emitter->f_20.s32)++;
			}
		}
		slot_index++;
		particle += PARTICLE_STRIDE;
	}
	if (emitter->f_d4 & 0x20) {
		emitter->f_d4 &= 0xdf;
	}
	if (emitter->f_d5 & 2) {
		emitter->f_d5 &= 0xfd;
	}
	emitter->tickOrColor.u32 = tick;
	return (emitter->f_d5 & 1) && emitter->f_20.s32 >= spawn_limit ? 0 : 1;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
