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
#endif

#endif
