#include <string.h>

#include "Develop/DieGildeAddOn/game/he_action_record.h"
typedef struct
{
    int type;
    int pad[0x86];
    int *ptr;
} SAVE_REC;

extern int __cdecl gm_CheckPrivilege(int cmd, int obj, void *rec);
extern unsigned short __cdecl gm_RandomMod(int limit);
extern void *__cdecl he_StartHandlungSearch(int a, int b, int c);
extern void *__cdecl he_fn_Handlung(void);
extern void *__cdecl gm_LookupEntityRecordById(int a);
extern int __cdecl ai_PreparePrivBeleidigung(int a0, int obj, void *rec, char *out, int a4);
extern int __cdecl ai_PreparePriv0x03(int a0, int obj, void *rec, char *out, int a4);
extern int __cdecl ai_PreparePrivErpressung(int a0, int obj, void *rec, char *out, int a4);
extern int __cdecl ai_PreparePrivFurchtEinfloessen(int a0, int obj, void *rec, char *out, int a4);
extern int __cdecl ai_PreparePrivWerbung(int a0, int obj, void *rec, char *out, int a4);

#if defined(REBREW_GOLDDE)
#define PRIV_TARGET_IDS_BEGIN 0x62a0f4
#define PRIV_TARGET_IDS_END 0x62a100
#elif defined(REBREW_GOLD)
#define PRIV_TARGET_IDS_BEGIN 0x600e3c
#define PRIV_TARGET_IDS_END 0x600e48
#else
#define PRIV_TARGET_IDS_BEGIN 0x67faa4
#define PRIV_TARGET_IDS_END 0x67fab0
#endif

/* ADDRESS: GOLDTL 0x004aa240 */
/* ADDRESS: GOLDDE 0x00498580 */
unsigned int __cdecl ai_SelectPrivTarget(int unused0, int entity, int unused2, char *request, int extraOut)
{
    SAVE_REC rec;
    int ids2[3];
    int ids1[3];
    int *src;
    int n1;
    int n2;
    int id;
    int sel;
    HE_ACTION_RECORD* q;
    int pick;
    int r;

    memset(&rec, 0, sizeof rec);
    n2 = 0;
    rec.ptr = 0;
    if (*(int *)(entity + 0x1c8) & 0x100)
    {
        q = he_StartHandlungSearch(1, 0, 0x45);
        while (q)
        {
            if (q->f_ac.s32 == *(int *)(entity + 4))
            {
                rec.ptr = (int *)gm_LookupEntityRecordById(q->f_b0);
                break;
            }
            q = he_fn_Handlung();
        }
    }
    if (*request == 0)
    {
        rec.type = 1;
        n1 = 0;
        for (src = (int *)PRIV_TARGET_IDS_BEGIN; (int)src < (int)PRIV_TARGET_IDS_END; src++)
        {
            if (gm_CheckPrivilege(*src, entity, &rec) & 2)
            {
                ids1[n1] = *src;
                n1++;
            }
        }
        if (rec.ptr != 0)
        {
            rec.type = 2;
            n2 = 0;
            for (src = (int *)PRIV_TARGET_IDS_BEGIN; (int)src < (int)PRIV_TARGET_IDS_END; src++)
            {
                if (gm_CheckPrivilege(*src, entity, &rec) & 2)
                {
                    ids2[n2] = *src;
                    n2++;
                }
            }
        }
        if (n1 != 0)
        {
            pick = 0;
            if (n2 != 0)
            {
                pick = gm_RandomMod(2);
            }
        }
        else
        {
            if (n2 == 0)
            {
                return 0;
            }
            pick = 1;
        }
        if (pick == 0)
        {
            rec.type = 1;
            id = ids1[gm_RandomMod(n1)];
            sel = 3;
            if (!(gm_CheckPrivilege(id, entity, &rec) & 2))
            {
                return 0;
            }
        }
        else
        {
            rec.type = 2;
            id = ids2[gm_RandomMod(n2)];
            sel = 4;
            if (!(gm_CheckPrivilege(id, entity, &rec) & 2))
            {
                return 0;
            }
        }
        r = 0;
        *request = 0x10;
        *(int *)(request + 4) = id;
        *(int *)(request + 8) = sel;
    }
    else if (*request == 0x10)
    {
        id = *(int *)(request + 4);
        rec.type = 1;
        if (gm_CheckPrivilege(id, entity, &rec) & 2)
        {
            *(int *)(request + 8) = 3;
        }
        else
        {
            rec.type = 2;
            if (!(gm_CheckPrivilege(id, entity, &rec) & 2))
            {
                return 0;
            }
            *(int *)(request + 8) = 4;
        }
    }
    else
    {
        return 0;
    }
    switch (id)
    {
    case 0:
        r = ai_PreparePrivBeleidigung(unused0, entity, &rec, request, extraOut);
        break;
    case 3:
        r = ai_PreparePriv0x03(unused0, entity, &rec, request, extraOut);
        break;
    case 4:
        r = ai_PreparePrivErpressung(unused0, entity, &rec, request, extraOut);
        break;
    case 7:
        r = ai_PreparePrivFurchtEinfloessen(unused0, entity, &rec, request, extraOut);
        break;
    case 8:
        r = ai_PreparePrivWerbung(unused0, entity, &rec, request, extraOut);
        break;
    }
    return (unsigned int)r;
}
