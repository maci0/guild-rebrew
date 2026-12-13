#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_projectile_entry.h"
extern int tp_ch_PathGrid;
extern float flt_0_0;
extern float flt_9_81;
extern float flt_inv_74;
extern float flt_1_2;
extern float flt_inches_per_meter;
extern float d3_ProjectileTimeScale;
char d3sm_3D2SuperMap(int, float *, int *, int *, float *);
int d3_TraceTerrainSegment(int, float *, float *, int, int, int *, int *);

/* ADDRESS: GOLDTL 0x005e90e0 */
int d3_StepProjectilePhysics(D3_PROJECTILE_ENTRY* obj)
{
	float gravity, initial[4], next[4], disp[4], step[4], height, drag[6];
	float fx, fy, fz;
	float gx, gy, gz;
	int map, remain, n, x, y, nx, ny, hit;
	gravity = flt_9_81 * flt_inv_74;
	map = tp_ch_PathGrid;
	if (obj->f_5c != 1) {
		return 0;
	}
	remain = gm_GameTicks - obj->f_60;
	if (!d3sm_3D2SuperMap(map, (float*) (((char*) obj) + 0x30), &x, &y, &height)) {
		obj->f_5c = 3;
		obj->f_58.s32 = 0;
		return 0;
	}
	fx = (((((obj->f_40 > 0.0f) ? flt_1_0 : flt_neg_1_0) * (obj->f_50 * obj->f_40 * obj->f_40)) * d3_ProjectileTimeScale
		  ) *
		  flt_1_2) *
		 flt_0_5;
	fy = (((((obj->f_44 > 0.0f) ? flt_1_0 : flt_neg_1_0) * (obj->f_44 * obj->f_44 * obj->f_50)) * d3_ProjectileTimeScale
		  ) *
		  flt_1_2) *
		 flt_0_5;
	fz = (((((obj->f_48 > 0.0f) ? flt_1_0 : flt_neg_1_0) * (obj->f_50 * obj->f_48 * obj->f_48)) * d3_ProjectileTimeScale
		  ) *
		  flt_1_2) *
		 flt_0_5;
	n = 0;
	drag[0] = fx;
	drag[1] = fy;
	drag[2] = fz;
	initial[0] = ((flt_1_0 / obj->f_54) * drag[0]) * flt_inv_74;
	initial[1] = ((flt_1_0 / obj->f_54) * drag[1]) * flt_inv_74;
	initial[2] = ((flt_1_0 / obj->f_54) * drag[2]) * flt_inv_74;
	while (n < remain) {
		gx = (((((obj->f_10 > 0.0f) ? flt_1_0 : flt_neg_1_0) * (obj->f_10 * obj->f_10 * obj->f_50)) *
			   d3_ProjectileTimeScale) *
			  flt_1_2) *
			 flt_0_5;
		gy = (((((obj->f_14 > 0.0f) ? flt_1_0 : flt_neg_1_0) * (obj->f_50 * obj->f_14 * obj->f_14)) *
			   d3_ProjectileTimeScale) *
			  flt_1_2) *
			 flt_0_5;

		gz = (((((obj->f_18 > 0.0f) ? flt_1_0 : flt_neg_1_0) * (obj->f_50 * obj->f_18 * obj->f_18)) *
			   d3_ProjectileTimeScale) *
			  flt_1_2) *
			 flt_0_5;
		drag[3] = gx;
		drag[4] = gy;
		drag[5] = gz;
		step[0] = ((flt_1_0 / obj->f_54) * drag[3]) * flt_inv_74;
		step[1] = ((flt_1_0 / obj->f_54) * drag[4]) * flt_inv_74;
		step[2] = ((flt_1_0 / obj->f_54) * drag[5]) * flt_inv_74;
		next[0] = obj->f_30;
		next[1] = obj->f_34;
		next[2] = obj->f_38;
		obj->f_60 += 1;
		obj->f_64.s32 += 1;
		obj->f_10 = step[0] + obj->f_10 + initial[0];
		obj->f_14 = obj->f_14 - gravity + step[1] + initial[1];
		obj->f_18 = step[2] + obj->f_18 + initial[2];
		disp[0] = (obj->f_10 * flt_inches_per_meter) * flt_inv_74;
		disp[1] = (obj->f_14 * flt_inches_per_meter) * flt_inv_74;
		disp[2] = (obj->f_18 * flt_inches_per_meter) * flt_inv_74;
		next[0] = disp[0] + next[0];
		next[1] = disp[1] + next[1];
		next[2] = disp[2] + next[2];
		hit = d3_TraceTerrainSegment(map, (float*) (((char*) obj) + 0x30), next, x, y, &nx, &ny);
		if (hit && obj->f_64.u32 > 0x32) {
			obj->f_30 = next[0];
			obj->f_5c = 2;
			obj->f_34 = next[1];
			obj->f_38 = next[2];
			obj->f_58.f32 =
				(((obj->f_18 * obj->f_18 + obj->f_14 * obj->f_14) + obj->f_10 * obj->f_10) * flt_0_5 + flt_100_0) *
				obj->f_54;
			return 0;
		}
		obj->f_30 = next[0];
		obj->f_34 = next[1];
		obj->f_38 = next[2];
		x = nx;
		y = ny;
		n++;
	}
	return 1;
}
