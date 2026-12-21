#include "Develop/Units/d3/d3_object.h"

#include <string.h>

/* SIZE 0x4 */
typedef struct {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} Bytes4;

int* d3_CreateParticleSystem(int n, const char* name, Bytes4 f, float a, int b, void (*cb)(void));

#if defined(REBREW_GOLD)

/* ADDRESS: GOLD 0x00415e90 */
/* ADDRESS: GOLDDE 0x00415e90 */
int* d3_SpawnBlutEffect(
	int attached_scene_object,
	int mode,
	int z_velocity_scale,
	int spray_speed_spread,
	int y_velocity_scale,
	int vertical_spawn_base
)
{
	Bytes4 flags;
	int* result;
	int particle_index;

	memset(&flags, 0, sizeof(flags));
	flags.c |= 2;
	flags.a = 0x7f;
	result = d3_CreateParticleSystem(
		200,
		"Blut",
		flags,
		1.0f,
		attached_scene_object,
		(void (*)(void)) d3_UpdateBloodSprayParticles
	);
	if (result != 0) {
		result[8] = mode * 2 | 1;
		result[0] = z_velocity_scale;
		result[1] = spray_speed_spread;
		result[2] = y_velocity_scale;
		result[3] = vertical_spawn_base;
		for (particle_index = 0; particle_index < result[0x34]; particle_index++) {
			*((unsigned char*) result[10] + particle_index * 0x54 + 0x51) &= 0xfe;
		}
	}
	return result;
}

#else

/* ADDRESS: GOLDTL 0x00417b50 */
/* ADDRESS: GOLDDETL 0x00415950 */
int* d3_SpawnBlutEffect(
	int attached_scene_object,
	int mode,
	int z_velocity_scale,
	int spray_speed_spread,
	int y_velocity_scale,
	int vertical_spawn_base
)
{
	Bytes4 flags;
	int* result;
	int particle_index;

	memset(&flags, 0, sizeof(flags));
	flags.c |= 2;
	flags.a = 0x7f;
	result = d3_CreateParticleSystem(
		200,
		"Blut",
		flags,
		1.0f,
		attached_scene_object,
		(void (*)(void)) d3_UpdateBloodSprayParticles
	);
	if (result != 0) {
		result[8] = mode * 2 | 1;
		result[0] = z_velocity_scale;
		result[1] = spray_speed_spread;
		result[2] = y_velocity_scale;
		result[3] = vertical_spawn_base;
		for (particle_index = 0; particle_index < result[0x36]; particle_index++) {
			*((unsigned char*) result[10] + particle_index * 0x54 + 0x51) &= 0xfe;
		}
	}
	return result;
}

#endif
