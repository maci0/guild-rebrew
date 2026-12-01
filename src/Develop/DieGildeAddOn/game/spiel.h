#ifndef SPIEL_H
#define SPIEL_H

struct LinkedNode;
int __cdecl gm_FreeObjectListRecursive(struct LinkedNode** head);
void __cdecl gm_ClearObjektResources(struct LinkedNode* node);
#ifndef REBREW_SERVER
extern char* lpObjektePROT;
void __cdecl rt_FreeRoutePoints(char* list);
#endif

int __cdecl gm_CalcPersonWealth(unsigned short raw_idx);

#ifndef SPIEL_EARLY_STAT_DECLARATIONS
int __cdecl gm_MapEntityStatRange(int stat_id);
short* __cdecl gm_GetEntityTableEntry(char* entity);
#endif

/* Shared entity lookup and type classification. */
int __cdecl gm_ResolveEntityById(void** dynamic, void** existing, void** static_ptr, int entity_id);
int __cdecl gm_GetBuildingTypeCategory(int type);

/* Reconstructed entity byte-access contracts; original spellings are unproved. */
#ifndef REBREW_SERVER
float __cdecl gm_GetEntitySkill(char* entity, int index);
int __cdecl gm_GetScaledEntitySkill(char* entity, int index);
float __cdecl gm_CalcSkillDuelScore(char* first, char* second, int index);
#endif
/* Client-only callers; declared in the server's spiel.c these move gm_ObjectsAvailble's code. */
#ifndef REBREW_SERVER
int __cdecl ai_RunAnschwaerzen(char* a, int b, int c);
int __cdecl ai_ExecuteAmtAction(char* entity, char* cmd, char* params);
int __cdecl ai_PlanDeathPact(int unused, char* actor, char* req, char* out);
void __cdecl ai_RollNpcActionFlags(void);
int __cdecl ai_RunBerufsausbildung(char* actor, char* x, char* y);
int __cdecl ai_RunBildungBeruf(int *a, unsigned char *b);
int __cdecl ai_RunBuergerrecht(char* entity);
int __cdecl ai_RunEducationObject(char* entity, int* action);
int __cdecl ai_RunSabotieren(char* actor, char* cmd);
int __cdecl ai_RunSecretRoomMode1(char* entity, char* request, char* params);
int __cdecl ai_RunSelectedMethod(int entity_idx);
int __cdecl ai_RunTheater(char* actor, char* x);
int __cdecl ai_RunUseObjectAnsehen(char* e, int* p, int* q);
int __cdecl ai_RunUseObjectUnversehrtheit(char* entity, int* args);
int __cdecl ai_RunVerfluchen(char* actor, char* action);
int __cdecl ai_RunZunftLevel3(int a, char* e);

void __cdecl RunSimUnfall(char* s);

int __cdecl ahm_UnlockSlotRecipe(char* p, int id);
int __cdecl FindScript(int* a);
void __cdecl LoadSampleBank(int* p);
int __cdecl ai_RunBeatUp(int actor, char* request);
int __cdecl StopScript(int* p);
int __cdecl ai_RunAlchemistryItems(char* e, char* p, char* q);
int __cdecl ai_RunBetriebBauen(char* actor, char* building_spec, char* target_arg);
int __cdecl ai_RunBuergermeisterKerker(char* actor, char* a2, char* target);
int __cdecl ai_RunCannonTower(int a1, char* firstEntry, char* secondEntry);
int __cdecl ai_RunDrohen(int actor, int a2, int a3);
int __cdecl ai_RunErpressen(int a1, int a2, int a3);
int __cdecl ai_RunMedicusAufsuchen(char* name);
int __cdecl ai_RunRepairBuilding(char* entity, char* repairReq, char* treasuryReq);
int __cdecl ai_RunSecretRoom(int a1, char* p, int a3);
int __cdecl ai_RunSecretRoomSpyKiller(char* entity, char* request, char* params);
int __cdecl ai_RunStammtisch(char* a1, char* a2);
int __cdecl ai_RunUseAmt(int a1, int a2, int a3);
int __cdecl ai_RunUseObjectGemeinheit(char* e, int* p, int* q);
int __cdecl ai_RunUsePrivs(int a, int b, int c);
int __cdecl ai_RunWohnsitzKaufen(int a1, char* a2);
int __cdecl ai_ScoreAmtsbewerbung(float* o1, float* o2, int actionIdx, char* entity, int skip, int extraA, int extraB);
int __cdecl ai_ScoreBuergermeister(float* scoreFirst, float* scoreSecond, int a2, char* candidateRecord, int a4, int a5, int a6);
int __cdecl ai_ScoreErpressen(int* firstOut, int* secondOut, int a3, int a4, int a5, int a6, int a7);
int __cdecl ai_ScoreUseParfuem(float* o1, float* o2, int idx, char* entity, int extra_a, int extra_b, char* p);
int __cdecl ai_SendHeimsuchung(char* actor, char* home, int unused, char* req);
unsigned int __cdecl ai_StartChangeProfession(int a0, char* a1, int a2, int* a3, int* a4);
int __cdecl ai_StartDummyFortpflanzung(int action, int entity, int phase);
int __cdecl ai_StartEhrerbietung(int a1, unsigned short* entity, int a3, char* result);
int __cdecl ai_StartMedicusAufsuchen(int busy, char* name);
int __cdecl ai_StartRepairBuilding(int unused, char* e, int unused2, char* out, char* out2);
int __cdecl ai_StartSpionage(int code, short* target, int zero, char* out1, char* out2);
int __cdecl ai_StartWohnsitzKaufen(int a1, char* entityRec, int phaseFlag, char* decisionMsg, int a5);
void __cdecl d2_EnterObjektInterior(void* objMessage);
void __cdecl d2_OpenLagerTradeMode2(void* p);
void __cdecl d2_OpenSpionageTargetPicker(void);
int __cdecl d2_RunEntfuehrungDialog(void* a0);
void __cdecl d2_RunFriedhofInteriorHud(int a);
void __cdecl d2_RunTheaterInteriorHud(int a);
void __cdecl d2_RunUpgradeTechTreeHud(int a);
void __cdecl d2_ShowBuildingTurnSummary(unsigned char* a);
void __cdecl d2_ShowGebaeudeSaleDialog(char* e);
int __cdecl ecmd_ZoomOnObject(int* a0, int* a1);
unsigned int __cdecl gm_ApplyRandomAffliction(unsigned short* objectContext);
int __cdecl gm_ExecCannonFire(int* a, int flag);
int __cdecl gm_FindStraftatId(unsigned int key, int start, int* out);
int __cdecl gm_GetCannonShotEndpoints(char* a, float* pa, char* b, float* pb);
int __cdecl gm_HandleFriedenStiften(unsigned char* e, unsigned char* ctx);
#endif

#ifndef REBREW_SERVER
int __cdecl ai_ExceedsEntityGoldThreshold(int id, char* thr);
#endif

#ifndef REBREW_SERVER
struct Msg;
int __cdecl ai_RunGraveyardOwner(char* e, struct Msg* m, struct Msg* out);
#endif

#ifndef REBREW_SERVER
int __cdecl ai_RunBlutrache(int actor, char *a2, char *a3);
#endif

#ifndef REBREW_SERVER
int __cdecl ai_RunDomizil(char* kontext, char* ziel, char* aktion);
#endif

#ifndef REBREW_SERVER
int __cdecl ai_RunSculpture(char* a1, char* a2, char* a3);
#endif

#ifndef REBREW_SERVER
int __cdecl ai_RunSecretRoomMode2(char* entity, char* request, char* params);
#endif

#ifndef REBREW_SERVER
struct AI_TURN_ENTITY;
void __cdecl ai_UpdateEntityTurn(struct AI_TURN_ENTITY* entity);
#endif

#ifndef REBREW_SERVER
void __cdecl he_AllocRndGeselle(char* o);
#endif

#ifndef REBREW_SERVER
void __cdecl he_RunAction0x7f(char* u);
#endif

#ifndef REBREW_SERVER
int __cdecl ai_SendHauchDesVerfalls(char* a1, char* a2, int a3, char* p);
#endif

#ifndef REBREW_SERVER
void __cdecl he_RunHireJourneymanAction(char* action);
#endif

#ifndef REBREW_SERVER
int __cdecl he_TryDispatchNpcAction(char* s, int n, int m);
#endif

#ifndef REBREW_SERVER
int __cdecl ai_StartCannonTower(int a0, char* a1, int a2, char* firstAction, char* a4);
#endif

#ifndef REBREW_SERVER
int __cdecl ai_StartVerfluchen(int action, unsigned short* entity, int a3, char* out);
#endif

#ifndef REBREW_SERVER
int __cdecl ai_SendNecromancerFog(char* actor, char* home, int req, char* plan);
#endif

#ifndef REBREW_SERVER
int __cdecl ai_ShouldAcquitTrial(unsigned short* assessor, char* trial);
#endif

#ifndef REBREW_SERVER
int __cdecl ai_RunEhrerbietung(char* entity, char* action);
int __cdecl ai_RunDeathPact(char* actor, char* home, int req, char* out);
int __cdecl ai_RunHandleGrave(int a1, char* p, char* q);
int __cdecl ai_RunPamphlete(char* a, int b, int c);
int __cdecl ai_ScoreBerufsausbildung(float* s1, float* s2, int idx, char* actor, int flag, int a6, int a7);
void __cdecl ai_ScoreDrohen(int* out1, int* out2, int a2, int a3, int a4, int a5, int a6);
int __cdecl ai_ScoreSabotieren(float* firstScore, float* secondScore, int idx, char* entity, int extraA, int extraB, int extraC);
void __cdecl ai_ScoreVerpruegeln(unsigned int* outFirst, unsigned int* outSecond, unsigned int methodIndex, unsigned char* entity, unsigned int extra1, unsigned int extra2, unsigned int extra3);
void __cdecl ai_SendAction0x8f(char* e);
int __cdecl ai_StartDrohen(int a0, unsigned short* a1, int a2, int* a3, int* a4);
void __cdecl ai_StartGrabpflege(char* obj);
int __cdecl ai_StartUsePrivs(int a1, int a2, int a3, void* firstOut, void* secondOut);
int __cdecl ai_StartZunftAufruhr(int a1, char* e, int a3, char* out);
void __cdecl ai_UpdateEntityDrives(char* e);
int __cdecl aip_ExecPamphlet(char* actor, int a2, char* x);
#endif

#ifndef REBREW_SERVER
void __cdecl d2_OpenStraftatAccusePicker(void);
#endif

#ifndef REBREW_SERVER
void __cdecl d2_RunTutorialOfficeStep(int action);
#endif

#ifndef REBREW_SERVER
void __cdecl d2_OpenShopTradePanel(void* p);
#endif

#ifndef REBREW_SERVER
int __cdecl d2_SendFriedhofUpgradeWorkerCmd(char* building, unsigned short* worker, int level);
void __cdecl d2_RunFortuneTellerHud(int a);
void __cdecl d2_RunFriedhofUpgradeWorkerDialog(char* who);
void __cdecl d2_RunGildeInfoHud(int a);
#endif

#ifndef REBREW_SERVER
void __cdecl d2_RunBuergerrechtDialog(char* p);
#endif

#ifndef REBREW_SERVER
void __cdecl d2_RunMineInteriorHud(int a);
void __cdecl d2_RunSeanceAction(char* e);
#endif

#ifndef REBREW_SERVER
int __cdecl d2_RunDivorceAction(char* p);
int __cdecl ai_StartSculpture(int action, char* ent, char* opt, char* out1, char* out2);
int __cdecl d2_ShowExpelWorkersDialog(char* e);
int __cdecl d2_RunZunftLevel2Dialog(int unused, char* target);
char __cdecl d3_RemoveAnimationIfNameContains(int a, int b);
void __cdecl d2_SelectWealthOverviewTarget(void);
#endif

#ifndef REBREW_SERVER
void __cdecl d2_SetBookmarkSlotEntity(int idx, char* e);
void __cdecl d3snd_PlayShopFavorGreeting(void *arg);
#endif

#ifndef REBREW_SERVER
unsigned int __cdecl d2_ShowExpelWorkerDialog(char* entity, int* action);
#endif

#ifndef REBREW_SERVER
int __cdecl d2_ShowMedicusDialog(unsigned char* e);
double __cdecl gm_AgeAndUpdateEntity(char* entity);
int __cdecl gm_ApplyLaw0x0bTaxSlot(unsigned short id, unsigned char* s, unsigned char flags);
void __cdecl gm_CollectAllTaxes(void);
int __cdecl gm_DispatchDebugActionKeys(void);
int __cdecl gm_FindEntityCandidate(unsigned short* actor, int queryFlags, unsigned int excludedCount, char* excludedIds, float minScore, float maxScore, unsigned short* outId);
void __cdecl gm_HandleLoesegeld(char* action);
int __cdecl gm_HasEntityTypes13AndOptionalOwnership(int key);
int __cdecl gm_HasNoType5Owner(void);
int __cdecl gm_HasZeroLaw0x11To1cSum(void);
unsigned int __cdecl gm_NextRandMod(unsigned int n);
void __cdecl gm_PushCityHistorySample(void);
int __cdecl gm_SendRandomTurnEvents(int maxExtra, int entityId);
void __cdecl gm_UpdateActiveEntities(void);
int __cdecl gv_RequestActivateSection(char* owner, char* entity, int fieldType);
void __cdecl he_InitDunkleEcke(char* u);
void __cdecl he_RunApTraitAction(char* t);
void __cdecl he_RunTimedEffectAction(char* action);
void __cdecl UsingGate(char* ev);
unsigned int __cdecl ai_MatchesBuildingFilter(short* requester, int* filterSpec, unsigned char* gebaeude);
int __cdecl gm_CollectBuildingSubObjects(unsigned char* s, unsigned short* key, int* out);
int __cdecl gm_GetJobTrainingAttributes(int skill, int* first, int* second);
int __cdecl gm_HandleVerhoer(unsigned char* e, unsigned char* action);
#endif

#ifndef REBREW_SERVER
void __cdecl d3_TriggerFriedhofChatScript(void);
void __cdecl d3_UpdateSeasonTextures(void);
int __cdecl gm_HasMinBuildingOwnershipShare(int unused, char* spec);
int __cdecl gm_CalcTrialTortureRounds(char* trial);
unsigned int __cdecl gm_FindFilteredEntity(unsigned short *entity, int filterFlags, int excludeCount, char *excludeIds, float minFavor, float maxFavor, unsigned short *out);
int __cdecl gm_HasThreeEntityHoldings(int ownerRef);
unsigned int __cdecl gm_FindSimilarEntities(unsigned short* e, unsigned int max, int a2, float lo, float hi, unsigned short* out);
void __cdecl gm_UpdateDaylightSchedule(int date);
int __cdecl gs_RemoveStraftat(int key, int force);
int __cdecl gv_MatchEntityGraveyardSlot(char* a1, char* a2);
int __cdecl gv_SendAllocGraveyardWorker(char* obj, int fieldId, int slotIndex, int workerId, int actionKind);
#endif

#ifndef REBREW_SERVER
void __cdecl gm_ComputeCannonShotStats(int value, int* out);
#endif

#ifndef REBREW_SERVER
int __cdecl gm_HandleBecircen(char* e, char* o);
void __cdecl he_AllocPredigt(char* u);
#endif

#ifndef REBREW_SERVER
unsigned int __cdecl gm_MissionRandomMod(unsigned int n);
void __cdecl he_AllocSmokeEffect(char* o);
#endif

#ifndef REBREW_SERVER
int __cdecl ai_DispatchPrivilege(unsigned short* a0, char* request, char* a2);
#endif

#ifndef REBREW_SERVER
int __cdecl gv_RequestUpdateProductionProgress(int building, int slot_type, int slot_index, int delta);
void __cdecl he_RunBuildingDamageEvent(char* u);
void __cdecl gm_UpdateAllTownSeasonPrices(void);
void __cdecl he_RunMeisterpruefungExam(char* u);
void __cdecl he_RunMeisterpruefungPrompt(char* u);
int __cdecl gm_IsGebaeudeOpen(unsigned char* p, int* lo, int* hi);
#endif

#ifndef REBREW_SERVER
int __cdecl gm_IncreaseEntitySkill(unsigned char* e, int idx);
int __cdecl ahm_CalcWorkshopOutputScore(char* a0);
int __cdecl gm_FindRichestEntity(short* out, int* value);
int __cdecl gv_CalcGravePrice(int handle, int value, int mode, int flag, int* out);
#endif

#ifndef REBREW_SERVER
int __cdecl gs_CollectEvidenceForTarget(int targetId, int* outIds, unsigned short holderSlot);
int __cdecl hst_ParseText_Fake_1st_Pass(char* out, int id);
#endif

#ifndef REBREW_SERVER
void* __cdecl ahm_PickRandomUnknownRecipe(int player);
#endif

#ifndef REBREW_SERVER
int __cdecl ai_FilterCandidateLimit(void* p, int flag, int limit);
#endif

#ifndef REBREW_SERVER
int __cdecl ai_SelectZunftPrivilegeGroup(void* entity);
int __cdecl gm_FindObjektPrototypeByName(char* name);
void __cdecl main_ExitToGameLoop(void* fn);
#endif

#ifndef REBREW_SERVER
int __cdecl gm_ResetCardGameRound(void* game_state);
void __cdecl WaitForSample(int* sample);
#endif

#ifndef REBREW_SERVER
struct Ent;
struct Ent* __cdecl ai_PickIdleGraveyardWorker(int owner);
#endif

#ifndef REBREW_SERVER
struct Cmd;
int __cdecl gm_CheckMissionCondition(struct Cmd* c);
#endif

#ifndef REBREW_SERVER
struct Hand;
int __cdecl gm_FindCardHighStraight(struct Hand* in, struct Hand* out, int disabled);
#endif

#ifndef REBREW_SERVER
struct Cmd;
struct Ent;
int __cdecl gm_UseSpecialObject(struct Ent* ent, struct Cmd* cmd);
char* __cdecl gm_FindMissionByEntityId(int* query);
int __cdecl gm_HandleGegenspionage(unsigned char* e);
#endif

#endif
