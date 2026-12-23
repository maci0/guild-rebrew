#include "Develop/Units/d3/d3_object.h"
extern float gm_CannonShotVelocityY;
extern float gm_CannonShotVelocityZ;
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

__inline static void v_scale(float* o, float* v, float f)
{
	o[0] = v[0] * f;
	o[1] = v[1] * f;
	o[2] = v[2] * f;
}

__inline static void v_add(float* o, float* a, float* b)
{
	o[0] = a[0] + b[0];
	o[1] = a[1] + b[1];
	o[2] = a[2] + b[2];
}

/* ADDRESS: GOLDTL 0x004a6550 */
/* ADDRESS: GOLD 0x004a6ae0 */
/* ADDRESS: GOLDDETL 0x00494f50 */
/* ADDRESS: GOLDDE 0x004a6ae0 */
int ai_FireCannonVolley(char* actor, char* cannon)
{
	char buf1[104];
	char buf2[104];
	char buf3[104];
	float spread;
	float scale;
	float speed;
	float bits;
	float factor;
	FxRow_4a6550* entry;
	int p2;
	int p1;

	if (gm_CachedCannonActorId != *(int*) (actor + 4) || gm_CachedCannonBuildingId != *(int*) (cannon + 1)) {
		return 0;
	}
	gm_CalcArtillerySpread(cannon, &spread, &scale);
	factor = gm_GetCannonPowerScale(cannon);
	p2 = gm_CannonShotDamage;
	p1 = gm_CannonShotCost;
	entry = &((FxRow_4a6550*) ADDR_665288)[gm_CannonFxIndex];
	bits = entry->f08;
	speed =
		(factor * entry->powered_speed - entry->base_speed) * ((float) gm_CannonShotPower * 0.01f) + entry->base_speed;
	if (gm_CannonAmmoKind == 1) {
		Vec4_4a6550 pos;

		pos.x = gm_CannonShotVelocity[0] * 50.0f;
		pos.y = gm_CannonShotVelocity[1] * 50.0f;
		pos.z = gm_CannonShotVelocity[2] * 50.0f;
		v_add(&pos.x, &pos.x, &gm_CannonOriginX);
		d3_SpawnPhysicsParticle(buf1, &pos.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_PerturbParticleVelocity((float*) buf1, spread, (float*) ADDR_772870, spread, gm_CannonShotDirection, scale);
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
		Vec4_4a6550 pos;
		Vec4_4a6550 pos2;

		{
			Vec4_4a6550 step;
			float* s = &step.x;
			float* v = gm_CannonShotVelocity;

			/* y directly, x and z through the pointers: this gives the original's operand order in y and z below */
			s[0] = v[0] * 40.0f;
			step.y = gm_CannonShotVelocity[1] * 40.0f;
			s[2] = v[2] * 40.0f;
			v_add(&pos.x, &step.x, &gm_CannonOriginX);
			v_add(&pos2.x, &step.x, &gm_CannonOriginX);
		}
		{
			Vec4_4a6550 delta;

			v_scale(&delta.x, &gm_CannonSpreadAxisX, 5.0f);
			v_add(&pos.x, &pos.x, &delta.x);
		}
		{
			Vec4_4a6550 delta;

			v_scale(&delta.x, &gm_CannonSpreadAxisX, -5.0f);
			v_add(&pos2.x, &pos2.x, &delta.x);
		}
		d3_SpawnPhysicsParticle(buf2, &pos.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_SpawnPhysicsParticle(buf1, &pos2.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_PerturbParticleVelocity((float*) buf2, spread, (float*) ADDR_772870, spread, gm_CannonShotDirection, scale);
		d3_PerturbParticleVelocity((float*) buf1, spread, (float*) ADDR_772870, spread, gm_CannonShotDirection, scale);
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
		Vec4_4a6550 pos;
		Vec4_4a6550 pos2;
		Vec4_4a6550 pos3;

		{
			Vec4_4a6550 step;

			v_scale(&step.x, gm_CannonShotVelocity, 40.0f);
			v_add(&pos3.x, &step.x, &gm_CannonOriginX);
			v_add(&pos2.x, &step.x, &gm_CannonOriginX);
			v_add(&pos.x, &step.x, &gm_CannonOriginX);
		}
		{
			Vec4_4a6550 delta;

			v_scale(&delta.x, gm_CannonShotDirection, 5.0f);
			v_add(&pos.x, &pos.x, &delta.x);
		}
		{
			Vec4_4a6550 delta;

			v_scale(&delta.x, gm_CannonShotDirection, -3.0f);
			v_add(&pos3.x, &pos3.x, &delta.x);
			v_add(&pos2.x, &pos2.x, &delta.x);
		}
		{
			Vec4_4a6550 delta;

			v_scale(&delta.x, &gm_CannonSpreadAxisX, 5.0f);
			v_add(&pos3.x, &pos3.x, &delta.x);
		}
		{
			Vec4_4a6550 delta;

			v_scale(&delta.x, &gm_CannonSpreadAxisX, -5.0f);
			v_add(&pos2.x, &pos2.x, &delta.x);
		}
		d3_SpawnPhysicsParticle(buf3, &pos3.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_SpawnPhysicsParticle(buf1, &pos2.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_SpawnPhysicsParticle(buf2, &pos.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_PerturbParticleVelocity((float*) buf3, spread, (float*) ADDR_772870, spread, gm_CannonShotDirection, scale);
		d3_PerturbParticleVelocity((float*) buf1, spread, (float*) ADDR_772870, spread, gm_CannonShotDirection, scale);
		d3_PerturbParticleVelocity((float*) buf2, spread, (float*) ADDR_772870, spread, gm_CannonShotDirection, scale);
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
