#include "Develop/Units/d3/d3_object.h"
#include <string.h>
#pragma intrinsic(memcpy)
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
extern float g_772864;
extern float g_772868;
extern float gm_CannonSpreadAxisX;
extern float gm_CannonSpreadAxisY;
extern float gm_CannonSpreadAxisZ;
extern float g_772884;
extern float g_772888;
extern float flt_7874_0;
extern unsigned char gm_ActiveTownIndex;

int __cdecl gm_LookupSlot170ByKey(int);
void __cdecl gm_GetArtilleryLimits(char*, int*, int*);
float __cdecl gm_GetCannonPowerScale(char*);
int __cdecl gm_SolveBallisticTrajectory(void*, void*, void*, void*, void*, void*, void*, void*, void*);
int __cdecl _ftol(void);
float __cdecl gm_CalcArtilleryVolleyCost(int, int, int);
int __cdecl gm_CanFireCannonShot(int, int, int, int, void*, void*);
int __cdecl gm_SumQueryEntryValues(int, unsigned char);
int __cdecl gm_RandomMod(int);

extern float flt_100_0;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x494c10: addresses read from its body (D18) */
#define ADDR_665290 0x618178
#define ADDR_66528C 0x618174
#define ADDR_665288 0x618170
#define ADDR_7728A0 0x71bbc0
#else
#define ADDR_665290 0x665290
#define ADDR_66528C 0x66528c
#define ADDR_665288 0x665288
#define ADDR_7728A0 0x7728a0
#endif
/* ADDRESS: GOLDTL 0x004a6210 */
/* ADDRESS: GOLDDE 0x00494c10 */
int __cdecl gm_ComputeCannonShot(char* actor, char* building, int targetEnt)
{
	int col;
	int row;
	union { float level; int cash; } value;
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
	float entry[5];
	float target[4];
	int profile[8];
	float spread;
	int state;
	int off;

	int* p;


	gm_CachedCannonActorId = -1;
	gm_CachedCannonBuildingId = -1;
	p = (int*) gm_LookupSlot170ByKey(*(int*) (building + 1));
	if (p == 0) return 0;
	if (gm_GetCannonShotEndpoints(building, origin, targetEnt, target) != 0) return 0;
	gm_GetArtilleryLimits(building, &row, &col);
	col = gm_RandomMod(col + 1) & 0xffff;
	gm_ComputeCannonShotStats(col, profile);
	if (*(int*) (actor + 0x194) < profile[1]) return 0;
	value.level = gm_GetCannonPowerScale(building);
	row = gm_RandomMod(row + 1) & 0xffff;
	d3_CalcParticleSphereMass(flt_7874_0, *(float*) (col * 0xc + ADDR_665290), entry);
	off = col * 0xc;
	d3_CalcSpeedRangeFromMass(*(float*) (off + ADDR_665288),
		value.level * *(float*) (off + ADDR_66528C), (char*) entry, range);
	bounds[0] = range[0];
	bounds[1] = range[1];
	bounds[2] = -0.2617994f;
	bounds[3] = 0.7853982f;
	if (gm_SolveBallisticTrajectory(origin, target, bounds, &angle, &other, &trajectory,
		velocity, direction, normal) != 0) return 0;
	state = ((trajectory - bounds[0]) * 100.0f / (bounds[1] - bounds[0]));
	spread = gm_CalcArtilleryVolleyCost(col, state, row + 1);
	if (spread > *(float*) (p + 2 + row)) return 0;
	if (gm_CanFireCannonShot((int) actor, col, state, row + 1, &res.amount, &res.cost) == 0) return 0;
	value.cash = gm_SumQueryEntryValues(*(int*) (actor + 0x178), gm_ActiveTownIndex);
	if ((int) (value.cash * 0.25f) < res.cost) return 0;
	gm_CannonOriginX = origin[0];
	gm_CannonOriginY = origin[1];
	gm_CannonOriginZ = origin[2];
	gm_CannonShotVelocity[0] = velocity[0];
	g_772864 = velocity[1];
	g_772868 = velocity[2];
	gm_CannonShotDirection[0] = direction[0];
	g_772884 = direction[1];
	g_772888 = direction[2];
	gm_CannonSpreadAxisX = normal[0];
	gm_CannonSpreadAxisY = normal[1];
	gm_CannonSpreadAxisZ = normal[2];
	gm_CachedCannonActorId = *(int*) (actor + 4);
	gm_CachedCannonBuildingId = *(int*) (building + 1);
	gm_CannonShotDamage = res.amount;
	gm_CannonShotCost = res.cost;
	gm_CannonAmmoKind = row + 1;
	gm_CannonTrajectoryPtr = *(int*) &trajectory;
	gm_CannonShotPower = state;
	gm_CannonFxIndex = col;
	memcpy((void*) ADDR_7728A0, entry, sizeof(entry));

	return 1;
}
