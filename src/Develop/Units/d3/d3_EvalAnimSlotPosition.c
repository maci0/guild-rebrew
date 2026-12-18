extern float g_6628a0;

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
	int key,
	int t,
	float* out
)
{
	D3_ANIMATION_PATH_INFO* info;
	D3_PATH_SEGMENT* frames;
	int cur;
	int curt;
	int keylen;
	int curlen;
	int i;
	float f;
	float d[4];
	float acc[4];

	info = ps->info;
	out[0] = 0.0f;
	out[1] = 0.0f;
	out[2] = 0.0f;
	if (info->pathActive != 0) {
		frames = info->segments;
		keylen = frames[key].segmentLength;
		cur = ps->currentSegmentIndex;
		curt = ps->currentSegmentOffset;
		curlen = frames[cur].segmentLength;
		if (t == curt && cur == key) {
			out[0] = cam->outputPositionOffset[0] + cam->position[0];
			out[1] = cam->outputPositionOffset[1] + cam->position[1];
			out[2] = cam->outputPositionOffset[2] + cam->position[2];
			return;
		}
		if (cur < key) {
			f = g_6628a0 - (float) curt / (float) curlen;
			d[0] = frames[cur + 1].positionX - frames[cur].positionX;
			d[1] = frames[cur + 1].positionY - frames[cur].positionY;
			d[2] = frames[cur + 1].positionZ - frames[cur].positionZ;
			acc[0] = d[0] * f;
			acc[1] = d[1] * f;
			acc[2] = d[2] * f;
		}
		for (i = cur + 1; i < key; i++) {
			d[0] = frames[i + 1].positionX - frames[i].positionX;
			d[1] = frames[i + 1].positionY - frames[i].positionY;
			d[2] = frames[i + 1].positionZ - frames[i].positionZ;
			acc[0] += d[0];
			acc[1] += d[1];
			acc[2] += d[2];
		}
		if (cur == key) {
			t -= curt;
			f = (float) t / (float) keylen;
		}
		else {
			f = (float) t / (float) keylen;
		}
		d[0] = frames[key + 1].positionX - frames[key].positionX;
		d[1] = frames[key + 1].positionY - frames[key].positionY;
		d[2] = frames[key + 1].positionZ - frames[key].positionZ;
		d[0] *= f;
		d[1] *= f;
		d[2] *= f;
		acc[0] += d[0];
		acc[1] += d[1];
		acc[2] += d[2];
		d[0] = acc[2] * cam->rotationBasis[2][0] + acc[1] * cam->rotationBasis[1][0] + acc[0] * cam->rotationBasis[0][0];
		d[1] = acc[2] * cam->rotationBasis[2][1] + acc[1] * cam->rotationBasis[1][1] + acc[0] * cam->rotationBasis[0][1];
		d[2] = acc[2] * cam->rotationBasis[2][2] + acc[1] * cam->rotationBasis[1][2] + acc[0] * cam->rotationBasis[0][2];
		out[0] = d[0] + cam->position[0];
		out[1] = d[1] + cam->position[1];
		out[2] = d[2] + cam->position[2];
	}
	else {
		frames = info->segments;
		d[0] = frames[ps->startSegmentIndex].positionX;
		d[1] = frames[ps->startSegmentIndex].positionY;
		d[2] = frames[ps->startSegmentIndex].positionZ;
		acc[0] = frames[ps->endSegmentIndex].positionX - d[0];
		acc[1] = frames[ps->endSegmentIndex].positionY - d[1];
		acc[2] = frames[ps->endSegmentIndex].positionZ - d[2];
		f = (float) ps->segmentOffset / (float) frames[ps->startSegmentIndex].segmentLength;
		d[0] += acc[0] * f;
		d[1] += acc[1] * f;
		d[2] += acc[2] * f;
		acc[0] = d[2] * cam->rotationBasis[2][0] + d[1] * cam->rotationBasis[1][0] + d[0] * cam->rotationBasis[0][0];
		acc[1] = d[2] * cam->rotationBasis[2][1] + d[1] * cam->rotationBasis[1][1] + d[0] * cam->rotationBasis[0][1];
		acc[2] = d[2] * cam->rotationBasis[2][2] + d[1] * cam->rotationBasis[1][2] + d[0] * cam->rotationBasis[0][2];
		out[0] = acc[0] + cam->position[0];
		out[1] = acc[1] + cam->position[1];
		out[2] = acc[2] + cam->position[2];
	}
	out[0] = cam->outputPositionOffset[0] + out[0];
	out[1] = cam->outputPositionOffset[1] + out[1];
	out[2] = cam->outputPositionOffset[2] + out[2];
}
