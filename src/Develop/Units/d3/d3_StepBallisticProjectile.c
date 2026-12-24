#include "Develop/Units/d3/d3_projectile_entry.h"

/* Record layout shared with d3_UpdateCannonProjectiles. */
typedef struct Sefde0Entry {
	int f00[12];
	int obj;
	int f34[10];
	int state;
	int f60[2];
} Sefde0Entry;

extern float d3_ProjectileTimeScale;
static const float flt_9_81 = 9.81f;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int tp_ch_PathGrid;
static const float flt_1_2 = 1.2f;
static const float flt_inches_per_meter = 39.37008f;

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} D3_TERRAIN_VECTOR4;

#if !defined(REBREW_GOLD)
char d3sm_3D2SuperMap(int, float*, int*, int*, float*);
#endif
int d3_TraceTerrainSegment(int, float*, float*, int, int, int*, int*);

#if defined(REBREW_GOLD)
/* Native Gold5dc5f0/TL5e9870 use identical fields and integration steps. */
char d3sm_3D2SuperMap(float*, float*, int*, int*, float*);
#define d3sm_3D2SuperMap(map, pos, x, y, height) d3sm_3D2SuperMap((float*) (map), pos, x, y, height)
#endif

const float flt_inv_74 = 0.0135135138f;

/* ADDRESS: GOLDTL 0x005e9870 */
/* ADDRESS: GOLDDETL 0x005ca390 */
/* ADDRESS: GOLDDE 0x005dc4a0 */
int d3_StepBallisticProjectile(Sefde0Entry* entry)
{
	D3_PROJECTILE_ENTRY* obj;
	D3_TERRAIN_VECTOR4 pf;
	float step;
	D3_TERRAIN_VECTOR4 f;
	float inv;
	D3_TERRAIN_VECTOR4 q;
	D3_TERRAIN_VECTOR4 m;
	D3_TERRAIN_VECTOR4 t;
	D3_TERRAIN_VECTOR4 v;
	D3_TERRAIN_VECTOR4 d;
	float h;
	int remain;
	int n;
	int ox;
	int oy;
	int nx;
	int ny;
	int map;

	obj = (D3_PROJECTILE_ENTRY*) entry;
	map = tp_ch_PathGrid;
	step = flt_9_81 * flt_inv_74;
	inv = flt_inv_74 / obj->f_54;
	if (obj->f_5c != 1) {
		return 0;
	}
	remain = gm_GameTicks - obj->f_60;
	if (d3sm_3D2SuperMap(map, (float*) (((char*) obj) + 0x30), &ox, &oy, &h) == 0) {
		obj->f_5c = 3;
		obj->f_58.s32 = 0;
		return 0;
	}
	f.x = (obj->f_50 * obj->f_40 * obj->f_40 * (obj->f_40 > 0.0f ? 1.0f : -1.0f) * flt_1_2 * d3_ProjectileTimeScale) *
		  0.5f;
	f.y =
		((obj->f_44 > 0.0f ? 1.0f : -1.0f) * obj->f_50 * d3_ProjectileTimeScale * 1.2f) * obj->f_44 * obj->f_44 * 0.5f;
	f.z =
		(obj->f_50 * obj->f_48 * obj->f_48 * (obj->f_48 > 0.0f ? 1.0f : -1.0f) * d3_ProjectileTimeScale * 1.2f) * 0.5f;
	for (n = 0; n < remain; n++) {
		v.x = obj->velocityX;
		v.y = obj->velocityY;
		v.z = obj->velocityZ;
		q.x = ((v.x > 0.0f ? 1.0f : -1.0f) * obj->f_50 * d3_ProjectileTimeScale * 1.2f) * v.x * v.x * 0.5f;
		q.y = ((v.y > 0.0f ? 1.0f : -1.0f) * obj->f_50 * d3_ProjectileTimeScale * 1.2f) * v.y * v.y * 0.5f;
		q.z = ((v.z > 0.0f ? 1.0f : -1.0f) * obj->f_50 * d3_ProjectileTimeScale * 1.2f) * v.z * v.z * 0.5f;
		m.x = q.x + f.x;
		m.y = q.y + f.y;
		m.z = q.z + f.z;
		m.x *= inv;
		m.y *= inv;
		m.z *= inv;
		m.y -= step;
		v.x = m.x + v.x;
		v.y = m.y + v.y;
		v.z = m.z + v.z;
		q.x = ((v.x > 0.0f ? 1.0f : -1.0f) * obj->f_50 * d3_ProjectileTimeScale * 1.2f) * v.x * v.x * 0.5f;
		q.y = ((v.y > 0.0f ? 1.0f : -1.0f) * obj->f_50 * d3_ProjectileTimeScale * 1.2f) * v.y * v.y * 0.5f;
		q.z = (v.z > 0.0f ? 1.0f : -1.0f) * obj->f_50 * d3_ProjectileTimeScale * flt_1_2 * v.z * v.z * 0.5f;
		t.x = q.x + f.x;
		t.y = q.y + f.y;
		t.z = q.z + f.z;
		t.x *= inv;
		t.y *= inv;
		t.z *= inv;
		t.y -= step;
		v.x = t.x + m.x;
		v.y = t.y + m.y;
		v.z = t.z + m.z;
		v.x *= 0.5f;
		v.y *= 0.5f;
		v.z *= 0.5f;
		obj->velocityX = v.x + obj->velocityX;
		obj->velocityY = v.y + obj->velocityY;
		obj->velocityZ = v.z + obj->velocityZ;
		pf.x = obj->positionX;
		pf.y = obj->positionY;
		pf.z = obj->positionZ;
		obj->f_60++;
		obj->f_64.s32++;
		d.x = obj->velocityX * flt_inches_per_meter * flt_inv_74;
		d.y = obj->velocityY * flt_inches_per_meter * flt_inv_74;
		d.z = obj->velocityZ * flt_inches_per_meter * flt_inv_74;
		pf.x = d.x + pf.x;
		pf.y = d.y + pf.y;
		pf.z = d.z + pf.z;
		if (d3_TraceTerrainSegment(map, &obj->positionX, &pf.x, ox, oy, &nx, &ny) != 0 && obj->f_64.u32 > 0x32) {
			obj->positionX = pf.x;
			obj->f_5c = 2;
			obj->positionY = pf.y;
			obj->positionZ = pf.z;
			obj->f_58.f32 =
				(obj->velocityZ * obj->velocityZ + obj->velocityY * obj->velocityY + obj->velocityX * obj->velocityX) *
				obj->f_54 * 0.5f;
			return 0;
		}
		obj->positionX = pf.x;
		obj->positionY = pf.y;
		obj->positionZ = pf.z;
		ox = nx;
		oy = ny;
	}
	return 1;
}
