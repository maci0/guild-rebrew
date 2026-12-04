#include "Develop/client_types.h"

extern float flt_1020_0; /* 1020.0 */
extern float flt_1380_0; /* 1380.0 */
extern float flt_360_0; /* 360.0 */

int __cdecl gm_CompareGameTime(int* a, int* b);
int __cdecl sim_SetSyncParams(int* a, int mode, int b, int c);

/* ADDRESS: GOLDTL 0x0050cad0 */
/* ADDRESS: GOLDDE 0x004f7870 */
int __cdecl gm_CalcWorkMinutesBetween(int* startTime, int* endTime)
{
    pos14_7f4c00 cur;
    int v3;
    int minutes;
    int v5;
    int v6;
    int v7;
    float dayMinutes;
    if (gm_CompareGameTime(startTime, endTime) > 0) {
        return 0;
    }
    cur = *(pos14_7f4c00*) startTime;
    v3 = cur.a;
    v7 = endTime[0];
    if (v3 < v7) {
        dayMinutes = (*(unsigned short*) ((char*) &cur + 4) * 60 + *(int*) ((char*) &cur + 6));
        if (flt_360_0 > dayMinutes) goto clamp1;
        if (dayMinutes < flt_1380_0) {
        clamp1:
            dayMinutes = (flt_360_0 > dayMinutes ? flt_360_0 : dayMinutes);
        } else {
            dayMinutes = flt_1380_0;
        }
        v5 = dayMinutes;
        minutes = (flt_1380_0 - (float) v5);
        cur.a = v3 + 1;
        sim_SetSyncParams((int*) &cur, 6, 0, 0);
        v3 = cur.a;
    } else {
        minutes = 0;
    }
    if (v3 < v7) {
        v7 -= v3;
        do {
            dayMinutes = (float) minutes + flt_1020_0;
            minutes = dayMinutes;
        } while (--v7);
    }
    dayMinutes = (*(unsigned short*) ((char*) endTime + 4) * 60 + *(int*) ((char*) endTime + 6));
    if (flt_360_0 > dayMinutes) goto clamp2;
    if (dayMinutes < flt_1380_0) {
    clamp2:
        dayMinutes = (flt_360_0 > dayMinutes ? flt_360_0 : dayMinutes);
    } else {
        dayMinutes = flt_1380_0;
    }
    v5 = dayMinutes;
    dayMinutes = (*(unsigned short*) ((char*) &cur + 4) * 60 + *(int*) ((char*) &cur + 6));
    if (flt_360_0 > dayMinutes) goto clamp3;
    if (dayMinutes < flt_1380_0) {
    clamp3:
        dayMinutes = (flt_360_0 > dayMinutes ? flt_360_0 : dayMinutes);
    } else {
        dayMinutes = flt_1380_0;
    }
    v6 = dayMinutes;
    return (minutes - v6) + v5;
}
