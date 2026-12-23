#include "Develop/DieGildeAddOn/game/cannon_shot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern const float gm_CannonShotParameters[5][3];
static const float flt_7874_0 = 7874.0f;

int d3_SpawnPhysicsParticle(char* o, float* pos, float* dir, float speed, float b, float a);
int gm_SendCannonVolleys(
	char* building,
	char* payer,
	float* firstPayload,
	float* secondPayload,
	float* thirdPayload,
	float priority,
	int healthDelta,
	unsigned int goldCost
);

typedef struct {
	float x;
	float y;
	float z;
} Vec3_4a6550;

typedef struct {
	float x;
	float y;
	float z;
	float w;
} Vec4_4a6550;

typedef struct {
	float base_speed;
	float powered_speed;
	float f08;
} FxRow_4a6550;

/* ADDRESS: GOLDTL 0x004a6550 */
/* ADDRESS: GOLD 0x004a6ae0 */
/* ADDRESS: GOLDDETL 0x00494f50 */
/* ADDRESS: GOLDDE 0x004a6ae0 */
int ai_FireCannonVolley(char* actor, char* cannon)
{
	char buf1[104];
	char buf2[104];
	char buf3[104];
	Vec4_4a6550 pos;
	Vec4_4a6550 delta;
	Vec4_4a6550 pos2;
	Vec3_4a6550 pos3;
	float ss[2];
	float speed;
	float bits;
	float factor;
	float tx;
	float ty;
	float tz;
	FxRow_4a6550* entry;
	int p2;
	int p1;

	if (gm_CachedCannonActorId != *(int*) (actor + 4) || gm_CannonShot.building_id != *(int*) (cannon + 1)) {
		return 0;
	}
	gm_CalcArtillerySpread(cannon, &ss[0], &ss[1]);
	factor = gm_GetCannonPowerScale(cannon);
	p2 = gm_CannonShot.damage;
	p1 = gm_CannonShot.cost;
	entry = &((FxRow_4a6550*) gm_CannonShotParameters)[gm_CannonShot.fx_index];
	bits = entry->f08;
	speed =
		(factor * entry->powered_speed - entry->base_speed) * ((float) gm_CannonShot.power * 0.01f) + entry->base_speed;
	if (gm_CannonShot.ammo_kind == 1) {
		pos.x = gm_CannonShotVelocity[0] * 50.0f;
		pos.y = gm_CannonShotVelocity[1] * 50.0f;
		pos.z = gm_CannonShotVelocity[2] * 50.0f;
		pos.x += gm_CannonOriginX;
		pos.y += gm_CannonOriginY;
		pos.z += gm_CannonOriginZ;
		d3_SpawnPhysicsParticle(buf1, &pos.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_PerturbParticleVelocity((float*) buf1, ss[0], &gm_CannonSpreadAxisX, ss[0], gm_CannonShotDirection, ss[1]);
		gm_SendCannonVolleys(
			cannon,
			actor,
			(float*) buf1,
			0,
			0,
			gm_CalcArtilleryVolleyCost(gm_CannonShot.fx_index, gm_CannonShot.power, 1),
			p2,
			p1
		);
		return 1;
	}
	if (gm_CannonShot.ammo_kind == 2) {
		pos.x = gm_CannonShotVelocity[0] * 40.0f + gm_CannonOriginX;
		pos.y = gm_CannonShotVelocity[1] * 40.0f + gm_CannonOriginY;
		pos.z = gm_CannonShotVelocity[2] * 40.0f + gm_CannonOriginZ;
		pos2.x = gm_CannonShotVelocity[0] * 40.0f + gm_CannonOriginX;
		pos2.y = gm_CannonShotVelocity[1] * 40.0f + gm_CannonOriginY;
		pos2.z = gm_CannonShotVelocity[2] * 40.0f + gm_CannonOriginZ;
		delta.x = gm_CannonSpreadAxisX * 5.0f;
		delta.y = gm_CannonSpreadAxisY * 5.0f;
		delta.z = gm_CannonSpreadAxisZ * 5.0f;
		pos.x += delta.x;
		pos.y += delta.y;
		pos.z += delta.z;
		delta.x = gm_CannonSpreadAxisX * -5.0f;
		delta.y = gm_CannonSpreadAxisY * -5.0f;
		pos2.y += delta.y;
		pos2.x += delta.x;
		delta.z = gm_CannonSpreadAxisZ * -5.0f;
		pos2.z += delta.z;
		d3_SpawnPhysicsParticle(buf2, &pos.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_SpawnPhysicsParticle(buf1, &pos2.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_PerturbParticleVelocity((float*) buf2, ss[0], &gm_CannonSpreadAxisX, ss[0], gm_CannonShotDirection, ss[1]);
		d3_PerturbParticleVelocity((float*) buf1, ss[0], &gm_CannonSpreadAxisX, ss[0], gm_CannonShotDirection, ss[1]);
		gm_SendCannonVolleys(
			cannon,
			actor,
			(float*) buf2,
			(float*) buf1,
			0,
			gm_CalcArtilleryVolleyCost(gm_CannonShot.fx_index, gm_CannonShot.power, 2),
			p2,
			p1
		);
		return 1;
	}
	if (gm_CannonShot.ammo_kind == 3) {
		Vec4_4a6550 delta;
		tx = gm_CannonShotVelocity[0] * 40.0f;
		ty = gm_CannonShotVelocity[1] * 40.0f;
		tz = gm_CannonShotVelocity[2] * 40.0f;
		pos3.x = tx + gm_CannonOriginX;
		pos3.y = ty + gm_CannonOriginY;
		pos3.z = tz + gm_CannonOriginZ;
		pos2.x = tx + gm_CannonOriginX;
		pos2.y = ty + gm_CannonOriginY;
		pos2.z = tz + gm_CannonOriginZ;
		pos.x = tx + gm_CannonOriginX;
		pos.y = ty + gm_CannonOriginY;
		pos.z = tz + gm_CannonOriginZ;
		delta.x = gm_CannonShotDirection[0] * 5.0f;
		delta.y = gm_CannonShotDirection[1] * 5.0f;
		delta.z = gm_CannonShotDirection[2] * 5.0f;
		pos.x += delta.x;
		pos.y += delta.y;
		pos.z += delta.z;
		delta.x = gm_CannonShotDirection[0] * -3.0f;
		delta.y = gm_CannonShotDirection[1] * -3.0f;
		delta.z = gm_CannonShotDirection[2] * -3.0f;
		pos3.x += delta.x;
		pos3.y += delta.y;
		pos3.z += delta.z;
		pos2.x += delta.x;
		pos2.y += delta.y;
		pos2.z += delta.z;
		delta.x = gm_CannonSpreadAxisX * 5.0f;
		delta.y = gm_CannonSpreadAxisY * 5.0f;
		delta.z = gm_CannonSpreadAxisZ * 5.0f;
		pos3.x += delta.x;
		pos3.y += delta.y;
		pos3.z += delta.z;
		delta.x = gm_CannonSpreadAxisX * -5.0f;
		delta.y = gm_CannonSpreadAxisY * -5.0f;
		delta.z = gm_CannonSpreadAxisZ * -5.0f;
		pos2.x += delta.x;
		pos2.y += delta.y;
		pos2.z += delta.z;
		d3_SpawnPhysicsParticle(buf3, &pos3.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_SpawnPhysicsParticle(buf1, &pos2.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_SpawnPhysicsParticle(buf2, &pos.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_PerturbParticleVelocity((float*) buf3, ss[0], &gm_CannonSpreadAxisX, ss[0], gm_CannonShotDirection, ss[1]);
		d3_PerturbParticleVelocity((float*) buf1, ss[0], &gm_CannonSpreadAxisX, ss[0], gm_CannonShotDirection, ss[1]);
		d3_PerturbParticleVelocity((float*) buf2, ss[0], &gm_CannonSpreadAxisX, ss[0], gm_CannonShotDirection, ss[1]);
		gm_SendCannonVolleys(
			cannon,
			actor,
			(float*) buf3,
			(float*) buf1,
			(float*) buf2,
			gm_CalcArtilleryVolleyCost(gm_CannonShot.fx_index, gm_CannonShot.power, 3),
			p2,
			p1
		);
		return 1;
	}
	return 0;
}
