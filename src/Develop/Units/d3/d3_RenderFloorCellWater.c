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

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x439230: addresses read from its body (D18) */
#define ADDR_1042160 0xfe7470
#define ADDR_6B86C8 0x6619e8
#define ADDR_67BBE4 0x62649c
#else
#define ADDR_1042160 0x1042160
#define ADDR_6B86C8 0x6b86c8
#define ADDR_67BBE4 0x67bbe4
#endif
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x439230: paired native operands (D18) */
#define ADDR_6628A4 0x6157c4
#define ADDR_662D40 0x615c40
#define ADDR_662D44 0x615c44
#define ADDR_662D48 0x615c48
#define ADDR_67BBDC 0x626494
#define ADDR_67BBE0 0x626498
#define ADDR_6B5DE0 0x65f100
#define ADDR_6B86C4 0x6619e4
#define ADDR_6B86CC 0x6619ec
#define ADDR_1042164 0xfe7474
#define ADDR_1042168 0xfe7478
#define ADDR_1042A04 0xfe7904
#define ADDR_1042A08 0xfe7908
#define ADDR_10432A8 0xfe81a8
#define ADDR_1052BAC 0xff7aac
#else
#define ADDR_6628A4 0x6628a4
#define ADDR_662D40 0x662d40
#define ADDR_662D44 0x662d44
#define ADDR_662D48 0x662d48
#define ADDR_67BBDC 0x67bbdc
#define ADDR_67BBE0 0x67bbe0
#define ADDR_6B5DE0 0x6b5de0
#define ADDR_6B86C4 0x6b86c4
#define ADDR_6B86CC 0x6b86cc
#define ADDR_1042164 0x1042164
#define ADDR_1042168 0x1042168
#define ADDR_1042A04 0x1042a04
#define ADDR_1042A08 0x1042a08
#define ADDR_10432A8 0x10432a8
#define ADDR_1052BAC 0x1052bac
#endif
/* ADDRESS: GOLDTL 0x00440870 */
/* ADDRESS: GOLDDE 0x00439230 */
void d3_RenderFloorCellWater(char* o, D3_FLOOR_CELL* c)
{
	char* m;
	char* map;
	char* volatile bmp;
	char* r;
	char* ent;
	char* obj;
	int* t;
	int* e;
	int i;
	int j;
	int a;
	int row;
	volatile int rowbase;
	volatile int stride;
	volatile int mask;
	int bd;
	int idx;
	unsigned char sb;
	volatile unsigned int c0;
	volatile unsigned int c1;
	volatile unsigned int c2;
	unsigned int col;
	float fa;
	volatile float fb;
	volatile unsigned int* p;
	int hh;
	float px;
	float py;
	float pz;
	float h2;
	float f;
	float v[3];
	float d;
	int* q;

	m = o;
	if (m == 0 || c == 0 || c->f_1ee == 0 || c->f_1bc == 0 || c->f_1a0 == 0 || c->f_1a4 == 0) {
		return;
	}
	v[0] = *(float*) ADDR_1042160;
	v[1] = *(float*) ADDR_1042164;
	v[2] = *(float*) ADDR_1042168;
	d3_NormalizeVector(v);
	d = 0.5f - (float) fabs(*(float*) ADDR_662D48 * v[2] + *(float*) ADDR_662D44 * v[1] + *(float*) ADDR_662D40 * v[0]);
	mask = *(int*) (m + 0xc);
	bmp = *(char**) (m + 0x18);
	stride = *(int*) m;
	((IDev*) c->f_1a4)->v->Lock(c->f_1a4, 0, 0, (void**) &o, 0x2000);
	map = c->f_1b8;
	e = (int*) (map + 4);
	t = e + 2;
	if (*e >= 0) {
		do {
			a = *e;
			j = e[1];
			fa = (float) a;
			fb = (float) j;
			row = *((unsigned char*) t + 4);
			rowbase = (a & mask) * stride;
			px = fa * *(float*) (m + 0x70);
			py = fa * *(float*) (m + 0x74);
			pz = fa * *(float*) (m + 0x78);
			px = px + fb * *(float*) (m + 0x60);
			py = py + fb * *(float*) (m + 0x64);
			pz = pz + fb * *(float*) (m + 0x68);
			r = *(char**) (m + 0x7da0) + row * 0x158;
			bd = *((unsigned char*) r + 8);
			h2 = d * *(float*) (r + 0x14) + (float) bd;
			row = a & 3;
			if ((*((unsigned char*) r + 0xa) & 1) != 0) {
				if (j <= *t) {
					do {
						idx = (j & mask) + rowbase;
						hh = *((unsigned char*) bmp + idx);
						*(float*) o = px + *(float*) (r + 0x38 + ((j & 3) + row * 4) * 0x10);
						*(float*) (o + 4) =
							(float) hh * *(float*) (m + 0x84) + *(float*) (r + 0x3c + ((j & 3) + row * 4) * 0x10) + py;
						*(float*) (o + 8) = pz + *(float*) (r + 0x40 + ((j & 3) + row * 4) * 0x10);
						f = h2 + *(float*) (r + 0x44 + ((j & 3) + row * 4) * 0x10);
						col = (int) (f < 0.0f ? 0.0f : f > *(float*) ADDR_6628A4 ? *(float*) ADDR_6628A4 : f);
						*(unsigned int*) (o + 0xc) = ((col | 0xffffff00) << 8 | (col & 0xff)) << 8 | (col & 0xff);
						*(float*) (o + 0x10) = (float) j + *(float*) (r + 0x148);
						*(float*) (o + 0x14) = (float) t[-2] + *(float*) (r + 0x14c);
						px = px + *(float*) (m + 0x60);
						o += 0x18;
					} while (++j <= *t);
				}
			}
			else {
				for (i = j; i <= *t; i++) {
					idx = (i & mask) + rowbase;
					hh = *((unsigned char*) bmp + idx);
					*(float*) o = px + *(float*) (r + 0x38 + ((i & 3) + row * 4) * 0x10);
					*(float*) (o + 4) =
						(float) hh * *(float*) (m + 0x84) + *(float*) (r + 0x3c + ((i & 3) + row * 4) * 0x10) + py;
					*(float*) (o + 8) = pz + *(float*) (r + 0x40 + ((i & 3) + row * 4) * 0x10);
					f = h2 + *(float*) (r + 0x44 + ((i & 3) + row * 4) * 0x10);
					col = (int) (f < 0.0f ? 0.0f : f > *(float*) ADDR_6628A4 ? *(float*) ADDR_6628A4 : f);
					sb = *((unsigned char*) *(char**) (m + 0x1c) + idx);
					fa = (float) (sb & 0x7f) * 2.0f;
					if ((sb & 0x80) != 0) {
						fb = fa * *(float*) (m + 0x90) + *(float*) ADDR_67BBDC + *(float*) ADDR_6B86C4;
						p = &c0;
						*p = fb;
						if (*p > 0xff) {
							*p = 0xff;
						}
						fb = fa * *(float*) (m + 0x94) + *(float*) ADDR_67BBE0 + *(float*) ADDR_6B86C8;
						p = &c1;
						*p = fb;
						if (*p > 0xff) {
							*p = 0xff;
						}
						fb = fa * *(float*) (m + 0x98) + *(float*) ADDR_67BBE4 + *(float*) ADDR_6B86CC;
						p = &c2;
						*p = fb;
						if (*p > 0xff) {
							*p = 0xff;
						}
					}
					else {
						fb = fa * *(float*) (m + 0x90) + *(float*) ADDR_67BBDC;
						p = &c0;
						*p = fb;
						if (*p > 0xff) {
							*p = 0xff;
						}
						fb = fa * *(float*) (m + 0x94) + *(float*) ADDR_67BBE0;
						p = &c1;
						*p = fb;
						if (*p > 0xff) {
							*p = 0xff;
						}
						fb = fa * *(float*) (m + 0x98) + *(float*) ADDR_67BBE4;
						p = &c2;
						*p = fb;
						if (*p > 0xff) {
							*p = 0xff;
						}
					}
					*(unsigned int*) (o + 0xc) = ((col << 8 | (c0 & 0xff)) << 8 | (c1 & 0xff)) << 8 | (c2 & 0xff);
					*(float*) (o + 0x10) = (float) i + *(float*) (r + 0x148);
					*(float*) (o + 0x14) = (float) *e + *(float*) (r + 0x14c);
					px = px + *(float*) (m + 0x60);
					o += 0x18;
				}
			}
			t += 5;
			e = t - 2;
		} while (*e >= 0);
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
		d3_SetRenderMaterialState(
			*((unsigned char*) ent + 8),
			*((unsigned char*) ent + 0xa) & 1,
			0,
			(*((unsigned char*) ent + 0xa) >> 1) & 1,
			0
		);
		((IDev*) *(void**) ADDR_6B5DE0)->v->f_c8(*(void**) ADDR_6B5DE0, 0x2f, 0);
		((IDev*) *(void**) ADDR_6B5DE0)->v->f_f4(*(void**) ADDR_6B5DE0, 0, *(int*) (obj + 0x50));
		q = (int*) (c->f_1b4 + i * 0x14);
		((IDev*) *(void**) ADDR_6B5DE0)->v->f_11c(*(void**) ADDR_6B5DE0, 4, q[0], q[1], q[2], q[3]);
	}
}
