#include "Develop/DieGildeAddOn/game/game_data.h"

typedef struct D3_ANIMATION_CAMERA_STATE {
	char pad_00[0x4c];
	float position[3];
	char pad_58[0x20];
	float outputPositionOffset[3];
	char pad_84[0x108];
	float rotationBasis[3][4];
} D3_ANIMATION_CAMERA_STATE;

typedef struct D3_PATH_SEGMENT {
	int id;
	int segmentLength;
	char pad_08[0x18];
	float positionX;
	float positionY;
	float positionZ;
	char pad_2c[0x94];
} D3_PATH_SEGMENT;

typedef struct D3_ANIMATION_PATH_INFO {
	char pad_00[0x15c];
	D3_PATH_SEGMENT* segments;
	char pad_160[9];
	unsigned char pathActive;
} D3_ANIMATION_PATH_INFO;

typedef struct D3_ANIMATION_PATH_STATE {
	int startSegmentIndex;
	int endSegmentIndex;
	int segmentOffset;
	int currentSegmentIndex;
	int currentSegmentOffset;
	char pad_14[0x54];
	D3_ANIMATION_PATH_INFO* info;
} D3_ANIMATION_PATH_STATE;

/* ADDRESS: GOLDTL 0x00431dd0 */
/* ADDRESS: GOLDDETL 0x0042b480 */
void d3_EvalAnimSlotPosition(
	D3_ANIMATION_CAMERA_STATE* cam,
	D3_ANIMATION_PATH_STATE* ps,
	int segmentIndex,
	int segmentOffset,
	float* out
)
{
	D3_ANIMATION_PATH_INFO* info;
	D3_PATH_SEGMENT* segs;
	D3_PATH_SEGMENT* cur;
	D3_PATH_SEGMENT* tgt;
	int currentSegment;
	int currentOffset, currentLength, targetLength;
	int i;
	float p[3];
	float d[3];
	float r[3];
	float t;

	info = ps->info;
	out[0] = 0.0f;
	out[1] = 0.0f;
	out[2] = 0.0f;
	if (info->pathActive != 0) {
		segs = info->segments;
		tgt = &segs[segmentIndex];
		targetLength = tgt->segmentLength;
		currentSegment = ps->currentSegmentIndex;
		currentOffset = ps->currentSegmentOffset;
		cur = &segs[currentSegment];
		currentLength = cur->segmentLength;
		if (segmentOffset == currentOffset && currentSegment == segmentIndex) {
			out[0] = cam->outputPositionOffset[0] + cam->position[0];
			out[1] = cam->outputPositionOffset[1] + cam->position[1];
			out[2] = cam->outputPositionOffset[2] + cam->position[2];
			return;
		}
		if (segmentIndex > currentSegment) {
			t = flt_1_0 - (float) currentOffset / (float) currentLength;
			d[0] = segs[currentSegment + 1].positionX - cur->positionX;
			d[1] = segs[currentSegment + 1].positionY - cur->positionY;
			d[2] = segs[currentSegment + 1].positionZ - cur->positionZ;
			p[0] = d[0] * t;
			p[1] = d[1] * t;
			p[2] = d[2] * t;
		}
		i = currentSegment + 1;
		if (i < segmentIndex) {
			do {
				d[0] = segs[i + 1].positionX - segs[i].positionX;
				d[1] = segs[i + 1].positionY - segs[i].positionY;
				d[2] = segs[i + 1].positionZ - segs[i].positionZ;
				p[0] += d[0];
				p[1] += d[1];
				p[2] += d[2];
				i++;
			} while (i < segmentIndex);
		}
		if (currentSegment == segmentIndex) {
			segmentOffset -= currentOffset;
			t = (float) segmentOffset / (float) targetLength;
		}
		else {
			t = (float) segmentOffset / (float) targetLength;
		}
		d[0] = segs[segmentIndex + 1].positionX - tgt->positionX;
		d[1] = segs[segmentIndex + 1].positionY - tgt->positionY;
		d[2] = segs[segmentIndex + 1].positionZ - tgt->positionZ;
		p[0] += d[0] * t;
		p[1] += d[1] * t;
		p[2] += d[2] * t;
		r[0] = cam->rotationBasis[2][0] * p[2] + cam->rotationBasis[1][0] * p[1] + cam->rotationBasis[0][0] * p[0];
		r[1] = cam->rotationBasis[2][1] * p[2] + cam->rotationBasis[1][1] * p[1] + cam->rotationBasis[0][1] * p[0];
		r[2] = cam->rotationBasis[2][2] * p[2] + cam->rotationBasis[1][2] * p[1] + cam->rotationBasis[0][2] * p[0];
		out[0] = cam->position[0] + r[0];
		out[1] = cam->position[1] + r[1];
		out[2] = cam->position[2] + r[2];
	}
	else {
		segs = info->segments;
		cur = &segs[ps->startSegmentIndex];
		p[0] = cur->positionX;
		p[1] = cur->positionY;
		p[2] = cur->positionZ;
		d[0] = segs[ps->endSegmentIndex].positionX - p[0];
		d[1] = segs[ps->endSegmentIndex].positionY - p[1];
		d[2] = segs[ps->endSegmentIndex].positionZ - p[2];
		t = (float) ps->segmentOffset / (float) cur->segmentLength;
		p[0] += d[0] * t;
		p[1] += d[1] * t;
		p[2] += d[2] * t;
		r[0] = cam->rotationBasis[2][0] * p[2] + cam->rotationBasis[1][0] * p[1] + cam->rotationBasis[0][0] * p[0];
		r[1] = cam->rotationBasis[2][1] * p[2] + cam->rotationBasis[1][1] * p[1] + cam->rotationBasis[0][1] * p[0];
		r[2] = cam->rotationBasis[2][2] * p[2] + cam->rotationBasis[1][2] * p[1] + cam->rotationBasis[0][2] * p[0];
		out[0] = cam->position[0] + r[0];
		out[1] = cam->position[1] + r[1];
		out[2] = cam->position[2] + r[2];
	}
	out[0] = cam->outputPositionOffset[0] + out[0];
	out[1] = cam->outputPositionOffset[1] + out[1];
	out[2] = cam->outputPositionOffset[2] + out[2];
}
