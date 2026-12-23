#include "Develop/DieGildeAddOn/game/weapon_spec.h"
extern volatile unsigned int gm_GameTicks;       /* 0x6b7fac */
extern char* cut_BombSampleBank;                 /* 0x772ec4 */
extern unsigned short* cut_CombatDefenderEntity; /* 0x772e9c, entity pointer */
extern char d3_ActiveBombs[];
extern char* ch_ContextCharacters[32];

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
double sqrt(double x);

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
			if (gm_GameTicks > (unsigned int) (p[1] + 0x15e)) {
				v[0] = -243.0f;
				v[1] = -90.0f;
				v[2] = 190.0f;
				*(int*) &v[3] = e;
				v[4] = -50.0f;
				v[5] = 0.0f;
				v[6] = 38.0f;
				*(int*) &v[7] = e;
				sb_PlayVoice(cut_BombSampleBank, "Explosion_s", 1, 0x3f, 0x7f, e, e);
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
