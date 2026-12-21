/* SIZE 0x54 */
struct D3_SMOKE_KEYFRAME {
	float gain;
	float decay;
	char pad8[8];
	float direction[3];
	float peakProgress;
	char pad20[0x10];
	unsigned int startTick;
	char pad34[4];
	float position[3];
	char pad44[0xb];
	unsigned char level;
	char pad50;
	unsigned char active : 1;
	char pad52[2];
};

/* Partial track view: Gold 0xd4, add-ons 0xdc. Native allocation extent is unknown. */
struct D3_SMOKE_TRACK {
	float scale;
	char pad4[0x1c];
	unsigned int duration;
	char pad24[4];
	struct D3_SMOKE_KEYFRAME* keyframes;
#if defined(REBREW_GOLD)
	char pad2c[0xa4];
#else
	char pad2c[0xac];
#endif
	int keyframeCount;
};

/* ADDRESS: GOLDTL 0x00417f00 */
/* ADDRESS: GOLDDETL 0x00415d00 */
/* ADDRESS: GOLDDE 0x00416240 */
int d3_UpdateSmokeParticles(struct D3_SMOKE_TRACK* track, unsigned int tick)
{
	struct D3_SMOKE_KEYFRAME* keyframe;
	float progress;
	int inactive_count;
	int keyframe_index;

	inactive_count = 0;
	keyframe_index = 0;
	keyframe = track->keyframes;
	for (; keyframe_index < track->keyframeCount; keyframe_index++, keyframe++) {
		if (tick >= keyframe->startTick && tick <= keyframe->startTick + track->duration) {
			progress = (float) (tick - keyframe->startTick) / (float) track->duration;
			keyframe->position[0] = progress * keyframe->direction[0];
			keyframe->position[1] = progress * keyframe->direction[1];
			keyframe->position[2] = progress * keyframe->direction[2];
			if (progress < keyframe->peakProgress) {
				keyframe->level = (keyframe->gain * track->scale * progress);
			}
			else {
				keyframe->level = ((1.0 - (progress - keyframe->peakProgress) * keyframe->decay) * track->scale);
			}
			keyframe->active = 1;
		}
		else {
			keyframe->active = 0;
		}
		if (!keyframe->active) {
			inactive_count++;
		}
	}
	return inactive_count < track->keyframeCount;
}
