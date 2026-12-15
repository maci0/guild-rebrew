#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_projectile_entry.h"
extern char* tp_ch_PathGrid[];
extern float flt_0_0;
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
	float gravity;
	float initial[4], next[4], step[4], dv[4];
	float force[4];
	float inv;
	float vx, vy, vz;
	float height;
	int map, n, remain, x, y, nx, ny, hit;
	gravity = flt_9_81 * flt_inv_148;
	map = (int) tp_ch_PathGrid[0];
	if (obj->f_5c != 1) {
		return 0;
	}
	remain = gm_GameTicks - obj->f_60;
	if (!d3sm_3D2SuperMap(map, (float*) (((char*) obj) + 0x30), &x, &y, &height)) {
		obj->f_5c = 3;
		obj->f_58.s32 = 0;
		return 0;
	}
	force[0] = ((obj->f_40 > 0.0f) ? flt_1_0 : flt_neg_1_0) * (obj->f_40 * obj->f_40 * obj->f_50);
	force[0] *= d3_ProjectileTimeScale;
	force[0] *= flt_1_2;
	force[0] *= flt_0_5;
	force[1] = ((obj->f_44 > 0.0f) ? flt_1_0 : flt_neg_1_0) * (obj->f_50 * obj->f_44 * obj->f_44);
	force[1] *= d3_ProjectileTimeScale;
	force[1] *= flt_1_2;
	force[1] *= flt_0_5;
	force[2] = ((obj->f_48 > 0.0f) ? flt_1_0 : flt_neg_1_0) * (obj->f_48 * obj->f_48 * obj->f_50);
	force[2] *= d3_ProjectileTimeScale;
	force[2] *= flt_1_2;
	force[2] *= flt_0_5;
	inv = flt_1_0 / obj->f_54;
	initial[0] = (inv * force[0]) * flt_inv_148;
	initial[1] = (inv * force[1]) * flt_inv_148;
	initial[2] = (inv * force[2]) * flt_inv_148;
	n = 0;
	while (n < remain) {
		force[0] = ((obj->velocityX > 0.0f) ? flt_1_0 : flt_neg_1_0) * (obj->velocityX * obj->velocityX * obj->f_50);
		force[0] *= d3_ProjectileTimeScale;
		force[0] *= flt_1_2;
		force[0] *= flt_0_5;
		force[1] = ((obj->velocityY > 0.0f) ? flt_1_0 : flt_neg_1_0) * (obj->velocityY * obj->velocityY * obj->f_50);
		force[1] *= d3_ProjectileTimeScale;
		force[1] *= flt_1_2;
		force[1] *= flt_0_5;
		force[2] = ((obj->velocityZ > 0.0f) ? flt_1_0 : flt_neg_1_0) * (obj->velocityZ * obj->velocityZ * obj->f_50);
		force[2] *= d3_ProjectileTimeScale;
		force[2] *= flt_1_2;
		force[2] *= flt_0_5;
		inv = flt_1_0 / obj->f_54;
		step[0] = (inv * force[0]) * flt_inv_148;
		step[1] = (inv * force[1]) * flt_inv_148;
		step[2] = (inv * force[2]) * flt_inv_148;
		next[0] = obj->positionX;
		next[1] = obj->positionY;
		next[2] = obj->positionZ;
		obj->f_60 += 1;
		obj->f_64.s32 += 1;
		obj->velocityX = step[0] + obj->velocityX + initial[0];
		obj->velocityY = obj->velocityY - gravity + initial[1] + step[1];
		obj->velocityZ = step[2] + obj->velocityZ + initial[2];
		dv[0] = (obj->velocityX * flt_inches_per_meter) * flt_inv_148;
		dv[1] = (obj->velocityY * flt_inches_per_meter) * flt_inv_148;
		dv[2] = (obj->velocityZ * flt_inches_per_meter) * flt_inv_148;
		next[0] += dv[0];
		next[1] += dv[1];
		next[2] += dv[2];
		hit = d3_TraceTerrainSegment(map, (float*) (((char*) obj) + 0x30), next, x, y, &nx, &ny);
		if (hit && obj->f_64.u32 > 0x32) {
			obj->positionX = next[0];
			obj->f_5c = 2;
			obj->positionY = next[1];
			obj->positionZ = next[2];
			obj->f_58.f32 =
				(obj->velocityZ * obj->velocityZ + obj->velocityY * obj->velocityY + obj->velocityX * obj->velocityX) *
				obj->f_54 * flt_0_5;
			return 0;
		}
		obj->positionX = next[0];
		obj->positionY = next[1];
		obj->positionZ = next[2];
		x = nx;
		y = ny;
		n++;
	}
	return 1;
}
