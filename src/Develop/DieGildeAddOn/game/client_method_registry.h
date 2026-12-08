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
#endif
