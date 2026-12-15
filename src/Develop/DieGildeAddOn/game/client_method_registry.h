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
int ai_ComputeActionScore(
	float* firstScore,
	float* secondScore,
	int method,
	char* actor,
	struct GM_LAW_ENTRY* lawEntry
);
int ai_ComputeBaseActionScore(
	float* firstScore,
	float* secondScore,
	int method,
	void* actor,
	int unused,
	void* firstResult,
	void* secondResult
);
int ai_CalculateMatchingMethodEffects(
	float* firstScore,
	float* secondScore,
	int method,
	void* actor,
	int unused,
	void* firstResult,
	void* secondResult
);
int am_StartDummySicherheit(int actorKind, int unused, int busy);
int ai_ScoreBestechung(
	float* firstScore,
	float* secondScore,
	int idx,
	struct Actor* actor,
	int busy,
	char* firstResult,
	int* secondResult
);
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
struct Act;
struct B18_499cc0;
int ai_RunAblassKaufen(int entityArg, char* purchaseReq, char* commandArg);
int ai_RunAmtsbewerbung(int entity, char* request);
int ai_RunBaumeister(char* entity, char* a2, char* a3);
int ai_RunBestechung(int obj, char* target_desc, int bribe_data);
int ai_RunBildung(int* actor, int* req);
int ai_RunBuergermeisterRathaus(unsigned char* rec, unsigned char* obj, unsigned char* out);
int ai_RunBuyObject(int unused, struct Msg* m, struct Msg* ev);
int ai_RunKreditNehmen(char* actor, char* action, char* terms);
int ai_RunSpionage(char* a1, char* x);
int ai_RunStudium(char* a0, char* a1, char* a2);
int ai_RunUpgradeZunft(char* a1, char* a2, char* a3);
int ai_RunUseObjectAps(char* ctx, int* arg);
int ai_RunUseTrank(char* entity, int* args, int* ctx);
int ai_RunWohnsitzBauen(char* kontext, char* ziel, char* aktion);
int ai_RunZunftPreismanipulation(int a1, char* e);
int ai_StartAblassKaufen(int unused, char* e, int busy, char* out, char* kind);
int ai_StartApsSparen(int a1, unsigned short* a2, int a3, struct B18_499cc0* out1, struct B18_499cc0* out2);
int ai_StartBetriebUpgraden(int actionKind, char* actor, int busy, struct Blk24* out1, struct Blk24* out2);
int ai_StartBildung(int unused, char* actorEntity, int mode, char* out1, char* out2);
int ai_StartBildungBeruf(int unused, char* obj, int flag, int* out1, int* out2);
int ai_StartBuergermeister(int a0, unsigned short* a1, int a2, unsigned int* a3, unsigned int* a4);
int ai_StartBuergermeisterRathaus(int a1, char* e, char* q, struct Blk24* o1, struct Blk24* o2);
int ai_StartBuergermeisterUpgrade(int kind, char* e, int busy, struct Blk24* o1, struct Blk24* o2);
int ai_StartBuyObjekt(int actionKind, int unused, int argCount, char* itemCmd, char* targetCmd);
int ai_StartEducationObject(int kind, char* e, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartErpressen(int a1, int a2, int k, struct Msg* out1, struct Msg* out2);
int ai_StartPamphlete(int a1, char* e, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartRaumKaufen(int unused, char* entity, int mode, char* itemReq, char* bldReq);
int ai_StartSabotieren(int who, char* entity, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartStammtisch(int busy, unsigned short* self, int pending, struct Act* out);
int ai_StartStudium(int a1, char* actor, int a3, struct Blk24* o1, struct Blk24* o2);
int ai_StartUseAmt(int a, int b, int c, int* o1, int* o2);
int ai_StartUseObjectAnsehen(int kind, char* entity, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartUseObjectAps(int kind, char* actor, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartUseObjectSicherheit(int kind, char* entity, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartWohnsitzUpgraden(int unused, char* e, int y, struct Msg* out1, struct Msg* out2);
unsigned int ai_StartZunftPreismanipulation(int a0, unsigned short* actorEntity, int* a2, char* a3);
#endif
