extern char str_cd2_satisfaktion_mp3[21];
extern char str_cd2_DerSeuchenzug_mp3[22];
extern char str_duell_sfx_sbf[14];
extern char str_duell_sbf[10];
extern char str_cutscenes_duell_enter_DUELL_esc[32];
extern char str_ob_PISTOLE[11];
extern char str_DUELL_INTRO_NEU_0_d[21];
extern char str_dummy_DUELL_START_A[20];
extern char str_dummy_DUELL_SCHUSS_A[21];
extern char str_dummy_DUELL_START_B[20];
extern char str_dummy_DUELL_SCHUSS_B[21];
extern char str_dummy_DUELL_BETRUG_A[21];
extern char str_dollar_A[3];
extern char str_dummy_DUELL_BETRUG_B[21];
extern char str_B[2];
extern char str_A[2];
extern char str_cut_MainDuell_Could_not_create_character[44];
/* cut_MainDuell — duel cutscene driver: creates the two duelant entities from
   the 0x21c-byte entity snapshots, builds the intro dialog pages and scores the
   duel. */
typedef struct {
    int  id;                /* +0x000  entity id (low word used) */
    int  idx;               /* +0x004  lookup key for gm_FindPlayerById */
    char pad8[0x1c];
    int  acc;               /* +0x024  accumulated duel score */
    char pad28[0x15c];
    int  entity;            /* +0x184  created entity object */
    char pad188[0x94];
} Snap;                     /* 0x21c */

typedef struct {
    int v[6];
} Chunk24;

extern int cut_SkipMode;
extern unsigned char cut_DuelHitPointsDeltaB;
extern unsigned char cut_DuelHitPointsDeltaA;
extern unsigned char cut_DuelAccuracyBoostA;
extern unsigned char cut_DuelAccuracyBoostB;
extern unsigned char cut_DuelDamageReductionA;
extern unsigned char cut_DuelDamageReductionB;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int cut_DuelHudFormId;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/Units/d3/d3_object.h"
extern int cut_DuelFighterA;
extern int cut_DuelFighterB;
extern int gm_GameTime;
extern int gm_SlotTableKindView[768];
extern char str_empty[];

unsigned short __cdecl gm_RandomMod(int a);
char* __cdecl gm_LookupEntityRecordById(int id);
void __cdecl cut_ResetEventSlots(void* event);
int __cdecl gm_GetSeason(int* p);
int __cdecl d3_BlendSceneLightingPreset(unsigned int a0, float t, float scale, int a3);
void __cdecl msx_StartMusicIfAllowed(char* s);
void* __cdecl sb_LoadSampleBank(char* name, int init);
int __cdecl sb_LoadLocalizedSampleBank(char* name, int x);
int __cdecl cut_PlayEventScript(char* name);
int __cdecl ch_SpawnEntityCharacter(char* a0, int a1, int* a2, int* a3, int a4, int* a5);
int __cdecl d2_SetForm(int k, int i);
int __cdecl io_AppendText(char*, ...);
int __cdecl sprintf(char* out, char* fmt, ...);
int __cdecl d3snd_PlaySoundEffectIfAllowed(int a, int b, char* c, int d);
int __cdecl sb_CheckVoicePlaying(int* a);
char* __cdecl d3_FindSceneObject(int o, int flags, int ptr, char* name);
char* __cdecl ch_CreateAction(char* e, int kind, int p);
char* __cdecl ch_CreateQueuedAction(char* e, int a, int b, int c, int d);
int __cdecl d3snd_PlaySoundEffect(int a, int b, int c, int d);
void __cdecl cm_RequestCopyEntityData(int a, int b, int c, int d);
void __cdecl cut_RunTurnRound(unsigned int* a0, int a1);
int __cdecl gm_FindPlayerById(int a1);
int __cdecl cut_RandMod(int n);
void __cdecl cut_PlayDuelIntroMove(char* a, char* b, char* c);
int __cdecl srv_GetEntityOfficeSlot(char* ent, int* role, int* slot);
int __cdecl amt_SendOfficeCommand(int id, int ea, int eb, int x1, int x2);
void __cdecl io_FormatTextBuffer(char* out, int id, int a, int b);
int __cdecl he_PostEntityMessage(int id, int arg, char* t1, int flags, int value, char* t2);
int __cdecl cut_DestroyActiveCharacter(int a);
void __cdecl evt_StopScriptIfActive(int a);
void __cdecl sb_ReleaseSampleBank(char* p);
void __cdecl ReportClientMessage(char* msg);
int __cdecl msx_RestoreMusicIfAllowed(void);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4cd040: addresses read from its body (D18) */
#define ADDR_68BD14 0x636364
#define ADDR_68CC9C 0x6a0003
#elif defined(REBREW_GOLD) /* Gold twin GOLD 0x4ded10: native pushes at 0x4def66 and 0x4df818/0x4df91a */
#define ADDR_68BD14 0x60d09c
#define ADDR_68CC9C 0x60e01c
#else
#define ADDR_68BD14 0x68bd14
#define ADDR_68CC9C 0x68cc9c
#endif
#if defined(REBREW_GOLDDE)
#define DUEL_SPAWN_B 0x637400
#define DUEL_SPAWN_A 0x6373e8
#define DUEL_INTRO 0x637348
#define DUEL_BETRUG 0x637314
#define DUEL_QUEUED 0x4cc970
#define DUEL_SNAPSHOT 0x637264
#define DUEL_BOTH 0x6372dc
#define DUEL_SCAN_END 0x802142
#elif defined(REBREW_GOLD)
#define DUEL_SPAWN_B 0x60e150
#define DUEL_SPAWN_A 0x60e138
#define DUEL_INTRO 0x60e098
#define DUEL_BETRUG 0x60e064
#define DUEL_QUEUED 0x4de640
#define DUEL_SNAPSHOT 0x60dfb4
#define DUEL_BOTH 0x60e02c
#define DUEL_SCAN_END 0x7d5f82
#else
#define DUEL_SPAWN_B 0x68cdd0
#define DUEL_SPAWN_A 0x68cdb8
#define DUEL_INTRO 0x68cd18
#define DUEL_BETRUG 0x68cce4
#define DUEL_QUEUED 0x4dff50
#define DUEL_SNAPSHOT 0x68cc34
#define DUEL_BOTH 0x68ccac
#define DUEL_SCAN_END 0x85a0a2
#endif
/* ADDRESS: GOLDTL 0x004e0620 */
/* ADDRESS: GOLDDE 0x004cd040 */
void __cdecl cut_MainDuell(char* a0)
{
    int keepB;
    int bank;
    char* other;
    int event;
    int keepA;
    int snd;
    char scene[6][0x20] = {
        { "duell.ed3" }, { "duell.ed3" }, { "duell.ed3" },
        { "duell.ed3" }, { "duell.ed3" }, { "duell.ed3" }
    };
    int outS[6];
    Snap sA;
    Snap sB;
    int outR[6];
    char buf1[0xc8];
    char buf2[0x400];
    char* e1;
    char* e2;
    char* p;
    char* e;
    char* q;
    int sel;
    int sel0;
    int lvl;
    int i;
    int j;
    int n;
    int t;

    keepA = 0;
    keepB = 0;
    sel0 = gm_RandomMod(3) - 5;
    other = 0;
    e1 = gm_LookupEntityRecordById(*(int*) (a0 + 0x34));
    e2 = gm_LookupEntityRecordById(*(int*) (a0 + 0x38));
    if (e1 == 0 || e2 == 0)
        goto fail;
    if (cut_SkipMode != 0) {
        cut_HandleDuellOfficeLoss(a0);
        return;
    }
    cut_ResetEventSlots(a0);
    lvl = (signed char) a0[0x7c];
    cut_StartSceneCutscene(scene[lvl]);
    cut_InitShufflePool(0xa);
    d3_UpdateSeasonTextures();
    sel = gm_GetSeason(&gm_GameTime);
    if (sel == 3)
        sel = 0;
    else if (sel == 0 || sel == 2)
        sel = 1;
    else if (sel == 1)
        sel = 2;
    d3_BlendSceneLightingPreset(sel, 0.0f, 1.0f, 1);
    d3_InterpolateSceneFog(0, 1, 0.0f);
    d3_ResetActionTimers();
    if (sel == 0)
        msx_StartMusicIfAllowed(str_cd2_satisfaktion_mp3);
    else if (sel == 1)
        msx_StartMusicIfAllowed(str_cd2_DerSeuchenzug_mp3);
    else
        msx_StartMusicIfAllowed((char*) ADDR_68BD14);

    snd = (int) sb_LoadSampleBank(str_duell_sfx_sbf, 0);
    bank = sb_LoadLocalizedSampleBank(str_duell_sbf, 0);
    event = cut_PlayEventScript(str_cutscenes_duell_enter_DUELL_esc);

    e1 = gm_LookupEntityRecordById(*(int*) (a0 + 0x34));
    e2 = gm_LookupEntityRecordById(*(int*) (a0 + 0x38));
    sB = *(Snap*) e1;
    sA = *(Snap*) e2;
    cut_DuelFighterB = (int) &sB;
    cut_DuelFighterA = (int) &sA;
    cut_DuelHitPointsDeltaB = 0;
    cut_DuelHitPointsDeltaA = 0;
    ch_SpawnEntityCharacter((char*) &sB, d3_CurrentContextIndex, 0, 0, 0, (int*) DUEL_SPAWN_B);
    ch_SpawnEntityCharacter((char*) &sA, d3_CurrentContextIndex, 0, 0, 0, (int*) DUEL_SPAWN_A);
    if (sB.entity != 0 && sA.entity != 0) {
    ch_SetBodyAttachment((char*) sB.entity, 2, str_ob_PISTOLE);
    *(unsigned char*) (sB.entity + 0x240) = 4;
    ch_SetBodyAttachment((char*) sA.entity, 2, str_ob_PISTOLE);
    *(unsigned char*) (sA.entity + 0x240) = 4;

    i = 0;
    lvl = lvl * 3 + 0x10cb;
    do {
        d2_SetForm(cut_DuelHudFormId, 0);
        io_AppendText(str_dollar_C);
        io_AppendText((char*) (lvl + i));
        sprintf(buf1, str_DUELL_INTRO_NEU_0_d, i);
        p = (char*) d3snd_PlaySoundEffectIfAllowed(-7, 0, buf1, -1);
        if (p != 0) {
            while (sb_CheckVoicePlaying((int*) p) != 0)
                cut_WaitTicks(2);
        }
        i++;
    } while (i < 3);

    ch_QueueWalkToDummy((char*) sB.entity, d3_FindSceneObject(0, 0x100, 0, str_dummy_DUELL_START_A));
    ch_CreateAction((char*) sB.entity, 0x35, d3_FindSceneObject(0, 0x100, 0, str_dummy_DUELL_SCHUSS_A));
    ch_QueueWalkToDummy((char*) sA.entity, d3_FindSceneObject(0, 0x100, 0, str_dummy_DUELL_START_B));
    ch_CreateAction((char*) sA.entity, 0x35, d3_FindSceneObject(0, 0x100, 0, str_dummy_DUELL_SCHUSS_B));

    d2_SetForm(cut_DuelHudFormId, 0);
    io_AppendText(str_dollar_C);
    io_AppendText((char*) (0x10dd));
    cut_WaitTicks(4);
    io_AppendText(str_dollar_C);
    d3snd_PlaySoundEffect(-7, 0, DUEL_INTRO, -1);

    cut_RunTurnRound((unsigned int*) a0, 0);
    e = (char*) gm_FindPlayerById(sB.idx);
    if (*(unsigned char*) (e + 0x94) == 1)
        p = d3_FindSceneObject(0, 0x100, 0, str_dummy_DUELL_BETRUG_A);
    else
        p = d3_FindSceneObject(0, 0x100, 0, str_dummy_DUELL_SCHUSS_A);
    ch_QueueWalkToDummy((char*) sB.entity, p);
    ch_CreateAction((char*) sB.entity, 0x35, *(int*) (sA.entity + 0x34));
    if (*(unsigned char*) (e + 0x94) == 1) {
        t = gm_NextCyclicShuffledIndex(6);
        d2_SetForm(cut_DuelHudFormId, 0);
        io_AppendText((char*) (t + 0x10df));
        io_AppendText(str_dollar_A);
        d3snd_PlaySoundEffect(sel0, bank, DUEL_BETRUG, t);
        p = ch_CreateQueuedAction((char*) sB.entity, DUEL_QUEUED, 6, 0x2e, 1);
        *(int*) (p + 0x180) = (int) &sB;
        *(int*) (p + 0x17c) = (int) &sA;
        *(Chunk24*) (p + 0xf0) = *(Chunk24*) DUEL_SNAPSHOT;
        keepA = 1;
    }

    e = (char*) gm_FindPlayerById(sA.idx);
    if (*(unsigned char*) (e + 0x94) == 1)
        p = d3_FindSceneObject(0, 0x100, 0, str_dummy_DUELL_BETRUG_B);
    else
        p = d3_FindSceneObject(0, 0x100, 0, str_dummy_DUELL_SCHUSS_B);
    ch_QueueWalkToDummy((char*) sA.entity, p);
    ch_CreateAction((char*) sA.entity, 0x35, *(int*) (sB.entity + 0x34));
    if (*(unsigned char*) (e + 0x94) == 1) {
        t = gm_NextCyclicShuffledIndex(6);
        d2_SetForm(cut_DuelHudFormId, 0);
        io_AppendText((char*) (t + 0x10df));
        d3snd_PlaySoundEffect(sel0, bank, DUEL_BETRUG, t);
        p = ch_CreateQueuedAction((char*) sA.entity, DUEL_QUEUED, 6, 0x2e, 1);
        *(int*) (p + 0x180) = (int) &sA;
        *(int*) (p + 0x17c) = (int) &sB;
        *(Chunk24*) (p + 0xf0) = *(Chunk24*) DUEL_SNAPSHOT;
        keepB = 1;
    }

    cut_WaitTicks(6);
    j = 0;
    cut_DuelFinishedFlag = 0;
    while (j < 3) {
        if (cut_DuelFinishedFlag != 0)
            break;
        cut_RunTurnRound((unsigned int*) a0, (int) a0);
        e = (char*) gm_FindPlayerById(sA.idx);
        cut_DuelAccuracyBoostA = 0;
        cut_DuelAccuracyBoostB = 0;
        cut_DuelDamageReductionA = 0;
        cut_DuelDamageReductionB = 0;
        if (*(unsigned char*) (e + 0x94) == 2 || *(unsigned char*) (e + 0x94) == 3) {
            cut_PlayDuelIntroMove((char*) &sA, (char*) &sB, str_B);
            cut_PlayDuelIntroMove((char*) &sB, (char*) &sA, str_A);
        } else {
            cut_PlayDuelIntroMove((char*) &sB, (char*) &sA, str_A);
            cut_PlayDuelIntroMove((char*) &sA, (char*) &sB, str_B);
        }
        if ((cut_DuelAccuracyBoostA != 0 || cut_DuelDamageReductionA != 0) && (cut_DuelAccuracyBoostB != 0 || cut_DuelDamageReductionB != 0)) {
            t = cut_RandMod(9);
            d2_SetForm(cut_DuelHudFormId, 0);
            io_AppendText((char*) (t + 0x1113));
            d3snd_PlaySoundEffect(-5, 0, DUEL_BOTH, t);
            cut_WaitTicks(5);
        }
        d2_SetForm(cut_DuelHudFormId, 0);
        io_AppendText(str_dollar_C);
        j++;
    }
    if (cut_DuelFinishedFlag != 0) {
        if (gm_GetEntityHealthRatio((char*) &sB) > gm_GetEntityHealthRatio((char*) &sA))
            p = (char*) &sA;
        else {
            other = p = (char*) &sB;
        }
        d2_SetForm(cut_DuelHudFormId, 0);
        io_AppendText(str_dollar_C);
        n = *(unsigned short*) p;
        io_AppendText((char*) (0x111d), n, n);
        cut_WaitTicks(5);
    } else {
        d2_SetForm(cut_DuelHudFormId, 0);
        io_AppendText(str_dollar_C);
        io_AppendText((char*) (0x111c));
        p = other;
    }

    d2_SetForm(cut_DuelHudFormId, 0);
    io_AppendText(str_dollar_C);
    if (keepA == 0) {
        if (cut_DuelHitPointsDeltaB != 0) {
            io_AppendText((char*) (0x111e), sB.id & 0xffff);
            gm_ApplyEntityHealthDelta(sB.id, ((cut_DuelHitPointsDeltaB & 0xff) * 5.0));
            sB.acc = ((cut_DuelHitPointsDeltaB & 0xff) * 5.0 + sB.acc);
        } else {
            io_AppendText((char*) (0x111f), sB.id & 0xffff, sB.id & 0xffff);
        }
    } else {
        if (cut_DuelHitPointsDeltaB != 0)
            io_AppendText((char*) (0x1120), sB.id & 0xffff);
        else
            io_AppendText((char*) (0x1121), sB.id & 0xffff);
    }
    cut_WaitTicks(4);

    d2_SetForm(cut_DuelHudFormId, 0);
    io_AppendText(str_dollar_C);
    if (keepB == 0) {
        if (cut_DuelHitPointsDeltaA != 0) {
            io_AppendText((char*) (0x111e), sA.id & 0xffff);
            gm_ApplyEntityHealthDelta(sA.id, ((cut_DuelHitPointsDeltaA & 0xff) * 5.0));
            sA.acc = ((cut_DuelHitPointsDeltaA & 0xff) * 5.0 + sA.acc);
        } else {
            io_AppendText((char*) (0x111f), sA.id & 0xffff, sA.id & 0xffff);
        }
    } else {
        if (cut_DuelHitPointsDeltaA != 0)
            io_AppendText((char*) (0x1120), sA.id & 0xffff);
        else
            io_AppendText((char*) (0x1121), sA.id & 0xffff);
    }
    cut_WaitTicks(4);

    d2_SetForm(cut_DuelHudFormId, 0);
    io_AppendText(str_dollar_C);
    if (p != 0) {
        if (*(unsigned char*) (p + 0x166) != 0) {
            io_AppendText((char*) (0x1123 + *(unsigned char*) (p + 9)), *(unsigned short*) p);
            d3snd_PlaySoundEffect(-8, 0, (int) ADDR_68CC9C, *(unsigned char*) (p + 9) + 1);
            if (srv_GetEntityOfficeSlot(p, outR, outS) != 0) {
                if (*(int*) (a0 + 0xc) == *(int*) (gm_EntityIdField + (gm_LocalPlayerSlot & 0xffff) * 0x21c)) {
                    amt_SendOfficeCommand(outS[0], 0, 0, 4, 0xff);
                    q = (char*) gm_SlotTableKindView;
                    do {
                        if (*q == 6 || *q == 7) {
                            io_FormatTextBuffer(buf2, 0x10c7, *(unsigned short*) p,
                                (*(unsigned char*) (p + 9) != 0) + 0x10c8);
                            he_PostEntityMessage(*(int*) (q + 2), -1, buf2, 0, 0x5fe,
                                str_empty);
                        }
                        q += 0x21c;
                    } while ((int) q < DUEL_SCAN_END);
                }
            }
        }
    } else {
        io_AppendText((char*) (0x1122), sB.id & 0xffff, sA.id & 0xffff);
        d3snd_PlaySoundEffect(-8, 0, (int) ADDR_68CC9C, 0);
    }

    cut_WaitTicks(5);
    if (*(int*) (gm_EntityIdField + (gm_LocalPlayerSlot & 0xffff) * 0x21c) == *(int*) (a0 + 0xc)) {
        cm_RequestCopyEntityData(sB.idx, sA.idx, 0xf, 1);
        cm_RequestCopyEntityData(sA.idx, sB.idx, 0xf, 1);
    }
    cut_FadeToBlack();
    cut_DestroyActiveCharacter(sB.entity);
    sB.entity = 0;
    cut_DestroyActiveCharacter(sA.entity);
    sA.entity = 0;
    evt_StopScriptIfActive(event);
    cut_WaitForScriptExit(event);
    cut_CleanupCutscene();
    sb_ReleaseSampleBank((char*) bank);
    sb_ReleaseSampleBank((char*) snd);
    d3_ClearActionTimers();
    msx_RestoreMusicIfAllowed(); return;
    }
    ReportClientMessage(str_cut_MainDuell_Could_not_create_character);
fail:
    return;
}
