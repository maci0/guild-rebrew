#ifndef HE_ACTION_H
#define HE_ACTION_H

/* Native action stride is 0x14c. */
typedef struct HE_ACTION {
	unsigned char kind;
	char unk_01[3];
	int serial;
	unsigned short house;
	char unk_0a[2];
	int owner;
	int unk_10;
	int unk_14[12];
	char position[0x0e];
	char unk_52[0x0e];
	char unk_60[0x0e];
	char unk_6e[2];
	int unk_70;
	void* slot;
	unsigned char flags;
	char unk_79[3];
	void* data;
	int data_size;
	int unk_84;
	int unk_88;
	int unk_8c[8];
	char unk_ac[0xa0];
} HE_ACTION;

extern HE_ACTION he_ActionSlots[1024];
void __cdecl he_AllocBetriebsPruefung(char* e);
void __cdecl he_AllocKillPlayer(char* e);
void __cdecl he_AllocPlagueEvent(char* o);
void __cdecl he_AllocSellObjekt(void* record);
void __cdecl he_FreeActionThunk(void);
void __cdecl he_HandleAction0x82SkillModifier(char* u);
void __cdecl he_InitAction0x38(char* action);
void __cdecl he_InitAction0x5d(char* e);
void __cdecl he_InitAction0x79Report(char* e);
void __cdecl he_InitEvent0a0(char* o);
void __cdecl he_InitEvent0x84Rumors(char* action);
void __cdecl he_InitMeisterpruefDialog(char* e);
void __cdecl he_InitPoliticians(char* o);
void __cdecl he_InitSimulateWirtshaus(char* e);
void __cdecl he_InitTrainieren(char* u);
void __cdecl he_NotifyContractDefault(void* recipient, int entryName);
void __cdecl he_NotifyThemaPredigt(char* preacher, char* target, int topicBuilding);
void __cdecl he_RunAction0x17(char* e);
int __cdecl he_RunAction0x52(int* action);
void __cdecl he_RunAction0x81(char* rec);
void __cdecl he_RunAction0x9d(char* u);
void __cdecl he_RunAhmBoostEssence(char* u);
void __cdecl he_RunBetriebsPruefung(char* event);
void __cdecl he_RunCharacterDeath(char* eventState);
void __cdecl he_RunCourtship(char* e);
void __cdecl he_RunDeathAnimation(char* u);
void __cdecl he_RunElectionCampaign(char* action);
void __cdecl he_RunEvent0x83TextQueue(char* u);
void __cdecl he_RunFireEvent(char* a0);
void __cdecl he_RunGebaeudeKaufangebot(char* e);
void __cdecl he_RunHausbrand(char *action);
void __cdecl he_RunHireMasterJob(char* self);
void __cdecl he_RunObjektReparatur(char* e);
void __cdecl he_RunPeriodicStipend(char* u);
void __cdecl he_RunRazzia(char* e);
void __cdecl he_RunSpecialOffices(char* o);
void __cdecl he_RunUeberfall(char* obj);
void __cdecl he_RunUpgraden(char* e);
void __cdecl he_RunWorkerStealAction(char* e);
void __cdecl he_StartAction0x4b(char* u);
void __cdecl he_StartAction0x90(char* u);
void __cdecl he_StartAction0x9d(char* o);
void __cdecl he_StartAhmUnlockRecipe(char* u);
void __cdecl he_StartBuildingExpansion(char* e);
void __cdecl he_StartCourtTrial(char* action);
void __cdecl he_StartDuellChallenge(char* t);
void __cdecl he_StartEntfuehren(char* o);
void __cdecl he_StartFest(char* e);
void __cdecl he_StartGebVerkaufen(char* u);
void __cdecl he_StartGrabpflege(char* o);
void __cdecl he_StartHireWorkerJob(char* object);
void __cdecl he_StartLoesegeld(char* e);
void __cdecl he_StartMeisterpruefungPrompt(char* object);
void __cdecl he_StartPeriodicApDrain(char* a1);
void __cdecl he_StartRazzia(char* o);
void __cdecl he_StartSellGebaeudeObjekt(char* action);
void __cdecl he_StartTalentLevelAction(void* action);
void __cdecl he_StartUeberfall(char* o);
void __cdecl he_ArrangeEntityMarkers(char* entity);
int __cdecl he_HasActiveAction0x99(int k);

#ifndef REBREW_SERVER
void __cdecl he_AllocBuildingDamageEvent(char* u);
void __cdecl he_InitAction0x69(char* e);
void __cdecl he_InitEvent0a1(char* u);
int __cdecl he_InitEventSystem(void);
void __cdecl he_InitSpecialOffices(void *self);
void __cdecl he_NotifyAlchemistDiscovery(void* entity, void* actor, void* building, void* record);
void __cdecl he_NotifyDomizil01(void* recipient, void* subject, void* targetObj, int recipeId);
void __cdecl he_RunAction0x5a(char* a0);
void __cdecl he_RunAction0x90(char* o);
int __cdecl he_RunAction0x9f(int* event);
void __cdecl he_RunAhmRefineRecipe(char* u);
#endif
void __cdecl he_NotifyConfession(void* entity, void* recipient, int church);

#ifndef REBREW_SERVER
void __cdecl he_ChargeOrCurseZigeuner(char* o, int lvl);
#endif

#ifndef REBREW_SERVER
int __cdecl he_CountEntityActions(unsigned short* e, char* b, int* out);
#endif

#ifndef REBREW_SERVER
int __cdecl he_IsEntityEligibleForAccident(unsigned short* e);
#endif

#ifndef REBREW_SERVER
void __cdecl he_NotifyContractBatch(void* recipient, int sourceName, int count, int total);
void __cdecl he_RunFreeActionStub(char* u);
#endif

#ifndef REBREW_SERVER
void __cdecl he_NotifyDomizilStatus(void* recipient, void* subject, int variant);
#endif

#ifndef REBREW_SERVER
void __cdecl he_NotifyFriedhofEvent0x414f(void* entity, void* otherEntity, int targetPtr, int actionKind, int amount, int bonus);
#endif

#ifndef REBREW_SERVER
void __cdecl he_NotifyHeimsuchung(void* subject, void* recipient, void* target);
#endif

#ifndef REBREW_SERVER
void __cdecl he_NotifyStorageTransfer(void* entity, void* otherEntity, int count, int tableIndex);
#endif

#ifndef REBREW_SERVER
void __cdecl he_RunAction0x9b(void* action);
#endif

#ifndef REBREW_SERVER
void __cdecl he_RunNone(void* event);
#endif

#ifndef REBREW_SERVER
void __cdecl he_SetEntityScriptFlag(char* obj, unsigned int flag);
void __cdecl he_ScheduleDelayedAction(char* o);
#endif

#ifndef REBREW_SERVER
void __cdecl he_ShowZigeunerMessage(char* a, char* b);
void __cdecl he_StartAction0x82SkillModifier(char* e);
void __cdecl he_StartAction0x93(char* e);
#endif

#ifndef REBREW_SERVER
void __cdecl he_StartAction0x9b(char* e);
void __cdecl he_StartAhmAction0x98(char* o);
#endif

#ifndef REBREW_SERVER
void __cdecl he_StartVorkommenGefundenMsg(void);
void __cdecl he_StartAllocGeliebte(char* action);
void __cdecl he_StartCourtship(char* e);
void __cdecl he_StartHauchDesVerfalls(char* e);
void __cdecl he_StartNecromancerFog(char* p);
void __cdecl he_StartPeriodicStipend(char* u);
void __cdecl he_StartSideChange(char* e);
void __cdecl he_StartTaschendieb(char* p);
void __cdecl he_TriggerAhmLabEvent(int city, char* owner, char* object, int mode);
void __cdecl he_UpdateEvent0a0(char* p);
#endif

#ifndef REBREW_SERVER
void __cdecl he_RunDuellChallenge(void* o);
#endif

#ifndef REBREW_SERVER
void __cdecl he_StartPamphlet(unsigned char* action);
#endif
int __cdecl he_GetEntityHomeTarget(char* h, int* out1, int* out2, int* out3);

#ifndef REBREW_SERVER
struct house;
void __cdecl he_SwapZigeunerMoods(struct house* a, struct house* b);
void __cdecl he_SendZigeunerMsg9f(char* a, char* b);
#endif

#endif
