#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char str_Sensenmann[11];
extern char str_sensenmann_baf[16];
extern float d3_UnitAxisVectors[3];
extern volatile int gm_GameTicks;

extern int gm_ResolveEntityById(void **a0, int a1, int a2, int a3);
extern void d3_SelectSceneContext(int a0, int a1);
extern void d3_TransformPoint(int a0, int a1, float *a2);
extern float d3_WrapYawDelta(float *a0, float *a1);
extern int d3_CreateSceneModelObject(int a0, float *a1, float *a2, char *a3);
extern void d3_ApplyObjectAnimation(int a0, char *a1, int a2);

typedef struct
{
    float x;
    float y;
    float z;
    float w;
} VEC;

#if defined(REBREW_GOLD)
#define SENS_MODEL_OFS 0x10
#define SENS_FLAG0_OFS 0x211
#define SENS_FLAG0_AND 0xfd
#define SENS_FLAG1_OFS 0x212
#define SENS_FLAG1_OR 0xc
#define SENS_FLAG2_OFS 0x213
#define SENS_FLAG2_AND 0xfb
#else
#define SENS_MODEL_OFS 0x318
#define SENS_FLAG0_OFS 0x214
#define SENS_FLAG0_AND 0x7f
#define SENS_FLAG1_OFS 0x216
#define SENS_FLAG1_OR 3
#define SENS_FLAG2_OFS 0x217
#define SENS_FLAG2_AND 0xfe
#endif


/* ADDRESS: GOLDTL 0x00558370 */
/* ADDRESS: GOLDDE 0x0053e6d0 */
/* ADDRESS: GOLD 0x005502c0 */
int he_SpawnSensenmann(char* action)
{
    int savedContext;
    int v3;
    int v5;
    int v6;
    int v7;
    void *out;
    int v1;
    VEC cur;
    VEC pos;
    VEC rot;
    VEC dir;

    savedContext = d3_CurrentContextIndex;
    d3_SelectSceneContext(0, 1);
    v3 = (int)action;
    gm_ResolveEntityById(&out, 0, 0, ((HE_ACTION_RECORD*) v3)->f_b0);
    v5 = (int)out;
    if (v5 == 0)
        goto fail;
    v1 = *(int *)(v5 + 0x61);
    if (!v1 || !(v1 = *(int *)(v1 + 0x1cc)) || !*(int *)(v1 + SENS_MODEL_OFS))
        goto fail;

    {
        v6 = v5;
        gm_ResolveEntityById(&out, 0, 0, ((HE_ACTION_RECORD*) v3)->f_b4.s32);
        v5 = (int)out;
        if (v5 == 0)
            goto fail;
        v1 = *(int *)(v5 + 0x61);
        if (!v1 || !(v1 = *(int *)(v1 + 0x1cc)) || !*(int *)(v1 + SENS_MODEL_OFS))
            goto fail;
        v7 = v5;

        if (((HE_ACTION_RECORD*) v3)->f_c4.s32 == 0)
        {
            d3_TransformPoint(*(int *)(v6 + 0x61), *(int *)(v6 + 0x61) + 0x4c,
                &cur.x);
            cur.y = cur.y + *(float *)(*(int *)(*(int *)(*(int *)(v6 + 0x61)
                + 0x1cc) + SENS_MODEL_OFS) + 0x1d4) + 80.0f;
            d3_TransformPoint(*(int *)(v7 + 0x61), *(int *)(v7 + 0x61) + 0x4c,
                &pos.x);
            pos.y = pos.y + *(float *)(*(int *)(*(int *)(*(int *)(v7 + 0x61)
                + 0x1cc) + SENS_MODEL_OFS) + 0x1d4) + 80.0f;
            rot.x = 0;
            rot.y = 0;
            rot.z = 0;
            dir.x = pos.x - cur.x;
            dir.y = pos.y - cur.y;
            dir.z = pos.z - cur.z;
            rot.y = d3_WrapYawDelta(d3_UnitAxisVectors, &dir.x);
        }
        else
        {
            *(int *)&rot.x = *(int *)(v3 + 0xe0);
            *(int *)&rot.y = *(int *)(v3 + 0xe4);
            *(int *)&rot.z = *(int *)(v3 + 0xe8);
            *(int *)&cur.x = ((HE_ACTION_RECORD*) v3)->f_d0.s32;
            *(int *)&cur.y = *(int *)(v3 + 0xd4);
            *(int *)&cur.z = *(int *)(v3 + 0xd8);
            d3_TransformPoint(*(int *)(v7 + 0x61), *(int *)(v7 + 0x61) + 0x4c,
                &pos.x);
            pos.y = pos.y + *(float *)(*(int *)(*(int *)(*(int *)(v7 + 0x61)
                + 0x1cc) + SENS_MODEL_OFS) + 0x1d4) + 80.0f;
            dir.x = pos.x - cur.x;
            dir.y = pos.y - cur.y;
            dir.z = pos.z - cur.z;
        }
        v5 = d3_CreateSceneModelObject(0, &cur.x, &rot.x, str_Sensenmann);
        ((HE_ACTION_RECORD*) v3)->f_c8.s32 = v5;
        if (v5 == 0)
        {
            d3_SelectSceneContext(savedContext, 1);
            return 0;
        }
        {
        ((HE_ACTION_RECORD*) v3)->f_c4.s32 = 1;
        *(int *)(v3 + 0xe0) = *(int *)(v5 + 0x84);
        *(int *)(v3 + 0xe4) = *(int *)(v5 + 0x88);
        *(int *)(v3 + 0xe8) = *(int *)(v5 + 0x8c);
        ((HE_ACTION_RECORD*) v3)->f_d0.s32 = *(int *)(v5 + 0x4c);
        *(int *)(v3 + 0xd4) = *(int *)(v5 + 0x50);
        *(int *)(v3 + 0xd8) = *(int *)(v5 + 0x54);
        *(unsigned char *)(v5 + SENS_FLAG0_OFS) = *(unsigned char *)(v5 + SENS_FLAG0_OFS) & SENS_FLAG0_AND;
        *(unsigned char *)(((HE_ACTION_RECORD*) v3)->f_c8.s32 + SENS_FLAG1_OFS) = *(unsigned char *)(((HE_ACTION_RECORD*) v3)->f_c8.s32 + SENS_FLAG1_OFS) | SENS_FLAG1_OR;
        *(unsigned char *)(((HE_ACTION_RECORD*) v3)->f_c8.s32 + SENS_FLAG2_OFS) = *(unsigned char *)(((HE_ACTION_RECORD*) v3)->f_c8.s32 + SENS_FLAG2_OFS) & SENS_FLAG2_AND;
        d3_ApplyObjectAnimation(((HE_ACTION_RECORD*) v3)->f_c8.s32, str_sensenmann_baf, 1);
        ((HE_ACTION_RECORD*) v3)->f_ec = gm_GameTicks;
        d3_SelectSceneContext(savedContext, 1);
        return 1;
        }
    }
fail:
    d3_SelectSceneContext(savedContext, 1);
    return 0;
}
