#ifndef SPIEL_H
#define SPIEL_H

struct LinkedNode;
int gm_FreeObjectListRecursive(struct LinkedNode** head);
void gm_ClearObjektResources(struct LinkedNode* node);
#ifndef REBREW_SERVER
extern char* lpObjektePROT;
void rt_FreeRoutePoints(char* list);
#endif

int gm_CalcPersonWealth(unsigned short raw_idx);

#ifndef SPIEL_EARLY_STAT_DECLARATIONS
int gm_MapEntityStatRange(int stat_id);
short* gm_GetEntityTableEntry(char* entity);
#endif

/* Shared entity lookup and type classification. */
int gm_FindById(void** dynamic, void** existing, void** static_ptr, int entity_id);
int gm_GetBuildingTypeCategory(int type);

/* Reconstructed entity byte-access contracts; original spellings are unproved. */
#ifndef REBREW_SERVER
float gm_GetEntitySkill(char* entity, int index);
int gm_GetScaledEntitySkill(char* entity, int index);
float gm_CalcSkillDuelScore(char* first, char* second, int index);
#endif
/* Client-only callers; declared in the server's spiel.c these move gm_ObjectsAvailble's code. */
#ifndef REBREW_SERVER
int am_ExecAnschwaerzen(char* a, int b, int c);
int ai_ExecuteAmtAction(char* entity, char* cmd, char* params);
int ai_PlanDeathPact(int unused, char* actor, char* req, char* out);
void ai_RollNpcActionFlags(void);
int am_ExecBerufsausbildung(char* actor, char* x, char* y);
int am_ExecBildungBeruf(int* a, unsigned char* b);
int am_ExecBuergerrecht(char* entity);
int am_ExecUseObjBildung(char* entity, int* action);
int am_ExecSabotieren(char* actor, char* cmd);
int ai_RunSecretRoomMode1(char* entity, char* request, char* params);
int am_ExecMethod(int entity_idx);
int ai_RunTheater(char* actor, char* x);
int am_ExecUseObjAnsehen(char* e, int* p, int* q);
int am_ExecUseObjUnversehrtheit(char* entity, int* args);
int ai_RunVerfluchen(char* actor, char* action);
int am_ExecZunftLevel3(int a, char* e);

void RunSimUnfall(char* s);

int ahm_UnlockSlotRecipe(char* p, int id);
int ecmd_FindScript(int* a);
void LoadSampleBank(int* p);
int am_ExecVerpruegeln(int actor, char* request);
int StopScript(int* p);
int ai_RunAlchemistryItems(char* e, char* p, char* q);
int am_ExecBetriebBauen(char* actor, char* building_spec, char* target_arg);
int am_ExecBuergermeisterKerker(char* actor, char* request, char* target);
int ai_RunCannonTower(int actor, char* firstEntry, char* secondEntry);
int am_ExecDrohen(int actor, int unused_request, int target_request);
int am_ExecErpressung(int actor, int request, int context);
int am_ExecMedicusAufsuchen(char* name);
int am_ExecGebaeudeRenovieren(char* entity, char* repairReq, char* treasuryReq);
int ai_RunSecretRoom(int actor, char* p, int entry);
int ai_RunSecretRoomSpyKiller(char* entity, char* request, char* params);
int am_ExecStammtisch(char* actor, char* request);
int am_ExecUseAmt(int entity, int command, int parameters);
int am_ExecUseObjGemeinheit(char* e, int* p, int* q);
int am_ExecUsePrivs(int a, int b, int c);
int am_ExecWohnsitzKaufen(int actor, char* request);
int am_EvalDesireAmtsbewerbung(
	float* o1,
	float* o2,
	int actionIdx,
	unsigned char* entity,
	int skip,
	int* firstResult,
	int* secondResult
);
int am_EvalDesireBuergermeister(
	float* scoreFirst,
	float* scoreSecond,
	int methodIndex,
	unsigned char* candidateRecord,
	int skip,
	int* firstResult,
	int* secondResult
);
int am_EvalDesireErpressung(
	float* firstOut,
	float* secondOut,
	int methodIndex,
	unsigned char* entity,
	int flag,
	int* firstResult,
	int* secondResult
);
int am_EvalDesireUseParfuem(float* o1, float* o2, int idx, char* entity, int extra_a, int extra_b, char* p);
int ai_SendHeimsuchung(char* actor, char* home, int unused, char* req);
unsigned int am_PssblChangeProfession(int context, char* actor, int phaseFlag, int* primaryOut, int* secondaryOut);
int am_PssblDummyFortpflanzung(int action, int entity, int phase);
int ai_StartEhrerbietung(int action, unsigned short* entity, int busy, char* result);
int am_PssblMedicusAufsuchen(int busy, char* name);
int am_PssblGebaeudeRenovieren(int unused, char* e, int unused2, char* out, char* out2);
int am_PssblSpionage(int code, short* target, int zero, char* out1, char* out2);
int am_PssblWohnsitzKaufen(int unusedParam, char* entityRec, int phaseFlag, char* decisionMsg, int secondaryMsg);
void d2_EnterObjektInterior(void* objMessage);
void ob_TransportImport(void* p);
void d2_OpenSpionageTargetPicker(void);
int d2_RunEntfuehrungDialog(void* target_entity);
void d2_RunFriedhofInteriorHud(int a);
void d2_RunTheaterInteriorHud(int a);
void d2_RunUpgradeTechTreeHud(int a);
void d2_ShowBuildingTurnSummary(unsigned char* a);
void d2_ShowGebaeudeSaleDialog(char* e);
int ZoomOnObject(int* duration, int* object_name);
unsigned int gm_ApplyRandomAffliction(unsigned short* objectContext);
int gm_ExecCannonFire(int* a, int flag);
int gm_FindStraftatId(unsigned int key, int start, int* out);
int gm_GetCannonShotEndpoints(char* a, float* pa, char* b, float* pb);
int gm_HandleFriedenStiften(unsigned char* e, unsigned char* ctx);
#endif

#ifndef REBREW_SERVER
int ai_ExceedsEntityGoldThreshold(int id, char* thr);
#endif

#ifndef REBREW_SERVER
struct Msg;
int ai_RunGraveyardOwner(char* e, struct Msg* m, struct Msg* out);
#endif

#ifndef REBREW_SERVER
int ai_RunBlutrache(int actor, char* primary_request, char* additional_participants_request);
#endif

#ifndef REBREW_SERVER
int ai_RunDomizil(char* kontext, char* ziel, char* aktion);
#endif

#ifndef REBREW_SERVER
int ai_RunSculpture(char* actor, char* ctx, char* entry);
#endif

#ifndef REBREW_SERVER
int ai_RunSecretRoomMode2(char* entity, char* request, char* params);
#endif

#ifndef REBREW_SERVER
struct AI_TURN_ENTITY;
void ai_CalcNPC(struct AI_TURN_ENTITY* entity);
#endif

#ifndef REBREW_SERVER
void he_AllocRndGeselle(char* o);
#endif

#ifndef REBREW_SERVER
void he_RunAction0x7f(char* u);
#endif

#ifndef REBREW_SERVER
int ai_SendHauchDesVerfalls(char* actor, char* home, int req, char* p);
#endif

#ifndef REBREW_SERVER
void he_RunRandomGeselle(char* action);
#endif

#ifndef REBREW_SERVER
int he_TryDispatchNpcAction(char* s, int n, int m);
#endif

#ifndef REBREW_SERVER
int ai_StartCannonTower(int action, char* actor, int busy, char* firstAction, char* secondAction);
#endif

#ifndef REBREW_SERVER
int ai_StartVerfluchen(int action, unsigned short* entity, int busy, char* out);
#endif

#ifndef REBREW_SERVER
int ai_SendNecromancerFog(char* actor, char* home, int req, char* plan);
#endif

#ifndef REBREW_SERVER
int ai_ShouldAcquitTrial(unsigned short* assessor, char* trial);
#endif

#ifndef REBREW_SERVER
int ai_RunEhrerbietung(char* entity, char* action);
int ai_RunDeathPact(char* actor, char* home, int req, char* out);
int ai_RunHandleGrave(int actor_id, char* p, char* q);
int am_ExecPamphlet(char* a, int b, int c);
int am_EvalDesireBerufsausbildung(
	float* s1,
	float* s2,
	int idx,
	unsigned char* actor,
	int flag,
	int* firstResult,
	int* secondResult
);
int am_EvalDesireDrohen(
	float* firstScore,
	float* secondScore,
	int methodIndex,
	unsigned char* entity,
	int extra,
	int* firstResult,
	int* secondResult
);
int am_EvalDesireSabotage(
	float* firstScore,
	float* secondScore,
	int idx,
	unsigned char* entity,
	int extra,
	int* firstResult,
	int* secondResult
);
int amt_EvalDesireUpgradeZunft(
	float* o1,
	float* o2,
	int methodIndex,
	unsigned char* entity,
	int extra,
	int* firstResult,
	int* secondResult
);
int am_EvalDesireVerpruegeln(
	float* outFirst,
	float* outSecond,
	int methodIndex,
	unsigned char* entity,
	int extra,
	int* firstResult,
	int* secondResult
);
void ai_SendAction0x8f(char* e);
int am_PssblDrohen(int unusedContext, unsigned short* actor, int phaseFlag, int* primaryOut, int* secondaryOut);
void ai_StartGrabpflege(char* obj);
int am_PssblUsePrivs(int action_kind, int entity, int busy, void* firstOut, void* secondOut);
int am_PssblZunftAufruhr(int hasTarget, char* e, int phaseFlag, char* out);
void ai_CalcBeduerfnisByTime(char* e);
int aip_ExecPamphlet(char* actor, int unused, char* x);
#endif

#ifndef REBREW_SERVER
void d2_OpenStraftatAccusePicker(void);
#endif

#ifndef REBREW_SERVER
void d2_RunTutorialOfficeStep(int action);
#endif

#ifndef REBREW_SERVER
void ob_TransportExport(void* p);
#endif

#ifndef REBREW_SERVER
int d2_SendFriedhofUpgradeWorkerCmd(char* building, unsigned short* worker, int level);
void d2_RunFortuneTellerHud(int a);
void d2_RunFriedhofUpgradeWorkerDialog(char* who);
void d2_RunGildeInfoHud(int a);
#endif

#ifndef REBREW_SERVER
void d2_RunBuergerrechtDialog(char* p);
#endif

#ifndef REBREW_SERVER
void d2_RunMineInteriorHud(int a);
void d2_RunSeanceAction(char* e);
#endif

#ifndef REBREW_SERVER
int d2_RunDivorceAction(char* p);
int ai_StartSculpture(int action, char* ent, char* opt, char* out1, char* out2);
int d2_ShowExpelWorkersDialog(char* e);
int d2_RunZunftLevel2Dialog(int unused, char* target);
char ecmd_DetachAnimFromAllHelper(int a, int b);
void d2_SelectWealthOverviewTarget(void);
#endif

#ifndef REBREW_SERVER
void htk_CreateGebKey(int idx, char* e);
void snd_IntroductionCallback(void* arg);
#endif

#ifndef REBREW_SERVER
unsigned int d2_ShowExpelWorkerDialog(char* entity, int* action);
#endif

#ifndef REBREW_SERVER
int d2_ShowMedicusDialog(unsigned char* e);
float gm_AgeAndUpdateEntity(char* entity);
int sim_BillKirchenzehnt(unsigned short id, unsigned char* s, unsigned char flags);
void gm_CollectAllTaxes(void);
void gm_DispatchDebugActionKeys(void);
int amt_SelectPlayerFilteredCsh(
	unsigned short* actor,
	int queryFlags,
	unsigned int excludedCount,
	char* excludedIds,
	float minScore,
	float maxScore,
	unsigned short* outId
);
void he_RunLoesegeld(char* action);
int mis_ChkMilitaerHerr(int key);
int mis_ChkNPCGebs(void);
int gm_HasZeroWeightedLawFactor(const void*, const void*);
unsigned int gm_NextRandMod(unsigned int n);
void gm_PushCityHistorySample(void);
int rndv_AllocRandomEvents(int maxExtra, int entityId);
void sim_UpdateHealth(void);
int gv_RequestActivateSection(char* owner, char* entity, int fieldType);
void he_AllocDunkleEcke(char* u);
void he_RunUni(char* t);
void he_RunTimedEffectAction(char* action);
void ch_UsingGate(char* ev);
unsigned int ai_MatchesBuildingFilter(short* requester, int* filterSpec, unsigned char* gebaeude);
int gm_CollectBuildingSubObjects(unsigned char* s, unsigned short* key, int* out);
int gm_GetJobTrainingAttributes(int skill, int* first, int* second);
int gm_HandleVerhoer(unsigned char* e, unsigned char* action);
#endif

#ifndef REBREW_SERVER
void d3_TriggerFriedhofChatScript(void);
void d3_UpdateSeasonTextures(void);
int gm_HasMinBuildingOwnershipShare(int unused, char* spec);
int gm_CalcTrialTortureRounds(char* trial);
unsigned int amt_SelectPlayerFiltered(
	unsigned short* entity,
	int filterFlags,
	int excludeCount,
	char* excludeIds,
	float minFavor,
	float maxFavor,
	unsigned short* out
);
int mis_ChkMonopol(int ownerRef);
unsigned int amt_SelectPlayerWerbung(
	unsigned short* e,
	unsigned int max,
	int flagsOrRank,
	float lo,
	float hi,
	unsigned short* out
);
void gm_UpdateDaylightSchedule(int date);
int gs_RemoveStraftat(int key, int force);
int gv_MatchEntityGraveyardSlot(void* entity_record, void* grave_slot);
int gv_SendAllocGraveyardWorker(char* obj, int fieldId, int slotIndex, int workerId, int actionKind);
#endif

#ifndef REBREW_SERVER
void gm_ComputeCannonShotStats(int value, int* out);
#endif

#ifndef REBREW_SERVER
int gm_HandleBecircen(char* e, char* o);
void he_AllocGottesdienst(char* u);
#endif

#ifndef REBREW_SERVER
unsigned int gm_MissionRandomMod(unsigned int n);
void he_AllocSmokeEffect(char* o);
#endif

#ifndef REBREW_SERVER
int aimp_ExecActivePrivs(unsigned short* actor, char* request, char* context);
#endif

#ifndef REBREW_SERVER
int gv_RequestUpdateProductionProgress(int building, int slot_type, int slot_index, int delta);
void he_RunBuildingDamageEvent(char* u);
void gm_UpdateAllTownSeasonPrices(void);
void he_RunMeisterpruefungExam(char* u);
void he_RunMeisterpruefungPrompt(char* u);
int lc_BetriebOffen(unsigned char* p, int* lo, int* hi);
#endif

#ifndef REBREW_SERVER
int _ob_TalentObjekt(unsigned char* e, int idx);
int ahm_CalcWorkshopOutputScore(char* building);
int sim_eval_ReichsterEinwohner(short* out, int* value);
int gv_CalcGravePrice(int handle, unsigned char value, int mode, int flag, int* out);
#endif

#ifndef REBREW_SERVER
int gs_CollectEvidenceForTarget(int targetId, int* outIds, unsigned short holderSlot);
int hst_ParseText_Fake_1st_Pass(char* out, int id);
#endif

#ifndef REBREW_SERVER
void* ahm_PickRandomUnknownRecipe(int player);
#endif

#ifndef REBREW_SERVER
int mis_UpdateTime(void* p, int flag, int limit);
#endif

#ifndef REBREW_SERVER
int am_CalcZunftLevel3ForSchmiedTischler(void* entity);
int gm_GetObjektByName(char* name);
void main_ExitToGameLoop(void* fn);
#endif

#ifndef REBREW_SERVER
int gm_ResetCardGameRound(void* game_state);
void WaitForSample(int* sample);
#endif

#ifndef REBREW_SERVER
struct Ent;
struct Ent* ai_PickIdleGraveyardWorker(int owner);
#endif

#ifndef REBREW_SERVER
struct Cmd;
int mis_CheckSuccess(struct Cmd* c);
#endif

#ifndef REBREW_SERVER
struct Hand;
int gm_FindCardHighStraight(struct Hand* in, struct Hand* out, int disabled);
#endif

#ifndef REBREW_SERVER
struct Cmd;
struct Ent;
int ob_UseObject(struct Ent* ent, struct Cmd* cmd);
char* mis_FindActiveMission(int* query);
int gm_HandleGegenspionage(unsigned char* e);
#endif

#endif
