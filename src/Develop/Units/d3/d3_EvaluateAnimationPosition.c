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

/* Inferred name: evaluates animation displacement in object coordinates. */
/* ADDRESS: GOLDDE 0x00432190 */
void d3_EvaluateAnimationPosition(
	D3_ANIMATION_CAMERA_STATE* cam,
	D3_ANIMATION_PATH_STATE* ps,
	int segmentIndex,
	int segmentOffset,
	float* out
)
{

	int currentSegment;
	int currentOffset, currentLength, targetLength;
	D3_ANIMATION_PATH_INFO* info;
	int i;
	float t;
	float p[4];
	float d[4];

	info = ps->info;
	out[0] = 0.0f;
	out[1] = 0.0f;
	out[2] = 0.0f;
	if (info->pathActive != 0) {
		targetLength = info->segments[segmentIndex].segmentLength;
		currentSegment = ps->currentSegmentIndex;
		currentOffset = ps->currentSegmentOffset;
		currentLength = info->segments[currentSegment].segmentLength;
		if (segmentOffset == currentOffset && currentSegment == segmentIndex) {
			out[0] = cam->outputPositionOffset[0] + cam->position[0];
			out[1] = cam->outputPositionOffset[1] + cam->position[1];
			out[2] = cam->outputPositionOffset[2] + cam->position[2];
			return;
		}
		if (currentSegment < segmentIndex) {
			t = 1.0f - (float) currentOffset / (float) currentLength;
			p[0] = info->segments[currentSegment + 1].positionX - info->segments[currentSegment].positionX;
			p[1] = info->segments[currentSegment + 1].positionY - info->segments[currentSegment].positionY;
			p[2] = info->segments[currentSegment + 1].positionZ - info->segments[currentSegment].positionZ;
			d[0] = p[0] * t;
			d[1] = p[1] * t;
			d[2] = p[2] * t;
		}
		for (i = currentSegment + 1; i < segmentIndex; i++) {
			p[0] = info->segments[i + 1].positionX - info->segments[i].positionX;
			p[1] = info->segments[i + 1].positionY - info->segments[i].positionY;
			p[2] = info->segments[i + 1].positionZ - info->segments[i].positionZ;
			d[0] += p[0];
			d[1] += p[1];
			d[2] += p[2];
		}
		if (currentSegment == segmentIndex) {
			segmentOffset -= currentOffset;
			t = (float) segmentOffset / (float) targetLength;
		}
		else {
			t = (float) segmentOffset / (float) targetLength;
		}
		p[0] = info->segments[segmentIndex + 1].positionX - info->segments[segmentIndex].positionX;
		p[1] = info->segments[segmentIndex + 1].positionY - info->segments[segmentIndex].positionY;
		p[2] = info->segments[segmentIndex + 1].positionZ - info->segments[segmentIndex].positionZ;
		p[0] *= t;
		p[1] *= t;
		p[2] *= t;
		d[0] += p[0];
		d[1] += p[1];
		d[2] += p[2];
		p[0] = cam->rotationBasis[2][0] * d[2] + cam->rotationBasis[1][0] * d[1] + cam->rotationBasis[0][0] * d[0];
		p[1] = cam->rotationBasis[2][1] * d[2] + cam->rotationBasis[1][1] * d[1] + cam->rotationBasis[0][1] * d[0];
		p[2] = cam->rotationBasis[2][2] * d[2] + cam->rotationBasis[1][2] * d[1] + cam->rotationBasis[0][2] * d[0];
		out[0] = p[0] + cam->position[0];
		out[1] = p[1] + cam->position[1];
		out[2] = p[2] + cam->position[2];
	}
	else {
		p[0] = info->segments[ps->startSegmentIndex].positionX;
		p[1] = info->segments[ps->startSegmentIndex].positionY;
		p[2] = info->segments[ps->startSegmentIndex].positionZ;
		d[0] = info->segments[ps->endSegmentIndex].positionX - p[0];
		d[1] = info->segments[ps->endSegmentIndex].positionY - p[1];
		d[2] = info->segments[ps->endSegmentIndex].positionZ - p[2];
		t = (float) ps->segmentOffset / (float) info->segments[ps->startSegmentIndex].segmentLength;
		p[0] = d[0] * t + p[0];
		p[1] = d[1] * t + p[1];
		p[2] = d[2] * t + p[2];
		d[0] = cam->rotationBasis[2][0] * p[2] + cam->rotationBasis[1][0] * p[1] + cam->rotationBasis[0][0] * p[0];
		d[1] = cam->rotationBasis[2][1] * p[2] + cam->rotationBasis[1][1] * p[1] + cam->rotationBasis[0][1] * p[0];
		d[2] = cam->rotationBasis[2][2] * p[2] + cam->rotationBasis[1][2] * p[1] + cam->rotationBasis[0][2] * p[0];
		out[0] = d[0] + cam->position[0];
		out[1] = d[1] + cam->position[1];
		out[2] = d[2] + cam->position[2];
	}
	out[0] = cam->outputPositionOffset[0] + out[0];
	out[1] = cam->outputPositionOffset[1] + out[1];
	out[2] = cam->outputPositionOffset[2] + out[2];
}
