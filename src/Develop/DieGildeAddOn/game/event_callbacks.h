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

void cut_RunTobyCutscene(char* event);
void cut_RunOfficeSessions(char* event);
void cut_RunProzess(char* event);
void cut_RunCombatCutscene(char* event);
void cut_MainDuell(char* event);
void cut_PlayHinrichtung(char* event);
void cut_PlayHochzeitCutscene(char* event);
void cut_PlayBirthCutscene(char* event);
void cut_PlayDeathCutscene(char* event);
void cut_RunPleiteCutscene(char* event);
void cut_RunAuction(char* event);
void he_RunSalonEvent(char* event);

/* Reconstructed court decision callback; other phase-slot contracts remain open. */
void cut_PromptProzessChoice(char* participant, int* action);

/* Existing event helpers use word and unsigned-byte access views. */
void cut_ExecuteCutscene(int* event);
void cut_ResetEventSlots(int* event);
int cut_CutsceneReady(int* event);
int cut_IsParticipant(int participant, unsigned char* event);
int cut_CheckMaster(int* event);

int cut_NotifyProzess(char* event);
int cut_NotifyCombatCutscene(char* event);
int cut_NotifyDuell(char* event);
int cut_NotifyHinrichtung(char* event);
int gm_NotifyHochzeit(char* event);
int gm_NotifyGeburt(char* event);
int cut_CheckDeathCutscene(char* event);
int cut_BroadcastCutsceneNotice(char* event);

/* Declaration only: complete allocation extent and storage owner remain unresolved. */
/* ADDRESS: GOLDTL 0x009b0840 */
/* ADDRESS: GOLD 0x0092c500 */
extern char he_EventCallbacks[];

void EvtSensenmann(char* e);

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
void cut_HandleProzessEvent(char* context, int* ev);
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
