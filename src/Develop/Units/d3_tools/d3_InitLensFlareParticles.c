#include <stdlib.h>

/* SIZE 0x54 */
typedef struct D3_LENS_FLARE_PARTICLE {
	char pad0[0x4c];
	unsigned char blue;
	unsigned char green;
	unsigned char red;
	char alpha;
	char pad50;
	unsigned char flags;
	char pad52[2];
} D3_LENS_FLARE_PARTICLE;

/* SIZE 0xdc */
typedef struct D3_LENS_FLARE_SYSTEM {
	float gravity;
	float alpha_decay_rate;
	float floor_height;
	char padc[0x28 - 0xc];
	D3_LENS_FLARE_PARTICLE* particles;
	char pad2c[0xd8 - 0x2c];
	int particle_count;
} D3_LENS_FLARE_SYSTEM;

void d3_InitLensFlareParticles(D3_LENS_FLARE_SYSTEM* emitter, float gravity, float alpha_decay_rate, float floor_height)
{
	int particle_index;
	D3_LENS_FLARE_PARTICLE* particle;

	emitter->gravity = gravity;
	emitter->alpha_decay_rate = alpha_decay_rate;
	emitter->floor_height = floor_height;
	particle = emitter->particles;
	for (particle_index = 0; particle_index < emitter->particle_count; particle_index++) {
		particle->flags &= 0xfe;
		particle->red = (rand() & 0x3f) - 0x42;
		particle->green = (rand() & 0x3f) + 0x64;
		particle->blue = (rand() & 0x3f) + 0x32;
		particle++;
	}
}
