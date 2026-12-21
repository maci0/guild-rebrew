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
/* ADDRESS: GOLDDETL 0x004159f0 */
/* ADDRESS: GOLDDE 0x00415f30 */
int d3_UpdateExplosionParticles(struct D3_EXPLOSION_TRACK* track, unsigned int tick)
{
	struct D3_EXPLOSION_KEYFRAME* keyframes;
	float progress;
	int keyframe_index;

	keyframes = track->keyframes;
	progress = (float) (tick - keyframes->startTime) / (float) track->duration;
	if (progress >= 0.0 && progress <= 1.0) {
		progress = 1.0f - ((float) cos((progress + 1.0f) * 1.5707964f) + 1.0f);
		for (keyframe_index = 0; keyframe_index < track->keyframeCount; keyframe_index++) {
			keyframes[keyframe_index].position[0] = progress * keyframes[keyframe_index].direction[0];
			keyframes[keyframe_index].position[1] =
				(keyframes[keyframe_index].direction[1] + track->verticalLift) * progress;
			keyframes[keyframe_index].position[2] = progress * keyframes[keyframe_index].direction[2];
			keyframes[keyframe_index].volumeScale = (progress * 0.4f + 1.0f) * track->baseVolume;
			keyframes[keyframe_index].intensityLevel = ((1.0f - progress) * 255.0f);
		}
	}
	return tick < track->keyframes->startTime + track->duration;
}
