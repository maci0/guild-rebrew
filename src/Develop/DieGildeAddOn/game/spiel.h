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

#endif
