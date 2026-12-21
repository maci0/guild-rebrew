#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern double dbl_9_6;

int rand(void);

typedef struct LENS_FLARE_PARTICLE {
	float velocity_x;
	float velocity_y;
	float velocity_z;
	float f0c;
	float alpha_level;
	float f14;
	float f18;
	float f1c;
	int f20;
	float f24;
	float f28;
	float f2c;
	unsigned int last_update_tick;
	float f34;
	float position_x;
	float position_y;
	float position_z;
	float f44;
	float point_size;
	char color_bgr[3];
	char alpha;
	char pad50;
	char flags;
	char pad52[2];
} LENS_FLARE_PARTICLE; /* SIZE 0x54 */

typedef struct LENS_FLARE_EMITTER {
	float gravity;
	float alpha_decay_rate;
	float floor_height;
	char pad0c[0x14];
	int spawn_requested;
	char pad24[4];
	LENS_FLARE_PARTICLE* particles;
	char pad2c[0xac];
	int particle_count;
} LENS_FLARE_EMITTER; /* SIZE 0xdc */

/* ADDRESS: GOLDTL 0x004172e0 */
unsigned char d3_UpdateLensFlareParticles(LENS_FLARE_EMITTER* emitter, unsigned int current_tick)
{
	LENS_FLARE_PARTICLE* particle;
	int particle_index;
	float delta_time;

	particle_index = 0;
	if (emitter->spawn_requested != 0) {
		particle = emitter->particles;
		emitter->spawn_requested = 0;
		for (; particle_index < emitter->particle_count; particle_index++, particle++) {
			if (!(particle->flags & 1)) {
				particle->position_x = (float) ((float) rand() * 3.0518509447574615e-05f * dbl_4_0) - 2.0f;
				particle->position_y = (float) ((float) rand() * 3.0518509447574615e-05f * dbl_3_0) - 1.5f;
				particle->position_z = (float) ((float) rand() * 3.0518509447574615e-05f * dbl_4_0) - 2.0f;
				particle->velocity_x = (float) ((float) rand() * 3.0518509447574615e-05f * dbl_10) - 5.0f;
				particle->velocity_y = (float) rand() * 3.0518509447574615e-05f * flt_4 + 0.5f;
				particle->velocity_z = (float) ((float) rand() * 3.0518509447574615e-05f * dbl_9_6) - 4.8f;
				particle->alpha_level = ((rand() & 0x7f) + 0x7f);
				particle->last_update_tick = current_tick;
				particle->flags = particle->flags | 1;
				particle->point_size = (float) rand() * 3.0518509447574615e-05f + 1.0f;
			}
		}
	}
	particle = emitter->particles;
	for (particle_index = 0; particle_index < emitter->particle_count; particle_index++, particle++) {
		if (particle->flags & 1) {
			delta_time = (float) (current_tick - particle->last_update_tick) * 0.33333334f;
			particle->last_update_tick = current_tick;
			particle->position_x = delta_time * particle->velocity_x + particle->position_x;
			particle->position_y = delta_time * particle->velocity_y + particle->position_y;
			particle->position_z = delta_time * particle->velocity_z + particle->position_z;
			if (particle->position_y < emitter->floor_height) {
				particle->position_y = emitter->floor_height;
				particle->velocity_y = particle->velocity_y * -0.37f;
				particle->velocity_x = particle->velocity_x - particle->velocity_x * 0.61f;
				particle->velocity_z = particle->velocity_z - particle->velocity_z * 0.59f;
			}
			else {
				particle->velocity_y = particle->velocity_y - delta_time * emitter->gravity;
			}
			particle->alpha_level = particle->alpha_level - delta_time * emitter->alpha_decay_rate;
			if (particle->alpha_level > 0.0) {
				particle->alpha = (int) particle->alpha_level;
			}
			else {
				particle->flags = particle->flags & 0xfe;
			}
		}
	}
	return 1;
}
