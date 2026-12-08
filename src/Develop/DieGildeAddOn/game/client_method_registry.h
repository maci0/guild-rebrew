#ifndef CLIENT_METHOD_REGISTRY_H
#define CLIENT_METHOD_REGISTRY_H

/* Inferred declarations and field names; the native method stride is 0x94. */
typedef struct AM_EFFECT {
 unsigned char type;
 float value;
} AM_EFFECT;

typedef struct AM_METHOD {
 unsigned char type;
 char name[0x20];
 /* Existing opaque callback address views; invocation contracts remain unresolved. */
 void* score;
 void* start;
 void* run;
 AM_EFFECT effects[4];
 AM_EFFECT saved_effects[4];
 AM_EFFECT other_effects[4];
 int flags;
} AM_METHOD;

struct GM_LAW_ENTRY;
struct Actor;

int am_RegisterMethod(AM_METHOD* method, char* read_profile);
int ai_ComputeActionScore(float* firstScore, float* secondScore, int method,
 char* actor, struct GM_LAW_ENTRY* lawEntry);
int ai_ComputeBaseActionScore(float* firstScore, float* secondScore, int method,
 void* actor, int unused, void* firstResult, void* secondResult);
int ai_CalculateMatchingMethodEffects(float* firstScore, float* secondScore, int method,
 void* actor, int unused, void* firstResult, void* secondResult);
int am_StartDummySicherheit(int actorKind, int unused, int busy);
int ai_ScoreBestechung(float* firstScore, float* secondScore, int idx, struct Actor* actor,
 int busy, char* firstResult, int* secondResult);
int ai_StartBerufsausbildung(int busy, char* ent, int pending, char* out1, char* out2);
struct Msg;
struct Blk24;
struct Cmd;
int ai_StartAlchemistryItems(int kind, char* e, int busy, struct Msg* a, struct Msg* b);
int ai_StartAmtsbewerbung(int actorKind, char* actor, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartAnschwaerzen(int a1, char* ent, int a3, struct Blk24* o1, struct Blk24* o2);
int ai_StartBeleidigen(int a1, int a2, int k, struct Msg* out1, struct Msg* out2);
int ai_StartBestechung(int targetSlot, short* ent, int mode, struct Cmd* out1, struct Cmd* out2, int extra);
int ai_StartDomizil(int a0, char* a1, int a2, int* a3, int* a4);
int ai_StartSecretRoom(int kind, char* e, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartUpgradeZunft(int a0, char* e, int a2, struct Blk24* o1, struct Blk24* o2);
int ai_StartUseDynastyObject(int kind, char* e, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartUseObjectGemeinheit(int kind, char* e, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartUseObjectUnversehrtheit(int kind, char* entity, int busy, struct Msg* out1, struct Msg* out2);
#endif
