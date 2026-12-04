#include "Develop/DieGildeAddOn/game/weapon_spec.h"
extern volatile unsigned int gm_GameTicks;    /* 0x6b7fac */
extern char* cut_BombSampleBank;           /* 0x772ec4 */
extern unsigned short* cut_CombatDefenderEntity; /* 0x772e9c, entity pointer */
extern double dbl_0_01;          /* 0.01 */
extern float g_664ed0;           /* 1/170 */
extern float g_664ed4;           /* 170.0 */
extern double g_6629c8;          /* 1.0 */

WEAPON_SPEC* __cdecl gm_LookupWeaponSpec(int a1);
int* __cdecl sb_PlayVoice(char* bank, const char* name, int loop, int pan,
                          int vol, int a, int b);
int __cdecl d3_CreateSmokeEmitter(int a1, float* pos, int n, float a4, float a5,
                         float a6, float a7, float a8, float a9, float* a10,
                         int a11, int a12, int a13);
int __cdecl d3_SpawnRockDebrisEffect(int a1, float* pos, int n, float a4, float a5,
                         float a6, float a7, float a8, float a9, float a10,
                         float a11, int a12);
int __cdecl d3_CreateExplosionEmitter(int a1, float* pos, int n, float a4, float a5,
                         float a6, float a7, int a8);
unsigned int __cdecl cut_RandMod(unsigned int n);
void __cdecl d3_ScheduleActionTimer(char* a1, int a2, int a3);
int __cdecl cut_HandleUnitDefeat(char* e);
int __cdecl ch_QueuePlayAnimation(char* e, const char* name, int param);
char __cdecl d3_DestroyObject(void* object);
double __cdecl sqrt(double x);

/* ADDRESS: GOLDTL 0x004cf180 */
/* ADDRESS: GOLDDE 0x004bc660 */
int __cdecl cut_UpdateActiveBombs(void)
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

    count = 0;
    r = gm_LookupWeaponSpec(0x174);
    p = (int*) 0x9ba1c0;
    do {
        if (*p != 0) {
            count++;
            if (gm_GameTicks > (unsigned int) (p[1] + 0x15e)) {
                v[0] = -243.0f;
                v[1] = -90.0f;
                v[2] = 190.0f;
                v[3] = 0.0f;
                v[4] = -50.0f;
                v[5] = 0.0f;
                v[6] = 38.0f;
                v[7] = 0.0f;
                sb_PlayVoice(cut_BombSampleBank, "kampf/bauch_greifen", 1, 0x3f, 0x7f,
                             0, 0);
                obj = *p;
                v[0] = *(float*) (obj + 0x4c);
                v[1] = *(float*) (obj + 0x50);
                v[2] = *(float*) (obj + 0x54);
                color[2] = 0xc0;
                color[1] = 0xc0;
                color[0] = 0xc0;
                color[3] = 0x3f;
                d3_CreateSmokeEmitter(0, v, 0x1e, 15.0f, 50.0f, 100.0f, 150.0f,
                             140.0f, 35.0f, &v[4], 0x190, 6,
                             *(int*) color);
                d3_SpawnRockDebrisEffect(0, v, 0x1e, 5.0f, 2.5f, 1.0f, 3.0f, -3.0f,
                             4.0f, 7.0f, 8.0f, *(int*) color);
                d3_CreateExplosionEmitter(0, v, 0x1e, 120.0f, 80.0f, 20.0f, 60.0f, 0x3c);
                for (q = (int*) 0x7e4260; (int) q < 0x7e42e0; q++) {
                    e = *q;
                    if (e != 0) {
                        m = *(int*) (e + 0x184);
                        if (*(char*) (e + 8) != 0) {
                            obj = *p;
                            v[0] = *(float*) (obj + 0x4c) -
                                 *(float*) (*(int*) (m + 0x34) + 0x4c);
                            v[1] = *(float*) (obj + 0x50) -
                                 *(float*) (*(int*) (m + 0x34) + 0x50);
                            v[2] = *(float*) (obj + 0x54) -
                                 *(float*) (*(int*) (m + 0x34) + 0x54);
                            dist = (float) sqrt(v[2] * v[2] + v[1] * v[1] +
                                                v[0] * v[0]);
                            if (dist < 170.0f) {
                                d = (int) ((double) (cut_RandMod((unsigned char) r->f_6.c -
                                                                 (unsigned char) r->f_5.c) +
                                                     (unsigned char) r->f_5.c) *
                                           (*(float*) (e + 0x1c) *
                                            0.01));
                                t = (int) ((double) d *
                                           (1.0 - dist * (1.0f / 170.0f)));
                                *(int*) (*q + 0x24) -= t;
                                if (*(int*) (*q + 0x16c) == *(int*) &cut_CombatDefenderEntity)
                                    d3_ScheduleActionTimer((char*) *q, t, 1);
                                else
                                    d3_ScheduleActionTimer((char*) *q, t, 2);
                                if (!cut_HandleUnitDefeat((char*) e)) {
                                    ch_QueuePlayAnimation((char*) m, "Explosion_s", 1);
                                }
                            }
                        }
                    }
                }
                d3_DestroyObject((void*) *p);
                *p = 0;
            }
        }
        p += 2;
    } while ((int) p < 0x9ba2c0);
    return count;
}
