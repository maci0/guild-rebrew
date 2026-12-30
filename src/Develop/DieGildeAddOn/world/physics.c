/* clang-format off */
#include <math.h>
#include "Units/d3/d3_storage.h"
#include <stdlib.h>
#include "Develop/client_types.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_projectile_entry.h"

#if defined(REBREW_GOLD)
#include <windows.h>
#endif
/* clang-format on */

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
	float x;
	float y;
	float z;
	float w;
} VECTOR4;

/* SIZE 0x10 */
/* The same record as D3_PROJECTILE_ENTRY, as the function that fills it reads it. */
typedef struct {
	VECTOR4 cur;
	VECTOR4 start;
	VECTOR3 pos;
	float pad2c;
	VECTOR3 origin;
	float pad3c;
	VECTOR4 color;
	float area;
	float mass;
	int pad58;
	int active;
	int time;
	int age;
} Particle;

/* SIZE 0x68 */
extern int gm_GameTicks;
extern float d3_UnitAxisVectors[3];
float gm_RandomFloat01(void);
int d3_TraceTerrainSegment(void* map, VECTOR3* from, VECTOR3* to, int gx, int gy, int* ox, int* oy);

/* strongest wind, for weather.c too */
float d3_ProjectileTimeScale = 1.5f;
float d3_TerrainTraceClearance = 98.4252f;
/* The wind: direction x, y, z and strength. weather.c changes it during the day. */
float d3_DefaultParticleColor[4] = {0.0f, 0.0f, 1.0f, 25.0f};
/* Lengths of the game are inches, those of the flight model metres. */
static const float flt_inches_per_meter = 39.37008f;
static const float flt_0_0254 = 0.0254f;
/* metres per inch */
static const float flt_9_81 = 9.81f;
/* gravity */
static const float flt_inv_74 = 0.0135135138f;
static const float flt_inv_148 = 0.006756757f;
const float flt_7874_0 = 7874.0f;
/* density of air */
static const float flt_1_2 = 1.2f;
static const float flt_0_1_2 = 0.1f;
const float flt_60_0 = 60.0f;

#if defined(REBREW_GOLD) && !defined(REBREW_GOLD_PSDK_DXGUID)
const GUID IID_IDirect3DTexture2 = {0x93281502, 0x8cf8, 0x11d0, {0x89, 0xab, 0x00, 0xa0, 0xc9, 0x05, 0x41, 0x29}};
const GUID IID_IDirect3D3 = {0xbb223240, 0xe72b, 0x11d0, {0xa9, 0xb4, 0x00, 0xaa, 0x00, 0xc0, 0x99, 0x3e}};
/* DirectX 6 */
const GUID IID_IDirectDraw4 = {0x9c59509a, 0x39bd, 0x11d1, {0x8c, 0x4a, 0x00, 0xc0, 0x4f, 0xd9, 0x30, 0xc5}};
#endif

/* ADDRESS: GOLDTL 0x005e8de0 */
/* ADDRESS: GOLDDETL 0x005ca090 */
/* ADDRESS: GOLDDE 0x005dc1a0 */
int d3_CalcParticleSphereMass(float density, float radius, float* out)
{
	float radiusSquared;

	if (density < 0.0f || radius < 0.0f) {
		return 0;
	}
	out[0] = density;
	out[1] = radius;
	radiusSquared = radius * radius;
	out[2] = 6.2831855f * radiusSquared;
	out[3] = radiusSquared * radius * 4.1887903f;
	out[4] = out[3] * density;
	return 1;
}

/* ADDRESS: GOLDDETL 0x005ca100 */
/* ADDRESS: GOLDDE 0x005dc210 */
void d3_CalcSpeedRangeFromMass(float x, float y, char* s, float* out)
{
	out[0] = x / *(float*) (s + 0x10) * flt_0_1_2;
	out[1] = y / *(float*) (s + 0x10) * flt_0_1_2;
}

/* ADDRESS: GOLDTL 0x005e8e80 */
/* ADDRESS: GOLDDETL 0x005ca130 */
/* ADDRESS: GOLDDE 0x005dc240 */
int d3_SpawnPhysicsParticle(
	Particle* particle,
	VECTOR3* position,
	VECTOR3* direction,
	float speed,
	float radius,
	float density
)
{
	float info[5];
	VECTOR4* wind;
	float windStrength;

	wind = d3_GetDefaultParticleColor();
	d3_CalcParticleSphereMass(density, radius, info);
	*(VECTOR3*) &particle->cur = *direction;
	particle->cur.w = speed / info[4] * flt_0_1_2;
	particle->cur.x *= particle->cur.w;
	particle->cur.y *= particle->cur.w;
	particle->cur.z *= particle->cur.w;
	particle->start = particle->cur;
	particle->color = *wind;
	windStrength = MAX(MIN(particle->color.w, flt_60_0), 0.0f);
	particle->color.w = windStrength;
	particle->color.x *= windStrength;
	particle->color.y *= windStrength;
	particle->color.z *= windStrength;
	particle->pos = *position;
	particle->origin = *position;
	particle->mass = info[4];
	particle->area = info[2];
	particle->active = 1;
	particle->time = gm_GameTicks;
	particle->age = 0;
	return 1;
}

/* ADDRESS: GOLDDETL 0x005ca290 */
/* ADDRESS: GOLDDE 0x005dc3a0 */
int d3_PerturbParticleVelocity(float* p, float spread, float* dir, float lift, float* up, float scale)
{
	Particle* particle;
	float lift_velocity[3];
	float spread_velocity[3];
	float speed_factor;
	float spread_amount;
	float lift_factor;

	particle = (Particle*) p;
	if (particle->age != 0) {
		return 0;
	}
	speed_factor = (gm_RandomFloat01() * 1.5f - 1.0f) * scale + 1.0f;
	particle->cur.x *= speed_factor;
	particle->cur.y *= speed_factor;
	particle->cur.z *= speed_factor;
	particle->cur.w *= speed_factor;
	spread_amount = spread * ((gm_RandomFloat01() * 2.0f - 1.0f) * particle->cur.w);
	spread_velocity[0] = spread_amount * dir[0];
	spread_velocity[1] = spread_amount * dir[1];
	spread_velocity[2] = spread_amount * dir[2];
	lift_factor = lift * ((gm_RandomFloat01() * 2.0f - 1.0f) * particle->cur.w) + 1.0f;
	lift_velocity[0] = lift_factor * up[0];
	lift_velocity[1] = lift_factor * up[1];
	lift_velocity[2] = lift_factor * up[2];
	particle->cur.x = lift_velocity[0] + particle->cur.x + spread_velocity[0];
	particle->cur.y = (lift_velocity[1] + particle->cur.y) + spread_velocity[1];
	particle->cur.z = (lift_velocity[2] + particle->cur.z) + spread_velocity[2];
	particle->start.x = particle->cur.x;
	particle->start.y = particle->cur.y;
	particle->start.z = particle->cur.z;
	particle->start.w = particle->cur.w;
	return 1;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005e90e0 */
int d3_StepProjectilePhysics(D3_PROJECTILE_ENTRY* obj)
{
	float gravity, initial[4], next[4], disp[4], step[4], height, drag[6];
	float fx, fy, fz;
	float gx, gy, gz;
	int map, remain, n, x, y, nx, ny, hit;
	gravity = flt_9_81 * flt_inv_74;
	map = (*(int*) ((char*) &d3_SceneCtxData.d3_Universes + 0xb0));
	if (obj->state != 1) {
		return 0;
	}
	remain = gm_GameTicks - obj->lastTick;
	if (!d3sm_3D2SuperMap((float*) map, &obj->positionX, &x, &y, &height)) {
		obj->state = 3;
		obj->impactEnergy.s32 = 0;
		return 0;
	}
	fx = (((((obj->windVelocityX > 0.0f) ? 1.0f : -1.0f) * (obj->dragArea * obj->windVelocityX * obj->windVelocityX)) *
		   d3_ProjectileTimeScale) *
		  flt_1_2) *
		 0.5f;
	fy = (((((obj->windVelocityY > 0.0f) ? 1.0f : -1.0f) * (obj->windVelocityY * obj->windVelocityY * obj->dragArea)) *
		   d3_ProjectileTimeScale) *
		  flt_1_2) *
		 0.5f;
	fz = (((((obj->windVelocityZ > 0.0f) ? 1.0f : -1.0f) * (obj->dragArea * obj->windVelocityZ * obj->windVelocityZ)) *
		   d3_ProjectileTimeScale) *
		  flt_1_2) *
		 0.5f;
	n = 0;
	drag[0] = fx;
	drag[1] = fy;
	drag[2] = fz;
	initial[0] = ((1.0f / obj->mass) * drag[0]) * flt_inv_74;
	initial[1] = ((1.0f / obj->mass) * drag[1]) * flt_inv_74;
	initial[2] = ((1.0f / obj->mass) * drag[2]) * flt_inv_74;
	while (n < remain) {
		drag[3] = (((((obj->velocityX > 0.0f) ? 1.0f : -1.0f) * (obj->velocityX * obj->velocityX * obj->dragArea)) *
					d3_ProjectileTimeScale) *
				   flt_1_2) *
				  0.5f;
		drag[4] = (((((obj->velocityY > 0.0f) ? 1.0f : -1.0f) * (obj->dragArea * obj->velocityY * obj->velocityY)) *
					d3_ProjectileTimeScale) *
				   flt_1_2) *
				  0.5f;
		gx = (obj->velocityZ > 0.0f) ? 1.0f : -1.0f;
		drag[5] = obj->dragArea;
		drag[5] = drag[5] * obj->velocityZ * obj->velocityZ * gx * (double) d3_ProjectileTimeScale;
		drag[5] = drag[5] * flt_1_2 * 0.5f;
		step[0] = 1.0f / obj->mass * drag[3] * (double) flt_inv_74;
		step[1] = 1.0f / obj->mass * drag[4] * (double) flt_inv_74;
		step[2] = (1.0f / obj->mass * drag[5]) * flt_inv_74;
		next[0] = obj->positionX;
		next[1] = obj->positionY;
		next[2] = obj->positionZ;
		obj->lastTick += 1;
		obj->flightTicks.s32 += 1;
		obj->velocityX += step[0];
		obj->velocityX += initial[0];
		obj->velocityY -= gravity;
		obj->velocityY += step[1];
		obj->velocityY += initial[1];
		obj->velocityZ += step[2];
		obj->velocityZ += initial[2];
		disp[0] = obj->velocityX * flt_inches_per_meter * flt_inv_74;
		disp[1] = obj->velocityY * flt_inches_per_meter * flt_inv_74;
		disp[2] = obj->velocityZ * flt_inches_per_meter * flt_inv_74;
		next[0] = disp[0] + next[0];
		next[1] = disp[1] + next[1];
		next[2] = disp[2] + next[2];
		if (d3_TraceTerrainSegment((void*) map, (VECTOR3*) &obj->positionX, (VECTOR3*) next, x, y, &nx, &ny) &&
			obj->flightTicks.u32 > 0x32) {
			obj->positionX = next[0];
			obj->state = 2;
			obj->positionY = next[1];
			obj->positionZ = next[2];
			obj->impactEnergy.f32 = (((obj->velocityZ * obj->velocityZ + obj->velocityY * obj->velocityY) +
									  obj->velocityX * obj->velocityX) *
										 0.5f +
									 100.0f) *
									obj->mass;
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

/* ADDRESS: GOLDTL 0x005e94b0 */
int d3_StepProjectile(D3_PROJECTILE_ENTRY* obj)
{
	float gravity, initial[4], next[4], disp[4], step[4], height, drag[6];
	float fx, fy, fz;
	float gx, gy, gz;
	int map, remain, n, x, y, nx, ny, hit;
	gravity = flt_9_81 * flt_inv_148;
	map = (*(int*) ((char*) &d3_SceneCtxData.d3_Universes + 0xb0));
	if (obj->state != 1) {
		return 0;
	}
	remain = gm_GameTicks - obj->lastTick;
	if (!d3sm_3D2SuperMap((float*) map, &obj->positionX, &x, &y, &height)) {
		obj->state = 3;
		obj->impactEnergy.s32 = 0;
		return 0;
	}
	fx = (((((obj->windVelocityX > 0.0f) ? 1.0f : -1.0f) * (obj->dragArea * obj->windVelocityX * obj->windVelocityX)) *
		   d3_ProjectileTimeScale) *
		  flt_1_2) *
		 0.5f;
	fy = (((((obj->windVelocityY > 0.0f) ? 1.0f : -1.0f) * (obj->windVelocityY * obj->windVelocityY * obj->dragArea)) *
		   d3_ProjectileTimeScale) *
		  flt_1_2) *
		 0.5f;
	fz = (((((obj->windVelocityZ > 0.0f) ? 1.0f : -1.0f) * (obj->dragArea * obj->windVelocityZ * obj->windVelocityZ)) *
		   d3_ProjectileTimeScale) *
		  flt_1_2) *
		 0.5f;
	n = 0;
	drag[0] = fx;
	drag[1] = fy;
	drag[2] = fz;
	initial[0] = ((1.0f / obj->mass) * drag[0]) * flt_inv_148;
	initial[1] = ((1.0f / obj->mass) * drag[1]) * flt_inv_148;
	initial[2] = ((1.0f / obj->mass) * drag[2]) * flt_inv_148;
	while (n < remain) {
		drag[3] = (((((obj->velocityX > 0.0f) ? 1.0f : -1.0f) * (obj->velocityX * obj->velocityX * obj->dragArea)) *
					d3_ProjectileTimeScale) *
				   flt_1_2) *
				  0.5f;
		drag[4] = (((((obj->velocityY > 0.0f) ? 1.0f : -1.0f) * (obj->dragArea * obj->velocityY * obj->velocityY)) *
					d3_ProjectileTimeScale) *
				   flt_1_2) *
				  0.5f;
		gx = (obj->velocityZ > 0.0f) ? 1.0f : -1.0f;
		drag[5] = obj->dragArea;
		drag[5] = drag[5] * obj->velocityZ * obj->velocityZ * gx * (double) d3_ProjectileTimeScale;
		drag[5] = drag[5] * flt_1_2 * 0.5f;
		step[0] = 1.0f / obj->mass * drag[3] * (double) flt_inv_148;
		step[1] = 1.0f / obj->mass * drag[4] * (double) flt_inv_148;
		step[2] = (1.0f / obj->mass * drag[5]) * flt_inv_148;
		next[0] = obj->positionX;
		next[1] = obj->positionY;
		next[2] = obj->positionZ;
		obj->lastTick += 1;
		obj->flightTicks.s32 += 1;
		obj->velocityX += step[0];
		obj->velocityX += initial[0];
		obj->velocityY -= gravity;
		obj->velocityY += step[1];
		obj->velocityY += initial[1];
		obj->velocityZ += step[2];
		obj->velocityZ += initial[2];
		disp[0] = obj->velocityX * flt_inches_per_meter * flt_inv_148;
		disp[1] = obj->velocityY * flt_inches_per_meter * flt_inv_148;
		disp[2] = obj->velocityZ * flt_inches_per_meter * flt_inv_148;
		next[0] = disp[0] + next[0];
		next[1] = disp[1] + next[1];
		next[2] = disp[2] + next[2];
		if (d3_TraceTerrainSegment((void*) map, (VECTOR3*) &obj->positionX, (VECTOR3*) next, x, y, &nx, &ny) &&
			obj->flightTicks.u32 > 0x32) {
			obj->positionX = next[0];
			obj->state = 2;
			obj->positionY = next[1];
			obj->positionZ = next[2];
			obj->impactEnergy.f32 =
				(obj->velocityZ * obj->velocityZ + obj->velocityY * obj->velocityY + obj->velocityX * obj->velocityX) *
				obj->mass * 0.5f;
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

#endif
/* ADDRESS: GOLDTL 0x005e9870 */
/* ADDRESS: GOLDDETL 0x005ca390 */
/* ADDRESS: GOLDDE 0x005dc4a0 */
int d3_StepBallisticProjectile(D3_PROJECTILE_ENTRY* entry)
{
	D3_PROJECTILE_ENTRY* obj;
	VECTOR4 pf;
	float step;
	VECTOR4 f;
	float inv;
	VECTOR4 q;
	VECTOR4 m;
	VECTOR4 t;
	VECTOR4 v;
	VECTOR4 d;
	float h;
	int remain;
	int n;
	int ox;
	int oy;
	int nx;
	int ny;
	int map;

	obj = (D3_PROJECTILE_ENTRY*) entry;
	map = (*(int*) ((char*) &d3_SceneCtxData.d3_Universes + 0xb0));
	step = flt_9_81 * flt_inv_74;
	inv = flt_inv_74 / obj->mass;
	if (obj->state != 1) {
		return 0;
	}
	remain = gm_GameTicks - obj->lastTick;
	if (d3sm_3D2SuperMap((float*) map, &obj->positionX, &ox, &oy, &h) == 0) {
		obj->state = 3;
		obj->impactEnergy.s32 = 0;
		return 0;
	}
	f.x = (obj->dragArea * obj->windVelocityX * obj->windVelocityX * (obj->windVelocityX > 0.0f ? 1.0f : -1.0f) *
		   flt_1_2 * d3_ProjectileTimeScale) *
		  0.5f;
	f.y = ((obj->windVelocityY > 0.0f ? 1.0f : -1.0f) * obj->dragArea * d3_ProjectileTimeScale * flt_1_2) *
		  obj->windVelocityY * obj->windVelocityY * 0.5f;
	f.z = (obj->dragArea * obj->windVelocityZ * obj->windVelocityZ * (obj->windVelocityZ > 0.0f ? 1.0f : -1.0f) *
		   d3_ProjectileTimeScale * flt_1_2) *
		  0.5f;
	for (n = 0; n < remain; n++) {
		v.x = obj->velocityX;
		v.y = obj->velocityY;
		v.z = obj->velocityZ;
		q.x = ((v.x > 0.0f ? 1.0f : -1.0f) * obj->dragArea * d3_ProjectileTimeScale * flt_1_2) * v.x * v.x * 0.5f;
		q.y = ((v.y > 0.0f ? 1.0f : -1.0f) * obj->dragArea * d3_ProjectileTimeScale * flt_1_2) * v.y * v.y * 0.5f;
		q.z = ((v.z > 0.0f ? 1.0f : -1.0f) * obj->dragArea * d3_ProjectileTimeScale * flt_1_2) * v.z * v.z * 0.5f;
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
		q.x = ((v.x > 0.0f ? 1.0f : -1.0f) * obj->dragArea * d3_ProjectileTimeScale * flt_1_2) * v.x * v.x * 0.5f;
		q.y = ((v.y > 0.0f ? 1.0f : -1.0f) * obj->dragArea * d3_ProjectileTimeScale * flt_1_2) * v.y * v.y * 0.5f;
		q.z = (v.z > 0.0f ? 1.0f : -1.0f) * obj->dragArea * d3_ProjectileTimeScale * flt_1_2 * v.z * v.z * 0.5f;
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
		obj->lastTick++;
		obj->flightTicks.s32++;
		d.x = obj->velocityX * flt_inches_per_meter * flt_inv_74;
		d.y = obj->velocityY * flt_inches_per_meter * flt_inv_74;
		d.z = obj->velocityZ * flt_inches_per_meter * flt_inv_74;
		pf.x = d.x + pf.x;
		pf.y = d.y + pf.y;
		pf.z = d.z + pf.z;
		if (d3_TraceTerrainSegment((void*) map, (VECTOR3*) &obj->positionX, (VECTOR3*) &pf, ox, oy, &nx, &ny) != 0 &&
			obj->flightTicks.u32 > 0x32) {
			obj->positionX = pf.x;
			obj->state = 2;
			obj->positionY = pf.y;
			obj->positionZ = pf.z;
			obj->impactEnergy.f32 =
				(obj->velocityZ * obj->velocityZ + obj->velocityY * obj->velocityY + obj->velocityX * obj->velocityX) *
				obj->mass * 0.5f;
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

/* ADDRESS: GOLDTL 0x005e9da0 */
/* ADDRESS: GOLD 0x005dcb20 */
/* ADDRESS: GOLDDETL 0x005ca8c0 */
/* ADDRESS: GOLDDE 0x005dc9d0 */
int d3_StepProjectileHeun(D3_PROJECTILE_ENTRY* obj)
{
	VECTOR4 pf;
	float step;
	VECTOR4 f;
	float inv;
	VECTOR4 q;
	VECTOR4 m;
	VECTOR4 t;
	VECTOR4 v;
	VECTOR4 d;
	float h;
	int remain;
	int n;
	int ox;
	int oy;
	int nx;
	int ny;
	int map;

	map = (*(int*) ((char*) &d3_SceneCtxData.d3_Universes + 0xb0));
	step = flt_9_81 * flt_inv_148;
	inv = flt_inv_148 / obj->mass;
	if (obj->state != 1) {
		return 0;
	}
	remain = gm_GameTicks - obj->lastTick;
	if (d3sm_3D2SuperMap((float*) map, &obj->positionX, &ox, &oy, &h) == 0) {
		obj->state = 3;
		obj->impactEnergy.s32 = 0;
		return 0;
	}
	f.x = (obj->dragArea * obj->windVelocityX * obj->windVelocityX) * (obj->windVelocityX > 0.0f ? 1.0f : -1.0f) *
		  flt_1_2 * d3_ProjectileTimeScale;
	f.x *= 0.5f;
	f.y = ((obj->windVelocityY > 0.0f ? 1.0f : -1.0f) * obj->dragArea * d3_ProjectileTimeScale * flt_1_2) *
		  obj->windVelocityY * obj->windVelocityY * 0.5f;
	f.z = (obj->dragArea * obj->windVelocityZ * obj->windVelocityZ) * (obj->windVelocityZ > 0.0f ? 1.0f : -1.0f) *
		  d3_ProjectileTimeScale * flt_1_2;
	f.z *= 0.5f;
	for (n = 0; n < remain; n++) {
		v.x = obj->velocityX;
		v.y = obj->velocityY;
		v.z = obj->velocityZ;
		q.x = ((v.x > 0.0f ? 1.0f : -1.0f) * obj->dragArea * d3_ProjectileTimeScale * flt_1_2) * v.x * v.x * 0.5f;
		q.y = ((v.y > 0.0f ? 1.0f : -1.0f) * obj->dragArea * d3_ProjectileTimeScale * flt_1_2) * v.y * v.y * 0.5f;
		q.z = ((v.z > 0.0f ? 1.0f : -1.0f) * obj->dragArea * d3_ProjectileTimeScale * flt_1_2) * v.z * v.z * 0.5f;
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
		q.x = ((v.x > 0.0f ? 1.0f : -1.0f) * obj->dragArea * d3_ProjectileTimeScale * flt_1_2) * v.x * v.x * 0.5f;
		q.y = ((v.y > 0.0f ? 1.0f : -1.0f) * obj->dragArea * d3_ProjectileTimeScale * flt_1_2) * v.y * v.y * 0.5f;
		q.z = (v.z > 0.0f ? 1.0f : -1.0f) * obj->dragArea * d3_ProjectileTimeScale * flt_1_2 * v.z * v.z * 0.5f;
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
		obj->lastTick++;
		obj->flightTicks.s32++;
		d.x = obj->velocityX * flt_inches_per_meter * flt_inv_148;
		d.y = obj->velocityY * flt_inches_per_meter * flt_inv_148;
		d.z = obj->velocityZ * flt_inches_per_meter * flt_inv_148;
		pf.x = d.x + pf.x;
		pf.y = d.y + pf.y;
		pf.z = d.z + pf.z;
		if (d3_TraceTerrainSegment((void*) map, (VECTOR3*) &obj->positionX, (VECTOR3*) &pf.x, ox, oy, &nx, &ny) != 0 &&
			obj->flightTicks.u32 > 0x32) {
			obj->state = 2;
			obj->positionX = pf.x;
			obj->positionY = pf.y;
			obj->positionZ = pf.z;
			obj->impactEnergy.f32 =
				(obj->velocityZ * obj->velocityZ + obj->velocityY * obj->velocityY + obj->velocityX * obj->velocityX) *
				obj->mass * 0.5f;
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

/* ADDRESS: GOLDDETL 0x005cadf0 */
/* ADDRESS: GOLDDE 0x005dcf00 */
int d3_TraceTerrainSegment(void* map, VECTOR3* from, VECTOR3* to, int gx, int gy, int* ox, int* oy)
{
	int cx;
	VECTOR4 d;
	VECTOR4 cur;
	int cy;
	float h;
	float t;
	float step;
	int dx;
	int dy;

	d3sm_3D2SuperMap((float*) map, (float*) to, ox, oy, &h);
	dx = abs(*ox - gx);
	dy = abs(*oy - gy);
	if (dx <= 1 && dy <= 1) {
		if (d3_TerrainTraceClearance + h > to->y) {
			return 1;
		}
		return 0;
	}
	step = 1.0f / (float) sqrt((float) (dy * dy) + dx * dx);
	d.x = to->x - from->x;
	d.y = to->y - from->y;
	d.z = to->z - from->z;
	cur.x = from->x;
	cur.y = from->y;
	cur.z = from->z;
	d.x *= step;
	d.y *= step;
	d.z *= step;
	t = 0.0f;
	do {
		cur.x = d.x + cur.x;
		cur.y = d.y + cur.y;
		cur.z = d.z + cur.z;
		d3sm_3D2SuperMap((float*) map, (float*) &cur, &cx, &cy, &h);
		if (d3_TerrainTraceClearance + h > cur.y) {
			to->x = cur.x;
			to->y = cur.y;
			to->z = cur.z;
			return 1;
		}
		t += step;
	} while (t < 1.0f);
	return 0;
}

/* ADDRESS: GOLDTL 0x005ea460 */
/* ADDRESS: GOLDDETL 0x005caf80 */
/* ADDRESS: GOLDDE 0x005dd090 */
float d3_ClampNormalizeFloat(float x)
{
	return MAX(MIN(x, flt_60_0), 0.0f) / flt_60_0;
}

/* ADDRESS: GOLDTL 0x005ea4d0 */
/* ADDRESS: GOLD 0x005dd250 */
/* ADDRESS: GOLDDETL 0x005caff0 */
/* ADDRESS: GOLDDE 0x005dd100 */
int gm_SolveBallisticTrajectory(
	float* origin,
	float* target,
	float* bounds,
	float* angle,
	float* bearing,
	float* speed,
	float* g,
	float* h,
	float* i
)
{
	float* velocity;
	float* direction;
	float vector[4];
	float horizontal[4];
	float distance;
	float height;
	float gravity;
	float dt;
	float da;
	float current_speed;
	float current_angle;
	float sn;
	float cs;
	float apex;
	float time;
	float delta;
	int sign;
	int count;

	velocity = g;
	direction = h;
	gravity = flt_9_81;
	dt = (float) ((float) (bounds[1] - bounds[0]) * 0.5f);
	da = (bounds[3] - bounds[2]) * 0.5f;
	sign = 0;
	vector[0] = target[0] - origin[0];
	vector[1] = target[1] - origin[1];
	vector[2] = target[2] - origin[2];
	horizontal[0] = vector[0];
	horizontal[1] = 0.0f;
	horizontal[2] = vector[2];
	distance = sqrt(vector[2] * vector[2] + vector[0] * vector[0]);
	vNormalize(vector);
	vNormalize(horizontal);
	*bearing = vGetYAngleBetween((int) d3_UnitAxisVectors, (int) vector);
	height = (float) fabs(target[1] - origin[1]) * flt_0_0254;
	distance *= flt_0_0254;
	if (origin[1] > target[1]) {
		sign = 1;
	}
	else if (origin[1] < target[1]) {
		sign = -1;
	}
	current_angle = bounds[3];
	current_speed = bounds[0];
	for (count = 0; count < 16; count++) {
		sn = sin(current_angle);
		cs = cos(current_angle);
		apex = sn * sn * current_speed * current_speed / (gravity + gravity);
		time = (1.0f / gravity) * sn * current_speed;
		if (sign == 1) {
			time += (float) sqrt((apex + height) * (1.0f / gravity) * 2.0f);
		}
		else if (sign == -1) {
			time += (float) sqrt((apex - height) * (1.0f / gravity) * 2.0f);
		}
		delta = time * cs * current_speed - distance;
		if (delta > 2.5f) {
			if (current_speed > bounds[0]) {
				current_speed -= dt;
				dt *= 0.5f;
			}
			else if (current_angle > bounds[2]) {
				current_angle -= da;
				da *= 0.5f;
			}
			else {
				return -1;
			}
		}
		else if (delta < -2.5f) {
			if (current_angle < bounds[3]) {
				current_angle += da;
				da *= 0.5f;
			}
			else if (current_speed < bounds[1]) {
				current_speed += dt;
				dt *= 0.5f;
			}
			else {
				return -1;
			}
		}
		else {
			*speed = current_speed;
			*angle = current_angle;
			velocity[0] = horizontal[0];
			velocity[1] = cs * horizontal[1] - sn * horizontal[2];
			velocity[2] = cs * horizontal[2] + sn * horizontal[1];
			direction[0] = d3_BasisUpX;
			direction[1] = cs * d3_BasisUpY - sn * d3_BasisUpZ;
			direction[2] = cs * d3_BasisUpZ + sn * d3_BasisUpY;
			i[0] = direction[2] * velocity[1] - h[1] * velocity[2];
			i[1] = velocity[2] * direction[0] - direction[2] * velocity[0];
			i[2] = h[1] * velocity[0] - velocity[1] * direction[0];
			return 0;
		}
	}
	return -1;
}
