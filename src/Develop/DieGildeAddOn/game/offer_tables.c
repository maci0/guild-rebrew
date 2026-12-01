#include "offer.h"
#include "entity_record.h"

struct Ent;
struct Cmd;

int __cdecl gm_BoostEntitySkill1(void *entity, void *request);
int __cdecl gm_BoostEntitySkill3(void *actor, void *request);
int __cdecl gm_BoostEntitySkill4(char *entity, int *request);
unsigned int __cdecl gm_LowerTargetStandingWithPeers(ENTITY_RECORD_VIEW* actor, unsigned int* request);
int __cdecl gm_ObjAdjustSkills(char* subject);
int __cdecl gm_ObjApplyAction0x5b(char* e, char* action);
int __cdecl gm_ObjBefriendOppositeGender(char* ent, int* arg);
int __cdecl gm_ObjBefriendThreeRivals(struct Ent* ent, int* arg);
int __cdecl gm_ObjBoostEntityHealth(struct Ent* ent, struct Cmd* cmd);
int __cdecl gm_ObjBoostOneSkill(unsigned char* e, int* action);
int __cdecl gm_ObjBoostTwoSkills(unsigned char* e, int* ctx);
int __cdecl gm_ObjCreateMutualRivalry(char* e, char* request);
int __cdecl gm_ObjCureFirstAffliction(char* entity);
int __cdecl gm_ObjDisruptTargetRivals(ENTITY_RECORD* obj, int* arg);
int __cdecl gm_ObjDrainRandomSkill(unsigned char* e, char* request);
int __cdecl gm_ObjForceSellBuildingStock(char* actor, char* action);
int __cdecl gm_ObjGrant2ActionPoints(char* p);
int __cdecl gm_ObjGrantAffinity25(unsigned char* obj, int* arg);
int __cdecl gm_ObjHalveWorkerLevel(char* cmd, char* arg);
int __cdecl gm_ObjInflictTargetAffliction(char* cmd, char* action);
unsigned int __cdecl gm_ObjLowerMutualAffinity(int actorRec, int eventArgs);
int __cdecl gm_ObjSabotageBuildingHealth(unsigned char* obj, int* arg);
int __cdecl gm_ObjSendMsg0xa4(char* obj);
int __cdecl gm_ObjSendTargetMsg0xa3(char* e, char* request);
int __cdecl gm_ObjSetBuildingFlag0x1000(char* e, char* context);
int __cdecl gm_ObjSetBuildingFlag0x2000(char* e, char* request);
int __cdecl gm_ObjSetEntityFlag0x100000(char* e, char* action);
int __cdecl gm_ObjSetEntityFlag0x200000(char* actor, char* action);
int __cdecl gm_ObjSetEntityFlag0x400000(char* e, char* action);
int __cdecl gm_ObjSpendThreeActionPoints(char* e);
int __cdecl gm_ObjTriggerAction0x35(char* e);
int __cdecl gm_ObjTriggerMultiCrimes(char* ent, int* arg);
int __cdecl gm_ObjTriggerRandomCrime(char* ent, int* arg);
int __cdecl gm_UseSkillModifier82Stats0And4(char* e, char* request);
int __cdecl gm_UseSkillModifier82Stats3And2(unsigned char* obj, int* request);
int __cdecl gm_UseSkillModifier82Stats3And5(char* e, char* request);
int __cdecl gm_UseSmokeOrUnkendunkEffect(char* entity, int* target);

#if defined(REBREW_GOLD)
int __cdecl ai_PrivilegeAction33AlwaysAllowed(void);
#define OFFER_017C_CALLBACK ai_PrivilegeAction33AlwaysAllowed
#elif defined(REBREW_GOLDDE)
int __cdecl CheckGameDisc(void);
#define OFFER_017C_CALLBACK CheckGameDisc
#else
int __cdecl gm_SpecialObjectOffer29Noop(void);
#define OFFER_017C_CALLBACK gm_SpecialObjectOffer29Noop
#endif

/* ADDRESS: GOLDTL 0x006abb08 */
/* ADDRESS: GOLD 0x0062c420 */
/* ADDRESS: GOLDDE 0x006556d8 */
Offer gm_SpecialObjectOffers[66] = {
    /* Item ID, reuse delay, crime kind, AI weight, entity flags, effect, text ID, level. */
    { 0x0155, 4320,  -1, 2.0f, 0x00000000, 0, 0x101a, 1 },
    { 0x0157, 4320,  -1, 3.0f, 0x00000000, 0, 0x101e, 2 },
    { 0x0159, 4320,  -1, 4.0f, 0x00000000, 0, 0x1022, 3 },
    { 0x015a, 4320,  -1, 4.0f, 0x00000000, 0, 0x1024, 3 },
    { 0x015b, 5760,  -1, 3.0f, 0x00000000, 0, 0x1026, 1 },
    { 0x015c, 4320,  -1, 2.5f, 0x00000000, gm_ObjTriggerAction0x35, 0x1028, 1 },
    { 0x015d, 7200,  -1, 2.5f, 0x00000000, 0, 0x102a, 2 },
    { 0x015f, 5760,  -1, 2.5f, 0x00000000, 0, 0x102e, 3 },
    { 0x0161,    0,  -1, 2.0f, 0x00000001, gm_ObjHalveWorkerLevel, 0x1032, 1 },
    { 0x0162,    0,  -1, 1.0f, 0x00000002, gm_BoostEntitySkill1, 0x1034, 1 },
    { 0x0163,    0,  -1, 1.0f, 0x00000004, gm_BoostEntitySkill3, 0x1036, 2 },
    { 0x0164,    0,  -1, 1.0f, 0x00000008, gm_BoostEntitySkill4, 0x1038, 2 },
    { 0x0165, 4320,  -1, 5.0f, 0x00000000, 0, 0x103a, 3 },
    { 0x0166, 1440,  -1, 1.0f, 0x00000000, 0, 0x103c, 3 },
    { 0x0167,    0,  -1, 2.0f, 0x00000010, gm_ObjGrantAffinity25, 0x103e, 1 },
    { 0x0169,    0,   3, 6.0f, 0x00000020, (OfferEffect) gm_ObjLowerMutualAffinity, 0x1042, 2 },
    { 0x0168,    0,  -1, 2.5f, 0x00000040, gm_ObjBoostOneSkill, 0x1040, 1 },
    { 0x016a,    0,   3, 3.5f, 0x00000080, (OfferEffect) gm_LowerTargetStandingWithPeers, 0x1044, 2 },
    { 0x016b, 4320,  -1, 3.0f, 0x00000000, 0, 0x1046, 3 },
    { 0x016c,    0,  -1, 3.8f, 0x00000100, gm_ObjBoostTwoSkills, 0x1048, 3 },
    { 0x016f, 1440,  17, 1.5f, 0x00000000, 0, 0x104e, 2 },
    { 0x016d,    0,  17, 2.0f, 0x00040000, gm_ObjCreateMutualRivalry, 0x104a, 1 },
    { 0x0170,    0,  17, 1.5f, 0x00000200, gm_ObjBefriendThreeRivals, 0x1050, 2 },
    { 0x0171, 1440,  17, 1.5f, 0x00000000, 0, 0x1052, 3 },
    { 0x0173,    0,  18, 1.0f, 0x00000400, gm_ObjGrant2ActionPoints, 0x1056, 1 },
    { 0x0175,    0,  18, 4.0f, 0x00000800, gm_ObjBoostEntityHealth, 0x105a, 2 },
    { 0x0177,  180,  24, 1.2f, 0x00001000, gm_ObjInflictTargetAffliction, 0x105e, 3 },
    { 0x0178,  180,  24, 1.9f, 0x00002000, gm_UseSmokeOrUnkendunkEffect, 0x1060, 3 },
    { 0x017b, 1440,  18, 1.5f, 0x00004000, gm_UseSkillModifier82Stats3And2, 0x1066, 2 },
    { 0x017c, 1400,  18, 1.5f, 0x00000000, OFFER_017C_CALLBACK, 0x1068, 2 },
    { 0x017d, 1440,  18, 1.5f, 0x00010000, gm_UseSkillModifier82Stats0And4, 0x106a, 3 },
    { 0x017e,    0,  18, 1.5f, 0x00020000, gm_ObjCureFirstAffliction, 0x106c, 3 },
    { 0x0229,    0,  -1, 1.5f, 0x00080000, gm_ObjBefriendOppositeGender, 0x106e, 1 },
    { 0x022a, 2880,  -1, 1.5f, 0x00000000, 0, 0x1070, 1 },
    { 0x022c, 2880,  -1, 1.5f, 0x00000000, gm_UseSkillModifier82Stats3And5, 0x1074, 2 },
    { 0x022e, 1440,  -1, 1.5f, 0x00000000, 0, 0x1078, 3 },
    { 0x022b,    0,  -1, 1.5f, 0x00100000, gm_ObjTriggerRandomCrime, 0x1072, 2 },
    { 0x022d,    0,  -1, 1.5f, 0x00200000, gm_ObjTriggerMultiCrimes, 0x1076, 3 },
    { 0x0297, 1440,  -1, 1.5f, 0x00000000, gm_ObjAdjustSkills, 0x107a, 1 },
    { 0x0298,    0,  -1, 1.5f, 0x00400000, gm_ObjSetBuildingFlag0x1000, 0x107c, 1 },
    { 0x0299,   90,  -1, 1.5f, 0x00000000, 0, 0x107e, 2 },
    { 0x029a, 1440,  -1, 1.5f, 0x00000000, gm_ObjSetEntityFlag0x400000, 0x1080, 2 },
    { 0x029b, 4320,  -1, 1.5f, 0x00000000, 0, 0x1082, 3 },
    { 0x029c, 1440,  28, 1.5f, 0x00000000, gm_ObjSendTargetMsg0xa3, 0x1084, 3 },
    { 0x02b2,    0,  -1, 1.5f, 0x01000000, gm_ObjSetBuildingFlag0x2000, 0x1086, 1 },
    { 0x02b3, 2880,  -1, 1.5f, 0x00000000, 0, 0x1088, 1 },
    { 0x02b4, 7200,  -1, 1.5f, 0x00000000, 0, 0x108a, 2 },
    { 0x02b5, 8640,  -1, 1.5f, 0x00000000, 0, 0x108c, 2 },
    { 0x02b6, 4320,  -1, 1.5f, 0x00000000, 0, 0x108e, 3 },
    { 0x02b7, 4320,  -1, 1.5f, 0x00000000, gm_ObjSendMsg0xa4, 0x1090, 3 },
    { 0x02b8,    0,  -1, 1.5f, 0x00800000, gm_ObjSetEntityFlag0x100000, 0x1092, 4 },
    { 0x02b9, 1440,  -1, 1.5f, 0x00000000, 0, 0x1094, 4 },
    { 0x02ba, 1440,  18, 1.5f, 0x00000000, 0, 0x1096, 4 },
    { 0x02bb,    0,  -1, 1.5f, 0x04000000, gm_ObjDrainRandomSkill, 0x1098, 4 },
    { 0x02bc,    0,  -1, 1.5f, 0x08000000, gm_ObjSabotageBuildingHealth, 0x109a, 4 },
    { 0x02bd,    0,  -1, 1.5f, 0x10000000, gm_ObjForceSellBuildingStock, 0x109c, 5 },
    { 0x02be, 1440,  17, 1.5f, 0x00000000, 0, 0x109e, 5 },
    { 0x02bf,    0,  17, 1.5f, 0x20000000, gm_ObjDisruptTargetRivals, 0x10a0, 5 },
    { 0x02c0, 2880,  17, 1.5f, 0x00000000, 0, 0x10a2, 5 },
    { 0x02c1, 1440,  18, 1.5f, 0x00000000, gm_ObjSpendThreeActionPoints, 0x10a4, 5 },
    { 0x02c2,    0,  -1, 1.5f, 0x40000000, gm_ObjSetEntityFlag0x200000, 0x10a6, 6 },
    { 0x02c3,    0,  -1, 1.5f, 0x80000000, gm_ObjApplyAction0x5b, 0x10a8, 6 },
    { 0x02c4, 2880,  -1, 1.5f, 0x00000000, 0, 0x10aa, 6 },
    { 0x02c5, 2880,  -1, 1.5f, 0x00000000, 0, 0x10ac, 6 },
    { 0x02c6, 1440,  18, 1.5f, 0x00000000, 0, 0x10ae, 6 },
    { 0x0000,    0,  -1, 0.0f, 0x00000000, 0, 0x0000, 0 },
};

/* ADDRESS: GOLDTL 0x006ac240 */
/* ADDRESS: GOLD 0x0062cb58 */
/* ADDRESS: GOLDDE 0x00655e10 */
int gm_SpecialObjectOfferCount = sizeof(gm_SpecialObjectOffers) / sizeof(gm_SpecialObjectOffers[0]);
