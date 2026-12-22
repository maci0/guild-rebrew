#include <math.h>

typedef struct {
	int o;
	int d;
	int x;
	int z;
} D3_MINE_SLOT;

extern D3_MINE_SLOT g_935a00[32];
extern int d3_ActiveScene;
extern int d3_CurrentFloor;
extern int cut_CombatDefenderEntity;
extern int cut_BombSampleBank;
extern char* ch_ContextCharacters[32];

int gm_LookupWeaponSpec(int lookup_key);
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
int* d3_SpawnRockDebrisEffect(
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
int sb_PlayVoice(char* bank, const char* name, int loop, int pan, int vol, int a, int b);
void d3_GridPointToWorld(int g, int x, int z, float* out);
unsigned int cut_RandMod(unsigned int n);
void d3_ScheduleActionTimer(int owner, int duration, int timer_arg);
int cut_HandleUnitDefeat(char* e);
int ch_QueuePlayAnimation(char* e, const char* name, int param);
void d3_DestroyObject(int p);
int d3_BuildFloorGeometry(int m);
int d3_UpdateFloorLighting(int m);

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
	float v7[4];
	unsigned char color[4];

	world = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	count = count & 0;
	obj = (gm_LookupWeaponSpec) (0x176);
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
				v7[0] = -50.0f;
				v7[1] = 0.0f;
				v7[2] = 38.0f;
				*(int*) &v7[3] = 0;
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
					v7,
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
				((int (*)(char*, char*, short, int, int, int, int))
					 sb_PlayVoice)((char*) cut_BombSampleBank, "Explosion_s", 1, 0x3f, 0x7f, 0, 0);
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
								if (*(int*) (*(char**) q + 0x16c) == cut_CombatDefenderEntity) {
									d3_ScheduleActionTimer(*q, dmg2, 1);
								}
								else {
									d3_ScheduleActionTimer(*q, dmg2, 2);
								}
								if (!cut_HandleUnitDefeat(e)) {
									ch_QueuePlayAnimation((char*) other, "kampf/arm_greifen", 1);
								}
							}
						}
					}
					q++;
				} while ((int) q < (int) &ch_ContextCharacters[32]);
				d3_DestroyObject(g_935a00[i].o);
				g_935a00[i].o = 0;
			}
		}
		i++;
	} while (i < 32);
	return count;
}
