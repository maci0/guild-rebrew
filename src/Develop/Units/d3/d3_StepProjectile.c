#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_projectile_entry.h"
extern char* tp_ch_PathGrid[];
extern float flt_inv_148;
extern float flt_1_2;
extern float flt_9_81;
extern float flt_inches_per_meter;
extern float d3_ProjectileTimeScale;
char d3sm_3D2SuperMap(int, float*, int*, int*, float*);
int d3_TraceTerrainSegment(int, float*, float*, int, int, int*, int*);

/* ADDRESS: GOLDTL 0x005e94b0 */
int d3_StepProjectile(D3_PROJECTILE_ENTRY* obj)
{
	D3_PROJECTILE_ENTRY* obj_local = obj;
	unsigned char half_axis = 2;
	unsigned char drag_axis = 2;
	float initial[4], next[4], step[4], dv[4];
	float gravity = flt_0_0;
	unsigned char scale_axis = 2;
	float inv;
	float force[4];
	int map, n, remain, x, y, nx, ny, hit;
	float height;
	gravity = flt_9_81 * flt_inv_148;
	map = (int) tp_ch_PathGrid[0];
	if (obj_local->f_5c != 1) {
		return 0;
	}
	remain = gm_GameTicks;
	remain -= obj_local[0].f_60;
	if (!d3sm_3D2SuperMap(map, (float*) (((char*) obj_local) + 0x30), &x, &y, &height)) {
		obj_local->f_5c = 3;
		obj_local->f_58.s32 = 0;
		return 0;
	}
	force[0] =
		((obj_local->f_40 > 0.0f) ? flt_1_0 : flt_neg_1_0) * (obj_local->f_40 * obj_local->f_40 * obj_local->f_50);
	force[0] *= d3_ProjectileTimeScale;
	force[0] *= flt_1_2;
	force[0] *= flt_0_5;
	force[1] =
		((obj_local->f_44 > 0.0f) ? flt_1_0 : flt_neg_1_0) * (obj_local->f_50 * obj_local->f_44 * obj_local->f_44);
	force[1] *= d3_ProjectileTimeScale;
	force[1] *= flt_1_2;
	force[1] *= flt_0_5;
	force[2] =
		((obj_local->f_48 > 0.0f) ? flt_1_0 : flt_neg_1_0) * (obj_local->f_48 * obj_local->f_48 * obj_local->f_50);
	force[2] *= d3_ProjectileTimeScale;
	force[2] *= flt_1_2;
	force[half_axis] *= flt_0_5;
	inv = flt_1_0 / obj_local->f_54;
	initial[0] = (inv * force[0]) * flt_inv_148;
	initial[1] = (inv * force[1]) * flt_inv_148;
	initial[2] = (inv * force[2]) * flt_inv_148;
	n = 0;
	while (n < remain) {
		force[0] = ((obj_local->velocityX > 0.0f) ? flt_1_0 : flt_neg_1_0) *
				   (obj_local->velocityX * obj_local->velocityX * obj_local->f_50);
		force[0] *= d3_ProjectileTimeScale;
		force[0] *= flt_1_2;
		force[0] *= flt_0_5;
		force[1] = ((obj_local->velocityY > 0.0f) ? flt_1_0 : flt_neg_1_0) *
				   (obj_local->velocityY * obj_local->velocityY * obj_local->f_50);
		force[1] *= d3_ProjectileTimeScale;
		force[1] *= flt_1_2;
		force[1] *= flt_0_5;
		force[2] = ((obj_local->velocityZ > 0.0f) ? flt_1_0 : flt_neg_1_0) *
				   (obj_local->velocityZ * obj_local->velocityZ * obj_local->f_50);
		force[scale_axis] *= d3_ProjectileTimeScale;
		force[drag_axis] *= flt_1_2;
		force[2] *= flt_0_5;
		inv = flt_1_0 / obj_local->f_54;
		step[0] = (inv * force[0]) * flt_inv_148;
		step[1] = (inv * force[1]) * flt_inv_148;
		step[2] = (inv * force[2]) * flt_inv_148;
		next[0] = obj_local->positionX;
		next[1] = obj_local->positionY;
		next[2] = obj_local->positionZ;
		obj_local->f_60 += 1;
		obj_local->f_64.s32 += 1;
		obj_local->velocityX = step[0] + obj_local->velocityX + initial[0];
		obj_local->velocityY = obj_local->velocityY - gravity + initial[1] + step[1];
		obj_local->velocityZ = step[2] + obj_local->velocityZ + initial[2];
		dv[0] = obj_local->velocityX * flt_inches_per_meter * flt_inv_148;
		dv[1] = obj_local->velocityY * flt_inches_per_meter * flt_inv_148;
		dv[2] = obj_local->velocityZ * flt_inches_per_meter * flt_inv_148;
		next[0] += dv[0];
		next[1] += dv[1];
		next[2] += dv[2];
		hit = d3_TraceTerrainSegment(map, (float*) (((char*) obj_local) + 0x30), next, x, y, &nx, &ny);
		if (hit && obj_local->f_64.u32 > 0x32) {
			obj_local->positionX = next[0];
			obj_local->f_5c = 2;
			obj_local->positionY = next[1];
			obj_local->positionZ = next[2];
			obj_local->f_58.f32 =
				(obj_local->velocityZ * obj_local->velocityZ + obj_local->velocityY * obj_local->velocityY +
				 obj_local->velocityX * obj_local->velocityX) *
				obj_local->f_54 * flt_0_5;
			return 0;
		}
		obj_local->positionX = next[0];
		obj_local->positionY = next[1];
		obj_local->positionZ = next[2];
		x = nx;
		y = ny;
		n++;
	}
	return 1;
}
