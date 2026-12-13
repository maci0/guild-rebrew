#include <math.h>

#include "Develop/client_types.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/he_message_envelope.h"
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
#if defined(REBREW_GOLD)
#define CANNON_SND_NAME ((char*) 0x5f36e0)
#define CANNON_FLT_662D34 0x5ee020
#define CANNON_FLT_66414C 0x5ebb30
#else
extern char str_Explosion[];
#define CANNON_SND_NAME str_Explosion
#if defined(REBREW_GOLDDE)
#define CANNON_FLT_662D34 0x615c34
#define CANNON_FLT_66414C 0x61703c
#else
#define CANNON_FLT_662D34 0x662d34
#define CANNON_FLT_66414C 0x66414c
#endif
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
int d3_CreateSmokeEmitter(int a1, float* pos, int n, float a4, float a5,
                         float a6, float a7, float a8, float a9, float* a10,
                         int a11, int a12, int a13);
int d3_SpawnRockDebrisEffect(int a1, float* pos, int n, float a4, float a5,
                         float a6, float a7, float a8, float a9, float a10,
                         float a11, int a12);
int* d3_CreateExplosionEmitter(int a1, float* pos, int n, float a4, float a5,
                          float a6, float a7, int a8);
int sb_PrepareVoice(int a1, char* name);
void d3snd_PlayObjectSound(int a1, int a2, int a3, float a4);
int gm_ResolveEntityById(char** out, int a, int b, int c);
void cm_BeginPacketFieldDelta(char* a1, int a2);
void cm_AppendPacketFieldValue(int a1, int a2, int a3, void* a4);
void cm_RequestChangeAttribute(void);
void cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLD 0x004ee360 */
/* ADDRESS: GOLDTL 0x004f01c0 */
/* ADDRESS: GOLDDE 0x004dc530 */
void gm_ApplyCannonImpact(int applyDamage, int impactId, int projectilePtr, int* resultOut)
{
	extern float flt_0_01;
	extern float flt_0_5;
	extern float flt_0_6;
	extern float flt_1_0;
	extern int _g_current_year;
	CANNON_HIT_RESULT out;
	CANNON_VEC3 pv;
	CANNON_VEC3 va;
	CANNON_VEC3 vb;
	CANNON_VEC3 ov;
	char* in;
	char* rec;
	char* best;
	char* p;
	int snd;
	int type;
	float cx;
	float cy;
	float cz;
	CANNON_VEC3 lo;
	CANNON_VEC3 hi;
	float xlo;
	float xhi;
	float ylo;
	float yhi;
	float zlo;
	float zhi;
	float dist;
	float bestdist;
	float rr;
	float s1;
	float s2;
	float scale;
	float tmp;
	float f1;
	float f2;
	float f3;
	int count;
	int off;
	int k;
	int i;
	char neg;
	CANNON_HIT_SLOT* hitSlot;
	CANNON_FX_COLOR col;
	char msg[0x108];

	out.h1 = impactId;
	best = 0;
	count = 0;
	bestdist = 100000.0f;
	for (i = 0; i < 3; i++) {
		out.slot[i].id = -1;
		out.slot[i].dist = 1000000.0f;
		out.slot[i].type = 0;
		out.slot[i].strength = 0.0f;
	}
	in = (char*) projectilePtr;
	ov.x = *(float*) (in + 0x30);
	ov.y = *(float*) (in + 0x34);
	ov.z = *(float*) (in + 0x38);
	for (off = 0; off < 0xa900; off += 0xa9) {
		k = -1;
		type = 0;
		rr = *(float*) (in + 0x58);
		rr = rr * flt_0_1;
		if (*(int*) ((char*) g_entity_ptr + off + 1) == -1) {
			continue;
		}
		rec = (char*) ((int) g_entity_ptr + off);
		if (*rec == 0) {
			continue;
		}
		if (*(int*) (rec + 0x61) == 0) {
			continue;
		}
		d3_TransformPoint(*(char**) (rec + 0x61), *(char**) (rec + 0x61) + 0x4c, &pv.x);
		s1 = ov.x - pv.x;
		s2 = ov.y - pv.y;
		tmp = ov.z - pv.z;
		dist = sqrt(s1 * s1 + s2 * s2 + tmp * tmp);
		if (best == 0 || bestdist > dist) {
			bestdist = dist;
			best = rec;
		}
		s1 = flt_1_0 / (dist * flt_0_005 + flt_1_0);
		s2 = flt_1_0 / ((dist * flt_0_0002 + flt_0_005) * dist + flt_1_0);
		d3_CalcObjectWorldBounds(&va.x, &vb.x, *(char**) (rec + 0x61));
		vb.x = (vb.x - va.x) * flt_0_5;
		vb.y = (vb.y - va.y) * flt_0_5;
		vb.z = (vb.z - va.z) * flt_0_5;
		lo.x = pv.x - vb.x;
		lo.y = pv.y - vb.y;
		lo.z = pv.z - vb.z;
		hi.x = pv.x + vb.x;
		hi.y = pv.y + vb.y;
		hi.z = pv.z + vb.z;
		if (ov.x >= lo.x && ov.x <= hi.x && ov.y >= lo.y && ov.y <= hi.y && ov.z >= lo.z && ov.z <= hi.z) {
			type = 1;
			scale = s1;
		}
		else {
			rr += rr;
			if (rr + ov.x >= lo.x && ov.x - rr <= hi.x && rr + ov.y >= lo.y && ov.y - rr <= hi.y && rr + ov.z >= lo.z &&
				ov.z - rr <= hi.z) {
				type = 2;
				scale = s2;
			}
			else {
				continue;
			}
		}
		scale = scale * *(float*) (in + 0x58);
		if (scale <= flt_100_0) {
			continue;
		}
		count = count + 1;
		tmp = scale * flt_0_01;
		tmp = tmp < flt_100_0 ? flt_100_0 : tmp;
		best = rec;
		for (i = 0; i < 3; i++) {
			if (out.slot[i].id == -1) {
				hitSlot = &out.slot[i];
				hitSlot->strength = tmp;
				hitSlot->type = type;
				hitSlot->id = *(int*) (rec + 1);
				hitSlot->dist = dist;
				goto next_entity;
			}
		}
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
			hitSlot = &out.slot[k];
			hitSlot->strength = tmp;
			hitSlot->type = type;
			hitSlot->id = *(int*) (rec + 1);
			hitSlot->dist = dist;
		}
	next_entity:;
	}
	rr = *(float*) (in + 0x58);
	rr = rr * flt_0_1;
	f1 = *(float*) (in + 0x4c);
	col.b = 0xc0;
	col.g = 0xc0;
	col.r = 0xc0;
	xhi = *(float*) (in + 0x40) * f1;
	zhi = *(float*) (in + 0x48) * f1;
	yhi = 0.0f;
	col.a = 0x7f;
	ov.y = ov.y + flt_10_0;
	d3_CreateSmokeEmitter(
		0,
		&ov.x,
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
	d3_SpawnRockDebrisEffect(0, &ov.x, 100, 5.0f, 2.5f, 1.0f, 3.0f, -3.0f, 4.0f, 7.0f, 8.0f, *(int*) &col);
	if (count != 0) {
		f1 = rr;
		f1 = f1 * flt_0_03;
		f2 = rr;
		f2 = f2 * flt_0_6;
		f3 = rr;
		f3 = f3 * flt_0_2;
	}
	else {
		f1 = rr;
		f1 = f1 * flt_0_01;
		f2 = rr;
		f2 = f2 * 0.3f;
		f3 = rr;
		f3 = f3 * flt_0_1;
	}
	d3_CreateExplosionEmitter(0, &ov.x, 0x96, f3, f2, f1, 80.0f, 200);
	snd = sb_PrepareVoice(0, CANNON_SND_NAME);
	if (snd != 0) {
		d3snd_PlayObjectSound(snd, *(int*) (best + 0x61), 0x6b, 12200.0f);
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
						*(int*) (gm_EntityIdField + ((*(unsigned short*) (p + 0x27) & 0xffff) * 540));
				}
				((HE_MESSAGE_ENVELOPE*) msg)->f_c = *(int*) (p + 1);
				((HE_MESSAGE_ENVELOPE*) msg)->f_28 = _g_current_year;
				((HE_MESSAGE_ENVELOPE*) msg)->f_2c = gm_GameTimeHour;
				((HE_MESSAGE_ENVELOPE*) msg)->f_30 = gm_GameTimeSliceDword;
				((HE_MESSAGE_ENVELOPE*) msg)->f_34 = gm_GameTimeTailWord;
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
