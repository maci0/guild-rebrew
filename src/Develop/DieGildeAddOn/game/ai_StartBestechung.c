#include "Develop/Units/d2.v1/client_dialog_helpers.h"

int __cdecl abs(int);
int __cdecl ai_SelectBestMethod(int, int, int, Cmd*, Cmd*);
int __cdecl gm_QueryEntities(int, int, int, int, int);
int __cdecl gm_RandomMod(unsigned short);
float __cdecl gm_RandomFloat01(void);
int __cdecl gm_CalcPersonWealth(unsigned short);
float __cdecl gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);
unsigned char* __cdecl gm_LookupEntityRecordById(int);
int __cdecl ai_SelectRankedCandidates(unsigned short*, unsigned int, unsigned int*, float, float, unsigned short*);
int __cdecl amt_CollectOfficeCandidates(int, int, unsigned char**);
extern char* ai_FeudTargetEntity;
extern float flt_0_01;
extern double dbl_10;

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4852b0: addresses read from its body (D18) */
#define ADDR_7F4CA0 0x79cd40
#else
#define ADDR_7F4CA0 0x7f4ca0
#endif
/* ADDRESS: GOLDTL 0x00496810 */
/* ADDRESS: GOLDDE 0x004852b0 */
int __cdecl ai_StartBestechung(int targetSlot, short* ent, int mode, Cmd* out1, Cmd* out2, int extra)
{
    Cmd c1;
    Cmd c2;
    unsigned char* list[6];
    unsigned char* e;
    int strength;
    int count;
    int best;
    int i;
    int r;
    int lower;
    int upper;
    int chosen;
    float best_value;
    float value;

    (void)extra;
    if (mode != 0) return 0;
    if (*(int*)((char*)ent + 0x170) == 0 && *((char*)ent + 2) != 3) {
        c1.kind = 0;
        c1.f1 = 0;
        c1.f2 = 0;
        c1.f5 = 0x3f28f5c3;
        c2.kind = 0;
        c2.f1 = 0;
        c2.f2 = 0;
        r = ai_SelectBestMethod(9, *(unsigned short*)ent, 1, &c1, &c2);
        goto sent;
    }
    if ((*(unsigned int*)((char*)ent + 0x1e8) & 0x400) != 0 &&
        (unsigned short)gm_RandomMod(8) != 0) return 0;
    if (*((char*)ent + 2) == 3) {
        if ((*((unsigned char*)ent + 0x1e8) & 2) == 0) return 0;
    } else if (gm_QueryEntities(*(int*)(*(char**)((char*)ent + 0x170) + 0x5d), 2, 6, 0, 0x14) == 0) {
        c1.kind = 2;
        c1.f1 = 0x14;
        c1.f2 = 1;
        c1.f5 = 0x3e6147ae;
        c2.kind = 4;
        c2.f1 = *(int*)(*(char**)((char*)ent + 0x170) + 1);
        c2.f2 = 1;
        r = ai_SelectBestMethod(9, *(unsigned short*)ent, 1, &c1, &c2);
        goto sent;
    }
    strength = (int)((float)gm_GetSeasonTreasury(ent, gm_ActiveTownIndex) * 0.33f);
    if (out1->kind == 0) {
        if (*((unsigned char*)ent + 0x168) != 0) {
            best = -1;
            best_value = 100.0f;
            count = amt_CollectOfficeCandidates(*((unsigned char*)ent + 0x168), 6, list);
            if (count <= 0) return 0;
            for (i = 0; i < count; i++) {
                if (list[i] != (unsigned char*)ai_FeudTargetEntity) {
                    if ((value = gm_CalcEntityFavor(*(unsigned short*)ent, *(unsigned short*)list[i], 1)) < best_value) {
                        best_value = value;
                        best = i;
                    }
                }
            }
            if (best < 0) return 0;
            e = list[best];
        } else {
            if ((*(unsigned int*)((char*)ent + 0x1cc) & 0x1c000) != 0) return 0;
            mode = 0x10000500;
            if (ai_SelectRankedCandidates((unsigned short*)ent, 1, (unsigned int*)&mode, 0.0f, (float)(unsigned short)gm_RandomMod(0x19) + dbl_10, (unsigned short*)&targetSlot) == 0) return 0;
            e = (unsigned char*)ADDR_7F4CA0 + *(unsigned short*)&targetSlot * 0x21c;
        }
        if (e == 0) return 0;
        out1->kind = 7;
        out1->f1 = *(int*)(e + 4);
        out1->f2 = 1;
        if ((float)abs(gm_CalcPersonWealth(*(unsigned short*)ent) + gm_CalcPersonWealth(*(unsigned short*)e)) * 0.0007843137f > 1600.0f) {
            value = (float)abs(gm_CalcPersonWealth(*(unsigned short*)ent) + gm_CalcPersonWealth(*(unsigned short*)e)) * 0.0007843137f;
        } else {
            value = 1600.0f;
        }
        lower = (int)value;
        if (lower > strength) return 0;
        upper = strength;
        if (strength >= lower + 320000) upper = lower + 320000;
        out2->kind = 0x12;
        out2->f1 = 0;
        chosen = (int)(gm_RandomFloat01() * (upper - lower) + lower);
        out2->f2 = chosen;
        out2->f4 = (int)((float)(unsigned int)chosen * 500.0f / (float)(gm_CalcPersonWealth(*(unsigned short*)ent) + gm_CalcPersonWealth(*(unsigned short*)e)));
        return 9;
    }
    if (out1->kind != 7) return 0;
    e = gm_LookupEntityRecordById(out1->f1);
    if (e == 0 || e == (unsigned char*)ai_FeudTargetEntity) return 0;
    value = (float)strength * flt_0_01;
    if (!(value > 3200.0f)) value = 3200.0f;
    lower = (int)value;
    value = ((float)strength * 0.15f < 160000.0f) ? (float)strength * 0.15f : 160000.0f;
    out2->kind = 0x12;
    out2->f1 = 0;
    chosen = (int)(gm_RandomFloat01() * ((int)value - lower) + lower);
    out2->f2 = chosen;
    out2->f4 = (int)((float)(unsigned int)chosen * 500.0f / (float)(gm_CalcPersonWealth(*(unsigned short*)ent) + gm_CalcPersonWealth(*(unsigned short*)e)));
    return 9;

sent:
    if (r != 0) {
        *out1 = c1;
        *out2 = c2;
    }
    return r;
}
