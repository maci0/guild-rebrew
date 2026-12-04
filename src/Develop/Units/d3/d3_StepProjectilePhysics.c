#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_projectile_entry.h"
extern int tp_ch_PathGrid;
extern float flt_100_0;
char __cdecl d3sm_3D2SuperMap(int, float *, int *, int *, float *);
int __cdecl d3_TraceTerrainSegment(int, float *, float *, int, int, int *, int *);

/* ADDRESS: GOLDTL 0x005e90e0 */
int __cdecl d3_StepProjectilePhysics(D3_PROJECTILE_ENTRY* obj)
{
    float gravity, initial[3], next[3], step[3], height;
    float inv, fx, fy, fz;
    int map, remain, n, x, y, nx, ny, hit;
    gravity = *(float *)0x6660ec * *(float *)0x6660e8;
    map = tp_ch_PathGrid;
    if (obj->f_5c != 1) return 0;
    remain = gm_GameTicks - obj->f_60;
    if (!d3sm_3D2SuperMap(map, (float *)(((char *) obj) + 0x30), &x, &y, &height)) {
        obj->f_5c = 3;
        obj->f_58.s32 = 0;
        return 0;
    }
    fx = (((obj->f_40 > *(float *)0x6628a8) ? flt_1_0 : *(float *)0x662a94) *
         (obj->f_50 * obj->f_40 * obj->f_40)) *
         *(float *)0x6ad620 * *(float *)0x6660f8 * g_6628cc;
    fy = (((obj->f_44 > *(float *)0x6628a8) ? flt_1_0 : *(float *)0x662a94) *
         (obj->f_44 * obj->f_44 * obj->f_50)) *
         *(float *)0x6ad620 * *(float *)0x6660f8 * g_6628cc;
    fz = (((obj->f_48 > *(float *)0x6628a8) ? flt_1_0 : *(float *)0x662a94) *
         (obj->f_50 * obj->f_48 * obj->f_48)) *
         *(float *)0x6ad620 * *(float *)0x6660f8 * g_6628cc;
    inv = flt_1_0 / obj->f_54;
    initial[0] = inv * fx * *(float *)0x6660ec;
    initial[1] = inv * fy * *(float *)0x6660ec;
    initial[2] = inv * fz * *(float *)0x6660ec;
    n = 0;
    while (n < remain) {
        fx = (((obj->f_10 > *(float *)0x6628a8) ? flt_1_0 : *(float *)0x662a94) *
             (obj->f_10 * obj->f_10 * obj->f_50)) *
             *(float *)0x6ad620 * *(float *)0x6660f8 * g_6628cc;
        fy = (((obj->f_14 > *(float *)0x6628a8) ? flt_1_0 : *(float *)0x662a94) *
             (obj->f_50 * obj->f_14 * obj->f_14)) *
             *(float *)0x6ad620 * *(float *)0x6660f8 * g_6628cc;
        fz = (((obj->f_18 > *(float *)0x6628a8) ? flt_1_0 : *(float *)0x662a94) *
             (obj->f_50 * obj->f_18 * obj->f_18)) *
             *(float *)0x6ad620 * *(float *)0x6660f8 * g_6628cc;
        inv = flt_1_0 / obj->f_54;
        step[0] = inv * fx * *(float *)0x6660ec;
        step[1] = inv * fy * *(float *)0x6660ec;
        step[2] = inv * fz * *(float *)0x6660ec;
        obj->f_60 += 1;
        obj->f_64.s32 += 1;
        obj->f_10 = step[0] + obj->f_10 + initial[0];
        obj->f_14 = obj->f_14 - gravity + initial[1] + step[1];
        obj->f_18 = step[2] + obj->f_18 + initial[2];
        next[0] = obj->f_10 * *(float *)0x6660e0 * *(float *)0x6660ec + obj->f_30;
        next[1] = obj->f_14 * *(float *)0x6660e0 * *(float *)0x6660ec + obj->f_34;
        next[2] = obj->f_18 * *(float *)0x6660e0 * *(float *)0x6660ec + obj->f_38;
        hit = d3_TraceTerrainSegment(map, (float *)(((char *) obj) + 0x30), next, x, y, &nx, &ny);
        if (hit && obj->f_64.u32 > 0x32) {
            obj->f_30 = next[0];
            obj->f_34 = next[1];
            obj->f_38 = next[2];
            obj->f_5c = 2;
            obj->f_58.f32 = (((obj->f_18 * obj->f_18 +
                obj->f_14 * obj->f_14) +
                obj->f_10 * obj->f_10) * g_6628cc +
                flt_100_0) * obj->f_54;
            return 0;
        }
        obj->f_30 = next[0];
        obj->f_34 = next[1];
        obj->f_38 = next[2];
        x = nx;
        y = ny;
        n++;
    }
    return 1;
}
