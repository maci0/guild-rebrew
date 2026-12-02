extern int g_772848;
extern int g_77284c;
extern int g_772894;
extern int g_772898;
extern int g_77289c;
extern int g_7728b4;
extern int g_7728b8;
extern float g_772850;
extern float g_772854;
extern float g_772858;
extern float g_772860;
extern float g_772864;
extern float g_772868;
extern float g_772870;
extern float g_772874;
extern float g_772878;
extern float g_772880;
extern float g_772884;
extern float g_772888;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float g_662914;
extern float g_66444c;
extern float g_664450;
extern float g_6660f4;

void __cdecl gm_CalcArtillerySpread(char* p, float* o1, float* o2);
float __cdecl gm_GetCannonPowerScale(char* p);
int __cdecl d3_SpawnPhysicsParticle(char* o, float* pos, float* dir, float speed, float b, float a);
int __cdecl d3_PerturbParticleVelocity(float* p, float spread, float* dir, float lift, float* up, float scale);
float __cdecl gm_CalcArtilleryVolleyCost(int level, int percent, int count);
int __cdecl gm_SendCannonVolleys(char* a0, char* a1, float* a2, float* a3, float* a4, float a5, int a6, unsigned int a7);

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
	float f00;
	float f04;
	float f08;
} FxRow_4a6550;

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x494f50: addresses read from its body (D18) */
#define ADDR_665288 0x618170
#define ADDR_772860 0x71bb80
#define ADDR_772880 0x71bba0
#define ADDR_772870 0x71bb90
#else
#define ADDR_665288 0x665288
#define ADDR_772860 0x772860
#define ADDR_772880 0x772880
#define ADDR_772870 0x772870
#endif
/* ADDRESS: GOLDTL 0x004a6550 */
/* ADDRESS: GOLDDE 0x00494f50 */
int __cdecl ai_FireCannonVolley(char* actor, char* cannon)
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
	int kind;

	if (g_772848 != *(int*) (actor + 4) || g_77284c != *(int*) (cannon + 1)) {
		return 0;
	}
	gm_CalcArtillerySpread(cannon, &ss[0], &ss[1]);
	factor = gm_GetCannonPowerScale(cannon);
	p2 = g_7728b8;
	p1 = g_7728b4;
	entry = &((FxRow_4a6550*) ADDR_665288)[g_77289c];
	bits = entry->f08;
	speed = (factor * entry->f04 - entry->f00)
		* ((float) g_772898 * 0.01f) + entry->f00;
	kind = g_772894;
	if (kind == 1) {
		pos.x = g_662914 * g_772860;
		pos.y = g_662914 * g_772864;
		pos.z = g_662914 * g_772868;
		pos.x += g_772850;
		pos.y += g_772854;
		pos.z += g_772858;
		d3_SpawnPhysicsParticle(buf1, &pos.x, (float*) ADDR_772860, speed,
			bits, g_6660f4);
		d3_PerturbParticleVelocity((float*) buf1, ss[0], (float*) ADDR_772870, ss[0],
			(float*) ADDR_772880, ss[1]);
		gm_SendCannonVolleys(cannon, actor, (float*) buf1, 0, 0,
			gm_CalcArtilleryVolleyCost(g_77289c, g_772898, 1), p2, (unsigned int) p1);
		return 1;
	}
	if (kind == 2) {
		tx = g_662c98 * g_772860;
		ty = g_662c98 * g_772864;
		tz = g_662c98 * g_772868;
		tx += g_772850;
		ty += g_772854;
		tz += g_772858;
		pos.x = tx;
		pos.y = ty;
		pos.z = tz;
		pos2.x = tx;
		pos2.y = ty;
		pos2.z = tz;
		pos.x += 5.0f * g_772870;
		pos.y += 5.0f * g_772874;
		pos.z += 5.0f * g_772878;
		pos2.x += g_664450 * g_772870;
		pos2.y += g_664450 * g_772874;
		pos2.z += g_664450 * g_772878;
		d3_SpawnPhysicsParticle(buf2, &pos.x, (float*) ADDR_772860, speed,
			bits, g_6660f4);
		d3_SpawnPhysicsParticle(buf1, &pos2.x, (float*) ADDR_772860, speed,
			bits, g_6660f4);
		d3_PerturbParticleVelocity((float*) buf2, ss[0], (float*) ADDR_772870, ss[0],
			(float*) ADDR_772880, ss[1]);
		d3_PerturbParticleVelocity((float*) buf1, ss[0], (float*) ADDR_772870, ss[0],
			(float*) ADDR_772880, ss[1]);
		gm_SendCannonVolleys(cannon, actor, (float*) buf2, (float*) buf1, 0,
			gm_CalcArtilleryVolleyCost(g_77289c, g_772898, 2), p2, (unsigned int) p1);
		return 1;
	}
	if (kind == 3) {
		tx = g_662c98 * g_772860;
		ty = g_662c98 * g_772864;
		tz = g_662c98 * g_772868;
		tx += g_772850;
		ty += g_772854;
		tz += g_772858;
		pos3.x = tx;
		pos3.y = ty;
		pos3.z = tz;
		pos2.x = tx;
		pos2.y = ty;
		pos2.z = tz;
		pos.x = tx;
		pos.y = ty;
		pos.z = tz;
		pos.x += 5.0f * g_772880;
		pos.y += 5.0f * g_772884;
		pos.z += 5.0f * g_772888;
		delta.x = g_66444c * g_772880;
		delta.y = g_66444c * g_772884;
		delta.z = g_66444c * g_772888;
		pos3.x += delta.x;
		pos3.y += delta.y;
		pos3.z += delta.z;
		pos2.x += delta.x;
		pos2.y += delta.y;
		pos2.z += delta.z;
		pos3.x += 5.0f * g_772870;
		pos3.y += 5.0f * g_772874;
		pos3.z += 5.0f * g_772878;
		pos2.x += g_664450 * g_772870;
		pos2.y += g_664450 * g_772874;
		pos2.z += g_664450 * g_772878;
		d3_SpawnPhysicsParticle(buf3, &pos3.x, (float*) ADDR_772860, speed,
			bits, g_6660f4);
		d3_SpawnPhysicsParticle(buf1, &pos2.x, (float*) ADDR_772860, speed,
			bits, g_6660f4);
		d3_SpawnPhysicsParticle(buf2, &pos.x, (float*) ADDR_772860, speed,
			bits, g_6660f4);
		d3_PerturbParticleVelocity((float*) buf3, ss[0], (float*) ADDR_772870, ss[0],
			(float*) ADDR_772880, ss[1]);
		d3_PerturbParticleVelocity((float*) buf1, ss[0], (float*) ADDR_772870, ss[0],
			(float*) ADDR_772880, ss[1]);
		d3_PerturbParticleVelocity((float*) buf2, ss[0], (float*) ADDR_772870, ss[0],
			(float*) ADDR_772880, ss[1]);
		gm_SendCannonVolleys(cannon, actor, (float*) buf3, (float*) buf1, (float*) buf2,
			gm_CalcArtilleryVolleyCost(g_77289c, g_772898, 3), p2, (unsigned int) p1);
		return 1;
	}
	return 0;
}
