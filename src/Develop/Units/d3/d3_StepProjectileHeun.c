#include "Develop/Units/d3/d3_projectile_entry.h"
extern float d3_ProjectileTimeScale;
extern float flt_inv_148;
extern float flt_9_81;
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern volatile int gm_GameTicks;
#endif
extern int tp_ch_PathGrid;

char d3sm_3D2SuperMap(int, float*, int*, int*, float*);
int d3_TraceTerrainSegment(int, float*, float*, int, int, int*, int*);

/* Projectile integration step. Native facts (all from disassembly):
 * obj is stack arg1; stack arg2 is never read (positions are the
 * obj+0x30/0x34/0x38 float triple via edi, not the second parameter).
 * Constants: g_6660f0=0.006756757, g_6660e8=9.81, g_6ad620=1.5,
 * 1.2 at 0x6660f8, 0.5 at 0x6628cc, 39.37008 at 0x6660e0.
 * Sign idiom (fcomp vs 0.0): (v>0 ? 1.0 : -1.0).
 * States: obj+0x5c 1 flying, 2 impact, 3 expired.
 */
/* ADDRESS: GOLDTL 0x005e9da0 */
/* ADDRESS: GOLD 0x005dcb20 */
/* ADDRESS: GOLDDE 0x005ca8c0 */
int d3_StepProjectileHeun(D3_PROJECTILE_ENTRY* obj)
{
	extern float flt_1_0;
	extern float flt_neg_1_0;
	extern float flt_1_2;
	extern float flt_0_5;
	extern float flt_inches_per_meter;
	float step;
	float inv;
	float f[3];
	float q[3];
	float m[3];
	float r[3];
	float t[3];
	float pf[3];
	float v[3];
	float inc[3];
	float tmp[3];
	float nv[2];
	float h;
	float s;
	int remain;
	int n;
	int ox;
	int oy;
	int nx;
	int ny;
	int map;

	map = tp_ch_PathGrid;
	step = flt_9_81 * flt_inv_148;
	inv = flt_inv_148 / obj->f_54;
	if (obj->f_5c != 1) {
		return 0;
	}
	remain = gm_GameTicks - obj->f_60;
	if (d3sm_3D2SuperMap(map, (float*) (((char*) obj) + 0x30), &ox, &oy, &h) == 0) {
		obj->f_5c = 3;
		obj->f_58.s32 = 0;
		return 0;
	}
	s = obj->f_40 > 0.0f ? flt_1_0 : flt_neg_1_0;
	f[0] = obj->f_50 * obj->f_40 * obj->f_40;
	f[0] = f[0] * s;
	f[0] = f[0] * d3_ProjectileTimeScale;
	f[0] = f[0] * flt_1_2;
	f[0] = f[0] * flt_0_5;
	s = obj->f_44 > 0.0f ? flt_1_0 : flt_neg_1_0;
	f[1] = s * obj->f_50;
	f[1] = f[1] * d3_ProjectileTimeScale;
	f[1] = f[1] * flt_1_2;
	f[1] = f[1] * obj->f_44;
	f[1] = f[1] * obj->f_44;
	f[1] = f[1] * flt_0_5;
	s = obj->f_48 > 0.0f ? flt_1_0 : flt_neg_1_0;
	f[2] = obj->f_50 * obj->f_48 * obj->f_48;
	f[2] = f[2] * s;
	f[2] = f[2] * d3_ProjectileTimeScale;
	f[2] = f[2] * flt_1_2;
	f[2] = f[2] * flt_0_5;
	n = 0;
	while (n < remain) {
		v[0] = obj->f_10;
		v[1] = obj->f_14;
		v[2] = obj->f_18;
		s = v[0] > 0.0f ? flt_1_0 : flt_neg_1_0;
		q[0] = s * obj->f_50;
		q[0] = q[0] * d3_ProjectileTimeScale;
		q[0] = q[0] * flt_1_2;
		q[0] = q[0] * v[0];
		q[0] = q[0] * v[0];
		q[0] = q[0] * flt_0_5;
		s = v[1] > 0.0f ? flt_1_0 : flt_neg_1_0;
		q[1] = s * obj->f_50;
		q[1] = q[1] * d3_ProjectileTimeScale;
		q[1] = q[1] * flt_1_2;
		q[1] = q[1] * v[1];
		q[1] = q[1] * v[1];
		q[1] = q[1] * flt_0_5;
		s = v[2] > 0.0f ? flt_1_0 : flt_neg_1_0;
		q[2] = s * obj->f_50;
		q[2] = q[2] * d3_ProjectileTimeScale;
		q[2] = q[2] * flt_1_2;
		q[2] = q[2] * v[2];
		q[2] = q[2] * v[2];
		q[2] = q[2] * flt_0_5;
		m[0] = q[0] + f[0];
		m[1] = q[1] + f[1];
		m[2] = q[2] + f[2];
		m[0] = m[0] * inv;
		m[1] = m[1] * inv;
		m[2] = m[2] * inv;
		m[1] = m[1] - step;
		v[0] += m[0];
		v[1] += m[1];
		v[2] += m[2];
		s = v[0] > 0.0f ? flt_1_0 : flt_neg_1_0;
		r[0] = s * obj->f_50;
		r[0] = r[0] * d3_ProjectileTimeScale;
		r[0] = r[0] * flt_1_2;
		r[0] = r[0] * v[0];
		r[0] = r[0] * v[0];
		r[0] = r[0] * flt_0_5;
		s = v[1] > 0.0f ? flt_1_0 : flt_neg_1_0;
		r[1] = s * obj->f_50;
		r[1] = r[1] * d3_ProjectileTimeScale;
		r[1] = r[1] * flt_1_2;
		r[1] = r[1] * v[1];
		r[1] = r[1] * v[1];
		r[1] = r[1] * flt_0_5;
		s = v[2] > 0.0f ? flt_1_0 : flt_neg_1_0;
		r[2] = s * obj->f_50;
		r[2] = r[2] * d3_ProjectileTimeScale;
		r[2] = r[2] * flt_1_2;
		r[2] = r[2] * v[2];
		r[2] = r[2] * v[2];
		r[2] = r[2] * flt_0_5;
		pf[0] = obj->f_30;
		pf[1] = obj->f_34;
		pf[2] = obj->f_38;
		obj->f_60 = obj->f_60 + 1;
		obj->f_64.s32 = obj->f_64.s32 + 1;
		t[0] = r[0] + f[0];
		t[1] = r[1] + f[1];
		t[2] = r[2] + f[2];
		t[0] = t[0] * inv;
		t[1] = t[1] * inv;
		t[2] = t[2] * inv;
		t[1] = t[1] - step;
		tmp[0] = t[0] + m[0];
		tmp[1] = t[1] + m[1];
		tmp[2] = t[2] + m[2];
		t[0] = tmp[0] * flt_0_5;
		t[1] = tmp[1] * flt_0_5;
		t[2] = tmp[2] * flt_0_5;
		obj->f_10 = t[0] + obj->f_10;
		nv[0] = obj->f_14 = t[1] + obj->f_14;
		nv[1] = obj->f_18 = t[2] + obj->f_18;
		inc[0] = (obj->f_10 * flt_inches_per_meter) * flt_inv_148;
		inc[1] = (nv[0] * flt_inches_per_meter) * flt_inv_148;
		inc[2] = (nv[1] * flt_inches_per_meter) * flt_inv_148;
		pf[0] += inc[0];
		pf[1] += inc[1];
		pf[2] += inc[2];
		if (d3_TraceTerrainSegment(map, (float*) (((char*) obj) + 0x30), pf, ox, oy, &nx, &ny) != 0 &&
			obj->f_64.u32 > 0x32) {
			obj->f_30 = pf[0];
			obj->f_5c = 2;
			obj->f_34 = pf[1];
			obj->f_38 = pf[2];
			obj->f_58.f32 =
				(obj->f_10 * obj->f_10 + obj->f_14 * obj->f_14 + obj->f_18 * obj->f_18) * obj->f_54 * flt_0_5;
			return 0;
		}
		obj->f_30 = pf[0];
		obj->f_34 = pf[1];
		obj->f_38 = pf[2];
		ox = nx;
		oy = ny;
		n++;
	}
	return 1;
}
