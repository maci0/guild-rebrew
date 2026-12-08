#include "Develop/Units/d3/d3_projectile_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char *tp_ch_PathGrid[];
extern float flt_0_0;
extern float flt_inv_148;
extern float flt_neg_1_0;
extern float flt_1_2;
extern float flt_0_5;
extern float flt_9_81;
extern float flt_inches_per_meter;
extern float d3_ProjectileTimeScale;
char d3sm_3D2SuperMap(int, float *, int *, int *, float *);
int d3_TraceTerrainSegment(int, float *, float *, int, int, int *, int *);

/* ADDRESS: GOLDTL 0x005e94b0 */
int d3_StepProjectile(D3_PROJECTILE_ENTRY* obj)
{
    float gravity;
    float initial[3], next[3], step[3], dv[3];
    float fx, fy, fz, inv;
    float sx, sy, sz;
    float vx, vy, vz;
    float height;
    int map, n, remain, x, y, nx, ny, hit;
    gravity = flt_inv_148 * flt_9_81;
    map = (int)tp_ch_PathGrid[0];
    if (obj->f_5c != 1) return 0;
    remain = gm_GameTicks - obj->f_60;
    if (!d3sm_3D2SuperMap(map, (float *)(((char *) obj) + 0x30), &x, &y, &height)) {
        obj->f_5c = 3;
        obj->f_58.s32 = 0;
        return 0;
    }
    fx = ((obj->f_40 > flt_0_0) ? 1.0f : flt_neg_1_0)
        * (obj->f_40 * obj->f_40 * obj->f_50)
        * d3_ProjectileTimeScale * flt_1_2 * flt_0_5;
    fy = ((obj->f_44 > flt_0_0) ? 1.0f : flt_neg_1_0)
        * (obj->f_50 * obj->f_44 * obj->f_44)
        * d3_ProjectileTimeScale * flt_1_2 * flt_0_5;
    fz = ((obj->f_48 > flt_0_0) ? 1.0f : flt_neg_1_0)
        * (obj->f_48 * obj->f_48 * obj->f_50)
        * d3_ProjectileTimeScale * flt_1_2 * flt_0_5;
    inv = 1.0f / obj->f_54;
    initial[0] = (inv * fx) * flt_inv_148;
    initial[1] = (inv * fy) * flt_inv_148;
    initial[2] = (inv * fz) * flt_inv_148;
    n = 0;
    while (n < remain) {
        sx = ((obj->f_10 > flt_0_0) ? 1.0f : flt_neg_1_0)
            * (obj->f_10 * obj->f_10 * obj->f_50)
            * d3_ProjectileTimeScale * flt_1_2 * flt_0_5;
        sy = ((obj->f_14 > flt_0_0) ? 1.0f : flt_neg_1_0)
            * (obj->f_50 * obj->f_14 * obj->f_14)
            * d3_ProjectileTimeScale * flt_1_2 * flt_0_5;
        sz = ((obj->f_18 > flt_0_0) ? 1.0f : flt_neg_1_0)
            * (obj->f_50 * obj->f_18 * obj->f_18)
            * d3_ProjectileTimeScale * flt_1_2 * flt_0_5;
        inv = 1.0f / obj->f_54;
        step[0] = (inv * sx) * flt_inv_148;
        step[1] = (inv * sy) * flt_inv_148;
        step[2] = (inv * sz) * flt_inv_148;
        obj->f_60 += 1;
        obj->f_64.s32 += 1;
        obj->f_10 = step[0] + obj->f_10 + initial[0];
        obj->f_14 = obj->f_14 - gravity + initial[1] + step[1];
        obj->f_18 = step[2] + obj->f_18 + initial[2];
        next[0] = obj->f_30;
        next[1] = obj->f_34;
        next[2] = obj->f_38;
        dv[0] = (obj->f_10 * flt_inches_per_meter) * flt_inv_148;
        dv[1] = (obj->f_14 * flt_inches_per_meter) * flt_inv_148;
        dv[2] = (obj->f_18 * flt_inches_per_meter) * flt_inv_148;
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
            obj->f_58.f32 = (vx * vx + vy * vy + vz * vz) * obj->f_54 * flt_0_5;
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
