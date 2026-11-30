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

#endif
