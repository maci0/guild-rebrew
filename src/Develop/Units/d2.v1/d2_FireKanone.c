typedef struct {
	float f00, f04, f08;
} CANNON_ROW_588AA0;
#if defined(REBREW_GOLD)
#define CANNON_PARAMETER_TABLE 0x5edfe0
#elif defined(REBREW_GOLDDETL)
#define CANNON_PARAMETER_TABLE 0x618170
#else
#define CANNON_PARAMETER_TABLE 0x665288
#endif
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

/* ADDRESS: GOLDTL 0x00588aa0 */
/* ADDRESS: GOLDDETL 0x0056e760 */
/* ADDRESS: GOLDDE 0x00580160 */
void d2_FireKanone(Emitter* emitter, char* building)
{
#if defined(REBREW_GOLD)
	CANNON_ROW_588AA0* row;
#endif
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
	int sel;
	int dx;
	int dy;
	int ex;
	int ey;
	int ez;

	ez = 0;
	dy = 0;
	ex = 0;
	ey = 0;
	dx = 0;
	slot0 = 0;
	slot1 = 0;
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
#if defined(REBREW_GOLD)
	row = (CANNON_ROW_588AA0*) CANNON_PARAMETER_TABLE + slot0;
	speed = (k * row->f04 - row->f00) * ((float) slot1 * 0.01f) + row->f00;
	b = row->f08;
#else
	{
		CANNON_ROW_588AA0* row;
		row = (CANNON_ROW_588AA0*) CANNON_PARAMETER_TABLE + slot0;
		speed = (k * row->f04 - row->f00) * ((float) slot1 * 0.01f) + row->f00;
		b = row->f08;
	}
#endif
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
		Vec4 pos;

		pos.x = dir1.x * 50.0f;
		pos.y = dir1.y * 50.0f;
		pos.z = dir1.z * 50.0f;
		pos.x += emitter->pos.x;
		pos.y += emitter->pos.y;
		pos.z += emitter->pos.z;
		d3_SpawnPhysicsParticle(&p0, (Vec3*) &pos, &emitter->dir1, speed, b, flt_7874_0);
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
		ey = 50;
		sel = 1;
		dy = 0;
		dx = 0;
	}
	else if (emitter->mode == 1) {
		Vec4 pos;
		Vec4 delta;
		Vec4 pos2;

		delta.x = dir1.x * 40.0f;
		delta.y = dir1.y * 40.0f;
		delta.z = dir1.z * 40.0f;
		pos.x = delta.x + emitter->pos.x;
		pos.y = delta.y + emitter->pos.y;
		pos.z = delta.z + emitter->pos.z;
		pos2.x = delta.x + emitter->pos.x;
		pos2.y = delta.y + emitter->pos.y;
		pos2.z = delta.z + emitter->pos.z;
		delta.x = dir2.x * 5.0f;
		delta.y = dir2.y * 5.0f;
		delta.z = dir2.z * 5.0f;
		pos.x += delta.x;
		pos.y += delta.y;
		pos.z += delta.z;
		delta.x = dir2.x * -5.0f;
		delta.y = dir2.y * -5.0f;
		delta.z = dir2.z * -5.0f;
		pos2.x += delta.x;
		pos2.y += delta.y;
		pos2.z += delta.z;
		d3_SpawnPhysicsParticle(&p1, (Vec3*) &pos, &emitter->dir1, speed, b, flt_7874_0);
		d3_SpawnPhysicsParticle(&p0, (Vec3*) &pos2, &emitter->dir1, speed, b, flt_7874_0);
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
		ey = 40;
		sel = 2;
		dy = 0;
		dx = -5;
	}
	else if (emitter->mode == 2) {
		Vec4 pos;
		Vec4 delta;
		Vec4 pos2;
		Vec4 pos3;

		pos.x = dir1.x * 40.0f;
		pos.y = dir1.y * 40.0f;
		pos.z = dir1.z * 40.0f;
		pos3.x = pos.x + emitter->pos.x;
		pos3.y = pos.y + emitter->pos.y;
		pos3.z = pos.z + emitter->pos.z;
		pos2.x = pos.x + emitter->pos.x;
		pos2.y = pos.y + emitter->pos.y;
		pos2.z = pos.z + emitter->pos.z;
		pos.x += emitter->pos.x;
		pos.y += emitter->pos.y;
		pos.z += emitter->pos.z;
		delta.x = dir3.x * 5.0f;
		delta.y = dir3.y * 5.0f;
		delta.z = dir3.z * 5.0f;
		pos.x += delta.x;
		pos.y += delta.y;
		pos.z += delta.z;
		delta.x = dir3.x * -3.0f;
		delta.y = dir3.y * -3.0f;
		delta.z = dir3.z * -3.0f;
		pos3.x += delta.x;
		pos3.y += delta.y;
		pos3.z += delta.z;
		pos2.x += delta.x;
		pos2.y += delta.y;
		pos2.z += delta.z;
		delta.x = dir2.x * 5.0f;
		delta.y = dir2.y * 5.0f;
		delta.z = dir2.z * 5.0f;
		pos3.x += delta.x;
		pos3.y += delta.y;
		pos3.z += delta.z;
		delta.x = dir2.x * -5.0f;
		delta.y = dir2.y * -5.0f;
		delta.z = dir2.z * -5.0f;
		pos2.x += delta.x;
		pos2.y += delta.y;
		pos2.z += delta.z;
		d3_SpawnPhysicsParticle(&p2, (Vec3*) &pos3, &emitter->dir1, speed, b, flt_7874_0);
		d3_SpawnPhysicsParticle(&p0, (Vec3*) &pos2, &emitter->dir1, speed, b, flt_7874_0);
		d3_SpawnPhysicsParticle(&p1, (Vec3*) &pos, &emitter->dir1, speed, b, flt_7874_0);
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
		sel = 3;
		ez = 40;
		dx = -5;
		ex = 5;
		ey = 40;
		dy = -3;
	}
	else {
		return;
	}
	if (h != -1) {
		while (!cm_GetCommandStatus(h)) {
			main_RunFrameLoop(0, 0x20007);
		}
	}
	if (sel == 0) {
		return;
	}
	if (sel == 3) {
		h = evt_LoadGfxScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
		slot1 = evt_LoadGfxScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
		slot0 = evt_LoadGfxScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
		evt_CallScriptFunction(h, 4, 5, dy, 40, emitter->frame2);
		evt_CallScriptFunction(slot1, 4, dx, dy, ey, emitter->frame2);
		evt_CallScriptFunction(slot0, 4, 0, ex, ez, emitter->frame2);
		sb_PlayPrioritizedVoice(0, "Explosion", 1, 1, 0x3f, 0x7f, 0);
		return;
	}
	if (sel == 2) {
		h = evt_LoadGfxScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
		slot1 = evt_LoadGfxScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
		evt_CallScriptFunction(h, 4, 5, dy, ey, emitter->frame1);
		evt_CallScriptFunction(slot1, 4, dx, dy, ey, emitter->frame1);
		sb_PlayPrioritizedVoice(0, "Explosion", 2, 1, 0x3f, 0x7f, 0);
		return;
	}
	h = evt_LoadGfxScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
	evt_CallScriptFunction(h, 4, dx, dy, ey, emitter->frame0);
	sb_PlayPrioritizedVoice(0, "Explosion", 3, 1, 0x3f, 0x7f, 0);
}
