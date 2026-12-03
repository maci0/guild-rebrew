/*
 * Reconstruction of the native body at 0x00547770.
 *
 * Building-mix driven economic command selection. The function counts 256
 * building records by type and ownership, derives a command slot from the
 * world counter modulo five, applies randomised thresholds to pick one of the
 * counted groups, then creates or polls the request and serialises the
 * resulting command.
 *
 * The five case blocks share a shape: a mask of scarce-group bits, an optional
 * zero-count mask, a random pick against the threshold, then one command per
 * set bit.
 */

#include <string.h>

typedef int i32;
typedef unsigned int u32;
typedef unsigned short u2;
typedef unsigned char u8;
typedef unsigned int u4;

typedef struct { u8 kind; u8 unknown01[0x246]; u8 level; u8 unknown248[5]; } BuildingProtoEntry;
extern u8* lpGebaeudePROT;
extern char* lpGebaeudeINST;
extern char* gm_CityEntity;
extern int gm_DifficultyLevel;
extern int gm_GameTime;
extern unsigned char gm_ActiveTownIndex;

extern void *__cdecl memset(void *p, int v, u32 n);
int __cdecl rand(void);

int __cdecl gm_RandomMod();
float __cdecl gm_RandomFloat01();
int __cdecl cm_GetCommandStatus();
int __cdecl cm_GetCommandResult();
int __cdecl cm_BeginPacketFieldDelta();
int __cdecl cm_AppendPacketFieldDelta();
int __cdecl cm_RequestAllocSpieler();
int __cdecl cm_RequestMoveCredits();
int __cdecl cm_RequestChangeAttribute();
int __cdecl gm_GetRangeStatId();
int __cdecl gm_CalculateGebaeudeValue();
int __cdecl gm_GetTypeProductValue();
int __cdecl cm_StepCommandQueue();
int __cdecl gm_ReplenishPersonFunds();

#define REC_SIZE 0xa9

#define FIND_REC(T)                                                          \
    rp = (u8*) lpGebaeudeINST;                                                   \
    tb = lpGebaeudePROT;                                                   \
    wp = (u2*) gm_CityEntity;                                                   \
    for (m = 0; m < 0x100; m++, rp += REC_SIZE) {                            \
        if (*rp != 0) {                                                      \
            q = (u8*) &((BuildingProtoEntry*) tb)[*rp];                                 \
            if (*q == (T)) {                                                 \
                w = *(u2 *)(rp + 0x27);                                      \
                if ((w == 0xffff) || (w == *wp)) {                           \
                    break;                                                   \
                }                                                            \
            }                                                                \
        }                                                                    \
    }

#if defined(REBREW_GOLDDE)
#define IMM_WEIGHT_TBL 0x618d44
#define IMM_SLOT_F0C   0x79cd4c
#else
#define IMM_WEIGHT_TBL 0x665e68
#define IMM_SLOT_F0C   0x7f4cac
#endif

/* ADDRESS: GOLDTL 0x00547770 */
/* ADDRESS: GOLDDE 0x0052dcd0 */
void __cdecl ai_SpawnRoundImmigrants(void)
{
    int cnt2[33];
    int cnt[33];
    float thr;
    int n7a = 0;
    int n7b = 0;
    int sel = 0;
    int sw;
    int a;
    int b;
    int c;
    int wi;
    int j;
    int m;
    int u;
    int lvl;
    int e2;
    int *p;
    u2 r;
    u2 v;
    float p1;
    float p2;
    float p3;
    float p4;
    u8 *rp;
    u8 *tb;
    u8 *q;
    u8 t;
    u2 w;
    u2 *wp;

    wi = gm_DifficultyLevel;
    if (wi > 4)
        wi = 4;
    else if (wi <= 0)
        wi = 0;
    a = gm_GameTime / 4 + 1;
    thr = (float)a / ((float)a + *(float *)(wi * 4 + IMM_WEIGHT_TBL));
    gm_ReplenishPersonFunds();
    memset(cnt, 0, 0x84);
    memset(cnt2, 0, 0x84);
    rp = (u8*) lpGebaeudeINST;
    for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
        if (*rp != 0) {
            q = (u8*) &((BuildingProtoEntry*) lpGebaeudePROT)[*rp];
            t = *q;
            if (t < 0x21) {
                cnt[t]++;
                w = *(u2 *)(rp + 0x27);
                if ((w == 0xffff) || (w == *(u2*) gm_CityEntity)) {
                    cnt2[t]++;
                } else if (t == 7) {
                    if (*(u8 *)((u32)w * 0x21c + IMM_SLOT_F0C) == 0) {
                        n7a++;
                    } else {
                        n7b++;
                    }
                }
            }
        }
    }
    sw = gm_GameTime % 5;
    if (sw == 1) {
        int msk = 0;
        int zer = 0;
        a = cnt[4] - cnt2[4];
        c = cnt[16] - cnt2[16];
        b = cnt[19] - cnt2[19];
        sel = 0;
        if (a < 3) {
            msk |= 1;
        }
        if (a == 0) {
            zer |= 1;
        }
        if (b < 3) {
            msk |= 2;
        }
        if (b == 0) {
            zer |= 2;
        }
        if (c < 3) {
            msk |= 4;
        }
        if (c == 0) {
            zer |= 4;
        }
        if (zer != 0) {
            r = gm_RandomMod(3);
            for (j = 3; j != 0; j--) {
                if ((msk & (1 << r)) != 0) {
                    sel = 1 << r;
                    break;
                }
                r = ((r + 1) % 3);
            }
        } else {
            if (gm_RandomFloat01() > thr) {
                return;
            }
            if ((a + c > b * 2) && ((msk & 2) != 0)) {
                sel = 2;
            } else if (a + c >= b * 2) {
                sel = 1 << gm_RandomMod(3);
            } else if (a >= c) {
                if ((msk & 4) != 0) {
                    sel = 4;
                }
            } else if ((msk & 1) != 0) {
                sel = 1;
            }
        }
        if ((msk & sel) != 0) {
            if (sel == 1) {
                if (cnt[4] < 3) {
                    e2 = gm_GetTypeProductValue(0xb) * 2;
                    lvl = 6;
                } else {
                    FIND_REC(4);
                    if (m >= 0x100) {
                        return;
                    }
                    e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
                    lvl = gm_GetRangeStatId(0xb, (u32)((BuildingProtoEntry*) q)->level * 2 - 1);
                }
            } else if (sel == 2) {
                if (cnt[19] < 3) {
                    e2 = gm_GetTypeProductValue(0x2c) * 2;
                    lvl = 0x39;
                } else {
                    FIND_REC(0x13);
                    if (m >= 0x100) {
                        return;
                    }
                    e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
                    lvl = gm_GetRangeStatId(0xa, (u32)((BuildingProtoEntry*) q)->level * 2 - 1);
                }
            } else {
                e2 = gm_GetTypeProductValue(0x27) * 2;
                lvl = 0x2d;
            }
            u = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, lvl, 0, 0);
            if (u != -1) {
                while (cm_GetCommandStatus(u) == 0) {
                    cm_StepCommandQueue();
                }
            }
            if (cm_GetCommandStatus(u) == 1) {
                int two = 2;
                p = (int *)cm_GetCommandResult(u);
                cm_RequestMoveCredits(p[1], -1, gm_ActiveTownIndex, e2);
                cm_BeginPacketFieldDelta(p, p[1]);
                cm_AppendPacketFieldDelta(1, 1, 0xd, &two);
                cm_RequestChangeAttribute();
                return;
            }
            return;
        }
        return;
    }
    if (sw == 2) {
        int msk = 0;
        int zer = 0;
        p1 = 0.0f;
        if (cnt[18] > 0) {
            p1 = (float)cnt2[18] / (float)cnt[18];
        }
        p2 = 0.0f;
        if (cnt[21] > 0) {
            p2 = (float)cnt2[21] / (float)cnt[21];
        }
        p3 = 0.0f;
        if (cnt[20] > 0) {
            p3 = (float)cnt2[20] / (float)cnt[20];
        }
        p4 = 0.0f;
        if (cnt[14] > 0) {
            p4 = (float)cnt2[14] / (float)cnt[14];
        }
        sel = 0;
        if (1) {
            if ((cnt[18] < 3) || (p1 >= 0.5f)) {
                msk |= 1;
                if (cnt[18] == 0) {
                    zer |= 1;
                }
            }
            if ((cnt[21] < 3) || (p2 >= 0.5f)) {
                msk |= 2;
                if (cnt[21] == 0) {
                    zer |= 2;
                }
            }
            if ((cnt[20] < 3) || (p3 >= 0.5f)) {
                msk |= 4;
                if (cnt[20] == 0) {
                    zer |= 4;
                }
            }
            if ((cnt[14] < 3) || (p4 >= 0.5f)) {
                msk |= 8;
                if (cnt[14] == 0) {
                    zer |= 8;
                }
            }
        }
        if (zer == 0) {
            if (gm_RandomFloat01() > thr) {
                return;
            }
            r = gm_RandomMod(4);
            for (j = 4; j != 0; j--) {
                if ((msk & (1 << r)) != 0) {
                    sel = 1 << r;
                    break;
                }
                r = ((r + 1) % 4);
            }
        } else {
            sel = zer;
        }
        for (j = 0; j < 4; j++) {
            if ((sel & (1 << j)) == 0) {
                continue;
            }
            if (j == 0) {
                if (cnt[18] < 3) {
                    e2 = gm_GetTypeProductValue(0x29) * 2;
                    lvl = gm_GetRangeStatId(1, 1);
                } else {
                    FIND_REC(0x12);
                    if (m >= 0x100) {
                        return;
                    }
                    e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
                    lvl = gm_GetRangeStatId(1, (u32)((BuildingProtoEntry*) q)->level * 2 - 1);
                }
            } else if (j == 1) {
                if (cnt[21] < 3) {
                    e2 = gm_GetTypeProductValue(0x32) * 2;
                    lvl = gm_GetRangeStatId(3, 1);
                } else {
                    FIND_REC(0x15);
                    if (m >= 0x100) {
                        return;
                    }
                    e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
                    lvl = gm_GetRangeStatId(3, (u32)((BuildingProtoEntry*) q)->level * 2 - 1);
                }
            } else if (j == 2) {
                if (cnt[20] < 3) {
                    e2 = gm_GetTypeProductValue(0x2f) * 2;
                    lvl = gm_GetRangeStatId(2, 1);
                } else {
                    FIND_REC(0x14);
                    if (m >= 0x100) {
                        return;
                    }
                    e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
                    lvl = gm_GetRangeStatId(2, (u32)((BuildingProtoEntry*) q)->level * 2 - 1);
                }
            } else {
                if (cnt[14] < 3) {
                    e2 = gm_GetTypeProductValue(0x21) * 2;
                    lvl = gm_GetRangeStatId(5, 1);
                } else {
                    FIND_REC(0xe);
                    if (m >= 0x100) {
                        return;
                    }
                    e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
                    lvl = gm_GetRangeStatId(5, (u32)((BuildingProtoEntry*) q)->level * 2 - 1);
                }
            }
            u = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, lvl, 0,
                             gm_RandomMod(2));
            if (u != -1) {
                while (cm_GetCommandStatus(u) == 0) {
                    cm_StepCommandQueue();
                }
            }
            if (cm_GetCommandStatus(u) == 1) {
                int two = 2;
                p = (int *)cm_GetCommandResult(u);
                cm_RequestMoveCredits(p[1], -1, gm_ActiveTownIndex, e2);
                cm_BeginPacketFieldDelta(p, p[1]);
                cm_AppendPacketFieldDelta(1, 1, 0xd, &two);
                cm_RequestChangeAttribute();
            }
        }
        return;
    }
    if (sw == 3) {
        int msk = 0;
        int zer = 0;
        p1 = 0.0f;
        if (cnt[8] > 0) {
            p1 = (float)cnt2[8] / (float)cnt[8];
        }
        p2 = 0.0f;
        if (cnt[22] > 0) {
            p2 = (float)cnt2[22] / (float)cnt[22];
        }
        sel = 0;
        if ((cnt[8] < 3) || (p1 >= 0.5f)) {
            msk |= 1;
            if (cnt[8] == 0) {
                zer |= 1;
            }
        }
        if ((cnt[22] < 3) || (p2 >= 0.5f)) {
            msk |= 2;
            if (cnt[22] == 0) {
                zer |= 2;
            }
        }
        if (zer != 0) {
            sel = zer;
        } else {
            if (gm_RandomFloat01() > thr) {
                return;
            }
            r = gm_RandomMod(2);
            for (j = 2; j != 0; j--) {
                if ((msk & (1 << r)) != 0) {
                    sel = 1 << r;
                    break;
                }
                r = ((r + 1) % 2);
            }
        }
        for (j = 0; j < 2; j++) {
            if ((sel & (1 << j)) == 0) {
                continue;
            }
            if (j == 0) {
                if (cnt[8] < 3) {
                    e2 = gm_GetTypeProductValue(0x17) * 2;
                    lvl = gm_GetRangeStatId(6, 1);
                } else {
                    FIND_REC(8);
                    if (m >= 0x100) {
                        return;
                    }
                    e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
                    lvl = gm_GetRangeStatId(6, (u32)((BuildingProtoEntry*) q)->level * 2 - 1);
                }
            } else {
                if (cnt[22] < 3) {
                    e2 = gm_GetTypeProductValue(0x35) * 2;
                    lvl = gm_GetRangeStatId(4, 1);
                } else {
                    FIND_REC(0x16);
                    if (m >= 0x100) {
                        return;
                    }
                    e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
                    lvl = gm_GetRangeStatId(4, (u32)((BuildingProtoEntry*) q)->level * 2 - 1);
                }
            }
            u = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, lvl, 0,
                             gm_RandomMod(2));
            if (u != -1) {
                while (cm_GetCommandStatus(u) == 0) {
                    cm_StepCommandQueue();
                }
            }
            if (cm_GetCommandStatus(u) == 1) {
                int two = 2;
                p = (int *)cm_GetCommandResult(u);
                cm_RequestMoveCredits(p[1], -1, gm_ActiveTownIndex, e2);
                cm_BeginPacketFieldDelta(p, p[1]);
                cm_AppendPacketFieldDelta(1, 1, 0xd, &two);
                cm_RequestChangeAttribute();
            }
        }
        return;
    }
    if (sw == 0) {
        int msk = 0;
        int zer = 0;
        p1 = 0.0f;
        if (cnt[9] > 0) {
            p1 = (float)cnt2[9] / (float)cnt[9];
        }
        p2 = 0.0f;
        if (cnt[5] > 0) {
            p2 = (float)cnt2[5] / (float)cnt[5];
        }
        v = gm_RandomMod(2);
        sel = 0;
        if ((cnt[9] < 2) || (p1 >= 0.5f)) {
            msk |= 1;
            if (cnt[9] == 0) {
                zer |= 1;
            }
        }
        if ((cnt[7] < 2) || ((cnt[7] < 3) && ((n7a == 0) || (n7b == 0)))) {
            msk |= 2;
            if (cnt[7] == 0) {
                zer |= 2;
            }
        }
        if ((cnt[5] < 2) || (p2 >= 0.5f)) {
            msk |= 4;
            if (cnt[5] == 0) {
                zer |= 4;
            }
        }
        if (zer != 0) {
            sel = zer;
        } else {
            if (gm_RandomFloat01() > thr) {
                return;
            }
            r = gm_RandomMod(3);
            for (j = 3; j != 0; j--) {
                if ((msk & (1 << r)) != 0) {
                    sel = 1 << r;
                    break;
                }
                r = ((r + 1) % 3);
            }
        }
        for (j = 0; j < 3; j++) {
            if ((sel & (1 << j)) == 0) {
                continue;
            }
            if (j == 0) {
                if (cnt[9] < 2) {
                    e2 = gm_GetTypeProductValue(0x1a) * 2;
                    lvl = gm_GetRangeStatId(8, 1);
                } else {
                    FIND_REC(9);
                    if (m >= 0x100) {
                        return;
                    }
                    e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
                    lvl = gm_GetRangeStatId(8, (u32)((BuildingProtoEntry*) q)->level * 2 - 1);
                }
            } else if (j == 1) {
                if (n7a < n7b) {
                    v = 0;
                } else if (n7a > n7b) {
                    v = 1;
                }
                FIND_REC(7);
                if (m < 0x100) {
                    e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
                    lvl = gm_GetRangeStatId(7, (u32)((BuildingProtoEntry*) q)->level * 2 - 1);
                } else if (cnt[7] < 2) {
                    e2 = gm_GetTypeProductValue(0x14) * 2;
                    lvl = gm_GetRangeStatId(7, 1);
                } else {
                    e2 = gm_GetTypeProductValue(0x15) * 2;
                    lvl = gm_GetRangeStatId(7, 3);
                }
            } else {
                if (cnt[5] < 1) {
                    e2 = gm_GetTypeProductValue(0xe) * 2;
                    lvl = gm_GetRangeStatId(9, 1);
                } else {
                    FIND_REC(5);
                    if (m >= 0x100) {
                        return;
                    }
                    e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
                    lvl = gm_GetRangeStatId(9, (u32)((BuildingProtoEntry*) q)->level * 2 - 1);
                }
            }
            u = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, lvl, 0,
                             gm_RandomMod(2));
            if (u != -1) {
                while (cm_GetCommandStatus(u) == 0) {
                    cm_StepCommandQueue();
                }
            }
            if (cm_GetCommandStatus(u) == 1) {
                int two = 2;
                p = (int *)cm_GetCommandResult(u);
                cm_RequestMoveCredits(p[1], -1, gm_ActiveTownIndex, e2);
                cm_BeginPacketFieldDelta(p, p[1]);
                cm_AppendPacketFieldDelta(1, 1, 0xd, &two);
                cm_AppendPacketFieldDelta(1, 1, 0xc, &v);
                cm_RequestChangeAttribute();
            }
        }
        return;
    }
    if (sw == 4) {
        int msk = 0;
        int zer = 0;
        p1 = 0.0f;
        if (cnt[32] > 0) {
            p1 = (float)cnt2[32] / (float)cnt[32];
        }
        p2 = 0.0f;
        if (cnt[31] > 0) {
            p2 = (float)cnt2[31] / (float)cnt[31];
        }
        p3 = 0.0f;
        if (cnt[29] > 0) {
            p3 = (float)cnt2[29] / (float)cnt[29];
        }
        sel = 0;
        if ((cnt[32] < 3) || (p1 >= 0.5f)) {
            msk |= 1;
            if (cnt[32] == 0) {
                zer |= 1;
            }
        }
        if ((cnt[31] < 3) || (p2 >= 0.5f)) {
            msk |= 2;
            if (cnt[31] == 0) {
                zer |= 2;
            }
        }
        if ((cnt[29] < 3) || (p3 >= 0.5f)) {
            msk |= 4;
            if (cnt[29] == 0) {
                zer |= 4;
            }
        }
        if (zer != 0) {
            sel = zer;
        } else {
            if (gm_RandomFloat01() > thr) {
                return;
            }
            r = gm_RandomMod(3);
            for (j = 3; j != 0; j--) {
                if ((msk & (1 << r)) != 0) {
                    sel = 1 << r;
                    break;
                }
                r = ((r + 1) % 3);
            }
        }
        for (j = 0; j < 3; j++) {
            v = 0;
            if ((sel & (1 << j)) == 0) {
                continue;
            }
            if (j == 0) {
                v = gm_RandomMod(2);
                if (cnt[32] < 3) {
                    e2 = gm_GetTypeProductValue(0x51) * 2;
                    lvl = gm_GetRangeStatId(0xf, 1);
                } else {
                    FIND_REC(0x20);
                    if (m >= 0x100) {
                        return;
                    }
                    e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
                    lvl = gm_GetRangeStatId(0xf, (u32)((BuildingProtoEntry*) q)->level * 2 - 1);
                }
            } else if (j == 1) {
                if (cnt[31] < 3) {
                    e2 = gm_GetTypeProductValue(0x4e) * 2;
                    lvl = gm_GetRangeStatId(0xe, 1);
                } else {
                    FIND_REC(0x1f);
                    if (m >= 0x100) {
                        return;
                    }
                    e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
                    lvl = gm_GetRangeStatId(0xe, (u32)((BuildingProtoEntry*) q)->level * 2 - 1);
                }
            } else {
                if (cnt[29] < 3) {
                    e2 = gm_GetTypeProductValue(0x48) * 2;
                    lvl = gm_GetRangeStatId(0xd, 1);
                } else {
                    FIND_REC(0x1d);
                    if (m >= 0x100) {
                        return;
                    }
                    e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
                    lvl = gm_GetRangeStatId(0xd, (u32)((BuildingProtoEntry*) q)->level * 2 - 1);
                }
            }
            u = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, lvl, 0, v);
            if (u != -1) {
                while (cm_GetCommandStatus(u) == 0) {
                    cm_StepCommandQueue();
                }
            }
            if (cm_GetCommandStatus(u) == 1) {
                int two = 2;
                p = (int *)cm_GetCommandResult(u);
                cm_RequestMoveCredits(p[1], -1, gm_ActiveTownIndex, e2);
                cm_BeginPacketFieldDelta(p, p[1]);
                cm_AppendPacketFieldDelta(1, 1, 0xd, &two);
                cm_RequestChangeAttribute();
            }
        }
        return;
    }
    return;
}
