#include <math.h>

void __cdecl d3_LerpVec3(float*, float*, float, float*);
void __cdecl d3_NormalizeVector(float*);

void __cdecl d3_ResetSkyDomeVertices(char* o, char flag)
{
	float vc[4];
	float v0[4];
	float v1[4];
	float t, x, y;
	int w, h;
	int i, j;
	float* normZ;
	float* vtx;

	if (o == 0) {
		return;
	}
	*(int*) (o + 0xaa8) = -1;
	if (flag == 0) {
		return;
	}
	w = *(int*) 0xfc2938 - *(int*) 0xfc2930;
	h = *(int*) 0xfc293c - *(int*) 0xfc2934;
	normZ = (float*) (o + 0x60c);
	vtx = (float*) (o + 8);
	y = (float) *(int*) 0xfc2934;
	for (i = 0; i < 6; i++) {
		t = (float) i * 0.2f;
		d3_LerpVec3((float*) 0xfc2990, (float*) 0xfc2970, t, v0);
		d3_LerpVec3((float*) 0xfc2980, (float*) 0xfc2960, t, v1);
		x = (float) *(int*) 0xfc2930;
		for (j = 0; j < 8; j++) {
			d3_LerpVec3(v0, v1, (float) j * 0.1428571492433548f, vc);
			d3_NormalizeVector(vc);
			vtx[-2] = x;
			vtx[-1] = y;
			vtx[0] = 1.0f;
			vtx[1] = 1.0f;
			*normZ = (float) atan2(vc[0], vc[2]);
			normZ += 4;
			vtx += 8;
			x += (float) w * 0.1428571492433548f;
		}
		y += (float) h * 0.2f;
	}
}
