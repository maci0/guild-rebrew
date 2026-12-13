#include <math.h>

#include "Develop/Units/d3/d3_floor_cell.h"
typedef struct IDev IDev;
/* SIZE 0x158 */
typedef struct IDevVtbl {
	void* s0[11];
	long (__stdcall* Lock)(IDev*, int, int, void**, int);
	long (__stdcall* Unlock)(IDev*);
	void* s1[37];
	long (__stdcall* f_c8)(IDev*, int, int);
	void* s2[10];
	long (__stdcall* f_f4)(IDev*, int, int);
	void* s3[9];
	long (__stdcall* f_11c)(IDev*, int, int, int, int, int);
	void* s4[4];
	long (__stdcall* f_130)(IDev*, int);
	void* s5[6];
	long (__stdcall* f_14c)(IDev*, int, void*, int);
	void* s6[1];
	long (__stdcall* f_154)(IDev*, void*, int);
} IDevVtbl;

struct IDev {
	IDevVtbl* v;
};

void d3_NormalizeVector(float* v);
void d3_SetRenderMaterialState(int, int, int, int, int);

extern float d3_FloorCellAxisZ[3];
extern float flt_255_0;
extern float d3_UnitAxisVectors[3];
extern float d3_SceneAmbientColor[3];
extern float d3_SceneAmbientColorG;
extern float d3_SceneAmbientColorB;
extern void* d3_Direct3DDevice8;
extern float d3_SceneLightingVec[3];
extern int d3_FrameVertexCount;
extern int d3_RenderedFaceCount;
extern int d3_FrameFaceCount;
extern int d3_RenderedVertexCount;
#define ADDR_1042160 ((int) d3_FloorCellAxisZ)
#define ADDR_1042164 ((int) &d3_FloorCellAxisZ[1])
#define ADDR_1042168 ((int) &d3_FloorCellAxisZ[2])
#define ADDR_6628A4 ((int) &flt_255_0)
#define ADDR_662D40 ((int) d3_UnitAxisVectors)
#define ADDR_662D44 ((int) &d3_UnitAxisVectors[1])
#define ADDR_662D48 ((int) &d3_UnitAxisVectors[2])
#define ADDR_67BBDC ((int) d3_SceneAmbientColor)
#define ADDR_67BBE0 ((int) &d3_SceneAmbientColorG)
#define ADDR_67BBE4 ((int) &d3_SceneAmbientColorB)
#define ADDR_6B5DE0 ((int) &d3_Direct3DDevice8)
#define ADDR_6B86C4 ((int) d3_SceneLightingVec)
#define ADDR_6B86C8 ((int) &d3_SceneLightingVec[1])
#define ADDR_6B86CC ((int) &d3_SceneLightingVec[2])
#define ADDR_1042A04 ((int) &d3_FrameVertexCount)
#define ADDR_1042A08 ((int) &d3_RenderedFaceCount)
#define ADDR_10432A8 ((int) &d3_FrameFaceCount)
#define ADDR_1052BAC ((int) &d3_RenderedVertexCount)
/* ADDRESS: GOLDTL 0x00440870 */
/* ADDRESS: GOLDDE 0x00439230 */
void d3_RenderFloorCellWater(char* o, D3_FLOOR_CELL* c)
{
	char* m;
	char* map;
	char* bmp;
	char* r;
	char* ent;
	char* obj;
	int* t;
	int* e;
	int i;
	int j;
	int a;
	int row;
	int rowbase;
	int stride;
	int mask;
	int bd;
	int idx;
	unsigned char sb;
	unsigned int c0;
	unsigned int c1;
	unsigned int c2;
	unsigned int col;
	float fa;
	float fb;
	float px;
	float py;
	float pz;
	float h2;
	float hh;
	float f;
	float v[3];
	float d;

	m = o;
	if (m == 0 || c == 0 || c->f_1ee == 0 || c->f_1bc == 0
	    || c->f_1a0 == 0 || c->f_1a4 == 0) {
		return;
	}
	v[0] = *(float*) ADDR_1042160;
	v[1] = *(float*) ADDR_1042164;
	v[2] = *(float*) ADDR_1042168;
	d3_NormalizeVector(v);
	d = 0.5f
	    - (float) fabs(*(float*) ADDR_662D48 * v[2] + *(float*) ADDR_662D44 * v[1] + *(float*) ADDR_662D40 * v[0]);
	bmp = *(char**) (m + 0x18);
	mask = *(int*) (m + 0xc);
	stride = *(int*) m;
	((IDev*) c->f_1a4)->v->Lock(c->f_1a4, 0, 0, (void**) &o, 0x2000);
	map = c->f_1b8;
	t = (int*) (map + 0xc);
	e = (int*) (map + 4);
	if (*e >= 0) {
		do {
			a = t[-2];
			row = *((unsigned char*) t + 4);
			rowbase = (a & mask) * stride;
			fa = a;
			fb = t[-1];
			px = fa * *(float*) (m + 0x70) + fb * *(float*) (m + 0x60);
			py = fa * *(float*) (m + 0x74) + fb * *(float*) (m + 0x64);
			pz = fa * *(float*) (m + 0x78) + fb * *(float*) (m + 0x68);
			r = *(char**) (m + 0x7da0) + row * 0x158;
			bd = *((unsigned char*) r + 8);
			h2 = d * *(float*) (r + 0x14) + (float) bd;
			if ((*((unsigned char*) r + 0xa) & 1) != 0) {
				for (j = t[-1]; j <= *t; j++) {
					idx = (j & mask) + rowbase;
					hh = *((unsigned char*) bmp + idx);
					*(float*) o = px + *(float*) (r + 0x38 + ((j & 3) + (a & 3) * 4) * 0x10);
					*(float*) (o + 4) = hh * *(float*) (m + 0x84) + *(float*) (r + 0x3c + ((j & 3) + (a & 3) * 4) * 0x10) + py;
					*(float*) (o + 8) = pz + *(float*) (r + 0x40 + ((j & 3) + (a & 3) * 4) * 0x10);
					f = h2 + *(float*) (r + 0x44 + ((j & 3) + (a & 3) * 4) * 0x10);
					if (0.0f <= f && f > *(float*) ADDR_6628A4) {
						f = *(float*) ADDR_6628A4;
					} else if (0.0f > f) {
						f = 0.0f;
					}
					col = (int) f;
					*(unsigned int*) (o + 0xc) = ((col | 0xffffff00) << 8 | (col & 0xff)) << 8 | (col & 0xff);
					*(float*) (o + 0x10) = (float) j + *(float*) (r + 0x148);
					*(float*) (o + 0x14) = (float) a + *(float*) (r + 0x14c);
					px = px + *(float*) (m + 0x60);
					o += 0x18;
				}
			} else {
				for (j = t[-1]; j <= *t; j++) {
					idx = (j & mask) + rowbase;
					hh = *((unsigned char*) bmp + idx);
					*(float*) o = px + *(float*) (r + 0x38 + ((j & 3) + (a & 3) * 4) * 0x10);
					*(float*) (o + 4) = hh * *(float*) (m + 0x84) + *(float*) (r + 0x3c + ((j & 3) + (a & 3) * 4) * 0x10) + py;
					*(float*) (o + 8) = pz + *(float*) (r + 0x40 + ((j & 3) + (a & 3) * 4) * 0x10);
					f = h2 + *(float*) (r + 0x44 + ((j & 3) + (a & 3) * 4) * 0x10);
					if (0.0f <= f && f > *(float*) ADDR_6628A4) {
						f = *(float*) ADDR_6628A4;
					} else if (0.0f > f) {
						f = 0.0f;
					}
					col = (int) f;
					sb = *((unsigned char*) *(char**) (m + 0x1c) + idx);
					f = (float) (sb & 0x7f) * 2.0f * *(float*) (m + 0x90) + *(float*) ADDR_67BBDC;
					if ((sb & 0x80) != 0) {
						f = f + *(float*) ADDR_6B86C4;
					}
					c0 = (int) f;
					if (c0 > 0xff) {
						c0 = 0xff;
					}
					f = (float) (sb & 0x7f) * 2.0f * *(float*) (m + 0x94) + *(float*) ADDR_67BBE0;
					if ((sb & 0x80) != 0) {
						f = f + *(float*) ADDR_6B86C8;
					}
					c1 = (int) f;
					if (c1 > 0xff) {
						c1 = 0xff;
					}
					f = (float) (sb & 0x7f) * 2.0f * *(float*) (m + 0x98) + *(float*) ADDR_67BBE4;
					if ((sb & 0x80) != 0) {
						f = f + *(float*) ADDR_6B86CC;
					}
					c2 = (int) f;
					if (c2 > 0xff) {
						c2 = 0xff;
					}
					*(unsigned int*) (o + 0xc) = ((col << 8 | (c0 & 0xff)) << 8 | (c1 & 0xff)) << 8 | (c2 & 0xff);
					*(float*) (o + 0x10) = (float) j + *(float*) (r + 0x148);
					*(float*) (o + 0x14) = (float) *e + *(float*) (r + 0x14c);
					px = px + *(float*) (m + 0x60);
					o += 0x18;
				}
			}
			t += 5;
			e = t - 2;
			if (*e < 0) {
				break;
			}
		} while (1);
	}
	((IDev*) c->f_1a4)->v->Unlock(c->f_1a4);
	*(int*) ADDR_10432A8 = *(int*) ADDR_10432A8 + c->f_1b0;
	*(int*) ADDR_1042A08 = *(int*) ADDR_1042A08 + c->f_1b0;
	*(int*) ADDR_1042A04 = *(int*) ADDR_1042A04 + c->f_1ac;
	*(int*) ADDR_1052BAC = *(int*) ADDR_1052BAC + c->f_1ac;
	((IDev*) *(void**) ADDR_6B5DE0)->v->f_130(*(void**) ADDR_6B5DE0, 0x142);
	((IDev*) *(void**) ADDR_6B5DE0)->v->f_14c(*(void**) ADDR_6B5DE0, 0, c->f_1a4, 0x18);
	((IDev*) *(void**) ADDR_6B5DE0)->v->f_154(*(void**) ADDR_6B5DE0, c->f_1a0, 0);
	for (i = 0; i < c->f_1a8; i++) {
		ent = *(char**) (c->f_1b4 + i * 0x14 + 0x10);
		obj = *(char**) (ent + 4);
		d3_SetRenderMaterialState(*((unsigned char*) ent + 8), *((unsigned char*) ent + 0xa) & 1, 0,
		             (*((unsigned char*) ent + 0xa) >> 1) & 1, 0);
		((IDev*) *(void**) ADDR_6B5DE0)->v->f_c8(*(void**) ADDR_6B5DE0, 0x2f, 0);
		((IDev*) *(void**) ADDR_6B5DE0)->v->f_f4(*(void**) ADDR_6B5DE0, 0, *(int*) (obj + 0x50));
		((IDev*) *(void**) ADDR_6B5DE0)->v->f_11c(
		    *(void**) ADDR_6B5DE0, 4, *(int*) (c->f_1b4 + i * 0x14),
		    *(int*) (c->f_1b4 + i * 0x14 + 4), *(int*) (c->f_1b4 + i * 0x14 + 8),
		    *(int*) (c->f_1b4 + i * 0x14 + 0xc));
	}
}
