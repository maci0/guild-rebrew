#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern int gm_CachedCannonActorId;
extern int gm_CachedCannonBuildingId;
extern int gm_CannonTrajectoryPtr;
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
extern float flt_7874_0;
extern unsigned char gm_ActiveTownIndex;

int gm_LookupSlot170ByKey(int);
void gm_GetArtilleryLimits(char*, int*, int*);
float gm_GetCannonPowerScale(char*);
int gm_SolveBallisticTrajectory(void*, void*, void*, void*, void*, void*, void*, void*, void*);
int __ftol(void);
float gm_CalcArtilleryVolleyCost(int, int, int);
int gm_CanFireCannonShot(char* obj, int a1, int a2, int a3, int* out1, int* out2);
int gm_SumQueryEntryValues(int, unsigned char);
int gm_RandomMod(int);

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

typedef struct {
	float values[5];
} CannonMassEntry;

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x494c10: addresses read from its body (D18) */
#define ADDR_665290 0x618178
#define ADDR_66528C 0x618174
#define ADDR_665288 0x618170
#define ADDR_7728A0 0x71bbc0
#else
extern float g_665290[];
#define ADDR_665290 ((char*) g_665290)
extern float g_66528c[];
#define ADDR_66528C ((char*) g_66528c)
extern float g_665288[];
#define ADDR_665288 ((char*) g_665288)
extern struct {
	int gm_CachedCannonBuildingId;
	char cannonVectorStorage[0x40];
	int gm_CannonTrajectoryPtr;
	int gm_CannonAmmoKind;
	int gm_CannonShotPower;
	int gm_CannonFxIndex;
	CannonMassEntry entry;
	int gm_CannonShotCost;
	int gm_CannonShotDamage;
} g_77284c;
#define ADDR_7728A0 (&g_77284c.entry)
#endif
/* ADDRESS: GOLDDETL 0x00494c10 */
/* ADDRESS: GOLDTL 0x004a6210 */
int gm_ComputeCannonShot(char* actor, char* building, int targetEnt)
{
	struct {
		int col;
		int row;
		union {
			float level;
			int cash;
		} value;
		float trajectory;
		struct {
			int cost;
			int amount;
		} res;
		float bounds[4];
		float range[2];
		float origin[4];
		float direction[4];
		float normal[4];
		float angle;
		float velocity[4];
		float other;
		CannonMassEntry entry;
		float target[4];
		int profile[8];
	} shot;

	float spread;
	int state;
	int off;

	int* p;

	gm_CachedCannonActorId = -1;
	gm_CachedCannonBuildingId = -1;
	p = (int*) gm_LookupSlot170ByKey(*(int*) (building + 1));
	if (p == 0) {
		return 0;
	}
	if (gm_GetCannonShotEndpoints(building, shot.origin, (char*) targetEnt, shot.target) != 0) {
		return 0;
	}
	gm_GetArtilleryLimits(building, &shot.row, &shot.col);
	shot.col = gm_RandomMod(shot.col + 1) & 0xffff;
	gm_ComputeCannonShotStats(shot.col, shot.profile);
	if (*(int*) (actor + 0x194) < shot.profile[1]) {
		return 0;
	}
	shot.value.level = gm_GetCannonPowerScale(building);
	shot.row = gm_RandomMod(shot.row + 1) & 0xffff;
	d3_CalcParticleSphereMass(flt_7874_0, *(float*) (shot.col * 0xc + ADDR_665290), shot.entry.values);
	off = shot.col * 0xc;
	d3_CalcSpeedRangeFromMass(
		*(float*) (off + ADDR_665288),
		shot.value.level * *(float*) (off + ADDR_66528C),
		(char*) shot.entry.values,
		shot.range
	);
	shot.bounds[0] = shot.range[0];
	shot.bounds[1] = shot.range[1];
	shot.bounds[2] = -0.2617994f;
	shot.bounds[3] = 0.7853982f;
	if (gm_SolveBallisticTrajectory(
			shot.origin,
			shot.target,
			shot.bounds,
			&shot.angle,
			&shot.other,
			&shot.trajectory,
			shot.velocity,
			shot.direction,
			shot.normal
		) != 0) {
		return 0;
	}
	state = ((shot.trajectory - shot.bounds[0]) * 100.0f / (shot.bounds[1] - shot.bounds[0]));
	spread = gm_CalcArtilleryVolleyCost(shot.col, state, shot.row + 1);
	if (spread > *(float*) (p + 2 + shot.row)) {
		return 0;
	}
	if (gm_CanFireCannonShot(actor, shot.col, state, shot.row + 1, &shot.res.amount, &shot.res.cost) == 0) {
		return 0;
	}
	shot.value.cash = gm_SumQueryEntryValues(*(int*) (actor + 0x178), gm_ActiveTownIndex);
	if ((int) (shot.value.cash * 0.25f) < shot.res.cost) {
		return 0;
	}
	gm_CannonOriginX = shot.origin[0];
	gm_CannonOriginY = shot.origin[1];
	gm_CannonOriginZ = shot.origin[2];
	gm_CannonShotVelocity[0] = shot.velocity[0];
	gm_CannonShotVelocityY = shot.velocity[1];
	gm_CannonShotVelocityZ = shot.velocity[2];
	gm_CannonShotDirection[0] = shot.direction[0];
	gm_CannonShotDirectionY = shot.direction[1];
	gm_CannonShotDirectionZ = shot.direction[2];
	gm_CannonSpreadAxisX = shot.normal[0];
	gm_CannonSpreadAxisY = shot.normal[1];
	gm_CannonSpreadAxisZ = shot.normal[2];
	gm_CachedCannonActorId = *(int*) (actor + 4);
#if defined(REBREW_GOLDDETL)
	gm_CachedCannonBuildingId = *(int*) (building + 1);
	gm_CannonShotDamage = shot.res.amount;
	gm_CannonShotCost = shot.res.cost;
	gm_CannonShotPower = state;
	gm_CannonTrajectoryPtr = *(int*) &shot.trajectory;
	gm_CannonAmmoKind = shot.row + 1;
	gm_CannonFxIndex = shot.col;
	*(CannonMassEntry*) ADDR_7728A0 = shot.entry;
#else
	g_77284c.gm_CachedCannonBuildingId = *(int*) (building + 1);
	g_77284c.gm_CannonShotDamage = shot.res.amount;
	g_77284c.gm_CannonShotCost = shot.res.cost;
	g_77284c.gm_CannonTrajectoryPtr = *(int*) &shot.trajectory;
	g_77284c.gm_CannonShotPower = state;
	g_77284c.gm_CannonAmmoKind = shot.row + 1;
	g_77284c.gm_CannonFxIndex = shot.col;
	*(CannonMassEntry*) ADDR_7728A0 = shot.entry;
#endif

	return 1;
}
