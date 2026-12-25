/* clang-format off */
#include <stdarg.h>
#include <math.h>
#include <stdlib.h>
#include "Develop/DieGildeAddOn/game/event_deal.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
#endif
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include <stdio.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include <string.h>
#include "Develop/Units/Error/error_message.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/client_types.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#endif
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_tables.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"

#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif
/* clang-format on */

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define he_EventShutdownPostFreeNoop am_RunBuergermeisterUpgrade
#define he_EventShutdownPreCoreNoop am_RunBuergermeisterUpgrade
#define he_ShutdownCoreActionHandlers am_RunBuergermeisterUpgrade
#endif
#define EVENT_BAR_FORM "Panel\\Event_Leiste"

#if defined(REBREW_GOLD)
#define EVENT_BAR_WINDOW_HANDLE (*(int*) (((int) d2_Windows + 0x26c) + d2_CurrentWindowId * 0x3c4))
#endif

#if !defined(REBREW_GOLD)
#define EVENT_BAR_WINDOW_HANDLE d2_WindowMetricsView[d2_CurrentWindowId].f270
#endif

#if defined(REBREW_GOLD)
#define POPUP_BAR_WINDOW_HANDLE (((GOLD_GUI_WINDOW*) d2_Windows)[d2_CurrentWindowId].id)
#endif

#if !defined(REBREW_GOLD)
#define POPUP_BAR_WINDOW_HANDLE d2_WindowMetricsView[d2_CurrentWindowId].f270
#endif
#define DEALS_FIRST ((int) he_EventDeals + 0x4)
#define DEALS_END ((int) &he_ActiveActionCount)
#define REC_SIZE 0xa9
#define FIND_REC(T)                                                                                                    \
	gebaeude_rec = (u8*) lpGebaeudeINST;                                                                               \
	proto_base = lpGebaeudePROT;                                                                                       \
	stadt_id = (u2*) gm_CityEntity;                                                                                    \
	for (scan_i = 0; scan_i < 0x100; scan_i++, gebaeude_rec += REC_SIZE) {                                             \
		if (*gebaeude_rec != 0) {                                                                                      \
			proto_eintrag = (u8*) &((BuildingProtoEntry*) proto_base)[*gebaeude_rec];                                  \
			if (*proto_eintrag == (T)) {                                                                               \
				besitzer_id = *(u2*) (gebaeude_rec + 0x27);                                                            \
				if ((besitzer_id == 0xffff) || (besitzer_id == *stadt_id)) {                                           \
					break;                                                                                             \
				}                                                                                                      \
			}                                                                                                          \
		}                                                                                                              \
	}
#define IMM_SLOT_F0C ((int) gm_EntitySlotTable + 0xc)
/* Reads both globals inside the loop: the compiler hoists them per use. */
#define FIND_BUILDING(T)                                                                                               \
	gebaeude_rec = (u8*) lpGebaeudeINST;                                                                               \
	for (scan_i = 0; scan_i < 0x100; scan_i++, gebaeude_rec += REC_SIZE) {                                             \
		if (*gebaeude_rec != 0) {                                                                                      \
			proto_eintrag = (u8*) &((BuildingProtoEntry*) lpGebaeudePROT)[*gebaeude_rec];                              \
			if (*proto_eintrag == (T)) {                                                                               \
				besitzer_id = *(u2*) (gebaeude_rec + 0x27);                                                            \
				if ((besitzer_id == 0xffff) || (besitzer_id == *(u2*) gm_CityEntity)) {                                \
					break;                                                                                             \
				}                                                                                                      \
			}                                                                                                          \
		}                                                                                                              \
	}

typedef struct {
	int a;
	int b;
	int c;
} ACTION_POPUP_SLOT_545930;

struct slot {
	unsigned char* obj;
	int ctl;
	int dlg;
};

#if defined(REBREW_GOLD)
/* SIZE 0x2ec */
struct gadget {
	char pad0[0x28];
	int focus;
	int hot;
	char pad30[0x2bc];
};

#endif

#if !defined(REBREW_GOLD)
/* SIZE 0x2f4 */
struct gadget {
	char pad0[0x38];
	int focus;
	int hot;
	char pad40[0x2b4];
};

#endif
/* SIZE 0xc */
struct D2_ACTIVE_HUD_SLOT {
	unsigned char* e;
	int s;
	int h;
};

/* SIZE 0xf8 */
struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int id;
	int arg;
	char pad10[0x26];
	unsigned char code;
	char pad37[0x21];
	int value;
	char pad5c[0x40];
	unsigned char flags;
	char pad9d[0x5b];
};

typedef struct msg_he_MessageBoxQuickjump msg_he_MessageBoxQuickjump;

/* SIZE 0xf8 */
struct msg_he_MessageBoxQuickjump {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int id;
	int arg;
	char pad10[0x26];
	unsigned char code;
	char pad37[0x21];
	int value;
	int x;
	int y;
	char pad64[4];
	char name[0x30];
	char pad98[4];
	unsigned char flags;
	char pad9d[0x5b];
};

#pragma pack(push, 2)
/* SIZE 0xe */
struct pos14 {
	int a;
	int b;
	int c;
	short d;
};

#pragma pack(pop)
/* SIZE 0xa0 */
struct blob160 {
	int v[0x28];
};

/* SIZE 0xf8 */
struct spawn {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int value;
	int params[6];
	struct pos14 pos;
	unsigned char flags;
	char pad37;
	int extra[8];
	struct blob160 blob;
};

typedef struct slot_he_FreeAction slot_he_FreeAction;

/* SIZE 0xc */
struct slot_he_FreeAction {
	void* obj;
	int ctl;
	int dlg;
};

#if defined(REBREW_GOLD)
typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char f0 : 1;
	unsigned char f1 : 7;
	unsigned char x;
} MarkerColor;

typedef struct {
	unsigned char b0;
	unsigned char f0 : 1;
	unsigned char r0 : 1;
	unsigned char f2 : 1;
	unsigned char f3 : 1;
	unsigned char f4 : 1;
	unsigned char r1 : 3;
	unsigned char pad2[6];
	unsigned char r2 : 1;
	unsigned char e : 1;
	unsigned char r3 : 6;
	unsigned char pad9[3];
} AnimationFlags;

typedef struct {
	int id;
	float pos[3];
	float f10;
	float rot[3];
	char pad20[0x38];
} AnimationFrame;

#endif

#if !defined(REBREW_GOLD)
typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char f0 : 1;
	unsigned char f1 : 7;
	unsigned char x;
} COLOR546590;

typedef struct {
	unsigned char b0;
	unsigned char f0 : 1;
	unsigned char r0 : 1;
	unsigned char f2 : 1;
	unsigned char f3 : 1;
	unsigned char f4 : 1;
	unsigned char r1 : 3;
	unsigned char pad2[6];
	unsigned char r2 : 1;
	unsigned char e : 1;
	unsigned char r3 : 6;
	unsigned char pad9[3];
} FLAGS546590;

typedef struct {
	int id;
	float pos[3];
	float f10;
	float rot[3];
	char pad20[0x38];
} FRAME546590;

#endif
struct unit {
	unsigned char kind;
	char pad1[7];
	unsigned short house;
	char pada[2];
	int owner;
	char pad10[0x42];
	pos14_7f4c00 dest;
	char pad60[0x10];
	int state;
	char pad74[0xd8];
};

/* SIZE 0x21c */
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int owner;
	unsigned char active;
	char pad9[0x213];
};

/* SIZE 0xf8 */
struct ACTION_MSG {
	int f0;
	char b4;
	char pad[3];
	int f8;
	int fc;
	char pad2[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad3[0xc1];
};

typedef struct msg_he_EnsureCityBuilding0x2bActions msg_he_EnsureCityBuilding0x2bActions;

/* SIZE 0xf8 */
struct msg_he_EnsureCityBuilding0x2bActions {
	int f0;
	char b4;
	char pad[3];
	int f8;
	int fc;
	char pad2[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad3[0x21];
	char b58;
	char pad4[3];
	char b5c;
	char pad5[0x9b];
};

typedef struct msg_he_EnsureCityAction0x86And0xa2 msg_he_EnsureCityAction0x86And0xa2;

/* SIZE 0xf8 */
struct msg_he_EnsureCityAction0x86And0xa2 {
	int f0;
	char b4;
	char pad[3];
	int f8;
	int fc;
	char pad2[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad3[0x21];
	char b58;
	char pad4[3];
	char b5c;
	char pad5[0x9b];
};

#pragma pack(push, 2)
typedef struct {
	int pad0;
	unsigned char type;
	char pad5[3];
	int seed;
	int id;
	char pad10[0x28 - 0x10];
	pos14_7f4c00 pos;
	unsigned char flag;
	char pad37[0xf8 - 0x37];
} AHM_ACTION_0X98_MSG;

#pragma pack(pop)

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct msg_he_TriggerCathedralEvent msg_he_TriggerCathedralEvent;

/* SIZE 0xf8 */
struct msg_he_TriggerCathedralEvent {
	int f0;
	char b4;
	char pad[3];
	int f8;
	int fc;
	char pad2[0x18];
	struct pos14 pos;
	char b36;
	char pad3[0x21];
	char b58;
	char pad4[3];
	char b5c;
	char pad5[0x9b];
};

#endif
typedef struct {
	int tag;
	int id;
	int who;
} Msg;

typedef struct {
	int tag;
	int a;
	int id;
	int b;
	int c;
} Msg_he_ClearDunkleEcke;

typedef int i32;

typedef unsigned int u32;

typedef unsigned short u2;

typedef unsigned char u8;

typedef unsigned int u4;

typedef struct {
	u8 kind;
	u8 unknown01[0x246];
	u8 level;
	u8 unknown248[5];
} BuildingProtoEntry;

typedef struct msg_he_TriggerLeaseOffer msg_he_TriggerLeaseOffer;

struct msg_he_TriggerLeaseOffer {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int player;
	int target;
	char pad10[0x18];
	pos14_7f4c00 when;
	unsigned char mode;
	char pad37[0x21];
	int who;
	int amount;
	char pad60[0x98];
};

typedef struct msg_he_RestartMarktSupervisor msg_he_RestartMarktSupervisor;

/* SIZE 0xf8 */
struct msg_he_RestartMarktSupervisor {
	int f0;
	char b4;
	char pad[3];
	int f8;
	int fc;
	char pad2[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad3[0x21];
	char b58;
	char pad4[3];
	char b5c;
	char pad5[0x9b];
};

typedef struct msg_he_ClearActivePlayerActions msg_he_ClearActivePlayerActions;

/* SIZE 0xf8 */
struct msg_he_ClearActivePlayerActions {
	int f0;
	char b4;
	char pad[3];
	int f8;
	int fc;
	char pad2[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad3[0x21];
	char b58;
	char pad4[3];
	char b5c;
	char pad5[0x9b];
};

typedef struct msg_he_RestartAction0xa6 msg_he_RestartAction0xa6;

/* SIZE 0xf8 */
struct msg_he_RestartAction0xa6 {
	int f0;
	char b4;
	char pad[3];
	int f8;
	int fc;
	char pad2[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad3[0x21];
	char b58;
	char pad4[3];
	char b5c;
	char pad5[0x9b];
};

extern unsigned char g_slot_table[];
extern Rec7dc6e0 he_EntityMarkerSlots[64];

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
void d2_NoOp(void);
#endif
extern char he_EventCreateHandlers[];
extern char he_EventDispatchHandlers[];
extern pos14_7f4c00 gm_GameTime;
extern D2_ACTION_POPUP_SLOT d2_ActionPopupSlots[16];
int gm_CompareGameTime(pos14_7f4c00* first_time, pos14_7f4c00* second_time);
int d2_AddElementToWindow(D2_COORD, D2_COORD, int, int);
int d2_LoadForm(D2_COORD, D2_COORD, int);
void d2_CenterForm(int, int);
void d2_SetFormVisibility(int, int);
int d2_SetForm(int, int);
extern int tp_d2_ActiveHudSlot;
void d2_PositionControl(D2_COORD x, D2_COORD y, int slot);

#if !defined(REBREW_GOLD)
extern Win_1015f40 d2_Windows[0x60];
#endif
/* SIZE 0x3cc */
extern s_1015f4c d2_WindowMetricsView[];

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int gm_SlotTableKindView[768];
#endif
char* gm_LookupEntityRecordById(int);
int cm_SendRawEntityPacket(struct msg*, int, char*);
extern HE_ACTION* he_HandlungSearchCursor;
HE_ACTION* he_fn_Handlung(void);
void d3_TransformPoint(char*, float*, float*);
void d3_SetNodePosition(char*, int*);

#if defined(REBREW_GOLD)
extern float g_5ebba4[4];
#endif
char* d3_CreateSceneModelObject(int parent, float* pos, float* dir, char* name);

#if defined(REBREW_GOLD)
void d3_ChangeObjectTransparency(char* obj, char* context, MarkerColor color);
int d3_CreateObjectAnimation(char* obj, AnimationFlags flags, int count, AnimationFrame* frames);
#endif

#if !defined(REBREW_GOLD)
void d3_ChangeObjectTransparency(char* a, char* b, COLOR546590 c);
int d3_CreateObjectAnimation(char* obj, FLAGS546590 fl, int n, FRAME546590* frames);
#endif
void d3_SelectSceneContext(int, int);
extern int g_7f4e68[];
char* gm_SearchTable67(int id);
void d3_SetObjectVisible(int, int);
void he_CreateEventGfxInfo(HE_ACTION*);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void he_AddEventDeal(int id, int owner, char* name, int amount, void* pos);
#endif
void cm_SendCopyEntityData(struct ACTION_MSG*);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
char* gm_AddObjekt(void);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
void* ahm_GetWorkshopOwner(unsigned char*);
char* gm_QueryEntities(int, int, int, ...);
void cm_RequestJoinLeaveElection(Msg* msg);
void cm_RequestElectionOrTrade(Msg_he_ClearDunkleEcke* msg);
int gm_AccumulateTyped2(ENTITY_RECORD*);
int cm_RequestMoveCredits(int, int, char, int);
void cm_StepCommandQueue(void);

#if defined(REBREW_GOLD)
extern char* lpGebaeudeINST;
#endif
unsigned short gm_RandomMod(unsigned short n);
float gm_RandomFloat01(void);
int cm_GetCommandResult(int slot_idx);
int cm_AppendPacketFieldDelta(
	unsigned char element_size,
	unsigned char element_count,
	unsigned short field_offset,
	char* current_field
);
int cm_RequestAllocSpieler(
	char type,
	int motherId,
	int fatherId,
	short parentId,
	int locationId,
	char statA,
	char statB,
	char flags
);
void cm_RequestChangeAttribute(void);
int gm_GetRangeStatId(int k, int b);
int gm_CalculateGebaeudeValue(unsigned char* building, int condition_percent);
void gm_ReplenishPersonFunds(void);
extern char str_empty[];
void io_FormatTextBuffer(char*, int, ...);
int he_RegisterHandler(int index, int create_handler, int dispatch_handler);
void he_FreeAction(HE_ACTION* u);

unsigned char he_HandlungFilterKind = 255;
int he_HandlungFilterId = -1;
unsigned short he_HandlungFilterHouse = 0xffff;
int he_HandlungFilterTarget = -1;
int d2_ActionPopupCount = -1;
int d2_ActionPopupSelectedIndex = -1;
/* ADDRESS: GOLDTL 0x006a4770 */
/* ADDRESS: GOLD 0x00625720 */
/* ADDRESS: GOLDDETL 0x0064e9e0 */
char g_AmbushLocationNames[8][32] = {
	"sp_AUFLAUERLEGEN_NORDEN",
	"sp_AUFLAUERLEGEN_OSTEN",
	"sp_AUFLAUERLEGEN_SUEDEN",
	"sp_AUFLAUERLEGEN_WESTEN",
	"sp_AUFLAUERLEGEN_STADT_1",
	"sp_AUFLAUERLEGEN_STADT_2",
	"sp_AUFLAUERLEGEN_STADT_3",
	"sp_AUFLAUERLEGEN_STADT_4",
};
/* ADDRESS: GOLDTL 0x006a4870 */
/* ADDRESS: GOLD 0x00625820 */
/* ADDRESS: GOLDDETL 0x0064eae0 */
char he_ActionNames[115][32] = {
	"HE_NULL",
	"HE_HISTORIE",
	"HE_UPGRADE_DUMMY",
	"HE_ABBAU",
	"HE_PRODUKTION",
	"HE_PRODUKTION_FERTIG_MSG",
	"HE_ARBEITER_EINSTELLEN",
	"HE_MEISTER_EINSTELLEN",
	"HE_VORKOMMEN_SUCHEN",
	"HE_NEUE_VORKOMMEN_SUCHEN",
	"HE_NEUE_VORKOMMEN_SUCHEN_MSG",
	"HE_AI_WATCH_TRANSPORT",
	"HE_OBJEKT_BAUEN",
	"HE_GEBAEUDE_BAUEN",
	"HE_MAUER_BAUEN",
	"HE_TRANSPORT",
	"HE_REPARATUR",
	"HE_MESSAGEBOX",
	"HE_LAGERSLOTS_BAUEN",
	"HE_LAGER_ERWEITERN",
	"HE_KRAEUTER_SAMMELN",
	"HE_GETIER_FANGEN",
	"HE_SPIELER_TRAINIEREN",
	"HE_GEHEIM_TREFFEN",
	"HE_SPIONAGE",
	"HE_SABOTAGE",
	"HE_PRUEGEL",
	"HE_GEB_VERKAUFEN",
	"HE_GEB_RENOVIEREN",
	"HE_GEB_VERMIETEN_DUMMY",
	"HE_GEB_UPGRADEN",
	"HE_GEB_RAUM_UPGRADEN",
	"HE_GEB_ABREISSEN",
	"HE_GEB_KAUFANGEBOT",
	"HE_SITZUNG",
	"HE_KREDIT",
	"HE_MEISTER_PRUEFUNG",
	"HE_MEISTER_PRUEFUNG_MSG",
	"HE_MEISTER_BESTANDEN",
	"HE_GELDBOTE",
	"HE_ERNTEN",
	"HE_STAMMTISCH_MSG",
	"HE_STAMMTISCH",
	"HE_GOTTESDIENST",
	"HE_PROZESS",
	"HE_DROHEN_MSG",
	"HE_DROHEN",
	"HE_ANSCHWAERZEN_MSG",
	"HE_BUCH_SCHREIBEN",
	"HE_ENTLASSEN",
	"HE_BEFOERDERN",
	"HE_PERSONAL_KUENDIGEN",
	"HE_PERSONAL_STEHLEN",
	"HE_PAMPHLET",
	"HE_FEST_MSG",
	"HE_FEST",
	"HE_GELAGE",
	"HE_KERKER_MEISTER_BESTECHEN",
	"HE_SIM_PERSONAL",
	"HE_MARKT_SUPERVISOR",
	"HE_ENTFUEHREN",
	"HE_SPIELER_ENTFUEHRT",
	"HE_LOESEGELD",
	"HE_EINBRUCH",
	"HE_GEB_SPIONAGE",
	"HE_WERBUNG",
	"HE_RANDOM_EVENT",
	"HE_STREIFE",
	"HE_RAZZIA",
	"HE_ERPRESSUNG",
	"HE_BELEIDIGUNG_MSG",
	"HE_BELEIDIGUNG",
	"HE_UEBERFALL",
	"HE_ANGRIFF",
	"HE_RANDOM_GESELLE",
	"HE_FURCHT_EINFLOESSEN",
	"HE_MISSION_SUPERVISOR",
	"HE_MISSION_DONE_MSG",
	"HE_EVT_GROSS_BRAND",
	"HE_EVT_BRAND",
	"HE_EVT_WIRBELSTURM",
	"HE_EVT_RAUBRITTER",
	"HE_EVT_KOMMENTARE",
	"HE_EVT_STADTFEST",
	"HE_EVT_SPENDE",
	"HE_EVT_BETEILIGUNG_MSG",
	"HE_EVT_BETEILIGUNG",
	"HE_EVT_SOELDNER_PLUENDERN",
	"HE_EVT_SOELDNER_MARODIEREN",
	"HE_EVT_PEST",
	"HE_ESKORTE_VERHINDERN",
	"HE_GELDSTRAFE",
	"HE_PRANGER",
	"HE_NACHWUCHS",
	"HE_BERUFSAUSBILDUNG",
	"HE_UNI",
	"HE_TALENT_SPIELER",
	"HE_TASCHENDIEB",
	"HE_SCHUTZGELD",
	"HE_SCHUTZGELD_MSG",
	"HE_BETRIEBS_PRUEFUNG",
	"HE_UMLAND_PATROL",
	"HE_SIM_UNFALL",
	"HE_PACHT",
	"HE_SIM_WIRTSHAUS",
	"HE_TITEL_VERGABE",
	"HE_AMT_VERGABE",
	"HE_BARDE",
	"HE_HEILEN",
	"HE_SIM_EINWANDERUNG",
	"HE_INIT_BETRIEB",
	"HE_GELIEBTE",
	"HE_SIM_KRANKHEITEN",
	"HE_DIE_PLAYER",
	"HE_KILL_PLAYER",
};
/* Added to the round count in the immigration threshold; the name is inferred. */
static const float ai_ImmigrationDelayByDifficulty[5] = {4.0f, 3.0f, 2.5f, 1.5f, 1.0f};
int he_NextEventSerial = 0;
int he_LastEventSlot = 0;
int he_MaxActiveEventIndex = 0;
char he_HandlungSearchInitFlag = 0;
int he_HandlungSearchCounter = 0;
int tp_d2_ActiveHudSlot = 0;
int d2_ActionPopupFormId;
D2_ACTION_POPUP_SLOT d2_ActionPopupSlots[16];
HE_ACTION he_ActionSlots[1024];
unsigned char* he_ActiveActions[256];
char he_EventCreateHandlers[672];
EVENT_DEAL he_EventDeals[256];
HE_ACTION* he_HandlungSearchCursor;
int he_ActiveActionCount;
char he_EventDispatchHandlers[672];
Rec7dc6e0 he_EntityMarkerSlots[64];
HE_AP_EVENT he_ApEvents[256];

/* ADDRESS: GOLDDETL 0x0052ba60 */
/* ADDRESS: GOLDDE 0x0053d430 */
void he_AllocNone(void* a1)
{
	char buf[0x100];
	unsigned int idx;

	idx = *(unsigned short*) ((char*) a1 + 8);
#ifdef REBREW_GOLD
	sprintf(
		buf,
		"he_AllocNone(): Invalid HE-Type : %i, von Spieler %s",
		*(unsigned char*) a1,
		(char*) (g_slot_table + 0x30) + idx * 0x21c
	);
#else
	sprintf(
		buf,
		"he_AllocNone(): Invalid HE-Type : %i, von Spieler %s",
		*(unsigned char*) a1,
		gm_EntityNameField + idx * 0x21c
	);
#endif
}

/* ADDRESS: GOLD 0x0053d6d0 */
/* ADDRESS: GOLDDETL 0x0052baa0 */
/* ADDRESS: GOLDDE 0x0053d470 */
void he_RunNone(void* event)
{
	char buf[0x100];
	unsigned int idx;

	idx = *(unsigned short*) ((char*) event + 8);
	sprintf(
		buf,
		"he_RunNone(): Invalid HE-Type : %i, von Spieler %s",
		*(unsigned char*) event,
		gm_EntityNameField + idx * 0x21c
	);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00545410 */
void he_AllocDummyEvent(void)
{
}

/* ADDRESS: GOLDTL 0x00545420 */
void he_RunDummyEvent(void)
{
}

#endif
#if defined(REBREW_GOLD)
#define he_RunDummyEvent d2_NoOp
#endif
#if defined(REBREW_GOLD)
#define he_AllocDummyEvent d2_NoOp
#endif
/* ADDRESS: GOLDDETL 0x0052bae0 */
/* ADDRESS: GOLDDE 0x0053d4b0 */
int he_InitEventSystem(void)
{
	if (he_RegisterHandler(0, (void*) he_AllocNone, (void*) he_RunNone) != 0) {
		return 1;
	}
	if (he_RegisterHandler(1, (void*) he_AllocDummyEvent, (void*) he_RunDummyEvent) != 0) {
		return 1;
	}
	if (he_RegisterEventHandlers() != 0) {
		return 1;
	}
	if (he_RegisterActionHandlers() != 0) {
		return 1;
	}
	if (he_RegisterCoreActionHandlers() != 0) {
		return 1;
	}
	if (he_RegisterFriedhofHandlers() != 0) {
		return 1;
	}
	if (he_RegisterAhmHandlers() != 0) {
		return 1;
	}
	if (he_RegisterAssassinHandlers() != 0) {
		return 1;
	}
	if (he_RegisterZigeunerHandlers() != 0) {
		return 1;
	}
	if (he_RegisterAction0xa2Handler() != 0) {
		return 1;
	}
	memset(he_EventDeals, 0, sizeof(he_EventDeals));
	memset(he_ApEvents, 0, sizeof(he_ApEvents));
	memset(he_EntityMarkerSlots, 0, sizeof(he_EntityMarkerSlots));
	return 0;
}
#if defined(REBREW_GOLD)
#undef he_AllocDummyEvent
#endif
#if defined(REBREW_GOLD)
#undef he_RunDummyEvent
#endif

/* ADDRESS: GOLDDETL 0x0052bbc0 */
/* ADDRESS: GOLDDE 0x0053d590 */
void he_FreeAllActions(void)
{
	int i;

	for (i = 0; i <= he_LastEventSlot && i < 0x400; i++) {
		if (he_ActionSlots[i].kind != 0) {
			he_FreeAction((char*) &he_ActionSlots[i]);
		}
	}
}

/* ADDRESS: GOLDDETL 0x0052bc00 */
/* ADDRESS: GOLDDE 0x0053d5d0 */
int he_ShutdownEventSystem(void)
{
	he_FreeAllActions();
	if (he_EventShutdownPostFreeNoop() != 0) {
		return 1;
	}
	if (he_EventShutdownPreCoreNoop() != 0) {
		return 1;
	}
	return he_ShutdownCoreActionHandlers() != 0;
}

/* ADDRESS: GOLD 0x0053d860 */
/* ADDRESS: GOLDTL 0x00545580 */
/* ADDRESS: GOLDDETL 0x0052bc30 */
/* ADDRESS: GOLDDE 0x0053d600 */
int he_RegisterHandler(int index, int create_handler, int dispatch_handler)
{
	if (index < 0 || index >= 0xa7) {
		return 1;
	}
	((int*) he_EventCreateHandlers)[index] = create_handler;
	((int*) he_EventDispatchHandlers)[index] = dispatch_handler;
	return 0;
}

/* ADDRESS: GOLDTL 0x005455b0 */
/* ADDRESS: GOLDDETL 0x0052bc60 */
/* ADDRESS: GOLDDE 0x0053d630 */
unsigned int d2_EvictOldestActionPopupSlot(void)
{
	pos14_7f4c00 pos;
	D2_ACTION_POPUP_SLOT* r;
	char* p;
	char* found;
	int foundi;
	int i;

	pos = gm_GameTime;
	found = 0;
	foundi = -1;
	for (i = 0, r = d2_ActionPopupSlots; (int) r < (int) (d2_ActionPopupSlots + 16); r++, i++) {
		if (r->p != 0 && r->h != -1) {
			if (gm_CompareGameTime((pos14_7f4c00*) (r->p + 0x44), &pos) < 0) {
				p = r->p;
				foundi = i;
				pos = *(pos14_7f4c00*) (p + 0x44);
				found = p;
			}
		}
	}
	if (found != 0) {
		d2_CloseActionPopup(found);
		he_FreeAction(found);
		return 0xf;
	}
	if (foundi != -1) {
#ifdef NOASM
		{
			__declspec(dllimport) void __stdcall DebugBreak(void);

			DebugBreak();
		}
#else
		/* Debugger breakpoint on a failed pointer check; no registers used. Asm
		 * because MSVC 6 has no breakpoint intrinsic. */
		/* clang-format off */
		__asm {
			int 3 ; breakpoint trap
		}
		/* clang-format on */
#endif
	}
	return foundi;
}

/* ADDRESS: GOLDTL 0x00545670 */
/* ADDRESS: GOLD 0x0053d950 */
/* ADDRESS: GOLDDE 0x0053d6f0 */
/* ADDRESS: GOLDDETL 0x0052bd20 */
int d2_CreateActionPopupSlot(char* e, short a2, short a3, int a4, int a5)
{
	int a;
	int i;
	int v;

	if ((e[0x78] & 8) == 0) {
		*(int*) (e + 0x74) = 0;
		return 1;
	}
	for (i = 0, a = ((int) &d2_ActionPopupSlots + 0x4); a < ((int) &d2_ActionPopupSlots + 0xc4); a += 0xc, i++) {
		if (*(int*) a == -1) {
			goto found_slot;
		}
	}
	goto allocate_slot;
found_slot:
	if (i >= 0x10) {
	allocate_slot:
		i = d2_EvictOldestActionPopupSlot();
	}
	if (i == -1) {
		*(int*) (e + 0x74) = 0;
		return 2;
	}
	if (i > d2_ActionPopupCount) {
		d2_ActionPopupCount = i;
	}
	d2_SetForm(d2_ActionPopupFormId, 0);
	*(int*) (e + 0x74) = (int) &d2_ActionPopupSlots[i];
	*(int*) ((char*) *(int*) (e + 0x74)) = (int) e;
	*(int*) ((char*) *(int*) (e + 0x74) + 4) = d2_AddElementToWindow(i << 5, 0, a5, d2_CurrentWindowId);
	v = *(int*) ((char*) *(int*) (e + 0x74) + 4);
	((D2_GUI_CONTROL*) (d2_Controls))[v].value_058 = 1;
	*(int*) ((char*) *(int*) (e + 0x74) + 8) = d2_LoadForm(a2, a3, a4);
	d2_CenterForm(*(int*) ((char*) *(int*) (e + 0x74) + 8), 3);
	d2_SetFormVisibility(*(int*) ((char*) *(int*) (e + 0x74) + 8), 0);
	if (*(int*) ((char*) *(int*) (e + 0x74) + 4) == -1) {
#ifdef NOASM
		{
			__declspec(dllimport) void __stdcall DebugBreak(void);

			DebugBreak();
		}
#else
		/* Debugger breakpoint on a failed pointer check; no registers used. Asm
		 * because MSVC 6 has no breakpoint intrinsic. */
		/* clang-format off */
		__asm {
			int 3 ; breakpoint trap
		}
		/* clang-format on */
#endif
	}
	if (*(int*) ((char*) *(int*) (e + 0x74) + 8) == -1) {
#ifdef NOASM
		{
			__declspec(dllimport) void __stdcall DebugBreak(void);

			DebugBreak();
		}
#else
		/* Debugger breakpoint on a failed pointer check; no registers used. Asm
		 * because MSVC 6 has no breakpoint intrinsic. */
		/* clang-format off */
		__asm {
			int 3 ; breakpoint trap
		}
		/* clang-format on */
#endif
	}
	return 0;
}

/* ADDRESS: GOLD 0x0053da60 */
/* ADDRESS: GOLDTL 0x00545780 */
/* ADDRESS: GOLDDE 0x0053d800 */
/* ADDRESS: GOLDDETL 0x0052be30 */
void d2_CloseActionPopup(char* obj)
{
	int i;

	if (*(int*) (obj + 0x74) == 0) {
		return;
	}
	if (*(int*) (*(int*) (obj + 0x74) + 4) != -1) {
		d2_SetForm(d2_ActionPopupFormId, 0);
		d2_DestroyElement(*(int*) (*(int*) (obj + 0x74) + 4));
		*(int*) (*(int*) (obj + 0x74) + 4) = -1;
	}
	else {
#ifdef NOASM
		{
			__declspec(dllimport) void __stdcall DebugBreak(void);

			DebugBreak();
		}
#else
		/* Debugger breakpoint on a failed pointer check; no registers used. Asm
		 * because MSVC 6 has no breakpoint intrinsic. */
		/* clang-format off */
		__asm {
			int 3 ; breakpoint trap
		}
		/* clang-format on */
#endif
	}
	if (*(int*) (*(int*) (obj + 0x74) + 8) != -1) {
		d2_DestroyForm(*(int*) (*(int*) (obj + 0x74) + 8));
		*(int*) (*(int*) (obj + 0x74) + 8) = -1;
	}
	if (tp_d2_ActiveHudSlot == *(int*) (obj + 0x74)) {
		tp_d2_ActiveHudSlot = 0;
	}
	*(int*) (obj + 0x74) = 0;
	for (i = 0; i < 16; i++) {
		if (d2_ActionPopupSlots[i].h == -1) {
			break;
		}
	}
	if (i < 16) {
		for (; i < 16; i++) {
			if (i < 15) {
				if (d2_ActionPopupSlots[i + 1].h != -1) {
					d2_ActionPopupSlots[i].h = d2_ActionPopupSlots[i + 1].h;
					d2_ActionPopupSlots[i].p = d2_ActionPopupSlots[i + 1].p;
					d2_ActionPopupSlots[i].x8 = d2_ActionPopupSlots[i + 1].x8;
					*(D2_ACTION_POPUP_SLOT**) (d2_ActionPopupSlots[i].p + 0x74) = &d2_ActionPopupSlots[i];
					d2_ActionPopupSlots[i + 1].h = -1;
					d2_ActionPopupSlots[i + 1].p = 0;
					d2_ActionPopupSlots[i + 1].x8 = -1;
					if (d2_ActionPopupSlots[i].h == -1 && d2_ActionPopupSlots[i].p != 0) {
#ifdef NOASM
						{
							__declspec(dllimport) void __stdcall DebugBreak(void);

							DebugBreak();
						}
#else
						/* Debugger breakpoint on a failed pointer check; no registers used. Asm
						 * because MSVC 6 has no breakpoint intrinsic. */
						/* clang-format off */
						__asm {
							int 3 ; breakpoint trap
						}
						/* clang-format on */
#endif
					}
				}
			}
			if (d2_ActionPopupSlots[i].h != -1) {
				d2_PositionControl(
					((D2_GUI_CONTROL*) d2_Controls)[d2_ActionPopupSlots[i].h].x - 0x20,
					((D2_GUI_CONTROL*) d2_Controls)[d2_ActionPopupSlots[i].h].y,
					d2_ActionPopupSlots[i].h
				);
			}
		}
	}
	for (i = 0; i < 16; i++) {
		if (d2_ActionPopupSlots[i].h != -1) {
			d2_ActionPopupCount = i;
		}
	}
}

#if defined(REBREW_GOLD)
#define d2_Windows (*(Win_1015f40(*)[0x60]) d2_Windows)
#endif
#if !defined(REBREW_GOLD)
#define d2_PositionControl ((void (*)(int, int, int)) d2_PositionControl)
#endif
#if defined(REBREW_GOLD)
#define d2_PositionControl ((void (*)(short, short, int)) d2_PositionControl)
#endif
/* ADDRESS: GOLD 0x0053db90 */
/* ADDRESS: GOLDDETL 0x0052bf60 */
/* ADDRESS: GOLDDE 0x0053d930 */
void d2_CreateEventBar(void)
{
	int i;

	d2_ActionPopupFormId = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, EVENT_BAR_FORM);
	d2_SetForm(d2_ActionPopupFormId, 0);
	d2_PositionControl(d2_ViewportWidth - 0x7d, d2_ScreenHeight - 0x21, EVENT_BAR_WINDOW_HANDLE);
	for (i = 0; i < 16; i++) {
		d2_ActionPopupSlots[i].h = -1;
	}
	d2_SetFormVisibility(d2_ActionPopupFormId, 0);
}
#if defined(REBREW_GOLD)
#undef d2_PositionControl
#endif
#if !defined(REBREW_GOLD)
#undef d2_PositionControl
#endif
#if defined(REBREW_GOLD)
#undef d2_Windows
#endif

/* ADDRESS: GOLDDETL 0x0052bfe0 */
/* ADDRESS: GOLDDE 0x0053d9b0 */
void d2_ClearActionPopupSlots(void)
{
	int i;

	for (i = 0; i < 0x10; i++) {
		if (((ACTION_POPUP_SLOT_545930*) d2_ActionPopupSlots)[i].b != -1) {
			d2_CloseActionPopup(((ACTION_POPUP_SLOT_545930*) d2_ActionPopupSlots)[i].a);
		}
	}
	d2_DestroyForm(d2_ActionPopupFormId);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00545970 */
int gm_GetPlayerOrdinal(int index)
{
	int i;
	int count;

	count = 0;
	for (i = 0; i < 768; i++) {
		if (*(unsigned char*) ((char*) gm_SlotTableKindView + i * 0x21c) == 6) {
			if (i == index) {
				return count;
			}
			count++;
		}
	}
	return -1;
}

#endif
#if !defined(REBREW_GOLD)
#define d2_PositionControl ((void (*)(int, int, int)) d2_PositionControl)
#endif
#if defined(REBREW_GOLD)
#define d2_PositionControl ((void (*)(short, short, int)) d2_PositionControl)
#endif
/* ADDRESS: GOLD 0x0053dc50 */
/* ADDRESS: GOLDDETL 0x0052c020 */
/* ADDRESS: GOLDDE 0x0053d9f0 */
void d2_ToggleActionPopupBar(int a)
{
	int i;

	if (d2_ActionPopupSelectedIndex != -1) {
		for (i = 0; i < 16; i++) {
			if (d2_ActionPopupSlots[i].h != -1 && d2_ActionPopupSlots[i].x8 != -1) {
				d2_SetFormVisibility(d2_ActionPopupSlots[i].x8, 0);
			}
		}
		d2_SetForm(d2_ActionPopupFormId, 0);
		d2_PositionControl(d2_ViewportWidth - 0x7d, d2_ScreenHeight - 0x21, POPUP_BAR_WINDOW_HANDLE);
		d2_SetFormVisibility(d2_ActionPopupFormId, 0);
	}
	if (a != 0xffff) {
		d2_SetFormVisibility(d2_ActionPopupFormId, 1);
		for (i = 0; i < 16; i++) {
			if (d2_ActionPopupSlots[i].h == -1) {
				break;
			}
		}
		d2_ActionPopupCount = i;
		d2_ActionPopupSelectedIndex = d2_ActionPopupFormId;
	}
	else {
		d2_ActionPopupCount = -1;
		d2_ActionPopupSelectedIndex = -1;
	}
}
#if defined(REBREW_GOLD)
#undef d2_PositionControl
#endif
#if !defined(REBREW_GOLD)
#undef d2_PositionControl
#endif

/* ADDRESS: GOLDDETL 0x0052c100 */
/* ADDRESS: GOLDDE 0x0053dad0 */
void d2_SetEventLeisteVisibility(int visible)
{
	if (d2_ActionPopupSelectedIndex != -1) {
		d2_SetFormVisibility(d2_ActionPopupFormId, visible);
	}
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x0053daf0 */
void d2_UpdateHoverSlotDialogs(void)
{
	int i;
	unsigned char* o;

	if (d2_ActionPopupSelectedIndex == -1) {
		return;
	}
	if (((struct slot*) tp_d2_ActiveHudSlot) != 0 && ((struct slot*) tp_d2_ActiveHudSlot)->ctl != -1 &&
		((struct gadget*) d2_Controls)[((struct slot*) tp_d2_ActiveHudSlot)->ctl].focus == 0) {
		if (((struct slot*) tp_d2_ActiveHudSlot)->dlg != 0) {
			d2_SetFormVisibility(((struct slot*) tp_d2_ActiveHudSlot)->dlg, 0);
		}
		o = ((struct slot*) tp_d2_ActiveHudSlot)->obj;
		if (o != 0 && ((o[0] == 0x11 && (o[0xf0] & 0x40) != 0) || o[0] == 0x87) && (gm_ClientModeFlags & 4) == 0) {
			tb_TimerPaused = 0;
		}
		(*(struct slot**) &tp_d2_ActiveHudSlot) = 0;
	}
	for (i = 0; i < 16; i++) {
		if (((struct slot*) d2_ActionPopupSlots)[i].ctl != -1 &&
			((struct slot*) tp_d2_ActiveHudSlot) != &((struct slot*) d2_ActionPopupSlots)[i] &&
			((struct gadget*) d2_Controls)[((struct slot*) d2_ActionPopupSlots)[i].ctl].focus != 0) {
			if (((struct slot*) tp_d2_ActiveHudSlot) != 0 && ((struct slot*) tp_d2_ActiveHudSlot)->dlg != -1) {
				if (((struct slot*) tp_d2_ActiveHudSlot)->dlg != 0) {
					d2_SetFormVisibility(((struct slot*) tp_d2_ActiveHudSlot)->dlg, 0);
				}
				if (((struct slot*) tp_d2_ActiveHudSlot)->ctl != -1) {
					((struct gadget*) d2_Controls)[((struct slot*) tp_d2_ActiveHudSlot)->ctl].focus = 0;
					((struct gadget*) d2_Controls)[((struct slot*) tp_d2_ActiveHudSlot)->ctl].hot = 0;
				}
				o = ((struct slot*) tp_d2_ActiveHudSlot)->obj;
				if (o != 0 && ((o[0] == 0x11 && (o[0xf0] & 0x40) != 0) || o[0] == 0x87) &&
					(gm_ClientModeFlags & 4) == 0) {
					tb_TimerPaused = 0;
				}
			}
			/* volatile keeps the store ahead of the read, as in the native code */
			*(struct slot* volatile*) &tp_d2_ActiveHudSlot = &((struct slot*) d2_ActionPopupSlots)[i];
			d2_SetFormVisibility(*(volatile int*) &((struct slot*) d2_ActionPopupSlots)[i].dlg, 1);
			d2_BringFormToFront(((struct slot*) tp_d2_ActiveHudSlot)->dlg);
			o = ((struct slot*) tp_d2_ActiveHudSlot)->obj;
			if (o != 0 && ((o[0] == 0x11 && (o[0xf0] & 0x40) != 0) || o[0] == 0x87) && (gm_ClientModeFlags & 4) == 0) {
				tb_TimerPaused = 1;
			}
		}
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0052c120 */
void d2_UpdateActionPopupFocus(void)
{
	int i;
	unsigned char* o;

	if (d2_ActionPopupSelectedIndex == -1) {
		return;
	}
	if ((*(struct slot**) &tp_d2_ActiveHudSlot) != 0 && (*(struct slot**) &tp_d2_ActiveHudSlot)->ctl != -1 &&
		(*&((D2_CONTROL_TL*) d2_Controls)[(*(struct slot**) &tp_d2_ActiveHudSlot)->ctl].value_038) == 0) {
		if ((*(struct slot**) &tp_d2_ActiveHudSlot)->dlg != 0) {
			d2_SetFormVisibility((*(struct slot**) &tp_d2_ActiveHudSlot)->dlg, 0);
		}
		o = (*(struct slot**) &tp_d2_ActiveHudSlot)->obj;
		if (o != 0 && ((o[0] == 0x11 && (o[0xf0] & 0x40) != 0) || o[0] == 0x87) && (gm_ClientModeFlags & 4) == 0) {
			tb_TimerPaused = 0;
		}
		(*(struct slot**) &tp_d2_ActiveHudSlot) = 0;
	}
	for (i = 0; i < 16; i++) {
		if (((struct slot*) d2_ActionPopupSlots)[i].ctl != -1 &&
			(*(struct slot**) &tp_d2_ActiveHudSlot) != &((struct slot*) d2_ActionPopupSlots)[i] &&
			(*&((D2_CONTROL_TL*) d2_Controls)[((struct slot*) d2_ActionPopupSlots)[i].ctl].value_038) != 0) {
			if ((*(struct slot**) &tp_d2_ActiveHudSlot) != 0 && (*(struct slot**) &tp_d2_ActiveHudSlot)->dlg != -1) {
				if ((*(struct slot**) &tp_d2_ActiveHudSlot)->dlg != 0) {
					d2_SetFormVisibility((*(struct slot**) &tp_d2_ActiveHudSlot)->dlg, 0);
				}
				if ((*(struct slot**) &tp_d2_ActiveHudSlot)->ctl != -1) {
					(*&((D2_CONTROL_TL*) d2_Controls)[(*(struct slot**) &tp_d2_ActiveHudSlot)->ctl].value_038) = 0;
					(*&((D2_CONTROL_TL*) d2_Controls)[(*(struct slot**) &tp_d2_ActiveHudSlot)->ctl].value_03c) = 0;
				}
				o = (*(struct slot**) &tp_d2_ActiveHudSlot)->obj;
				if (o != 0 && ((o[0] == 0x11 && (o[0xf0] & 0x40) != 0) || o[0] == 0x87) &&
					(gm_ClientModeFlags & 4) == 0) {
					tb_TimerPaused = 0;
				}
			}
			/* volatile keeps the store ahead of the read, as in the native code */
			*(struct slot* volatile*) &tp_d2_ActiveHudSlot = &((struct slot*) d2_ActionPopupSlots)[i];
			d2_SetFormVisibility(*(volatile int*) &((struct slot*) d2_ActionPopupSlots)[i].dlg, 1);
			d2_BringFormToFront((*(struct slot**) &tp_d2_ActiveHudSlot)->dlg);
			o = (*(struct slot**) &tp_d2_ActiveHudSlot)->obj;
			if (o != 0 && ((o[0] == 0x11 && (o[0xf0] & 0x40) != 0) || o[0] == 0x87) && (gm_ClientModeFlags & 4) == 0) {
				tb_TimerPaused = 1;
			}
		}
	}
}

#endif
/* ADDRESS: GOLDDETL 0x0052c2d0 */
/* ADDRESS: GOLDDE 0x0053dcb0 */
void d2_HighlightSelectedControl(struct D2_ACTIVE_HUD_SLOT* ne)
{
	unsigned char* e;

	if (d2_ActionPopupSelectedIndex == -1) {
		return;
	}
	if ((*(struct D2_ACTIVE_HUD_SLOT**) &tp_d2_ActiveHudSlot) != 0) {
		if ((*(struct D2_ACTIVE_HUD_SLOT**) &tp_d2_ActiveHudSlot)->s != -1) {
			d2_SetElementValue((*(struct D2_ACTIVE_HUD_SLOT**) &tp_d2_ActiveHudSlot)->s, 0);
		}
		d2_SetFormVisibility((*(struct D2_ACTIVE_HUD_SLOT**) &tp_d2_ActiveHudSlot)->h, 0);
		e = (*(struct D2_ACTIVE_HUD_SLOT**) &tp_d2_ActiveHudSlot)->e;
		if (e != 0 && ((e[0] == 0x11 && (e[0xf0] & 0x40) != 0) || e[0] == 0x87) && (gm_ClientModeFlags & 4) == 0) {
			tb_TimerPaused = 0;
		}
		(*(struct D2_ACTIVE_HUD_SLOT**) &tp_d2_ActiveHudSlot) = 0;
	}
	if (ne != 0 && ne->h != -1) {
		if (ne->s != -1) {
			d2_SetElementValue(ne->s, 1);
		}
		d2_SetFormVisibility(ne->h, 1);
		d2_BringFormToFront(ne->h);
		e = ne->e;
		if (e != 0 && ((e[0] == 0x11 && (e[0xf0] & 0x40) != 0) || e[0] == 0x87) && (gm_ClientModeFlags & 4) == 0) {
			tb_TimerPaused = 1;
		}
	}
	(*(struct D2_ACTIVE_HUD_SLOT**) &tp_d2_ActiveHudSlot) = ne;
}

/* ADDRESS: GOLDDETL 0x0052c3c0 */
/* ADDRESS: GOLDDE 0x0053dda0 */
int he_PostEntityMessage(int id, int arg, char* text1, unsigned char flags, int value, char* text2)
{
	struct msg m;
	char text[0x1fa0];
	char* e;
	int len;
	int result;

	e = gm_LookupEntityRecordById(id);
	if (e != 0 && (e[2] == 6 || e[2] == 7)) {
		memset(&m, 0, sizeof(m));
		m.id = id;
		m.arg = arg;
		m.kind = 0x11;
		m.code = 9;
		m.value = value;
		m.flags = flags;
		strcpy(text, text1);
		len = strlen(text1) + 1;
		if (text2 != 0 && *text2 != 0) {
			memcpy(text + len, text2, strlen(text2) + 1);
			m.flags = flags | 0x10;
			result = cm_SendRawEntityPacket(&m, len + strlen(text2) + 1, text);
		}
		else {
			result = cm_SendRawEntityPacket(&m, len, text1);
		}
		return result;
	}
	return -1;
}

/* ADDRESS: GOLDDETL 0x0052c500 */
/* ADDRESS: GOLDDE 0x0053dee0 */
int he_MessageBoxQuickjump(
	int id,
	int arg,
	char* text1,
	unsigned char flags,
	int value,
	int x,
	int y,
	char* name,
	char* text2
)
{
	struct msg_he_MessageBoxQuickjump m;
	char text[0x1fa0];
	int len;

	memset(&m, 0, sizeof(m));
	m.kind = 0x11;
	m.id = id;
	m.arg = arg;
	m.code = 9;
	if (name != 0) {
		if (strlen(name) + 1 > 0x30) {
			ReportMessage("he_MessageBoxQuickjump(): contactname is too long!");
		}
		else {
			strcpy(m.name, name);
		}
	}
	m.value = value;
	m.x = x;
	m.flags = flags | 2;
	m.y = y;
	strcpy(text, text1);
	len = strlen(text1) + 1;
	if (text2 != 0 && *text2 != 0) {
		memcpy(text + len, text2, strlen(text2) + 1);
		m.flags |= 0x10;
		return cm_SendRawEntityPacket(&m, len + strlen(text2) + 1, text);
	}
	return cm_SendRawEntityPacket(&m, len, text1);
}

/* ADDRESS: GOLDDETL 0x0052c660 */
/* ADDRESS: GOLDDE 0x0053e040 */
HE_ACTION* he_CreateEventFromRequest(struct spawn* t)
{
	ENTITY_SLOT* e;
	int i;
	int j;
	int k;
	HE_ACTION* u;

	e = 0;
	if (t->kind >= 0xa7 || (*(void (*(*) [1])(HE_ACTION*)) he_EventCreateHandlers)[t->kind] == 0 ||
		((int*) he_EventDispatchHandlers)[t->kind] == 0) {
		return 0;
	}
	if (t->owner != -1) {
		e = gm_LookupEntityRecordById(t->owner);
		if (e == 0) {
			return 0;
		}
	}
	for (i = 0; i < 1024; i++) {
		if ((he_ActionSlots)[i].kind == 0) {
			break;
		}
	}
	if (i == 1024) {
		return 0;
	}
	u = &(he_ActionSlots)[i];
	if (i > he_LastEventSlot) {
		he_LastEventSlot = i;
	}
	if (t->owner == -1) {
		u->owner = -1;
		u->house = 0xffff;
	}
	else {
		u->owner = e->entity_id.s32;
		u->house = e->entity_index.u16;
	}
	if (t->flags & 8) {
		for (j = 0; j < 256; j++) {
			if (((HE_ACTION**) he_ActiveActions)[j] == 0) {
				break;
			}
		}
		if (j == 256) {
			return 0;
		}
		((HE_ACTION**) he_ActiveActions)[j] = u;
		if (j > he_MaxActiveEventIndex) {
			he_MaxActiveEventIndex = j;
		}
	}
	u->kind = t->kind;
	u->serial = he_NextEventSerial++;
	u->unk_10 = t->value;
	for (k = 0; k < 12; k++) {
		u->request_params[k] = t->params[k];
	}
	memcpy(u->position, &t->pos, sizeof(t->pos));
	u->flags = t->flags;
	u->action_state = 0;
	u->slot = 0;
	u->data = 0;
	u->pending_command_id = -1;
	for (k = 0; k < 8; k++) {
		u->actor_entity_ids[k] = t->extra[k];
	}
	memcpy(u->request_payload, &t->blob, sizeof(t->blob));
	(*(void (*(*) [1])(HE_ACTION*)) he_EventCreateHandlers)[t->kind](u);
	he_ActiveActionCount++;
	return u;
}

/* ADDRESS: GOLDDETL 0x0052c810 */
/* ADDRESS: GOLDDE 0x0053e1f0 */
void he_FreeAction(HE_ACTION* u)
{
	int i;
	int n;

	if (u == 0) {
		return;
	}
	if (u->data != 0) {
		m_FreeTracked(u->data);
		u->data = 0;
	}
	if (u->flags & 8) {
		for (i = 0; i < 256; i++) {
			if (((HE_ACTION**) he_ActiveActions)[i] == u) {
				break;
			}
		}
		if (((HE_ACTION**) he_ActiveActions)[i] != u) {
			return;
		}
		if (((HE_ACTION**) he_ActiveActions)[i]->slot != 0 &&
			((struct slot_he_FreeAction*) ((HE_ACTION**) he_ActiveActions)[i]->slot)->dlg != -1) {
			d2_CloseActionPopup(((HE_ACTION**) he_ActiveActions)[i]);
		}
		((HE_ACTION**) he_ActiveActions)[i] = 0;
		if (i == he_MaxActiveEventIndex) {
			for (n = he_MaxActiveEventIndex; n >= 0; n--) {
				if (((HE_ACTION**) he_ActiveActions)[n] != 0) {
					break;
				}
			}
			he_MaxActiveEventIndex = n < 0 ? 0 : n;
		}
	}
	he_ActiveActionCount--;
	memset(u, 0, sizeof(HE_ACTION));
	if (u == &he_ActionSlots[he_LastEventSlot]) {
		for (n = he_LastEventSlot; n >= 0; n--) {
			if (he_ActionSlots[n].kind != 0) {
				break;
			}
		}
		he_LastEventSlot = n < 0 ? 0 : n;
	}
}

/* ADDRESS: GOLDTL 0x005462a0 */
/* ADDRESS: GOLDDETL 0x0052c920 */
/* ADDRESS: GOLDDE 0x0053e300 */
HE_ACTION* he_fn_Handlung(void)
{
	char matched = 0;
	HE_ACTION* base = 0;

	if (he_LastEventSlot >= 0 && he_LastEventSlot < 0x400) {
		base = (HE_ACTION*) ((char*) he_ActionSlots + he_LastEventSlot * sizeof(HE_ACTION));
	}
	else {
		ReportMessage("he_fn_Handlung(): invalid Handlungen_LAST");
	}
	if (!he_HandlungSearchCursor || he_HandlungSearchCursor == base || he_HandlungSearchCursor > base) {
		return 0;
	}
	if (he_HandlungSearchInitFlag) {
		he_HandlungSearchInitFlag = 0;
	}
	else {
		he_HandlungSearchCursor++;
	}
	while (1) {
		if (he_HandlungSearchCursor->kind != 0) {
			if (he_HandlungFilterKind != 0xff) {
				if (he_HandlungSearchCursor->kind == he_HandlungFilterKind) {
					matched = 1;
				}
				else {
					matched = 0;
					goto next;
				}
			}
			if (he_HandlungFilterId != -1) {
				if (*(int*) ((char*) he_HandlungSearchCursor + 4) == he_HandlungFilterId) {
					matched = 1;
				}
				else {
					matched = 0;
					goto next;
				}
			}
			if (he_HandlungFilterHouse != 0xffff) {
				if (*(unsigned short*) ((char*) he_HandlungSearchCursor + 8) == he_HandlungFilterHouse) {
					matched = 1;
				}
				else {
					matched = 0;
					goto next;
				}
			}
			if (he_HandlungFilterTarget != -1) {
				if (*(int*) ((char*) he_HandlungSearchCursor + 0x10) == he_HandlungFilterTarget) {
					matched = 1;
				}
				else {
					matched = 0;
					goto next;
				}
			}
		}
		if (matched) {
			break;
		}
	next:
		if (he_HandlungSearchCursor >= base) {
			he_HandlungSearchCursor = 0;
			break;
		}
		he_HandlungSearchCursor++;
	}
	return he_HandlungSearchCursor;
}

/* ADDRESS: GOLDDETL 0x0052ca20 */
/* ADDRESS: GOLDDE 0x0053e400 */
HE_ACTION* he_StartHandlungSearch(int n, ...)
{
	va_list ap;
	int i;

	he_HandlungFilterKind = 0xff;
	he_HandlungFilterId = -1;
	he_HandlungFilterHouse = 0xffff;
	he_HandlungFilterTarget = -1;
	he_HandlungSearchInitFlag = 1;
	he_HandlungSearchCounter = 0;
	va_start(ap, n);
	for (i = 0; i < n; i++) {
		switch (va_arg(ap, unsigned char)) {
		case 0:
			he_HandlungFilterKind = va_arg(ap, unsigned char);
			break;
		case 1:
			he_HandlungFilterId = va_arg(ap, int);
			break;
		case 2:
			he_HandlungFilterHouse = va_arg(ap, unsigned short);
			break;
		case 3:
			he_HandlungFilterTarget = va_arg(ap, int);
			break;
		}
	}
	va_end(ap);
	he_HandlungSearchCursor = he_ActionSlots;
	i = 0;
	while (he_HandlungSearchCursor->kind == 0 && i < 0x400) {
		he_HandlungSearchCursor++;
		i++;
	}
	if (i >= 0x400) {
		he_HandlungSearchCursor = 0;
	}
	return he_fn_Handlung();
}

/* ADDRESS: GOLDTL 0x00546480 */
/* ADDRESS: GOLDDETL 0x0052cb00 */
/* ADDRESS: GOLDDE 0x0053e4e0 */
/* ADDRESS: GOLD 0x0053e740 */
void he_ArrangeEntityMarkers(char* entity)
{
	Rec7dc6e0* list[32];
	Rec7dc6e0* slot;
	float angle;
	float pos[4];
	float lo;
	float hi;
	float t;
	float out[4];
	int count;
	int i;

	count = 0;
	for (slot = he_EntityMarkerSlots; (int) slot < (int) &he_EntityMarkerSlots[64]; slot++) {
		if (count >= 32) {
			break;
		}
		if ((char*) slot->c == entity) {
			list[count] = slot;
			count++;
		}
	}
	t = 0.0f;
	if (count != 1) {
		t = 100.0f;
	}
	d3_TransformPoint(entity, (float*) (entity + 0x4c), pos);
	d3_GetObjectVerticalBounds(entity, &lo, &hi);
	pos[1] = hi;
	for (i = 0; i < count; i++) {
		slot = list[i];
		d3_GetObjectVerticalBounds((char*) slot->d, &lo, &hi);
		angle = (float) i * 6.2831855f / (float) count;
		out[0] = (float) sin(angle) * t + pos[0];
		out[1] = (hi - lo) * 0.5 + pos[1];
		out[2] = (float) cos(angle) * t + pos[2];
		d3_SetNodePosition((char*) slot->d, (int*) out);
	}
}

#if defined(REBREW_GOLD)
#define d3_GetObjectVerticalBounds ((void (*)(char*, float*, float*)) d3_GetObjectVerticalBounds)
#endif
#if defined(REBREW_GOLD)
#define d3_SetObjectColorRgb ((void (*)(char*, unsigned char, unsigned char, unsigned char)) d3_SetObjectColorRgb)
#endif
/* ADDRESS: GOLDTL 0x00546590 */
/* ADDRESS: GOLDDETL 0x0052cc10 */
/* ADDRESS: GOLD 0x0053e850 */
/* ADDRESS: GOLDDE 0x0053e5f0 */
char* he_CreateAnimatedEntityMarker(char* effectState, char* name, char* entity)
{
#if defined(REBREW_GOLD)
	AnimationFrame frames[2];
	AnimationFlags flags;
	MarkerColor color;
	float pos[4];
	float lo;
	float hi;
	char* obj;

	d3_TransformPoint(entity, (float*) (entity + 0x4c), pos);
	d3_GetObjectVerticalBounds(entity, &lo, &hi);
	pos[1] = hi;
	obj = d3_CreateSceneModelObject(0, pos, g_5ebba4, name);
	*(char**) (effectState + 0xc) = obj;
	*(char**) (effectState + 8) = entity;
	if (obj != 0) {
		obj[0x211] &= 0xfd;
		obj[0x212] |= 0xc;
		obj[0x213] &= 0xfb;
		((D3_OBJECT_VIEW_GOLD*) obj)->scene_kind = 5;
		*(int*) &color = 0;
		color.f1 = 0;
		color.f0 = 1;
		color.r = 0x80;
		d3_ChangeObjectTransparency(obj, *(char**) (obj + 0x1cc), color);
		d3_SetObjectColorRgb(obj, 0xc0, 0xa0, 0x80);
		memset(&flags, 0, sizeof(flags));
		flags.f2 = 0;
		flags.f4 = 0;
		flags.e = 1;
		flags.f3 = 0;
		flags.b0 = 0;
		flags.f0 = 0;
		frames[0].id = 0x8c0;
		frames[0].rot[0] = 0.0f;
		frames[0].rot[1] = 0.0f;
		frames[0].rot[2] = 0.0f;
		frames[0].pos[0] = 0.0f;
		frames[0].pos[1] = 0.0f;
		frames[0].pos[2] = 0.0f;
		frames[1].rot[0] = 0.0f;
		frames[1].rot[2] = 0.0f;
		frames[1].pos[0] = 0.0f;
		frames[1].pos[1] = 0.0f;
		frames[1].pos[2] = 0.0f;
		frames[1].rot[1] = 201.061935f;
		d3_CreateObjectAnimation(obj, flags, 2, frames);
		he_ArrangeEntityMarkers(entity);
	}
	return obj;
#else
	FRAME546590 frames[2];
	FLAGS546590 flags;
	COLOR546590 color;
	float pos[4];
	float lo;
	float hi;
	char* obj;

	d3_TransformPoint(entity, (float*) (entity + 0x4c), pos);
	d3_GetObjectVerticalBounds(entity, &lo, &hi);
	pos[1] = hi;
	obj = d3_CreateSceneModelObject(0, pos, d3_ZeroVec4, name);
	*(char**) (effectState + 0xc) = obj;
	*(char**) (effectState + 8) = entity;
	if (obj != 0) {
		obj[0x214] &= 0x7f;
		obj[0x216] |= 3;
		obj[0x217] &= 0xfe;
		((D3_OBJECT*) obj)->scene_kind = 5;
		*(int*) &color = 0;
		color.f1 = 0;
		color.f0 = 1;
		color.r = 0x80;
		d3_ChangeObjectTransparency(obj, *(char**) (obj + 0x1cc), color);
		d3_SetObjectColorRgb(obj, 0xc0, 0xa0, 0x80);
		memset(&flags, 0, sizeof(flags));
		flags.f2 = 0;
		flags.f4 = 0;
		flags.e = 1;
		flags.f3 = 0;
		flags.b0 = 0;
		flags.f0 = 0;
		frames[0].id = 0x8c0;
		frames[0].rot[0] = 0.0f;
		frames[0].rot[1] = 0.0f;
		frames[0].rot[2] = 0.0f;
		frames[0].pos[0] = 0.0f;
		frames[0].pos[1] = 0.0f;
		frames[0].pos[2] = 0.0f;
		frames[1].rot[0] = 0.0f;
		frames[1].rot[2] = 0.0f;
		frames[1].pos[0] = 0.0f;
		frames[1].pos[1] = 0.0f;
		frames[1].pos[2] = 0.0f;
		frames[1].rot[1] = 201.061935f;
		d3_CreateObjectAnimation(obj, flags, 2, frames);
		he_ArrangeEntityMarkers(entity);
	}
	return obj;
#endif
}
#if defined(REBREW_GOLD)
#undef d3_SetObjectColorRgb
#endif
#if defined(REBREW_GOLD)
#undef d3_GetObjectVerticalBounds
#endif

#if defined(REBREW_GOLD)
/* Gold 0x449690 saves the sibling at +0x1f0. TL uses +0x1f4. */
#define d3_FindSceneObject(root, flags, ptr, name)                                                                     \
	d3_FindSceneObject((char*) (root), (flags), (char*) (ptr), (char*) (name))
#endif
/* ADDRESS: GOLD 0x0053e9e0 */
/* ADDRESS: GOLDTL 0x00546720 */
/* ADDRESS: GOLDDETL 0x0052cda0 */
/* ADDRESS: GOLDDE 0x0053e780 */
void he_CreateGfxInfo(HE_ACTION_RECORD* p, char* name, char* entity)
{
	char buf[0x200];
	Rec7dc6e0* slot;
	char* created;
	int saved;
	int i;

	saved = d3_CurrentContextIndex;
	if (*&io_OptShowGebInfo == 0) {
		goto done;
	}
	for (i = 0; i < 0x40; i++) {
		if (*(int*) (((int) &he_EntityMarkerSlots + 0x4) + i * 0x10) == 0) {
			break;
		}
	}
	if (i == 0x40) {
		goto done;
	}
	slot = &he_EntityMarkerSlots[i];
	d3_SelectSceneContext(0, 1);
	created = d3_FindSceneObject(0, 0x40, entity, 0);
	if (created == 0) {
		sprintf(buf, "he_CreateGfxInfo(): invalid parent :%s", entity);
		d3_SelectSceneContext(saved, 1);
	}
	else {
		slot->b = (char*) p;
		slot->a = p->serial;
		slot->c = 0;
		p->event_gfx_slot.up = (unsigned char*) slot;
		he_CreateAnimatedEntityMarker((char*) slot, name, entity);
		d3_SelectSceneContext(saved, 1);
	}
done:
	return;
}
#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif

#if defined(REBREW_GOLD)
/* Gold 0x449690 saves the sibling at +0x1f0. TL uses +0x1f4. */
#define d3_FindSceneObject(root, flags, ptr, name)                                                                     \
	d3_FindSceneObject((char*) (root), (flags), (char*) (ptr), (char*) (name))
#endif
/* ADDRESS: GOLDDETL 0x0052ce60 */
/* ADDRESS: GOLDDE 0x0053e840 */
void d3_FreeEventGfxSlot(int* s)
{
	char* h;
	int save;

	h = (char*) s[2];
	if (s[3] != 0) {
		save = d3_CurrentContextIndex;
		s[2] = 0;
		d3_SelectSceneContext(0, 1);
		if (h != 0 && (int) d3_FindSceneObject(0, 0x1c0, (char*) h, 0) != 0) {
			he_ArrangeEntityMarkers(h);
		}
		d3_DestroyObject((D3_OBJECT*) ((char*) s[3]));
		s[3] = 0;
		d3_SelectSceneContext(save, 1);
	}
	s[1] = 0;
	s[0] = -1;
}
#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif

#if defined(REBREW_GOLD)
#define g_7f4e68 ((int*) (g_slot_table + 0x1c8))
#endif
#if !defined(REBREW_GOLD)
#define d3_FindSceneObject ((int (*)(int, int, int, char*)) d3_FindSceneObject)
#endif
/* ADDRESS: GOLD 0x0053eb10 */
/* ADDRESS: GOLDDETL 0x0052ced0 */
/* ADDRESS: GOLDDE 0x0053e8b0 */
void he_CreateEventGfxInfo(HE_ACTION* event)
{
	BUILDING_RECORD* r;
	unsigned short* o;
	int v;
	unsigned char* p = (unsigned char*) event;
	HE_ACTION_RECORD* action = (HE_ACTION_RECORD*) event;

	if (io_OptShowGebInfo == 0 || event->event_gfx_slot != 0) {
		return;
	}
	switch (action->kind.u8) {
	case 0x1b:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_ac.s32);
		if (r != 0) {
			he_CreateGfxInfo(p, "he_muenze", r->scene_object.s32);
		}
		break;
	case 0x1c:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_ac.s32);
		if (r != 0 && r->scene_object.s32 != 0) {
			he_CreateGfxInfo(p, "he_hammer_gold", r->scene_object.s32);
		}
		break;
	case 0x1e:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_ac.s32);
		if (r != 0 && r->scene_object.s32 != 0) {
			he_CreateGfxInfo(p, "he_saege_hammer_gold", r->scene_object.s32);
		}
		break;
	case 0x1f:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_ac.s32);
		if (r != 0 && r->scene_object.s32 != 0) {
			he_CreateGfxInfo(p, "he_plus_hammer", r->scene_object.s32);
		}
		break;
	case 2:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_10);
		if (r != 0 && r->scene_object.s32 != 0) {
			he_CreateGfxInfo(p, "he_plus_hammer", r->scene_object.s32);
		}
		break;
	case 0x40:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_ac.s32);
		if (r != 0 && r->scene_object.s32 != 0 && (short) action->house == (short) gm_LocalPlayerSlot) {
			he_CreateGfxInfo(p, "he_fernglas", r->scene_object.s32);
		}
		break;
	case 0x35:
		o = gm_LookupEntityRecordById(action->f_bc);
		if (o != 0 && *o == gm_LocalPlayerSlot && d3_CurrentContextIndex == 0) {
			v = (int) d3_FindSceneObject(0, 0x40, 0, "ob_SCHWARZES_BRETT");
			if (v != 0) {
				he_CreateGfxInfo(p, "he_ausrufezeichen", v);
			}
		}
		break;
	case 0x6b:
		if (action->action_state == 2 && d3_CurrentContextIndex == 0 &&
			(g_7f4e68[gm_LocalPlayerSlot * 135] & 0x20000) == 0) {
			v = (int) d3_FindSceneObject(0, 0x40, 0, "ob_TRIBUENE");
			if (v != 0) {
				he_CreateGfxInfo(p, "he_ausrufezeichen", v);
			}
		}
		break;
	case 0x1a:
		r = (BUILDING_RECORD*) gm_SearchTable67(((HE_ACTION_RECORD*) p)->f_d0.s32);
		if (r != 0 && r->scene_object.s32 != 0) {
			he_CreateGfxInfo(p, "he_schlaege", r->scene_object.s32);
		}
		break;
	case 4:
		if (action->house == gm_LocalPlayerSlot && ((HE_ACTION_RECORD*) p)->f_c8.s32 != 0) {
			r = (BUILDING_RECORD*) gm_SearchTable67(action->f_bc);
			if (r != 0 && r->scene_object.s32 != 0) {
				he_CreateGfxInfo(p, "he_ausrufezeichen", r->scene_object.s32);
			}
		}
		break;
	}
}
#if !defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif
#if defined(REBREW_GOLD)
#undef g_7f4e68
#endif

/* ADDRESS: GOLDDETL 0x0052d1c0 */
/* ADDRESS: GOLDDE 0x0053eba0 */
void d3_PruneEventGfxSlots(void)
{
	int i;

	for (i = 0; i < 0x40; i++) {
		if (he_EntityMarkerSlots[i].b != 0 &&
			(*(int*) (he_EntityMarkerSlots[i].b + 4) != he_EntityMarkerSlots[i].a || io_OptShowGebInfo == 0)) {
			d3_FreeEventGfxSlot(&he_EntityMarkerSlots[i]);
		}
	}
}

/* ADDRESS: GOLDDETL 0x0052d200 */
/* ADDRESS: GOLDDE 0x0053ebe0 */
void d3_ReleaseSceneSlotById(int k)
{
	int i;

	for (i = 0; i < 0x40; i++) {
		if (he_EntityMarkerSlots[i].c == k) {
			d3_FreeEventGfxSlot(&he_EntityMarkerSlots[i]);
		}
	}
}

/* ADDRESS: GOLDDETL 0x0052d230 */
/* ADDRESS: GOLDDE 0x0053ec10 */
void he_SetGfxInfoEnabledByKey(int k, int v)
{
	int i;

	for (i = 0; i < 0x40; i++) {
		if (he_EntityMarkerSlots[i].c == k) {
			d3_SetObjectVisible(he_EntityMarkerSlots[i].d, v);
		}
	}
}

/* ADDRESS: GOLDDETL 0x0052d260 */
/* ADDRESS: GOLDDE 0x0053ec40 */
void he_CancelInvalidBuildingAction(struct unit* u)
{
	if (u->house == 0xffff) {
		return;
	}
	if ((*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[u->house].entity_id) == u->owner &&
		(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[u->house].entity_type) != 0xf) {
		if ((*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[u->house].health) > 0) {
			return;
		}
		switch (u->kind) {
		case 0x16:
		case 0x18:
		case 0x19:
		case 0x1a:
		case 0x2d:
		case 0x2e:
		case 0x2f:
		case 0x35:
		case 0x36:
		case 0x37:
		case 0x38:
		case 0x41:
		case 0x45:
		case 0x46:
		case 0x47:
		case 0x4a:
		case 0x4b:
		case 0x5e:
		case 0x5f:
		case 0x60:
		case 0x69:
		case 0x6a:
		case 0x6f:
		case 0x7e:
			break;
		default:
			return;
		}
	}
	u->state = -2;
	u->dest = gm_GameTime;
}

/* ADDRESS: GOLDTL 0x00546ce0 */
/* ADDRESS: GOLDDETL 0x0052d360 */
/* ADDRESS: GOLDDE 0x0053ed40 */
void he_FreeActionsByKind(unsigned short* record)
{
	void* entry;

	entry = he_StartHandlungSearch(1, 2, *record);
	while (entry != 0) {
		he_CancelInvalidBuildingAction(entry);
		entry = he_fn_Handlung();
	}
}

/* ADDRESS: GOLDDETL 0x0052d390 */
/* ADDRESS: GOLDDE 0x0053ed70 */
void he_RunDueActions(void)
{
	int i;

	d3_PruneEventGfxSlots();
	for (i = 0; i <= he_LastEventSlot && i < 1024; i++) {
		if (he_ActionSlots[i].kind != 0 && (he_ActionSlots[i].flags & 0x18) == 0) {
			he_CreateEventGfxInfo(&he_ActionSlots[i]);
			if (gm_CompareGameTime(((char*) &gm_GameTime), he_ActionSlots[i].due_time) > 0 &&
				he_ActionSlots[i].kind < 0xa7) {
				he_CancelInvalidBuildingAction(&he_ActionSlots[i]);
				(*(void (*(*) [1])(unsigned char*)) he_EventDispatchHandlers)[he_ActionSlots[i].kind](
					&he_ActionSlots[i].kind
				);
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x0052d410 */
/* ADDRESS: GOLDDE 0x0053edf0 */
void he_RunQueuedActions(void)
{
	int i;
	unsigned char* action;

	for (i = 0; i <= he_MaxActiveEventIndex && i < 0x100; i++) {
		action = he_ActiveActions[i];
		if (action != 0 && *action < 0xa7) {
			he_CancelInvalidBuildingAction(action);
			(*(void (*(*) [1])(unsigned char*)) he_EventDispatchHandlers)[*action](action);
		}
	}
}

/* ADDRESS: GOLDDETL 0x0052d460 */
/* ADDRESS: GOLDDE 0x0053ee40 */
void he_DispatchFlaggedEvents(void)
{
	int i;
	unsigned char* p;

	for (i = 0; i <= he_LastEventSlot && i < 0x400; i++) {
		p = &he_ActionSlots[i].kind;
		if (*p != 0 && (p[0x78] & 0x10) != 0 && *p < 0xa7) {
			he_CancelInvalidBuildingAction(p);
			(*(void (*(*) [1])(unsigned char*)) he_EventDispatchHandlers)[*p](p);
		}
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void he_AddEventDeal(int id, int owner, char* name, int amount, void* pos)
{
	int i;
	EVENT_DEAL* t;

	for (i = 0; i < 256; i++) {
		if (he_EventDeals[i].id == 0) {
			break;
		}
	}
	if (i < 256) {
		t = &he_EventDeals[i];
		t->id = id;
		t->owner = owner;
		t->amount = amount;
		t->has_amount = 1;
		t->state = 2;
		strncpy(t->name, name, 0x7f);
		t->pos = *(Pos14*) pos;
	}
}

#endif
/* ADDRESS: GOLD 0x0053f100 */
/* ADDRESS: GOLDTL 0x00546ed0 */
/* ADDRESS: GOLDDETL 0x0052d4c0 */
/* ADDRESS: GOLDDE 0x0053eea0 */
void he_TickEventDeals(void)
{
	int p;
	for (p = DEALS_FIRST; p < DEALS_END; p += 0xa4) {
		if (--*(char*) p == 0) {
			*(int*) (p - 4) = 0;
		}
	}
}

/* ADDRESS: GOLDDETL 0x0052d4e0 */
/* ADDRESS: GOLDDE 0x0053eec0 */
HE_AP_EVENT* he_RegisterApEvent(int a, char* name, int b, int c)
{
	int i;
	HE_AP_EVENT* r;

	for (i = 0; i < 256; i++) {
		if (he_ApEvents[i].health_delta == 0 && he_ApEvents[i].currency_delta == 0 && he_ApEvents[i].name[0] == 0) {
			break;
		}
	}
	if (i >= 256) {
		ReportMessage("he_RegisterApEvent(): Too many ApEvents...");
		return 0;
	}
	r = &he_ApEvents[i];
	r->subject_slot_index = a;
	r->health_delta = b;
	r->currency_delta = c;
	r->lifetime = 2;
	strncpy(r->name, name, 0x3f);
	return r;
}

/* ADDRESS: GOLD 0x0053f1b0 */
/* ADDRESS: GOLDTL 0x00546f80 */
/* ADDRESS: GOLDDETL 0x0052d570 */
/* ADDRESS: GOLDDE 0x0053ef50 */
void he_TickApEvents(void)
{
	int a;
	signed char* p;

	for (a = (int) ((char*) he_ApEvents); a < (int) ((char*) he_ApEvents) + 0x5000; a += 0x50) {
		p = (signed char*) a;
		*p = (*p - 1);
		if (*p <= 0) {
			*(int*) (a + 8) = 0;
			*(int*) (a + 0xc) = 0;
			*(char*) (a + 0x10) = 0;
		}
	}
}

/* ADDRESS: GOLDDETL 0x0052d5a0 */
/* ADDRESS: GOLDDE 0x0053ef80 */
int he_SumEventValuesForSubject(int k)
{
	int sum;
	int i;

	sum = 0;
	for (i = 0; i < 0x100; i++) {
		if (he_ApEvents[i].health_delta != 0 && he_ApEvents[i].subject_slot_index == k) {
			sum += he_ApEvents[i].health_delta;
		}
	}
	return sum;
}

/* ADDRESS: GOLDDETL 0x0052d5d0 */
/* ADDRESS: GOLDDE 0x0053efb0 */
int he_SumEventCostsForSubject(int k)
{
	int sum;
	int i;

	sum = 0;
	for (i = 0; i < 0x100; i++) {
		if (he_ApEvents[i].currency_delta != 0 && he_ApEvents[i].subject_slot_index == k) {
			sum += he_ApEvents[i].currency_delta;
		}
	}
	return sum;
}

/* ADDRESS: GOLDDETL 0x0052d600 */
/* ADDRESS: GOLDDE 0x0053efe0 */
void he_EnsureAction0x6d(void)
{
	struct ACTION_MSG m;

	if (he_StartHandlungSearch(1, 0, 0x6d) == 0) {
		memset(&m, 0, sizeof(m));
		m.b4 = 0x6d;
		m.fc = -1;
		m.b36 = 2;
		m.f8 = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
		m.pos = (*&gm_GameTime);
		cm_SendCopyEntityData(&m);
	}
}

/* ADDRESS: GOLDDETL 0x0052d690 */
/* ADDRESS: GOLDDE 0x0053f070 */
void he_EnsureAction0x6b(void)
{
	struct ACTION_MSG m;

	if (he_StartHandlungSearch(1, 0, 0x6b) == 0) {
		memset(&m, 0, sizeof(m));
		m.b4 = 0x6b;
		m.fc = -1;
		m.b36 = 2;
		m.f8 = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
		m.pos = (*&gm_GameTime);
		cm_SendCopyEntityData(&m);
	}
}

/* ADDRESS: GOLDDETL 0x0052d720 */
/* ADDRESS: GOLDDE 0x0053f100 */
void he_EnsureAction0x7a(void)
{
	struct ACTION_MSG m;

	if (he_StartHandlungSearch(1, 0, 0x7a) == 0) {
		memset(&m, 0, sizeof(m));
		m.b4 = 0x7a;
		m.fc = -1;
		m.b36 = 2;
		m.f8 = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
		m.pos = (*&gm_GameTime);
		cm_SendCopyEntityData(&m);
	}
}

/* ADDRESS: GOLDDETL 0x0052d7b0 */
/* ADDRESS: GOLDDE 0x0053f190 */
void he_EnsureCityBuilding0x2bActions(void)
{
	struct msg_he_EnsureCityBuilding0x2bActions m;
	BUILDING_RECORD* e;
	HE_ACTION_RECORD* p;
	int found;

	found = 0;
	memset(&m, 0, sizeof(m));
	for (e = gm_StartFilteredEntitySearch(1, 5, 7); e != 0; e = gm_FindNextFilteredEntity()) {
		for (p = he_StartHandlungSearch(1, 0, 0x2b); p != 0; p = he_fn_Handlung()) {
			if (p->f_10 == e->entity_id.s32) {
				found = 1;
				break;
			}
		}
		if (found == 0) {
			m.b4 = 0x2b;
			m.pos = gm_GameTime;
			m.b36 = 2;
			m.f8 = *(int*) (gm_CityEntity + 4);
			m.fc = e->entity_id.s32;
			m.b5c = 0;
			cm_SendCopyEntityData(&m);
		}
	}
}

/* ADDRESS: GOLDDETL 0x0052d890 */
/* ADDRESS: GOLDDE 0x0053f270 */
void he_EnsureCityAction0x86And0xa2(void)
{
	struct msg_he_EnsureCityAction0x86And0xa2 m;

	if (he_StartHandlungSearch(1, 0, 0x86) == 0) {
		memset(&m, 0, sizeof(m));
		m.b4 = 0x86;
		m.f8 = *(int*) (gm_CityEntity + 4);
		m.fc = -1;
		m.b36 = 2;
		m.pos = gm_GameTime;
		cm_SendCopyEntityData(&m);
	}
	if (he_StartHandlungSearch(1, 0, 0xa2) == 0) {
		memset(&m, 0, sizeof(m));
		m.b4 = 0xa2;
		m.f8 = *(int*) (gm_CityEntity + 4);
		m.fc = -1;
		m.b36 = 2;
		m.pos = gm_GameTime;
		cm_SendCopyEntityData(&m);
	}
}

/* ADDRESS: GOLDTL 0x005473a0 */
/* ADDRESS: GOLDDETL 0x0052d990 */
/* ADDRESS: GOLDDE 0x0053f370 */
void he_EnsureAhmAction0x98(void)
{
	BUILDING_RECORD* h;

	for (h = gm_StartFilteredEntitySearch(1, 5, 0x1e); h != 0; h = gm_FindNextFilteredEntity()) {
		AHM_ACTION_0X98_MSG msg;
		char* slot;

		if (he_StartHandlungSearch(2, 0, 0x98, 3, h->entity_id.s32) == 0 &&
			(slot = ahm_GetWorkshopOwner((unsigned char*) h)) != 0) {
			memset(&msg, 0, sizeof(msg));
			msg.type = 0x98;
			msg.seed = *(int*) (slot + 4);
			msg.id = h->entity_id.s32;
			msg.flag = 2;
			msg.pos = gm_GameTime;
			cm_SendCopyEntityData(&msg);
		}
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void he_TriggerCathedralEvent(void)
{
	struct msg_he_TriggerCathedralEvent m;
	BUILDING_RECORD* e;
	HE_ACTION_RECORD* p;

	e = gm_StartFilteredEntitySearch(1, 5, 0xf);
	if (e != 0 && e->slot_index.u16 != 0xffff) {
		for (p = he_StartHandlungSearch(1, 0, 0x22); p != 0; p = he_fn_Handlung()) {
			if (p->f_10 == e->entity_id.s32) {
				return;
			}
		}
		m.b4 = 0x22;
		m.f8 = (&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[e->slot_index.u16])->entity_id;
		m.fc = e->entity_id.s32;
		m.b36 = 2;
		m.b58 = 1;
		cm_SendCopyEntityData(&m);
	}
}

#endif
/* ADDRESS: GOLDDETL 0x0052da50 */
/* ADDRESS: GOLDDE 0x0053f430 */
void he_PruneStammtischSeats(void)
{
	char* e;
	char* w;
	char* u;
	int i;

	for (e = gm_StartFilteredEntitySearch(1, 5, 0x16); e != 0; e = gm_FindNextFilteredEntity()) {
		w = gm_QueryEntities(((BUILDING_RECORD*) e)->object_list_head.s32, 1, 0, 0x120);
		if (w == 0) {
			continue;
		}
		w = gm_QueryEntities(((OBJECT_INSTANCE*) w)->children, 1, 0, 0x12d);
		if (w == 0) {
			continue;
		}
		for (i = 0; i < 4; i++) {
			if (((int*) (w + 0x1c))[i] == -1) {
				continue;
			}
			u = gm_LookupEntityRecordById(((int*) (w + 0x1c))[i]);
			if (u == 0 || u[8] == 0 || u[2] == 0xf) {
				Msg msg;

				msg.tag = 0x6c656176;
				msg.who = ((BUILDING_RECORD*) e)->entity_id.s32;
				msg.id = ((int*) (w + 0x1c))[i];
				cm_SendLogAction("stammtisch supervisor");
				cm_RequestJoinLeaveElection(&msg);
				cm_SendTraceEnd("stammtisch supervisor");
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x0052db20 */
/* ADDRESS: GOLDDE 0x0053f500 */
void he_ClearDunkleEcke(void)
{
	BUILDING_RECORD* e;
	char* w;

	for (e = gm_StartFilteredEntitySearch(1, 5, 0x16); e != 0; e = gm_FindNextFilteredEntity()) {
		w = gm_QueryEntities(e->object_list_head.s32, 1, 0, 0x120);
		if (w == 0) {
			continue;
		}
		w = gm_QueryEntities(((OBJECT_INSTANCE*) w)->children, 1, 0, 0x12c);
		if (w == 0) {
			continue;
		}
		if ((*(int*) &gm_GameTime) - *(int*) (w + 0x28) > 1) {
			Msg_he_ClearDunkleEcke msg;

			msg.tag = 0x636c6572;
			msg.id = e->entity_id.s32;
			msg.a = -1;
			msg.b = -1;
			cm_SendLogAction("clear dunkle ecke");
			cm_RequestElectionOrTrade(&msg);
			cm_SendTraceEnd("clear dunkle ecke");
		}
	}
}

/* ADDRESS: GOLDDETL 0x0052dbd0 */
/* ADDRESS: GOLDDE 0x0053f5b0 */
void gm_ReplenishPersonFunds(void)
{
	int cmd_handle;
	int batch_count;
	int i;
	int limit;
	int funds;

	cmd_handle = -1;
	if ((*(int*) &gm_GameTime) % ((*(int*) &gm_GameTime) / 10 + 1) == 0) {
		limit = (gm_DifficultyLevel * 5 + 20) * 1600;
		batch_count = 0;
		for (i = 0; i < 768; i++) {
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 5) {
				funds = gm_AccumulateTyped2(((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]));
				if (funds < limit) {
					cmd_handle = cm_RequestMoveCredits(
						((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id,
						-1,
						(*(char*) &gm_ActiveTownIndex),
						limit - funds
					);
					batch_count++;
				}
			}
			else if (
				((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 4 ||
				(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 2 &&
				 (*(int*) &gm_GameTime) % 4 == (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id & 3))
			) {
				funds = gm_AccumulateTyped2(((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]));
				if (funds < limit) {
					cmd_handle = cm_RequestMoveCredits(
						((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id,
						-1,
						(*(char*) &gm_ActiveTownIndex),
						limit - funds
					);
					batch_count++;
				}
			}
			if (batch_count >= 32 && cmd_handle != -1) {
				do {
					if (cm_GetCommandStatus(cmd_handle) != 0) {
						break;
					}
					cm_StepCommandQueue();
				} while (1);
				cmd_handle = -1;
				batch_count = 0;
			}
		}
	}
}

#if !defined(REBREW_GOLD)
#define lpGebaeudeINST (*(char**) &lpGebaeudeINST)
#endif
#define lpGebaeudePROT (*(u8**) &lpGebaeudePROT)
/* ADDRESS: GOLDTL 0x00547770 */
/* ADDRESS: GOLD 0x0053f910 */
/* ADDRESS: GOLDDETL 0x0052dcd0 */
/* ADDRESS: GOLDDE 0x0053f6b0 */
void ai_SpawnRoundImmigrants(void)
{
	int stadt_zaehler[33];
	int typ_zaehler[33];
	float schwelle;
	int fremd_typ7 = 0;
	int stadt_typ7_frei = 0;
	int fremd_zaehler = 0;
	int runden_slot;
	int zahl;
	int schwierigkeit;
	int i_loop;
	int scan_i;
	int befehl_id;
	int stufe;
	int kredit_betrag;
	int* ergebnis;
	u8* gebaeude_rec;
	u8* proto_eintrag;
	u2 besitzer_id;

	schwierigkeit = gm_DifficultyLevel;
	schwierigkeit = (4 < schwierigkeit ? 4 : schwierigkeit) > 0 ? (4 < schwierigkeit ? 4 : schwierigkeit) : 0;
	zahl = (*(int*) &gm_GameTime) / 4 + 1;
	schwelle = (float) zahl / ((float) zahl + ai_ImmigrationDelayByDifficulty[schwierigkeit]);
	gm_ReplenishPersonFunds();
	memset(typ_zaehler, 0, 0x84);
	memset(stadt_zaehler, 0, 0x84);
	gebaeude_rec = (u8*) lpGebaeudeINST;
	for (i_loop = 0; i_loop < 0x100; i_loop++, gebaeude_rec += REC_SIZE) {
		if (*gebaeude_rec != 0) {
			proto_eintrag = (u8*) &((BuildingProtoEntry*) lpGebaeudePROT)[*gebaeude_rec];
			if (*proto_eintrag < 0x21) {
				typ_zaehler[*proto_eintrag]++;
				besitzer_id = *(u2*) (gebaeude_rec + 0x27);
				if ((besitzer_id == 0xffff) || (besitzer_id == *(u2*) gm_CityEntity)) {
					stadt_zaehler[*proto_eintrag]++;
				}
				else if (*proto_eintrag == 7) {
					if (gm_EntityIdField[besitzer_id * 0x21c + 8] == 0) {
						stadt_typ7_frei++;
					}
					else {
						fremd_zaehler++;
					}
				}
			}
		}
	}
	runden_slot = (*(int*) &gm_GameTime) % 5;
	fremd_typ7 = fremd_zaehler;
	if (runden_slot == 1) {
		int zahl;
		int zahl_b;
		int zahl_c;
		int knappe_maske;
		int leer_maske;
		int kommando_wahl;
		int los_index;

		zahl = typ_zaehler[4] - stadt_zaehler[4];
		zahl_c = typ_zaehler[16] - stadt_zaehler[16];
		zahl_b = typ_zaehler[19] - stadt_zaehler[19];
		knappe_maske = 0;
		kommando_wahl = 0;
		leer_maske = 0;
		if (zahl < 3) {
			knappe_maske |= 1;
		}
		if (zahl == 0) {
			leer_maske |= 1;
		}
		if (zahl_b < 3) {
			knappe_maske |= 2;
		}
		if (zahl_b == 0) {
			leer_maske |= 2;
		}
		if (zahl_c < 3) {
			knappe_maske |= 4;
		}
		if (zahl_c == 0) {
			leer_maske |= 4;
		}
		if (leer_maske != 0) {
			los_index = (u2) gm_RandomMod(3);
			i_loop = 3;
			while (i_loop != 0) {
				if ((knappe_maske & (1 << los_index)) != 0) {
					knappe_maske = 1 << los_index;
					kommando_wahl = knappe_maske;
					break;
				}
				i_loop--;
				los_index = ((los_index + 1) % 3);
			}
		}
		else {
			if (gm_RandomFloat01() > schwelle) {
				return;
			}
			if ((zahl + zahl_c > zahl_b * 2) && ((knappe_maske & 2) != 0)) {
				kommando_wahl = 2;
			}
			else if (zahl + zahl_c < zahl_b * 2) {
				if (zahl < zahl_c) {
					if ((knappe_maske & 1) != 0) {
						kommando_wahl = 1;
					}
				}
				else if ((knappe_maske & 4) != 0) {
					kommando_wahl = 4;
				}
			}
			else {
				kommando_wahl = 1 << gm_RandomMod(3);
			}
		}
		if ((knappe_maske & kommando_wahl) != 0) {
			if (kommando_wahl == 1) {
				if (typ_zaehler[4] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0xb) * 2;
					stufe = 6;
				}
				else {
					FIND_BUILDING(4);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(0xb, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if (kommando_wahl == 2) {
				if (typ_zaehler[19] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x2c) * 2;
					stufe = 0x39;
				}
				else {
					FIND_BUILDING(0x13);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(0xa, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else {
				stufe = 0x2d;
				kredit_betrag = gm_GetTypeProductValue(0x27) * 2;
			}
			befehl_id = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, stufe, 0, 0);
			if (befehl_id != -1) {
				while (1) {
					if (cm_GetCommandStatus(befehl_id) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(befehl_id) == 1) {
				int two = 2;
				ergebnis = (int*) cm_GetCommandResult(befehl_id);
				cm_RequestMoveCredits(ergebnis[1], -1, gm_ActiveTownIndex, kredit_betrag);
				cm_BeginPacketFieldDelta((char*) ergebnis, ergebnis[1]);
				cm_AppendPacketFieldDelta(1, 1, 0xd, (char*) &two);
				cm_RequestChangeAttribute();
			}
		}
		return;
	}
	if (runden_slot == 2) {
		float anteil_18;
		float anteil_21;
		float anteil_20;
		float anteil_14;
		int knappe_maske;
		int leer_maske;
		int los_index;
		int i_loop;
		int scan_i;
		int befehl_id;
		int stufe;
		int kredit_betrag;
		int* ergebnis;
		u8* gebaeude_rec;
		u8* proto_eintrag;
		u2 besitzer_id;

		anteil_18 = typ_zaehler[18] > 0 ? (float) stadt_zaehler[18] / (float) typ_zaehler[18] : 0.0f;
		anteil_21 = typ_zaehler[21] > 0 ? (float) stadt_zaehler[21] / (float) typ_zaehler[21] : 0.0f;
		anteil_20 = typ_zaehler[20] > 0 ? (float) stadt_zaehler[20] / (float) typ_zaehler[20] : 0.0f;
		anteil_14 = typ_zaehler[14] > 0 ? (float) stadt_zaehler[14] / (float) typ_zaehler[14] : 0.0f;
		knappe_maske = 0;
		leer_maske = 0;
		if ((typ_zaehler[18] < 3) || (anteil_18 >= 0.5f)) {
			knappe_maske |= 1;
			if (typ_zaehler[18] == 0) {
				leer_maske |= 1;
			}
		}
		if ((typ_zaehler[21] < 3) || (anteil_21 >= 0.5f)) {
			knappe_maske |= 2;
			if (typ_zaehler[21] == 0) {
				leer_maske |= 2;
			}
		}
		if ((typ_zaehler[20] < 3) || (anteil_20 >= 0.5f)) {
			knappe_maske |= 4;
			if (typ_zaehler[20] == 0) {
				leer_maske |= 4;
			}
		}
		if ((typ_zaehler[14] < 3) || (anteil_14 >= 0.5f)) {
			knappe_maske |= 8;
			if (typ_zaehler[14] == 0) {
				leer_maske |= 8;
			}
		}
		if (leer_maske != 0) {
			knappe_maske = leer_maske;
		}
		else {
			if (gm_RandomFloat01() > schwelle) {
				return;
			}
			los_index = (u2) gm_RandomMod(4);
			i_loop = 4;
			while (i_loop != 0) {
				if ((knappe_maske & (1 << los_index)) != 0) {
					knappe_maske = 1 << los_index;
					break;
				}
				i_loop--;
				los_index = ((los_index + 1) % 4);
			}
		}
		for (scan_i = 0; scan_i < 4; scan_i++) {
			if (knappe_maske == 0) {
				break;
			}
			if ((knappe_maske & (1 << scan_i)) == 1) {
				if (typ_zaehler[18] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x29) * 2;
					stufe = gm_GetRangeStatId(1, 1);
				}
				else {
					FIND_BUILDING(0x12);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(1, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 2) {
				if (typ_zaehler[21] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x32) * 2;
					stufe = gm_GetRangeStatId(3, 1);
				}
				else {
					FIND_BUILDING(0x15);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(3, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 4) {
				if (typ_zaehler[20] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x2f) * 2;
					stufe = gm_GetRangeStatId(2, 1);
				}
				else {
					FIND_BUILDING(0x14);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(2, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 8) {
				if (typ_zaehler[14] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x21) * 2;
					stufe = gm_GetRangeStatId(5, 1);
				}
				else {
					FIND_BUILDING(0xe);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(5, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else {
				continue;
			}
			befehl_id = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, stufe, 0, gm_RandomMod(2));
			if (befehl_id != -1) {
				while (1) {
					if (cm_GetCommandStatus(befehl_id) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(befehl_id) == 1) {
				int two = 2;
				ergebnis = (int*) cm_GetCommandResult(befehl_id);
				cm_RequestMoveCredits(ergebnis[1], -1, gm_ActiveTownIndex, kredit_betrag);
				cm_BeginPacketFieldDelta((char*) ergebnis, ergebnis[1]);
				cm_AppendPacketFieldDelta(1, 1, 0xd, (char*) &two);
				cm_RequestChangeAttribute();
			}
		}
		return;
	}
	if (runden_slot == 3) {
		float anteil_18;
		float anteil_21;
		int knappe_maske;
		int leer_maske;
		int los_index;
		int i_loop;
		int scan_i;
		int befehl_id;
		int stufe;
		int kredit_betrag;
		int* ergebnis;
		u8* gebaeude_rec;
		u8* proto_eintrag;
		u2 besitzer_id;

		anteil_18 = typ_zaehler[8] > 0 ? (float) stadt_zaehler[8] / (float) typ_zaehler[8] : 0.0f;
		anteil_21 = typ_zaehler[22] > 0 ? (float) stadt_zaehler[22] / (float) typ_zaehler[22] : 0.0f;
		knappe_maske = 0;
		leer_maske = 0;
		if ((typ_zaehler[8] < 3) || (anteil_18 >= 0.5f)) {
			knappe_maske |= 1;
			if (typ_zaehler[8] == 0) {
				leer_maske |= 1;
			}
		}
		if ((typ_zaehler[22] < 3) || (anteil_21 >= 0.5f)) {
			knappe_maske |= 2;
			if (typ_zaehler[22] == 0) {
				leer_maske |= 2;
			}
		}
		if (leer_maske != 0) {
			knappe_maske = leer_maske;
		}
		else {
			if (gm_RandomFloat01() > schwelle) {
				return;
			}
			los_index = (u2) gm_RandomMod(2);
			i_loop = 2;
			while (i_loop != 0) {
				if ((knappe_maske & (1 << los_index)) != 0) {
					knappe_maske = 1 << los_index;
					break;
				}
				i_loop--;
				los_index = ((los_index + 1) % 2);
			}
		}
		for (scan_i = 0; scan_i < 2; scan_i++) {
			if (knappe_maske == 0) {
				break;
			}
			if ((knappe_maske & (1 << scan_i)) == 1) {
				if (typ_zaehler[8] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x17) * 2;
					stufe = gm_GetRangeStatId(6, 1);
				}
				else {
					FIND_BUILDING(8);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(6, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 2) {
				if (typ_zaehler[22] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x35) * 2;
					stufe = gm_GetRangeStatId(4, 1);
				}
				else {
					FIND_BUILDING(0x16);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(4, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else {
				continue;
			}
			befehl_id = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, stufe, 0, gm_RandomMod(2));
			if (befehl_id != -1) {
				while (1) {
					if (cm_GetCommandStatus(befehl_id) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(befehl_id) == 1) {
				int two = 2;
				ergebnis = (int*) cm_GetCommandResult(befehl_id);
				cm_RequestMoveCredits(ergebnis[1], -1, gm_ActiveTownIndex, kredit_betrag);
				cm_BeginPacketFieldDelta((char*) ergebnis, ergebnis[1]);
				cm_AppendPacketFieldDelta(1, 1, 0xd, (char*) &two);
				cm_RequestChangeAttribute();
			}
		}
		return;
	}
	if (runden_slot == 0) {
		float anteil_18;
		float anteil_21;
		int knappe_maske;
		int leer_maske;
		int los_index;
		int vorrat;

		anteil_18 = typ_zaehler[9] > 0 ? (float) stadt_zaehler[9] / (float) typ_zaehler[9] : 0.0f;
		anteil_21 = typ_zaehler[5] > 0 ? (float) stadt_zaehler[5] / (float) typ_zaehler[5] : 0.0f;
		knappe_maske = 0;
		leer_maske = 0;
		vorrat = gm_RandomMod(2);
		if ((typ_zaehler[9] < 2) || (anteil_18 >= 0.5f)) {
			knappe_maske |= 1;
			if (typ_zaehler[9] == 0) {
				leer_maske |= 1;
			}
		}
		if ((typ_zaehler[7] < 2) || ((typ_zaehler[7] < 3) && ((stadt_typ7_frei == 0) || (fremd_typ7 == 0)))) {
			knappe_maske |= 2;
			if (typ_zaehler[7] == 0) {
				leer_maske |= 2;
			}
		}
		if ((typ_zaehler[5] < 2) || (anteil_21 >= 0.5f)) {
			knappe_maske |= 4;
			if (typ_zaehler[5] == 0) {
				leer_maske |= 4;
			}
		}
		if (leer_maske != 0) {
			knappe_maske = leer_maske;
		}
		else {
			if (gm_RandomFloat01() > schwelle) {
				return;
			}
			los_index = (u2) gm_RandomMod(3);
			i_loop = 3;
			do {
				if ((knappe_maske & (1 << los_index)) != 0) {
					break;
				}
				i_loop--;
				los_index = ((los_index + 1) % 3);
			} while (i_loop != 0);
		}
		for (scan_i = 0; scan_i < 3; scan_i++) {
			if (knappe_maske == 0) {
				break;
			}
			if ((knappe_maske & (1 << scan_i)) == 1) {
				if (typ_zaehler[9] < 2) {
					kredit_betrag = gm_GetTypeProductValue(0x1a) * 2;
					stufe = gm_GetRangeStatId(8, 1);
				}
				else {
					FIND_BUILDING(9);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(8, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 2) {
				if (stadt_typ7_frei < fremd_typ7) {
					vorrat = 0;
				}
				else if (stadt_typ7_frei > fremd_typ7) {
					vorrat = 1;
				}
				gebaeude_rec = (u8*) lpGebaeudeINST;
				for (scan_i = 0; scan_i < 0x100; scan_i++, gebaeude_rec += REC_SIZE) {
					if (*gebaeude_rec != 0) {
						proto_eintrag = (u8*) &((BuildingProtoEntry*) lpGebaeudePROT)[*gebaeude_rec];
						if (*proto_eintrag == 7) {
							besitzer_id = *(u2*) (gebaeude_rec + 0x27);
							if ((besitzer_id == 0xffff) || (besitzer_id == *(u2*) gm_CityEntity)) {
								kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
								stufe =
									gm_GetRangeStatId(7, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
								break;
							}
						}
					}
				}
				if (scan_i >= 0x100) {
					if (typ_zaehler[7] < 2) {
						kredit_betrag = gm_GetTypeProductValue(0x14) * 2;
						stufe = gm_GetRangeStatId(7, 1);
					}
					else {
						kredit_betrag = gm_GetTypeProductValue(0x15) * 2;
						stufe = gm_GetRangeStatId(7, 3);
					}
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 4) {
				if (typ_zaehler[5] < 1) {
					kredit_betrag = gm_GetTypeProductValue(0xe) * 2;
					stufe = gm_GetRangeStatId(9, 1);
				}
				else {
					FIND_BUILDING(5);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(9, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else {
				continue;
			}
			befehl_id = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, stufe, 0, gm_RandomMod(2));
			if (befehl_id != -1) {
				while (1) {
					if (cm_GetCommandStatus(befehl_id) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(befehl_id) == 1) {
				int two = 2;
				ergebnis = (int*) cm_GetCommandResult(befehl_id);
				cm_RequestMoveCredits(ergebnis[1], -1, gm_ActiveTownIndex, kredit_betrag);
				cm_BeginPacketFieldDelta((char*) ergebnis, ergebnis[1]);
				cm_AppendPacketFieldDelta(1, 1, 0xd, (char*) &two);
				cm_AppendPacketFieldDelta(1, 1, 0xc, (char*) &vorrat);
				cm_RequestChangeAttribute();
			}
		}
		return;
	}
	if (runden_slot == 4) {
		float anteil_18;
		float anteil_21;
		float anteil_20;
		int knappe_maske;
		int leer_maske;
		int los_index;

		anteil_18 = typ_zaehler[32] > 0 ? (float) stadt_zaehler[32] / (float) typ_zaehler[32] : 0.0f;
		anteil_21 = typ_zaehler[31] > 0 ? (float) stadt_zaehler[31] / (float) typ_zaehler[31] : 0.0f;
		anteil_20 = typ_zaehler[29] > 0 ? (float) stadt_zaehler[29] / (float) typ_zaehler[29] : 0.0f;
		knappe_maske = 0;
		leer_maske = 0;
		if ((typ_zaehler[32] < 3) || (anteil_18 >= 0.5f)) {
			knappe_maske |= 1;
			if (typ_zaehler[32] == 0) {
				leer_maske |= 1;
			}
		}
		if ((typ_zaehler[31] < 3) || (anteil_21 >= 0.5f)) {
			knappe_maske |= 2;
			if (typ_zaehler[31] == 0) {
				leer_maske |= 2;
			}
		}
		if ((typ_zaehler[29] < 3) || (anteil_20 >= 0.5f)) {
			knappe_maske |= 4;
			if (typ_zaehler[29] == 0) {
				leer_maske |= 4;
			}
		}
		if (leer_maske != 0) {
			knappe_maske = leer_maske;
		}
		else {
			if (gm_RandomFloat01() > schwelle) {
				return;
			}
			los_index = (u2) gm_RandomMod(3);
			i_loop = 3;
			do {
				if ((knappe_maske & (1 << los_index)) != 0) {
					knappe_maske = 1 << los_index;
					break;
				}
				i_loop--;
				los_index = ((los_index + 1) % 3);
			} while (i_loop != 0);
		}
		for (scan_i = 0; scan_i < 3; scan_i++) {
			if (knappe_maske == 0) {
				break;
			}
			los_index = 0;
			if ((knappe_maske & (1 << scan_i)) == 1) {
				los_index = (u2) gm_RandomMod(2);
				if (typ_zaehler[32] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x51) * 2;
					stufe = gm_GetRangeStatId(0xf, 1);
				}
				else {
					FIND_BUILDING(0x20);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(0xf, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 2) {
				if (typ_zaehler[31] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x4e) * 2;
					stufe = gm_GetRangeStatId(0xe, 1);
				}
				else {
					FIND_BUILDING(0x1f);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(0xe, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 4) {
				if (typ_zaehler[29] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x48) * 2;
					stufe = gm_GetRangeStatId(0xd, 1);
				}
				else {
					FIND_BUILDING(0x1d);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(0xd, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else {
				continue;
			}
			befehl_id = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, stufe, 0, los_index);
			if (befehl_id != -1) {
				while (1) {
					if (cm_GetCommandStatus(befehl_id) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(befehl_id) == 1) {
				int two = 2;
				ergebnis = (int*) cm_GetCommandResult(befehl_id);
				cm_RequestMoveCredits(ergebnis[1], -1, gm_ActiveTownIndex, kredit_betrag);
				cm_BeginPacketFieldDelta((char*) ergebnis, ergebnis[1]);
				cm_AppendPacketFieldDelta(1, 1, 0xd, (char*) &two);
				cm_RequestChangeAttribute();
			}
		}
		return;
	}
	return;
}
#undef lpGebaeudePROT
#if !defined(REBREW_GOLD)
#undef lpGebaeudeINST
#endif

/* ADDRESS: GOLDDETL 0x0052f2b0 */
/* ADDRESS: GOLDDE 0x00540c90 */
void he_TriggerLeaseOffer(void)
{
	char* cand[3];
	GM_LAW_ENTRY info;
	struct msg_he_TriggerLeaseOffer m;
	char* a;
	char* b;
	char* c;
	char* pick;
	int n;
	int amount;
	int idx;

	if (gm_GameTime.a < 8) {
		return;
	}
	if (((unsigned short (*)(int)) gm_RandomMod)(4) != 0) {
		return;
	}
	if (he_StartHandlungSearch(1, 0, 0x67) != 0) {
		return;
	}
	a = gm_StartFilteredEntitySearch(1, 0, 0x20);
	b = gm_StartFilteredEntitySearch(1, 0, 0x1e);
	c = gm_StartFilteredEntitySearch(1, 0, 0x1f);
	n = 0;
	if (a != 0 && ((BUILDING_RECORD*) a)->slot_index.s16 == *(short*) gm_CityEntity) {
		cand[n++] = a;
	}
	if (b != 0 && ((BUILDING_RECORD*) b)->slot_index.s16 == *(short*) gm_CityEntity) {
		cand[n++] = b;
	}
	if (c != 0 && ((BUILDING_RECORD*) c)->slot_index.s16 == *(short*) gm_CityEntity) {
		cand[n++] = c;
	}
	if (n == 0) {
		return;
	}
	idx = ((unsigned short (*)(int)) gm_RandomMod)(n);
	gm_GetLawEntry(7, &info);
	pick = cand[idx];
	amount = (int) ((*(int*) (pick + 0x65) + *(int*) (pick + 0x69)) * (((5 - info.value) * 0.1f + 0.7f) * 0.5f));
	m.kind = 0x67;
	m.when = gm_GameTime;
	m.player = *(int*) (gm_CityEntity + 4);
	m.target = *(int*) (pick + 1);
	m.who = *(int*) (pick + 1);
	m.amount = *(int*) (pick + 0x69) + amount;
	if (m.amount <= 0) {
		n = gm_CalculateGebaeudeValue(pick, 0x64);
		m.amount = (int) ((gm_RandomFloat01() + 1.0f) * n);
	}
	m.mode = 2;
	cm_SendCopyEntityData(&m);
}

/* ADDRESS: GOLDDETL 0x0052f460 */
/* ADDRESS: GOLDDE 0x00540e40 */
void gm_RolloverBuilding0x16Stats(void)
{
	short zero2;
	int zero4;
	BUILDING_RECORD* e;
	unsigned char t;
	unsigned short house;

	e = gm_StartFilteredEntitySearch(1, 5, 0x16);
	while (e != 0) {
		house = e->slot_index.u16;
		if (house != 0xffff && (e->state_flags.c[0] & 1) == 0) {
			zero4 = 0;
			zero2 = 0;
			t = (&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[house])->entity_type;
			if ((t == 6 || t == 7) && e->f_69.s16 > 0) {
				if ((double) *(short*) (((char*) e) + 0x6b) / e->f_69.s16 < 0.5) {
					char text[0x200];

					io_FormatTextBuffer(text, 0x18a1, e, e->f_69.s16, e->f_65.s32);
					((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)(
						(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[e->slot_index.u16])->entity_id,
						-1,
						text,
						0,
						0x5fc,
						e->entity_id.s32,
						-1,
						0,
						"_NACHRICHTEN_HS_82"
					);
				}
				else {
					char text2[0x200];

					io_FormatTextBuffer(text2, 0x18a2, e, e->f_69.s16, e->f_65.s32);
					((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)(
						(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[e->slot_index.u16])->entity_id,
						-1,
						text2,
						0,
						0x5fc,
						e->entity_id.s32,
						-1,
						0,
						str_empty
					);
				}
			}
			cm_BeginPacketFieldDelta((char*) e, e->entity_id.s32);
			((void (*)(int, int, int, void*))
				 cm_AppendPacketFieldDelta)(4, 1, ((char*) e) - cm_PacketDeltaBase + 0x6d, ((char*) e) + 0x65);
			((void (*)(int, int, int, void*))
				 cm_AppendPacketFieldDelta)(4, 1, ((char*) e) - cm_PacketDeltaBase + 0x65, &zero4);
			((void (*)(int, int, int, void*))
				 cm_AppendPacketFieldDelta)(2, 1, ((char*) e) - cm_PacketDeltaBase + 0x6b, &zero2);
			((void (*)(int, int, int, void*))
				 cm_AppendPacketFieldDelta)(2, 1, ((char*) e) - cm_PacketDeltaBase + 0x69, &zero2);
			cm_RequestChangeAttribute();
		}
		e = gm_FindNextFilteredEntity();
	}
}

/* ADDRESS: GOLD 0x00541240 */
/* ADDRESS: GOLDTL 0x005490a0 */
/* ADDRESS: GOLDDETL 0x0052f600 */
/* ADDRESS: GOLDDE 0x00540fe0 */
void he_RunDailyActionMaintenance(void)
{
	he_EnsureCityBuilding0x2bActions();
	he_EnsureCityAction0x86And0xa2();
	he_TriggerLeaseOffer();
	he_ClearDunkleEcke();
	he_PruneStammtischSeats();
	gm_RolloverBuilding0x16Stats();
	he_EnsureAhmAction0x98();
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x005490d0 */
void gm_RunRoundPostActionsNoop(void)
{
}

#endif
/* ADDRESS: GOLDDETL 0x0052f630 */
/* ADDRESS: GOLD 0x00541270 */
/* ADDRESS: GOLDDE 0x00541010 */
void he_PostSimPersonal(void)
{
	char msg[0xf8];

	msg[4] = 0x3a;
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	msg[0x36] = 1;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
	cm_SendCopyEntityData(msg);
}

/* ADDRESS: GOLDDETL 0x0052f680 */
/* ADDRESS: GOLDDE 0x00541060 */
void he_RestartMarktSupervisor(void)
{
	struct msg_he_RestartMarktSupervisor m;
	char* p;

	p = he_StartHandlungSearch(1, 0, 0x3b);
	if (p != 0) {
		he_FreeAction(p);
	}
	m.b4 = 0x3b;
	m.fc = -1;
	m.b36 = 1;
	m.f8 = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
	m.pos = gm_GameTime;
	cm_SendCopyEntityData(&m);
}

/* ADDRESS: GOLDDETL 0x0052f710 */
/* ADDRESS: GOLDDE 0x005410f0 */
void he_ClearActivePlayerActions(void)
{
	struct msg_he_ClearActivePlayerActions m;
	char* p;

	p = he_StartHandlungSearch(1, 0, 0x73);
	if (p != 0) {
		he_FreeAction(p);
	}
	m.b4 = 0x73;
	m.f8 = *(int*) (gm_CityEntity + 4);
	m.fc = -1;
	m.b36 = 1;
	m.pos = gm_GameTime;
	cm_SendCopyEntityData(&m);
}

/* ADDRESS: GOLDDETL 0x0052f790 */
/* ADDRESS: GOLDDE 0x00541170 */
void he_RestartAction0xa6(void)
{
	struct msg_he_RestartAction0xa6 req_msg;
	char* existing;

	existing = he_StartHandlungSearch(1, 0, 0xa6);
	if (existing != 0) {
		he_FreeAction(existing);
	}
	req_msg.b4 = 0xa6;
	req_msg.fc = -1;
	req_msg.b36 = 1;
	req_msg.f8 = (&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])->entity_id;
	req_msg.pos = gm_GameTime;
	cm_SendCopyEntityData(&req_msg);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x005492d0 */
void he_LeaveActionStateUnchanged(void)
{
}

#endif
/* ADDRESS: GOLDDETL 0x0052f820 */
/* ADDRESS: GOLDDE 0x00541200 */
void he_AbortActionIfFlag2(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
	if (e[0x78] & 2) {
		((void (*)(int, char*)) cm_SendSetHE)(-1, e);
	}
}

/* ADDRESS: GOLD 0x005414b0 */
/* ADDRESS: GOLDTL 0x00549330 */
/* ADDRESS: GOLDDETL 0x0052f870 */
/* ADDRESS: GOLDDE 0x00541250 */
void he_SetActionSubject(char* p, int slotId)
{
	((HE_ACTION_RECORD*) p)->house = slotId;
	if (slotId != 0xffff) {
		((HE_ACTION_RECORD*) p)->owner = *(int*) (gm_EntityIdField + slotId * 540);
		return;
	}
	((HE_ACTION_RECORD*) p)->owner = -1;
}
