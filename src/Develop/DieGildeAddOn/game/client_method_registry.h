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
int ai_StartAnschwaerzen(int unused_method, char* ent, int selection_mode, struct Blk24* o1, struct Blk24* o2);
int ai_StartBeleidigen(int parent_method, int entity, int k, struct Msg* out1, struct Msg* out2);
int ai_StartBestechung(int targetSlot, short* ent, int mode, struct Cmd* out1, struct Cmd* out2, int extra);
int ai_StartDomizil(
	int action_code,
	char* actor_or_home,
	int action_phase,
	int* out_action_request,
	int* out_site_request
);
int ai_StartSecretRoom(int kind, char* e, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartUpgradeZunft(int container_id, char* e, int item_id, struct Blk24* o1, struct Blk24* o2);
int ai_StartUseDynastyObject(int kind, char* e, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartUseObjectGemeinheit(int kind, char* e, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartUseObjectUnversehrtheit(int kind, char* entity, int busy, struct Msg* out1, struct Msg* out2);
struct Act;
struct B18_499cc0;
int ai_RunAblassKaufen(int entityArg, char* purchaseReq, char* commandArg);
int ai_RunAmtsbewerbung(int entity, char* request);
int ai_RunBaumeister(char* entity, char* primary_order, char* secondary_order);
int ai_RunBestechung(int obj, char* target_desc, int bribe_data);
int ai_RunBildung(int* actor, int* req);
int ai_RunBuergermeisterRathaus(unsigned char* rec, unsigned char* obj, unsigned char* out);
int ai_RunBuyObject(int unused, struct Msg* m, struct Msg* ev);
int ai_RunKreditNehmen(char* actor, char* action, char* terms);
int ai_RunSpionage(char* entity, char* x);
int ai_RunStudium(char* actor, char* study_request, char* study_details);
int ai_RunUpgradeZunft(char* actor, char* primary_order, char* secondary_order);
int ai_RunUseObjectAps(char* ctx, int* arg);
int ai_RunUseTrank(char* entity, int* args, int* ctx);
int ai_RunWohnsitzBauen(char* kontext, char* ziel, char* aktion);
int ai_RunZunftPreismanipulation(int actor, char* e);
int ai_StartAblassKaufen(int unused, char* e, int busy, char* out, char* kind);
int ai_StartApsSparen(
	int unused,
	unsigned short* entity_id,
	int busy,
	struct B18_499cc0* out1,
	struct B18_499cc0* out2
);
int ai_StartBetriebUpgraden(int actionKind, char* actor, int busy, struct Blk24* out1, struct Blk24* out2);
int ai_StartBildung(int unused, char* actorEntity, int mode, char* out1, char* out2);
int ai_StartBildungBeruf(int unused, char* obj, int flag, int* out1, int* out2);
int ai_StartBuergermeister(
	int method_or_treasury,
	unsigned short* actor,
	int mode_or_remaining,
	unsigned int* primary_order,
	unsigned int* secondary_order
);
int ai_StartBuergermeisterRathaus(int method_or_building_id, char* e, char* q, struct Blk24* o1, struct Blk24* o2);
int ai_StartBuergermeisterUpgrade(int kind, char* e, int busy, struct Blk24* o1, struct Blk24* o2);
int ai_StartBuyObjekt(int actionKind, int unused, int argCount, char* itemCmd, char* targetCmd);
int ai_StartEducationObject(int kind, char* e, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartErpressen(int parent_method, int entity, int k, struct Msg* out1, struct Msg* out2);
int ai_StartPamphlete(int unused_method, char* e, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartRaumKaufen(int unused, char* entity, int mode, char* itemReq, char* bldReq);
int ai_StartSabotieren(int who, char* entity, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartStammtisch(int busy, unsigned short* self, int pending, struct Act* out, struct Act* out2);
int ai_StartStudium(int parent_method, char* actor, int selection_mode, struct Blk24* o1, struct Blk24* o2);
int ai_StartUseAmt(int a, int b, int c, int* o1, int* o2);
int ai_StartUseObjectAnsehen(int kind, char* entity, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartUseObjectAps(int kind, char* actor, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartUseObjectSicherheit(int kind, char* entity, int busy, struct Msg* out1, struct Msg* out2);
int ai_StartWohnsitzUpgraden(int unused, char* e, int y, struct Msg* out1, struct Msg* out2);
unsigned int ai_StartZunftPreismanipulation(
	int parent_method,
	unsigned short* actorEntity,
	int* selection_mode,
	char* price_order
);
#endif
