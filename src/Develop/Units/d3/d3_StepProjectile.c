#include "Develop/Units/d3/d3_projectile_entry.h"
extern volatile int gm_GameTicks;
extern char *tp_ch_PathGrid[];
char __cdecl d3sm_3D2SuperMap(int, float *, int *, int *, float *);
int __cdecl d3_TraceTerrainSegment(int, float *, float *, int, int, int *, int *);

/* ADDRESS: GOLDTL 0x005e94b0 */
int __cdecl d3_StepProjectile(D3_PROJECTILE_ENTRY* obj)
{
    float gravity;
    float initial[3], next[3], step[3], dv[3];
    float fx, fy, fz, inv;
    float sx, sy, sz;
    float vx, vy, vz;
    float height;
    int map, n, remain, x, y, nx, ny, hit;
    gravity = *(float *)0x6660f0 * *(float *)0x6660e8;
    map = (int)tp_ch_PathGrid[0];
    if (obj->f_5c != 1) return 0;
    remain = gm_GameTicks - obj->f_60;
    if (!d3sm_3D2SuperMap(map, (float *)(((char *) obj) + 0x30), &x, &y, &height)) {
        obj->f_5c = 3;
        obj->f_58.s32 = 0;
        return 0;
    }
    fx = ((obj->f_40 > *(float *)0x6628a8) ? 1.0f : *(float *)0x662a94)
        * (obj->f_40 * obj->f_40 * obj->f_50)
        * *(float *)0x6ad620 * *(float *)0x6660f8 * *(float *)0x6628cc;
    fy = ((obj->f_44 > *(float *)0x6628a8) ? 1.0f : *(float *)0x662a94)
        * (obj->f_50 * obj->f_44 * obj->f_44)
        * *(float *)0x6ad620 * *(float *)0x6660f8 * *(float *)0x6628cc;
    fz = ((obj->f_48 > *(float *)0x6628a8) ? 1.0f : *(float *)0x662a94)
        * (obj->f_48 * obj->f_48 * obj->f_50)
        * *(float *)0x6ad620 * *(float *)0x6660f8 * *(float *)0x6628cc;
    inv = 1.0f / obj->f_54;
    initial[0] = (inv * fx) * *(float *)0x6660f0;
    initial[1] = (inv * fy) * *(float *)0x6660f0;
    initial[2] = (inv * fz) * *(float *)0x6660f0;
    n = 0;
    while (n < remain) {
        sx = ((obj->f_10 > *(float *)0x6628a8) ? 1.0f : *(float *)0x662a94)
            * (obj->f_10 * obj->f_10 * obj->f_50)
            * *(float *)0x6ad620 * *(float *)0x6660f8 * *(float *)0x6628cc;
        sy = ((obj->f_14 > *(float *)0x6628a8) ? 1.0f : *(float *)0x662a94)
            * (obj->f_50 * obj->f_14 * obj->f_14)
            * *(float *)0x6ad620 * *(float *)0x6660f8 * *(float *)0x6628cc;
        sz = ((obj->f_18 > *(float *)0x6628a8) ? 1.0f : *(float *)0x662a94)
            * (obj->f_50 * obj->f_18 * obj->f_18)
            * *(float *)0x6ad620 * *(float *)0x6660f8 * *(float *)0x6628cc;
        inv = 1.0f / obj->f_54;
        step[0] = (inv * sx) * *(float *)0x6660f0;
        step[1] = (inv * sy) * *(float *)0x6660f0;
        step[2] = (inv * sz) * *(float *)0x6660f0;
        obj->f_60 += 1;
        obj->f_64.s32 += 1;
        obj->f_10 = step[0] + obj->f_10 + initial[0];
        obj->f_14 = obj->f_14 - gravity + initial[1] + step[1];
        obj->f_18 = step[2] + obj->f_18 + initial[2];
        next[0] = obj->f_30;
        next[1] = obj->f_34;
        next[2] = obj->f_38;
        dv[0] = (obj->f_10 * *(float *)0x6660e0) * *(float *)0x6660f0;
        dv[1] = (obj->f_14 * *(float *)0x6660e0) * *(float *)0x6660f0;
        dv[2] = (obj->f_18 * *(float *)0x6660e0) * *(float *)0x6660f0;
        next[0] += dv[0];
        next[1] += dv[1];
        next[2] += dv[2];
        hit = d3_TraceTerrainSegment(map, (float *)(((char *) obj) + 0x30), next, x, y, &nx, &ny);
        if (hit && obj->f_64.u32 > 0x32) {
            obj->f_30 = next[0];
            obj->f_34 = next[1];
            obj->f_38 = next[2];
            obj->f_5c = 2;
            vz = obj->f_18;
            vy = obj->f_14;
            vx = obj->f_10;
            obj->f_58.f32 = (vx * vx + vy * vy + vz * vz) * obj->f_54 * *(float *)0x6628cc;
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
