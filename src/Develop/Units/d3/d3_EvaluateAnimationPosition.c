


typedef struct Cam {
    char pad_00[0x4c];
    float pos[3];
    char pad_58[0x20];
    float off[3];
    char pad_84[0x108];
    float rot[3][4];
} Cam;

typedef struct Seg {
    int id;
    int len;
    char pad_08[0x18];
    float sx;
    float sy;
    float sz;
    char pad_2c[0x94];
} Seg;

typedef struct PathInfo {
    char pad_00[0x15c];
    Seg* segs;
    char pad_160[9];
    unsigned char flag;
} PathInfo;

typedef struct PathState {
    int a;
    int b;
    int c;
    int d;
    int e;
    char pad_14[0x54];
    PathInfo* info;
} PathState;

/* Inferred name: evaluates animation displacement in object coordinates. */
void d3_EvaluateAnimationPosition(Cam* cam, PathState* ps, int segmentIndex, int segmentOffset, float* out)
{

	int currentSegment;
	int currentOffset, currentLength, targetLength;
	PathInfo* info;
	int i;
	float t;
	float p[4];
	float d[4];

	info = ps->info;
	out[0] = 0.0f;
	out[1] = 0.0f;
	out[2] = 0.0f;
	if (info->flag != 0) {
		targetLength = info->segs[segmentIndex].len;
		currentSegment = ps->d;
		currentOffset = ps->e;
		currentLength = info->segs[currentSegment].len;
		if (segmentOffset == currentOffset && currentSegment == segmentIndex) {
			out[0] = cam->off[0] + cam->pos[0];
			out[1] = cam->off[1] + cam->pos[1];
			out[2] = cam->off[2] + cam->pos[2];
			return;
		}
		if (currentSegment < segmentIndex) {
			t = 1.0f - (float) currentOffset / (float) currentLength;
			p[0] = info->segs[currentSegment + 1].sx - info->segs[currentSegment].sx;
			p[1] = info->segs[currentSegment + 1].sy - info->segs[currentSegment].sy;
			p[2] = info->segs[currentSegment + 1].sz - info->segs[currentSegment].sz;
			d[0] = p[0] * t;
			d[1] = p[1] * t;
			d[2] = p[2] * t;
		}
		for (i = currentSegment + 1; i < segmentIndex; i++) {
			p[0] = info->segs[i + 1].sx - info->segs[i].sx;
			p[1] = info->segs[i + 1].sy - info->segs[i].sy;
			p[2] = info->segs[i + 1].sz - info->segs[i].sz;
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
		p[0] = info->segs[segmentIndex + 1].sx - info->segs[segmentIndex].sx;
		p[1] = info->segs[segmentIndex + 1].sy - info->segs[segmentIndex].sy;
		p[2] = info->segs[segmentIndex + 1].sz - info->segs[segmentIndex].sz;
		p[0] *= t;
		p[1] *= t;
		p[2] *= t;
		d[0] += p[0];
		d[1] += p[1];
		d[2] += p[2];
		p[0] = cam->rot[2][0] * d[2] + cam->rot[1][0] * d[1] + cam->rot[0][0] * d[0];
		p[1] = cam->rot[2][1] * d[2] + cam->rot[1][1] * d[1] + cam->rot[0][1] * d[0];
		p[2] = cam->rot[2][2] * d[2] + cam->rot[1][2] * d[1] + cam->rot[0][2] * d[0];
		out[0] = p[0] + cam->pos[0];
		out[1] = p[1] + cam->pos[1];
		out[2] = p[2] + cam->pos[2];
	}
	else {
		p[0] = info->segs[ps->a].sx;
		p[1] = info->segs[ps->a].sy;
		p[2] = info->segs[ps->a].sz;
		d[0] = info->segs[ps->b].sx - p[0];
		d[1] = info->segs[ps->b].sy - p[1];
		d[2] = info->segs[ps->b].sz - p[2];
		t = (float) ps->c / (float) info->segs[ps->a].len;
		p[0] = d[0] * t + p[0];
		p[1] = d[1] * t + p[1];
		p[2] = d[2] * t + p[2];
		d[0] = cam->rot[2][0] * p[2] + cam->rot[1][0] * p[1] + cam->rot[0][0] * p[0];
		d[1] = cam->rot[2][1] * p[2] + cam->rot[1][1] * p[1] + cam->rot[0][1] * p[0];
		d[2] = cam->rot[2][2] * p[2] + cam->rot[1][2] * p[1] + cam->rot[0][2] * p[0];
		out[0] = d[0] + cam->pos[0];
		out[1] = d[1] + cam->pos[1];
		out[2] = d[2] + cam->pos[2];
	}
	out[0] = cam->off[0] + out[0];
	out[1] = cam->off[1] + out[1];
	out[2] = cam->off[2] + out[2];
}
