#include "Develop/Units/d3/d3_object.h"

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

/* ADDRESS: GOLDDETL 0x004163a0 */
/* ADDRESS: GOLDDE 0x004168e0 */
int* d3_SpawnRockDebrisEffect(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	int base_particle_scale,
	int particle_scale_variation,
	int gravity,
	int opacity_fade_rate,
	int bounce_floor_height,
	int horizontal_launch_speed,
	int minimum_vertical_launch_speed,
	int vertical_launch_speed_spread,
	int packed_particle_color
)
{
	Bytes4 effectFlags;
	int* effectState;

	memset(&effectFlags, 0, sizeof(effectFlags));
	effectFlags.c |= 2;
	effectFlags.a = 0x7f;
	effectState = d3_CreateParticleSystem(
		particle_count,
		"Erdbrocken_an0",
		effectFlags,
		base_particle_scale,
		attached_scene_object,
		(void (*)(void)) d3_UpdateRockDebrisParticles
	);
	if (effectState != 0) {
		d3_SetEffectPosition(effectState, emitter_position);
		effectState[0] = particle_scale_variation;
		effectState[1] = gravity;
		effectState[2] = opacity_fade_rate;
		effectState[3] = bounce_floor_height;
		effectState[4] = horizontal_launch_speed;
		effectState[5] = minimum_vertical_launch_speed;
		effectState[6] = vertical_launch_speed_spread;
		effectState[8] = 1;
		effectState[9] = packed_particle_color;
	}
	return effectState;
}
