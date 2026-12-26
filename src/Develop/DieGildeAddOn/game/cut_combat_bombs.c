/* clang-format off */
#include <math.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
/* clang-format on */

typedef struct {
	int p;
	int t;
} rec8;
/* SIZE 0x8 */

/* SIZE 0x10 */
typedef struct {
	char* obj;
	int handle;
	int a;
	int b;
} Slot4cf450;

/* SIZE 0xc */
typedef struct {
	unsigned char b0;
	unsigned char r0 : 2;
	unsigned char a : 1;
	unsigned char c : 1;
	unsigned char b : 1;
	unsigned char r1 : 3;
	unsigned char pad2[6];
	unsigned char r2 : 1;
	unsigned char e : 1;
	unsigned char r3 : 6;
	unsigned char pad9[3];
} Flags4cf450;

/* SIZE 0x58 */
typedef struct {
	int type;
	float pos[3];
	float f10;
	float rot[3];
	char pad20[0x58 - 0x20];
} Ent4cf450;

/* SIZE 0xb4 */
typedef struct {
	char pad0[0xb0];
	int map;
} Game4cf450;

typedef struct {
	int o;
	int d;
	int x;
	int z;
} D3_MINE_SLOT;

#if defined(REBREW_GOLD)
extern char d3_ActiveBombs[];
extern int cut_BombSampleBank;
extern unsigned short* cut_CombatDefenderEntity;
#endif

extern Slot4cf450 cut_BombThrowSlots[32];
extern D3_MINE_SLOT g_935a00[32];

char* d3_CreateSceneModelObject(int parent, float* pos, float* dir, char* name);
char d3_GridPointToWorld(int g, int x, int z, float* out);
int d3_CreateObjectAnimation(char* obj, Flags4cf450 fl, int n, Ent4cf450* ents);
WEAPON_SPEC* gm_LookupWeaponSpec(int lookup_key);
int* sb_PlayVoice(char* bank, const char* name, int loop, int pan, int vol, int a, int b);
int d3_CreateSmokeEmitter(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	float base_particle_scale,
	float unused_particle_parameter,
	float vertical_peak_reference,
	float initial_vertical_direction,
	float intensity_scale,
	float direction_jitter_width,
	float* direction,
	int duration_ticks,
	int spawn_interval_ticks,
	int color
);
int d3_SpawnRockDebrisEffect(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	float base_particle_scale,
	float particle_scale_variation,
	float gravity,
	float opacity_fade_rate,
	float bounce_floor_height,
	float horizontal_launch_speed,
	float minimum_vertical_launch_speed,
	float vertical_launch_speed_spread,
	int packed_particle_color
);
int d3_CreateExplosionEmitter(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	float radial_extent,
	float vertical_extent,
	float third_shape_parameter,
	float base_particle_scale,
	int duration_ticks
);
unsigned int cut_RandMod(unsigned int n);
void d3_ScheduleActionTimer(char* owner, int duration, int timer_arg);
int cut_HandleUnitDefeat(char* e);
int ch_QueuePlayAnimation(char* e, const char* name, int param);
char d3_DestroyObject(void* object);
int d3_BuildFloorGeometry(int m);
int d3_UpdateFloorLighting(int m);

/* --- d3_SpawnBombObject.c --- */
/* ADDRESS: GOLDDETL 0x004bc5f0 */
/* ADDRESS: GOLDDE 0x004ce290 */
rec8* d3_SpawnBombObject(int pos)
{
	float v[3];
	int i;

	v[0] = 0;
	v[1] = 0;
	v[2] = 0;
	for (i = 0; i < 32; i++) {
		if (((rec8*) d3_ActiveBombs)[i].p == 0) {
			((rec8*) d3_ActiveBombs)[i].p = (int) d3_CreateSceneModelObject(0, (float*) pos, v, "ob_BOMBE");
			((rec8*) d3_ActiveBombs)[i].t = gm_GameTicks;
			return &((rec8*) d3_ActiveBombs)[i];
		}
	}
	return 0;
}

/* --- cut_UpdateActiveBombs.c --- */
/* ADDRESS: GOLDTL 0x004cf180 */
/* ADDRESS: GOLD 0x004ce300 */
/* ADDRESS: GOLDDETL 0x004bc660 */
/* ADDRESS: GOLDDE 0x004ce300 */
int cut_UpdateActiveBombs(void)
{
	WEAPON_SPEC* r;
	int count;
	int* p;
	int* q;
	int obj;
	int e;
	int m;
	int t;
	int d;
	float v[8];
	float dist;
	unsigned char color[4];

	e = 0;
	count = 0;
	r = gm_LookupWeaponSpec(0x174);
	p = (int*) d3_ActiveBombs;
	do {
		if (*p != e) {
			count++;
			if ((unsigned int) gm_GameTicks > (unsigned int) (p[1] + 0x15e)) {
				v[0] = -243.0f;
				v[1] = -90.0f;
				v[2] = 190.0f;
				*(int*) &v[3] = e;
				v[4] = -50.0f;
				v[5] = 0.0f;
				v[6] = 38.0f;
				*(int*) &v[7] = e;
				sb_PlayVoice((char*) cut_BombSampleBank, "Explosion_s", 1, 0x3f, 0x7f, e, e);
				obj = *p;
				v[0] = *(float*) (obj + 0x4c);
				v[1] = *(float*) (obj + 0x50);
				v[2] = *(float*) (obj + 0x54);
				color[2] = 0xc0;
				color[1] = 0xc0;
				color[0] = 0xc0;
				color[3] = 0x3f;
				d3_CreateSmokeEmitter(
					e,
					v,
					0x1e,
					15.0f,
					50.0f,
					100.0f,
					150.0f,
					140.0f,
					35.0f,
					&v[4],
					0x190,
					6,
					*(int*) color
				);
				d3_SpawnRockDebrisEffect(e, v, 0x1e, 5.0f, 2.5f, 1.0f, 3.0f, -3.0f, 4.0f, 7.0f, 8.0f, *(int*) color);
				d3_CreateExplosionEmitter(e, v, 0x1e, 120.0f, 80.0f, 20.0f, 60.0f, 0x3c);
				for (q = (int*) ch_ContextCharacters; (int) q < (int) &ch_ContextCharacters[32]; q++) {
					if (*q != 0) {
						m = *(int*) (*q + 0x184);
						e = *q;
						if (*(char*) (e + 8) != 0) {
							obj = *p;
							v[0] = *(float*) (obj + 0x4c) - *(float*) (*(int*) (m + 0x34) + 0x4c);
							v[1] = *(float*) (obj + 0x50) - *(float*) (*(int*) (m + 0x34) + 0x50);
							v[2] = *(float*) (obj + 0x54) - *(float*) (*(int*) (m + 0x34) + 0x54);
							dist = sqrt(v[2] * v[2] + v[1] * v[1] + v[0] * v[0]);
							if (dist < 170.0f) {
								d =
									((double) (cut_RandMod((unsigned char) r->f_6.c - (unsigned char) r->f_5.c) +
											   (unsigned char) r->f_5.c) *
									 (*(float*) (e + 0x1c) * 0.01));
								t = ((double) d * (1.0 - dist * (1.0f / 170.0f)));
								*(int*) (*q + 0x24) -= t;
								if (*(int*) (*q + 0x16c) == *(int*) &cut_CombatDefenderEntity) {
									d3_ScheduleActionTimer((char*) *q, t, 1);
								}
								else {
									d3_ScheduleActionTimer((char*) *q, t, 2);
								}
								if (!cut_HandleUnitDefeat((char*) e)) {
									ch_QueuePlayAnimation((char*) m, "kampf/bauch_greifen", 1);
								}
							}
						}
					}
				}
				d3_DestroyObject((void*) *p);
				e = 0;
				*p = e;
			}
		}
		p += 2;
	} while ((int) p < (int) (d3_ActiveBombs + 0x100));
	return count;
}

/* --- cut_SpawnBombThrow.c --- */
#pragma optimize("y", off)
/* ADDRESS: GOLD 0x004ce5d0 */
/* ADDRESS: GOLDDE 0x004ce5d0 */
/* ADDRESS: GOLDDETL 0x004bc930 */
Slot4cf450* cut_SpawnBombThrow(float* pos, int x, int y)
{
	Ent4cf450 ents[4];
	float s[4];
	float p[4];
	float d[3];
	Flags4cf450 fl;
	float w[4];
	int map;
	int i;
	char* o;

	d[0] = 0.0f;
	d[1] = 0.0f;
	d[2] = 0.0f;
	map = ((Game4cf450*) d3_ActiveScene)->map;
	for (i = 0; i < 32; i++) {
		if (cut_BombThrowSlots[i].obj == 0) {
			goto found;
		}
	}
	return 0;
found:
	p[0] = pos[0];
	p[1] = pos[1] + 60.0;
	p[2] = pos[2];
	o = d3_CreateSceneModelObject(0, p, d, "ob_BOMBE");
	cut_BombThrowSlots[i].obj = o;
#ifdef REBREW_GOLD
	o[0x211] |= 4;
#else
	o[0x215] |= 1;
#endif
	d3_GridPointToWorld(map, x, y, w);
	w[0] -= pos[0];
	w[1] -= pos[1];
	w[2] -= pos[2];
	memset(ents, 0, sizeof(ents));
	s[0] = w[0] * 0.5;
	s[1] = w[1] * 0.5;
	s[2] = w[2] * 0.5;
	s[1] += 50.0;
	{
		int dst;
		int n;

		n = 12;
		dst = (int) &fl;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (n);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
		mov edi, dst         ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	fl.a = 1;
	fl.b = 1;
	fl.e = 1;
	fl.c = 1;
	ents[1].pos[0] = s[0];
	ents[1].pos[1] = s[1];
	ents[1].pos[2] = s[2];
	w[1] -= 60.0;
	ents[1].rot[0] = 3.14159274f;
	ents[1].rot[1] = 3.14159274f;
	ents[1].rot[2] = 3.14159274f;
	ents[2].pos[0] = w[0];
	ents[2].pos[1] = w[1];
	ents[2].pos[2] = w[2];
	ents[2].rot[0] = 3.14159274f;
	ents[2].rot[1] = 3.14159274f;
	ents[2].rot[2] = 3.14159274f;
	ents[3].pos[0] = w[0];
	ents[3].pos[1] = w[1];
	ents[3].pos[2] = w[2];
	ents[3].rot[0] = 3.14159274f;
	ents[3].rot[1] = 3.14159274f;
	ents[3].rot[2] = 3.14159274f;
	ents[0].type = 0x12;
	ents[1].type = 0x12;
	ents[2].type = 1;
	cut_BombThrowSlots[i].handle = d3_CreateObjectAnimation(cut_BombThrowSlots[i].obj, fl, 4, ents);
	cut_BombThrowSlots[i].a = x;
	cut_BombThrowSlots[i].b = y;
	return &cut_BombThrowSlots[i];
}
#pragma optimize("y", on)

/* --- d3_UpdateMineExplosions.c --- */
/* ADDRESS: GOLDTL 0x004cf6b0 */
/* ADDRESS: GOLD 0x004ce830 */
/* ADDRESS: GOLDDETL 0x004bcb90 */
/* ADDRESS: GOLDDE 0x004ce830 */
int d3_UpdateMineExplosions(void)
{
	unsigned char _mk_18 = 3;
	register int _dummy_reg_60 = 0;
	register int _dummy_reg_38 = 0;
	register int _dummy_reg_71 = 0;
	int count;
	int obj;
	float d;
	int dmg;
	int world;
	int dmg2;
	int n;
	int map;
	char* e;
	register int other;
	int i;
	int* q;
	float position[4];
	float direction[4];
	unsigned char color[4];

	world = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	count = count & 0;
	obj = (int) (gm_LookupWeaponSpec) (0x176);
	i = 0;
	do {
		int p0;
		p0 = g_935a00[i].o;
		if (p0 != 0) {
			++count;
			if (((*(unsigned char*) (g_935a00[i].d + 0x2d)) & 0x20) != 0) {
				position[0] = -243.0f;
				position[1] = -90.0f;
				position[2] = 190.0f;
				*(int*) &position[3] = 0;
				direction[0] = -50.0f;
				direction[1] = 0.0f;
				direction[2] = 38.0f;
				*(int*) &direction[3] = 0;
				position[0] = *(float*) (p0 + 0x4c);
				color[2] = 0xc0;
				color[1] = 0xc0;
				color[0] = 0xc0;
				color[_mk_18] = 0x3f;
				position[1] = *(float*) (p0 + 0x50);
				position[2] = *(float*) (p0 + 0x54);
				d3_CreateSmokeEmitter(
					0,
					position,
					0x1e,
					15.0f,
					50.0f,
					100.0f,
					150.0f,
					140.0f,
					35.0f,
					direction,
					0x190,
					6,
					*(int*) color
				);
				d3_SpawnRockDebrisEffect(
					0,
					position,
					0x1e,
					5.0f,
					2.5f,
					1.0f,
					3.0f,
					-3.0f,
					4.0f,
					7.0f,
					8.0f,
					*(int*) color
				);
				d3_CreateExplosionEmitter(0, position, 0x1e, 70.0f, 50.0f, 20.0f, 60.0f, 0x3c);
				if (*(unsigned char*) (g_935a00[i].x + g_935a00[i].z * *(int*) d3_CurrentFloor +
									   *(int*) (d3_CurrentFloor + 0x14)) != 0) {
					*(signed char*) (g_935a00[i].x + g_935a00[i].z * *(int*) d3_CurrentFloor +
									 *(int*) (d3_CurrentFloor + 0x10)) -= 5;
					*(unsigned char*) (g_935a00[i].x + g_935a00[i].z * *(int*) d3_CurrentFloor +
									   *(int*) (0x14 + d3_CurrentFloor)) = 0;
					d3_BuildFloorGeometry(d3_CurrentFloor);
					d3_UpdateFloorLighting(d3_CurrentFloor);
				}
				sb_PlayVoice((char*) cut_BombSampleBank, "Explosion_s", 1, 0x3f, 0x7f, 0, 0);
				q = (int*) ch_ContextCharacters;
				do {
					e = (char*) *q;
					if (!!e) {
						other = *(int*) ((char*) *q + 0x184);
						e = (char*) *q;
						if (e[8] != 0) {
							d3_GridPointToWorld(world, g_935a00[i].x, g_935a00[i].z, position);
							position[0] -= *(float*) (*(int*) (other + 0x34) + 0x4c);
							position[1] -= *(float*) (*(int*) (other + 0x34) + 0x50);
							position[2] -= *(float*) (*(int*) (other + 0x34) + 0x54);
							if (0) {
							}
							d = sqrt(position[2] * position[2] + position[1] * position[1] + position[0] * position[0]);
							if (d < 100.0f) {
								dmg =
									((double) (cut_RandMod(
												   (unsigned char) ((char*) obj)[6] - (unsigned char) ((char*) obj)[5]
											   ) +
											   (unsigned char) ((char*) obj)[5]) *
									 (*(float*) (e + 0x1c) * 0.01));
								dmg2 = ((1.0 - d * 0.01f) * ((double) dmg));
								*(int*) (*(char**) q + 0x24) -= dmg2;
								if (*(int*) (*(char**) q + 0x16c) == (int) cut_CombatDefenderEntity) {
									d3_ScheduleActionTimer((char*) *q, dmg2, 1);
								}
								else {
									d3_ScheduleActionTimer((char*) *q, dmg2, 2);
								}
								if (!cut_HandleUnitDefeat(e)) {
									ch_QueuePlayAnimation((char*) other, "kampf/arm_greifen", 1);
								}
							}
						}
					}
					q++;
				} while ((int) q < (int) &ch_ContextCharacters[32]);
				d3_DestroyObject((void*) g_935a00[i].o);
				g_935a00[i].o = 0;
			}
		}
		i++;
	} while (i < 32);
	return count;
}
