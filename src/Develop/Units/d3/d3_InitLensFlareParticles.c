#include <stdlib.h>

/* SIZE 0x54 */
typedef struct D3_LENS_FLARE_PARTICLE {
	char pad0[0x4c];
	unsigned char r;
	unsigned char g;
	unsigned char b;
	char pad4f[2];
	unsigned char flags;
	char pad52[2];
} D3_LENS_FLARE_PARTICLE;

/* SIZE 0xdc */
typedef struct D3_LENS_FLARE_SYSTEM {
	float a;
	float b;
	float c;
	char padc[0x28 - 0xc];
	D3_LENS_FLARE_PARTICLE* particles;
	char pad2c[0xd8 - 0x2c];
	int particleCount;
} D3_LENS_FLARE_SYSTEM;

void d3_InitLensFlareParticles(D3_LENS_FLARE_SYSTEM* s, float a, float b, float c)
{
	int i;
	D3_LENS_FLARE_PARTICLE* p;

	s->a = a;
	s->b = b;
	s->c = c;
	p = s->particles;
	for (i = 0; i < s->particleCount; i++) {
		p->flags &= 0xfe;
		p->b = (rand() & 0x3f) - 0x42;
		p->g = (rand() & 0x3f) + 0x64;
		p->r = (rand() & 0x3f) + 0x32;
		p++;
	}
}
