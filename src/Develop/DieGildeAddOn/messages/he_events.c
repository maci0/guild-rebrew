/* clang-format off */
#define d2_HandleTalentLevelDialog d2_HandleTalentLevelDialog_in_header
#define he_RunDuellChallenge he_RunDuellChallenge_in_header
#define he_StartPamphlet he_StartPamphlet_in_header
#include "Develop/DieGildeAddOn/game/ch_action.h"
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
#include "Develop/DieGildeAddOn/game/game_matrices.h"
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
#undef d2_HandleTalentLevelDialog
#undef he_RunDuellChallenge
#undef he_StartPamphlet
/* clang-format on */

#if defined(REBREW_GOLD)
#define INVITATION_ACCEPT_ACTION 0
#endif

#if !defined(REBREW_GOLD)
#define INVITATION_ACCEPT_ACTION 2
#endif
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define COURTSHIP_COMPLETED_STEPS_OFFSET 0xb8
#define COURTSHIP_REQUIRED_STEPS_OFFSET 0xb9
#define ADDR_6A5AD8 ((int) "Razzia")
#define ADDR_7F4E0C ((int) gm_EntitySlotTable + 0x16c)
#define ADDR_85A20C ((int) gm_EntitySlotTable + 0x6556c)

#if defined(REBREW_GOLD)
#define DUELL_ACCEPT_BUTTON 0
#define DUELL_WINDOW_WIDTH (*(short*) (d2_CurrentWindow + 8))
#endif

#if !defined(REBREW_GOLD)
#define DUELL_ACCEPT_BUTTON 2
#define DUELL_WINDOW_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#endif

#if defined(REBREW_GOLD)
#define PROMPT_ACCEPT_ACTION 0
#endif

#if !defined(REBREW_GOLD)
#define PROMPT_ACCEPT_ACTION 2
#endif

#if defined(REBREW_GOLD)
#define EXAM_ACCEPT_BUTTON 0
#endif

#if !defined(REBREW_GOLD)
#define EXAM_ACCEPT_BUTTON 2
#define HE_ACTION_he_AllocTalentBoost HE_ACTION
#define TB_SHADE_TABLE ((int) gm_EntitySlotTable + 0x80)
#define TB_SHADE_LIMIT ((int) &flt_252_0)
#endif
#define ADDR_7F4C00 ((int) &gm_GameTime)
#define ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#define ADDR_7F4CA2 ((int) (gm_EntitySlotTable + 2))
#define ADDR_7F4CA4 ((int) (gm_EntitySlotTable + 4))
#define ADDR_7F4CA8 ((int) (gm_EntitySlotTable + 8))
#define ADDR_7F4E05 ((int) (gm_EntitySlotTable + 0x165))

#if defined(REBREW_GOLD)
#define SCHUTZGELD_ACCEPT_ACTION 0
#endif

#if !defined(REBREW_GOLD)
#define SCHUTZGELD_ACCEPT_ACTION 2
#endif
#define SCHUTZGELD_SLOT_KIND ((unsigned long) &gm_SlotTableKindView)
#define SCHUTZGELD_SLOT_CLASS (SCHUTZGELD_SLOT_KIND + 0x12e)
#define SCHUTZGELD_SLOT_CHANCE (SCHUTZGELD_SLOT_KIND + 0x112)
#define SCHUTZGELD_OWNER_FIELD ((unsigned long) &gm_EntityIdField)
#define ADDR_6A5C7C ((int) "Patrol")
#define MAXV(a, b) (((a) > (b)) ? (a) : (b))
#define MINV(a, b) (((a) < (b)) ? (a) : (b))

#if defined(REBREW_GOLD)
#define TALENT_DLG_CLOSE_ACTION 0
#endif

#if !defined(REBREW_GOLD)
#define TALENT_DLG_CLOSE_ACTION 2
#endif
#define CITY_EVENT_SLOT_008 ((int) gm_EntitySlotTable + 0x8)
#define CITY_EVENT_SLOT_16C ((int) gm_EntitySlotTable + 0x16c)
#define CITY_EVENT_SLOT_170 ((int) gm_EntitySlotTable + 0x170)
#define COPY_UI(q) *(UIPos*) ((q) + 0x52) = *(UIPos*) ((char*) gm_GameTime)
#define MIN(a, b) ((a) < (b) ? (a) : (b))

#if defined(REBREW_GOLD)
#define SENS_MODEL_OFS 0x10
#define SENS_FLAG0_OFS 0x211
#define SENS_FLAG0_AND 0xfd
#define SENS_FLAG1_OFS 0x212
#define SENS_FLAG1_OR 0xc
#define SENS_FLAG2_OFS 0x213
#define SENS_FLAG2_AND 0xfb
#endif

#if !defined(REBREW_GOLD)
#define SENS_MODEL_OFS 0x318
#define SENS_FLAG0_OFS 0x214
#define SENS_FLAG0_AND 0x7f
#define SENS_FLAG1_OFS 0x216
#define SENS_FLAG1_OR 3
#define SENS_FLAG2_OFS 0x217
#define SENS_FLAG2_AND 0xfe
#endif

#if defined(REBREW_GOLD)
#define SENSEN_MODEL_READY_OFF 0x10
#endif

#if !defined(REBREW_GOLD)
#define SENSEN_MODEL_READY_OFF 0x318
#endif

#if defined(REBREW_GOLD)
#define he_VIEW_RENDER_OFFSET 0x10
#endif

#if !defined(REBREW_GOLD)
#define he_VIEW_RENDER_OFFSET 0x318
#endif

#if defined(REBREW_GOLDDETL)
#define POLITICIAN_RAIN_EFFECT ((gm_HourlyWeatherSlots.rain_effect))
#define POLITICIAN_SNOW_EFFECT ((gm_HourlyWeatherSlots.snow_effect))
#define POLITICIAN_CHANCE ((0.5f))
#define POLITICIAN_BUILDING_INST ((lpGebaeudeINST))
#define POLITICIAN_BUILDING_PROT ((lpGebaeudePROT))
#define POLITICIAN_GAME_HOUR ((*(int*) ((char*) &gm_GameTime + 0x4)))
#endif

#if !defined(REBREW_GOLDDETL)
#define POLITICIAN_RAIN_EFFECT (gm_HourlyWeatherSlots.rain_effect)
#define POLITICIAN_SNOW_EFFECT (gm_HourlyWeatherSlots.snow_effect)
#define POLITICIAN_CHANCE (0.5f)
#define POLITICIAN_BUILDING_INST (lpGebaeudeINST)
#define POLITICIAN_BUILDING_PROT (lpGebaeudePROT)
#define POLITICIAN_GAME_HOUR (gm_GameTimeHour)
#endif

#if defined(REBREW_GOLD)
#define MEISTER_DLG_ACCEPT_ACTION 0
#endif

#if !defined(REBREW_GOLD)
#define MEISTER_DLG_ACCEPT_ACTION 2
#endif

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
	pos14_7f4c00 stamp;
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
	pos14_7f4c00 pos;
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
} Entity_54f0c0;

/* SIZE 0xb8 */
typedef struct {
	char pad0[0x52];
	pos14_7f4c00 stamp;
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
} Order_54f0c0;

typedef struct {
	int v[6];
} Row_54f4a0;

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
} Stamp_54fd60;

#pragma pack(pop)
/* SIZE 0x8 */
typedef struct {
	unsigned short slot;
	unsigned char type;
	char pad3;
	int id;
} Entity_54fd60;

/* SIZE 0xb8 */
typedef struct {
	char pad0[0x52];
	Stamp_54fd60 stamp;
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
} Order_54fd60;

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

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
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

#if !defined(REBREW_GOLDDETL)
typedef struct {
	int a;
	int b;
	int c;
	short d;
} S14b;

#endif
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
} Player_551f90;

/* SIZE 0x24d */
typedef struct {
	char type;
	char pad1[0x24c];
} Kind_551f90;

#pragma pack(pop)
/* SIZE 0xd4 */
typedef struct {
	char pad0[0x52];
	pos14_7f4c00 stamp;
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
} Order_551f90;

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
} Pos14;

#pragma pack(pop)
/* 0xf8-byte action packet sent through cm_SendCopyEntityData. */
typedef struct Msg553490 {
	int pad0;
	unsigned char type;
	char pad5[3];
	int seed;
	int id;
	char pad10[0x28 - 0x10];
	pos14_7f4c00 pos;
	unsigned char code;
	char pad37[0x58 - 0x37];
	int value;
	char pad5c[0xf8 - 0x5c];
} Msg553490;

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

typedef struct House_554b90 {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	unsigned char level;
	char pad9[0x1b1 - 9];
	unsigned char busy;
	char pad1b2[0x21c - 0x1b2];
} House_554b90;

#pragma pack(push, 1)
/* SIZE 0xe */
typedef struct Pos_554b90 {
	int a;
	int b;
	int c;
	short d;
} Pos_554b90;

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
} Panel;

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

typedef struct BuildingRow557460 {
	unsigned char kind;
	char fields[0x24c];
} BuildingRow557460;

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
} s5_559200;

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
} GebProt_559aa0;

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
	pos14_7f4c00 at;
	unsigned char code;
	char pad37[0x21];
	int owner2;
	int other;
	pos14_7f4c00 due;
	char pad6e[0x8a];
} Msg55a5;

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

ENTITY_SLOT* gm_LookupEntityRecordById(int);
unsigned short gm_RandomMod(int);
int ch_QueuePlayAnimation(char* e, char* name, int param);
char* ch_CreateAction(char*, int, int, int, int);
int evt_FindScriptById(int a);
void evt_RequestScriptExit(int a);
int cm_SendCopyEntityData(ACCIDENT_DEATH_MSG* msg);
void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);
int ch_StartMovement(int a, int b, int c, int d, int e, char* text);
float gm_GetEntityMaxHealth(unsigned short* e);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void he_FreeAction(void);
#endif
void gm_AddTime(void* clock, int arg2, int arg3, int arg4);
extern char str_empty[];

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
void he_FreeAction(char*);
#endif
char* gm_QueryEntities(int, int, int, int, int);
int gm_GetElapsedMinutes(pos14_7f4c00*, pos14_7f4c00*);
void cm_RequestJoinLeaveElection(int*);
void cm_RequestAllocThemaPredigt(int, struct target7);
void cm_RequestMoveCredits(int, int, unsigned char, int);
int ai_SelectThemaPredigt(PredigtEntityRecord*, int);
char* he_StartHandlungSearch(int, int, int);
char* he_fn_Handlung(void);
float gm_RandomFloat01(void);

#if defined(REBREW_GOLD)
void d2_CreateActionPopupSlot(char*, int, int, char*, int);
#endif
int d3snd_PlaySoundEffect(int, int, char*, int);

#if defined(REBREW_GOLD)
int gm_CompareGameTime(void*, void*);
#endif

#if !defined(REBREW_GOLD)
int d2_CreateActionPopupSlot(char*, int, int, char*, int);
int gm_CompareGameTime(void* first_time, void* second_time);
#endif
int gm_ResolveDinnerParty(Party*, int);
extern int ai_CheckFavorRankAcceptance(unsigned short*, unsigned short*);
void he_NotifyObjektMessage(void* noticeEntity);
void gm_ModifyHealth(int id, int amount);
int gm_HasActiveSpecialObject(char* entity, int objId);
void he_NotifyAction0x35Blocked(void* firstEntity, void* secondEntity);
void he_NotifyAction0x35Success(void* recipient);
void cm_RequestChangeFloat(int, int, float);
int gv_FindEntityGraveSlot(int, unsigned char**, void**);
int gv_SendSetGraveOwner(int*, char*, int, int);
int gm_DispatchEntityMessage(void*);
BUILDING_RECORD* gm_StartFilteredEntitySearch();
char* gm_AddObjekt(void);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
void gm_GenerateShuffledIndices(int, int*);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
int gm_ConvertUnitsToAmount(int, unsigned char);

#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
#endif
char* gm_NextEntityQueryMatch(void);
char* gm_SetupEntityQuery(char*);
CUTSCENE_RECORD* cut_FindCutsceneById(int);
int gm_GetBuildingTechEffect(char*, int, int);
int cut_GetBuildingCombatType(char*);
int cm_GetCommandResult(int);
int gm_IncrementMissionActionCount(char* entity_id, int kind);
int srv_GetEntityOfficeSlot(unsigned char*, void*, void*);
void amt_AdjustOfficeHoldersFavor(unsigned char*, int, int);

#if defined(REBREW_GOLD)
extern char gm_InWorldHud;
#endif
extern char* d2_CurrentWindow;
void sb_PlayVoice(char*, char*, int, int, int, int, int);
int d2_BuildPersonStatusDesc(DUELL_PERSON_SLOT*);
int gm_AdvanceGameTime(char* clock, int unused, int hours, int minutes, int seconds);
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind);
extern char gm_CityDisplayNames[];
int ai_FindEntityInFavorRange(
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
void gm_AdjustGebaeudeCondition(unsigned char*, int);
void he_RegisterApEvent(int, char*, int, int);
int cm_RequestAllocSpieler(int, int, int, int, int, int, int, int);

#if defined(REBREW_GOLD)
extern unsigned char g_770c00[];
extern Time g_770ae0;
extern int g_6f2448;
#endif
int cm_SendAllocCharacter(int, int, int, int, int, int, const char*);
float gm_RandomFloat01Squared(void);
int gm_IsEntityAtBuilding(char* a, char* b);
void he_NotifyPlagueInfection(char* a1, char* a2);
int gm_FindBuildingOwner(int);
int gm_AccumulateTyped2(int);
void d3snd_QueueSound(int a, int b, char* name, int c, int d);
int gm_CalculateGebaeudeValue(char*, int);
int gm_GetEntityMood(char* e);
extern void d3_TransformPoint(char*, char*, float*);
void he_HandleAccidentOutcome(int action, char* subject, char* owner, char* home, float health, int silent);
extern char d2_UiActionModalActive;
extern int tp_d2_ActiveHudSlot;
int gm_PickRandomGedicht(short);
BARD_EVENT* gm_GetBardEventEntry(short);
EVT_SCRIPT_RECORD* evt_LoadGfxScript(char*);
void evt_CallScriptFunction(char*, int, int);
void d3_SelectSceneContext(int, int);
float gm_GetCityStatsSummary(char*);
int gm_ApplyRandomDisease(char* entity, unsigned int* selectionOut, float* valueOut);
float gm_GetEntityHealth(char*);
char* gm_LookupSpecialObject(int);
void d3_CreateObjectParticleEffect(
	int,
	char*,
	int,
	struct RGBA_COLOR,
	float*,
	int,
	int,
	float,
	float,
	float,
	float,
	float
);
void* gm_SearchTable67(int id);
unsigned short* sim_StartEntityQueryByType(unsigned char* arg1);
extern float d3_UnitAxisVectors[3];
extern int d3_CreateSceneModelObject(int parent, float* position, float* rotation, char* model_id);
extern void d3_ApplyObjectAnimation(int object, char* name, int flags);
extern int tp_ch_PathGrid;
void d3_SetNodePosition(char*, float*);
void d3_TransformDirection(void*, void*, float*);
void d3_AnimateObjectTransform(void*, float*, float*, int, int);
void msx_StartMusicIfAllowed(char* name);
void gm_RankPlayers(int*, char*);
int gm_AmountToUnits(int, unsigned char);
unsigned int gm_FindEntityCandidatesInRange(
	unsigned short* actor,
	unsigned int requestedCount,
	unsigned int* queryFlags,
	float minimumScore,
	float maximumScore,
	unsigned short* outIds
);
int cm_RequestSpawnBuildingCharacter(int, int, int);
extern unsigned char g_entity_base[];
int amt_GetRoleTemplate(int, int*);
int amt_FindOfficeSlotsByKind(int, int, EvRec*);
int amt_SendOfficeCommand(unsigned char, unsigned char*, unsigned char*, int, int);
void amt_PurchaseOfficeApplication(int, int);
int amt_SpawnOfficeCandidate(int);
void d2_CleanupTutorialAction(void);
void main_ExitToFrameHandler(void*);
void main_RunGameLoop(int skipBuildingInit);
int d2_StepTutorialStateMachine(void);

#if defined(REBREW_GOLD)
void d2_NoOp();
#endif

#if !defined(REBREW_GOLD)
void he_EventCreateHandler34Noop();
void he_EventDispatchHandler34Noop();
#endif
void he_RunAction0x2c();

#if defined(REBREW_GOLDDETL)
void he_FreeActionHandlerThunk();
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void he_FinishCourtAction();
#endif
void he_RunAction0x42EntityMsg();
void he_StartDuellCutscene();

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
void he_InitAction0x56();
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void he_StartRaubritter();
#endif
void he_StartSchutzgeldDialog();

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void he_FreeActionHandler123StepThunk();
#endif
int he_RegisterHandler(int, void*, void*);

#if defined(REBREW_GOLD)
void he_SetActionDeadlineToCurrentTime(void);
#endif

#if defined(REBREW_GOLDDETL)
void he_FreeActionHandlerThunk(void);
#endif
void he_RunPredigt(int action);
void he_RunSkillDuelEvent(char* action_record);
void he_RunDuellCutscene();
void he_RunEvent053(int a);
void he_RunTalentBoost(char* actionRecord);
void he_RunPlagueEvent(char* ev);
void he_RunTaschendieb();
void he_RunSchutzgeld(char* self);
void he_RunUmlandPatrol(char* obj);
void he_RunPacht(char* e);
void gm_SimulateWirtshaus(char* action);
void he_RunBardeEvent(char* obj);
void he_RunCityPopulationEvent(char* p);
void he_RunDunkleEcke(char* dlg);
void he_RunUnkendunk(char* obj);
void he_PickNextSensenmannTarget(char* e);
void he_RunOfficeAudit(char* action);
void he_RunDailyCouncilEvent();
void d2_ShowTitleAward(char* o);

#if defined(REBREW_GOLD)
void he_ResetActionEndTime(char* object);
#endif

#if !defined(REBREW_GOLD)
void gm_HandleAllianceCommand(int cmd, int obj, int arr, int id, int extra);
void he_StartSkillDuelEvent(char* entry);
#endif
void he_InitAction0x56(char* u);

#if !defined(REBREW_GOLD)
void he_AllocTalentBoost(char* obj);
#endif

#if defined(REBREW_GOLD)
void he_ScheduleActionFromCurrentTime(char* e);
#endif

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

			ch_QueuePlayAnimation(e->character_instance.p, g[gm_RandomMod(3)], gm_RandomMod(3) + 1);
			ch_QueuePlayAnimation(e->character_instance.p, g[gm_RandomMod(3)], gm_RandomMod(3) + 1);
		}
		else {
			world = *(int*) (((char*) d3_ActiveScene) + 0xb0);
			n = gm_RandomMod(3) + 1;
			n = ch_GenerateNearbyWalkablePoints(where, n, list);
			for (i = 0; i < n; i++) {
				if (d3sm_3D2SuperMap(world, list[i], &b, &a, &c) != 0) {
					r = ch_CreateAction(e->character_instance.p, 0x2d, b, a, 0);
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
				evt_RequestScriptExit(evt_FindScriptById(t));
			}
		}
		memset(&msg, 0, 0xf8);
		msg.f4 = 0x71;
		if (action) {
			msg.f8 = ((int*) gm_EntityIdField)[((HE_ACTION_RECORD*) action)->house * 0x87];
		}
		else {
			msg.f8 = *(int*) (owner + 4);
		}
		msg.f28 = (*(int*) &gm_GameTime);
		msg.f2c = (*(int*) &gm_GameTimeHour);
		msg.f30 = gm_GameTimeSliceDword;
		msg.fc = -1;
		msg.f34 = gm_GameTimeTailWord;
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
			io_FormatTextBuffer(buf, 0x414a, *(unsigned short*) p, home);
			((int (*)(int, int, char*, int, int, int, int, int, void*)) he_MessageBoxQuickjump)(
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
			io_FormatTextBuffer(buf, 0x1bb0, *(unsigned short*) p, home);
			((int (*)(int, int, char*, int, int, int, int, int, void*)) he_MessageBoxQuickjump)(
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
	f = gm_GetEntityMaxHealth((unsigned short*) p) * 0.5f;
	if (health < f && he_GetEntityHomeTarget(p, &home_building_id, &home_object_id, 0) != 0 &&
		*(int*) (p + 0x184) != 0) {
		{
			{
				he_AssignActionSlot(0, 0, *(unsigned short*) p, 0);
				t = *(int*) (*(int*) (p + 0x184) + 0x28);
				if (t != -1) {
					evt_RequestScriptExit(evt_FindScriptById(t));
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
				io_FormatTextBuffer(buf, 0x1baf, *(unsigned short*) p, home);
				((int (*)(int, int, char*, int, int, int, int, int, void*)) he_MessageBoxQuickjump)(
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
		io_FormatTextBuffer(buf, 0x4149, *(unsigned short*) p, home);
		((int (*)(int, int, char*, int, int, int, int, int, void*)) he_MessageBoxQuickjump)(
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
		io_FormatTextBuffer(buf, 0x1bae, *(unsigned short*) p, home);
		((int (*)(int, int, char*, int, int, int, int, int, void*)) he_MessageBoxQuickjump)(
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
void he_ResolveAccidentOutcome(char* a1, char* entity, char* a3, char* a4, int a5, float value)
{
	int x0;
	int x4;
	float f;
	Msg m;
	char buf[0x800];

	if (value <= 0.0f) {
		if (a3[2] == 6 || a3[2] == 7) {
			io_FormatTextBuffer(buf, 0x1632, *(unsigned short*) entity, a4);
			((void (*)(int, int, char*, int, int, int, int, int, int))
				 he_MessageBoxQuickjump)(*(int*) (a3 + 4), *(int*) (a4 + 1), buf, 0, 0x5ed, *(int*) (a4 + 1), -1, 0, 0);
		}
		memset(&m, 0, sizeof(m));
		m.type = 0x71;
		if (a1 != 0) {
			m.who = *(int*) (gm_EntityIdField + *(unsigned short*) (a1 + 8) * 0x21c);
		}
		else {
			m.who = *(int*) (a3 + 4);
		}
		m.fc = -1;
		m.t = *(GAME_TIMESTAMP*) &gm_GameTime;
		m.f36 = 2;
		m.f58 = *(int*) (entity + 4);
		cm_SendCopyEntityData(&m);
	}
	else {
		f = gm_GetEntityMaxHealth(entity) * 0.5f;
		if (value < f && he_GetEntityHomeTarget(entity, &x0, &x4, 0) != 0 && *(char**) (entity + 0x184) != 0) {
			he_AssignActionSlot(0, 0, *(unsigned short*) entity, 0);
			if (*(int*) (*(char**) (entity + 0x184) + 0x28) != -1) {
				evt_RequestScriptExit(evt_FindScriptById(*(int*) (*(char**) (entity + 0x184) + 0x28)));
			}
			if (x4 == -1) {
				ch_StartMovement(*(int*) (entity + 4), x0, x4, 0, 1, "Unfall");
			}
			else {
				ch_StartMovement(*(int*) (entity + 4), x0, x4, 0, 0, "Unfall");
			}
			if (a3[2] == 6 || a3[2] == 7) {
				io_FormatTextBuffer(buf, 0x1631, *(unsigned short*) entity, a4, a5 + 0x1626);
				((void (*)(int, int, char*, int, int, int, int, int, int)) he_MessageBoxQuickjump)(
					*(int*) (a3 + 4),
					*(int*) (a4 + 1),
					buf,
					0,
					0x5ed,
					*(int*) (a4 + 1),
					-1,
					0,
					0
				);
			}
			return;
		}
		if (a3[2] == 6 || a3[2] == 7) {
			io_FormatTextBuffer(buf, 0x1630, *(unsigned short*) entity, a4, a5 + 0x1626);
			((void (*)(int, int, char*, int, int, int, int, int, int))
				 he_MessageBoxQuickjump)(*(int*) (a3 + 4), *(int*) (a4 + 1), buf, 0, 0x5ed, *(int*) (a4 + 1), -1, 0, 0);
		}
	}
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00541cb0 */
/* ADDRESS: GOLDDE 0x0044ee40 */
void d2_NoOp(int x, int y, int surface, char* data)
{
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00549b30 */
void he_EventCreateHandler34Noop(void)
{
}

/* ADDRESS: GOLDTL 0x00549b40 */
void he_EventDispatchHandler34Noop(void)
{
}

/* ADDRESS: GOLDTL 0x00549b50 */
void he_InitializeAction41Time(char* dst)
{
	dst += 0x52;
	*(int*) dst = (*(int*) &gm_GameTime);
	*(int*) (dst + 4) = (*(int*) &gm_GameTimeHour);
	*(int*) (dst + 8) = gm_GameTimeSliceDword;
	*(unsigned short*) (dst + 0xc) = *(unsigned short*) &gm_GameTimeTailWord;
}

/* ADDRESS: GOLDTL 0x00549b80 */
void he_FreeActionEvent41Thunk(void)
{
	he_FreeAction();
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
	*(pos14_7f4c00*) (p + 0x52) = gm_GameTime;
	gm_AddTime(p + 0x52, 1, 0, 0);
	*(pos14_7f4c00*) (p + 0xb0) = gm_GameTime;
	gm_AddTime(p + 0xb0, 0x18, 0, 0);
	*(int*) (p + 0xb6) = 0;
	((HE_ACTION_RECORD*) p)->f_b4.s16 = (((int (*)(int)) gm_RandomMod)(4) + 0x13);
	((HE_ACTION_RECORD*) p)->f_c0 = 1;
	((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(0, (unsigned char*) p);
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((char* (*)(int) ) gm_LookupEntityRecordById)
#endif
#if defined(REBREW_GOLD)
#define he_MessageBoxQuickjump ((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)
#endif
#if defined(REBREW_GOLD)
#define cm_RequestTransferCurrencyNoKill ((void (*)(int, int, unsigned char, int)) cm_RequestTransferCurrencyNoKill)
#endif
#if !defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((char* (*)(int) ) gm_LookupEntityRecordById)
#endif
#if !defined(REBREW_GOLD)
#define he_MessageBoxQuickjump ((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)
#endif
#if !defined(REBREW_GOLD)
#define cm_RequestTransferCurrencyNoKill ((void (*)(int, int, unsigned char, int)) cm_RequestTransferCurrencyNoKill)
#endif
/* ADDRESS: GOLD 0x00541d80 */
/* ADDRESS: GOLDDE 0x00541b40 */
void gm_HandleAllianceCommand(int cmd, int obj, int arr, int id)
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
	slot = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (obj + 0x27)]);
	for (i = 0; i < 4; i++) {
		char* e;

		e = gm_LookupEntityRecordById(*(int*) (arr + 0x1c + i * 4));
		if (e != 0) {
			found[n] = e;
			n++;
		}
	}
	switch ((unsigned int) cmd) {
	case 0x6c656176: {
		char* e;

		e = gm_LookupEntityRecordById(id);
		if (e != 0) {
			io_FormatTextBuffer(text1, 0x189c, obj, *(unsigned short*) e);
			for (i = 0; i < n; i++) {
				if ((found[i][2] == 6 || found[i][2] == 7) && *(int*) (found[i] + 4) != *(int*) (e + 4)) {
					he_MessageBoxQuickjump(
						*(int*) (found[i] + 4),
						-1,
						text1,
						0,
						0x5ec,
						*(int*) (obj + 1),
						-1,
						0,
						str_empty
					);
				}
			}
			if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
				if (n - 1 == 0) {
					char b1[0x100];
					char b2[0x100];

					io_FormatTextBuffer(b1, 0x1895, obj, *(unsigned short*) e);
					io_FormatTextBuffer(b2, 0x1897);
					io_FormatTextBuffer(text1, (int) "%s%s", b1, b2);
				}
				else {
					io_FormatTextBuffer(text1, 0x1895, obj, *(unsigned short*) e);
				}
				he_MessageBoxQuickjump(slot->entity_id.s32, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
			}
			if (n == 4) {
				int* p;

				io_FormatTextBuffer(text1, 0x1899, obj);
				p = (int*) &gm_EntityIdField;
				do {
					if ((*(char*) ((int) p - 2) == 6 || *(char*) ((int) p - 2) == 7) && *p != slot->entity_id.s32) {
						for (i = 0; i < 4; i++) {
							if (*p == *(int*) (found[i] + 4)) {
								if (i < 4) {
									he_MessageBoxQuickjump(
										*p,
										-1,
										text1,
										0,
										0x5ec,
										*(int*) (obj + 1),
										-1,
										0,
										str_empty
									);
								}
								break;
							}
						}
					}
					p = (int*) ((int) p + 0x87 * 4);
				} while ((int) p < (int) &gm_EntityIdField + 0x65400);
			}
		}
		break;
	}
	case 0x6a6f696e: {
		char* e;

		e = gm_LookupEntityRecordById(id);
		if (e != 0) {
			io_FormatTextBuffer(text1, 0x189b, obj, *(unsigned short*) e);
			for (i = 0; i < n; i++) {
				if (found[i][2] == 6 || found[i][2] == 7) {
					he_MessageBoxQuickjump(
						*(int*) (found[i] + 4),
						-1,
						text1,
						0,
						0x5ec,
						*(int*) (obj + 1),
						-1,
						0,
						str_empty
					);
				}
			}
			if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
				if (n + 1 == 4) {
					char b1[0x100];
					char b2[0x100];

					io_FormatTextBuffer(b2, 0x1894, obj, *(unsigned short*) e);
					io_FormatTextBuffer(b1, 0x1896);
					io_FormatTextBuffer(text1, (int) "%s%s", b2, b1);
				}
				else {
					io_FormatTextBuffer(text1, 0x1894, obj, *(unsigned short*) e);
				}
				he_MessageBoxQuickjump(slot->entity_id.s32, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
				return;
			}
		}
		break;
	}
	case 0x636c6572: {
		io_FormatTextBuffer(text1, 0x189d, obj);
		for (i = 0; i < n; i++) {
			if (found[i][2] == 6 || found[i][2] == 7) {
				he_MessageBoxQuickjump(
					*(int*) (found[i] + 4),
					-1,
					text1,
					0,
					0x5ec,
					*(int*) (obj + 1),
					-1,
					0,
					str_empty
				);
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
		io_FormatTextBuffer(text1, 0x189a, obj, step);
		for (i = 0; i < n; i++) {
			e = found[i];
			cm_RequestTransferCurrencyNoKill(slot->entity_id.s32, *(int*) (e + 4), gm_ActiveTownIndex, step);
			total += step;
			if (e[2] == 6 || e[2] == 7) {
				he_MessageBoxQuickjump(*(int*) (e + 4), -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
			}
			cm_RequestCopyEntityData(slot->entity_id.s32, *(int*) (e + 4), 3, 1);
			cm_RequestCopyEntityData(*(int*) (e + 4), slot->entity_id.s32, 3, 1);
		}
		if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
			io_FormatTextBuffer(text1, 0x1893, obj, total);
			he_MessageBoxQuickjump(slot->entity_id.s32, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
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

		io_FormatTextBuffer(text1, 0x1898, obj);
		p = (int*) &gm_EntityIdField;
		do {
			if ((*(char*) ((int) p - 2) == 6 || *(char*) ((int) p - 2) == 7) && *p != slot->entity_id.s32) {
				he_MessageBoxQuickjump(*p, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
			}
			p = (int*) ((int) p + 0x87 * 4);
		} while ((int) p < (int) &gm_EntityIdField + 0x65400);
		return;
	}
	}
	return;
}
#if !defined(REBREW_GOLD)
#undef cm_RequestTransferCurrencyNoKill
#endif
#if !defined(REBREW_GOLD)
#undef he_MessageBoxQuickjump
#endif
#if !defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if defined(REBREW_GOLD)
#undef cm_RequestTransferCurrencyNoKill
#endif
#if defined(REBREW_GOLD)
#undef he_MessageBoxQuickjump
#endif
#if defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((char* (*)(int) ) gm_LookupEntityRecordById)
#endif
#if defined(REBREW_GOLD)
#define he_MessageBoxQuickjump ((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)
#endif
#if defined(REBREW_GOLD)
#define cm_RequestTransferCurrencyNoKill ((void (*)(int, int, unsigned char, int)) cm_RequestTransferCurrencyNoKill)
#endif
#if !defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((char* (*)(int) ) gm_LookupEntityRecordById)
#endif
#if !defined(REBREW_GOLD)
#define he_MessageBoxQuickjump ((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)
#endif
#if !defined(REBREW_GOLD)
#define cm_RequestTransferCurrencyNoKill ((void (*)(int, int, unsigned char, int)) cm_RequestTransferCurrencyNoKill)
#endif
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
	slot = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (obj + 0x27)]);
	for (i = 0; i < 4; i++) {
		char* e;

		e = gm_LookupEntityRecordById(*(int*) (arr + 0x1c + i * 4));
		if (e != 0) {
			found[n] = e;
			n++;
		}
	}
	switch ((unsigned int) cmd) {
	case 0x6c656176: {
		char* e;

		e = gm_LookupEntityRecordById(id);
		if (e != 0) {
			io_FormatTextBuffer(text1, 0x189c, obj, *(unsigned short*) e);
			for (i = 0; i < n; i++) {
				if ((found[i][2] == 6 || found[i][2] == 7) && *(int*) (found[i] + 4) != *(int*) (e + 4)) {
					he_MessageBoxQuickjump(
						*(int*) (found[i] + 4),
						-1,
						text1,
						0,
						0x5ec,
						*(int*) (obj + 1),
						-1,
						0,
						str_empty
					);
				}
			}
			if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
				if (n - 1 == 0) {
					char b1[0x100];
					char b2[0x100];

					io_FormatTextBuffer(b1, 0x1895, obj, *(unsigned short*) e);
					io_FormatTextBuffer(b2, 0x1897);
					io_FormatTextBuffer(text1, (int) "%s%s", b1, b2);
				}
				else {
					io_FormatTextBuffer(text1, 0x1895, obj, *(unsigned short*) e);
				}
				he_MessageBoxQuickjump(slot->entity_id.s32, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
			}
			if (n == 4) {
				int* p;

				io_FormatTextBuffer(text1, 0x1899, obj);
				p = (int*) &gm_EntityIdField;
				do {
					if ((*(char*) ((int) p - 2) == 6 || *(char*) ((int) p - 2) == 7) && *p != slot->entity_id.s32) {
						for (i = 0; i < 4; i++) {
							if (*p == *(int*) (found[i] + 4)) {
								if (i < 4) {
									he_MessageBoxQuickjump(
										*p,
										-1,
										text1,
										0,
										0x5ec,
										*(int*) (obj + 1),
										-1,
										0,
										str_empty
									);
								}
								break;
							}
						}
					}
					p = (int*) ((int) p + 0x87 * 4);
				} while ((int) p < (int) &gm_EntityIdField + 0x65400);
			}
		}
		break;
	}
	case 0x6a6f696e: {
		char* e;

		e = gm_LookupEntityRecordById(id);
		if (e != 0) {
			io_FormatTextBuffer(text1, 0x189b, obj, *(unsigned short*) e);
			for (i = 0; i < n; i++) {
				if (found[i][2] == 6 || found[i][2] == 7) {
					he_MessageBoxQuickjump(
						*(int*) (found[i] + 4),
						-1,
						text1,
						0,
						0x5ec,
						*(int*) (obj + 1),
						-1,
						0,
						str_empty
					);
				}
			}
			if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
				if (n + 1 == 4) {
					char b1[0x100];
					char b2[0x100];

					io_FormatTextBuffer(b2, 0x1894, obj, *(unsigned short*) e);
					io_FormatTextBuffer(b1, 0x1896);
					io_FormatTextBuffer(text1, (int) "%s%s", b2, b1);
				}
				else {
					io_FormatTextBuffer(text1, 0x1894, obj, *(unsigned short*) e);
				}
				he_MessageBoxQuickjump(slot->entity_id.s32, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
				return;
			}
		}
		break;
	}
	case 0x636c6572: {
		io_FormatTextBuffer(text1, 0x189d, obj);
		for (i = 0; i < n; i++) {
			if (found[i][2] == 6 || found[i][2] == 7) {
				he_MessageBoxQuickjump(
					*(int*) (found[i] + 4),
					-1,
					text1,
					0,
					0x5ec,
					*(int*) (obj + 1),
					-1,
					0,
					str_empty
				);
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
		io_FormatTextBuffer(text1, 0x189a, obj, step);
		for (i = 0; i < n; i++) {
			e = found[i];
			cm_RequestTransferCurrencyNoKill(slot->entity_id.s32, *(int*) (e + 4), gm_ActiveTownIndex, step);
			total += step;
			if (e[2] == 6 || e[2] == 7) {
				he_MessageBoxQuickjump(*(int*) (e + 4), -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
			}
			cm_RequestCopyEntityData(slot->entity_id.s32, *(int*) (e + 4), 3, 1);
			cm_RequestCopyEntityData(*(int*) (e + 4), slot->entity_id.s32, 3, 1);
		}
		if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
			io_FormatTextBuffer(text1, 0x1893, obj, total);
			he_MessageBoxQuickjump(slot->entity_id.s32, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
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

		io_FormatTextBuffer(text1, 0x1898, obj);
		p = (int*) &gm_EntityIdField;
		do {
			if ((*(char*) ((int) p - 2) == 6 || *(char*) ((int) p - 2) == 7) && *p != slot->entity_id.s32) {
				he_MessageBoxQuickjump(*p, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
			}
			p = (int*) ((int) p + 0x87 * 4);
		} while ((int) p < (int) &gm_EntityIdField + 0x65400);
		return;
	}
	}
	return;
}
#if !defined(REBREW_GOLD)
#undef cm_RequestTransferCurrencyNoKill
#endif
#if !defined(REBREW_GOLD)
#undef he_MessageBoxQuickjump
#endif
#if !defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if defined(REBREW_GOLD)
#undef cm_RequestTransferCurrencyNoKill
#endif
#if defined(REBREW_GOLD)
#undef he_MessageBoxQuickjump
#endif
#if defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif

#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
#if !defined(REBREW_GOLD)
#define gm_HandleAllianceCommand ((void (*)(int, int, int, int)) gm_HandleAllianceCommand)
#endif
/* ADDRESS: GOLDTL 0x0054a210 */
/* ADDRESS: GOLDDETL 0x005306f0 */
/* ADDRESS: GOLDDE 0x00542100 */
void he_RunElectionCampaign(char* o)
{
	char* action;
	char* sel;
	char* rec;
	int ev;
	int none;
	int loc[3];

	none = -1;
	if (((HE_ACTION_RECORD*) o)->action_state == none || ((HE_ACTION_RECORD*) o)->action_state == -2) {
		he_FreeAction(o);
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
	gm_ResolveEntityById(&action, 0, 0, *(int*) (o + 0xac));
	if (action == 0) {
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 5, 0);
		((int (*)(int, char*)) cm_SendSetHE)(none, o);
		return;
	}
	sel = gm_QueryEntities(*(int*) (action + 0x5d), 2, 6, 0, 0x12d);
	if (sel == 0) {
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 5, 0);
		((int (*)(int, char*)) cm_SendSetHE)(none, o);
		return;
	}
	if (*(unsigned short*) (action + 0x27) != 0xffff) {
		rec = (char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (action + 0x27)];
		if (rec != 0 && rec != (char*) ((int) gm_CityEntity) && *(char*) &((ENTITY_RECORD_VIEW*) rec)->health != 0 &&
			*(char*) &((ENTITY_RECORD_VIEW*) rec)->entity_type != 0xf) {
			if (*(int*) (o + 0xc0) == 1) {
				gm_HandleAllianceCommand(0x6e657720, action, sel, none);
				*(int*) (o + 0xc0) = *(int*) (o + 0xc0) - 1;
				*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;

				gm_AddTime((pos14_7f4c00*) (o + 0x52), 1, 0, 0);
				*(pos14_7f4c00*) (o + 0xb0) = gm_GameTime;
				gm_AddTime((pos14_7f4c00*) (o + 0xb0), 0x18, 0, 0);
				*(int*) (o + 0xb6) = 0;
				*(short*) (o + 0xb4) = ((int (*)(int)) gm_RandomMod)(4) + 0x13;
				((int (*)(int, char*)) cm_SendSetHE)(0, o);
				return;
			}
			if (gm_GetElapsedMinutes(&gm_GameTime, (pos14_7f4c00*) (o + 0xb0)) > 0) {
				gm_AddTime((pos14_7f4c00*) (o + 0x52), 1, 0, 0);
				((int (*)(int, char*)) cm_SendSetHE)(0, o);
				return;
			}
			gm_HandleAllianceCommand(0x65786563, action, sel, none);
			*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;

			gm_AddTime((pos14_7f4c00*) (o + 0x52), 1, 0, 0);
			*(pos14_7f4c00*) (o + 0xb0) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (o + 0xb0), 0x18, 0, 0);
			*(int*) (o + 0xb6) = 0;
			*(short*) (o + 0xb4) = ((int (*)(int)) gm_RandomMod)(4) + 0x13;
			((int (*)(int, char*)) cm_SendSetHE)(0, o);
			return;
		}
	}
	if (*(int*) (o + 0xc0) == 0) {
		loc[0] = 0x636c6572;
		loc[1] = none;
		loc[2] = *(int*) (action + 1);
		cm_SendLogAction("stammtisch clear HE");
		cm_RequestJoinLeaveElection(loc);
		cm_SendTraceEnd("stammtisch clear HE");
		*(int*) (o + 0xc0) = *(int*) (o + 0xc0) + 1;
	}
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;

	gm_AddTime((pos14_7f4c00*) (o + 0x52), 1, 0, 0);
	*(pos14_7f4c00*) (o + 0xb0) = gm_GameTime;

	gm_AddTime((pos14_7f4c00*) (o + 0xb0), 0x18, 0, 0);
	*(int*) (o + 0xb6) = 0;
	*(short*) (o + 0xb4) = ((int (*)(int)) gm_RandomMod)(4) + 0x13;
	((int (*)(int, char*)) cm_SendSetHE)(0, o);
}
#if !defined(REBREW_GOLD)
#undef gm_HandleAllianceCommand
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDDETL 0x00530a80 */
/* ADDRESS: GOLDDE 0x00542490 */
void he_AllocPredigt(char* u)
{
	BUILDING_RECORD* found;
	struct target7 t;

	found = 0;
	if (u[0x78] & 4) {
		return;
	}
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0x18, 0, 0);
	((HE_ACTION_RECORD*) u)->f_56.s16 = 7;
	((HE_ACTION_RECORD*) u)->f_58 = 0;
	gm_ResolveEntityById((void**) (&found), 0, 0, ((HE_ACTION_RECORD*) u)->f_10);
	if (found == 0) {
		((void (*)(int, char*)) cm_SendSetHE)(-1, u);
		return;
	}
	if (((OBJECT_INSTANCE * (*)(int, int, int, int) ) gm_QueryEntities)(found->object_list_head.s32, 1, 0, 0x1b5) ==
		0) {
		t.a = -1;
		t.b = -1;
		t.id = -1;
		cm_RequestAllocThemaPredigt(found->entity_id.s32, t);
	}
	((HE_ACTION_RECORD*) u)->pending_command_id = -1;
	((void (*)(int, char*)) cm_SendSetHE)(0, u);
}

/* ADDRESS: GOLDTL 0x0054a6a0 */
/* ADDRESS: GOLDDETL 0x00530b80 */
/* ADDRESS: GOLDDE 0x00542590 */
void he_RunPredigt(int action)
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
		((void (*)(int)) he_FreeAction)(action);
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
	gm_ResolveEntityById(&building_record, 0, 0, ((HE_ACTION_RECORD*) action_id)->f_10);
	if (!building_record) {
		((int (*)(int, int)) cm_SendSetHE)(0xffffffff, action_id);
		return;
	}
	if (((BUILDING_RECORD*) building_record)->slot_index.u16 == 0xffff) {
		gm_AddTime(action_id + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) action_id)->f_56.u16 = 7;
		((int (*)(int, int)) cm_SendSetHE)(0, action_id);
		return;
	}
	preaching_object = ((int (*)(int, int, ...))
							gm_QueryEntities)(((BUILDING_RECORD*) building_record)->object_list_head.s32, 1, 0, 0x1b5);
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
			preacher = gm_LookupEntityRecordById(*(int*) &((OBJECT_INSTANCE*) preaching_object)->f_1c.c[2]);
			if (preacher) {
				collection.preacher = (PREDIGT_ENTITY*) preacher;
				he_NotifyThemaPredigt(
					(char*) &(
						(PredigtEntityRecord*) gm_EntitySlotTable
					)[((BUILDING_RECORD*) building_record)->slot_index.u16],
					(char*) preacher,
					building_record
				);
			}
			cm_BeginPacketFieldDelta(preaching_object, ((OBJECT_INSTANCE*) preaching_object)->entity_id.s32);
			cm_AppendPacketFieldDelta(1, 1, 0x22, (int*) &cleared_sermon_flag);
			cm_AppendPacketFieldDelta(1, 1, 0x1c, (int*) &unset_sermon_byte);
			cm_AppendPacketFieldDelta(1, 1, 0x1d, (int*) &unset_sermon_byte);
			cm_AppendPacketFieldDelta(4, 1, 0x1e, (int*) &unset_preacher_id);
			cm_RequestChangeAttribute();
			collection_result = gm_ApplyPredigtCollection((BUILDING_RECORD*) building_record, &collection);
			if (collection_result) {
				building_kind =
					((PredigtEntityRecord*) gm_EntitySlotTable)[((BUILDING_RECORD*) building_record)->slot_index.u16]
						.kind;
				if (building_kind == 6 || building_kind == 7) {
					io_FormatTextBuffer(announcement_text, 0x19a7, collection.donor_count, collection.total_donations);
					he_PostEntityMessage(
						(
							(PredigtEntityRecord*) gm_EntitySlotTable
						)[((BUILDING_RECORD*) building_record)->slot_index.u16]
							.entity_id,
						0xffffffff,
						announcement_text,
						0,
						0x5ff,
						str_empty
					);
				}
				cm_RequestMoveCredits(
					((PredigtEntityRecord*) gm_EntitySlotTable)[((BUILDING_RECORD*) building_record)->slot_index.u16]
						.entity_id,
					0xffffffff,
					gm_ActiveTownIndex,
					collection.total_donations
				);
				cm_BeginPacketFieldDelta(building_record, ((BUILDING_RECORD*) building_record)->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, 0x69, &collection.total_donations);
				cm_RequestChangeAttribute();
			}
		}
		gm_AddTime(action_id + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) action_id)->f_56.u16 = 7;
		((HE_ACTION_RECORD*) action_id)->pending_command_id = ((int (*)(int, int)) cm_SendSetHE)(0, action_id);
		break;
	}
	case 1:
		gm_AddTime(action_id + 0x52, ((((int (*)(int)) gm_RandomMod)(2) & 0xffff) + 1), 0, 0);
		((HE_ACTION_RECORD*) action_id)->pending_command_id = ((int (*)(int, int)) cm_SendSetHE)(2, action_id);
		break;
	case 0:
		building_kind =
			((PredigtEntityRecord*) gm_EntitySlotTable)[((BUILDING_RECORD*) building_record)->slot_index.u16].kind;
		if (building_kind == 6 || building_kind == 7) {
			if (preaching_object && ((OBJECT_INSTANCE*) preaching_object)->f_21.c[1]) {
				gm_AddTime(action_id + 0x52, 1, 0, 0);
				((HE_ACTION_RECORD*) action_id)->pending_command_id = ((int (*)(int, int)) cm_SendSetHE)(1, action_id);
			}
			else {
				gm_AddTime(action_id + 0x52, 0x18, 0, 0);
				((HE_ACTION_RECORD*) action_id)->f_56.u16 = 7;
				((HE_ACTION_RECORD*) action_id)->pending_command_id = ((int (*)(int, int)) cm_SendSetHE)(0, action_id);
			}
		}
		else if (preaching_object) {
			if (ai_SelectThemaPredigt(
					&((PredigtEntityRecord*) gm_EntitySlotTable)[((BUILDING_RECORD*) building_record)->slot_index.u16],
					preaching_object
				)) {
				gm_AddTime(action_id + 0x52, 1, 0, 0);
				((HE_ACTION_RECORD*) action_id)->pending_command_id = ((int (*)(int, int)) cm_SendSetHE)(1, action_id);
				return;
			}
			else {
				gm_AddTime(action_id + 0x52, 0x18, 0, 0);
				((HE_ACTION_RECORD*) action_id)->f_56.u16 = 7;
				((HE_ACTION_RECORD*) action_id)->pending_command_id = ((int (*)(int, int)) cm_SendSetHE)(0, action_id);
			}
		}
		else {
			gm_AddTime(action_id + 0x52, 0x18, 0, 0);
			((HE_ACTION_RECORD*) action_id)->f_56.u16 = 7;
			((HE_ACTION_RECORD*) action_id)->pending_command_id = ((int (*)(int, int)) cm_SendSetHE)(0, action_id);
		}
		break;
	}
}

/* ADDRESS: GOLD 0x00542ba0 */
/* ADDRESS: GOLDTL 0x0054aa70 */
/* ADDRESS: GOLDDETL 0x00530f50 */
/* ADDRESS: GOLDDE 0x00542960 */
void he_StartCourtTrial(char* action)
{
	ENTITY_SLOT* accused;
	char buf[0x100];
	ENTITY_SLOT* accuser;
	char* existing;
	pos14_7f4c00* stamp;

	accused = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	accuser = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	stamp = (pos14_7f4c00*) (action + 0xc5);
	*stamp = gm_GameTime;
	gm_AddTime(stamp, 0x18, 0, 0);
	*(short*) (action + 0xc9) = 0xa;
	*(int*) (action + 0xcb) = 0;
	*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
	if ((action[0x78] & 2) == 0) {
		return;
	}
	for (existing = he_StartHandlungSearch(1, 0, 0x2c); existing != 0; existing = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) existing)->serial == ((HE_ACTION_RECORD*) action)->serial) {
			continue;
		}
		if (existing[0xc4] != action[0xc4]) {
			continue;
		}
		if (((HE_ACTION_RECORD*) existing)->f_ac.s32 == ((HE_ACTION_RECORD*) action)->f_ac.s32) {
			io_FormatTextBuffer(buf, 0x1bbe, accuser->entity_index.u16, accused->entity_index.u16);
			he_PostEntityMessage(accuser->entity_id.s32, accuser->entity_id.s32, buf, 0, 0x5f5, 0);
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, action);
			return;
		}
		if (*(int*) (action + 0xc5) > *(int*) (existing + 0xc5)) {
			continue;
		}
		*stamp = *(pos14_7f4c00*) (existing + 0xc5);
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
	((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, action);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLD 0x00542da0 */
/* ADDRESS: GOLDTL 0x0054ac70 */
/* ADDRESS: GOLDDETL 0x00531150 */
/* ADDRESS: GOLDDE 0x00542b60 */
void he_RunAction0x2c(char* action)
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
		he_FreeAction(action);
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
			*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) (action + 0xc5);
			if (a->entity_state.u8 == 6 || a->entity_state.u8 == 7) {
				io_FormatTextBuffer(
					text,
					0x1bc0,
					b->entity_index.u16,
					action + 0x52,
					((HE_ACTION_RECORD*) action)->f_56.u16,
					c->entity_index.u16,
					d->entity_index.u16,
					f->entity_index.u16
				);
				he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, text, 0, 0x5f5, "_NACHRICHTEN_HS_16");
			}
			if (b->entity_state.u8 == 6 || a->entity_state.u8 == 7) {
				io_FormatTextBuffer(
					text,
					0x1bbf,
					a->entity_index.u16,
					action + 0x52,
					((HE_ACTION_RECORD*) action)->f_56.u16,
					c->entity_index.u16,
					d->entity_index.u16,
					f->entity_index.u16
				);
				he_PostEntityMessage(b->entity_id.s32, b->entity_id.s32, text, 1, 0x5f5, "_NACHRICHTEN_HS_15");
			}
			io_FormatTextBuffer(
				text,
				0x1bc1,
				b->entity_index.u16,
				a->entity_index.u16,
				action + 0x52,
				((HE_ACTION_RECORD*) action)->f_56.u16
			);
			if (d->entity_state.u8 == 6 || d->entity_state.u8 == 7) {
				he_PostEntityMessage(d->entity_id.s32, d->entity_id.s32, text, 0, 0x5f5, "_NACHRICHTEN_HS_11");
			}
			if (f->entity_state.u8 == 6 || f->entity_state.u8 == 7) {
				he_PostEntityMessage(f->entity_id.s32, f->entity_id.s32, text, 0, 0x5f5, "_NACHRICHTEN_HS_11");
			}
			io_FormatTextBuffer(
				text,
				0x1bc2,
				b->entity_index.u16,
				a->entity_index.u16,
				action + 0x52,
				((HE_ACTION_RECORD*) action)->f_56.u16
			);
			if (c->entity_state.u8 == 6 || c->entity_state.u8 == 7) {
				he_PostEntityMessage(c->entity_id.s32, c->entity_id.s32, text, 0, 0x5f5, "_NACHRICHTEN_HS_12");
			}
			if (g != 0 && (g->entity_state.u8 == 6 || g->entity_state.u8 == 7)) {
				he_PostEntityMessage(g->entity_id.s32, g->entity_id.s32, text, 0, 0x5f5, "_NACHRICHTEN_HS_12");
			}
			((int (*)(int, char*)) cm_SendSetHE)(1, action);
			return;
		}
		if (kind != 2) {
			return;
		}
		if (b->entity_state.u8 == 6 || a->entity_state.u8 == 7) {
			io_FormatTextBuffer(text, 0x1bbe, a->entity_index.u16);
			he_PostEntityMessage(b->entity_id.s32, b->entity_id.s32, text, 0, 0x5f5, 0);
		}
		*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) &gm_GameTime;
		((HE_ACTION_RECORD*) action)->f_58 = ((HE_ACTION_RECORD*) action)->f_58 + 2;
		((int (*)(int, char*)) cm_SendSetHE)(-1, action);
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
		msg[0x30] = ((((HE_ACTION_RECORD*) action)->f_c0 != -1) + 5);
		msg[8] = 2;
		msg[0x26] = 0xa2;
		*(int*) (msg + 0x14) = -1;
		*(int*) (msg + 0x0c) = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
		*(pos14_7f4c00*) (msg + 0x18) = *(pos14_7f4c00*) &gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (msg + 0x18), 0, 0x2d, 0);
		cm_EnqueueStagedPacket(pkt);
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, action);
		return;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void he_StartCourtAction(void* u)
{
	((void (*)(void*)) he_FreeAction)(u);
}

/* ADDRESS: GOLDTL 0x0054b140 */
void he_FinishCourtAction(void* p)
{
	((void (*)(void*)) he_FreeAction)(p);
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
	int v4;

	firstEntity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) entity)->f_ac.s32);
	secondEntity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) entity)->f_b0);
	((HE_ACTION_RECORD*) entity)->pending_command_id = -1;
	if ((entity[0x78] & 2) == 0) {
		return;
	}
	if (firstEntity == 0 || secondEntity == 0) {
		*(pos14_7f4c00*) (entity + 0x52) = gm_GameTime;
		cm_SendSetHE(-1, (unsigned char*) entity);
	}
	*(pos14_7f4c00*) (entity + 0x52) = gm_GameTime;
	gm_AddTime((SIM_CLOCK*) (entity + 0x52), 0x30, 0, 0);
	cm_SendSetHE(0, (unsigned char*) entity);
	cm_RequestCopyEntityData(secondEntity->entity_id.s32, firstEntity->entity_id.s32, -0x14, 1);
	if (firstEntity->entity_state.c == 6 || firstEntity->entity_state.c == 7) {
		io_FormatTextBuffer(buf, 0x175a, secondEntity->entity_index.u16, secondEntity->entity_index.u16);
		((int (*)(int, int, char*, unsigned char, int, char*))
			 he_PostEntityMessage)(firstEntity->entity_id.s32, -1, buf, 0, 0x5fb, (char*) &str_empty);
	}
	v4 = -1;
	p = secondEntity->current_building.p;
	if (p != 0) {
		v4 = ((BUILDING_RECORD*) p)->entity_id.s32;
	}
	else {
		p = firstEntity->current_building.p;
		if (p != 0) {
			v4 = ((BUILDING_RECORD*) p)->entity_id.s32;
		}
	}
	gm_TryRecordCrime(0x13, 1, ((HE_ACTION_RECORD*) entity)->f_b0, ((HE_ACTION_RECORD*) entity)->f_ac.s32, v4);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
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
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) u)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, u);
			return;
		}
		if (((HE_ACTION_RECORD*) u)->action_state != 0) {
			return;
		}
		if (u[0x78] & 2) {
			io_FormatTextBuffer(text, 0x175d, a->entity_index.u16);
			((int (*)(int, int, char*, unsigned char, int, char*))
				 he_PostEntityMessage)(b->entity_id.s32, -1, text, 0, 0x5fa, 0);
		}
		*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) u)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, u);
	}
	else {
		he_FreeAction(u);
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0054b420 */
/* ADDRESS: GOLDDETL 0x005318e0 */
void he_StartSkillDuelEvent(char* entry)
{
	entry += 0x52;
	*(int*) entry = (*(int*) &gm_GameTime);
	*(int*) (entry + 4) = *(int*) ((char*) &gm_GameTime + 4);
	*(int*) (entry + 8) = *(int*) ((char*) &gm_GameTime + 8);
	*(unsigned short*) (entry + 0xc) = *(unsigned short*) ((char*) &gm_GameTime + 0xc);
}

#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((unsigned short* (*)(int) ) gm_LookupEntityRecordById)
#endif
#if defined(REBREW_GOLD)
#define he_PostEntityMessage ((int (*)(int, int, char*, unsigned char, int, char*)) he_PostEntityMessage)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if !defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((unsigned short* (*)(int) ) gm_LookupEntityRecordById)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
#if !defined(REBREW_GOLD)
#define he_PostEntityMessage ((void (*)(int, int, void*, int, int, void*)) he_PostEntityMessage)
#endif
#if !defined(REBREW_GOLD)
#define io_FormatTextBuffer ((void (*)(int, int, ...)) io_FormatTextBuffer)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
/* ADDRESS: GOLD 0x00543530 */
/* ADDRESS: GOLDDE 0x005432f0 */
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
	attacker_entity = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_b0);
	affected_entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_b4.s32);
	if (((HE_ACTION_RECORD*) duel_action)->action_state == -2 || defender_entity == 0 || attacker_entity == 0 ||
		affected_entity == 0) {
		he_FreeAction(duel_action);
		if (*(int*) (duel_action + 0x74) != 0) {
			d2_CloseActionPopup(duel_action);
		}
		return;
	}
	if (((HE_ACTION_RECORD*) duel_action)->action_state == -1 ||
		(affected_entity->entity_state.c != 6 && affected_entity->entity_state.c != 7)) {
		((HE_ACTION_RECORD*) duel_action)->action_state = 2;
	}
	switch (((HE_ACTION_RECORD*) duel_action)->action_state) {
	case 0:
		d2_CreateActionPopupSlot(duel_action, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
		if (*(int*) (duel_action + 0x74) == 0) {
			he_FreeAction(duel_action);
			return;
		}
		d2_SetForm(*(int*) (*(int*) (duel_action + 0x74) + 8), 0);
		io_AppendText((char*) 0x1763, *attacker_entity, defender_entity->entity_index.u16);
		*(pos14_7f4c00*) (duel_action + 0x44) = gm_GameTime;
		*(pos14_7f4c00*) (duel_action + 0x52) = gm_GameTime;
		gm_AddTime(duel_action + 0x52, 0x18, 0, 0);
		d3snd_PlaySoundEffect(-7, 0, "_NACHRICHTEN_HS_20", 0);
		(((HE_ACTION_RECORD*) duel_action)->action_state)++;
		return;
	case 1:
		if (gm_CompareGameTime(&gm_GameTime, action_record + 0x52) > 0) {
			d2_CloseActionPopup(duel_action);
			((HE_ACTION_RECORD*) duel_action)->action_state = 2;
			return;
		}
		if (he_ActivePromptActorId == *(int*) (*(int*) (duel_action + 0x74) + 8) && d2_DialogButtonAction != -1) {
			if (d2_DialogButtonAction == 0) {
				io_FormatTextBuffer(
					message,
					0x1764,
					affected_entity->entity_index.u16,
					defender_entity->entity_index.u16
				);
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
			else if (d2_DialogButtonAction == 1) {
				io_FormatTextBuffer(
					message,
					0x1765,
					affected_entity->entity_index.u16,
					defender_entity->entity_index.u16
				);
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
			d2_CloseActionPopup(duel_action);
			he_FreeAction(duel_action);
			return;
		}
		return;
	case 2:
		duel_score = gm_CalcSkillDuelScore((char*) attacker_entity, (char*) defender_entity, 4);
		if (1.0f <= gm_RandomFloat01() + duel_score) {
			io_FormatTextBuffer(message, 0x1764, affected_entity->entity_index.u16, defender_entity->entity_index.u16);
			attacker_entity_id = *(int*) (attacker_entity + 2);
			he_PostEntityMessage(attacker_entity_id, attacker_entity_id, message, 0, 0x5fa, 0);
			cm_RequestCopyEntityData(defender_entity->entity_id.s32, affected_entity->entity_id.s32, -0x14, 1);
		}
		else {
			io_FormatTextBuffer(message, 0x1765, affected_entity->entity_index.u16, defender_entity->entity_index.u16);
			he_PostEntityMessage(*(int*) (attacker_entity + 2), *(int*) (attacker_entity + 2), message, 0, 0x5fa, 0);
			cm_RequestCopyEntityData(*(int*) (attacker_entity + 2), affected_entity->entity_id.s32, -0xf, 1);
			cm_RequestCopyEntityData(affected_entity->entity_id.s32, *(int*) (attacker_entity + 2), -0xf, 1);
		}
		he_FreeAction(duel_action);
	}
}
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if !defined(REBREW_GOLD)
#undef io_FormatTextBuffer
#endif
#if !defined(REBREW_GOLD)
#undef he_PostEntityMessage
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif
#if !defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef he_PostEntityMessage
#endif
#if defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((unsigned short* (*)(int) ) gm_LookupEntityRecordById)
#endif
#if defined(REBREW_GOLD)
#define he_PostEntityMessage ((int (*)(int, int, char*, unsigned char, int, char*)) he_PostEntityMessage)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if !defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((unsigned short* (*)(int) ) gm_LookupEntityRecordById)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
#if !defined(REBREW_GOLD)
#define he_PostEntityMessage ((void (*)(int, int, void*, int, int, void*)) he_PostEntityMessage)
#endif
#if !defined(REBREW_GOLD)
#define io_FormatTextBuffer ((void (*)(int, int, ...)) io_FormatTextBuffer)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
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
	attacker_entity = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_b0);
	affected_entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_b4.s32);
	if (((HE_ACTION_RECORD*) duel_action)->action_state == -2 || defender_entity == 0 || attacker_entity == 0 ||
		affected_entity == 0) {
		he_FreeAction(duel_action);
		if (*(int*) (duel_action + 0x74) != 0) {
			d2_CloseActionPopup(duel_action);
		}
		return;
	}
	if (((HE_ACTION_RECORD*) duel_action)->action_state == -1 ||
		(affected_entity->entity_state.c != 6 && affected_entity->entity_state.c != 7)) {
		((HE_ACTION_RECORD*) duel_action)->action_state = 2;
	}
	switch (((HE_ACTION_RECORD*) duel_action)->action_state) {
	case 0:
		d2_CreateActionPopupSlot(duel_action, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
		if (*(int*) (duel_action + 0x74) == 0) {
			he_FreeAction(duel_action);
			return;
		}
		d2_SetForm(*(int*) (*(int*) (duel_action + 0x74) + 8), 0);
		io_AppendText((char*) (0x1763), *attacker_entity, defender_entity->entity_index.u16);
		*(pos14_7f4c00*) (duel_action + 0x44) = gm_GameTime;
		*(pos14_7f4c00*) (duel_action + 0x52) = gm_GameTime;
		gm_AddTime(duel_action + 0x52, 0x18, 0, 0);
		d3snd_PlaySoundEffect(-7, 0, "_NACHRICHTEN_HS_20", 0);
		(((HE_ACTION_RECORD*) duel_action)->action_state)++;
		return;
	case 1:
		if (gm_CompareGameTime((void*) &gm_GameTime, action_record + 0x52) > 0) {
			d2_CloseActionPopup(duel_action);
			((HE_ACTION_RECORD*) duel_action)->action_state = 2;
			return;
		}
		if (he_ActivePromptActorId == *(int*) (*(int*) (duel_action + 0x74) + 8) && *&d2_DialogButtonAction != -1) {
			if (*&d2_DialogButtonAction == 2) {
				io_FormatTextBuffer(
					(int) message,
					0x1764,
					affected_entity->entity_index.u16,
					defender_entity->entity_index.u16
				);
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
			else if (*&d2_DialogButtonAction == 1) {
				io_FormatTextBuffer(
					(int) message,
					0x1765,
					affected_entity->entity_index.u16,
					defender_entity->entity_index.u16
				);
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
			d2_CloseActionPopup(duel_action);
			he_FreeAction(duel_action);
			return;
		}
		return;
	case 2:
		duel_score = gm_CalcSkillDuelScore((char*) attacker_entity, (char*) defender_entity, 4);
		if (1.0f <= gm_RandomFloat01() + duel_score) {
			io_FormatTextBuffer(
				(int) message,
				0x1764,
				affected_entity->entity_index.u16,
				defender_entity->entity_index.u16
			);
			attacker_entity_id = *(int*) (attacker_entity + 2);
			he_PostEntityMessage(attacker_entity_id, attacker_entity_id, message, 0, 0x5fa, 0);
			cm_RequestCopyEntityData(defender_entity->entity_id.s32, affected_entity->entity_id.s32, -0x14, 1);
		}
		else {
			io_FormatTextBuffer(
				(int) message,
				0x1765,
				affected_entity->entity_index.u16,
				defender_entity->entity_index.u16
			);
			he_PostEntityMessage(*(int*) (attacker_entity + 2), *(int*) (attacker_entity + 2), message, 0, 0x5fa, 0);
			cm_RequestCopyEntityData(*(int*) (attacker_entity + 2), affected_entity->entity_id.s32, -0xf, 1);
			cm_RequestCopyEntityData(affected_entity->entity_id.s32, *(int*) (attacker_entity + 2), -0xf, 1);
		}
		he_FreeAction(duel_action);
	}
}
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if !defined(REBREW_GOLD)
#undef io_FormatTextBuffer
#endif
#if !defined(REBREW_GOLD)
#undef he_PostEntityMessage
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif
#if !defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef he_PostEntityMessage
#endif
#if defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void he_StartFreeAction(void* u)
{
	((void (*)(void*)) he_FreeAction)(u);
}

#endif

#if !defined(REBREW_GOLDDETL)
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLD 0x005438e0 */
/* ADDRESS: GOLDTL 0x0054b810 */
/* ADDRESS: GOLDDE 0x0056f040 */
void he_RunFreeAction(char* u)
{
	he_FreeAction(u);
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

#endif
/* ADDRESS: GOLD 0x005438f0 */
/* ADDRESS: GOLDTL 0x0054b820 */
/* ADDRESS: GOLDDETL 0x00531cc0 */
/* ADDRESS: GOLDDE 0x005436a0 */
void he_StartFest(char* e)
{
	char buf[0xf8];
	ENTITY_SLOT* found;
	int i;

	((HE_ACTION_RECORD*) e)->action_state = 0;
	if ((e[0x78] & 4) != 0) {
		return;
	}
	*(FEST_CLOCK*) (e + 0x52) = (*(FEST_CLOCK*) &gm_GameTime);
	gm_AddTime((FEST_CLOCK*) (e + 0x52), 0x18, 0, 0);
	((HE_ACTION_RECORD*) e)->f_56.s16 = 0x14;
	((HE_ACTION_RECORD*) e)->f_58 = 0;
	if (((HE_ACTION_RECORD*) e)->f_c0 == 1) {
		for (i = 0; i < 4; i++) {
			found = gm_LookupEntityRecordById(*(int*) (e + 0xac + i * 4));
			if (found != 0) {
				buf[4] = 0x36;
				((HE_MESSAGE_HEADER*) buf)->f_8.s32 = found->entity_id.s32;
				((HE_MESSAGE_HEADER*) buf)->f_c.s32 = -1;
				*(int*) (buf + 0x68) = 1;
				*(FEST_CLOCK*) (buf + 0x58) = *(FEST_CLOCK*) (e + 0x52);
				*(int*) (buf + 0x6c) = ((HE_ACTION_RECORD*) e)->serial;
				if (found->entity_state.c == 6 || found->entity_state.c == 7) {
					buf[0x36] = 9;
				}
				else {
					buf[0x36] = 1;
				}
				cm_SendCopyEntityData((int) buf);
			}
		}
	}
	((void (*)(int, char*)) cm_SendSetHE)(0, e);
}

/* ADDRESS: GOLDDETL 0x00531de0 */
/* ADDRESS: GOLDDE 0x005437c0 */
void he_UpdateFest(Order* o)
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
		((void (*)(Order*)) he_FreeAction)(o);
		return;
	}
	if (o->flags & 4) {
		return;
	}
	gm_ResolveEntityById((void**) (&pl), 0, 0, o->owner);
	if (pl != 0) {
		g = ((Group * (*)(int, int, int, int) ) gm_QueryEntities)(pl->home, 1, 0, 0x17);
		if (g == 0) {
			o->stamp = (*&gm_GameTime);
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
		party.ent = ((Entity*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[o->ent]);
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
			io_FormatTextBuffer(msg, 0x1787, party.text);
			for (i = 0; i < party.count; i++) {
				k = party.members[i].value * 3 + 0x178f + gm_RandomMod(3);
				io_FormatTextBuffer(line, 0x1788, party.members[i].ent->slot, k);
				strcat(msg, line);
			}
			he_PostEntityMessage(party.ent->id, -1, msg, 0x20, 0x5fd, str_empty);
		}
		o->stamp = (*&gm_GameTime);
		((void (*)(int, Order*)) cm_SendSetHE)(-1, o);
		return;
	case 1:
		o->stamp = (*&gm_GameTime);
		((void (*)(int, Order*)) cm_SendSetHE)(-1, o);
		return;
	}
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x005320e0 */
void he_InitInvitation(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
	gm_AddTime(e + 0x52, 2, 0, 0);
	*(int*) (e + 0x70) = 0;
}

#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
#if defined(REBREW_GOLD)
#define d2_CreateActionPopupSlot ((int (*)(char*, int, int, char*, int)) d2_CreateActionPopupSlot)
#endif
/* ADDRESS: GOLDTL 0x0054bc90 */
/* ADDRESS: GOLDDETL 0x00532130 */
/* ADDRESS: GOLD 0x00543d10 */
/* ADDRESS: GOLDDE 0x00543ac0 */
void he_RunInvitation(char* action)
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
			d2_CloseActionPopup(invitation_action);
		}
		he_FreeAction(invitation_action);
		return;
	}
	if (((HE_ACTION_RECORD*) invitation_action)->f_bc == 0) {
		gm_ResolveEntityById(&host_building, 0, 0, *(unsigned int*) (invitation_action + 0x10));
		if (host_building == 0 ||
			(guest_list_object = ((
				 char* (*)(int, ...)
			 ) gm_QueryEntities)(((BUILDING_RECORD*) host_building)->object_list_head.u32, 1, 0, 0x17)) == 0 ||
			((BUILDING_RECORD*) host_building)->slot_index.u16 == 0xffff ||
			(host_entity =
				 (ENTITY_SLOT*) ((char*) &gm_EntitySlotTable +
								 (unsigned int) ((BUILDING_RECORD*) host_building)->slot_index.u16 * 0x21c)) == 0) {
			if (*(int*) (invitation_action + 0x74)) {
				d2_CloseActionPopup(invitation_action);
			}
			he_FreeAction(invitation_action);
			return;
		}
	}
	else if (((HE_ACTION_RECORD*) invitation_action)->f_bc == 1) {
		invitation_host_action = ((
			char* (*)(int, int, int, ...)
		) he_StartHandlungSearch)(2, 1, *(unsigned int*) (invitation_action + 0xc0), 0, 0x37);
		if (invitation_host_action == 0 ||
			(host_entity =
				 (ENTITY_SLOT*) ((char*) &gm_EntitySlotTable +
								 (unsigned int) ((HE_ACTION_RECORD*) invitation_host_action)->house * 0x21c)) == 0) {
			if (*(int*) (invitation_action + 0x74)) {
				d2_CloseActionPopup(invitation_action);
			}
			he_FreeAction(invitation_action);
			return;
		}
	}
	else {
		he_FreeAction(invitation_action);
		return;
	}
	guest_entity = (ENTITY_SLOT*) ((char*) &gm_EntitySlotTable +
								   (unsigned int) ((HE_ACTION_RECORD*) invitation_action)->house * 0x21c);
	if (guest_entity->entity_state.c != 6 && guest_entity->entity_state.c != 7) {
		((HE_ACTION_RECORD*) invitation_action)->action_state = 2;
	}
	switch (((HE_ACTION_RECORD*) invitation_action)->action_state) {
	case 0:
		d2_CreateActionPopupSlot(invitation_action, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
		if (*(int*) (invitation_action + 0x74) == 0) {
			he_FreeAction(invitation_action);
			return;
		}
		d2_SetForm(*(int*) (*(int*) (invitation_action + 0x74) + 8), 0);
		if (((HE_ACTION_RECORD*) invitation_action)->f_bc == 0) {
			io_AppendText(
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
			io_AppendText(
				(char*) (0x1771),
				((BUILDING_RECORD*) host_building)->slot_index.u16,
				guest_entity->entity_index.u16,
				invitation_action + 0xac,
				host_entity->entity_index.u16,
				guest_entity->entity_index.u16
			);
		}
		*(pos14_7f4c00*) (invitation_action + 0x44) = gm_GameTime;
		*(pos14_7f4c00*) (invitation_action + 0x52) = gm_GameTime;
		gm_AddTime(invitation_action + 0x52, 0x18, 0, 0);
		d3snd_PlaySoundEffect(-7, 0, "_NACHRICHTEN_HS_28", 0);
		(((HE_ACTION_RECORD*) invitation_action)->action_state)++;
		return;
	case 1:
		if (gm_CompareGameTime((char*) &gm_GameTime, invitation_action + 0x52) > 0) {
			d2_CloseActionPopup(invitation_action);
			(((HE_ACTION_RECORD*) invitation_action)->action_state)++;
			return;
		}
		if (he_ActivePromptActorId != *(int*) (*(int*) (invitation_action + 0x74) + 8)) {
			return;
		}
		guest_slot_or_removed_id = -1;
		if (*&d2_DialogButtonAction == -1) {
			return;
		}
		if (*&d2_DialogButtonAction == INVITATION_ACCEPT_ACTION) {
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
				io_FormatTextBuffer(text, 0x1785, guest_entity->entity_index.u16);
				((int (*)(int, int, char*, unsigned char, int, char*))
					 he_PostEntityMessage)(host_entity->entity_id.s32, -1, text, 0, 0x5ec, 0);
			}
		}
		else if (*&d2_DialogButtonAction == 1) {
			idx = 0;
			if (((HE_ACTION_RECORD*) action)->f_bc == 0) {
				for (; idx < 4; idx++) {
					if (*(int*) (guest_list_object + 0x1c + idx * 4) == guest_entity->entity_id.s32) {
						cm_BeginPacketFieldDelta(
							guest_list_object,
							((OBJECT_INSTANCE*) guest_list_object)->entity_id.u32
						);
						((int (*)(unsigned char, unsigned char, unsigned short, char*))
							 cm_AppendPacketFieldDelta)(4, 1, idx * 4 + 0x1c, (char*) &guest_slot_or_removed_id);
						cm_RequestChangeAttribute();
						break;
					}
				}
			}
			else {
				for (; idx < 4; idx++) {
					if (*(int*) (invitation_host_action + 0xac + idx * 4) == guest_entity->entity_id.s32) {
						*(int*) (invitation_host_action + 0xac + idx * 4) = -1;
						((int (*)(int, char*)) cm_SendSetHE)(0, action);
						break;
					}
				}
			}
			if (idx < 4) {
				io_FormatTextBuffer(text, 0x1786, guest_entity->entity_index.u16);
				((int (*)(int, int, char*, unsigned char, int, char*))
					 he_PostEntityMessage)(host_entity->entity_id.s32, -1, text, 0, 0x5ec, 0);
			}
		}
		d2_CloseActionPopup(action);
		he_FreeAction(action);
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
				io_FormatTextBuffer(text, 0x1785, guest_entity->entity_index.u16);
				((int (*)(int, int, char*, unsigned char, int, char*))
					 he_PostEntityMessage)(host_entity->entity_id.s32, -1, text, 0, 0x5ec, 0);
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
						((int (*)(unsigned char, unsigned char, unsigned short, char*))
							 cm_AppendPacketFieldDelta)(4, 1, idx * 4 + 0x1c, (char*) &guest_slot_or_removed_id);
						cm_RequestChangeAttribute();
						break;
					}
				}
			}
			else {
				for (idx = 0; idx < 4; idx++) {
					if (*(int*) (invitation_host_action + 0xac + idx * 4) == guest_entity->entity_id.s32) {
						*(int*) (invitation_host_action + 0xac + idx * 4) = -1;
						((int (*)(int, char*)) cm_SendSetHE)(0, action);
						break;
					}
				}
			}
			if (idx < 4) {
				io_FormatTextBuffer(text, 0x1786, guest_entity->entity_index.u16);
				((int (*)(int, int, char*, unsigned char, int, char*))
					 he_PostEntityMessage)(host_entity->entity_id.s32, -1, text, 0, 0x5ec, 0);
			}
		}
		he_FreeAction(action);
	}
}
#if defined(REBREW_GOLD)
#undef d2_CreateActionPopupSlot
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDTL 0x0054c240 */
/* ADDRESS: GOLDDETL 0x005326e0 */
/* ADDRESS: GOLDDE 0x00544070 */
/* ADDRESS: GOLD 0x005442c0 */
void he_StartPamphlet(u8* action)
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
		*(pos14_7f4c00*) clockPtr = gm_GameTime;
		*((u32*) (action + 0x84)) = cm_SendSetHE(-1, action);
		return;
	}

	if (he_StartHandlungSearch(1, 0, 0x35) != 0) {
		do {
			cnt++;
		} while (he_fn_Handlung() != 0);
		if (cnt > 4) {
			clockPtr = action + 0x52;
			*(pos14_7f4c00*) clockPtr = gm_GameTime;
			*((u32*) (action + 0x84)) = cm_SendSetHE(-1, action);
			return he_NotifyObjektMessage((void*) ((int) &gm_EntitySlotTable + 540 * (u32) * (u16*) (action + 8)));
		}
	}

	clockPtr = action + 0x52;
	*(pos14_7f4c00*) clockPtr = gm_GameTime;
	*(pos14_7f4c00*) (action + 0x44) = gm_GameTime;
	*(pos14_7f4c00*) (action + 0xac) = gm_GameTime;

	gm_AddTime(clockPtr, 0, 1, 0);
	gm_AddTime(action + 0xac, 0x18, 0, 0);

	gm_ModifyHealth(*((u32*) (((int) &gm_EntitySlotTable + 0x4) + 540 * (u32) * (u16*) (action + 8))), -1);

	{
		u32 ownerPtr = *((u32*) (((int) &gm_EntitySlotTable + 0x170) + 540 * (u32) * (u16*) (action + 8)));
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
			*((u32*) (((int) &gm_EntitySlotTable + 0x4) + 540 * (u32) * (u16*) (action + 8))),
			*((u32*) (action + 0xbc)),
			ownerId
		);
	}

	*((u32*) (action + 0xc4)) = (((int (*)(int)) gm_RandomMod)(0x300) & 0xffff);
	*((u32*) (action + 0xc8)) =
		*((u32*) ((int) &ai_SlotSearchStepTable + 4 * (u32) (((int (*)(int)) gm_RandomMod)(0x10) & 0xffff)));
	*((float*) (action + 0xd0)) =
		gm_GetEntitySkill((char*) ((int) &gm_EntitySlotTable + 540 * (u32) * (u16*) (action + 8)), 4);
	*((u32*) (action + 0xcc)) = 0x300;

	if (gm_HasActiveSpecialObject(target, 0x15c) != 0) {
		*(pos14_7f4c00*) clockPtr = gm_GameTime;
		*((u32*) (action + 0x84)) = cm_SendSetHE(-1, action);
		he_NotifyAction0x35Blocked(target, (void*) ((int) &gm_EntitySlotTable + 540 * (u32) * (u16*) (action + 8)));
		return;
	}

	he_NotifyAction0x35Success(target);
	*((u32*) (action + 0x84)) = cm_SendSetHE(0, action);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDDETL 0x005329a0 */
/* ADDRESS: GOLDDE 0x00544330 */
void he_RunAction53(char* e)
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
		he_FreeAction(e);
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
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 1, 0);
		((int (*)(int, char*)) cm_SendSetHE)(-1, e);
		return;
	}
	if (b != 0) {
		mult = (gm_HasActiveSpecialObject(b, 0x2c5) != 0) + 1;
	}
	idx = ((HE_ACTION_RECORD*) e)->f_c4.s32;
	i = 0;
	while (((HE_ACTION_RECORD*) e)->f_cc.s32 != 0 && i < 16) {
		if ((((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx].entity_index) != 0xffff &&
			(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx].entity_id) != ((HE_ACTION_RECORD*) e)->f_bc &&
			(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx].entity_type) < 10 &&
			(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx].health) > 0) {
			f = -gm_BlendWeights(
				((HE_ACTION_RECORD*) e)->f_d0.f32,
				gm_GetEntitySkill((char*) ((struct house*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx]), 4)
			);
			v = (int) (f * 10.0f + 1.0f) * mult;
			cm_RequestCopyEntityData(
				((HE_ACTION_RECORD*) e)->f_bc,
				(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx].entity_id),
				v,
				1
			);
		}
		i++;
		((HE_ACTION_RECORD*) e)->f_cc.s32 = ((HE_ACTION_RECORD*) e)->f_cc.s32 - 1;
		idx = (((HE_ACTION_RECORD*) e)->f_c8.s32 + idx) % 768;
	}
	((HE_ACTION_RECORD*) e)->f_c4.s32 = idx;
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	if (gm_CompareGameTime(e + 0xac, &gm_GameTime) == 1) {
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 1, 0, 0);
		return;
	}
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 1, 0);
	((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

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
	wealth_a = MAX(gm_CalcPersonWealth(*first_ent), 32000);
	wealth_b = MAX(gm_CalcPersonWealth(*second_ent), 32000);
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
void he_StartCourtship(char* e)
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
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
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
	f = he_StartHandlungSearch(1, 0, 0x41);
	for (; f != 0; f = he_fn_Handlung()) {
		if (f->f_b0 == a->entity_id.s32) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
			return;
		}
	}
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0x18, 0, 0);
	((HE_ACTION_RECORD*) e)->f_58 = 0;
	((HE_ACTION_RECORD*) e)->action_state = 0;
	e[0xb8] = 0;
	((HE_ACTION_RECORD*) e)->f_56.s16 = 8;
	e[0xb9] = gm_CalcWerbungSteps(((HE_ACTION_RECORD*) e)->f_ac.s32, ((HE_ACTION_RECORD*) e)->f_b0);
	e[0xba] = 0;
	he_RollTripletEventScores(e, (unsigned short*) a, (unsigned short*) b);
	e[0xbb] = 0;
	((HE_ACTION_RECORD*) e)->pending_command_id = -1;
	((int (*)(int, char*)) cm_SendSetHE)(0, e);
}

#pragma optimize("y", off)
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLD 0x00544a90 */
/* ADDRESS: GOLDTL 0x0054ca10 */
/* ADDRESS: GOLDDE 0x00544840 */
/* ADDRESS: GOLDDETL 0x00532eb0 */
void he_RunCourtship(char* action_record)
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
		eignung =
			gm_CanCourtEntity(((HE_ACTION_RECORD*) action_record)->f_ac.s32, ((HE_ACTION_RECORD*) action_record)->f_b0);
		if (eignung == -0x405) {
			*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
			io_FormatTextBuffer(text_buf, 0x42f6, zielperson->entity_index.u16);
			he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, text_buf, 1, 0x5f4, 0);
			break;
		}
		else if (eignung == -0x406) {
			*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
			io_FormatTextBuffer(text_buf, 0x42f7, zielperson->entity_index.u16);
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
			eltern_a = gm_LookupEntityRecordById(zielperson->f_60);
			ziel_ehepartner = gm_LookupEntityRecordById(zielperson->spouse_entity_id);
			if (eltern_a != 0 && eltern_a->health.u8 > 0 && zielperson->entity_state.u8 != 5) {
				io_FormatTextBuffer(zeile_buf, 0x1ceb, eltern_a->entity_index.u16, werber->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cee);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf2, zielperson->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cef, ziel_ehepartner->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf0, eltern_a->entity_index.u16);
			}
			else {
				io_FormatTextBuffer(zeile_buf, 0x1ceb, zielperson->entity_index.u16, werber->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cee);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf1);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cef, ziel_ehepartner->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf0, zielperson->entity_index.u16);
			}
			he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, zeile_buf, 1, 0x5f4, 0);
			goto Lneg;
		}
		if (eignung == 0) {
			if (werber->entity_state.u8 == 6) {
				ENTITY_SLOT* eltern_a2;
				eltern_a2 = gm_LookupEntityRecordById(zielperson->f_60);
				if (eltern_a2 != 0 && eltern_a2->health.u8 > 0 && zielperson->entity_state.u8 != 5) {
					io_FormatTextBuffer(zeile_buf, 0x1ceb, eltern_a2->entity_index.u16, werber->entity_index.u16);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cec);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf2, zielperson->entity_index.u16);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1ced);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf0, eltern_a2->entity_index.u16);
				}
				else {
					io_FormatTextBuffer(zeile_buf, 0x1ceb, zielperson->entity_index.u16, werber->entity_index.u16);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cec);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf1);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1ced);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf0, zielperson->entity_index.u16);
				}
				he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, zeile_buf, 1, 0x5f4, 0);
			}
			*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
			goto Lsend;
		}
		if (eignung == 1) {
			action_record[COURTSHIP_REQUIRED_STEPS_OFFSET] = gm_CalcWerbungSteps(
				((HE_ACTION_RECORD*) action_record)->f_ac.s32,
				((HE_ACTION_RECORD*) action_record)->f_b0
			);
			action_record[COURTSHIP_COMPLETED_STEPS_OFFSET] = action_record[COURTSHIP_COMPLETED_STEPS_OFFSET] + 1;
		}
		if (action_record[COURTSHIP_COMPLETED_STEPS_OFFSET] >= action_record[COURTSHIP_REQUIRED_STEPS_OFFSET]) {
			*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(1, action_record);
			return;
		}
		if (werber->entity_state.u8 == 6) {
			io_FormatTextBuffer(zeile_buf, 0x1cf3);
			rest_schritte = (int) action_record[COURTSHIP_REQUIRED_STEPS_OFFSET] -
							(int) action_record[COURTSHIP_COMPLETED_STEPS_OFFSET];
			io_FormatTextBuffer(
				zeile_buf + strlen(zeile_buf),
				0x1cf4,
				zielperson->entity_index.u16,
				0x5d,
				rest_schritte,
				0x5d
			);
			he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, zeile_buf, 0, 0x5f4, 0);
		}
		else if (werber->entity_state.u8 == 5) {
			action_record[COURTSHIP_COMPLETED_STEPS_OFFSET] =
				action_record[COURTSHIP_COMPLETED_STEPS_OFFSET] + (char) gm_RandomMod(2) + 1;
		}
		else if (gm_RandomMod(4) == 0) {
			action_record[COURTSHIP_COMPLETED_STEPS_OFFSET] = action_record[COURTSHIP_COMPLETED_STEPS_OFFSET] + 1;
		}
		*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) action_record)->f_56.u16 = 8;
		action_record[0xba] = 1;
		he_RollTripletEventScores(action_record, (unsigned char*) werber, (unsigned char*) zielperson);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = -1;
		cm_SendSetHE(0, action_record);
		return;
	}
	case 1:
		cm_SendLogAction("werbung");
		cm_BeginPacketFieldDelta(zielperson, zielperson->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, &werber->entity_id.s32);
		cm_AppendPacketFieldDelta(2, 1, 0x50, ((unsigned char*) werber) + 0x50);
		cm_RequestChangeAttribute();
		cm_BeginPacketFieldDelta(werber, werber->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, &zielperson->entity_id.s32);
		cm_RequestChangeAttribute();
		cm_RequestChangeBits(zielperson->entity_id.s32, 0x1c8, 4, 0x40000, 0);
		cm_RequestChangeBits(werber->entity_id.s32, 0x1c8, 4, 0x40000, 0);
		cm_SendTraceEnd("werbung");
		*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 1, 0);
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
			eltern_a = gm_LookupEntityRecordById(zielperson->f_60);
			ziel_ehepartner = gm_LookupEntityRecordById(zielperson->spouse_entity_id);
			if (eltern_a != 0 && eltern_a->health.u8 > 0 && zielperson->entity_state.u8 != 5) {
				io_FormatTextBuffer(zeile_buf, 0x1ceb, eltern_a->entity_index.u16, werber->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cee);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf2, zielperson->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cef, ziel_ehepartner->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf0, eltern_a->entity_index.u16);
			}
			else {
				io_FormatTextBuffer(zeile_buf, 0x1ceb, zielperson->entity_index.u16, werber->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cee);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf1, zielperson->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cef, ziel_ehepartner->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf0, zielperson->entity_index.u16);
			}
			he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, zeile_buf, 1, 0x5f4, 0);
		Lneg:
			*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
		Lsend:
			gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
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
				0x7f - gm_EntityRelationMatrix[werber->entity_index.u16][zielperson->entity_index.u16],
				1
			);
			cm_RequestCopyEntityData(
				zielperson->entity_id.s32,
				werber->entity_id.s32,
				0x7f - gm_EntityRelationMatrix[zielperson->entity_index.u16][werber->entity_index.u16],
				1
			);
			if (werber->entity_state.u8 == 6 || werber->entity_state.u8 == 5) {
				eltern_b2 = werber;
				if (werber->gender.u8 != 1) {
					eltern_b2 = zielperson;
				}
				io_FormatTextBuffer(arbeits_buf, 0x1d31, zielperson->entity_index.u16);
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
			((CM_CUTSCENE_PACKET_06*) nachricht)->f_34 = werber->entity_id.s32;
			((CM_CUTSCENE_PACKET_06*) nachricht)->f_38 = zielperson->entity_id.s32;
			nachricht[8] = 6;
			nachricht[0x26] = 0xb2;
			msg_record->f_14 = -1;
			nachricht[0x30] = 2;
			msg_record->f_c = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
			*(pos14_7f4c00*) (nachricht + 0x18) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (nachricht + 0x18), 2, 0, 0);
			((CM_CUTSCENE_PACKET_06*) nachricht)->f_1e = 0;
			if (msg_record->f_1c.u16 > 0x16) {
				msg_record->f_18 = msg_record->f_18 + 1;
				msg_record->f_1c.u16 = 0xb;
			}
			else if (msg_record->f_1c.u16 < 7) {
				msg_record->f_1c.u16 = 0xb;
			}
			action_record[0xbb] = 1;
			*(pos14_7f4c00*) (action_record + 0x52) = *(pos14_7f4c00*) (nachricht + 0x18);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = -1;
			cm_SendSetHE(4, action_record);
			cm_EnqueueStagedPacket(nachricht);
			return;
		}
	case 4:
		gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
		break;
	}
	return;
Learly:
	*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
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
	he_FreeAction(action_record);
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif
#pragma optimize("", on)

/* ADDRESS: GOLDDETL 0x00533c50 */
/* ADDRESS: GOLDDE 0x005455e0 */
void he_StartRandomEvent(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
	*(short*) (e + 0x56) = ((int (*)(int)) gm_RandomMod)(10) + 10;
	*(int*) (e + 0x58) = (unsigned short) ((int (*)(int)) gm_RandomMod)(0x3b);
	*(int*) (e + 0x5c) = 0;
}

/* ADDRESS: GOLDDETL 0x00533cb0 */
/* ADDRESS: GOLDDE 0x00545640 */
void he_RunAction0x42EntityMsg(char* action)
{
	if (((HE_ACTION_RECORD*) action)->action_state != -2) {
		gm_DispatchEntityMessage(action + 0xac);
	}
	((int (*)(int)) he_FreeAction)((int) action);
}

/* ADDRESS: GOLDDETL 0x00533ce0 */
/* ADDRESS: GOLDDE 0x00545670 */
void he_InitStreife(char* e)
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
	*(pos14_7f4c00*) (e + 0x44) = gm_GameTime;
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
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 0, 1);
	((HE_ACTION_RECORD*) e)->f_d8 = 0;
	e[0xdc] = 0;
	((HE_ACTION_RECORD*) e)->f_d4 = -1;
	((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, e);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDTL 0x0054da10 */
/* ADDRESS: GOLDDETL 0x00533eb0 */
/* ADDRESS: GOLDDE 0x00545840 */
/* ADDRESS: GOLD 0x00545a90 */
void he_UpdateRobberyAction(char* action)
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
		he_FreeAction(action);
		return;
	}
	if (((HE_ACTION_RECORD*) action)->flags.u8 & 4) {
		if (((HE_ACTION_RECORD*) action)->action_state != -2) {
			return;
		}
		he_FreeAction(action);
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
		((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, action);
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
			((OBJECT_INSTANCE * (*)(int, int, int, int) ) gm_QueryEntities)(ent->object_list_head.s32, 1, 0, 0x146);
		hits = 0;
		damage = 0;
		memberPtr = action + 0xc4;
		for (i = 4; i != 0; i--) {
			if (*(int*) memberPtr != -1) {
				actor = gm_LookupEntityRecordById(*(int*) memberPtr);
				if (actor != 0 && actor->character_instance.s32 != 0) {
					base = ((float) actor->slot_name.u8[2] * 0.023809524f + 1.0f);
					kind = (((int (*)(int)) gm_RandomMod)(4) & 0xffff) + 3;
					while (kind > 0) {
						damage += (((int (*)(int)) gm_RandomMod)((base + 1) * base) & 0xffff) + base * 2;
						kind--;
					}
					hits++;
					cm_SendCancelCharacterActions(*(int*) memberPtr);
					ch_StartMovement(*(int*) memberPtr, ent->entity_id.s32, targetSlot->entity_id.s32, 0, 0, "Streife");
					((void (*)(int, int, int, char*)) he_AssignActionSlot)(0, 0, actor->entity_index.u16, action);
				}
				else {
					*(int*) memberPtr = -1;
				}
			}
			memberPtr += 4;
		}
		if (flags) {
			he_FreeAction(action);
			return;
		}
		if (hits != 0) {
			dmg = gm_ConvertUnitsToAmount(damage, gm_ActiveTownIndex);
			io_FormatTextBuffer(buf, 0x1a6a, dmg);
			((void (*)(int, int, char*, int, int, int, int, int, int)) he_MessageBoxQuickjump)(
				*(int*) (gm_EntityIdField + ((HE_ACTION_RECORD*) action)->house * 0x21c),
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
				*(int*) (gm_EntityIdField + ((HE_ACTION_RECORD*) action)->house * 0x21c),
				-1,
				gm_ActiveTownIndex,
				dmg
			);
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, action);
		sprintf(text, "GOTO_START: %i", ent->entity_id.s32);
		return;
	case 0:
		ent = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (ent == 0) {
		ent0:
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			gm_AddTime(action + 0x52, 0, 1, 0);
			((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, action);
			return;
		}
		memberPtr = action + 0xc4;
		for (i = 4; i != 0; i--) {
			if (*(int*) memberPtr != -1) {
				actor = gm_LookupEntityRecordById(*(int*) memberPtr);
				if (actor != 0 && actor->character_instance.s32 != 0) {
					((void (*)(int, int, int, char*)) he_AssignActionSlot)(0, 0, actor->entity_index.u16, action);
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
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(2, action);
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
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(3, action);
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
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		((HE_ACTION_RECORD*) action)->f_d4 = -1;
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(3, action);
		return;
	case 3:
		i = ((HE_ACTION_RECORD*) action)->f_d8;
		if (i <= 3 && *(int*) (action + 0xb4 + i * 4) != -1) {
			if (gm_GetElapsedMinutes(action + 0x44, (char*) &gm_GameTime) > 0x1e0) {
				*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
				gm_AddTime(action + 0x52, 0, 2, 0);
				((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(1, action);
				return;
			}
			ent = gm_StartFilteredEntitySearch(1, 1, *(int*) (action + 0xb4 + ((HE_ACTION_RECORD*) action)->f_d8 * 4));
			((HE_ACTION_RECORD*) action)->f_d8 = ((HE_ACTION_RECORD*) action)->f_d8 + 1;
			if (ent == 0) {
				*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
				gm_AddTime(action + 0x52, 0, 2, 0);
				((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(1, action);
				return;
			}
			memberPtr = action + 0xc4;
			for (i = 4; i != 0; i--) {
				if (*(int*) memberPtr != -1) {
					actor = gm_LookupEntityRecordById(*(int*) memberPtr);
					if (actor != 0 && actor->character_instance.s32 != 0) {
						char gest[3][0x20] = {"gestik/kopf_kratzen", "gestik/durch_haar_fahr", "gestik/kinn_kratzen"};

						((void (*)(int, int, int, char*)) he_AssignActionSlot)(0, 0, actor->entity_index.u16, action);
						cm_SendCancelCharacterActions(*(int*) memberPtr);
						ch_StartMovement(*(int*) memberPtr, ent->entity_id.s32, -1, 0, 1, "Streife");
						((void (*)(int, char*, int)) cm_RequestPlayAnimation)(
							*(int*) memberPtr,
							gest[((int (*)(int)) gm_RandomMod)(3) & 0xffff],
							(((int (*)(int)) gm_RandomMod)(2) & 0xffff) + 1
						);
					}
					else {
						*(int*) memberPtr = -1;
					}
				}
				memberPtr += 4;
			}
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			gm_AddTime(action + 0x52, 0, 2, 0);
			((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(2, action);
			sprintf(text, "GOTO_NEXT: %i", ent->entity_id.s32);
			return;
		}
		if (gm_GetElapsedMinutes(action + 0x44, (char*) &gm_GameTime) > 0x1e0) {
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			gm_AddTime(action + 0x52, 0, 2, 0);
			((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(1, action);
			return;
		}
		((HE_ACTION_RECORD*) action)->f_d8 = 0;
		action[0xdc] = (action[0xdc] + 1);
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, action);
		return;
	default:
		return;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDDETL 0x00534770 */
/* ADDRESS: GOLDDE 0x00546100 */
void he_StartRazzia(char* o)
{
	if (o[0x78] & 2) {
		if (gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32) == 0) {
			*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 0, 1);
			((HE_ACTION_RECORD*) o)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, o);
		}
		*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 0, 1);
		((HE_ACTION_RECORD*) o)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, o);
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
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
			he_FreeAction(e);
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
						he_AssignActionSlot(own, 0, ((ENTITY_SLOT*) u)->entity_index.u16, e);
						cm_SendCancelCharacterActions(*(int*) p);
						ch_StartMovement(
							*(int*) p,
							((BUILDING_RECORD*) own)->entity_id.s32,
							-1,
							0,
							0,
							(char*) ADDR_6A5AD8
						);
					}
					else {
						*(int*) p = -1;
					}
				}
				p += 4;
				i--;
			} while (i != 0);
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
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
			slot = ((char* (*)(int, int, ...))
						gm_QueryEntities)(((BUILDING_RECORD*) own)->object_list_head.s32, 1, 0, 0x146);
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
							(char*) ADDR_6A5AD8
						);
						he_AssignActionSlot(own, 0, u->entity_index.u16, e);
					}
					else {
						*(int*) p = -1;
					}
				}
				p += 4;
				i--;
			} while (i != 0);
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
			if (n) {
				he_FreeAction(e);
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
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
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
			ownrow = (ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16];
			p = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house];
			limit = (gm_GetBuildingTechEffect((char*) own, 5, 1) * 0.01 + 1.0);
			other = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
			rec = ((char* (*)(int, int, ...))
					   gm_QueryEntities)(((BUILDING_RECORD*) other)->object_list_head.s32, 1, 0, 0xca);
			while (rec != 0) {
				if (*(int*) (rec + 0x2a) == own->entity_id.s32) {
					f = ((((OBJECT_INSTANCE*) rec)->f_37 + 100.0) * 0.01);
					break;
				}
				rec = gm_NextEntityQueryMatch();
			}
			if (gm_AllEntitiesControllable) {
				f = 5.0f;
			}
			if (f * 100.0f + (float) (((int (*)(int)) gm_RandomMod)(0x4b) & 0xffff) > limit * 125.0f) {
				memset(pkt, 0, sizeof(pkt));
				pkt[8] = 3;
				pkt[0x26] = 0xa2;
				*(int*) (pkt + 0x14) = own->entity_id.s32;
				pkt[0x30] = 2;
				pkt[0x7c] = 2;
				*(int*) (pkt + 0x0c) = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (pkt + 0x34) = *(int*) (p + 4);
				*(int*) (pkt + 0x38) = ownrow->entity_id.s32;
				i = 0;
				do {
					*(int*) (pkt + 0xc0 + i * 4) = -1;
					*(int*) (pkt + 0x80 + i * 4) = -1;
					i++;
				} while (i < 16);
				i = 0;
				for (p = (char*) ADDR_7F4E0C; (int) p < ADDR_85A20C; p += sizeof(ENTITY_RECORD)) {
					if (i >= 0x10 || i >= 6) {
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
					*(pos14_7f4c00*) (pkt + 0x18) = gm_GameTime;
					gm_AddTime((pos14_7f4c00*) (pkt + 0x18), 0, 0x1e, 0);
					((HE_ACTION_RECORD*) e)->f_b4.s32 = cm_EnqueueStagedPacket(pkt);
					*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
					gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 0, 1);
					((HE_ACTION_RECORD*) e)->action_state = 4;
					return;
				}
				other = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
				own = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
				m = gm_TransferAndSellAssets(
					(char*) own,
					other,
					(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house],
					(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16]
				);
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16].entity_state == 6 ||
					((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16].entity_state == 7) {
					io_FormatTextBuffer(text, 0x1c54, own, m);
					((void (*)(int, int, char*, int, int, int, int, char*, char*)) he_MessageBoxQuickjump)(
						((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16].entity_id,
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
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_state == 6 ||
					((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_state == 7) {
					io_FormatTextBuffer(text, 0x1c55, own->slot_index.u16, own, m);
					he_PostEntityMessage(
						((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_id,
						-1,
						text,
						0,
						0x5f0,
						0
					);
				}
				*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
				gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 0, 1);
				((HE_ACTION_RECORD*) e)->action_state = 1;
				return;
			}
			other = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
			m = cut_GetBuildingCombatType(other) + 0x1125;
			io_FormatTextBuffer(text, 0x114b, m, own->slot_index.u16, own, m);
			he_PostEntityMessage(
				((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_id,
				-1,
				text,
				0,
				0x5f0,
				0
			);
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16].entity_state == 6 ||
				((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16].entity_state == 7) {
				io_FormatTextBuffer(text, 0x1c56, own);
				((void (*)(int, int, char*, int, int, int, int, char*, char*)) he_MessageBoxQuickjump)(
					((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16].entity_id,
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
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 1, 0);
			((HE_ACTION_RECORD*) e)->action_state = 5;
		}
		return;
	case 5:
		if (cut_FindCutsceneById(((HE_ACTION_RECORD*) e)->f_b8)) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 5, 0);
			return;
		}
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 0, 1);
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
							(char*) ADDR_6A5AD8
						);
						he_AssignActionSlot(own, 0, ((ENTITY_SLOT*) u)->entity_index.u16, 0);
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
	he_FreeAction(e);
	return;
schedule_one_minute_update:
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 1, 0);
	((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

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

	*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
	((HE_ACTION_RECORD*) t)->action_state = 2;
	if ((t[0x78] & 2) == 0) {
		return;
	}
	firstEntity = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_ac.s32);
	secondEntity = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_b0);
	if (firstEntity == 0 || (firstEntity->f_1c8.s32 & 0x100) || secondEntity == 0 ||
		(secondEntity->f_1c8.s32 & 0x200)) {
		*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
		gm_AddTime((pos14_7f4c00*) (t + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) t)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, t);
		return;
	}
	if (((HE_ACTION_RECORD*) t)->f_b4.s32 != 0) {
		gm_AddTime((pos14_7f4c00*) (t + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) t)->f_58 = 0;
		if (secondEntity->entity_state.c == 6 || secondEntity->entity_state.c == 7) {
			io_FormatTextBuffer(buf, 0x1e18, firstEntity->entity_index.u16);
			he_PostEntityMessage(secondEntity->entity_id.s32, -1, buf, 0, 0x5fb, "_NACHRICHTEN_NEU_04");
		}
		impactValue = -4;
	}
	else {
		gm_AddTime((pos14_7f4c00*) (t + 0x52), 0x60, 0, 0);
		((HE_ACTION_RECORD*) t)->f_58 = 0;
		impactValue = -2;
		if (secondEntity->entity_state.c == 6 || secondEntity->entity_state.c == 7) {
			io_FormatTextBuffer(buf, 0x1d5b, firstEntity->entity_index.u16, firstEntity->entity_index.u16);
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
			gm_IncrementMissionActionCount((char*) firstEntity, 0xb);
		}
	}
	cm_RequestChangeBits(firstEntity->entity_id.s32, 0x1c8, 4, 0x100, 0);
	cm_RequestChangeBits(secondEntity->entity_id.s32, 0x1c8, 4, 0x200, 0);
	cm_RequestModifyHealth(firstEntity->entity_id.s32, impactValue);
}

/* ADDRESS: GOLDTL 0x0054f0c0 */
/* ADDRESS: GOLDDETL 0x00535560 */
/* ADDRESS: GOLDDE 0x00546ef0 */
void he_RunDuellChallenge(Order_54f0c0* o)
{
	char buf[0x100];
	Entity_54f0c0* a;
	Entity_54f0c0* b;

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
		((void (*)(Order_54f0c0*)) he_FreeAction)(o);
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
						io_FormatTextBuffer(buf, 0x1e19, a->slot);
						he_PostEntityMessage(b->id, -1, buf, 0, 0x5fb, 0);
					}
				}
				else if (o->mode == 2) {
					if (b->type == 6 || b->type == 7) {
						io_FormatTextBuffer(buf, 0x1e20, a->slot);
						he_PostEntityMessage(b->id, -1, buf, 0, 0x5fb, 0);
					}
				}
				else {
					cm_RequestCopyEntityData(a->id, b->id, -0x68, 1);
					if (b->type == 6 || b->type == 7) {
						io_FormatTextBuffer(buf, 0x1d5d, a->slot);
						he_PostEntityMessage(b->id, b->id, buf, 0, 0x5fb, 0);
					}
					if (a->type == 6 || a->type == 7) {
						io_FormatTextBuffer(buf, 0x1d5c, b->slot);
						he_PostEntityMessage(b->id, b->id, buf, 0, 0x5fb, 0);
					}
				}
			}
			o->stamp = (*&gm_GameTime);
			gm_AddTime(&o->stamp, 0, 2, 0);
			o->event = ((int (*)(int, Order_54f0c0*)) cm_SendSetHE)(-1, o);
		}
		break;
	}
}

/* ADDRESS: GOLDDETL 0x005357e0 */
/* ADDRESS: GOLDDE 0x00547170 */
void he_InitDuellIntro(char* o)
{
	*(pos14_7f4c00*) (o + 0x44) = gm_GameTime;
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 2, 0, 0);
}

/* ADDRESS: GOLDDETL 0x00535850 */
/* ADDRESS: GOLDDE 0x005471e0 */
void he_AcceptDuell(char* o, ENTITY_SLOT* a, ENTITY_SLOT* b)
{
	char buf[0x400];

	cm_RequestChangeBits(a->entity_id.s32, 0x1c8, 4, 0x400, 0);
	cm_RequestChangeBits(b->entity_id.s32, 0x1c8, 4, 0x400, 0);
	if (a->entity_state.c == 6 || a->entity_state.c == 7) {
		io_FormatTextBuffer(buf, 0x1d83, b->entity_index.u16, o + 0x52, b->entity_index.u16);
		he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, "_DUELL_INTRO_EVENT_DUELLANTEN_HS_00");
	}
	if (b->entity_state.c == 6 || b->entity_state.c == 7) {
		io_FormatTextBuffer(buf, 0x1d82, a->entity_index.u16, o + 0x52, a->entity_index.u16);
		he_PostEntityMessage(b->entity_id.s32, -1, buf, 0, 0x5fb, "_DUELL_INTRO_EVENT_DUELLANTEN_HS_00");
	}
	((void (*)(int, char*)) cm_SendSetHE)(2, o);
}

/* ADDRESS: GOLD 0x00547520 */
/* ADDRESS: GOLDTL 0x0054f4a0 */
/* ADDRESS: GOLDDETL 0x00535940 */
/* ADDRESS: GOLDDE 0x005472d0 */
void he_DeclineDuell(char* a0, ENTITY_SLOT* firstEntity, ENTITY_SLOT* secondEntity)
{
	Row_54f4a0 role;
	Row_54f4a0 slot;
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
		io_FormatTextBuffer(buf, 0x1d81, secondEntity->entity_index.u16, secondEntity->entity_index.u16, textId);
		he_PostEntityMessage(firstEntity->entity_id.s32, firstEntity->entity_id.s32, buf, 0, 0x5fb, 0);
		cm_RequestChangeBits(firstEntity->entity_id.s32, 0x1c8, 4, 0, 0x400);
		cm_RequestChangeBits(secondEntity->entity_id.s32, 0x1c8, 4, 0, 0x400);
	}
	if (secondEntity->f_166.u8 != 0) {
		if (srv_GetEntityOfficeSlot((unsigned char*) secondEntity, &role, &slot) != 0) {
			ret = role.v[1];
		}
		else {
			ret = ((unsigned short (*)(unsigned short)) gm_RandomMod)(3) + 1;
		}
	}
	amt_AdjustOfficeHoldersFavor(
		(unsigned char*) secondEntity,
		ret,
		-9 - (int) (gm_GetEntitySkill((char*) firstEntity, 4) * 8.0f) -
			(((unsigned short (*)(unsigned short)) gm_RandomMod)(8) & 0xffff)
	);
	cm_RequestCopyEntityData(firstEntity->entity_id.s32, secondEntity->entity_id.s32, -0x14, 1);
	*(pos14_7f4c00*) (a0 + 0x52) = gm_GameTime;
	((void (*)(int, char*)) cm_SendSetHE)(-1, a0);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
#if defined(REBREW_GOLD)
#define d2_CreateActionPopupSlot ((int (*)(char*, int, int, char*, int)) d2_CreateActionPopupSlot)
#endif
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
	duel_action = (char*) he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32);
	if (duel_action != 0) {
		second_duelist = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_b0);
		first_duelist = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_ac.s32);
	}
	state = ((HE_ACTION_RECORD*) o)->action_state;
	if (state != -1 && state != -2 && duel_action != 0 && second_duelist != 0 && first_duelist != 0) {
		switch (state) {
		case 1:
			if (gm_CompareGameTime(&gm_GameTime, o + 0x52) > 0) {
				he_DeclineDuell(duel_action, first_duelist, (unsigned char*) second_duelist);
				d2_CloseActionPopup(o);
				he_FreeAction(o);
				return;
			}
			if (he_ActivePromptActorId != *(int*) (*(int*) (o + 0x74) + 8)) {
				return;
			}
			if (d2_DialogButtonAction == -1) {
				return;
			}
			if (d2_DialogButtonAction == DUELL_ACCEPT_BUTTON) {
				he_AcceptDuell(duel_action, first_duelist, second_duelist);
			}
			else if (d2_DialogButtonAction == 1) {
				he_DeclineDuell(duel_action, first_duelist, (unsigned char*) second_duelist);
			}
			d2_CloseActionPopup(o);
			he_FreeAction(o);
			return;
		case 0:
			d2_CreateActionPopupSlot(o, 0, 0, "Special\\Beleidigung", 0x5ec);
			if (*(int*) (o + 0x74) != 0) {
				if (gm_InWorldHud != 2) {
					sb_PlayVoice(d3snd_SystemSampleBank, "NeueMessage_s_01", 1, 0x3f, 0x7f, 0, 0);
				}
				d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 1);
				io_AppendText((char*) (0x1d6c));
				d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 2);
				s.e = first_duelist;
				if (d2_BuildPersonStatusDesc(&s) != 0) {
					d2_DrawPersonTile(DUELL_WINDOW_WIDTH / 2 - 0x28, 0, d2_CurrentWindowId, &s);
					((D2_CONTROL_TL*) d2_Controls)[s.tile].value_05c = 1;
					((D2_CONTROL_TL*) d2_Controls)[s.tile].flags_1d0 = 3;
					((D2_CONTROL_TL*) d2_Controls)[s.tile].associated_object = s.e;
				}
				d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 3);
				io_AppendText(
					(char*) (0x1d6b),
					(int) ((HE_ACTION_RECORD*) duel_action)->f_b4.u16,
					(int) ((ENTITY_SLOT*) first_duelist)->entity_index.u16,
					(int) *(unsigned short*) (duel_action + 0xb6),
					(int) ((ENTITY_SLOT*) first_duelist)->entity_index.u16
				);
				*(pos14_7f4c00*) (o + 0x44) = gm_GameTime;
				*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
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
			d2_CloseActionPopup(o);
		}
		if (duel_action != 0) {
			*(pos14_7f4c00*) (duel_action + 0x52) = gm_GameTime;
			((void (*)(int, void*)) cm_SendSetHE)(-1, duel_action);
		}
	}
	he_FreeAction(o);
}
#if defined(REBREW_GOLD)
#undef d2_CreateActionPopupSlot
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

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
	*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;

	gm_AddTime(action + 0x52, 0x18, 0, 0);
	flags = ((HE_ACTION_RECORD*) action)->flags.u8;
	((HE_ACTION_RECORD*) action)->f_56.s16 = 6;
	((HE_ACTION_RECORD*) action)->f_58 = 0x1e;
	if ((flags & 2) == 0) {
		return;
	}
	challenger = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	target = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	if (challenger == 0 || target == 0) {
		if ((challenger->f_1c8.s32 & 0x400) != 0 || (target->f_1c8.s32 & 0x400) != 0) {
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;

			gm_AddTime(action + 0x52, 0, 2, 0);
			((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, action);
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
	score = score + ((double (*)(void)) gm_RandomFloat01)();
	if (score >= 1.0f) {
		cm_RequestChangeBits(challenger->entity_id.s32, 0x1c8, 4, 0x400, 0);
		cm_RequestChangeBits(target->entity_id.s32, 0x1c8, 4, 0x400, 0);
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;

		gm_AddTime(action + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) action)->f_56.s16 = 6;
		((HE_ACTION_RECORD*) action)->f_58 = 0x1e;
		if (challenger->entity_state.u8 == 6 || challenger->entity_state.u8 == 7) {
			char text[0x100];
			io_FormatTextBuffer(text, 0x1d83, target->entity_index.u16, action + 0x52, target->entity_index.u16);
			he_PostEntityMessage(
				challenger->entity_id.s32,
				challenger->entity_id.s32,
				text,
				0,
				0x5fa,
				(int) "_DUELL_INTRO_EVENT_DUELLANTEN_HS_00"
			);
		}
		((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(2, action);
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
		io_FormatTextBuffer(text, 0x1d81, target->entity_index.u16, target->entity_index.u16, label);
		he_PostEntityMessage(challenger->entity_id.s32, challenger->entity_id.s32, text, 0, 0x5fa, 0);
	}
	if (target->f_166.u8 != 0) {
		home = srv_GetEntityOfficeSlot((char*) target, tmp, tmp2);
		if (home != 0) {
			level = tmp[1];
		}
		else {
			level = (((int (*)(int)) gm_RandomMod)(3) & 0xffff) + 1;
		}
	}
	dmg = -9 - (int) (gm_GetEntitySkill((char*) challenger, 4) * 8.0f);
	dmg -= ((int (*)(int)) gm_RandomMod)(8) & 0xffff;
	amt_AdjustOfficeHoldersFavor((char*) target, level, dmg);
	cm_RequestCopyEntityData(target->entity_id.s32, challenger->entity_id.s32, -0x14, 1);
	*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;

	gm_AddTime(action + 0x52, 0, 2, 0);
	((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, action);
	return;
big:
	{
		int blk[0x3e];
		for (home = 0; home < 0x3e; home++) {
			blk[home] = 0;
		}
		blk[2] = target->entity_id.s32;
		blk[3] = blk[2];
		((HE_MESSAGE_HEADER*) blk)->f_4.u8 = 0x46;
		*((unsigned char*) blk + 0x36) = 9;
		blk[0x16] = ((HE_ACTION_RECORD*) action)->serial;
		gm_AdvanceGameTime((char*) &blk[10], target->entity_index.u16, 6, 0, 0);
		cm_SendCopyEntityData(blk);
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;

		gm_AddTime(action + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) action)->f_56.s16 = 6;
		((HE_ACTION_RECORD*) action)->f_58 = 0x1e;
		((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(1, action);
		cm_RequestChangeBits(challenger->entity_id.s32, 0x1c8, 4, 0x400, 0);
		cm_RequestChangeBits(target->entity_id.s32, 0x1c8, 4, 0x400, 0);
	}
}

/* ADDRESS: GOLDTL 0x0054fd60 */
/* ADDRESS: GOLDDETL 0x00536200 */
/* ADDRESS: GOLD 0x00547df0 */
/* ADDRESS: GOLDDE 0x00547ba0 */
void he_RunDuellCutscene(Order_54fd60* o)
{
	Entity_54fd60* a;
	Entity_54fd60* b;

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
#define PK ((CM_CUTSCENE_PACKET_04*) msg)
#define A PK->actor_entity_id = a->id;
#define S PK->sender_entity_id = *(int*) (gm_EntityIdField + (unsigned short) gm_LocalPlayerSlot * 0x21c);
#define T PK->target_entity_id = b->id;
#define K msg[8] = 4;
#define B msg[0x26] = 0xa2;
#define M PK->f_14 = -1;
#define E msg[0x30] = 2;
#define Z msg[0x7c] = 0;
#define V *(Stamp_54fd60*) (msg + 0x18) = (*(Stamp_54fd60*) &gm_GameTime);
#define Y PK->f_18 = (*(int*) &gm_GameTime);
#define H PK->game_time_hour = (*(int*) &gm_GameTimeHour);
#define L PK->game_time_slice_dword = gm_GameTimeSliceDword;
#define W PK->game_time_tail_word = gm_GameTimeTailWord;
				K B M E S A T Z V gm_AddTime((Stamp_54fd60*) (msg + 0x18), 0, 0x1e, 0);
				cm_EnqueueStagedPacket(msg);
			}
			cm_RequestChangeBits(a->id, 0x1c8, 4, 0, 0x400);
		}
		if (b != 0) {
			cm_RequestChangeBits(b->id, 0x1c8, 4, 0, 0x400);
		}
		o->stamp = (*(Stamp_54fd60*) &gm_GameTime);
		gm_AddTime(&o->stamp, 0, 2, 0);
		o->event = ((int (*)(int, Order_54fd60*)) cm_SendSetHE)(-1, o);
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
		o->stamp = (*(Stamp_54fd60*) &gm_GameTime);
		gm_AddTime(&o->stamp, 0, 2, 0);
		o->event = ((int (*)(int, Order_54fd60*)) cm_SendSetHE)(-1, o);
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
			o->stamp = (*(Stamp_54fd60*) &gm_GameTime);
			gm_AddTime(&o->stamp, 0, 2, 0);
			o->event = ((int (*)(int, Order_54fd60*)) cm_SendSetHE)(-1, o);
		}
		((void (*)(Order_54fd60*)) he_FreeAction)(o);
		return;
	}
#if defined(REBREW_GOLDDETL)
#undef gm_LocalPlayerSlot
#undef gm_EntityIdField
#endif
}
#undef W
#undef L
#undef H
#undef Y
#undef V
#undef Z
#undef E
#undef M
#undef B
#undef K
#undef T
#undef S
#undef A
#undef PK

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDDETL 0x00536540 */
/* ADDRESS: GOLDDE 0x00547ee0 */
void he_AllocRndGeselle(char* o)
{
	unsigned char* e;
	BUILDING_PROTOTYPE* t;

	e = 0;
	gm_ResolveEntityById((void**) (&e), 0, 0, ((HE_ACTION_RECORD*) o)->f_b0);
	if (e == 0) {
		he_FreeAction(o);
	}
	t = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e];
	((HE_ACTION_RECORD*) o)->f_bc = cm_RequestAssignWorker(e, 0, t->role_22f, 0);
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 6, 0);
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDDETL 0x005365f0 */
/* ADDRESS: GOLDDE 0x00547f90 */
void he_RunHireJourneymanAction(char* action)
{
	int target_id;
	int caller_id;
	char buf[0x200];
	char* journeyman;
	int role_str;

	caller_id = 0;
	target_id = 0;
	*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 4, 0);
	gm_ResolveEntityById((void**) (&target_id), 0, 0, ((HE_ACTION_RECORD*) action)->f_b0);
	gm_ResolveEntityById(0, 0, (void**) (&caller_id), ((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (((HE_ACTION_RECORD*) action)->action_state == -2 || target_id == 0) {
		he_FreeAction(action);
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
			io_FormatTextBuffer(
				buf,
				*(unsigned short*) (action + 0xb8),
				*(unsigned short*) journeyman,
				role_str,
				target_id
			);
			((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)(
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
		he_FreeAction(action);
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDDETL 0x00536770 */
/* ADDRESS: GOLDDE 0x00548110 */
void he_StartAction0x4b(char* u)
{
	char text[0x400];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;

	((HE_ACTION_RECORD*) u)->pending_command_id = -1;
	if (u[0x78] & 4) {
		return;
	}
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0x18, 0, 0);
	if (u[0x78] & 2) {
		b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_b0);
		a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (a == 0 || b == 0) {
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			((int (*)(int, char*)) cm_SendSetHE)(-1, u);
			return;
		}
		if (b->entity_state.c == 6 || b->entity_state.c == 7) {
			io_FormatTextBuffer(text, 0x1d64, a->entity_index.u16, (pos14_7f4c00*) (u + 0x52), a->entity_index.u16);
			((int (*)(int, int, char*, unsigned char, int, char*))
				 he_PostEntityMessage)(b->entity_id.s32, -1, text, 0, 0x5fb, "_NACHRICHTEN_HS_20");
		}
	}
	((int (*)(int, char*)) cm_SendSetHE)(0, u);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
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
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) u)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, u);
		}
		break;
	case -2:
	case -1:
		he_FreeAction(u);
		break;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00550480 */
void he_StartRaubritter(char* p)
{
	char* q;

	q = p + 0x52;
	*(pos14_7f4c00*) q = *(pos14_7f4c00*) &gm_GameTime;
	gm_AddTime(q, 0x18, 0, 0);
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
		return ((int (*)(int)) he_FreeAction)((int) a);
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
	*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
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
		return ((int (*)(int*)) he_FreeAction)(action);
	}
	return v;
}

/* ADDRESS: GOLDDETL 0x005369c0 */
/* ADDRESS: GOLDDE 0x005483a0 */
void he_InitEvent053(char* e)
{
	*(int*) (e + 0xb0) = -1;
	*(Rec14*) (e + 0x52) = *(Rec14*) (e + 0x44);
	*(short*) (e + 0x56) += ((int (*)(int)) gm_RandomMod)(4) + 2;
	*(int*) (e + 0x70) = 0;
}

/* ADDRESS: GOLDTL 0x005505b0 */
/* ADDRESS: GOLD 0x00548600 */
/* ADDRESS: GOLDDETL 0x00536a10 */
/* ADDRESS: GOLDDE 0x005483f0 */
void he_RunEvent053(int a)
{
#if defined(REBREW_GOLDDETL)
#define gm_CityDisplayNames ((char*) ((char*) gm_TownTable + 0x20))
#else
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
		((void (*)(void*)) he_FreeAction)((void*) a);
		return;
	}
	io_FormatTextBuffer(
		buf,
		0x10c2,
		gm_CityDisplayNames + gm_ActiveTownIndex * 0x2f4,
		(((int (*)(int)) gm_RandomMod)(3) & 0xffff) + 0x10c4
	);
	f.mask = 0x400080;
	f.b = 0;
	id = 0;
	q = ((char*) gm_SlotTableKindView);
	do {
		p = q - 2;
		if (*(unsigned short*) p != 0xffff && *(unsigned char*) (p + 8) >= 2 && (p[2] == 6 || p[2] == 7 || p[2] == 5)) {
			if (((int (*)(unsigned short*, int, HE_FAVOR_FILTER, int, float, int*))
					 ai_FindEntityInFavorRange)((unsigned short*) p, 4, f, 0, 100.0f, &found)) {
				gm_ResolveEntityById((void**) &id, 0, 0, found);
			}
			if (p[2] == 6 || p[2] == 7) {
				he_PostEntityMessage(*(int*) (p + 4), -1, buf, 0x20, 0x601, 0);
			}
			if (id != 0) {
				n = (int) (gm_CalcPersonWealth(*(unsigned short*) p) * 0.01f) *
					((((int (*)(int)) gm_RandomMod)(4) & 0xffff) + 2);
				cm_RequestTransferCurrencyNoKill(*(int*) (p + 4), -1, gm_ActiveTownIndex, n);
				if (p[2] == 6 || p[2] == 7) {
					io_FormatTextBuffer(msg, 0x10c3, id, n);
					he_PostEntityMessage(*(int*) (p + 4), -1, msg, 0, 0x5ff, 0);
				}
			}
		}
		q += 0x21c;
		id = 0;
	} while ((int) q < ((int) gm_EntitySlotTable + 0x65402));
	((void (*)(void*)) he_FreeAction)((void*) a);
#if defined(REBREW_GOLDDETL)
#undef gm_ActiveTownIndex
#undef gm_CityDisplayNames
#endif
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00550770 */
void he_StartMeisterpruefungPrompt(char* object)
{
	*(HE_TIMESTAMP_14*) (object + 0x52) = *(HE_TIMESTAMP_14*) (object + 0x44);
}

#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
#if defined(REBREW_GOLD)
#define d2_CreateActionPopupSlot ((int (*)(char*, int, int, char*, int)) d2_CreateActionPopupSlot)
#endif
/* ADDRESS: GOLDDETL 0x00536bd0 */
/* ADDRESS: GOLD 0x005487c0 */
/* ADDRESS: GOLDDE 0x005485b0 */
void he_RunMeisterpruefungPrompt(char* u)
{
	int v;

	if (((HE_ACTION_RECORD*) u)->action_state != -1 && ((HE_ACTION_RECORD*) u)->action_state != -2) {
		if (gm_CompareGameTime(&gm_GameTime, u + 0x44) == -1) {
			return;
		}
		switch (((HE_ACTION_RECORD*) u)->action_state) {
		case 0:
			v = (gm_CalcPersonWealth(((HE_ACTION_RECORD*) u)->house) * 0.03f);
			if (*(char**) (u + 0x74) == 0) {
				d2_CreateActionPopupSlot(u, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
			}
			d2_SetForm(*(int*) (*(char**) (u + 0x74) + 8), 0);
			io_AppendText((char*) ((int) str_dollar_C));
			io_AppendText((char*) (0x10b1), ((HE_ACTION_RECORD*) u)->house, v);
			((HE_ACTION_RECORD*) u)->action_state = 1;
			break;
		case 1:
			if (*(char**) (u + 0x74) == 0) {
				((HE_ACTION_RECORD*) u)->action_state = 0;
				return;
			}
			if (he_ActivePromptActorId != *(int*) (*(char**) (u + 0x74) + 8) || d2_DialogButtonAction == -1) {
				return;
			}
			if (d2_DialogButtonAction == PROMPT_ACCEPT_ACTION) {
				cm_RequestMoveCredits(
					*(int*) (gm_CityEntity + 4),
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_id,
					gm_ActiveTownIndex,
					(gm_CalcPersonWealth(((HE_ACTION_RECORD*) u)->house) * 0.03f)
				);
				gm_AdjustOfficeHoldersFavor(((HE_ACTION_RECORD*) u)->house, 8);
				d2_CloseActionPopup(u);
				he_FreeAction(u);
				return;
			}
			if (d2_DialogButtonAction == 1) {
				gm_AdjustOfficeHoldersFavor(((HE_ACTION_RECORD*) u)->house, -6);
				d2_CloseActionPopup(u);
				he_FreeAction(u);
			}
			break;
		}
	}
	else {
		if (*(char**) (u + 0x74) != 0) {
			d2_CloseActionPopup(u);
		}
		he_FreeAction(u);
	}
}
#if defined(REBREW_GOLD)
#undef d2_CreateActionPopupSlot
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDDETL 0x00536d70 */
/* ADDRESS: GOLDDE 0x00548750 */
void he_InitMeisterpruefDialog(char* e)
{
	*(Rec14*) (e + 0x52) = *(Rec14*) (e + 0x44);
	gm_AddTime(e + 0x52, 3, 0, 0);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
#if defined(REBREW_GOLD)
#define d2_CreateActionPopupSlot ((int (*)(char*, int, int, char*, int)) d2_CreateActionPopupSlot)
#endif
/* ADDRESS: GOLDDETL 0x00536db0 */
/* ADDRESS: GOLDDE 0x00548790 */
void he_RunMeisterpruefungExam(char* u)
{
	int t;
	struct msg_he_RunMeisterpruefungExam m;
	int v;

	if (((HE_ACTION_RECORD*) u)->action_state == -1 || ((HE_ACTION_RECORD*) u)->action_state == -2) {
		if (*(char**) (u + 0x74) != 0) {
			d2_CloseActionPopup(u);
		}
		he_FreeAction(u);
		return;
	}
	if (gm_CompareGameTime(&gm_GameTime, (pos14_7f4c00*) (u + 0x44)) == -1) {
		return;
	}
	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		t = gm_CalcPersonWealth(((HE_ACTION_RECORD*) u)->house);
		v = (t * 0.05f);
		((HE_ACTION_RECORD*) u)->f_b0 = v;
		if (*(char**) (u + 0x74) == 0) {
			d2_CreateActionPopupSlot(u, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
		}
		if (*(char**) (u + 0x74) == 0) {
			he_FreeAction(u);
			return;
		}
		d2_SetForm(*(int*) (*(char**) (u + 0x74) + 8), 0);
		io_AppendText((char*) ((int) "$C"));
		io_AppendText((char*) (0x10b4), ((HE_ACTION_RECORD*) u)->house, v);
		((HE_ACTION_RECORD*) u)->action_state = 1;
		break;
	case 1:
		if (gm_CompareGameTime(&gm_GameTime, (pos14_7f4c00*) (u + 0x52)) > 0) {
			d2_CloseActionPopup(u);
			he_FreeAction(u);
			return;
		}
		if (*(char**) (u + 0x74) == 0) {
			((HE_ACTION_RECORD*) u)->action_state = 0;
			return;
		}
		if (he_ActivePromptActorId != *(int*) (*(char**) (u + 0x74) + 8) || d2_DialogButtonAction == -1) {
			return;
		}
		if (d2_DialogButtonAction == EXAM_ACCEPT_BUTTON) {
			memset(&m, 0, sizeof(m));
			v = ((HE_ACTION_RECORD*) u)->f_b0;
			cm_RequestTransferCurrencyNoKill(
				((ENTITY_RECORD*) gm_CityEntity)->entity_id,
				((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_id,
				gm_ActiveTownIndex,
				v
			);
			m.kind = 0x56;
			m.target = -1;
			m.code = 0x11;
			m.who = 4;
			m.other = v;
			m.owner = ((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_id;
			cm_SendCopyEntityData(&m);
			d2_CloseActionPopup(u);
			he_FreeAction(u);
			return;
		}
		if (d2_DialogButtonAction == 1) {
			d2_CloseActionPopup(u);
			he_FreeAction(u);
			return;
		}
		break;
	}
}
#if defined(REBREW_GOLD)
#undef d2_CreateActionPopupSlot
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDDETL 0x00536fd0 */
/* ADDRESS: GOLDDE 0x005482c0 */
void he_InitAction0x56(char* u)
{
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0x18, 0, 0);
}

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
		(double) (((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) entity)->house].unk_07c[4]) * 0.5 + 64.0) {

		io_FormatTextBuffer(buf, 0x10b5, *(unsigned int*) (entity + 0xb0) * 2);
		((int (*)(int, int, char*, unsigned char, int, char*)) he_PostEntityMessage)(
			((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) entity)->house].entity_id,
			((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) entity)->house].entity_id,
			buf,
			0,
			0x5ff,
			0
		);
		cm_RequestMoveCredits(
			((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) entity)->house].entity_id,
			-1,
			gm_ActiveTownIndex,
			*(unsigned int*) (entity + 0xb0) * 2
		);
	}
	else {
		io_FormatTextBuffer(buf, 0x10b6, (int) (*(unsigned int*) (entity + 0xb0) * 0.5f));
		((int (*)(int, int, char*, unsigned char, int, char*)) he_PostEntityMessage)(
			((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) entity)->house].entity_id,
			((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) entity)->house].entity_id,
			buf,
			0,
			0x5ff,
			0
		);
		cm_RequestMoveCredits(
			((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) entity)->house].entity_id,
			-1,
			gm_ActiveTownIndex,
			(*(unsigned int*) (entity + 0xb0) * 0.5f)
		);
	}
done:
	((int (*)(char*)) he_FreeAction)(entity);
}

#if !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDDE 0x00548b70 */
void he_AllocSellObjekt(void* record)
{
	*(S14b*) ((char*) record + 0x52) = *(S14b*) ((char*) record + 0x44);
	if ((short) ((int (*)(int)) gm_RandomMod)(2) != 0) {
		((void (*)(void*)) he_FreeAction)(record);
	}
}

#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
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
				p = &((struct BUILDING_PROTOTYPE*) lpGebaeudePROT)[*c];
				if (gm_GetBuildingTypeCategory(*c) == 1 || p->category == 9) {
					list[n++] = c;
				}
			}
			if (n != 0) {
				sel = list[gm_RandomMod(n)];
				if (sel != 0) {
					r = gm_QueryEntities(*(int*) (sel + 0x5d), 2, 6, 0, 0x2a);
					if (r == 0) {
						r = gm_QueryEntities(*(int*) (sel + 0x5d), 2, 6, r, 0x116);
					}
					if (r != 0) {
						for (q = ((char* (*)()) gm_QueryEntities)(((OBJECT_INSTANCE*) r)->children, 1, 5); q != 0;
							 q = gm_NextEntityQueryMatch()) {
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
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_state == 6 &&
					amt != 0) {
					io_FormatTextBuffer(msg, 0x10b7, sel, amt);
					((void (*)(int, int, char*, int, int, int, int, int, int)) he_MessageBoxQuickjump)(
						((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_id,
						((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_id,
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
	he_FreeAction(e);
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00551010 */
/* ADDRESS: GOLDDETL 0x00537400 */
void he_AllocBuildingDamageEvent(char* u)
{
	*(pos14_7f4c00*) (u + 0x52) = *(pos14_7f4c00*) (u + 0x44);
	if ((unsigned short) ((int (*)(unsigned short)) gm_RandomMod)(2) != 0) {
		((void (*)(struct unit*)) he_FreeAction)((struct unit*) u);
	}
}

#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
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
		for (e = ((unsigned char* (*)(int, int, unsigned short) )
					  gm_StartFilteredEntitySearch)(1, 4, ((HE_ACTION_RECORD*) u)->house);
			 e != 0 && n < 16;
			 e = gm_FindNextFilteredEntity()) {
			if (gm_GetBuildingTypeCategory(*e) == 6) {
				cand[n++] = e;
			}
		}
		if (n != 0) {
			e = cand[gm_RandomMod(n)];
			if (e != 0) {
				gm_AdjustGebaeudeCondition(e, -0x32);
			}
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_state == 6) {
				io_FormatTextBuffer(text, 0x10b8, e);
				((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)(
					((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_id,
					((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_id,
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
	he_FreeAction(u);
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLD 0x00549140 */
/* ADDRESS: GOLDTL 0x00551160 */
/* ADDRESS: GOLDDETL 0x00537550 */
/* ADDRESS: GOLDDE 0x00548ef0 */
void he_ScheduleDelayedAction(char* o)
{
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 0x60, 0, 0);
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
					*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
					gm_AddTime((unsigned int*) (action + 0x52), 0, 2, 0);
					((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, void*)) cm_SendSetHE)(-1, action);
				}
			}
		}
		else {
			((void (*)(void*)) he_FreeAction)(action);
		}
	}
}

/* ADDRESS: GOLD 0x005491f0 */
/* ADDRESS: GOLDDETL 0x00537600 */
/* ADDRESS: GOLDDE 0x00549040 */
void he_StartPeriodicStipend(char* u)
{
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 5, 0);
}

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
			((int*) gm_EntityIdField)[((HE_ACTION_RECORD*) u)->house * 135],
			gm_ActiveTownIndex,
			((HE_ACTION_RECORD*) u)->f_ac.s32
		);
		if (--((HE_ACTION_RECORD*) u)->f_b0 == 0) {
			((void (*)(void*)) he_FreeAction)(u);
			return;
		}
		*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
		gm_AddTime(u + 0x52, 0x18, 0, 0);
		break;
	case -1:
	case -2:
		((void (*)(void*)) he_FreeAction)(u);
		break;
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x005512f0 */
void he_StartPeriodicApDrain(char* a1)
{
	*(pos14_7f4c00*) (a1 + 0x52) = gm_GameTime;
	gm_AddTime(a1 + 0x52, 0, 5, 0);
}

#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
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
		he_FreeAction(e);
		break;
	case 0:
		he_RegisterApEvent(
			((HE_ACTION_RECORD*) e)->house,
			txt_TextEntries[8400],
			-((HE_ACTION_RECORD*) e)->f_ac.s32,
			0
		);
		if (--((HE_ACTION_RECORD*) e)->f_b0 == 0) {
			he_FreeAction(e);
			break;
		}
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0x18, 0, 0);
		break;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLD 0x00549360 */
/* ADDRESS: GOLDTL 0x005513c0 */
/* ADDRESS: GOLDDETL 0x00537770 */
/* ADDRESS: GOLDDE 0x00549110 */
void he_InitAction0x5d(char* e)
{
	*(int*) (e + 0x70) = 0;
	*(int*) (e + 0xac) = 0;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLD 0x00549370 */
/* ADDRESS: GOLDDE 0x00549120 */
/* ADDRESS: GOLDTL 0x005513d0 */
/* ADDRESS: GOLDDETL 0x00537780 */
void he_RunChildBirth(char* action)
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

	entry = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house]);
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
				((CM_CUTSCENE_PACKET_07*) msg)->f_c = entry->entity_id.s32;
				((CM_CUTSCENE_PACKET_07*) msg)->f_34 = entry->entity_id.s32;
				((CM_CUTSCENE_PACKET_07*) msg)->f_38 = rec_id;
				((CM_CUTSCENE_PACKET_07*) msg)->pad_0[8] = 7;
				((CM_CUTSCENE_PACKET_07*) msg)->pad_26[0] = 0x20;
				((CM_CUTSCENE_PACKET_07*) msg)->f_14 = -1;
				((CM_CUTSCENE_PACKET_07*) msg)->pad_26[10] = 2;
				*(pos14_7f4c00*) (msg + 0x18) = gm_GameTime;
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
			((HE_ACTION_RECORD*) action)->f_52 += (((int (*)(int)) gm_RandomMod)(8) & 0xffff) + 1;
			return;
		}
		((HE_ACTION_RECORD*) action)->f_52 += 1;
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
			((HE_ACTION_RECORD*) action)->f_52 += 1;
			*(float*) (action + 0xac) = 0;
			return;
		}
		*(float*) (action + 0xac) = f * 0.1 + *(float*) (action + 0xac);
		return;
	}
tail:
	he_FreeAction(action);
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDTL 0x00551650 */
/* ADDRESS: GOLDDETL 0x00537a00 */
/* ADDRESS: GOLDDE 0x005493a0 */
/* ADDRESS: GOLD 0x005495f0 */
void he_AllocLevelTraining(char* e)
{
	int entry;

	entry = (int) ((struct unit * (*)(int, ...))
					   he_StartHandlungSearch)(2, 0, 0x5e, 2, (unsigned int) ((HE_ACTION_RECORD*) e)->house);
	while (entry != 0) {
		if (entry != (int) e) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, (unsigned char*) e);
			return;
		}
		entry = he_fn_Handlung();
	}
	((HE_ACTION_RECORD*) e)->action_state = 0;
	e[0xb8] = 0;
	((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, (unsigned char*) e);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLD 0x00549680 */
/* ADDRESS: GOLDTL 0x005516e0 */
/* ADDRESS: GOLDDETL 0x00537a90 */
/* ADDRESS: GOLDDE 0x00549430 */
void he_RunLevelTraining(char* t)
{
	char c;
	int a;
	int b;
	char buf[0x100];
	ENTITY_RECORD* e;
	ENTITY_SLOT* p;
	int h;

	if (((HE_ACTION_RECORD*) t)->action_state == -2 || ((HE_ACTION_RECORD*) t)->action_state == -1) {
		he_FreeAction(t);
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
		e = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) t)->house]);
		gm_GetJobTrainingAttributes(gm_MapEntityStatRange(*(unsigned char*) (t + 0xb0)), &a, &b);
		cm_BeginPacketFieldDelta((char*) e, e->entity_id);
		c = ((int (*)(int)) gm_RandomMod)(0x10) + 0x10;
		cm_AppendPacketFieldValue(1, 1, a + 0x80, &c);
		c = ((int (*)(int)) gm_RandomMod)(0x10) + 0x10;
		cm_AppendPacketFieldValue(1, 1, b + 0x80, &c);
		cm_RequestChangeAttribute();
		((void (*)(int, int)) cm_RequestSetEntityLevel)(e->entity_id, *(unsigned char*) (t + 0xb0));
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_ac.s32);
		if (p == 0) {
			*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
			((int (*)(int, char*)) cm_SendSetHE)(-1, t);
			return;
		}
		io_FormatTextBuffer(buf, 0x1a9c, e->entity_index, (e->gender ? 0x18f : 0x130) + *(unsigned char*) (t + 0xb0));
		h = p->entity_id.s32;
		he_PostEntityMessage(h, h, buf, 0, 0x5f4, 0);
		*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
		((int (*)(int, char*)) cm_SendSetHE)(-1, t);
		return;
	case 0:
		e = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) t)->house]);
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_ac.s32);
		if (p == 0) {
			*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
			((int (*)(int, char*)) cm_SendSetHE)(-1, t);
			return;
		}
		io_FormatTextBuffer(buf, 0x1a9b, e->entity_index);
		t[0xb8]++;
		((HE_ACTION_RECORD*) t)->f_56.s16 += 0x18;
		((int (*)(int, char*)) cm_SendSetHE)((unsigned char) t[0xb8] >= 3, t);
		he_RegisterApEvent(p->entity_index.u16, buf, 0, -((HE_ACTION_RECORD*) t)->f_b4.s32);
		return;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDDETL 0x00537d50 */
/* ADDRESS: GOLDDE 0x005496f0 */
void he_AllocApTraitAction(char* action)
{
	char* existing;

	for (existing = ((char* (*)(int, int, int, ...))
						 he_StartHandlungSearch)(2, 0, 0x5f, 2, ((HE_ACTION_RECORD*) action)->house);
		 existing != 0;
		 existing = he_fn_Handlung()) {
		if (existing != action) {
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, action);
			return;
		}
	}
	((HE_ACTION_RECORD*) action)->action_state = 0;
	action[0xba] = 0;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLD 0x005499c0 */
/* ADDRESS: GOLDDETL 0x00537dd0 */
/* ADDRESS: GOLDDE 0x00549770 */
void he_RunApTraitAction(char* t)
{
	char buf[0x100];
	ENTITY_RECORD* e;
	ENTITY_SLOT* p;
	ENTITY_TABLE_ENTRY* q;

	if (((HE_ACTION_RECORD*) t)->action_state == -2 || ((HE_ACTION_RECORD*) t)->action_state == -1) {
		he_FreeAction(t);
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
		e = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) t)->house]);
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_ac.s32);
		if (p == 0) {
			*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
			((int (*)(int, char*)) cm_SendSetHE)(-1, t);
			return;
		}
		gm_IncreaseEntitySkill(e, *(unsigned char*) (t + 0xb8));
		gm_IncreaseEntitySkill(e, *(unsigned char*) (t + 0xb9));
		io_FormatTextBuffer(buf, 0x1a9e, e->entity_index);
		((HE_ACTION_RECORD*) t)->action_state = (unsigned char) (++t[0xba]) >= 5;
		((HE_ACTION_RECORD*) t)->f_56.s16 += 0x18;
		he_RegisterApEvent(p->entity_index.u16, buf, 0, -((HE_ACTION_RECORD*) t)->f_b4.s32);
		return;
	case 1:
		e = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) t)->house]);
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_ac.s32);
		if (p == 0) {
			*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
			((int (*)(int, char*)) cm_SendSetHE)(-1, t);
			return;
		}
		io_FormatTextBuffer(buf, 0x1a9f, e->entity_index);
		he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, 0, 0x5f4, 0);
		q = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (p));
		if (q != 0) {
			(q->f_64)++;
		}
		*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
		((int (*)(int, char*)) cm_SendSetHE)(-1, t);
		return;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

static const float flt_252_0 = 252.0f;

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define he_FreeAction ((void (*)(HE_ACTION_he_AllocTalentBoost*)) he_FreeAction)
#endif
#if defined(REBREW_GOLD)
#define he_StartHandlungSearch ((HE_ACTION_he_AllocTalentBoost * (*)(int, ...)) he_StartHandlungSearch)
#endif
#if defined(REBREW_GOLD)
#define he_fn_Handlung ((HE_ACTION_he_AllocTalentBoost * (*)(void) ) he_fn_Handlung)
#endif
#if defined(REBREW_GOLD)
#define gm_AddTime ((void (*)(Time*, int, int, int)) gm_AddTime)
#endif
#if !defined(REBREW_GOLD)
#define he_StartHandlungSearch ((void* (*)(int, int, int, int, int) ) he_StartHandlungSearch)
#endif
#if !defined(REBREW_GOLD)
#define he_fn_Handlung ((void* (*)(void) ) he_fn_Handlung)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLD 0x00549bc0 */
/* ADDRESS: GOLDDE 0x00549970 */
void he_AllocTalentBoost(HE_ACTION_he_AllocTalentBoost* obj)
{
	HE_ACTION_he_AllocTalentBoost* otherAction;
	unsigned int idx;
	unsigned char type;
	unsigned char shade;
	unsigned char tilt;
	int t;

	idx = *(unsigned short*) ((unsigned char*) obj + 8);
	type = *(unsigned char*) ((unsigned char*) obj + 0xae);
	shade = g_770c00[type + idx * 0x21c];
	if (252.0f <= (float) shade) {
		he_FreeAction(obj);
		return;
	}
	{
		otherAction = he_StartHandlungSearch(2, 2, idx, 0, 0x60);
		while (otherAction != 0) {
			if (otherAction != obj) {
				he_FreeAction(obj);
				return;
			}
			otherAction = he_fn_Handlung();
		}
		idx = *(unsigned short*) ((unsigned char*) obj + 8);
		type = *(unsigned char*) ((unsigned char*) obj + 0xae);
		shade = g_770c00[type + idx * 0x21c];
		t = ((float) shade * 0.023809524f + 1.0f);
		tilt = t;
		tilt = (tilt + 2);
		tilt = (tilt * 2);
		*(unsigned char*) ((unsigned char*) obj + 0xac) = 0x15;
		*(int*) ((unsigned char*) obj + 0x70) = 0;
		*(unsigned char*) ((unsigned char*) obj + 0xad) = tilt;
		*(Time*) ((unsigned char*) obj + 0x52) = g_770ae0;
		if (g_6f2448 != 0) {
			gm_AddTime((Time*) ((unsigned char*) obj + 0x52), 0, 0, 1);
		}
		else {
			gm_AddTime((Time*) ((unsigned char*) obj + 0x52), 5, 0, 0);
		}
		*(Time*) ((unsigned char*) obj + 0x44) = g_770ae0;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif
#if !defined(REBREW_GOLD)
#undef he_fn_Handlung
#endif
#if !defined(REBREW_GOLD)
#undef he_StartHandlungSearch
#endif
#if defined(REBREW_GOLD)
#undef gm_AddTime
#endif
#if defined(REBREW_GOLD)
#undef he_fn_Handlung
#endif
#if defined(REBREW_GOLD)
#undef he_StartHandlungSearch
#endif
#if defined(REBREW_GOLD)
#undef he_FreeAction
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define he_FreeAction ((void (*)(HE_ACTION_he_AllocTalentBoost*)) he_FreeAction)
#endif
#if defined(REBREW_GOLD)
#define he_StartHandlungSearch ((HE_ACTION_he_AllocTalentBoost * (*)(int, ...)) he_StartHandlungSearch)
#endif
#if defined(REBREW_GOLD)
#define he_fn_Handlung ((HE_ACTION_he_AllocTalentBoost * (*)(void) ) he_fn_Handlung)
#endif
#if defined(REBREW_GOLD)
#define gm_AddTime ((void (*)(Time*, int, int, int)) gm_AddTime)
#endif
#if !defined(REBREW_GOLD)
#define he_StartHandlungSearch ((void* (*)(int, int, int, int, int) ) he_StartHandlungSearch)
#endif
#if !defined(REBREW_GOLD)
#define he_fn_Handlung ((void* (*)(void) ) he_fn_Handlung)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDTL 0x00551c20 */
/* ADDRESS: GOLDDETL 0x00537fd0 */
void he_AllocTalentBoost(char* obj)
{
	char* otherAction;
	unsigned int idx;
	unsigned char type;
	unsigned char shade;
	unsigned char tilt;
	int t;

	idx = ((HE_ACTION_RECORD*) obj)->house;
	type = ((HE_ACTION_RECORD*) obj)->f_ac.u8[2];
	shade = *(unsigned char*) (type + idx * 0x21c + TB_SHADE_TABLE);
	if (*(float*) TB_SHADE_LIMIT <= (float) shade) {
		he_FreeAction(obj);
		return;
	}
	{
		otherAction = he_StartHandlungSearch(2, 2, idx, 0, 0x60);
		while (otherAction != 0) {
			if (otherAction != obj) {
				he_FreeAction(obj);
				return;
			}
			otherAction = he_fn_Handlung();
		}
		idx = ((HE_ACTION_RECORD*) obj)->house;
		type = ((HE_ACTION_RECORD*) obj)->f_ac.u8[2];
		shade = *(unsigned char*) (type + idx * 0x21c + TB_SHADE_TABLE);
		t = ((float) shade * 0.023809524f + 1.0f);
		tilt = t;
		tilt = (tilt + 2);
		tilt = (tilt * 2);
		((HE_ACTION_RECORD*) obj)->f_ac.u8[0] = 0x15;
		((HE_ACTION_RECORD*) obj)->action_state = 0;
		((HE_ACTION_RECORD*) obj)->f_ac.u8[1] = tilt;
		*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
		if (gm_AllEntitiesControllable != 0) {
			gm_AddTime(obj + 0x52, 0, 0, 1);
		}
		else {
			gm_AddTime(obj + 0x52, 5, 0, 0);
		}
		*(pos14_7f4c00*) (obj + 0x44) = gm_GameTime;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif
#if !defined(REBREW_GOLD)
#undef he_fn_Handlung
#endif
#if !defined(REBREW_GOLD)
#undef he_StartHandlungSearch
#endif
#if defined(REBREW_GOLD)
#undef gm_AddTime
#endif
#if defined(REBREW_GOLD)
#undef he_fn_Handlung
#endif
#if defined(REBREW_GOLD)
#undef he_StartHandlungSearch
#endif
#if defined(REBREW_GOLD)
#undef he_FreeAction
#endif

#endif
#pragma optimize("y", off)
/* Sends one behaviour event to the server when its delay has elapsed. */
/* ADDRESS: GOLDTL 0x00551d50 */
/* ADDRESS: GOLDDETL 0x00538100 */
/* ADDRESS: GOLDDE 0x00549aa0 */
void he_RunTalentBoost(char* actionRecord)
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
	int fn;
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
		row = (ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[index];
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
				fn = 0xf8;
				fp = packet;
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (fp);
					int fill_len_ = (int) (fn);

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
					mov ebx, fn          ; ebx = byte count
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
				((HE_MESSAGE_HEADER*) packet)->f_8.s32 = row->entity_id.s32;
				((HE_MESSAGE_HEADER*) packet)->game_time = (*(int*) &gm_GameTime);
				((HE_MESSAGE_HEADER*) packet)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
				((HE_MESSAGE_HEADER*) packet)->game_time_slice = gm_GameTimeSliceDword;
				((HE_MESSAGE_HEADER*) packet)->game_time_tail.s16 = gm_GameTimeTailWord;
				packet[4] = 0x6a;
				((HE_MESSAGE_HEADER*) packet)->f_c.s32 = -1;
				packet[0x36] = 9;
				packet[0x58] = ((HE_ACTION_RECORD*) actionRecord)->f_ac.u8[2];
				*(int*) (packet + 0x5c) = value;
				cm_SendCopyEntityData(packet);
			}
			else {
				sprintf(msg, "tal_0%i", byte);
				io_FormatTextBuffer(buf, (int) "%s%s", 0x16f2, ((HE_ACTION_RECORD*) actionRecord)->f_ac.u8[2] + 0x16f3);
				id = ((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) actionRecord)->house].entity_id;
				((void (*)(int, int, char*, unsigned char, int, char*))
					 he_PostEntityMessage)(id, id, buf, 0, 0x5fd, msg);
			}
		}
		cm_RequestUpdateResidenceDecor(row->entity_id.s32);
		((void (*)(void*)) he_FreeAction)(actionRecord);
		return;
	}
	((void (*)(void*)) he_FreeAction)(actionRecord);
}
#pragma optimize("", on)

/* ADDRESS: GOLDTL 0x00551f90 */
/* ADDRESS: GOLDDETL 0x00538340 */
/* ADDRESS: GOLDDE 0x00549ce0 */
void he_RunPlagueSpread(Order_551f90* o)
{
	char m[0xf8];
	char* fill;
	int n;
	Player_551f90* p;
	int i;

	o->stamp = (*&gm_GameTime);
	n = 0x100;
	i = gm_RandomMod(0x100);
	do {
		p = &((Player_551f90*) lpGebaeudeINST)[i];
		if (((char) ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->kind].category) == 7) {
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
			((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
			m[4] = 0x78;
			m[0x36] = 9;
			*(pos14_7f4c00*) (m + 0x28) = (*&gm_GameTime);
			for (i = 0; i < 0x300; i++) {
				if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 6 ||
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 7) {
					((HE_MESSAGE_HEADER*) m)->f_8.s32 = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id;
					cm_SendCopyEntityData(m);
				}
			}
			o->ev[0] = cm_SendAllocCharacter(0xe, p->id, -1, 0x12, 0, 0, "PEST");
			o->ev[1] = cm_SendAllocCharacter(0xe, p->id, -1, 0x12, 0, 0, "PEST");
			o->ev[2] = cm_SendAllocCharacter(0xe, p->id, -1, 0x12, 0, 0, "PEST");
			o->ev[3] = cm_SendAllocCharacter(0xe, p->id, -1, 0x12, 0, 0, "PEST");
			o->player = p->id;
			gm_AddTime(&o->stamp, 0, 1, 0);
			o->event = ((int (*)(int, Order_551f90*)) cm_SendSetHE)(0, o);
			he_BroadcastPlagueOutbreak();
			return;
		}
		n--;
		i = (i + 1) % 256;
	} while (n != 0);
	o->event = ((int (*)(int, Order_551f90*)) cm_SendSetHE)(-1, o);
}

/* ADDRESS: GOLDDETL 0x005385d0 */
/* ADDRESS: GOLDDE 0x00549f70 */
void he_AllocPlagueEvent(char* o)
{
	char* p;

	if (o[0x78] & 4) {
		return;
	}
	for (p = he_StartHandlungSearch(1, 0, 0x59); p != 0; p = he_fn_Handlung()) {
		if (p != o) {
			*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) o)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, o);
			return;
		}
	}
	((HE_ACTION_RECORD*) o)->action_state = 5;
	*(pos14_7f4c00*) (o + 0x52) = *(pos14_7f4c00*) (o + 0x44);
	((HE_ACTION_RECORD*) o)->pending_command_id = -1;
	((int (*)(int, char*)) cm_SendSetHE)(5, o);
}

/* ADDRESS: GOLD 0x0054a270 */
/* ADDRESS: GOLDTL 0x005522d0 */
/* ADDRESS: GOLDDETL 0x00538680 */
/* ADDRESS: GOLDDE 0x0054a020 */
void he_RunPlagueEvent(char* ev)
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
		((void (*)(void*)) he_FreeAction)(ev);
		return;
	}
	if (((HE_ACTION_RECORD*) ev)->flags.u8 & 4) {
		return;
	}
	if (((HE_ACTION_RECORD*) ev)->pending_command_id != -1 && !cm_GetCommandStatus(*(unsigned int*) (ev + 0x84))) {
		return;
	}
	if (((HE_ACTION_RECORD*) ev)->action_state == 5) {
		he_RunPlagueSpread(ev);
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
		*(unsigned int*) (ev + 0x84) = ((unsigned int (*)(int, void*)) cm_SendSetHE)(1, ev);
		break;
	case 1:
		slot_no = *(unsigned int*) (ev + 0xb0);
		n = 0x100;
		do {
			bit_hi = 0;
			rec = (BUILDING_RECORD*) (((char*) lpGebaeudeINST) + slot_no * 0xa9);
			sel = &((BUILDING_PROTOTYPE*) ((char*) lpGebaeudePROT))[rec->type.u8].category;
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
			*(unsigned int*) (ev + 0x84) = ((unsigned int (*)(int, void*)) cm_SendSetHE)(-1, ev);
			return;
		}
		io_FormatTextBuffer(buf, "EvtPest: next target = %G", rec);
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
		*(unsigned int*) (ev + 0x84) = ((unsigned int (*)(int, void*)) cm_SendSetHE)(2, ev);
		break;
	case 2:
		gm_ResolveEntityById((char**) &rec, 0, 0, ((HE_ACTION_RECORD*) ev)->f_cc.u32);
		gm_AddTime(ev + 0x52, 0, 5, 0);
		if (!rec) {
			*(unsigned int*) (ev + 0x84) = ((unsigned int (*)(int, void*)) cm_SendSetHE)(-1, ev);
			return;
		}
		for (i = 0; i < 4; i++) {
			p = gm_LookupEntityRecordById(*(unsigned int*) (ev + 0xbc + i * 4));
			if (p && !gm_IsEntityAtBuilding(p, (char*) rec)) {
				*(unsigned int*) (ev + 0x70) = 2;
				gm_AddTime(ev + 0x52, 0, 5, 0);
				*(unsigned int*) (ev + 0x84) = ((unsigned int (*)(int, void*)) cm_SendSetHE)(2, ev);
				return;
			}
		}
		if (rec->slot_index.u16 != 0xffff) {
			slot = (char*) gm_EntitySlotTable + rec->slot_index.u16 * 0x21c;
			i = 0;
			left = 0;
			found = 0;
			best = 1000.0f;
			for (n = 0; n < 16; n++) {
				picks[n] = -1;
			}
			nent = 0;
			ent = (char*) gm_EntitySlotTable + 0x16c;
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
			} while ((int) ent < (int) ((char*) gm_EntitySlotTable + 0x6556c));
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
				scores[n] = gm_ApplyPlagueInfection((char*) gm_EntitySlotTable + picks[n] * 0x21c);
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
				he_NotifyPlagueInfection(slot, (char*) rec);
			}
			for (n = 0; n < count; n++) {
				if (scores[n] < 1000.0f) {
					he_ResolveAccidentOutcome(
						ev,
						(char*) gm_EntitySlotTable + picks[n] * 0x21c,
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
			gm_ResolveEntityById((char**) &rec, 0, 0, ((HE_ACTION_RECORD*) ev)->f_d0.u32);
			if (!rec) {
				*(unsigned int*) (ev + 0x84) = ((unsigned int (*)(int, void*)) cm_SendSetHE)(-1, ev);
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
			*(unsigned int*) (ev + 0x84) = ((unsigned int (*)(int, void*)) cm_SendSetHE)(3, ev);
			return;
		}
		*(unsigned int*) (ev + 0x84) = ((unsigned int (*)(int, void*)) cm_SendSetHE)(1, ev);
		break;
	case 3: /* wait at target */
		gm_AddTime(ev + 0x52, 0, 5, 0);
		gm_ResolveEntityById((char**) &rec, 0, 0, ((HE_ACTION_RECORD*) ev)->f_d0.u32);
		if (!rec) {
			*(unsigned int*) (ev + 0x84) = ((unsigned int (*)(int, void*)) cm_SendSetHE)(-1, ev);
			return;
		}
		for (i = 0; i < 4; i++) {
			p = gm_LookupEntityRecordById(*(unsigned int*) (ev + 0xbc + i * 4));
			if (p && !gm_IsEntityAtBuilding(p, (char*) rec)) {
				*(unsigned int*) (ev + 0x70) = 3;
				gm_AddTime(ev + 0x52, 0, 5, 0);
				*(unsigned int*) (ev + 0x84) = ((unsigned int (*)(int, void*)) cm_SendSetHE)(3, ev);
				return;
			}
		}
		*(unsigned int*) (ev + 0x84) = ((unsigned int (*)(int, void*)) cm_SendSetHE)(-1, ev);
		return;
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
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
		he_FreeAction(p);
		return;
	}
	for (i = 0; i < 6; i++) {
		((int*) (p + 0xac))[i] = -1;
	}
	p[0xd2] = 0;
	*(pos14_7f4c00*) (p + 0xc4) = (*&gm_GameTime);
	*(pos14_7f4c00*) (p + 0x52) = (*&gm_GameTime);
	gm_AddTime((pos14_7f4c00*) (p + 0x52), 0, 2, 0);
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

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

	elapsed_minutes_or_credit_amount = gm_GetElapsedMinutes((char*) event + 0xc4, (char*) ADDR_7F4C00);
	victim_entity_or_total_yield = 0;
	thief_index_or_remaining_count = 0;
	thief_entity_or_converted_amount = 0;
	acting_entity = (int) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_d4);
	building_or_skill_or_search_budget = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_10);
	source_entity = acting_entity;
	if (building_or_skill_or_search_budget != 0 &&
		*(unsigned short*) (building_or_skill_or_search_budget + 0x27) != 0xffff) {
		acting_entity = *(unsigned short*) (building_or_skill_or_search_budget + 0x27) * 0x21c + ADDR_7F4CA0;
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
		*(pos14_7f4c00*) (event + 0x52) = gm_GameTime;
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
			building_type_or_search_result =
				building_types_or_candidates[((int (*)(unsigned short)) gm_RandomMod)(5) & 0xffff];
			if (target_building_or_prototype != 0) {
				building_or_skill_or_search_budget =
					(thief_entity_or_converted_amount->slot_name.u8[2] * 0.023809524f + 1.0f);
				building_type_or_search_result =
					(((int (*)(unsigned short)) gm_RandomMod)(
						 ((building_or_skill_or_search_budget + 1) * building_or_skill_or_search_budget)
					 ) &
					 0xffff) +
					building_or_skill_or_search_budget * 2;
				building_type_or_search_result *= 2;
				elapsed_minutes_or_credit_amount =
					gm_ConvertUnitsToAmount(building_type_or_search_result, gm_ActiveTownIndex);
				if (*(char*) (event + 0xd8) != 0) {
					victim_entity_or_total_yield = 0;
					building_or_skill_or_search_budget = 0x20;
					do {
						slot_offset_or_attempts_or_tech_bonus =
							((int (*)(unsigned short)) gm_RandomMod)(0x300) & 0xffff;
						building_or_skill_or_search_budget -= 1;
						if (*(unsigned short*) (slot_offset_or_attempts_or_tech_bonus * 0x21c + ADDR_7F4CA0) !=
								0xffff &&
							*(unsigned char*) (slot_offset_or_attempts_or_tech_bonus * 0x21c + ADDR_7F4CA8) > 0 &&
							*(unsigned char*) (slot_offset_or_attempts_or_tech_bonus * 0x21c + ADDR_7F4CA2) < 10 &&
							*(char*) (slot_offset_or_attempts_or_tech_bonus * 0x21c + ADDR_7F4E05) != 2 &&
							*(char*) (slot_offset_or_attempts_or_tech_bonus * 0x21c + ADDR_7F4E05) != 1 &&
							*(int*) (slot_offset_or_attempts_or_tech_bonus * 0x21c + ADDR_7F4CA4) !=
								*(int*) (source_entity + 4) &&
							(victim_entity_or_total_yield = slot_offset_or_attempts_or_tech_bonus * 0x21c + ADDR_7F4CA0,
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
						if (skill_gap_or_type_or_query > (((int (*)(unsigned short)) gm_RandomMod)(0x7e) & 0xffff)) {
							if (*(char*) (victim_entity_or_total_yield + 2) == 6 ||
								*(char*) (victim_entity_or_total_yield + 2) == 7) {
								io_FormatTextBuffer(message_buffer, 0x19f3);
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
							if (*(char*) (victim_entity_or_total_yield + 2) == 6 ||
								*(char*) (victim_entity_or_total_yield + 2) == 7) {
								io_FormatTextBuffer(message_buffer, 0x19f2, elapsed_minutes_or_credit_amount);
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
				target_building_or_prototype =
					(unsigned char*) lpGebaeudePROT + skill_gap_or_type_or_query + skill_gap_or_type_or_query * 588;
				do {
					building_type_or_search_result =
						building_types_or_candidates[((int (*)(unsigned short)) gm_RandomMod)(5) & 0xffff];
				} while (*target_building_or_prototype == building_type_or_search_result);
			}
			building_type_or_search_result = gm_StartFilteredEntitySearch(1, 5, building_type_or_search_result);
			if (building_type_or_search_result == 0) {
				building_type_or_search_result = gm_StartFilteredEntitySearch(1, 5, 10);
			}
			else {
				do {
					if (4 <= i) {
						break;
					}
					building_types_or_candidates[i] = building_type_or_search_result;
					i += 1;
					building_type_or_search_result = gm_FindNextFilteredEntity();
				} while (building_type_or_search_result != 0);
				building_type_or_search_result =
					building_types_or_candidates[((int (*)(unsigned short)) gm_RandomMod)(i) & 0xffff];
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
		building_type_or_search_result = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_10);
		thief_entity_or_converted_amount = 0;
		victim_entity_or_total_yield = 0;
		if (building_type_or_search_result != 0 && acting_entity != 0) {
			skill_gap_or_type_or_query = gm_SetupEntityQuery(building_type_or_search_result);
			target_id_cursor = (int*) (event + 0x8c);
			thief_index_or_remaining_count = 6;
			do {
				thief_entity_or_converted_amount = gm_LookupEntityRecordById(*target_id_cursor);
				if (thief_entity_or_converted_amount != 0) {
					building_or_skill_or_search_budget =
						(thief_entity_or_converted_amount->slot_name.u8[2] * 0.023809524f + 1.0f);
					slot_offset_or_attempts_or_tech_bonus = (((int (*)(unsigned short)) gm_RandomMod)(4) & 0xffff) + 3;
					for (i = 0; i < slot_offset_or_attempts_or_tech_bonus; i++) {
						victim_entity_or_total_yield =
							victim_entity_or_total_yield +
							((((int (*)(unsigned short)) gm_RandomMod)(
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
					((int (*)(int, int, int, int))
						 he_AssignActionSlot)(0, 0, thief_entity_or_converted_amount->entity_index.u16, 0);
				}
				target_id_cursor += 1;
				thief_index_or_remaining_count -= 1;
			} while (thief_index_or_remaining_count);
			thief_entity_or_converted_amount =
				(ENTITY_SLOT*) gm_ConvertUnitsToAmount(victim_entity_or_total_yield, gm_ActiveTownIndex);
			slot_offset_or_attempts_or_tech_bonus = gm_GetBuildingTechEffect(building_type_or_search_result, 1, 1);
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
			if (*(char*) (source_entity + 2) == 6) {
				building_or_skill_or_search_budget = gm_GetEntityTableEntry(source_entity);
				if (building_or_skill_or_search_budget != 0) {
					*(int*) (building_or_skill_or_search_budget + 0x18) =
						*(int*) (building_or_skill_or_search_budget + 0x18) + elapsed_minutes_or_credit_amount;
				}
				building_type_or_search_result = gm_FindBuildingOwner(building_type_or_search_result);
				if (building_type_or_search_result == 0 ||
					(*(unsigned char*) (building_type_or_search_result + 0x1b4) & 1) == 0) {
					io_FormatTextBuffer(message_buffer, 0x19f4, elapsed_minutes_or_credit_amount);
					he_PostEntityMessage(
						*(int*) (source_entity + 4),
						*(int*) (source_entity + 4),
						message_buffer,
						0,
						0x5f0,
						str_empty
					);
				}
			}
		}
		((int (*)(int)) he_FreeAction)(event);
		return;
	}
}

/* ADDRESS: GOLDTL 0x005530d0 */
/* ADDRESS: GOLD 0x0054b070 */
/* ADDRESS: GOLDDETL 0x00539480 */
/* ADDRESS: GOLDDE 0x0054ae20 */
void he_StartSchutzgeldDialog(char* obj)
{
	pos14_7f4c00* p;

	p = (pos14_7f4c00*) (obj + 0x52);
	*p = gm_GameTime;
	gm_AddTime((char*) p, 0, 2, 0);
}

/* ADDRESS: GOLDTL 0x00553110 */
/* ADDRESS: GOLDDETL 0x005394c0 */
/* ADDRESS: GOLD 0x0054b0b0 */
/* ADDRESS: GOLDDE 0x0054ae60 */
void he_RunSchutzgeldDialog(int dlg, int a1, int a2)
{
	BUILDING_RECORD* msg;
	HE_ACTION_RECORD* actor;
	int n;

	msg = 0;
	actor = he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) dlg)->f_ac.s32);
	if (actor != 0) {
		msg = gm_StartFilteredEntitySearch(1, 1, actor->f_b0);
	}
	if (((HE_ACTION_RECORD*) dlg)->action_state == -2 || ((HE_ACTION_RECORD*) dlg)->action_state == -1 || actor == 0 ||
		msg == 0) {
		if (*(int*) (dlg + 0x74) != 0) {
			d2_CloseActionPopup(dlg);
		}
		((void (*)(int)) he_FreeAction)(dlg);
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
		Pos14 t;

		n = gm_CompareGameTime(&gm_GameTime, (int*) (dlg + 0x52));
		if (n > 0) {
			d2_CloseActionPopup(dlg);
			((void (*)(int)) he_FreeAction)(dlg);
			return;
		}
		if (he_ActivePromptActorId != *(int*) (*(int*) (dlg + 0x74) + 8)) {
			return;
		}
		if (d2_DialogButtonAction == -1) {
			return;
		}
		t = *(Pos14*) &gm_GameTime;
		if (nt_ClientSocket == -1) {
			t.b0 = 6;
			t.b1c0 = 0;
		}
		if (d2_DialogButtonAction == SCHUTZGELD_ACCEPT_ACTION) {
			((HE_ACTION_RECORD*) dlg)->action_state = 3;
			*(Pos14*) (((int) actor) + 0x52) = t;
			actor->f_b8 = 1;
			((void (*)(int, int)) cm_SendSetHE)(3, (int) actor);
			cm_RequestChangeBits(msg->entity_id.s32, 0x5a, 2, 0x100, 0);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (actor->house * 0x21c + (int) &gm_EntityIdField),
				*(int*) (msg->slot_index.u16 * 0x21c + (int) &gm_EntityIdField),
				0,
				actor->f_b4.s32
			);
			if (actor->f_bc != -1) {
				msg = gm_StartFilteredEntitySearch(1, 1, actor->f_bc);
				msg->round_activity_value = msg->round_activity_value + actor->f_b4.s32;
			}
		}
		else if (d2_DialogButtonAction == 1) {
			((HE_ACTION_RECORD*) dlg)->action_state = 3;
			*(Pos14*) (((int) actor) + 0x52) = t;
			actor->f_b8 = 0;
			((void (*)(int, int)) cm_SendSetHE)(3, (int) actor);
		}
		d2_CloseActionPopup(dlg);
		((void (*)(int)) he_FreeAction)(dlg);
		return;
	}
open:
	d2_CreateActionPopupSlot(dlg, 0, 0, "Berufe\\Messagebox_SCHUTZGELD", 0x5f3);
	if (*(int*) (dlg + 0x74) == 0) {
		((void (*)(int)) he_FreeAction)(dlg);
		return;
	}
	d2_SetForm(*(int*) (*(int*) (dlg + 0x74) + 8), 0);
	switch (main_GetLanguage()) {
	case 0:
		io_AppendText((void*) 0x1a8c, (void*) (unsigned int) actor->house, (void*) actor->f_b4.s32, (void*) msg);
		break;
	case 1:
		io_AppendText((void*) 0x1a8c, (void*) (unsigned int) actor->house, (void*) msg, (void*) actor->f_b4.s32);
		break;
	}
	*(Pos14*) (dlg + 0x44) = *(Pos14*) &gm_GameTime;
	*(Pos14*) (dlg + 0x52) = *(Pos14*) &gm_GameTime;
	gm_AddTime((int*) (dlg + 0x52), 3, 0, 0);
	d3snd_QueueSound(-7, 0, "_NACHRICHTEN_HS_34", 0, 0);
	((HE_ACTION_RECORD*) dlg)->action_state = ((HE_ACTION_RECORD*) dlg)->action_state + 1;
}

/* ADDRESS: GOLDDETL 0x005397d0 */
/* ADDRESS: GOLDDE 0x0054b170 */
void he_InitSchutzgeld(char* o)
{
	((HE_ACTION_RECORD*) o)->pending_command_id = -1;
	if ((o[0x78] & 4) == 0) {
		((HE_ACTION_RECORD*) o)->f_b8 = -1;
		*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) o)->action_state = 1;
		((HE_ACTION_RECORD*) o)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(1, o);
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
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
		he_FreeAction(self);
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
		*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
		gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) self)->action_state = -1;
		((HE_ACTION_RECORD*) self)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, self);
		return;
	}
	switch (((HE_ACTION_RECORD*) self)->action_state) {
	case 1:
		((void (*)(char*, int, int, int)) he_AssignActionSlot)((char*) p, 0, ent->entity_index.u16, (int) self);
		cm_SendCancelCharacterActions(ent->entity_id.s32);
		ch_StartMovement(ent->entity_id.s32, p->entity_id.s32, -1, 0, 1, "Schutzgeld");
		*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
		gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, 10, 0);
		((HE_ACTION_RECORD*) self)->action_state = 2;
		((HE_ACTION_RECORD*) self)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(2, self);
		return;
	case 2:
		if (*(int*) (ent->character_instance.s32 + 0x128) != 0) {
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, step, 0);
			((HE_ACTION_RECORD*) self)->action_state = 2;
			((HE_ACTION_RECORD*) self)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(2, self);
			return;
		}
		((HE_ACTION_RECORD*) self)->f_b4.s32 = (gm_CalculateGebaeudeValue((char*) p, 100) * 0.065f);
		slotofs = p->slot_index.u16 * 0x21c;
		kind = *(unsigned char*) (slotofs + SCHUTZGELD_SLOT_KIND);
		if (kind != 6 && kind != 7) {
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, (((int (*)(int)) gm_RandomMod)(0x10) & 0xffff) + 2, 0);
			((HE_ACTION_RECORD*) self)->action_state = 3;
			if (p->state_flags.u16 & 0x100) {
				((HE_ACTION_RECORD*) self)->f_b8 = 2;
			}
			else {
				slotofs = p->slot_index.u16 * 0x21c;
				if (*(unsigned char*) (slotofs + SCHUTZGELD_SLOT_CLASS) == 11 ||
					*(float*) (slotofs + SCHUTZGELD_SLOT_CHANCE) * 0.001f > gm_RandomFloat01()) {
					((HE_ACTION_RECORD*) self)->f_b8 = 1;
				}
				else {
					((HE_ACTION_RECORD*) self)->f_b8 = ((int (*)(int)) gm_RandomMod)(2) & 0xffff;
				}
			}
			((HE_ACTION_RECORD*) self)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(3, self);
			return;
		}
		else {
			Msg553490 msg;

			memset(&msg, 0, sizeof(msg));
			msg.seed = *(int*) (slotofs + SCHUTZGELD_OWNER_FIELD);
			msg.id = p->entity_id.s32;
			msg.type = 0x63;
			msg.code = 9;
			msg.value = ((HE_ACTION_RECORD*) self)->serial;
			msg.pos = (*&gm_GameTime);
			cm_SendCopyEntityData((char*) &msg);
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 3, 0, 0);
			((HE_ACTION_RECORD*) self)->action_state = 3;
			((HE_ACTION_RECORD*) self)->f_b8 = 2;
			((HE_ACTION_RECORD*) self)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(3, self);
			return;
		}
	case 3:
		if (((HE_ACTION_RECORD*) self)->f_b8 == 1) {
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0x100, 0);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c + SCHUTZGELD_OWNER_FIELD),
				*(int*) (p->slot_index.u16 * 0x21c + SCHUTZGELD_OWNER_FIELD),
				0,
				((HE_ACTION_RECORD*) self)->f_b4.s32
			);
			if (((HE_ACTION_RECORD*) self)->f_bc != -1) {
				q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) self)->f_bc);
				q->round_activity_value = q->round_activity_value + ((HE_ACTION_RECORD*) self)->f_b4.s32;
			}
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			*(pos14_7f4c00*) (self + 0x44) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 0x30, 0, 0);
			((HE_ACTION_RECORD*) self)->action_state = step;
			((HE_ACTION_RECORD*) self)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(step, self);
			io_FormatTextBuffer(buf, 0x1a8d, p->slot_index.u16, p, ((HE_ACTION_RECORD*) self)->f_b4.s32);
			i = *(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c + SCHUTZGELD_OWNER_FIELD);
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, "_NACHRICHTEN_HS_84");
			return;
		}
		if (((HE_ACTION_RECORD*) self)->f_b8 == 0) {
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) self)->action_state = step;
			((HE_ACTION_RECORD*) self)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(step, self);
			io_FormatTextBuffer(buf, 0x1a8e, p->slot_index.u16, p);
			i = *(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c + SCHUTZGELD_OWNER_FIELD);
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, "_NACHRICHTEN_HS_85");
			return;
		}
		else {
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) self)->action_state = step;
			((HE_ACTION_RECORD*) self)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(step, self);
			io_FormatTextBuffer(buf, 0x1a8f, p->slot_index.u16, p);
			i = *(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c + SCHUTZGELD_OWNER_FIELD);
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, "_NACHRICHTEN_HS_85");
			return;
		}
	case 4:
		if (((HE_ACTION_RECORD*) self)->f_b8 == 1) {
			io_FormatTextBuffer(buf, 0x1a90, p);
			i = *(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c + SCHUTZGELD_OWNER_FIELD);
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, 0);
			i = *(int*) (p->slot_index.u16 * 0x21c + SCHUTZGELD_OWNER_FIELD);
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
		*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
		gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) self)->action_state = -1;
		((HE_ACTION_RECORD*) self)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, self);
		return;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDDETL 0x0053a010 */
/* ADDRESS: GOLDDE 0x0054b9b0 */
void he_AllocBetriebsPruefung(char* e)
{
	BUILDING_RECORD* t;

	t = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xb0));
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
	if (t != 0) {
		cm_RequestChangeBits(t->entity_id.s32, 0x5a, 2, 0x800, 0);
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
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
		he_FreeAction(event);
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
		*(pos14_7f4c00*) (event + 0x52) = *(pos14_7f4c00*) &gm_GameTime;
		gm_AddTime((int*) (event + 0x52), 0, 10, 0);
		((HE_ACTION_RECORD*) event)->action_state = 1;
		return;
	case 1:
		*(pos14_7f4c00*) (event + 0x52) = *(pos14_7f4c00*) &gm_GameTime;
		gm_AddTime((int*) (event + 0x52), 0, 4, 0);
		p = record->character_instance.p;
		if (*(int*) (p + 0x128)) {
			((HE_ACTION_RECORD*) event)->action_state = 1;
			return;
		}
		f = (100.0f - (float) gm_GetEntityMood((char*) e)) * 0.01f;
		found = 0;
		for (q = gm_QueryEntities(0, 2, 7, 4, 0x1d); q != 0; q = gm_NextEntityQueryMatch()) {
			if (q->f_1c.s32 == e->entity_id.s32 && q->f_12.u8 < 0x50) {
				found = 1;
				break;
			}
		}
		if (!(f > 0.2) && found == 0) {
			io_FormatTextBuffer(buf, 0x1a76, e->slot_index.u16, e);
			a = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) event)->house].entity_id);
			he_PostEntityMessage(a, a, buf, 0, 0x5f0, "_NACHRICHTEN_HS_88");
			io_FormatTextBuffer(buf, 0x1a78, ((HE_ACTION_RECORD*) event)->house, e);
			b = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[e->slot_index.u16].entity_id);
			((void (*)(int, int, char*, int, int, int, int, int, char*))
				 he_MessageBoxQuickjump)(b, b, buf, 0, 0x5f0, e->entity_id.s32, -1, 0, "_NACHRICHTEN_HS_86");
			((HE_ACTION_RECORD*) event)->action_state = 2;
			return;
		}
		x = (gm_CalculateGebaeudeValue((char*) e, 100) * f * 0.07f);
		((void (*)(int, int, int, int)) cm_RequestTransferCurrencyNoKill)(
			(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) event)->house].entity_id),
			(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[e->slot_index.u16].entity_id),
			0,
			x
		);
		type = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) event)->house].entity_type);
		if (type == 6 || type == 7) {
			io_FormatTextBuffer(buf, 0x1a75, x, e->slot_index.u16, e);
			a = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) event)->house].entity_id);
			he_PostEntityMessage(a, a, buf, 0, 0x5f0, "_NACHRICHTEN_HS_87");
		}
		type = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[e->slot_index.u16].entity_type);
		if (type == 6 || type == 7) {
			io_FormatTextBuffer(buf, 0x1a77, ((HE_ACTION_RECORD*) event)->house, e, x);
			b = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[e->slot_index.u16].entity_id);
			((void (*)(int, int, char*, int, int, int, int, int, char*))
				 he_MessageBoxQuickjump)(b, b, buf, 0, 0x5f0, e->entity_id.s32, -1, 0, "_NACHRICHTEN_HS_86");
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
		he_FreeAction(event);
		return;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDDETL 0x0053a480 */
/* ADDRESS: GOLDDE 0x0054be20 */
void he_AllocMultiActorAction(char* action)
{
	if ((action[0x78] & 4) == 0) {
		((HE_ACTION_RECORD*) action)->f_d4 = -1;
		action[0xdc] = 0;
		*(pos14_7f4c00*) (action + 0x44) = gm_GameTime;
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, action);
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDTL 0x00554170 */
/* ADDRESS: GOLDDE 0x0054bec0 */
/* ADDRESS: GOLD 0x0054c110 */
/* ADDRESS: GOLDDETL 0x0053a520 */
void he_RunUmlandPatrol(char* obj)
{
	int _dummy_reg_60;
	int _cond_179;
	unsigned char msg[0x114];
	pos14_7f4c00 stamp;
	pos14_7f4c00* time;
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
			he_FreeAction(obj);
			return;
		}
		((HE_ACTION_RECORD*) obj)->action_state = 5;
		added = 1;
	}
	state = ((HE_ACTION_RECORD*) obj)->action_state;
	if (state == -1) {
		he_FreeAction(obj);
		return;
	}
	if (!(((HE_ACTION_RECORD*) obj)->flags.u8 & 4)) {
		time = (pos14_7f4c00*) (obj + 0x52);
		*time = gm_GameTime;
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
					ch_StartMovement(*(int*) (rec + 4), -1, -1, obj + 0xac, 1, (char*) ADDR_6A5C7C);
				}
				iter += 4;
			}
			gm_AddTime(time, 0, 5, 0);
			((HE_ACTION_RECORD*) obj)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(1, obj);
			return;
		case 1:
			iter = obj + 0x8c;
			do {
				rec = gm_LookupEntityRecordById(*(int*) iter);
				if (rec != 0 && *(int*) (rec + 0x184) != 0) {
					if (*(int*) (*(char**) (rec + 0x184) + 0x128) != 0) {
						gm_AddTime(time, 0, 4, 0);
						((HE_ACTION_RECORD*) obj)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(1, obj);
						return;
					}
				}
				count++;
				iter += 4;
			} while (count < 6);
			*(pos14_7f4c00*) (obj + 0x44) = gm_GameTime;
			gm_AddTime(time, 0, 0xa, 0);
			((HE_ACTION_RECORD*) obj)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(2, obj);
			return;
		case 2:
			stamp = *(pos14_7f4c00*) (obj + 0x44);
			gm_AddTime(&stamp, 0x18, 0, 0);
			if (gm_CompareGameTime(&gm_GameTime, &stamp) > 0) {
				gm_AddTime(time, 0, 2, 0);
				((HE_ACTION_RECORD*) obj)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(5, obj);
				return;
			}
			found = he_StartHandlungSearch(1, 0, 0x48);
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
			if (found != 0 && ((unsigned short (*)(unsigned short)) gm_RandomMod)(2) != 0) {
				h_found = ((HE_ACTION_RECORD*) found)->house;
				h_obj = ((HE_ACTION_RECORD*) obj)->house;
				if (h_found != h_obj) {
					memset(msg, 0, sizeof(msg));
					msg[8] = 3;
					msg[0x26] = 0xa2;
					((CM_CUTSCENE_PACKET_03*) msg)->f_14 = -1;
					0x30 [msg] = 2;
					msg[0x7c] = 4;
					((CM_CUTSCENE_PACKET_03*) msg)->f_c = *(int*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c + 4);
					((CM_CUTSCENE_PACKET_03*) msg)->f_34 = *(int*) (gm_EntitySlotTable + h_obj * 0x21c + 4);
					((CM_CUTSCENE_PACKET_03*) msg)->f_38 = *(int*) (gm_EntitySlotTable + h_found * 0x21c + 4);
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
					((CM_CUTSCENE_PACKET_03*) msg)->f_100 = -1;
					((CM_CUTSCENE_PACKET_03*) msg)->f_104 = -1;
					((CM_CUTSCENE_PACKET_03*) msg)->f_108 = -1;
					((CM_CUTSCENE_PACKET_03*) msg)->f_10c = ((HE_ACTION_RECORD*) obj)->f_cc.s32;
					*(pos14_7f4c00*) (msg + 0x18) = gm_GameTime;
					gm_AddTime((pos14_7f4c00*) (msg + 0x18), 0, 0x1e, 0);
					((HE_ACTION_RECORD*) obj)->f_d8 = cm_EnqueueStagedPacket(msg);
					((HE_ACTION_RECORD*) obj)->action_state = 3;
					gm_AddTime(time, 0, 0xa, 0);
					((HE_ACTION_RECORD*) obj)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(3, obj);
					return;
				}
			}
		not_found:
			gm_AddTime(time, 0, 0xa, 0);
			if (d3_CurrentContextIndex == 0) {
				rec = d3_FindSceneObject(0, 0x140, 0, obj + 0xac);
				if (rec != 0) {
					float pos[4];

					d3_TransformPoint(rec, rec + 0x4c, pos);
					he_CharacterBehavior(obj, (int) pos);
				}
			}
			((HE_ACTION_RECORD*) obj)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(2, obj);
			return;
		case 3:
			gm_AddTime(time, 0, 1, 0);
			if (cm_GetCommandStatus(((HE_ACTION_RECORD*) obj)->f_d8) == 0) {
				((HE_ACTION_RECORD*) obj)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(3, obj);
				return;
			}
			rec = cm_GetCommandResult(((HE_ACTION_RECORD*) obj)->f_d8);
			if (rec == 0) {
				((HE_ACTION_RECORD*) obj)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(5, (obj));
				return;
			}
			((HE_ACTION_RECORD*) obj)->f_d4 = *(int*) rec;
			((HE_ACTION_RECORD*) obj)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(4, obj);
			return;
		case 4:
			gm_AddTime(time, 0, 5, 0);
			if (cut_FindCutsceneById(((HE_ACTION_RECORD*) obj)->f_d4) != 0) {
				((HE_ACTION_RECORD*) obj)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(4, obj);
				return;
			}
			((HE_ACTION_RECORD*) obj)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(5, obj);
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
						(char*) ADDR_6A5C7C
					);
				}
				iter += 4;
			}
			gm_AddTime(time, 0, 2, 0);
			if (added) {
				he_FreeAction(obj);
				return;
			}
			((HE_ACTION_RECORD*) obj)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, obj);
			return;
		}

		return NULL;
	}
	return;
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0054c710 */
/* ADDRESS: GOLDDE 0x0054c4c0 */
void he_InitTimedActionState(char* p)
{
	int z;

	*(struct blk14*) (p + 0x52) = (*(struct blk14*) &gm_CurrentYear);
	z = 0;
	*(short*) (p + 0x56) = 10;
	*(int*) (p + 0x58) = z;
	*(int*) (p + 0x5c) = z;
	*(int*) (p + 0xac) = z;
	*(int*) (p + 0xb0) = z;
	*(int*) (p + 0xb4) = z;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0053ab20 */
void he_StartSimUnfall(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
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
		return gm_IsEntityHomeInLocalShard(e);
	}
	return 0;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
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
		he_FreeAction(s);
		return;
	}
	io_FormatTextBuffer(
		buf,
		"-------> RunSimUnfall: calculating at <Day = %i Time = %i.2:%i.2>",
		((Clock*) &gm_GameTime)->day,
		((Clock*) &gm_GameTime)->hour,
		((Clock*) &gm_GameTime)->minute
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
		p = &((Player_RunSimUnfall*) gm_EntitySlotTable)[idx];
		if (he_IsEntityEligibleForAccident((unsigned short*) p) != 0 &&
			((Player_RunSimUnfall*) gm_EntitySlotTable)[idx].home->x27 != 0xffff) {
			f = gm_RandomFloat01() * 100.0f;
			r = gm_GetBuildingTechEffect(((Player_RunSimUnfall*) gm_EntitySlotTable)[idx].home, 2, 1);
			x = r * 0.0125f;
			if (25.0f - 20.0f * x > f) {
				y = MINV(MAXV(2.0f - x, 0.0f), 2.0f);
				f = gm_ApplyEntityHealthDelta(idx, -50 - gm_RandomMod((y * 255.0f + 1.0f)));
				he_HandleAccidentOutcome(
					(int) s,
					(char*) p,
					(char*) &(
						(Player_RunSimUnfall*) gm_EntitySlotTable
					)[((Player_RunSimUnfall*) gm_EntitySlotTable)[idx].home->x27],
					(char*) ((Player_RunSimUnfall*) gm_EntitySlotTable)[idx].home,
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
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDDETL 0x0053aed0 */
/* ADDRESS: GOLDDE 0x0054c870 */
void he_StartPacht(char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
		gm_AddTime(e + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) e)->f_56.s16 = 9;
		((HE_ACTION_RECORD*) e)->f_58 = 0;
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, e);
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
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
	House_554b90* h;
	register int i;
	int m;
	int k;
	int v;
	int r;
	_dummy_reg_57 = 0;
	_dummy_reg_72 = 0;

	_cond_204 = (((HE_ACTION_RECORD*) e)->action_state == -1);
	if (_cond_204) {
		he_FreeAction(e);
		return;
	}
	if ((e[0x78] & 4) != 0) {
		return;
	}
	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (!r) {
			((int (*)(int, char*)) cm_SendSetHE)(-1, e);
			return;
		}
		io_FormatTextBuffer(buf, 0x11be, r, ((HE_ACTION_RECORD*) e)->f_b0);
		for (i = 0; i < 768; i++) {
			h = &((House_554b90*) gm_EntitySlotTable)[i];

			if ((h->type == 6 || h->type == 7) && h->level > 0) {
				he_PostEntityMessage(h->handle, h->handle, buf, 0, 0x601, 0);
			}
		}
		(((HE_ACTION_RECORD*) e)->f_52)++;
		((HE_ACTION_RECORD*) e)->f_56.s16 = 0xd;
		((HE_ACTION_RECORD*) e)->f_58 = 0x1e;
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(1, e);
		return;
	case 1:
		memset(L.ids, 0xff, sizeof(L.ids));
		memset(vals, 0, sizeof(vals));
		memset(msg, 0, sizeof(msg));
		n = 0;
		memset(&L.n, 0, sizeof(L.n));
		for (i = 0; i < 768; i++) {
			h = &((House_554b90*) gm_EntitySlotTable)[i];

			if (!(n >= 8)) {
				if ((h->type == 6 || h->type == 7) && h->level > 0 && h->busy == 0 &&
					gm_AccumulateTyped2(h) >= ((HE_ACTION_RECORD*) e)->f_b0) {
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
			if (((House_554b90*) gm_EntitySlotTable)[i].level > 0 &&
				((House_554b90*) gm_EntitySlotTable)[i].busy == 0 &&
				(((House_554b90*) gm_EntitySlotTable)[i].type == 5 ||
				 ((House_554b90*) gm_EntitySlotTable)[i].type == 3 ||
				 ((House_554b90*) gm_EntitySlotTable)[i].type == 4)) {
				v = gm_AccumulateTyped2(&((House_554b90*) gm_EntitySlotTable)[i]);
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
					L.ids[k] = ((House_554b90*) gm_EntitySlotTable)[i].handle;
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
			msg[8] = 0xa;
			msg[0x26] = 0x22;
			*(volatile int*) (msg + 0x14) = -1;
			msg[0x30] = (unsigned char) n;
			{
				*(int*) (msg + 0xc) = ((House_554b90*) gm_EntitySlotTable)[gm_LocalPlayerSlot].handle;
			}
			*(int*) (msg + 0x80) = ((HE_ACTION_RECORD*) e)->f_b0;
			*(int*) (msg + 0x7c) = ((HE_ACTION_RECORD*) e)->f_ac.s32;
			*(int*) (0x84 + msg) = 0;
			*(Pos_554b90*) (msg + 0x18) = (*(Pos_554b90*) &gm_GameTime);
			gm_AddTime(msg + 0x18, 0, 0x1e, 0);
			cm_EnqueueStagedPacket(msg);
		}
		*(Pos_554b90*) (e + 0x52) = (*(Pos_554b90*) &gm_GameTime);
		gm_AddTime(0x52 + e, 0x18, 0, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
		return;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDDETL 0x0053b280 */
/* ADDRESS: GOLDDE 0x0054cc20 */
void he_InitAction0x69(char* e)
{
	*(struct pos14*) (e + 0x52) = *(struct pos14*) (e + 0x44);
	*(int*) (e + 0x70) = 0;
	*(int*) (e + 0xb4) = 0;
}

#if !defined(REBREW_GOLD)
#define d2_CreateActionPopupSlot ((void (*)(char*, int, int, char*, int)) d2_CreateActionPopupSlot)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDTL 0x00554f00 */
/* ADDRESS: GOLDDETL 0x0053b2b0 */
/* ADDRESS: GOLDDE 0x0054cc50 */
/* ADDRESS: GOLD 0x0054cea0 */
void he_RunTitleGrantEvent(char* obj)
{
	ENTITY_RECORD_VIEW* p;
	char* h;
	ENTITY_RECORD_VIEW* rec;
	char* name;
	int title;

	rec = &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) obj)->house];
	if (gm_LocalPlayerSlot != ((HE_ACTION_RECORD*) obj)->house) {
		return;
	}
	if (gm_InWorldHud == 0) {
		return;
	}
	name = obj + 0x52;
	if (gm_CompareGameTime(name, ((char*) &gm_GameTime)) == 1) {
		return;
	}
	p = (ENTITY_RECORD_VIEW*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) obj)->f_b0);
	if (((HE_ACTION_RECORD*) obj)->action_state == -2 || ((HE_ACTION_RECORD*) obj)->action_state == -1 ||
		rec->entity_index == 0xffff || p == 0) {
		if (*(int*) (obj + 0x74) != 0) {
			d2_CloseActionPopup(obj);
		}
		he_FreeAction(obj);
		return;
	}
	switch (((HE_ACTION_RECORD*) obj)->action_state) {
	case 0:
		if (*(char**) (obj + 0x74) == 0) {
			if (p == rec) {
				d2_CreateActionPopupSlot(obj, 0, 0, "SPECIAL\\TITEL", 0x5fd);
			}
			else {
				d2_CreateActionPopupSlot(obj, 0, 0, "SPECIAL\\TITEL_ANDERE", 0x5fe);
			}
		}

		h = *(char**) (obj + 0x74);
		if (h == 0) {
			he_FreeAction(obj);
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
				io_AppendText((char*) (0x42a3), name);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 8) {
				io_AppendText((char*) (0x42a1), name);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 7) {
				io_AppendText((char*) (0x429f), name);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] != 2) {
				io_AppendText(
					(char*) (0x1617),
					&gm_CityDisplayNames[gm_ActiveTownIndex * 0x2f4],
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
				io_AppendText(
					(char*) (0x1618),
					&gm_CityDisplayNames[gm_ActiveTownIndex * 0x2f4],
					name,
					p->entity_index,
					title
				);
			}
			if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 2) {
				d3snd_QueueSound(-7, 0, "FanfarePositivHeldenhaftKurz", 0, 0x64);
				d3snd_QueueSound(-8, 0, "_VERLEIHUNG_BUERGERRECHT", 0, 0xfa);
				d3snd_QueueSound(
					-8,
					0,
					(p->gender == 0) ? "_TITEL_MAENNLICH" : "_TITEL_WEIBLICH",
					((HE_ACTION_RECORD*) obj)->f_ac.u8[0],
					0x64
				);
				d3snd_QueueSound(-7, 0, "MausclickLinks_s_01", -1, 0);
			}
			else {
				if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] <= 3) {
					d3snd_QueueSound(-7, 0, "FanfarePositivHeldenhaftKurz", 0, 0x64);
				}
				else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] < 6) {
					d3snd_QueueSound(-7, 0, "FanfarePositivHeldenhaftMittel", 0, 0x64);
				}
				else {
					d3snd_QueueSound(-7, 0, "FanfarePositivHeldenhaftLang", 0, 0x64);
				}
				if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] < 7) {
					d3snd_QueueSound(-8, 0, "_VERLEIHUNG_TITEL", 0, 0xfa);
					d3snd_QueueSound(
						-8,
						0,
						(p->gender == 0) ? "_TITEL_MAENNLICH" : "_TITEL_WEIBLICH",
						((HE_ACTION_RECORD*) obj)->f_ac.u8[0],
						0x64
					);
				}
				else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 7) {
					d3snd_QueueSound(-7, 0, "_VERLEIHUNG_TITEL_ERHALTEN_HS_02", -1, 0x64);
				}
				else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 8) {
					d3snd_QueueSound(-7, 0, "_VERLEIHUNG_TITEL_ERHALTEN_HS_03", -1, 0x64);
				}
				else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 9) {
					d3snd_QueueSound(-7, 0, "_VERLEIHUNG_TITEL_ERHALTEN_HS_04", -1, 0x64);
				}
				d3snd_QueueSound(-7, 0, "MausclickLinks_s_01", -1, 0);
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
				io_AppendText((char*) (0x42a4), p->entity_index, title, p->entity_index);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 8) {
				if (p->gender == 0) {
					title = 0x11c;
				}
				else {
					title = 0x126;
				}
				io_AppendText((char*) (0x42a2), p->entity_index, title, p->entity_index);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 7) {
				if (p->gender == 0) {
					title = 0x11b;
				}
				else {
					title = 0x125;
				}
				io_AppendText((char*) (0x42a0), p->entity_index, title, p->entity_index);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] != 2) {
				io_AppendText(
					(char*) (0x161a),
					p->entity_index,
					p->entity_index,
					(p->gender == 0) ? (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] + 0x114)
									 : (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] + 0x11e),
					p->entity_index
				);
			}
			else {
				io_AppendText((char*) (0x161b), p->entity_index);
			}
			if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 2) {
				d3snd_QueueSound(-8, 0, "_VERLEIHUNG_BUERGERRECHT_KONKURENT", 0, 0x64);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] < 7) {
				d3snd_QueueSound(-8, 0, "_VERLEIHUNG_TITEL_KONKURENT", 0, 0x64);
				d3snd_QueueSound(
					-8,
					0,
					(p->gender == 0) ? "_TITEL_MAENNLICH" : "_TITEL_WEIBLICH",
					((HE_ACTION_RECORD*) obj)->f_ac.u8[0],
					0x64
				);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 7) {
				d3snd_QueueSound(-7, 0, "_VERLEIHUNG_TITEL_FB_HS_02", -1, 0x64);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 8) {
				d3snd_QueueSound(-7, 0, "_VERLEIHUNG_TITEL_FB_HS_03", -1, 0x64);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 9) {
				d3snd_QueueSound(-7, 0, "_VERLEIHUNG_TITEL_FB_HS_04", -1, 0x64);
			}
		}

		d2_SetForm(*(int*) (*(char**) (obj + 0x74) + 8), 2);
		io_AppendText((char*) (0x161c));
		((HE_ACTION_RECORD*) obj)->action_state = 1;
		break;
	case 1:
		h = *(char**) (obj + 0x74);
		if (h == 0) {
			((HE_ACTION_RECORD*) obj)->action_state = 0;
			return;
		}
		if (he_ActivePromptActorId != *(int*) (h + 8) && d2_UiActionModalActive == 0) {
			return;
		}
#if defined(REBREW_GOLD)
		if (d2_DialogButtonAction == 0) {
#else
		if (d2_DialogButtonAction == 2) {
#endif
			d2_CloseActionPopup(obj);
			he_FreeAction(obj);
			return;
		}
		if (d2_UiActionModalActive == 0) {
			return;
		}
		if (tp_d2_ActiveHudSlot != (int) h) {
			return;
		}
		d2_UiActionModalActive = 0;
		d2_CloseActionPopup(obj);
		he_FreeAction(obj);
		break;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif
#if !defined(REBREW_GOLD)
#undef d2_CreateActionPopupSlot
#endif

/* ADDRESS: GOLDDETL 0x0053b7f0 */
/* ADDRESS: GOLDDE 0x0054d190 */
void he_InitSimulateWirtshaus(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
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
		gm_IsLocalSimEntity((char*) o) != 0) {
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

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDTL 0x00555510 */
/* ADDRESS: GOLD 0x0054d4b0 */
/* ADDRESS: GOLDDETL 0x0053b8c0 */
/* ADDRESS: GOLDDE 0x0054d260 */
void gm_SimulateWirtshaus(char* action)
{
	struct {
		unsigned char* p0;
		char* p4;
		char* p8;
	} ent[16];
	int pr[3];
#define v pr[2]
#define x1 pr[1]
#define y1 pr[0]
	int count;
	int dst;
	int idx;
	int mx;
	struct {
		int a;
		int b;
	} we;
#define w we.a
#define end we.b
	int i;
	int k;
	OBJECT_INSTANCE* q;

	if (((HE_ACTION_RECORD*) action)->action_state == -2) {
		he_FreeAction(action);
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
		q = gm_QueryEntities(*(int*) (ent[i].p0 + 0x5d), 2, 0, 0x2a, 6);
		if (q != 0) {
			ent[i].p4 = (char*) ((OBJECT_INSTANCE * (*)(int, ...)) gm_QueryEntities)(q->children, 1, 0, 0x179);
			ent[i].p8 = (char*) ((OBJECT_INSTANCE * (*)(int, ...)) gm_QueryEntities)(q->children, 1, 0, 0x17a);
		}
		i++;
		ent[i].p0 = (unsigned char*) gm_FindNextFilteredEntity();
	}
	if (((HE_ACTION_RECORD*) action)->action_state != 0) {
		return;
	}
	i = ((HE_ACTION_RECORD*) action)->f_ac.s32;
	end = i + 0x180;
	for (; i < end; i++) {
		if (gm_FindMatchingSimEntry((short*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i]), (int*) ent, &idx) !=
			0) {
			x1 = (gm_GetSeasonPrice(0x179, (*(char*) &gm_ActiveTownIndex)) * 1.5);
			y1 = (gm_GetSeasonPrice(0x17a, (*(char*) &gm_ActiveTownIndex)) * 1.5);
			v = ((int (*)(unsigned short)) gm_RandomMod)(4) + 3;
			w = gm_AccumulateTyped2((int) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i]));
			mx = (x1 > y1) ? x1 : y1;
			k = idx;
			if ((float) w > (float) mx * 0.65f && ent[k].p4 != 0 && ent[k].p8 != 0) {
				if ((unsigned short) ((int (*)(unsigned short)) gm_RandomMod)(2) != 0) {
					cm_SendLogAction((unsigned int) "SIM_WIRTSHAUS");
					cm_SendSellObjekt(-1, *(int*) (ent[k].p4 + 6), 0x179, 1, (*(char*) &gm_ActiveTownIndex), 0);
					cm_RequestTransferCurrencyNoKill(
						-1,
						*(unsigned int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i] + 4),
						(*(char*) &gm_ActiveTownIndex),
						((float) x1 * 0.65f)
					);
					cm_RequestTransferCurrencyNoKill(
						*(unsigned int*) ((char*) &((ENTITY_RECORD*)
														gm_EntitySlotTable)[*(unsigned short*) (ent[k].p0 + 0x27)] +
										  4),
						-1,
						(*(char*) &gm_ActiveTownIndex),
						x1
					);
					cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(4, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x65), &x1);
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x6b), &v);
					cm_RequestChangeAttribute();
					cm_SendTraceEnd((unsigned int) "SIM_WIRTSHAUS");
					cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x69), &v);
					cm_RequestChangeAttribute();
				}
				else {
					cm_SendLogAction((unsigned int) "SIM_WIRTSHAUS");
					cm_SendSellObjekt(-1, *(int*) (ent[k].p8 + 6), 0x17a, 1, (*(char*) &gm_ActiveTownIndex), 0);
					cm_RequestTransferCurrencyNoKill(
						-1,
						*(unsigned int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i] + 4),
						(*(char*) &gm_ActiveTownIndex),
						((float) y1 * 0.65f)
					);
					cm_RequestTransferCurrencyNoKill(
						*(unsigned int*) ((char*) &((ENTITY_RECORD*)
														gm_EntitySlotTable)[*(unsigned short*) (ent[k].p0 + 0x27)] +
										  4),
						-1,
						(*(char*) &gm_ActiveTownIndex),
						y1
					);
					cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(4, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x65), &y1);
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x6b), &v);
					cm_RequestChangeAttribute();
					cm_SendTraceEnd((unsigned int) "SIM_WIRTSHAUS");
					cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x69), &v);
					cm_RequestChangeAttribute();
				}
			}
			else if (w > x1 && ent[k].p4 != 0) {
				cm_SendLogAction((unsigned int) "SIM_WIRTSHAUS");
				cm_SendSellObjekt(-1, *(int*) (ent[k].p4 + 6), 0x179, 1, (*(char*) &gm_ActiveTownIndex), 0);
				cm_RequestTransferCurrencyNoKill(
					-1,
					*(unsigned int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i] + 4),
					(*(char*) &gm_ActiveTownIndex),
					((float) x1 * 0.65f)
				);
				cm_RequestTransferCurrencyNoKill(
					*(unsigned int*) ((char*) &((ENTITY_RECORD*)
													gm_EntitySlotTable)[*(unsigned short*) (ent[k].p0 + 0x27)] +
									  4),
					-1,
					(*(char*) &gm_ActiveTownIndex),
					x1
				);
				cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
				((int (*)(unsigned char, unsigned char, short, void*))
					 cm_AppendPacketFieldValue)(4, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x65), &x1);
				((int (*)(unsigned char, unsigned char, short, void*))
					 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x6b), &v);
				cm_RequestChangeAttribute();
				cm_SendTraceEnd((unsigned int) "SIM_WIRTSHAUS");
				cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
				((int (*)(unsigned char, unsigned char, short, void*))
					 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x69), &v);
				cm_RequestChangeAttribute();
			}
			else if (w > y1) {
				if (ent[k].p8 != 0) {
					cm_SendLogAction((unsigned int) "SIM_WIRTSHAUS");
					cm_SendSellObjekt(-1, *(int*) (ent[k].p8 + 6), 0x17a, 1, (*(char*) &gm_ActiveTownIndex), 0);
					cm_RequestTransferCurrencyNoKill(
						-1,
						*(unsigned int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i] + 4),
						(*(char*) &gm_ActiveTownIndex),
						((float) y1 * 0.65f)
					);
					cm_RequestTransferCurrencyNoKill(
						*(unsigned int*) ((char*) &((ENTITY_RECORD*)
														gm_EntitySlotTable)[*(unsigned short*) (ent[k].p0 + 0x27)] +
										  4),
						-1,
						(*(char*) &gm_ActiveTownIndex),
						y1
					);
					cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(4, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x65), &y1);
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x6b), &v);
					cm_RequestChangeAttribute();
					cm_SendTraceEnd((unsigned int) "SIM_WIRTSHAUS");
					cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x69), &v);
					cm_RequestChangeAttribute();
				}
				else if (w > x1) {
					cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
					((int (*)(unsigned char, unsigned char, short, void*))
						 cm_AppendPacketFieldValue)(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x69), &v);
					cm_RequestChangeAttribute();
				}
			}
		}
	}
	((HE_ACTION_RECORD*) action)->f_ac.s32 = end;
	if (end >= 0x300) {
		((HE_ACTION_RECORD*) action)->f_ac.s32 = 0;
		((HE_ACTION_RECORD*) action)->f_b0 = 0;
		((HE_ACTION_RECORD*) action)->f_52 = ((HE_ACTION_RECORD*) action)->f_52 + 1;
		((HE_ACTION_RECORD*) action)->f_56.u16 = 0x16;
		((HE_ACTION_RECORD*) action)->f_58 = 0x1e;
		return;
	}
	gm_AddTime((int*) (action + 0x52), 0, 0xf, 0);
}
#undef end
#undef w
#undef y1
#undef x1
#undef v
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDDETL 0x0053bdf0 */
/* ADDRESS: GOLDDE 0x0054d790 */
void he_StartTalentLevelAction(void* action)
{
	*(S14*) ((char*) action + 0x52) = *(S14*) ((char*) action + 0x44);
	*(int*) ((char*) action + 0xb4) = ((int (*)(int)) gm_RandomMod)(6) & 0xffff;
}

/* ADDRESS: GOLDTL 0x00555a80 */
/* ADDRESS: GOLDDETL 0x0053be30 */
/* ADDRESS: GOLDDE 0x0054d7d0 */
void d2_HandleTalentLevelDialog(Panel* p)
{
	ENTITY_RECORD* rec;
	int id;
	int v;

	id = p->id;
	rec = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id]);
	if (gm_LocalPlayerSlot != p->id) {
		return;
	}
	if (gm_InWorldHud == 0) {
		return;
	}
	if (gm_CompareGameTime(p->name, (char*) &gm_GameTime) == 1) {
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
	if ((he_ActivePromptActorId != *(int*) (p->handle + 8) && d2_UiActionModalActive == 0) &&
		d2_DialogButtonAction == -1) {
		return;
	}
	if (d2_DialogButtonAction == TALENT_DLG_CLOSE_ACTION) {
		d2_CloseActionPopup(p);
		((void (*)(Panel*)) he_FreeAction)(p);
		return;
	}
	if (d2_UiActionModalActive == 0) {
		return;
	}
	if (tp_d2_ActiveHudSlot != (int) p->handle) {
		return;
	}
	d2_UiActionModalActive = 0;
	d2_CloseActionPopup(p);
	((void (*)(Panel*)) he_FreeAction)(p);
	return;
open:
	if (p->handle == 0) {
		d2_CreateActionPopupSlot(p, 0, 0, "SPECIAL\\TALENT_STUFE", 0x5ec);
	}
	if (p->handle == 0) {
		((void (*)(Panel*)) he_FreeAction)(p);
		return;
	}
	d2_CenterDialogWindows(*(int*) (p->handle + 8));
	d2_SetForm(*(int*) (p->handle + 8), 1);
	io_AppendText((char*) (0x16c8));
	v = p->base + (int) p->kind * 6 + 0x16c9;
	io_AppendText((char*) (v));
	d3snd_QueueSound(-7, 0, "FanfarePositivHeldenhaftKurz", 0, 0x64);
	d3snd_QueueSound(-8, 0, "_TALENT_MAIN", p->base + (int) p->kind * 6, 0xfa);
	if (p->sub < 6) {
		io_AppendText((char*) (p->sub + 0x16e6));
		d3snd_QueueSound(-8, 0, "_TALENT_STUFE", p->sub - 1, 0x64);
	}
	else {
		io_AppendText((char*) ((int) p->kind + 0x16ec));
		d3snd_QueueSound(-8, 0, "_TALENT_MAX", p->kind, 0x64);
	}
	d3snd_QueueSound(-7, 0, "MausclickLinks_s_01", -1, 0);
	d2_SetForm(*(int*) (p->handle + 8), 2);
	io_AppendText((char*) (0x16f1));
	p->state = 1;
	return;
update:
	if (p->handle != 0) {
		d2_CloseActionPopup(p);
	}
	((void (*)(Panel*)) he_FreeAction)(p);
}

/* ADDRESS: GOLDDETL 0x0053c080 */
/* ADDRESS: GOLDDE 0x0054da20 */
void he_InitAction0x6bGedicht(char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(short*) (e + 0xac) = gm_GetGedichtCount();
		((HE_ACTION_RECORD*) e)->f_b4.s32 = -1;
		*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, e);
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLD 0x0054dcd0 */
/* ADDRESS: GOLDTL 0x00555d30 */
/* ADDRESS: GOLDDETL 0x0053c0e0 */
/* ADDRESS: GOLDDE 0x0054da80 */
void he_RunBardeEvent(char* obj)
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
		he_FreeAction(obj);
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
		id = gm_PickRandomGedicht(*(short*) (obj + 0xac));
		*(short*) (obj + 0xac) = id;
		*(short*) (obj + 0xae) = gm_PickRandomGedichtVariant(id);
		base = (int*) (obj + 0x52);
		*(pos14_7f4c00*) base = gm_GameTime;
		base[0] += gm_RandomMod(4) + 3;
		((HE_ACTION_RECORD*) obj)->f_56.u16 = 10;
		((HE_ACTION_RECORD*) obj)->f_58 = 0;
		((int (*)(int, char*)) cm_SendSetHE)(1, obj);
		((HE_ACTION_RECORD*) obj)->pending_command_id = -1;
		return;
	case 1:
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 4) {
			return;
		}
		io_FormatTextBuffer(buf, 0x1e29);
		for (j = (int) &gm_SlotTableKindView; j < ((int) &gm_SlotTableKindView + 0x65400); j += 0x21c) {
			if (*(unsigned short*) (j - 2) == 0xffff) {
				continue;
			}
			if (*(char*) j != 6 && *(char*) j != 7) {
				continue;
			}
			he_PostEntityMessage(*(int*) (j + 2), ((HE_ACTION_RECORD*) obj)->serial, buf, 0, 0x601, (void*) &str_empty);
		}
		gm_AddTime(obj + 0x52, 0, 5, 0);
		((HE_ACTION_RECORD*) obj)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(2, obj);
		return;
	case 2:
		base = (int*) (obj + 0x52);
		*(pos14_7f4c00*) base = gm_GameTime;
		gm_AddTime((char*) base, 0, 5, 0);
		e = evt_FindScriptById(((HE_ACTION_RECORD*) obj)->f_b4.s32);
		if (((HE_ACTION_RECORD*) obj)->f_56.u16 < 0x14) {
			if (e == 0 || e->f_0 != 0x68427244) {
				((HE_ACTION_RECORD*) obj)->f_b4.s32 = -1;
				x = gm_GetBardEventEntry(((HE_ACTION_RECORD*) obj)->f_ac.u16);
				sprintf(buf, "%i", x->f_8);
				t = *(int*) &d3_CurrentContextIndex;
				d3_SelectSceneContext(0, 1);
				q = evt_LoadGfxScript("SpecialEvents\\barde\\barde_create.esc");
				if (q != 0) {
					q->f_0 = 0x68427244;
					((HE_ACTION_RECORD*) obj)->f_b4.s32 = q->f_100;
					evt_CallScriptFunction((char*) q, 1, x->f_8);
					q->f_104 = 0;
				}
				d3_SelectSceneContext(t, 1);
			}
		}
		else {
			if (e != 0 && e->f_0 == 0x68427244) {
				evt_RequestScriptExit((char*) e);
			}
			gm_AddTime((char*) base, 0, 5, 0);
			((HE_ACTION_RECORD*) obj)->action_state = 3;
			return;
		}
		((HE_ACTION_RECORD*) obj)->action_state = 2;
		if (((HE_ACTION_RECORD*) obj)->event_gfx_slot.s32 != 0 &&
			(*(int*) (gm_LocalPlayerSlot * 0x21c + ((int) &gm_SlotTableKindView + 0x1c6)) & 0x20000) != 0) {
			d3_FreeEventGfxSlot(((HE_ACTION_RECORD*) obj)->event_gfx_slot.s32);
			((HE_ACTION_RECORD*) obj)->event_gfx_slot.s32 = 0;
		}
		return;
	case 3:
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 2) {
			for (j = ((int) &gm_SlotTableKindView + 0x1c6); j < ((int) &gm_SlotTableKindView + 0x655c6); j += 0x21c) {
				if (*(unsigned short*) (j - 0x1c8) == 0xffff) {
					continue;
				}
				if ((*(int*) j & 0x20000) == 0) {
					continue;
				}
				cm_RequestChangeBits(*(int*) (j - 0x1c4), 0x1c8, 4, 0, 0x20000);
			}
		}
		*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
		id = ((HE_ACTION_RECORD*) obj)->f_52 + 1;
		((HE_ACTION_RECORD*) obj)->f_56.u16 = 6;
		((HE_ACTION_RECORD*) obj)->f_52 = id;
		((HE_ACTION_RECORD*) obj)->f_58 = 0;
		if (((HE_ACTION_RECORD*) obj)->event_gfx_slot.s32 != 0) {
			d3_FreeEventGfxSlot(((HE_ACTION_RECORD*) obj)->event_gfx_slot.s32);
			((HE_ACTION_RECORD*) obj)->event_gfx_slot.s32 = 0;
		}
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 2) {
			((HE_ACTION_RECORD*) obj)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, obj);
		}
		((HE_ACTION_RECORD*) obj)->pending_command_id = -1;
		return;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDDETL 0x0053c4c0 */
/* ADDRESS: GOLDDE 0x0054de60 */
void he_InitAction0x6d(char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
		((HE_ACTION_RECORD*) e)->f_ac.s32 = 0;
		((HE_ACTION_RECORD*) e)->f_b0 = 0;
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, e);
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
#define gm_GameTime (*(char (*)[1]) & gm_GameTime)
/* ADDRESS: GOLDTL 0x00556170 */
/* ADDRESS: GOLDDETL 0x0053c520 */
/* ADDRESS: GOLDDE 0x0054dec0 */
/* ADDRESS: GOLD 0x0054e110 */
void he_RunCityPopulationEvent(char* p)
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
		he_FreeAction(p);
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
		((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(1, p);
		break;
	case 1:
		gm_GetCityStatsSummary((char*) ts);
		f = (float) (((int*) ts)[8] - ((int*) ts)[4]) / (float) ((int*) ts)[8];
		*(float*) (p + 0xb0) = 1.0f - f;
		((HE_ACTION_RECORD*) p)->f_b4.f32 = f / (float) (((HE_ACTION_RECORD*) p)->f_ac.s32 + 2);
		gm_AddTime(p + 0x52, 1, 0, 0);
		if (ts[3] < 0.1) {
			*(float*) (p + 0xb0) = (2.0f - ts[9]) * *(float*) (p + 0xb0);
			((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(2, p);
			return;
		}
		else if (0.3 < ts[3]) {
			*(float*) (p + 0xb0) = fabs((ts[9] + 1.0f) * *(float*) (p + 0xb0));
			((HE_ACTION_RECORD*) p)->f_b4.f32 = fabs(((HE_ACTION_RECORD*) p)->f_b4.f32);
			((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(6, p);
			return;
		}
		COPY_UI(p);
		((HE_ACTION_RECORD*) p)->f_56.s16 = 0xf;
		((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(7, p);
		break;
	case 2:
		if (*(unsigned short*) (gm_GameTime + 4) >= 0x14) {
			COPY_UI(p);
			((HE_ACTION_RECORD*) p)->f_58 += 1;
			((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(7, p);
			return;
		}
		f = ((double (*)(void)) gm_RandomFloat01)();
		if (f > *(float*) (p + 0xb0)) {
			((HE_ACTION_RECORD*) p)->f_b8 = -1;
			((HE_ACTION_RECORD*) p)->f_b8 = ((
				int (*)(unsigned char, int, int, short, int, char, char, char)
			) cm_RequestAllocSpieler)(0xff, -1, -1, gm_RandomMod(0xc) + 0xf, -1, 0, 0, 2);
			COPY_UI(p);
			gm_AddTime(p + 0x52, 0, 0, 1);
			((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(3, p);
			return;
		}
		*(float*) (p + 0xb0) -= ((HE_ACTION_RECORD*) p)->f_b4.f32;
		COPY_UI(p);
		gm_AddTime(p + 0x52, 1, 0, 0);
		((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(2, p);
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
			((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(3, p);
			return;
		}
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) p)->f_b8) == 2) {
			gm_AddTime(p + 0x52, 1, 0, 0);
			((HE_ACTION_RECORD*) p)->f_b8 = -1;
			((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(6, p);
			return;
		}
		obj = cm_GetCommandResult(((HE_ACTION_RECORD*) p)->f_b8);
		ent = 0;
		initial_side = gm_RandomMod(2);
		initial_entity_state = 0;
		if (obj == 0) {
			gm_AddTime(p + 0x52, 1, 0, 0);
			((HE_ACTION_RECORD*) p)->f_b8 = -1;
			((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(6, p);
			return;
		}
		found = 0;
		n = 0x100;
		v = gm_RandomMod(0x100);
		while (!found && n) {
			ent = (BUILDING_RECORD*) (((int) lpGebaeudeINST) + v * 0xa9);
			type = ent->type.u8;
			if ((char) ((BUILDING_PROTOTYPE*) ((int) lpGebaeudePROT))[type].category == 1 &&
				gm_GetBuildingSlotLimits(type, limits) != 0 && ent->f_65.u8 < (unsigned short) limits[0]) {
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
		((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(1, p);
		break;
	}
	case 6: {
		int v;
		int n;
		int key;
		if (*(unsigned short*) (gm_GameTime + 4) >= 0x14) {
			COPY_UI(p);
			((HE_ACTION_RECORD*) p)->f_58 += 1;
			((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(7, p);
			return;
		}
		f = ((double (*)(void)) gm_RandomFloat01)();
		if (f > *(float*) (p + 0xb0)) {
			v = gm_RandomMod(0x300);
			n = 0x300;
			do {
				key = v * 0x21c;
				if (*(unsigned short*) (key + gm_EntitySlotTable) != 0xffff &&
					*(char*) (key + CITY_EVENT_SLOT_008) != 0 && *(key + (char*) ((int*) gm_SlotTableKindView)) == 0 &&
					*(int*) (key + CITY_EVENT_SLOT_16C) == 0) {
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
			((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(1, p);
			return;
		}
		*(float*) (p + 0xb0) -= ((HE_ACTION_RECORD*) p)->f_b4.f32;
		COPY_UI(p);
		gm_AddTime(p + 0x52, 1, 0, 0);
		((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(6, p);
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
			if (*(unsigned short*) (key + gm_EntitySlotTable) != 0xffff && *(char*) (key + CITY_EVENT_SLOT_008) != 0 &&
				((*(key + (char*) ((int*) gm_SlotTableKindView)) == 0 && *(int*) (key + CITY_EVENT_SLOT_170) == 0) ||
				 (*(key + (char*) ((int*) gm_SlotTableKindView)) == 1 && *(int*) (key + CITY_EVENT_SLOT_170) == 0))) {
				found = 0;
				i = 0x100;
				idx = gm_RandomMod(0x100);
				while (!found && i) {
					ent = (BUILDING_RECORD*) (((int) lpGebaeudeINST) + idx * 0xa9);
					type = ent->type.u8;
					if ((char) ((BUILDING_PROTOTYPE*) ((int) lpGebaeudePROT))[type].category == 1 &&
						gm_GetBuildingSlotLimits(type, limits) != 0 && ent->f_65.u8 < (unsigned short) limits[0]) {
						found = 1;
					}
					i--;
					idx = (idx + 1) % 0x100;
				}
				if (found != 0) {
					cm_RequestSetWohnsitz(*(int*) (v * 0x21c + gm_EntityIdField), ent->entity_id.s32);
				}
				break;
			}
			n--;
			v = (v + 1) % 0x300;
		} while (n != 0);
		gm_AddTime(p + 0x52, 0, 10, 0);
		if (((HE_ACTION_RECORD*) p)->f_56.u16 >= 0x16) {
			COPY_UI(p);
			((HE_ACTION_RECORD*) p)->f_58 = 0;
			((HE_ACTION_RECORD*) p)->f_52 += 1;
			((HE_ACTION_RECORD*) p)->f_56.s16 = 6;
			((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, p);
			return;
		}
		if (((HE_ACTION_RECORD*) p)->f_56.u16 < 0xf) {
			COPY_UI(p);
			((HE_ACTION_RECORD*) p)->f_58 += 1;
			((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, p);
			return;
		}
		((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(7, p);
		break;
	}
	}
}
#undef gm_GameTime
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

static int filler_556170(char* e)
{
	return *(int*) (e + 4);
}

/* ADDRESS: GOLDTL 0x00556a20 */
/* ADDRESS: GOLDDETL 0x0053cdd0 */
/* ADDRESS: GOLD 0x0054e9c0 */
/* ADDRESS: GOLDDE 0x0054e770 */
void he_StartAllocGeliebte(char* action)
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
	*(pos14_7f4c00*) clockPtr = gm_GameTime;

	gm_AddTime((char*) clockPtr, 0, 1, 0);
	if (target == 0) {
		((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, action);
		return;
	}
	if (target->f_1c8.s32 & 0x800000) {
		((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, action);
		return;
	}
	cm_SendLogAction("Alloc_Geliebte");
	cm_RequestChangeBits(target->entity_id.s32, 0x1c8, 4, 0x800000, 0);
	cm_RequestCopyEntityData(owner->entity_id.s32, target->entity_id.s32, 0x32, 1);
	cm_SendTraceEnd("Alloc_Geliebte AI");
	((HE_ACTION_RECORD*) action)->f_b4.s32 = 0;
	((HE_ACTION_RECORD*) action)->f_b8 = 2;
	((HE_ACTION_RECORD*) action)->f_bc = -1;
	((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(2, action);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLD 0x0054eae0 */
/* ADDRESS: GOLDTL 0x00556b40 */
/* ADDRESS: GOLDDETL 0x0053cef0 */
/* ADDRESS: GOLDDE 0x0054e890 */
void he_RunAction0x6f(char* e)
{
	char buf[0x200];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	int r;

	a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
	b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
	if (((HE_ACTION_RECORD*) e)->action_state == -1) {
		he_FreeAction(e);
		return;
	}
	if (((HE_ACTION_RECORD*) e)->action_state == -2) {
		if ((e[0x78] & 4) != 0) {
			he_FreeAction(e);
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
		he_FreeAction(e);
		return;
	}
	if ((e[0x78] & 4) != 0) {
		return;
	}
	if (a == 0) {
		gm_AddTime(e + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
		return;
	}
	if (((HE_ACTION_RECORD*) e)->action_state == 2) {
		r = cm_GetCommandStatus(((HE_ACTION_RECORD*) e)->pending_command_id);
		if (r == 0) {
			return;
		}
		if (r == 1) {
			gm_AddTime(e + 0x52, 0, 2, 0);
			((int (*)(int, char*)) cm_SendSetHE)(0, e);
			return;
		}
		if (r == 2) {
			gm_AddTime(e + 0x52, 0, 2, 0);
			((int (*)(int, char*)) cm_SendSetHE)(-1, e);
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
			((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
			return;
		}
		if (((HE_ACTION_RECORD*) e)->action_state == 3) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((int (*)(int, char*)) cm_SendSetHE)(0, e);
			return;
		}
		if (a->gender.c == 1) {
			io_FormatTextBuffer(buf, 0xb4, a->entity_index.u16);
		}
		else {
			io_FormatTextBuffer(buf, 0xb5, a->entity_index.u16);
		}
		he_RegisterApEvent(((HE_ACTION_RECORD*) e)->house, buf, -((HE_ACTION_RECORD*) e)->f_b8, 0);
		(((HE_ACTION_RECORD*) e)->f_b4.s32)++;
		gm_AddTime(e + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, e);
		return;
	}
	cm_RequestChangeBits(a->entity_id.s32, 0x1c8, 4, 0, 0x800000);
	gm_AddTime(e + 0x52, 0, 2, 0);
	((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void he_InitSimKrankheiten(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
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
	if (gm_IsEntityHomeInLocalShard(e)) {
		return 1;
	}
	return gm_IsLocalSimEntity((char*) e) != 0;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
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
		he_FreeAction(s);
		return;
	}
	io_FormatTextBuffer(
		buf,
		"-------> RunSimKrankheiten: calculating at <Day = %i Time = %i.2:%i.2>",
		((Clock_RunSimKrankheiten*) &gm_GameTime)->day,
		(*(int*) &((Clock_RunSimKrankheiten*) &gm_GameTime)->hour) & 0xffff,
		*(int*) ((Clock_RunSimKrankheiten*) &gm_GameTime)->minute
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
		((HE_ACTION_RECORD*) s)->f_b0 = steps[((int (*)(unsigned short)) gm_RandomMod)(16) & 0xffff];
		((HE_ACTION_RECORD*) s)->f_ac.s32 = ((int (*)(unsigned short)) gm_RandomMod)(0x300) & 0xffff;
	}
	if (((HE_ACTION_RECORD*) s)->action_state != 0) {
		return;
	}
	idx = ((HE_ACTION_RECORD*) s)->f_ac.s32;
	count = 12;
	do {
		p = &((Player_RunSimKrankheiten*) gm_EntitySlotTable)[idx];
		if (he_IsEntityEligibleForIllness((unsigned short*) p) != 0) {
			f = gm_RandomFloat01() * 100.0f;
			home = ((Player_RunSimKrankheiten*) gm_EntitySlotTable)[idx].home;
			y = 0.0f;
			x = 0.0f;
			if (home != 0) {
				if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) home].category == 2) {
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
			m = gm_HasActiveSpecialObject((char*) p, 0x2b3) != 0 ? y * 0.75f : y;
			if (f < m - x) {
				if (gm_ApplyRandomDisease((char*) p, &r, &g) != 0) {
					home2 = ((Player_RunSimKrankheiten*) gm_EntitySlotTable)[idx].home2;
					if (home2 != 0 && *(unsigned short*) (home2 + 0x27) != 0xffff &&
						(q = (unsigned char*) &((Player_RunSimKrankheiten*)
													gm_EntitySlotTable)[*(unsigned short*) (home2 + 0x27)]) != 0) {
						he_ResolveAccidentOutcome(s, (char*) p, (char*) q, home2, r, g);
					}
					else {
						if (g < gm_GetEntityHealth((char*) p) &&
							(((Player_RunSimKrankheiten*) gm_EntitySlotTable)[idx].type == 6 ||
							 ((Player_RunSimKrankheiten*) gm_EntitySlotTable)[idx].type == 7)) {
							io_FormatTextBuffer(buf, (char*) 0x163c, (char*) (r + 0x1632));
							he_PostEntityMessage(
								((Player_RunSimKrankheiten*) gm_EntitySlotTable)[idx].handle,
								-1,
								buf,
								0,
								0x5f7,
								str_empty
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
		((HE_ACTION_RECORD*) s)->f_56.u16 = 10;
		((HE_ACTION_RECORD*) s)->f_ac.s32 = 0;
		((HE_ACTION_RECORD*) s)->f_b0 = 0;
		((HE_ACTION_RECORD*) s)->f_b4.s32 = 0;
		((HE_ACTION_RECORD*) s)->f_52 = ((HE_ACTION_RECORD*) s)->f_52 + 1;
		return;
	}
	gm_AddTime((pos14_7f4c00*) (s + 0x52), 0, 0x1e, 0);
	if (((HE_ACTION_RECORD*) s)->f_56.u16 >= 0x12) {
		((HE_ACTION_RECORD*) s)->f_58 = 0;
		((HE_ACTION_RECORD*) s)->f_56.u16 = 10;
		((HE_ACTION_RECORD*) s)->f_52 = ((HE_ACTION_RECORD*) s)->f_52 + 1;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDDETL 0x0053d5d0 */
/* ADDRESS: GOLDDE 0x0054ef70 */
void he_InitDunkleEcke(char* u)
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
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	*(pos14_7f4c00*) (u + 0x44) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
	for (e = he_StartHandlungSearch(1, 0, 0x74); e != 0; e = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) e)->serial != ((HE_ACTION_RECORD*) u)->serial &&
			((HE_ACTION_RECORD*) e)->f_b0 == ((HE_ACTION_RECORD*) u)->f_b0) {
			break;
		}
	}
	if (e == 0) {
		gm_ResolveEntityById((void**) (&o), 0, 0, ((HE_ACTION_RECORD*) u)->f_b0);
		if (o != 0) {
			q = gm_QueryEntities(o->object_list_head.s32, 2, 6, 0, 0x12c);
			if (q != 0) {
				int t = gm_GameTime.a;

				cm_BeginPacketFieldDelta(q, ((OBJECT_INSTANCE*) q)->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, q - cm_PacketDeltaBase + 0x28, &t);
				cm_RequestChangeAttribute();
				cm_SendLogAction("Dunkle Ecke");
				((HE_ACTION_RECORD*) u)->f_ac.s32 =
					cm_SendAllocCharacter(0xe, o->entity_id.s32, -1, 0, 0, 0, "DunkleEcke");
				((HE_ACTION_RECORD*) u)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, u);
				cm_SendTraceEnd("Dunkle Ecke");
				return;
			}
		}
	}
	((HE_ACTION_RECORD*) u)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, u);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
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
		he_FreeAction(dlg_local);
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
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(1, dlg_local);
			return;
		}
		gm_AddTime((int*) (dlg_local + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) dlg_local)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(4, dlg_local);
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
			hit = (BUILDING_RECORD*) (lpGebaeudeINST + scan * 0xa9);
			proto = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[hit->type.u8];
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
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, dlg_local);
			return;
		}
		io_FormatTextBuffer(text, (int) "Dunkle Ecke: next target = %G", (void*) hit);
		e = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) dlg_local)->f_ac.s32);
		if (e != 0) {
			cm_SendCancelCharacterActions(e->entity_id.s32);
			ch_StartMovement(e->entity_id.s32, hit->entity_id.s32, -1, 0, 1, "Dunkle Ecke");
			gm_AddTime((int*) (dlg_local + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) dlg_local)->f_b8 = hit->entity_id.s32;
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(2, dlg_local);
			return;
		}
		gm_AddTime((int*) (dlg_local + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) dlg_local)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, dlg_local);
		return;
	}
	case 2: {
		char* e;
		float f;

		gm_ResolveEntityById((int*) &hit, 0, 0, ((HE_ACTION_RECORD*) dlg_local)->f_b8);
		gm_AddTime((int*) (dlg_local + 0x52), 0, 5, 0);
		if (hit == 0) {
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, dlg_local);
			return;
		}
		e = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) dlg_local)->f_ac.s32);
		if (e == 0) {
			gm_AddTime((int*) (dlg_local + 0x52), 0, 1, 0);
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, dlg_local);
			return;
		}
		if (gm_IsEntityAtBuilding(e, (char*) hit) == 0) {
			((HE_ACTION_RECORD*) dlg_local)->action_state = 2;
			gm_AddTime((int*) (dlg_local + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(2, dlg_local);
			return;
		}
		((HE_ACTION_RECORD*) dlg_local)->f_bc = ((HE_ACTION_RECORD*) dlg_local)->f_bc - 1;
		f = gm_GetEntitySkill(gm_EntitySlotTable + hit->slot_index.u16 * 0x21c, 2);
		if (((HE_ACTION_RECORD*) dlg_local)->f_c0 < 1) {
			((HE_ACTION_RECORD*) dlg_local)->f_c0 = ((HE_ACTION_RECORD*) dlg_local)->f_c0 + 1;
		}
		else {
			((HE_ACTION_RECORD*) dlg_local)->f_c0 += (gm_RandomFloat01() * 0.5f < f);
		}
		if (((HE_ACTION_RECORD*) dlg_local)->f_c0 > 2) {
			((HE_ACTION_RECORD*) dlg_local)->f_bc = 0;
		}
		gm_ResolveEntityById((int*) &hit, 0, 0, ((HE_ACTION_RECORD*) dlg_local)->f_b0);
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
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(3, dlg_local);
			return;
		}
		((HE_ACTION_RECORD*) dlg_local)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(1, dlg_local);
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
		gm_ResolveEntityById((int*) &hit, 0, 0, ((HE_ACTION_RECORD*) dlg_local)->f_b0);
		if (hit != 0 && hit->slot_index.u16 != 0xffff) {
			e = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) dlg_local)->f_ac.s32);
			if (e != 0 && gm_IsEntityAtBuilding(e, (char*) hit) == 0) {
				((HE_ACTION_RECORD*) dlg_local)->action_state = 3;
				gm_AddTime((int*) (dlg_local + 0x52), 0, 5, 0);
				((HE_ACTION_RECORD*) dlg_local)->pending_command_id =
					((int (*)(int, char*)) cm_SendSetHE)(3, dlg_local);
				return;
			}
			((HE_ACTION_RECORD*) dlg_local)->f_c0 = MAX(MIN(((HE_ACTION_RECORD*) dlg_local)->f_c0, 3), 0);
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
					if (cm_CrimeRecords[idx].id != -1 && cm_CrimeRecords[idx].state == 1 &&
						cm_CrimeRecords[idx].target_id !=
							*(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4) &&
						gm_CompareGameTime(dlg_local + 0x44, cm_CrimeRecords[idx].timestamp) != 1) {
						found[i] = cm_CrimeRecords[idx].id;
						i++;
					}
					tries--;
					idx = (idx + step) % 0x200;
				} while (tries != 0);
				((HE_ACTION_RECORD*) dlg_local)->f_c0 = i;
				j = 0;
				while (j < i) {
					cm_RequestLinkEvidence(found[j], *(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4));
					j++;
				}
				rec = gm_QueryEntities(hit->object_list_head.s32, 2, 6, 0, 0x12c);
				if (rec != 0) {
					cm_BeginPacketFieldDelta(rec, *(int*) (rec + 2));
					j = 0;
					do {
						((void (*)(int, int, unsigned short, void*)) cm_AppendPacketFieldDelta)(
							4,
							1,
							(unsigned short) (rec + 0x1c + j * 4 - cm_PacketDeltaBase),
							&found[j]
						);
						j++;
					} while (j < 3);
					cm_RequestChangeAttribute();
				}
			}
			if (((HE_ACTION_RECORD*) dlg_local)->f_c0 != 0) {
				io_FormatTextBuffer(text, 0x18a9);
				((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)(
					*(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4),
					-1,
					text,
					0,
					0x5ec,
					hit->entity_id.s32,
					((HE_ACTION_RECORD*) dlg_local)->f_b4.s32,
					0,
					str_empty
				);
			}
			else {
				io_FormatTextBuffer(text, 0x18aa);
				((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)(
					*(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4),
					-1,
					text,
					0,
					0x5ec,
					hit->entity_id.s32,
					((HE_ACTION_RECORD*) dlg_local)->f_b4.s32,
					0,
					str_empty
				);
			}
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, dlg_local);
			break;
		}
	fail:
		((HE_ACTION_RECORD*) dlg_local)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, dlg_local);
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

		gm_ResolveEntityById((int*) &hit, 0, 0, ((HE_ACTION_RECORD*) dlg_local)->f_b0);
		if (hit != 0 && hit->slot_index.u16 != 0xffff) {
			((HE_ACTION_RECORD*) dlg_local)->f_c0 = 0;
			k = 3;
			do {
				f = gm_GetEntitySkill(gm_EntitySlotTable + hit->slot_index.u16 * 0x21c, 2);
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
					if (cm_CrimeRecords[idx].id != -1 && cm_CrimeRecords[idx].state == 1 &&
						cm_CrimeRecords[idx].target_id !=
							*(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4) &&
						gm_CompareGameTime(dlg_local + 0x44, cm_CrimeRecords[idx].timestamp) != 1) {
						found[i] = cm_CrimeRecords[idx].id;
						i++;
					}
					tries--;
					idx = (idx + step) % 0x200;
				} while (tries != 0);
				((HE_ACTION_RECORD*) dlg_local)->f_c0 = i;
				j = 0;
				while (j < i) {
					cm_RequestLinkEvidence(found[j], *(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4));
					j++;
				}
				rec = gm_QueryEntities(hit->object_list_head.s32, 2, 6, 0, 0x12c);
				if (rec != 0) {
					cm_BeginPacketFieldDelta(rec, *(int*) (rec + 2));
					j = 0;
					do {
						((void (*)(int, int, unsigned short, void*)) cm_AppendPacketFieldDelta)(
							4,
							1,
							(unsigned short) (rec + 0x1c + j * 4 - cm_PacketDeltaBase),
							&found[j]
						);
						j++;
					} while (j < 3);
					cm_RequestChangeAttribute();
				}
			}
			if (((HE_ACTION_RECORD*) dlg_local)->f_c0 != 0) {
				io_FormatTextBuffer(text, 0x18a9);
				((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)(
					*(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4),
					-1,
					text,
					0,
					0x5ec,
					hit->entity_id.s32,
					((HE_ACTION_RECORD*) dlg_local)->f_b4.s32,
					0,
					str_empty
				);
				*(pos14_7f4c00*) (dlg_local + 0x52) = gm_GameTime;
			}
			else {
				io_FormatTextBuffer(text, 0x18aa);
				((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)(
					*(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4),
					-1,
					text,
					0,
					0x5ec,
					hit->entity_id.s32,
					((HE_ACTION_RECORD*) dlg_local)->f_b4.s32,
					0,
					str_empty
				);
				*(pos14_7f4c00*) (dlg_local + 0x52) = gm_GameTime;
			}
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, dlg_local);
			return;
		}
		((HE_ACTION_RECORD*) dlg_local)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, dlg_local);
		return;
	}
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDDETL 0x0053e1b0 */
/* ADDRESS: GOLDDE 0x0054fb50 */
void he_AllocSmokeEffect(char* o)
{
	BUILDING_RECORD* e;
	char* t;

	gm_ResolveEntityById((void**) (&e), 0, 0, ((HE_ACTION_RECORD*) o)->f_ac.s32);
	if (e != 0 && e->scene_object.s32 != 0) {
		t = gm_LookupSpecialObject(*(unsigned short*) (o + 0xc2));
		if (t != 0 && ((SPECIAL_OBJECT_OFFER*) t)->f_4 != 0) {
			*(pos14_7f4c00*) (o + 0xb4) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (o + 0xb4), 0, ((SPECIAL_OBJECT_OFFER*) t)->f_4, 0);
			((HE_ACTION_RECORD*) o)->f_b0 = 0;
			((HE_ACTION_RECORD*) o)->action_state = 0;
			return;
		}
	}
	he_FreeAction(o);
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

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
	d3_CreateObjectParticleEffect(o->scene_object.s32, "Rauch", 1, c, v, 0x12c, 1, 30.0f, 2.0f, 7.5f, 0.4f, 1.0f);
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
	((void (*)(int, char*, int, struct EFFECT_RGBA, float*, int, int, float, float, float, float, float))
		 d3_CreateObjectParticleEffect)(
		o->scene_object.s32,
		"punkte_nm_2",
		1,
		c,
		v,
		0x12c,
		1,
		50.0f,
		1.0f,
		2.0f,
		0.5f,
		0.5f
	);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDDETL 0x0053e340 */
/* ADDRESS: GOLDDE 0x0054fce0 */
void he_RunTimedEffectAction(char* action)
{
	char* target;
	int saved_ctx;

	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		gm_ResolveEntityById((void**) (&target), 0, 0, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (target == 0 || ((BUILDING_RECORD*) target)->scene_object.p == 0) {
			goto kill;
		}
		saved_ctx = d3_CurrentContextIndex;
		d3_SelectSceneContext(0, 1);
		if (*(unsigned short*) (action + 0xc2) == 0x177) {
			*(char**) (action + 0xb0) = ((char* (*)(char*) ) he_SpawnTimedRauchEffect)(target);
		}
		else if (*(unsigned short*) (action + 0xc2) == 0x178) {
			*(char**) (action + 0xb0) = ((char* (*)(char*) ) he_SpawnTimedPunkteEffect)(target);
		}
		d3_SelectSceneContext(saved_ctx, 1);
		((HE_ACTION_RECORD*) action)->action_state = *(char**) (action + 0xb0) != 0 ? 1 : -1;
		break;
	case 1:
		if (gm_CompareGameTime(&gm_GameTime, action + 0xb4) == 1) {
			if (*(char**) (action + 0xb0) != 0 && m_is_tracked(*(char**) (action + 0xb0)) != 0) {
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
		gm_ResolveEntityById((void**) (&target), 0, 0, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (*(char**) (action + 0xb0) != 0 && m_is_tracked(*(char**) (action + 0xb0)) != 0) {
			saved_ctx = d3_CurrentContextIndex;
			d3_SelectSceneContext(0, 1);
			d3_FreeMeshObject(*(char**) (action + 0xb0));
			d3_SelectSceneContext(saved_ctx, 1);
		}
	kill:
		he_FreeAction(action);
		break;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDDETL 0x0053e4e0 */
/* ADDRESS: GOLDDE 0x0054fe80 */
void he_AllocUnkendunk(char* o)
{
	char* t;

	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	t = gm_LookupSpecialObject(0x178);
	if (t != 0 && ((SPECIAL_OBJECT_OFFER*) t)->f_4 != 0) {
		*(pos14_7f4c00*) (o + 0xb0) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (o + 0xb0), 0, ((SPECIAL_OBJECT_OFFER*) t)->f_4, 0);
		return;
	}
	he_FreeAction(o);
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDTL 0x00558220 */
/* ADDRESS: GOLD 0x00550170 */
/* ADDRESS: GOLDDETL 0x0053e580 */
/* ADDRESS: GOLDDE 0x0054ff20 */
void he_RunUnkendunk(char* obj)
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
		he_FreeAction(obj);
		return;
	}
	if (v != 0) {
		return;
	}
	q = gm_SearchTable67(((HE_ACTION_RECORD*) obj)->f_ac.s32);
	if (q == 0) {
		he_FreeAction(obj);
		return;
	}
	for (i = 0; i < 768; i++) {
		slot = &((ENTITY_SLOT*) gm_EntitySlotTable)[i];
		id = &slot->entity_id.s32;
		if (slot->health.u8 > 0 && slot->character_instance.s32 != 0 && slot->home_building.vp == q &&
			slot->current_building.s32 != 0 && ((double (*)(void)) gm_RandomFloat01)() > 0.5 &&
			*(int*) (slot->character_instance.p + 0x2c) == ((HE_ACTION_RECORD*) obj)->f_ac.s32) {
			e = (char*) sim_StartEntityQueryByType(slot->current_building.up);
			cm_RequestChangePlayerHe(*id, 0, 0);
			cm_RequestCancelEntityEvent(*id);
			if (e != 0) {
				ch_StartMovement(*id, *(int*) (slot->current_building.p + 1), *(int*) (e + 2), 0, 0, "Unkendunk");
			}
		}
	}
	*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
	gm_AddTime(obj + 0x52, 0, 0x1e, 0);
	if (gm_CompareGameTime(&gm_GameTime, obj + 0xb0) == 1) {
		he_FreeAction(obj);
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDTL 0x00558370 */
/* ADDRESS: GOLDDETL 0x0053e6d0 */
/* ADDRESS: GOLD 0x005502c0 */
/* ADDRESS: GOLDDE 0x00550070 */
int he_SpawnSensenmann(char* action)
{
	int savedContext;
	int v3;
	int v5;
	int v6;
	int v7;
	void* out;
	int v1;
	VEC cur;
	VEC pos;
	VEC rot;
	VEC dir;

	savedContext = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	v3 = (int) action;
	gm_ResolveEntityById(&out, 0, 0, ((HE_ACTION_RECORD*) v3)->f_b0);
	v5 = (int) out;
	if (v5 == 0) {
		goto fail;
	}
	v1 = *(int*) (v5 + 0x61);
	if (!v1 || !(v1 = *(int*) (v1 + 0x1cc)) || !*(int*) (v1 + SENS_MODEL_OFS)) {
		goto fail;
	}

	{
		v6 = v5;
		gm_ResolveEntityById(&out, 0, 0, ((HE_ACTION_RECORD*) v3)->f_b4.s32);
		v5 = (int) out;
		if (v5 == 0) {
			goto fail;
		}
		v1 = *(int*) (v5 + 0x61);
		if (!v1 || !(v1 = *(int*) (v1 + 0x1cc)) || !*(int*) (v1 + SENS_MODEL_OFS)) {
			goto fail;
		}
		v7 = v5;

		if (((HE_ACTION_RECORD*) v3)->f_c4.s32 == 0) {
			d3_TransformPoint(*(int*) (v6 + 0x61), *(int*) (v6 + 0x61) + 0x4c, &cur.x);
			cur.y =
				cur.y + *(float*) (*(int*) (*(int*) (*(int*) (v6 + 0x61) + 0x1cc) + SENS_MODEL_OFS) + 0x1d4) + 80.0f;
			d3_TransformPoint(*(int*) (v7 + 0x61), *(int*) (v7 + 0x61) + 0x4c, &pos.x);
			pos.y =
				pos.y + *(float*) (*(int*) (*(int*) (*(int*) (v7 + 0x61) + 0x1cc) + SENS_MODEL_OFS) + 0x1d4) + 80.0f;
			rot.x = 0;
			rot.y = 0;
			rot.z = 0;
			dir.x = pos.x - cur.x;
			dir.y = pos.y - cur.y;
			dir.z = pos.z - cur.z;
			rot.y = d3_WrapYawDelta(d3_UnitAxisVectors, &dir.x);
		}
		else {
			*(int*) &rot.x = *(int*) (v3 + 0xe0);
			*(int*) &rot.y = *(int*) (v3 + 0xe4);
			*(int*) &rot.z = *(int*) (v3 + 0xe8);
			*(int*) &cur.x = ((HE_ACTION_RECORD*) v3)->f_d0.s32;
			*(int*) &cur.y = *(int*) (v3 + 0xd4);
			*(int*) &cur.z = *(int*) (v3 + 0xd8);
			d3_TransformPoint(*(int*) (v7 + 0x61), *(int*) (v7 + 0x61) + 0x4c, &pos.x);
			pos.y =
				pos.y + *(float*) (*(int*) (*(int*) (*(int*) (v7 + 0x61) + 0x1cc) + SENS_MODEL_OFS) + 0x1d4) + 80.0f;
			dir.x = pos.x - cur.x;
			dir.y = pos.y - cur.y;
			dir.z = pos.z - cur.z;
		}
		v5 = d3_CreateSceneModelObject(0, &cur.x, &rot.x, "Sensenmann");
		((HE_ACTION_RECORD*) v3)->f_c8.s32 = v5;
		if (v5 == 0) {
			d3_SelectSceneContext(savedContext, 1);
			return 0;
		}
		{
			((HE_ACTION_RECORD*) v3)->f_c4.s32 = 1;
			*(int*) (v3 + 0xe0) = *(int*) (v5 + 0x84);
			*(int*) (v3 + 0xe4) = *(int*) (v5 + 0x88);
			*(int*) (v3 + 0xe8) = *(int*) (v5 + 0x8c);
			((HE_ACTION_RECORD*) v3)->f_d0.s32 = *(int*) (v5 + 0x4c);
			*(int*) (v3 + 0xd4) = *(int*) (v5 + 0x50);
			*(int*) (v3 + 0xd8) = *(int*) (v5 + 0x54);
			*(unsigned char*) (v5 + SENS_FLAG0_OFS) = *(unsigned char*) (v5 + SENS_FLAG0_OFS) & SENS_FLAG0_AND;
			*(unsigned char*) (((HE_ACTION_RECORD*) v3)->f_c8.s32 + SENS_FLAG1_OFS) =
				*(unsigned char*) (((HE_ACTION_RECORD*) v3)->f_c8.s32 + SENS_FLAG1_OFS) | SENS_FLAG1_OR;
			*(unsigned char*) (((HE_ACTION_RECORD*) v3)->f_c8.s32 + SENS_FLAG2_OFS) =
				*(unsigned char*) (((HE_ACTION_RECORD*) v3)->f_c8.s32 + SENS_FLAG2_OFS) & SENS_FLAG2_AND;
			d3_ApplyObjectAnimation(((HE_ACTION_RECORD*) v3)->f_c8.s32, "*sensenmann.baf", 1);
			((HE_ACTION_RECORD*) v3)->f_ec = gm_GameTicks;
			d3_SelectSceneContext(savedContext, 1);
			return 1;
		}
	}
fail:
	d3_SelectSceneContext(savedContext, 1);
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
	d3_SelectSceneContext(0, 1);
	block = action->f_c8.s32;
	if (block != 0) {
		rec = *(int*) (block + 0x1cc);
		if (rec != 0 && *(int*) (rec + SENSEN_MODEL_READY_OFF) != 0) {
			gm_ResolveEntityById(&handle, 0, 0, action->f_b4.s32);
			if (handle != 0) {
				rec = ((BUILDING_RECORD*) handle)->scene_object.s32;
				if (rec != 0) {
					level = *(int*) (rec + 0x1cc);
					if (level != 0 && *(int*) (level + SENSEN_MODEL_READY_OFF) != 0) {
						float pos1[4];
						float pos2[4];
						float dir[4];
						float scale;
						int speed;

						if (*(int*) (action->f_c8.s32 + 0x1d0) != 0) {
							action->f_ec = gm_GameTicks;
							d3_SelectSceneContext(saved, 1);
							return 1;
						}
						d3_TransformPoint((char*) rec, (char*) rec + 0x4c, pos1);
						block = action->f_c8.s32;
						d3_TransformPoint((char*) block, (char*) block + 0x4c, pos2);
						dir[0] = pos1[0] - pos2[0];
						dir[1] = pos1[1] - pos2[1];
						dir[1] = 0.0f;
						dir[2] = pos1[2] - pos2[2];
						{
							int row;
							int col;
							float len;

							len = sqrt((dir[0] * dir[0] + dir[2] * dir[2]));
							d3sm_3D2SuperMap(tp_ch_PathGrid, pos1, &col, &row, &scale);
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
							level = tp_ch_PathGrid;
							speed = gm_GetGameSpeedSetting();
							action->f_ec = gm_GameTicks;
							scale = ((float) (unsigned int) speed * 0.25f + 0.5f) * scale;
							d3_NormalizeVector(dir);
							dir[0] = scale * dir[0];
							dir[1] = scale * dir[1];
							dir[2] = scale * dir[2];
							pos1[0] = dir[0] + pos2[0];
							pos1[1] = dir[1] + pos2[1];
							pos1[2] = dir[2] + pos2[2];
							d3sm_3D2SuperMap(level, pos1, &row, &col, &len);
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
						d3_SetNodePosition((char*) rec, pos1);
					done:
						d3_SelectSceneContext(saved, 1);
						return ret;
					}
				}
			}
		}
	}
	d3_SelectSceneContext(saved, 1);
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
	d3_SelectSceneContext(0, 1);
	c = u->f_c8.p;
	if (c != 0 && *(char**) (c + 0x1cc) != 0 && *(char**) (*(char**) (c + 0x1cc) + SENSEN_MODEL_READY_OFF) != 0) {
		gm_ResolveEntityById((void**) (&x), 0, 0, u->f_b4.s32);
		if (x != 0 && x->scene_object.p != 0 && *(char**) (x->scene_object.p + 0x1cc) != 0 &&
			*(char**) (*(char**) (x->scene_object.p + 0x1cc) + SENSEN_MODEL_READY_OFF) != 0) {
			d3_TransformPoint(x->scene_object.p, x->scene_object.p + 0x4c, &a);
			a.y =
				(a.y + *(float*) (*(char**) (*(char**) (x->scene_object.p + 0x1cc) + SENSEN_MODEL_READY_OFF) + 0x1d4)) +
				80.0f;
			d3_TransformPoint(u->f_c8.p, u->f_c8.p + 0x4c, &b);
			d.x = a.x - b.x;
			d.y = a.y - b.y;
			d.z = a.z - b.z;
			d3_WrapYawDelta(&d, u->f_c8.p + 0x84);
			u->f_e0 = *(int*) (u->f_c8.p + 0x84);
			u->f_e4 = *(int*) (u->f_c8.p + 0x88);
			u->f_e8 = *(int*) (u->f_c8.p + 0x8c);
			u->f_d0.f32 = b.x;
			*(float*) (((char*) u) + 0xd4) = b.y;
			*(float*) (((char*) u) + 0xd8) = b.z;
			u->f_c4.s32 = 1;
			d3_SelectSceneContext(t, 1);
			return 1;
		}
	}
	d3_SelectSceneContext(t, 1);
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
	d3_SelectSceneContext(0, 1);

	view = eventRecord->f_c8.p;
	if (view == 0) {
		goto fail;
	}
	view = *(char**) (view + 0x1cc);
	if (view == 0) {
		goto fail;
	}
	if (*(int*) (view + he_VIEW_RENDER_OFFSET) == 0) {
		goto fail;
	}
	gm_ResolveEntityById((int*) &ent, 0, 0, eventRecord->f_b4.s32);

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
	if (*(int*) (view + he_VIEW_RENDER_OFFSET) == 0) {
		goto fail;
	}
	view = ent->scene_object.p;
	d3_TransformPoint(view, view + 0x4c, from);

	from[1] = from[1] + *(float*) (*(char**) (*(char**) (ent->scene_object.p + 0x1cc) + he_VIEW_RENDER_OFFSET) + 0x1d4);
	from[1] = from[1] + 80.0f;

	d3_TransformPoint(eventRecord->f_c8.p, eventRecord->f_c8.p + 0x4c, to);
	delta[0] = from[0] - to[0];
	delta[1] = from[1] - to[1];
	delta[2] = from[2] - to[2];
	d3_TransformDirection(eventRecord->f_c8.p, (char*) &d3_UnitAxisVectors, aim);
	angle = d3_WrapYawDelta(aim, delta);
	view = eventRecord->f_c8.p;
	if (view == 0) {
		goto fail;
	}
	aim[0] = *(float*) (view + 0x84);
	aim[1] = *(float*) (view + 0x88);
	aim[2] = *(float*) (view + 0x8c);
	aim[1] = aim[1] + angle;
	d3_AnimateObjectTransform(view, to, aim, 0x78, 8);
	d3_SelectSceneContext(saved, 1);
	return 1;
fail:
	d3_SelectSceneContext(saved, 1);
	return 0;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDTL 0x00558d10 */
/* ADDRESS: GOLDDETL 0x0053f070 */
/* ADDRESS: GOLDDE 0x005509f0 */
void he_PickNextSensenmannTarget(char* e)
{
	char buf[0x200];
	pos14_7f4c00* clock;
	Bld* p;
	BUILDING_PROTOTYPE* q;
	int idx;
	unsigned int bit_lo;
	unsigned int bit_hi;
	int n;

	clock = (pos14_7f4c00*) (e + 0x52);
	*clock = gm_GameTime;
	idx = ((HE_ACTION_RECORD*) e)->f_b8;
	n = 0x100;
	do {
		bit_hi = 0;
		p = &((Bld*) lpGebaeudeINST)[idx];
		q = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->kind];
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
		he_FreeAction(e);
	}
	else {
		io_FormatTextBuffer(buf, "EvtSensenmann: next target = %G", p);
	}
	((HE_ACTION_RECORD*) e)->f_b4.s32 = p->id;
	if (he_SpawnSensenmann(e) == 0) {
		he_FreeAction(e);
	}
	gm_AddTime(clock, 0, 0xf, 0);
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDDETL 0x0053f1e0 */
/* ADDRESS: GOLDDE 0x00550b60 */
void EvtSensenmann(char* e)
{
	int n;
	char buf[0x200];
	int r;
	int idx;
	unsigned int lo;
	unsigned int hi;
	Bld* p;
	BUILDING_PROTOTYPE* q;

	if (((HE_ACTION_RECORD*) e)->action_state == -2 || ((HE_ACTION_RECORD*) e)->action_state == -1) {
		if (((HE_ACTION_RECORD*) e)->f_c8.s32 != 0) {
			d3_DestroyObject((D3_OBJECT*) (((HE_ACTION_RECORD*) e)->f_c8.s32));
		}
		if (he_SensenmannMusicActive != 0) {
			msx_RestoreMusicIfAllowed();
		}
		he_SensenmannMusicActive = 0;
		he_FreeAction(e);
		return;
	}
	if (((HE_ACTION_RECORD*) e)->f_c8.s32 == 0 && he_SpawnSensenmann(e) == 0) {
		he_FreeAction(e);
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
	*(struct pos14_EvtSensenmann*) (e + 0x52) = (*(struct pos14_EvtSensenmann*) &gm_GameTime);
	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		r = he_StepSensenmannMove(e);
		if (r == 1) {
			((HE_ACTION_RECORD*) e)->action_state = 0;
			gm_AddTime(e + 0x52, 0, 2, 0);
			return;
		}
		if (r == 2) {
			((HE_ACTION_RECORD*) e)->f_b0 = ((HE_ACTION_RECORD*) e)->f_b4.s32;
			if (((HE_ACTION_RECORD*) e)->f_c0 <= 0) {
				if (((HE_ACTION_RECORD*) e)->f_c0 == 0) {
					((HE_ACTION_RECORD*) e)->f_b4.s32 = ((HE_ACTION_RECORD*) e)->f_ac.s32;
					if (he_PlaceSensenmannCamera(e)) {
						gm_AddTime(e + 0x52, 0, 0xf, 0);
						((HE_ACTION_RECORD*) e)->action_state = 2;
						((HE_ACTION_RECORD*) e)->f_c0 = ((HE_ACTION_RECORD*) e)->f_c0 - 1;
						return;
					}
					gm_AddTime(e + 0x52, 0, 2, 0);
					((HE_ACTION_RECORD*) e)->action_state = -1;
					return;
				}
				((HE_ACTION_RECORD*) e)->action_state = -1;
				return;
			}
			n = 0x100;
			idx = ((HE_ACTION_RECORD*) e)->f_b8;
			do {
				lo = 0;
				p = &((Bld*) lpGebaeudeINST)[idx];
				q = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->kind];
				hi = 0;
				if (q->category > 0x1f) {
					hi = 1 << (q->category - 0x20);
				}
				else {
					lo = 1 << q->category;
				}
				if (p->x27 != 0xffff && ((lo & 0x807c4110) || (hi & 1))) {
					break;
				}
				p = 0;
				n--;
				idx = (idx + ((HE_ACTION_RECORD*) e)->f_bc) % 256;
			} while (n != 0);
			((HE_ACTION_RECORD*) e)->f_b8 = (((HE_ACTION_RECORD*) e)->f_bc + idx) % 256;
			if (p == 0) {
				((HE_ACTION_RECORD*) e)->action_state = -1;
				return;
			}
			io_FormatTextBuffer(buf, "EvtSensenmann: next target = %G", p);
			((HE_ACTION_RECORD*) e)->f_b4.s32 = p->id;
			((HE_ACTION_RECORD*) e)->f_c0 = ((HE_ACTION_RECORD*) e)->f_c0 - 1;
			if (he_PlaceSensenmannCamera(e)) {
				gm_AddTime(e + 0x52, 0, 0xf, 0);
				((HE_ACTION_RECORD*) e)->action_state = 2;
				return;
			}
			gm_AddTime(e + 0x52, 0, 2, 0);
			((HE_ACTION_RECORD*) e)->action_state = -1;
			return;
		}
		gm_AddTime(e + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) e)->action_state = -1;
		return;
	case 2:
		gm_AddTime(e + 0x52, 0, 2, 0);
		if (he_AimSensenmann(e)) {
			((HE_ACTION_RECORD*) e)->action_state = 0;
			return;
		}
		he_BroadcastReaperEvent();
		((HE_ACTION_RECORD*) e)->action_state = -1;
		return;
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDDETL 0x0053f520 */
/* ADDRESS: GOLDDE 0x00550ea0 */
void he_InitAction0x79Report(char* e)
{
	*(int*) (e + 0x70) = 0;
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	*(short*) (e + 0x56) = 7;
	*(int*) (e + 0x58) = 0;
}

/* ADDRESS: GOLDTL 0x00559200 */
/* ADDRESS: GOLDDETL 0x0053f560 */
/* ADDRESS: GOLDDE 0x00550ee0 */
/* ADDRESS: GOLD 0x00551130 */
void he_BroadcastLeaderboard(char* o)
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
			io_FormatTextBuffer(text, "%s", i + 0x16b7);
			strncpy(h + 6 + i * 0x18, text, 0x18);
			h[6 + i * 0x18 + 0x17] = 0;
		}
		strcpy(h + 0x7e, gm_CityDisplayNames + gm_ActiveTownIndex * 0x2f4);
		strcpy(h + 0x9e, "Verm\xf6gen");
		strcpy(h + 0xb6, "Gewinnpunkte");
		h[0xce] = n;
		nt_SendBroadcast(h, *(unsigned short*) (h + 4));
		for (i = 0; i < n; i++) {
			*(unsigned short*) (g + 0) = 1;
			*(unsigned short*) (g + 2) = 2;
			*(unsigned short*) (g + 4) = 0xb9;
			e = ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) rows[i]]);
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
			*(s5_559200*) (g + 0x14) = *(s5_559200*) (e + 0x80);
			strncpy(g + 0x19, e + 0x30, 0x18);
			g[0x30] = 0;
			io_FormatTextBuffer(text, "%s", (e[9] ? 0x18f : 0x130) + (unsigned char) e[0x164]);
			strncpy(g + 0x31, text, 0x20);
			g[0x50] = 0;
			io_FormatTextBuffer(text, "%s", (e[9] ? 0x11e : 0x114) + (unsigned char) e[0xd]);
			strncpy(g + 0x51, text, 0x20);
			g[0x50] = 0;
			io_FormatTextBuffer(text, "%s", (e[9] ? 0x27b : 0x253) + (unsigned char) e[0x166]);
			strncpy(g + 0x71, text, 0x24);
			g[0x94] = 0;
			io_FormatTextBuffer(text, "%s", (e[9] ? 0x27b : 0x253) + (unsigned char) e[0x169]);
			strncpy(g + 0x95, text, 0x24);
			g[0xb8] = 0;
			nt_SendBroadcast(g, *(unsigned short*) (g + 4));
		}
		*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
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
		*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
		((HE_ACTION_RECORD*) o)->f_56.s16 = 0xb;
		((HE_ACTION_RECORD*) o)->f_58 = 0;
		((HE_ACTION_RECORD*) o)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, o);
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
		gm_ResolveEntityById((void**) (&r), 0, 0, s->item);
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
		if (gm_IsEntityAtBuilding(o, r) == 0 && gm_GameTimeHour < 0x16) {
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
	if (n + (gm_HourlyWeatherSlots.snow_effect != 0) + (gm_HourlyWeatherSlots.rain_effect != 0 ? 2 : 0) * 2 >= 10) {
		goto fail;
	}
	if (s[9] != 0) {
		goto fail;
	}
	if (gm_GameTimeHour < 11) {
		goto fail;
	}
	if ((float) (n - m) / (n + 1) < 0.66f) {
		flt[0] = 0x402c20;
		flt[1] = 0x20a0;
	}
	if (gm_FindEntityCandidatesInRange(
			&((struct house_he_TryDispatchNpcAction*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
			1,
			&flt[0],
			0.0f,
			100.0f,
			(unsigned short*) &x
		) == 0 &&
		gm_FindEntityCandidatesInRange(
			&((struct house_he_TryDispatchNpcAction*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
			1,
			&flt[1],
			0.0f,
			100.0f,
			(unsigned short*) &x
		) == 0) {
		goto fail;
	}
	f.mask = 0xa7f4c3a0;
	h = &((struct house_he_TryDispatchNpcAction*) gm_EntitySlotTable)[(unsigned short) x];
	f.b = 1;
	if (h->who != 0) {
		tgt = *(int*) (h->who + 1);
	}
	else {
		if (((int (*)(struct house_he_TryDispatchNpcAction*, int, F8, int, float, int*)) ai_FindEntityInFavorRange)(
				&((struct house_he_TryDispatchNpcAction*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
				0,
				f,
				0,
				100.0f,
				&tgt
			) == 0) {
			goto fail;
		}
	}
	if (!(((double (*)(void)) gm_RandomFloat01)() > n * 0.1f)) {
		goto fail;
	}
	gm_ResolveEntityById((void**) (&n), 0, 0, tgt);
	if (n != 0) {
		idx = (n - (*(int*) &lpGebaeudeINST)) / 0xa9;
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
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/haende_reiben", 1);
		break;
	case 1:
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/herranwinken", 1);
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/haende_reiben", 1);
		break;
	case 2:
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/kinn_kratzen", 1);
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/haende_reiben", 1);
		break;
	case 3:
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/durch_haar_fahr", 1);
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/herranwinken", 1);
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/haende_reiben", 1);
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
	GebProt_559aa0* prot;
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
	gm_ResolveEntityById((void**) &state.record, 0, 0, job->item);
	state.found = 0;
	if (state.record != 0) {
		int divisor;

		count = (POLITICIAN_RAIN_EFFECT != 0 ? 2 : 0) + (POLITICIAN_SNOW_EFFECT != 0);
		divisor = (((int (*)(unsigned short)) gm_RandomMod)(6) & 0xffff) + count + 2;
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
				ch_PlayRandomGesture((char*) entity);
				job->flags |= 0x10;
				return;
			}
		}
	}
	job->flags &= 0xef;
	cm_SendCancelCharacterActions(entity->entity_id.u32);
	if (POLITICIAN_CHANCE < (float) ((double (*)(void)) gm_RandomFloat01)()) {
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
			if (count != 0 && he_PickNearestWirtshaus((char*) entity, count, (void**) list, &pick, &state.found) != 0) {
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
			state.record = (char*) (POLITICIAN_BUILDING_INST + value * 0xa9);
			if (*(char*) state.record != 0) {
				bit_lo = 0;
				prot = (GebProt_559aa0*) POLITICIAN_BUILDING_PROT + (unsigned char) *state.record;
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
	prot = (GebProt_559aa0*) POLITICIAN_BUILDING_PROT + (unsigned char) *state.record;
	if (prot->type != 0x16 && prot->type != 7 && prot->type != 0x0f) {
		ch_StartMovement(job->house, job->item, -1, 0, 1, "Sim Politicians");
	}
	else {
		ch_StartMovement(job->house, job->item, -1, 0, 0, "Sim Politicians");
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDDETL 0x005401f0 */
/* ADDRESS: GOLDDE 0x00551b70 */
void he_RunPoliticians(char* u)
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
		*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 5, 0);
		n = 0;
		((HE_ACTION_RECORD*) u)->pending_command_id = -1;
		if (((HE_ACTION_RECORD*) u)->f_56.u16 >= 0x11) {
			for (i = 0; i < 10; i++) {
				if (he_ReturnPoliticianFromJob(&((struct job*) (u + 0xac))[i]) == 2) {
					n++;
				}
			}
			if (n == 0) {
				((HE_ACTION_RECORD*) u)->f_56.u16 = n;
				(((HE_ACTION_RECORD*) u)->f_52)++;
			}
			((int (*)(int, char*)) cm_SendSetHE)(0, u);
			return;
		}
		for (i = 0; i < 10; i++) {
			if (((struct job*) (u + 0xac))[i].flags & 4) {
				he_ReturnPoliticianFromJob(&((struct job*) (u + 0xac))[i]);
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
				*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
				gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
				break;
			}
		}
		((int (*)(int, char*)) cm_SendSetHE)(0, u);
	}
	else {
		he_FreeAction(u);
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0055a020 */
void he_FreeActionHandler123InitThunk(void)
{
	he_FreeAction();
}

/* ADDRESS: GOLDTL 0x0055a030 */
void he_FreeActionHandler123StepThunk(void)
{
	he_FreeAction();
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
	*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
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
			io_FormatTextBuffer(buf, 0x10bc, (unsigned char*) gm_CityDisplayNames + gm_ActiveTownIndex * 0x2f4);
		}
		else {
			io_FormatTextBuffer(buf, 0x10be, (unsigned char*) gm_CityDisplayNames + gm_ActiveTownIndex * 0x2f4);
		}
		p = (unsigned char*) ((char*) gm_SlotTableKindView);
		do {
			if (*p == 6 || *p == 7) {
				he_PostEntityMessage(*(unsigned int*) (p + 2), -1, buf, 0x20, 0x600, str_empty);
			}
			p += 0x21c;
		} while ((int) p < ((int) g_entity_base + 0x2));
		((HE_ACTION_RECORD*) action)->action_state = 0;
		gm_AddTime((unsigned char*) action + 0x52, 1, 0, 0);
		return;
	}
	else {
		if (idx >= 0 && idx < 6) {
			cnt = amt_FindOfficeSlotsByKind(*(int*) (action + 0xb0 + idx * 4), 6, arr);
			for (i = 0, r = (unsigned char*) arr; i < cnt; i++) {
				office_id = *(int*) (r + 4);
				office_holder = gm_LookupEntityRecordById(office_id);
				if (office_holder != 0 && amt_GetRoleTemplate(r[8], tmp)) {
					if (((HE_ACTION_RECORD*) action)->f_ac.s32 == 1 &&
						((unsigned char) *(tmp + 2) == 9 || ((*(2 + tmp)) & 0xFF) == 6)) {
						if ((short) ((unsigned short (*)(unsigned short)) gm_RandomMod)(3) != 0) {
							amt_SendOfficeCommand(*r, 0, 0, 4, 0xff);
						}
					}
					if (office_holder->entity_state.u8 != 3) {
						n = 0;
						p = (unsigned char*) gm_EntityIdField;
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
						} while ((int) p < ((int) g_entity_base + 0x4));
						if (n != 0) {
							if ((office_holder->entity_state.u8 == 6 || office_holder->entity_state.u8 == 7)) {
								if (!(((HE_ACTION_RECORD*) action)->f_ac.s32 != 0)) {
									io_FormatTextBuffer(buf, 0x10bd, office_holder->entity_index.u16);
									he_PostEntityMessage(office_holder->entity_id.s32, -1, buf, 1, 0x5fd, str_empty);
								}
								else {
									io_FormatTextBuffer(buf, 0x10bf, office_holder->entity_index.u16);
									he_PostEntityMessage(office_holder->entity_id.s32, -1, (buf), 1, 0x5fd, str_empty);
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
		((void (*)(void*)) he_FreeAction)((unsigned char*) action);
	}
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00552290 */
/* ADDRESS: GOLDDE 0x00552040 */
void he_ScheduleActionFromCurrentTime(char* e)
{
	*(struct blk14*) (e + 0x52) = (*(struct blk14*) &gm_CurrentYear);
	gm_AddTime(e + 0x52, 2, 0, 0);
	*(int*) (e + 0x70) = 0;
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void he_StartMeisterpruefungNotice(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
	gm_AddTime(e + 0x52, 2, 0, 0);
	*(int*) (e + 0x70) = 0;
}

#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
#if defined(REBREW_GOLD)
#define d2_CreateActionPopupSlot ((int (*)(char*, int, int, char*, int)) d2_CreateActionPopupSlot)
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
				d2_CreateActionPopupSlot(u, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
			}
			if (*(char**) (u + 0x74) == 0) {
				he_FreeAction(u);
				return;
			}
			d2_CenterDialogWindows(*(int*) (*(char**) (u + 0x74) + 8));
			d2_SetForm(*(int*) (*(char**) (u + 0x74) + 8), 0);
			io_AppendText((char*) ((int) str_dollar_C));
			io_AppendText(
				(char*) (0x10b9),
				&((trade_868080*) gm_CityDisplayNames)[gm_ActiveTownIndex],
				((HE_ACTION_RECORD*) u)->house
			);
			((HE_ACTION_RECORD*) u)->action_state = 1;
			break;
		case 1:
			if (gm_CompareGameTime(&gm_GameTime, u + 0x52) > 0) {
				d2_CloseActionPopup(u);
				he_FreeAction(u);
				return;
			}
			if (*(char**) (u + 0x74) == 0) {
				((HE_ACTION_RECORD*) u)->action_state = 0;
				return;
			}
			if (he_ActivePromptActorId != *(int*) (*(char**) (u + 0x74) + 8) || d2_DialogButtonAction == -1) {
				return;
			}
			if (d2_DialogButtonAction == MEISTER_DLG_ACCEPT_ACTION) {
				o = ((
					HE_ACTION_RECORD * (*)(int, ...)
				) he_StartHandlungSearch)(2, 2, ((HE_ACTION_RECORD*) u)->house, 1, ((HE_ACTION_RECORD*) u)->f_b0);
				o->f_b0 = 1;
				d2_CloseActionPopup(u);
				he_FreeAction(u);
				return;
			}
			if (d2_DialogButtonAction == 1) {
				d2_CloseActionPopup(u);
				he_FreeAction(u);
			}
			break;
		}
	}
	else {
		if (*(char**) (u + 0x74) != 0) {
			d2_CloseActionPopup(u);
		}
		he_FreeAction(u);
	}
}
#if defined(REBREW_GOLD)
#undef d2_CreateActionPopupSlot
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLD 0x00552450 */
/* ADDRESS: GOLDTL 0x0055a540 */
/* ADDRESS: GOLDDETL 0x00540830 */
/* ADDRESS: GOLDDE 0x00552200 */
void he_AllocAction0x7f(char* o)
{
	*(int*) (o + 0x70) = 0;
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	*(short*) (o + 0x56) = gm_RandomMod(3) + 9;
	*(int*) (o + 0x58) = gm_RandomMod(4) * 15;
	*(int*) (o + 0xb0) = 0;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLD 0x5524c0 */
/* ADDRESS: GOLDDETL 0x005408a0 */
/* ADDRESS: GOLDDE 0x00552270 */
void he_RunAction0x7f(char* u)
{
	float f;
	int a;
	Msg55a5 m;
	char buf[0x800];
	char* h;
	int d;

	if (((HE_ACTION_RECORD*) u)->action_state >= 0 && ((HE_ACTION_RECORD*) u)->action_state <= 1) {
		if (((HE_ACTION_RECORD*) u)->action_state == 0) {
			memset(&m, 0, sizeof(m));
			m.kind = 0x7e;
			m.owner = ((HE_ACTION_RECORD*) u)->f_ac.s32;
			m.target = -1;
			m.at = (*&gm_GameTime);
			m.code = 9;
			m.owner2 = ((HE_ACTION_RECORD*) u)->f_ac.s32;
			m.other = ((HE_ACTION_RECORD*) u)->serial;
			m.due = (*&gm_GameTime);
			gm_AddTime(&m.due, 2, 0, 0);
			cm_SendCopyEntityData(&m);
			((HE_ACTION_RECORD*) u)->action_state = 1;
			*(pos14_7f4c00*) (u + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 8, 0, 0);
			return;
		}
		if (((HE_ACTION_RECORD*) u)->action_state != 1) {
			return;
		}
		if (((HE_ACTION_RECORD*) u)->f_b0 != 0) {
			h = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house]);
			f = gm_GetEntitySkill(h, 3) > 0.1f ? gm_GetEntitySkill(h, 3) : 0.1f;
			a = gm_CalcPersonWealth(((ENTITY_SLOT*) h)->entity_index.u16);
			gm_ApplyEntityHealthDelta(
				((ENTITY_SLOT*) h)->entity_index.u16,
				-(int) ((int) gm_GetEntityHealth(h) * ((1.0f - f) * 0.5f))
			);
			d = (a * f * 0.06f);
			cm_RequestTransferCurrencyNoKill(((HE_ACTION_RECORD*) u)->f_ac.s32, -1, gm_ActiveTownIndex, d);
			io_FormatTextBuffer(buf, 0x10ba, d);
			he_PostEntityMessage(((HE_ACTION_RECORD*) u)->f_ac.s32, -1, buf, 0x20, 0x5fd, str_empty);
			he_FreeAction(u);
			return;
		}
		io_FormatTextBuffer(buf, 0x10bb);
		he_PostEntityMessage(((HE_ACTION_RECORD*) u)->f_ac.s32, -1, buf, 0x20, 0x5fd, str_empty);
	}
	he_FreeAction(u);
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLD 0x00552730 */
/* ADDRESS: GOLDTL 0x0055a820 */
/* ADDRESS: GOLDDETL 0x00540b10 */
/* ADDRESS: GOLDDE 0x005524e0 */
void he_StartCountdownAction(unsigned char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(pos14_7f4c00*) (e + 0x52) = *(pos14_7f4c00*) (e + 0x44);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, e);
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDDETL 0x00540b50 */
/* ADDRESS: GOLDDE 0x00552520 */
void he_RunCountdownAction(char* action)
{
	if (((HE_ACTION_RECORD*) action)->action_state < 0 || ((HE_ACTION_RECORD*) action)->f_ac.s32 <= 0) {
		he_FreeAction(action);
		return;
	}
	if ((action[0x78] & 4) == 0) {
		(((HE_ACTION_RECORD*) action)->f_ac.s32)--;
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, action);
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void he_StartSideChange(char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(Rec14*) (e + 0x52) = *(Rec14*) (e + 0x44);
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, e);
	}
}

#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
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
		he_FreeAction(action_record);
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
		candidate_entity = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entity_slot_index]);
		if (((ENTITY_SLOT*) candidate_entity)->entity_index.u16 != 0xffff &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entity_slot_index].entity_type <= 4 &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entity_slot_index].side ==
				((HE_ACTION_RECORD*) action_record)->f_b4.s32) {
			cm_BeginPacketFieldDelta(candidate_entity, *&((ENTITY_RECORD_VIEW*) candidate_entity)->entity_id);
			((void (*)(unsigned char, unsigned char, unsigned short, char*))
				 cm_AppendPacketFieldDelta)(1, 1, 0xc, (char*) &destination_side);
			cm_RequestChangeAttribute();
			changed_entity_count++;
		}
		remaining_slots--;
		entity_slot_index = ((entity_slot_index + 1) % 0x300);
	}
	if (changed_entity_count < target_entity_count) {
		*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action_record + 0x52), remaining_slots, 5, remaining_slots);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
	}
	else {
		((HE_ACTION_RECORD*) action_record)->f_b0 = ((HE_ACTION_RECORD*) action_record)->f_b0 - 1;
		((HE_ACTION_RECORD*) action_record)->f_ac.s32 =
			((HE_ACTION_RECORD*) action_record)->f_ac.s32 - target_entity_count;
		*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(0, action_record);
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDDETL 0x00540df0 */
/* ADDRESS: GOLDDE 0x005527c0 */
void he_StartAction0x82SkillModifier(char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
		gm_AddTime(e + 0x52, ((HE_ACTION_RECORD*) e)->f_b8, 0, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, e);
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDDETL 0x00540e50 */
/* ADDRESS: GOLDDE 0x00552820 */
void he_HandleAction0x82SkillModifier(char* u)
{
	if (((HE_ACTION_RECORD*) u)->action_state != -1 && ((HE_ACTION_RECORD*) u)->action_state != -2) {
		if (u[0x78] & 4) {
			return;
		}
		*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
		((HE_ACTION_RECORD*) u)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, u);
	}
	else {
		he_FreeAction(u);
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLDTL 0x0055ac00 */
/* ADDRESS: GOLDDETL 0x00540eb0 */
/* ADDRESS: GOLDDE 0x00552880 */
/* ADDRESS: GOLD 0x00552ad0 */
void he_AllocDailyCouncilEvent(char* e)
{
	if ((e[0x78] & 4) != 0) {
		return;
	}
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	if (((HE_ACTION_RECORD*) e)->f_56.u16 >= 0x11) {
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0x18, 0, 0);
	}
	((HE_ACTION_RECORD*) e)->f_56.u16 = 0x11;
	((HE_ACTION_RECORD*) e)->f_58 = 0;
	((HE_ACTION_RECORD*) e)->f_ac.s32 = 0;
	((HE_ACTION_RECORD*) e)->f_b0 = 0x1b;
	((HE_ACTION_RECORD*) e)->f_b4.s32 = -1;
	((HE_ACTION_RECORD*) e)->f_b8 = -1;
	((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, e);
}

/* ADDRESS: GOLDDETL 0x00540f50 */
/* ADDRESS: GOLDDE 0x00552920 */
/* ADDRESS: GOLD 0x00552b70 */
void he_RunDailyCouncilEvent(Ent* e)
{
	int n;
	int r;

	if (e->state == -1 || e->state == -2) {
		((void (*)(Ent*)) he_FreeAction)(e);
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
		e->b8 = ((short (*)(int)) gm_RandomMod)(3) ? amt_SpawnOfficeCandidate(e->ac) : -1;
		break;
	case 1:
		n = 0;
		if (e->b4 != -1) {
			r = cm_GetCommandStatus(e->b4);
			if (r == 1) {
				n++;
				r = cm_GetCommandResult(e->b4);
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
				r = cm_GetCommandResult(e->b8);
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
			e->t = (*(GAME_TIMESTAMP*) &gm_GameTime);
			gm_AddTime(&e->t, 0, 5, 0);
			e->wait = ((int (*)(int, Ent*)) cm_SendSetHE)(0, e);
			return;
		}
		break;
	default:
		return;
	}
	e->t = (*(GAME_TIMESTAMP*) &gm_GameTime);
	e->wait = ((int (*)(int, Ent*)) cm_SendSetHE)(1, e);
}

/* ADDRESS: GOLD 0x00552de0 */
/* ADDRESS: GOLDTL 0x0055af10 */
/* ADDRESS: GOLDDETL 0x005411c0 */
/* ADDRESS: GOLDDE 0x00552b90 */
void he_StartTutorialEvent(char* o)
{
	if (d2_BindTutorialAction((int) o) != 0) {
		((void (*)(struct unit*)) he_FreeAction)((struct unit*) o);
	}
	else {
		((HE_ACTION_RECORD*) o)->action_state = 0;
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
/* ADDRESS: GOLDDETL 0x005411f0 */
/* ADDRESS: GOLDDE 0x00552bc0 */
void he_UpdateTutorialEvent(char* o)
{
	if (gm_InWorldHud != 0) {
		switch (((HE_ACTION_RECORD*) o)->action_state) {
		case 2:
			d2_CleanupTutorialAction();
			d2_ResetTutorialStep();
			he_FreeAction(o);
			main_ExitGameLoopFlag = 1;
			main_ExitToFrameHandler((void*) main_RunGameLoop);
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
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif

/* ADDRESS: GOLD 0x00552e80 */
/* ADDRESS: GOLDTL 0x0055afb0 */
/* ADDRESS: GOLDDETL 0x00541260 */
/* ADDRESS: GOLDDE 0x00552c30 */
void he_InitTitleAward(char* o)
{
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	*(pos14_7f4c00*) (o + 0xac) = gm_GameTime;
	*(int*) (o + 0x70) = 0;
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define gm_GameTime (*(int*) &gm_GameTime)
#endif
#if defined(REBREW_GOLD)
#define d2_CreateActionPopupSlot ((int (*)(char*, short, short, char*, int)) d2_CreateActionPopupSlot)
#endif
#if defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((char* (*)(int) ) gm_LookupEntityRecordById)
#endif
#if defined(REBREW_GOLD)
#define d3snd_QueueSound ((int* (*)(int, int, char*, int, int) ) d3snd_QueueSound)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if !defined(REBREW_GOLD)
#define gm_GameTime (*(int*) &gm_GameTime)
#endif
#if !defined(REBREW_GOLD)
#define d2_CreateActionPopupSlot ((int (*)(char*, short, short, char*, int)) d2_CreateActionPopupSlot)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
#if !defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((char* (*)(int) ) gm_LookupEntityRecordById)
#endif
#if !defined(REBREW_GOLD)
#define d3snd_QueueSound ((int* (*)(int, int, char*, int, int) ) d3snd_QueueSound)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
/* ADDRESS: GOLD 0x00552ef0 */
/* ADDRESS: GOLDDE 0x00552ca0 */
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

	slot = (unsigned short*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) o)->house]);
	if (gm_LocalPlayerSlot != ((HE_ACTION_RECORD*) o)->house) {
		return;
	}
	if (gm_InWorldHud == 0) {
		return;
	}
	if (gm_CompareGameTime(o + 0x52, &gm_GameTime) == 1) {
		return;
	}
	g = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->f_bc);
	state = ((HE_ACTION_RECORD*) o)->action_state;
	if (state == -2 || state == -1 || *slot == 0xffff || g == 0) {
		if (*(int*) (o + 0x74)) {
			d2_CloseActionPopup(o);
		}
		he_FreeAction(o);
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
		if (he_ActivePromptActorId != *(int*) (id + 8) && d2_UiActionModalActive == 0) {
			return;
		}
		if (d2_DialogButtonAction == 0) {
			d2_CloseActionPopup(o);
			he_FreeAction(o);
			return;
		}
		if (d2_UiActionModalActive == 0) {
			return;
		}
		if (tp_d2_ActiveHudSlot != id) {
			return;
		}
		d2_UiActionModalActive = 0;
		d2_CloseActionPopup(o);
		he_FreeAction(o);
		return;
	default:
		return;
	}
	if (*(int*) (o + 0x74) == 0) {
		if (g == (char*) slot) {
			d2_CreateActionPopupSlot(o, 0, 0, "SPECIAL\\TITEL", 0x5fd);
		}
		else {
			d2_CreateActionPopupSlot(o, 0, 0, "SPECIAL\\TITEL_ANDERE", 0x5fe);
		}
	}
	if (*(int*) (o + 0x74) == 0) {
		he_FreeAction(o);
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
		d3snd_QueueSound(-7, 0, "FanfarePositivHeldenhaftLang", 0, 100);
		d3snd_QueueSound(-7, 0, buf, 0, 100);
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
		d3snd_QueueSound(-7, 0, buf, 0, 100);
		d3snd_QueueSound(-7, 0, "MausclickLinks_s_01", -1, 0);
		if (g[9] == 0) {
			end = 0x253;
		}
		else {
			end = ((HE_ACTION_RECORD*) o)->f_c0 + 0x27b;
		}
		io_AppendText((char*) (kind), code, (int) (o + 0xac), end);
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
			end = 0x253;
		}
		else {
			end = st + 0x27b;
		}
		io_AppendText((char*) (kind), ((ENTITY_SLOT*) g)->entity_index.u16, end);
	}
	d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 2);
	io_AppendText((char*) (0x161c));
	((HE_ACTION_RECORD*) o)->action_state = 1;
}
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if !defined(REBREW_GOLD)
#undef d3snd_QueueSound
#endif
#if !defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif
#if !defined(REBREW_GOLD)
#undef d2_CreateActionPopupSlot
#endif
#if !defined(REBREW_GOLD)
#undef gm_GameTime
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d3snd_QueueSound
#endif
#if defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if defined(REBREW_GOLD)
#undef d2_CreateActionPopupSlot
#endif
#if defined(REBREW_GOLD)
#undef gm_GameTime
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define gm_GameTime (*(int*) &gm_GameTime)
#endif
#if defined(REBREW_GOLD)
#define d2_CreateActionPopupSlot ((int (*)(char*, short, short, char*, int)) d2_CreateActionPopupSlot)
#endif
#if defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((char* (*)(int) ) gm_LookupEntityRecordById)
#endif
#if defined(REBREW_GOLD)
#define d3snd_QueueSound ((int* (*)(int, int, char*, int, int) ) d3snd_QueueSound)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if !defined(REBREW_GOLD)
#define gm_GameTime (*(int*) &gm_GameTime)
#endif
#if !defined(REBREW_GOLD)
#define d2_CreateActionPopupSlot ((int (*)(char*, short, short, char*, int)) d2_CreateActionPopupSlot)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeAction ((void (*)(char*)) he_FreeAction)
#endif
#if !defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((char* (*)(int) ) gm_LookupEntityRecordById)
#endif
#if !defined(REBREW_GOLD)
#define d3snd_QueueSound ((int* (*)(int, int, char*, int, int) ) d3snd_QueueSound)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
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

	slot = (unsigned short*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) o)->house]);
	if (gm_LocalPlayerSlot != ((HE_ACTION_RECORD*) o)->house) {
		return;
	}
	if (gm_InWorldHud == 0) {
		return;
	}
	if (gm_CompareGameTime(o + 0x52, &gm_GameTime) == 1) {
		return;
	}
	g = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->f_bc);
	state = ((HE_ACTION_RECORD*) o)->action_state;
	if (state == -2 || state == -1 || *slot == 0xffff || g == 0) {
		if (*(int*) (o + 0x74)) {
			d2_CloseActionPopup(o);
		}
		he_FreeAction(o);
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
		if (he_ActivePromptActorId != *(int*) (id + 8) && d2_UiActionModalActive == 0) {
			return;
		}
		if (d2_DialogButtonAction == 2) {
			d2_CloseActionPopup(o);
			he_FreeAction(o);
			return;
		}
		if (d2_UiActionModalActive == 0) {
			return;
		}
		if (tp_d2_ActiveHudSlot != id) {
			return;
		}
		d2_UiActionModalActive = 0;
		d2_CloseActionPopup(o);
		he_FreeAction(o);
		return;
	default:
		return;
	}
	if (*(int*) (o + 0x74) == 0) {
		if (g == (char*) slot) {
			d2_CreateActionPopupSlot(o, 0, 0, "SPECIAL\\TITEL", 0x5fd);
		}
		else {
			d2_CreateActionPopupSlot(o, 0, 0, "SPECIAL\\TITEL_ANDERE", 0x5fe);
		}
	}
	if (*(int*) (o + 0x74) == 0) {
		he_FreeAction(o);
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
		d3snd_QueueSound(-7, 0, "FanfarePositivHeldenhaftLang", 0, 100);
		d3snd_QueueSound(-7, 0, buf, 0, 100);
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
		d3snd_QueueSound(-7, 0, buf, 0, 100);
		d3snd_QueueSound(-7, 0, "MausclickLinks_s_01", -1, 0);
		if (g[9] == 0) {
			end = 0x253;
		}
		else {
			end = ((HE_ACTION_RECORD*) o)->f_c0 + 0x27b;
		}
		io_AppendText((char*) (kind), code, (int) (o + 0xac), end);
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
			end = 0x253;
		}
		else {
			end = st + 0x27b;
		}
		io_AppendText((char*) (kind), ((ENTITY_SLOT*) g)->entity_index.u16, end);
	}
	d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 2);
	io_AppendText((char*) (0x161c));
	((HE_ACTION_RECORD*) o)->action_state = 1;
}
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if !defined(REBREW_GOLD)
#undef d3snd_QueueSound
#endif
#if !defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeAction
#endif
#if !defined(REBREW_GOLD)
#undef d2_CreateActionPopupSlot
#endif
#if !defined(REBREW_GOLD)
#undef gm_GameTime
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d3snd_QueueSound
#endif
#if defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if defined(REBREW_GOLD)
#undef d2_CreateActionPopupSlot
#endif
#if defined(REBREW_GOLD)
#undef gm_GameTime
#endif

#endif
#if defined(REBREW_GOLD)
#define he_EventDispatchHandler34Noop d2_NoOp
#endif
#if defined(REBREW_GOLD)
#define he_EventCreateHandler34Noop d2_NoOp
#endif
#if defined(REBREW_GOLD)
#define he_FreeActionEvent41Thunk he_RunFreeAction
#endif
#if defined(REBREW_GOLD)
#define he_InitializeAction41Time he_SetActionDeadlineToCurrentTime
#endif
#if defined(REBREW_GOLD)
#define he_FinishCourtAction he_RunFreeAction
#endif
#if defined(REBREW_GOLD)
#define he_StartCourtAction he_RunFreeAction
#endif
#if defined(REBREW_GOLD)
#define he_StartSkillDuelEvent he_SetActionDeadlineToCurrentTime
#endif
#if defined(REBREW_GOLD)
#define he_StartFreeAction he_RunFreeAction
#endif
#if defined(REBREW_GOLD)
#define he_InitInvitation he_ScheduleActionFromCurrentTime
#endif
#if defined(REBREW_GOLD)
#define he_StartRaubritter he_InitAction0x56
#endif
#if defined(REBREW_GOLD)
#define he_StartMeisterpruefungPrompt he_ResetActionEndTime
#endif
#if defined(REBREW_GOLD)
#define he_AllocBuildingDamageEvent he_AllocSellObjekt
#endif
#if defined(REBREW_GOLD)
#define he_StartPeriodicApDrain he_StartPeriodicStipend
#endif
#if defined(REBREW_GOLD)
#define he_StartSimUnfall he_InitTimedActionState
#endif
#if defined(REBREW_GOLD)
#define he_InitSimKrankheiten he_InitTimedActionState
#endif
#if defined(REBREW_GOLD)
#define he_FreeActionHandler123StepThunk he_RunFreeAction
#endif
#if defined(REBREW_GOLD)
#define he_FreeActionHandler123InitThunk he_RunFreeAction
#endif
#if defined(REBREW_GOLD)
#define he_StartMeisterpruefungNotice he_ScheduleActionFromCurrentTime
#endif
#if defined(REBREW_GOLD)
#define he_StartSideChange he_StartCountdownAction
#endif
#if defined(REBREW_GOLDDETL)
#define he_FreeActionEvent41Thunk he_FreeActionHandlerThunk
#endif
#if defined(REBREW_GOLDDETL)
#define he_InitializeAction41Time he_StartSkillDuelEvent
#endif
#if defined(REBREW_GOLDDETL)
#define he_FinishCourtAction he_FreeActionHandlerThunk
#endif
#if defined(REBREW_GOLDDETL)
#define he_StartCourtAction he_FreeActionHandlerThunk
#endif
#if defined(REBREW_GOLDDETL)
#define he_RunFreeAction he_FreeActionHandlerThunk
#endif
#if defined(REBREW_GOLDDETL)
#define he_StartFreeAction he_FreeActionHandlerThunk
#endif
#if defined(REBREW_GOLDDETL)
#define he_StartRaubritter he_InitAction0x56
#endif
#if defined(REBREW_GOLDDETL)
#define he_StartMeisterpruefungPrompt he_StartFriedhofStealAction
#endif
#if defined(REBREW_GOLDDETL)
#define he_AllocSellObjekt he_AllocBuildingDamageEvent
#endif
#if defined(REBREW_GOLDDETL)
#define he_StartPeriodicApDrain he_StartPeriodicStipend
#endif
#if defined(REBREW_GOLDDETL)
#define he_InitSimKrankheiten he_StartSimUnfall
#endif
#if defined(REBREW_GOLDDETL)
#define he_FreeActionHandler123StepThunk he_FreeActionHandlerThunk
#endif
#if defined(REBREW_GOLDDETL)
#define he_FreeActionHandler123InitThunk he_FreeActionHandlerThunk
#endif
#if defined(REBREW_GOLDDETL)
#define he_StartMeisterpruefungNotice he_InitInvitation
#endif
#if defined(REBREW_GOLDDETL)
#define he_StartSideChange he_StartCountdownAction
#endif
#if defined(REBREW_GOLDDETL)
#define he_StartSkillDuelEvent ((void (*)(void)) he_StartSkillDuelEvent)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_InitializeAction41Time ((void (*)(void)) he_InitializeAction41Time)
#endif
#if defined(REBREW_GOLD)
#define he_RunFreeAction ((void (*)(void)) he_RunFreeAction)
#endif
#if defined(REBREW_GOLD)
#define he_RunFreeAction ((void (*)(void)) he_RunFreeAction)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_StartCourtAction ((void (*)(void)) he_StartCourtAction)
#endif
#if !defined(REBREW_GOLD)
#define he_StartSkillDuelEvent ((void (*)(void)) he_StartSkillDuelEvent)
#endif
#if defined(REBREW_GOLD)
#define he_RunFreeAction ((void (*)(void)) he_RunFreeAction)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_StartFreeAction ((void (*)(void)) he_StartFreeAction)
#endif
#if defined(REBREW_GOLD)
#define he_ScheduleActionFromCurrentTime ((void (*)(void)) he_ScheduleActionFromCurrentTime)
#endif
#if !defined(REBREW_GOLD)
#define he_InitInvitation ((void (*)(void)) he_InitInvitation)
#endif
#if defined(REBREW_GOLD)
#define he_InitTimedActionState ((void (*)(void)) he_InitTimedActionState)
#endif
#if !defined(REBREW_GOLD)
#define he_StartSimUnfall ((void (*)(void)) he_StartSimUnfall)
#endif
#if defined(REBREW_GOLD)
#define he_InitTimedActionState ((void (*)(void)) he_InitTimedActionState)
#endif
#if defined(REBREW_GOLDDETL)
#define he_StartSimUnfall ((void (*)(void)) he_StartSimUnfall)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_InitSimKrankheiten ((void (*)(void)) he_InitSimKrankheiten)
#endif
#if defined(REBREW_GOLD)
#define he_RunFreeAction ((void (*)(void)) he_RunFreeAction)
#endif
#if defined(REBREW_GOLD)
#define he_ScheduleActionFromCurrentTime ((void (*)(void)) he_ScheduleActionFromCurrentTime)
#endif
#if defined(REBREW_GOLDDETL)
#define he_InitInvitation ((void (*)(void)) he_InitInvitation)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_StartMeisterpruefungNotice ((void (*)(void)) he_StartMeisterpruefungNotice)
#endif
#if defined(REBREW_GOLD)
#define he_ScheduleActionFromCurrentTime ((void (*)(void)) he_ScheduleActionFromCurrentTime)
#endif
#if defined(REBREW_GOLD)
#define he_InitTimedActionState ((void (*)(void)) he_InitTimedActionState)
#endif
#define he_InitAction0x56 ((void (*)(void)) he_InitAction0x56)
#define d2_NoOp ((void (*)()) d2_NoOp)
#if !defined(REBREW_GOLD)
#define he_EventCreateHandler34Noop ((void (*)()) he_EventCreateHandler34Noop)
#endif
#if !defined(REBREW_GOLD)
#define he_EventDispatchHandler34Noop ((void (*)()) he_EventDispatchHandler34Noop)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_RunFreeAction ((void (*)()) he_RunFreeAction)
#endif
#define he_FreeActionHandlerThunk ((void (*)()) he_FreeActionHandlerThunk)
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FinishCourtAction ((void (*)()) he_FinishCourtAction)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_StartRaubritter ((void (*)()) he_StartRaubritter)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define he_FreeActionHandler123StepThunk ((void (*)()) he_FreeActionHandler123StepThunk)
#endif
/* ADDRESS: GOLDTL 0x0055b3e0 */
/* ADDRESS: GOLDDETL 0x00541690 */
/* ADDRESS: GOLDDE 0x00553060 */
int he_RegisterEventHandlers(void)
{
	if (he_RegisterHandler(34, (void*) he_EventCreateHandler34Noop, (void*) he_EventDispatchHandler34Noop) != 0) {
		return 1;
	}
	if (he_RegisterHandler(41, (void*) he_InitializeAction41Time, (void*) he_FreeActionEvent41Thunk) != 0) {
		return 1;
	}
	if (he_RegisterHandler(42, (void*) he_StartElectionCampaign, (void*) he_RunElectionCampaign) != 0) {
		return 1;
	}
	if (he_RegisterHandler(43, (void*) he_AllocPredigt, (void*) he_RunPredigt) != 0) {
		return 1;
	}
	if (he_RegisterHandler(44, (void*) he_StartCourtTrial, (void*) he_RunAction0x2c) != 0) {
		return 1;
	}
	if (he_RegisterHandler(45, (void*) he_StartCourtAction, (void*) he_FinishCourtAction) != 0) {
		return 1;
	}
	if (he_RegisterHandler(46, (void*) he_StartAction0x2e, (void*) he_HandleAction0x2e) != 0) {
		return 1;
	}
	if (he_RegisterHandler(47, (void*) he_StartSkillDuelEvent, (void*) he_RunSkillDuelEvent) != 0) {
		return 1;
	}
	if (he_RegisterHandler(48, (void*) he_StartFreeAction, (void*) he_RunFreeAction) != 0) {
		return 1;
	}
	if (he_RegisterHandler(55, (void*) he_StartFest, (void*) he_UpdateFest) != 0) {
		return 1;
	}
	if (he_RegisterHandler(54, (void*) he_InitInvitation, (void*) he_RunInvitation) != 0) {
		return 1;
	}
	if (he_RegisterHandler(53, (void*) he_StartPamphlet, (void*) he_RunAction53) != 0) {
		return 1;
	}
	if (he_RegisterHandler(65, (void*) he_StartCourtship, (void*) he_RunCourtship) != 0) {
		return 1;
	}
	if (he_RegisterHandler(66, (void*) he_StartRandomEvent, (void*) he_RunAction0x42EntityMsg) != 0) {
		return 1;
	}
	if (he_RegisterHandler(67, (void*) he_InitStreife, (void*) he_UpdateRobberyAction) != 0) {
		return 1;
	}
	he_RegisterActionMeta(67, 0, 0, 1287, -1);
	if (he_RegisterHandler(68, (void*) he_StartRazzia, (void*) he_RunRazzia) != 0) {
		return 1;
	}
	if (he_RegisterHandler(69, (void*) he_StartDuellChallenge, (void*) he_RunDuellChallenge) != 0) {
		return 1;
	}
	if (he_RegisterHandler(70, (void*) he_InitDuellIntro, (void*) he_RunDuellIntro) != 0) {
		return 1;
	}
	if (he_RegisterHandler(71, (void*) he_StartDuellCutscene, (void*) he_RunDuellCutscene) != 0) {
		return 1;
	}
	if (he_RegisterHandler(74, (void*) he_AllocRndGeselle, (void*) he_RunHireJourneymanAction) != 0) {
		return 1;
	}
	if (he_RegisterHandler(75, (void*) he_StartAction0x4b, (void*) he_HandleAction0x4b) != 0) {
		return 1;
	}
	if (he_RegisterHandler(81, (void*) he_StartRaubritter, (void*) he_StepActionTimer) != 0) {
		return 1;
	}
	if (he_RegisterHandler(82, (void*) he_InitAction0x52, (void*) he_RunAction0x52) != 0) {
		return 1;
	}
	if (he_RegisterHandler(83, (void*) he_InitEvent053, (void*) he_RunEvent053) != 0) {
		return 1;
	}
	if (he_RegisterHandler(84, (void*) he_StartMeisterpruefungPrompt, (void*) he_RunMeisterpruefungPrompt) != 0) {
		return 1;
	}
	if (he_RegisterHandler(85, (void*) he_InitMeisterpruefDialog, (void*) he_RunMeisterpruefungExam) != 0) {
		return 1;
	}
	if (he_RegisterHandler(86, (void*) he_InitAction0x56, (void*) he_RunGambleBet) != 0) {
		return 1;
	}
	if (he_RegisterHandler(87, (void*) he_AllocSellObjekt, (void*) cm_RequestSellObjekt) != 0) {
		return 1;
	}
	if (he_RegisterHandler(88, (void*) he_AllocBuildingDamageEvent, (void*) he_RunBuildingDamageEvent) != 0) {
		return 1;
	}
	if (he_RegisterHandler(90, (void*) he_ScheduleDelayedAction, (void*) he_RunAction0x5a) != 0) {
		return 1;
	}
	if (he_RegisterHandler(91, (void*) he_StartPeriodicStipend, (void*) he_RunPeriodicStipend) != 0) {
		return 1;
	}
	if (he_RegisterHandler(92, (void*) he_StartPeriodicApDrain, (void*) he_RunPeriodicApDrain) != 0) {
		return 1;
	}
	if (he_RegisterHandler(93, (void*) he_InitAction0x5d, (void*) he_RunChildBirth) != 0) {
		return 1;
	}
	if (he_RegisterHandler(94, (void*) he_AllocLevelTraining, (void*) he_RunLevelTraining) != 0) {
		return 1;
	}
	if (he_RegisterHandler(95, (void*) he_AllocApTraitAction, (void*) he_RunApTraitAction) != 0) {
		return 1;
	}
	if (he_RegisterHandler(96, (void*) he_AllocTalentBoost, (void*) he_RunTalentBoost) != 0) {
		return 1;
	}
	if (he_RegisterHandler(89, (void*) he_AllocPlagueEvent, (void*) he_RunPlagueEvent) != 0) {
		return 1;
	}
	if (he_RegisterHandler(97, (void*) he_StartTaschendieb, (void*) he_RunTaschendieb) != 0) {
		return 1;
	}
	he_RegisterActionMeta(97, 0, 0, 1287, -1);
	if (he_RegisterHandler(99, (void*) he_StartSchutzgeldDialog, (void*) he_RunSchutzgeldDialog) != 0) {
		return 1;
	}
	if (he_RegisterHandler(98, (void*) he_InitSchutzgeld, (void*) he_RunSchutzgeld) != 0) {
		return 1;
	}
	he_RegisterActionMeta(98, 0, 0, 1294, -1);
	if (he_RegisterHandler(100, (void*) he_AllocBetriebsPruefung, (void*) he_RunBetriebsPruefung) != 0) {
		return 1;
	}
	he_RegisterActionMeta(100, 0, 0, 1287, -1);
	if (he_RegisterHandler(101, (void*) he_AllocMultiActorAction, (void*) he_RunUmlandPatrol) != 0) {
		return 1;
	}
	he_RegisterActionMeta(101, 0, 0, 1287, -1);
	if (he_RegisterHandler(102, (void*) he_StartSimUnfall, (void*) RunSimUnfall) != 0) {
		return 1;
	}
	if (he_RegisterHandler(103, (void*) he_StartPacht, (void*) he_RunPacht) != 0) {
		return 1;
	}
	if (he_RegisterHandler(104, (void*) he_InitSimulateWirtshaus, (void*) gm_SimulateWirtshaus) != 0) {
		return 1;
	}
	if (he_RegisterHandler(105, (void*) he_InitAction0x69, (void*) he_RunTitleGrantEvent) != 0) {
		return 1;
	}
	if (he_RegisterHandler(106, (void*) he_StartTalentLevelAction, (void*) d2_HandleTalentLevelDialog) != 0) {
		return 1;
	}
	if (he_RegisterHandler(107, (void*) he_InitAction0x6bGedicht, (void*) he_RunBardeEvent) != 0) {
		return 1;
	}
	if (he_RegisterHandler(109, (void*) he_InitAction0x6d, (void*) he_RunCityPopulationEvent) != 0) {
		return 1;
	}
	if (he_RegisterHandler(111, (void*) he_StartAllocGeliebte, (void*) he_RunAction0x6f) != 0) {
		return 1;
	}
	if (he_RegisterHandler(112, (void*) he_InitSimKrankheiten, (void*) RunSimKrankheiten) != 0) {
		return 1;
	}
	if (he_RegisterHandler(116, (void*) he_InitDunkleEcke, (void*) he_RunDunkleEcke) != 0) {
		return 1;
	}
	if (he_RegisterHandler(118, (void*) he_AllocSmokeEffect, (void*) he_RunTimedEffectAction) != 0) {
		return 1;
	}
	if (he_RegisterHandler(119, (void*) he_AllocUnkendunk, (void*) he_RunUnkendunk) != 0) {
		return 1;
	}
	if (he_RegisterHandler(120, (void*) he_PickNextSensenmannTarget, (void*) EvtSensenmann) != 0) {
		return 1;
	}
	if (he_RegisterHandler(121, (void*) he_InitAction0x79Report, (void*) he_BroadcastLeaderboard) != 0) {
		return 1;
	}
	if (he_RegisterHandler(122, (void*) he_InitPoliticians, (void*) he_RunPoliticians) != 0) {
		return 1;
	}
	if (he_RegisterHandler(123, (void*) he_FreeActionHandler123InitThunk, (void*) he_FreeActionHandler123StepThunk) !=
		0) {
		return 1;
	}
	if (he_RegisterHandler(125, (void*) he_InitOfficeAudit, (void*) he_RunOfficeAudit) != 0) {
		return 1;
	}
	if (he_RegisterHandler(126, (void*) he_StartMeisterpruefungNotice, (void*) he_RunMeisterpruefungNoticePrompt) !=
		0) {
		return 1;
	}
	if (he_RegisterHandler(127, (void*) he_AllocAction0x7f, (void*) he_RunAction0x7f) != 0) {
		return 1;
	}
	if (he_RegisterHandler(128, (void*) he_StartCountdownAction, (void*) he_RunCountdownAction) != 0) {
		return 1;
	}
	if (he_RegisterHandler(129, (void*) he_StartSideChange, (void*) he_RunSideChange) != 0) {
		return 1;
	}
	if (he_RegisterHandler(130, (void*) he_StartAction0x82SkillModifier, (void*) he_HandleAction0x82SkillModifier) !=
		0) {
		return 1;
	}
	if (he_RegisterHandler(134, (void*) he_AllocDailyCouncilEvent, (void*) he_RunDailyCouncilEvent) != 0) {
		return 1;
	}
	if (he_RegisterHandler(135, (void*) he_StartTutorialEvent, (void*) he_UpdateTutorialEvent) != 0) {
		return 1;
	}
	return he_RegisterHandler(165, (void*) he_InitTitleAward, (void*) d2_ShowTitleAward) != 0;
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FreeActionHandler123StepThunk
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_StartRaubritter
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_FinishCourtAction
#endif
#undef he_FreeActionHandlerThunk
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_RunFreeAction
#endif
#if !defined(REBREW_GOLD)
#undef he_EventDispatchHandler34Noop
#endif
#if !defined(REBREW_GOLD)
#undef he_EventCreateHandler34Noop
#endif
#undef d2_NoOp
#undef he_InitAction0x56
#if defined(REBREW_GOLD)
#undef he_InitTimedActionState
#endif
#if defined(REBREW_GOLD)
#undef he_ScheduleActionFromCurrentTime
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_StartMeisterpruefungNotice
#endif
#if defined(REBREW_GOLDDETL)
#undef he_InitInvitation
#endif
#if defined(REBREW_GOLD)
#undef he_ScheduleActionFromCurrentTime
#endif
#if defined(REBREW_GOLD)
#undef he_RunFreeAction
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_InitSimKrankheiten
#endif
#if defined(REBREW_GOLDDETL)
#undef he_StartSimUnfall
#endif
#if defined(REBREW_GOLD)
#undef he_InitTimedActionState
#endif
#if !defined(REBREW_GOLD)
#undef he_StartSimUnfall
#endif
#if defined(REBREW_GOLD)
#undef he_InitTimedActionState
#endif
#if !defined(REBREW_GOLD)
#undef he_InitInvitation
#endif
#if defined(REBREW_GOLD)
#undef he_ScheduleActionFromCurrentTime
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_StartFreeAction
#endif
#if defined(REBREW_GOLD)
#undef he_RunFreeAction
#endif
#if !defined(REBREW_GOLD)
#undef he_StartSkillDuelEvent
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_StartCourtAction
#endif
#if defined(REBREW_GOLD)
#undef he_RunFreeAction
#endif
#if defined(REBREW_GOLD)
#undef he_RunFreeAction
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef he_InitializeAction41Time
#endif
#if defined(REBREW_GOLDDETL)
#undef he_StartSkillDuelEvent
#endif
#if defined(REBREW_GOLDDETL)
#undef he_StartSideChange
#endif
#if defined(REBREW_GOLDDETL)
#undef he_StartMeisterpruefungNotice
#endif
#if defined(REBREW_GOLDDETL)
#undef he_FreeActionHandler123InitThunk
#endif
#if defined(REBREW_GOLDDETL)
#undef he_FreeActionHandler123StepThunk
#endif
#if defined(REBREW_GOLDDETL)
#undef he_InitSimKrankheiten
#endif
#if defined(REBREW_GOLDDETL)
#undef he_StartPeriodicApDrain
#endif
#if defined(REBREW_GOLDDETL)
#undef he_AllocSellObjekt
#endif
#if defined(REBREW_GOLDDETL)
#undef he_StartMeisterpruefungPrompt
#endif
#if defined(REBREW_GOLDDETL)
#undef he_StartRaubritter
#endif
#if defined(REBREW_GOLDDETL)
#undef he_StartFreeAction
#endif
#if defined(REBREW_GOLDDETL)
#undef he_RunFreeAction
#endif
#if defined(REBREW_GOLDDETL)
#undef he_StartCourtAction
#endif
#if defined(REBREW_GOLDDETL)
#undef he_FinishCourtAction
#endif
#if defined(REBREW_GOLDDETL)
#undef he_InitializeAction41Time
#endif
#if defined(REBREW_GOLDDETL)
#undef he_FreeActionEvent41Thunk
#endif
#if defined(REBREW_GOLD)
#undef he_StartSideChange
#endif
#if defined(REBREW_GOLD)
#undef he_StartMeisterpruefungNotice
#endif
#if defined(REBREW_GOLD)
#undef he_FreeActionHandler123InitThunk
#endif
#if defined(REBREW_GOLD)
#undef he_FreeActionHandler123StepThunk
#endif
#if defined(REBREW_GOLD)
#undef he_InitSimKrankheiten
#endif
#if defined(REBREW_GOLD)
#undef he_StartSimUnfall
#endif
#if defined(REBREW_GOLD)
#undef he_StartPeriodicApDrain
#endif
#if defined(REBREW_GOLD)
#undef he_AllocBuildingDamageEvent
#endif
#if defined(REBREW_GOLD)
#undef he_StartMeisterpruefungPrompt
#endif
#if defined(REBREW_GOLD)
#undef he_StartRaubritter
#endif
#if defined(REBREW_GOLD)
#undef he_InitInvitation
#endif
#if defined(REBREW_GOLD)
#undef he_StartFreeAction
#endif
#if defined(REBREW_GOLD)
#undef he_StartSkillDuelEvent
#endif
#if defined(REBREW_GOLD)
#undef he_StartCourtAction
#endif
#if defined(REBREW_GOLD)
#undef he_FinishCourtAction
#endif
#if defined(REBREW_GOLD)
#undef he_InitializeAction41Time
#endif
#if defined(REBREW_GOLD)
#undef he_FreeActionEvent41Thunk
#endif
#if defined(REBREW_GOLD)
#undef he_EventCreateHandler34Noop
#endif
#if defined(REBREW_GOLD)
#undef he_EventDispatchHandler34Noop
#endif
