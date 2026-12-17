#include "Develop/Units/d3/d3_object.h"
extern int gm_CachedCannonActorId;
extern int gm_CachedCannonBuildingId;
extern int gm_CannonAmmoKind;
extern int gm_CannonShotPower;
extern int gm_CannonFxIndex;
extern int gm_CannonShotCost;
extern int gm_CannonShotDamage;
extern float gm_CannonOriginX;
extern float gm_CannonOriginY;
extern float gm_CannonOriginZ;
extern float gm_CannonShotVelocityY;
extern float gm_CannonShotVelocityZ;
extern float gm_CannonSpreadAxisX;
extern float gm_CannonSpreadAxisY;
extern float gm_CannonSpreadAxisZ;
extern float gm_CannonShotDirectionY;
extern float gm_CannonShotDirectionZ;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_50_0;
extern float flt_neg_3_0;
extern float flt_neg_5_0;
extern float flt_7874_0;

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

#define ADDR_772870 ((int) &gm_CannonSpreadAxisX)
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x494f50: addresses read from its body (D18) */
#define ADDR_665288 0x618170
#else
#define ADDR_665288 0x665288
#endif
/* ADDRESS: GOLDTL 0x004a6550 */
/* ADDRESS: GOLD 0x004a6ae0 */
/* ADDRESS: GOLDDETL 0x00494f50 */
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

	if (gm_CachedCannonActorId != *(int*) (actor + 4) || gm_CachedCannonBuildingId != *(int*) (cannon + 1)) {
		return 0;
	}
	gm_CalcArtillerySpread(cannon, &ss[0], &ss[1]);
	factor = gm_GetCannonPowerScale(cannon);
	p2 = gm_CannonShotDamage;
	p1 = gm_CannonShotCost;
	entry = &((FxRow_4a6550*) ADDR_665288)[gm_CannonFxIndex];
	bits = entry->f08;
	speed =
		(factor * entry->powered_speed - entry->base_speed) * ((float) gm_CannonShotPower * 0.01f) + entry->base_speed;
	if (gm_CannonAmmoKind == 1) {
		pos.x = flt_50_0 * gm_CannonShotVelocity[0];
		pos.y = gm_CannonShotVelocityY * flt_50_0;
		pos.z = gm_CannonShotVelocityZ * flt_50_0;
		pos.x += gm_CannonOriginX;
		pos.y += gm_CannonOriginY;
		pos.z += gm_CannonOriginZ;
		d3_SpawnPhysicsParticle(buf1, &pos.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_PerturbParticleVelocity((float*) buf1, ss[0], (float*) ADDR_772870, ss[0], gm_CannonShotDirection, ss[1]);
		gm_SendCannonVolleys(
			cannon,
			actor,
			(float*) buf1,
			0,
			0,
			gm_CalcArtilleryVolleyCost(gm_CannonFxIndex, gm_CannonShotPower, 1),
			p2,
			p1
		);
		return 1;
	}
	if (gm_CannonAmmoKind == 2) {
		pos.x = flt_40_0 * gm_CannonShotVelocity[0] + gm_CannonOriginX;
		pos.y = flt_40_0 * gm_CannonShotVelocityY + gm_CannonOriginY;
		pos.z = flt_40_0 * gm_CannonShotVelocityZ + gm_CannonOriginZ;
		pos2.x = flt_40_0 * gm_CannonShotVelocity[0] + gm_CannonOriginX;
		pos2.y = flt_40_0 * gm_CannonShotVelocityY + gm_CannonOriginY;
		pos2.z = flt_40_0 * gm_CannonShotVelocityZ + gm_CannonOriginZ;
		delta.x = gm_CannonSpreadAxisX * flt_5_0;
		delta.y = gm_CannonSpreadAxisY * flt_5_0;
		delta.z = gm_CannonSpreadAxisZ * flt_5_0;
		pos.x += delta.x;
		pos.y += delta.y;
		pos.z += delta.z;
		delta.x = flt_neg_5_0 * gm_CannonSpreadAxisX;
		delta.y = flt_neg_5_0 * gm_CannonSpreadAxisY;
		pos2.y += delta.y;
		pos2.x += delta.x;
		delta.z = flt_neg_5_0 * gm_CannonSpreadAxisZ;
		pos2.z += delta.z;
		d3_SpawnPhysicsParticle(buf2, &pos.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_SpawnPhysicsParticle(buf1, &pos2.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_PerturbParticleVelocity((float*) buf2, ss[0], (float*) ADDR_772870, ss[0], gm_CannonShotDirection, ss[1]);
		d3_PerturbParticleVelocity((float*) buf1, ss[0], (float*) ADDR_772870, ss[0], gm_CannonShotDirection, ss[1]);
		gm_SendCannonVolleys(
			cannon,
			actor,
			(float*) buf2,
			(float*) buf1,
			0,
			gm_CalcArtilleryVolleyCost(gm_CannonFxIndex, gm_CannonShotPower, 2),
			p2,
			p1
		);
		return 1;
	}
	if (gm_CannonAmmoKind == 3) {
		tx = flt_40_0 * gm_CannonShotVelocity[0];
		ty = flt_40_0 * gm_CannonShotVelocityY;
		tz = flt_40_0 * gm_CannonShotVelocityZ;
		pos3.x = tx + gm_CannonOriginX;
		pos3.y = ty + gm_CannonOriginY;
		pos3.z = tz + gm_CannonOriginZ;
		pos2.x = tx + gm_CannonOriginX;
		pos2.y = ty + gm_CannonOriginY;
		pos2.z = tz + gm_CannonOriginZ;
		pos.x = tx + gm_CannonOriginX;
		pos.y = ty + gm_CannonOriginY;
		pos.z = tz + gm_CannonOriginZ;
		delta.x = gm_CannonShotDirection[0] * flt_5_0;
		delta.y = gm_CannonShotDirectionY * flt_5_0;
		delta.z = gm_CannonShotDirectionZ * flt_5_0;
		pos.x += delta.x;
		pos.y += delta.y;
		pos.z += delta.z;
		delta.x = flt_neg_3_0 * gm_CannonShotDirection[0];
		delta.y = flt_neg_3_0 * gm_CannonShotDirectionY;
		delta.z = flt_neg_3_0 * gm_CannonShotDirectionZ;
		pos3.x += delta.x;
		pos3.y += delta.y;
		pos3.z += delta.z;
		pos2.x += delta.x;
		pos2.y += delta.y;
		pos2.z += delta.z;
		delta.x = flt_5_0 * gm_CannonSpreadAxisX;
		delta.y = flt_5_0 * gm_CannonSpreadAxisY;
		delta.z = flt_5_0 * gm_CannonSpreadAxisZ;
		pos3.x += delta.x;
		pos3.y += delta.y;
		pos3.z += delta.z;
		delta.x = flt_neg_5_0 * gm_CannonSpreadAxisX;
		delta.y = flt_neg_5_0 * gm_CannonSpreadAxisY;
		delta.z = flt_neg_5_0 * gm_CannonSpreadAxisZ;
		pos2.x += delta.x;
		pos2.y += delta.y;
		pos2.z += delta.z;
		d3_SpawnPhysicsParticle(buf3, &pos3.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_SpawnPhysicsParticle(buf1, &pos2.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_SpawnPhysicsParticle(buf2, &pos.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_PerturbParticleVelocity((float*) buf3, ss[0], (float*) ADDR_772870, ss[0], gm_CannonShotDirection, ss[1]);
		d3_PerturbParticleVelocity((float*) buf1, ss[0], (float*) ADDR_772870, ss[0], gm_CannonShotDirection, ss[1]);
		d3_PerturbParticleVelocity((float*) buf2, ss[0], (float*) ADDR_772870, ss[0], gm_CannonShotDirection, ss[1]);
		gm_SendCannonVolleys(
			cannon,
			actor,
			(float*) buf3,
			(float*) buf1,
			(float*) buf2,
			gm_CalcArtilleryVolleyCost(gm_CannonFxIndex, gm_CannonShotPower, 3),
			p2,
			p1
		);
		return 1;
	}
	return 0;
}
