#include "Develop/DieGildeAddOn/game/he_message_envelope.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"

#include <math.h>
extern float flt_0_6;
extern float flt_0_0002;
extern float flt_0_005;
extern float flt_0_03;
extern float flt_0_1;
extern float flt_0_2;
extern float flt_0_25;
extern float flt_10_0;
extern float flt_100_0;

extern pos14_7f4c00 gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern unsigned char* g_entity_ptr;
extern char* gm_CityEntity;
extern char gm_EntityIdField[];
extern char str_Explosion[];
#define CANNON_SND_NAME str_Explosion
#if defined(REBREW_GOLD)
#define CANNON_FLT_662D34 ((int) &flt_0_6)
#define CANNON_FLT_66414C 0x5ebb30
#elif defined(REBREW_GOLDDETL)
#define CANNON_FLT_662D34 ((int) &flt_0_6)
#define CANNON_FLT_66414C 0x61703c
#else
#define CANNON_FLT_662D34 ((int) &flt_0_6)
#define CANNON_FLT_66414C 0x66414c
#endif

typedef struct CANNON_HIT_SLOT {
	int id;
	float dist;
	int type;
	float strength;
} CANNON_HIT_SLOT;

typedef struct CANNON_HIT_RESULT {
	int h0;
	int h1;
	CANNON_HIT_SLOT slot[3];
} CANNON_HIT_RESULT;

typedef struct CANNON_FX_COLOR {
	unsigned char r;
	unsigned char g;
	unsigned char b;
	unsigned char a;
} CANNON_FX_COLOR;

typedef struct CANNON_VEC3 {
	float x;
	float y;
	float z;
} CANNON_VEC3;

int d3_TransformPoint(char* src, char* pos, float* out);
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
int* d3_CreateExplosionEmitter(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	float radial_extent,
	float vertical_extent,
	float third_shape_parameter,
	float base_particle_scale,
	int duration_ticks
);
int sb_PrepareVoice(int a1, char* name);
void d3snd_PlayObjectSound(int a1, int a2, int a3, float a4);
int gm_ResolveEntityById(char** out, int existing, int static_ptr, int entity_id);
void cm_BeginPacketFieldDelta(char* a1, int a2);
void cm_AppendPacketFieldValue(int a1, int a2, int a3, void* a4);
void cm_RequestChangeAttribute(void);
void cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLD 0x004ee360 */
/* ADDRESS: GOLDTL 0x004f01c0 */
/* ADDRESS: GOLDDETL 0x004dc530 */
/* ADDRESS: GOLDDE 0x004ee360 */
void gm_ApplyCannonImpact(int applyDamage, int impactId, int projectilePtr, int* resultOut)
{
	CANNON_HIT_RESULT out;
	CANNON_VEC3 pv;
	CANNON_VEC3 va;
	CANNON_VEC3 vb;
	char* in;
	char* rec;
	char* best;
	char* p;
	CANNON_VEC3 cp;
	float dx;
	float dy;
	float dz;
	float xlo;
	float xhi;
	float ylo;
	float yhi;
	float zlo;
	float zhi;
	float rr;
	float bestdist;
	float dist;
	float s1;
	float s2;
	float scale;
	float tmp;
	float f3;
	int count;
	int off;
	int type;
	int k;
	int i;
	char neg;
	CANNON_FX_COLOR col;
	char msg[0x110];

	in = (char*) projectilePtr;
	count = 0;
	best = 0;
	out.h1 = impactId;
	bestdist = 100000.0f;
	for (i = 0; i < 3; i++) {
		out.slot[i].id = -1;
		out.slot[i].dist = 1000000.0f;
		out.slot[i].type = 0;
		out.slot[i].strength = 0.0f;
	}
	cp.x = *(float*) (in + 0x30);
	cp.y = *(float*) (in + 0x34);
	cp.z = *(float*) (in + 0x38);
	for (off = 0; off < 0xa900; off += 0xa9) {
		k = -1;
		type = 0;
		rr = *(float*) (in + 0x58);
		rr *= flt_0_1;
		rec = (char*) g_entity_ptr + off;
		if (*(int*) (rec + 1) == -1) {
			continue;
		}
		if (*rec == 0) {
			continue;
		}
		if (*(int*) (rec + 0x61) == 0) {
			continue;
		}
		d3_TransformPoint(*(char**) (rec + 0x61), *(char**) (rec + 0x61) + 0x4c, &pv.x);
		dz = cp.z - pv.z;
		dy = cp.y - pv.y;
		dx = cp.x - pv.x;
		dist = sqrt(dx * dx + dy * dy + dz * dz);
		if (best == 0 || bestdist > dist) {
			bestdist = dist;
			best = rec;
		}
		s1 = 1.0f / (dist * flt_0_005 + 1.0f);
		s2 = 1.0f / ((dist * flt_0_0002 + flt_0_005) * dist + 1.0f);
		d3_CalcObjectWorldBounds(&va.x, &vb.x, *(char**) (rec + 0x61));
		vb.x -= va.x;
		vb.y -= va.y;
		vb.z -= va.z;
		vb.x *= 0.5f;
		vb.y *= 0.5f;
		vb.z *= 0.5f;
		xlo = pv.x - vb.x;
		xhi = pv.x + vb.x;
		ylo = pv.y - vb.y;
		zlo = pv.z - vb.z;
		yhi = pv.y + vb.y;
		zhi = pv.z + vb.z;
		if (cp.x >= xlo && cp.x <= xhi && cp.y >= ylo && cp.y <= yhi && cp.z >= zlo && cp.z <= zhi) {
			type = 1;
			scale = s1;
		}
		else {
			rr += rr;
			if (rr + cp.x >= xlo && cp.x - rr <= xhi && rr + cp.y >= ylo && cp.y - rr <= yhi && rr + cp.z >= zlo &&
				cp.z - rr <= zhi) {
				type = 2;
				scale = s2;
			}
			else {
				continue;
			}
		}
		scale = scale * *(float*) (in + 0x58);
		if (!(scale <= flt_100_0)) {
			count = count + 1;
			tmp = scale;
			tmp *= 0.01f;
			if (!(tmp < flt_100_0)) {
				tmp = flt_100_0;
			}
			best = rec;
			for (i = 0; i < 3; i++) {
				if (out.slot[i].id == -1) {
					break;
				}
			}
			if (i == 3) {
				for (i = 0; i < 3; i++) {
					if (tmp > out.slot[i].strength) {
						if (k == -1) {
							k = i;
						}
						else if (out.slot[i].strength < out.slot[k].strength) {
							k = i;
						}
					}
				}
				if (k != -1) {
					out.slot[k].strength = tmp;
					out.slot[k].type = type;
					out.slot[k].id = *(int*) (rec + 1);
					out.slot[k].dist = dist;
				}
			}
			else {
				out.slot[i].strength = tmp;
				out.slot[i].type = type;
				out.slot[i].id = *(int*) (rec + 1);
				out.slot[i].dist = dist;
			}
		}
	}
	rr = *(float*) (in + 0x58);
	rr *= flt_0_1;
	bestdist = *(float*) (in + 0x4c);
	col.b = 0xc0;
	col.g = 0xc0;
	col.r = 0xc0;
	col.a = 0x7f;
	xhi = bestdist * *(float*) (in + 0x40);
	zhi = bestdist * *(float*) (in + 0x48);
	yhi = 0.0f;
	cp.y = cp.y + flt_10_0;
	d3_CreateSmokeEmitter(
		0,
		&cp.x,
		200,
		25.0f,
		70.0f,
		rr * flt_0_25,
		900.0f,
		100.0f,
		70.0f,
		&xhi,
		0x5dc,
		7,
		*(int*) &col
	);
	d3_SpawnRockDebrisEffect(0, &cp.x, 100, 5.0f, 2.5f, 1.0f, 3.0f, -3.0f, 4.0f, 7.0f, 8.0f, *(int*) &col);
	if (count != 0) {
		bestdist = rr;
		bestdist *= flt_0_03;
		ylo = rr;
		ylo *= *(float*) CANNON_FLT_662D34;
		f3 = rr;
		f3 *= flt_0_2;
	}
	else {
		bestdist = rr;
		bestdist *= 0.01f;
		ylo = rr;
		ylo *= *(float*) CANNON_FLT_66414C;
		f3 = rr;
		f3 *= flt_0_1;
	}
	d3_CreateExplosionEmitter(0, &cp.x, 0x96, f3, ylo, bestdist, 80.0f, 200);
	p = (char*) sb_PrepareVoice(0, CANNON_SND_NAME);
	if (p != 0) {
		d3snd_PlayObjectSound((int) p, *(int*) (best + 0x61), 0x6b, 12200.0f);
	}
	if (applyDamage) {
		for (i = 0; i < 3; i++) {
			if (out.slot[i].id == -1) {
				continue;
			}
			gm_ResolveEntityById(&p, 0, 0, out.slot[i].id);
			if (p == 0) {
				continue;
			}
			if (out.slot[i].type == 1) {
				msg[4] = 0x4f;
				if (*(unsigned short*) (p + 0x27) == 0xffff) {
					((HE_MESSAGE_ENVELOPE*) msg)->f_8 = *(int*) (gm_CityEntity + 4);
				}
				else {
					((HE_MESSAGE_ENVELOPE*) msg)->f_8 =
						((int*) gm_EntityIdField)[(*(unsigned short*) (p + 0x27) & 0xffff) * 0x87];
				}
				((HE_MESSAGE_ENVELOPE*) msg)->f_c = *(int*) (p + 1);
				((HE_MESSAGE_ENVELOPE*) msg)->game_time = *(int*) &gm_GameTime;
				((HE_MESSAGE_ENVELOPE*) msg)->game_time_hour = gm_GameTimeHour;
				((HE_MESSAGE_ENVELOPE*) msg)->game_time_slice = gm_GameTimeSliceDword;
				((HE_MESSAGE_ENVELOPE*) msg)->game_time_tail = gm_GameTimeTailWord;
				msg[0x36] = 2;
				*(int*) (msg + 0x58) = *(int*) (p + 1);
				*(int*) (msg + 0x5c) = out.slot[i].strength;
				msg[0xb0] = 1;
				cm_SendCopyEntityData(msg);
			}
			else if (out.slot[i].type == 2) {
				neg = (int) -out.slot[i].strength;
				cm_BeginPacketFieldDelta(p, *(int*) (p + 1));
				cm_AppendPacketFieldValue(1, 1, 0x5c, &neg);
				cm_RequestChangeAttribute();
			}
		}
	}
	if (resultOut != 0) {
		*(CANNON_HIT_RESULT*) resultOut = out;
	}
}
