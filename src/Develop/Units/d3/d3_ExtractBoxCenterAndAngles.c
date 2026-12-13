#include "Develop/Units/d3/d3_object.h"
extern float flt_0_0;


/* ADDRESS: GOLDTL 0x00451a40 */
void d3_ExtractBoxCenterAndAngles(float* corners, float* centerOut, float* anglesOut)
{
	float basis[16];
	float u[4];
	float v[4];
	float c[4];
	float t[4];
	float* p;
	int i;
	p = corners + 2;

	basis[14] = 0.0f;
	basis[13] = 0.0f;
	basis[12] = 0.0f;
	basis[11] = 0.0f;
	basis[9] = 0.0f;
	basis[8] = 0.0f;
	basis[7] = 0.0f;
	basis[6] = 0.0f;
	basis[4] = 0.0f;
	basis[3] = 0.0f;
	basis[2] = 0.0f;
	basis[1] = 0.0f;
	basis[15] = 1.0f;
	basis[10] = 1.0f;
	basis[5] = 1.0f;
	basis[0] = 1.0f;
	u[0] = p[0xe] - p[0x12];
	u[1] = p[0xf] - p[0x13];
	u[2] = p[0x10] - p[0x14];
	v[0] = p[-2] - p[2];
	v[1] = p[-1] - p[3];
	v[2] = p[0] - p[4];
	u[0] = v[0] + u[0];
	u[1] = v[1] + u[1];
	u[2] = v[2] + u[2];
	v[0] = p[0x16] - p[0x1a];
	v[1] = p[0x17] - p[0x1b];
	v[2] = p[0x18] - p[0x1c];
	u[0] = v[0] + u[0];
	u[1] = v[1] + u[1];
	u[2] = v[2] + u[2];
	v[0] = p[6] - p[0xa];
	v[1] = p[7] - p[0xb];
	v[2] = p[8] - p[0xc];
	t[0] = v[0] + u[0];
	t[1] = v[1] + u[1];
	t[2] = v[2] + u[2];
	basis[0] = t[0];
	basis[1] = t[1];
	basis[2] = t[2];
	d3_NormalizeVector(basis + 0);

	u[0] = p[0x1a] - p[0x12];
	u[1] = p[0x1b] - p[0x13];
	u[2] = p[0x1c] - p[0x14];
	v[0] = p[0xa] - p[2];
	v[1] = p[0xb] - p[3];
	v[2] = p[0xc] - p[4];
	u[0] = v[0] + u[0];
	u[1] = v[1] + u[1];
	u[2] = v[2] + u[2];
	v[0] = p[0x16] - p[0xe];
	v[1] = p[0x17] - p[0xf];
	v[2] = p[0x18] - p[0x10];
	u[0] = v[0] + u[0];
	u[1] = v[1] + u[1];
	u[2] = v[2] + u[2];
	v[0] = p[6] - p[-2];
	v[1] = p[7] - p[-1];
	v[2] = p[8] - p[0];
	t[0] = v[0] + u[0];
	t[1] = v[1] + u[1];
	t[2] = v[2] + u[2];
	basis[4] = t[0];
	basis[5] = t[1];
	basis[6] = t[2];
	d3_NormalizeVector(basis + 4);

	u[0] = p[2] - p[0x12];
	u[1] = p[3] - p[0x13];
	u[2] = p[4] - p[0x14];
	v[0] = p[0xa] - p[0x1a];
	v[1] = p[0xb] - p[0x1b];
	v[2] = p[0xc] - p[0x1c];
	u[0] = v[0] + u[0];
	u[1] = v[1] + u[1];
	u[2] = v[2] + u[2];
	v[0] = p[-2] - p[0xe];
	v[1] = p[-1] - p[0xf];
	v[2] = p[0] - p[0x10];
	u[0] = v[0] + u[0];
	u[1] = v[1] + u[1];
	u[2] = v[2] + u[2];
	v[0] = p[6] - p[0x16];
	v[1] = p[7] - p[0x17];
	v[2] = p[8] - p[0x18];
	t[0] = v[0] + u[0];
	t[1] = v[1] + u[1];
	t[2] = v[2] + u[2];
	basis[8] = t[0];
	basis[9] = t[1];
	basis[10] = t[2];
	d3_NormalizeVector(basis + 8);

	d3_MatrixToEulerAngles(basis, anglesOut);

	c[0] = 0.0f;
	c[1] = 0.0f;
	c[2] = 0.0f;
	i = 8;
	do {
		c[0] += p[-2];
		c[1] += p[-1];
		c[2] += p[0];
		p += 4;
	} while (--i != 0);
	centerOut[0] = c[0] * 0.125f;
	centerOut[1] = c[1] * 0.125f;
	centerOut[2] = c[2] * 0.125f;
}
