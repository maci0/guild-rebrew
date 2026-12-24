#include <math.h>
#include <stdlib.h>

typedef struct {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} Bytes4;

typedef struct {
	float radial_extent;
	float vertical_extent;
	float third_parameter;
	char pad0[0x14];
	int duration_ticks;
	int pad1;
	char* particles;
#if defined(REBREW_GOLD)
	char pad2[0xa4];
#else
	char pad2[0xac];
#endif
	int count;
} ExplosionEmitterView;

int* d3_CreateParticleSystem(
	int entryCount,
	char* assetName,
	Bytes4 textureFlags,
	float particleParameter,
	char* attached_scene_object,
	void (*update_callback)(void)
);
void d3_SetEffectPosition(int* effect, float* position);
void d3_UpdateExplosionParticles(void);

/* ADDRESS: GOLDTL 0x00417d00 */
/* ADDRESS: GOLDDETL 0x00415b00 */
/* ADDRESS: GOLD 0x00416040 */
/* ADDRESS: GOLDDE 0x00416040 */
int* d3_CreateExplosionEmitter(
	char* attached_scene_object,
	float* emitter_position,
	int particle_count,
	float radial_extent,
	float vertical_extent,
	float third_shape_parameter,
	float base_particle_scale,
	int duration_ticks
)
{
	Bytes4 texture_flags;
	ExplosionEmitterView* emitter;
	float* particle;
	float direction_jitter[4];
	float direction_extent;
	float inverse_particle_count;
	float azimuth;

	int count;
	int slow_particle_interval;
	int particle_index;

	memset(&texture_flags, 0, sizeof(texture_flags));
	texture_flags.c |= 1;
	texture_flags.a = 0xff;
	emitter = (ExplosionEmitterView*) d3_CreateParticleSystem(
		particle_count,
		"Explosion",
		texture_flags,
		base_particle_scale,
		attached_scene_object,
		d3_UpdateExplosionParticles
	);
	if (emitter != 0) {
		count = emitter->count;
		slow_particle_interval = count / 6;
		inverse_particle_count = 1.0f / (float) count;
		d3_SetEffectPosition((int*) emitter, emitter_position);
		emitter->radial_extent = radial_extent;
		emitter->vertical_extent = vertical_extent;
		emitter->third_parameter = third_shape_parameter;
		emitter->duration_ticks = duration_ticks;
		for (particle_index = 0, particle = (float*) emitter->particles; particle_index < emitter->count;
			 particle_index++, particle += 0x15) {
			*(unsigned char*) ((char*) particle + 0x51) |= 1;
			direction_jitter[0] = rand() * 3.0518509447574615e-05f;
			direction_jitter[1] = rand() * 3.0518509447574615e-05f;
			direction_jitter[2] = rand() * 3.0518509447574615e-05f;
			direction_jitter[0] = direction_jitter[0] * (emitter->vertical_extent * 0.1f);
			direction_jitter[1] = direction_jitter[1] * (emitter->vertical_extent * 0.1f);
			direction_jitter[2] = (emitter->vertical_extent * 0.1f) * direction_jitter[2];
			direction_jitter[0] = direction_jitter[0] - emitter->vertical_extent * 0.05f;
			direction_jitter[1] = direction_jitter[1] - emitter->vertical_extent * 0.025f;
			direction_jitter[2] = direction_jitter[2] - emitter->vertical_extent * 0.05f;
			azimuth = rand() * 1.9175345e-4f;
			direction_extent =
				(float) sin(((float) particle_index * inverse_particle_count) * 1.5707964f) * emitter->vertical_extent;
			particle[5] = direction_extent;
			direction_extent =
				sqrt(emitter->radial_extent * emitter->radial_extent - direction_extent * direction_extent);
			particle[4] = (float) sin(azimuth) * direction_extent + direction_jitter[0];

			particle[5] = direction_jitter[1] + particle[5];

			particle[6] = (float) cos(azimuth) * direction_extent + direction_jitter[2];
			if (particle_index % slow_particle_interval == 0) {
				particle[4] = particle[4] * 0.4f;
				particle[5] = particle[5] * 0.2f;
				particle[6] = particle[6] * 0.4f;
			}
		}
	}
	return (int*) emitter;
}
