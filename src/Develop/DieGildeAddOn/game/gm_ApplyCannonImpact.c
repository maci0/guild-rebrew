#include <math.h>

#include "Develop/client_types.h"

extern pos14_7f4c00 gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern unsigned char* g_entity_ptr;
extern char* gm_CityEntity;
extern char gm_EntityIdField[];
#if defined(REBREW_GOLD)
#define CANNON_SND_NAME ((char*) 0x5f36e0)
#define CANNON_FLT_662A3C 0x5eb91c
#define CANNON_FLT_664138 0x5eceb0
#define CANNON_FLT_662B30 0x5eba04
#define CANNON_FLT_662CF8 0x5ebb40
#define CANNON_FLT_6640CC 0x5ebb68
#define CANNON_FLT_6628BC 0x5eb79c
#define CANNON_FLT_6652C8 0x5ee024
#define CANNON_FLT_662D34 0x5ee020
#define CANNON_FLT_6629D0 0x5eb8b0
#define CANNON_FLT_66414C 0x5ebb30
#else
extern char g_677640[];
#define CANNON_SND_NAME g_677640
#define CANNON_FLT_662A3C 0x662a3c
#define CANNON_FLT_664138 0x664138
#define CANNON_FLT_662B30 0x662b30
#define CANNON_FLT_662CF8 0x662cf8
#define CANNON_FLT_6640CC 0x6640cc
#define CANNON_FLT_6628BC 0x6628bc
#define CANNON_FLT_6652C8 0x6652c8
#define CANNON_FLT_662D34 0x662d34
#define CANNON_FLT_6629D0 0x6629d0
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

int __cdecl d3_TransformPoint(char* src, char* pos, float* out);
void __cdecl d3_CalcObjectWorldBounds(float* a, float* b, char* ent);
int __cdecl d3_CreateSmokeEmitter(int a1, float* pos, int n, float a4, float a5,
                         float a6, float a7, float a8, float a9, float* a10,
                         int a11, int a12, int a13);
int __cdecl d3_SpawnRockDebrisEffect(int a1, float* pos, int n, float a4, float a5,
                         float a6, float a7, float a8, float a9, float a10,
                         float a11, int a12);
int* __cdecl d3_CreateExplosionEmitter(int a1, float* pos, int n, float a4, float a5,
                          float a6, float a7, int a8);
int __cdecl sb_PrepareVoice(int a1, char* name);
void __cdecl d3snd_PlayObjectSound(int a1, int a2, int a3, float a4);
int __cdecl gm_ResolveEntityById(char** out, int a, int b, int c);
void __cdecl cm_BeginPacketFieldDelta(char* a1, int a2);
void __cdecl cm_AppendPacketFieldValue(int a1, int a2, int a3, void* a4);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLD 0x004ee360 */
/* ADDRESS: GOLDTL 0x004f01c0 */
/* ADDRESS: GOLDDE 0x004dc530 */
void __cdecl gm_ApplyCannonImpact(int applyDamage, int impactId, int projectilePtr, int* resultOut)
{
	CANNON_HIT_RESULT out;
	CANNON_VEC3 pv;
	CANNON_VEC3 va;
	CANNON_VEC3 vb;
	CANNON_VEC3 ov;
	char* in;
	char* rec;
	char* best;
	char* p;
	float cx;
	float cy;
	float cz;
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
	int type;
	int k;
	int i;
	char neg;
	CANNON_FX_COLOR col;
	char msg[0xf8];

	in = (char*) projectilePtr;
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
	cx = *(float*) (in + 0x30);
	cy = *(float*) (in + 0x34);
	cz = *(float*) (in + 0x38);
	for (off = 0; off < 0xa900; off += 0xa9) {
		rec = (char*) g_entity_ptr + off;
		k = -1;
		type = 0;
		rr = *(float*) (in + 0x58) * *(float*) CANNON_FLT_662A3C;
		if (*(int*) (rec + 1) == -1) {
			continue;
		}
		if (*(char*) rec == 0) {
			continue;
		}
		if (*(int*) (rec + 0x61) == 0) {
			continue;
		}
		d3_TransformPoint(*(char**) (rec + 0x61), *(char**) (rec + 0x61) + 0x4c,
		             &pv.x);
		s1 = cx - pv.x;
		s2 = cy - pv.y;
		tmp = cz - pv.z;
		dist = (float) sqrt(s1 * s1 + s2 * s2 + tmp * tmp);
		if (best == 0 || bestdist > dist) {
			bestdist = dist;
			best = rec;
		}
		s1 = 1.0f /
		     (dist * *(float*) CANNON_FLT_664138 + 1.0f);
		s2 = 1.0f /
		     ((dist * *(float*) CANNON_FLT_662B30 + *(float*) CANNON_FLT_664138) * dist +
		      1.0f);
		d3_CalcObjectWorldBounds(&va.x, &vb.x, *(char**) (rec + 0x61));
		vb.x = (vb.x - va.x) * 0.5f;
		vb.y = (vb.y - va.y) * 0.5f;
		vb.z = (vb.z - va.z) * 0.5f;
		xlo = pv.x - vb.x;
		xhi = pv.x + vb.x;
		ylo = pv.y - vb.y;
		yhi = pv.y + vb.y;
		zlo = pv.z - vb.z;
		zhi = pv.z + vb.z;
		if (cx < xlo || cx > xhi || cy < ylo || cy > yhi || cz < zlo ||
		    cz > zhi) {
			rr += rr;
			if (rr + cx < xlo || cx - rr > xhi || rr + cy < ylo ||
			    cy - rr > yhi || rr + cz < zlo || cz - rr > zhi) {
				continue;
			}
			type = 2;
			scale = s2;
		} else {
			type = 1;
			scale = s1;
		}
		scale = scale * *(float*) (in + 0x58);
		if (scale <= *(float*) CANNON_FLT_662CF8) {
			continue;
		}
		count = count + 1;
		tmp = scale * 0.01f;
		if (tmp >= *(float*) CANNON_FLT_662CF8) {
			tmp = *(float*) CANNON_FLT_662CF8;
		}
		best = rec;
		for (i = 0; i < 3; i++) {
			if (out.slot[i].id == -1) {
				k = i;
				break;
			}
		}
		if (k >= 0) {
			out.slot[k].strength = tmp;
			out.slot[k].id = *(int*) (rec + 1);
			out.slot[k].type = type;
			out.slot[k].dist = dist;
		} else {
			for (i = 0; i < 3; i++) {
				if (out.slot[i].strength < tmp &&
				    (k == -1 || out.slot[i].strength < out.slot[k].strength)) {
					k = i;
				}
			}
			if (k != -1) {
				out.slot[k].strength = tmp;
				out.slot[k].id = *(int*) (rec + 1);
				out.slot[k].type = type;
				out.slot[k].dist = dist;
			}
		}
	}
	rr = *(float*) (in + 0x58) * *(float*) CANNON_FLT_662A3C;
	f1 = *(float*) (in + 0x4c);
	col.r = 0xc0;
	col.g = 0xc0;
	col.b = 0xc0;
	col.a = 0x7f;
	xhi = f1 * *(float*) (in + 0x40);
	zhi = f1 * *(float*) (in + 0x48);
	yhi = 0.0f;
	cy = cy + *(float*) CANNON_FLT_6640CC;
	d3_CreateSmokeEmitter(0, &cx, 200, 25.0f, 70.0f,
	             rr * *(float*) CANNON_FLT_6628BC, 900.0f, 100.0f, 70.0f, &xhi,
	             0x5dc, 7, *(int*) &col);
	d3_SpawnRockDebrisEffect(0, &cx, 100, 5.0f, 2.5f, 1.0f, 3.0f, -3.0f, 4.0f,
	                 7.0f, 8.0f, *(int*) &col);
	if (count != 0) {
		f1 = rr * *(float*) CANNON_FLT_6652C8;
		f2 = rr * *(float*) CANNON_FLT_662D34;
		f3 = rr * *(float*) CANNON_FLT_6629D0;
	} else {
		f1 = rr * 0.01f;
		f2 = rr * *(float*) CANNON_FLT_66414C;
		f3 = rr * *(float*) CANNON_FLT_662A3C;
	}
	d3_CreateExplosionEmitter(0, &cx, 0x96, f3, f2, f1, 80.0f, 200);
	p = (char*) sb_PrepareVoice(0, CANNON_SND_NAME);
	if (p != 0) {
		d3snd_PlayObjectSound((int) p, *(int*) (best + 0x61), 0x6b, 12200.0f);
	}
	if (applyDamage) {
		for (i = 0; i < 3; i++) {
			if (out.slot[i].id == -1) {
				continue;
			}
			p = 0;
			gm_ResolveEntityById(&p, 0, 0, out.slot[i].id);
			if (p == 0) {
				continue;
			}
			if (out.slot[i].type == 1) {
				msg[4] = 0x4f;
				if (*(unsigned short*) (p + 0x27) == 0xffff) {
					*(int*) (msg + 8) = *(int*) (gm_CityEntity + 4);
				} else {
					*(int*) (msg + 8) =
					    *(int*) (gm_EntityIdField +
					             (*(unsigned short*) (p + 0x27) &
					              0xffff) * 0x21c);
				}
				*(int*) (msg + 0xc) = *(int*) (p + 1);
				*(int*) (msg + 0x28) = *(int*) &gm_GameTime;
				*(int*) (msg + 0x2c) = gm_GameTimeHour;
				*(int*) (msg + 0x30) = gm_GameTimeSliceDword;
				*(short*) (msg + 0x34) = gm_GameTimeTailWord;
				msg[0x36] = 2;
				*(int*) (msg + 0x58) = *(int*) (p + 1);
				*(int*) (msg + 0x5c) =
				    (int) out.slot[i].strength;
				msg[0xb0] = 1;
				cm_SendCopyEntityData(msg);
			} else if (out.slot[i].type == 2) {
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
