#ifndef EVENT_CALLBACKS_H
#define EVENT_CALLBACKS_H

/* Inferred validator contract and declaration home; the event remains a byte view. */
typedef int (*EVENT_CHECK)(char* event);
typedef void (*EVENT_RUN)(char* event);

/* First-slot call contract is reconstructed; second/third phase contracts remain open. */
void cut_RegisterEventCallbacks(
	int kind,
	EVENT_RUN first,
	void* second,
	void* third,
	EVENT_CHECK check,
	unsigned char flag
);

void cut_MainTest(char* event);
void cut_MainSitzung(char* event);
void cut_MainProzess(char* event);
void cut_RunCombatCutscene(char* event);
void cut_MainDuell(char* event);
void cut_MainHinrichtung(char* event);
void cut_MainHochzeit(char* event);
void cut_MainGeburt(char* event);
void cut_MainTod(char* event);
void cut_MainPleite(char* event);
void cut_MainPacht(char* event);
void cut_MainFest(char* event);

/* Reconstructed court decision callback; other phase-slot contracts remain open. */
void cut_RoundProzess(char* participant, int* action);

/* Existing event helpers use word and unsigned-byte access views. */
void cut_ExecuteCutscene(int* event);
void cut_ResetEventSlots(int* event);
int cut_CutsceneReady(int* event);
int cut_IsParticipant(int participant, unsigned char* event);
int cut_CheckMaster(int* event);

int cut_ChkProzess(char* event);
int cut_NotifyCombatCutscene(char* event);
int cut_ChkDuell(char* event);
int cut_ChkHinrichtung(char* event);
int cut_ChkHochzeit(char* event);
int cut_ChkGeburt(char* event);
int cut_ChkTod(char* event);
int cut_ChkPacht(char* event);

/* Declaration only: complete allocation extent and storage owner remain unresolved. */
void he_RunSensenmann(char* e);

#ifndef REBREW_SERVER
void cut_AssignCombatTeamOrders(char* teamActor);
#endif

#ifndef REBREW_SERVER
void cut_SwitchEntityScene(unsigned char* entity, unsigned int sceneId);
#endif

#ifndef REBREW_SERVER
void cut_CollectGroundItem(char* e);
#endif

#ifndef REBREW_SERVER
int cut_ExitPendingEvtScripts(void);
#endif
int cut_GetCombatActionWeights(int id);
void cut_AIProzess(char* context, int* ev);
void cut_RunGfxCutscene(void);
void cut_SkipCombatCutscene(void* p, void* q);
void cut_UpdateCombatSelectionBox(int a0);
void cut_WaitForScriptExit(int script_id);
void cut_WaitMilliseconds(int secs);

void cut_PlayHitReaction(char* o);
#ifndef REBREW_SERVER
struct COMBAT_WORLD;
char* cut_ResolveCombatWinner(struct COMBAT_WORLD* world);
#endif

#endif
