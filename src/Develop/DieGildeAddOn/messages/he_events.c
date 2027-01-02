/* clang-format off */
#define he_RunTalentStufe d2_HandleTalentLevelDialog_in_header
#define he_RunDuellChallenge he_RunDuellChallenge_in_header
#define he_AllocPamphlet he_StartPamphlet_in_header
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Units/units_storage.h"
#include "Units/d3/d3_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_header.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_06.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_04.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_07.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_03.h"
#include "Develop/DieGildeAddOn/game/bard_event.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include <float.h>
#include "Develop/DieGildeAddOn/game/cutscene_record.h"
#include "Develop/DieGildeAddOn/game/special_object_offer.h"
#include "Develop/client_types.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/net/net.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/predigt_collection.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include <stdio.h>
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
#include "Develop/DieGildeAddOn/game/hourly_weather.h"
#undef he_RunTalentStufe
#undef he_RunDuellChallenge
#undef he_AllocPamphlet
/* clang-format on */

/* Unreferenced 64-bit building category mask kept for .rdata layout parity across clients. */
const unsigned int he_EventBuildingCategoryMask[2] = {0x807c4110U, 1U};

#if defined(REBREW_GOLD)
#define ACCEPT_ACTION 0
#define SENS_MODEL_OFS 0x10
#else
#define ACCEPT_ACTION 2
#define SENS_MODEL_OFS 0x318
#endif

#if defined(REBREW_GOLDDETL)
#define POLITICIAN_GAME_HOUR ((*(int*) ((char*) &gm_ClockTimestampNow + 0x4)))
#else
#define POLITICIAN_GAME_HOUR ((*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)))
#endif

#define COPY_UI(q) *(UIPos*) ((q) + 0x52) = *(UIPos*) ((char*) &gm_ClockTimestampNow)

typedef struct ACCIDENT_DEATH_MSG {
	int f0;           /* 0x00 */
	unsigned char f4; /* 0x04, 0x71 */
	char pad5[3];
	int f8; /* 0x08 */
	int fc; /* 0x0c, -1 */
	char pad10[0x18];
	int f28;            /* 0x28 */
	int f2c;            /* 0x2c */
	int f30;            /* 0x30 */
	unsigned short f34; /* 0x34 */
	unsigned char f36;  /* 0x36, 2 */
	char pad37[0x21];
	int f58; /* 0x58 */
	char pad5c[0x9c];
} ACCIDENT_DEATH_MSG;

/* SIZE 0xe */
typedef struct {
	int f0;
	unsigned char type;
	char pad5[3];
	int who;
	int fc;
	char pad10[0x18];
	GAME_TIMESTAMP t;
	unsigned char f36;
	char pad37[0x21];
	int f58;
	char pad5c[0x9c];
} Msg;

#pragma pack(push, 1)
/* SIZE 0x7 */
struct target7 {
	char a;
	char b;
	int id;
	char c;
};

#pragma pack(pop)
typedef struct {
	unsigned short entity_index;
	char kind;
	char pad3;
	int entity_id;
	char pad8[0x21c - 8];
} PredigtEntityRecord;

#pragma pack(push, 1)
typedef struct {
	int x00;
	unsigned short x04;
	int x06;
	int x0a;
} SIM_CLOCK;

typedef struct {
	int f00;
	int f04;
	int f08;
	short f0c;
} FEST_CLOCK;

#pragma pack(pop)
/* SIZE 0xe */
/* SIZE 0x21c */
typedef struct {
	unsigned short slot;
	unsigned char type;
	char pad3;
	int id;
	char pad8[0x21c - 8];
} Entity;

/* SIZE 0x2e */
typedef struct {
	char pad0[0x1c];
	int ids[4];
	unsigned char a;
	unsigned char b;
} Group;

#pragma pack(push, 1)
/* SIZE 0x61 */
typedef struct {
	char pad0[0x5d];
	int home;
} Player;

#pragma pack(pop)
/* SIZE 0xbe */
typedef struct {
	char pad0[8];
	unsigned short ent;
	char padA[6];
	int owner;
	char pad14[0x3e];
	GM_CLOCK_TIMESTAMP stamp;
	char pad60[0x10];
	int state;
	char pad74[4];
	unsigned char flags;
	char pad79[0x33];
	int ids[4];
	unsigned char a;
	unsigned char b;
} Order;

/* SIZE 0x8 */
typedef struct {
	Entity* ent;
	int value;
} Member;

/* SIZE 0x34 */
typedef struct {
	Entity* ent;
	Member members[4];
	int a;
	int b;
	int text;
	unsigned char count;
} Party;

typedef unsigned char u8;

typedef unsigned short u16;

typedef unsigned int u32;

struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	unsigned char level;
	char pad9[0x213];
};

/* SIZE 0xf8 */
struct msg {
	int f0;
	char b4;
	char pad[3];
	int f8;
	int fc;
	char pad2[0x18];
	GM_CLOCK_TIMESTAMP pos;
	char b36;
	char pad3[0x21];
	char b58;
	char pad4[3];
	char b5c;
	char pad5[0x9b];
};

/* SIZE 0xe */
/* SIZE 0x8 */
typedef struct {
	unsigned short slot;
	unsigned char type;
	char pad3;
	int id;
} HE_DUEL_CHALLENGE_ENTITY;

/* SIZE 0xb8 */
typedef struct {
	char pad0[0x52];
	GM_CLOCK_TIMESTAMP stamp;
	char pad60[0x10];
	int state;
	char pad74[4];
	unsigned char flags;
	char pad79[0xb];
	int event;
	char pad88[0x24];
	int actor;
	int target;
	int mode;
} HE_DUEL_CHALLENGE_ORDER;

typedef struct {
	int v[6];
} HE_DUEL_DECLINE_ROW;

typedef struct {
	char* e;
	int tile;
	int bar;
	char pad0c[0x2c];
} DUELL_PERSON_SLOT;

typedef struct {
	char pad0[0x5c];
	int f5c;
	char pad60[0x1d0 - 0x60];
	int f1d0;
	char pad1d4[0x2f0 - 0x1d4];
	char* owner;
} DUELL_TILE_VIEW;

#if defined(REBREW_GOLD)
typedef struct {
	unsigned char pad_000[0x4c];
	int value_05c;
	unsigned char pad_050[0x1c0 - 0x50];
	int flags_1d0;
	unsigned char pad_1c4[0x2e8 - 0x1c4];
	void* associated_object;
} D2_CONTROL_TL;

#endif
#pragma pack(push, 2)
/* SIZE 0xe */
typedef struct {
	int a;
	int b;
	int c;
	short d;
} HE_DUEL_CUTSCENE_STAMP;

#pragma pack(pop)
/* SIZE 0x8 */
typedef struct {
	unsigned short slot;
	unsigned char type;
	char pad3;
	int id;
} HE_DUEL_CUTSCENE_ENTITY;

/* SIZE 0xb8 */
typedef struct {
	char pad0[0x52];
	HE_DUEL_CUTSCENE_STAMP stamp;
	char pad60[0x10];
	int state;
	char pad74[4];
	unsigned char flags;
	char pad79[0xb];
	int event;
	char pad88[0x24];
	int actor;
	int target;
	int mode;
} HE_DUEL_CUTSCENE_ORDER;

typedef struct {
	char pad70[0x70];
	int f70;
	char pad74[0x38];
	unsigned char b_ac;
} HE_TIMER_ACTION;

typedef struct {
	short w[7];
} Rec14;

typedef struct {
	int mask;
	int b;
} HE_FAVOR_FILTER;

#pragma pack(push, 1)

#if !defined(REBREW_GOLD)
typedef struct {
	int a;
	int b;
	int c;
	unsigned short d;
} HE_TIMESTAMP_14;

#endif
#pragma pack(pop)
typedef struct msg_he_RunMeisterpruefungExam msg_he_RunMeisterpruefungExam;

struct msg_he_RunMeisterpruefungExam {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x26];
	unsigned char code;
	char pad37[0x21];
	unsigned char who;
	char pad59[3];
	int other;
	char pad60[0x98];
};

#pragma pack(push, 1)

typedef struct {
	int a;
	int b;
	int c;
	short d;
} S14b;
/* SIZE 0x24d */
struct good {
	unsigned char kind;
	char pad1[0x24c];
};

#pragma pack(pop)
struct unit;

#if defined(REBREW_GOLD)
typedef struct HE_ACTION_he_AllocTalentBoost HE_ACTION_he_AllocTalentBoost;

typedef struct Time {
	unsigned char _raw[14];
} Time;

#endif
#pragma pack(push, 1)
/* SIZE 0xa9 */
typedef struct {
	unsigned char kind;
	int id;
	char pad5[0xa4];
} HE_PLAGUE_PLAYER_VIEW;

/* SIZE 0x24d */
typedef struct {
	char type;
	char pad1[0x24c];
} HE_PLAGUE_BUILDING_PROTO;

#pragma pack(pop)
/* SIZE 0xd4 */
typedef struct {
	char pad0[0x52];
	GM_CLOCK_TIMESTAMP stamp;
	char pad60[0x24];
	int event;
	char pad88[0x24];
	int who;
	int rnd;
	int value;
	char padb8[4];
	int ev[4];
	char padcc[4];
	int player;
} HE_PLAGUE_SPREAD_ORDER;

typedef struct {
	unsigned char kind;
	char unknown[0x24c];
} BUILDING_PROT_5522;

typedef struct BuildingRow552 {
	unsigned char kind;
	char fields[0x24c];
} BuildingRow552;

#pragma pack(push, 2)
/* Protection money message box. State 0 opens the dialog and seeds the
 * message ids, state 1 waits for the player choice and pushes the answer
 * into the pending message, the cleanup states close the dialog again. */
typedef struct {
	int a;
	short b0;
	int b1c0;
	short c1;
	short d;
} HePos14;

#pragma pack(pop)
/* 0xf8-byte action packet sent through cm_SendCopyEntityData. */
typedef struct HE_PROTECTION_MONEY_MSG {
	int pad0;
	unsigned char type;
	char pad5[3];
	int seed;
	int id;
	char pad10[0x28 - 0x10];
	GM_CLOCK_TIMESTAMP pos;
	unsigned char code;
	char pad37[0x58 - 0x37];
	int value;
	char pad5c[0xf8 - 0x5c];
} HE_PROTECTION_MONEY_MSG;

typedef struct Rec {
	unsigned short id;  /* 0x000 */
	unsigned char type; /* 0x002 */
	char pad3;
	int owner; /* 0x004 */
	char pad8[0x16c - 8];
	char* home; /* 0x16c */
	char pad170[0x21c - 0x170];
} Rec;

#pragma pack(push, 1)

#if defined(REBREW_GOLD)
struct blk14 {
	int a;
	int b;
	int c;
	short d;
};

#endif
typedef struct {
	int day;
	unsigned short hour;
	int minute;
	unsigned short x;
} Clock;

/* SIZE 0xe */
typedef struct {
	char pad0[0x27];
	unsigned short x27;
} Home;

#pragma pack(pop)
/* SIZE 0x29 */
typedef struct {
	char pad0[0x16c];
	Home* home;
	char pad170[0xac];
} Player_RunSimUnfall;

typedef struct HE_LEASE_HOUSE_VIEW {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	unsigned char level;
	char pad9[0x1b1 - 9];
	unsigned char busy;
	char pad1b2[0x21c - 0x1b2];
} HE_LEASE_HOUSE_VIEW;

#pragma pack(push, 1)
/* SIZE 0xe */
typedef struct HE_LEASE_CLOCK_STAMP {
	int a;
	int b;
	int c;
	short d;
} HE_LEASE_CLOCK_STAMP;

#pragma pack(pop)
#pragma pack(push, 2)
/* SIZE 0xe */
struct pos14 {
	int a;
	int b;
	int c;
	short d;
};

#pragma pack(pop)
/* SIZE 0xc */
struct SIM_ENTITY_ENTRY {
	char* e;
	int a;
	int b;
};

#pragma pack(push, 1)
typedef struct {
	int a;
	int b;
	int c;
	short d;
} S14;

#pragma pack(pop)
/* panel/slot record edited by this handler */
typedef struct {
	char p0[8];
	unsigned short id;
	char pa[0x48];
	char name[0x1a];
	char p6c[4];
	int state;
	char* handle;
	char p78[0x34];
	unsigned char kind;
	char paf[1];
	int sub;
	int base;
} HePanel;

#pragma pack(push, 1)
typedef struct {
	int a;
	int b;
	int c;
	short d;
} UIPos;

#pragma pack(pop)
typedef struct {
	int day;
	unsigned short hour;
	unsigned char minute[4];
	unsigned short x;
} Clock_RunSimKrankheiten;

/* SIZE 0xe */
/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x164];
	char* home2;
	char* home;
	char pad174[0xa8];
} Player_RunSimKrankheiten;

typedef struct HE_EVENT_BUILDING_ROW {
	unsigned char kind;
	char fields[0x24c];
} HE_EVENT_BUILDING_ROW;

struct RGBA_COLOR;

/* SIZE 0x4 */
struct RGBA_COLOR {
	unsigned char r;
	unsigned char g;
	unsigned char b;
	unsigned char a;
};

struct EFFECT_RGBA;

/* SIZE 0x4 */
struct EFFECT_RGBA {
	unsigned char r;
	unsigned char g;
	unsigned char b;
	unsigned char a;
};

typedef struct {
	float x;
	float y;
	float z;
	float w;
} VEC;

struct vec4 {
	float x;
	float y;
	float z;
	float w;
};

#pragma pack(push, 1)
typedef struct Bld {
	unsigned char kind;
	int id;
	char pad5[0x22];
	unsigned short x27;
	char pad29[0x80];
} Bld;

#pragma pack(pop)
typedef struct pos14_EvtSensenmann pos14_EvtSensenmann;

#pragma pack(push, 1)
/* SIZE 0xa9 */
typedef struct Level {
	unsigned char kind;
	char pad1[0x24c];
} Level;

/* SIZE 0x24d */
/* SIZE 0xe */
struct pos14_EvtSensenmann {
	int a;
	int b;
	int c;
	short d;
};

typedef struct {
	int a;
	char b;
} HE_BROADCAST_TAG5;

#pragma pack(pop)
/* SIZE 0x10 */
struct POLITICIANS_SLOT {
	int a;
	int b;
	char c[4];
	int pad;
};

/* SIZE 0xc */
struct slot {
	int id;
	int item;
	unsigned char f8;
	unsigned char f9;
	unsigned char fa;
	unsigned char fb;
};

/* SIZE 0x188 */
struct obj {
	char pad0[4];
	int handle;
	char pad8[0x17c];
	int shown;
};

typedef struct house_he_TryDispatchNpcAction house_he_TryDispatchNpcAction;

/* SIZE 0x21c */
struct house_he_TryDispatchNpcAction {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x168];
	char* who;
	char pad174[0x7c];
	int flag;
	char pad1f4[0x28];
};

/* SIZE 0x8 */
typedef struct F8 {
	int mask;
	int b;
} F8;

/* SIZE 0x10, matches the job record used by callers in this subsystem. */
struct job {
	int house;
	int item;
	unsigned char f8;
	unsigned char flags;
	char pada[6];
};

/* lpGebaeudePROT row (0x24d bytes); only the leading type byte is read here. */
typedef struct {
	unsigned char type;
	char pad1[0x24c];
} HE_EVENT_BUILDING_PROTO;

typedef struct EvRec EvRec;

struct EvRec {
	unsigned char f00;
	char pad0[3];
	int id;
	unsigned char kind;
	char pad1[15];
};

/* SIZE 0xe */
/* SIZE 0xf8 */
typedef struct {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	GM_CLOCK_TIMESTAMP at;
	unsigned char code;
	char pad37[0x21];
	int owner2;
	int other;
	GM_CLOCK_TIMESTAMP due;
	char pad6e[0x8a];
} HE_TRADE_EVENT_MSG;

/* SIZE 0xe */
typedef struct {
	char pad0[0x52];
	GAME_TIMESTAMP t;
	char pad60[0x10];
	int state;
	char pad74[4];
	unsigned char flags;
	char pad79[0xb];
	int wait;
	char pad88[0x24];
	int ac;
	int b0;
	int b4;
	int b8;
} Ent;

void* gm_LookupEntityRecordById(int);
unsigned short gm_RandomMod(int);
int ch_PlayAnimation(char* e, char* name, int param);
char* ch_Action(char*, int, int, int, int);
void* evt_FindById(int a);
void evt_ExitScript(void* a);
int cm_SendCopyEntityData(void* msg);
void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);
int ch_StartMovement(int a, int b, int c, int d, int e, char* text);
float sim_GetPlayerVitality(void* e);

void he_FreeHandlungsEinheit(char*);
void gm_AddTime(void* clock, int hours, int minutes, int seconds);
void* gm_ff_Objekt(int, int, int, int, int);
int gm_time_DeltaTime(void*, void*);
void cm_RequestRegularsTableAction(int*);
void cm_RequestAllocThemaPredigt(int, struct target7);
void cm_RequestMoveCredits(int, int, unsigned char, int);
int ai_SelectThemaPredigt(PredigtEntityRecord*, int);
void* he_ff_Handlung(int, int, int);
void* he_fn_Handlung(void);
float gm_RandomFloat01(void);

int he_OpenForm(void*, int, int, char*, int);
int snd_Speech(int, int, char*, int);

int gm_VergleicheDatum(void* first_time, void* second_time);
int gm_ResolveDinnerParty(Party*, int);
int ai_CheckFavorRankAcceptance(unsigned short*, unsigned short*);
void msg_PamphletFault(void* noticeEntity);
void gm_ModifyHealth(int id, int amount);
int ob_PotionActive(char* entity, int objId);
void msg_PamphletSchutzkreutz(void* firstEntity, void* secondEntity);
void msg_PamphletTarget(void* recipient);
void cm_RequestChangeFloat(int, int, float);
int gv_FindEntityGraveSlot(int, unsigned char**, void**);
int gv_SendSetGraveOwner(int*, char*, int, int);
int rndv_ExecEvent(void*);
void* gm_StartFilteredEntitySearch(int, int, int);
char* gm_AddObjekt(void);
void* gm_FindNextFilteredEntity(void);
void gm_GenerateShuffledIndices(int, void*);
int gm_ConvertUnitsToAmount(int, unsigned char);

void* gm_fn_Objekt(void);
void* gm_SetupEntityQuery(void*);
CUTSCENE_RECORD* cut_FindCutsceneById(int);
int gm_GetBuildingTechEffect(void*, int, int);
int cut_GetBuildingCombatType(char*);
void* cm_GetCommandResult(int);
int mis_Notify(char* entity_id, int kind);
int amt_GetAmtByPlayer(unsigned char*, void*, void*);
void amt_ChangeGunstInKammer(unsigned char*, int, int);

extern char* d2_CurrentWindow;
void sb_PlayByName(char*, char*, int, int, int, int, int);
int d2_BuildPersonStatusDesc(DUELL_PERSON_SLOT*);
int gm_time_GetNextEvent(char* clock, int unused, int hours, int minutes, int seconds);
int cm_RequestAssignWorker(void* player, char assignment_flag, int role_id, int worker_kind);
int amt_SelectBuilding(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
int gm_GetMsgField(char*, char*);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void gm_ChangeGebaeudeZustand(unsigned char*, int);
void he_RegisterApEvent(int, char*, int, int);
int cm_RequestAllocSpieler(int, int, int, int, int, int, int, int);

int cm_SendAllocCharacter(int, int, int, int, int, int, const char*);
float gm_RandomFloat01Squared(void);
int gm_IsEntityAtBuilding(void* a, void* b);
void msg_PestEvent(char* recipient, char* action_record);
int gm_FindBuildingOwner(int);
int gm_AccumulateTyped2(int);
void snd_SpeechQueued(int a, int b, char* name, int c, int d);
int gm_CalculateGebaeudeValue(char*, int);
int gm_GetEntityMood(char* e);
void d3r_World(char*, char*, void*);
void he_HandleAccidentOutcome(int action, char* subject, char* owner, char* home, float health, int silent);
extern int tp_d2_ActiveHudSlot;
int lr_GetRandom(short);
BARD_EVENT* lr_GetEntry(short);
EVT_SCRIPT_RECORD* evt_OpenScript(char*);
void evt_RunScriptWithCommandline(char*, int, int);
void d3_SelectUniverse(int, int);
float gm_GetCityStatsSummary(char*);
int gm_ApplyRandomDisease(char* entity, unsigned int* selectionOut, float* valueOut);
float sim_GetPlayerHealth(char*);
char* ob_ObjectIsPotion(int);
void d3t_PartCreateSphereFlow(int, char*, int, struct RGBA_COLOR, float*, int, int, float, float, float, float, float);
void* gm_SearchTable67(int id);
unsigned short* sim_StartEntityQueryByType(unsigned char* entity);
extern float d3_UnitAxisVectors[3];
int d3_CreateObject(int parent, float* position, float* rotation, char* model_id);
void d3t_StartAnimation(int object, char* name, int flags);
void d3_SetObjectPosition(char*, float*);
void d3r_WorldNormal(void*, void*, float*);
void d3t_SetObject(void*, float*, float*, int, int);
void msx_StartMusicIfAllowed(char* name);
void gm_RankPlayers(int*, char*);
int gm_AmountToUnits(int, unsigned char);
unsigned int amt_SelectPlayer(
	unsigned short* actor,
	unsigned int requestedCount,
	unsigned int* queryFlags,
	float minimumScore,
	float maximumScore,
	unsigned short* outIds
);
int cm_RequestSpawnBuildingCharacter(int, int, int);
int amt_GetAmtProtByAmtType(int, int*);
int amt_GetAmtGroupByClass(int, int, EvRec*);
int amt_RequestSetAmtInst(unsigned char, unsigned char*, unsigned char*, int, int);
void amt_PurchaseOfficeApplication(int, int);
int amt_SpawnOfficeCandidate(int);
void d2_CleanupTutorialAction(void);
void main_ExitToFrameHandler(void*);
void main_PlayGame(int skipBuildingInit);
int d2_StepTutorialStateMachine(void);

#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
extern char gm_InWorldHud;
void d2_NoOp();
void he_InitAction0x56();
void he_SetActionDeadlineToCurrentTime(char* a);
void he_ResetActionEndTime(char* object);
void he_ScheduleActionFromCurrentTime(char* e);
#elif defined(REBREW_GOLDDETL)
void he_EventCreateHandler34Noop();
void he_EventDispatchHandler34Noop();
void he_FreeActionHandlerThunk();
void he_InitAction0x56();
void gm_HandleAllianceCommand(int cmd, int obj, int arr, int id, int extra);
void he_StartSkillDuelEvent(char* entry);
void he_AllocTalentSpieler(char* obj);
#else
void he_EventCreateHandler34Noop();
void he_EventDispatchHandler34Noop();
void he_FinishCourtAction();
void he_StartRaubritter();
void he_FreeActionHandler123StepThunk();
void gm_HandleAllianceCommand(int cmd, int obj, int arr, int id, int extra);
void he_StartSkillDuelEvent(char* entry);
void he_AllocTalentSpieler(char* obj);
#endif
void he_RunProzess();
void he_RunAction0x42EntityMsg();
void he_StartDuellCutscene();
void he_StartSchutzgeldDialog();
int he_Register(int, void*, void*);
void he_RunGottesdienst(int action);
void he_RunSkillDuelEvent(char* action_record);
void he_RunDuellCutscene();
void he_RunEvent053(int a);
void he_RunTalentSpieler(char* actionRecord);
void he_RunEvtPest(char* ev);
void he_RunTaschendieb();
void he_RunSchutzgeld(char* self);
void he_RunUmlandPatrol(char* obj);
void he_RunPacht(char* e);
void he_RunSimWirtshaus(char* action);
void he_RunBarde(char* obj);
void he_RunSimEinwanderung(char* p);
void he_RunDunkleEcke(char* dlg);
void he_RunPotionUnkendunk(char* obj);
void he_AllocSensenmann(char* e);
void he_RunOfficeAudit(char* action);
void he_RunDailyCouncilEvent();
void d2_ShowTitleAward(char* o);
void he_InitAction0x56(char* u);

char d2_UiActionModalActive = 0;
int he_SensenmannMusicActive = 0;

/* ADDRESS: GOLDDETL 0x0052f8a0 */
/* ADDRESS: GOLDDE 0x00541280 */
void he_CharacterBehavior(char* u, int where)
{
	int* p;
	int n;
	int k;
	int a;
	int world;
	int b;
	int c;
	ENTITY_SLOT* e;
	char* r;
	int i;
	float list[8][4];

	if (d3_CurrentContextIndex != 0) {
		return;
	}
	p = (int*) (u + 0x8c);
	for (k = 8; k != 0; k--, p++) {
		if (*p == -1) {
			continue;
		}
		e = gm_LookupEntityRecordById(*p);
		if (e == 0 || *(int*) (e->character_instance.p + 0x128) != 0) {
			continue;
		}
		if (gm_RandomMod(100) > 40) {
			char g[3][0x20] = {"gestik/durch_haar_fahr", "gestik/kopf_kratzen", "gestik/mit_faust_droh"};

			ch_PlayAnimation(e->character_instance.p, g[gm_RandomMod(3)], gm_RandomMod(3) + 1);
			ch_PlayAnimation(e->character_instance.p, g[gm_RandomMod(3)], gm_RandomMod(3) + 1);
		}
		else {
			world = *(int*) (((char*) d3_ActiveScene) + 0xb0);
			n = gm_RandomMod(3) + 1;
			n = anm_GetNextPositions((float*) where, n, (float*) list);
			for (i = 0; i < n; i++) {
				if (d3sm_3D2SuperMap((float*) world, list[i], &b, &a, (float*) &c) != 0) {
					r = ch_Action(e->character_instance.p, 0x2d, b, a, 0);
					strcpy(r + 0x70, "he_CharacterBehavior");
				}
			}
		}
	}
}

/* ADDRESS: GOLDTL 0x00549580 */
/* ADDRESS: GOLDDETL 0x0052fac0 */
/* ADDRESS: GOLDDE 0x005414a0 */
void he_HandleAccidentOutcome(int action, char* subject, char* owner, char* home, float health, int silent)
{
	char* p;
	int home_building_id;
	int home_object_id;
	ACCIDENT_DEATH_MSG msg;
	char buf[0x800];
	int t;
	float f;

	p = subject;
	if (health <= 0.0f) {
		he_AssignActionSlot(0, 0, *(unsigned short*) p, 0);
		t = *(int*) (p + 0x184);
		if (t != 0) {
			t = *(int*) (t + 0x28);
			if (t != -1) {
				evt_ExitScript(evt_FindById(t));
			}
		}
		memset(&msg, 0, 0xf8);
		msg.f4 = 0x71;
		if (action) {
			msg.f8 = ((int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
							  0x4))[((HE_ACTION_RECORD*) action)->house * 0x87];
		}
		else {
			msg.f8 = *(int*) (owner + 4);
		}
		msg.f28 = (*(int*) &gm_ClockTimestampNow);
		msg.f2c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
		msg.f30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		msg.fc = -1;
		msg.f34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		msg.f36 = 2;
		msg.f58 = *(int*) (p + 4);
		cm_SendCopyEntityData(&msg);
		if (owner[2] != 6 && owner[2] != 7) {
			return;
		}
		if (silent) {
			return;
		}
		if (p[2] == 0x14) {
			io_sprintf(buf, 0x414a, *(unsigned short*) p, home);
			he_MessageBoxQuickjump(
				*(int*) (owner + 4),
				*(int*) (home + 1),
				buf,
				0,
				0x60a,
				*(int*) (home + 1),
				-1,
				0,
				"_NACHRICHTEN_FRIEDHOF_05"
			);
		}
		else {
			io_sprintf(buf, 0x1bb0, *(unsigned short*) p, home);
			he_MessageBoxQuickjump(
				*(int*) (owner + 4),
				*(int*) (home + 1),
				buf,
				0,
				0x60a,
				*(int*) (home + 1),
				-1,
				0,
				"_NACHRICHTEN_HS_62"
			);
		}
		return;
	}
	f = sim_GetPlayerVitality((unsigned short*) p) * 0.5f;
	if (health < f && he_GetEntityHomeTarget(p, &home_building_id, &home_object_id, 0) != 0 &&
		*(int*) (p + 0x184) != 0) {
		{
			{
				he_AssignActionSlot(0, 0, *(unsigned short*) p, 0);
				t = *(int*) (*(int*) (p + 0x184) + 0x28);
				if (t != -1) {
					evt_ExitScript(evt_FindById(t));
				}
				cm_RequestChangeBits(*(int*) (p + 4), 0x1c8, 4, 0x800, 0);
				if (home_object_id == -1) {
					ch_StartMovement(*(int*) (p + 4), home_building_id, home_object_id, 0, 1, "Unfall");
				}
				else {
					ch_StartMovement(*(int*) (p + 4), home_building_id, home_object_id, 0, 0, "Unfall");
				}
				if (owner[2] != 6 && owner[2] != 7) {
					return;
				}
				io_sprintf(buf, 0x1baf, *(unsigned short*) p, home);
				he_MessageBoxQuickjump(
					*(int*) (owner + 4),
					*(int*) (home + 1),
					buf,
					0,
					0x60a,
					*(int*) (home + 1),
					-1,
					0,
					"_NACHRICHTEN_HS_61"
				);
				return;
			}
		}
	}
	if (owner[2] != 6 && owner[2] != 7) {
		return;
	}
	if (p[2] == 0x14) {
		io_sprintf(buf, 0x4149, *(unsigned short*) p, home);
		he_MessageBoxQuickjump(
			*(int*) (owner + 4),
			*(int*) (home + 1),
			buf,
			0,
			0x60a,
			*(int*) (home + 1),
			-1,
			0,
			"_NACHRICHTEN_FRIEDHOF_04"
		);
	}
	else {
		io_sprintf(buf, 0x1bae, *(unsigned short*) p, home);
		he_MessageBoxQuickjump(
			*(int*) (owner + 4),
			*(int*) (home + 1),
			buf,
			0,
			0x60a,
			*(int*) (home + 1),
			-1,
			0,
			"_NACHRICHTEN_HS_61"
		);
	}
}

/* ADDRESS: GOLDDETL 0x0052fdf0 */
/* ADDRESS: GOLDDE 0x005417d0 */
void he_ResolveAccidentOutcome(
	char* source_event,
	char* entity,
	char* owner,
	char* building,
	int kind_offset,
	float value
)
{
	int x0;
	int x4;
	float f;
	Msg m;
	char buf[0x800];

	if (value <= 0.0f) {
		if (owner[2] == 6 || owner[2] == 7) {
			io_sprintf(buf, 0x1632, *(unsigned short*) entity, building);
			he_MessageBoxQuickjump(
				*(int*) (owner + 4),
				*(int*) (building + 1),
				buf,
				0,
				0x5ed,
				*(int*) (building + 1),
				-1,
				0,
				0
			);
		}
		memset(&m, 0, sizeof(m));
		m.type = 0x71;
		if (source_event != 0) {
			m.who = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
							 *(unsigned short*) (source_event + 8) * 0x21c);
		}
		else {
			m.who = *(int*) (owner + 4);
		}
		m.fc = -1;
		m.t = *(GAME_TIMESTAMP*) &gm_ClockTimestampNow;
		m.f36 = 2;
		m.f58 = *(int*) (entity + 4);
		cm_SendCopyEntityData(&m);
	}
	else {
		f = sim_GetPlayerVitality(entity) * 0.5f;
		if (value < f && he_GetEntityHomeTarget(entity, &x0, &x4, 0) != 0 && *(char**) (entity + 0x184) != 0) {
			he_AssignActionSlot(0, 0, *(unsigned short*) entity, 0);
			if (*(int*) (*(char**) (entity + 0x184) + 0x28) != -1) {
				evt_ExitScript(evt_FindById(*(int*) (*(char**) (entity + 0x184) + 0x28)));
			}
			if (x4 == -1) {
				ch_StartMovement(*(int*) (entity + 4), x0, x4, 0, 1, "Unfall");
			}
			else {
				ch_StartMovement(*(int*) (entity + 4), x0, x4, 0, 0, "Unfall");
			}
			if (owner[2] == 6 || owner[2] == 7) {
				io_sprintf(buf, 0x1631, *(unsigned short*) entity, building, kind_offset + 0x1626);
				he_MessageBoxQuickjump(
					*(int*) (owner + 4),
					*(int*) (building + 1),
					buf,
					0,
					0x5ed,
					*(int*) (building + 1),
					-1,
					0,
					0
				);
			}
			return;
		}
		if (owner[2] == 6 || owner[2] == 7) {
			io_sprintf(buf, 0x1630, *(unsigned short*) entity, building, kind_offset + 0x1626);
			he_MessageBoxQuickjump(
				*(int*) (owner + 4),
				*(int*) (building + 1),
				buf,
				0,
				0x5ed,
				*(int*) (building + 1),
				-1,
				0,
				0
			);
		}
	}
}

#if defined(REBREW_GOLD) && !defined(REBREW_GOLDDE)
/* ADDRESS: GOLD 0x00541cb0 */
void d2_NoOp(int x, int y, int surface, char* data)
{
}
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00549b30 */
void he_EventCreateHandler34Noop(void)
{
}

/* ADDRESS: GOLDTL 0x00549b40 */
void he_EventDispatchHandler34Noop(void)
{
}
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00549b50 */
void he_InitializeAction41Time(char* dst)
{
	dst += 0x52;
	*(int*) dst = (*(int*) &gm_ClockTimestampNow);
	*(int*) (dst + 4) = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	*(int*) (dst + 8) = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	*(unsigned short*) (dst + 0xc) = *(unsigned short*) ((char*) &gm_ClockTimestampNow + 0xc);
}

/* ADDRESS: GOLDTL 0x00549b80 */
void he_FreeActionEvent41Thunk(void)
{
	((void (*)(void)) he_FreeHandlungsEinheit)();
}

#endif
#if defined(REBREW_GOLDDE)
/* ADDRESS: GOLDDE 0x00541a50 */
void he_SetActionDeadlineToCurrentTime(char* a)
{
	a += 0x52;
	*(int*) a = (*(int*) (&gm_ClockTimestampNow));
	*(int*) (a + 4) = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
	*(int*) (a + 8) = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	*(short*) (a + 0xc) = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
}
#endif

/* ADDRESS: GOLD 0x00541cc0 */
/* ADDRESS: GOLDTL 0x00549b90 */
/* ADDRESS: GOLDDETL 0x00530070 */
/* ADDRESS: GOLDDE 0x00541a80 */
void he_StartElectionCampaign(char* p)
{
	if (((HE_ACTION_RECORD*) p)->flags.u8 & 4) {
		return;
	}
	*(GM_CLOCK_TIMESTAMP*) (p + 0x52) = gm_ClockTimestampNow;
	gm_AddTime(p + 0x52, 1, 0, 0);
	*(GM_CLOCK_TIMESTAMP*) (p + 0xb0) = gm_ClockTimestampNow;
	gm_AddTime(p + 0xb0, 0x18, 0, 0);
	*(int*) (p + 0xb6) = 0;
	((HE_ACTION_RECORD*) p)->f_b4.s16 = (gm_RandomMod(4) + 0x13);
	((HE_ACTION_RECORD*) p)->f_c0 = 1;
	((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(0, (unsigned char*) p);
}

#define he_MessageBoxQuickjump ((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)
/* ADDRESS: GOLD 0x00541d80 */
/* ADDRESS: GOLDDE 0x00541b40 */
/* ADDRESS: GOLDTL 0x00549c50 */
/* ADDRESS: GOLDDETL 0x00530130 */
void gm_HandleAllianceCommand(int cmd, int obj, int arr, int id, int extra)
{
	char text1[0x400];
	char* found[4];
	ENTITY_SLOT* slot;
	int n;
	int i;
	int j;
	int step;
	int total;
	float fh;
	float fy;

	n = 0;
	slot = ((ENTITY_SLOT*) &(
		(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
	)[*(unsigned short*) (obj + 0x27)]);
	for (i = 0; i < 4; i++) {
		char* e;

		e = (char*) gm_LookupEntityRecordById(*(int*) (arr + 0x1c + i * 4));
		if (e != 0) {
			found[n] = e;
			n++;
		}
	}
	switch ((unsigned int) cmd) {
	case 0x6c656176: {
		char* e;

		e = (char*) gm_LookupEntityRecordById(id);
		if (e != 0) {
			io_sprintf(text1, 0x189c, obj, *(unsigned short*) e);
			for (i = 0; i < n; i++) {
				if ((found[i][2] == 6 || found[i][2] == 7) && *(int*) (found[i] + 4) != *(int*) (e + 4)) {
					he_MessageBoxQuickjump(*(int*) (found[i] + 4), -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, "");
				}
			}
			if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
				if (n - 1 == 0) {
					char b1[0x100];
					char b2[0x100];

					io_sprintf(b1, 0x1895, obj, *(unsigned short*) e);
					io_sprintf(b2, 0x1897);
					io_sprintf(text1, (int) "%s%s", b1, b2);
				}
				else {
					io_sprintf(text1, 0x1895, obj, *(unsigned short*) e);
				}
				he_MessageBoxQuickjump(slot->entity_id.s32, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, "");
			}
			if (n == 4) {
				int* p;

				io_sprintf(text1, 0x1899, obj);
				p = (int*) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4));
				do {
					if ((*(char*) ((int) p - 2) == 6 || *(char*) ((int) p - 2) == 7) && *p != slot->entity_id.s32) {
						for (i = 0; i < 4; i++) {
							if (*p == *(int*) (found[i] + 4)) {
								if (i < 4) {
									he_MessageBoxQuickjump(*p, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, "");
								}
								break;
							}
						}
					}
					p = (int*) ((int) p + 0x87 * 4);
				} while ((int) p < (int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + 0x65400);
			}
		}
		break;
	}
	case 0x6a6f696e: {
		char* e;

		e = (char*) gm_LookupEntityRecordById(id);
		if (e != 0) {
			io_sprintf(text1, 0x189b, obj, *(unsigned short*) e);
			for (i = 0; i < n; i++) {
				if (found[i][2] == 6 || found[i][2] == 7) {
					he_MessageBoxQuickjump(*(int*) (found[i] + 4), -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, "");
				}
			}
			if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
				if (n + 1 == 4) {
					char b1[0x100];
					char b2[0x100];

					io_sprintf(b2, 0x1894, obj, *(unsigned short*) e);
					io_sprintf(b1, 0x1896);
					io_sprintf(text1, (int) "%s%s", b2, b1);
				}
				else {
					io_sprintf(text1, 0x1894, obj, *(unsigned short*) e);
				}
				he_MessageBoxQuickjump(slot->entity_id.s32, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, "");
				return;
			}
		}
		break;
	}
	case 0x636c6572: {
		io_sprintf(text1, 0x189d, obj);
		for (i = 0; i < n; i++) {
			if (found[i][2] == 6 || found[i][2] == 7) {
				he_MessageBoxQuickjump(*(int*) (found[i] + 4), -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, "");
			}
		}
		return;
		break;
	}
	case 0x65786563: {
		char* e;

		fh = gm_GetSeasonPrice(0x17a, gm_ActiveTownIndex);
		fy = gm_GetSeasonPrice(0x179, gm_ActiveTownIndex);
		step = (fh + fy);
		total = 0;
		io_sprintf(text1, 0x189a, obj, step);
		for (i = 0; i < n; i++) {
			e = found[i];
			cm_RequestTransferCurrencyNoKill(slot->entity_id.s32, *(int*) (e + 4), gm_ActiveTownIndex, step);
			total += step;
			if (e[2] == 6 || e[2] == 7) {
				he_MessageBoxQuickjump(*(int*) (e + 4), -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, "");
			}
			cm_RequestCopyEntityData(slot->entity_id.s32, *(int*) (e + 4), 3, 1);
			cm_RequestCopyEntityData(*(int*) (e + 4), slot->entity_id.s32, 3, 1);
		}
		if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
			io_sprintf(text1, 0x1893, obj, total);
			he_MessageBoxQuickjump(slot->entity_id.s32, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, "");
		}
		for (i = 0; i < n; i++) {
			for (j = 0; j < n; j++) {
				if (i != j) {
					cm_RequestCopyEntityData(*(int*) (found[i] + 4), *(int*) (found[j] + 4), 3, 1);
					cm_RequestCopyEntityData(*(int*) (found[j] + 4), *(int*) (found[i] + 4), 3, 1);
				}
			}
		}
		return;
	}
	case 0x6e657720: {
		int* p;

		io_sprintf(text1, 0x1898, obj);
		p = (int*) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4));
		do {
			if ((*(char*) ((int) p - 2) == 6 || *(char*) ((int) p - 2) == 7) && *p != slot->entity_id.s32) {
				he_MessageBoxQuickjump(*p, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, "");
			}
			p = (int*) ((int) p + 0x87 * 4);
		} while ((int) p < (int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + 0x65400);
		return;
	}
	}
	return;
}
#undef he_MessageBoxQuickjump
/* ADDRESS: GOLDTL 0x0054a210 */
/* ADDRESS: GOLDDETL 0x005306f0 */
/* ADDRESS: GOLDDE 0x00542100 */
void he_RunStammtisch(char* o)
{
	char* action;
	char* sel;
	char* rec;
	int ev;
	int none;
	int loc[3];

	none = -1;
	if (((HE_ACTION_RECORD*) o)->action_state == none || ((HE_ACTION_RECORD*) o)->action_state == -2) {
		he_FreeHandlungsEinheit(o);
		return;
	}
	if (*(unsigned char*) (o + 0x78) & 4) {
		return;
	}
	ev = ((HE_ACTION_RECORD*) o)->pending_command_id;
	if (ev != none) {
		if (cm_GetCommandStatus(ev) == 0) {
			return;
		}
	}
	((HE_ACTION_RECORD*) o)->pending_command_id = none;
	gm_FindById((void**) &action, 0, 0, *(int*) (o + 0xac));
	if (action == 0) {
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 0, 5, 0);
		cm_SendSetHE(none, o);
		return;
	}
	sel = gm_ff_Objekt(*(int*) (action + 0x5d), 2, 6, 0, 0x12d);
	if (sel == 0) {
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 0, 5, 0);
		cm_SendSetHE(none, o);
		return;
	}
	if (*(unsigned short*) (action + 0x27) != 0xffff) {
		rec = (char*) &(
			(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
		)[*(unsigned short*) (action + 0x27)];
		if (rec != 0 && rec != (char*) ((int) gm_CityEntity) && *(char*) &((ENTITY_RECORD_VIEW*) rec)->health != 0 &&
			*(char*) &((ENTITY_RECORD_VIEW*) rec)->entity_type != 0xf) {
			if (*(int*) (o + 0xc0) == 1) {
				((void (*)(int, int, int, int)) gm_HandleAllianceCommand)(0x6e657720, (int) action, (int) sel, none);
				*(int*) (o + 0xc0) = *(int*) (o + 0xc0) - 1;
				*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;

				gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 1, 0, 0);
				*(GM_CLOCK_TIMESTAMP*) (o + 0xb0) = gm_ClockTimestampNow;
				gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0xb0), 0x18, 0, 0);
				*(int*) (o + 0xb6) = 0;
				*(short*) (o + 0xb4) = gm_RandomMod(4) + 0x13;
				cm_SendSetHE(0, o);
				return;
			}
			if (gm_time_DeltaTime(&gm_ClockTimestampNow, (GM_CLOCK_TIMESTAMP*) (o + 0xb0)) > 0) {
				gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 1, 0, 0);
				cm_SendSetHE(0, o);
				return;
			}
			((void (*)(int, int, int, int)) gm_HandleAllianceCommand)(0x65786563, (int) action, (int) sel, none);
			*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;

			gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 1, 0, 0);
			*(GM_CLOCK_TIMESTAMP*) (o + 0xb0) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0xb0), 0x18, 0, 0);
			*(int*) (o + 0xb6) = 0;
			*(short*) (o + 0xb4) = gm_RandomMod(4) + 0x13;
			cm_SendSetHE(0, o);
			return;
		}
	}
	if (*(int*) (o + 0xc0) == 0) {
		loc[0] = 0x636c6572;
		loc[1] = none;
		loc[2] = *(int*) (action + 1);
		cm_SendLogAction((int) "stammtisch clear HE");
		cm_RequestRegularsTableAction(loc);
		cm_SendTraceEnd((int) "stammtisch clear HE");
		*(int*) (o + 0xc0) = *(int*) (o + 0xc0) + 1;
	}
	*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;

	gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 1, 0, 0);
	*(GM_CLOCK_TIMESTAMP*) (o + 0xb0) = gm_ClockTimestampNow;

	gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0xb0), 0x18, 0, 0);
	*(int*) (o + 0xb6) = 0;
	*(short*) (o + 0xb4) = gm_RandomMod(4) + 0x13;
	cm_SendSetHE(0, o);
}

/* ADDRESS: GOLDDETL 0x00530a80 */
/* ADDRESS: GOLDDE 0x00542490 */
void he_AllocGottesdienst(char* u)
{
	BUILDING_RECORD* found;
	struct target7 t;

	found = 0;
	if (u[0x78] & 4) {
		return;
	}
	*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0x18, 0, 0);
	((HE_ACTION_RECORD*) u)->due_hour.s16 = 7;
	((HE_ACTION_RECORD*) u)->due_minute = 0;
	gm_FindById((void**) (&found), 0, 0, ((HE_ACTION_RECORD*) u)->target_entity_id);
	if (found == 0) {
		cm_SendSetHE(-1, u);
		return;
	}
	if (((OBJECT_INSTANCE * (*)(int, int, int, int) ) gm_ff_Objekt)(found->object_list_head.s32, 1, 0, 0x1b5) == 0) {
		t.a = -1;
		t.b = -1;
		t.id = -1;
		cm_RequestAllocThemaPredigt(found->entity_id.s32, t);
	}
	((HE_ACTION_RECORD*) u)->pending_command_id = -1;
	cm_SendSetHE(0, u);
}

/* ADDRESS: GOLDTL 0x0054a6a0 */
/* ADDRESS: GOLDDETL 0x00530b80 */
/* ADDRESS: GOLDDE 0x00542590 */
void he_RunGottesdienst(int action)
{
	int action_id;
	int preaching_object;
	int pending_command;
	int preacher;
	int collection_result;
	int building_record;
	char announcement_text[256];
	char building_kind;

	action_id = action;
	building_record = 0;
	if (((HE_ACTION_RECORD*) action)->action_state == -1 || ((HE_ACTION_RECORD*) action)->action_state == -2) {
		((void (*)(int)) he_FreeHandlungsEinheit)(action);
		return;
	}
	if (((HE_ACTION_RECORD*) action)->flags.u8 & 4) {
		return;
	}
	pending_command = ((HE_ACTION_RECORD*) action)->pending_command_id;
	if (pending_command != -1 && !cm_GetCommandStatus(pending_command)) {
		return;
	}
	((HE_ACTION_RECORD*) action_id)->pending_command_id = 0xffffffff;
	gm_FindById((void**) &building_record, 0, 0, ((HE_ACTION_RECORD*) action_id)->target_entity_id);
	if (!building_record) {
		((int (*)(int, int)) cm_SendSetHE)(0xffffffff, action_id);
		return;
	}
	if (((BUILDING_RECORD*) building_record)->slot_index.u16 == 0xffff) {
		gm_AddTime((void*) (action_id + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) action_id)->due_hour.u16 = 7;
		((int (*)(int, int)) cm_SendSetHE)(0, action_id);
		return;
	}
	preaching_object = ((int (*)(int, int, ...))
							gm_ff_Objekt)(((BUILDING_RECORD*) building_record)->object_list_head.s32, 1, 0, 0x1b5);
	switch (((HE_ACTION_RECORD*) action_id)->action_state) {
	case 2: {
		char cleared_sermon_flag;
		char unset_sermon_byte;
		unsigned int unset_preacher_id;
		PREDIGT_RESULT collection;
		if (preaching_object && ((OBJECT_INSTANCE*) preaching_object)->f_21.c[1]) {
			cleared_sermon_flag = 0;
			unset_sermon_byte = 0xff;
			unset_preacher_id = 0xffffffff;
			collection.preacher = 0;
			preacher = (int) gm_LookupEntityRecordById(*(int*) &((OBJECT_INSTANCE*) preaching_object)->f_1c.c[2]);
			if (preacher) {
				collection.preacher = (PREDIGT_ENTITY*) preacher;
				msg_Gottesdienst(
					(char*) &(
						(PredigtEntityRecord*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[((BUILDING_RECORD*) building_record)->slot_index.u16],
					(char*) preacher,
					building_record
				);
			}
			cm_BeginPacketFieldDelta((char*) preaching_object, ((OBJECT_INSTANCE*) preaching_object)->entity_id.s32);
			cm_AppendPacketFieldDelta(1, 1, 0x22, (int*) &cleared_sermon_flag);
			cm_AppendPacketFieldDelta(1, 1, 0x1c, (int*) &unset_sermon_byte);
			cm_AppendPacketFieldDelta(1, 1, 0x1d, (int*) &unset_sermon_byte);
			cm_AppendPacketFieldDelta(4, 1, 0x1e, (int*) &unset_preacher_id);
			cm_RequestChangeAttribute();
			collection_result = gm_ApplyPredigtCollection((BUILDING_RECORD*) building_record, &collection);
			if (collection_result) {
				building_kind = ((PredigtEntityRecord*) ((
															 char*
				) spiel_ActorSlots.gm_EntitySlotTable))[((BUILDING_RECORD*) building_record)->slot_index.u16]
									.kind;
				if (building_kind == 6 || building_kind == 7) {
					io_sprintf(announcement_text, 0x19a7, collection.donor_count, collection.total_donations);
					he_PostEntityMessage(
						(
							(PredigtEntityRecord*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[((BUILDING_RECORD*) building_record)->slot_index.u16]
							.entity_id,
						0xffffffff,
						announcement_text,
						0,
						0x5ff,
						""
					);
				}
				cm_RequestMoveCredits(
					(
						(PredigtEntityRecord*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[((BUILDING_RECORD*) building_record)->slot_index.u16]
						.entity_id,
					0xffffffff,
					gm_ActiveTownIndex,
					collection.total_donations
				);
				cm_BeginPacketFieldDelta((char*) building_record, ((BUILDING_RECORD*) building_record)->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, 0x69, &collection.total_donations);
				cm_RequestChangeAttribute();
			}
		}
		gm_AddTime((void*) (action_id + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) action_id)->due_hour.u16 = 7;
		((HE_ACTION_RECORD*) action_id)->pending_command_id = ((int (*)(int, int)) cm_SendSetHE)(0, action_id);
		break;
	}
	case 1:
		gm_AddTime((void*) (action_id + 0x52), ((gm_RandomMod(2) & 0xffff) + 1), 0, 0);
		((HE_ACTION_RECORD*) action_id)->pending_command_id = ((int (*)(int, int)) cm_SendSetHE)(2, action_id);
		break;
	case 0:
		building_kind = ((PredigtEntityRecord*) ((
													 char*
		) spiel_ActorSlots.gm_EntitySlotTable))[((BUILDING_RECORD*) building_record)->slot_index.u16]
							.kind;
		if (building_kind == 6 || building_kind == 7) {
			if (preaching_object && ((OBJECT_INSTANCE*) preaching_object)->f_21.c[1]) {
				gm_AddTime((void*) (action_id + 0x52), 1, 0, 0);
				((HE_ACTION_RECORD*) action_id)->pending_command_id = ((int (*)(int, int)) cm_SendSetHE)(1, action_id);
			}
			else {
				gm_AddTime((void*) (action_id + 0x52), 0x18, 0, 0);
				((HE_ACTION_RECORD*) action_id)->due_hour.u16 = 7;
				((HE_ACTION_RECORD*) action_id)->pending_command_id = ((int (*)(int, int)) cm_SendSetHE)(0, action_id);
			}
		}
		else if (preaching_object) {
			if (ai_SelectThemaPredigt(
					&(
						(PredigtEntityRecord*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[((BUILDING_RECORD*) building_record)->slot_index.u16],
					preaching_object
				)) {
				gm_AddTime((void*) (action_id + 0x52), 1, 0, 0);
				((HE_ACTION_RECORD*) action_id)->pending_command_id = ((int (*)(int, int)) cm_SendSetHE)(1, action_id);
				return;
			}
			else {
				gm_AddTime((void*) (action_id + 0x52), 0x18, 0, 0);
				((HE_ACTION_RECORD*) action_id)->due_hour.u16 = 7;
				((HE_ACTION_RECORD*) action_id)->pending_command_id = ((int (*)(int, int)) cm_SendSetHE)(0, action_id);
			}
		}
		else {
			gm_AddTime((void*) (action_id + 0x52), 0x18, 0, 0);
			((HE_ACTION_RECORD*) action_id)->due_hour.u16 = 7;
			((HE_ACTION_RECORD*) action_id)->pending_command_id = ((int (*)(int, int)) cm_SendSetHE)(0, action_id);
		}
		break;
	}
}

/* ADDRESS: GOLD 0x00542ba0 */
/* ADDRESS: GOLDTL 0x0054aa70 */
/* ADDRESS: GOLDDETL 0x00530f50 */
/* ADDRESS: GOLDDE 0x00542960 */
void he_AllocProzess(char* action)
{
	ENTITY_SLOT* accused;
	char buf[0x100];
	ENTITY_SLOT* accuser;
	char* existing;
	GM_CLOCK_TIMESTAMP* stamp;

	accused = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	accuser = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	stamp = (GM_CLOCK_TIMESTAMP*) (action + 0xc5);
	*stamp = gm_ClockTimestampNow;
	gm_AddTime(stamp, 0x18, 0, 0);
	*(short*) (action + 0xc9) = 0xa;
	*(int*) (action + 0xcb) = 0;
	*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
	if ((action[0x78] & 2) == 0) {
		return;
	}
	for (existing = he_ff_Handlung(1, 0, 0x2c); existing != 0; existing = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) existing)->serial == ((HE_ACTION_RECORD*) action)->serial) {
			continue;
		}
		if (existing[0xc4] != action[0xc4]) {
			continue;
		}
		if (((HE_ACTION_RECORD*) existing)->f_ac.s32 == ((HE_ACTION_RECORD*) action)->f_ac.s32) {
			io_sprintf(buf, 0x1bbe, accuser->entity_index.u16, accused->entity_index.u16);
			he_PostEntityMessage(accuser->entity_id.s32, accuser->entity_id.s32, buf, 0, 0x5f5, 0);
			*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
			return;
		}
		if (*(int*) (action + 0xc5) > *(int*) (existing + 0xc5)) {
			continue;
		}
		*stamp = *(GM_CLOCK_TIMESTAMP*) (existing + 0xc5);
		gm_AddTime(stamp, 0x18, 0, 0);
		*(short*) (action + 0xc9) = 0xa;
		*(int*) (action + 0xcb) = 0;
	}
	((HE_ACTION_RECORD*) action)->f_d4 = ((int (*)(int, int, int, int)) cm_RequestUpdateStraftatState)(
		((HE_ACTION_RECORD*) action)->f_ac.s32,
		((HE_ACTION_RECORD*) action)->f_b0,
		((HE_ACTION_RECORD*) action)->serial,
		1
	);
	((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(0, action);
}

/* ADDRESS: GOLD 0x00542da0 */
/* ADDRESS: GOLDTL 0x0054ac70 */
/* ADDRESS: GOLDDETL 0x00531150 */
/* ADDRESS: GOLDDE 0x00542b60 */
void he_RunProzess(char* action)
{
	unsigned int pkt[0x45];
	char text[0x200];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	ENTITY_SLOT* c;
	ENTITY_SLOT* d;
	ENTITY_SLOT* f;
	ENTITY_SLOT* g;
	unsigned char kind;
	unsigned char* msg;
	int waitId;

	if (((HE_ACTION_RECORD*) action)->action_state == -1 || ((HE_ACTION_RECORD*) action)->action_state == -2) {
		he_FreeHandlungsEinheit(action);
		return;
	}
	if (((HE_ACTION_RECORD*) action)->flags.u8 & 4) {
		return;
	}
	waitId = ((HE_ACTION_RECORD*) action)->pending_command_id;
	if (waitId != -1 && !cm_GetCommandStatus(waitId)) {
		return;
	}
	((HE_ACTION_RECORD*) action)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		kind = cm_GetCommandStatus(((HE_ACTION_RECORD*) action)->f_d4);
		if (!kind) {
			return;
		}
		a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
		b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
		c = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b4.s32);
		d = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b8);
		f = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_bc);
		g = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_c0);
		if (kind == 1) {
			*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = *(GM_CLOCK_TIMESTAMP*) (action + 0xc5);
			if (a->entity_state.u8 == 6 || a->entity_state.u8 == 7) {
				io_sprintf(
					text,
					0x1bc0,
					b->entity_index.u16,
					action + 0x52,
					((HE_ACTION_RECORD*) action)->due_hour.u16,
					c->entity_index.u16,
					d->entity_index.u16,
					f->entity_index.u16
				);
				he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, text, 0, 0x5f5, "_NACHRICHTEN_HS_16");
			}
			if (b->entity_state.u8 == 6 || a->entity_state.u8 == 7) {
				io_sprintf(
					text,
					0x1bbf,
					a->entity_index.u16,
					action + 0x52,
					((HE_ACTION_RECORD*) action)->due_hour.u16,
					c->entity_index.u16,
					d->entity_index.u16,
					f->entity_index.u16
				);
				he_PostEntityMessage(b->entity_id.s32, b->entity_id.s32, text, 1, 0x5f5, "_NACHRICHTEN_HS_15");
			}
			io_sprintf(
				text,
				0x1bc1,
				b->entity_index.u16,
				a->entity_index.u16,
				action + 0x52,
				((HE_ACTION_RECORD*) action)->due_hour.u16
			);
			if (d->entity_state.u8 == 6 || d->entity_state.u8 == 7) {
				he_PostEntityMessage(d->entity_id.s32, d->entity_id.s32, text, 0, 0x5f5, "_NACHRICHTEN_HS_11");
			}
			if (f->entity_state.u8 == 6 || f->entity_state.u8 == 7) {
				he_PostEntityMessage(f->entity_id.s32, f->entity_id.s32, text, 0, 0x5f5, "_NACHRICHTEN_HS_11");
			}
			io_sprintf(
				text,
				0x1bc2,
				b->entity_index.u16,
				a->entity_index.u16,
				action + 0x52,
				((HE_ACTION_RECORD*) action)->due_hour.u16
			);
			if (c->entity_state.u8 == 6 || c->entity_state.u8 == 7) {
				he_PostEntityMessage(c->entity_id.s32, c->entity_id.s32, text, 0, 0x5f5, "_NACHRICHTEN_HS_12");
			}
			if (g != 0 && (g->entity_state.u8 == 6 || g->entity_state.u8 == 7)) {
				he_PostEntityMessage(g->entity_id.s32, g->entity_id.s32, text, 0, 0x5f5, "_NACHRICHTEN_HS_12");
			}
			cm_SendSetHE(1, action);
			return;
		}
		if (kind != 2) {
			return;
		}
		if (b->entity_state.u8 == 6 || a->entity_state.u8 == 7) {
			io_sprintf(text, 0x1bbe, a->entity_index.u16);
			he_PostEntityMessage(b->entity_id.s32, b->entity_id.s32, text, 0, 0x5f5, 0);
		}
		*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = *(GM_CLOCK_TIMESTAMP*) &gm_ClockTimestampNow;
		((HE_ACTION_RECORD*) action)->due_minute = ((HE_ACTION_RECORD*) action)->due_minute + 2;
		cm_SendSetHE(-1, action);
		return;
	case 1:
		waitId = ((HE_ACTION_RECORD*) action)->f_ac.s32;
		msg = (unsigned char*) pkt;
		memset(pkt, 0, sizeof(pkt));
		msg[0x74] = ((HE_ACTION_RECORD*) action)->f_c4.u8;
		*(int*) (msg + 0x7c) = ((HE_ACTION_RECORD*) action)->serial;
		*(int*) (msg + 0x34) = waitId;
		*(int*) (msg + 0x38) = ((HE_ACTION_RECORD*) action)->f_b0;
		*(int*) (msg + 0x3c) = ((HE_ACTION_RECORD*) action)->f_b4.s32;
		*(int*) (msg + 0x40) = ((HE_ACTION_RECORD*) action)->f_b8;
		*(int*) (msg + 0x44) = ((HE_ACTION_RECORD*) action)->f_bc;
		*(int*) (msg + 0x48) = ((HE_ACTION_RECORD*) action)->f_c0;
		((CM_CUTSCENE_HEADER*) msg)->participant_count = ((((HE_ACTION_RECORD*) action)->f_c0 != -1) + 5);
		((CM_CUTSCENE_HEADER*) msg)->cutscene_type = 2;
		((CM_CUTSCENE_HEADER*) msg)->flags = (char) 0xa2;
		*(int*) (msg + 0x14) = -1;
		*(int*) (msg + 0x0c) =
			*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c);
		*(GM_CLOCK_TIMESTAMP*) (msg + 0x18) = *(GM_CLOCK_TIMESTAMP*) &gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (msg + 0x18), 0, 0x2d, 0);
		cm_EnqueueStagedPacket(pkt);
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (action + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
		return;
	}
}

#if !defined(REBREW_GOLD)
void he_StartCourtAction(void* u)
{
	he_FreeHandlungsEinheit(u);
}

/* ADDRESS: GOLDTL 0x0054b140 */
void he_FinishCourtAction(void* p)
{
	he_FreeHandlungsEinheit(p);
}

#endif
/* ADDRESS: GOLD 0x00543260 */
/* ADDRESS: GOLDTL 0x0054b150 */
/* ADDRESS: GOLDDETL 0x00531610 */
/* ADDRESS: GOLDDE 0x00543020 */
void he_StartAction0x2e(char* entity)
{
	char buf[0x200];
	ENTITY_SLOT* firstEntity;
	ENTITY_SLOT* secondEntity;
	char* p;
	int building_id;

	firstEntity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) entity)->f_ac.s32);
	secondEntity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) entity)->f_b0);
	((HE_ACTION_RECORD*) entity)->pending_command_id = -1;
	if ((entity[0x78] & 2) == 0) {
		return;
	}
	if (firstEntity == 0 || secondEntity == 0) {
		*(GM_CLOCK_TIMESTAMP*) (entity + 0x52) = gm_ClockTimestampNow;
		cm_SendSetHE(-1, (unsigned char*) entity);
	}
	*(GM_CLOCK_TIMESTAMP*) (entity + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((SIM_CLOCK*) (entity + 0x52), 0x30, 0, 0);
	cm_SendSetHE(0, (unsigned char*) entity);
	cm_RequestCopyEntityData(secondEntity->entity_id.s32, firstEntity->entity_id.s32, -0x14, 1);
	if (firstEntity->entity_state.c == 6 || firstEntity->entity_state.c == 7) {
		io_sprintf(buf, 0x175a, secondEntity->entity_index.u16, secondEntity->entity_index.u16);
		he_PostEntityMessage(firstEntity->entity_id.s32, -1, buf, 0, 0x5fb, "");
	}
	building_id = -1;
	p = secondEntity->current_building.p;
	if (p != 0) {
		building_id = ((BUILDING_RECORD*) p)->entity_id.s32;
	}
	else {
		p = firstEntity->current_building.p;
		if (p != 0) {
			building_id = ((BUILDING_RECORD*) p)->entity_id.s32;
		}
	}
	gm_TryRecordCrime(0x13, 1, ((HE_ACTION_RECORD*) entity)->f_b0, ((HE_ACTION_RECORD*) entity)->f_ac.s32, building_id);
}

/* ADDRESS: GOLDDETL 0x00531770 */
/* ADDRESS: GOLDDE 0x00543180 */
void he_HandleAction0x2e(char* u)
{
	char text[0x100];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;

	if (((HE_ACTION_RECORD*) u)->action_state != -1 && ((HE_ACTION_RECORD*) u)->action_state != -2) {
		if (u[0x78] & 4) {
			return;
		}
		if (((HE_ACTION_RECORD*) u)->pending_command_id != -1 &&
			cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->pending_command_id) == 0) {
			return;
		}
		((HE_ACTION_RECORD*) u)->pending_command_id = -1;
		a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_b0);
		if (b == 0 || a == 0) {
			*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
			return;
		}
		if (((HE_ACTION_RECORD*) u)->action_state != 0) {
			return;
		}
		if (u[0x78] & 2) {
			io_sprintf(text, 0x175d, a->entity_index.u16);
			he_PostEntityMessage(b->entity_id.s32, -1, text, 0, 0x5fa, 0);
		}
		*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
	}
	else {
		he_FreeHandlungsEinheit(u);
	}
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0054b420 */
/* ADDRESS: GOLDDETL 0x005318e0 */
void he_StartSkillDuelEvent(char* entry)
{
	entry += 0x52;
	*(int*) entry = (*(int*) &gm_ClockTimestampNow);
	*(int*) (entry + 4) = *(int*) ((char*) &gm_ClockTimestampNow + 4);
	*(int*) (entry + 8) = *(int*) ((char*) &gm_ClockTimestampNow + 8);
	*(unsigned short*) (entry + 0xc) = *(unsigned short*) ((char*) &gm_ClockTimestampNow + 0xc);
}

#endif

/* ADDRESS: GOLD 0x00543530 */
/* ADDRESS: GOLDDE 0x005432f0 */
/* ADDRESS: GOLDTL 0x0054b450 */
/* ADDRESS: GOLDDETL 0x00531910 */
void he_RunSkillDuelEvent(char* action_record)
{
	float duel_score;
	char message[0x100];
	ENTITY_SLOT* defender_entity;
	unsigned short* attacker_entity;
	int attacker_entity_id;
	ENTITY_SLOT* affected_entity;
	char* duel_action;

	duel_action = action_record;
	defender_entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_ac.s32);
	attacker_entity = (unsigned short*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_b0);
	affected_entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_b4.s32);
	if (((HE_ACTION_RECORD*) duel_action)->action_state == -2 || defender_entity == 0 || attacker_entity == 0 ||
		affected_entity == 0) {
		he_FreeHandlungsEinheit(duel_action);
		if (*(int*) (duel_action + 0x74) != 0) {
			he_CloseForm(duel_action);
		}
		return;
	}
	if (((HE_ACTION_RECORD*) duel_action)->action_state == -1 ||
		(affected_entity->entity_state.c != 6 && affected_entity->entity_state.c != 7)) {
		((HE_ACTION_RECORD*) duel_action)->action_state = 2;
	}
	switch (((HE_ACTION_RECORD*) duel_action)->action_state) {
	case 0:
		he_OpenForm(duel_action, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
		if (*(int*) (duel_action + 0x74) == 0) {
			he_FreeHandlungsEinheit(duel_action);
			return;
		}
		d2_SetForm(*(int*) (*(int*) (duel_action + 0x74) + 8), 0);
		io_Text((char*) 0x1763, *attacker_entity, defender_entity->entity_index.u16);
		*(GM_CLOCK_TIMESTAMP*) (duel_action + 0x44) = gm_ClockTimestampNow;
		*(GM_CLOCK_TIMESTAMP*) (duel_action + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(duel_action + 0x52, 0x18, 0, 0);
		snd_Speech(-7, 0, "_NACHRICHTEN_HS_20", 0);
		(((HE_ACTION_RECORD*) duel_action)->action_state)++;
		return;
	case 1:
		if (gm_VergleicheDatum(&gm_ClockTimestampNow, action_record + 0x52) > 0) {
			he_CloseForm(duel_action);
			((HE_ACTION_RECORD*) duel_action)->action_state = 2;
			return;
		}
		if (d2_mouse_TailRegistry.he_ActivePromptActorId == *(int*) (*(int*) (duel_action + 0x74) + 8) &&
			d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION) {
				io_sprintf(message, 0x1764, affected_entity->entity_index.u16, defender_entity->entity_index.u16);
				he_PostEntityMessage(
					*(int*) (attacker_entity + 2),
					*(int*) (attacker_entity + 2),
					message,
					0,
					0x5fa,
					0
				);
				cm_RequestCopyEntityData(defender_entity->entity_id.s32, affected_entity->entity_id.s32, -0x14, 1);
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				io_sprintf(message, 0x1765, affected_entity->entity_index.u16, defender_entity->entity_index.u16);
				he_PostEntityMessage(
					*(int*) (attacker_entity + 2),
					*(int*) (attacker_entity + 2),
					message,
					0,
					0x5fa,
					0
				);
				cm_RequestCopyEntityData(*(int*) (attacker_entity + 2), affected_entity->entity_id.s32, -0xf, 1);
				cm_RequestCopyEntityData(affected_entity->entity_id.s32, *(int*) (attacker_entity + 2), -0xf, 1);
			}
			he_CloseForm(duel_action);
			he_FreeHandlungsEinheit(duel_action);
			return;
		}
		return;
	case 2:
		duel_score = gm_CalcSkillDuelScore((char*) attacker_entity, (char*) defender_entity, 4);
		if (1.0f <= gm_RandomFloat01() + duel_score) {
			io_sprintf(message, 0x1764, affected_entity->entity_index.u16, defender_entity->entity_index.u16);
			attacker_entity_id = *(int*) (attacker_entity + 2);
			he_PostEntityMessage(attacker_entity_id, attacker_entity_id, message, 0, 0x5fa, 0);
			cm_RequestCopyEntityData(defender_entity->entity_id.s32, affected_entity->entity_id.s32, -0x14, 1);
		}
		else {
			io_sprintf(message, 0x1765, affected_entity->entity_index.u16, defender_entity->entity_index.u16);
			he_PostEntityMessage(*(int*) (attacker_entity + 2), *(int*) (attacker_entity + 2), message, 0, 0x5fa, 0);
			cm_RequestCopyEntityData(*(int*) (attacker_entity + 2), affected_entity->entity_id.s32, -0xf, 1);
			cm_RequestCopyEntityData(affected_entity->entity_id.s32, *(int*) (attacker_entity + 2), -0xf, 1);
		}
		he_FreeHandlungsEinheit(duel_action);
	}
}

#if !defined(REBREW_GOLD)
void he_StartFreeAction(void* u)
{
	he_FreeHandlungsEinheit(u);
}

#endif

#if !defined(REBREW_GOLDDE)
/* ADDRESS: GOLD 0x005438e0 */
/* ADDRESS: GOLDTL 0x0054b810 */
void he_RunFreeAction(char* u)
{
	he_FreeHandlungsEinheit(u);
}
#endif
/* ADDRESS: GOLD 0x005438f0 */
/* ADDRESS: GOLDTL 0x0054b820 */
/* ADDRESS: GOLDDETL 0x00531cc0 */
/* ADDRESS: GOLDDE 0x005436a0 */
void he_AllocFest(char* e)
{
	char buf[0xf8];
	ENTITY_SLOT* found;
	int i;

	((HE_ACTION_RECORD*) e)->action_state = 0;
	if ((e[0x78] & 4) != 0) {
		return;
	}
	*(FEST_CLOCK*) (e + 0x52) = (*(FEST_CLOCK*) &gm_ClockTimestampNow);
	gm_AddTime((FEST_CLOCK*) (e + 0x52), 0x18, 0, 0);
	((HE_ACTION_RECORD*) e)->due_hour.s16 = 0x14;
	((HE_ACTION_RECORD*) e)->due_minute = 0;
	if (((HE_ACTION_RECORD*) e)->f_c0 == 1) {
		for (i = 0; i < 4; i++) {
			found = gm_LookupEntityRecordById(*(int*) (e + 0xac + i * 4));
			if (found != 0) {
				buf[4] = 0x36;
				((HE_MESSAGE_HEADER*) buf)->owner_entity_id.s32 = found->entity_id.s32;
				((HE_MESSAGE_HEADER*) buf)->target_entity_id.s32 = -1;
				*(int*) (buf + 0x68) = 1;
				*(FEST_CLOCK*) (buf + 0x58) = *(FEST_CLOCK*) (e + 0x52);
				*(int*) (buf + 0x6c) = ((HE_ACTION_RECORD*) e)->serial;
				if (found->entity_state.c == 6 || found->entity_state.c == 7) {
					buf[0x36] = 9;
				}
				else {
					buf[0x36] = 1;
				}
				cm_SendCopyEntityData((void*) buf);
			}
		}
	}
	cm_SendSetHE(0, e);
}

/* ADDRESS: GOLDDETL 0x00531de0 */
/* ADDRESS: GOLDDE 0x005437c0 */
void he_RunFest(Order* o)
{
	char msg[0x800];
	char line[0x100];
	Party party;
	int len;
	Party* fill;
	Player* pl;
	Group* g;
	Entity* e;
	int i;
	int n;
	int k;
	int first;

	pl = 0;
	g = 0;
	if (o->state == -2 || o->state == -1) {
		((void (*)(Order*)) he_FreeHandlungsEinheit)(o);
		return;
	}
	if (o->flags & 4) {
		return;
	}
	gm_FindById((void**) (&pl), 0, 0, o->owner);
	if (pl != 0) {
		g = ((Group * (*)(int, int, int, int) ) gm_ff_Objekt)(pl->home, 1, 0, 0x17);
		if (g == 0) {
			o->stamp = gm_ClockTimestampNow;
			((void (*)(int, Order*)) cm_SendSetHE)(-1, o);
			return;
		}
	}
	switch (o->state) {
	case 0:
		len = 4;
		fill = &party;
		/*
		 * The reference zero-fills with the hand-written block-fill
		 * prelude no msvc6 C spelling emits (docs/codegen-walls.md 6b).
		 */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (fill);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, fill        ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
		n = 0;
		party.ent = ((Entity*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[o->ent]);
		if (g != 0) {
			first = g->a;
			party.b = g->b;
			party.a = first;
			for (i = 0; i < 4; i++) {
				if (g->ids[i] != -1) {
					e = gm_LookupEntityRecordById(g->ids[i]);
					if (e != 0) {
						party.members[n++].ent = e;
					}
				}
			}
		}
		else {
			party.a = o->a;
			party.b = o->b;
			for (i = 0; i < 4; i++) {
				if (g->ids[i] != -1) {
					e = gm_LookupEntityRecordById(o->ids[i]);
					if (e != 0) {
						party.members[n++].ent = e;
					}
				}
			}
		}
		party.count = n;
		if (gm_ResolveDinnerParty(&party, 1) == 0 && (party.ent->type == 6 || party.ent->type == 7)) {
			io_sprintf(msg, 0x1787, party.text);
			for (i = 0; i < party.count; i++) {
				k = party.members[i].value * 3 + 0x178f + gm_RandomMod(3);
				io_sprintf(line, 0x1788, party.members[i].ent->slot, k);
				strcat(msg, line);
			}
			he_PostEntityMessage(party.ent->id, -1, msg, 0x20, 0x5fd, "");
		}
		o->stamp = gm_ClockTimestampNow;
		((void (*)(int, Order*)) cm_SendSetHE)(-1, o);
		return;
	case 1:
		o->stamp = gm_ClockTimestampNow;
		((void (*)(int, Order*)) cm_SendSetHE)(-1, o);
		return;
	}
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x005320e0 */
void he_InitInvitation(char* e)
{
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	gm_AddTime(e + 0x52, 2, 0, 0);
	*(int*) (e + 0x70) = 0;
}

#endif
/* ADDRESS: GOLDTL 0x0054bc90 */
/* ADDRESS: GOLDDETL 0x00532130 */
/* ADDRESS: GOLD 0x00543d10 */
/* ADDRESS: GOLDDE 0x00543ac0 */
void he_RunFestMsg(char* action)
{
	char text[512];
	char* invitation_action;
	char* invitation_host_action;
	char* host_building;
	char* guest_list_object;
	int guest_slot_or_removed_id;
	int idx;
	ENTITY_SLOT* host_entity;
	ENTITY_SLOT* guest_entity;

	invitation_action = action;
	host_building = 0;
	guest_list_object = 0;
	invitation_host_action = 0;
	if (((HE_ACTION_RECORD*) invitation_action)->action_state == -1 ||
		((HE_ACTION_RECORD*) invitation_action)->action_state == -2) {
		if (*(int*) (invitation_action + 0x74)) {
			he_CloseForm(invitation_action);
		}
		he_FreeHandlungsEinheit(invitation_action);
		return;
	}
	if (((HE_ACTION_RECORD*) invitation_action)->f_bc == 0) {
		gm_FindById((void**) &host_building, 0, 0, *(unsigned int*) (invitation_action + 0x10));
		if (host_building == 0 ||
			(guest_list_object = ((
				 char* (*)(int, ...)
			 ) gm_ff_Objekt)(((BUILDING_RECORD*) host_building)->object_list_head.u32, 1, 0, 0x17)) == 0 ||
			((BUILDING_RECORD*) host_building)->slot_index.u16 == 0xffff ||
			(host_entity =
				 (ENTITY_SLOT*) ((char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
								 (unsigned int) ((BUILDING_RECORD*) host_building)->slot_index.u16 * 0x21c)) == 0) {
			if (*(int*) (invitation_action + 0x74)) {
				he_CloseForm(invitation_action);
			}
			he_FreeHandlungsEinheit(invitation_action);
			return;
		}
	}
	else if (((HE_ACTION_RECORD*) invitation_action)->f_bc == 1) {
		invitation_host_action = ((char* (*)(int, int, int, ...))
									  he_ff_Handlung)(2, 1, *(unsigned int*) (invitation_action + 0xc0), 0, 0x37);
		if (invitation_host_action == 0 ||
			(host_entity =
				 (ENTITY_SLOT*) ((char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
								 (unsigned int) ((HE_ACTION_RECORD*) invitation_host_action)->house * 0x21c)) == 0) {
			if (*(int*) (invitation_action + 0x74)) {
				he_CloseForm(invitation_action);
			}
			he_FreeHandlungsEinheit(invitation_action);
			return;
		}
	}
	else {
		he_FreeHandlungsEinheit(invitation_action);
		return;
	}
	guest_entity = (ENTITY_SLOT*) ((char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
								   (unsigned int) ((HE_ACTION_RECORD*) invitation_action)->house * 0x21c);
	if (guest_entity->entity_state.c != 6 && guest_entity->entity_state.c != 7) {
		((HE_ACTION_RECORD*) invitation_action)->action_state = 2;
	}
	switch (((HE_ACTION_RECORD*) invitation_action)->action_state) {
	case 0:
		he_OpenForm(invitation_action, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
		if (*(int*) (invitation_action + 0x74) == 0) {
			he_FreeHandlungsEinheit(invitation_action);
			return;
		}
		d2_SetForm(*(int*) (*(int*) (invitation_action + 0x74) + 8), 0);
		if (((HE_ACTION_RECORD*) invitation_action)->f_bc == 0) {
			io_Text(
				(char*) (0x1770),
				((BUILDING_RECORD*) host_building)->slot_index.u16,
				guest_entity->entity_index.u16,
				invitation_action + 0xac,
				host_building,
				host_entity->entity_index.u16,
				guest_entity->entity_index.u16
			);
		}
		else {
			io_Text(
				(char*) (0x1771),
				((BUILDING_RECORD*) host_building)->slot_index.u16,
				guest_entity->entity_index.u16,
				invitation_action + 0xac,
				host_entity->entity_index.u16,
				guest_entity->entity_index.u16
			);
		}
		*(GM_CLOCK_TIMESTAMP*) (invitation_action + 0x44) = gm_ClockTimestampNow;
		*(GM_CLOCK_TIMESTAMP*) (invitation_action + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(invitation_action + 0x52, 0x18, 0, 0);
		snd_Speech(-7, 0, "_NACHRICHTEN_HS_28", 0);
		(((HE_ACTION_RECORD*) invitation_action)->action_state)++;
		return;
	case 1:
		if (gm_VergleicheDatum((char*) &gm_ClockTimestampNow, invitation_action + 0x52) > 0) {
			he_CloseForm(invitation_action);
			(((HE_ACTION_RECORD*) invitation_action)->action_state)++;
			return;
		}
		if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (*(int*) (invitation_action + 0x74) + 8)) {
			return;
		}
		guest_slot_or_removed_id = -1;
		if (*&d2_MouseInputTables.d2_DialogButtonAction == -1) {
			return;
		}
		if (*&d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION) {
			if (((HE_ACTION_RECORD*) invitation_action)->f_bc == 0) {
				for (idx = 0; idx < 4; idx++) {
					if (*(int*) (guest_list_object + 0x1c + idx * 4) == guest_entity->entity_id.s32) {
						break;
					}
				}
			}
			else {
				for (idx = 0; idx < 4; idx++) {
					if (*(int*) (invitation_host_action + 0xac + idx * 4) == guest_entity->entity_id.s32) {
						break;
					}
				}
			}
			if (idx < 4) {
				io_sprintf(text, 0x1785, guest_entity->entity_index.u16);
				he_PostEntityMessage(host_entity->entity_id.s32, -1, text, 0, 0x5ec, 0);
			}
		}
		else if (*&d2_MouseInputTables.d2_DialogButtonAction == 1) {
			idx = 0;
			if (((HE_ACTION_RECORD*) action)->f_bc == 0) {
				for (; idx < 4; idx++) {
					if (*(int*) (guest_list_object + 0x1c + idx * 4) == guest_entity->entity_id.s32) {
						cm_BeginPacketFieldDelta(
							guest_list_object,
							((OBJECT_INSTANCE*) guest_list_object)->entity_id.u32
						);
						cm_AppendPacketFieldDelta(4, 1, idx * 4 + 0x1c, (char*) &guest_slot_or_removed_id);
						cm_RequestChangeAttribute();
						break;
					}
				}
			}
			else {
				for (; idx < 4; idx++) {
					if (*(int*) (invitation_host_action + 0xac + idx * 4) == guest_entity->entity_id.s32) {
						*(int*) (invitation_host_action + 0xac + idx * 4) = -1;
						cm_SendSetHE(0, action);
						break;
					}
				}
			}
			if (idx < 4) {
				io_sprintf(text, 0x1786, guest_entity->entity_index.u16);
				he_PostEntityMessage(host_entity->entity_id.s32, -1, text, 0, 0x5ec, 0);
			}
		}
		he_CloseForm(action);
		he_FreeHandlungsEinheit(action);
		return;
	case 2:
		if (ai_CheckFavorRankAcceptance((unsigned short*) host_entity, (unsigned short*) guest_entity) == 1) {
			if (((HE_ACTION_RECORD*) invitation_action)->f_bc == 0) {
				for (idx = 0; idx < 4; idx++) {
					if (*(int*) (guest_list_object + 0x1c + idx * 4) == guest_entity->entity_id.s32) {
						break;
					}
				}
			}
			else {
				for (idx = 0; idx < 4; idx++) {
					if (*(int*) (invitation_host_action + 0xac + idx * 4) == guest_entity->entity_id.s32) {
						break;
					}
				}
			}
			if (idx < 4) {
				io_sprintf(text, 0x1785, guest_entity->entity_index.u16);
				he_PostEntityMessage(host_entity->entity_id.s32, -1, text, 0, 0x5ec, 0);
			}
		}
		else {
			guest_slot_or_removed_id = -1;
			if (((HE_ACTION_RECORD*) invitation_action)->f_bc == 0) {
				for (idx = 0; idx < 4; idx++) {
					if (*(int*) (guest_list_object + 0x1c + idx * 4) == guest_entity->entity_id.s32) {
						cm_BeginPacketFieldDelta(
							guest_list_object,
							((OBJECT_INSTANCE*) guest_list_object)->entity_id.u32
						);
						cm_AppendPacketFieldDelta(4, 1, idx * 4 + 0x1c, (char*) &guest_slot_or_removed_id);
						cm_RequestChangeAttribute();
						break;
					}
				}
			}
			else {
				for (idx = 0; idx < 4; idx++) {
					if (*(int*) (invitation_host_action + 0xac + idx * 4) == guest_entity->entity_id.s32) {
						*(int*) (invitation_host_action + 0xac + idx * 4) = -1;
						cm_SendSetHE(0, action);
						break;
					}
				}
			}
			if (idx < 4) {
				io_sprintf(text, 0x1786, guest_entity->entity_index.u16);
				he_PostEntityMessage(host_entity->entity_id.s32, -1, text, 0, 0x5ec, 0);
			}
		}
		he_FreeHandlungsEinheit(action);
	}
}

/* ADDRESS: GOLDTL 0x0054c240 */
/* ADDRESS: GOLDDETL 0x005326e0 */
/* ADDRESS: GOLDDE 0x00544070 */
/* ADDRESS: GOLD 0x005442c0 */
void he_AllocPamphlet(u8* action)
{
	char* target;
	int cnt = 0;
	u8* clockPtr;

	if (action[0x78] & 4) {
		return;
	}

	target = gm_LookupEntityRecordById(*((u32*) (action + 0xbc)));
	if (target == 0) {
		clockPtr = action + 0x52;
		*(GM_CLOCK_TIMESTAMP*) clockPtr = gm_ClockTimestampNow;
		*((u32*) (action + 0x84)) = cm_SendSetHE(-1, action);
		return;
	}

	if (he_ff_Handlung(1, 0, 0x35) != 0) {
		do {
			cnt++;
		} while (he_fn_Handlung() != 0);
		if (cnt > 4) {
			clockPtr = action + 0x52;
			*(GM_CLOCK_TIMESTAMP*) clockPtr = gm_ClockTimestampNow;
			*((u32*) (action + 0x84)) = cm_SendSetHE(-1, action);
			msg_PamphletFault((void*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
									   540 * (u32) * (u16*) (action + 8)));
			return;
		}
	}

	clockPtr = action + 0x52;
	*(GM_CLOCK_TIMESTAMP*) clockPtr = gm_ClockTimestampNow;
	*(GM_CLOCK_TIMESTAMP*) (action + 0x44) = gm_ClockTimestampNow;
	*(GM_CLOCK_TIMESTAMP*) (action + 0xac) = gm_ClockTimestampNow;

	gm_AddTime(clockPtr, 0, 1, 0);
	gm_AddTime(action + 0xac, 0x18, 0, 0);

	gm_ModifyHealth(
		*((u32*) (((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x4) +
				  540 * (u32) * (u16*) (action + 8))),
		-1
	);

	{
		u32 ownerPtr = *((u32*) (((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x170) +
								 540 * (u32) * (u16*) (action + 8)));
		int ownerId;
		if (ownerPtr) {
			ownerId = *((u32*) (ownerPtr + 1));
		}
		else {
			ownerId = -1;
		}
		gm_TryRecordCrime(
			3,
			1,
			*((u32*) (((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x4) +
					  540 * (u32) * (u16*) (action + 8))),
			*((u32*) (action + 0xbc)),
			ownerId
		);
	}

	*((u32*) (action + 0xc4)) = (gm_RandomMod(0x300) & 0xffff);
	*((u32*) (action + 0xc8)) = *((u32*) ((int) &ai_SlotSearchStepTable + 4 * (u32) (gm_RandomMod(0x10) & 0xffff)));
	*((float*) (action + 0xd0)) = gm_GetEntitySkill(
		(char*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 540 * (u32) * (u16*) (action + 8)),
		4
	);
	*((u32*) (action + 0xcc)) = 0x300;

	if (ob_PotionActive(target, 0x15c) != 0) {
		*(GM_CLOCK_TIMESTAMP*) clockPtr = gm_ClockTimestampNow;
		*((u32*) (action + 0x84)) = cm_SendSetHE(-1, action);
		msg_PamphletSchutzkreutz(
			target,
			(void*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 540 * (u32) * (u16*) (action + 8))
		);
		return;
	}

	msg_PamphletTarget(target);
	*((u32*) (action + 0x84)) = cm_SendSetHE(0, action);
}

/* ADDRESS: GOLDDETL 0x005329a0 */
/* ADDRESS: GOLDDE 0x00544330 */
void he_RunPamphlet(char* e)
{
	char* a;
	char* b;
	int mult;
	int i;
	int idx;
	int v;
	float f;

	a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_bc);
	b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->owner);
	mult = 1;
	if (((HE_ACTION_RECORD*) e)->action_state == -1 || ((HE_ACTION_RECORD*) e)->action_state == -2) {
		he_FreeHandlungsEinheit(e);
		return;
	}
	if ((e[0x78] & 4) != 0) {
		return;
	}
	if (((HE_ACTION_RECORD*) e)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) e)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) e)->pending_command_id = -1;
	if (a == 0) {
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 1, 0);
		cm_SendSetHE(-1, e);
		return;
	}
	if (b != 0) {
		mult = (ob_PotionActive(b, 0x2c5) != 0) + 1;
	}
	idx = ((HE_ACTION_RECORD*) e)->f_c4.s32;
	i = 0;
	while (((HE_ACTION_RECORD*) e)->f_cc.s32 != 0 && i < 16) {
		if ((((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].entity_index) != 0xffff &&
			(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].entity_id) !=
				((HE_ACTION_RECORD*) e)->f_bc &&
			(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].entity_type) < 10 &&
			(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].health) > 0) {
			f = -gm_BlendWeights(
				((HE_ACTION_RECORD*) e)->f_d0.f32,
				gm_GetEntitySkill(
					(char*) ((struct house*) &((ENTITY_RECORD_VIEW*) ((char*)
																		  spiel_ActorSlots.gm_EntitySlotTable))[idx]),
					4
				)
			);
			v = (int) (f * 10.0f + 1.0f) * mult;
			cm_RequestCopyEntityData(
				((HE_ACTION_RECORD*) e)->f_bc,
				(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].entity_id),
				v,
				1
			);
		}
		i++;
		((HE_ACTION_RECORD*) e)->f_cc.s32 = ((HE_ACTION_RECORD*) e)->f_cc.s32 - 1;
		idx = (((HE_ACTION_RECORD*) e)->f_c8.s32 + idx) % 768;
	}
	((HE_ACTION_RECORD*) e)->f_c4.s32 = idx;
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	if (gm_VergleicheDatum(e + 0xac, &gm_ClockTimestampNow) == 1) {
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 1, 0, 0);
		return;
	}
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 1, 0);
	((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
}

/* ADDRESS: GOLDDETL 0x00532bc0 */
/* ADDRESS: GOLDDE 0x00544550 */
void he_RollTripletEventScores(char* action, unsigned short* first_ent, unsigned short* second_ent)
{
	int arr[12];
	int half;
	int wealth_a;
	int wealth_b;
	int i;
	float total_wealth;

	half = amt_GetEffectiveRoleLevel(*first_ent, 0) / 2;
	wealth_a = ((gm_CalcPersonWealth(*first_ent)) > (32000) ? (gm_CalcPersonWealth(*first_ent)) : (32000));
	wealth_b = ((gm_CalcPersonWealth(*second_ent)) > (32000) ? (gm_CalcPersonWealth(*second_ent)) : (32000));
	for (i = 0; i < 12; i++) {
		arr[i] = i + half;
	}
	gm_RandomizeIntArray(12, arr);
	i = 0;
	total_wealth = (wealth_b + wealth_a);
	for (; i < 3; i++) {
		action[0xbc + i] = arr[i];
		((int*) (action + 0xc0))[i] = (((unsigned char) arr[i] + 1) * total_wealth * 0.0015625f);
	}
}

/* ADDRESS: GOLDTL 0x0054c800 */
/* ADDRESS: GOLDDETL 0x00532ca0 */
/* ADDRESS: GOLDDE 0x00544630 */
/* ADDRESS: GOLD 0x00544880 */
void he_AllocWerbung(char* e)
{
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	HE_ACTION_RECORD* f;

	((HE_ACTION_RECORD*) e)->action_state = 0;
	if ((e[0x78] & 2) == 0) {
		return;
	}
	a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
	b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
	if (a == 0 || b == 0 || a->gender.c == b->gender.c) {
		*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
		return;
	}
	if (a->spouse_entity_id != -1) {
		int v = -1;

		cm_BeginPacketFieldDelta((char*) a, a->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, &v);
		cm_RequestChangeAttribute();
	}
	if (b->spouse_entity_id != -1) {
		int v = -1;

		cm_BeginPacketFieldDelta((char*) b, b->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, &v);
		cm_RequestChangeAttribute();
	}
	f = he_ff_Handlung(1, 0, 0x41);
	for (; f != 0; f = he_fn_Handlung()) {
		if (f->f_b0 == a->entity_id.s32) {
			*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			return;
		}
	}
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0x18, 0, 0);
	((HE_ACTION_RECORD*) e)->due_minute = 0;
	((HE_ACTION_RECORD*) e)->action_state = 0;
	e[0xb8] = 0;
	((HE_ACTION_RECORD*) e)->due_hour.s16 = 8;
	e[0xb9] = ob_calc_WerbungsDauer(((HE_ACTION_RECORD*) e)->f_ac.s32, ((HE_ACTION_RECORD*) e)->f_b0);
	e[0xba] = 0;
	he_RollTripletEventScores(e, (unsigned short*) a, (unsigned short*) b);
	e[0xbb] = 0;
	((HE_ACTION_RECORD*) e)->pending_command_id = -1;
	cm_SendSetHE(0, e);
}

#pragma optimize("y", off)
/* ADDRESS: GOLD 0x00544a90 */
/* ADDRESS: GOLDTL 0x0054ca10 */
/* ADDRESS: GOLDDE 0x00544840 */
/* ADDRESS: GOLDDETL 0x00532eb0 */
void he_RunWerbung(char* action_record)
{
	ENTITY_SLOT* werber;
	ENTITY_SLOT* zielperson;
	int eignung;
	int rest_schritte;
	char text_buf[0x200];
	char arbeits_buf[0x200];

	werber = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action_record)->f_ac.s32);
	zielperson = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action_record)->f_b0);
	if (((HE_ACTION_RECORD*) action_record)->action_state == -1 ||
		((HE_ACTION_RECORD*) action_record)->action_state == -2) {
		goto tail;
	}
	if ((action_record[0x78] & 4) != 0) {
		return;
	}
	if (werber == 0 || zielperson == 0 || werber->gender.u8 == zielperson->gender.u8) {
		goto Learly;
	}
	if (((HE_ACTION_RECORD*) action_record)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) action_record)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) action_record)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) action_record)->action_state) {
	case 0: {
		char zeile_buf[0x200];
		eignung = ob_WerbungPossibleById(
			((HE_ACTION_RECORD*) action_record)->f_ac.s32,
			((HE_ACTION_RECORD*) action_record)->f_b0
		);
		if (eignung == -0x405) {
			*(GM_CLOCK_TIMESTAMP*) (action_record + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (action_record + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
			io_sprintf(text_buf, 0x42f6, zielperson->entity_index.u16);
			he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, text_buf, 1, 0x5f4, 0);
			break;
		}
		else if (eignung == -0x406) {
			*(GM_CLOCK_TIMESTAMP*) (action_record + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (action_record + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
			io_sprintf(text_buf, 0x42f7, zielperson->entity_index.u16);
			he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, text_buf, 1, 0x5f4, 0);
			return;
		}
		if (eignung == -0x400 || eignung == -0x401 || eignung == -0x402) {
			goto Lneg;
		}
		if (eignung == -0x403) {
			ENTITY_SLOT* eltern_a;
			ENTITY_SLOT* ziel_ehepartner;
			if (werber->entity_state.u8 != 6) {
				goto Lneg;
			}
			eltern_a = gm_LookupEntityRecordById(zielperson->mother_entity_id);
			ziel_ehepartner = gm_LookupEntityRecordById(zielperson->spouse_entity_id);
			if (eltern_a != 0 && eltern_a->health.u8 > 0 && zielperson->entity_state.u8 != 5) {
				io_sprintf(zeile_buf, 0x1ceb, eltern_a->entity_index.u16, werber->entity_index.u16);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cee);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cf2, zielperson->entity_index.u16);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cef, ziel_ehepartner->entity_index.u16);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cf0, eltern_a->entity_index.u16);
			}
			else {
				io_sprintf(zeile_buf, 0x1ceb, zielperson->entity_index.u16, werber->entity_index.u16);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cee);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cf1);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cef, ziel_ehepartner->entity_index.u16);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cf0, zielperson->entity_index.u16);
			}
			he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, zeile_buf, 1, 0x5f4, 0);
			goto Lneg;
		}
		if (eignung == 0) {
			if (werber->entity_state.u8 == 6) {
				ENTITY_SLOT* eltern_a2;
				eltern_a2 = gm_LookupEntityRecordById(zielperson->mother_entity_id);
				if (eltern_a2 != 0 && eltern_a2->health.u8 > 0 && zielperson->entity_state.u8 != 5) {
					io_sprintf(zeile_buf, 0x1ceb, eltern_a2->entity_index.u16, werber->entity_index.u16);
					io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cec);
					io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cf2, zielperson->entity_index.u16);
					io_sprintf(zeile_buf + strlen(zeile_buf), 0x1ced);
					io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cf0, eltern_a2->entity_index.u16);
				}
				else {
					io_sprintf(zeile_buf, 0x1ceb, zielperson->entity_index.u16, werber->entity_index.u16);
					io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cec);
					io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cf1);
					io_sprintf(zeile_buf + strlen(zeile_buf), 0x1ced);
					io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cf0, zielperson->entity_index.u16);
				}
				he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, zeile_buf, 1, 0x5f4, 0);
			}
			*(GM_CLOCK_TIMESTAMP*) (action_record + 0x52) = gm_ClockTimestampNow;
			goto Lsend;
		}
		if (eignung == 1) {
			action_record[0xb9] = ob_calc_WerbungsDauer(
				((HE_ACTION_RECORD*) action_record)->f_ac.s32,
				((HE_ACTION_RECORD*) action_record)->f_b0
			);
			action_record[0xb8] = action_record[0xb8] + 1;
		}
		if (action_record[0xb8] >= action_record[0xb9]) {
			*(GM_CLOCK_TIMESTAMP*) (action_record + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (action_record + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(1, action_record);
			return;
		}
		if (werber->entity_state.u8 == 6) {
			io_sprintf(zeile_buf, 0x1cf3);
			rest_schritte = (int) action_record[0xb9] - (int) action_record[0xb8];
			io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cf4, zielperson->entity_index.u16, 0x5d, rest_schritte, 0x5d);
			he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, zeile_buf, 0, 0x5f4, 0);
		}
		else if (werber->entity_state.u8 == 5) {
			action_record[0xb8] = action_record[0xb8] + (char) gm_RandomMod(2) + 1;
		}
		else if (gm_RandomMod(4) == 0) {
			action_record[0xb8] = action_record[0xb8] + 1;
		}
		*(GM_CLOCK_TIMESTAMP*) (action_record + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (action_record + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) action_record)->due_hour.u16 = 8;
		action_record[0xba] = 1;
		he_RollTripletEventScores(action_record, (unsigned short*) werber, (unsigned short*) zielperson);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = -1;
		cm_SendSetHE(0, action_record);
		return;
	}
	case 1:
		cm_SendLogAction((int) "werbung");
		cm_BeginPacketFieldDelta((char*) zielperson, zielperson->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, &werber->entity_id.s32);
		cm_AppendPacketFieldDelta(2, 1, 0x50, ((unsigned char*) werber) + 0x50);
		cm_RequestChangeAttribute();
		cm_BeginPacketFieldDelta((char*) werber, werber->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, &zielperson->entity_id.s32);
		cm_RequestChangeAttribute();
		cm_RequestChangeBits(zielperson->entity_id.s32, 0x1c8, 4, 0x40000, 0);
		cm_RequestChangeBits(werber->entity_id.s32, 0x1c8, 4, 0x40000, 0);
		cm_SendTraceEnd((int) "werbung");
		*(GM_CLOCK_TIMESTAMP*) (action_record + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (action_record + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(5, action_record);
		return;
	case 5:
		if (((werber->spouse_entity_id == zielperson->entity_id.s32) &
			 (zielperson->spouse_entity_id == werber->entity_id.s32) & 1) == 0) {
			char zeile_buf[0x200];
			ENTITY_SLOT* eltern_a;
			ENTITY_SLOT* ziel_ehepartner;
			if (werber->entity_state.u8 != 6) {
				goto Lneg;
			}
			eltern_a = gm_LookupEntityRecordById(zielperson->mother_entity_id);
			ziel_ehepartner = gm_LookupEntityRecordById(zielperson->spouse_entity_id);
			if (eltern_a != 0 && eltern_a->health.u8 > 0 && zielperson->entity_state.u8 != 5) {
				io_sprintf(zeile_buf, 0x1ceb, eltern_a->entity_index.u16, werber->entity_index.u16);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cee);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cf2, zielperson->entity_index.u16);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cef, ziel_ehepartner->entity_index.u16);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cf0, eltern_a->entity_index.u16);
			}
			else {
				io_sprintf(zeile_buf, 0x1ceb, zielperson->entity_index.u16, werber->entity_index.u16);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cee);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cf1, zielperson->entity_index.u16);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cef, ziel_ehepartner->entity_index.u16);
				io_sprintf(zeile_buf + strlen(zeile_buf), 0x1cf0, zielperson->entity_index.u16);
			}
			he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, zeile_buf, 1, 0x5f4, 0);
		Lneg:
			*(GM_CLOCK_TIMESTAMP*) (action_record + 0x52) = gm_ClockTimestampNow;
		Lsend:
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (action_record + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
			break;
		}
		{
			char nachricht[0x114];
			void* treffer;
			unsigned char* rec;
			ENTITY_SLOT* eltern_b2;
			CM_CUTSCENE_HEADER* msg_record;
			cm_RequestCopyEntityData(
				werber->entity_id.s32,
				zielperson->entity_id.s32,
				0x7f - spiel_DiplomacyRecords
						   .gm_EntityRelationMatrix[werber->entity_index.u16][zielperson->entity_index.u16],
				1
			);
			cm_RequestCopyEntityData(
				zielperson->entity_id.s32,
				werber->entity_id.s32,
				0x7f - spiel_DiplomacyRecords
						   .gm_EntityRelationMatrix[zielperson->entity_index.u16][werber->entity_index.u16],
				1
			);
			if (werber->entity_state.u8 == 6 || werber->entity_state.u8 == 5) {
				eltern_b2 = werber;
				if (werber->gender.u8 != 1) {
					eltern_b2 = zielperson;
				}
				io_sprintf(arbeits_buf, 0x1d31, zielperson->entity_index.u16);
				he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, arbeits_buf, 0, 0x5f4, 0);
				cm_RequestChangeFloat(eltern_b2->entity_id.s32, 0x7c, 1.1f - eltern_b2->f_7c.f32);
			}
			if (gv_FindEntityGraveSlot((int) zielperson, &rec, &treffer) != 0) {
				int grab_slot = gm_GetEntitySlotIndex(*(int*) (rec + 0x65), treffer);
				gv_SendSetGraveOwner(0, (char*) rec, *(int*) treffer, grab_slot);
			}
			msg_record = (CM_CUTSCENE_HEADER*) nachricht;
			{
				int n;
				char* dst;
				n = (int) (sizeof(nachricht));
				dst = (char*) msg_record;
#ifdef NOASM
				{
					char* fill_dst_ = (char*) dst;
					int fill_len_ = (int) n;

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary,
				 * then dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the
				 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, dst         ; edi = destination
					mov ebx, n           ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L1         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L1:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
			}
			((CM_CUTSCENE_PACKET_06*) nachricht)->actor_entity_id = werber->entity_id.s32;
			((CM_CUTSCENE_PACKET_06*) nachricht)->target_entity_id = zielperson->entity_id.s32;
			msg_record->cutscene_type = 6;
			msg_record->flags = (char) 0xb2;
			msg_record->building_entity_id = -1;
			msg_record->participant_count = 2;
			msg_record->sender_entity_id =
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c);
			*(GM_CLOCK_TIMESTAMP*) (nachricht + 0x18) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (nachricht + 0x18), 2, 0, 0);
			((CM_CUTSCENE_PACKET_06*) nachricht)->game_time_minute = 0;
			if (msg_record->game_time_hour.u16 > 0x16) {
				msg_record->game_time = msg_record->game_time + 1;
				msg_record->game_time_hour.u16 = 0xb;
			}
			else if (msg_record->game_time_hour.u16 < 7) {
				msg_record->game_time_hour.u16 = 0xb;
			}
			action_record[0xbb] = 1;
			*(GM_CLOCK_TIMESTAMP*) (action_record + 0x52) = *(GM_CLOCK_TIMESTAMP*) (nachricht + 0x18);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = -1;
			cm_SendSetHE(4, action_record);
			cm_EnqueueStagedPacket(nachricht);
			return;
		}
	case 4:
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (action_record + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
		break;
	}
	return;
Learly:
	*(GM_CLOCK_TIMESTAMP*) (action_record + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (action_record + 0x52), 0, 2, 0);
	((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
	return;
tail:
	if ((action_record[0x78] & 2) != 0) {
		if (zielperson != 0 && (zielperson->f_1c8.s32 & 0x40000) != 0) {
			if (werber != 0) {
				goto tail_locked;
			}
			cm_RequestChangeBits(zielperson->entity_id.s32, 0x1c8, 4, 0, 0x40000);
			goto tail_done;
		}
		if (werber == 0) {
			goto tail_done;
		}
	tail_locked:
		if ((werber->f_1c8.s32 & 0x40000) != 0 && zielperson == 0) {
			cm_RequestChangeBits(werber->entity_id.s32, 0x1c8, 4, 0, 0x40000);
		}
	}
tail_done:
	he_FreeHandlungsEinheit(action_record);
}
#pragma optimize("", on)

/* ADDRESS: GOLDDETL 0x00533c50 */
/* ADDRESS: GOLDDE 0x005455e0 */
void he_StartRandomEvent(char* e)
{
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	*(short*) (e + 0x56) = gm_RandomMod(10) + 10;
	*(int*) (e + 0x58) = (unsigned short) gm_RandomMod(0x3b);
	*(int*) (e + 0x5c) = 0;
}

/* ADDRESS: GOLDDETL 0x00533cb0 */
/* ADDRESS: GOLDDE 0x00545640 */
void he_RunAction0x42EntityMsg(char* action)
{
	if (((HE_ACTION_RECORD*) action)->action_state != -2) {
		rndv_ExecEvent(action + 0xac);
	}
	((int (*)(int)) he_FreeHandlungsEinheit)((int) action);
}

/* ADDRESS: GOLDDETL 0x00533ce0 */
/* ADDRESS: GOLDDE 0x00545670 */
void he_AllocStreife(char* e)
{
	int cand[8];
	int order[8];
	char buf[0x100];
	BUILDING_RECORD* me;
	BUILDING_RECORD* o;
	char* a;
	char* b;
	float dx;
	float dy;
	float dz;
	int n;
	int i;

	n = 0;
	if ((e[0x78] & 4) != 0) {
		return;
	}
	*(GM_CLOCK_TIMESTAMP*) (e + 0x44) = gm_ClockTimestampNow;
	memset(cand, 0xff, sizeof(cand));
	me = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
	for (o = ((BUILDING_RECORD * (*)()) gm_StartFilteredEntitySearch)(1, 6); o != 0; o = gm_FindNextFilteredEntity()) {
		if (n >= 8) {
			break;
		}
		a = o->scene_object.p;
		if (a != 0 && o->entity_id.s32 != me->entity_id.s32 && o->entity_id.s32 != ((HE_ACTION_RECORD*) e)->f_b0 &&
			o->type.c != 0x47) {
			b = me->scene_object.p;
			dx = *(float*) (a + 0x4c) - *(float*) (b + 0x4c);
			dy = *(float*) (a + 0x50) - *(float*) (b + 0x50);
			dz = *(float*) (a + 0x54) - *(float*) (b + 0x54);
			if ((float) sqrt(dz * dz + dy * dy + dx * dx) <= 950.0f) {
				cand[n++] = o->entity_id.s32;
			}
		}
	}
	if (n != 0) {
		memset(e + 0xb4, 0xff, 16);
		gm_GenerateShuffledIndices(n, order);
		for (i = 0; i < n; i++) {
			if (i >= 4) {
				break;
			}
			((int*) (e + 0xb4))[i] = cand[order[i]];
		}
	}
	sprintf(
		buf,
		"STREIFE_INIT: Target: %i, Way: %i, %i, %i, %i, Start: %i",
		((HE_ACTION_RECORD*) e)->f_ac.s32,
		((HE_ACTION_RECORD*) e)->f_b4.s32,
		((HE_ACTION_RECORD*) e)->f_b8,
		((HE_ACTION_RECORD*) e)->f_bc,
		((HE_ACTION_RECORD*) e)->f_c0,
		((HE_ACTION_RECORD*) e)->f_b0
	);
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 0, 1);
	((HE_ACTION_RECORD*) e)->f_d8 = 0;
	e[0xdc] = 0;
	((HE_ACTION_RECORD*) e)->f_d4 = -1;
	((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, e);
}

/* ADDRESS: GOLDTL 0x0054da10 */
/* ADDRESS: GOLDDETL 0x00533eb0 */
/* ADDRESS: GOLDDE 0x00545840 */
/* ADDRESS: GOLD 0x00545a90 */
void he_RunStreife(char* action)
{
	char text[0x40];
	char buf[0x200];
	int i;
	int n = 0;
	BUILDING_RECORD* ent;
	OBJECT_INSTANCE* targetSlot;
	ENTITY_SLOT* actor;
	char* memberPtr;
	int flags = 0;
	int idx;
	int hits;
	int damage;
	int base;
	int kind;
	int dmg;

	if (((HE_ACTION_RECORD*) action)->action_state == -1) {
		he_FreeHandlungsEinheit(action);
		return;
	}
	if (((HE_ACTION_RECORD*) action)->flags.u8 & 4) {
		if (((HE_ACTION_RECORD*) action)->action_state != -2) {
			return;
		}
		he_FreeHandlungsEinheit(action);
		return;
	}
	i = 0;
	memberPtr = action + 0xc4;
	do {
		if (gm_LookupEntityRecordById(*(int*) memberPtr) != 0) {
			break;
		}
		n++;
		i++;
		memberPtr += 4;
	} while (i < 4);
	if (n == 4) {
		gm_AddTime(action + 0x52, 0, 1, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
		return;
	}
	if (((HE_ACTION_RECORD*) action)->action_state == -2) {
		flags = 1;
		((HE_ACTION_RECORD*) action)->action_state = 1;
	}
	if (((HE_ACTION_RECORD*) action)->f_d4 != -1) {
		((HE_ACTION_RECORD*) action)->action_state = 0x400;
	}
	idx = ((HE_ACTION_RECORD*) action)->action_state;
	switch (idx) {
	case 1:
		ent = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
		if (ent == 0) {
			goto ent0;
		}
		targetSlot =
			((OBJECT_INSTANCE * (*)(int, int, int, int) ) gm_ff_Objekt)(ent->object_list_head.s32, 1, 0, 0x146);
		hits = 0;
		damage = 0;
		memberPtr = action + 0xc4;
		for (i = 4; i != 0; i--) {
			if (*(int*) memberPtr != -1) {
				actor = gm_LookupEntityRecordById(*(int*) memberPtr);
				if (actor != 0 && actor->character_instance.s32 != 0) {
					base = ((float) actor->slot_name.u8[2] * 0.023809524f + 1.0f);
					kind = (gm_RandomMod(4) & 0xffff) + 3;
					while (kind > 0) {
						damage += (gm_RandomMod((base + 1) * base) & 0xffff) + base * 2;
						kind--;
					}
					hits++;
					cm_SendCancelCharacterActions(*(int*) memberPtr);
					ch_StartMovement(*(int*) memberPtr, ent->entity_id.s32, targetSlot->entity_id.s32, 0, 0, "Streife");
					he_AssignActionSlot(0, 0, actor->entity_index.u16, action);
				}
				else {
					*(int*) memberPtr = -1;
				}
			}
			memberPtr += 4;
		}
		if (flags) {
			he_FreeHandlungsEinheit(action);
			return;
		}
		if (hits != 0) {
			dmg = gm_ConvertUnitsToAmount(damage, gm_ActiveTownIndex);
			io_sprintf(buf, 0x1a6a, dmg);
			he_MessageBoxQuickjump(
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
						 ((HE_ACTION_RECORD*) action)->house * 0x21c),
				-1,
				buf,
				0,
				0x5ec,
				ent->entity_id.s32,
				-1,
				0,
				0
			);
			cm_RequestMoveCredits(
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
						 ((HE_ACTION_RECORD*) action)->house * 0x21c),
				-1,
				gm_ActiveTownIndex,
				dmg
			);
		}
		*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
		sprintf(text, "GOTO_START: %i", ent->entity_id.s32);
		return;
	case 0:
		ent = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (ent == 0) {
		ent0:
			*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
			gm_AddTime(action + 0x52, 0, 1, 0);
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
			return;
		}
		memberPtr = action + 0xc4;
		for (i = 4; i != 0; i--) {
			if (*(int*) memberPtr != -1) {
				actor = gm_LookupEntityRecordById(*(int*) memberPtr);
				if (actor != 0 && actor->character_instance.s32 != 0) {
					he_AssignActionSlot(0, 0, actor->entity_index.u16, action);
					cm_SendCancelCharacterActions(*(int*) memberPtr);
					ch_StartMovement(*(int*) memberPtr, ent->entity_id.s32, -1, 0, 1, "Streife");
				}
				else {
					*(int*) memberPtr = -1;
				}
			}
			memberPtr += 4;
		}
		sprintf(text, "GOTO_TARGET: %i", ent->entity_id.s32);
		*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(2, action);
		return;
	case 2:
		i = 0;
		memberPtr = action + 0xc4;
		do {
			if (*(int*) memberPtr != -1) {
				actor = gm_LookupEntityRecordById(*(int*) memberPtr);
				if (actor != 0 && actor->character_instance.s32 != 0 &&
					*(int*) (actor->character_instance.s32 + 0x128) != 0) {
					return;
				}
			}
			i++;
			memberPtr += 4;
		} while (i < 4);
		*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(3, action);
		return;
	case 0x400:
		memberPtr = action + 0xc4;
		i = 0;
		do {
			if (*(int*) memberPtr != -1) {
				actor = gm_LookupEntityRecordById(*(int*) memberPtr);
				if (actor != 0 && actor->character_instance.s32 != 0 &&
					*(int*) (actor->character_instance.s32 + 0x128) != 0) {
					gm_AddTime(action + 0x52, 0, 4, 0);
					((HE_ACTION_RECORD*) action)->pending_command_id =
						((int (*)(int, char*)) cm_SendSetHE)(0x400, action);
					return;
				}
			}
			i++;
			memberPtr += 4;
		} while (i < 4);
		*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
		((HE_ACTION_RECORD*) action)->f_d4 = -1;
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(3, action);
		return;
	case 3:
		i = ((HE_ACTION_RECORD*) action)->f_d8;
		if (i <= 3 && *(int*) (action + 0xb4 + i * 4) != -1) {
			if (gm_time_DeltaTime(action + 0x44, (char*) &gm_ClockTimestampNow) > 0x1e0) {
				*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
				gm_AddTime(action + 0x52, 0, 2, 0);
				((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(1, action);
				return;
			}
			ent = gm_StartFilteredEntitySearch(1, 1, *(int*) (action + 0xb4 + ((HE_ACTION_RECORD*) action)->f_d8 * 4));
			((HE_ACTION_RECORD*) action)->f_d8 = ((HE_ACTION_RECORD*) action)->f_d8 + 1;
			if (ent == 0) {
				*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
				gm_AddTime(action + 0x52, 0, 2, 0);
				((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(1, action);
				return;
			}
			memberPtr = action + 0xc4;
			for (i = 4; i != 0; i--) {
				if (*(int*) memberPtr != -1) {
					actor = gm_LookupEntityRecordById(*(int*) memberPtr);
					if (actor != 0 && actor->character_instance.s32 != 0) {
						char gest[3][0x20] = {"gestik/kopf_kratzen", "gestik/durch_haar_fahr", "gestik/kinn_kratzen"};

						he_AssignActionSlot(0, 0, actor->entity_index.u16, action);
						cm_SendCancelCharacterActions(*(int*) memberPtr);
						ch_StartMovement(*(int*) memberPtr, ent->entity_id.s32, -1, 0, 1, "Streife");
						((void (*)(int, char*, int)) cm_RequestPlayAnimation)(
							*(int*) memberPtr,
							gest[gm_RandomMod(3) & 0xffff],
							(gm_RandomMod(2) & 0xffff) + 1
						);
					}
					else {
						*(int*) memberPtr = -1;
					}
				}
				memberPtr += 4;
			}
			*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
			gm_AddTime(action + 0x52, 0, 2, 0);
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(2, action);
			sprintf(text, "GOTO_NEXT: %i", ent->entity_id.s32);
			return;
		}
		if (gm_time_DeltaTime(action + 0x44, (char*) &gm_ClockTimestampNow) > 0x1e0) {
			*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
			gm_AddTime(action + 0x52, 0, 2, 0);
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(1, action);
			return;
		}
		((HE_ACTION_RECORD*) action)->f_d8 = 0;
		action[0xdc] = (action[0xdc] + 1);
		*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(0, action);
		return;
	default:
		return;
	}
}

/* ADDRESS: GOLDDETL 0x00534770 */
/* ADDRESS: GOLDDE 0x00546100 */
void he_StartRazzia(char* o)
{
	if (o[0x78] & 2) {
		if (gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32) == 0) {
			*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 0, 0, 1);
			((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(-1, o);
		}
		*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 0, 0, 1);
		((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(0, o);
	}
}

/* ADDRESS: GOLDTL 0x0054e390 */
/* ADDRESS: GOLDDETL 0x00534830 */
/* ADDRESS: GOLDDE 0x005461c0 */
void he_RunRazzia(char* e)
{
	int n;
	float f = 1.0f;
	char* slot;
	char pkt[0x114];
	char text[0x800];

	n = 0;
	if (((HE_ACTION_RECORD*) e)->action_state == -2) {
		if (!(e[0x78] & 2)) {
			he_FreeHandlungsEinheit(e);
			return;
		}
		n = 1;
		((HE_ACTION_RECORD*) e)->action_state = 1;
	}
	if (((HE_ACTION_RECORD*) e)->pending_command_id != -1 &&
		!cm_GetCommandStatus(((HE_ACTION_RECORD*) e)->pending_command_id)) {
		return;
	}
	((HE_ACTION_RECORD*) e)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		if (!e[0x78] & 2) {
			return;
		}
		{
			char* own;
			char* u;
			char* p;
			int i;

			own = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
			if (own == 0 || ((BUILDING_RECORD*) own)->slot_index.u16 == 0xffff) {
				goto schedule_one_minute_update;
			}
			p = e + 0x8c;
			i = 8;
			do {
				if (*(int*) p != -1) {
					u = gm_LookupEntityRecordById(*(int*) p);
					if (u != 0) {
						he_AssignActionSlot((struct BUILDING_RECORD*) own, 0, ((ENTITY_SLOT*) u)->entity_index.u16, e);
						cm_SendCancelCharacterActions(*(int*) p);
						ch_StartMovement(
							*(int*) p,
							((BUILDING_RECORD*) own)->entity_id.s32,
							-1,
							0,
							0,
							(char*) ((int) "Razzia")
						);
					}
					else {
						*(int*) p = -1;
					}
				}
				p += 4;
				i--;
			} while (i != 0);
			*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(2, e);
			return;
		}
	case 1:
		if (!(e[0x78] & 2)) {
			return;
		}
		{
			char* own;
			ENTITY_SLOT* u;
			char* p;
			int i;

			own = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
			if (own == 0) {
				goto schedule_one_minute_update;
			}
			slot =
				((char* (*)(int, int, ...)) gm_ff_Objekt)(((BUILDING_RECORD*) own)->object_list_head.s32, 1, 0, 0x146);
			p = e + 0x8c;
			i = 8;
			do {
				if (*(int*) p != -1) {
					u = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) p);
					if (u != 0 && u->health.u8 > 0) {
						cm_SendCancelCharacterActions(*(int*) p);
						ch_StartMovement(
							*(int*) p,
							((BUILDING_RECORD*) own)->entity_id.s32,
							*(int*) (slot + 2),
							0,
							0,
							(char*) ((int) "Razzia")
						);
						he_AssignActionSlot((struct BUILDING_RECORD*) own, 0, u->entity_index.u16, e);
					}
					else {
						*(int*) p = -1;
					}
				}
				p += 4;
				i--;
			} while (i != 0);
			*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 2, 0);
			if (n) {
				he_FreeHandlungsEinheit(e);
				return;
			}
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			return;
		}
	case 2:
		if (!e[0x78] & 2) {
			return;
		}
		{
			char* u;
			char* p;
			int s;
			int i;

			s = 1;
			i = 0;
			p = e + 0x8c;
			do {
				if (*(int*) p != -1) {
					u = gm_LookupEntityRecordById(*(int*) p);
					if (u != 0 && *(int*) (((ENTITY_SLOT*) u)->character_instance.s32 + 0x128) != 0) {
						break;
					}
				}
				i++;
				p += 4;
				if (i >= 8) {
					goto schedule_two_minute_update;
				}
			} while (1);
			s = 0;
		schedule_two_minute_update:
			*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 2, 0);
			if (s) {
				((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(3, e);
				return;
			}
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(2, e);
			return;
		}
	case 3:
		if (!(e[0x78] & 2)) {
			return;
		}
		{
			BUILDING_RECORD* own;
			char* other;
			char* rec;
			char* p;
			ENTITY_SLOT* ownrow;
			int i;
			int m;
			int k;
			float limit;

			own = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
			ownrow =
				(ENTITY_SLOT*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[own->slot_index.u16];
			p = (char*) &(
				(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			)[((HE_ACTION_RECORD*) e)->house];
			limit = (gm_GetBuildingTechEffect((char*) own, 5, 1) * 0.01 + 1.0);
			other = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
			rec =
				((char* (*)(int, int, ...)) gm_ff_Objekt)(((BUILDING_RECORD*) other)->object_list_head.s32, 1, 0, 0xca);
			while (rec != 0) {
				if (*(int*) (rec + 0x2a) == own->entity_id.s32) {
					f = ((((OBJECT_INSTANCE*) rec)->f_37 + 100.0) * 0.01);
					break;
				}
				rec = gm_fn_Objekt();
			}
			if (gm_AllEntitiesControllable) {
				f = 5.0f;
			}
			if (f * 100.0f + (float) (gm_RandomMod(0x4b) & 0xffff) > limit * 125.0f) {
				memset(pkt, 0, sizeof(pkt));
				((CM_CUTSCENE_HEADER*) pkt)->cutscene_type = 3;
				((CM_CUTSCENE_HEADER*) pkt)->flags = (char) 0xa2;
				*(int*) (pkt + 0x14) = own->entity_id.s32;
				((CM_CUTSCENE_HEADER*) pkt)->participant_count = 2;
				pkt[0x7c] = 2;
				*(int*) (pkt + 0x0c) =
					((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				*(int*) (pkt + 0x34) = *(int*) (p + 4);
				*(int*) (pkt + 0x38) = ownrow->entity_id.s32;
				i = 0;
				do {
					*(int*) (pkt + 0xc0 + i * 4) = -1;
					*(int*) (pkt + 0x80 + i * 4) = -1;
					i++;
				} while (i < 16);
				i = 0;
				for (p = (char*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x16c);
					 (int) p < ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x6556c);
					 p += sizeof(ENTITY_RECORD)) {
					if (i >= 0x10 || i >= 6) { /* NOLINT(misc-redundant-expression) */
						break;
					}
					if (*(p - 0x164) != 0 && *(char**) p == ((char*) own)) {
						*(int*) (pkt + 0x80 + i * 4) = *(int*) (p - 0x168);
						i++;
					}
				}
				memset(pkt + 0x100, 0xff, 12);
				other = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
				m = 0;
				*(int*) (pkt + 0x10c) = *(int*) (other + 1);
				k = 0;
				p = e + 0x8c;
				do {
					if (m >= 6) {
						break;
					}
					if (*(int*) p != -1) {
						*(int*) (pkt + 0xc0 + m * 4) = *(int*) p;
						m++;
					}
					k++;
					p += 4;
				} while (k < 8);
				if (m != 0 && i != 0) {
					*(GM_CLOCK_TIMESTAMP*) (pkt + 0x18) = gm_ClockTimestampNow;
					gm_AddTime((GM_CLOCK_TIMESTAMP*) (pkt + 0x18), 0, 0x1e, 0);
					((HE_ACTION_RECORD*) e)->f_b4.s32 = cm_EnqueueStagedPacket(pkt);
					*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
					gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 0, 1);
					((HE_ACTION_RECORD*) e)->action_state = 4;
					return;
				}
				other = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
				own = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
				m = gm_TransferAndSellAssets(
					(char*) own,
					other,
					(char*) &(
						(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[((HE_ACTION_RECORD*) e)->house],
					(char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[own->slot_index.u16]
				);
				if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[own->slot_index.u16]
							.entity_state == 6 ||
					((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[own->slot_index.u16]
							.entity_state == 7) {
					io_sprintf(text, 0x1c54, own, m);
					he_MessageBoxQuickjump(
						((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[own->slot_index.u16].entity_id,
						-1,
						text,
						0,
						0x5f0,
						own->entity_id.s32,
						-1,
						0,
						0
					);
				}
				if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) e)->house]
							.entity_state == 6 ||
					((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) e)->house]
							.entity_state == 7) {
					io_sprintf(text, 0x1c55, own->slot_index.u16, own, m);
					he_PostEntityMessage(
						((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) e)->house]
							.entity_id,
						-1,
						text,
						0,
						0x5f0,
						0
					);
				}
				*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
				gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 0, 1);
				((HE_ACTION_RECORD*) e)->action_state = 1;
				return;
			}
			other = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
			m = cut_GetBuildingCombatType(other) + 0x1125;
			io_sprintf(text, 0x114b, m, own->slot_index.u16, own, m);
			he_PostEntityMessage(
				((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) e)->house]
					.entity_id,
				-1,
				text,
				0,
				0x5f0,
				0
			);
			if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[own->slot_index.u16].entity_state ==
					6 ||
				((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[own->slot_index.u16].entity_state ==
					7) {
				io_sprintf(text, 0x1c56, own);
				he_MessageBoxQuickjump(
					((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[own->slot_index.u16].entity_id,
					-1,
					text,
					0,
					0x5f0,
					own->entity_id.s32,
					-1,
					0,
					0
				);
			}
			((HE_ACTION_RECORD*) e)->action_state = -1;
			return;
		}
	case 4:
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) e)->f_b4.s32)) {
			((HE_ACTION_RECORD*) e)->f_b8 = *(int*) cm_GetCommandResult(((HE_ACTION_RECORD*) e)->f_b4.s32);
			*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 1, 0);
			((HE_ACTION_RECORD*) e)->action_state = 5;
		}
		return;
	case 5:
		if (cut_FindCutsceneById(((HE_ACTION_RECORD*) e)->f_b8)) {
			*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 5, 0);
			return;
		}
		*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 0, 1);
		((HE_ACTION_RECORD*) e)->action_state = 1;
		return;
	case -1:
		if (!(e[0x78] & 2)) {
			break;
		}
		{
			char* own;
			char* u;
			char* p;
			int i;

			own = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
			slot = gm_SetupEntityQuery(own);
			p = e + 0x8c;
			i = 8;
			do {
				if (*(int*) p != -1) {
					u = gm_LookupEntityRecordById(*(int*) p);
					if (u != 0) {
						cm_SendCancelCharacterActions(*(int*) p);
						ch_StartMovement(
							*(int*) p,
							((BUILDING_RECORD*) own)->entity_id.s32,
							*(int*) (slot + 2),
							0,
							0,
							(char*) ((int) "Razzia")
						);
						he_AssignActionSlot((struct BUILDING_RECORD*) own, 0, ((ENTITY_SLOT*) u)->entity_index.u16, 0);
					}
				}
				p += 4;
				i--;
			} while (i != 0);
			break;
		}
	default:
		return;
	}
	he_FreeHandlungsEinheit(e);
	return;
schedule_one_minute_update:
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 1, 0);
	((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
}

/* ADDRESS: GOLD 0x00546e90 */
/* ADDRESS: GOLDTL 0x0054ee10 */
/* ADDRESS: GOLDDETL 0x005352b0 */
/* ADDRESS: GOLDDE 0x00546c40 */
void he_StartDuellChallenge(char* t)
{
	int impactValue;
	int pick[16];
	int ids[32];
	char buf[0x100];
	ENTITY_SLOT* firstEntity;
	ENTITY_SLOT* secondEntity;
	int id;
	int n;
	int i;

	*(GM_CLOCK_TIMESTAMP*) (t + 0x52) = gm_ClockTimestampNow;
	((HE_ACTION_RECORD*) t)->action_state = 2;
	if ((t[0x78] & 2) == 0) {
		return;
	}
	firstEntity = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_ac.s32);
	secondEntity = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_b0);
	if (firstEntity == 0 || (firstEntity->f_1c8.s32 & 0x100) || secondEntity == 0 ||
		(secondEntity->f_1c8.s32 & 0x200)) {
		*(GM_CLOCK_TIMESTAMP*) (t + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (t + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) t)->pending_command_id = cm_SendSetHE(-1, t);
		return;
	}
	if (((HE_ACTION_RECORD*) t)->f_b4.s32 != 0) {
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (t + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) t)->due_minute = 0;
		if (secondEntity->entity_state.c == 6 || secondEntity->entity_state.c == 7) {
			io_sprintf(buf, 0x1e18, firstEntity->entity_index.u16);
			he_PostEntityMessage(secondEntity->entity_id.s32, -1, buf, 0, 0x5fb, "_NACHRICHTEN_NEU_04");
		}
		impactValue = -4;
	}
	else {
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (t + 0x52), 0x60, 0, 0);
		((HE_ACTION_RECORD*) t)->due_minute = 0;
		impactValue = -2;
		if (secondEntity->entity_state.c == 6 || secondEntity->entity_state.c == 7) {
			io_sprintf(buf, 0x1d5b, firstEntity->entity_index.u16, firstEntity->entity_index.u16);
			he_PostEntityMessage(secondEntity->entity_id.s32, -1, buf, 0, 0x5fb, "_NACHRICHTEN_HS_21");
		}
		id = -1;
		if (firstEntity->current_building.p != 0) {
			id = *(int*) (firstEntity->current_building.p + 1);
		}
		else if (secondEntity->current_building.p != 0) {
			id = *(int*) (secondEntity->current_building.p + 1);
		}
		gm_TryRecordCrime(0x16, 1, firstEntity->entity_id.s32, secondEntity->entity_id.s32, id);
		cm_RequestCopyEntityData(firstEntity->entity_id.s32, secondEntity->entity_id.s32, 0x34, 1);
		n = gs_CollectEvidenceForTarget(secondEntity->entity_id.s32, ids, firstEntity->entity_index.u16);
		gm_GenerateShuffledIndices(n < 0x10 ? n : 0x10, pick);
		for (i = 0; i < 3; i++, n--) {
			if (n == 0) {
				break;
			}
			cm_RequestClearEvidenceLink(ids[pick[i]], firstEntity->entity_id.s32, 0);
		}
		if (firstEntity->entity_state.c == 6) {
			mis_Notify((char*) firstEntity, 0xb);
		}
	}
	cm_RequestChangeBits(firstEntity->entity_id.s32, 0x1c8, 4, 0x100, 0);
	cm_RequestChangeBits(secondEntity->entity_id.s32, 0x1c8, 4, 0x200, 0);
	cm_RequestModifyHealth(firstEntity->entity_id.s32, impactValue);
}

/* ADDRESS: GOLDTL 0x0054f0c0 */
/* ADDRESS: GOLDDETL 0x00535560 */
/* ADDRESS: GOLDDE 0x00546ef0 */
void he_RunDuellChallenge(HE_DUEL_CHALLENGE_ORDER* o)
{
	char buf[0x100];
	HE_DUEL_CHALLENGE_ENTITY* a;
	HE_DUEL_CHALLENGE_ENTITY* b;

	switch (o->state) {
	case -2:
	case -1:
		if (o->flags & 2) {
			a = gm_LookupEntityRecordById(o->actor);
			if (a != 0) {
				cm_RequestChangeBits(a->id, 0x1c8, 4, 0, 0x100);
			}
			b = gm_LookupEntityRecordById(o->target);
			if (b != 0) {
				cm_RequestChangeBits(b->id, 0x1c8, 4, 0, 0x200);
			}
		}
		((void (*)(HE_DUEL_CHALLENGE_ORDER*)) he_FreeHandlungsEinheit)(o);
		break;
	case 2:
		if (o->flags & 2) {
			a = gm_LookupEntityRecordById(o->actor);
			if (a != 0) {
				cm_RequestChangeBits(a->id, 0x1c8, 4, 0, 0x100);
			}
			b = gm_LookupEntityRecordById(o->target);
			if (b != 0) {
				cm_RequestChangeBits(b->id, 0x1c8, 4, 0, 0x200);
			}
			if (a != 0 && b != 0) {
				if (o->mode == 1) {
					if (b->type == 6 || b->type == 7) {
						io_sprintf(buf, 0x1e19, a->slot);
						he_PostEntityMessage(b->id, -1, buf, 0, 0x5fb, 0);
					}
				}
				else if (o->mode == 2) {
					if (b->type == 6 || b->type == 7) {
						io_sprintf(buf, 0x1e20, a->slot);
						he_PostEntityMessage(b->id, -1, buf, 0, 0x5fb, 0);
					}
				}
				else {
					cm_RequestCopyEntityData(a->id, b->id, -0x68, 1);
					if (b->type == 6 || b->type == 7) {
						io_sprintf(buf, 0x1d5d, a->slot);
						he_PostEntityMessage(b->id, b->id, buf, 0, 0x5fb, 0);
					}
					if (a->type == 6 || a->type == 7) {
						io_sprintf(buf, 0x1d5c, b->slot);
						he_PostEntityMessage(b->id, b->id, buf, 0, 0x5fb, 0);
					}
				}
			}
			o->stamp = gm_ClockTimestampNow;
			gm_AddTime(&o->stamp, 0, 2, 0);
			o->event = ((int (*)(int, HE_DUEL_CHALLENGE_ORDER*)) cm_SendSetHE)(-1, o);
		}
		break;
	}
}

/* ADDRESS: GOLDDETL 0x005357e0 */
/* ADDRESS: GOLDDE 0x00547170 */
void he_InitDuellIntro(char* o)
{
	*(GM_CLOCK_TIMESTAMP*) (o + 0x44) = gm_ClockTimestampNow;
	*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 2, 0, 0);
}

/* ADDRESS: GOLDDETL 0x00535850 */
/* ADDRESS: GOLDDE 0x005471e0 */
void he_AcceptDuell(char* o, ENTITY_SLOT* a, ENTITY_SLOT* b)
{
	char buf[0x400];

	cm_RequestChangeBits(a->entity_id.s32, 0x1c8, 4, 0x400, 0);
	cm_RequestChangeBits(b->entity_id.s32, 0x1c8, 4, 0x400, 0);
	if (a->entity_state.c == 6 || a->entity_state.c == 7) {
		io_sprintf(buf, 0x1d83, b->entity_index.u16, o + 0x52, b->entity_index.u16);
		he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, "_DUELL_INTRO_EVENT_DUELLANTEN_HS_00");
	}
	if (b->entity_state.c == 6 || b->entity_state.c == 7) {
		io_sprintf(buf, 0x1d82, a->entity_index.u16, o + 0x52, a->entity_index.u16);
		he_PostEntityMessage(b->entity_id.s32, -1, buf, 0, 0x5fb, "_DUELL_INTRO_EVENT_DUELLANTEN_HS_00");
	}
	cm_SendSetHE(2, o);
}

/* ADDRESS: GOLD 0x00547520 */
/* ADDRESS: GOLDTL 0x0054f4a0 */
/* ADDRESS: GOLDDETL 0x00535940 */
/* ADDRESS: GOLDDE 0x005472d0 */
void he_DeclineDuell(char* action, ENTITY_SLOT* firstEntity, ENTITY_SLOT* secondEntity)
{
	HE_DUEL_DECLINE_ROW role;
	HE_DUEL_DECLINE_ROW slot;
	char buf[0x400];
	int ret;
	int textId;

	ret = 0;
	if (firstEntity->entity_state.c == 6 || firstEntity->entity_state.c == 7) {
		if (secondEntity->gender.u8 != 0) {
			textId = 0x1d69;
		}
		else {
			textId = 0x1d68;
		}
		io_sprintf(buf, 0x1d81, secondEntity->entity_index.u16, secondEntity->entity_index.u16, textId);
		he_PostEntityMessage(firstEntity->entity_id.s32, firstEntity->entity_id.s32, buf, 0, 0x5fb, 0);
		cm_RequestChangeBits(firstEntity->entity_id.s32, 0x1c8, 4, 0, 0x400);
		cm_RequestChangeBits(secondEntity->entity_id.s32, 0x1c8, 4, 0, 0x400);
	}
	if (secondEntity->office_type.u8 != 0) {
		if (amt_GetAmtByPlayer((unsigned char*) secondEntity, &role, &slot) != 0) {
			ret = role.v[1];
		}
		else {
			ret = gm_RandomMod(3) + 1;
		}
	}
	amt_ChangeGunstInKammer(
		(unsigned char*) secondEntity,
		ret,
		-9 - (int) (gm_GetEntitySkill((char*) firstEntity, 4) * 8.0f) - (gm_RandomMod(8) & 0xffff)
	);
	cm_RequestCopyEntityData(firstEntity->entity_id.s32, secondEntity->entity_id.s32, -0x14, 1);
	*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
	cm_SendSetHE(-1, action);
}

/* ADDRESS: GOLDTL 0x0054f600 */
/* ADDRESS: GOLDDETL 0x00535aa0 */
/* ADDRESS: GOLDDE 0x00547430 */
void he_RunDuellIntro(char* o)
{
	char* duel_action;
	char* first_duelist;
	char* second_duelist;
	DUELL_PERSON_SLOT s;
	int state;

	second_duelist = 0;
	first_duelist = 0;
	duel_action = (char*) he_ff_Handlung(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32);
	if (duel_action != 0) {
		second_duelist = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_b0);
		first_duelist = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_ac.s32);
	}
	state = ((HE_ACTION_RECORD*) o)->action_state;
	if (state != -1 && state != -2 && duel_action != 0 && second_duelist != 0 && first_duelist != 0) {
		switch (state) {
		case 1:
			if (gm_VergleicheDatum(&gm_ClockTimestampNow, o + 0x52) > 0) {
				he_DeclineDuell(duel_action, (void*) first_duelist, (void*) second_duelist);
				he_CloseForm(o);
				he_FreeHandlungsEinheit(o);
				return;
			}
			if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (*(int*) (o + 0x74) + 8)) {
				return;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction == -1) {
				return;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION) {
				he_AcceptDuell(duel_action, (void*) first_duelist, (void*) second_duelist);
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				he_DeclineDuell(duel_action, (void*) first_duelist, (void*) second_duelist);
			}
			he_CloseForm(o);
			he_FreeHandlungsEinheit(o);
			return;
		case 0:
			he_OpenForm(o, 0, 0, "Special\\Beleidigung", 0x5ec);
			if (*(int*) (o + 0x74) != 0) {
				if (gm_InWorldHud != 2) {
					sb_PlayByName(d3snd_SystemSampleBank, "NeueMessage_s_01", 1, 0x3f, 0x7f, 0, 0);
				}
				d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 1);
				io_Text((char*) (0x1d6c));
				d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 2);
				s.e = first_duelist;
				if (d2_BuildPersonStatusDesc(&s) != 0) {
#if defined(REBREW_GOLD)
					d2_DrawPersonTile((*(short*) (d2_CurrentWindow + 8)) / 2 - 0x28, 0, d2_CurrentWindowId, &s);
#else
					d2_DrawPersonTile((*(int*) (d2_CurrentWindow + 0xc)) / 2 - 0x28, 0, d2_CurrentWindowId, &s);
#endif
					((D2_CONTROL_TL*) d2_GuiElementTable)[s.tile].value_05c = 1;
					((D2_CONTROL_TL*) d2_GuiElementTable)[s.tile].flags_1d0 = 3;
					((D2_CONTROL_TL*) d2_GuiElementTable)[s.tile].associated_object = s.e;
				}
				d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 3);
				io_Text(
					(char*) (0x1d6b),
					(int) ((HE_ACTION_RECORD*) duel_action)->f_b4.u16,
					(int) ((ENTITY_SLOT*) first_duelist)->entity_index.u16,
					(int) *(unsigned short*) (duel_action + 0xb6),
					(int) ((ENTITY_SLOT*) first_duelist)->entity_index.u16
				);
				*(GM_CLOCK_TIMESTAMP*) (o + 0x44) = gm_ClockTimestampNow;
				*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
				gm_AddTime(o + 0x52, 2, 0, 0);
				(((HE_ACTION_RECORD*) o)->action_state)++;
				return;
			}
			break;
		default:
			return;
		}
	}
	else {
		if (*(int*) (o + 0x74) != 0) {
			he_CloseForm(o);
		}
		if (duel_action != 0) {
			*(GM_CLOCK_TIMESTAMP*) (duel_action + 0x52) = gm_ClockTimestampNow;
			cm_SendSetHE(-1, duel_action);
		}
	}
	he_FreeHandlungsEinheit(o);
}

/* ADDRESS: GOLDTL 0x0054f910 */
/* ADDRESS: GOLDDETL 0x00535db0 */
/* ADDRESS: GOLDDE 0x00547750 */
void he_StartDuellCutscene(char* action)
{
	ENTITY_SLOT* challenger;
	ENTITY_SLOT* target;
	unsigned char flags;
	int level;
	int home;
	int dmg;
	float score;
	int tmp[6];
	int tmp2[6];

	((HE_ACTION_RECORD*) action)->pending_command_id = -1;
	*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;

	gm_AddTime(action + 0x52, 0x18, 0, 0);
	flags = ((HE_ACTION_RECORD*) action)->flags.u8;
	((HE_ACTION_RECORD*) action)->due_hour.s16 = 6;
	((HE_ACTION_RECORD*) action)->due_minute = 0x1e;
	if ((flags & 2) == 0) {
		return;
	}
	challenger = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	target = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	if (challenger == 0 || target == 0) {
		if ((challenger->f_1c8.s32 & 0x400) != 0 || (target->f_1c8.s32 & 0x400) != 0) {
			*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;

			gm_AddTime(action + 0x52, 0, 2, 0);
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
			return;
		}
	}
	level = -1;
	if (challenger->current_building.s32 != 0) {
		level = *(int*) (challenger->current_building.s32 + 1);
	}
	else if (target->current_building.s32 != 0) {
		level = *(int*) (target->current_building.s32 + 1);
	}
	gm_TryRecordCrime(4, 1, challenger->entity_id.s32, target->entity_id.s32, level);
	if (target->entity_state.u8 == 6 || target->entity_state.u8 == 7) {
		goto big;
	}
	score = gm_CalcSkillDuelScore((char*) target, (char*) challenger, 3);
	score = score + gm_RandomFloat01();
	if (score >= 1.0f) {
		cm_RequestChangeBits(challenger->entity_id.s32, 0x1c8, 4, 0x400, 0);
		cm_RequestChangeBits(target->entity_id.s32, 0x1c8, 4, 0x400, 0);
		*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;

		gm_AddTime(action + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) action)->due_hour.s16 = 6;
		((HE_ACTION_RECORD*) action)->due_minute = 0x1e;
		if (challenger->entity_state.u8 == 6 || challenger->entity_state.u8 == 7) {
			char text[0x100];
			io_sprintf(text, 0x1d83, target->entity_index.u16, action + 0x52, target->entity_index.u16);
			he_PostEntityMessage(
				challenger->entity_id.s32,
				challenger->entity_id.s32,
				text,
				0,
				0x5fa,
				(char*) "_DUELL_INTRO_EVENT_DUELLANTEN_HS_00"
			);
		}
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(2, action);
		return;
	}
	level = 0;
	if (challenger->entity_state.u8 == 6 || challenger->entity_state.u8 == 7) {
		char text[0x100];
		int label;
		if (target->gender.u8 != 0) {
			label = 0x1d69;
		}
		else {
			label = 0x1d68;
		}
		io_sprintf(text, 0x1d81, target->entity_index.u16, target->entity_index.u16, label);
		he_PostEntityMessage(challenger->entity_id.s32, challenger->entity_id.s32, text, 0, 0x5fa, 0);
	}
	if (target->office_type.u8 != 0) {
		home = amt_GetAmtByPlayer((char*) target, tmp, tmp2);
		if (home != 0) {
			level = tmp[1];
		}
		else {
			level = (gm_RandomMod(3) & 0xffff) + 1;
		}
	}
	dmg = -9 - (int) (gm_GetEntitySkill((char*) challenger, 4) * 8.0f);
	dmg -= gm_RandomMod(8) & 0xffff;
	amt_ChangeGunstInKammer((char*) target, level, dmg);
	cm_RequestCopyEntityData(target->entity_id.s32, challenger->entity_id.s32, -0x14, 1);
	*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;

	gm_AddTime(action + 0x52, 0, 2, 0);
	((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
	return;
big:
	{
		int blk[0x3e];
		for (home = 0; home < 0x3e; home++) {
			blk[home] = 0;
		}
		blk[2] = target->entity_id.s32;
		blk[3] = blk[2];
		((HE_MESSAGE_HEADER*) blk)->kind.u8 = 0x46;
		*((unsigned char*) blk + 0x36) = 9;
		blk[0x16] = ((HE_ACTION_RECORD*) action)->serial;
		gm_time_GetNextEvent((char*) &blk[10], target->entity_index.u16, 6, 0, 0);
		cm_SendCopyEntityData(blk);
		*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;

		gm_AddTime(action + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) action)->due_hour.s16 = 6;
		((HE_ACTION_RECORD*) action)->due_minute = 0x1e;
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(1, action);
		cm_RequestChangeBits(challenger->entity_id.s32, 0x1c8, 4, 0x400, 0);
		cm_RequestChangeBits(target->entity_id.s32, 0x1c8, 4, 0x400, 0);
	}
}

/* ADDRESS: GOLDTL 0x0054fd60 */
/* ADDRESS: GOLDDETL 0x00536200 */
/* ADDRESS: GOLD 0x00547df0 */
/* ADDRESS: GOLDDE 0x00547ba0 */
void he_RunDuellCutscene(HE_DUEL_CUTSCENE_ORDER* o)
{
	HE_DUEL_CUTSCENE_ENTITY* a;
	HE_DUEL_CUTSCENE_ENTITY* b;

	if (o->event != -1 && cm_GetCommandStatus(o->event) == 0) {
		return;
	}
	o->event = -1;
	switch (o->state) {
	case 2:
		if ((o->flags & 2) == 0) {
			return;
		}
		a = gm_LookupEntityRecordById(o->actor);
		b = gm_LookupEntityRecordById(o->target);
		if (a != 0) {
			if (b != 0) {
				char msg[0x114];
				memset(msg, 0, sizeof(msg));
				((CM_CUTSCENE_HEADER*) msg)->cutscene_type = 4;
				((CM_CUTSCENE_HEADER*) msg)->flags = (char) 0xa2;
				((CM_CUTSCENE_PACKET_04*) msg)->building_entity_id = -1;
				((CM_CUTSCENE_HEADER*) msg)->participant_count = 2;
				((CM_CUTSCENE_PACKET_04*) msg)->sender_entity_id =
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
							 (unsigned short) gm_LocalPlayerSlot * 0x21c);
				((CM_CUTSCENE_PACKET_04*) msg)->actor_entity_id = a->id;
				((CM_CUTSCENE_PACKET_04*) msg)->target_entity_id = b->id;
				msg[0x7c] = 0;
				*(HE_DUEL_CUTSCENE_STAMP*) (msg + 0x18) = (*(HE_DUEL_CUTSCENE_STAMP*) &gm_ClockTimestampNow);
				gm_AddTime((HE_DUEL_CUTSCENE_STAMP*) (msg + 0x18), 0, 0x1e, 0);
				cm_EnqueueStagedPacket(msg);
			}
			cm_RequestChangeBits(a->id, 0x1c8, 4, 0, 0x400);
		}
		if (b != 0) {
			cm_RequestChangeBits(b->id, 0x1c8, 4, 0, 0x400);
		}
		o->stamp = (*(HE_DUEL_CUTSCENE_STAMP*) &gm_ClockTimestampNow);
		gm_AddTime(&o->stamp, 0, 2, 0);
		o->event = ((int (*)(int, HE_DUEL_CUTSCENE_ORDER*)) cm_SendSetHE)(-1, o);
		return;
	case 1:
		if ((o->flags & 2) == 0) {
			return;
		}
		a = gm_LookupEntityRecordById(o->actor);
		b = gm_LookupEntityRecordById(o->target);
		if (a != 0) {
			cm_RequestChangeBits(a->id, 0x1c8, 4, 0, 0x400);
		}
		if (b != 0) {
			cm_RequestChangeBits(b->id, 0x1c8, 4, 0, 0x400);
		}
		o->stamp = (*(HE_DUEL_CUTSCENE_STAMP*) &gm_ClockTimestampNow);
		gm_AddTime(&o->stamp, 0, 2, 0);
		o->event = ((int (*)(int, HE_DUEL_CUTSCENE_ORDER*)) cm_SendSetHE)(-1, o);
		return;
	case -1:
	case -2:
		if ((o->flags & 2) != 0) {
			a = gm_LookupEntityRecordById(o->actor);
			b = gm_LookupEntityRecordById(o->target);
			if (a != 0) {
				cm_RequestChangeBits(a->id, 0x1c8, 4, 0, 0x400);
			}
			if (b != 0) {
				cm_RequestChangeBits(b->id, 0x1c8, 4, 0, 0x400);
			}
			o->stamp = (*(HE_DUEL_CUTSCENE_STAMP*) &gm_ClockTimestampNow);
			gm_AddTime(&o->stamp, 0, 2, 0);
			o->event = ((int (*)(int, HE_DUEL_CUTSCENE_ORDER*)) cm_SendSetHE)(-1, o);
		}
		((void (*)(HE_DUEL_CUTSCENE_ORDER*)) he_FreeHandlungsEinheit)(o);
		return;
	}
#if defined(REBREW_GOLDDETL)
#undef gm_LocalPlayerSlot
#undef gm_EntityIdField
#endif
}

/* ADDRESS: GOLDDETL 0x00536540 */
/* ADDRESS: GOLDDE 0x00547ee0 */
void he_AllocRndGeselle(char* o)
{
	unsigned char* e;
	BUILDING_PROTOTYPE* t;

	e = 0;
	gm_FindById((void**) (&e), 0, 0, ((HE_ACTION_RECORD*) o)->f_b0);
	if (e == 0) {
		he_FreeHandlungsEinheit(o);
	}
	t = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*e];
	((HE_ACTION_RECORD*) o)->f_bc = cm_RequestAssignWorker(e, 0, t->role_22f, 0);
	*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 0, 6, 0);
}

/* ADDRESS: GOLDDETL 0x005365f0 */
/* ADDRESS: GOLDDE 0x00547f90 */
void he_RunRandomGeselle(char* action)
{
	int target_id;
	int caller_id;
	char buf[0x200];
	char* journeyman;
	int role_str;

	caller_id = 0;
	target_id = 0;
	*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (action + 0x52), 0, 4, 0);
	gm_FindById((void**) (&target_id), 0, 0, ((HE_ACTION_RECORD*) action)->f_b0);
	gm_FindById(0, 0, (void**) (&caller_id), ((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (((HE_ACTION_RECORD*) action)->action_state == -2 || target_id == 0) {
		he_FreeHandlungsEinheit(action);
	}
	if (((HE_ACTION_RECORD*) action)->action_state == 0 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) action)->f_bc) != 0) {
		journeyman = cm_GetCommandResult(((HE_ACTION_RECORD*) action)->f_bc);
		if (journeyman != 0) {
			role_str = (journeyman[9] != 0 ? 0x230 : 0x20d) + *(unsigned char*) (journeyman + 0x165);
			ch_StartMovement(
				*(int*) (journeyman + 4),
				((HE_ACTION_RECORD*) action)->f_b0,
				((HE_ACTION_RECORD*) action)->f_b4.s32,
				0,
				0,
				"RndGeselle"
			);
			io_sprintf(buf, *(unsigned short*) (action + 0xb8), *(unsigned short*) journeyman, role_str, target_id);
			he_MessageBoxQuickjump(
				((HE_ACTION_RECORD*) action)->f_ac.s32,
				((HE_ACTION_RECORD*) action)->f_ac.s32,
				buf,
				0,
				0x5ec,
				((HE_ACTION_RECORD*) action)->f_b0,
				((HE_ACTION_RECORD*) action)->f_b4.s32,
				0,
				"_NACHRICHTEN_HS_00"
			);
		}
		he_FreeHandlungsEinheit(action);
	}
}

/* ADDRESS: GOLDDETL 0x00536770 */
/* ADDRESS: GOLDDE 0x00548110 */
void he_AllocFurchtEinfloessen(char* u)
{
	char text[0x400];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;

	((HE_ACTION_RECORD*) u)->pending_command_id = -1;
	if (u[0x78] & 4) {
		return;
	}
	*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0x18, 0, 0);
	if (u[0x78] & 2) {
		b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_b0);
		a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (a == 0 || b == 0) {
			*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
			cm_SendSetHE(-1, u);
			return;
		}
		if (b->entity_state.c == 6 || b->entity_state.c == 7) {
			io_sprintf(text, 0x1d64, a->entity_index.u16, (GM_CLOCK_TIMESTAMP*) (u + 0x52), a->entity_index.u16);
			he_PostEntityMessage(b->entity_id.s32, -1, text, 0, 0x5fb, "_NACHRICHTEN_HS_20");
		}
	}
	cm_SendSetHE(0, u);
}

/* ADDRESS: GOLDDETL 0x00536890 */
/* ADDRESS: GOLDDE 0x00548230 */
void he_HandleAction0x4b(char* u)
{
	if (((HE_ACTION_RECORD*) u)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) u)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		if (u[0x78] & 2) {
			*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
		}
		break;
	case -2:
	case -1:
		he_FreeHandlungsEinheit(u);
		break;
	}
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00550480 */
void he_StartRaubritter(char* p)
{
	char* q;

	q = p + 0x52;
	*(GM_CLOCK_TIMESTAMP*) q = *(GM_CLOCK_TIMESTAMP*) &gm_ClockTimestampNow;
	gm_AddTime(q, 0x18, 0, 0);
}

#endif
#if defined(REBREW_GOLDDE)
/* ADDRESS: GOLDDE 0x005482c0 */
void he_InitAction0x56(char* u)
{
	*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0x18, 0, 0);
}
#endif

/* ADDRESS: GOLD 0x00548510 */
/* ADDRESS: GOLDTL 0x005504c0 */
/* ADDRESS: GOLDDETL 0x00536920 */
/* ADDRESS: GOLDDE 0x00548300 */
unsigned char he_StepActionTimer(HE_TIMER_ACTION* a)
{
	int v;

	v = a->f70;
	if (v == -2 || (v == 0 && a->b_ac <= 0)) {
		return ((int (*)(int)) he_FreeHandlungsEinheit)((int) a);
	}
	if (v == 0) {
		return --a->b_ac;
	}
	return v;
}

/* ADDRESS: GOLDDETL 0x00536950 */
/* ADDRESS: GOLDDE 0x00548330 */
void he_InitAction0x52(char* e)
{
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	*(int*) (e + 0xb0) = *(int*) (e + 0xac) + 1;
	gm_AddTime(e + 0x52, 0x18, 0, 0);
}

/* ADDRESS: GOLDDETL 0x005369a0 */
/* ADDRESS: GOLDDE 0x00548380 */
int he_RunAction0x52(int* action)
{
	int v;

	v = ((HE_ACTION_RECORD*) action)->action_state;
	if (v == -2 || v == 0) {
		return ((int (*)(int*)) he_FreeHandlungsEinheit)(action);
	}
	return v;
}

/* ADDRESS: GOLDDETL 0x005369c0 */
/* ADDRESS: GOLDDE 0x005483a0 */
void he_InitEvent053(char* e)
{
	*(int*) (e + 0xb0) = -1;
	*(Rec14*) (e + 0x52) = *(Rec14*) (e + 0x44);
	*(short*) (e + 0x56) += gm_RandomMod(4) + 2;
	*(int*) (e + 0x70) = 0;
}

/* ADDRESS: GOLDTL 0x005505b0 */
/* ADDRESS: GOLD 0x00548600 */
/* ADDRESS: GOLDDETL 0x00536a10 */
/* ADDRESS: GOLDDE 0x005483f0 */
void he_RunEvent053(int a)
{
#if defined(REBREW_GOLDDETL)
#define gm_CityDisplayNames ((char*) ((char*) gm_TownBaseBlock.gm_TownTable + 0x20))
#endif
	char buf[0x800];
	char msg[0x200];

	char* p;
	char* q;
	int id;
	int found;
	int n;
	HE_FAVOR_FILTER f;

	if (((HE_ACTION_RECORD*) a)->action_state == -2) {
		he_FreeHandlungsEinheit((void*) a);
		return;
	}
	io_sprintf(
		buf,
		0x10c2,
		((char*) gm_TownBaseBlock.gm_TownTable + 0x20) + gm_ActiveTownIndex * 0x2f4,
		(gm_RandomMod(3) & 0xffff) + 0x10c4
	);
	f.mask = 0x400080;
	f.b = 0;
	id = 0;
	q = ((char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)));
	do {
		p = q - 2;
		if (*(unsigned short*) p != 0xffff && *(unsigned char*) (p + 8) >= 2 && (p[2] == 6 || p[2] == 7 || p[2] == 5)) {
			if (((int (*)(unsigned short*, int, HE_FAVOR_FILTER, int, float, int*))
					 amt_SelectBuilding)((unsigned short*) p, 4, f, 0, 100.0f, &found)) {
				gm_FindById((void**) &id, 0, 0, found);
			}
			if (p[2] == 6 || p[2] == 7) {
				he_PostEntityMessage(*(int*) (p + 4), -1, buf, 0x20, 0x601, 0);
			}
			if (id != 0) {
				n = (int) (gm_CalcPersonWealth(*(unsigned short*) p) * 0.01f) * ((gm_RandomMod(4) & 0xffff) + 2);
				cm_RequestTransferCurrencyNoKill(*(int*) (p + 4), -1, gm_ActiveTownIndex, n);
				if (p[2] == 6 || p[2] == 7) {
					io_sprintf(msg, 0x10c3, id, n);
					he_PostEntityMessage(*(int*) (p + 4), -1, msg, 0, 0x5ff, 0);
				}
			}
		}
		q += 0x21c;
		id = 0;
	} while ((int) q < ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x65402));
	he_FreeHandlungsEinheit((void*) a);
#if defined(REBREW_GOLDDETL)
#undef gm_ActiveTownIndex
#undef gm_CityDisplayNames
#endif
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00550770 */
void he_StartMeisterpruefungPrompt(char* object)
{
	*(HE_TIMESTAMP_14*) (object + 0x52) = *(HE_TIMESTAMP_14*) (object + 0x44);
}

#endif
/* ADDRESS: GOLDDETL 0x00536bd0 */
/* ADDRESS: GOLD 0x005487c0 */
/* ADDRESS: GOLDDE 0x005485b0 */
void he_RunMeisterpruefungPrompt(char* u)
{
	int v;

	if (((HE_ACTION_RECORD*) u)->action_state != -1 && ((HE_ACTION_RECORD*) u)->action_state != -2) {
		if (gm_VergleicheDatum(&gm_ClockTimestampNow, u + 0x44) == -1) {
			return;
		}
		switch (((HE_ACTION_RECORD*) u)->action_state) {
		case 0:
			v = (gm_CalcPersonWealth(((HE_ACTION_RECORD*) u)->house) * 0.03f);
			if (*(char**) (u + 0x74) == 0) {
				he_OpenForm(u, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
			}
			d2_SetForm(*(int*) (*(char**) (u + 0x74) + 8), 0);
			io_Text((char*) ((int) str_dollar_C));
			io_Text((char*) (0x10b1), ((HE_ACTION_RECORD*) u)->house, v);
			((HE_ACTION_RECORD*) u)->action_state = 1;
			break;
		case 1:
			if (*(char**) (u + 0x74) == 0) {
				((HE_ACTION_RECORD*) u)->action_state = 0;
				return;
			}
			if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (*(char**) (u + 0x74) + 8) ||
				d2_MouseInputTables.d2_DialogButtonAction == -1) {
				return;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION) {
				cm_RequestMoveCredits(
					*(int*) (gm_CityEntity + 4),
					(
						(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[((HE_ACTION_RECORD*) u)->house]
						.entity_id,
					gm_ActiveTownIndex,
					(gm_CalcPersonWealth(((HE_ACTION_RECORD*) u)->house) * 0.03f)
				);
				gm_AdjustOfficeHoldersFavor(((HE_ACTION_RECORD*) u)->house, 8);
				he_CloseForm(u);
				he_FreeHandlungsEinheit(u);
				return;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				gm_AdjustOfficeHoldersFavor(((HE_ACTION_RECORD*) u)->house, -6);
				he_CloseForm(u);
				he_FreeHandlungsEinheit(u);
			}
			break;
		}
	}
	else {
		if (*(char**) (u + 0x74) != 0) {
			he_CloseForm(u);
		}
		he_FreeHandlungsEinheit(u);
	}
}

/* ADDRESS: GOLDDETL 0x00536d70 */
/* ADDRESS: GOLDDE 0x00548750 */
void he_InitMeisterpruefDialog(char* e)
{
	*(Rec14*) (e + 0x52) = *(Rec14*) (e + 0x44);
	gm_AddTime(e + 0x52, 3, 0, 0);
}

/* ADDRESS: GOLDDETL 0x00536db0 */
/* ADDRESS: GOLDDE 0x00548790 */
void he_RunMeisterpruefungExam(char* u)
{
	int t;
	struct msg_he_RunMeisterpruefungExam m;
	int v;

	if (((HE_ACTION_RECORD*) u)->action_state == -1 || ((HE_ACTION_RECORD*) u)->action_state == -2) {
		if (*(char**) (u + 0x74) != 0) {
			he_CloseForm(u);
		}
		he_FreeHandlungsEinheit(u);
		return;
	}
	if (gm_VergleicheDatum(&gm_ClockTimestampNow, (GM_CLOCK_TIMESTAMP*) (u + 0x44)) == -1) {
		return;
	}
	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		t = gm_CalcPersonWealth(((HE_ACTION_RECORD*) u)->house);
		v = (t * 0.05f);
		((HE_ACTION_RECORD*) u)->f_b0 = v;
		if (*(char**) (u + 0x74) == 0) {
			he_OpenForm(u, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
		}
		if (*(char**) (u + 0x74) == 0) {
			he_FreeHandlungsEinheit(u);
			return;
		}
		d2_SetForm(*(int*) (*(char**) (u + 0x74) + 8), 0);
		io_Text((char*) ((int) "$C"));
		io_Text((char*) (0x10b4), ((HE_ACTION_RECORD*) u)->house, v);
		((HE_ACTION_RECORD*) u)->action_state = 1;
		break;
	case 1:
		if (gm_VergleicheDatum(&gm_ClockTimestampNow, (GM_CLOCK_TIMESTAMP*) (u + 0x52)) > 0) {
			he_CloseForm(u);
			he_FreeHandlungsEinheit(u);
			return;
		}
		if (*(char**) (u + 0x74) == 0) {
			((HE_ACTION_RECORD*) u)->action_state = 0;
			return;
		}
		if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (*(char**) (u + 0x74) + 8) ||
			d2_MouseInputTables.d2_DialogButtonAction == -1) {
			return;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION) {
			memset(&m, 0, sizeof(m));
			v = ((HE_ACTION_RECORD*) u)->f_b0;
			cm_RequestTransferCurrencyNoKill(
				((ENTITY_RECORD*) gm_CityEntity)->entity_id,
				((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house]
					.entity_id,
				gm_ActiveTownIndex,
				v
			);
			m.kind = 0x56;
			m.target = -1;
			m.code = 0x11;
			m.who = 4;
			m.other = v;
			m.owner = ((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house]
						  .entity_id;
			cm_SendCopyEntityData(&m);
			he_CloseForm(u);
			he_FreeHandlungsEinheit(u);
			return;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
			he_CloseForm(u);
			he_FreeHandlungsEinheit(u);
			return;
		}
		break;
	}
}

#if !defined(REBREW_GOLDDE)
/* ADDRESS: GOLDDETL 0x00536fd0 */
void he_InitAction0x56(char* u)
{
	*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0x18, 0, 0);
}
#endif

/* ADDRESS: GOLDTL 0x00550be0 */
/* ADDRESS: GOLDDETL 0x00537010 */
/* ADDRESS: GOLDDE 0x005489b0 */
/* ADDRESS: GOLD 0x00548c00 */
void he_RunGambleBet(char* entity)
{
	char buf[0x418];

	if (((HE_ACTION_RECORD*) entity)->action_state == -2) {
		goto done;
	}
	if (((HE_ACTION_RECORD*) entity)->action_state != 0) {
		return;
	}
	if (((HE_ACTION_RECORD*) entity)->f_ac.u8[0] > 0) {
		((HE_ACTION_RECORD*) entity)->f_ac.u8[0] = ((HE_ACTION_RECORD*) entity)->f_ac.u8[0] - 1;
		return;
	}
	if ((double) (gm_RandomMod(0x100) & 0xffff) <
		(double) (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) entity)->house]
					  .unk_07c[4]) *
				0.5 +
			64.0) {

		io_sprintf(buf, 0x10b5, *(unsigned int*) (entity + 0xb0) * 2);
		he_PostEntityMessage(
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) entity)->house]
				.entity_id,
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) entity)->house]
				.entity_id,
			buf,
			0,
			0x5ff,
			0
		);
		cm_RequestMoveCredits(
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) entity)->house]
				.entity_id,
			-1,
			gm_ActiveTownIndex,
			*(unsigned int*) (entity + 0xb0) * 2
		);
	}
	else {
		io_sprintf(buf, 0x10b6, (int) (*(unsigned int*) (entity + 0xb0) * 0.5f));
		he_PostEntityMessage(
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) entity)->house]
				.entity_id,
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) entity)->house]
				.entity_id,
			buf,
			0,
			0x5ff,
			0
		);
		cm_RequestMoveCredits(
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) entity)->house]
				.entity_id,
			-1,
			gm_ActiveTownIndex,
			(*(unsigned int*) (entity + 0xb0) * 0.5f)
		);
	}
done:
	he_FreeHandlungsEinheit(entity);
}

/* ADDRESS: GOLDDE 0x00548b70 */
void he_AllocSellObjekt(void* record)
{
	*(S14b*) ((char*) record + 0x52) = *(S14b*) ((char*) record + 0x44);
	if ((short) gm_RandomMod(2) != 0) {
		he_FreeHandlungsEinheit(record);
	}
}
/* ADDRESS: GOLDDETL 0x005371d0 */
/* ADDRESS: GOLDDE 0x00548bb0 */
void cm_RequestSellObjekt(char* e)
{
	int v;
	int amt;
	unsigned char* list[16];
	char msg[0x418];
	char dbg[0x400];
	unsigned char* c;
	unsigned char* sel;
	char* r;
	char* q;
	int n;
	struct BUILDING_PROTOTYPE* p;

	n = 0;
	amt = 0;
	if (((HE_ACTION_RECORD*) e)->action_state != -2) {
		if (((HE_ACTION_RECORD*) e)->action_state != 0) {
			return;
		}
		c = gm_StartFilteredEntitySearch(1, 4, ((HE_ACTION_RECORD*) e)->house);
		if (c != 0) {
			for (; c != 0; c = gm_FindNextFilteredEntity()) {
				if (n >= 16) {
					break;
				}
				p = &((struct BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*c];
				if (gm_GetBuildingTypeCategory(*c) == 1 || p->category == 9) {
					list[n++] = c;
				}
			}
			if (n != 0) {
				sel = list[gm_RandomMod(n)];
				if (sel != 0) {
					r = gm_ff_Objekt(*(int*) (sel + 0x5d), 2, 6, 0, 0x2a);
					if (r == 0) {
						r = gm_ff_Objekt(*(int*) (sel + 0x5d), 2, 6, (int) r, 0x116);
					}
					if (r != 0) {
						for (q = ((char* (*)()) gm_ff_Objekt)(((OBJECT_INSTANCE*) r)->children, 1, 5); q != 0;
							 q = gm_fn_Objekt()) {
							v = gm_GetMsgField(r, q);
							v = (v * 0.25f);
							if (v < 1) {
								v = 1;
							}
							sprintf(
								dbg,
								"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
								-1,
								((OBJECT_INSTANCE*) r)->entity_id.s32,
								((OBJECT_INSTANCE*) q)->type.u16,
								v,
								gm_ActiveTownIndex,
								0
							);
							cm_SendSellObjekt(
								-1,
								((OBJECT_INSTANCE*) r)->entity_id.s32,
								((OBJECT_INSTANCE*) q)->type.u16,
								v,
								gm_ActiveTownIndex,
								0
							);
							amt = (gm_GetSeasonPrice(((OBJECT_INSTANCE*) q)->type.u16, gm_ActiveTownIndex) * v + amt);
						}
					}
				}
				if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) e)->house]
							.entity_state == 6 &&
					amt != 0) {
					io_sprintf(msg, 0x10b7, sel, amt);
					he_MessageBoxQuickjump(
						((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) e)->house]
							.entity_id,
						((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) e)->house]
							.entity_id,
						msg,
						0,
						0x5ec,
						*(int*) (sel + 1),
						-1,
						0,
						0
					);
				}
			}
		}
	}
	he_FreeHandlungsEinheit(e);
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00551010 */
/* ADDRESS: GOLDDETL 0x00537400 */
void he_AllocBuildingDamageEvent(char* u)
{
	*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = *(GM_CLOCK_TIMESTAMP*) (u + 0x44);
	if ((unsigned short) gm_RandomMod(2) != 0) {
		((void (*)(struct unit*)) he_FreeHandlungsEinheit)((struct unit*) u);
	}
}

#endif
/* ADDRESS: GOLDDETL 0x00537440 */
/* ADDRESS: GOLDDE 0x00548de0 */
/* ADDRESS: GOLD 0x00549030 */
void he_RunBuildingDamageEvent(char* u)
{
	unsigned char* cand[16];
	char text[0x418];
	unsigned char* e;
	int n;

	n = 0;
	if (((HE_ACTION_RECORD*) u)->action_state != -2) {
		if (((HE_ACTION_RECORD*) u)->action_state != 0) {
			return;
		}
		for (e = gm_StartFilteredEntitySearch(1, 4, ((HE_ACTION_RECORD*) u)->house); e != 0 && n < 16;
			 e = gm_FindNextFilteredEntity()) {
			if (gm_GetBuildingTypeCategory(*e) == 6) {
				cand[n++] = e;
			}
		}
		if (n != 0) {
			e = cand[gm_RandomMod(n)];
			if (e != 0) {
				gm_ChangeGebaeudeZustand(e, -0x32);
			}
			if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house]
					.entity_state == 6) {
				io_sprintf(text, 0x10b8, e);
				he_MessageBoxQuickjump(
					((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house]
						.entity_id,
					((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house]
						.entity_id,
					text,
					0,
					0x5ec,
					*(int*) (e + 1),
					-1,
					0,
					0
				);
			}
		}
	}
	he_FreeHandlungsEinheit(u);
}

/* ADDRESS: GOLD 0x00549140 */
/* ADDRESS: GOLDTL 0x00551160 */
/* ADDRESS: GOLDDETL 0x00537550 */
/* ADDRESS: GOLDDE 0x00548ef0 */
void he_ScheduleDelayedAction(char* o)
{
	*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 0x60, 0, 0);
}

/* ADDRESS: GOLD 0x00549180 */
/* ADDRESS: GOLDTL 0x005511a0 */
/* ADDRESS: GOLDDETL 0x00537590 */
/* ADDRESS: GOLDDE 0x00548f30 */
void he_RunAction0x5a(char* action)
{
	int state;

	state = ((HE_ACTION_RECORD*) action)->action_state;
	if (state >= -2) {
		if (state >= 0) {
			if (state == 0) {
				if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) != 0) {
					*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
					gm_AddTime((unsigned int*) (action + 0x52), 0, 2, 0);
					((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
				}
			}
		}
		else {
			he_FreeHandlungsEinheit(action);
		}
	}
}

#if !defined(REBREW_GOLDDE)
/* ADDRESS: GOLD 0x005491f0 */
/* ADDRESS: GOLDDETL 0x00537600 */
void he_StartPeriodicStipend(char* u)
{
	*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 5, 0);
}
#endif

/* ADDRESS: GOLD 0x00549230 */
/* ADDRESS: GOLDTL 0x00551250 */
/* ADDRESS: GOLDDETL 0x00537640 */
/* ADDRESS: GOLDDE 0x00548fa0 */
void he_RunPeriodicStipend(char* u)
{
	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		cm_RequestMoveCredits(
			-1,
			((int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))[((HE_ACTION_RECORD*) u)->house * 135],
			gm_ActiveTownIndex,
			((HE_ACTION_RECORD*) u)->f_ac.s32
		);
		if (--((HE_ACTION_RECORD*) u)->f_b0 == 0) {
			he_FreeHandlungsEinheit(u);
			return;
		}
		*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(u + 0x52, 0x18, 0, 0);
		break;
	case -1:
	case -2:
		he_FreeHandlungsEinheit(u);
		break;
	}
}

#if defined(REBREW_GOLDDE)
/* ADDRESS: GOLDDE 0x00549040 */
void he_StartPeriodicStipend(char* u)
{
	*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 5, 0);
}
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005512f0 */
void he_StartPeriodicApDrain(char* action)
{
	*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
	gm_AddTime(action + 0x52, 0, 5, 0);
}

#endif
/* ADDRESS: GOLD 0x005492d0 */
/* ADDRESS: GOLDTL 0x00551330 */
/* ADDRESS: GOLDDETL 0x005376e0 */
/* ADDRESS: GOLDDE 0x00549080 */
void he_RunPeriodicApDrain(char* e)
{
	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case -2:
	case -1:
		he_FreeHandlungsEinheit(e);
		break;
	case 0:
		he_RegisterApEvent(
			((HE_ACTION_RECORD*) e)->house,
			txt_TextTable.txt_TextEntries[8400],
			-((HE_ACTION_RECORD*) e)->f_ac.s32,
			0
		);
		if (--((HE_ACTION_RECORD*) e)->f_b0 == 0) {
			he_FreeHandlungsEinheit(e);
			break;
		}
		*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0x18, 0, 0);
		break;
	}
}

/* ADDRESS: GOLD 0x00549360 */
/* ADDRESS: GOLDTL 0x005513c0 */
/* ADDRESS: GOLDDETL 0x00537770 */
/* ADDRESS: GOLDDE 0x00549110 */
void he_InitAction0x5d(char* e)
{
	*(int*) (e + 0x70) = 0;
	*(int*) (e + 0xac) = 0;
}

/* ADDRESS: GOLD 0x00549370 */
/* ADDRESS: GOLDDE 0x00549120 */
/* ADDRESS: GOLDTL 0x005513d0 */
/* ADDRESS: GOLDDETL 0x00537780 */
void he_RunNachwuchs(char* action)
{
	register int state;
	ENTITY_SLOT* rec;
	int* ids;
	volatile int birth_location_id;
	int count;
	int i;
	ENTITY_SLOT* entry;
	register float f;
	double factor;
	float threshold;
	int rec_id;

	entry = ((ENTITY_SLOT*) &(
		(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
	)[((HE_ACTION_RECORD*) action)->house]);
	birth_location_id = -1;
	rec = gm_LookupEntityRecordById(entry->spouse_entity_id);
	/* NOLINTNEXTLINE(bugprone-branch-clone): the native code tests the two records apart. */
	if (rec == 0 || rec->health.c == 0) {
		goto tail;
	}
	else if (entry->health.c == 0) {
		goto tail;
	}
	state = ((HE_ACTION_RECORD*) action)->action_state;
	if (state == -2) {
		goto tail;
	}
	if (state != 0) {
		if (state != 1) {
			return;
		}
		if (*(float*) (action + 0xac) >= 3.0) {
			if (entry->entity_state.c == 6) {
				volatile char msg[0x114];

				rec_id = rec->entity_id.s32;
				memset((char*) msg, 0, sizeof(msg));
				((CM_CUTSCENE_PACKET_07*) msg)->sender_entity_id = entry->entity_id.s32;
				((CM_CUTSCENE_PACKET_07*) msg)->actor_entity_id = entry->entity_id.s32;
				((CM_CUTSCENE_PACKET_07*) msg)->target_entity_id = rec_id;
				((CM_CUTSCENE_HEADER*) msg)->cutscene_type = 7;
				((CM_CUTSCENE_HEADER*) msg)->flags = 0x20;
				((CM_CUTSCENE_PACKET_07*) msg)->building_entity_id = -1;
				((CM_CUTSCENE_HEADER*) msg)->participant_count = 2;
				*(GM_CLOCK_TIMESTAMP*) (msg + 0x18) = gm_ClockTimestampNow;
				gm_AddTime((char*) msg + 0x18, 0, 0x1e, 0);
				cm_EnqueueStagedPacket((char*) msg);
			}
			*(float*) (action + 0xac) = 0;
			if (entry->current_building.s32 != 0) {
				birth_location_id = *(int*) (entry->current_building.s32 + 1);
			}
			if (entry->gender.c == 0) {
				cm_RequestAllocSpieler(8, entry->entity_id.s32, rec->entity_id.s32, 0, birth_location_id, 0, 0, 2);
			}
			else {
				cm_RequestAllocSpieler(8, rec->entity_id.s32, entry->entity_id.s32, 0, birth_location_id, 0, 0, 2);
			}
			((HE_ACTION_RECORD*) action)->action_state = 0;
			((HE_ACTION_RECORD*) action)->due_year += (gm_RandomMod(8) & 0xffff) + 1;
			return;
		}
		((HE_ACTION_RECORD*) action)->due_year += 1;
		*(float*) (action + 0xac) = *(float*) (action + 0xac) + 1.0;
		return;
	}
	count ^= count;
	ids = (int*) (((char*) entry) + 0x68);
	for (i = 5; i > 0; i--, ids++) {
		if (*ids != -1 && gm_LookupEntityRecordById(*ids) != 0) {
			count++;
		}
	}
	if (count != 5) {
		factor = 0.2f * (5.0f - (float) count);
		f = (factor * factor);
		threshold = (f * *(float*) (action + 0xac));
		if ((1.0f - f) + gm_RandomFloat01() < threshold) {
			((HE_ACTION_RECORD*) action)->action_state = 1;
			((HE_ACTION_RECORD*) action)->due_year += 1;
			*(float*) (action + 0xac) = 0;
			return;
		}
		*(float*) (action + 0xac) = f * 0.1 + *(float*) (action + 0xac);
		return;
	}
tail:
	he_FreeHandlungsEinheit(action);
}

/* ADDRESS: GOLDTL 0x00551650 */
/* ADDRESS: GOLDDETL 0x00537a00 */
/* ADDRESS: GOLDDE 0x005493a0 */
/* ADDRESS: GOLD 0x005495f0 */
void he_AllocBerufsausbildung(char* e)
{
	int entry;

	entry = (int) ((struct unit * (*)(int, ...))
					   he_ff_Handlung)(2, 0, 0x5e, 2, (unsigned int) ((HE_ACTION_RECORD*) e)->house);
	while (entry != 0) {
		if (entry != (int) e) {
			*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, (unsigned char*) e);
			return;
		}
		entry = (int) he_fn_Handlung();
	}
	((HE_ACTION_RECORD*) e)->action_state = 0;
	e[0xb8] = 0;
	((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, (unsigned char*) e);
}

/* ADDRESS: GOLD 0x00549680 */
/* ADDRESS: GOLDTL 0x005516e0 */
/* ADDRESS: GOLDDETL 0x00537a90 */
/* ADDRESS: GOLDDE 0x00549430 */
void he_RunBerufsausbildung(char* t)
{
	char c;
	int a;
	int b;
	char buf[0x100];
	ENTITY_RECORD* e;
	ENTITY_SLOT* p;
	int h;

	if (((HE_ACTION_RECORD*) t)->action_state == -2 || ((HE_ACTION_RECORD*) t)->action_state == -1) {
		he_FreeHandlungsEinheit(t);
		return;
	}
	if (t[0x78] & 4) {
		return;
	}
	if (((HE_ACTION_RECORD*) t)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) t)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) t)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) t)->action_state) {
	case 1:
		e = ((ENTITY_RECORD*) &(
			(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
		)[((HE_ACTION_RECORD*) t)->house]);
		gm_GetJobTrainingAttributes(gm_MapEntityStatRange(*(unsigned char*) (t + 0xb0)), &a, &b);
		cm_BeginPacketFieldDelta((char*) e, e->entity_id);
		c = gm_RandomMod(0x10) + 0x10;
		cm_AppendPacketFieldValue(1, 1, a + 0x80, &c);
		c = gm_RandomMod(0x10) + 0x10;
		cm_AppendPacketFieldValue(1, 1, b + 0x80, &c);
		cm_RequestChangeAttribute();
		((void (*)(int, int)) cm_RequestSetEntityLevel)(e->entity_id, *(unsigned char*) (t + 0xb0));
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_ac.s32);
		if (p == 0) {
			*(GM_CLOCK_TIMESTAMP*) (t + 0x52) = gm_ClockTimestampNow;
			cm_SendSetHE(-1, t);
			return;
		}
		io_sprintf(buf, 0x1a9c, e->entity_index, (e->gender ? 0x18f : 0x130) + *(unsigned char*) (t + 0xb0));
		h = p->entity_id.s32;
		he_PostEntityMessage(h, h, buf, 0, 0x5f4, 0);
		*(GM_CLOCK_TIMESTAMP*) (t + 0x52) = gm_ClockTimestampNow;
		cm_SendSetHE(-1, t);
		return;
	case 0:
		e = ((ENTITY_RECORD*) &(
			(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
		)[((HE_ACTION_RECORD*) t)->house]);
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_ac.s32);
		if (p == 0) {
			*(GM_CLOCK_TIMESTAMP*) (t + 0x52) = gm_ClockTimestampNow;
			cm_SendSetHE(-1, t);
			return;
		}
		io_sprintf(buf, 0x1a9b, e->entity_index);
		t[0xb8]++;
		((HE_ACTION_RECORD*) t)->due_hour.s16 += 0x18;
		((int (*)(int, char*)) cm_SendSetHE)((unsigned char) t[0xb8] >= 3, t);
		he_RegisterApEvent(p->entity_index.u16, buf, 0, -((HE_ACTION_RECORD*) t)->f_b4.s32);
		return;
	}
}

/* ADDRESS: GOLDDETL 0x00537d50 */
/* ADDRESS: GOLDDE 0x005496f0 */
void he_AllocUni(char* action)
{
	char* existing;

	for (existing =
			 ((char* (*)(int, int, int, ...)) he_ff_Handlung)(2, 0, 0x5f, 2, ((HE_ACTION_RECORD*) action)->house);
		 existing != 0;
		 existing = he_fn_Handlung()) {
		if (existing != action) {
			*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
			return;
		}
	}
	((HE_ACTION_RECORD*) action)->action_state = 0;
	action[0xba] = 0;
}

/* ADDRESS: GOLD 0x005499c0 */
/* ADDRESS: GOLDDETL 0x00537dd0 */
/* ADDRESS: GOLDDE 0x00549770 */
void he_RunUni(char* t)
{
	char buf[0x100];
	ENTITY_RECORD* e;
	ENTITY_SLOT* p;
	ENTITY_TABLE_ENTRY* q;

	if (((HE_ACTION_RECORD*) t)->action_state == -2 || ((HE_ACTION_RECORD*) t)->action_state == -1) {
		he_FreeHandlungsEinheit(t);
		return;
	}
	if (t[0x78] & 4) {
		return;
	}
	if (((HE_ACTION_RECORD*) t)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) t)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) t)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) t)->action_state) {
	case 0:
		e = ((ENTITY_RECORD*) &(
			(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
		)[((HE_ACTION_RECORD*) t)->house]);
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_ac.s32);
		if (p == 0) {
			*(GM_CLOCK_TIMESTAMP*) (t + 0x52) = gm_ClockTimestampNow;
			cm_SendSetHE(-1, t);
			return;
		}
		_ob_TalentObjekt((unsigned char*) e, *(unsigned char*) (t + 0xb8));
		_ob_TalentObjekt((unsigned char*) e, *(unsigned char*) (t + 0xb9));
		io_sprintf(buf, 0x1a9e, e->entity_index);
		((HE_ACTION_RECORD*) t)->action_state = (unsigned char) (++t[0xba]) >= 5;
		((HE_ACTION_RECORD*) t)->due_hour.s16 += 0x18;
		he_RegisterApEvent(p->entity_index.u16, buf, 0, -((HE_ACTION_RECORD*) t)->f_b4.s32);
		return;
	case 1:
		e = ((ENTITY_RECORD*) &(
			(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
		)[((HE_ACTION_RECORD*) t)->house]);
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_ac.s32);
		if (p == 0) {
			*(GM_CLOCK_TIMESTAMP*) (t + 0x52) = gm_ClockTimestampNow;
			cm_SendSetHE(-1, t);
			return;
		}
		io_sprintf(buf, 0x1a9f, e->entity_index);
		he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, 0, 0x5f4, 0);
		q = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (p));
		if (q != 0) {
			(q->f_64)++;
		}
		*(GM_CLOCK_TIMESTAMP*) (t + 0x52) = gm_ClockTimestampNow;
		cm_SendSetHE(-1, t);
		return;
	}
}

#if defined(REBREW_GOLD)
#define he_ff_Handlung ((HE_ACTION_he_AllocTalentBoost * (*)(int, ...)) he_ff_Handlung)
#define he_fn_Handlung ((HE_ACTION_he_AllocTalentBoost * (*)(void) ) he_fn_Handlung)
#define gm_AddTime ((void (*)(Time*, int, int, int)) gm_AddTime)
/* ADDRESS: GOLD 0x00549bc0 */
/* ADDRESS: GOLDDE 0x00549970 */
void he_AllocTalentSpieler(HE_ACTION_he_AllocTalentBoost* obj)
{
	HE_ACTION_he_AllocTalentBoost* otherAction;
	unsigned int idx;
	unsigned char type;
	unsigned char shade;
	unsigned char tilt;
	int t;

	idx = *(unsigned short*) ((unsigned char*) obj + 8);
	type = *(unsigned char*) ((unsigned char*) obj + 0xae);
	shade = ((unsigned char*) spiel_ActorSlots.gm_EntitySlotTable + 0x80)[type + idx * 0x21c];
	if (252.0f <= (float) shade) {
		he_FreeHandlungsEinheit((char*) obj);
		return;
	}
	{
		otherAction = he_ff_Handlung(2, 2, idx, 0, 0x60);
		while (otherAction != 0) {
			if (otherAction != obj) {
				he_FreeHandlungsEinheit((char*) obj);
				return;
			}
			otherAction = he_fn_Handlung();
		}
		idx = *(unsigned short*) ((unsigned char*) obj + 8);
		type = *(unsigned char*) ((unsigned char*) obj + 0xae);
		shade = ((unsigned char*) spiel_ActorSlots.gm_EntitySlotTable + 0x80)[type + idx * 0x21c];
		t = ((float) shade * 0.023809524f + 1.0f);
		tilt = t;
		tilt = (tilt + 2);
		tilt = (tilt * 2);
		*(unsigned char*) ((unsigned char*) obj + 0xac) = 0x15;
		*(int*) ((unsigned char*) obj + 0x70) = 0;
		*(unsigned char*) ((unsigned char*) obj + 0xad) = tilt;
		*(Time*) ((unsigned char*) obj + 0x52) = *(Time*) &gm_ClockTimestampNow;
		if (gm_AllEntitiesControllable != 0) {
			gm_AddTime((Time*) ((unsigned char*) obj + 0x52), 0, 0, 1);
		}
		else {
			gm_AddTime((Time*) ((unsigned char*) obj + 0x52), 5, 0, 0);
		}
		*(Time*) ((unsigned char*) obj + 0x44) = *(Time*) &gm_ClockTimestampNow;
	}
}
#undef gm_AddTime
#undef he_fn_Handlung
#undef he_ff_Handlung

#endif

#if !defined(REBREW_GOLD)
#define he_ff_Handlung ((void* (*)(int, int, int, int, int) ) he_ff_Handlung)
#define he_fn_Handlung ((void* (*)(void) ) he_fn_Handlung)
/* ADDRESS: GOLDTL 0x00551c20 */
/* ADDRESS: GOLDDETL 0x00537fd0 */
void he_AllocTalentSpieler(char* obj)
{
	char* otherAction;
	unsigned int idx;
	unsigned char type;
	unsigned char shade;
	unsigned char tilt;
	int t;

	idx = ((HE_ACTION_RECORD*) obj)->house;
	type = ((HE_ACTION_RECORD*) obj)->f_ac.u8[2];
	shade = *(unsigned char*) (type + idx * 0x21c + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x80));
	if (252.0f <= (float) shade) {
		he_FreeHandlungsEinheit(obj);
		return;
	}
	{
		otherAction = he_ff_Handlung(2, 2, idx, 0, 0x60);
		while (otherAction != 0) {
			if (otherAction != obj) {
				he_FreeHandlungsEinheit(obj);
				return;
			}
			otherAction = he_fn_Handlung();
		}
		idx = ((HE_ACTION_RECORD*) obj)->house;
		type = ((HE_ACTION_RECORD*) obj)->f_ac.u8[2];
		shade = *(unsigned char*) (type + idx * 0x21c + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x80));
		t = ((float) shade * 0.023809524f + 1.0f);
		tilt = t;
		tilt = (tilt + 2);
		tilt = (tilt * 2);
		((HE_ACTION_RECORD*) obj)->f_ac.u8[0] = 0x15;
		((HE_ACTION_RECORD*) obj)->action_state = 0;
		((HE_ACTION_RECORD*) obj)->f_ac.u8[1] = tilt;
		*(GM_CLOCK_TIMESTAMP*) (obj + 0x52) = gm_ClockTimestampNow;
		if (gm_AllEntitiesControllable != 0) {
			gm_AddTime(obj + 0x52, 0, 0, 1);
		}
		else {
			gm_AddTime(obj + 0x52, 5, 0, 0);
		}
		*(GM_CLOCK_TIMESTAMP*) (obj + 0x44) = gm_ClockTimestampNow;
	}
}
#undef he_fn_Handlung
#undef he_ff_Handlung

#endif
#pragma optimize("y", off)
/* Sends one behaviour event to the server when its delay has elapsed. */
/* ADDRESS: GOLDTL 0x00551d50 */
/* ADDRESS: GOLDDETL 0x00538100 */
/* ADDRESS: GOLDDE 0x00549aa0 */
void he_RunTalentSpieler(char* actionRecord)
{
	char buf[0x800];
	char packet[0xf8];
	char msg[0x20];
	ENTITY_SLOT* row;
	int index;
	int delay;
	int byte;
	int id;
	int value;
	int len;
	char* fp;

	row = 0;
	if (((HE_ACTION_RECORD*) actionRecord)->action_state != -2) {
		if (((HE_ACTION_RECORD*) actionRecord)->action_state != 0) {
			return;
		}
		delay = ((HE_ACTION_RECORD*) actionRecord)->f_ac.u8[0] -
				(((int (*)(unsigned short)) gm_RandomMod)(((HE_ACTION_RECORD*) actionRecord)->f_ac.u8[1]) & 0xffff);
		index = ((HE_ACTION_RECORD*) actionRecord)->house;
		byte = ((HE_ACTION_RECORD*) actionRecord)->f_ac.u8[2];
		row = (ENTITY_SLOT*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index];
		id = *(unsigned char*) (((char*) row) + 0x80 + byte);
		if ((float) (id + delay) > 252.0f) {
			delay = (252.0f - (float) id);
		}
		cm_RequestModifyEntityLevel(row->entity_id.s32, byte, delay);
		if (row->entity_state.u8 == 6) {
			byte = ((HE_ACTION_RECORD*) actionRecord)->f_ac.u8[2];
			id = *(unsigned char*) (((char*) row) + 0x80 + byte);
			value = ((float) (id + delay) * 0.023809524f);
			if (value > (int) ((float) id * 0.023809524f)) {
				len = 0xf8;
				fp = packet;
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (fp);
					int fill_len_ = (int) (len);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
				 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
				 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, fp          ; edi = destination
					mov ebx, len         ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L1         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L1:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
				((HE_MESSAGE_HEADER*) packet)->owner_entity_id.s32 = row->entity_id.s32;
				((HE_MESSAGE_HEADER*) packet)->game_time = (*(int*) &gm_ClockTimestampNow);
				((HE_MESSAGE_HEADER*) packet)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
				((HE_MESSAGE_HEADER*) packet)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
				((HE_MESSAGE_HEADER*) packet)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
				packet[4] = 0x6a;
				((HE_MESSAGE_HEADER*) packet)->target_entity_id.s32 = -1;
				packet[0x36] = 9;
				packet[0x58] = ((HE_ACTION_RECORD*) actionRecord)->f_ac.u8[2];
				*(int*) (packet + 0x5c) = value;
				cm_SendCopyEntityData(packet);
			}
			else {
				sprintf(msg, "tal_0%i", byte);
				io_sprintf(buf, (int) "%s%s", 0x16f2, ((HE_ACTION_RECORD*) actionRecord)->f_ac.u8[2] + 0x16f3);
				id = ((ENTITY_RECORD*) ((char*) (&spiel_ActorSlots
													  .gm_EntitySlotTable)))[((HE_ACTION_RECORD*) actionRecord)->house]
						 .entity_id;
				he_PostEntityMessage(id, id, buf, 0, 0x5fd, msg);
			}
		}
		cm_RequestUpdateResidenceDecor(row->entity_id.s32);
		he_FreeHandlungsEinheit(actionRecord);
		return;
	}
	he_FreeHandlungsEinheit(actionRecord);
}
#pragma optimize("", on)

/* ADDRESS: GOLDTL 0x00551f90 */
/* ADDRESS: GOLDDETL 0x00538340 */
/* ADDRESS: GOLDDE 0x00549ce0 */
void he_RunPlagueSpread(HE_PLAGUE_SPREAD_ORDER* o)
{
	char m[0xf8];
	char* fill;
	int n;
	HE_PLAGUE_PLAYER_VIEW* p;
	HE_PLAGUE_PLAYER_VIEW* inst_base;
	BUILDING_PROTOTYPE* prot_base;
	int i;

	o->stamp = gm_ClockTimestampNow;
	n = 0x100;
	i = gm_RandomMod(0x100);
	inst_base = (HE_PLAGUE_PLAYER_VIEW*) spiel_BuildingStateData.lpGebaeudeINST;
	prot_base = (BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT;
	do {
		p = &inst_base[i];
		if (((char) prot_base[p->kind].category) == 7) {
			o->rnd = gm_RandomMod(0x100);
			o->value = ai_SmallCellSearchSteps[gm_RandomMod(0x10)];
			n = sizeof(m);
			fill = m;
			/* align-up block fill: recorded C probes did not emit it
			 * (archived docs/codegen-walls.md 6b) */
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (fill);
				int fill_len_ = (int) (n);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, fill        ; edi = destination
				mov ebx, n           ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
			*(int*) (m + 0x58) = p->id;
			*(int*) (m + 0x5c) = p->id;
			*(int*) (m + 0x64) = o->rnd;
			*(int*) (m + 0x68) = o->value;
			*(int*) (m + 0x60) = -1;
			*(int*) (m + 0x6c) = o->who;
			((HE_MESSAGE_HEADER*) m)->target_entity_id.s32 = -1;
			m[4] = 0x78;
			m[0x36] = 9;
			*(GM_CLOCK_TIMESTAMP*) (m + 0x28) = gm_ClockTimestampNow;
			for (i = 0; i < 0x300; i++) {
				if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_type == 6 ||
					((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_type == 7) {
					((HE_MESSAGE_HEADER*) m)->owner_entity_id.s32 =
						((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id;
					cm_SendCopyEntityData(m);
				}
			}
			o->ev[0] = cm_SendAllocCharacter(0xe, p->id, -1, 0x12, 0, 0, "PEST");
			o->ev[1] = cm_SendAllocCharacter(0xe, p->id, -1, 0x12, 0, 0, "PEST");
			o->ev[2] = cm_SendAllocCharacter(0xe, p->id, -1, 0x12, 0, 0, "PEST");
			o->ev[3] = cm_SendAllocCharacter(0xe, p->id, -1, 0x12, 0, 0, "PEST");
			o->player = p->id;
			gm_AddTime(&o->stamp, 0, 1, 0);
			o->event = ((int (*)(int, HE_PLAGUE_SPREAD_ORDER*)) cm_SendSetHE)(0, o);
			msg_PestStart();
			return;
		}
		n--;
		i = (i + 1) % 256;
	} while (n != 0);
	o->event = ((int (*)(int, HE_PLAGUE_SPREAD_ORDER*)) cm_SendSetHE)(-1, o);
}

/* ADDRESS: GOLDDETL 0x005385d0 */
/* ADDRESS: GOLDDE 0x00549f70 */
void he_AllocEvtPest(char* o)
{
	char* p;

	if (o[0x78] & 4) {
		return;
	}
	for (p = he_ff_Handlung(1, 0, 0x59); p != 0; p = he_fn_Handlung()) {
		if (p != o) {
			*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
			((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(-1, o);
			return;
		}
	}
	((HE_ACTION_RECORD*) o)->action_state = 5;
	*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = *(GM_CLOCK_TIMESTAMP*) (o + 0x44);
	((HE_ACTION_RECORD*) o)->pending_command_id = -1;
	cm_SendSetHE(5, o);
}

/* ADDRESS: GOLD 0x0054a270 */
/* ADDRESS: GOLDTL 0x005522d0 */
/* ADDRESS: GOLDDETL 0x00538680 */
/* ADDRESS: GOLDDE 0x0054a020 */
void he_RunEvtPest(char* ev)
{
	char buf[512];
	int picks[16];
	float scores[16];
	char* ent;
	char* slot;
	BUILDING_RECORD* rec;
	void* found;
	void* p;
	int nent;
	int slot_no;
	int bit_lo;
	int bit_hi;
	unsigned char* sel;
	int left;
	int i;
	int n;
	int count;
	int state;
	float best;
	float f;

	if (((HE_ACTION_RECORD*) ev)->action_state == -1 || ((HE_ACTION_RECORD*) ev)->action_state == -2) {
		if (((HE_ACTION_RECORD*) ev)->flags.u8 & 2) {
			for (i = 0; i < 4; i++) {
				p = gm_LookupEntityRecordById(*(unsigned int*) (ev + 0xbc + i * 4));
				if (p) {
					cm_SendCancelCharacterActions(*(unsigned int*) ((char*) p + 4));
					cm_RequestKillSpieler(*(unsigned int*) ((char*) p + 4), 1);
				}
			}
		}
		he_FreeHandlungsEinheit(ev);
		return;
	}
	if (((HE_ACTION_RECORD*) ev)->flags.u8 & 4) {
		return;
	}
	if (((HE_ACTION_RECORD*) ev)->pending_command_id != -1 && !cm_GetCommandStatus(*(unsigned int*) (ev + 0x84))) {
		return;
	}
	if (((HE_ACTION_RECORD*) ev)->action_state == 5) {
		he_RunPlagueSpread((HE_PLAGUE_SPREAD_ORDER*) ev);
	}
	switch (*(unsigned int*) (ev + 0x70)) {
	case 0:
		for (i = 0; i < 4; i++) {
			p = 0;
			if (cm_GetCommandStatus(*(unsigned int*) (ev + 0xbc + i * 4)) == 1) {
				p = cm_GetCommandResult(*(unsigned int*) (ev + 0xbc + i * 4));
			}
			if (p != 0) {
				*(unsigned int*) (ev + 0xbc + i * 4) = *(unsigned int*) ((char*) p + 4);
			}
			else {
				*(unsigned int*) (ev + 0xbc + i * 4) = 0xffffffff;
			}
		}
		gm_AddTime(ev + 0x52, 0, 1, 0);
		*(unsigned int*) (ev + 0x84) = cm_SendSetHE(1, ev);
		break;
	case 1:
		slot_no = *(unsigned int*) (ev + 0xb0);
		n = 0x100;
		do {
			bit_hi = 0;
			rec = (BUILDING_RECORD*) (((char*) spiel_BuildingStateData.lpGebaeudeINST) + slot_no * 0xa9);
			sel = &((BUILDING_PROTOTYPE*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT))[rec->type.u8].category;
			bit_lo = 0;
			if (*sel > 0x1f) {
				bit_hi = 1 << (*sel - 0x20);
			}
			else {
				bit_lo = 1 << *sel;
			}
			if (rec->slot_index.u16 != 0xffff && ((bit_lo & 0x807c4110) || (bit_hi & 1))) {
				break;
			}
			rec = 0;
			n--;
			slot_no = (slot_no + ((HE_ACTION_RECORD*) ev)->f_b4.s32) % 256;
		} while (n);
		slot_no = (slot_no + ((HE_ACTION_RECORD*) ev)->f_b4.s32) % 256;
		*(unsigned int*) (ev + 0xb0) = slot_no;
		if (!rec) {
			gm_AddTime(ev + 0x52, 0, 1, 0);
			*(unsigned int*) (ev + 0x84) = cm_SendSetHE(-1, ev);
			return;
		}
		io_sprintf(buf, (int) "EvtPest: next target = %G", rec);
		count = 0;
		for (i = 0; i < 4; i++) {
			p = gm_LookupEntityRecordById(*(unsigned int*) (ev + 0xbc + i * 4));
			if (p) {
				cm_SendCancelCharacterActions(*(unsigned int*) ((char*) p + 4));
				ch_StartMovement(*(unsigned int*) ((char*) p + 4), rec->entity_id.u32, -1, 0, 1, "Pest");
				count++;
			}
		}
		gm_AddTime(ev + 0x52, 0, count > 0 ? 5 : 0x14, 0);
		((HE_ACTION_RECORD*) ev)->f_cc.u32 = rec->entity_id.u32;
		*(unsigned int*) (ev + 0x84) = cm_SendSetHE(2, ev);
		break;
	case 2:
		gm_FindById((void**) &rec, 0, 0, ((HE_ACTION_RECORD*) ev)->f_cc.u32);
		gm_AddTime(ev + 0x52, 0, 5, 0);
		if (!rec) {
			*(unsigned int*) (ev + 0x84) = cm_SendSetHE(-1, ev);
			return;
		}
		for (i = 0; i < 4; i++) {
			p = gm_LookupEntityRecordById(*(unsigned int*) (ev + 0xbc + i * 4));
			if (p && !gm_IsEntityAtBuilding(p, (char*) rec)) {
				*(unsigned int*) (ev + 0x70) = 2;
				gm_AddTime(ev + 0x52, 0, 5, 0);
				*(unsigned int*) (ev + 0x84) = cm_SendSetHE(2, ev);
				return;
			}
		}
		if (rec->slot_index.u16 != 0xffff) {
			slot = (char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + rec->slot_index.u16 * 0x21c;
			i = 0;
			left = 0;
			found = 0;
			best = 1000.0f;
			for (n = 0; n < 16; n++) {
				picks[n] = -1;
			}
			nent = 0;
			ent = (char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x16c;
			do {
				if (nent >= 16) {
					break;
				}
				if (*(unsigned char*) (ent - 0x16a) == 0 && *(void**) ent == rec) {
					scores[nent] = 1000.0f;
					picks[nent] = i;
					nent++;
				}
				else if (*(unsigned char*) (ent - 0x16a) == 1 && *(void**) ent == rec) {
					found = ent - 0x16c;
				}
				ent += 0x21c;
				i++;
			} while ((int) ent < (int) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x6556c));
			if (nent == 0) {
				goto after_scan;
			}
			f = gm_RandomFloat01Squared();
			if (f > 0.8f) {
				f = 1.0f;
			}
			f = f * nent;
			if (f > 1.0f) {
			}
			else {
				f = 1.0f;
			}
			count = f;
			for (n = 0; n < count; n++) {
				left = 1;
				scores[n] =
					gm_ApplyPlagueInfection((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + picks[n] * 0x21c);
			}
			p = found;
			if (found && !gm_RandomMod(8)) {
				best = gm_ApplyPlagueInfection(found);
				left = 1;
			}
			if (!gm_RandomMod(0x100)) {
				gm_ApplyPlagueInfection(slot);
			}
			if (left) {
				msg_PestEvent(slot, (char*) rec);
			}
			for (n = 0; n < count; n++) {
				if (scores[n] < 1000.0f) {
					he_ResolveAccidentOutcome(
						ev,
						(char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + picks[n] * 0x21c,
						slot,
						(char*) rec,
						1,
						scores[n]
					);
				}
			}
			if (best < 1000.0f) {
				he_ResolveAccidentOutcome(ev, found, slot, (char*) rec, 1, best);
			}
		}
	after_scan:
		state = --((HE_ACTION_RECORD*) ev)->f_ac.s32;
		if (state <= 0) {
			gm_FindById((void**) &rec, 0, 0, ((HE_ACTION_RECORD*) ev)->f_d0.u32);
			if (!rec) {
				*(unsigned int*) (ev + 0x84) = cm_SendSetHE(-1, ev);
				return;
			}
			count = 0;
			for (i = 0; i < 4; i++) {
				p = gm_LookupEntityRecordById(*(unsigned int*) (ev + 0xbc + i * 4));
				if (p) {
					cm_SendCancelCharacterActions(*(unsigned int*) ((char*) p + 4));
					ch_StartMovement(*(unsigned int*) ((char*) p + 4), rec->entity_id.u32, -1, 0, 1, "Pest");
					count++;
				}
			}
			gm_AddTime(ev + 0x52, 0, count > 0 ? 1 : 10, 0);
			*(unsigned int*) (ev + 0x84) = cm_SendSetHE(3, ev);
			return;
		}
		*(unsigned int*) (ev + 0x84) = cm_SendSetHE(1, ev);
		break;
	case 3: /* wait at target */
		gm_AddTime(ev + 0x52, 0, 5, 0);
		gm_FindById((void**) &rec, 0, 0, ((HE_ACTION_RECORD*) ev)->f_d0.u32);
		if (!rec) {
			*(unsigned int*) (ev + 0x84) = cm_SendSetHE(-1, ev);
			return;
		}
		for (i = 0; i < 4; i++) {
			p = gm_LookupEntityRecordById(*(unsigned int*) (ev + 0xbc + i * 4));
			if (p && !gm_IsEntityAtBuilding(p, (char*) rec)) {
				*(unsigned int*) (ev + 0x70) = 3;
				gm_AddTime(ev + 0x52, 0, 5, 0);
				*(unsigned int*) (ev + 0x84) = cm_SendSetHE(3, ev);
				return;
			}
		}
		*(unsigned int*) (ev + 0x84) = cm_SendSetHE(-1, ev);
		return;
	}
}

/* ADDRESS: GOLDDETL 0x00538d50 */
/* ADDRESS: GOLDDE 0x0054a6f0 */
void he_StartTaschendieb(char* p)
{
	int i;
	int* q;

	p[0xd8] = 0;
	q = (int*) (p + 0x8c);
	for (i = 0; i < 6; i++) {
		if (*q++ != -1) {
			p[0xd8]++;
		}
	}
	if (p[0xd8] == 0) {
		he_FreeHandlungsEinheit(p);
		return;
	}
	for (i = 0; i < 6; i++) {
		((int*) (p + 0xac))[i] = -1;
	}
	p[0xd2] = 0;
	*(GM_CLOCK_TIMESTAMP*) (p + 0xc4) = gm_ClockTimestampNow;
	*(GM_CLOCK_TIMESTAMP*) (p + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (p + 0x52), 0, 2, 0);
}

/* ADDRESS: GOLDTL 0x00552a60 */
/* ADDRESS: GOLDDETL 0x00538e10 */
/* ADDRESS: GOLDDE 0x0054a7b0 */
/* ADDRESS: GOLD 0x0054aa00 */
void he_RunTaschendieb(int event)
{
	int acting_entity;
	int elapsed_minutes_or_credit_amount;
	int slot_offset_or_attempts_or_tech_bonus;
	unsigned char* target_building_or_prototype;
	int building_type_or_search_result;
	int skill_gap_or_type_or_query;
	char message_buffer[1024];
	int building_types_or_candidates[5];
	ENTITY_SLOT* thief_entity_or_converted_amount;
	int victim_entity_or_total_yield;
	int* target_id_cursor;
	int thief_index_or_remaining_count;
	int building_or_skill_or_search_budget;
	int source_entity;
	int i;

	elapsed_minutes_or_credit_amount = gm_time_DeltaTime(
		(GM_CLOCK_TIMESTAMP*) ((char*) event + 0xc4),
		(GM_CLOCK_TIMESTAMP*) ((int) &gm_ClockTimestampNow)
	);
	victim_entity_or_total_yield = 0;
	thief_index_or_remaining_count = 0;
	thief_entity_or_converted_amount = 0;
	acting_entity = (int) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_d4);
	building_or_skill_or_search_budget =
		(int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->target_entity_id);
	source_entity = acting_entity;
	if (building_or_skill_or_search_budget != 0 &&
		*(unsigned short*) (building_or_skill_or_search_budget + 0x27) != 0xffff) {
		acting_entity = *(unsigned short*) (building_or_skill_or_search_budget + 0x27) * 0x21c +
						((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable));
		source_entity = acting_entity;
	}
	if (((HE_ACTION_RECORD*) event)->action_state != -2 && acting_entity != 0) {
		thief_entity_or_converted_amount = 0;
		while (thief_entity_or_converted_amount == 0) {
			if (6 <= ((HE_ACTION_RECORD*) event)->f_d0.u8[2]) {
				if (thief_entity_or_converted_amount == 0) {
					((HE_ACTION_RECORD*) event)->f_d0.c[2] = 0;
					return;
				}
				break;
			}
			thief_entity_or_converted_amount =
				gm_LookupEntityRecordById(*(int*) (event + 0x8c + ((HE_ACTION_RECORD*) event)->f_d0.u8[2] * 4));
			thief_index_or_remaining_count = ((HE_ACTION_RECORD*) event)->f_d0.u8[2];
			((HE_ACTION_RECORD*) event)->f_d0.u8[2] = ((HE_ACTION_RECORD*) event)->f_d0.u8[2] + 1;
		}
		((HE_ACTION_RECORD*) event)->action_state = 0x1e0 < elapsed_minutes_or_credit_amount;
		*(GM_CLOCK_TIMESTAMP*) (event + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((void*) (event + 0x52), 0, 6, 0);
		((HE_ACTION_RECORD*) event)->f_d0.u8[2] = (((HE_ACTION_RECORD*) event)->f_d0.u8[2] % 6);
	}
	else {
		((HE_ACTION_RECORD*) event)->action_state = 1;
	}
	switch (((HE_ACTION_RECORD*) event)->action_state) {
	case 0:
		if (thief_entity_or_converted_amount != 0 &&
			*(int*) (*(int*) ((char*) thief_entity_or_converted_amount + 0x184) + 0x128) == 0) {
			target_building_or_prototype = (unsigned char*)
				gm_StartFilteredEntitySearch(1, 1, *(int*) (event + 0xac + thief_index_or_remaining_count * 4));
			i = 0;
			building_types_or_candidates[0] = 10;
			building_types_or_candidates[1] = 5;
			building_types_or_candidates[2] = 7;
			building_types_or_candidates[3] = 0x16;
			building_types_or_candidates[4] = 0xf;
			building_type_or_search_result = building_types_or_candidates[gm_RandomMod(5) & 0xffff];
			if (target_building_or_prototype != 0) {
				building_or_skill_or_search_budget =
					(thief_entity_or_converted_amount->slot_name.u8[2] * 0.023809524f + 1.0f);
				building_type_or_search_result =
					(gm_RandomMod(((building_or_skill_or_search_budget + 1) * building_or_skill_or_search_budget)) &
					 0xffff) +
					building_or_skill_or_search_budget * 2;
				building_type_or_search_result *= 2;
				elapsed_minutes_or_credit_amount =
					gm_ConvertUnitsToAmount(building_type_or_search_result, gm_ActiveTownIndex);
				if (*(char*) (event + 0xd8) != 0) {
					victim_entity_or_total_yield = 0;
					building_or_skill_or_search_budget = 0x20;
					do {
						slot_offset_or_attempts_or_tech_bonus = gm_RandomMod(0x300) & 0xffff;
						building_or_skill_or_search_budget -= 1;
						if (*(unsigned short*) (slot_offset_or_attempts_or_tech_bonus * 0x21c +
												((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable))) != 0xffff &&
							*(unsigned char*) (slot_offset_or_attempts_or_tech_bonus * 0x21c +
											   ((int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 8))) > 0 &&
							*(unsigned char*) (slot_offset_or_attempts_or_tech_bonus * 0x21c +
											   ((int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 2))) < 10 &&
							*(char*) (slot_offset_or_attempts_or_tech_bonus * 0x21c +
									  ((int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x165))) != 2 &&
							*(char*) (slot_offset_or_attempts_or_tech_bonus * 0x21c +
									  ((int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x165))) != 1 &&
							*(int*) (slot_offset_or_attempts_or_tech_bonus * 0x21c +
									 ((int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 4))) !=
								*(int*) (source_entity + 4) &&
							(victim_entity_or_total_yield = slot_offset_or_attempts_or_tech_bonus * 0x21c +
															((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable)),
							 gm_AccumulateTyped2(victim_entity_or_total_yield) < elapsed_minutes_or_credit_amount)) {
							victim_entity_or_total_yield = 0;
						}
						else if (victim_entity_or_total_yield != 0) {
							break;
						}
					} while (building_or_skill_or_search_budget);
					*(char*) (event + 0xd8) = *(char*) (event + 0xd8) - 1;
					if (victim_entity_or_total_yield != 0) {
						skill_gap_or_type_or_query = *(unsigned char*) (victim_entity_or_total_yield + 0x82) -
													 thief_entity_or_converted_amount->slot_name.u8[2];
						if (skill_gap_or_type_or_query > (gm_RandomMod(0x7e) & 0xffff)) {
							if (((ENTITY_SLOT*) victim_entity_or_total_yield)->entity_state.c == 6 ||
								((ENTITY_SLOT*) victim_entity_or_total_yield)->entity_state.c == 7) {
								io_sprintf(message_buffer, 0x19f3);
								he_PostEntityMessage(
									*(int*) (victim_entity_or_total_yield + 4),
									*(int*) (victim_entity_or_total_yield + 4),
									message_buffer,
									0,
									0x5f0,
									0
								);
							}
						}
						else {
							cm_RequestTransferCurrencyNoKill(
								-1,
								*(int*) (victim_entity_or_total_yield + 4),
								gm_ActiveTownIndex,
								elapsed_minutes_or_credit_amount
							);
							if (((ENTITY_SLOT*) victim_entity_or_total_yield)->entity_state.c == 6 ||
								((ENTITY_SLOT*) victim_entity_or_total_yield)->entity_state.c == 7) {
								io_sprintf(message_buffer, 0x19f2, elapsed_minutes_or_credit_amount);
								he_PostEntityMessage(
									*(int*) (victim_entity_or_total_yield + 4),
									*(int*) (victim_entity_or_total_yield + 4),
									message_buffer,
									0,
									0x5f0,
									"_NACHRICHTEN_HS_19"
								);
							}
						}
					}
				}
				skill_gap_or_type_or_query = *target_building_or_prototype;
				target_building_or_prototype = (unsigned char*) gm_QueryBaseRegistry.lpGebaeudePROT +
											   skill_gap_or_type_or_query + skill_gap_or_type_or_query * 588;
				do {
					building_type_or_search_result = building_types_or_candidates[gm_RandomMod(5) & 0xffff];
				} while (*target_building_or_prototype == building_type_or_search_result);
			}
			building_type_or_search_result = (int) gm_StartFilteredEntitySearch(1, 5, building_type_or_search_result);
			if (building_type_or_search_result == 0) {
				building_type_or_search_result = (int) gm_StartFilteredEntitySearch(1, 5, 10);
			}
			else {
				do {
					if (4 <= i) {
						break;
					}
					building_types_or_candidates[i] = building_type_or_search_result;
					i += 1;
					building_type_or_search_result = (int) gm_FindNextFilteredEntity();
				} while (building_type_or_search_result != 0);
				building_type_or_search_result = building_types_or_candidates[gm_RandomMod(i) & 0xffff];
			}
			((int (*)(int, int, int, int)) he_AssignActionSlot)(
				building_type_or_search_result,
				0,
				thief_entity_or_converted_amount->entity_index.u16,
				event
			);
			cm_SendCancelCharacterActions(thief_entity_or_converted_amount->entity_id.s32);
			ch_StartMovement(
				thief_entity_or_converted_amount->entity_id.s32,
				*(int*) ((char*) building_type_or_search_result + 1),
				-1,
				0,
				1,
				"Taschendieb"
			);
			*(int*) (event + 0xac + thief_index_or_remaining_count * 4) =
				*(int*) ((char*) building_type_or_search_result + 1);
		}
		break;
	case 1:
		building_type_or_search_result =
			(int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->target_entity_id);
		thief_entity_or_converted_amount = 0;
		victim_entity_or_total_yield = 0;
		if (building_type_or_search_result != 0 && acting_entity != 0) {
			skill_gap_or_type_or_query = (int) gm_SetupEntityQuery((void*) building_type_or_search_result);
			target_id_cursor = (int*) (event + 0x8c);
			thief_index_or_remaining_count = 6;
			do {
				thief_entity_or_converted_amount = gm_LookupEntityRecordById(*target_id_cursor);
				if (thief_entity_or_converted_amount != 0) {
					building_or_skill_or_search_budget =
						(thief_entity_or_converted_amount->slot_name.u8[2] * 0.023809524f + 1.0f);
					slot_offset_or_attempts_or_tech_bonus = (gm_RandomMod(4) & 0xffff) + 3;
					for (i = 0; i < slot_offset_or_attempts_or_tech_bonus; i++) {
						victim_entity_or_total_yield =
							victim_entity_or_total_yield +
							((gm_RandomMod(
								  ((building_or_skill_or_search_budget + 1) * building_or_skill_or_search_budget)
							  ) &
							  0xffff) +
							 building_or_skill_or_search_budget * 2) *
								2;
					}
					cm_SendCancelCharacterActions(thief_entity_or_converted_amount->entity_id.s32);
					ch_StartMovement(
						thief_entity_or_converted_amount->entity_id.s32,
						*(int*) ((char*) building_type_or_search_result + 1),
						*(int*) ((char*) skill_gap_or_type_or_query + 2),
						0,
						0,
						"Taschendieb"
					);
					he_AssignActionSlot(0, 0, thief_entity_or_converted_amount->entity_index.u16, 0);
				}
				target_id_cursor += 1;
				thief_index_or_remaining_count -= 1;
			} while (thief_index_or_remaining_count);
			thief_entity_or_converted_amount =
				(ENTITY_SLOT*) gm_ConvertUnitsToAmount(victim_entity_or_total_yield, gm_ActiveTownIndex);
			slot_offset_or_attempts_or_tech_bonus =
				gm_GetBuildingTechEffect((void*) building_type_or_search_result, 1, 1);
			elapsed_minutes_or_credit_amount =
				(((float) slot_offset_or_attempts_or_tech_bonus * 0.01f + 1.0f) *
				 (int) thief_entity_or_converted_amount);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (source_entity + 4),
				-1,
				gm_ActiveTownIndex,
				elapsed_minutes_or_credit_amount
			);
			*(int*) (building_type_or_search_result + 0x4d) =
				*(int*) (building_type_or_search_result + 0x4d) + elapsed_minutes_or_credit_amount;
			if (((ENTITY_SLOT*) source_entity)->entity_state.c == 6) {
				building_or_skill_or_search_budget = (int) gm_GetEntityTableEntry((char*) source_entity);
				if (building_or_skill_or_search_budget != 0) {
					*(int*) (building_or_skill_or_search_budget + 0x18) =
						*(int*) (building_or_skill_or_search_budget + 0x18) + elapsed_minutes_or_credit_amount;
				}
				building_type_or_search_result = gm_FindBuildingOwner(building_type_or_search_result);
				if (building_type_or_search_result == 0 ||
					(*(unsigned char*) (building_type_or_search_result + 0x1b4) & 1) == 0) {
					io_sprintf(message_buffer, 0x19f4, elapsed_minutes_or_credit_amount);
					he_PostEntityMessage(
						*(int*) (source_entity + 4),
						*(int*) (source_entity + 4),
						message_buffer,
						0,
						0x5f0,
						""
					);
				}
			}
		}
		((int (*)(int)) he_FreeHandlungsEinheit)(event);
		return;
	}
}

/* ADDRESS: GOLDTL 0x005530d0 */
/* ADDRESS: GOLD 0x0054b070 */
/* ADDRESS: GOLDDETL 0x00539480 */
/* ADDRESS: GOLDDE 0x0054ae20 */
void he_StartSchutzgeldDialog(char* obj)
{
	GM_CLOCK_TIMESTAMP* p;

	p = (GM_CLOCK_TIMESTAMP*) (obj + 0x52);
	*p = gm_ClockTimestampNow;
	gm_AddTime((char*) p, 0, 2, 0);
}

/* ADDRESS: GOLDTL 0x00553110 */
/* ADDRESS: GOLDDETL 0x005394c0 */
/* ADDRESS: GOLD 0x0054b0b0 */
/* ADDRESS: GOLDDE 0x0054ae60 */
void he_RunSchutzgeldMsg(int dlg, int unused1, int unused2)
{
	BUILDING_RECORD* msg;
	HE_ACTION_RECORD* actor;
	int n;

	(void) unused1;
	(void) unused2;

	msg = 0;
	actor = he_ff_Handlung(1, 1, ((HE_ACTION_RECORD*) dlg)->f_ac.s32);
	if (actor != 0) {
		msg = gm_StartFilteredEntitySearch(1, 1, actor->f_b0);
	}
	if (((HE_ACTION_RECORD*) dlg)->action_state == -2 || ((HE_ACTION_RECORD*) dlg)->action_state == -1 || actor == 0 ||
		msg == 0) {
		if (*(int*) (dlg + 0x74) != 0) {
			he_CloseForm((void*) dlg);
		}
		((void (*)(int)) he_FreeHandlungsEinheit)(dlg);
	}
	switch (((HE_ACTION_RECORD*) dlg)->action_state) {
	case 0:
		goto open;
	case 1:
		break;
	default:
		return;
	}
	{
		HePos14 t;

		n = gm_VergleicheDatum(&gm_ClockTimestampNow, (int*) (dlg + 0x52));
		if (n > 0) {
			he_CloseForm((void*) dlg);
			((void (*)(int)) he_FreeHandlungsEinheit)(dlg);
			return;
		}
		if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (*(int*) (dlg + 0x74) + 8)) {
			return;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == -1) {
			return;
		}
		t = *(HePos14*) &gm_ClockTimestampNow;
		if (nt_ClientSocket == -1) {
			t.b0 = 6;
			t.b1c0 = 0;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION) {
			((HE_ACTION_RECORD*) dlg)->action_state = 3;
			*(HePos14*) (((int) actor) + 0x52) = t;
			actor->f_b8 = 1;
			((void (*)(int, int)) cm_SendSetHE)(3, (int) actor);
			cm_RequestChangeBits(msg->entity_id.s32, 0x5a, 2, 0x100, 0);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (actor->house * 0x21c +
						 (int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))),
				*(int*) (msg->slot_index.u16 * 0x21c +
						 (int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))),
				0,
				actor->f_b4.s32
			);
			if (actor->f_bc != -1) {
				msg = gm_StartFilteredEntitySearch(1, 1, actor->f_bc);
				msg->round_activity_value = msg->round_activity_value + actor->f_b4.s32;
			}
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
			((HE_ACTION_RECORD*) dlg)->action_state = 3;
			*(HePos14*) (((int) actor) + 0x52) = t;
			actor->f_b8 = 0;
			((void (*)(int, int)) cm_SendSetHE)(3, (int) actor);
		}
		he_CloseForm((void*) dlg);
		((void (*)(int)) he_FreeHandlungsEinheit)(dlg);
		return;
	}
open:
	he_OpenForm((void*) dlg, 0, 0, "Berufe\\Messagebox_SCHUTZGELD", 0x5f3);
	if (*(int*) (dlg + 0x74) == 0) {
		((void (*)(int)) he_FreeHandlungsEinheit)(dlg);
		return;
	}
	d2_SetForm(*(int*) (*(int*) (dlg + 0x74) + 8), 0);
	switch (main_GetLanguage()) {
	case 0:
		io_Text((void*) 0x1a8c, (void*) (unsigned int) actor->house, (void*) actor->f_b4.s32, (void*) msg);
		break;
	case 1:
		io_Text((void*) 0x1a8c, (void*) (unsigned int) actor->house, (void*) msg, (void*) actor->f_b4.s32);
		break;
	}
	*(HePos14*) (dlg + 0x44) = *(HePos14*) &gm_ClockTimestampNow;
	*(HePos14*) (dlg + 0x52) = *(HePos14*) &gm_ClockTimestampNow;
	gm_AddTime((int*) (dlg + 0x52), 3, 0, 0);
	snd_SpeechQueued(-7, 0, "_NACHRICHTEN_HS_34", 0, 0);
	((HE_ACTION_RECORD*) dlg)->action_state = ((HE_ACTION_RECORD*) dlg)->action_state + 1;
}

/* ADDRESS: GOLDDETL 0x005397d0 */
/* ADDRESS: GOLDDE 0x0054b170 */
void he_InitSchutzgeld(char* o)
{
	((HE_ACTION_RECORD*) o)->pending_command_id = -1;
	if ((o[0x78] & 4) == 0) {
		((HE_ACTION_RECORD*) o)->f_b8 = -1;
		*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) o)->action_state = 1;
		((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(1, o);
	}
}

/* ADDRESS: GOLDTL 0x00553490 */
/* ADDRESS: GOLDDETL 0x00539840 */
/* ADDRESS: GOLDDE 0x0054b1e0 */
/* ADDRESS: GOLD 0x0054b430 */
void he_RunSchutzgeld(char* self)
{
	char buf[0x200];
	BUILDING_RECORD* p;
	ENTITY_SLOT* ent;
	BUILDING_RECORD* q;
	unsigned char kind;
	int state;
	int slotofs;
	int i;
	int step;

	p = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) self)->f_b0);
	ent = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) self)->f_ac.s32);
	state = ((HE_ACTION_RECORD*) self)->action_state;
	if (state == -1 || state == -2) {
		if (p != 0 && (((HE_ACTION_RECORD*) self)->flags.u8 & 2)) {
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 0x100);
		}
		he_FreeHandlungsEinheit(self);
		return;
	}
	step = 4;
	if (((HE_ACTION_RECORD*) self)->flags.u8 & step) {
		return;
	}
	if (((HE_ACTION_RECORD*) self)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) self)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) self)->pending_command_id = -1;
	if (ent == 0 || p == 0 || p->slot_index.u16 == 0xffff) {
		*(GM_CLOCK_TIMESTAMP*) (self + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (self + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) self)->action_state = -1;
		((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(-1, self);
		return;
	}
	switch (((HE_ACTION_RECORD*) self)->action_state) {
	case 1:
		((void (*)(char*, int, int, int)) he_AssignActionSlot)((char*) p, 0, ent->entity_index.u16, (int) self);
		cm_SendCancelCharacterActions(ent->entity_id.s32);
		ch_StartMovement(ent->entity_id.s32, p->entity_id.s32, -1, 0, 1, "Schutzgeld");
		*(GM_CLOCK_TIMESTAMP*) (self + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (self + 0x52), 0, 10, 0);
		((HE_ACTION_RECORD*) self)->action_state = 2;
		((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(2, self);
		return;
	case 2:
		if (*(int*) (ent->character_instance.s32 + 0x128) != 0) {
			*(GM_CLOCK_TIMESTAMP*) (self + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (self + 0x52), 0, step, 0);
			((HE_ACTION_RECORD*) self)->action_state = 2;
			((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(2, self);
			return;
		}
		((HE_ACTION_RECORD*) self)->f_b4.s32 = (gm_CalculateGebaeudeValue((char*) p, 100) * 0.065f);
		slotofs = p->slot_index.u16 * 0x21c;
		kind = *(unsigned char*) (slotofs + ((unsigned long) ((GM_SLOT_TABLE_KIND(*)[768])(
												(char*) &spiel_ActorSlots.gm_EntitySlotTable + 0x2
											))));
		if (kind != 6 && kind != 7) {
			*(GM_CLOCK_TIMESTAMP*) (self + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (self + 0x52), 0, (gm_RandomMod(0x10) & 0xffff) + 2, 0);
			((HE_ACTION_RECORD*) self)->action_state = 3;
			if (p->state_flags.u16 & 0x100) {
				((HE_ACTION_RECORD*) self)->f_b8 = 2;
			}
			else {
				slotofs = p->slot_index.u16 * 0x21c;
				if (*(unsigned char*) (slotofs + (((unsigned long) ((GM_SLOT_TABLE_KIND(*)[768])(
													  (char*) &spiel_ActorSlots.gm_EntitySlotTable + 0x2
												  ))) +
												  0x12e)) == 11 ||
					*(float*) (slotofs + (((unsigned long) ((GM_SLOT_TABLE_KIND(*)[768])(
											  (char*) &spiel_ActorSlots.gm_EntitySlotTable + 0x2
										  ))) +
										  0x112)) *
							0.001f >
						gm_RandomFloat01()) {
					((HE_ACTION_RECORD*) self)->f_b8 = 1;
				}
				else {
					((HE_ACTION_RECORD*) self)->f_b8 = gm_RandomMod(2) & 0xffff;
				}
			}
			((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(3, self);
			return;
		}
		else {
			HE_PROTECTION_MONEY_MSG msg;

			memset(&msg, 0, sizeof(msg));
			msg.seed =
				*(int*) (slotofs + ((unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))));
			msg.id = p->entity_id.s32;
			msg.type = 0x63;
			msg.code = 9;
			msg.value = ((HE_ACTION_RECORD*) self)->serial;
			msg.pos = gm_ClockTimestampNow;
			cm_SendCopyEntityData((char*) &msg);
			*(GM_CLOCK_TIMESTAMP*) (self + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (self + 0x52), 3, 0, 0);
			((HE_ACTION_RECORD*) self)->action_state = 3;
			((HE_ACTION_RECORD*) self)->f_b8 = 2;
			((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(3, self);
			return;
		}
	case 3:
		if (((HE_ACTION_RECORD*) self)->f_b8 == 1) {
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0x100, 0);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c +
						 ((unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)))),
				*(int*) (p->slot_index.u16 * 0x21c +
						 ((unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)))),
				0,
				((HE_ACTION_RECORD*) self)->f_b4.s32
			);
			if (((HE_ACTION_RECORD*) self)->f_bc != -1) {
				q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) self)->f_bc);
				q->round_activity_value = q->round_activity_value + ((HE_ACTION_RECORD*) self)->f_b4.s32;
			}
			*(GM_CLOCK_TIMESTAMP*) (self + 0x52) = gm_ClockTimestampNow;
			*(GM_CLOCK_TIMESTAMP*) (self + 0x44) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (self + 0x52), 0x30, 0, 0);
			((HE_ACTION_RECORD*) self)->action_state = step;
			((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(step, self);
			io_sprintf(buf, 0x1a8d, p->slot_index.u16, p, ((HE_ACTION_RECORD*) self)->f_b4.s32);
			i = *(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c +
						 ((unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))));
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, "_NACHRICHTEN_HS_84");
			return;
		}
		if (((HE_ACTION_RECORD*) self)->f_b8 == 0) {
			*(GM_CLOCK_TIMESTAMP*) (self + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (self + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) self)->action_state = step;
			((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(step, self);
			io_sprintf(buf, 0x1a8e, p->slot_index.u16, p);
			i = *(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c +
						 ((unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))));
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, "_NACHRICHTEN_HS_85");
			return;
		}
		else {
			*(GM_CLOCK_TIMESTAMP*) (self + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (self + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) self)->action_state = step;
			((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(step, self);
			io_sprintf(buf, 0x1a8f, p->slot_index.u16, p);
			i = *(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c +
						 ((unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))));
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, "_NACHRICHTEN_HS_85");
			return;
		}
	case 4:
		if (((HE_ACTION_RECORD*) self)->f_b8 == 1) {
			io_sprintf(buf, 0x1a90, p);
			i = *(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c +
						 ((unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))));
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, 0);
			i = *(int*) (p->slot_index.u16 * 0x21c +
						 ((unsigned long) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))));
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, 0);
		}
		((void (*)(char*, int, int, int)) he_AssignActionSlot)((char*) p, 0, ent->entity_index.u16, 0);
		cm_SendCancelCharacterActions(ent->entity_id.s32);
		ch_StartMovement(
			ent->entity_id.s32,
			((HE_ACTION_RECORD*) self)->f_bc,
			((HE_ACTION_RECORD*) self)->f_c0,
			0,
			0,
			"Schutzgeld"
		);
		*(GM_CLOCK_TIMESTAMP*) (self + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (self + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) self)->action_state = -1;
		((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(-1, self);
		return;
	}
}

/* ADDRESS: GOLDDETL 0x0053a010 */
/* ADDRESS: GOLDDE 0x0054b9b0 */
void he_AllocBetriebsPruefung(char* e)
{
	BUILDING_RECORD* t;

	t = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xb0));
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 2, 0);
	if (t != 0) {
		cm_RequestChangeBits(t->entity_id.s32, 0x5a, 2, 0x800, 0);
	}
}

/* ADDRESS: GOLDTL 0x00553cd0 */
/* ADDRESS: GOLDDETL 0x0053a080 */
/* ADDRESS: GOLDDE 0x0054ba20 */
/* ADDRESS: GOLD 0x0054bc70 */
void he_RunBetriebsPruefung(char* event)
{
	char buf[1024];
	BUILDING_RECORD* e;
	OBJECT_INSTANCE* q;
	ENTITY_SLOT* record;
	char* p;
	unsigned char type;
	float f;
	int state;
	int x;
	int found;
	int a;
	int b;

	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_b0);
	record = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_ac.s32);
	state = ((HE_ACTION_RECORD*) event)->action_state;
	if (state == -2 || record == 0 || e == 0 || e->slot_index.u16 == 0xffff) {
		he_FreeHandlungsEinheit(event);
		return;
	}
	switch (state) {
	case 0:
		((void (*)(char* e, int a, int id, char* rec))
			 he_AssignActionSlot)((char*) e, 0, record->entity_index.u16, event);
		cm_SendCancelCharacterActions(record->entity_id.s32);
		ch_StartMovement(
			record->entity_id.s32,
			e->entity_id.s32,
			-1,
			0,
			1,
			"BetriebsPr\xfc"
			"fung"
		);
		*(GM_CLOCK_TIMESTAMP*) (event + 0x52) = *(GM_CLOCK_TIMESTAMP*) &gm_ClockTimestampNow;
		gm_AddTime((int*) (event + 0x52), 0, 10, 0);
		((HE_ACTION_RECORD*) event)->action_state = 1;
		return;
	case 1:
		*(GM_CLOCK_TIMESTAMP*) (event + 0x52) = *(GM_CLOCK_TIMESTAMP*) &gm_ClockTimestampNow;
		gm_AddTime((int*) (event + 0x52), 0, 4, 0);
		p = record->character_instance.p;
		if (*(int*) (p + 0x128)) {
			((HE_ACTION_RECORD*) event)->action_state = 1;
			return;
		}
		f = (100.0f - (float) gm_GetEntityMood((char*) e)) * 0.01f;
		found = 0;
		for (q = gm_ff_Objekt(0, 2, 7, 4, 0x1d); q != 0; q = gm_fn_Objekt()) {
			if (q->f_1c.s32 == e->entity_id.s32 && q->condition_percent.u8 < 0x50) {
				found = 1;
				break;
			}
		}
		if (!(f > 0.2) && found == 0) {
			io_sprintf(buf, 0x1a76, e->slot_index.u16, e);
			a = (*&(
					   (ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			)[((HE_ACTION_RECORD*) event)->house]
					   .entity_id);
			he_PostEntityMessage(a, a, buf, 0, 0x5f0, "_NACHRICHTEN_HS_88");
			io_sprintf(buf, 0x1a78, ((HE_ACTION_RECORD*) event)->house, e);
			b = (*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[e->slot_index.u16].entity_id);
			he_MessageBoxQuickjump(b, b, buf, 0, 0x5f0, e->entity_id.s32, -1, 0, "_NACHRICHTEN_HS_86");
			((HE_ACTION_RECORD*) event)->action_state = 2;
			return;
		}
		x = (gm_CalculateGebaeudeValue((char*) e, 100) * f * 0.07f);
		cm_RequestTransferCurrencyNoKill(
			(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) event)->house]
				   .entity_id),
			(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[e->slot_index.u16].entity_id),
			0,
			x
		);
		type =
			(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) event)->house]
				   .entity_type);
		if (type == 6 || type == 7) {
			io_sprintf(buf, 0x1a75, x, e->slot_index.u16, e);
			a = (*&(
					   (ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			)[((HE_ACTION_RECORD*) event)->house]
					   .entity_id);
			he_PostEntityMessage(a, a, buf, 0, 0x5f0, "_NACHRICHTEN_HS_87");
		}
		type = (*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[e->slot_index.u16].entity_type);
		if (type == 6 || type == 7) {
			io_sprintf(buf, 0x1a77, ((HE_ACTION_RECORD*) event)->house, e, x);
			b = (*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[e->slot_index.u16].entity_id);
			he_MessageBoxQuickjump(b, b, buf, 0, 0x5f0, e->entity_id.s32, -1, 0, "_NACHRICHTEN_HS_86");
		}
		((HE_ACTION_RECORD*) event)->action_state = 2;
		return;
	case 2:
		((void (*)(char* e, int a, int id, char* rec)) he_AssignActionSlot)((char*) e, 0, record->entity_index.u16, 0);
		cm_SendCancelCharacterActions(record->entity_id.s32);
		ch_StartMovement(
			record->entity_id.s32,
			((HE_ACTION_RECORD*) event)->f_b4.s32,
			((HE_ACTION_RECORD*) event)->f_b8,
			0,
			0,
			"BetriebsPr\xfc"
			"fung"
		);
		he_FreeHandlungsEinheit(event);
		return;
	}
}

/* ADDRESS: GOLDDETL 0x0053a480 */
/* ADDRESS: GOLDDE 0x0054be20 */
void he_AllocMultiActorAction(char* action)
{
	if ((action[0x78] & 4) == 0) {
		((HE_ACTION_RECORD*) action)->f_d4 = -1;
		action[0xdc] = 0;
		*(GM_CLOCK_TIMESTAMP*) (action + 0x44) = gm_ClockTimestampNow;
		*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (action + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(0, action);
	}
}

/* ADDRESS: GOLDTL 0x00554170 */
/* ADDRESS: GOLDDE 0x0054bec0 */
/* ADDRESS: GOLD 0x0054c110 */
/* ADDRESS: GOLDDETL 0x0053a520 */
void he_RunUmlandPatrol(char* obj)
{
	int _dummy_reg_60;
	int _cond_179;
	unsigned char msg[0x114];
	GM_CLOCK_TIMESTAMP stamp;
	GM_CLOCK_TIMESTAMP* time;
	char* rec;
	register char* found;
	char* iter;
	int count;
	char* act;
	unsigned short h_found;
	unsigned short h_obj;
	int i;
	int j;
	int state;
	int added;
	_dummy_reg_60 = 0;
	count ^= count;

	found = 0;
	added = 0;

	if (((HE_ACTION_RECORD*) obj)->action_state == -2) {
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 4) {
			he_FreeHandlungsEinheit(obj);
			return;
		}
		((HE_ACTION_RECORD*) obj)->action_state = 5;
		added = 1;
	}
	state = ((HE_ACTION_RECORD*) obj)->action_state;
	if (state == -1) {
		he_FreeHandlungsEinheit(obj);
		return;
	}
	if (!(((HE_ACTION_RECORD*) obj)->flags.u8 & 4)) {
		time = (GM_CLOCK_TIMESTAMP*) (obj + 0x52);
		*time = gm_ClockTimestampNow;
		switch (state) {
		default:
			return;
		case 0:
			iter = obj + 0x8c;
			for (count = 6; count != 0; count--) {
				rec = gm_LookupEntityRecordById(*(int*) iter);
				if (rec != 0 && *(int*) (rec + 0x184) != 0) {
					he_AssignActionSlot(0, 0, *(unsigned short*) rec, (unsigned char*) obj);
					cm_SendCancelCharacterActions(*(int*) (rec + 4));
					ch_StartMovement(*(int*) (rec + 4), -1, -1, (int) (obj + 0xac), 1, (char*) ((int) "Patrol"));
				}
				iter += 4;
			}
			gm_AddTime(time, 0, 5, 0);
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(1, obj);
			return;
		case 1:
			iter = obj + 0x8c;
			do {
				rec = gm_LookupEntityRecordById(*(int*) iter);
				if (rec != 0 && *(int*) (rec + 0x184) != 0) {
					if (*(int*) (*(char**) (rec + 0x184) + 0x128) != 0) {
						gm_AddTime(time, 0, 4, 0);
						((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(1, obj);
						return;
					}
				}
				count++;
				iter += 4;
			} while (count < 6);
			*(GM_CLOCK_TIMESTAMP*) (obj + 0x44) = gm_ClockTimestampNow;
			gm_AddTime(time, 0, 0xa, 0);
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(2, obj);
			return;
		case 2:
			stamp = *(GM_CLOCK_TIMESTAMP*) (obj + 0x44);
			gm_AddTime(&stamp, 0x18, 0, 0);
			if (gm_VergleicheDatum(&gm_ClockTimestampNow, &stamp) > 0) {
				gm_AddTime(time, 0, 2, 0);
				((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(5, obj);
				return;
			}
			found = he_ff_Handlung(1, 0, 0x48);
			added = (int) found;
			act = 0;
			if (found != 0) {
				do {
					if (strcmp(obj + 0xac, found + 0xac) == 0 &&
						((HE_ACTION_RECORD*) obj)->house != ((HE_ACTION_RECORD*) found)->house) {
						act = found;
						break;
					}
					found = he_fn_Handlung();
					added = (int) found;
				} while (found != 0);
			}
			found = act;
			if (found != 0 && gm_RandomMod(2) != 0) {
				h_found = ((HE_ACTION_RECORD*) found)->house;
				h_obj = ((HE_ACTION_RECORD*) obj)->house;
				if (h_found != h_obj) {
					memset(msg, 0, sizeof(msg));
					((CM_CUTSCENE_HEADER*) msg)->cutscene_type = 3;
					((CM_CUTSCENE_HEADER*) msg)->flags = (char) 0xa2;
					((CM_CUTSCENE_PACKET_03*) msg)->building_entity_id = -1;
					((CM_CUTSCENE_HEADER*) msg)->participant_count = 2;
					msg[0x7c] = 4;
					((CM_CUTSCENE_PACKET_03*) msg)->sender_entity_id =
						*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + gm_LocalPlayerSlot * 0x21c + 4);
					((CM_CUTSCENE_PACKET_03*) msg)->actor_entity_id =
						*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + h_obj * 0x21c + 4);
					((CM_CUTSCENE_PACKET_03*) msg)->target_entity_id =
						*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + h_found * 0x21c + 4);
					for (i = 0; i < 0x10; i++) {
						*(int*) (msg + 0xc0 + i * 4) = -1;
						*(int*) (msg + 0x80 + i * 4) = -1;
					}
					for (j = 0, i = 0; i < 8; i++) {
						if (j >= 6) {
							break;
						}
						if (*(int*) ((char*) added + 0x8c + i * 4) != -1) {
							*(int*) (msg + 0x80 + j * 4) = *(int*) ((char*) added + 0x8c + i * 4);
							j++;
						}
					}
					for (j = 0, i = 0; i < 6; i++) {
						if (j >= 6) {
							break;
						}
						if (*(int*) (obj + 0x8c + i * 4) != -1) {
							*(int*) (msg + 0xc0 + j * 4) = *(int*) (obj + 0x8c + i * 4);
							j++;
						}
					}
					((CM_CUTSCENE_PACKET_03*) msg)->cart_object_id_0 = -1;
					((CM_CUTSCENE_PACKET_03*) msg)->cart_object_id_1 = -1;
					((CM_CUTSCENE_PACKET_03*) msg)->cart_object_id_2 = -1;
					((CM_CUTSCENE_PACKET_03*) msg)->target_building_id = ((HE_ACTION_RECORD*) obj)->f_cc.s32;
					*(GM_CLOCK_TIMESTAMP*) (msg + 0x18) = gm_ClockTimestampNow;
					gm_AddTime((GM_CLOCK_TIMESTAMP*) (msg + 0x18), 0, 0x1e, 0);
					((HE_ACTION_RECORD*) obj)->f_d8 = cm_EnqueueStagedPacket(msg);
					((HE_ACTION_RECORD*) obj)->action_state = 3;
					gm_AddTime(time, 0, 0xa, 0);
					((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(3, obj);
					return;
				}
			}
		not_found:
			gm_AddTime(time, 0, 0xa, 0);
			if (d3_CurrentContextIndex == 0) {
				rec = d3_FindObject(0, 0x140, 0, obj + 0xac);
				if (rec != 0) {
					float pos[4];

					d3r_World(rec, rec + 0x4c, pos);
					he_CharacterBehavior(obj, (int) pos);
				}
			}
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(2, obj);
			return;
		case 3:
			gm_AddTime(time, 0, 1, 0);
			if (cm_GetCommandStatus(((HE_ACTION_RECORD*) obj)->f_d8) == 0) {
				((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(3, obj);
				return;
			}
			rec = cm_GetCommandResult(((HE_ACTION_RECORD*) obj)->f_d8);
			if (rec == 0) {
				((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(5, (obj));
				return;
			}
			((HE_ACTION_RECORD*) obj)->f_d4 = *(int*) rec;
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(4, obj);
			return;
		case 4:
			gm_AddTime(time, 0, 5, 0);
			if (cut_FindCutsceneById(((HE_ACTION_RECORD*) obj)->f_d4) != 0) {
				((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(4, obj);
				return;
			}
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(5, obj);
			return;
		case 5:
			iter = obj + 0x8c;
			for (count = 6; count != 0; count--) {
				rec = gm_LookupEntityRecordById(*(int*) iter);
				_cond_179 = (rec != 0);
				if ((_cond_179) && (*(int*) (rec + 0x184) != 0)) {
					he_AssignActionSlot(0, 0, *(unsigned short*) rec, 0);
					cm_SendCancelCharacterActions(*(int*) (rec + 4));
					ch_StartMovement(
						*(int*) (rec + 4),
						((HE_ACTION_RECORD*) obj)->f_cc.s32,
						((HE_ACTION_RECORD*) obj)->f_d0.s32,
						0,
						0,
						(char*) ((int) "Patrol")
					);
				}
				iter += 4;
			}
			gm_AddTime(time, 0, 2, 0);
			if (added) {
				he_FreeHandlungsEinheit(obj);
				return;
			}
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
			return;
		}

		return;
	}
	return;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0054c710 */
/* ADDRESS: GOLDDE 0x0054c4c0 */
void he_InitTimedActionState(char* p)
{
	int z;

	*(struct blk14*) (p + 0x52) = (*(struct blk14*) &(*(int*) (&gm_ClockTimestampNow)));
	z = 0;
	*(short*) (p + 0x56) = 10;
	*(int*) (p + 0x58) = z;
	*(int*) (p + 0x5c) = z;
	*(int*) (p + 0xac) = z;
	*(int*) (p + 0xb0) = z;
	*(int*) (p + 0xb4) = z;
}

#else
/* ADDRESS: GOLDDETL 0x0053ab20 */
void he_StartSimUnfall(char* e)
{
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	*(short*) (e + 0x56) = 10;
	*(int*) (e + 0x58) = 0;
	*(int*) (e + 0x5c) = 0;
	*(int*) (e + 0xac) = 0;
	*(int*) (e + 0xb0) = 0;
	*(int*) (e + 0xb4) = 0;
}

#endif
/* ADDRESS: GOLDDETL 0x0053ab70 */
/* ADDRESS: GOLDDE 0x0054c510 */
int he_IsEntityEligibleForAccident(unsigned short* e)
{
	int ok;
	char* c;

	ok = 1;
	if (*e == 0xffff) {
		ok = 0;
	}
	c = (char*) e;
	if (c[8] == 0) {
		ok = 0;
	}
	if (c[2] == 0 && ok && *(int*) (c + 0x16c) != 0 && *(int*) (c + 0x184) != 0 &&
		*(int*) (*(int*) (c + 0x184) + 0x2c) == *(int*) (*(int*) (c + 0x16c) + 1)) {
		return ai_IsDummyNPCActive(e);
	}
	return 0;
}

/* One step of the accident simulation: walks twelve players in a
 * pseudo-random order and rolls an accident for each. */
/* ADDRESS: GOLDDETL 0x0053abd0 */
/* ADDRESS: GOLD 0x0054c7c0 */
/* ADDRESS: GOLDDE 0x0054c570 */
void RunSimUnfall(char* s)
{
	float f;
	int count;
	int r;
	int steps[16];
	char buf[0x200];
	int idx;
	float x;
	float y;
	Player_RunSimUnfall* p;

	if (((HE_ACTION_RECORD*) s)->action_state == -2) {
		he_FreeHandlungsEinheit(s);
		return;
	}
	io_sprintf(
		buf,
		(int) "-------> RunSimUnfall: calculating at <Day = %i Time = %i.2:%i.2>",
		((Clock*) &gm_ClockTimestampNow)->day,
		((Clock*) &gm_ClockTimestampNow)->hour,
		((Clock*) &gm_ClockTimestampNow)->minute
	);
	if (((HE_ACTION_RECORD*) s)->f_b0 == 0) {
		steps[0] = 1;
		steps[1] = 3;
		steps[2] = 5;
		steps[3] = 7;
		steps[4] = 11;
		steps[5] = 13;
		steps[6] = 17;
		steps[7] = 19;
		steps[8] = 0x2ed;
		steps[9] = 0x2ef;
		steps[10] = 0x2f3;
		steps[11] = 0x2f5;
		steps[12] = 0x2f9;
		steps[13] = 0x2fb;
		steps[14] = 0x2fd;
		steps[15] = 0x2ff;
		((HE_ACTION_RECORD*) s)->f_b0 = steps[gm_RandomMod(16)];
		((HE_ACTION_RECORD*) s)->f_ac.s32 = gm_RandomMod(0x300);
	}
	if (((HE_ACTION_RECORD*) s)->action_state != 0) {
		return;
	}
	idx = ((HE_ACTION_RECORD*) s)->f_ac.s32;
	count = 12;
	do {
		p = &((Player_RunSimUnfall*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx];
		if (he_IsEntityEligibleForAccident((unsigned short*) p) != 0 &&
			((Player_RunSimUnfall*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].home->x27 != 0xffff) {
			f = gm_RandomFloat01() * 100.0f;
			r = gm_GetBuildingTechEffect(
				((Player_RunSimUnfall*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].home,
				2,
				1
			);
			x = r * 0.0125f;
			if (25.0f - 20.0f * x > f) {
				y =
					(((((2.0f - x) > (0.0f)) ? (2.0f - x) : (0.0f))) < (2.0f)
						 ? ((((2.0f - x) > (0.0f)) ? (2.0f - x) : (0.0f)))
						 : (2.0f));
				f = gm_ApplyEntityHealthDelta(idx, -50 - gm_RandomMod((y * 255.0f + 1.0f)));
				he_HandleAccidentOutcome(
					(int) s,
					(char*) p,
					(char*) &(
						(Player_RunSimUnfall*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[((Player_RunSimUnfall*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].home->x27],
					(char*) ((Player_RunSimUnfall*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].home,
					f,
					0
				);
			}
		}
		idx = (((HE_ACTION_RECORD*) s)->f_b0 + idx) % 0x300;
		(((HE_ACTION_RECORD*) s)->f_b4.s32)++;
	} while (--count != 0);
	((HE_ACTION_RECORD*) s)->f_ac.s32 = idx;
	if (((HE_ACTION_RECORD*) s)->f_b4.s32 >= 0x300) {
		((HE_ACTION_RECORD*) s)->f_ac.s32 = 0;
		((HE_ACTION_RECORD*) s)->f_b0 = 0;
		((HE_ACTION_RECORD*) s)->f_b4.s32 = 0;
		((Clock*) (s + 0x52))->day++;
		((Clock*) (s + 0x52))->minute = 0;
		((Clock*) (s + 0x52))->hour = 10;
		return;
	}
	gm_AddTime((Clock*) (s + 0x52), 0, 0x1e, 0);
	if (((Clock*) (s + 0x52))->hour >= 0x12) {
		((Clock*) (s + 0x52))->minute = 0;
		((Clock*) (s + 0x52))->hour = 10;
		((Clock*) (s + 0x52))->day++;
	}
}

/* ADDRESS: GOLDDETL 0x0053aed0 */
/* ADDRESS: GOLDDE 0x0054c870 */
void he_StartPacht(char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(e + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) e)->due_hour.s16 = 9;
		((HE_ACTION_RECORD*) e)->due_minute = 0;
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, e);
	}
}

/* ADDRESS: GOLDTL 0x00554b90 */
/* ADDRESS: GOLD 0x0054cb30 */
/* ADDRESS: GOLDDETL 0x0053af40 */
/* ADDRESS: GOLDDE 0x0054c8e0 */
void he_RunPacht(char* e)
{
	int _dummy_reg_57;
	int _dummy_reg_72 = 0;
	int _cond_204;
	struct {
		int n;
		int ids[8];
	} L;
	int n;
	unsigned char msg[0x114];
	int vals[8];
	char buf[0x200];
	HE_LEASE_HOUSE_VIEW* h;
	register int i;
	int m;
	int k;
	int v;
	int r;
	_dummy_reg_57 = 0;
	_dummy_reg_72 = 0;

	_cond_204 = (((HE_ACTION_RECORD*) e)->action_state == -1);
	if (_cond_204) {
		he_FreeHandlungsEinheit(e);
		return;
	}
	if ((e[0x78] & 4) != 0) {
		return;
	}
	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		r = (int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (!r) {
			cm_SendSetHE(-1, e);
			return;
		}
		io_sprintf(buf, 0x11be, r, ((HE_ACTION_RECORD*) e)->f_b0);
		for (i = 0; i < 768; i++) {
			h = &((HE_LEASE_HOUSE_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];

			if ((h->type == 6 || h->type == 7) && h->level > 0) {
				he_PostEntityMessage(h->handle, h->handle, buf, 0, 0x601, 0);
			}
		}
		(((HE_ACTION_RECORD*) e)->due_year)++;
		((HE_ACTION_RECORD*) e)->due_hour.s16 = 0xd;
		((HE_ACTION_RECORD*) e)->due_minute = 0x1e;
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(1, e);
		return;
	case 1:
		memset(L.ids, 0xff, sizeof(L.ids));
		memset(vals, 0, sizeof(vals));
		memset(msg, 0, sizeof(msg));
		n = 0;
		memset(&L.n, 0, sizeof(L.n));
		for (i = 0; i < 768; i++) {
			h = &((HE_LEASE_HOUSE_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];

			if (!(n >= 8)) {
				if ((h->type == 6 || h->type == 7) && h->level > 0 && h->busy == 0 &&
					gm_AccumulateTyped2((int) h) >= ((HE_ACTION_RECORD*) e)->f_b0) {
					((int*) (msg + 0x34))[n] = h->handle;
					n++;
				}
			}
			else {
				break;
			}
		}
		L.n = n;
		for (i = 0; i < 768; i++) {
			if (((HE_LEASE_HOUSE_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].level > 0 &&
				((HE_LEASE_HOUSE_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].busy == 0 &&
				(((HE_LEASE_HOUSE_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].type == 5 ||
				 ((HE_LEASE_HOUSE_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].type == 3 ||
				 ((HE_LEASE_HOUSE_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].type == 4)) {
				v = gm_AccumulateTyped2(
					(int) &((HE_LEASE_HOUSE_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]
				);
				if (v >= ((HE_ACTION_RECORD*) e)->f_b0) {
					for (k = 0; k < 8; k++) {
						if (L.ids[k] == -1) {
							goto put;
						}
						if (v > vals[k]) {
							goto shift;
						}
					}
					continue;
				shift:
					if (k < 7) {
						for (m = 7; m > k; m--) {
							L.ids[m] = L.ids[m - 1];
							vals[m] = vals[m - 1];
						}
						n = L.n;
					}
				put:
					L.ids[k] = ((HE_LEASE_HOUSE_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].handle;
					vals[k] = v;
				}
			}
		}
		for (k = 0; k < 8; k++) {
			if (n >= 8) {
				break;
			}
			if (L.ids[k] != -1) {
				((int*) (0x34 + msg))[n] = L.ids[k];
				n++;
			}
		}
		if (n != 0) {
			((CM_CUTSCENE_HEADER*) msg)->cutscene_type = 0xa;
			((CM_CUTSCENE_HEADER*) msg)->flags = 0x22;
			*(volatile int*) (msg + 0x14) = -1;
			((CM_CUTSCENE_HEADER*) msg)->participant_count = (unsigned char) n;
			{
				*(int*) (msg + 0xc) =
					((HE_LEASE_HOUSE_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].handle;
			}
			*(int*) (msg + 0x80) = ((HE_ACTION_RECORD*) e)->f_b0;
			*(int*) (msg + 0x7c) = ((HE_ACTION_RECORD*) e)->f_ac.s32;
			*(int*) (0x84 + msg) = 0;
			*(HE_LEASE_CLOCK_STAMP*) (msg + 0x18) = (*(HE_LEASE_CLOCK_STAMP*) &gm_ClockTimestampNow);
			gm_AddTime(msg + 0x18, 0, 0x1e, 0);
			cm_EnqueueStagedPacket(msg);
		}
		*(HE_LEASE_CLOCK_STAMP*) (e + 0x52) = (*(HE_LEASE_CLOCK_STAMP*) &gm_ClockTimestampNow);
		gm_AddTime(0x52 + e, 0x18, 0, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
		return;
	}
}

/* ADDRESS: GOLDDETL 0x0053b280 */
/* ADDRESS: GOLDDE 0x0054cc20 */
void he_InitAction0x69(char* e)
{
	*(struct pos14*) (e + 0x52) = *(struct pos14*) (e + 0x44);
	*(int*) (e + 0x70) = 0;
	*(int*) (e + 0xb4) = 0;
}

/* ADDRESS: GOLDTL 0x00554f00 */
/* ADDRESS: GOLDDETL 0x0053b2b0 */
/* ADDRESS: GOLDDE 0x0054cc50 */
/* ADDRESS: GOLD 0x0054cea0 */
void he_RunTitelVergabe(char* obj)
{
	ENTITY_RECORD_VIEW* p;
	char* h;
	ENTITY_RECORD_VIEW* rec;
	char* name;
	int title;

	rec = &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) obj)->house];
	if (gm_LocalPlayerSlot != ((HE_ACTION_RECORD*) obj)->house) {
		return;
	}
	if (gm_InWorldHud == 0) {
		return;
	}
	name = obj + 0x52;
	if (gm_VergleicheDatum(name, ((char*) &gm_ClockTimestampNow)) == 1) {
		return;
	}
	p = (ENTITY_RECORD_VIEW*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) obj)->f_b0);
	if (((HE_ACTION_RECORD*) obj)->action_state == -2 || ((HE_ACTION_RECORD*) obj)->action_state == -1 ||
		rec->entity_index == 0xffff || p == 0) {
		if (*(int*) (obj + 0x74) != 0) {
			he_CloseForm(obj);
		}
		he_FreeHandlungsEinheit(obj);
		return;
	}
	switch (((HE_ACTION_RECORD*) obj)->action_state) {
	case 0:
		if (*(char**) (obj + 0x74) == 0) {
			if (p == rec) {
				he_OpenForm(obj, 0, 0, "SPECIAL\\TITEL", 0x5fd);
			}
			else {
				he_OpenForm(obj, 0, 0, "SPECIAL\\TITEL_ANDERE", 0x5fe);
			}
		}

		h = *(char**) (obj + 0x74);
		if (h == 0) {
			he_FreeHandlungsEinheit(obj);
			return;
		}
		d2_CenterDialogWindows(*(int*) (h + 8));
		d2_SetForm(*(int*) (*(char**) (obj + 0x74) + 8), 1);
		if (p == rec) {
			if (((HE_ACTION_RECORD*) obj)->f_b4.s32 == 0) {
				cm_BeginPacketFieldDelta((char*) p, p->entity_id);
				cm_AppendPacketFieldDelta(1, 1, 0xd, obj + 0xac);
				cm_RequestChangeAttribute();
				((HE_ACTION_RECORD*) obj)->f_b4.s32 = 1;
			}
			if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 9) {
				io_Text((char*) (0x42a3), name);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 8) {
				io_Text((char*) (0x42a1), name);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 7) {
				io_Text((char*) (0x429f), name);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] != 2) {
				io_Text(
					(char*) (0x1617),
					&((char*) gm_TownBaseBlock.gm_TownTable + 0x20)[gm_ActiveTownIndex * 0x2f4],
					name,
					p->entity_index,
					(p->gender == 0) ? (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] + 0x114)
									 : (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] + 0x11e)
				);
			}
			else {
				if (p->gender == 0) {
					title = 0x116;
				}
				else {
					title = 0x120;
				}
				io_Text(
					(char*) (0x1618),
					&((char*) gm_TownBaseBlock.gm_TownTable + 0x20)[gm_ActiveTownIndex * 0x2f4],
					name,
					p->entity_index,
					title
				);
			}
			if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 2) {
				snd_SpeechQueued(-7, 0, "FanfarePositivHeldenhaftKurz", 0, 0x64);
				snd_SpeechQueued(-8, 0, "_VERLEIHUNG_BUERGERRECHT", 0, 0xfa);
				snd_SpeechQueued(
					-8,
					0,
					(p->gender == 0) ? "_TITEL_MAENNLICH" : "_TITEL_WEIBLICH",
					((HE_ACTION_RECORD*) obj)->f_ac.u8[0],
					0x64
				);
				snd_SpeechQueued(-7, 0, "MausclickLinks_s_01", -1, 0);
			}
			else {
				if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] <= 3) {
					snd_SpeechQueued(-7, 0, "FanfarePositivHeldenhaftKurz", 0, 0x64);
				}
				else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] < 6) {
					snd_SpeechQueued(-7, 0, "FanfarePositivHeldenhaftMittel", 0, 0x64);
				}
				else {
					snd_SpeechQueued(-7, 0, "FanfarePositivHeldenhaftLang", 0, 0x64);
				}
				if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] < 7) {
					snd_SpeechQueued(-8, 0, "_VERLEIHUNG_TITEL", 0, 0xfa);
					snd_SpeechQueued(
						-8,
						0,
						(p->gender == 0) ? "_TITEL_MAENNLICH" : "_TITEL_WEIBLICH",
						((HE_ACTION_RECORD*) obj)->f_ac.u8[0],
						0x64
					);
				}
				else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 7) {
					snd_SpeechQueued(-7, 0, "_VERLEIHUNG_TITEL_ERHALTEN_HS_02", -1, 0x64);
				}
				else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 8) {
					snd_SpeechQueued(-7, 0, "_VERLEIHUNG_TITEL_ERHALTEN_HS_03", -1, 0x64);
				}
				else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 9) {
					snd_SpeechQueued(-7, 0, "_VERLEIHUNG_TITEL_ERHALTEN_HS_04", -1, 0x64);
				}
				snd_SpeechQueued(-7, 0, "MausclickLinks_s_01", -1, 0);
			}
		}
		else {
			if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 9) {
				if (p->gender == 0) {
					title = 0x11d;
				}
				else {
					title = 0x127;
				}
				io_Text((char*) (0x42a4), p->entity_index, title, p->entity_index);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 8) {
				if (p->gender == 0) {
					title = 0x11c;
				}
				else {
					title = 0x126;
				}
				io_Text((char*) (0x42a2), p->entity_index, title, p->entity_index);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 7) {
				if (p->gender == 0) {
					title = 0x11b;
				}
				else {
					title = 0x125;
				}
				io_Text((char*) (0x42a0), p->entity_index, title, p->entity_index);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] != 2) {
				io_Text(
					(char*) (0x161a),
					p->entity_index,
					p->entity_index,
					(p->gender == 0) ? (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] + 0x114)
									 : (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] + 0x11e),
					p->entity_index
				);
			}
			else {
				io_Text((char*) (0x161b), p->entity_index);
			}
			if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 2) {
				snd_SpeechQueued(-8, 0, "_VERLEIHUNG_BUERGERRECHT_KONKURENT", 0, 0x64);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] < 7) {
				snd_SpeechQueued(-8, 0, "_VERLEIHUNG_TITEL_KONKURENT", 0, 0x64);
				snd_SpeechQueued(
					-8,
					0,
					(p->gender == 0) ? "_TITEL_MAENNLICH" : "_TITEL_WEIBLICH",
					((HE_ACTION_RECORD*) obj)->f_ac.u8[0],
					0x64
				);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 7) {
				snd_SpeechQueued(-7, 0, "_VERLEIHUNG_TITEL_FB_HS_02", -1, 0x64);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 8) {
				snd_SpeechQueued(-7, 0, "_VERLEIHUNG_TITEL_FB_HS_03", -1, 0x64);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 9) {
				snd_SpeechQueued(-7, 0, "_VERLEIHUNG_TITEL_FB_HS_04", -1, 0x64);
			}
		}

		d2_SetForm(*(int*) (*(char**) (obj + 0x74) + 8), 2);
		io_Text((char*) (0x161c));
		((HE_ACTION_RECORD*) obj)->action_state = 1;
		break;
	case 1:
		h = *(char**) (obj + 0x74);
		if (h == 0) {
			((HE_ACTION_RECORD*) obj)->action_state = 0;
			return;
		}
		if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (h + 8) && d2_UiActionModalActive == 0) {
			return;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION) {
			he_CloseForm(obj);
			he_FreeHandlungsEinheit(obj);
			return;
		}
		if (d2_UiActionModalActive == 0) {
			return;
		}
		if (tp_d2_ActiveHudSlot != (int) h) {
			return;
		}
		d2_UiActionModalActive = 0;
		he_CloseForm(obj);
		he_FreeHandlungsEinheit(obj);
		break;
	}
}

/* ADDRESS: GOLDDETL 0x0053b7f0 */
/* ADDRESS: GOLDDE 0x0054d190 */
void he_AllocSimWirtshaus(char* e)
{
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	*(short*) (e + 0x56) = 0x16;
	*(int*) (e + 0x58) = 0x1e;
	*(int*) (e + 0x5c) = 0;
	*(int*) (e + 0xac) = 0;
	*(int*) (e + 0xb0) = 0;
}

/* ADDRESS: GOLDTL 0x00555490 */
/* ADDRESS: GOLDDETL 0x0053b840 */
/* ADDRESS: GOLDDE 0x0054d1e0 */
int gm_FindMatchingSimEntry(ENTITY_SLOT* o, struct SIM_ENTITY_ENTRY* tab, int* out)
{
	int i;

	if (o->entity_index.u16 != 0xffff && o->health.c != 0 && o->entity_state.c == 0 && o->character_instance.p != 0 &&
		ai_IsNPCActive((char*) o) != 0) {
		for (i = 0; i < 16; i++) {
			if (tab[i].e == 0) {
				return 0;
			}
			if (*(int*) (tab[i].e + 1) == *(int*) (o->character_instance.p + 0x2c) &&
				*(unsigned short*) (tab[i].e + 0x27) != 0xffff) {
				*out = i;
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00555510 */
/* ADDRESS: GOLD 0x0054d4b0 */
/* ADDRESS: GOLDDETL 0x0053b8c0 */
/* ADDRESS: GOLDDE 0x0054d260 */
void he_RunSimWirtshaus(char* action)
{
	struct {
		unsigned char* p0;
		char* p4;
		char* p8;
	} ent[16];
	int pr[3];
	int count;
	int dst;
	int idx;
	int mx;
	struct {
		int a;
		int b;
	} we;
	int i;
	int k;
	OBJECT_INSTANCE* q;

	if (((HE_ACTION_RECORD*) action)->action_state == -2) {
		he_FreeHandlungsEinheit(action);
		return;
	}
	count = sizeof(ent);
	dst = (int) ent;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (dst);
		int fill_len_ = (int) (count);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, dst               ; edi = destination
		mov ebx, count             ; ebx = byte count
		xor eax, eax               ; fill value 0
		lea ecx, [edi+edi*2]       ; ecx = 3 * destination
		and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx               ; bytes left after the head
		jle short fill_done_555510 ; too short for the aligned path: do it all bytewise
		rep stosb                  ; fill one byte at a time
		mov ecx, ebx               ; ecx = bytes after the head
		and ebx, 3                 ; ebx = tail bytes
		shr ecx, 2                 ; ecx = whole dwords
		rep stosd                  ; fill four bytes at a time
	fill_done_555510:
		add ecx, ebx               ; ecx = remaining bytes
		rep stosb                  ; fill one byte at a time
	}
	/* clang-format on */
#endif

	i = 0;
	ent[0].p0 = (unsigned char*) gm_StartFilteredEntitySearch(1, 5, 0x16);
	while (ent[i].p0 != 0 && i < 0x10) {
		q = gm_ff_Objekt(*(int*) (ent[i].p0 + 0x5d), 2, 0, 0x2a, 6);
		if (q != 0) {
			ent[i].p4 = (char*) ((OBJECT_INSTANCE * (*)(int, ...)) gm_ff_Objekt)(q->children, 1, 0, 0x179);
			ent[i].p8 = (char*) ((OBJECT_INSTANCE * (*)(int, ...)) gm_ff_Objekt)(q->children, 1, 0, 0x17a);
		}
		i++;
		ent[i].p0 = (unsigned char*) gm_FindNextFilteredEntity();
	}
	if (((HE_ACTION_RECORD*) action)->action_state != 0) {
		return;
	}
	i = ((HE_ACTION_RECORD*) action)->f_ac.s32;
	we.b = i + 0x180;
	for (; i < we.b; i++) {
		if (gm_FindMatchingSimEntry(
				(ENTITY_SLOT*) ((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]),
				(struct SIM_ENTITY_ENTRY*) ent,
				&idx
			) != 0) {
			pr[1] = (gm_GetSeasonPrice(0x179, ((char) gm_ActiveTownIndex)) * 1.5);
			pr[0] = (gm_GetSeasonPrice(0x17a, ((char) gm_ActiveTownIndex)) * 1.5);
			pr[2] = ((int (*)(unsigned short)) gm_RandomMod)(4) + 3;
			we.a = gm_AccumulateTyped2(
				(int) ((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i])
			);
			mx = (pr[1] > pr[0]) ? pr[1] : pr[0];
			k = idx;
			if ((float) we.a > (float) mx * 0.65f && ent[k].p4 != 0 && ent[k].p8 != 0) {
				if ((unsigned short) gm_RandomMod(2) != 0) {
					cm_SendLogAction((unsigned int) "SIM_WIRTSHAUS");
					cm_SendSellObjekt(-1, *(int*) (ent[k].p4 + 6), 0x179, 1, ((char) gm_ActiveTownIndex), 0);
					cm_RequestTransferCurrencyNoKill(
						-1,
						*(unsigned int*) ((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i] +
										  4),
						((char) gm_ActiveTownIndex),
						((float) pr[1] * 0.65f)
					);
					cm_RequestTransferCurrencyNoKill(
						*(unsigned int*) ((char*) &(
											  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
										  )[*(unsigned short*) (ent[k].p0 + 0x27)] +
										  4),
						-1,
						((char) gm_ActiveTownIndex),
						pr[1]
					);
					cm_BeginPacketFieldDelta((char*) ent[k].p0, *(int*) (ent[k].p0 + 1));
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(4, 1, (((char*) ent[k].p0 - cm_AttrDeltaBase) + 0x65), &pr[1]);
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_AttrDeltaBase) + 0x6b), &pr[2]);
					cm_RequestChangeAttribute();
					cm_SendTraceEnd((unsigned int) "SIM_WIRTSHAUS");
					cm_BeginPacketFieldDelta((char*) ent[k].p0, *(int*) (ent[k].p0 + 1));
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_AttrDeltaBase) + 0x69), &pr[2]);
					cm_RequestChangeAttribute();
				}
				else {
					cm_SendLogAction((unsigned int) "SIM_WIRTSHAUS");
					cm_SendSellObjekt(-1, *(int*) (ent[k].p8 + 6), 0x17a, 1, ((char) gm_ActiveTownIndex), 0);
					cm_RequestTransferCurrencyNoKill(
						-1,
						*(unsigned int*) ((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i] +
										  4),
						((char) gm_ActiveTownIndex),
						((float) pr[0] * 0.65f)
					);
					cm_RequestTransferCurrencyNoKill(
						*(unsigned int*) ((char*) &(
											  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
										  )[*(unsigned short*) (ent[k].p0 + 0x27)] +
										  4),
						-1,
						((char) gm_ActiveTownIndex),
						pr[0]
					);
					cm_BeginPacketFieldDelta((char*) ent[k].p0, *(int*) (ent[k].p0 + 1));
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(4, 1, (((char*) ent[k].p0 - cm_AttrDeltaBase) + 0x65), &pr[0]);
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_AttrDeltaBase) + 0x6b), &pr[2]);
					cm_RequestChangeAttribute();
					cm_SendTraceEnd((unsigned int) "SIM_WIRTSHAUS");
					cm_BeginPacketFieldDelta((char*) ent[k].p0, *(int*) (ent[k].p0 + 1));
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_AttrDeltaBase) + 0x69), &pr[2]);
					cm_RequestChangeAttribute();
				}
			}
			else if (we.a > pr[1] && ent[k].p4 != 0) {
				cm_SendLogAction((unsigned int) "SIM_WIRTSHAUS");
				cm_SendSellObjekt(-1, *(int*) (ent[k].p4 + 6), 0x179, 1, ((char) gm_ActiveTownIndex), 0);
				cm_RequestTransferCurrencyNoKill(
					-1,
					*(unsigned int*) ((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i] + 4),
					((char) gm_ActiveTownIndex),
					((float) pr[1] * 0.65f)
				);
				cm_RequestTransferCurrencyNoKill(
					*(unsigned int*) ((char*) &(
										  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
									  )[*(unsigned short*) (ent[k].p0 + 0x27)] +
									  4),
					-1,
					((char) gm_ActiveTownIndex),
					pr[1]
				);
				cm_BeginPacketFieldDelta((char*) ent[k].p0, *(int*) (ent[k].p0 + 1));
				((int (*)(unsigned char, unsigned char, short, void*))
					 cm_AppendPacketFieldValue)(4, 1, (((char*) ent[k].p0 - cm_AttrDeltaBase) + 0x65), &pr[1]);
				((int (*)(unsigned char, unsigned char, short, void*))
					 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_AttrDeltaBase) + 0x6b), &pr[2]);
				cm_RequestChangeAttribute();
				cm_SendTraceEnd((unsigned int) "SIM_WIRTSHAUS");
				cm_BeginPacketFieldDelta((char*) ent[k].p0, *(int*) (ent[k].p0 + 1));
				((int (*)(unsigned char, unsigned char, short, void*))
					 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_AttrDeltaBase) + 0x69), &pr[2]);
				cm_RequestChangeAttribute();
			}
			else if (we.a > pr[0]) {
				if (ent[k].p8 != 0) {
					cm_SendLogAction((unsigned int) "SIM_WIRTSHAUS");
					cm_SendSellObjekt(-1, *(int*) (ent[k].p8 + 6), 0x17a, 1, ((char) gm_ActiveTownIndex), 0);
					cm_RequestTransferCurrencyNoKill(
						-1,
						*(unsigned int*) ((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i] +
										  4),
						((char) gm_ActiveTownIndex),
						((float) pr[0] * 0.65f)
					);
					cm_RequestTransferCurrencyNoKill(
						*(unsigned int*) ((char*) &(
											  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
										  )[*(unsigned short*) (ent[k].p0 + 0x27)] +
										  4),
						-1,
						((char) gm_ActiveTownIndex),
						pr[0]
					);
					cm_BeginPacketFieldDelta((char*) ent[k].p0, *(int*) (ent[k].p0 + 1));
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(4, 1, (((char*) ent[k].p0 - cm_AttrDeltaBase) + 0x65), &pr[0]);
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_AttrDeltaBase) + 0x6b), &pr[2]);
					cm_RequestChangeAttribute();
					cm_SendTraceEnd((unsigned int) "SIM_WIRTSHAUS");
					cm_BeginPacketFieldDelta((char*) ent[k].p0, *(int*) (ent[k].p0 + 1));
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_AttrDeltaBase) + 0x69), &pr[2]);
					cm_RequestChangeAttribute();
				}
				else if (we.a > pr[1]) {
					cm_BeginPacketFieldDelta((char*) ent[k].p0, *(int*) (ent[k].p0 + 1));
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_AttrDeltaBase) + 0x69), &pr[2]);
					cm_RequestChangeAttribute();
				}
			}
		}
	}
	((HE_ACTION_RECORD*) action)->f_ac.s32 = we.b;
	if (we.b >= 0x300) {
		((HE_ACTION_RECORD*) action)->f_ac.s32 = 0;
		((HE_ACTION_RECORD*) action)->f_b0 = 0;
		((HE_ACTION_RECORD*) action)->due_year = ((HE_ACTION_RECORD*) action)->due_year + 1;
		((HE_ACTION_RECORD*) action)->due_hour.u16 = 0x16;
		((HE_ACTION_RECORD*) action)->due_minute = 0x1e;
		return;
	}
	gm_AddTime((int*) (action + 0x52), 0, 0xf, 0);
}

/* ADDRESS: GOLDDETL 0x0053bdf0 */
/* ADDRESS: GOLDDE 0x0054d790 */
void he_StartTalentLevelAction(void* action)
{
	*(S14*) ((char*) action + 0x52) = *(S14*) ((char*) action + 0x44);
	*(int*) ((char*) action + 0xb4) = gm_RandomMod(6) & 0xffff;
}

/* ADDRESS: GOLDTL 0x00555a80 */
/* ADDRESS: GOLDDETL 0x0053be30 */
/* ADDRESS: GOLDDE 0x0054d7d0 */
void he_RunTalentStufe(HePanel* p)
{
	ENTITY_RECORD* rec;
	int id;
	int v;

	id = p->id;
	rec = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id]);
	if (gm_LocalPlayerSlot != p->id) {
		return;
	}
	if (gm_InWorldHud == 0) {
		return;
	}
	if (gm_VergleicheDatum(p->name, (char*) &gm_ClockTimestampNow) == 1) {
		return;
	}
	if (p->state == -2 || p->state == -1) {
		goto update;
	}
	if (rec->entity_index == 0xffff) {
		goto update;
	}
	switch (p->state) {
	case 0:
		goto open;
	case 1:
		break;
	default:
		return;
	}
	if (p->handle == 0) {
		p->state = 0;
		return;
	}
#if defined(REBREW_GOLD)
	{
		char modal_active = d2_UiActionModalActive;

		if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (p->handle + 8) &&
			(modal_active == 0 && d2_MouseInputTables.d2_DialogButtonAction == -1)) {
			return;
		}
	}
#else
	if ((d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (p->handle + 8) && d2_UiActionModalActive == 0) &&
		d2_MouseInputTables.d2_DialogButtonAction == -1) {
		return;
	}
#endif
	if (d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION) {
		he_CloseForm((void*) p);
		((void (*)(HePanel*)) he_FreeHandlungsEinheit)(p);
		return;
	}
	if (d2_UiActionModalActive == 0) {
		return;
	}
	if (tp_d2_ActiveHudSlot != (int) p->handle) {
		return;
	}
	d2_UiActionModalActive = 0;
	he_CloseForm((void*) p);
	((void (*)(HePanel*)) he_FreeHandlungsEinheit)(p);
	return;
open:
	if (p->handle == 0) {
		he_OpenForm(p, 0, 0, "SPECIAL\\TALENT_STUFE", 0x5ec);
	}
	if (p->handle == 0) {
		((void (*)(HePanel*)) he_FreeHandlungsEinheit)(p);
		return;
	}
	d2_CenterDialogWindows(*(int*) (p->handle + 8));
	d2_SetForm(*(int*) (p->handle + 8), 1);
	io_Text((char*) (0x16c8));
	v = p->base + (int) p->kind * 6 + 0x16c9;
	io_Text((char*) (v));
	snd_SpeechQueued(-7, 0, "FanfarePositivHeldenhaftKurz", 0, 0x64);
	snd_SpeechQueued(-8, 0, "_TALENT_MAIN", p->base + (int) p->kind * 6, 0xfa);
	if (p->sub < 6) {
		io_Text((char*) (p->sub + 0x16e6));
		snd_SpeechQueued(-8, 0, "_TALENT_STUFE", p->sub - 1, 0x64);
	}
	else {
		io_Text((char*) ((int) p->kind + 0x16ec));
		snd_SpeechQueued(-8, 0, "_TALENT_MAX", p->kind, 0x64);
	}
	snd_SpeechQueued(-7, 0, "MausclickLinks_s_01", -1, 0);
	d2_SetForm(*(int*) (p->handle + 8), 2);
	io_Text((char*) (0x16f1));
	p->state = 1;
	return;
update:
	if (p->handle != 0) {
		he_CloseForm((void*) p);
	}
	((void (*)(HePanel*)) he_FreeHandlungsEinheit)(p);
}

/* ADDRESS: GOLDDETL 0x0053c080 */
/* ADDRESS: GOLDDE 0x0054da20 */
void he_InitAction0x6bGedicht(char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(short*) (e + 0xac) = lr_GetCount();
		((HE_ACTION_RECORD*) e)->f_b4.s32 = -1;
		*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, e);
	}
}

/* ADDRESS: GOLD 0x0054dcd0 */
/* ADDRESS: GOLDTL 0x00555d30 */
/* ADDRESS: GOLDDETL 0x0053c0e0 */
/* ADDRESS: GOLDDE 0x0054da80 */
void he_RunBarde(char* obj)
{
	char buf[0x200];
	EVT_SCRIPT_RECORD* e;
	EVT_SCRIPT_RECORD* q;
	BARD_EVENT* x;
	int t;
	int id;
	int* base;
	int j;

	if (((HE_ACTION_RECORD*) obj)->action_state == -1 || ((HE_ACTION_RECORD*) obj)->action_state == -2) {
		he_FreeHandlungsEinheit(obj);
		return;
	}
	if (((HE_ACTION_RECORD*) obj)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) obj)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) obj)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) obj)->action_state) {
	case 0:
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 4) {
			return;
		}
		id = lr_GetRandom(*(short*) (obj + 0xac));
		*(short*) (obj + 0xac) = id;
		*(short*) (obj + 0xae) = lr_GetRandomLabel(id);
		base = (int*) (obj + 0x52);
		*(GM_CLOCK_TIMESTAMP*) base = gm_ClockTimestampNow;
		base[0] += gm_RandomMod(4) + 3;
		((HE_ACTION_RECORD*) obj)->due_hour.u16 = 10;
		((HE_ACTION_RECORD*) obj)->due_minute = 0;
		cm_SendSetHE(1, obj);
		((HE_ACTION_RECORD*) obj)->pending_command_id = -1;
		return;
	case 1:
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 4) {
			return;
		}
		io_sprintf(buf, 0x1e29);
		for (j = (int) ((GM_SLOT_TABLE_KIND(*)[768])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2));
			 j < ((int) ((GM_SLOT_TABLE_KIND(*)[768])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)) + 0x65400);
			 j += 0x21c) {
			if (*(unsigned short*) (j - 2) == 0xffff) {
				continue;
			}
			if (*(char*) j != 6 && *(char*) j != 7) {
				continue;
			}
			he_PostEntityMessage(*(int*) (j + 2), ((HE_ACTION_RECORD*) obj)->serial, buf, 0, 0x601, (void*) &"");
		}
		gm_AddTime(obj + 0x52, 0, 5, 0);
		((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(2, obj);
		return;
	case 2:
		base = (int*) (obj + 0x52);
		*(GM_CLOCK_TIMESTAMP*) base = gm_ClockTimestampNow;
		gm_AddTime((char*) base, 0, 5, 0);
		e = evt_FindById(((HE_ACTION_RECORD*) obj)->f_b4.s32);
		if (((HE_ACTION_RECORD*) obj)->due_hour.u16 < 0x14) {
			if (e == 0 || e->f_0 != 0x68427244) {
				((HE_ACTION_RECORD*) obj)->f_b4.s32 = -1;
				x = lr_GetEntry(((HE_ACTION_RECORD*) obj)->f_ac.u16);
				sprintf(buf, "%i", x->style_variant);
				t = *(int*) &d3_CurrentContextIndex;
				d3_SelectUniverse(0, 1);
				q = evt_OpenScript("SpecialEvents\\barde\\barde_create.esc");
				if (q != 0) {
					q->f_0 = 0x68427244;
					((HE_ACTION_RECORD*) obj)->f_b4.s32 = q->id;
					evt_RunScriptWithCommandline((char*) q, 1, x->style_variant);
					q->context = 0;
				}
				d3_SelectUniverse(t, 1);
			}
		}
		else {
			if (e != 0 && e->f_0 == 0x68427244) {
				evt_ExitScript((char*) e);
			}
			gm_AddTime((char*) base, 0, 5, 0);
			((HE_ACTION_RECORD*) obj)->action_state = 3;
			return;
		}
		((HE_ACTION_RECORD*) obj)->action_state = 2;
		if (((HE_ACTION_RECORD*) obj)->event_gfx_slot.s32 != 0 &&
			(*(int*) (gm_LocalPlayerSlot * 0x21c +
					  ((int) ((GM_SLOT_TABLE_KIND(*)[768])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)) +
					   0x1c6)) &
			 0x20000) != 0) {
			d3_FreeEventGfxSlot((void*) ((HE_ACTION_RECORD*) obj)->event_gfx_slot.s32);
			((HE_ACTION_RECORD*) obj)->event_gfx_slot.s32 = 0;
		}
		return;
	case 3:
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 2) {
			for (j = ((int) ((GM_SLOT_TABLE_KIND(*)[768])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)) + 0x1c6);
				 j <
				 ((int) ((GM_SLOT_TABLE_KIND(*)[768])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)) + 0x655c6);
				 j += 0x21c) {
				if (*(unsigned short*) (j - 0x1c8) == 0xffff) {
					continue;
				}
				if ((*(int*) j & 0x20000) == 0) {
					continue;
				}
				cm_RequestChangeBits(*(int*) (j - 0x1c4), 0x1c8, 4, 0, 0x20000);
			}
		}
		*(GM_CLOCK_TIMESTAMP*) (obj + 0x52) = gm_ClockTimestampNow;
		id = ((HE_ACTION_RECORD*) obj)->due_year + 1;
		((HE_ACTION_RECORD*) obj)->due_hour.u16 = 6;
		((HE_ACTION_RECORD*) obj)->due_year = id;
		((HE_ACTION_RECORD*) obj)->due_minute = 0;
		if (((HE_ACTION_RECORD*) obj)->event_gfx_slot.s32 != 0) {
			d3_FreeEventGfxSlot((void*) ((HE_ACTION_RECORD*) obj)->event_gfx_slot.s32);
			((HE_ACTION_RECORD*) obj)->event_gfx_slot.s32 = 0;
		}
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 2) {
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(0, obj);
		}
		((HE_ACTION_RECORD*) obj)->pending_command_id = -1;
		return;
	}
}

/* ADDRESS: GOLDDETL 0x0053c4c0 */
/* ADDRESS: GOLDDE 0x0054de60 */
void he_InitAction0x6d(char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
		((HE_ACTION_RECORD*) e)->f_ac.s32 = 0;
		((HE_ACTION_RECORD*) e)->f_b0 = 0;
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, e);
	}
}

/* ADDRESS: GOLDTL 0x00556170 */
/* ADDRESS: GOLDDETL 0x0053c520 */
/* ADDRESS: GOLDDE 0x0054dec0 */
/* ADDRESS: GOLD 0x0054e110 */
void he_RunSimEinwanderung(char* p)
{
	float ts[0xa];
	int limits[2];
	int initial_side;
	int initial_entity_state;
	char* obj;
	int state;
	float f;

	state = ((HE_ACTION_RECORD*) p)->action_state;
	if (state == -1 || state == -2) {
		he_FreeHandlungsEinheit(p);
		return;
	}
	if (((HE_ACTION_RECORD*) p)->flags.u8 & 4) {
		return;
	}
	switch (state) {
	case 0:
		((HE_ACTION_RECORD*) p)->f_b4.s32 = 0;
		((HE_ACTION_RECORD*) p)->f_ac.s32 = 0;
		*(float*) (p + 0xb0) = *(float*) (p + 0xb0) * 0.0f;
		gm_AddTime(p + 0x52, 0, 0, 5);
		((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(1, p);
		break;
	case 1:
		gm_GetCityStatsSummary((char*) ts);
		f = (float) (((int*) ts)[8] - ((int*) ts)[4]) / (float) ((int*) ts)[8];
		*(float*) (p + 0xb0) = 1.0f - f;
		((HE_ACTION_RECORD*) p)->f_b4.f32 = f / (float) (((HE_ACTION_RECORD*) p)->f_ac.s32 + 2);
		gm_AddTime(p + 0x52, 1, 0, 0);
		if (ts[3] < 0.1) {
			*(float*) (p + 0xb0) = (2.0f - ts[9]) * *(float*) (p + 0xb0);
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(2, p);
			return;
		}
		else if (0.3 < ts[3]) {
			*(float*) (p + 0xb0) = fabs((ts[9] + 1.0f) * *(float*) (p + 0xb0));
			((HE_ACTION_RECORD*) p)->f_b4.f32 = fabs(((HE_ACTION_RECORD*) p)->f_b4.f32);
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(6, p);
			return;
		}
		COPY_UI(p);
		((HE_ACTION_RECORD*) p)->due_hour.s16 = 0xf;
		((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(7, p);
		break;
	case 2:
		if (*(unsigned short*) ((char*) &gm_ClockTimestampNow + 4) >= 0x14) {
			COPY_UI(p);
			((HE_ACTION_RECORD*) p)->due_minute += 1;
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(7, p);
			return;
		}
		f = gm_RandomFloat01();
		if (f > *(float*) (p + 0xb0)) {
			((HE_ACTION_RECORD*) p)->f_b8 = -1;
			((HE_ACTION_RECORD*) p)->f_b8 = ((
				int (*)(unsigned char, int, int, short, int, char, char, char)
			) cm_RequestAllocSpieler)(0xff, -1, -1, gm_RandomMod(0xc) + 0xf, -1, 0, 0, 2);
			COPY_UI(p);
			gm_AddTime(p + 0x52, 0, 0, 1);
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(3, p);
			return;
		}
		*(float*) (p + 0xb0) -= ((HE_ACTION_RECORD*) p)->f_b4.f32;
		COPY_UI(p);
		gm_AddTime(p + 0x52, 1, 0, 0);
		((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(2, p);
		break;
	case 3: {
		int n;
		int found;
		int v;
		int i;
		BUILDING_RECORD* ent;
		int type;
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) p)->f_b8) == 0) {
			COPY_UI(p);
			gm_AddTime(p + 0x52, 0, 0, 1);
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(3, p);
			return;
		}
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) p)->f_b8) == 2) {
			gm_AddTime(p + 0x52, 1, 0, 0);
			((HE_ACTION_RECORD*) p)->f_b8 = -1;
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(6, p);
			return;
		}
		obj = cm_GetCommandResult(((HE_ACTION_RECORD*) p)->f_b8);
		ent = 0;
		initial_side = gm_RandomMod(2);
		initial_entity_state = 0;
		if (obj == 0) {
			gm_AddTime(p + 0x52, 1, 0, 0);
			((HE_ACTION_RECORD*) p)->f_b8 = -1;
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(6, p);
			return;
		}
		found = 0;
		n = 0x100;
		v = gm_RandomMod(0x100);
		while (!found && n) {
			ent = (BUILDING_RECORD*) (((int) spiel_BuildingStateData.lpGebaeudeINST) + v * 0xa9);
			type = ent->type.u8;
			if ((char) ((BUILDING_PROTOTYPE*) ((int) gm_QueryBaseRegistry.lpGebaeudePROT))[type].category == 1 &&
				sim_GetGBSpec(type, limits) != 0 && ent->f_65.u8 < (unsigned short) limits[0]) {
				found = 1;
			}
			n--;
			v = (v + 1) % 0x100;
		}
		if (found) {
			cm_RequestSetWohnsitz(*(int*) (obj + 4), ent->entity_id.s32);
		}
		i = gm_RandomMod(0x32);
		cm_RequestTransferCurrencyNoKill(*(int*) (obj + 4), -1, gm_ActiveTownIndex, (i + 0x33) * 0x20);
		cm_BeginPacketFieldDelta(obj, *(int*) (obj + 4));
		cm_AppendPacketFieldDelta(1, 1, 2, &initial_entity_state);
		cm_AppendPacketFieldDelta(1, 1, 0xc, &initial_side);
		cm_RequestChangeAttribute();
		COPY_UI(p);
		gm_AddTime(p + 0x52, 1, 0, 0);
		((HE_ACTION_RECORD*) p)->f_ac.s32 += 1;
		((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(1, p);
		break;
	}
	case 6: {
		int v;
		int n;
		int key;
		if (*(unsigned short*) ((char*) &gm_ClockTimestampNow + 4) >= 0x14) {
			COPY_UI(p);
			((HE_ACTION_RECORD*) p)->due_minute += 1;
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(7, p);
			return;
		}
		f = gm_RandomFloat01();
		if (f > *(float*) (p + 0xb0)) {
			v = gm_RandomMod(0x300);
			n = 0x300;
			do {
				key = v * 0x21c;
				if (*(unsigned short*) (key + ((char*) spiel_ActorSlots.gm_EntitySlotTable)) != 0xffff &&
					*(char*) (key + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x8)) != 0 &&
					*(key + (char*) ((int*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
																	0x2)))) == 0 &&
					*(int*) (key + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x16c)) == 0) {
					gm_ApplyEntityHealthDelta(v, -2000);
					((HE_ACTION_RECORD*) p)->f_ac.s32 += 1;
					break;
				}
				n--;
				v = (v + 1) % 0x300;
			} while (n != 0);
			((HE_ACTION_RECORD*) p)->f_b8 = -1;
			COPY_UI(p);
			gm_AddTime(p + 0x52, 0, 0x1e, 0);
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(1, p);
			return;
		}
		*(float*) (p + 0xb0) -= ((HE_ACTION_RECORD*) p)->f_b4.f32;
		COPY_UI(p);
		gm_AddTime(p + 0x52, 1, 0, 0);
		((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(6, p);
		break;
	}
	case 7: {
		int i;
		BUILDING_RECORD* ent;
		int found;
		int v;
		int n;
		int idx;
		int type;
		int key;
		ent = 0;
		v = gm_RandomMod(0x300);
		n = 0x300;
		do {
			key = v * 0x21c;
			if (*(unsigned short*) (key + ((char*) spiel_ActorSlots.gm_EntitySlotTable)) != 0xffff &&
				*(char*) (key + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x8)) != 0 &&
				((*(key + (char*) ((int*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
																  0x2)))) == 0 &&
				  *(int*) (key + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x170)) == 0) ||
				 (*(key + (char*) ((int*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
																  0x2)))) == 1 &&
				  *(int*) (key + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x170)) == 0))) {
				found = 0;
				i = 0x100;
				idx = gm_RandomMod(0x100);
				while (!found && i) {
					ent = (BUILDING_RECORD*) (((int) spiel_BuildingStateData.lpGebaeudeINST) + idx * 0xa9);
					type = ent->type.u8;
					if ((char) ((BUILDING_PROTOTYPE*) ((int) gm_QueryBaseRegistry.lpGebaeudePROT))[type].category ==
							1 &&
						sim_GetGBSpec(type, limits) != 0 && ent->f_65.u8 < (unsigned short) limits[0]) {
						found = 1;
					}
					i--;
					idx = (idx + 1) % 0x100;
				}
				if (found != 0) {
					cm_RequestSetWohnsitz(
						*(int*) (v * 0x21c + ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)),
						ent->entity_id.s32
					);
				}
				break;
			}
			n--;
			v = (v + 1) % 0x300;
		} while (n != 0);
		gm_AddTime(p + 0x52, 0, 10, 0);
		if (((HE_ACTION_RECORD*) p)->due_hour.u16 >= 0x16) {
			COPY_UI(p);
			((HE_ACTION_RECORD*) p)->due_minute = 0;
			((HE_ACTION_RECORD*) p)->due_year += 1;
			((HE_ACTION_RECORD*) p)->due_hour.s16 = 6;
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(0, p);
			return;
		}
		if (((HE_ACTION_RECORD*) p)->due_hour.u16 < 0xf) {
			COPY_UI(p);
			((HE_ACTION_RECORD*) p)->due_minute += 1;
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(0, p);
			return;
		}
		((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(7, p);
		break;
	}
	}
}

/* ADDRESS: GOLDTL 0x00556a20 */
/* ADDRESS: GOLDDETL 0x0053cdd0 */
/* ADDRESS: GOLD 0x0054e9c0 */
/* ADDRESS: GOLDDE 0x0054e770 */
void he_AllocGeliebte(char* action)
{
	ENTITY_SLOT* target;
	ENTITY_SLOT* owner;
	int* clockPtr;

	target = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	owner = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (((HE_ACTION_RECORD*) action)->flags.u8 & 4) {
		return;
	}
	clockPtr = (int*) (action + 0x52);
	*(GM_CLOCK_TIMESTAMP*) clockPtr = gm_ClockTimestampNow;

	gm_AddTime((char*) clockPtr, 0, 1, 0);
	if (target == 0) {
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
		return;
	}
	if (target->f_1c8.s32 & 0x800000) {
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
		return;
	}
	cm_SendLogAction((int) "Alloc_Geliebte");
	cm_RequestChangeBits(target->entity_id.s32, 0x1c8, 4, 0x800000, 0);
	cm_RequestCopyEntityData(owner->entity_id.s32, target->entity_id.s32, 0x32, 1);
	cm_SendTraceEnd((int) "Alloc_Geliebte AI");
	((HE_ACTION_RECORD*) action)->f_b4.s32 = 0;
	((HE_ACTION_RECORD*) action)->f_b8 = 2;
	((HE_ACTION_RECORD*) action)->f_bc = -1;
	((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(2, action);
}

/* ADDRESS: GOLD 0x0054eae0 */
/* ADDRESS: GOLDTL 0x00556b40 */
/* ADDRESS: GOLDDETL 0x0053cef0 */
/* ADDRESS: GOLDDE 0x0054e890 */
void he_RunGeliebte(char* e)
{
	char buf[0x200];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	int r;

	a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
	b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
	if (((HE_ACTION_RECORD*) e)->action_state == -1) {
		he_FreeHandlungsEinheit(e);
		return;
	}
	if (((HE_ACTION_RECORD*) e)->action_state == -2) {
		if ((e[0x78] & 4) != 0) {
			he_FreeHandlungsEinheit(e);
			return;
		}
		if (a != 0) {
			cm_RequestChangeBits(a->entity_id.s32, 0x1c8, 4, 0, 0x800000);
			if (b != 0) {
				cm_RequestCopyEntityData(
					b->entity_id.s32,
					a->entity_id.s32,
					(-8 - ((HE_ACTION_RECORD*) e)->f_b4.s32) * 5,
					1
				);
			}
		}
		he_FreeHandlungsEinheit(e);
		return;
	}
	if ((e[0x78] & 4) != 0) {
		return;
	}
	if (a == 0) {
		gm_AddTime(e + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
		return;
	}
	if (((HE_ACTION_RECORD*) e)->action_state == 2) {
		r = cm_GetCommandStatus(((HE_ACTION_RECORD*) e)->pending_command_id);
		if (r == 0) {
			return;
		}
		if (r == 1) {
			gm_AddTime(e + 0x52, 0, 2, 0);
			cm_SendSetHE(0, e);
			return;
		}
		if (r == 2) {
			gm_AddTime(e + 0x52, 0, 2, 0);
			cm_SendSetHE(-1, e);
		}
		return;
	}
	if (b != 0 && b->health.c != 0) {
		if (((HE_ACTION_RECORD*) e)->action_state == 1) {
			cm_RequestChangeBits(a->entity_id.s32, 0x1c8, 4, 0, 0x800000);
			cm_RequestCopyEntityData(
				b->entity_id.s32,
				a->entity_id.s32,
				(-2 - ((HE_ACTION_RECORD*) e)->f_b4.s32) * 5,
				1
			);
			gm_AddTime(e + 0x52, 0, 2, 0);
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			return;
		}
		if (((HE_ACTION_RECORD*) e)->action_state == 3) {
			*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
			cm_SendSetHE(0, e);
			return;
		}
		if (a->gender.c == 1) {
			io_sprintf(buf, 0xb4, a->entity_index.u16);
		}
		else {
			io_sprintf(buf, 0xb5, a->entity_index.u16);
		}
		he_RegisterApEvent(((HE_ACTION_RECORD*) e)->house, buf, -((HE_ACTION_RECORD*) e)->f_b8, 0);
		(((HE_ACTION_RECORD*) e)->f_b4.s32)++;
		gm_AddTime(e + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, e);
		return;
	}
	cm_RequestChangeBits(a->entity_id.s32, 0x1c8, 4, 0, 0x800000);
	gm_AddTime(e + 0x52, 0, 2, 0);
	((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
}

#if !defined(REBREW_GOLD)
void he_InitSimKrankheiten(char* e)
{
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	*(short*) (e + 0x56) = 10;
	*(int*) (e + 0x58) = 0;
	*(int*) (e + 0x5c) = 0;
	*(int*) (e + 0xac) = 0;
	*(int*) (e + 0xb0) = 0;
	*(int*) (e + 0xb4) = 0;
}

#endif
/* ADDRESS: GOLDDETL 0x0053d1e0 */
/* ADDRESS: GOLDDE 0x0054eb80 */
int he_IsEntityEligibleForIllness(unsigned short* e)
{
	if (*e == 0xffff) {
		return 0;
	}
	if (((char*) e)[8] == 0) {
		return 0;
	}
	if (((unsigned char*) e)[2] >= 10) {
		return 0;
	}
	if (ai_IsDummyNPCActive(e)) {
		return 1;
	}
	return ai_IsNPCActive((char*) e) != 0;
}

/* One step of the disease simulation: walks twelve towns in a pseudo-random
 * order and rolls an illness for each one. */
/* ADDRESS: GOLDDETL 0x0053d230 */
/* ADDRESS: GOLDTL 0x00556ed0 */
/* ADDRESS: GOLDDE 0x0054ebd0 */
void RunSimKrankheiten(char* s)
{
	float x;
	float y;
	int idx;
	int r;
	float g;
	float m;
	int count;
	float f;
	int steps[16];
	char buf[0x200];
	Player_RunSimKrankheiten* p;
	char* home;
	char* home2;
	unsigned char* q;

	if (((HE_ACTION_RECORD*) s)->action_state == -2) {
		he_FreeHandlungsEinheit(s);
		return;
	}
	io_sprintf(
		buf,
		(int) "-------> RunSimKrankheiten: calculating at <Day = %i Time = %i.2:%i.2>",
		((Clock_RunSimKrankheiten*) &gm_ClockTimestampNow)->day,
		(*(int*) &((Clock_RunSimKrankheiten*) &gm_ClockTimestampNow)->hour) & 0xffff,
		*(int*) ((Clock_RunSimKrankheiten*) &gm_ClockTimestampNow)->minute
	);
	if (((HE_ACTION_RECORD*) s)->f_b0 == 0) {
		steps[0] = 1;
		steps[1] = 3;
		steps[2] = 5;
		steps[3] = 7;
		steps[4] = 11;
		steps[5] = 13;
		steps[6] = 17;
		steps[7] = 19;
		steps[8] = 0x2ed;
		steps[9] = 0x2ef;
		steps[10] = 0x2f3;
		steps[11] = 0x2f5;
		steps[12] = 0x2f9;
		steps[13] = 0x2fb;
		steps[14] = 0x2fd;
		steps[15] = 0x2ff;
		((HE_ACTION_RECORD*) s)->f_b0 = steps[gm_RandomMod(16) & 0xffff];
		((HE_ACTION_RECORD*) s)->f_ac.s32 = gm_RandomMod(0x300) & 0xffff;
	}
	if (((HE_ACTION_RECORD*) s)->action_state != 0) {
		return;
	}
	idx = ((HE_ACTION_RECORD*) s)->f_ac.s32;
	count = 12;
	do {
		p = &((Player_RunSimKrankheiten*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx];
		if (he_IsEntityEligibleForIllness((unsigned short*) p) != 0) {
			f = gm_RandomFloat01() * 100.0f;
			home = ((Player_RunSimKrankheiten*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].home;
			y = 0.0f;
			x = 0.0f;
			if (home != 0) {
				if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) home].category == 2) {
					x = (float) gm_GetBuildingTechEffect(home, 8, 1) * 0.0125f;
					x *= 20.0f;
				}
				else {
					x = (float) gm_GetBuildingTechEffect(home, 8, 1) * 0.02f;
					x *= 20.0f;
				}
			}
			else {
				y = 25.0 - (gm_RandomFloat01() * 20.0f) / 2.0;
			}
			m = ob_PotionActive((char*) p, 0x2b3) != 0 ? y * 0.75f : y;
			if (f < m - x) {
				if (gm_ApplyRandomDisease((char*) p, &r, &g) != 0) {
					home2 = ((Player_RunSimKrankheiten*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].home2;
					if (home2 != 0 && *(unsigned short*) (home2 + 0x27) != 0xffff &&
						(q = (unsigned char*) &(
							 (Player_RunSimKrankheiten*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						 )[*(unsigned short*) (home2 + 0x27)]) != 0) {
						he_ResolveAccidentOutcome(s, (char*) p, (char*) q, home2, r, g);
					}
					else {
						if (g < sim_GetPlayerHealth((char*) p) &&
							(((Player_RunSimKrankheiten*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].type ==
								 6 ||
							 ((Player_RunSimKrankheiten*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].type ==
								 7)) {
							io_sprintf(buf, 0x163c, (char*) (r + 0x1632));
							he_PostEntityMessage(
								((Player_RunSimKrankheiten*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].handle,
								-1,
								buf,
								0,
								0x5f7,
								""
							);
						}
					}
				}
			}
		}
		idx = (((HE_ACTION_RECORD*) s)->f_b0 + idx) % 0x300;
		((HE_ACTION_RECORD*) s)->f_b4.s32 = ((HE_ACTION_RECORD*) s)->f_b4.s32 + 1;
	} while (--count != 0);
	((HE_ACTION_RECORD*) s)->f_ac.s32 = idx;
	if (((HE_ACTION_RECORD*) s)->f_b4.s32 >= 0x300) {
		((HE_ACTION_RECORD*) s)->due_hour.u16 = 10;
		((HE_ACTION_RECORD*) s)->f_ac.s32 = 0;
		((HE_ACTION_RECORD*) s)->f_b0 = 0;
		((HE_ACTION_RECORD*) s)->f_b4.s32 = 0;
		((HE_ACTION_RECORD*) s)->due_year = ((HE_ACTION_RECORD*) s)->due_year + 1;
		return;
	}
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (s + 0x52), 0, 0x1e, 0);
	if (((HE_ACTION_RECORD*) s)->due_hour.u16 >= 0x12) {
		((HE_ACTION_RECORD*) s)->due_minute = 0;
		((HE_ACTION_RECORD*) s)->due_hour.u16 = 10;
		((HE_ACTION_RECORD*) s)->due_year = ((HE_ACTION_RECORD*) s)->due_year + 1;
	}
}

/* ADDRESS: GOLDDETL 0x0053d5d0 */
/* ADDRESS: GOLDDE 0x0054ef70 */
void he_AllocDunkleEcke(char* u)
{
	char* e;
	BUILDING_RECORD* o;
	char* q;

	if (u[0x78] & 4) {
		return;
	}
	((HE_ACTION_RECORD*) u)->f_ac.s32 = -1;
	((HE_ACTION_RECORD*) u)->f_c4.s32 = gm_RandomMod(0x100);
	((HE_ACTION_RECORD*) u)->f_c8.s32 = ai_SmallCellSearchSteps[gm_RandomMod(0x10)];
	((HE_ACTION_RECORD*) u)->f_bc = gm_RandomMod(4) + 5;
	((HE_ACTION_RECORD*) u)->f_c0 = 0;
	((HE_ACTION_RECORD*) u)->f_b8 = -1;
	*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
	*(GM_CLOCK_TIMESTAMP*) (u + 0x44) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 1, 0);
	for (e = he_ff_Handlung(1, 0, 0x74); e != 0; e = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) e)->serial != ((HE_ACTION_RECORD*) u)->serial &&
			((HE_ACTION_RECORD*) e)->f_b0 == ((HE_ACTION_RECORD*) u)->f_b0) {
			break;
		}
	}
	if (e == 0) {
		gm_FindById((void**) (&o), 0, 0, ((HE_ACTION_RECORD*) u)->f_b0);
		if (o != 0) {
			q = gm_ff_Objekt(o->object_list_head.s32, 2, 6, 0, 0x12c);
			if (q != 0) {
				int t = gm_ClockTimestampNow.a;

				cm_BeginPacketFieldDelta(q, ((OBJECT_INSTANCE*) q)->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, q - cm_AttrDeltaBase + 0x28, &t);
				cm_RequestChangeAttribute();
				cm_SendLogAction((int) "Dunkle Ecke");
				((HE_ACTION_RECORD*) u)->f_ac.s32 =
					cm_SendAllocCharacter(0xe, o->entity_id.s32, -1, 0, 0, 0, "DunkleEcke");
				((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(0, u);
				cm_SendTraceEnd((int) "Dunkle Ecke");
				return;
			}
		}
	}
	((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
}

/* ADDRESS: GOLDTL 0x00557460 */
/* ADDRESS: GOLDDETL 0x0053d7c0 */
/* ADDRESS: GOLDDE 0x0054f160 */
/* ADDRESS: GOLD 0x0054f3b0 */
void he_RunDunkleEcke(char* dlg)
{
	char* dlg_local = dlg;
	BUILDING_RECORD* hit;
	char text[0x400];

	if (((HE_ACTION_RECORD*) dlg_local)->action_state == -1 || ((HE_ACTION_RECORD*) dlg_local)->action_state == -2) {
		if (((HE_ACTION_RECORD*) dlg_local)->flags.u8 & 2) {
			ENTITY_SLOT* e;

			e = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) dlg_local)->f_ac.s32);
			if (e != 0) {
				cm_SendCancelCharacterActions(e->entity_id.s32);
				cm_RequestKillSpieler(e->entity_id.s32, 1);
			}
		}
		he_FreeHandlungsEinheit(dlg_local);
		return;
	}
	if (((HE_ACTION_RECORD*) dlg_local)->flags.u8 & 4) {
		return;
	}
	if (((HE_ACTION_RECORD*) dlg_local)->pending_command_id != -1) {
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) dlg_local)->pending_command_id) == 0) {
			return;
		}
	}
	switch (((HE_ACTION_RECORD*) dlg_local)->action_state) {
	case 0: {
		int* p;
		int v;

		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) dlg_local)->f_ac.s32) == 1) {
			p = cm_GetCommandResult(((HE_ACTION_RECORD*) dlg_local)->f_ac.s32);
			v = *(int*) ((char*) p + 4);
			((HE_ACTION_RECORD*) dlg_local)->f_ac.s32 = v;
			gm_AddTime((int*) (dlg_local + 0x52), 0, 1, 0);
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(1, dlg_local);
			return;
		}
		gm_AddTime((int*) (dlg_local + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(4, dlg_local);
		return;
	}
	case 1: {
		int scan;
		int tries;
		BUILDING_PROTOTYPE* proto;
		unsigned int mask;
		unsigned int mask2;
		ENTITY_SLOT* e;

		scan = ((HE_ACTION_RECORD*) dlg_local)->f_c4.s32;
		tries = 0x100;
		do {
			mask = 0;
			hit = (BUILDING_RECORD*) (spiel_BuildingStateData.lpGebaeudeINST + scan * 0xa9);
			proto = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[hit->type.u8];
			mask2 = 0;
			if (proto->category > 0x1f) {
				mask2 = 1 << (proto->category - 0x20);
			}
			else {
				mask = 1 << proto->category;
			}
			if ((mask & 0xa7fcc3a6) || (mask2 & 1)) {
				if (hit->entity_id.s32 != ((HE_ACTION_RECORD*) dlg_local)->f_b0) {
					break;
				}
			}
			hit = 0;
			tries--;
			scan = (scan + ((HE_ACTION_RECORD*) dlg_local)->f_c8.s32) % 0x100;
		} while (tries != 0);
		scan = (scan + ((HE_ACTION_RECORD*) dlg_local)->f_c8.s32) % 0x100;
		((HE_ACTION_RECORD*) dlg_local)->f_c4.s32 = scan;
		if (hit == 0) {
			gm_AddTime((int*) (dlg_local + 0x52), 0, 1, 0);
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
			return;
		}
		io_sprintf(text, (int) "Dunkle Ecke: next target = %G", (void*) hit);
		e = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) dlg_local)->f_ac.s32);
		if (e != 0) {
			cm_SendCancelCharacterActions(e->entity_id.s32);
			ch_StartMovement(e->entity_id.s32, hit->entity_id.s32, -1, 0, 1, "Dunkle Ecke");
			gm_AddTime((int*) (dlg_local + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) dlg_local)->f_b8 = hit->entity_id.s32;
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(2, dlg_local);
			return;
		}
		gm_AddTime((int*) (dlg_local + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
		return;
	}
	case 2: {
		char* e;
		float f;

		gm_FindById((void**) &hit, 0, 0, ((HE_ACTION_RECORD*) dlg_local)->f_b8);
		gm_AddTime((int*) (dlg_local + 0x52), 0, 5, 0);
		if (hit == 0) {
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
			return;
		}
		e = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) dlg_local)->f_ac.s32);
		if (e == 0) {
			gm_AddTime((int*) (dlg_local + 0x52), 0, 1, 0);
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
			return;
		}
		if (gm_IsEntityAtBuilding(e, (char*) hit) == 0) {
			((HE_ACTION_RECORD*) dlg_local)->action_state = 2;
			gm_AddTime((int*) (dlg_local + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(2, dlg_local);
			return;
		}
		((HE_ACTION_RECORD*) dlg_local)->f_bc = ((HE_ACTION_RECORD*) dlg_local)->f_bc - 1;
		f = gm_GetEntitySkill(((char*) spiel_ActorSlots.gm_EntitySlotTable) + hit->slot_index.u16 * 0x21c, 2);
		if (((HE_ACTION_RECORD*) dlg_local)->f_c0 < 1) {
			((HE_ACTION_RECORD*) dlg_local)->f_c0 = ((HE_ACTION_RECORD*) dlg_local)->f_c0 + 1;
		}
		else {
			((HE_ACTION_RECORD*) dlg_local)->f_c0 += (gm_RandomFloat01() * 0.5f < f);
		}
		if (((HE_ACTION_RECORD*) dlg_local)->f_c0 > 2) {
			((HE_ACTION_RECORD*) dlg_local)->f_bc = 0;
		}
		gm_FindById((void**) &hit, 0, 0, ((HE_ACTION_RECORD*) dlg_local)->f_b0);
		if (hit == 0 || hit->slot_index.u16 == 0xffff) {
			goto fail;
		}
		if (((HE_ACTION_RECORD*) dlg_local)->f_bc <= 0) {
			cm_SendCancelCharacterActions(((ENTITY_SLOT*) e)->entity_id.s32);
			ch_StartMovement(
				((ENTITY_SLOT*) e)->entity_id.s32,
				hit->entity_id.s32,
				((HE_ACTION_RECORD*) dlg_local)->f_b4.s32,
				0,
				0,
				"Dunkle Ecke"
			);
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(3, dlg_local);
			return;
		}
		((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(1, dlg_local);
		return;
	}
	case 3: {
		char* e;
		char* rec;
		int found[3];
		int idx;
		int step;
		int tries;
		int i;
		int j;

		gm_AddTime((int*) (dlg_local + 0x52), 0, 5, 0);
		gm_FindById((void**) &hit, 0, 0, ((HE_ACTION_RECORD*) dlg_local)->f_b0);
		if (hit != 0 && hit->slot_index.u16 != 0xffff) {
			e = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) dlg_local)->f_ac.s32);
			if (e != 0 && gm_IsEntityAtBuilding(e, (char*) hit) == 0) {
				((HE_ACTION_RECORD*) dlg_local)->action_state = 3;
				gm_AddTime((int*) (dlg_local + 0x52), 0, 5, 0);
				((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(3, dlg_local);
				return;
			}
			((HE_ACTION_RECORD*) dlg_local)->f_c0 =
				(((((HE_ACTION_RECORD*) dlg_local)->f_c0) < (3) ? (((HE_ACTION_RECORD*) dlg_local)->f_c0) : (3)) > (0)
					 ? ((((HE_ACTION_RECORD*) dlg_local)->f_c0) < (3) ? (((HE_ACTION_RECORD*) dlg_local)->f_c0) : (3))
					 : (0));
			if (((HE_ACTION_RECORD*) dlg_local)->f_c0 != 0) {
				found[0] = -1;
				found[1] = -1;
				found[2] = -1;
				idx = (unsigned short) gm_RandomMod(0x200);
				step = ai_SlotSearchStepTable[gm_RandomMod(8) & 0xffff];
				tries = 0x200;
				i = 0;
				do {
					if (i >= ((HE_ACTION_RECORD*) dlg_local)->f_c0) {
						break;
					}
					if (gesetz_Storage.cm_CrimeRecords[idx].id != -1 &&
						gesetz_Storage.cm_CrimeRecords[idx].state == 1 &&
						gesetz_Storage.cm_CrimeRecords[idx].target_id !=
							*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + hit->slot_index.u16 * 0x21c + 4) &&
						gm_VergleicheDatum(dlg_local + 0x44, gesetz_Storage.cm_CrimeRecords[idx].timestamp) != 1) {
						found[i] = gesetz_Storage.cm_CrimeRecords[idx].id;
						i++;
					}
					tries--;
					idx = (idx + step) % 0x200;
				} while (tries != 0);
				((HE_ACTION_RECORD*) dlg_local)->f_c0 = i;
				j = 0;
				while (j < i) {
					cm_RequestLinkEvidence(
						found[j],
						*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + hit->slot_index.u16 * 0x21c + 4)
					);
					j++;
				}
				rec = gm_ff_Objekt(hit->object_list_head.s32, 2, 6, 0, 0x12c);
				if (rec != 0) {
					cm_BeginPacketFieldDelta(rec, *(int*) (rec + 2));
					j = 0;
					do {
						((void (*)(int, int, unsigned short, void*)) cm_AppendPacketFieldDelta)(
							4,
							1,
							(unsigned short) (rec + 0x1c + j * 4 - cm_AttrDeltaBase),
							&found[j]
						);
						j++;
					} while (j < 3);
					cm_RequestChangeAttribute();
				}
			}
			if (((HE_ACTION_RECORD*) dlg_local)->f_c0 != 0) {
				io_sprintf(text, 0x18a9);
				he_MessageBoxQuickjump(
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + hit->slot_index.u16 * 0x21c + 4),
					-1,
					text,
					0,
					0x5ec,
					hit->entity_id.s32,
					((HE_ACTION_RECORD*) dlg_local)->f_b4.s32,
					0,
					""
				);
			}
			else {
				io_sprintf(text, 0x18aa);
				he_MessageBoxQuickjump(
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + hit->slot_index.u16 * 0x21c + 4),
					-1,
					text,
					0,
					0x5ec,
					hit->entity_id.s32,
					((HE_ACTION_RECORD*) dlg_local)->f_b4.s32,
					0,
					""
				);
			}
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
			break;
		}
	fail:
		((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
		return;
	}
	case 4: {
		char* rec;
		int found[3];
		int idx;
		int step;
		int tries;
		int i;
		int j;
		int k;
		float f;

		gm_FindById((void**) &hit, 0, 0, ((HE_ACTION_RECORD*) dlg_local)->f_b0);
		if (hit != 0 && hit->slot_index.u16 != 0xffff) {
			((HE_ACTION_RECORD*) dlg_local)->f_c0 = 0;
			k = 3;
			do {
				f = gm_GetEntitySkill(((char*) spiel_ActorSlots.gm_EntitySlotTable) + hit->slot_index.u16 * 0x21c, 2);
				((HE_ACTION_RECORD*) dlg_local)->f_c0 =
					((HE_ACTION_RECORD*) dlg_local)->f_c0 + (gm_RandomFloat01() * 0.66f < f);
				k--;
			} while (k != 0);
			if (((HE_ACTION_RECORD*) dlg_local)->f_c0 != 0) {
				found[0] = -1;
				found[1] = -1;
				found[2] = -1;
				idx = (unsigned short) gm_RandomMod(0x200);
				step = ai_SlotSearchStepTable[gm_RandomMod(8) & 0xffff];
				tries = 0x200;
				i = 0;
				do {
					if (i >= ((HE_ACTION_RECORD*) dlg_local)->f_c0) {
						break;
					}
					if (gesetz_Storage.cm_CrimeRecords[idx].id != -1 &&
						gesetz_Storage.cm_CrimeRecords[idx].state == 1 &&
						gesetz_Storage.cm_CrimeRecords[idx].target_id !=
							*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + hit->slot_index.u16 * 0x21c + 4) &&
						gm_VergleicheDatum(dlg_local + 0x44, gesetz_Storage.cm_CrimeRecords[idx].timestamp) != 1) {
						found[i] = gesetz_Storage.cm_CrimeRecords[idx].id;
						i++;
					}
					tries--;
					idx = (idx + step) % 0x200;
				} while (tries != 0);
				((HE_ACTION_RECORD*) dlg_local)->f_c0 = i;
				j = 0;
				while (j < i) {
					cm_RequestLinkEvidence(
						found[j],
						*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + hit->slot_index.u16 * 0x21c + 4)
					);
					j++;
				}
				rec = gm_ff_Objekt(hit->object_list_head.s32, 2, 6, 0, 0x12c);
				if (rec != 0) {
					cm_BeginPacketFieldDelta(rec, *(int*) (rec + 2));
					j = 0;
					do {
						((void (*)(int, int, unsigned short, void*)) cm_AppendPacketFieldDelta)(
							4,
							1,
							(unsigned short) (rec + 0x1c + j * 4 - cm_AttrDeltaBase),
							&found[j]
						);
						j++;
					} while (j < 3);
					cm_RequestChangeAttribute();
				}
			}
			if (((HE_ACTION_RECORD*) dlg_local)->f_c0 != 0) {
				io_sprintf(text, 0x18a9);
				he_MessageBoxQuickjump(
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + hit->slot_index.u16 * 0x21c + 4),
					-1,
					text,
					0,
					0x5ec,
					hit->entity_id.s32,
					((HE_ACTION_RECORD*) dlg_local)->f_b4.s32,
					0,
					""
				);
				*(GM_CLOCK_TIMESTAMP*) (dlg_local + 0x52) = gm_ClockTimestampNow;
			}
			else {
				io_sprintf(text, 0x18aa);
				he_MessageBoxQuickjump(
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + hit->slot_index.u16 * 0x21c + 4),
					-1,
					text,
					0,
					0x5ec,
					hit->entity_id.s32,
					((HE_ACTION_RECORD*) dlg_local)->f_b4.s32,
					0,
					""
				);
				*(GM_CLOCK_TIMESTAMP*) (dlg_local + 0x52) = gm_ClockTimestampNow;
			}
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
			return;
		}
		((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
		return;
	}
	}
}

/* ADDRESS: GOLDDETL 0x0053e1b0 */
/* ADDRESS: GOLDDE 0x0054fb50 */
void he_AllocSmokeEffect(char* o)
{
	BUILDING_RECORD* e;
	char* t;

	gm_FindById((void**) (&e), 0, 0, ((HE_ACTION_RECORD*) o)->f_ac.s32);
	if (e != 0 && e->scene_object.s32 != 0) {
		t = ob_ObjectIsPotion(*(unsigned short*) (o + 0xc2));
		if (t != 0 && ((SPECIAL_OBJECT_OFFER*) t)->reuseDelay != 0) {
			*(GM_CLOCK_TIMESTAMP*) (o + 0xb4) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0xb4), 0, ((SPECIAL_OBJECT_OFFER*) t)->reuseDelay, 0);
			((HE_ACTION_RECORD*) o)->f_b0 = 0;
			((HE_ACTION_RECORD*) o)->action_state = 0;
			return;
		}
	}
	he_FreeHandlungsEinheit(o);
}

/* ADDRESS: GOLDTL 0x00557f00 */
/* ADDRESS: GOLDDETL 0x0053e260 */
/* ADDRESS: GOLDDE 0x0054fc00 */
void he_SpawnTimedRauchEffect(BUILDING_RECORD* o)
{
	struct RGBA_COLOR c;
	float v[4];

	c.b = 0xa0;
	c.g = 0xff;
	c.r = 0x64;
	v[0] = 0.0f;
	v[1] = 200.0f;
	v[2] = 0.0f;
	d3t_PartCreateSphereFlow(o->scene_object.s32, "Rauch", 1, c, v, 0x12c, 1, 30.0f, 2.0f, 7.5f, 0.4f, 1.0f);
}

/* ADDRESS: GOLDTL 0x00557f70 */
/* ADDRESS: GOLDDETL 0x0053e2d0 */
/* ADDRESS: GOLDDE 0x0054fc70 */
void he_SpawnTimedPunkteEffect(BUILDING_RECORD* o)
{
	struct EFFECT_RGBA c;
	float v[4];

	c.b = 0x50;
	c.g = 0x1e;
	c.r = 0x32;
	v[0] = 0.0f;
	v[1] = 50.0f;
	v[2] = 0.0f;
	((
		void (*)(int, char*, int, struct EFFECT_RGBA, float*, int, int, float, float, float, float, float)
	) d3t_PartCreateSphereFlow)(o->scene_object.s32, "punkte_nm_2", 1, c, v, 0x12c, 1, 50.0f, 1.0f, 2.0f, 0.5f, 0.5f);
}

/* ADDRESS: GOLDDETL 0x0053e340 */
/* ADDRESS: GOLDDE 0x0054fce0 */
void he_RunTimedEffectAction(char* action)
{
	char* target;
	int saved_ctx;

	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		gm_FindById((void**) (&target), 0, 0, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (target == 0 || ((BUILDING_RECORD*) target)->scene_object.p == 0) {
			goto kill;
		}
		saved_ctx = d3_CurrentContextIndex;
		d3_SelectUniverse(0, 1);
		if (*(unsigned short*) (action + 0xc2) == 0x177) {
			*(char**) (action + 0xb0) = ((char* (*)(char*) ) he_SpawnTimedRauchEffect)(target);
		}
		else if (*(unsigned short*) (action + 0xc2) == 0x178) {
			*(char**) (action + 0xb0) = ((char* (*)(char*) ) he_SpawnTimedPunkteEffect)(target);
		}
		d3_SelectUniverse(saved_ctx, 1);
		((HE_ACTION_RECORD*) action)->action_state = *(char**) (action + 0xb0) != 0 ? 1 : -1;
		break;
	case 1:
		if (gm_VergleicheDatum(&gm_ClockTimestampNow, action + 0xb4) == 1) {
			if (*(char**) (action + 0xb0) != 0 && m_is_valid_ptr(*(char**) (action + 0xb0)) != 0) {
				*(int*) (*(char**) (action + 0xb0) + 0x24) = 0;
			}
			((HE_ACTION_RECORD*) action)->action_state = 2;
		}
		else if (*(char**) (action + 0xb0) == 0) {
			((HE_ACTION_RECORD*) action)->action_state = 0;
		}
		break;
	case 2:
		if (*(char**) (action + 0xb0) == 0 || (*(*(char**) (action + 0xb0) + 0x20) & 2) != 0) {
			((HE_ACTION_RECORD*) action)->action_state = -1;
		}
		break;
	case -2:
	case -1:
		gm_FindById((void**) (&target), 0, 0, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (*(char**) (action + 0xb0) != 0 && m_is_valid_ptr(*(char**) (action + 0xb0)) != 0) {
			saved_ctx = d3_CurrentContextIndex;
			d3_SelectUniverse(0, 1);
			d3ps_Delete(*(char**) (action + 0xb0));
			d3_SelectUniverse(saved_ctx, 1);
		}
	kill:
		he_FreeHandlungsEinheit(action);
		break;
	}
}

/* ADDRESS: GOLDDETL 0x0053e4e0 */
/* ADDRESS: GOLDDE 0x0054fe80 */
void he_AllocPotionUnkendunk(char* o)
{
	char* t;

	*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
	t = ob_ObjectIsPotion(0x178);
	if (t != 0 && ((SPECIAL_OBJECT_OFFER*) t)->reuseDelay != 0) {
		*(GM_CLOCK_TIMESTAMP*) (o + 0xb0) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0xb0), 0, ((SPECIAL_OBJECT_OFFER*) t)->reuseDelay, 0);
		return;
	}
	he_FreeHandlungsEinheit(o);
}

/* ADDRESS: GOLDTL 0x00558220 */
/* ADDRESS: GOLD 0x00550170 */
/* ADDRESS: GOLDDETL 0x0053e580 */
/* ADDRESS: GOLDDE 0x0054ff20 */
void he_RunPotionUnkendunk(char* obj)
{
	ENTITY_SLOT* slot;
	char* e;
	void* q;
	int v;
	int i;
	int* id;

	v = ((HE_ACTION_RECORD*) obj)->action_state;
	if (v < -2) {
		return;
	}
	if (v < 0) {
		he_FreeHandlungsEinheit(obj);
		return;
	}
	if (v != 0) {
		return;
	}
	q = gm_SearchTable67(((HE_ACTION_RECORD*) obj)->f_ac.s32);
	if (q == 0) {
		he_FreeHandlungsEinheit(obj);
		return;
	}
	for (i = 0; i < 768; i++) {
		slot = &((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
		id = &slot->entity_id.s32;
		if (slot->health.u8 > 0 && slot->character_instance.s32 != 0 && slot->home_building.vp == q &&
			slot->current_building.s32 != 0 && gm_RandomFloat01() > 0.5 &&
			*(int*) (slot->character_instance.p + 0x2c) == ((HE_ACTION_RECORD*) obj)->f_ac.s32) {
			e = (char*) sim_StartEntityQueryByType(slot->current_building.up);
			cm_RequestChangePlayerHe(*id, 0, 0);
			cm_RequestCancelEntityEvent(*id);
			if (e != 0) {
				ch_StartMovement(*id, *(int*) (slot->current_building.p + 1), *(int*) (e + 2), 0, 0, "Unkendunk");
			}
		}
	}
	*(GM_CLOCK_TIMESTAMP*) (obj + 0x52) = gm_ClockTimestampNow;
	gm_AddTime(obj + 0x52, 0, 0x1e, 0);
	if (gm_VergleicheDatum(&gm_ClockTimestampNow, obj + 0xb0) == 1) {
		he_FreeHandlungsEinheit(obj);
	}
}

/* ADDRESS: GOLDTL 0x00558370 */
/* ADDRESS: GOLDDETL 0x0053e6d0 */
/* ADDRESS: GOLD 0x005502c0 */
/* ADDRESS: GOLDDE 0x00550070 */
int he_SpawnSensenmann(char* action)
{
	int savedContext;
	int action_addr;
	int obj;
	int src_obj;
	int dst_obj;
	void* out;
	int node;
	VEC cur;
	VEC pos;
	VEC rot;
	VEC dir;

	savedContext = d3_CurrentContextIndex;
	d3_SelectUniverse(0, 1);
	action_addr = (int) action;
	gm_FindById(&out, 0, 0, ((HE_ACTION_RECORD*) action_addr)->f_b0);
	obj = (int) out;
	if (obj == 0) {
		goto fail;
	}
	node = *(int*) (obj + 0x61);
	if (!node || !(node = *(int*) (node + 0x1cc)) || !*(int*) (node + SENS_MODEL_OFS)) {
		goto fail;
	}

	{
		src_obj = obj;
		gm_FindById(&out, 0, 0, ((HE_ACTION_RECORD*) action_addr)->f_b4.s32);
		obj = (int) out;
		if (obj == 0) {
			goto fail;
		}
		node = *(int*) (obj + 0x61);
		if (!node || !(node = *(int*) (node + 0x1cc)) || !*(int*) (node + SENS_MODEL_OFS)) {
			goto fail;
		}
		dst_obj = obj;

		if (((HE_ACTION_RECORD*) action_addr)->f_c4.s32 == 0) {
			d3r_World((char*) *(int*) (src_obj + 0x61), (char*) (*(int*) (src_obj + 0x61) + 0x4c), &cur.x);
			cur.y = cur.y + *(float*) (*(int*) (*(int*) (*(int*) (src_obj + 0x61) + 0x1cc) + SENS_MODEL_OFS) + 0x1d4) +
					80.0f;
			d3r_World((char*) *(int*) (dst_obj + 0x61), (char*) (*(int*) (dst_obj + 0x61) + 0x4c), &pos.x);
			pos.y = pos.y + *(float*) (*(int*) (*(int*) (*(int*) (dst_obj + 0x61) + 0x1cc) + SENS_MODEL_OFS) + 0x1d4) +
					80.0f;
			rot.x = 0;
			rot.y = 0;
			rot.z = 0;
			dir.x = pos.x - cur.x;
			dir.y = pos.y - cur.y;
			dir.z = pos.z - cur.z;
			rot.y = vGetYAngleBetween((int) d3_UnitAxisVectors, (int) &dir.x);
		}
		else {
			*(int*) &rot.x = *(int*) (action_addr + 0xe0);
			*(int*) &rot.y = *(int*) (action_addr + 0xe4);
			*(int*) &rot.z = *(int*) (action_addr + 0xe8);
			*(int*) &cur.x = ((HE_ACTION_RECORD*) action_addr)->f_d0.s32;
			*(int*) &cur.y = *(int*) (action_addr + 0xd4);
			*(int*) &cur.z = *(int*) (action_addr + 0xd8);
			d3r_World((char*) *(int*) (dst_obj + 0x61), (char*) (*(int*) (dst_obj + 0x61) + 0x4c), &pos.x);
			pos.y = pos.y + *(float*) (*(int*) (*(int*) (*(int*) (dst_obj + 0x61) + 0x1cc) + SENS_MODEL_OFS) + 0x1d4) +
					80.0f;
			dir.x = pos.x - cur.x;
			dir.y = pos.y - cur.y;
			dir.z = pos.z - cur.z;
		}
		obj = d3_CreateObject(0, &cur.x, &rot.x, "Sensenmann");
		((HE_ACTION_RECORD*) action_addr)->f_c8.s32 = obj;
		if (obj == 0) {
			d3_SelectUniverse(savedContext, 1);
			return 0;
		}
		{
			((HE_ACTION_RECORD*) action_addr)->f_c4.s32 = 1;
			*(int*) (action_addr + 0xe0) = *(int*) (obj + 0x84);
			*(int*) (action_addr + 0xe4) = *(int*) (obj + 0x88);
			*(int*) (action_addr + 0xe8) = *(int*) (obj + 0x8c);
			((HE_ACTION_RECORD*) action_addr)->f_d0.s32 = *(int*) (obj + 0x4c);
			*(int*) (action_addr + 0xd4) = *(int*) (obj + 0x50);
			*(int*) (action_addr + 0xd8) = *(int*) (obj + 0x54);
#if defined(REBREW_GOLD)
			*(unsigned char*) (obj + 0x211) = *(unsigned char*) (obj + 0x211) & 0xfd;
			*(unsigned char*) (((HE_ACTION_RECORD*) action_addr)->f_c8.s32 + 0x212) =
				*(unsigned char*) (((HE_ACTION_RECORD*) action_addr)->f_c8.s32 + 0x212) | 0xc;
			*(unsigned char*) (((HE_ACTION_RECORD*) action_addr)->f_c8.s32 + 0x213) =
				*(unsigned char*) (((HE_ACTION_RECORD*) action_addr)->f_c8.s32 + 0x213) & 0xfb;
#else
			*(unsigned char*) (obj + 0x214) = *(unsigned char*) (obj + 0x214) & 0x7f;
			*(unsigned char*) (((HE_ACTION_RECORD*) action_addr)->f_c8.s32 + 0x216) =
				*(unsigned char*) (((HE_ACTION_RECORD*) action_addr)->f_c8.s32 + 0x216) | 3;
			*(unsigned char*) (((HE_ACTION_RECORD*) action_addr)->f_c8.s32 + 0x217) =
				*(unsigned char*) (((HE_ACTION_RECORD*) action_addr)->f_c8.s32 + 0x217) & 0xfe;
#endif
			d3t_StartAnimation(((HE_ACTION_RECORD*) action_addr)->f_c8.s32, "*sensenmann.baf", 1);
			((HE_ACTION_RECORD*) action_addr)->f_ec = gm_GameTicks;
			d3_SelectUniverse(savedContext, 1);
			return 1;
		}
	}
fail:
	d3_SelectUniverse(savedContext, 1);
	return 0;
}

/* ADDRESS: GOLDTL 0x00558680 */
/* ADDRESS: GOLDDETL 0x0053e9e0 */
/* ADDRESS: GOLDDE 0x00550370 */
int he_StepSensenmannMove(HE_ACTION_RECORD* action)
{
	int saved;
	int level;
	int handle;
	int rec;
	int block;
	int ret;

	saved = d3_CurrentContextIndex;
	d3_SelectUniverse(0, 1);
	block = action->f_c8.s32;
	if (block != 0) {
		rec = *(int*) (block + 0x1cc);
		if (rec != 0 && *(int*) (rec + SENS_MODEL_OFS) != 0) {
			gm_FindById((void**) &handle, 0, 0, action->f_b4.s32);
			if (handle != 0) {
				rec = ((BUILDING_RECORD*) handle)->scene_object.s32;
				if (rec != 0) {
					level = *(int*) (rec + 0x1cc);
					if (level != 0 && *(int*) (level + SENS_MODEL_OFS) != 0) {
						float pos1[4];
						float pos2[4];
						float dir[4];
						float scale;
						int speed;

						if (*(int*) (action->f_c8.s32 + 0x1d0) != 0) {
							action->f_ec = gm_GameTicks;
							d3_SelectUniverse(saved, 1);
							return 1;
						}
						d3r_World((char*) rec, (char*) rec + 0x4c, pos1);
						block = action->f_c8.s32;
						d3r_World((char*) block, (char*) block + 0x4c, pos2);
						dir[0] = pos1[0] - pos2[0];
						dir[1] = pos1[1] - pos2[1];
						dir[1] = 0.0f;
						dir[2] = pos1[2] - pos2[2];
						{
							int row;
							int col;
							float len;

							len = sqrt((dir[0] * dir[0] + dir[2] * dir[2]));
							d3sm_3D2SuperMap(
								(float*) (*(int*) ((char*) d3_SceneCtxData.d3_Universes + 0xb0)),
								pos1,
								&col,
								&row,
								&scale
							);
							pos1[1] = scale + 80.0f;
							dir[0] = pos1[0] - pos2[0];
							dir[1] = pos1[1] - pos2[1];
							dir[2] = pos1[2] - pos2[2];
							if (len < 45.0f) {
								ret = 2;
								action->f_c4.s32 = 0;
								goto done;
							}
						}
						scale = (float) (unsigned int) gm_GameTicks - (float) (unsigned int) action->f_ec;

						{
							int row;
							int col;
							float len;

							ret = 1;
							level = (*(int*) ((char*) d3_SceneCtxData.d3_Universes + 0xb0));
							speed = gm_GetGameSpeedSetting();
							action->f_ec = gm_GameTicks;
							scale = ((float) (unsigned int) speed * 0.25f + 0.5f) * scale;
							vNormalize(dir);
							dir[0] = scale * dir[0];
							dir[1] = scale * dir[1];
							dir[2] = scale * dir[2];
							pos1[0] = dir[0] + pos2[0];
							pos1[1] = dir[1] + pos2[1];
							pos1[2] = dir[2] + pos2[2];
							d3sm_3D2SuperMap((float*) level, pos1, &row, &col, &len);
							if (pos1[1] < len + 80.0f) {
								pos1[1] = scale * 0.978 + pos1[1];
								pos1[0] = scale * dir[0] * 0.1f + pos2[0];
								pos1[2] = scale * dir[2] * 0.1f + pos2[2];
							}
						}
						rec = action->f_c8.s32;
						action->f_e0 = *(int*) (rec + 0x84);
						action->f_e4 = *(int*) (rec + 0x88);
						action->f_e8 = *(int*) (rec + 0x8c);
						action->f_d0.f32 = pos1[0];
						*(float*) (((char*) action) + 0xd4) = pos1[1];
						*(float*) (((char*) action) + 0xd8) = pos1[2];
						d3_SetObjectPosition((char*) rec, pos1);
					done:
						d3_SelectUniverse(saved, 1);
						return ret;
					}
				}
			}
		}
	}
	d3_SelectUniverse(saved, 1);
	return 0;
}

/* ADDRESS: GOLDDETL 0x0053ed30 */
/* ADDRESS: GOLDDE 0x005506c0 */
int he_AimSensenmann(HE_ACTION_RECORD* u)
{
	BUILDING_RECORD* x;
	struct vec4 b;
	struct vec4 a;
	struct vec4 d;
	int t;
	char* c;

	t = d3_CurrentContextIndex;
	d3_SelectUniverse(0, 1);
	c = u->f_c8.p;
	if (c != 0 && *(char**) (c + 0x1cc) != 0 && *(char**) (*(char**) (c + 0x1cc) + SENS_MODEL_OFS) != 0) {
		gm_FindById((void**) (&x), 0, 0, u->f_b4.s32);
		if (x != 0 && x->scene_object.p != 0 && *(char**) (x->scene_object.p + 0x1cc) != 0 &&
			*(char**) (*(char**) (x->scene_object.p + 0x1cc) + SENS_MODEL_OFS) != 0) {
			d3r_World(x->scene_object.p, x->scene_object.p + 0x4c, &a);
			a.y =
				(a.y + *(float*) (*(char**) (*(char**) (x->scene_object.p + 0x1cc) + SENS_MODEL_OFS) + 0x1d4)) + 80.0f;
			d3r_World(u->f_c8.p, u->f_c8.p + 0x4c, &b);
			d.x = a.x - b.x;
			d.y = a.y - b.y;
			d.z = a.z - b.z;
			vGetYAngleBetween((int) &d, (int) (u->f_c8.p + 0x84));
			u->f_e0 = *(int*) (u->f_c8.p + 0x84);
			u->f_e4 = *(int*) (u->f_c8.p + 0x88);
			u->f_e8 = *(int*) (u->f_c8.p + 0x8c);
			u->f_d0.f32 = b.x;
			*(float*) (((char*) u) + 0xd4) = b.y;
			*(float*) (((char*) u) + 0xd8) = b.z;
			u->f_c4.s32 = 1;
			d3_SelectUniverse(t, 1);
			return 1;
		}
	}
	d3_SelectUniverse(t, 1);
	return 0;
}

/* Places the camera at the referenced entity's aim point once both the
 * camera chain and the resolved entity expose a view target. The aim vector
 * is rotated by the view direction and sent as a placement message. */
/* ADDRESS: GOLDTL 0x00558b70 */
/* ADDRESS: GOLDDETL 0x0053eed0 */
/* ADDRESS: GOLDDE 0x00550850 */
unsigned int he_PlaceSensenmannCamera(HE_ACTION_RECORD* eventRecord)
{
	float from[4];
	float to[4];
	float aim[4];
	float delta[4];
	float angle;
	int saved;
	BUILDING_RECORD* ent;
	char* view;

	saved = d3_CurrentContextIndex;
	d3_SelectUniverse(0, 1);

	view = eventRecord->f_c8.p;
	if (view == 0) {
		goto fail;
	}
	view = *(char**) (view + 0x1cc);
	if (view == 0) {
		goto fail;
	}
	if (*(int*) (view + SENS_MODEL_OFS) == 0) {
		goto fail;
	}
	gm_FindById((void**) &ent, 0, 0, eventRecord->f_b4.s32);

	if (ent == 0) {
		goto fail;
	}
	view = ent->scene_object.p;
	if (view == 0) {
		goto fail;
	}
	view = *(char**) (view + 0x1cc);
	if (view == 0) {
		goto fail;
	}
	if (*(int*) (view + SENS_MODEL_OFS) == 0) {
		goto fail;
	}
	view = ent->scene_object.p;
	d3r_World(view, view + 0x4c, from);

	from[1] = from[1] + *(float*) (*(char**) (*(char**) (ent->scene_object.p + 0x1cc) + SENS_MODEL_OFS) + 0x1d4);
	from[1] = from[1] + 80.0f;

	d3r_World(eventRecord->f_c8.p, eventRecord->f_c8.p + 0x4c, to);
	delta[0] = from[0] - to[0];
	delta[1] = from[1] - to[1];
	delta[2] = from[2] - to[2];
	d3r_WorldNormal(eventRecord->f_c8.p, (char*) &d3_UnitAxisVectors, aim);
	angle = vGetYAngleBetween((int) aim, (int) delta);
	view = eventRecord->f_c8.p;
	if (view == 0) {
		goto fail;
	}
	aim[0] = *(float*) (view + 0x84);
	aim[1] = *(float*) (view + 0x88);
	aim[2] = *(float*) (view + 0x8c);
	aim[1] = aim[1] + angle;
	d3t_SetObject(view, to, aim, 0x78, 8);
	d3_SelectUniverse(saved, 1);
	return 1;
fail:
	d3_SelectUniverse(saved, 1);
	return 0;
}

/* ADDRESS: GOLDTL 0x00558d10 */
/* ADDRESS: GOLDDETL 0x0053f070 */
/* ADDRESS: GOLDDE 0x005509f0 */
void he_AllocSensenmann(char* e)
{
	char buf[0x200];
	GM_CLOCK_TIMESTAMP* clock;
	Bld* p;
	Bld* inst_base;
	BUILDING_PROTOTYPE* q;
	int idx;
	unsigned int bit_lo;
	unsigned int bit_hi;
	int n;

	clock = (GM_CLOCK_TIMESTAMP*) (e + 0x52);
	*clock = gm_ClockTimestampNow;
	idx = ((HE_ACTION_RECORD*) e)->f_b8;
	n = 0x100;
	inst_base = (Bld*) spiel_BuildingStateData.lpGebaeudeINST;
	do {
		BUILDING_PROTOTYPE* prot_base;

		prot_base = (BUILDING_PROTOTYPE*) (*(void* volatile*) &gm_QueryBaseRegistry.lpGebaeudePROT);
		bit_hi = 0;
		p = &inst_base[idx];
		q = &prot_base[p->kind];
		bit_lo = 0;
		if (q->category > 0x1f) {
			bit_hi = 1 << (q->category - 0x20);
		}
		else {
			bit_lo = 1 << q->category;
		}
		if (p->x27 != 0xffff && ((bit_lo & 0x807c4110U) != 0 || (bit_hi & 1) != 0)) {
			break;
		}
		p = 0;
		n--;
		idx = (idx + ((HE_ACTION_RECORD*) e)->f_bc) % 256;
	} while (n != 0);
	((HE_ACTION_RECORD*) e)->f_b8 = (((HE_ACTION_RECORD*) e)->f_bc + idx) % 256;
	if (p == 0) {
		he_FreeHandlungsEinheit(e);
	}
	else {
		io_sprintf(buf, (int) "EvtSensenmann: next target = %G", p);
	}
	((HE_ACTION_RECORD*) e)->f_b4.s32 = p->id;
	if (he_SpawnSensenmann(e) == 0) {
		he_FreeHandlungsEinheit(e);
	}
	gm_AddTime(clock, 0, 0xf, 0);
}

/* ADDRESS: GOLDDETL 0x0053f1e0 */
/* ADDRESS: GOLDDE 0x00550b60 */
void he_RunSensenmann(char* action)
{
	int n;
	char message[0x200];
	int move_result;
	int building_index;
	unsigned int category_mask_low;
	unsigned int category_mask_high;
	Bld* p;
	BUILDING_PROTOTYPE* prototype;

	if (((HE_ACTION_RECORD*) action)->action_state == -2 || ((HE_ACTION_RECORD*) action)->action_state == -1) {
		if (((HE_ACTION_RECORD*) action)->f_c8.s32 != 0) {
			d3_KillObject((D3_OBJECT*) (((HE_ACTION_RECORD*) action)->f_c8.s32));
		}
		if (he_SensenmannMusicActive != 0) {
			msx_RestoreMusicIfAllowed();
		}
		he_SensenmannMusicActive = 0;
		he_FreeHandlungsEinheit(action);
		return;
	}
	if (((HE_ACTION_RECORD*) action)->f_c8.s32 == 0 && he_SpawnSensenmann(action) == 0) {
		he_FreeHandlungsEinheit(action);
		if (he_SensenmannMusicActive != 0) {
			msx_RestoreMusicIfAllowed();
		}
		he_SensenmannMusicActive = 0;
		return;
	}
	if (he_SensenmannMusicActive == 0) {
		msx_StartMusicIfAllowed("cd2\\DerSeuchenzug.mp3");
		if (tp_msx_CurrentTrack != 0) {
			he_SensenmannMusicActive = 1;
		}
	}
	*(struct pos14_EvtSensenmann*) (action + 0x52) = (*(struct pos14_EvtSensenmann*) &gm_ClockTimestampNow);
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		move_result = he_StepSensenmannMove((void*) action);
		if (move_result == 1) {
			((HE_ACTION_RECORD*) action)->action_state = 0;
			gm_AddTime(action + 0x52, 0, 2, 0);
			return;
		}
		if (move_result == 2) {
			((HE_ACTION_RECORD*) action)->f_b0 = ((HE_ACTION_RECORD*) action)->f_b4.s32;
			if (((HE_ACTION_RECORD*) action)->f_c0 <= 0) {
				if (((HE_ACTION_RECORD*) action)->f_c0 == 0) {
					((HE_ACTION_RECORD*) action)->f_b4.s32 = ((HE_ACTION_RECORD*) action)->f_ac.s32;
					if (he_PlaceSensenmannCamera((void*) action)) {
						gm_AddTime(action + 0x52, 0, 0xf, 0);
						((HE_ACTION_RECORD*) action)->action_state = 2;
						((HE_ACTION_RECORD*) action)->f_c0 = ((HE_ACTION_RECORD*) action)->f_c0 - 1;
						return;
					}
					gm_AddTime(action + 0x52, 0, 2, 0);
					((HE_ACTION_RECORD*) action)->action_state = -1;
					return;
				}
				((HE_ACTION_RECORD*) action)->action_state = -1;
				return;
			}
			n = 0x100;
			building_index = ((HE_ACTION_RECORD*) action)->f_b8;
			do {
				category_mask_low = 0;
				p = &((Bld*) spiel_BuildingStateData.lpGebaeudeINST)[building_index];
				prototype = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[p->kind];
				category_mask_high = 0;
				if (prototype->category > 0x1f) {
					category_mask_high = 1 << (prototype->category - 0x20);
				}
				else {
					category_mask_low = 1 << prototype->category;
				}
				if (p->x27 != 0xffff && ((category_mask_low & 0x807c4110) || (category_mask_high & 1))) {
					break;
				}
				p = 0;
				n--;
				building_index = (building_index + ((HE_ACTION_RECORD*) action)->f_bc) % 256;
			} while (n != 0);
			((HE_ACTION_RECORD*) action)->f_b8 = (((HE_ACTION_RECORD*) action)->f_bc + building_index) % 256;
			if (p == 0) {
				((HE_ACTION_RECORD*) action)->action_state = -1;
				return;
			}
			io_sprintf(message, (int) "EvtSensenmann: next target = %G", p);
			((HE_ACTION_RECORD*) action)->f_b4.s32 = p->id;
			((HE_ACTION_RECORD*) action)->f_c0 = ((HE_ACTION_RECORD*) action)->f_c0 - 1;
			if (he_PlaceSensenmannCamera((void*) action)) {
				gm_AddTime(action + 0x52, 0, 0xf, 0);
				((HE_ACTION_RECORD*) action)->action_state = 2;
				return;
			}
			gm_AddTime(action + 0x52, 0, 2, 0);
			((HE_ACTION_RECORD*) action)->action_state = -1;
			return;
		}
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->action_state = -1;
		return;
	case 2:
		gm_AddTime(action + 0x52, 0, 2, 0);
		if (he_AimSensenmann((void*) action)) {
			((HE_ACTION_RECORD*) action)->action_state = 0;
			return;
		}
		msg_PestEnd();
		((HE_ACTION_RECORD*) action)->action_state = -1;
		return;
	}
}

/* ADDRESS: GOLDDETL 0x0053f520 */
/* ADDRESS: GOLDDE 0x00550ea0 */
void he_InitAction0x79Report(char* e)
{
	*(int*) (e + 0x70) = 0;
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	*(short*) (e + 0x56) = 7;
	*(int*) (e + 0x58) = 0;
}

/* ADDRESS: GOLDTL 0x00559200 */
/* ADDRESS: GOLDDETL 0x0053f560 */
/* ADDRESS: GOLDDE 0x00550ee0 */
/* ADDRESS: GOLD 0x00551130 */
void he_RunBroadcast(char* o)
{
	int n;
	char g[0xbc];
	char h[0xd0];
	char text[0x100];
	char rows[8][0x24];
	int i;
	char* e;

	n = 8;
	switch (*(int*) (o + 0x70)) {
	case 1:
		gm_AddTime(o + 0x52, 0x18, 0, 0);
		*(unsigned short*) (o + 0x56) = 7;
		*(int*) (o + 0x58) = 0;
		*(int*) (o + 0x70) = 0;
		return;
	case 0:
		gm_RankPlayers(&n, rows[0]);
		*(unsigned short*) (h + 0) = 1;
		*(unsigned short*) (h + 2) = 3;
		*(unsigned short*) (h + 4) = 0xcf;
		for (i = 0; i < 5; i++) {
			io_sprintf(text, (int) "%s", i + 0x16b7);
			strncpy(h + 6 + i * 0x18, text, 0x18);
			h[6 + i * 0x18 + 0x17] = 0;
		}
		strcpy(h + 0x7e, ((char*) gm_TownBaseBlock.gm_TownTable + 0x20) + gm_ActiveTownIndex * 0x2f4);
		strcpy(h + 0x9e, "Verm\xf6gen");
		strcpy(h + 0xb6, "Gewinnpunkte");
		h[0xce] = n;
		bc_Send((int) h, *(unsigned short*) (h + 4));
		for (i = 0; i < n; i++) {
			*(unsigned short*) (g + 0) = 1;
			*(unsigned short*) (g + 2) = 2;
			*(unsigned short*) (g + 4) = 0xb9;
			e = ((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[*(unsigned short*) rows[i]]);
			*(int*) (g + 6) = ((ENTITY_SLOT*) e)->entity_id.s32;
			*(int*) (g + 0xa) = gm_AmountToUnits(*(int*) (rows[i] + 4), gm_ActiveTownIndex);
			*(int*) (g + 0xe) = *(int*) (rows[i] + 0x20);
			g[0x12] = n;
			if (e[2] == 6 || e[2] == 7) {
				g[0x13] = 1;
			}
			else {
				g[0x13] = 2;
			}
			*(HE_BROADCAST_TAG5*) (g + 0x14) = *(HE_BROADCAST_TAG5*) (e + 0x80);
			strncpy(g + 0x19, e + 0x30, 0x18);
			g[0x30] = 0;
			io_sprintf(text, (int) "%s", (e[9] ? 0x18f : 0x130) + (unsigned char) e[0x164]);
			strncpy(g + 0x31, text, 0x20);
			g[0x50] = 0;
			io_sprintf(text, (int) "%s", (e[9] ? 0x11e : 0x114) + (unsigned char) e[0xd]);
			strncpy(g + 0x51, text, 0x20);
			g[0x50] = 0;
			io_sprintf(text, (int) "%s", (e[9] ? 0x27b : TXT_OFFICE_NAMES) + (unsigned char) e[0x166]);
			strncpy(g + 0x71, text, 0x24);
			g[0x94] = 0;
			io_sprintf(text, (int) "%s", (e[9] ? 0x27b : TXT_OFFICE_NAMES) + (unsigned char) e[0x169]);
			strncpy(g + 0x95, text, 0x24);
			g[0xb8] = 0;
			bc_Send((int) g, *(unsigned short*) (g + 4));
		}
		*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(o + 0x52, 1, 0, 0);
		if (*(unsigned short*) (o + 0x56) >= 0x15) {
			*(int*) (o + 0x70) += 1;
		}
		break;
	}
}

/* ADDRESS: GOLD 0x00551510 */
/* ADDRESS: GOLDTL 0x005595e0 */
/* ADDRESS: GOLDDETL 0x0053f940 */
/* ADDRESS: GOLDDE 0x005512c0 */
void he_InitPoliticians(char* o)
{
	int i;

	((HE_ACTION_RECORD*) o)->action_state = 0;
	if ((o[0x78] & 4) == 0) {
		for (i = 0; i < 10; i++) {
			((struct POLITICIANS_SLOT*) (o + 0xac))[i].a = -1;
			((struct POLITICIANS_SLOT*) (o + 0xac))[i].b = -1;
			((struct POLITICIANS_SLOT*) (o + 0xac))[i].c[0] = 0;
			((struct POLITICIANS_SLOT*) (o + 0xac))[i].c[1] = 0;
			((struct POLITICIANS_SLOT*) (o + 0xac))[i].c[2] = 0;
			((struct POLITICIANS_SLOT*) (o + 0xac))[i].c[3] = 0;
		}
		*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
		((HE_ACTION_RECORD*) o)->due_hour.s16 = 0xb;
		((HE_ACTION_RECORD*) o)->due_minute = 0;
		((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(0, o);
	}
}

/* ADDRESS: GOLDDETL 0x0053f9c0 */
/* ADDRESS: GOLDDE 0x00551340 */
int he_ReturnPoliticianFromJob(struct slot* s)
{
	struct obj* o;
	int r;

	if (s->id != -1) {
		o = gm_LookupEntityRecordById(s->id);
		if (o == 0) {
			goto clear;
		}
		gm_FindById((void**) (&r), 0, 0, s->item);
		if (r == 0) {
			if (o->shown != 0) {
				cm_SendEntityLookup(s->id);
				cm_RequestChangeBits(o->handle, 0x1c8, 4, 0, 0x40000000);
			}
		clear:
			s->id = -1;
			s->item = -1;
			s->f8 = 0;
			s->f9 = 0;
			s->fa = 0;
			s->fb = 0;
			return 0;
		}
		if (gm_IsEntityAtBuilding(o, (void*) r) == 0 &&
			(*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) < 0x16) {
			return 2;
		}
		if (o->shown != 0) {
			cm_SendCancelCharacterActions(o->handle);
			cm_SendEntityLookup(s->id);
		}
		s->id = -1;
		s->item = -1;
		s->f8 = 0;
		s->f9 = 0;
		s->fa = 0;
		s->fb = 0;
		cm_RequestChangeBits(o->handle, 0x1c8, 4, 0, 0x40000000);
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0053fac0 */
/* ADDRESS: GOLDDE 0x00551440 */
int he_TryDispatchNpcAction(char* s, int n, int m)
{
	int tgt;
	int flt[2];
	int x;
	struct house_he_TryDispatchNpcAction* h;
	int idx;
	F8 f;

	tgt = -1;
	flt[0] = 0x20a0;
	flt[1] = 0x402c20;
	if (n + ((*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).snow_effect != 0) +
			((*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).rain_effect != 0 ? 2 : 0) *
				2 >=
		10) {
		goto fail;
	}
	if (s[9] != 0) {
		goto fail;
	}
	if ((*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) < 11) {
		goto fail;
	}
	if ((float) (n - m) / (n + 1) < 0.66f) {
		flt[0] = 0x402c20;
		flt[1] = 0x20a0;
	}
	if (amt_SelectPlayer(
			(unsigned short*) &(
				(struct house_he_TryDispatchNpcAction*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			)[gm_LocalPlayerSlot],
			1,
			&flt[0],
			0.0f,
			100.0f,
			(unsigned short*) &x
		) == 0 &&
		amt_SelectPlayer(
			(unsigned short*) &(
				(struct house_he_TryDispatchNpcAction*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			)[gm_LocalPlayerSlot],
			1,
			&flt[1],
			0.0f,
			100.0f,
			(unsigned short*) &x
		) == 0) {
		goto fail;
	}
	f.mask = 0xa7f4c3a0;
	h = &((struct house_he_TryDispatchNpcAction*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[(unsigned short) x];
	f.b = 1;
	if (h->who != 0) {
		tgt = *(int*) (h->who + 1);
	}
	else {
		if (((int (*)(struct house_he_TryDispatchNpcAction*, int, F8, int, float, int*)) amt_SelectBuilding)(
				&(
					(struct house_he_TryDispatchNpcAction*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
				)[gm_LocalPlayerSlot],
				0,
				f,
				0,
				100.0f,
				&tgt
			) == 0) {
			goto fail;
		}
	}
	if (!(gm_RandomFloat01() > n * 0.1f)) {
		goto fail;
	}
	gm_FindById((void**) (&n), 0, 0, tgt);
	if (n != 0) {
		idx = (n - (*(int*) &spiel_BuildingStateData.lpGebaeudeINST)) / 0xa9;
		cm_RequestChangeBits(h->handle, 0x1c8, 4, 0x40000000, 0);
		*(int*) s = h->handle;
		*(int*) (s + 4) = tgt;
		s[8] = 1;
		s[9] = 9;
		if (h->flag != 0) {
			s[9] = 0x29;
		}
		s[0xa] = ai_SmallCellSearchSteps[gm_RandomMod(0x10)];
		s[0xb] = idx;
		s[0xc] = -1;
		return cm_RequestSpawnBuildingCharacter(h->handle, tgt, -1);
	}
fail:
	return -1;
}

/* ADDRESS: GOLDDETL 0x0053fd20 */
/* ADDRESS: GOLDDE 0x005516a0 */
void ch_PlayRandomGesture(ENTITY_SLOT* o)
{
	switch (gm_RandomMod(4)) {
	case 0:
		cm_RequestPlayAnimation(o->entity_id.s32, (int) "gestik/haende_reiben", 1);
		break;
	case 1:
		cm_RequestPlayAnimation(o->entity_id.s32, (int) "gestik/herranwinken", 1);
		cm_RequestPlayAnimation(o->entity_id.s32, (int) "gestik/haende_reiben", 1);
		break;
	case 2:
		cm_RequestPlayAnimation(o->entity_id.s32, (int) "gestik/kinn_kratzen", 1);
		cm_RequestPlayAnimation(o->entity_id.s32, (int) "gestik/haende_reiben", 1);
		break;
	case 3:
		cm_RequestPlayAnimation(o->entity_id.s32, (int) "gestik/durch_haar_fahr", 1);
		cm_RequestPlayAnimation(o->entity_id.s32, (int) "gestik/herranwinken", 1);
		cm_RequestPlayAnimation(o->entity_id.s32, (int) "gestik/haende_reiben", 1);
		break;
	}
}

/* ADDRESS: GOLDTL 0x00559aa0 */
/* ADDRESS: GOLDDETL 0x0053fe00 */
/* ADDRESS: GOLDDE 0x00551780 */
void gm_SimulatePoliticians(struct job* job)
{
	ENTITY_SLOT* entity;
	char* list[32];
	struct {
		char* record;
		int found;
	} state;
	char* candidate;
	int value;
	int count;
	HE_EVENT_BUILDING_PROTO* prot;
	unsigned char type;
	unsigned int bit_lo;
	unsigned int bit_hi;

	state.record = 0;
	entity = gm_LookupEntityRecordById(job->house);
	value = 0;
	if (entity == 0) {
		job->house = -1;
		job->item = -1;
		job->f8 = 0;
		job->flags = 0;
		job->pada[0] = 0;
		job->pada[1] = 0;
		job->pada[2] = 0xff;
		return;
	}
	gm_FindById((void**) &state.record, 0, 0, job->item);
	state.found = 0;
	if (state.record != 0) {
		int divisor;

		count =
			(((*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).rain_effect) != 0 ? 2 : 0) +
			(((*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).snow_effect) != 0);
		divisor = (gm_RandomMod(6) & 0xffff) + count + 2;
		if (gm_IsEntityAtBuilding(entity, state.record) == 0) {
			return;
		}
		if (entity->character_instance.p && *(int*) (entity->character_instance.p + 0x2c) != -1 &&
			*(int*) (entity->character_instance.p + 0x30) != -1) {
			state.found = 1;
			job->flags |= 0x40;
			if (job->pada[2] == 0xff) { /* never true (signed char vs 0xff), as in the original; do not "fix" */
				job->pada[2] = (char) POLITICIAN_GAME_HOUR;
				cm_RequestChangeBits(entity->entity_id.u32, 0x1c8, 4, 0, 0x1000);
				return;
			}
			if ((*(int*) &POLITICIAN_GAME_HOUR & 0xffff) <= (signed char) job->pada[2] + 1) {
				return;
			}
			job->flags &= 0xbf;
			cm_RequestChangeBits(entity->entity_id.u32, 0x1c8, 4, 0x1000, 0);
			cm_RequestCancelEntityEvent(entity->entity_id.u32);
			job->pada[2] = 0xff;
		}
		if (10 - job->f8 < divisor) {
			job->flags |= 4;
			return;
		}
		if ((job->flags & 0x10) == 0) {
			divisor = divisor / 2 + 1;
			if ((job->f8 + 2) % divisor == 0 && state.found == 0) {
				job->f8 = job->f8 + 1;
				ch_PlayRandomGesture((ENTITY_SLOT*) entity);
				job->flags |= 0x10;
				return;
			}
		}
	}
	job->flags &= 0xef;
	cm_SendCancelCharacterActions(entity->entity_id.u32);
	if ((0.5f) < (float) gm_RandomFloat01()) {
		int pick;

		candidate = gm_StartFilteredEntitySearch(1, 5, 0x16);
		count = 0;
		if (candidate != 0) {
			do {
				if (count >= 0x20) {
					break;
				}
				if (*(unsigned short*) (candidate + 0x27) != 0xffff && *(int*) (candidate + 0x61) != 0) {
					list[count] = candidate;
					count++;
				}
				candidate = gm_FindNextFilteredEntity();
			} while (candidate != 0);
			if (count != 0 && he_PickNearestWirtshaus((char*) entity, count, (char**) list, &pick, &state.found) != 0) {
				gm_SearchTable67(pick);
			}
		}
	}
	else {
		int step;

		value = (unsigned char) job->pada[1];
		state.found = 0x100;
		step = (unsigned char) job->pada[0];
		value = (value + step) % 0x100;
		do {
			state.record = (char*) ((spiel_BuildingStateData.lpGebaeudeINST) + value * 0xa9);
			if (*(char*) state.record != 0) {
				bit_lo = 0;
				prot = (HE_EVENT_BUILDING_PROTO*) (gm_QueryBaseRegistry.lpGebaeudePROT) + (unsigned char) *state.record;
				bit_hi = 0;
				if (prot->type > 0x1f) {
					bit_hi = 1 << (prot->type - 0x20);
				}
				else {
					bit_lo = 1 << prot->type;
				}
				if (*(int*) (state.record + 0x61) != 0) {
					if ((bit_lo & 0xa7f4c3a0) != 0 || (bit_hi & 1) != 0) {
						break;
					}
				}
				state.record = 0;
			}
			state.found--;
			value = (step + value) % 0x100;
		} while (state.found != 0);
	}
	if (state.record == 0) {
		job->flags |= 4;
		return;
	}
	job->pada[1] = value;
	job->item = *(int*) (state.record + 1);
	job->f8 = (job->f8 + 1);
	prot = (HE_EVENT_BUILDING_PROTO*) (gm_QueryBaseRegistry.lpGebaeudePROT) + (unsigned char) *state.record;
	if (prot->type != 0x16 && prot->type != 7 && prot->type != 0x0f) {
		ch_StartMovement(job->house, job->item, -1, 0, 1, "Sim Politicians");
	}
	else {
		ch_StartMovement(job->house, job->item, -1, 0, 0, "Sim Politicians");
	}
}

/* ADDRESS: GOLDDETL 0x005401f0 */
/* ADDRESS: GOLDDE 0x00551b70 */
void he_RunSimPoliticians(char* u)
{
	int n;
	int i;

	if (((HE_ACTION_RECORD*) u)->action_state != -1 && ((HE_ACTION_RECORD*) u)->action_state != -2) {
		if (u[0x78] & 4) {
			return;
		}
		if (((HE_ACTION_RECORD*) u)->pending_command_id != -1 &&
			cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->pending_command_id) == 0) {
			return;
		}
		*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 5, 0);
		n = 0;
		((HE_ACTION_RECORD*) u)->pending_command_id = -1;
		if (((HE_ACTION_RECORD*) u)->due_hour.u16 >= 0x11) {
			for (i = 0; i < 10; i++) {
				if (he_ReturnPoliticianFromJob((struct slot*) &((struct job*) (u + 0xac))[i]) == 2) {
					n++;
				}
			}
			if (n == 0) {
				((HE_ACTION_RECORD*) u)->due_hour.u16 = n;
				(((HE_ACTION_RECORD*) u)->due_year)++;
			}
			cm_SendSetHE(0, u);
			return;
		}
		for (i = 0; i < 10; i++) {
			if (((struct job*) (u + 0xac))[i].flags & 4) {
				he_ReturnPoliticianFromJob((struct slot*) &((struct job*) (u + 0xac))[i]);
			}
			else {
				gm_SimulatePoliticians(&((struct job*) (u + 0xac))[i]);
			}
			if (((struct job*) (u + 0xac))[i].flags & 1) {
				n++;
			}
		}
		for (i = 0; i < 10; i++) {
			((HE_ACTION_RECORD*) u)->pending_command_id =
				he_TryDispatchNpcAction((char*) &((struct job*) (u + 0xac))[i], n, 0);
			if (((HE_ACTION_RECORD*) u)->pending_command_id != -1) {
				*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
				gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 1, 0);
				break;
			}
		}
		cm_SendSetHE(0, u);
	}
	else {
		he_FreeHandlungsEinheit(u);
	}
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0055a020 */
void he_FreeActionHandler123InitThunk(void)
{
	((void (*)(void)) he_FreeHandlungsEinheit)();
}

/* ADDRESS: GOLDTL 0x0055a030 */
void he_FreeActionHandler123StepThunk(void)
{
	((void (*)(void)) he_FreeHandlungsEinheit)();
}

#endif
/* ADDRESS: GOLD 0x00551f50 */
/* ADDRESS: GOLDTL 0x0055a040 */
/* ADDRESS: GOLDDETL 0x00540380 */
/* ADDRESS: GOLDDE 0x00551d00 */
void he_InitOfficeAudit(char* action)
{
	int* p;
	int n;

	gm_GenerateShuffledIndices(6, action + 0xb0);
	p = (int*) (action + 0xb0);
	n = 6;
	do {
		*p = *p + 1;
		p++;
	} while (--n != 0);
	*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
	*(int*) (action + 0x70) = 0xc;
	*(short*) (action + 0x56) = 9;
	*(int*) (action + 0x58) = 0;
}

/* ADDRESS: GOLDTL 0x0055a0b0 */
/* ADDRESS: GOLDDETL 0x005403f0 */
/* ADDRESS: GOLDDE 0x00551d70 */
void he_RunOfficeAudit(char* action)
{
	int cnt;
	int i;
	unsigned short b;
	int idx;
	int n;
	int office_id;
	int tmp[6];
	EvRec arr[6];
	char buf[0x800];
	unsigned char* p;
	unsigned char* r;
	ENTITY_SLOT* office_holder;

	idx = ((HE_ACTION_RECORD*) action)->action_state;
	if (idx == 0xc) {
		if (((HE_ACTION_RECORD*) action)->f_ac.s32 == 0) {
			io_sprintf(
				buf,
				0x10bc,
				(unsigned char*) ((char*) gm_TownBaseBlock.gm_TownTable + 0x20) + gm_ActiveTownIndex * 0x2f4
			);
		}
		else {
			io_sprintf(
				buf,
				0x10be,
				(unsigned char*) ((char*) gm_TownBaseBlock.gm_TownTable + 0x20) + gm_ActiveTownIndex * 0x2f4
			);
		}
		p = (unsigned char*) ((char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)));
		do {
			if (*p == 6 || *p == 7) {
				he_PostEntityMessage(*(unsigned int*) (p + 2), -1, buf, 0x20, 0x600, "");
			}
			p += 0x21c;
		} while ((int) p < ((int) spiel_ActorSlots.g_entity_base + 0x2));
		((HE_ACTION_RECORD*) action)->action_state = 0;
		gm_AddTime((unsigned char*) action + 0x52, 1, 0, 0);
		return;
	}
	else {
		if (idx >= 0 && idx < 6) {
			cnt = amt_GetAmtGroupByClass(*(int*) (action + 0xb0 + idx * 4), 6, arr);
			for (i = 0, r = (unsigned char*) arr; i < cnt; i++) {
				office_id = *(int*) (r + 4);
				office_holder = gm_LookupEntityRecordById(office_id);
				if (office_holder != 0 && amt_GetAmtProtByAmtType(r[8], tmp)) {
					if (((HE_ACTION_RECORD*) action)->f_ac.s32 == 1 &&
						((unsigned char) *(tmp + 2) == 9 || ((*(2 + tmp)) & 0xFF) == 6)) {
						if ((short) gm_RandomMod(3) != 0) {
							amt_RequestSetAmtInst(*r, 0, 0, 4, 0xff);
						}
					}
					if (office_holder->entity_state.u8 != 3) {
						n = 0;
						p = (unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4);
						do {
							if (*(unsigned int*) (p + 0x168) != 0 &&
								*(unsigned int*) p != office_holder->entity_id.u32 &&
								*(unsigned short*) (*(unsigned int*) (p + 0x168) + 0x27) ==
									office_holder->entity_index.u16) {
								++n;
								b = (unsigned char) tmp[2] * 3;
								cm_RequestCopyEntityData(
									office_holder->entity_id.s32,
									*(int*) p,
									-(((unsigned short (*)(unsigned short)) gm_RandomMod)(b) + (tmp[2] & 0xff) * 3),
									1
								);
							}
							p += 0x21c;
						} while ((int) p < ((int) spiel_ActorSlots.g_entity_base + 0x4));
						if (n != 0) {
							if ((office_holder->entity_state.u8 == 6 || office_holder->entity_state.u8 == 7)) {
								if (!(((HE_ACTION_RECORD*) action)->f_ac.s32 != 0)) {
									io_sprintf(buf, 0x10bd, office_holder->entity_index.u16);
									he_PostEntityMessage(office_holder->entity_id.s32, -1, buf, 1, 0x5fd, "");
								}
								else {
									io_sprintf(buf, 0x10bf, office_holder->entity_index.u16);
									he_PostEntityMessage(office_holder->entity_id.s32, -1, (buf), 1, 0x5fd, "");
								}
							}
						}
					}
				}
				r = r + 0x18;
			}
			(((HE_ACTION_RECORD*) action)->action_state)++;
			gm_AddTime((unsigned char*) action + 0x52, 1, 0, 0);
			return;
		}
		he_FreeHandlungsEinheit((unsigned char*) action);
	}
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00552290 */
/* ADDRESS: GOLDDE 0x00552040 */
void he_ScheduleActionFromCurrentTime(char* e)
{
	*(struct blk14*) (e + 0x52) = (*(struct blk14*) &(*(int*) (&gm_ClockTimestampNow)));
	gm_AddTime(e + 0x52, 2, 0, 0);
	*(int*) (e + 0x70) = 0;
}

#endif

#if !defined(REBREW_GOLD)
void he_StartMeisterpruefungNotice(char* e)
{
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	gm_AddTime(e + 0x52, 2, 0, 0);
	*(int*) (e + 0x70) = 0;
}

#endif
/* ADDRESS: GOLDDETL 0x005406c0 */
/* ADDRESS: GOLDDE 0x00552090 */
void he_RunMeisterpruefungNoticePrompt(char* u)
{
	HE_ACTION_RECORD* o;

	if (((HE_ACTION_RECORD*) u)->action_state != -1 && ((HE_ACTION_RECORD*) u)->action_state != -2) {
		switch (((HE_ACTION_RECORD*) u)->action_state) {
		case 0:
			if (*(char**) (u + 0x74) == 0) {
				he_OpenForm(u, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
			}
			if (*(char**) (u + 0x74) == 0) {
				he_FreeHandlungsEinheit(u);
				return;
			}
			d2_CenterDialogWindows(*(int*) (*(char**) (u + 0x74) + 8));
			d2_SetForm(*(int*) (*(char**) (u + 0x74) + 8), 0);
			io_Text((char*) ((int) str_dollar_C));
			io_Text(
				(char*) (0x10b9),
				&((GM_TOWN_TRADE_VIEW*) ((char*) gm_TownBaseBlock.gm_TownTable + 0x20))[gm_ActiveTownIndex],
				((HE_ACTION_RECORD*) u)->house
			);
			((HE_ACTION_RECORD*) u)->action_state = 1;
			break;
		case 1:
			if (gm_VergleicheDatum(&gm_ClockTimestampNow, u + 0x52) > 0) {
				he_CloseForm(u);
				he_FreeHandlungsEinheit(u);
				return;
			}
			if (*(char**) (u + 0x74) == 0) {
				((HE_ACTION_RECORD*) u)->action_state = 0;
				return;
			}
			if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (*(char**) (u + 0x74) + 8) ||
				d2_MouseInputTables.d2_DialogButtonAction == -1) {
				return;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION) {
				o = ((HE_ACTION_RECORD * (*)(int, ...))
						 he_ff_Handlung)(2, 2, ((HE_ACTION_RECORD*) u)->house, 1, ((HE_ACTION_RECORD*) u)->f_b0);
				o->f_b0 = 1;
				he_CloseForm(u);
				he_FreeHandlungsEinheit(u);
				return;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				he_CloseForm(u);
				he_FreeHandlungsEinheit(u);
			}
			break;
		}
	}
	else {
		if (*(char**) (u + 0x74) != 0) {
			he_CloseForm(u);
		}
		he_FreeHandlungsEinheit(u);
	}
}

/* ADDRESS: GOLD 0x00552450 */
/* ADDRESS: GOLDTL 0x0055a540 */
/* ADDRESS: GOLDDETL 0x00540830 */
/* ADDRESS: GOLDDE 0x00552200 */
void he_AllocAction0x7f(char* o)
{
	*(int*) (o + 0x70) = 0;
	*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
	*(short*) (o + 0x56) = gm_RandomMod(3) + 9;
	*(int*) (o + 0x58) = gm_RandomMod(4) * 15;
	*(int*) (o + 0xb0) = 0;
}

/* ADDRESS: GOLD 0x5524c0 */
/* ADDRESS: GOLDDETL 0x005408a0 */
/* ADDRESS: GOLDDE 0x00552270 */
void he_RunAction0x7f(char* u)
{
	float f;
	int a;
	HE_TRADE_EVENT_MSG m;
	char buf[0x800];
	char* h;
	int d;

	if (((HE_ACTION_RECORD*) u)->action_state >= 0 && ((HE_ACTION_RECORD*) u)->action_state <= 1) {
		if (((HE_ACTION_RECORD*) u)->action_state == 0) {
			memset(&m, 0, sizeof(m));
			m.kind = 0x7e;
			m.owner = ((HE_ACTION_RECORD*) u)->f_ac.s32;
			m.target = -1;
			m.at = gm_ClockTimestampNow;
			m.code = 9;
			m.owner2 = ((HE_ACTION_RECORD*) u)->f_ac.s32;
			m.other = ((HE_ACTION_RECORD*) u)->serial;
			m.due = gm_ClockTimestampNow;
			gm_AddTime(&m.due, 2, 0, 0);
			cm_SendCopyEntityData(&m);
			((HE_ACTION_RECORD*) u)->action_state = 1;
			*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 8, 0, 0);
			return;
		}
		if (((HE_ACTION_RECORD*) u)->action_state != 1) {
			return;
		}
		if (((HE_ACTION_RECORD*) u)->f_b0 != 0) {
			h = ((char*) &(
				(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			)[((HE_ACTION_RECORD*) u)->house]);
			f = gm_GetEntitySkill(h, 3) > 0.1f ? gm_GetEntitySkill(h, 3) : 0.1f;
			a = gm_CalcPersonWealth(((ENTITY_SLOT*) h)->entity_index.u16);
			gm_ApplyEntityHealthDelta(
				((ENTITY_SLOT*) h)->entity_index.u16,
				-(int) ((int) sim_GetPlayerHealth(h) * ((1.0f - f) * 0.5f))
			);
			d = (a * f * 0.06f);
			cm_RequestTransferCurrencyNoKill(((HE_ACTION_RECORD*) u)->f_ac.s32, -1, gm_ActiveTownIndex, d);
			io_sprintf(buf, 0x10ba, d);
			he_PostEntityMessage(((HE_ACTION_RECORD*) u)->f_ac.s32, -1, buf, 0x20, 0x5fd, "");
			he_FreeHandlungsEinheit(u);
			return;
		}
		io_sprintf(buf, 0x10bb);
		he_PostEntityMessage(((HE_ACTION_RECORD*) u)->f_ac.s32, -1, buf, 0x20, 0x5fd, "");
	}
	he_FreeHandlungsEinheit(u);
}

/* ADDRESS: GOLD 0x00552730 */
/* ADDRESS: GOLDTL 0x0055a820 */
/* ADDRESS: GOLDDETL 0x00540b10 */
/* ADDRESS: GOLDDE 0x005524e0 */
void he_StartCountdownAction(unsigned char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = *(GM_CLOCK_TIMESTAMP*) (e + 0x44);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, e);
	}
}

/* ADDRESS: GOLDDETL 0x00540b50 */
/* ADDRESS: GOLDDE 0x00552520 */
void he_RunCountdownAction(char* action)
{
	if (((HE_ACTION_RECORD*) action)->action_state < 0 || ((HE_ACTION_RECORD*) action)->f_ac.s32 <= 0) {
		he_FreeHandlungsEinheit(action);
		return;
	}
	if ((action[0x78] & 4) == 0) {
		(((HE_ACTION_RECORD*) action)->f_ac.s32)--;
		*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (action + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(0, action);
	}
}

#if !defined(REBREW_GOLD)
void he_StartSideChange(char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(Rec14*) (e + 0x52) = *(Rec14*) (e + 0x44);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, e);
	}
}

#endif
/* ADDRESS: GOLDTL 0x0055a920 */
/* ADDRESS: GOLDDETL 0x00540bd0 */
/* ADDRESS: GOLDDE 0x005525a0 */
void he_RunSideChange(char* action_record)
{
	int changed_entity_count;
	int destination_side;
	double target_entity_count_value;
	int remaining_pass_count;
	int remaining_entity_count;
	int target_entity_count;
	char* candidate_entity;
	int entity_slot_index;
	int remaining_slots;

	changed_entity_count = 0;
	destination_side = 1 - ((HE_ACTION_RECORD*) action_record)->f_b4.s32;
	if (((HE_ACTION_RECORD*) action_record)->action_state < 0 ||
		(remaining_pass_count = ((HE_ACTION_RECORD*) action_record)->f_b0) <= 0 ||
		(remaining_entity_count = ((HE_ACTION_RECORD*) action_record)->f_ac.s32) <= 0) {
		he_FreeHandlungsEinheit(action_record);
		return;
	}
	if ((((HE_ACTION_RECORD*) action_record)->flags.u8 & 4) != 0) {
		return;
	}
	target_entity_count_value = remaining_entity_count;
	if (target_entity_count_value < ceil((remaining_entity_count + remaining_pass_count))) {
		target_entity_count_value = ((HE_ACTION_RECORD*) action_record)->f_ac.s32;
	}
	else {
		target_entity_count_value =
			ceil((((HE_ACTION_RECORD*) action_record)->f_b0 + ((HE_ACTION_RECORD*) action_record)->f_ac.s32));
	}
	target_entity_count = target_entity_count_value;
	entity_slot_index = gm_RandomMod(0x300);
	remaining_slots = 0x300;
	while (remaining_slots != 0) {
		if (changed_entity_count >= target_entity_count) {
			break;
		}
		candidate_entity =
			((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[entity_slot_index]);
		if (((ENTITY_SLOT*) candidate_entity)->entity_index.u16 != 0xffff &&
			((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[entity_slot_index].entity_type <= 4 &&
			((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[entity_slot_index].side ==
				((HE_ACTION_RECORD*) action_record)->f_b4.s32) {
			cm_BeginPacketFieldDelta(candidate_entity, *&((ENTITY_RECORD_VIEW*) candidate_entity)->entity_id);
			cm_AppendPacketFieldDelta(1, 1, 0xc, (char*) &destination_side);
			cm_RequestChangeAttribute();
			changed_entity_count++;
		}
		remaining_slots--;
		entity_slot_index = ((entity_slot_index + 1) % 0x300);
	}
	if (changed_entity_count < target_entity_count) {
		*(GM_CLOCK_TIMESTAMP*) (action_record + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (action_record + 0x52), remaining_slots, 5, remaining_slots);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
	}
	else {
		((HE_ACTION_RECORD*) action_record)->f_b0 = ((HE_ACTION_RECORD*) action_record)->f_b0 - 1;
		((HE_ACTION_RECORD*) action_record)->f_ac.s32 =
			((HE_ACTION_RECORD*) action_record)->f_ac.s32 - target_entity_count;
		*(GM_CLOCK_TIMESTAMP*) (action_record + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (action_record + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(0, action_record);
	}
}

/* ADDRESS: GOLDDETL 0x00540df0 */
/* ADDRESS: GOLDDE 0x005527c0 */
void he_StartAction0x82SkillModifier(char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
		gm_AddTime(e + 0x52, ((HE_ACTION_RECORD*) e)->f_b8, 0, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, e);
	}
}

/* ADDRESS: GOLDDETL 0x00540e50 */
/* ADDRESS: GOLDDE 0x00552820 */
void he_HandleAction0x82SkillModifier(char* u)
{
	if (((HE_ACTION_RECORD*) u)->action_state != -1 && ((HE_ACTION_RECORD*) u)->action_state != -2) {
		if (u[0x78] & 4) {
			return;
		}
		*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
		((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
	}
	else {
		he_FreeHandlungsEinheit(u);
	}
}

/* ADDRESS: GOLDTL 0x0055ac00 */
/* ADDRESS: GOLDDETL 0x00540eb0 */
/* ADDRESS: GOLDDE 0x00552880 */
/* ADDRESS: GOLD 0x00552ad0 */
void he_AllocDailyCouncilEvent(char* e)
{
	if ((e[0x78] & 4) != 0) {
		return;
	}
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	if (((HE_ACTION_RECORD*) e)->due_hour.u16 >= 0x11) {
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0x18, 0, 0);
	}
	((HE_ACTION_RECORD*) e)->due_hour.u16 = 0x11;
	((HE_ACTION_RECORD*) e)->due_minute = 0;
	((HE_ACTION_RECORD*) e)->f_ac.s32 = 0;
	((HE_ACTION_RECORD*) e)->f_b0 = 0x1b;
	((HE_ACTION_RECORD*) e)->f_b4.s32 = -1;
	((HE_ACTION_RECORD*) e)->f_b8 = -1;
	((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, e);
}

/* ADDRESS: GOLDDETL 0x00540f50 */
/* ADDRESS: GOLDDE 0x00552920 */
/* ADDRESS: GOLD 0x00552b70 */
void he_RunDailyCouncilEvent(Ent* e)
{
	int n;
	int r;

	if (e->state == -1 || e->state == -2) {
		((void (*)(Ent*)) he_FreeHandlungsEinheit)(e);
		return;
	}
	if (e->flags & 4) {
		return;
	}
	if (e->wait != -1 && cm_GetCommandStatus(e->wait) == 0) {
		return;
	}
	e->wait = -1;
	switch (e->state) {
	case 0:
		if (e->b0 == 0) {
			gm_AddTime(&e->t, 0x18, 0, 0);
			e->t.hour = 0x11;
			e->t.minute = 0;
			e->ac = 0;
			e->b0 = 0x1b;
			e->b4 = -1;
			e->b8 = -1;
			e->wait = ((int (*)(int, Ent*)) cm_SendSetHE)(0, e);
			return;
		}
		e->ac = amt_FindOfficeWantingApplicants(e->b0);
		if (e->ac == 0) {
			gm_AddTime(&e->t, 0x18, 0, 0);
			e->t.hour = 0x11;
			e->t.minute = 0;
			e->ac = 0;
			e->b0 = 0x1b;
			e->b4 = -1;
			e->b8 = -1;
			e->wait = ((int (*)(int, Ent*)) cm_SendSetHE)(0, e);
			return;
		}
		e->b4 = amt_SpawnOfficeCandidate(e->ac);
		e->b8 = gm_RandomMod(3) ? amt_SpawnOfficeCandidate(e->ac) : -1;
		break;
	case 1:
		n = 0;
		if (e->b4 != -1) {
			r = cm_GetCommandStatus(e->b4);
			if (r == 1) {
				n++;
				r = (int) cm_GetCommandResult(e->b4);
				amt_PurchaseOfficeApplication(r, e->ac);
				e->b4 = -1;
			}
			else if (r == 2) {
				e->b4 = -1;
				n++;
			}
		}
		else {
			n++;
		}
		if (e->b8 != -1) {
			r = cm_GetCommandStatus(e->b8);
			if (r == 1) {
				n++;
				r = (int) cm_GetCommandResult(e->b8);
				amt_PurchaseOfficeApplication(r, e->ac);
				e->b8 = -1;
			}
			else if (r == 2) {
				e->b8 = -1;
				n++;
			}
		}
		else {
			n++;
		}
		if (n == 2) {
			e->t = (*(GAME_TIMESTAMP*) &gm_ClockTimestampNow);
			gm_AddTime(&e->t, 0, 5, 0);
			e->wait = ((int (*)(int, Ent*)) cm_SendSetHE)(0, e);
			return;
		}
		break;
	default:
		return;
	}
	e->t = (*(GAME_TIMESTAMP*) &gm_ClockTimestampNow);
	e->wait = ((int (*)(int, Ent*)) cm_SendSetHE)(1, e);
}

/* ADDRESS: GOLD 0x00552de0 */
/* ADDRESS: GOLDTL 0x0055af10 */
/* ADDRESS: GOLDDETL 0x005411c0 */
/* ADDRESS: GOLDDE 0x00552b90 */
void he_StartTutorialEvent(char* o)
{
	if (d2_BindTutorialAction((int) o) != 0) {
		((void (*)(struct unit*)) he_FreeHandlungsEinheit)((struct unit*) o);
	}
	else {
		((HE_ACTION_RECORD*) o)->action_state = 0;
	}
}

/* ADDRESS: GOLDDETL 0x005411f0 */
/* ADDRESS: GOLDDE 0x00552bc0 */
void he_UpdateTutorialEvent(char* o)
{
	if (gm_InWorldHud != 0) {
		switch (((HE_ACTION_RECORD*) o)->action_state) {
		case 2:
			d2_CleanupTutorialAction();
			d2_ResetTutorialStep();
			he_FreeHandlungsEinheit(o);
			main_ExitGameLoopFlag = 1;
			main_ExitToFrameHandler((void*) main_PlayGame);
			break;
		case 1:
			if (d2_StepTutorialStateMachine() != 0) {
				((HE_ACTION_RECORD*) o)->action_state = 2;
			}
			break;
		case 0:
			((HE_ACTION_RECORD*) o)->action_state = (d2_OpenTutorialMainDialog() != 0) + 1;
			break;
		}
	}
}

/* ADDRESS: GOLD 0x00552e80 */
/* ADDRESS: GOLDTL 0x0055afb0 */
/* ADDRESS: GOLDDETL 0x00541260 */
/* ADDRESS: GOLDDE 0x00552c30 */
void he_InitTitleAward(char* o)
{
	*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
	*(GM_CLOCK_TIMESTAMP*) (o + 0xac) = gm_ClockTimestampNow;
	*(int*) (o + 0x70) = 0;
}

#define he_OpenForm ((int (*)(char*, short, short, char*, int)) he_OpenForm)
#define d3snd_QueueSound ((int* (*)(int, int, char*, int, int) ) snd_SpeechQueued)
/* ADDRESS: GOLD 0x00552ef0 */
/* ADDRESS: GOLDDE 0x00552ca0 */
/* ADDRESS: GOLDTL 0x0055b020 */
/* ADDRESS: GOLDDETL 0x005412d0 */
void d2_ShowTitleAward(char* o)
{
	unsigned short* slot;
	char* g;
	char buf[0x200];
	int state;
	int st;
	int code;
	int kind;
	int end;
	int id;
	char sex;

	slot = (unsigned short*) ((char*) &(
		(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
	)[((HE_ACTION_RECORD*) o)->house]);
	if (gm_LocalPlayerSlot != ((HE_ACTION_RECORD*) o)->house) {
		return;
	}
	if (gm_InWorldHud == 0) {
		return;
	}
	if (gm_VergleicheDatum(o + 0x52, &gm_ClockTimestampNow) == 1) {
		return;
	}
	g = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->f_bc);
	state = ((HE_ACTION_RECORD*) o)->action_state;
	if (state == -2 || state == -1 || *slot == 0xffff || g == 0) {
		if (*(int*) (o + 0x74)) {
			he_CloseForm(o);
		}
		he_FreeHandlungsEinheit(o);
		return;
	}
	switch (state) {
	case 0:
		break;
	case 1:
		id = *(int*) (o + 0x74);
		if (id == 0) {
			((HE_ACTION_RECORD*) o)->action_state = 0;
			return;
		}
		if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (id + 8) && d2_UiActionModalActive == 0) {
			return;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == ACCEPT_ACTION) {
			he_CloseForm(o);
			he_FreeHandlungsEinheit(o);
			return;
		}
		if (d2_UiActionModalActive == 0) {
			return;
		}
		if (tp_d2_ActiveHudSlot != id) {
			return;
		}
		d2_UiActionModalActive = 0;
		he_CloseForm(o);
		he_FreeHandlungsEinheit(o);
		return;
	default:
		return;
	}
	if (*(int*) (o + 0x74) == 0) {
		if (g == (char*) slot) {
			he_OpenForm(o, 0, 0, "SPECIAL\\TITEL", 0x5fd);
		}
		else {
			he_OpenForm(o, 0, 0, "SPECIAL\\TITEL_ANDERE", 0x5fe);
		}
	}
	if (*(int*) (o + 0x74) == 0) {
		he_FreeHandlungsEinheit(o);
		return;
	}
	d2_CenterDialogWindows(*(int*) (*(int*) (o + 0x74) + 8));
	d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 1);
	if (g == (char*) slot) {
		kind = 0;
		if (g[0xd] == 9) {
			sex = g[9];
			code = 0x42a9;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_W_02");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_M_02");
			}
		}
		else if (g[0xd] == 8) {
			sex = g[9];
			code = 0x42a7;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_W_01");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_M_01");
			}
		}
		else {
			sex = g[9];
			code = 0x42a5;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_W_00");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_M_00");
			}
		}
		if (sex == 1) {
			code += 1;
		}
		snd_SpeechQueued(-7, 0, "FanfarePositivHeldenhaftLang", 0, 100);
		snd_SpeechQueued(-7, 0, buf, 0, 100);
		if (((HE_ACTION_RECORD*) o)->f_c0 == 0x25) {
			kind = 0x42ab;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_WEIBLICH_HS_00");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_MAENNLICH_HS_00");
			}
		}
		else if (((HE_ACTION_RECORD*) o)->f_c0 == 0x24) {
			kind = 0x42af;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_WEIBLICH_HS_02");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_MAENNLICH_HS_02");
			}
		}
		else if (((HE_ACTION_RECORD*) o)->f_c0 == 0x23) {
			kind = 0x42ad;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_WEIBLICH_HS_01");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_MAENNLICH_HS_01");
			}
		}
		snd_SpeechQueued(-7, 0, buf, 0, 100);
		snd_SpeechQueued(-7, 0, "MausclickLinks_s_01", -1, 0);
		if (g[9] == 0) {
			end = TXT_OFFICE_NAMES;
		}
		else {
			end = ((HE_ACTION_RECORD*) o)->f_c0 + 0x27b;
		}
		io_Text((char*) (kind), code, (int) (o + 0xac), end);
	}
	else {
		st = ((HE_ACTION_RECORD*) o)->f_c0;
		kind = 0;
		if (st == 0x25) {
			kind = 0x42ac;
		}
		else if (st == 0x24) {
			kind = 0x42b0;
		}
		else if (st == 0x23) {
			kind = 0x42ae;
		}
		if (g[9] == 0) {
			end = TXT_OFFICE_NAMES;
		}
		else {
			end = st + 0x27b;
		}
		io_Text((char*) (kind), ((ENTITY_SLOT*) g)->entity_index.u16, end);
	}
	d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 2);
	io_Text((char*) (0x161c));
	((HE_ACTION_RECORD*) o)->action_state = 1;
}
#undef snd_SpeechQueued
#undef he_OpenForm
/* ADDRESS: GOLDTL 0x0055b3e0 */
/* ADDRESS: GOLDDETL 0x00541690 */
/* ADDRESS: GOLDDE 0x00553060 */
int he_Open1(void)
{
#if defined(REBREW_GOLD)
	if (he_Register(34, (void*) d2_NoOp, (void*) d2_NoOp) != 0) {
#else
	if (he_Register(34, (void*) he_EventCreateHandler34Noop, (void*) he_EventDispatchHandler34Noop) != 0) {
#endif
		return 1;
	}
#if defined(REBREW_GOLD)
	if (he_Register(41, (void*) he_SetActionDeadlineToCurrentTime, (void*) he_RunFreeAction) != 0) {
#elif defined(REBREW_GOLDDETL)
	if (he_Register(41, (void*) he_StartSkillDuelEvent, (void*) he_FreeActionHandlerThunk) != 0) {
#else
if (he_Register(41, (void*) he_InitializeAction41Time, (void*) he_FreeActionEvent41Thunk) != 0) {
#endif
		return 1;
	}
	if (he_Register(42, (void*) he_StartElectionCampaign, (void*) he_RunStammtisch) != 0) {
		return 1;
	}
	if (he_Register(43, (void*) he_AllocGottesdienst, (void*) he_RunGottesdienst) != 0) {
		return 1;
	}
	if (he_Register(44, (void*) he_AllocProzess, (void*) he_RunProzess) != 0) {
		return 1;
	}
#if defined(REBREW_GOLD)
	if (he_Register(45, (void*) he_RunFreeAction, (void*) he_RunFreeAction) != 0) {
#elif defined(REBREW_GOLDDETL)
	if (he_Register(45, (void*) he_FreeActionHandlerThunk, (void*) he_FreeActionHandlerThunk) != 0) {
#else
if (he_Register(45, (void*) he_StartCourtAction, (void*) he_FinishCourtAction) != 0) {
#endif
		return 1;
	}
	if (he_Register(46, (void*) he_StartAction0x2e, (void*) he_HandleAction0x2e) != 0) {
		return 1;
	}
#if defined(REBREW_GOLD)
	if (he_Register(47, (void*) he_SetActionDeadlineToCurrentTime, (void*) he_RunSkillDuelEvent) != 0) {
#else
	if (he_Register(47, (void*) he_StartSkillDuelEvent, (void*) he_RunSkillDuelEvent) != 0) {
#endif
		return 1;
	}
#if defined(REBREW_GOLD)
	if (he_Register(48, (void*) he_RunFreeAction, (void*) he_RunFreeAction) != 0) {
#elif defined(REBREW_GOLDDETL)
	if (he_Register(48, (void*) he_FreeActionHandlerThunk, (void*) he_FreeActionHandlerThunk) != 0) {
#else
if (he_Register(48, (void*) he_StartFreeAction, (void*) he_RunFreeAction) != 0) {
#endif
		return 1;
	}
	if (he_Register(55, (void*) he_AllocFest, (void*) he_RunFest) != 0) {
		return 1;
	}
#if defined(REBREW_GOLD)
	if (he_Register(54, (void*) he_ScheduleActionFromCurrentTime, (void*) he_RunFestMsg) != 0) {
#else
	if (he_Register(54, (void*) he_InitInvitation, (void*) he_RunFestMsg) != 0) {
#endif
		return 1;
	}
	if (he_Register(53, (void*) he_AllocPamphlet, (void*) he_RunPamphlet) != 0) {
		return 1;
	}
	if (he_Register(65, (void*) he_AllocWerbung, (void*) he_RunWerbung) != 0) {
		return 1;
	}
	if (he_Register(66, (void*) he_StartRandomEvent, (void*) he_RunAction0x42EntityMsg) != 0) {
		return 1;
	}
	if (he_Register(67, (void*) he_AllocStreife, (void*) he_RunStreife) != 0) {
		return 1;
	}
	he_RegisterActionMeta(67, 0, 0, 1287, -1);
	if (he_Register(68, (void*) he_StartRazzia, (void*) he_RunRazzia) != 0) {
		return 1;
	}
	if (he_Register(69, (void*) he_StartDuellChallenge, (void*) he_RunDuellChallenge) != 0) {
		return 1;
	}
	if (he_Register(70, (void*) he_InitDuellIntro, (void*) he_RunDuellIntro) != 0) {
		return 1;
	}
	if (he_Register(71, (void*) he_StartDuellCutscene, (void*) he_RunDuellCutscene) != 0) {
		return 1;
	}
	if (he_Register(74, (void*) he_AllocRndGeselle, (void*) he_RunRandomGeselle) != 0) {
		return 1;
	}
	if (he_Register(75, (void*) he_AllocFurchtEinfloessen, (void*) he_HandleAction0x4b) != 0) {
		return 1;
	}
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	if (he_Register(81, (void*) he_InitAction0x56, (void*) he_StepActionTimer) != 0) {
#else
	if (he_Register(81, (void*) he_StartRaubritter, (void*) he_StepActionTimer) != 0) {
#endif
		return 1;
	}
	if (he_Register(82, (void*) he_InitAction0x52, (void*) he_RunAction0x52) != 0) {
		return 1;
	}
	if (he_Register(83, (void*) he_InitEvent053, (void*) he_RunEvent053) != 0) {
		return 1;
	}
#if defined(REBREW_GOLD)
	if (he_Register(84, (void*) he_ResetActionEndTime, (void*) he_RunMeisterpruefungPrompt) != 0) {
#elif defined(REBREW_GOLDDETL)
	if (he_Register(84, (void*) he_StartFriedhofStealAction, (void*) he_RunMeisterpruefungPrompt) != 0) {
#else
if (he_Register(84, (void*) he_StartMeisterpruefungPrompt, (void*) he_RunMeisterpruefungPrompt) != 0) {
#endif
		return 1;
	}
	if (he_Register(85, (void*) he_InitMeisterpruefDialog, (void*) he_RunMeisterpruefungExam) != 0) {
		return 1;
	}
	if (he_Register(86, (void*) he_InitAction0x56, (void*) he_RunGambleBet) != 0) {
		return 1;
	}
#if defined(REBREW_GOLDDETL)
	if (he_Register(87, (void*) he_AllocBuildingDamageEvent, (void*) cm_RequestSellObjekt) != 0) {
#else
	if (he_Register(87, (void*) he_AllocSellObjekt, (void*) cm_RequestSellObjekt) != 0) {
#endif
		return 1;
	}
#if defined(REBREW_GOLD)
	if (he_Register(88, (void*) he_AllocSellObjekt, (void*) he_RunBuildingDamageEvent) != 0) {
#else
	if (he_Register(88, (void*) he_AllocBuildingDamageEvent, (void*) he_RunBuildingDamageEvent) != 0) {
#endif
		return 1;
	}
	if (he_Register(90, (void*) he_ScheduleDelayedAction, (void*) he_RunAction0x5a) != 0) {
		return 1;
	}
	if (he_Register(91, (void*) he_StartPeriodicStipend, (void*) he_RunPeriodicStipend) != 0) {
		return 1;
	}
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	if (he_Register(92, (void*) he_StartPeriodicStipend, (void*) he_RunPeriodicApDrain) != 0) {
#else
	if (he_Register(92, (void*) he_StartPeriodicApDrain, (void*) he_RunPeriodicApDrain) != 0) {
#endif
		return 1;
	}
	if (he_Register(93, (void*) he_InitAction0x5d, (void*) he_RunNachwuchs) != 0) {
		return 1;
	}
	if (he_Register(94, (void*) he_AllocBerufsausbildung, (void*) he_RunBerufsausbildung) != 0) {
		return 1;
	}
	if (he_Register(95, (void*) he_AllocUni, (void*) he_RunUni) != 0) {
		return 1;
	}
	if (he_Register(96, (void*) he_AllocTalentSpieler, (void*) he_RunTalentSpieler) != 0) {
		return 1;
	}
	if (he_Register(89, (void*) he_AllocEvtPest, (void*) he_RunEvtPest) != 0) {
		return 1;
	}
	if (he_Register(97, (void*) he_StartTaschendieb, (void*) he_RunTaschendieb) != 0) {
		return 1;
	}
	he_RegisterActionMeta(97, 0, 0, 1287, -1);
	if (he_Register(99, (void*) he_StartSchutzgeldDialog, (void*) he_RunSchutzgeldMsg) != 0) {
		return 1;
	}
	if (he_Register(98, (void*) he_InitSchutzgeld, (void*) he_RunSchutzgeld) != 0) {
		return 1;
	}
	he_RegisterActionMeta(98, 0, 0, 1294, -1);
	if (he_Register(100, (void*) he_AllocBetriebsPruefung, (void*) he_RunBetriebsPruefung) != 0) {
		return 1;
	}
	he_RegisterActionMeta(100, 0, 0, 1287, -1);
	if (he_Register(101, (void*) he_AllocMultiActorAction, (void*) he_RunUmlandPatrol) != 0) {
		return 1;
	}
	he_RegisterActionMeta(101, 0, 0, 1287, -1);
#if defined(REBREW_GOLD)
	if (he_Register(102, (void*) he_InitTimedActionState, (void*) RunSimUnfall) != 0) {
#else
	if (he_Register(102, (void*) he_StartSimUnfall, (void*) RunSimUnfall) != 0) {
#endif
		return 1;
	}
	if (he_Register(103, (void*) he_StartPacht, (void*) he_RunPacht) != 0) {
		return 1;
	}
	if (he_Register(104, (void*) he_AllocSimWirtshaus, (void*) he_RunSimWirtshaus) != 0) {
		return 1;
	}
	if (he_Register(105, (void*) he_InitAction0x69, (void*) he_RunTitelVergabe) != 0) {
		return 1;
	}
	if (he_Register(106, (void*) he_StartTalentLevelAction, (void*) he_RunTalentStufe) != 0) {
		return 1;
	}
	if (he_Register(107, (void*) he_InitAction0x6bGedicht, (void*) he_RunBarde) != 0) {
		return 1;
	}
	if (he_Register(109, (void*) he_InitAction0x6d, (void*) he_RunSimEinwanderung) != 0) {
		return 1;
	}
	if (he_Register(111, (void*) he_AllocGeliebte, (void*) he_RunGeliebte) != 0) {
		return 1;
	}
#if defined(REBREW_GOLD)
	if (he_Register(112, (void*) he_InitTimedActionState, (void*) RunSimKrankheiten) != 0) {
#elif defined(REBREW_GOLDDETL)
	if (he_Register(112, (void*) he_StartSimUnfall, (void*) RunSimKrankheiten) != 0) {
#else
if (he_Register(112, (void*) he_InitSimKrankheiten, (void*) RunSimKrankheiten) != 0) {
#endif
		return 1;
	}
	if (he_Register(116, (void*) he_AllocDunkleEcke, (void*) he_RunDunkleEcke) != 0) {
		return 1;
	}
	if (he_Register(118, (void*) he_AllocSmokeEffect, (void*) he_RunTimedEffectAction) != 0) {
		return 1;
	}
	if (he_Register(119, (void*) he_AllocPotionUnkendunk, (void*) he_RunPotionUnkendunk) != 0) {
		return 1;
	}
	if (he_Register(120, (void*) he_AllocSensenmann, (void*) he_RunSensenmann) != 0) {
		return 1;
	}
	if (he_Register(121, (void*) he_InitAction0x79Report, (void*) he_RunBroadcast) != 0) {
		return 1;
	}
	if (he_Register(122, (void*) he_InitPoliticians, (void*) he_RunSimPoliticians) != 0) {
		return 1;
	}
#if defined(REBREW_GOLD)
	if (he_Register(123, (void*) he_RunFreeAction, (void*) he_RunFreeAction) != 0) {
#elif defined(REBREW_GOLDDETL)
	if (he_Register(123, (void*) he_FreeActionHandlerThunk, (void*) he_FreeActionHandlerThunk) != 0) {
#else
if (he_Register(123, (void*) he_FreeActionHandler123InitThunk, (void*) he_FreeActionHandler123StepThunk) != 0) {
#endif
		return 1;
	}
	if (he_Register(125, (void*) he_InitOfficeAudit, (void*) he_RunOfficeAudit) != 0) {
		return 1;
	}
#if defined(REBREW_GOLD)
	if (he_Register(126, (void*) he_ScheduleActionFromCurrentTime, (void*) he_RunMeisterpruefungNoticePrompt) != 0) {
#elif defined(REBREW_GOLDDETL)
	if (he_Register(126, (void*) he_InitInvitation, (void*) he_RunMeisterpruefungNoticePrompt) != 0) {
#else
if (he_Register(126, (void*) he_StartMeisterpruefungNotice, (void*) he_RunMeisterpruefungNoticePrompt) != 0) {
#endif
		return 1;
	}
	if (he_Register(127, (void*) he_AllocAction0x7f, (void*) he_RunAction0x7f) != 0) {
		return 1;
	}
	if (he_Register(128, (void*) he_StartCountdownAction, (void*) he_RunCountdownAction) != 0) {
		return 1;
	}
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	if (he_Register(129, (void*) he_StartCountdownAction, (void*) he_RunSideChange) != 0) {
#else
	if (he_Register(129, (void*) he_StartSideChange, (void*) he_RunSideChange) != 0) {
#endif
		return 1;
	}
	if (he_Register(130, (void*) he_StartAction0x82SkillModifier, (void*) he_HandleAction0x82SkillModifier) != 0) {
		return 1;
	}
	if (he_Register(134, (void*) he_AllocDailyCouncilEvent, (void*) he_RunDailyCouncilEvent) != 0) {
		return 1;
	}
	if (he_Register(135, (void*) he_StartTutorialEvent, (void*) he_UpdateTutorialEvent) != 0) {
		return 1;
	}
	return he_Register(165, (void*) he_InitTitleAward, (void*) d2_ShowTitleAward) != 0;
}
