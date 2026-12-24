extern float flt_0_2;
extern float g_5ebbfc;
extern float g_fc2990[4];
extern float g_fc2980[4];
extern float g_fc2970[4];
#define D3_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D3_MIN(a, b) ((a) < (b) ? (a) : (b))
float* __stdcall D3DXMatrixTranspose(float* matrix, const float* camera);
#if defined(REBREW_GOLD)
/* clang-format off */
#include <math.h>
/* clang-format on */

void d3_LerpVec3(float*, float*, float, float*);
float d3_SignedPlanarAngle(float*, float*);
void d3_NormalizeVector(float*);
void d3_TransposeMatrix4x4(float*, float*);

extern char* d3_ActiveCamera;
extern float d3_UnitAxisVectors[3];
extern float d3_FrustumCornerRays[20];

/* ADDRESS: GOLD 0x0045d020 */
/* ADDRESS: GOLDDE 0x0045d030 */
void d3_RebuildSkyDomeMesh(unsigned char* p)
{
	float m[16];
	float v[4];
	float corners[4][4];
	float edges[2][4];
	int r;
	int c;
	int sample;
	int count;
	float t;

	if (p == 0) {
		return;
	}

	v[0] = d3_UnitAxisVectors[0] * *(float*) (d3_ActiveCamera + 0x18c) +
		   d3_UnitAxisVectors[1] * *(float*) (d3_ActiveCamera + 0x19c) +
		   d3_UnitAxisVectors[2] * *(float*) (d3_ActiveCamera + 0x1ac);
	v[1] = d3_UnitAxisVectors[0] * *(float*) (d3_ActiveCamera + 0x190) +
		   d3_UnitAxisVectors[1] * *(float*) (d3_ActiveCamera + 0x1a0) +
		   d3_UnitAxisVectors[2] * *(float*) (d3_ActiveCamera + 0x1b0);
	v[2] = d3_UnitAxisVectors[0] * *(float*) (d3_ActiveCamera + 0x194) +
		   d3_UnitAxisVectors[1] * *(float*) (d3_ActiveCamera + 0x1a4) +
		   d3_UnitAxisVectors[2] * *(float*) (d3_ActiveCamera + 0x1b4);

	*(float*) (p + 0xab0) = (float) fmod(d3_SignedPlanarAngle(d3_UnitAxisVectors, v), 6.2831854820251465);
	*(unsigned int*) (p + 0xaa8) = 0x30;

	d3_TransposeMatrix4x4((float*) (d3_ActiveCamera + 0x18c), m);

	corners[0][0] = g_fc2990[0] * m[0] + g_fc2990[1] * m[4] + g_fc2990[2] * m[8];
	corners[0][1] = g_fc2990[0] * m[1] + g_fc2990[1] * m[5] + g_fc2990[2] * m[9];
	corners[0][2] = g_fc2990[0] * m[2] + g_fc2990[1] * m[6] + g_fc2990[2] * m[10];
	corners[1][0] = g_fc2980[0] * m[0] + g_fc2980[1] * m[4] + g_fc2980[2] * m[8];
	corners[1][1] = g_fc2980[0] * m[1] + g_fc2980[1] * m[5] + g_fc2980[2] * m[9];
	corners[1][2] = g_fc2980[0] * m[2] + g_fc2980[1] * m[6] + g_fc2980[2] * m[10];
	corners[2][0] = g_fc2970[0] * m[0] + g_fc2970[1] * m[4] + g_fc2970[2] * m[8];
	corners[2][1] = g_fc2970[0] * m[1] + g_fc2970[1] * m[5] + g_fc2970[2] * m[9];
	corners[2][2] = g_fc2970[0] * m[2] + g_fc2970[1] * m[6] + g_fc2970[2] * m[10];
	corners[3][0] = d3_FrustumCornerRays[0] * m[0] + d3_FrustumCornerRays[1] * m[4] + d3_FrustumCornerRays[2] * m[8];
	corners[3][1] = d3_FrustumCornerRays[0] * m[1] + d3_FrustumCornerRays[1] * m[5] + d3_FrustumCornerRays[2] * m[9];
	corners[3][2] = d3_FrustumCornerRays[0] * m[2] + d3_FrustumCornerRays[1] * m[6] + d3_FrustumCornerRays[2] * m[10];

	for (r = 0; r < 6; r++) {
		t = (float) r * 0.2f;
		d3_LerpVec3(corners[0], corners[2], t, edges[0]);
		d3_LerpVec3(corners[1], corners[3], t, edges[1]);
		for (c = 0; c < 8; c++) {
			sample = c + r * 8;
			d3_LerpVec3(edges[0], edges[1], (float) c * 0.14285715f, (float*) (p + 0x600 + sample * 16));
			d3_NormalizeVector((float*) (p + 0x600 + sample * 16));
			p[sample * 32 + 0x16] = *(float*) (p + 0x604 + sample * 16) > *(float*) (p + 0xab4) ? 1 : 0;
			p[sample * 32 + 0x17] = (unsigned char) (int) D3_MIN(
				255.0f,
				D3_MAX(0.0f, (*(float*) (p + 0x604 + sample * 16) - *(float*) (p + 0xab8)) * *(float*) (p + 0xabc))
			);
		}
	}

	count = 0;
	for (r = 0; r < 5; r++) {
		for (c = 0; c < 7; c++) {
			if (p[(r * 8 + c) * 32 + 0x16] != 0 && p[(r * 8 + c) * 32 + 0x36] != 0 &&
				p[(r * 8 + c) * 32 + 0x116] != 0 && p[(r * 8 + c) * 32 + 0x136] != 0 &&
				(p[(r * 8 + c) * 32 + 0x17] > 0 || p[(r * 8 + c) * 32 + 0x37] > 0 || p[(r * 8 + c) * 32 + 0x117] > 0 ||
				 p[(r * 8 + c) * 32 + 0x137] > 0)) {
				((short*) (p + 0x900))[count++] = (short) (r * 8 + c);
				((short*) (p + 0x900))[count++] = (short) (r * 8 + c + 1);
				((short*) (p + 0x900))[count++] = (short) (r * 8 + c + 8);
				((short*) (p + 0x900))[count++] = (short) (r * 8 + c + 1);
				((short*) (p + 0x900))[count++] = (short) (r * 8 + c + 9);
				((short*) (p + 0x900))[count++] = (short) (r * 8 + c + 8);
			}
		}
	}
	*(int*) (p + 0xaac) = count;
}
#else
extern float d3_FrustumCornerRays[];
extern const float d3_UnitAxisVectors[3];
/* clang-format off */
#include <math.h>
/* clang-format on */

extern char* d3_ActiveCamera;

void d3_LerpVec3(float*, float*, float, float*);
float d3_SignedPlanarAngle(float*, float*);
void d3_NormalizeVector(float*);
float* __stdcall D3DXMatrixTranspose(float*, const float*);

/* ADDRESS: GOLDTL 0x00459050 */
/* ADDRESS: GOLDDETL 0x0044e810 */
void d3_RebuildSkyDomeMesh(unsigned char* p)
{
	float m[16];
	float v[4];
	float corners[4][4];
	float edges[2][4];
	int r;
	int c;
	unsigned int sample;
	int count;
	float t;
	void* locked;

	if (p == 0) {
		return;
	}

	v[0] = d3_UnitAxisVectors[0] * *(float*) (d3_ActiveCamera + 0x18c) +
		   d3_UnitAxisVectors[1] * *(float*) (d3_ActiveCamera + 0x19c) +
		   d3_UnitAxisVectors[2] * *(float*) (d3_ActiveCamera + 0x1ac);
	v[1] = d3_UnitAxisVectors[0] * *(float*) (d3_ActiveCamera + 0x190) +
		   d3_UnitAxisVectors[1] * *(float*) (d3_ActiveCamera + 0x1a0) +
		   d3_UnitAxisVectors[2] * *(float*) (d3_ActiveCamera + 0x1b0);
	v[2] = d3_UnitAxisVectors[0] * *(float*) (d3_ActiveCamera + 0x194) +
		   d3_UnitAxisVectors[1] * *(float*) (d3_ActiveCamera + 0x1a4) +
		   d3_UnitAxisVectors[2] * *(float*) (d3_ActiveCamera + 0x1b4);

	*(float*) (p + 0x14) = (float) fmod(d3_SignedPlanarAngle(d3_UnitAxisVectors, v), 6.2831854820251465);
	*(unsigned int*) (p + 0xc) = 0x30;

	D3DXMatrixTranspose(m, (float*) (d3_ActiveCamera + 0x18c));

	corners[0][0] = d3_FrustumCornerRays[12] * m[0] + d3_FrustumCornerRays[13] * m[4] + d3_FrustumCornerRays[14] * m[8];
	corners[0][1] = d3_FrustumCornerRays[12] * m[1] + d3_FrustumCornerRays[13] * m[5] + d3_FrustumCornerRays[14] * m[9];
	corners[0][2] =
		d3_FrustumCornerRays[12] * m[2] + d3_FrustumCornerRays[13] * m[6] + d3_FrustumCornerRays[14] * m[10];
	corners[1][0] = d3_FrustumCornerRays[8] * m[0] + d3_FrustumCornerRays[9] * m[4] + d3_FrustumCornerRays[10] * m[8];
	corners[1][1] = d3_FrustumCornerRays[8] * m[1] + d3_FrustumCornerRays[9] * m[5] + d3_FrustumCornerRays[10] * m[9];
	corners[1][2] = d3_FrustumCornerRays[8] * m[2] + d3_FrustumCornerRays[9] * m[6] + d3_FrustumCornerRays[10] * m[10];
	corners[2][0] = d3_FrustumCornerRays[4] * m[0] + d3_FrustumCornerRays[5] * m[4] + d3_FrustumCornerRays[6] * m[8];
	corners[2][1] = d3_FrustumCornerRays[4] * m[1] + d3_FrustumCornerRays[5] * m[5] + d3_FrustumCornerRays[6] * m[9];
	corners[2][2] = d3_FrustumCornerRays[4] * m[2] + d3_FrustumCornerRays[5] * m[6] + d3_FrustumCornerRays[6] * m[10];
	corners[3][0] = d3_FrustumCornerRays[0] * m[0] + d3_FrustumCornerRays[1] * m[4] + d3_FrustumCornerRays[2] * m[8];
	corners[3][1] = d3_FrustumCornerRays[0] * m[1] + d3_FrustumCornerRays[1] * m[5] + d3_FrustumCornerRays[2] * m[9];
	corners[3][2] = d3_FrustumCornerRays[0] * m[2] + d3_FrustumCornerRays[1] * m[6] + d3_FrustumCornerRays[2] * m[10];

	for (r = 0; r < 6; r++) {
		t = (float) r * 0.2f;
		d3_LerpVec3(corners[0], corners[2], t, edges[0]);
		d3_LerpVec3(corners[1], corners[3], t, edges[1]);
		for (c = 0; c < 8; c++) {
			sample = c + r * 8;
			d3_LerpVec3(edges[0], edges[1], (float) c * 0.14285715f, (float*) (p + 0x90 + sample * 16));
			d3_NormalizeVector((float*) (p + 0x90 + sample * 16));
			(p + 0x30)[sample] = *(float*) (p + 0x94 + sample * 16) > *(float*) (p + 0x18) ? 1 : 0;
			(p + 0x60)[sample] = (unsigned char) (int) D3_MIN(
				255.0f,
				D3_MAX(0.0f, (*(float*) (p + 0x94 + sample * 16) - *(float*) (p + 0x1c)) * *(float*) (p + 0x20))
			);
		}
	}

	count = 0;
	(*(void(__stdcall**)(void*, unsigned int, unsigned int, void**, unsigned int))(**(char***) (p + 4) + 0x2c))(
		*(void**) (p + 4),
		0,
		0x1a4,
		&locked,
		0x2000
	);

	for (r = 0; r < 5; r++) {
		for (c = 0; c < 7; c++) {
			sample = r * 8 + c;
			if (p[sample + 0x30] != 0 && p[sample + 0x31] != 0 && p[sample + 0x38] != 0 && p[sample + 0x39] != 0 &&
				(p[sample + 0x60] > 0 || p[sample + 0x61] > 0 || p[sample + 0x68] > 0 || p[sample + 0x39] > 0)) {
				((short*) locked)[count++] = (short) (r * 8 + c);
				((short*) locked)[count++] = (short) (r * 8 + c + 1);
				((short*) locked)[count++] = (short) (r * 8 + c + 8);
				((short*) locked)[count++] = (short) (r * 8 + c + 1);
				((short*) locked)[count++] = (short) (r * 8 + c + 9);
				((short*) locked)[count++] = (short) (r * 8 + c + 8);
			}
		}
	}

	(*(void(__stdcall**)(void*))(**(char***) (p + 4) + 0x30))(*(void**) (p + 4));
	*(int*) (p + 0x10) = count;
}
#endif
