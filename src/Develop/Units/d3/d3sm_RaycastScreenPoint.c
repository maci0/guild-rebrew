#include <math.h>

extern char* g_6b8014;
extern float g_1052bc0;
extern float g_10432a4;
extern float g_1052bc8;
extern float g_1042584;
extern double g_662e68;
extern float g_6628a8;

void __stdcall thunk_FUN_005ebbac(float* out, float* in);

typedef struct {
	float x;
	float y;
	float z;
	float w;
} d3sm_Vec4;
/* ADDRESS: GOLDTL 0x0045bad0 */
/* ADDRESS: GOLDDE 0x00450b90 */
char d3sm_RaycastScreenPoint(char* e, int gx, int gy, int* ox, int* oy)
{
	float m[16];
	d3sm_Vec4 p;
	d3sm_Vec4 o;
	d3sm_Vec4 uv;
	float t;
	int ix;
	int iz;
	int iw;
	int cell;

	if (e == 0) {
		return 0;
	}
	o.x = *(float*) (g_6b8014 + 0x4c) - *(float*) (e + 0);
	o.y = *(float*) (g_6b8014 + 0x50) - *(float*) (e + 4);
	o.z = *(float*) (g_6b8014 + 0x54) - *(float*) (e + 8);
	o.x = o.x / *(float*) (e + 0x10);
	o.y = o.y / *(float*) (e + 0x14);
	o.z = o.z / *(float*) (e + 0x18);
	uv.x = ((float) gx - g_1052bc0) / g_10432a4;
	uv.y = ((float) gy - g_1052bc8) / g_1042584;
	thunk_FUN_005ebbac(m, (float*) (g_6b8014 + 0x18c));
	p.x = m[4] * uv.y + m[0] * uv.x + m[8];
	p.y = m[5] * uv.y + m[1] * uv.x + m[9];
	p.z = m[6] * uv.y + m[2] * uv.x + m[10];
	p.x = p.x / *(float*) (e + 0x10);
	p.y = p.y / *(float*) (e + 0x14);
	p.z = p.z / *(float*) (e + 0x18);
	if (fabs(p.x) < g_662e68 && fabs(p.z) < g_662e68) {
		ix = (int) o.x;
		iz = (int) o.z;
		if (p.y > g_6628a8) {
			cell = *(unsigned char*) (*(int*) (e + 0x28) + *(int*) (e + 0x20) * iz + ix);
			if ((float) cell < o.y) {
				return 0;
			}
		}
		*ox = ix;
		*oy = iz;
		return 1;
	}
	t = 1.0f / (float) (fabs(p.x) > fabs(p.z) ? fabs(p.x) : fabs(p.z));
	p.x = p.x * t;
	p.y = p.y * t;
	p.z = p.z * t;
	if (!(o.x >= g_6628a8)) {
		return 0;
	}
	iw = *(int*) (e + 0x20);
	t = (float) iw;
	do {
		if (!(o.x < t)) {
			return 0;
		}
		if (!(o.z >= g_6628a8)) {
			return 0;
		}
		if (!(o.z < t)) {
			return 0;
		}
		iz = (int) o.z;
		cell = *(unsigned char*) (*(int*) (e + 0x28) + iw * iz + (int) o.x);
		if ((float) cell >= o.y) {
			*ox = (int) o.x;
			*oy = (int) o.z;
			return 1;
		}
		o.x = o.x + p.x;
		o.y = o.y + p.y;
		o.z = o.z + p.z;
	} while (o.x >= g_6628a8);
	return 0;
}
