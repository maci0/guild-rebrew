#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_projectile_entry.h"
extern int tp_ch_PathGrid;
static const float flt_inv_74 = 0.013513514f;
static const float flt_inches_per_meter = 39.37008f;
static const float projectile_half = 0.5f;
extern float d3_ProjectileTimeScale;
char d3sm_3D2SuperMap(int, float*, int*, int*, float*);
int d3_TraceTerrainSegment(int, float*, float*, int, int, int*, int*);

/* ADDRESS: GOLDTL 0x005e90e0 */
int d3_StepProjectilePhysics(D3_PROJECTILE_ENTRY* obj)
{
	float gravity, initial[4], next[4], disp[4], step[4], height, drag[6];
	float fx, fy, fz;
	float gx, gy, gz;
	int map, remain, n, x, y, nx, ny, hit;
	gravity = 9.81f * flt_inv_74;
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
	fx = (((((obj->f_40 > 0.0f) ? 1.0f : -1.0f) * (obj->f_50 * obj->f_40 * obj->f_40)) * d3_ProjectileTimeScale) *
		  1.2f) *
		 0.5f;
	fy = (((((obj->f_44 > 0.0f) ? 1.0f : -1.0f) * (obj->f_44 * obj->f_44 * obj->f_50)) * d3_ProjectileTimeScale) *
		  1.2f) *
		 0.5f;
	fz = (((((obj->f_48 > 0.0f) ? 1.0f : -1.0f) * (obj->f_50 * obj->f_48 * obj->f_48)) * d3_ProjectileTimeScale) *
		  1.2f) *
		 0.5f;
	n = 0;
	drag[0] = fx;
	drag[1] = fy;
	drag[2] = fz;
	initial[0] = ((1.0f / obj->f_54) * drag[0]) * flt_inv_74;
	initial[1] = ((1.0f / obj->f_54) * drag[1]) * flt_inv_74;
	initial[2] = ((1.0f / obj->f_54) * drag[2]) * flt_inv_74;
	while (n < remain) {
		drag[3] = (((((obj->velocityX > 0.0f) ? 1.0f : -1.0f) * (obj->velocityX * obj->velocityX * obj->f_50)) *
					d3_ProjectileTimeScale) *
				   1.2f) *
				  0.5f;
		drag[4] = (((((obj->velocityY > 0.0f) ? 1.0f : -1.0f) * (obj->f_50 * obj->velocityY * obj->velocityY)) *
					d3_ProjectileTimeScale) *
				   1.2f) *
				  0.5f;
		gx = (obj->velocityZ > 0.0f) ? 1.0f : -1.0f;
		drag[5] = obj->f_50;
		drag[5] = drag[5] * obj->velocityZ * obj->velocityZ * gx;
		drag[5] = drag[5] * d3_ProjectileTimeScale * 1.2f * (double) projectile_half;
		step[0] = 1.0f / obj->f_54 * drag[3] * 0.0135135138f;
		step[1] = 1.0f / obj->f_54 * drag[4] * 0.0135135138f;
		step[2] = (1.0f / obj->f_54 * drag[5]) * flt_inv_74;
		next[0] = obj->positionX;
		next[1] = obj->positionY;
		next[2] = obj->positionZ;
		obj->f_60 += 1;
		obj->f_64.s32 += 1;
		obj->velocityX += step[0];
		obj->velocityX += initial[0];
		obj->velocityY -= gravity;
		obj->velocityY += step[1];
		obj->velocityY += initial[1];
		obj->velocityZ += step[2];
		obj->velocityZ += initial[2];
		disp[0] = obj->velocityX * flt_inches_per_meter * 0.0135135138f;
		disp[1] = obj->velocityY * flt_inches_per_meter * 0.0135135138f;
		disp[2] = obj->velocityZ * flt_inches_per_meter * 0.0135135138f;
		next[0] = disp[0] + next[0];
		next[1] = disp[1] + next[1];
		next[2] = disp[2] + next[2];
		if (d3_TraceTerrainSegment(map, (float*) (((char*) obj) + 0x30), next, x, y, &nx, &ny) &&
			obj->f_64.u32 > 0x32) {
			obj->positionX = next[0];
			obj->f_5c = 2;
			obj->positionY = next[1];
			obj->positionZ = next[2];
			obj->f_58.f32 = (((obj->velocityZ * obj->velocityZ + obj->velocityY * obj->velocityY) +
							  obj->velocityX * obj->velocityX) *
								 0.5f +
							 100.0f) *
							obj->f_54;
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
