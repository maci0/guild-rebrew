/* Declarations for game globals used from more than one translation unit. No storage lives here.
 *
 * A definition belongs in exactly one .c file:
 *   - the TU whose link position already covers that address (spiel_data.c owns g_next_object_id,
 *     src/bss_layout/bss_head2.c owns g_alloc_counter, command/command.c owns g_game_speed_index);
 *   - consult the managed data row for the current storage owner.
 *   - a string the reference stores as a literal stays a literal in the TU that uses it. A named
 *     array there is emitted before the literals.
 *
 * A file-scope declaration without extern and initializer is a tentative definition. Several of
 * those for one name, or one beside the real initializer, is a second symbol. Use extern here. */

#ifndef GAME_DATA_H
#define GAME_DATA_H

#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

/* Shared prototype-table pointer; declaration only, not a new allocation. */
extern char* g_item_def_table;

extern int gm_ActiveObjectCount;          /* 0x10035450, src/bss_layout/bss_head2.c */
extern int gm_NextEntityId;               /* 0x10030b6c, spiel_data.c */
extern int gm_ItemAmountPerTradeUnit[16]; /* 0x10030eac, spiel_data.c */
extern int gm_CurrentYear;                /* 0x10035880, src/bss_layout/bss_late.c */
extern int gm_ActiveCharacterCount;       /* 0x10035434, src/bss_layout/bss_head2.c */
extern unsigned char gm_ActiveTownIndex;  /* 0x10035439, src/bss_layout/bss_head2.c */

/* ADDRESS: SERVER 0x100256cc */
extern const float g_const_0_0;
/* ADDRESS: SERVER 0x100257c8 */
extern float g_graveyard_const_c;
/* ADDRESS: SERVER 0x100257d0 */
extern double g_const_half;
/* ADDRESS: SERVER 0x10025fa0 */
extern double gm_ItemMakerWeightReciprocal;
/* ADDRESS: SERVER 0x10025fa8 */
extern float gm_ItemMakerWeightBase;
/* ADDRESS: SERVER 0x10025fac */
extern float gm_ItemPriceCacheWriteScale;
/* ADDRESS: SERVER 0x10025fb0 */
extern float gm_ItemPriceResultMultiplier;
/* ADDRESS: SERVER 0x10025fb4 */
extern float gm_ItemPriceKind3CachedMultiplier;

extern short io_ActiveCursorX;

extern short io_ActiveCursorY;

extern char io_RightShiftKeyDown;

extern int d3_ActiveScene;

extern short d2_CursorStateId;

extern unsigned short* cut_ActivePlayerEntity;

extern char* d2_HoveredSceneObject;

extern char* sv_HoveredCharacter;

extern char* ch_ContextCharacters[32];

extern int d2_DialogButtonAction;

extern double dbl_10;

extern int d3_CurrentContextIndex;

extern int d2_ScreenSurface;

extern unsigned char d3snd_AmbientEnabled;

extern unsigned char gm_ClientModeFlags;

extern int gm_DifficultyLevel;

extern int nt_NetSyncFlags;

extern unsigned short gm_LocalPlayerSlot;

extern int main_LoopFlags;

extern signed char d3_BuildingCategorySceneIndices[];

extern char gm_EntityIdField[];

extern unsigned char* lpGebaeudePROT;

extern const float d3_ZeroVec4[4];

extern int evt_ActiveContextId;

extern int evt_LastGfxScriptId;

/* Camera globals stay plain externs here, not d3_camera.h or
 * client_lighting.h: their prototypes shift MSVC6 register choices in
 * TUs that include this header (server gm_Open and gm_AllocSpieler,
 * client ai_CalcMeisterRaeuber and d2_ShowGebaeudeRoundBalance). */
extern char* d3_ActiveCamera;

extern char* d2_VisitedBuilding;

extern char* sv_SelectedBuilding;

extern int d2_InsideBuildingActive;

extern float d3_SavedCameraPos[3];

extern float d3_SavedCameraPosY;

extern float d3_SavedCameraPosZ;

extern float d3_CameraTargetRotation[3];

extern float d3_CameraTargetRotY;

extern float d3_CameraTargetRotZ;

extern int d2_SelectedPerson;

extern char init_SceneContextIndices[];

extern int d3_CurrentFloor;

extern unsigned char* d2_InteriorBuilding;

extern float d3_CameraTargetPos[3];

extern int d3_ActiveCameraAnimation;

extern int d2_CurrentWindowId;

extern char gm_EntitySlotTable[];

extern int io_PolledCursorState[];

extern short io_PolledCursorY;

#if !defined(REBREW_SERVER)
/* Client globals declared with one type in every user; no storage here. */
extern char hst_EventHistoryFlags[];
extern char hst_HistoryGroups[];
extern char d3_SceneRenderListTailSentinel[];
extern char d3_SceneRootSentinel[];
extern char d3_ModelListSentinel[];
extern char d3_AnimListSentinel[];
extern char d3_D3DViewport[];
extern char txt_TextBanks[][0x74];
extern char io_UpKeyDown;
extern char io_LeftKeyDown;
extern char io_RightKeyDown;
extern char io_DownKeyDown;
extern const char str_space[];
extern char str_rb[];
#ifdef str_fmt_s
#undef str_fmt_s
#endif
extern char str_fmt_s[];
#define str_fmt_s "%s"
extern char str_wb[];
extern char str_fmt_i[];
extern char str_BLACK[];
extern char str_building_upgrade[];
#ifdef str_dollar_C
#undef str_dollar_C
#endif
extern char str_dollar_C[];
#define str_dollar_C "$C"
extern int cm_GameSpeedIndex;
extern char str_sp_fmt_i[];
extern char str_s_s[];
extern char str_CZ_s[];
extern char io_MessageFormatBuf[];
extern char d3_GroupsPath[256];
extern char d2_SelectedPlayerName[];
extern char nt_IniHostName[];
extern char ls_NetworkSavePath[];
extern char gm_MarketStockTable[];
extern char gm_TownRegionTable[];
extern char cut_Cutscenes[];
extern char cut_ParticipantSlots[];
extern char* gm_CardGameState;
extern char* d3_SceneRenderListTail;
extern char* d3_SceneRenderListHead;
extern char* d3_AnimListHead;
extern char* d3_SceneRootSentinelTail;
extern char* d3_ModelListHead;
extern char* d3_ObjectListHead;
/* Text table names below are unused. Their number decides operand order in cut_RunProzess and d3_CreateMorphAnimation. */
extern char* g_14a5dbc[];
extern char* gm_FemaleNames[];
extern char* sbs_BankManager;
extern char* evt_ScriptSlots;
extern char* err_TraceStackTop;
extern char* d3snd_TrackedVoiceListHead;
extern void* cut_ActiveBattleContext;
extern char* gm_HeadIconEntries;
extern int d3_LastLightingPresetSlot;
extern unsigned char d2_DirectDrawModeFlag;
extern double dbl_0_1;
extern double dbl_2_0;
extern int d2_PixelFormatCode;
extern double dbl_0_4;
extern int main_RenderElementsEnabled;
extern int d3_ActiveSelectionSlot;
extern float d3_ViewportCenterX;
extern float ai_DifficultyRate;
extern float flt_3_0;
extern int cm_SessionQuitEntityId;
extern char ch_SceneDebugSwitch;
extern float flt_0_4;
extern float flt_pi;
extern float g_662918;
extern float flt_inv_32767;
extern float flt_0_001;
extern int d2_SelectedControlMouseClip;
extern float flt_one_third;
extern float flt_0_75;
extern float flt_5_0;
extern float g_662acc;
extern float flt_inv_255;
extern float flt_40_0;
extern float flt_0_6;
extern float flt_25_0;
extern float flt_0_3;
extern float flt_32_0;
extern float flt_inv_42;
extern float d2_UiCenterScale;
extern float d3_CameraMinHeight;
extern float d3_CameraMaxHeight;
extern float gm_CityPopulation;
extern int ai_ResourceRequestCount;
extern int ai_ProductionGoodsCount;
extern int ai_MeisterHelperCount;
extern int ai_TrackedGoodPlanCount;
extern int d2_MouseX;
extern int d2_MouseY;
extern int he_ActivePromptActorId;
extern int d2_HoveredWindow;
extern int d2_FontHeight;
extern int d2_DialogCenterY;
extern int d2_CenterX;
extern int d2_DirtyMaxX;
extern int d2_DirtyMaxY;
extern int d2_DirtyMinX;
extern int d2_DirtyMinY;
extern int d3_TextureCount;
extern int d3_ObjectBasePathDir;
extern int d3_ViewportLeft;
extern int d3_ViewportTop;
extern int d3_ViewportRight;
extern int d3_ViewportBottom;
extern int d3_RenderedFaceCount;
extern int d3_RenderedVertexCount;
extern int hst_CommandlineErrorFlag;
extern int txt_EntryVariantKinds[];
extern int d2_PersonalbuchTextId;
extern int d2_MeisterbriefTextId;
extern int g_14abc2c;
extern int g_14abc30;
extern int g_14abc98;
extern int d2_ContactLagerTextId;
extern int d2_ContactTransportTextId;
#ifdef REBREW_SERVER
extern int nt_ClientSocket;
extern int nt_ConnectionClosed;
#else
struct NT_CONNECTION;
extern struct NT_CONNECTION nt_Connection;
#endif
extern int io_LeftButtonClicked;
extern int io_LeftButtonHeld;
extern int io_LeftButtonDoubleClicked;
extern int io_LeftButtonPressed;
extern int io_RightButtonReleased;
extern int io_RightButtonHeld;
extern int io_MiddleButtonHeld;
extern const int ai_SlotSearchStepTable[];
extern const int ai_SmallCellSearchSteps[];
extern int main_AmbientSoundEnabled;
extern int ch_RenderSceneId;
extern int ch_RenderSectorId;
extern int io_MouseRightBound;
extern int io_MouseBottomBound;
extern int CursorOsBypass;
extern int str_gb_prefix;
extern int d2_HistoryMenuSelection;
extern int d2_CurrentElementId;
extern int d2_CurrentFont;
extern int d2_DefaultFontSpaceWidth;
extern int d2_DefaultFontId;
extern int sv_ActiveSceneDialogId;
extern int d2_ClipRight;
extern int d2_ClipBottom;
extern int hst_HistoryTextBase;
extern int hst_HistoryTextCursor;
extern int hst_DueEventStartOffset;
extern int hst_DueEventReadOffset;
extern int cut_CombatActive;
extern int cut_EventLoopFlags;
extern int gm_DynastySequenceCounter;
extern int ls_FileVersion;
extern int d3_CameraAnimDuration;
extern int d2_HudFamilyTreeButtonId;
extern int d2_HudRankingButtonId;
extern int d2_HudCityStatsButtonId;
extern int d2_HudInventoryButtonId;
extern int d2_HudPlayerStatsButtonId;
extern int d2_HudCityMapButtonId;
extern int d2_HudCompassButtonId;
extern int d2_HudPlayerTitleButtonId;
extern int d2_HudThemeResourceId;
extern int d2_InfoPanelFormId;
extern int d2_CurrentValueBar;
extern int d2_InfoPanelTopButtonId;
extern int d2_EventBarToggleButtonId;
extern int gm_ActiveMissionEntityId;
extern int d3_ViewportLeft_2;
extern int d3_ViewportTop_2;
extern int d3_ViewportRight_2;
extern int d3_ViewportBottom_2;
extern int ch_UpdateTime;
extern int ch_LowPolyMode;
extern int io_MouseLeftBound;
extern int io_MouseTopBound;
extern int d3_CameraAnimating;
extern int sbs_BankCount;
extern int MemUsed;
extern int sb_VoiceCount;
extern int msx_Initialized;
extern int txt_EntryCount;
extern int d3_CurrentTick;
extern int d3_UniverseStateFlags;
extern int d3_MaxActiveLights;
extern int d3_ActiveSky;
extern int d2_CurrentFormIndex;
extern int d2_SuppressOverlay;
extern int d2_ClipLeft;
extern int d2_ClipTop;
extern int d2_QueuedQuadCount;
extern int d2_DrawDepthIndex;
extern int gm_CurrentHistoricalOfficeId;
extern int gm_NextHistoricalOfficeId;
extern int gm_CurrentHistoricalRulerId;
extern int gm_NextHistoricalRulerId;
extern int amt_SelectedSpecialOfficeIdx;
extern int cut_CombatUnitCount;
extern int d3_CollectedNodeCount;
extern int cut_DuelFinishedFlag;
extern int cut_StartTick;
extern int ahm_PlayerPrototypeCount;
extern int cm_LastCrimeId;
extern int gm_HeadIconCount;
extern int gm_EntityCount;
extern int d3_SceneCellTree;
extern int main_FrameLoopDepth;
extern int main_BaseFrameLoopDepth;
extern int d2_SceneOverlayModalCount;
extern int d3_CameraHorizontalIndex;
extern int d3_CameraVerticalStep;
extern int sv_SelectedPersonCount;
extern int d2_HudTreasuryCitySlot;
extern int d3snd_BookSampleBank;
extern int d3snd_DoorRoomSampleBank;
extern int msx_MusicEnabled;
extern int d3snd_SoundEnabled;
extern int main_ExitGameLoopFlag;
extern int he_LastEventSlot;
extern int d2_TutorialActive;
extern int d2_CityMapHeight;
extern int d2_CityMapWidth;
extern int d2_ActionPopupFormId;
extern int main_Instance;
extern int d3_SelectionBoxActive;
extern int d2_DependencyNodeCount;
extern int lb_LocalClientId;
extern int* msx_WaveDrivers[16];
extern int* msx_SampleHandles[16];
extern int* msx_StreamHandles[16];
extern int* cut_ActiveCutscene;
extern signed char d2_ResourceResolutionTier;
extern unsigned int d3_ShadowTextureSize;
extern unsigned short ls_SavePreviewPixels[];
extern void* tp_d3_RenderVertexBuffer;
extern void* ch_CharacterSlots[];
/* Message key; defined in he_NotifyHauchDesVerfalls.c. */
extern char str_NACHRICHTEN_FRIEDHOF_00[25];
/* Float constant read by ch_UpdateWalkOnPath and d2 HUD code (inferred role). */
extern float flt_75_0;

extern char str_Hm_das_ist_doch_nicht_verboten[];
extern float ai_DifficultyFactor;
#endif
#ifndef REBREW_SERVER
extern volatile int gm_GameTicks;
#endif
#if !defined(REBREW_SERVER) && defined(REBREW_GOLD)
extern float flt_0_01;
#endif
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
extern char* d2_Controls;
extern char d2_WindowElementIdView[];
extern char d2_WindowActiveView[];
extern char* txt_TextEntries[];
extern int io_ActiveInputState[];
extern short io_MouseY;
extern char io_LastKeyScancode;
extern int cm_StagedRawPacketLen;
extern float flt_0_01;
extern signed char gm_SelectedMissionIndex;
extern unsigned char gm_PlayerCount;
extern char* d2_FileObjTable;
extern int tp_d2_SelectedControl;
extern unsigned short* cut_CombatDefenderEntity;
extern int cut_CombatCancelledEntity;
extern int cut_CombatResolved;
extern int cut_PlunderedAmount;
extern int cut_BombSampleBank;
extern int cut_SkipMode;
extern char* sv_HoveredObjekt;
extern int gm_AllEntitiesControllable;
extern char gm_InWorldHud;
extern unsigned short gm_GameTimeHour;
extern char d3_ActiveBombs[];
extern unsigned char* lpGebaeudeINST;
extern unsigned short* lpObjekteINST;
extern char* lpObjektePROT;
#endif

int ahm_CheckFlag(void* a);
char* ahm_InitRandomEntity(void);
int amt_ClearEntityOffices(char* entity);
int amt_ApplyOfficeAssignment(char* cmd_payload);
int amt_GetRoleLevel(int role);
int amt_SwapOfficeHolders(int* arg1);
unsigned int amt_ValidateAndAssignOffice(unsigned int* arg1);
int amt_ValidateCommand(char* arg1);
int amt_ValidateOfficeCandidate(int* arg1);
int amt_fio_LoadAemter(void* streamCtx, int version);
int amt_fio_SaveAemter(void* file);
extern double gm_InitialAttributeScale;
extern double g_const_0_2;
extern const float gm_InitialPietyMinimum;
extern const float g_const_0_2f;
extern float gm_ChildBaselineDecayWeight;
extern const float g_const_1_over_252;
extern double gm_InitialExtraTraitBias;
extern const float g_const_2f;
extern double gm_InitialExtraTraitScale;
extern double gm_InitialTraitThirdComponentBase;
extern int cut_ServerNextCutsceneId;
extern const int gv_FieldEntryCapacity[4];
extern const int gv_FieldWorkerCapacity[4];
extern int gm_ObjectQueryIdFilter;
extern int gm_ObjectQueryOwnerFilter;
extern unsigned short gm_ObjectQueryTypeFilter;
extern unsigned char gm_InitialStatProfiles[780];
char* gm_AllocObjekt(int parent_id, int type, int param3);
char* gm_AllocRaum(char* geb, int obj_id);
float gm_BlendWeights(float a, float b);
int gm_CheckStatLevel(int entity_idx, int stat_id);
void gm_CleanupAllEntities(void);
int gm_FreeGebaeude(unsigned char* building);
void gm_CleanupObjectEntities(void);
int gm_EntityClassCheck(int type);
void gm_EntitySetField(void);
unsigned short gm_GetEntityType(short* entity);
int gm_GetItemGuild(int k);
int gm_GetOppositeStatIndex(int stat_id);
int gm_GetTypeProductValue(int k);
int gm_IsInRange(int x);
int gm_IsRawItem(int i);
void gm_KillAllSpieler(void);
int gm_MapEntityStatRange(int stat_id);
void gm_ObjectsAvailble(int season);
int gm_Open(char* map_id);
extern unsigned char gm_QueryFilterState;
float gm_RandomQuadratic(void);
char gm_RandomStatModifier(char stat_value);
void gm_ResetAllEntities(void);
short* gm_ResolveParentEntity(short* entity);
int gm_SumSlotTreasury(int slot);
int gv_CheckSlotActive(void* slot, int type);
int gv_MoveSlotEntry(void* a);
int gv_SetGraveHolder(void* a);
int gv_UpdateGraveCondition(void* building);
int gv_ValidateEntityAction(void* cmd);
unsigned short sim_FindAndMatchParents(unsigned int param);
void sim_SetSyncParams(int target, unsigned char type_id, unsigned int field_6, unsigned int field_10);
void srv_SeedRandomWithTime(void);

#ifndef REBREW_SERVER
struct var_428d50;
struct job;
char* CreateAnimationEvent(char* owner, char* name);
int FindStraftatIndexById(int a);
int IsRandomSecondChoice(int* unused_event);
int ObjectFlight(int* a1, int* a2, int* a3, int* a4, int* a5, int* a6, int* a7);
int PrepareBuergerrecht(void* kontext, char* objekt, int modus, char* ergebnis);
extern int SonnenstrahlenAktiv;
extern int SonnenstrahlenStartZeit;
float ahm_CalcRecipeProductivityBonus(char* entity, int key);
float ahm_GetEssenceValue(char* p, int which);
void ahm_ResetAlchemyState(int reseed);
int ahm_fio_SaveAlchemyData(void);
extern int ai_ActiveMethodCount;
int ai_CheckSculptureEligibility(char* entity, unsigned short** out);
int ai_CompareOfficeCandidates(
	unsigned short* subjectEntity,
	unsigned short* candidateA,
	unsigned short* candidateB,
	int* comparisonOut
);
int ai_DispatchDunkleEcke(char* actor, char* target, char* secondary);
extern int ai_DispatchedTradeCount;
void ai_EvaluateCardGameFold(void);
void ai_EvaluateMeister(char* ent);
int ai_FindPathFromNearestWalkable(int obj, int x, int y, int i, int j);
int ai_FireCannonVolley(char* actor, char* cannon);
int ai_GetMaxActiveTradeActions(void);
int ai_IsMethodActive(int value);
void ai_PlayCardGameTurn(void);
void ai_PopActiveMethod(void);
int ai_PrivilegeAction33AlwaysAllowed(void);
void ai_PushActiveMethod(int methodType);
int ai_RegisterDomizilMethods(char* e);
int ai_RegisterGraveyardMethods(char* e);
int ai_RegisterSocialMethods(char* e);
int ai_RequestBuyGood(char* actor, char* good, char* target);
int ai_RunBeleidigen(int a1, int a2, int a3);
int ai_RunBetriebUpgraden(void);
int ai_RunBetriebUpgradenAP(void);
int ai_RunChangeProfession(char* a, char* b, int c);
int ai_RunDummyVergnuegen(void);
int ai_RunDunkleEcke(char* e, char* a, char* b);
int ai_RunObjektKaufen(int* a, char* e, int* b);
int ai_RunRaumKaufen(int unused, char* it, char* x);
int ai_RunSecretRoomDomizilAttack(char* actor, char* ctx, char* entry);
int ai_RunSecurityObject(char* e, int* p);
int ai_RunUseDynastyObject(char* entity, int* itemReq, int* targetReq);
int ai_RunUseObjectAnsehen(char* e, int* p, int* q);
int ai_RunUseObjectMilitary(char* e, int* p, int* q);
int ai_RunUseObjectUnversehrtheit(char* entity, int* args);
int ai_RunUseParfuem(char* actor, int* itemArgs, int* animData);
int ai_RunUseSeance(void);
int ai_RunWohnsitzUpgraden(void);
int ai_RunZunftAufruhr(int a, char* e);
int ai_ScoreBeleidigen(float* o1, float* o2, int a3, char* e, int skip, int a6, int a7);
int ai_ScoreChangeProfession(
	float* firstScore,
	float* secondScore,
	int a3,
	unsigned char* e,
	int skip,
	int* a6,
	int* a7
);
int ai_SelectAnschwaerzenTargets(short* entity, int unused, char* result);
int ai_SelectEntityMethod(int entityId);
int ai_SelectPamphletTarget(char* actor, char* unused, char* out);
int ai_SelectZunftPrivilege0x20Target(char* e);
int ai_StartDummyBeruf(int a1, int a2, int a3);
int ai_StartDummyVergnuegen(int mode, int unused, int flag);
int ai_StartObjektKaufen(int a1, int a2, int k, char* it, char* out);
int ai_StartUseParfuem(int a1, int a2, int a3, unsigned char* a4);
int ai_StartUseSeance(void);
int ai_StartZunftLevel3(int a1, char* e, int a3, char* out);
void ai_StepEntityTurns(void);
extern int ai_TradeCartCount;
extern void* ai_TradeCartList[16];
extern int ai_TurnCarryAccumulator;
void ai_UpdateAllEntityDrives(void);
int am_InitMethods(void);
extern char am_MethodIniPath[];
int am_RegisterGameMethods(char* e);
int am_RunBuergermeisterUpgrade(void);
int am_RunBuyObjektAP(void);
int am_RunDummyFortpflanzung(void);
int am_RunDummyRechtschaffenheit(void);
int am_RunDummySicherheit(void);
int am_StartBetriebUpgradenAP(void);
int am_StartBuyObjektAP(void);
int am_StartDummyRechtschaffenheit(int a1, int a2, int a3);
int amt_ApplyForOffice(char* entityRecord, int officeKind);
void amt_AssignSpecialOffices(void);
int amt_CalcTotalOfficeSalaries(void);
int amt_CheckZunftTaxLaw(int rankRange);
void amt_FillOffice0x1c0x1dFromRichest(void);
void amt_FillOffice0x22FromRichest(void);
char* amt_FindOfficeHolderByType(int value);
int amt_FindOfficeWantingApplicants(int n);
int amt_GetDesireByName(char* name);
int amt_GetEffectiveRoleLevel(unsigned short id, int a1);
int amt_GetOfficeGroup(int role);
char* amt_GetOfficeOverlord(int kind);
int amt_GetSpecialOfficeId(void);
int amt_HasOccupiedOfficeType7(void);
int amt_IsCandidateInOffice(int kind, char* x);
int amt_IsNextOfficeStep(void* rec, int role);
int amt_ListPromotionOffices(unsigned char* entity, int max, int* out);
void amt_NominateSpecialOfficeCandidates(void);
int amt_ProcessOfficeElections(void);
int amt_ProcessPrivilegeIncome(unsigned short id, int pay, void* out_ptr);
void amt_RetireExpiredRulers(void);
float amt_ScoreOfficeCandidate(
	unsigned char* subjectEntity,
	unsigned short* otherEntity,
	int unusedOfficeId,
	int doubleFavor
);
void amt_SendSpecialOfficeSlot(int slot);
void amt_SetOfficeType0x27Handle(int v);
void amt_SetSpecialOfficeIndex(int value);
void amt_SetType26OfficeHolder(int holder);
void amt_SpawnHistoricalOfficeHolders(void);
int amt_ApplyForOffice(char* entityRecord, int officeKind);
void amt_SyncAllOfficeSlots(void);
void amt_TriggerOfficeActionByType(int type);
void amt_VacateSpecialOffice(void);
int amt_ValidateOfficeApplication(unsigned char* arg);
void amt_calc_zuenfte(unsigned int kind);
extern char* ch_ActionQueuePool;
extern int ch_AttachFrameValue;
char* ch_AttachMotion(char* obj, int kind);
void ch_CheckAniMorph(char* obj);
void ch_ClearCharacters(void);
void ch_ClearSceneActionFinishCallbacks(int key);
int ch_CountCharacters(int contextIndexArg, int includeTypeOne);
extern unsigned char ch_DefaultMirrorFlag;
void ch_EnsureCharacterMeshes(char* character);
int ch_FindNearbyCharacters(char* self, char** out, float range);
void ch_FinishAni(char* obj);
int ch_FinishAnimation(char* ev);
int ch_IsAnimationFinished(void* self);
extern unsigned int ch_LastUpdateTime;
char* ch_LoadCharacterMotion(char* obj, char* name, char slot);
extern char ch_MorphAnimFmt[];
int ch_MoveCharacter2Universe(char* obj, void* universe);
char* ch_NewAnimationAction(int a1, char* s, int a3, float a4);
extern char ch_PickupAnimName[36];
void ch_PlayFootstepSound(char* obj, int surface);
int ch_QueueStandUpAnimation(char* p, char* s);
char* ch_QueueWalkToDummy(char* owner, char* e);
void ch_QueueWalkToDummyRotate(char* owner, char* e);
int ch_RandomIndex(unsigned short si);
void ch_RegisterScriptCommands(void);
void ch_ReleaseMorphAnimation(char* p);
void ch_ResetGridAndUniverseCache(void);
int ch_SelectNearbyPosition(float* pos, int marker);
char* ch_SelectRandomDummy(void);
void ch_SetBodyAttachment(char* e, int mode, char* name);
void ch_SetCameraView(char* a1, int a2);
void ch_ShutdownCharacters(void);
extern char ch_StepSampleName[];
void ch_TakingObject(char* ev);
void ch_UpdateFades(void);
void ch_UpdateHeldObjectAttachment(char* entity);
void ch_Updatelowpoly(char* character);
void ch_ValidateCharacterTable(void);
void ch_ValidateObjectTables(void);
void ch_ValidateQueueTable(void);
void ch_WalkOnPath(char* obj);
void ch_WalkOnPathRotation(char* obj);
char* cut_AllocCutscene(void* src);
int cut_AreAllPlayersDone(unsigned char* cutscene);
void cut_AssignCombatUnitOrder(char* rec, char* e);
int cut_AssignConquerTarget(char* rec, char* e, char* obj);
int cut_AssignGuardOrder(char* rec, char* e);
int cut_AssignTargetOrder(char* context, char* e, char* obj, int col, int row);
extern int cut_AttackerPainSampleBank;
void cut_CleanupCutscene(void);
void cut_ClearStatusOverlaySlots(void);
extern int cut_DefenderPainSampleBank;
void cut_DestroyAllActiveCharacters(void);
unsigned int cut_ExecuteCombatAttack(int ctx, unsigned int actorArg, int targetEnt);
void cut_FadeToBlack(void);
unsigned char* cut_FindCombatTarget(char* actor);
char* cut_FindFreeCutscene(void);
void cut_HandleDuellOfficeLoss(char* duel);
int cut_HandleUnitDefeat(char* e);
void cut_InitCombatActionWeights(void);
void cut_InitCutsceneRegistry(void);
void cut_InitShufflePool(int count);
void cut_MainDuell(char* a0);
void cut_NoopTobyCutsceneStep(void);
void cut_PauseWorldAndCharacters(void);
void cut_PlaceCombatTeamAtDummies(int* arr, int teamTag);
int cut_PlunderBuildingCarts(int* cutscene, char* building, int* attacker, int unusedDefender, float scale);
void cut_QueueHideCharacter(int* a);
float cut_RandFloat(void);
extern unsigned int cut_RandomSeed;
void cut_RefreshCombatContextCharacters(void);
int cut_ReleaseSceneContexts(int* scene);
int cut_RemoveParticipant(int a, int b);
void cut_ResetCharacterSlots(void);
char cut_RunPendingCutscenes(int idx);
float cut_ScoreCombatUnitMode(void* obj, unsigned int mode);
void cut_SendExitSlotCommand(char* ctx, char* entity);
void cut_SetRandSeed(int seed);
void cut_StartCombatAttack(int* p);
extern char cut_TrialVerdicts[];
void cut_UpdateCombatEffects(void);
void cut_UpdateCombatHoverTarget(void);
void cut_WaitForPendingScripts(void);
void cut_WaitTicks(int dur);
void d2_EnterMenuScreen(void);
void d2_ShowHistoryScrollDialog(int arg);
extern int d3_RainEffect;
extern int d3_SkyLayers[6];
extern int d3_SnowEffect;
void d3s_ReleaseCache(void);
extern double dbl_1_5;
extern double dbl_3_0;
extern short ch_PathNeighborColOffsets[8];
int ecmd_LoadScene(char** filename);
int ecmd_MoveObject(char** a, int* x, int* y, int* z, int* w);
int ecmd_MoveObjectRelative(char** a, int* x, int* y, int* z, int* w);
char** ecmd_RotateObject(char** a, int* x, int* y, int* z, int* w);
int ecmd_RotateObjectRelative(char** a, int* x, int* y, int* z, int* w);
int ecmd_SetAngle(char** a, float* x, float* y, float* z);
void evt_ClearScriptFlowState(void);
void evt_CloseAllScripts(void);
extern void* evt_CommandEntryTable;
extern void* evt_ConsoleBuffer;
int evt_CountActiveScripts(void);
char* evt_FindLogicalOp(char* s, int unused, char* end);
void* evt_FindSymbol(char* ctx, char* name);
extern char* evt_GfxScriptStack[0x20];
extern int evt_GfxScriptStackDepth;
extern struct EVT_VARIABLE_TABLE evt_GlobalVariables;
int evt_ImportCommand(const char* name, void* fn, int flags, int nargs, ...);
void evt_IncludeScript(void);
int evt_InvokeExternalCommand(char* ctx);
int evt_MatchTokenPrefix(char* a, char* b);
extern char* evt_MemberScopeScript;
int evt_NormalizeScriptSource(char* src, char* dst, int* lines);
int evt_ParseScript(char* g);
int evt_ParseSymbolDeclaration(char* g, int arg);
int evt_ParseVariableAssignment(struct var_428d50* v);
int evt_ParseWhile(void);
void evt_ReadToken(char* s, void* t_arg);
void evt_RegisterCoreCommands(void);
void evt_RegisterSceneCommands(void);
void evt_RegisterSoundCommands(void);
void evt_ResetCurrentContextId(void);
void evt_ReturnFromFunction(void);
int evt_SeekSemicolon(void);
void evt_SetScriptFlowState1(void);
void evt_SetScriptFlowState2(void);
void evt_ShutdownScripts(void);
void evt_WaitAndCancelScript(int id);
void evt_WaitForScriptExit(int script_id);
extern float ch_PathNeighborStepCosts[8];
extern float flt_4;
extern float flt_6;
extern const unsigned int gm_ActionClassMaskHi;
extern const unsigned int gm_ActionClassMaskLo;
void gm_AdjustOfficeHoldersFavor(unsigned short entityId, int delta);
void gm_AdvanceGameClock(void);
void gm_AdvanceHistoricalEntry(void);
void gm_AdvanceRulerHistoricalEntry(void);
int gm_AllocRandomMissionJob(int a, int b, int c);
int gm_AmountToTradeUnits(int a, int b);
void gm_ApplyCannonImpact(int applyDamage, int impactId, int projectilePtr, int* resultOut);
float gm_ApplyEntityHealthDelta(unsigned short id, int delta);
void gm_ApplyFaithLaw(void);
void gm_ApplyGameSettings(void);
int gm_ApplyLawChange(char* msg);
void gm_ApplyMiracleEffect(char* actor, int mode);
float gm_ApplyPlagueInfection(char* p);
int lb_AreAllPlayersReady(void);
void gm_BeginPlayerTurn(void);
int gm_BoostEntitySkill1(void* entity, void* request);
int gm_BoostEntitySkill3(void* actor, void* request);
int gm_BoostEntitySkill4(char* entity, int* request);
void gm_CalcArtillerySpread(char* p, float* o1, float* o2);
float gm_CalcArtilleryVolleyCost(int level, int percent, int count);
float gm_CalcAvgEntityFavor(int entityIdx, int count, int* ids);
int gm_CalcBardPoemCost(unsigned short* e);
float gm_CalcCrimeReportChance(unsigned short* key);
int gm_CalcEntityTaxSlots(unsigned short id, int* out, int flag);
int gm_CalcEscortCost(int v, int mode);
float gm_CalcGoodBaseValue(int goodId);
float gm_CalcLevelProductionBonus(int idx);
int gm_CalcTownSlotTargetStock(int a, int b);
float gm_CalcMarketSlotPrice(int season, int slot);
float gm_CalcMarketSlotPriceByObjektId(int a, int id);
int gm_CalcProzessBasePenalty(char* action);
float gm_CalcSkillDuelScore(char* attacker, char* defender, int skillId);
int gm_CalcTownSlotProductionSupply(int a, int b);
int gm_CalcTownSlotTargetStock(int a, int b);
int gm_CalcTrialCourtFee(unsigned short* accuser, unsigned short* accused);
float gm_CalcWeightedLawFactor(int* out);
int gm_CalcWerbungSteps(int sourceId, int targetId);
int gm_CalcWorkMinutesBetween(int* startTime, int* endTime);
int gm_CanCourtEntity(int actorId, int targetId);
void gm_CancelEntityActionQueue(int* request);
extern char gm_CannonLastUpdateTime[];
extern float gm_CannonShotDirection[3];
extern float gm_CannonShotVelocity[3];
void gm_ChangeObjektZustand(int id, int delta);
int gm_CheckCardFlush(int* hand, int* out, int disabled);
int gm_CheckEntityAgeLimit(unsigned short index);
int gm_CheckPrimaryAmountThreshold(int id, char* thr);
int gm_IsInRange(int a);
int gm_CheckZunftPreismanipulation(char* entity);
extern unsigned char gm_CitySkillAverages[16];
extern char gm_CityStatsBuffer[];
void gm_CollectCardGameAnte(void);
void gm_CollectCardGameBets(void);
int gm_CollectFrequentCrimeTargets(int* ids, int* d, unsigned short k);
void gm_CollectGebaeudeUpgrades(unsigned char* e);
int gm_CollectItemSuppliers(int itemId);
void gm_CollectPopulationStats(void);
int gm_ComputeCannonShot(char* actor, char* building, int targetEnt);
void gm_CountBoardCardRanksAndSuits(int* h, int* rank_n, int* rank, int* suit_n, int* suit);
int gm_CountBuildingExtensions(char* p);
void gm_CountBuildingWorkers(char* o);
int gm_CountMissionEntriesByKey(int key);
int gm_CountStraftatenForEntity(int a);
unsigned short gm_AllocClientSpieler(
	int type,
	int mother_id,
	int father_id,
	int arg4,
	char* location,
	int arg6,
	int arg7,
	int arg8
);
void gm_CreateSetupFamily(void);
void gm_DealFifthCard(void);
void gm_DealFourthCard(void);
void gm_DealInitialCards(void);
int gm_DecayServantHealth(char* entity);
void gm_DispatchDebugSubsystemKeys(void);
int gm_DrawCard(int owner);
int gm_EntitiesDifferByOwnerPtr(char* a, char* b);
extern char gm_EntityAgeField[];
extern char gm_EntityAgeLimitField[];
void gm_EntityMessageNoop(void);
extern char gm_EntityNameField[];
void gm_EquipDuelist(char* obj, unsigned char mode);
int gm_EstimateEntityDeathAge(char* p);
void gm_EvaluateCardGameBoard(void);
int gm_EvaluateCardHand(int value, int* out1, int* out2, int* out3, int* out4);
unsigned int gm_ExecZunftPreismanipulation(char* self, int* packet);
int gm_FindBestBalancedTile(
	char* self,
	int centerColumn,
	int centerRow,
	int searchRadius,
	unsigned int* resultColumn,
	unsigned int* resultRow
);
int gm_FindBestCombatCell(
	char* self,
	int centerCol,
	int centerRow,
	int searchRadius,
	unsigned int* outCol,
	unsigned int* outRow
);
int gm_FindBuildingPrototypesByCategory(int type, int* out);
int gm_FindCardPair(int* h, int* out, int skipFirst);
int gm_FindCardRankGroup(int* h, int requireOwner, int skip, int* out);
int gm_FindCardThreeOfAKind(int* h, int* out, int startAtTwo);
char* gm_FindFallbackPublicBuilding(char* entity, int* id, int* sub);
int gm_FindFirstFreeDuelistSlot(int* slots);
int gm_FindGebaeudePrototypeByName(const char* name);
int gm_FindMatchingLawEntry(int x);
int gm_FindNearestWalkableTile(int x, int y, int* out_x, int* out_y);
int* gm_FindNextMissionSpec(int key, int* previous);
int gm_FindSlot170Entry(int value);
int gm_FindStraftatIndex(unsigned int key, int start);
void gm_FreeHeadIconTable(void);
int gm_FreeGebaeude(unsigned char* o);
int gm_FreeHistoricalTable(void);
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
void gm_GetArtilleryLimits(char* p, int* a, int* b);
int gm_GetBuildingCategorySlot(int buildingType, int* out);
float gm_GetBuildingLevelRatio(void);
int gm_GetBuildingOptionCount(char* building);
int gm_GetBuildingProtLevel(unsigned char* arg);
int gm_GetBuildingSlotCapacity(char* p);
int gm_GetBuildingSlotLimits(int idx, int* out);
float gm_GetCannonPowerScale(char* p);
float gm_CalcEntityFlatDistance(char* b, char* a);
unsigned char gm_GetCitySkillAverage(int index);
float gm_GetEntityGridDistance(void* a0, int gridX, int gridZ);
float gm_GetEntityHealthRatio(char* ent);
int gm_GetEntityOfficeRank(unsigned short slotId, int directOnly);
float gm_GetEntitySkill(char* entity, int skill_index);
int gm_GetGameSpeedSetting(void);
short gm_GetGedichtCount(void);
int gm_GetHighestCard(int* hand, int skipFirstTwo);
float gm_GetJusticeRating(void);
int gm_GetKircheRank(int entityIdx, int add);
void gm_GetKircheTop5(int* ids, int* vals);
int gm_GetSeasonFromDate(char* date);
float gm_GetTypeWageBase(unsigned char* p, int k, int a, int b);
int* gm_GetUnitWeaponSpec(char* obj);
void gm_HandleHausbau(char* a0);
int gm_HasActiveMission(int key);
void gm_InitChurchAndGuildStocks(void);
void gm_InitCivicBuildings(unsigned int ownerSlot);
void gm_InitGameSession(void);
void gm_InitItemBuildingMap(void);
void gm_InitStartingBuildingsAndWorkers(void);
void gm_InitStartingEntitiesAndRelations(void);
void gm_InitTownGoodsTable(int which);
void gm_InitializeShopInventory(void);
int gm_IsActionAllowedForEntity(unsigned short* self, int* action, unsigned char* entity);
int gm_IsActiveWithoutThievesGuild(char* a);
int gm_IsPersonKind01InLocalTown(unsigned short* e_arg);
int gm_IsEntityOrphaned(unsigned char* p);
int gm_IsLocalSimEntity(char* entity);
int gm_IsMapTileWalkable(int x, int y);
int gm_IsNpcEntityState(char* a);
int gm_IsLivingPersonKind0(int slot);
int gm_IsSlotActivePerson(unsigned short slot);
int gm_IsSlotLivingPerson(int slot);
int gm_IsSlotNpcPerson(int slot);
int gm_IsSlotPlayerPerson(int slot);
int gm_IssueEscapeOrder(char* rec, char* e, char* obj);
int gm_JobToBuildingCategory(int a);
int gm_JobToBuildingType(int a);
extern int gm_LastStampedItemTime;
extern char gm_LawEntries[];
int gm_LoadCityIniData(char* name, int idx);
char* gm_LookupMissionSpec(int key);
int gm_LookupSlot170ByKey(int selectedKey);
char* gm_LookupSpecialObjectRecord(int key, int* out);
void gm_MaintainNpcPopulation(void);
int gm_MapZunftToBuildingCategory(int zunft);
int gm_MatchSlotEntryId(int* needle, int* list);
extern char gm_MissionJobs[];
int gm_NextCyclicShuffledIndex(int a);
float gm_NextLCGFloat(int* rng);
int gm_ObjAdjustSkills(char* subject);
int gm_ObjApplyAction0x5b(char* e, char* action);
int gm_ObjBefriendSameGender(char* ent, int* arg);
int gm_ObjBoostOneSkill(unsigned char* e, int* action);
int gm_ObjBoostTwoSkills(unsigned char* e, int* ctx);
int gm_ObjCreateMutualRivalry(char* e, char* request);
int gm_ObjCureFirstAffliction(char* entity);
int gm_ObjDrainRandomSkill(unsigned char* e, char* request);
int gm_ObjForceSellBuildingStock(char* actor, char* action);
int gm_ObjGrant2ActionPoints(char* p);
int gm_ObjGrantAffinity25(unsigned char* obj, int* arg);
int gm_ObjHalveWorkerLevel(char* cmd, char* arg);
int gm_ObjInflictTargetAffliction(char* cmd, char* action);
unsigned int gm_ObjLowerMutualAffinity(int actorRec, int eventArgs);
int gm_ObjSabotageBuildingHealth(unsigned char* obj, int* arg);
int gm_ObjSendMsg0xa4(char* obj);
int gm_ObjSendTargetMsg0xa3(char* e, char* request);
int gm_ObjSetBuildingFlag0x1000(char* e, char* context);
int gm_ObjSetBuildingFlag0x2000(char* e, char* request);
int gm_ObjSetEntityFlag0x100000(char* e, char* action);
int gm_ObjSetEntityFlag0x200000(char* actor, char* action);
int gm_ObjSetEntityFlag0x400000(char* e, char* action);
int gm_ObjSpendThreeActionPoints(char* e);
int gm_ObjTriggerAction0x35(char* e);
int gm_ObjTriggerMultiCrimes(char* ent, int* arg);
int gm_ObjTriggerRandomCrime(char* ent, int* arg);
void gm_PickCardGameBet(void);
int gm_PickRandomBuildingPoint(float* out);
unsigned short gm_PickRandomGedichtVariant(int id);
int gm_PickRandomHeadPortrait(void);
int gm_PickRandomMissionEntry(int key);
unsigned short gm_PickRandomOfferId(int lo, int hi);
char* ai_PickBuildingSite(char* u, int key);
int gm_PickRandomType26HeadPortrait(void);
unsigned short gm_PickUniqueOfferId(int count, unsigned short* ids);
char* gm_PickUnusedPresetCharacter(void);
int gm_PickWirtshausGuest(int kind);
void gm_PostPeriodicCityReport(void);
extern char gm_PrivilegeHandlers[];
int gm_QuerySeason(int* clock);
void gm_RandomizeIntArray(unsigned int n, int* arr);
void gm_RebuildCrimeGrid(void);
unsigned int gm_RebuildLoadedReferences(void);
void gm_ObjectsAvailble(int season);
void gm_RemoveClientEntityLink(char* p);
int gm_SubObjekt(int a, int b, int c);
void gm_RemoveSpecialTableItems(char* entity);
int gm_ReplaceActivePlayerCardSlot(int a1);
void gm_ReplenishOfficeCandidates(void);
void gm_ResetCityStats(void);
void gm_ResetDynastySlot(int idx);
void gm_ResetHistoricalCursors(void);
void gm_ResetSlot170Table(void);
void gm_ResetWarehouseStock(void);
short gm_ResolveCardGameWinner(void);
short* gm_ResolveEntityOwnerBuilding(short* entity);
void gm_ResumeGame(void);
int gm_RollFavorRatioCheck(int entity1, int entity2, int numerator, int denominator);
void gm_RolloverBuilding0x16Stats(void);
int gm_RunDuelChallengeAction(char* actor, char* request);
int gm_RunIntimidationAction(unsigned char* obj, char* request);
void gm_RunRoundUpdate(void);
float gm_ScorePositionBalance(char* self, int x, int z, float range);
char* gm_SelectEntityHeir(char* e);
void gm_SessionInitNoop(void);
void gm_SetEntityLevel(int id, int nk);
void gm_SetFirstMissionJob(int entityId, int missionOp);
void gm_SetMissionOverrideFlag(void);
void gm_SetSlotCallback(int id, void* fn, void* ctx);
void gm_SettleCardGameRound(void);
void gm_ShutdownGameRuntime(void);
void gm_SimulatePoliticians(struct job* job);
extern char gm_SmallEntityTable[];
int gm_SolveBallisticTrajectory(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h, void* i);
void gm_SortEntitiesByName(int n, int* arr, int flag);
int gm_AlwaysAllowSpecialObjectUse(void);
void gm_StartGroundCollectAction(int* args);
void gm_StartGroundPickupAnimation(int* a);
void gm_StepCityPopulation(void);
int gm_TryRecordCrime(int idx, int id, int actorId, int targetId, int locationId);
int gm_SumBuildingComponentValues(int idx, int type);
int gm_SumContainerCredits(int containerId);
int gm_SumStraftatSeverity(int entityId);
extern float gm_TargetCityPopulation;
extern const __int64 gm_TargetPersonTypeMask;
void gm_TickStampedItems(void);
extern char gm_TownTable[];
int gm_TradeUnitsToAmount(int a, int b);
int gm_TransferAndSellAssets(char* bld1, char* bld2, char* entity, char* otherEntity);
int gm_TransferDynastyEstate(int sourceId, int targetId);
void gm_UpdateAmbientAnimals(void);
int gm_UpdateBuildingSubsidies(void);
void gm_UpdateDisasterState(void);
void gm_UpdateEntityAgingAndTraining(int index);
void gm_UpdateEntityPregnancy(char* entity);
void gm_UpdateGraveyardFlags(void);
void gm_UpdateMarketStockSlots(int player);
void gm_UpdateTownSeasonPrices(int townRow, char* timeSource);
void gm_UpdateWeatherAndSky(void* now, int flag);
int gm_UseSkillModifier82Stats0And4(char* e, char* request);
int gm_UseSkillModifier82Stats3And2(unsigned char* obj, int* request);
int gm_UseSkillModifier82Stats3And5(char* e, char* request);
int gm_UseSmokeOrUnkendunkEffect(char* entity, int* target);
extern char gm_WeaponSpecs[];
int gs_AddBeweis(int evidence_key, int owner);
int gs_AllocEvidenceSlot(int owner, int key);
int gs_ClearStraftatenByIds(int target, int count, int* ids);
int gs_CollectStraftatenByState(int state, int* out);
int gv_BuryInGrave(char* e);
float gv_CalcDecayReduction(char* graveyard);
int gv_CalcGraveUpgradePrice(int entity, int currentTier, int targetTier, int* ownerShareOut);
float gv_CalcSeanceBonus(char* p);
#if !defined(REBREW_GOLD)
int gv_FindEntityGraveSlot(int entity, unsigned char** out_building, void** out_slot);
#endif
void gv_FreeFieldAllocs(int* slot);
int gm_GetEntitySlotIndex(int owner, void* item);
int gv_MatchEntityGraveyardSlot(void* a0, void* a1);
int gv_RentGravePlot(char* req);
void gv_UpdateGraveyardPlots(char* entity);
void he_AbortActionIfFlag2(char* e);
void he_AccumulateEvent0a1Yield(char* u, int count);
void he_AddActionActor(int slot_idx, char* action);
void he_AllocAction0x7f(char* o);
void he_AllocDummyEvent(void);
void he_AllocGebaeudeBauen(char* u);
void he_AllocNone(void* a1);
void he_AllocProduktion(char* e);
void he_ApplyAction0x92Favor(char* o);
void he_ApplyTransportSpeedModifiers(char* a, char* b);
void he_AwardEvent0a0Bonus(char* action);
void he_AwardEvent0a1Yield(char* entity);
void he_BroadcastPlagueOutbreak(void);
void he_BroadcastReaperEvent(void);
void he_CancelErforschenActions(char* object);
void he_CharacterBehavior(char* u, int where);
void he_ClearActivePlayerActions(void);
void he_ClearDunkleEcke(void);
int he_CountActionActors(char* action);
int he_CountActiveTradeActions(void);
char* he_CreateAnimatedEntityMarker(char* effectState, char* name, char* entity);
extern char he_DomizilNotifyKey[];
void he_EnsureAction0x6b(void);
void he_EnsureAction0x6d(void);
void he_EnsureAction0x7a(void);
void he_EnsureAhmAction0x98(void);
void he_EnsureCityAction0x86And0xa2(void);
void he_EnsureCityBuilding0x2bActions(void);
int he_EventShutdownPostFreeNoop(void);
int he_EventShutdownPreCoreNoop(void);
int he_FindActionMetaName(char* ent, int owner, char* out);
int he_FindNextTargetBuilding0a1(char* e);
void he_FreeActionEvent154Thunk(void);
void he_FreeActionEvent41Thunk(void);
void he_FreeActionHandler123InitThunk(void);
void he_FreeAllActions(void);
int he_GetActionProgress(char* e, int* owner, float* frac, int want_idle);
int he_GetActiveKrediteByBorrower(int id, char* owner, char** out);
int he_GetActiveKrediteByLender(int key, char* obj, unsigned int id, char** out);
int he_GetEntityReturnTarget(char* h, int* out1, int* out2);
int he_HasActiveGrabpflege(char* p, int a, int b);
int he_HasNoActiveAction0x9b(char* b);
int he_HasNoActiveAssassinAction(void* entry);
void he_InitOfficeAudit(char* action);
void he_InitTitleAward(char* o);
int he_IsEntityEligibleForIllness(unsigned short* e);
void he_NotifyStraftatExpired(void* recipientRecord, void* messageSubject);
void he_OpenHelpEvents(char* name);
int he_PickNearestWirtshaus(char* h, int n, char** list, int* out1, int* out2);
char* he_PickRandomTransporterDummy(char* o);
void he_PostSimPersonal(void);
void he_PruneStammtischSeats(void);
int he_QueueTradeWareCommand(char* rec, char* e, char* obj);
void he_RedirectStreifeSelection(void);
int he_RegisterAction0xa2Handler(void);
unsigned int he_RegisterActionHandlers(void);
int he_RegisterActionMeta(int key, char* name, int a, int v, int w);
int he_RegisterAhmHandlers(void);
int he_RegisterAssassinHandlers(void);
int he_RegisterCoreActionHandlers(void);
int he_RegisterEventHandlers(void);
int he_RegisterFriedhofHandlers(void);
int he_RegisterZigeunerHandlers(void);
void he_RemoveAction0x92Favor(char* u);
void he_RemoveActionActor(int slot_idx, char* action);
void he_ResolveAccidentOutcome(char* a1, char* entity, char* a3, char* a4, int a5, float value);
void he_RestartAction0xa6(void);
void he_RestartMarktSupervisor(void);
void he_RollTripletEventScores(char* action, unsigned short* first_ent, unsigned short* second_ent);
void he_RunAbbau(char* self);
void he_RunAction0x0c(char* u);
void he_RunAction0x6f(char* e);
void he_RunDailyActionMaintenance(void);
void he_RunDueActions(void);
void he_RunDummyEvent(void);
void he_RunFriedhofStealAction(char* e);
void he_RunGrabpflege(char* a0);
void he_RunHandelsrouteTrade(char* a);
void he_RunLevelTraining(char* t);
void he_RunMissionCheck(char* u);
void he_RunNeueVorkommenSuchen(char* e);
void he_RunProduktion(char* e);
void he_RunResourceSuchen(char* obj);
void he_RunRouteSupervisor(char* h);
void he_RunSuchen(char* e);
int he_SaveEvents(void* stream);
void he_ScheduleZigeunerActionExpiry(char* o);
int he_SendEvent096(char* e, int* list, int idx);
extern int he_SensenmannMusicActive;
void he_SetActionSubject(char* p, int slotId);
void he_SetGfxInfoEnabledByKey(int k, int v);
int he_ShutdownCoreActionHandlers(void);
int he_SpawnSensenmann(char* action);
void he_StartAbbau(char* obj);
void he_StartAction0x0c(char* action);
void he_StartAction0x2e(char* entity);
void he_StartCountdownAction(unsigned char* e);
void he_StartElectionCampaign(char* p);
void he_StartFriedhofStealAction(char* object);
void he_StartHandelsrouteTrade(char* c);
void he_StartMissionCheck(char* o);
void he_StartNightWatchmanAnnouncements(char* a0);
void he_StartResourceSuchen(char* p);
void he_StartSimPersonal(char* h);
void he_StartSuchen(char* o);
void he_StartWorkerQuitAction(char* h);
void he_StepTransportCarrier(char* e);
void he_StepTransportCart(char* e);
void he_StepTransportEntry(char* ev);
int he_SumEventCostsForSubject(int k);
int he_SumEventValuesForSubject(int k);
void he_TickApEvents(void);
void he_TransportStadtStadt(char* transportEvent);
void he_TriggerLeaseOffer(void);
void he_UpdateEvent0a1(char* entity);
extern int hst_HistoryTextSize;
int hst_IsCandidateUnlisted(int id);
void hst_LoadHistoryText(void);
int hst_ParseCommandline_2nd_Pass(int textRef);
int hst_ReadNextChronicleEntry(char* a0, char* outputText, int a2);
void hst_ResetHistoryState(void);
void hst_SetHistoryScrollModeFlag(unsigned char value);
void hst_ShowDueTextScroll(void);
void hst_SplitFormatPrefix(char* src, char* out, int* consumed, int* rest);
void init_AllocateKind0bSceneSlot(void);
void init_AssignBuildingNames(void);
void init_Betrieb(unsigned char* building);
void init_BuildObjectProducerTables(void);
void init_LoadCharacterNames(void);
void init_LoadGebaeudeScene(int prototypeIndex);
void init_LocalData(void);
int io_BuildKeyTranslateTable(void);
void io_ClearInputButtonFlags(unsigned char flags);
void io_ClearInputState(void);
void io_ClearMouseAndKeyState(void);
void io_CloseRegistryKey(int value);
int io_CopyTrailingDigits(char* s, int end, char* out);
void io_FormatInputError(int unused, int hr, char* fmt, ...);
extern char io_GameIniPath[260];
extern int io_InputSuspended;
void io_LoadIniSettings(void);
int io_OpenRegistryKey(const char* sub, int mode);
extern unsigned char io_OptCameraSpeed;
extern int io_OptGameSpeed;
extern unsigned char io_OptHelpEvents;
extern unsigned char io_OptHints;
extern unsigned char io_OptInvertMouse;
extern unsigned int io_OptMouseSpeed;
extern unsigned char io_OptPanelHelp;
extern unsigned char io_OptPanelMode;
extern unsigned int io_OptScrollSpeed;
extern unsigned char io_OptShowCursorTxt;
extern unsigned char io_OptShowGebInfo;
int io_ParseCsvIntList(char* s, int* out, int max);
void io_PollKeyboardInput(void);
void io_PollMouseInput(void);
extern int io_PolledRightButtonReleased;
void io_PopQueuedInputState(void);
extern int io_RepeatKeyTick;
void io_SaveIniSettings(void);
void io_SaveMessageFilterMask(void);
void io_SetMouseSensitivity(int value);
void io_ShutdownInput(void);
void io_SwapMouseButtons(void);
char io_TranslateKeyCode(int shift, int ctrl, int alt, char key);
void io_UpdateMouseClickState(void);
void io_WriteRegistryString(int key, int name, char* text);
char lc_CollectVegetationObjects(char* obj, void* list);
int lc_GebaeudeAusrichten(int gebaeudetyp, char* name_aus);
void lc_PlayerInJail(void);
void lc_SetVegetationVisible(char* node, int flag);
void ls_QuickSave(void);
extern char main_AppInstance[];
int main_CheckExistingInstance(void** mutexOut);
extern char main_CitiesDataPath[128];
void main_ClearStartupBuffer(void);
void main_CloseFrameRateTimer(void);
void main_DestroyGameWindow(void);
void main_FadeOutToBlack(void);
void main_FormatGameVersion(char* out);
extern int main_FrameCounter;
extern float main_FrameRate;
int main_GetLanguage(void);
extern char main_IniLanguage[64];
extern int main_IniTextureDivider;
void main_InitFrameProfile(void);
void main_InitFrameRateTimer(void);
int main_IsScreensaverActive(void);
extern int main_IsWindowsNT;
void main_LoadMessageFilterMask(char* text);
extern int main_MenuMusicTrack;
void main_NoopCrashCallback(void);
int main_OpenEngine(void);
extern int main_PendingGfxApply;
void main_PlayIntroMovies(void);
extern unsigned int main_PlayerTurnIndex;
extern int main_QuitAppFlag;
extern unsigned char main_ResolutionIndex;
int main_RunRainierProtectionCheck(void);
void main_RundenBeginn(void);
void main_SampleFrameCounter(void);
extern int main_ScreensaverWasActive;
extern int main_ShowIntroFlag;
void main_ShutdownEngine(void);
void main_ShutdownGameModules(void);
void main_ShutdownSubsystems(void);
void ob_HandleBepflanzung(char* gebaeude);
void rd_AddUnusedBauplatzToSupermap(int ctx);
void rd_AllBauplatzToSupermap(char** context, char* object);
void rd_FillSupermapQuad(char** context, float* points, unsigned char byte_value, int record_value);
char* rd_GetBKSize(char* name);
void rd_ProjectWorldToSupermap(float* ox, float* oy, float* position, char* object, char** ctx);
char* rd_object(void* stream, char* parent, unsigned int version, unsigned char resources);
extern char str_NACHRICHTEN_HS_22[];
void sv_ClearObjectSelection(void);
extern char sv_EntityGreyTintFlags[];
void sv_ResetSelectionState(void);
extern char* txt_NoEntityName;
struct path_421350;
unsigned short FindPath(struct path_421350* path, char* map, int x0, int y0, int x1, int y1, int flags);
int rt_CountRoutePoints(char* p);
int SetEmitterAcceleration(void** emitter, int* x, int* y, int* z);
int SetEmitterPlane(void** pp, int* normalX, int* normalY, int* normalZ, int* distance);
int SetEmitterRndVelocity(void** emitter, int* a2, int* a3, int* a4);
int SetFogSet(int* a, int* b, int* pct);
int SetLightSet(int* a1);
int SetNoTextures(int* value);
#endif

int ahm_GetCommandPayloadSize(unsigned char* cmd_payload);
extern double dbl_1_0;
extern float flt_0_2;
extern float flt_0_33;
extern float flt_30_0;
extern float flt_4_0;
extern float g_alchemy_half;
extern float g_alchemy_one;
extern const int gm_PowerOfTwoMasks[];
extern const int g_field_worker_count_wt3[4];
char* sim_CreateCitizen(
	char flags,
	unsigned int citizen_type,
	int parent_id,
	unsigned char occupation_code,
	unsigned char worker_role_id,
	unsigned short* workplace
);

#ifndef REBREW_SERVER
struct hm_6a2900;
struct modelent;
extern char* SonnenstrahlenObjekt;
extern int ahm_AlchemyRngSeed;
extern int ahm_DrawSlotXCursor;
extern int ahm_DrawSlotXStep;
extern int ahm_DrawSlotYCursor;
extern int ahm_DrawSlotYStep;
extern int ahm_DrawStepCandidates[];
extern int ahm_PlayerPrototypeDrawIdx;
extern int ahm_RecipePrototypeCount;
extern int ahm_ReloadProtoFlag;
extern int ahm_ReloadProtoParam;
extern int ahm_ReloadProtoParam_2;
extern int ai_ArmorGoodsIds[];
extern char* ai_CurrentMeisterBuilding;
extern int ai_EvaluatedMeisterBudget;
extern int ai_MeisterAssignedEntityId;
extern int ai_MeisterDebugProdCount;
extern char ai_MeisterDebugProdRecords[];
extern int ai_NextTurnEntityIndex;
int ai_ScorePamphlete(
	float* firstScore,
	float* secondScore,
	int a3,
	unsigned char* entity,
	int skip,
	int* firstResult,
	int* secondResult
);
int ai_ScoreUseTrank(
	float* firstScore,
	float* secondScore,
	int idx,
	unsigned char* entity,
	int extra,
	int* firstResult,
	int* secondResult
);
extern int ai_MeisterTradeAbortFlag;
extern const int ai_SmallPrimeSteps[];
extern int ai_SysMessageRoundFlag;
extern int ai_TickEnabled;
extern char ai_TrackedMeisterGoodsPlans[];
extern int ai_WeaponGoodsIds[];
extern float am_MethodEffectValues[];
extern char* am_MethodInitScriptBuffer;
extern int amt_RoleCountsByLevel[10];
extern const int amt_SpecialOfficeFlagMasks[3];
extern char ch_AmbientLivestockNames[][32];
extern int ch_DirtyGridMaxX;
extern int ch_DirtyGridMaxY;
extern int ch_DirtyGridMinX;
extern int ch_DirtyGridMinY;
extern int ch_FadeSlots[0x30];
extern int ch_FootstepVoicesThisFrame;
extern float ch_GameWalkSpeedScale;
extern int ch_GridBackupLayerA[];
extern int ch_GridBackupLayerB[];
extern int ch_MorphFrameValue;
extern float* ch_PathCostTable;
extern unsigned char ch_PathForwardFlag;
extern unsigned short ch_PathGoalNode;
extern void* ch_PathGridMap;
extern int ch_PathGridMask;
extern char* ch_PathGridSceneCache;
extern int ch_PathGridShift;
extern float ch_PathHeuristicScale;
extern unsigned short ch_PathMeetNode;
extern short ch_PathNeighborRowOffsets[8];
extern unsigned char ch_PathReverseFlag;
extern short ch_PathSearchMark;
extern short ch_PathSearchSteps;
extern unsigned short ch_PathStartNode;
extern unsigned short ch_PathTargetNode;
extern float ch_PathTerrainCostMatrix[][15];
extern int ch_PathUseForwardSearch;
extern char* ch_RenderContextSceneCache;
extern char ch_SceneBusyTable[];
extern int ch_SkipUpdateFlag;
extern int ch_UpdateCharactersEnabled;
extern char ch_WalkPathCells[];
extern float ch_WalkPathWorldOffset[3];
extern int cut_AttackerAttackSampleBank;
extern int cut_AttackerClickSampleBank;
extern char cut_AttackerCombatType[];
extern int cut_AttackerOrderSampleBank;
extern char cut_AttackerTauntSampleBank[];
extern unsigned char* cut_BlackFadeOverlay;
extern int cut_ClockDeadline;
extern int cut_ClockExpired;
extern int cut_CombatActionWeights[];
extern unsigned short* cut_CombatAttackerEntity;
extern char cut_CombatMoveMarkerObject[];
extern char cut_CombatSampleBank[];
extern char cut_CrossbowSampleBank[];
extern int cut_CurrentTick;
extern char* cut_CutsceneSpectators[];
extern char cut_DaggerSampleBank[];
extern int cut_DefenderAttackSampleBank;
extern int cut_DefenderClickSampleBank;
extern char cut_DefenderCombatType[];
extern int cut_DefenderOrderSampleBank;
extern char cut_DefenderTauntSampleBank[];
extern char cut_DuelAccuracyBoostA;
extern char cut_DuelAccuracyBoostB;
extern char cut_DuelDamageReductionA;
extern char cut_DuelDamageReductionB;
extern char* cut_DuelFighterA;
extern char* cut_DuelFighterB;
extern unsigned char cut_DuelHitPointsDeltaA;
extern unsigned char cut_DuelHitPointsDeltaB;
extern int cut_DuelHudFormId;
extern int cut_DuelTurnCounter;
extern int cut_DuelTurnPhase;
extern int cut_PendingCutscenesReady;
extern char cut_PistolSampleBank[];
extern int cut_SceneCutsceneDepth;
extern int cut_SceneScriptId;
extern char cut_ShufflePoolLimit[];
extern char cut_ShufflePoolPos[];
extern char cut_SwordSampleBank[];
extern int cut_TacticalCombatPaused;
extern char cut_TrialVoteRecord1Field84[];
extern char cut_TrialVoteRecord2Field84[];
extern int cut_TurnDurationTicks;
extern int d2_InventoryPanelWindowId;
extern unsigned char d3_OptLodHandling;
extern unsigned char d3_OptShadowDetail;
extern unsigned char d3_OptTextureScale;
extern int evt_BraceDepth;
extern int* evt_CommandLineArgs;
extern char evt_Delimiters[30][5];
extern char evt_Keywords[9][16];
extern int evt_LastTokenKind;
extern int evt_LoadedScriptLen;
extern int evt_NativeMathResultBits;
extern int evt_NextScriptId;
extern int evt_NormalizeDebugOffsets[2048];
extern int evt_ScriptErrorCount;
extern void* evt_ScriptErrorLog;
extern char evt_ScriptPath[];
extern int evt_ShopIntroScriptId;
extern int evt_SoundVarHS;
extern int evt_SoundVarM1;
extern int evt_SoundVarM2;
extern int evt_SoundVarM3;
extern int evt_SoundVarNone;
extern int evt_SoundVarVar;
extern int evt_SoundVarW1;
extern int evt_SoundVarW2;
extern char evt_StringArguments[8][0x60];
extern char evt_StringResult[];
extern char* evt_WaitingScriptTask;
extern float flt_0_0;
extern int gm_ActiveAmbientAnimalCount;
extern int gm_AmbientAnimalRetireCursor;
extern unsigned int gm_AmbientAnimalSpawnTick;
extern int gm_AmbientLastSeason;
extern char gm_AmbientLogBuf;
extern int* gm_AmbientPrimaryVoice;
extern int* gm_AmbientSecondaryVoice;
extern int gm_AppliedWeatherHour;
extern const int gm_SpecialOfficeIds[3];
extern int gm_BaseGameSpeedStep;
extern int gm_BonusStartEnabled;
extern int gm_BookSceneModelId;
extern char gm_BuildingNameTable[];
extern int gm_CachedCannonActorId;
extern int gm_CachedDebugMode;
extern int gm_CachedSeasonIndex;
extern int gm_CannonAmmoKind;
extern int gm_CannonFxIndex;
extern float gm_CannonOriginX;
extern float gm_CannonOriginY;
extern float gm_CannonOriginZ;
extern int gm_CannonShotCost;
extern int gm_CannonShotDamage;
extern int gm_CannonShotPower;
extern float gm_CannonSpreadAxisX;
extern float gm_CannonSpreadAxisY;
extern float gm_CannonSpreadAxisZ;
extern int gm_CannonTrajectoryPtr;
extern float gm_CityPopulationSlope;
extern unsigned short gm_CollectedTradeItemCount;
extern int gm_CollectedTradeItemIds[];
#ifndef __clang__
extern struct hm_6a2900 gm_DaylightPhaseSchedule[6];
#endif
extern const int gm_DaylightScheduleTable[][6];
extern int gm_DebugSetupLogFlag;
extern int gm_DomizilActionCounter;
extern char gm_EntityRelationMatrix[0x300][0x300];
extern char gm_EntitySlotTableEnd[];
extern int gm_GameSessionRunning;
extern int gm_GameTimeMinute;
extern int gm_HeadIconAllocCursor;
unsigned int gm_CanBuildBuildingType(int buildingType, int playerIndex);
extern int gm_ItemSupplierCount;
extern int gm_LastDomizilActionTick;
extern unsigned short gm_LastGameTimeHour;
extern int gm_LocalPrngState;
extern char* gm_MarketEntity;
extern int gm_MissingResidenceRate;
extern int gm_MissionCheckTriggerFlag;
extern const int gm_OfficeCandidateExcludeMasks[3];
extern const int gm_OfficeCandidateIncludeMasks[3];
extern int gm_PopulationTickEnabled;
extern float gm_PregnancyAgeWeights[];
extern float gm_PrevCityPopulation;
extern unsigned int gm_ProducerInitDataTable[2720];
extern int gm_QueuedAnimalModelCount;
extern char* gm_QueuedAnimalModels[];
extern int gm_QueuedCommandCount;
extern unsigned int gm_RandomSeed;
extern float gm_ReferenceCityPopulation;
extern const int gm_ResidenceBuildingMaskHi;
extern const int gm_ResidenceBuildingMaskLo;
extern char* gm_RichterEvangelisch;
extern char* gm_RichterKatholisch;
extern char gm_RoundSkipPromptFlag;
extern int gm_RoundSummaryShown;
extern char gm_RoundTaxStatHistory[];
extern int gm_ShapeBankIndex;
extern char gm_SimCityStatsRecord[];
extern int gm_SnowMode;
extern int gm_StampedItemScanCursor;
extern const int gm_TitleWealthThresholds[10];
extern int gm_TownWeatherChance;
extern int gm_TradeRouteInitGateFlag;
extern int gm_TurnTickCounter;
extern int gm_WeatherWave;
extern unsigned char gm_WirtshausGuestScratch[];
extern int he_ActionsTickEnabled;
extern int he_ActiveActionCount;
extern unsigned char* he_ActiveActions[];
void he_ArrangeEntityMarkers(char* entity);
#ifndef __clang__
extern struct modelent he_BuildingSceneModels[];
#endif
extern int he_Event0x85Enabled;
extern unsigned short he_HandlungFilterHouse;
extern int he_HandlungFilterId;
extern unsigned char he_HandlungFilterKind;
extern int he_HandlungFilterTarget;
extern int he_HandlungSearchCounter;
extern char he_HandlungSearchInitFlag;
extern char he_HelpEvents[];
extern int he_MaxActiveEventIndex;
extern int he_NextEventSerial;
extern char he_RumorMessageOrder[];
void he_RunInvitation(char* action);
extern int he_SalonSceneFlags;
extern int he_StreifeTargetGroup;
extern void* he_TradeCartSearchList;
extern float cut_CombatDamageScale;
extern int hst_DueEventEndOffset;
extern int hst_DueHistoryScrollActive;
extern int hst_HistoricalEntryCount;
extern int hst_HistoricalRulerEntryCount;
/* Text entries with the prefixes of the numbers in a text directive, one per kind. */
#define io_DirectivePrefixB (&txt_TextEntries[56])
#define io_DirectivePrefixU (&txt_TextEntries[59])
#define io_DirectivePrefixE (&txt_TextEntries[62])
extern unsigned short io_KeyTranslateTable[];
extern int io_LeftButtonDragLock;
extern int io_MessageBoxClickPending;
extern int io_MouseAcquireFlags;
extern int io_MouseSensitivityLevel;
extern short io_MouseWheelDelta;
extern int io_MouseWheelDown;
extern int io_MouseWheelUp;
extern int io_PolledLeftButtonClicked;
extern int io_PolledLeftButtonHeld;
extern int io_PolledRightButtonHeld;
extern char io_NetSyncMouseState0[];
extern char io_NetSyncMouseState1[];
extern char io_NetSyncMouseState2[];
extern char io_NetSyncMouseState3[];
extern char io_NetSyncStateShort0[];
extern char io_NetSyncStateShort2[];
extern char io_NetSyncStateShort4[];
extern unsigned char io_OptDifficultyLevel;
extern float io_OptGfxGammaChannels[3];
extern float io_OptGfxGammaMaster;
extern float io_OptGfxOffsetChannels[3];
extern float io_OptGfxOffsetMaster;
extern float io_OptGfxScaleChannels[3];
extern float io_OptGfxScaleMaster;
extern char io_OptNightWatchman[];
extern int io_RightButtonPressed;
extern int io_SwapMouseButtonsFlag;
extern char main_AdvanceDialogActive;
extern int main_DebugHotkeysEnabled;
extern char main_DemoRecordTriggerFlag;
extern unsigned int main_FrameCountdownTicks;
extern int main_FrameHandlerStack[];
extern int main_FrameLoopArg0;
extern int main_FrameSkipRenderFlag;
extern char main_HudOverlayTriggered;
extern char main_IniDirPath[];
extern int main_IntroMovieHandle;
extern int main_LanguageId;
extern int main_MessageFilterMask;
extern char main_MoviePath[];
extern short main_MovieWindowClassAtom;
extern int main_MultiplayerSyncGateFlag;
extern int main_NetworkModeGateFlag;
extern int main_NextVideoId;
extern char main_PauseMenuOpen;
extern int main_PostInitMenuFlag;
extern int main_PreloadedSampleBanks[128];
extern int main_QuitRequested;
extern int main_RenderHudLayerFlag;
extern int main_RenderSceneLayerFlag;
extern int main_RoundEndRequested;
extern int main_ScreenHeight;
extern int main_ScreenWidth;
extern int main_SoundEnabledInitFlag;
extern int main_WindowMinimized;
extern char main_WindowMsg[];
extern int rd_SupermapNodeKindA;
extern int rd_SupermapNodeKindB;
extern int rd_SupermapPathLength;
extern char* rd_SupermapPathMap;
extern unsigned char rd_SupermapPathOutputBuf[];
extern int* rd_SupermapScenePtr;
extern unsigned char rd_SupermapScratchBuf[];
extern int rd_SupermapSubpathLength;
extern char* sv_ActiveSceneCharacter;
extern int sv_HoverBuildingSubstate;
extern int sv_HoverCategoryFlag;
extern int sv_HoverCharacterSubstate;
extern int sv_HoverCursorX;
extern int sv_HoverCursorY;
extern int sv_HoverHighlightEnabled;
extern char* sv_HoveredBuilding;
extern unsigned short* sv_HoveredInteriorItem;
extern char* sv_PrevHoveredSceneObject;
extern int sv_SceneHoverTimer;
extern char* sv_SelectedCharacter;
extern int sv_SelectedInteriorItem;
extern unsigned short* sv_SelectedObjekt;
extern int sv_SelectionClearedFlag;
extern char sv_SelectionGuardFlag;
extern char* txt_TargetBuildingPrompt;
#endif

#endif /* GAME_DATA_H */
