#include "Develop/client_types.h"

#include <math.h>

/* A named constant: the native code loads it from memory for each use. */
static const float one = 1.0f;

#if defined(REBREW_GOLD)
extern unsigned char* g_entity_ptr;
#define CANNON_BUILDINGS ((char*) g_entity_ptr)
#else
extern unsigned char* lpGebaeudeINST;
#define CANNON_BUILDINGS ((char*) lpGebaeudeINST)
#endif
extern char* gm_CityEntity;
extern pos14_7f4c00 gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern int gm_EntityIdField[];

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

void d3_TransformPoint(char* obj, float* in, float* out);
void d3_CalcObjectWorldBounds(float* minBounds, float* maxBounds, char* obj);
int d3_CreateSmokeEmitter(
	int a1,
	float* pos,
	int n,
	float a4,
	float a5,
	float a6,
	float a7,
	float a8,
	float a9,
	float* a10,
	int a11,
	int a12,
	CANNON_FX_COLOR a13
);
int d3_SpawnRockDebrisEffect(
	int a1,
	float* pos,
	int n,
	float a4,
	float a5,
	float a6,
	float a7,
	float a8,
	float a9,
	float a10,
	float a11,
	CANNON_FX_COLOR a12
);
int* d3_CreateExplosionEmitter(int a1, float* pos, int n, float a4, float a5, float a6, float a7, int a8);
char* sb_PrepareVoice(int bank, char* name);
void d3snd_PlayObjectSound(int a1, int a2, int a3, float a4);
int gm_ResolveEntityById(char** dynamic, int a2, int a3, int entity_id);
void cm_SendCopyEntityData(char* packet);
void cm_BeginPacketFieldDelta(char* src, int id);
int cm_AppendPacketFieldValue(unsigned char type, unsigned char count, short id, void* data);
void cm_RequestChangeAttribute(void);
/* ADDRESS: GOLD 0x004ee360 */
/* ADDRESS: GOLDTL 0x004f01c0 */
/* ADDRESS: GOLDDETL 0x004dc530 */
/* ADDRESS: GOLDDE 0x004ee360 */
void gm_ApplyCannonImpact(int applyDamage, int impactId, char* projectilePtr, int* resultOut)
{
	char msg[0xf8];
	float va[4];
	CANNON_HIT_RESULT out;
	float lo[4];
	float s1;
	float pv[4];
	float vb[4];
	float hi[4];
	float s2;
	char* best;
	float cp[4];
	float bestdist;
	int off;
	int count;
	char neg;
	float rr;
	float dist;
	float dx;
	float dy;
	float dz;
	float shape;
	float vertical;
	float radial;
	CANNON_FX_COLOR color;
	char* rec;
	int k;
	int type;
	int i;
	float scale;
	char* p;

	out.h1 = impactId;
	count = 0;
	best = 0;
	bestdist = 100000.0f;
	for (i = 0; i < 3; i++) {
		out.slot[i].id = -1;
		out.slot[i].dist = 1000000.0f;
		out.slot[i].type = 0;
		out.slot[i].strength = 0.0f;
	}
	cp[0] = *(float*) (projectilePtr + 0x30);
	cp[1] = *(float*) (projectilePtr + 0x34);
	cp[2] = *(float*) (projectilePtr + 0x38);
	for (off = 0; off < 0x100; off++) {
		type = 0;
		k = -1;
		rr = *(float*) (projectilePtr + 0x58) * 0.1f;
		rec = CANNON_BUILDINGS + off * 0xa9;
		if (*(int*) (rec + 1) == -1) {
			continue;
		}
		if (*rec == 0) {
			continue;
		}
		if (*(int*) (rec + 0x61) == 0) {
			continue;
		}
		d3_TransformPoint((char*) *(int*) (rec + 0x61), (float*) ((char*) *(int*) (rec + 0x61) + 0x4c), pv);
		dx = cp[0] - pv[0];
		dy = cp[1] - pv[1];
		dz = cp[2] - pv[2];
		dx = sqrt(dz * dz + dy * dy + dx * dx);
		dist = dx;
		if (best == 0 || bestdist > dist) {
			bestdist = dist;
			best = rec;
		}
		s1 = one / (dist * 0.005f + one);
		s2 = 1.0f / ((dist * 0.0002f + 0.005f) * dist + 1.0f);
		d3_CalcObjectWorldBounds(va, vb, (char*) *(int*) (rec + 0x61));
		vb[0] -= va[0];
		vb[1] -= va[1];
		vb[2] -= va[2];
		vb[0] *= 0.5f;
		vb[1] *= 0.5f;
		vb[2] *= 0.5f;
		lo[0] = pv[0] - vb[0];
		lo[1] = pv[1] - vb[1];
		lo[2] = pv[2] - vb[2];
		hi[0] = pv[0] + vb[0];
		hi[1] = pv[1] + vb[1];
		hi[2] = pv[2] + vb[2];
		if (cp[0] >= lo[0] && cp[0] <= hi[0] && cp[1] >= lo[1] && cp[1] <= hi[1] && cp[2] >= lo[2] && cp[2] <= hi[2]) {
			type = 1;
			scale = s1;
		}
		else {
			rr += rr;
			if (rr + cp[0] >= lo[0] && cp[0] - rr <= hi[0] && rr + cp[1] >= lo[1] && cp[1] - rr <= hi[1] &&
				rr + cp[2] >= lo[2] && cp[2] - rr <= hi[2]) {
				type = 2;
				scale = s2;
			}
			else {
				continue;
			}
		}
		scale *= *(float*) (projectilePtr + 0x58);
		if (!(scale <= 100.0f)) {
			count++;
			scale *= 0.01f;
			if (!(scale < 100.0f)) {
				scale = 100.0f;
			}
			best = rec;
			for (i = 0; i < 3; i++) {
				if (out.slot[i].id == -1) {
					goto found;
				}
			}
			for (i = 0; i < 3; i++) {
				if (scale > out.slot[i].strength) {
					/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
					if (k == -1) {
						k = i;
					}
					else if (out.slot[i].strength < out.slot[k].strength) {
						k = i;
					}
				}
			}
			if (k != -1) {
				CANNON_HIT_RESULT* r;

				r = &out;
				r->slot[k].id = *(int*) (rec + 1);
				r->slot[k].strength = scale;
				r->slot[k].dist = dist;
				r->slot[k].type = type;
			}
			continue;
		found:
			{
				CANNON_HIT_RESULT* r;

				r = &out;
				r->slot[i].strength = scale;
				r->slot[i].id = *(int*) (rec + 1);
				r->slot[i].dist = dist;
				r->slot[i].type = type;
			}
		}
	}
	dist = *(float*) (projectilePtr + 0x58) * 0.1f;
	hi[0] = *(float*) (projectilePtr + 0x40);
	hi[2] = *(float*) (projectilePtr + 0x48);
	hi[3] = *(float*) (projectilePtr + 0x4c);
	color.b = 0xc0;
	color.g = 0xc0;
	color.r = 0xc0;
	color.a = 0x7f;
	hi[0] *= hi[3];
	hi[2] *= hi[3];
	hi[1] = 0.0f;
	cp[1] += 10.0f;
	d3_CreateSmokeEmitter(0, cp, 200, 25.0f, 70.0f, dist * 0.25f, 900.0f, 100.0f, 70.0f, hi, 1500, 7, color);
	d3_SpawnRockDebrisEffect(0, cp, 100, 5.0f, 2.5f, 1.0f, 3.0f, -3.0f, 4.0f, 7.0f, 8.0f, color);
	if (count != 0) {
		shape = dist * 0.03f;
		vertical = dist * 0.6f;
		radial = dist * 0.2f;
	}
	else {
		shape = dist * 0.01f;
		vertical = dist * 0.3f;
		radial = dist * 0.1f;
	}
	d3_CreateExplosionEmitter(0, cp, 0x96, radial, vertical, shape, 80.0f, 200);
	p = sb_PrepareVoice(0, "Explosion");
	if (p != 0) {
		d3snd_PlayObjectSound((int) p, *(int*) (best + 0x61), 0x6b, 12200.0f);
	}
	if (applyDamage) {
		char* ent;

		for (i = 0; i < 3; i++) {
			if (out.slot[i].id == -1) {
				continue;
			}
			gm_ResolveEntityById(&ent, 0, 0, out.slot[i].id);
			p = ent;
			if (p == 0) {
				continue;
			}
			if (out.slot[i].type == 1) {
				msg[4] = 0x4f;
				if (*(unsigned short*) (p + 0x27) == 0xffff) {
					*(int*) (msg + 8) = *(int*) (gm_CityEntity + 4);
				}
				else {
					*(int*) (msg + 8) = gm_EntityIdField[(*(unsigned short*) (p + 0x27) & 0xffff) * 0x87];
				}
				*(int*) (msg + 12) = *(int*) (p + 1);
				*(int*) (msg + 40) = *(int*) &gm_GameTime;
				*(int*) (msg + 44) = gm_GameTimeHour;
				*(int*) (msg + 48) = gm_GameTimeSliceDword;
				*(short*) (msg + 52) = gm_GameTimeTailWord;
				msg[54] = 2;
				*(int*) (msg + 88) = *(int*) (p + 1);
				*(int*) (msg + 92) = (int) out.slot[i].strength;
				msg[176] = 1;
				cm_SendCopyEntityData(msg);
			}
			else if (out.slot[i].type == 2) {
				neg = (char) (int) -out.slot[i].strength;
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
