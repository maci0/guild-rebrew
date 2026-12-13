
#include "Develop/DieGildeAddOn/game/game_data.h"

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

/* ADDRESS: GOLDTL 0x00431dd0 */
/* ADDRESS: GOLDDE 0x0042b480 */
void d3_EvalAnimSlotPosition(Cam* cam, PathState* ps, int segmentIndex, int segmentOffset, float* out)
{
	PathInfo* info;
	Seg* segs;
	Seg* cur;
	Seg* tgt;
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
	if (info->flag != 0) {
		segs = info->segs;
		tgt = &segs[segmentIndex];
		targetLength = tgt->len;
		currentSegment = ps->d;
		currentOffset = ps->e;
		cur = &segs[currentSegment];
		currentLength = cur->len;
		if (segmentOffset == currentOffset && currentSegment == segmentIndex) {
			out[0] = cam->off[0] + cam->pos[0];
			out[1] = cam->off[1] + cam->pos[1];
			out[2] = cam->off[2] + cam->pos[2];
			return;
		}
		if (segmentIndex > currentSegment) {
			t = flt_1_0 - (float) currentOffset / (float) currentLength;
			d[0] = segs[currentSegment + 1].sx - cur->sx;
			d[1] = segs[currentSegment + 1].sy - cur->sy;
			d[2] = segs[currentSegment + 1].sz - cur->sz;
			p[0] = d[0] * t;
			p[1] = d[1] * t;
			p[2] = d[2] * t;
		}
		i = currentSegment + 1;
		if (i < segmentIndex) {
			do {
				d[0] = segs[i + 1].sx - segs[i].sx;
				d[1] = segs[i + 1].sy - segs[i].sy;
				d[2] = segs[i + 1].sz - segs[i].sz;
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
		d[0] = segs[segmentIndex + 1].sx - tgt->sx;
		d[1] = segs[segmentIndex + 1].sy - tgt->sy;
		d[2] = segs[segmentIndex + 1].sz - tgt->sz;
		p[0] += d[0] * t;
		p[1] += d[1] * t;
		p[2] += d[2] * t;
		r[0] = cam->rot[2][0] * p[2] + cam->rot[1][0] * p[1] + cam->rot[0][0] * p[0];
		r[1] = cam->rot[2][1] * p[2] + cam->rot[1][1] * p[1] + cam->rot[0][1] * p[0];
		r[2] = cam->rot[2][2] * p[2] + cam->rot[1][2] * p[1] + cam->rot[0][2] * p[0];
		out[0] = cam->pos[0] + r[0];
		out[1] = cam->pos[1] + r[1];
		out[2] = cam->pos[2] + r[2];
	}
	else {
		segs = info->segs;
		cur = &segs[ps->a];
		p[0] = cur->sx;
		p[1] = cur->sy;
		p[2] = cur->sz;
		d[0] = segs[ps->b].sx - p[0];
		d[1] = segs[ps->b].sy - p[1];
		d[2] = segs[ps->b].sz - p[2];
		t = (float) ps->c / (float) cur->len;
		p[0] += d[0] * t;
		p[1] += d[1] * t;
		p[2] += d[2] * t;
		r[0] = cam->rot[2][0] * p[2] + cam->rot[1][0] * p[1] + cam->rot[0][0] * p[0];
		r[1] = cam->rot[2][1] * p[2] + cam->rot[1][1] * p[1] + cam->rot[0][1] * p[0];
		r[2] = cam->rot[2][2] * p[2] + cam->rot[1][2] * p[1] + cam->rot[0][2] * p[0];
		out[0] = cam->pos[0] + r[0];
		out[1] = cam->pos[1] + r[1];
		out[2] = cam->pos[2] + r[2];
	}
	out[0] = cam->off[0] + out[0];
	out[1] = cam->off[1] + out[1];
	out[2] = cam->off[2] + out[2];
}
