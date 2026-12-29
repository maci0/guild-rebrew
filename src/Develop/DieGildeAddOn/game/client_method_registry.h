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
int amt_EvalDesireStd(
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
int am_PssblDummySicherheit(int actorKind, int unused, int busy);
int am_EvalDesireBestechung(
	float* firstScore,
	float* secondScore,
	int idx,
	struct Actor* actor,
	int busy,
	char* firstResult,
	int* secondResult
);
int am_PssblBerufsausbildung(int busy, char* ent, int pending, char* out1, char* out2);
struct Msg;
struct Blk24;
struct Cmd;
int ai_StartAlchemistryItems(int kind, char* e, int busy, struct Msg* a, struct Msg* b);
int am_PssblAmtsbewerbung(int actorKind, char* actor, int busy, struct Msg* out1, struct Msg* out2);
int am_PssblAnschwaerzen(int unused_method, char* ent, int selection_mode, struct Blk24* o1, struct Blk24* o2);
int am_PssblBeleidigen(int parent_method, int entity, int k, struct Msg* out1, struct Msg* out2);
int am_PssblBestechung(int targetSlot, short* ent, int mode, struct Cmd* out1, struct Cmd* out2, int extra);
int ai_StartDomizil(
	int action_code,
	char* actor_or_home,
	int action_phase,
	int* out_action_request,
	int* out_site_request
);
int ai_StartSecretRoom(int kind, char* e, int busy, struct Msg* out1, struct Msg* out2);
int am_PssblUpgradeZunft(int container_id, char* e, int item_id, struct Blk24* o1, struct Blk24* o2);
int am_PssblUseObjDynastie(int kind, char* e, int busy, struct Msg* out1, struct Msg* out2);
int am_PssblUseObjGemeinheit(int kind, char* e, int busy, struct Msg* out1, struct Msg* out2);
int am_PssblUseObjUnversehrtheit(int kind, char* entity, int busy, struct Msg* out1, struct Msg* out2);
struct Act;
struct AM_METHOD_OUTPUT_BUF;
int am_ExecAblassKaufen(int entityArg, char* purchaseReq, char* commandArg);
int am_ExecAmtsbewerbung(int entity, char* request);
int am_ExecBaumeister(char* entity, char* primary_order, char* secondary_order);
int am_ExecBestechung(int obj, char* target_desc, int bribe_data);
int am_ExecBildung(int* actor, int* req);
int am_ExecBuergermeisterRathaus(unsigned char* rec, unsigned char* obj, unsigned char* out);
int am_ExecObjektKaufen(int unused, struct Msg* m, struct Msg* ev);
int am_ExecKreditNehmen(char* actor, char* action, char* terms);
int am_ExecSpionage(char* entity, char* x);
int am_ExecStudium(char* actor, char* study_request, char* study_details);
int am_ExecUpgradeZunft(char* actor, char* primary_order, char* secondary_order);
int am_ExecUseObjAPS(char* ctx, int* arg);
int am_ExecUseTrank(char* entity, int* args, int* ctx);
int am_ExecWohnsitzBauen(char* kontext, char* ziel, char* aktion);
int am_ExecZunftPreismanipulation(int actor, char* e);
int am_PssblAblassKaufen(int unused, char* e, int busy, char* out, char* kind);
int am_PssblApsSparen(
	int unused,
	unsigned short* entity_id,
	int busy,
	struct AM_METHOD_OUTPUT_BUF* out1,
	struct AM_METHOD_OUTPUT_BUF* out2
);
int am_PssblUpgradeBetriebCredits(int actionKind, char* actor, int busy, struct Blk24* out1, struct Blk24* out2);
int am_PssblBildung(int unused, char* actorEntity, int mode, char* out1, char* out2);
int am_PssblBildungBeruf(int unused, char* obj, int flag, int* out1, int* out2);
int am_PssblBuergermeister(
	int method_or_treasury,
	unsigned short* actor,
	int mode_or_remaining,
	unsigned int* primary_order,
	unsigned int* secondary_order
);
int am_PssblBuergermeisterRathaus(int method_or_building_id, char* e, char* q, struct Blk24* o1, struct Blk24* o2);
int am_PssblBuergermeisterUpgrade(int kind, char* e, int busy, struct Blk24* o1, struct Blk24* o2);
int am_PssblObjektKaufen(int actionKind, int unused, int argCount, char* itemCmd, char* targetCmd);
int am_PssblUseObjBildung(int kind, char* e, int busy, struct Msg* out1, struct Msg* out2);
int am_PssblErpressung(int parent_method, int entity, int k, struct Msg* out1, struct Msg* out2);
int am_PssblPamphlet(int unused_method, char* e, int busy, struct Msg* out1, struct Msg* out2);
int am_PssblRaumKaufen(int unused, char* entity, int mode, char* itemReq, char* bldReq);
int am_PssblSabotieren(int who, char* entity, int busy, struct Msg* out1, struct Msg* out2);
int am_PssblStammtisch(int busy, unsigned short* self, int pending, struct Act* out, struct Act* out2);
int am_PssblStudium(int parent_method, char* actor, int selection_mode, struct Blk24* o1, struct Blk24* o2);
int am_PssblUseAmt(int a, int b, int c, int* o1, int* o2);
int am_PssblUseObjAnsehen(int kind, char* entity, int busy, struct Msg* out1, struct Msg* out2);
int am_PssblUseObjAPS(int kind, char* actor, int busy, struct Msg* out1, struct Msg* out2);
int am_PssblUseObjSicherheit(int kind, char* entity, int busy, struct Msg* out1, struct Msg* out2);
int am_PssblUpgradeWohnsitzCredits(int unused, char* e, int y, struct Msg* out1, struct Msg* out2);
unsigned int am_PssblZunftPreismanipulation(
	int parent_method,
	unsigned short* actorEntity,
	int* selection_mode,
	char* price_order
);
#endif
