#ifndef HE_ACTION_H
#define HE_ACTION_H

struct BUILDING_RECORD;
void he_AssignActionSlot(struct BUILDING_RECORD* activeRec, char* sceneObj, int index, unsigned char* newShown);

/* Native action stride is 0x14c. */
typedef struct HE_ACTION {
	unsigned char kind;
	char unk_01[3];
	int serial;
	unsigned short house;
	char unk_0a[2];
	int owner;
	int target_entity_id;
	int request_params[12];
	char position[0x0e];
	char due_time[0x0e];
	char last_update_time[0x0e];
	char unk_6e[2];
	int action_state;
	void* slot;
	unsigned char flags;
	char unk_79[3];
	void* data;
	int data_size;
	int pending_command_id;
	int event_gfx_slot;
	int actor_entity_ids[8];
	char request_payload[0xa0];
} HE_ACTION;

extern HE_ACTION he_ActionSlots[1024];
void he_AllocBetriebsPruefung(char* e);
void he_AllocKillPlayer(char* e);
void he_AllocPlagueEvent(char* o);
void he_AllocSellObjekt(void* record);
void he_FreeActionThunk(void);
void he_HandleAction0x82SkillModifier(char* u);
void he_InitAction0x38(char* action);
void he_InitAction0x5d(char* e);
void he_InitAction0x79Report(char* e);
void he_InitEvent0a0(char* o);
void he_InitEvent0x84Rumors(char* action);
void he_InitMeisterpruefDialog(char* e);
void he_InitPoliticians(char* o);
void he_InitSimulateWirtshaus(char* e);
void he_InitTrainieren(char* u);
void he_NotifyContractDefault(void* recipient, int entryName);
void he_NotifyThemaPredigt(char* preacher, char* target, int topicBuilding);
void he_RunAction0x17(char* e);
int he_RunAction0x52(int* action);
void he_RunSideChange(char* rec);
void he_RunAction0x9d(char* u);
void he_RunAhmBoostEssence(char* u);
void he_RunBetriebsPruefung(char* event);
void he_RunCharacterDeath(char* eventState);
void he_RunCourtship(char* e);
void he_RunDeathAnimation(char* u);
void he_RunElectionCampaign(char* action);
void he_RunEvent0x83TextQueue(char* u);
void he_RunFireEvent(char* a0);
void he_RunGebaeudeKaufangebot(char* e);
void he_RunHausbrand(char* action);
void he_RunHireMasterJob(char* self);
void he_RunObjektReparatur(char* e);
void he_RunPeriodicStipend(char* u);
void he_RunRazzia(char* e);
void he_RunSpecialOffices(char* o);
void he_RunUeberfall(char* obj);
void he_RunUpgraden(char* e);
void he_RunWorkerStealAction(char* e);
void he_StartAction0x4b(char* u);
void he_StartAction0x90(char* u);
void he_StartAction0x9d(char* o);
void he_StartAhmUnlockRecipe(char* u);
void he_StartBuildingExpansion(char* e);
void he_StartCourtTrial(char* action);
void he_StartDuellChallenge(char* t);
void he_StartEntfuehren(char* o);
void he_StartFest(char* e);
void he_StartGebVerkaufen(char* u);
void he_StartGrabpflege(char* o);
void he_StartHireWorkerJob(char* object);
void he_StartLoesegeld(char* e);
void he_StartMeisterpruefungPrompt(char* object);
void he_StartPeriodicApDrain(char* a1);
void he_StartRazzia(char* o);
void he_StartSellGebaeudeObjekt(char* action);
void he_StartTalentLevelAction(void* action);
void he_StartUeberfall(char* o);
void he_ArrangeEntityMarkers(char* entity);
int he_HasActiveAction0x99(int k);

#ifndef REBREW_SERVER
void he_AllocBuildingDamageEvent(char* u);
void he_InitAction0x69(char* e);
void he_InitEvent0a1(char* u);
int he_InitEventSystem(void);
void he_InitSpecialOffices(void* self);
void he_NotifyAlchemistDiscovery(void* entity, void* actor, void* building, void* record);
void he_NotifyDomizil01(void* recipient, void* subject, void* targetObj, int recipeId);
void he_RunAction0x5a(char* a0);
void he_RunAction0x90(char* o);
int he_RunAction0x9f(int* event);
void he_RunAhmRefineRecipe(char* u);
#endif
void he_NotifyConfession(void* entity, void* recipient, int church);

#ifndef REBREW_SERVER
void he_ChargeOrCurseZigeuner(char* o, int lvl);
#endif

#ifndef REBREW_SERVER
int he_CountEntityActions(unsigned short* e, char* b, int* out);
#endif

#ifndef REBREW_SERVER
int he_IsEntityEligibleForAccident(unsigned short* e);
#endif

#ifndef REBREW_SERVER
void he_NotifyContractBatch(void* recipient, int sourceName, int count, int total);
void he_RunFreeAction(char* u);
#endif

#ifndef REBREW_SERVER
void he_NotifyDomizilStatus(void* recipient, void* subject, int variant);
#endif

#ifndef REBREW_SERVER
void he_NotifyFriedhofEvent0x414f(
	void* entity,
	void* otherEntity,
	int targetPtr,
	int actionKind,
	int amount,
	int bonus
);
#endif

#ifndef REBREW_SERVER
void he_NotifyHeimsuchung(void* subject, void* recipient, void* target);
#endif

#ifndef REBREW_SERVER
void he_NotifyStorageTransfer(void* entity, void* otherEntity, int count, int tableIndex);
#endif

#ifndef REBREW_SERVER
void he_RunAction0x9b(void* action);
#endif

#ifndef REBREW_SERVER
void he_RunNone(void* event);
#endif

#ifndef REBREW_SERVER
void he_SetEntityScriptFlag(char* obj, unsigned int flag);
void he_ScheduleDelayedAction(char* o);
#endif

#ifndef REBREW_SERVER
void he_ShowZigeunerMessage(char* a, char* b);
void he_StartAction0x82SkillModifier(char* e);
void he_StartAction0x93(char* e);
#endif

#ifndef REBREW_SERVER
void he_StartAction0x9b(char* e);
void he_StartAhmAction0x98(char* o);
#endif

#ifndef REBREW_SERVER
void he_StartVorkommenGefundenMsg(void);
void he_StartAllocGeliebte(char* action);
void he_StartCourtship(char* e);
void he_StartHauchDesVerfalls(char* e);
void he_StartNecromancerFog(char* p);
void he_StartPeriodicStipend(char* u);
void he_StartSideChange(char* e);
void he_StartTaschendieb(char* p);
void he_TriggerAhmLabEvent(int city, char* owner, char* object, int mode);
void he_UpdateEvent0a0(char* p);
#endif

#ifndef REBREW_SERVER
void he_RunDuellChallenge(void* o);
#endif

#ifndef REBREW_SERVER
void he_StartPamphlet(unsigned char* action);
#endif
int he_GetEntityHomeTarget(char* h, int* out1, int* out2, int* out3);

#ifndef REBREW_SERVER
struct house;
void he_SwapZigeunerMoods(struct house* a, struct house* b);
void he_SendZigeunerMsg9f(char* a, char* b);
#endif

#endif
