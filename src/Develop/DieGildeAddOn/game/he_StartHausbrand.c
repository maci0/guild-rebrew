#include <math.h>

typedef struct GameTime {
    short parts[7];
} GameTime;

extern GameTime g_7f4c00;
extern const double g_662a20;
extern const double g_662a08;
extern const float g_6628a0;

void *__cdecl gm_StartFilteredEntitySearch(int, int, int);
char *__cdecl gm_FindNearestBuildingByKind(char *, int);
void __cdecl he_FreeAction(char *);
void __cdecl d3_TransformPoint(char *, float *, float *);

/* ADDRESS: GOLDDE 0x00552e70 */
/* ADDRESS: GOLDTL 0x0056ce70 */
void __cdecl he_StartHausbrand(char *obj)
{
    float posA[4];
    float posB[4];
    double x, y, z;
    float distance;
    int i;
    char *entity;
    char *building;
    char *a;
    char *b;

    for (i = 0; i < 16; ++i)
        ((int *)(obj + 0xb8))[i] = -1;
    *(GameTime *)(obj + 0x52) = g_7f4c00;
    *(GameTime *)(obj + 0x60) = g_7f4c00;
    obj[0xb4] = 0;

    entity = gm_StartFilteredEntitySearch(1, 1, *(int *)(obj + 0xac));
    if (entity == 0) {
        he_FreeAction(obj);
        return;
    }

    building = gm_FindNearestBuildingByKind(entity, 3);
    if (building != 0) {
        a = *(char **)(entity + 0x61);
        d3_TransformPoint(a, (float *)(a + 0x4c), posA);
        b = *(char **)(building + 0x61);
        d3_TransformPoint(b, (float *)(b + 0x4c), posB);
        x = posA[0] - posB[0];
        y = posA[1] - posB[1];
        z = posA[2] - posB[2];
        distance = (float)sqrt(z * z + y * y + x * x) * g_662a20;
    } else {
        distance = g_6628a0;
    }
    if ((z = distance) > g_662a08)
        z = (float)g_662a08;
    z = (float)(z * *(int *)(obj + 0xb0));
    *(int *)(obj + 0x84) = -1;
    *(int *)(obj + 0xb0) = (int)z;
}
