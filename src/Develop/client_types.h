/* Canonical types of client globals whose declaring files view them
 * through different local structs.  Each global has one declaration,
 * typed here; a file with another view reads it through a cast at the
 * use site. */
#ifndef CLIENT_TYPES_H
#define CLIENT_TYPES_H

#include "Develop/DieGildeAddOn/game/goods_plan.h"

/* What the master of the watched building planned in this tick; cm_ExAdvanceGameTick clears
 * the whole block. SIZE 0xb00 */
typedef struct {
	char* owner;                  /* +0x000: the watched building */
	char pad_4[0x10];             /* +0x004: ai_MeisterAssignedEntityId to ai_EvaluatedMeisterBudget */
	int helper_count;             /* +0x014 */
	int tracked_count;            /* +0x018 */
	int dispatched_count;         /* +0x01c */
	int entry_counts[8];          /* +0x020 */
	char tracked[4][0x58];        /* +0x040: PRODUCTION_GOODS_RECORD */
	char dispatched[4][0x58];     /* +0x1a0: PRODUCTION_GOODS_RECORD */
	GOODS_PLAN_ENTRY entries[32]; /* +0x300 */
} MEISTER_DEBUG_BLOCK;

extern MEISTER_DEBUG_BLOCK ai_MeisterDebugState;

/* g_1007ce0 */
typedef struct {
	int rank;
	int suit;
	int count;
	int owner;
} Card_1007ce0;

/* g_1007ce8 */
typedef struct {
	int state;
	int flag;
	int c;
	int d;
} slot_1007ce8;

/* g_100d0c0 */
typedef struct {
	int f0;
	char pad4[0x38];
	int f3c;
	char pad40[0x14];
	unsigned char flags;
	char pad55[0x3];
} entry_100d0c0;

/* g_100e7a0 */
typedef struct {
	char* seq;
	char frame;
	char pad5[7];
	char running;
	char padd[7];
} Anim_100e7a0;

/* DisplayCounters */
typedef struct {
	int key;
	int val;
	unsigned char unknown_08[4];
} DISPLAY_COUNTER;

extern DISPLAY_COUNTER d2_DisplayCounters[6];
void ResetDisplayCounters(void);
int CountDisplayCounters(void);

/* g_1015f40 */
typedef struct {
	char pad0[0xc];
	int xc;
	char pad10[0x248];
	int x258;
	char pad25c[0x18];
	int x274;
	char pad278[0x3cc - 0x278];
} Win_1015f40;

/* g_1015f4c */
typedef struct {
	char pad[0x270];
	int f270;
	char pad2[0x158];
} s_1015f4c;

/* g_102cbc4 */
typedef struct {
	int count;
	int sel;
	int ids[33];
} D2_RADIO_GROUP;

/* g_102cbc8 */
typedef struct {
	int n;
	char pad4[0x88];
} List8c_102cbc8;

/* d2_UiFields */
typedef struct {
	int idx;
	int x;
	int y;
	int pad0c;
	int w;
	int h;
	int max;
	int f1c;
	int pad20;
	unsigned char digits;
	char pad25[3];
	int flags;
	char pad2c[0x12c - 0x2c];
	int f12c;
	int used;
	int ent;
	int font;
	int def;
	int f140;
	char pad144[0x160 - 0x144];
} UI_FIELD;

/* g_102d278 */
typedef struct {
	int i[0x160 / 4];
} Tex_102d278;

/* g_1038140 */
typedef struct {
	int pad0;
	int wins[0x60];
	int count;
	char pad188[0x190 - 0x188];
	int used;
	char pad194[0x1a4 - 0x194];
	void* fx[2];
	void* h[2];
	char pad1b4[0x2bc - 0x1b4];
} D2_FORM_RECORD;

/* g_1038144 */
typedef struct {
	int i[175];
} Page_1038144;

/* g_1041d20 */
typedef struct {
	int color;
	float f4;
	float f8;
} Pal_1041d20;

/* d3_SceneContextSlots */
typedef struct {
	int used;
	char pad4[0x3d8];
} D3_SCENE_CONTEXT_SLOT;

/* g_14cbbe0 */
typedef struct {
	int sample_handle;
	char* sample;
	int last_start_tick;
	int loop_count;
	int fade_start_tick;
	int playback_flags;
	int repeat_interval;
	int repeat_start_tick;
	int priority;
	int vol;
	int pan;
	void (*callback)(void* self);
} SOUND_VOICE;

/* g_14cc460 */
typedef struct Chan_14cc460 {
	char name[0x100];
	int handle;
	unsigned char active;
	unsigned char queued;
	unsigned char is_ambient;
	unsigned char b107;
	int length_ms;
	int position_ms;
	int fade_start_ms;
	int fade_mode;
	unsigned int target_volume;
	int current_volume;
	int fade_start_volume;
	struct Chan_14cc460* next;
} Chan_14cc460;

/* g_14d0c40 */
typedef struct {
	int handler;
	unsigned char kind;
	char name[0x43];
	int param;
} CH_ACTION_DECLARATION;

/* g_67bbdc, g_6b86c4 */
typedef struct {
	float x;
	float y;
	float z;
} VECTOR3;

/* Three-float view; complete allocation and storage owner remain unresolved. */
extern VECTOR3 d3_SceneAmbientColor;

/* g_68da68, g_9a9220 */
typedef struct {
	unsigned char id;
	char pad1[3];
	int x4;
	unsigned char type;
	char pad9[3];
	int xc;
	unsigned char x10;
	char pad11[7];
} Rec18_68da68;

/* g_68ff80 */
typedef struct {
	int v;
	char pad4[0x20];
} Slot_68ff80;

/* gm_RecipeTable */
#pragma pack(push, 1)
typedef struct {
	unsigned char k;
	unsigned short ids[10];
} GM_RECIPE_ENTRY;
#pragma pack()

/* g_7731b8 */
typedef struct {
	int id;
	char pad[0x158];
	int h[3];
	char tail[8];
} Slot170_7731b8;

/* g_776c60 */
typedef struct {
	int btn;
	char* item;
} D2_ITEM_BUTTON;

/* g_778da0, g_7796e0 */
typedef struct {
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
	int x14;
	int x18;
	int x1c;
	int x20;
	int x24;
	int x28;
	int x2c;
	int x30;
	int x34;
} Slot_778da0;

/* g_779d00 */
typedef struct {
	int a;
	int b;
	int c;
} Slot_779d00;

/* g_77e8c0 */
typedef struct {
	char* p;
	int h;
	int x8;
} D2_ACTION_POPUP_SLOT;

/* g_7e2ac0 */
typedef struct {
	int key;
	int pad[5];
	int v;
	int w;
} s_7e2ac0;

/* g_7e43a8 */
typedef struct {
	int weather_effect_strength_by_hour[24];
	int weather_variant_by_hour[24];
	int lightning_times[2]; /* start tick, length in ticks */
	int wave_sine_samples[24];
	int wave_cosine_samples[24];
} Tabs_7e43a8;

/* g_7e46c0 */
typedef struct {
	char* e;
	char pad[0x44];
	char name[0x80];
} s_7e46c0;

/* g_7f3f00 */
typedef struct {
	int x0;
	int x4;
	int x8;
	unsigned short xc;
	char pad[0x26];
} Rec34_7f3f00;

/* g_7f4c00 */
#pragma pack(2)
typedef struct {
	int a;
	int b;
	int c;
	short d;
} pos14_7f4c00;
#pragma pack()

/* g_868080 */
typedef struct {
	char pad[0x2f4];
} trade_868080;

/* g_99ec20 */
typedef struct {
	float a;
	float b;
	float missing_residence_rate;
	float d;
	float city_population;
} GRAPH_SAMPLE;

/* g_99ec2c */
typedef struct {
	float f;
	int v;
	float pad[3];
} Pt5d36_99ec2c;

/* g_99ef80 */
typedef struct {
	short demand;
	short supply;
	char pad4[0x18 - 4];
} CRIME_GRID_CELL;

/* g_99f5a0 */
typedef struct {
	int head;
	int rest[8];
} Rec24_99f5a0;

/* g_99f800 */
typedef struct {
	int owner;
	int key;
} Pair_99f800;

/* g_9a3800 */
#pragma pack(push, 1)
typedef struct {
	int id;
	char p4[0xe];
	int x12;
	int x16;
	char p1a[2];
	unsigned char x1c;
	char p1d[8];
	unsigned int x25;
	char p29[4];
} Rec2d_9a3800;
#pragma pack()

/* g_aed340 */
typedef struct {
	int f0;
	unsigned char type;
	char pad5[3];
	int who;
	char padc[0x2a];
	unsigned char flags;
	char pad37[0x21];
	int f58;
	char pad5c[0x9c];
} Msg_aed340;

/* g_f8f120 */
typedef struct {
	char pad0[0x398];
	int x398;
	int x39c;
	int x3a0;
	int x3a4;
	char pad3a8[0x3c4 - 0x3a8];
} Win_f8f120;

/* g_fb5760 */
#pragma pack(1)
typedef struct {
	char f0;
	char f1;
	int f2;
	int f6;
} COMMAND_STATUS_SLOT;
#pragma pack()

#endif
