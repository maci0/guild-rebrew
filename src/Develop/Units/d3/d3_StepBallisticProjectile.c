#include "Develop/Units/d3/d3_projectile_entry.h"
#if defined(REBREW_GOLD)
#define PROJECTILE_TIME_STEP (0x5eee00)
#elif defined(REBREW_GOLDDETL)
#define PROJECTILE_TIME_STEP (0x618f7c)
#else
#define PROJECTILE_TIME_STEP (0x6660ec)
#endif

/* Record layout shared with d3_UpdateCannonProjectiles. */
typedef struct Sefde0Entry {
	int f00[12];
	int obj;
	int f34[10];
	int state;
	int f60[2];
} Sefde0Entry;

extern float d3_ProjectileTimeScale;
extern float flt_9_81;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int tp_ch_PathGrid;

char d3sm_3D2SuperMap(int, float*, int*, int*, float*);
int d3_TraceTerrainSegment(int, float*, float*, int, int, int*, int*);

#if defined(REBREW_GOLD)
/* Native Gold5dc5f0/TL5e9870 use identical fields and integration steps. */
char d3_SampleHeightmap(float*, float*, int*, int*, float*);
#define d3sm_3D2SuperMap(map, pos, x, y, height) d3_SampleHeightmap((float*) (map), pos, x, y, height)
#define gm_GameTicks (*(int*) 0x6333cc)
#define d3_ProjectileTimeScale (*(float*) 0x62de58)
#define flt_9_81 (*(float*) 0x5eedfc)
#endif

/* ADDRESS: GOLDTL 0x005e9870 */
/* ADDRESS: GOLDDETL 0x005ca390 */
int d3_StepBallisticProjectile(Sefde0Entry* entry)
{
	char* obj;
	float step;
	float inv;
	float f[3];
	float q[3];
	float m[3];
	float r[3];
	float t[3];
	float pf[3];
	float v[3];
	float sum[3];
	float inc[3];
	float h;
	int remain;
	int n;
	int ox;
	int oy;
	int nx;
	int ny;
	int map;

	obj = (char*) entry;
	map = tp_ch_PathGrid;
	step = flt_9_81 * *(float*) PROJECTILE_TIME_STEP;
	inv = *(float*) PROJECTILE_TIME_STEP / ((D3_PROJECTILE_ENTRY*) obj)->f_54;
	if (((D3_PROJECTILE_ENTRY*) obj)->f_5c != 1) {
		return 0;
	}
	remain = gm_GameTicks - ((D3_PROJECTILE_ENTRY*) obj)->f_60;
	if (d3sm_3D2SuperMap(map, (float*) (obj + 0x30), &ox, &oy, &h) == 0) {
		((D3_PROJECTILE_ENTRY*) obj)->f_5c = 3;
		((D3_PROJECTILE_ENTRY*) obj)->f_58.s32 = 0;
		return 0;
	}
	f[0] =
		(((D3_PROJECTILE_ENTRY*) obj)->f_50 * ((D3_PROJECTILE_ENTRY*) obj)->f_40 * ((D3_PROJECTILE_ENTRY*) obj)->f_40 *
		 (((D3_PROJECTILE_ENTRY*) obj)->f_40 > 0.0f ? 1.0f : -1.0f) * d3_ProjectileTimeScale * 1.2f) *
		0.5f;
	f[1] = ((((D3_PROJECTILE_ENTRY*) obj)->f_44 > 0.0f ? 1.0f : -1.0f) * ((D3_PROJECTILE_ENTRY*) obj)->f_50 *
			d3_ProjectileTimeScale * 1.2f) *
		   ((D3_PROJECTILE_ENTRY*) obj)->f_44 * ((D3_PROJECTILE_ENTRY*) obj)->f_44 * 0.5f;
	f[2] =
		(((D3_PROJECTILE_ENTRY*) obj)->f_50 * ((D3_PROJECTILE_ENTRY*) obj)->f_48 * ((D3_PROJECTILE_ENTRY*) obj)->f_48 *
		 (((D3_PROJECTILE_ENTRY*) obj)->f_48 > 0.0f ? 1.0f : -1.0f) * d3_ProjectileTimeScale * 1.2f) *
		0.5f;
	n = 0;
	while (n < remain) {
		v[0] = ((D3_PROJECTILE_ENTRY*) obj)->velocityX;
		v[1] = ((D3_PROJECTILE_ENTRY*) obj)->velocityY;
		v[2] = ((D3_PROJECTILE_ENTRY*) obj)->velocityZ;
		q[0] = ((v[0] > 0.0f ? 1.0f : -1.0f) * ((D3_PROJECTILE_ENTRY*) obj)->f_50 * d3_ProjectileTimeScale * 1.2f) *
			   v[0] * v[0] * 0.5f;
		q[1] = ((v[1] > 0.0f ? 1.0f : -1.0f) * ((D3_PROJECTILE_ENTRY*) obj)->f_50 * d3_ProjectileTimeScale * 1.2f) *
			   v[1] * v[1] * 0.5f;
		q[2] = ((v[2] > 0.0f ? 1.0f : -1.0f) * ((D3_PROJECTILE_ENTRY*) obj)->f_50 * d3_ProjectileTimeScale * 1.2f) *
			   v[2] * v[2] * 0.5f;
		sum[0] = q[0] + f[0];
		sum[1] = q[1] + f[1];
		sum[2] = q[2] + f[2];
		m[0] = sum[0] * inv;
		m[1] = sum[1] * inv;
		m[2] = sum[2] * inv;
		m[1] -= step;
		v[0] += m[0];
		v[1] += m[1];
		v[2] += m[2];
		r[0] = ((v[0] > 0.0f ? 1.0f : -1.0f) * ((D3_PROJECTILE_ENTRY*) obj)->f_50 * d3_ProjectileTimeScale * 1.2f) *
			   v[0] * v[0] * 0.5f;
		r[1] = ((v[1] > 0.0f ? 1.0f : -1.0f) * ((D3_PROJECTILE_ENTRY*) obj)->f_50 * d3_ProjectileTimeScale * 1.2f) *
			   v[1] * v[1] * 0.5f;
		r[2] = ((v[2] > 0.0f ? 1.0f : -1.0f) * ((D3_PROJECTILE_ENTRY*) obj)->f_50 * d3_ProjectileTimeScale * 1.2f) *
			   v[2] * v[2] * 0.5f;
		pf[0] = ((D3_PROJECTILE_ENTRY*) obj)->positionX;
		pf[1] = ((D3_PROJECTILE_ENTRY*) obj)->positionY;
		pf[2] = ((D3_PROJECTILE_ENTRY*) obj)->positionZ;
		((D3_PROJECTILE_ENTRY*) obj)->f_60 += 1;
		((D3_PROJECTILE_ENTRY*) obj)->f_64.s32 += 1;
		sum[0] = r[0] + f[0];
		sum[1] = r[1] + f[1];
		sum[2] = r[2] + f[2];
		t[0] = sum[0] * inv;
		t[1] = sum[1] * inv;
		t[2] = sum[2] * inv;
		t[1] -= step;
		v[0] = (t[0] + m[0]) * 0.5f;
		v[1] = (t[1] + m[1]) * 0.5f;
		v[2] = (t[2] + m[2]) * 0.5f;
		((D3_PROJECTILE_ENTRY*) obj)->velocityX = v[0] + ((D3_PROJECTILE_ENTRY*) obj)->velocityX;
		((D3_PROJECTILE_ENTRY*) obj)->velocityY = v[1] + ((D3_PROJECTILE_ENTRY*) obj)->velocityY;
		((D3_PROJECTILE_ENTRY*) obj)->velocityZ = v[2] + ((D3_PROJECTILE_ENTRY*) obj)->velocityZ;
		pf[0] += ((D3_PROJECTILE_ENTRY*) obj)->velocityX * 39.37008f * *(float*) PROJECTILE_TIME_STEP;
		pf[1] += ((D3_PROJECTILE_ENTRY*) obj)->velocityY * 39.37008f * *(float*) PROJECTILE_TIME_STEP;
		pf[2] += ((D3_PROJECTILE_ENTRY*) obj)->velocityZ * 39.37008f * *(float*) PROJECTILE_TIME_STEP;
		nx = ox;
		ny = oy;
		if (d3_TraceTerrainSegment(map, (float*) (obj + 0x30), pf, ox, oy, &nx, &ny) != 0 &&
			((D3_PROJECTILE_ENTRY*) obj)->f_64.u32 > 0x32) {
			((D3_PROJECTILE_ENTRY*) obj)->positionX = pf[0];
			((D3_PROJECTILE_ENTRY*) obj)->f_5c = 2;
			((D3_PROJECTILE_ENTRY*) obj)->positionY = pf[1];
			((D3_PROJECTILE_ENTRY*) obj)->positionZ = pf[2];
			((D3_PROJECTILE_ENTRY*) obj)->f_58.f32 =
				(((D3_PROJECTILE_ENTRY*) obj)->velocityZ * ((D3_PROJECTILE_ENTRY*) obj)->velocityZ +
				 ((D3_PROJECTILE_ENTRY*) obj)->velocityY * ((D3_PROJECTILE_ENTRY*) obj)->velocityY +
				 ((D3_PROJECTILE_ENTRY*) obj)->velocityX * ((D3_PROJECTILE_ENTRY*) obj)->velocityX) *
				((D3_PROJECTILE_ENTRY*) obj)->f_54 * 0.5f;
			return 0;
		}
		((D3_PROJECTILE_ENTRY*) obj)->positionX = pf[0];
		((D3_PROJECTILE_ENTRY*) obj)->positionY = pf[1];
		((D3_PROJECTILE_ENTRY*) obj)->positionZ = pf[2];
		ox = nx;
		oy = ny;
		n++;
	}
	return 1;
}
