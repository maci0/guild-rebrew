#if defined(REBREW_GOLD)
#include <math.h>

void __cdecl d3_LerpVec3(float*, float*, float, float*);
float __cdecl d3_SignedPlanarAngle(float*, float*);
void __cdecl d3_NormalizeVector(float*);
void __cdecl d3_TransposeMatrix4x4(float*, float*);

/* ADDRESS: GOLD 0x0045d020 */
void __cdecl d3_RebuildSkyDomeMesh(int self)
{
	unsigned char* p;
	float* src;
	float m[16];
	float v[4];
	float dr[4];
	float cr[4];
	float br[4];
	float ar[4];
	float o1[4];
	float o2[4];
	float u;
	float* vp;
	short* ind;
	int r, c, count;
	unsigned char* cell;
	unsigned char* rowCell;
	float* c990;
	float* c980;
	float* c970;
	float* c960;
	float* axis;

	p = (unsigned char*) self;
	if (p == 0) {
		return;
	}
	src = (float*) (*(char**) 0xfc2dec + 0x18c);
	axis = (float*) 0x5ebb74;
	v[0] = axis[0] * src[0] + axis[1] * src[4] + axis[2] * src[8];
	v[1] = axis[0] * src[1] + axis[1] * src[5] + axis[2] * src[9];
	v[2] = axis[0] * src[2] + axis[1] * src[6] + axis[2] * src[10];
	*(float*) (p + 0xab0) = (float) fmod(d3_SignedPlanarAngle(axis, v), 6.2831854820251465);
	*(unsigned int*) (p + 0xaa8) = 0x30;
	d3_TransposeMatrix4x4(src, m);
	c990 = (float*) 0xfc2990;
	c980 = (float*) 0xfc2980;
	c970 = (float*) 0xfc2970;
	c960 = (float*) 0xfc2960;
	dr[0] = c990[0] * m[0] + c990[1] * m[4] + c990[2] * m[8];
	dr[1] = c990[0] * m[1] + c990[1] * m[5] + c990[2] * m[9];
	dr[2] = c990[0] * m[2] + c990[1] * m[6] + c990[2] * m[10];
	cr[0] = c980[0] * m[0] + c980[1] * m[4] + c980[2] * m[8];
	cr[1] = c980[0] * m[1] + c980[1] * m[5] + c980[2] * m[9];
	cr[2] = c980[0] * m[2] + c980[1] * m[6] + c980[2] * m[10];
	br[0] = c970[0] * m[0] + c970[1] * m[4] + c970[2] * m[8];
	br[1] = c970[0] * m[1] + c970[1] * m[5] + c970[2] * m[9];
	br[2] = c970[0] * m[2] + c970[1] * m[6] + c970[2] * m[10];
	ar[0] = c960[0] * m[0] + c960[1] * m[4] + c960[2] * m[8];
	ar[1] = c960[0] * m[1] + c960[1] * m[5] + c960[2] * m[9];
	ar[2] = c960[0] * m[2] + c960[1] * m[6] + c960[2] * m[10];
	vp = (float*) (p + 0x604);
	cell = p + 0x17;
	for (r = 0; r < 6; r++) {
		u = (float) r * 0.2f;
		d3_LerpVec3(dr, br, u, o1);
		d3_LerpVec3(cr, ar, u, o2);
		for (c = 0; c < 8; c++) {
			d3_LerpVec3(o1, o2, (float) c * 0.1428571492433548f, vp - 1);
			d3_NormalizeVector(vp - 1);
			cell[-1] = (unsigned char) (vp[0] > *(float*) (p + 0xab4));
			u = (vp[0] - *(float*) (p + 0xab8)) * *(float*) (p + 0xabc);
			if (u >= 0.0f && u > 255.0f) {
				u = 255.0f;
			} else if (u < 0.0f) {
				u = 0.0f;
			}
			cell[0] = (unsigned char) (int) u;
			vp += 4;
			cell += 0x20;
		}
	}
	rowCell = p + 0x36;
	count = 0;
	for (r = 0; r < 5; r++, rowCell += 0x100) {
		ind = (short*) (p + 0x900 + count * 2);
		cell = rowCell;
		for (c = 0; c < 7; c++, cell += 0x20) {
			if (cell[-0x20] && cell[0] && cell[0xe0] && cell[0x100] &&
				(cell[-0x1f] || cell[1] || cell[0xe1] || cell[0x101])) {
				ind[0] = (short) (c + r * 8);
				ind[1] = (short) (c + 1 + r * 8);
				ind[2] = (short) (c + 8 + r * 8);
				ind[3] = (short) (c + 1 + r * 8);
				ind[4] = (short) (c + 9 + r * 8);
				ind[5] = (short) (c + 8 + r * 8);
				count += 6;
				ind += 6;
			}
		}
	}
	*(int*) (p + 0xaac) = count;
}
#else
extern float d3_FrustumCornerRays[];
extern float g_10425b0[];
extern float g_10425c0[];
extern float g_10425d0[];
extern float g_6629d0;
extern const float d3_UnitAxisVectors[3];
#include <math.h>

extern char* d3_ActiveCamera;

void __cdecl d3_LerpVec3(float*, float*, float, float*);
float __cdecl d3_SignedPlanarAngle(float*, float*);
void __cdecl d3_NormalizeVector(float*);
float* __stdcall D3DXMatrixTranspose(float*, const float*);

/* Rebuild one 6x8 terrain patch: place every lattice vertex through the
 * camera basis, shade it into a byte, then lock the patch vertex buffer
 * and write two triangles for every visible cell. */
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x44e810: addresses read from its body (D18) */
#define ADDR_10425B8 0xfe78b8
#define ADDR_10425B4 0xfe78b4
#else
#define ADDR_10425B8 0x10425b8
#define ADDR_10425B4 0x10425b4
#endif
/* ADDRESS: GOLDTL 0x00459050 */
/* ADDRESS: GOLDDE 0x0044e810 */
void __cdecl d3_RebuildSkyDomeMesh(int self)
{
	unsigned char* p;
	float* src;
	float m[16];
	float v[4];
	float dr[4];
	float cr[4];
	float br[4];
	float ar[4];
	float o1[4];
	float o2[4];
	float u;
	float* vp;
	short* ind;
	void* locked;
	void* obj;
	void** vt;
	int r;
	int c;
	int i;
	int count;
	int idx;
	unsigned char* cell;

	p = (unsigned char*) self;
	if (p == 0) {
		return;
	}
	src = (float*) (d3_ActiveCamera + 0x18c);
	v[0] = d3_UnitAxisVectors[1] * src[4] + d3_UnitAxisVectors[2] * src[8] + d3_UnitAxisVectors[0] * src[0];
	v[1] = d3_UnitAxisVectors[1] * src[5] + d3_UnitAxisVectors[2] * src[9] + d3_UnitAxisVectors[0] * src[1];
	v[2] = d3_UnitAxisVectors[1] * src[6] + d3_UnitAxisVectors[2] * src[10] + d3_UnitAxisVectors[0] * src[2];
	*(float*) (p + 0x14) = (float) fmod(d3_SignedPlanarAngle((float*) d3_UnitAxisVectors, v), 6.2831854820251465);
	*(unsigned int*) (p + 0xc) = 0x30;
	src = (float*) (d3_ActiveCamera + 0x18c);
	D3DXMatrixTranspose(m, src);
	dr[0] = *(float*) 0x10425d4 * m[4] + *(float*) 0x10425d8 * m[8] + g_10425d0[0] * m[0];
	dr[1] = *(float*) 0x10425d4 * m[5] + *(float*) 0x10425d8 * m[9] + g_10425d0[0] * m[1];
	dr[2] = *(float*) 0x10425d4 * m[6] + *(float*) 0x10425d8 * m[10] + g_10425d0[0] * m[2];
	cr[0] = *(float*) 0x10425c4 * m[4] + *(float*) 0x10425c8 * m[8] + g_10425c0[0] * m[0];
	cr[1] = *(float*) 0x10425c4 * m[5] + *(float*) 0x10425c8 * m[9] + g_10425c0[0] * m[1];
	cr[2] = *(float*) 0x10425c4 * m[6] + *(float*) 0x10425c8 * m[10] + g_10425c0[0] * m[2];
	br[0] = *(float*) ADDR_10425B4 * m[4] + *(float*) ADDR_10425B8 * m[8] + g_10425b0[0] * m[0];
	br[1] = *(float*) ADDR_10425B4 * m[5] + *(float*) ADDR_10425B8 * m[9] + g_10425b0[0] * m[1];
	br[2] = *(float*) ADDR_10425B4 * m[6] + *(float*) ADDR_10425B8 * m[10] + g_10425b0[0] * m[2];
	ar[0] = d3_FrustumCornerRays[1] * m[4] + d3_FrustumCornerRays[2] * m[8] + d3_FrustumCornerRays[0] * m[0];
	ar[1] = d3_FrustumCornerRays[1] * m[5] + d3_FrustumCornerRays[2] * m[9] + d3_FrustumCornerRays[0] * m[1];
	ar[2] = d3_FrustumCornerRays[1] * m[6] + d3_FrustumCornerRays[2] * m[10] + d3_FrustumCornerRays[0] * m[2];
	vp = (float*) (p + 0x94);
	i = 0;
	for (r = 0; r < 6; r++) {
		u = (float) r * g_6629d0;
		d3_LerpVec3(dr, br, u, o1);
		d3_LerpVec3(cr, ar, u, o2);
		for (c = 0; c < 8; c++) {
			d3_LerpVec3(o1, o2, (float) c * 0.14285715f, vp - 1);
			d3_NormalizeVector(vp - 1);
			p[0x30 + i] = vp[0] > *(float*) (p + 0x18);
			u = (vp[0] - *(float*) (p + 0x1c)) * *(float*) (p + 0x20);
			if (!(0.0f > u) && 255.0f < u) {
				u = 255.0f;
			} else if (0.0f > u) {
				u = 0.0f;
			}
			p[0x60 + i] = (unsigned char) u;
			i++;
			vp = (float*) ((char*) vp + 16);
		}
	}
	count = 0;
	obj = *(void**) (p + 4);
	vt = *(void***) obj;
	((void (__stdcall*) (void*, unsigned int, unsigned int, void**, unsigned int)) vt[11])(obj, 0, 0x1a4, &locked, 0x2000);
	ind = (short*) locked;
	for (r = 0; r < 5; r++) {
		cell = p + 0x60 + r * 8;
		for (c = 0; c < 7; c++, cell++) {
			idx = c + r * 8;
			if (*(unsigned char*) (p + 0x30 + idx) && *(unsigned char*) (p + 0x31 + idx) && *(unsigned char*) (p + 0x38 + idx) && *(unsigned char*) (p + 0x39 + idx)) {
				if (cell[0] > 0 || *(unsigned char*) (p + 0x61 + idx) > 0 || *(unsigned char*) (p + 0x68 + idx) > 0 || *(unsigned char*) (p + 0x39 + idx) > 0) {
					ind[count] = (short) idx;
					count++;
					ind[count] = (short) (idx + 1);
					count++;
					ind[count] = (short) (idx + 8);
					count++;
					ind[count] = (short) (idx + 1);
					count++;
					ind[count] = (short) (idx + 9);
					count++;
					ind[count] = (short) (idx + 8);
					count++;
				}
			}
		}
	}
	obj = *(void**) (p + 4);
	vt = *(void***) obj;
	((void (__stdcall*) (void*)) vt[12])(obj);
	*(int*) (p + 0x10) = count;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Generated by the text lead pass. */
#pragma data_seg(".text")
#endif

