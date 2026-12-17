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
/* ADDRESS: GOLDDETL 0x005ca8c0 */
int d3_StepProjectileHeun(D3_PROJECTILE_ENTRY* obj)
{
	float inv;
	float step;
	float f[3];
	float q[3];
	float m[3];
	float r[3];
	float t[3];
	float pf[3];
	float v[3];
	float a[3];
	float d[3];
	float h;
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
	f[0] = (obj->f_50 * obj->f_40 * obj->f_40) * (obj->f_40 > 0.0f ? 1.0f : -1.0f) * d3_ProjectileTimeScale * 1.2f;
	f[0] *= 0.5f;
	f[1] =
		((obj->f_44 > 0.0f ? 1.0f : -1.0f) * obj->f_50 * d3_ProjectileTimeScale * 1.2f) * obj->f_44 * obj->f_44 * 0.5f;
	f[2] = (obj->f_50 * obj->f_48 * obj->f_48) * (obj->f_48 > 0.0f ? 1.0f : -1.0f) * d3_ProjectileTimeScale * 1.2f;
	f[2] *= 0.5f;
	n = 0;
	if (remain <= 0) {
		return 1;
	}
	do {
		v[0] = obj->velocityX;
		v[1] = obj->velocityY;
		v[2] = obj->velocityZ;
		q[0] = ((v[0] > 0.0f ? 1.0f : -1.0f) * obj->f_50 * d3_ProjectileTimeScale * 1.2f) * v[0] * v[0] * 0.5f;
		q[1] = ((v[1] > 0.0f ? 1.0f : -1.0f) * obj->f_50 * d3_ProjectileTimeScale * 1.2f) * v[1] * v[1] * 0.5f;
		q[2] = ((v[2] > 0.0f ? 1.0f : -1.0f) * obj->f_50 * d3_ProjectileTimeScale * 1.2f) * v[2] * v[2] * 0.5f;
		m[0] = q[0] + f[0];
		m[1] = q[1] + f[1];
		m[2] = q[2] + f[2];
		m[0] *= inv;
		m[1] *= inv;
		m[2] *= inv;
		m[1] -= step;
		v[0] += m[0];
		v[1] += m[1];
		v[2] += m[2];
		r[0] = ((v[0] > 0.0f ? 1.0f : -1.0f) * obj->f_50 * d3_ProjectileTimeScale * 1.2f) * v[0] * v[0] * 0.5f;
		r[1] = ((v[1] > 0.0f ? 1.0f : -1.0f) * obj->f_50 * d3_ProjectileTimeScale * 1.2f) * v[1] * v[1] * 0.5f;
		r[2] = ((v[2] > 0.0f ? 1.0f : -1.0f) * obj->f_50 * d3_ProjectileTimeScale * 1.2f) * v[2] * v[2] * 0.5f;
		pf[0] = obj->positionX;
		pf[1] = obj->positionY;
		pf[2] = obj->positionZ;
		obj->f_60 = obj->f_60 + 1;
		obj->f_64.s32 = obj->f_64.s32 + 1;
		t[0] = r[0] + f[0];
		t[1] = r[1] + f[1];
		t[2] = r[2] + f[2];
		t[0] *= inv;
		t[1] *= inv;
		t[2] *= inv;
		t[1] -= step;
		a[2] = t[2] + m[2];
		a[0] = t[0] + m[0];
		a[0] *= 0.5f;
		a[1] = t[1] + m[1];
		a[1] *= 0.5f;
		a[2] *= 0.5f;
		obj->velocityX = a[0] + obj->velocityX;
		d[0] = obj->velocityX;
		obj->velocityY = a[1] + obj->velocityY;
		d[1] = obj->velocityY;
		obj->velocityZ = a[2] + obj->velocityZ;
		d[2] = obj->velocityZ;
		pf[0] += (d[0] * 39.37008f) * flt_inv_148;
		pf[1] += (d[1] * 39.37008f) * flt_inv_148;
		pf[2] += (d[2] * 39.37008f) * flt_inv_148;
		if (d3_TraceTerrainSegment(map, (float*) (((char*) obj) + 0x30), pf, ox, oy, &nx, &ny) == 0 ||
			obj->f_64.u32 <= 0x32) {
			obj->positionX = pf[0];
			obj->positionY = pf[1];
			obj->positionZ = pf[2];
			ox = nx;
			oy = ny;
			n++;
		}
		else {
			obj->positionX = pf[0];
			obj->f_5c = 2;
			obj->positionY = pf[1];
			obj->positionZ = pf[2];
			obj->f_58.f32 =
				(obj->velocityZ * obj->velocityZ + obj->velocityY * obj->velocityY + obj->velocityX * obj->velocityX) *
				obj->f_54 * 0.5f;
			return 0;
		}
	} while (n < remain);
	return 1;
}
