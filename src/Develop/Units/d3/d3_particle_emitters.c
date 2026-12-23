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
	float pointSize;
	char blue;
	char green;
	char red;
	char alpha;
	char animationFrame;
	char flags;
	char pad52[2];
} EMITTER_PARTICLE;

typedef struct PARTICLE_EMITTER {
	char pad00[0x20];
	int expiredCount;
	int lastUpdateTick;
	EMITTER_PARTICLE* particles;
#ifdef REBREW_GOLD
	char pad2c[4];
#else
	char pad2c[0x0c];
#endif
	float fadeInReciprocal;
	float fadeOutReciprocal;
	float radiusSpanReciprocal;
	char pad44[4];
	float positionAmplitudeX;
	float positionAmplitudeY;
	float positionAmplitudeZ;
	float sizeAmplitude;
	float positionPhaseRateX;
	float positionPhaseRateY;
	float positionPhaseRateZ;
	float sizePhaseRate;
	float startRadius;
	float endRadius;
	char pad70[4];
	float radialSpeedVector[3];
	float baseVelocityX;
	float baseVelocityY;
	float baseVelocityZ;
	float initialVelocityRangeX;
	float initialVelocityRangeY;
	float initialVelocityRangeZ;
	float accelerationX;
	float accelerationY;
	float accelerationZ;
	float limitVelocityScaleX;
	float limitVelocityScaleY;
	float limitVelocityScaleZ;
	float positionLimitZ;
	float particleCapacityFraction;
	float opacityAmplitude;
	float opacityPhaseRate;
	float baseOpacity;
	int fadeInEndAge;
	int fadeOutStartAge;
	int lifetimeEndAge;
	char baseBlue;
	char baseGreen;
	char baseRed;
	char colorRandomMask;
	char animationAndSpawnFlags;
	char completionAndSpawnFlags;
	char padD6[2];
	int count;
	void* textureInfo;
#ifdef REBREW_GOLD
	char padE0[0x0c];
#else
	char padE0[4];
#endif
	float basePointSize;
} PARTICLE_EMITTER;

#ifdef REBREW_GOLD
#define TEXTURE_FRAME_COUNT 0x70
#else
#define TEXTURE_FRAME_COUNT 0x5c
#endif
typedef struct EMITTER_TEXTURE_INFO {
	char pad00[TEXTURE_FRAME_COUNT];
	unsigned char frameCount;
} EMITTER_TEXTURE_INFO;

#pragma data_seg(".text")
#include <stdlib.h>
extern char d3_TwoPi[];

#define PARTICLE_STRIDE 0x54
#if defined(REBREW_GOLD)
#define RAND_TO_UNIT_FLOAT 0.000030518509447574615f
#define TWO_PI_FLOAT 6.2831855f
#define RANDOM_UNIT_SCALE RAND_TO_UNIT_FLOAT
#define RANDOM_PHASE_SYMBOL() RANDOM_PHASE()
#define RANDOM_PHASE() (TWO_PI_FLOAT * ((float) rand() * RAND_TO_UNIT_FLOAT))
#define RANDOM_SCALED(limit) ((limit) * ((float) rand() * RAND_TO_UNIT_FLOAT))
#else
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x448510 / 0x448d20: addresses read from its body */
#define RANDOM_UNIT_SCALE_VA 0x615938
#define TWO_PI_FLOAT_VA 0x6157e8
#else
#define RANDOM_UNIT_SCALE_VA 0x662a18
#define TWO_PI_FLOAT_VA 0x6628c8
#endif
#define RAND_TO_UNIT_FLOAT (*(float*) RANDOM_UNIT_SCALE_VA)
#define TWO_PI_FLOAT (*(float*) TWO_PI_FLOAT_VA)
/* Unparenthesised: MSVC 6 orders the float products differently otherwise. */
/* clang-format off */
/* NOLINTBEGIN(bugprone-macro-parentheses) */
#define RANDOM_UNIT_SCALE *(float*) RANDOM_UNIT_SCALE_VA
#define RANDOM_PHASE_SYMBOL() (float) rand() * RANDOM_UNIT_SCALE * *(float*) d3_TwoPi
#define RANDOM_PHASE() (float) rand() * RAND_TO_UNIT_FLOAT * TWO_PI_FLOAT
#define RANDOM_SCALED(limit) (float) rand() * RAND_TO_UNIT_FLOAT * limit
/* NOLINTEND(bugprone-macro-parentheses) */
/* clang-format on */
#endif

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

#pragma data_seg(".text")

/* ADDRESS: GOLDTL 0x00452c60 */
/* ADDRESS: GOLD 0x00456340 */
/* ADDRESS: GOLDDE 0x00456350 */
/* ADDRESS: GOLDDETL 0x00448510 */
unsigned char d3_UpdateDirectedEmitter(PARTICLE_EMITTER* emitter, unsigned int tick)
{
	EMITTER_PARTICLE* particle;
	int spawned_count;
	char active_flags;
	int frame_count;
	int slot_index;
	int spawn_limit;
	int age;
	float radial_speed;
	float elapsed_ticks;
	float r;
	float min_spawn_radius;
	float max_spawn_radius;
	float scratch_vector[4];
	float direction_length;

	frame_count = 1;
	if (emitter->lastUpdateTick == tick) {
		return 1;
	}
	direction_length = sqrt(
		emitter->radialSpeedVector[0] * emitter->radialSpeedVector[0] +
		emitter->radialSpeedVector[1] * emitter->radialSpeedVector[1] +
		emitter->radialSpeedVector[2] * emitter->radialSpeedVector[2]
	);
	radial_speed = direction_length;
	if (emitter->startRadius > emitter->endRadius) {
		radial_speed = -radial_speed;
	}
	spawn_limit = (emitter->animationAndSpawnFlags & 0x80) ? (int) (emitter->count * emitter->particleCapacityFraction)
														   : emitter->count;
	if (emitter->textureInfo != 0 && ((EMITTER_TEXTURE_INFO*) emitter->textureInfo)->frameCount > 0) {
		frame_count = ((EMITTER_TEXTURE_INFO*) emitter->textureInfo)->frameCount;
	}
	emitter->fadeInReciprocal = 1.0f / emitter->fadeInEndAge;
	emitter->fadeOutReciprocal = 1.0f / (emitter->lifetimeEndAge - emitter->fadeOutStartAge);
	emitter->radiusSpanReciprocal = 1.0f / (float) fabs(emitter->endRadius - emitter->startRadius);
	particle = emitter->particles;
	spawned_count = 0;
	for (slot_index = 0; slot_index < emitter->count; slot_index++, particle++) {
		if (!(particle->flags & 1)) {
			if (spawned_count >= spawn_limit) {
				continue;
			}
			if ((emitter->animationAndSpawnFlags & 0x80) && !(emitter->completionAndSpawnFlags & 2)) {
				continue;
			}
			spawned_count++;
			particle->positionPhaseX = RANDOM_PHASE_SYMBOL();
			particle->positionPhaseY = RANDOM_PHASE_SYMBOL();
			particle->positionPhaseZ = RANDOM_PHASE_SYMBOL();
			particle->sizePhase = RANDOM_PHASE_SYMBOL();
			particle->opacityPhase = RANDOM_PHASE_SYMBOL();
			particle->animationFrame = (slot_index % frame_count);
			particle->red = ((rand() & emitter->colorRandomMask) + emitter->baseRed);
			particle->green = ((rand() & emitter->colorRandomMask) + emitter->baseGreen);
			particle->blue = ((rand() & emitter->colorRandomMask) + emitter->baseBlue);
			particle->alpha = 0;
			particle->lastUpdateTick = tick;
			scratch_vector[0] = (float) rand() * RANDOM_UNIT_SCALE - 0.5f;
			scratch_vector[1] = (float) rand() * RANDOM_UNIT_SCALE - 0.5f;
			scratch_vector[2] = (float) rand() * RANDOM_UNIT_SCALE - 0.5f;
			d3_NormalizeVector(scratch_vector);
			if (!(emitter->animationAndSpawnFlags & 0x60)) {
				particle->birthTick = tick;
				particle->positionX = scratch_vector[0] * (emitter->startRadius * 1.0f);
				particle->positionY = scratch_vector[1] * (emitter->startRadius * 1.0f);
				particle->positionZ = scratch_vector[2] * (emitter->startRadius * 1.0f);
			}
			else {
				r = (float) rand() * RANDOM_UNIT_SCALE;
				particle->birthTick = (int) ((double) tick - emitter->lifetimeEndAge * r);
				min_spawn_radius = GOLDTL_MIN(emitter->startRadius, emitter->endRadius);
				max_spawn_radius = GOLDTL_MAX(emitter->startRadius, emitter->endRadius);
				r = min_spawn_radius + (max_spawn_radius - min_spawn_radius) * r;
				particle->positionX = scratch_vector[0] * r;
				particle->positionY = scratch_vector[1] * r;
				particle->positionZ = scratch_vector[2] * r;
			}
			particle->velocityX = scratch_vector[0] * radial_speed;
			particle->velocityY = scratch_vector[1] * radial_speed;
			particle->velocityZ = scratch_vector[2] * radial_speed;
			scratch_vector[0] = (float) rand() * RANDOM_UNIT_SCALE;
			scratch_vector[1] = (float) rand() * RANDOM_UNIT_SCALE;
			scratch_vector[2] = (float) rand() * RANDOM_UNIT_SCALE;
			scratch_vector[0] *= emitter->initialVelocityRangeX;
			scratch_vector[1] *= emitter->initialVelocityRangeY;
			scratch_vector[2] *= emitter->initialVelocityRangeZ;
			particle->velocityX += scratch_vector[0];
			particle->velocityY += scratch_vector[1];
			particle->velocityZ += scratch_vector[2];
			scratch_vector[0] = sin(particle->positionPhaseX);
			scratch_vector[1] = sin(particle->positionPhaseY);
			scratch_vector[2] = sin(particle->positionPhaseZ);
			scratch_vector[3] = sin(particle->sizePhase);
			/* The native update stores the point size before the active flag. */
			active_flags = *(volatile char*) &particle->flags | 1;
			particle->renderPositionX = scratch_vector[0] * emitter->positionAmplitudeX + particle->positionX;
			particle->renderPositionY = scratch_vector[1] * emitter->positionAmplitudeY + particle->positionY;
			particle->renderPositionZ = scratch_vector[2] * emitter->positionAmplitudeZ + particle->positionZ;
			*(volatile float*) &particle->pointSize =
				scratch_vector[3] * emitter->sizeAmplitude + emitter->basePointSize;
			*(volatile char*) &particle->flags = active_flags;
		}
		else {
			unsigned int tick_delta;

			tick_delta = tick - particle->lastUpdateTick;
			elapsed_ticks = tick_delta;
			if (elapsed_ticks > 150.0f) {
				particle->birthTick += tick - particle->lastUpdateTick;
				elapsed_ticks = 0.0f;
			}
			age = (tick - particle->birthTick);
			particle->lastUpdateTick = tick;
			if (emitter->animationAndSpawnFlags & 0x1f) {
				particle->animationFrame = ((age / (emitter->animationAndSpawnFlags & 0x1f)) % frame_count);
			}
			particle->positionPhaseX += elapsed_ticks * emitter->positionPhaseRateX;
			particle->positionPhaseY += elapsed_ticks * emitter->positionPhaseRateY;
			particle->positionPhaseZ += elapsed_ticks * emitter->positionPhaseRateZ;
			particle->sizePhase += elapsed_ticks * emitter->sizePhaseRate;
			particle->positionPhaseX = fmod(particle->positionPhaseX, 6.2831854820251465);
			particle->positionPhaseY = fmod(particle->positionPhaseY, 6.2831854820251465);
			particle->positionPhaseZ = fmod(particle->positionPhaseZ, 6.2831854820251465);
			particle->sizePhase = fmod(particle->sizePhase, 6.2831854820251465);
			particle->opacityPhase =
				fmod(particle->opacityPhase + elapsed_ticks * emitter->opacityPhaseRate, 6.2831854820251465);
			particle->velocityX += elapsed_ticks * emitter->accelerationX;
			particle->velocityY += elapsed_ticks * emitter->accelerationY;
			particle->velocityZ += elapsed_ticks * emitter->accelerationZ;
			scratch_vector[0] = emitter->baseVelocityX + particle->velocityX;
			scratch_vector[1] = emitter->baseVelocityY + particle->velocityY;
			scratch_vector[2] = emitter->baseVelocityZ + particle->velocityZ;
			particle->positionX += elapsed_ticks * scratch_vector[0];
			particle->positionY += elapsed_ticks * scratch_vector[1];
			particle->positionZ += elapsed_ticks * scratch_vector[2];
			scratch_vector[0] = sin(particle->positionPhaseX);
			scratch_vector[1] = sin(particle->positionPhaseY);
			scratch_vector[2] = sin(particle->positionPhaseZ);
			scratch_vector[3] = sin(particle->sizePhase);
			particle->renderPositionX = scratch_vector[0] * emitter->positionAmplitudeX + particle->positionX;
			particle->renderPositionY = scratch_vector[1] * emitter->positionAmplitudeY + particle->positionY;
			particle->renderPositionZ = scratch_vector[2] * emitter->positionAmplitudeZ + particle->positionZ;
			particle->pointSize = scratch_vector[3] * emitter->sizeAmplitude + emitter->basePointSize;
			particle->opacity = (float) sin(particle->opacityPhase) * emitter->opacityAmplitude + emitter->baseOpacity;
			if ((emitter->positionLimitZ < flt_0_0 && particle->renderPositionZ < emitter->positionLimitZ) ||
				(emitter->positionLimitZ > flt_0_0 && particle->renderPositionZ > emitter->positionLimitZ)) {
				particle->renderPositionZ = emitter->positionLimitZ;
				particle->velocityX *= emitter->limitVelocityScaleX;
				particle->velocityY *= emitter->limitVelocityScaleY;
				particle->velocityZ *= emitter->limitVelocityScaleZ;
			}
			if (age < emitter->fadeInEndAge) {
				particle->alpha = (char) GOLDTL_MAX(
					0.0f,
					GOLDTL_MIN(
						255.0f,
						(1.0f - (float) (emitter->fadeInEndAge - age) * emitter->fadeInReciprocal) * particle->opacity
					)
				);
			}
			else if (age < emitter->fadeOutStartAge) {
				particle->alpha = (char) GOLDTL_MAX(0.0f, GOLDTL_MIN(255.0f, particle->opacity));
			}
			else if (age < emitter->lifetimeEndAge) {
				r = (float) (emitter->lifetimeEndAge - age) * particle->opacity;
				particle->alpha = (char) GOLDTL_MAX(0.0f, GOLDTL_MIN(255.0f, r * emitter->fadeOutReciprocal));
			}
			else {
				particle->flags = particle->flags & 0xfe;
				emitter->expiredCount++;
			}
		}
	}
	if (emitter->animationAndSpawnFlags & 0x20) {
		emitter->animationAndSpawnFlags = emitter->animationAndSpawnFlags & 0xdf;
	}
	if (emitter->completionAndSpawnFlags & 2) {
		emitter->completionAndSpawnFlags = emitter->completionAndSpawnFlags & 0xfd;
	}
	emitter->lastUpdateTick = tick;
	return ((emitter->completionAndSpawnFlags & 1) && emitter->expiredCount >= spawn_limit) ? 0 : 1;
}

/* Emitter update, drift variant: spawn random-angle particles aimed along a
   random direction, integrate live slots by the elapsed time, fade and retire
   expired slots. Returns 0 once the slot budget is filled. */
/* ADDRESS: GOLDTL 0x00453470 */
/* ADDRESS: GOLD 0x00456b50 */
/* ADDRESS: GOLDDE 0x00456b60 */
/* ADDRESS: GOLDDETL 0x00448d20 */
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
		*(unsigned char*) ((int) ((D3_PARTICLE_EMITTER*) emitter)->f_dc + TEXTURE_FRAME_COUNT) > 0) {
		frame_count = *(unsigned char*) ((int) ((D3_PARTICLE_EMITTER*) emitter)->f_dc + TEXTURE_FRAME_COUNT);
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
		 slot_index++, particle += PARTICLE_STRIDE) {
		if (!(((D3_EMITTER_PARTICLE*) particle)->flags & 1)) {
			if (spawned_count >= spawn_limit) {
				continue;
			}
			if (((D3_PARTICLE_EMITTER*) emitter)->f_d4 & 0x80 && !(((D3_PARTICLE_EMITTER*) emitter)->f_d5 & 2)) {
				continue;
			}
			spawned_count++;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseX = RANDOM_PHASE();
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseY = RANDOM_PHASE();
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ = RANDOM_PHASE();
			((D3_EMITTER_PARTICLE*) particle)->sizePhase = RANDOM_PHASE();
			((D3_EMITTER_PARTICLE*) particle)->opacityPhase = RANDOM_PHASE();
			((D3_EMITTER_PARTICLE*) particle)->animationFrame = (slot_index % frame_count);
			((D3_EMITTER_PARTICLE*) particle)->red =
				(unsigned char) (rand() & ((D3_PARTICLE_EMITTER*) emitter)->colorBaseAndRandomMask.u8[3]) +
				((D3_PARTICLE_EMITTER*) emitter)->colorBaseAndRandomMask.u8[2];
			((D3_EMITTER_PARTICLE*) particle)->green =
				(unsigned char) (rand() & ((D3_PARTICLE_EMITTER*) emitter)->colorBaseAndRandomMask.u8[3]) +
				((D3_PARTICLE_EMITTER*) emitter)->colorBaseAndRandomMask.u8[1];
			((D3_EMITTER_PARTICLE*) particle)->blue =
				(unsigned char) (rand() & ((D3_PARTICLE_EMITTER*) emitter)->colorBaseAndRandomMask.u8[3]) +
				((D3_PARTICLE_EMITTER*) emitter)->colorBaseAndRandomMask.u8[0];
			((D3_EMITTER_PARTICLE*) particle)->alpha.u8 = 0;
			((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick = tick;
			scratch_vector[0] = (float) rand() * RAND_TO_UNIT_FLOAT - 0.5f;
			scratch_vector[1] = (float) rand() * RAND_TO_UNIT_FLOAT - 0.5f;
			scratch_vector[2] = 0.0f;
			d3_NormalizeVector(scratch_vector);
			if (!(((D3_PARTICLE_EMITTER*) emitter)->f_d4 & 0x60)) {
				((D3_EMITTER_PARTICLE*) particle)->birthTick.u32 = tick;
				spawn_scale = RANDOM_SCALED(((D3_PARTICLE_EMITTER*) emitter)->f_68);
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
					spawn_scale = RANDOM_SCALED(((D3_PARTICLE_EMITTER*) emitter)->f_6c);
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
					spawn_scale = RANDOM_SCALED(((D3_PARTICLE_EMITTER*) emitter)->f_68);
					((D3_EMITTER_PARTICLE*) particle)->positionX = scratch_vector[0] * spawn_scale;
					((D3_EMITTER_PARTICLE*) particle)->positionY = scratch_vector[1] * spawn_scale;
					((D3_EMITTER_PARTICLE*) particle)->positionZ = scratch_vector[2] * spawn_scale;
					spawn_scale = spawn_scale * ((D3_PARTICLE_EMITTER*) emitter)->f_44;
				}
				else {
					((D3_EMITTER_PARTICLE*) particle)->positionX = 0.0f;
					((D3_EMITTER_PARTICLE*) particle)->positionY = 0.0f;
					((D3_EMITTER_PARTICLE*) particle)->positionZ = 0.0f;
					spawn_scale = RANDOM_SCALED(((D3_PARTICLE_EMITTER*) emitter)->f_6c);
				}
				scratch_vector[0] = scratch_vector[0] * spawn_scale;
				scratch_vector[1] = scratch_vector[1] * spawn_scale;
				scratch_vector[2] = ((D3_PARTICLE_EMITTER*) emitter)->f_70;
				scratch_vector[0] -= ((D3_EMITTER_PARTICLE*) particle)->positionX;
				scratch_vector[1] -= ((D3_EMITTER_PARTICLE*) particle)->positionY;
				scratch_vector[2] -= ((D3_EMITTER_PARTICLE*) particle)->positionZ;
				d3_NormalizeVector(scratch_vector);
				spawn_scale = (float) rand() * RAND_TO_UNIT_FLOAT;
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
			scratch_vector[0] = (float) rand() * RAND_TO_UNIT_FLOAT;
			scratch_vector[1] = (float) rand() * RAND_TO_UNIT_FLOAT;
			scratch_vector[2] = (float) rand() * RAND_TO_UNIT_FLOAT;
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
			((D3_EMITTER_PARTICLE*) particle)->pointSize =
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
			((D3_EMITTER_PARTICLE*) particle)->pointSize =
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
						(1.0f - (float) (((D3_PARTICLE_EMITTER*) emitter)->fadeInEndAge - age) *
									((D3_PARTICLE_EMITTER*) emitter)->fadeInReciprocal) *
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
						(float) (((D3_PARTICLE_EMITTER*) emitter)->lifetimeEndAge - age) * *(float*) (particle + 0x44) *
							((D3_PARTICLE_EMITTER*) emitter)->fadeOutReciprocal)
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
