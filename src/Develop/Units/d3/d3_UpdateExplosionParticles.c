#include <math.h>

/* SIZE 0x54 */
struct D3_EXPLOSION_KEYFRAME {
	char pad0[0x10];
	float direction[3];
	char pad1c[0x14];
	unsigned int startTime;
	char pad34[4];
	float position[3];
	char pad44[4];
	float volumeScale;
	char pad4c[3];
	unsigned char intensityLevel;
	char pad50[4];
};

/* SIZE 0xe8 */
struct D3_EXPLOSION_TRACK {
	char pad0[8];
	float verticalLift;
	char padc[0x14];
	unsigned int duration;
	char pad24[4];
	struct D3_EXPLOSION_KEYFRAME* keyframes;
#if defined(REBREW_GOLD)
	char pad2c[0xa4];
	int keyframeCount;
	char padd4[0x10];
#else
	char pad2c[0xac];
	int keyframeCount;
	char paddc[8];
#endif
	float baseVolume;
};

/* ADDRESS: GOLDTL 0x00417bf0 */
/* ADDRESS: GOLDDE 0x004159f0 */
int d3_UpdateExplosionParticles(struct D3_EXPLOSION_TRACK* tr, unsigned int t)
{
	struct D3_EXPLOSION_KEYFRAME* k;
	float f;
	int i;

	k = tr->keyframes;
	f = (float) (t - k->startTime) / (float) tr->duration;
	if (f >= 0.0 && f <= 1.0) {
		f = 1.0f - ((float) cos((f + 1.0f) * 1.5707964f) + 1.0f);
		for (i = 0; i < tr->keyframeCount; i++) {
			k[i].position[0] = f * k[i].direction[0];
			k[i].position[1] = (k[i].direction[1] + tr->verticalLift) * f;
			k[i].position[2] = f * k[i].direction[2];
			k[i].volumeScale = (f * 0.4f + 1.0f) * tr->baseVolume;
			k[i].intensityLevel = ((1.0f - f) * 255.0f);
		}
	}
	return t < tr->keyframes->startTime + tr->duration;
}
