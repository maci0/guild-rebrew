#include <stdlib.h>
#include <string.h>

/* SIZE 0x4 */
typedef struct {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} Bytes4;

int* d3_CreateParticleSystem(int n, const char* name, Bytes4 f, int a, int b, void (*cb)(void));
void d3_SetEffectPosition(int* s, float* pos);
void d3_UpdateSmokeParticles(void);
#include "Develop/DieGildeAddOn/game/game_data.h"

#if defined(REBREW_GOLD)
/* Gold count loads4163d7/416530 and random calls41641d onward. */
#define D3_SMOKE_PARTICLE_COUNT_INDEX 0x34
#define rand rand
#else
#define D3_SMOKE_PARTICLE_COUNT_INDEX 0x36
#endif

/* 0 to 1. */
#define RAND_UNIT_FLOAT() ((float) rand() * 3.0518509447574615e-05f)

/* ADDRESS: GOLDTL 0x00418000 */
/* ADDRESS: GOLDDETL 0x00415e00 */
/* ADDRESS: GOLD 0x00416340 */
/* ADDRESS: GOLDDE 0x00416340 */
int* d3_CreateSmokeEmitter(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	int base_particle_scale,
	int unused_particle_parameter,
	int vertical_peak_reference,
	float initial_vertical_direction,
	int intensity_scale,
	float direction_jitter_width,
	float* direction,
	int duration_ticks,
	int spawn_interval_ticks,
	Bytes4 color
)
{
	Bytes4 texture_flags;
	float direction_jitter[4];
	int* emitter;
	int start_tick;
	float half_jitter_width;
	unsigned char* particle;
	int spawn_delay_ticks;
	int particle_index;
	int color_variation_mask;

	memset(&texture_flags, 0, sizeof(texture_flags));
	texture_flags.a = 0x7f;
	texture_flags.c |= 2;
	emitter = d3_CreateParticleSystem(
		particle_count,
		"Rauch",
		texture_flags,
		base_particle_scale,
		attached_scene_object,
		d3_UpdateSmokeParticles
	);
	if (emitter != 0) {
		start_tick = gm_GameTicks;
		color_variation_mask = color.d;
		d3_SetEffectPosition(emitter, emitter_position);
		emitter[0] = intensity_scale;
		emitter[1] = vertical_peak_reference;
		emitter[4] = *(int*) &direction[0];
		emitter[5] = *(int*) &direction[1];
		emitter[6] = *(int*) &direction[2];
		emitter[8] = duration_ticks;
		particle_index = 0;
		particle = (unsigned char*) emitter[10];
		if (emitter[D3_SMOKE_PARTICLE_COUNT_INDEX] > 0) {
			spawn_delay_ticks = 0;
			half_jitter_width = direction_jitter_width * 0.5f;
			do {
				*(float*) (particle + 0x10) = direction[0];
				*(float*) (particle + 0x14) = direction[1];
				*(float*) (particle + 0x18) = direction[2];
				*(float*) (particle + 0x14) = initial_vertical_direction;
				direction_jitter[0] = RAND_UNIT_FLOAT();
				direction_jitter[1] = RAND_UNIT_FLOAT();
				direction_jitter[2] = RAND_UNIT_FLOAT();
				direction_jitter[0] *= direction_jitter_width;
				direction_jitter[1] *= direction_jitter_width;
				direction_jitter[2] *= direction_jitter_width;
				direction_jitter[0] -= half_jitter_width;
				direction_jitter[1] -= half_jitter_width;
				direction_jitter[2] -= half_jitter_width;
				*(float*) (particle + 0x10) += direction_jitter[0];
				*(float*) (particle + 0x14) += direction_jitter[1];
				*(float*) (particle + 0x18) += direction_jitter[2];
				*(float*) particle =
					1.0f / (*(float*) (particle + 0x1c) =
								(*(float*) (particle + 0x14) - *(float*) (emitter + 1)) / *(float*) (particle + 0x14));
				particle[0x4f] = 0;
				*(float*) (particle + 4) = 1.0f / (1.0f - *(float*) (particle + 0x1c));
				particle[0x4e] = ((rand() & color_variation_mask) + color.c);
				particle[0x4d] = ((rand() & color_variation_mask) + color.b);
				particle[0x4c] = ((rand() & color_variation_mask) + color.a);
				*(int*) (particle + 0x30) = (rand() & 7) + spawn_delay_ticks + start_tick;
				++particle_index;
				spawn_delay_ticks += spawn_interval_ticks;
				particle += 0x54;
			} while (particle_index < emitter[D3_SMOKE_PARTICLE_COUNT_INDEX]);
		}
	}
	return emitter;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#if !defined(REBREW_GOLD)
#pragma data_seg(".text")
#endif
