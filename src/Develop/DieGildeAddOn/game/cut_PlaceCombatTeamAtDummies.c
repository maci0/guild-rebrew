#include "Develop/DieGildeAddOn/game/game_data.h"
extern float d3_UnitAxisVectors[3];
extern void *__cdecl gm_LookupEntityRecordIn32SlotTable(int);
extern void *__cdecl gm_GetEquippedCombatGear(void *);
extern int __cdecl sprintf(char *, unsigned long, int, int);
extern void *__cdecl d3_FindSceneObject(int, int, int, char *);
extern int __cdecl d3_TransformPoint(void *, void *, float *);
extern char __cdecl d3sm_3D2SuperMap(void *, float *, int *, int *, float *);
extern int __cdecl ch_FindWalkableCell(void *, float *, float *, int, int, int *, int *, int, int);
extern int __cdecl d3_GridPointToWorld(void *, int, int, float *);
extern int __cdecl ch_SetPosition(void *, float *, int);
extern int __cdecl d3_TransformDirection(void *, float *, float *);
extern float __cdecl d3_SignedPlanarAngle(float *, float *);
extern void __cdecl d3_SetObjectRotation(void *, float *);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4bff70: addresses read from its body (D18) */
#define ADDR_68BCD8 0x636310
#define ADDR_68BCC4 0x6362fc
#elif defined(REBREW_GOLD) /* Gold twin GOLD 0x4d1c20: native pushes at 0x4d1cad/0x4d1cd1 */
#define ADDR_68BCD8 0x60d060
#define ADDR_68BCC4 0x60d04c
#else
#define ADDR_68BCD8 0x68bcd8
#define ADDR_68BCC4 0x68bcc4
#endif
/* ADDRESS: GOLDTL 0x004d2c80 */
/* ADDRESS: GOLDDE 0x004bff70 */
void __cdecl cut_PlaceCombatTeamAtDummies(int *arr, int teamTag)
{
    char buf[0x100]; float direction[3], position[4], rotation[3], height;
    void *floor, *actor, *dummy, *p;
    int j, v, ok, col, row, x, y, special = 1, ordinary = 1;
    unsigned long *q;

    floor = *(void **)(d3_ActiveScene + 0xb0);
    for (j = 0; j < 0x10; j++) {
        v = arr[j];
        if (v == -1)
            continue;
        actor = gm_LookupEntityRecordIn32SlotTable(v);
        if (actor == 0)
            continue;
        p = gm_GetEquippedCombatGear(actor);
        q = (unsigned long *)p;
        if (q != 0 && (*q == 0x174 || *q == 0x176 || *q == 0x15e || *q == 0x160)) {

            sprintf(buf, ADDR_68BCD8, teamTag, special++);


        } else {
            sprintf(buf, ADDR_68BCC4, teamTag, ordinary++);
        }
        dummy = d3_FindSceneObject(0, 0x100, 0, buf);
        if (dummy == 0)
            continue;
        d3_TransformPoint(dummy, (char *)dummy + 0x4c, position);
        ok = d3sm_3D2SuperMap(floor, position, &col, &row, &height);
        if (!ok)
            return;
        p = (char *)*(void **)((char *)*(void **)((char *)actor + 0x184) + 0x34) + 0x4c;
        ch_FindWalkableCell(floor, p, p, col, row, &x, &y, 2, 0);
        d3_GridPointToWorld(floor, x, y, position);
        ch_SetPosition(*(void **)((char *)actor + 0x184), position, 1);
        rotation[0] = 0.0f; rotation[1] = 0.0f; rotation[2] = 0.0f; d3_TransformDirection(dummy, d3_UnitAxisVectors, direction);
        rotation[1] = d3_SignedPlanarAngle(d3_UnitAxisVectors, direction);
        d3_SetObjectRotation(*(void **)((char *)*(void **)((char *)actor + 0x184) + 0x34), rotation);
    }
    return;
}
