typedef struct {
	float f00, f04, f08;
} CANNON_ROW_588AA0;
#define CANNON_PARAMETER_TABLE ((int) gm_CannonShotParameters)
typedef struct {
	float x;
	float y;
	float z;
} Vec3;

typedef struct {
	float x;
	float y;
	float z;
	float w;
} Vec4;

/* 0x68 bytes; layout shared with d3_SpawnPhysicsParticle's particle record. */
typedef struct {
	Vec4 cur;    /* 0x00 */
	Vec4 start;  /* 0x10 */
	Vec3 pos;    /* 0x20 */
	float pad2c; /* 0x2c */
	Vec3 origin; /* 0x30 */
	float pad3c; /* 0x3c */
	Vec4 color;  /* 0x40 */
	float area;  /* 0x50 */
	float mass;  /* 0x54 */
	int pad58;   /* 0x58 */
	int active;  /* 0x5c */
	int time;    /* 0x60 */
	int age;     /* 0x64 */
} Particle;

/* Client object that drives one cannon explosion. */
typedef struct {
	Vec3 pos; /* 0x00 */
	float pad0c[6];
	Vec3 dir1; /* 0x24 */
	float pad30;
	Vec3 dir2; /* 0x34 */
	float pad40;
	Vec3 dir3; /* 0x44 */
	float pad50[15];
	int frame0; /* 0x8c */
	int frame1; /* 0x90 */
	int frame2; /* 0x94 */
	float pad98[2];
	int mode; /* 0xa0 */
	float pada4[3];
	int slot0; /* 0xb0 */
	int slot1; /* 0xb4 */
} Emitter;

#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
extern const float gm_CannonShotParameters[5][3];

int d2_GetControlValue(int slot);
int gm_CanFireCannonShot(char* a0, int a1, int a2, int a3, int* o1, int* o2);
int gm_SendCannonVolleys(
	char* a0,
	char* a1,
	unsigned int* a2,
	unsigned int* a3,
	unsigned int* a4,
	float a5,
	int a6,
	unsigned int a7
);
int d3_SpawnPhysicsParticle(Particle* o, Vec3* pos, Vec3* dir, float speed, float b, float a);
int main_RunFrameLoop(int handler_fn, int flags);
int evt_LoadGfxScript(const char* name);
int evt_CallScriptFunction(int h, int a, int b, int c, int d, int e);
int sb_PlayPrioritizedVoice(char* bank, const char* name, int prio, int loop, int pan, int vol, int a);

static const float flt_7874_0 = 7874.0f;

#define VEC_SCALE(out, v, scale)                                                                                       \
	(out).x = (v).x * (scale);                                                                                         \
	(out).y = (v).y * (scale);                                                                                         \
	(out).z = (v).z * (scale)

#define VEC_ADD(out, a, b)                                                                                             \
	(out).x = (a).x + (b).x;                                                                                           \
	(out).y = (a).y + (b).y;                                                                                           \
	(out).z = (a).z + (b).z

/* ADDRESS: GOLDTL 0x00588aa0 */
/* ADDRESS: GOLDDETL 0x0056e760 */
/* ADDRESS: GOLDDE 0x00580160 */
void d2_FireKanone(Emitter* emitter, char* building)
{
	CANNON_ROW_588AA0* row;
	Particle p0;
	Particle p1;
	Particle p2;
	Vec4 dir1;
	Vec4 dir2;
	Vec4 dir3;
	float spread;
	float scale;
	float k;
	float speed;
	float b;
	int slot0;
	int slot1;
	int o1;
	int o2;
	int h;
	int script_right;
	int script_left;
	int script_top;
	int barrels;
	int right_x;
	int right_y;
	int right_z;
	int left_x;
	int left_y;
	int left_z;
	int top_x;
	int top_y;
	int top_z;

	right_x = 0;
	right_y = 0;
	right_z = 0;
	left_x = 0;
	left_y = 0;
	left_z = 0;
	top_x = 0;
	top_y = 0;
	top_z = 0;
	slot0 = d2_GetControlValue(emitter->slot0);
	slot1 = d2_GetControlValue(emitter->slot1);
	if (!gm_CanFireCannonShot(
			(char*) (gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c),
			slot0,
			slot1,
			emitter->mode + 1,
			&o1,
			&o2
		)) {
		return;
	}
	gm_CalcArtillerySpread(building, &spread, &scale);
	k = gm_GetCannonPowerScale(building);
	row = (CANNON_ROW_588AA0*) CANNON_PARAMETER_TABLE + slot0;
	speed = (k * row->f04 - row->f00) * ((float) slot1 * 0.01f) + row->f00;
	b = row->f08;
	d2_ResetKanoneHitTable();
	dir1.x = emitter->dir1.x;
	dir1.y = emitter->dir1.y;
	dir1.z = emitter->dir1.z;
	dir2.x = emitter->dir2.x;
	dir2.y = emitter->dir2.y;
	dir2.z = emitter->dir2.z;
	dir3.x = emitter->dir3.x;
	dir3.y = emitter->dir3.y;
	dir3.z = emitter->dir3.z;
	if (emitter->mode == 0) {
		Vec4 start;

		VEC_SCALE(start, dir1, 50.0f);
		VEC_ADD(start, start, emitter->pos);
		d3_SpawnPhysicsParticle(&p0, (Vec3*) &start, &emitter->dir1, speed, b, flt_7874_0);
		d3_PerturbParticleVelocity((float*) &p0, spread, &emitter->dir2, spread, &emitter->dir3, scale);
		h = gm_SendCannonVolleys(
			building,
			(char*) (gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c),
			(unsigned int*) &p0,
			0,
			0,
			gm_CalcArtilleryVolleyCost(slot0, slot1, 1),
			o1,
			o2
		);
		right_x = 0;
		right_y = 0;
		right_z = 50;
		barrels = 1;
	}
	else if (emitter->mode == 1) {
		Vec4 muzzle;
		Vec4 right;
		Vec4 left;
		Vec4 to_right;
		Vec4 to_left;

		VEC_SCALE(muzzle, dir1, 40.0f);
		VEC_ADD(right, muzzle, emitter->pos);
		VEC_ADD(left, muzzle, emitter->pos);
		VEC_SCALE(to_right, dir2, 5.0f);
		VEC_ADD(right, right, to_right);
		VEC_SCALE(to_left, dir2, -5.0f);
		VEC_ADD(left, left, to_left);
		d3_SpawnPhysicsParticle(&p1, (Vec3*) &right, &emitter->dir1, speed, b, flt_7874_0);
		d3_SpawnPhysicsParticle(&p0, (Vec3*) &left, &emitter->dir1, speed, b, flt_7874_0);
		d3_PerturbParticleVelocity((float*) &p1, spread, &emitter->dir2, spread, &emitter->dir3, scale);
		d3_PerturbParticleVelocity((float*) &p0, spread, &emitter->dir2, spread, &emitter->dir3, scale);
		h = gm_SendCannonVolleys(
			building,
			(char*) (gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c),
			(unsigned int*) &p1,
			(unsigned int*) &p0,
			0,
			gm_CalcArtilleryVolleyCost(slot0, slot1, 1),
			o1,
			o2
		);
		right_x = 5;
		right_y = 0;
		right_z = 40;
		left_x = -5;
		left_y = 0;
		left_z = 40;
		barrels = 2;
	}
	else if (emitter->mode == 2) {
		Vec4 muzzle;
		Vec4 right;
		Vec4 left;
		Vec4 top;
		Vec4 to_top;
		Vec4 to_bottom;
		Vec4 to_right;
		Vec4 to_left;

		VEC_SCALE(muzzle, dir1, 40.0f);
		VEC_ADD(right, muzzle, emitter->pos);
		VEC_ADD(left, muzzle, emitter->pos);
		VEC_ADD(top, muzzle, emitter->pos);
		VEC_SCALE(to_top, dir3, 5.0f);
		VEC_ADD(top, top, to_top);
		VEC_SCALE(to_bottom, dir3, -3.0f);
		VEC_ADD(right, right, to_bottom);
		VEC_ADD(left, left, to_bottom);
		VEC_SCALE(to_right, dir2, 5.0f);
		VEC_ADD(right, right, to_right);
		VEC_SCALE(to_left, dir2, -5.0f);
		VEC_ADD(left, left, to_left);
		d3_SpawnPhysicsParticle(&p2, (Vec3*) &right, &emitter->dir1, speed, b, flt_7874_0);
		d3_SpawnPhysicsParticle(&p0, (Vec3*) &left, &emitter->dir1, speed, b, flt_7874_0);
		d3_SpawnPhysicsParticle(&p1, (Vec3*) &top, &emitter->dir1, speed, b, flt_7874_0);
		d3_PerturbParticleVelocity((float*) &p2, spread, &emitter->dir2, spread, &emitter->dir3, scale);
		d3_PerturbParticleVelocity((float*) &p0, spread, &emitter->dir2, spread, &emitter->dir3, scale);
		d3_PerturbParticleVelocity((float*) &p1, spread, &emitter->dir2, spread, &emitter->dir3, scale);
		h = gm_SendCannonVolleys(
			building,
			(char*) (gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c),
			(unsigned int*) &p2,
			(unsigned int*) &p0,
			(unsigned int*) &p1,
			gm_CalcArtilleryVolleyCost(slot0, slot1, 1),
			o1,
			o2
		);
		right_x = 5;
		right_y = -3;
		right_z = 40;
		left_x = -5;
		left_y = -3;
		left_z = 40;
		top_x = 0;
		top_y = 5;
		top_z = 40;
		barrels = 3;
	}
	else {
		return;
	}
	while (h != -1 && !cm_GetCommandStatus(h)) {
		main_RunFrameLoop(0, 0x20007);
	}
	if (barrels == 0) {
		return;
	}
	if (barrels == 3) {
		script_right = evt_LoadGfxScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
		script_left = evt_LoadGfxScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
		script_top = evt_LoadGfxScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
		evt_CallScriptFunction(script_right, 4, right_x, right_y, right_z, emitter->frame2);
		evt_CallScriptFunction(script_left, 4, left_x, left_y, left_z, emitter->frame2);
		evt_CallScriptFunction(script_top, 4, top_x, top_y, top_z, emitter->frame2);
		sb_PlayPrioritizedVoice(0, "Explosion", 1, 1, 0x3f, 0x7f, 0);
		return;
	}
	if (barrels == 2) {
		script_right = evt_LoadGfxScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
		script_left = evt_LoadGfxScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
		evt_CallScriptFunction(script_right, 4, right_x, right_y, right_z, emitter->frame1);
		evt_CallScriptFunction(script_left, 4, left_x, left_y, left_z, emitter->frame1);
		sb_PlayPrioritizedVoice(0, "Explosion", 2, 1, 0x3f, 0x7f, 0);
		return;
	}
	script_right = evt_LoadGfxScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
	evt_CallScriptFunction(script_right, 4, right_x, right_y, right_z, emitter->frame0);
	sb_PlayPrioritizedVoice(0, "Explosion", 3, 1, 0x3f, 0x7f, 0);
}
