/* Consolidated cut_combat translation unit (GOLDTL 0x004ce590..0x004d9f20, 114 functions). */

/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Units/units_storage.h"
#include "Units/d3/d3_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
/* clang-format on */

void* gm_QueryEntities(int, int, ...);
void* gm_NextEntityQueryMatch(void);

#if !defined(REBREW_SERVER)
/* clang-format off */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/DieGildeAddOn/game/cut_entity_slot.h"
#include "Develop/DieGildeAddOn/game/cutscene_clock.h"
#include "Develop/DieGildeAddOn/game/entity.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/rebrew_globals.h"
#include "Develop/rebrew_types.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/Units/Error/error.h"
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_scene_lookup.h"
#include "Develop/Units/d3/d3_scene_visit.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/net/nt_connection.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/client_types.h"
/* clang-format on */

int cut_CombatActionWeights[184];

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view.h"
typedef D3_OBJECT_VIEW_GOLD SCENE_OBJECT_VIEW;
typedef D3_OBJECT_VIEW_GOLD COMBAT_OBJECT_VIEW;
#define SCENE_PICK_MASK pick_mask
#define SCENE_ENTITY_OFF 0x200
#define SCENE_TINT_OFF 0x212
#define SCENE_TINT_BIT 2
#define COMBAT_ACCEPT_ACTION 0
#else
#include "Develop/Units/d3/d3_object_view.h"
typedef D3_OBJECT_VIEW_TL SCENE_OBJECT_VIEW;
typedef D3_OBJECT_VIEW_TL COMBAT_OBJECT_VIEW;
#define SCENE_PICK_MASK pick_mask.s32
#define SCENE_ENTITY_OFF 0x204
#define SCENE_TINT_OFF 0x215
#define SCENE_TINT_BIT 0x80
#define COMBAT_ACCEPT_ACTION 2
#endif

/* ========================================================================
 * Shared types
 * ======================================================================== */

typedef struct {
	int p;
	int t;
} rec8;
/* SIZE 0x8 */

/* SIZE 0x10 */
typedef struct {
	char* obj;
	int handle;
	int a;
	int b;
} Slot4cf450;

/* SIZE 0xc */
typedef struct {
	unsigned char b0;
	unsigned char r0 : 2;
	unsigned char a : 1;
	unsigned char c : 1;
	unsigned char b : 1;
	unsigned char r1 : 3;
	unsigned char pad2[6];
	unsigned char r2 : 1;
	unsigned char e : 1;
	unsigned char r3 : 6;
	unsigned char pad9[3];
} Flags4cf450;

/* SIZE 0x58 */
typedef struct {
	int type;
	float pos[3];
	float f10;
	float rot[3];
	char pad20[0x58 - 0x20];
} Ent4cf450;

/* SIZE 0xb4 */
typedef struct {
	char pad0[0xb0];
	int map;
} Game4cf450;

typedef struct {
	int o;
	int d;
	int x;
	int z;
} D3_MINE_SLOT;

typedef struct {
	char pad[0x188];
	char active;
	char tail[0x93];
} Ent21c_ovl;
/* SIZE 0x21c */

typedef struct {
	float speed;
	int ticks;
	int handle;
	char* owner;
	int arg;
} Timer14;
/* SIZE 0x14 */

/* SIZE 0x4 */
typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char f0 : 1;
	unsigned char f1 : 7;
	unsigned char x;
} V43a3f0;

typedef struct GUI_ENTRY {
	int icon;
	int frame;
	int win;
	int unused0c;
	int text;
	int name;
	int label;
	char* unit;
} GUI_ENTRY;
/* SIZE 0x20 */

#ifdef REBREW_GOLD
typedef struct D2_WIN {
	char pad00[0x14];
	short val14;
	char pad16[0x27c - 0x16];
	short val27c;
	char pad27e[0x3c4 - 0x27e];
} D2_WIN;
#define D2_WIN_F1(w) ((D2_WIN*) &d2_FramePool.d2_Windows)[w].val14
#define D2_WIN_F2(w) ((D2_WIN*) &d2_FramePool.d2_Windows)[w].val27c

typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x48 - 0x16];
	int value_058;
	char pad4c[0x5c - 0x4c];
	int value_06c;
	char pad60[0x74 - 0x60];
	short font;
	char pad76[0x2ec - 0x76];
} D2_CONTROL_TL;
#else
#define D2_WIN_F1(w) (*(int*) &((D2_WIN*) &d2_FramePool.d2_Windows)[w].pad14[0xc])
#define D2_WIN_F2(w) (*(int*) &((D2_WIN*) &d2_FramePool.d2_Windows)[w].pad280[12])

typedef struct {
	int value_000;
	int value_004;
	int value_008;
	unsigned char pad_00c[0x2c];
	int value_038;
	unsigned char pad_03c[0x2b8];
} D2_CONTROL_VIEW;
#endif

typedef struct Game {
	unsigned short id;
} Game;

typedef struct {
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	int f14;
	int f18;
	unsigned char f1c;
	char pad[0xf];
} Msg2c;
/* SIZE 0x2c */

typedef struct {
	int id;
	int f4;
	int f8;
	char fc;
	char padd[3];
	char name[0x10];
	int f20;
	int f24;
	int f28;
} ent2c;
/* SIZE 0x2c */

typedef struct {
	char pad0[0x94];
	ent2c slots[16];
} rec35c;
/* SIZE 0x3d4 */

typedef struct {
	int id;
	char pad[0x28];
} Slot2c;
/* SIZE 0x2c */

typedef struct {
	char head[0x94];
	Slot2c slots[16];
	char tail[8];
} Player35c;
/* SIZE 0x35c */

typedef struct {
	int a;
	int b;
	int c;
	char flag;
	char pad[0x1f];
} CUT_ENTITY_SLOT_MSG;
/* SIZE 0x2c */

typedef struct {
	int id;
	int f4;
	char pad8[4];
	unsigned char fc;
	char padr[3];
	int f10;
	int f14;
	char rest[0x14];
} TACTICAL_SLOT_PKT;
/* SIZE 0x2c */

struct CUT_STATUS_SLOT {
	int f0;
	char* obj;
	unsigned char flag;
	char pad9[0x213];
};
/* SIZE 0x21c */

typedef struct {
	char pad[0x184];
	char* ref;
	char tail[0x94];
} Ent21c;
/* SIZE 0x21c */

typedef struct BuildingRow4d1ff0 {
	unsigned char kind;
	char fields[0x24c];
} BuildingRow4d1ff0;
typedef struct COMBAT_CUTSCENE_DLG COMBAT_CUTSCENE_DLG;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* SIZE 0x2c */
typedef struct {
	int id;
	int kind;
	int f8;
	int fc;
	int target;
	int target_y;
	char pad18[0x14];
} COMBAT_ORDER;

typedef struct {
	char pad0[0x94];
	COMBAT_ORDER orders[16];
} COMBAT_TEAM;

struct BATTLE_UNIT_SLOT {
	int id;
	int active;
	char pad8[0x24];
};
/* SIZE 0x2c */
#endif

/* ========================================================================
 * Extern declarations & file-local data
 * ======================================================================== */

extern int cut_BombSampleBank;
extern unsigned short* cut_CombatDefenderEntity;
extern int cut_SkipMode;
#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
extern int cut_CombatCancelledEntity;
extern int cut_CombatResolved;
extern int cut_PlunderedAmount;
extern char d2_GoldWindowElementIdView[];
#else
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#endif

extern volatile int gm_GameTicks;
extern int d2_CameraPanModeX;
extern int d2_CameraPanModeY;
extern int cut_CombatSelectedUnitCount;
extern void* cut_HoveredCombatObject;
extern int sv_ClickedObjekt;
extern int cut_CombatUnitCount;
extern char* gm_DuelistEquippedItems[];
extern char cut_CameraUpdateEnabled[];
extern int cut_BootMarkerModel;
extern float d3_CameraPanSpeedScale;
extern float d3_UnitAxisVectors[3];
extern char* d2_CurrentWindow;
extern char d2_CombatUnitCardFormId[];

/* ========================================================================
 * External function declarations
 * ======================================================================== */

void d3_TransformPoint(char*, char*, float*);
void d3_GridPointToWorld(char*, int, int, float*);
#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(char* scene, int node, int flags, void* callback, void* context);
#endif
char* d3_CreateSceneModelObject(int parent, float* pos, float* dir, char* name);
int d3_CreateObjectAnimation(char* obj, Flags4cf450 fl, int n, Ent4cf450* ents);
int* sb_PlayVoice(char* bank, const char* name, int loop, int pan, int vol, int a, int b);
int d3_CreateSmokeEmitter(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	float base_particle_scale,
	float unused_particle_parameter,
	float vertical_peak_reference,
	float initial_vertical_direction,
	float intensity_scale,
	float direction_jitter_width,
	float* direction,
	int duration_ticks,
	int spawn_interval_ticks,
	int color
);
int d3_SpawnRockDebrisEffect(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	float base_particle_scale,
	float particle_scale_variation,
	float gravity,
	float opacity_fade_rate,
	float bounce_floor_height,
	float horizontal_launch_speed,
	float minimum_vertical_launch_speed,
	float vertical_launch_speed_spread,
	int packed_particle_color
);
int d3_CreateExplosionEmitter(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	float radial_extent,
	float vertical_extent,
	float third_shape_parameter,
	float base_particle_scale,
	int duration_ticks
);
unsigned int cut_RandMod(unsigned int n);
int ch_QueuePlayAnimation(char* e, const char* name, int param);
char* ch_CreateQueuedAction(char*, int (*)(void), int, int, int);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);
void d3_ApplyWorldTransformToObject(char*, char*, char*);
void d3_SetObjectVisible(char*, int);
void d2_ShowStatusBanner(char*);
unsigned char d3_SetSubtreeVisible(int, unsigned char);
int main_RunFrameLoop(int, int);
int evt_FindScriptById(int);
void evt_RequestScriptExit(int);
void d2_CloseWindow(int);
char d3_GetObjectScreenRect(void*, int*);
int d2_CreateWindow(int, int, int, int, int);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short x, short y, int image, int window);
void d2_SetLabelText(int index, char* text);
int d2_DrawSpriteFromSet(int, int, int, void*, int);
#else
int d2_AddElementToWindow(int x, int y, int a3, int win);
void d2_SetLabelText(int i, const char* s);
int d2_DrawSpriteFromSet(int, int, int, int, int);
void d2_SetSlotVisibility(int slot, int flag);
float gm_GetEntityHealthRatio(char* ent);
long _ftol(double);
#endif
int gm_GetScaledEntitySkill(char*, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
void d2_PositionControl(int x, int y, int slot);
int d2_LoadForm(int, int, char*);
void d3_ChangeObjectTransparency(char*, char*, V43a3f0);
void d3_SetObjectEulerRotation(char*, int, float, int);
void d2_SetClipRect(int, int, int, int);
char d3sm_RaycastScreenPoint(int, int, int, int*, int*);
void d2_AddDisplayCounter(int key, int amt);
void d2_DestroyElement(int id);
int d2_CreateElement(int x, int y, int resourceId);
void d2_SetElementScale(int id, int scale);
int cm_SendUpdateCutsceneEntitySlot(int slotId, void* payload);
int* d3snd_QueueSound(int, int, char*, int, int);
int d3snd_PlaySoundEffect(int, int, int, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int ch_SpawnEntityCharacter(char*, int, int*, int*, int, int*);
int d3_ApplyObjectAnimation(char* obj, char* name, int k);
char SelectTextureSet(void* obj, void* ctx, unsigned char a, char b);
int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);
int cm_AppendPacketFieldDelta(unsigned char size, unsigned char count, unsigned short off, unsigned char* src);
void cm_RequestChangeAttribute(void);
void d3_UpdateWeatherAndSkyBlend(void);
void d3_InvalidateSkyGrid(char*, char);
int sb_LoadSampleBank(char*, int);
unsigned short* gm_StartFilteredEntitySearch(int, ...);
int d3_AcquireModel(char*, char*);
void cm_StepCommandQueue(void);
void d3_TraverseSceneObjects(int, int, int, int);
void gm_ShuffleBytes(unsigned char, unsigned char*);
OBJECT_INSTANCE* gm_FindRecordById(int);
int d3_LoadObjectFile(char* path, void* stream, char* parent);
void d3_SetNodePosition(int, void*);
void d3sm_Rebuild(int, int);
int gm_GetBuildingTechEffect(int, int, int);
int gm_CheckEntityType(void*);
void d3_ReleaseModelIfUsed(int);
void d2_SetMouseTooltip(char*);
extern int ch_FindWalkableCell(void*, float*, float*, int, int, int*, int*, int, int);
extern int d3_TransformDirection(void*, float*, float*);
extern void d3_SetObjectRotation(void*, float*);
unsigned short gm_RandomMod(int);
char* evt_LoadGfxScript(char*);
int gm_AccumulateTyped2(char* entity);
int cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
float gm_GetSeasonPrice(int id, unsigned char a);
double gm_RandomFloat01(void);
void d3_UpdateCameraAtScreenEdges(void);
int d3sm_GetObjectSuperMap(char* obj);
void cm_AppendPacketFieldValue(int a, int b, int c, void* d);
void ch_SetVisible(int obj, int visible);
char* ch_CreateAction(char*, int, ...);
int cm_GetCommandStatus(int);
void cm_RequestChangeBits(int, int, int, int, int);
int cm_RequestChTalkAction(char*, int, int, char*);
int cm_SendCutCommand55(void*, int, void*);
int gm_HasActiveSpecialObject(void*, int);
int cm_SendCutCommand51(int, void*);
void ch_SetAnimationPaused(void*, int);

/* Forward declarations for same-TU functions called before definition */
void d3_ScheduleActionTimer(char* owner, int duration, int timer_arg);
int cut_HandleUnitDefeat(char* e);
int gm_FindBestBalancedTile(char*, int, int, int, unsigned int*, unsigned int*);
void d3_CollectCombatArenaMarkers(void);
void* cut_SpawnCombatActor(int entityId, int dummyName);
void cut_ClearStatusOverlaySlots(void);
int cut_GetBuildingCombatType(unsigned char*);
char d3_CollectConquerNode(int node);
char* d3_FindNearestConquerNode(char* e);
char* d3_FindNearestEnemyWare(ENTITY_SLOT* e);
char* d3_FindNearestEscapeNode(ENTITY_SLOT* e);
void gm_ResolveDuelHit(int action_context);
void cut_FinishBombThrow(char* action_context);
void cut_FinishPotThrow(char* e);
void d2_InitCombatHud(void);
void d2_UpdateCombatFrame(char* rec);
void gm_UpdateTaskProgress(char* kontext);
void cut_RunTacticalCombat(int arg);

/* 10 combat weapon records (0x5c bytes each, total 920 bytes). */
unsigned char ahm_CombatActionRecords[920] =
	/* Entity 340 */
	"\x54\x01\x00\x00\x78\x05\x14\x00\x01\x04\x01\x00\x00\x00\xa0\x42\x02"
	"kampf/stich\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x63\x11\x00\x00\x00\x00\x00\x00"

	/* Entity 342 */
	"\x56\x01\x00\x00\x5f\x0a\x0f\x00\x01\x04\x01\x00\x00\x00\xa0\x42\x05"
	"kampf/streich\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x64\x11\x00\x00\x00\x00\x00\x00"

	/* Entity 344 */
	"\x58\x01\x00\x00\x50\x14\x28\x00\x01\x04\x01\x00\x00\x00\xa0\x42\x0a"
	"kampf/hieb\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x65\x11\x00\x00\x00\x00\x00\x00"

	/* Entity 370 */
	"\x72\x01\x00\x00\x6e\x05\x0a\x00\x01\x05\x00\x00\x00\x00\xa0\x42\x0a"
	"kampf/stich\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x66\x11\x00\x00\x00\x00\x00\x00"

	/* Entity 366 */
	"\x6e\x01\x00\x00\x64\x05\x0a\x00\x01\x05\x00\x00\x00\x00\xa0\x42\x0a"
	"kampf/stich\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x67\x11\x00\x00\x00\x00\x00\x00"

	/* Entity 372 */
	"\x74\x01\x00\x00\x64\x00\x1e\x01\x02\x06\x00\x00\x00\x00\x48\x43\x02"
	"kampf/werfen\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x68\x11\x00\x00\x02\x00\x00\x00"

	/* Entity 374 */
	"\x76\x01\x00\x00\x5a\x00\x1e\x01\x01\x06\x00\x00\x00\x00\x48\x43\x02"
	"kampf/werfen\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x69\x11\x00\x00\x02\x00\x00\x00"

	/* Entity 350 */
	"\x5e\x01\x00\x00\x3c\x05\x14\x01\x01\x03\x00\x00\x00\x00\xc8\x43\x05"
	"kampf/schiessen_pistole\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x6a\x11\x00\x00\x01\x00\x00\x00"

	/* Entity 352 */
	"\x60\x01\x00\x00\x46\x0a\x1e\x01\x01\x03\x00\x00\x00\x00\x16\x44\x05"
	"kampf/schiessen_armbrust\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x6b\x11\x00\x00\x01\x00\x00\x00"

	/* Entity 0 */
	"\x00\x00\x00\x00\x96\x02\x08\x00\x01\x05\x01\x00\x00\x00\xa0\x42\x02"
	"kampf/schlagen1\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x63\x11\x00\x00\x00\x00\x00\x00";

float cut_CombatDamageScale = 1.0f;
int cut_CombatActive = -1;
int d2_CombatCommandFormId = -1;
int d2_CombatTurnTimerGaugeId = -1;
int d2_CombatSpecialActionBtnId = -1;

void* cut_HoveredCombatObject = 0;
int cut_TacticalCombatPaused = 0;
unsigned short* cut_CombatAttackerEntity = 0;
unsigned short* cut_CombatDefenderEntity = 0;
char cut_CombatMoveMarkerObject[4] = {0};
int cut_CombatCancelledEntity = 0;
int cut_CombatResolved = 0;
int cut_PlunderedAmount = 0;
/* No code names these 4 bytes of .bss in any client. */
int cut_CombatUnused1 = 0;
void* cut_ActiveBattleContext = 0;
int cut_CombatSelectedUnitCount = 0;
char cut_CombatSampleBank[4] = {0};
char cut_CrossbowSampleBank[4] = {0};
int cut_BombSampleBank = 0;
char cut_DaggerSampleBank[4] = {0};
char cut_PistolSampleBank[4] = {0};
char cut_SwordSampleBank[4] = {0};
int cut_AttackerClickSampleBank = 0;
int cut_DefenderClickSampleBank = 0;
int cut_AttackerAttackSampleBank = 0;
int cut_DefenderAttackSampleBank = 0;
int cut_AttackerOrderSampleBank = 0;
int cut_DefenderOrderSampleBank = 0;
char cut_AttackerTauntSampleBank[4] = {0};
char cut_DefenderTauntSampleBank[4] = {0};
int cut_AttackerPainSampleBank = 0;
int cut_DefenderPainSampleBank = 0;
Chan_14cc460* tp_cut_CombatAmbientTrack = 0;
char cut_AttackerCombatType[4] = {0};
char cut_DefenderCombatType[4] = {0};
int cut_CombatUnitCount = 0;
int cut_BootMarkerModel = 0;
int d3_CollectedNodeCount = 0;
char d2_CombatUnitCardFormId[4] = {0};
#endif /* !defined(REBREW_SERVER) */

/* ========================================================================
 * 0x4ce590 gm_LookupWeaponSpec
 * ======================================================================== */
/* ADDRESS: GOLD 0x004cd9d0 */
/* ADDRESS: GOLDDE 0x004cd9d0 */
/* ADDRESS: GOLDDETL 0x004bbd30 */
/* ADDRESS: GOLDTL 0x004ce590 */
/* ADDRESS: SERVERDE 0x1000b930 */
int* gm_LookupWeaponSpec(int entity_id)
{
	int i;
	int* table_cursor;

	for (i = 0, table_cursor = (int*) ahm_CombatActionRecords;
		 (int) table_cursor < (int) (ahm_CombatActionRecords + 0x5c * 10);
		 table_cursor += 0x17, i++) {
		if (*table_cursor == entity_id) {
			return (int*) (ahm_CombatActionRecords + i * 0x5c);
		}
	}
	return (int*) 0;
}

#if !defined(REBREW_SERVER)
/* 0x4ce5c0 gm_GetUnitWeaponSpec */
/* ADDRESS: GOLDDETL 0x004bbd60 */
/* ADDRESS: GOLDDE 0x004cda00 */
int* gm_GetUnitWeaponSpec(char* obj)
{
	unsigned short* p;
	int* r;

	for (p = gm_QueryEntities(*(int*) (obj + 0x178), 1, 5); p != 0; p = gm_NextEntityQueryMatch()) {
		r = gm_LookupWeaponSpec(*p);
		if (r != 0) {
			return r;
		}
	}
	return gm_LookupWeaponSpec(0);
}
#endif /* !defined(REBREW_SERVER) */

/* The weapon record of the entity's first equipped combat item, or record 0 when it is worn out
 * or missing. */
/* ADDRESS: GOLD 0x004cda50 */
/* ADDRESS: GOLDDE 0x004cda50 */
/* ADDRESS: GOLDDETL 0x004bbdb0 */
/* ADDRESS: GOLDTL 0x004ce610 */
/* ADDRESS: SERVERDE 0x1000b960 */
void* gm_GetEquippedCombatGear(void* arg1)
{
	unsigned short* query;
	int* entry;

	query = gm_QueryEntities(*(int*) ((char*) arg1 + 0x178), 1, 5);
	while (query != 0) {
		entry = gm_LookupWeaponSpec(*(unsigned short*) query);
		if (entry != 0) {
			if ((*(int*) ((char*) entry + 0x58) == 1 || *(int*) ((char*) entry + 0x58) == 2) &&
				*(int*) ((char*) query + 0x20) <= 0) {
				entry = gm_LookupWeaponSpec(0);
			}
			return entry;
		}
		query = gm_NextEntityQueryMatch();
	}
	return gm_LookupWeaponSpec(0);
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDDETL 0x004bbe20 */
/* ADDRESS: GOLDDE 0x004cdac0 */
char* gm_FindEntityActiveItem(void* entity)
{
	unsigned short* p;
	WEAPON_SPEC* r;

	for (p = (unsigned short*) gm_QueryEntities(*(int*) ((char*) entity + 0x178), 1, 5); p != 0;
		 p = (unsigned short*) gm_NextEntityQueryMatch()) {
		r = (WEAPON_SPEC*) gm_LookupWeaponSpec(*p);
		if (r != 0) {
			if ((r->f_58 == 1 || r->f_58 == 2) && *(int*) ((char*) p + 0x20) <= 0) {
				return 0;
			}
			return (char*) p;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004bbe80 */
/* ADDRESS: GOLDDE 0x004cdb20 */
void gm_RemoveSpecialTableItems(char* entity)
{
	OBJECT_INSTANCE* p;
	int id;

	for (p = gm_QueryEntities(*(int*) (entity + 0x178), 1, 5); p != 0; p = gm_NextEntityQueryMatch()) {
		id = p->type.u16;
		if (gm_LookupWeaponSpec(id) != 0) {
			cm_SendSellObjekt(-1, *(int*) (entity + 4), id, p->quantity, ((char) gm_ActiveTownIndex), 0);
		}
	}
}

/* ADDRESS: GOLD 0x004cdb80 */
/* ADDRESS: GOLDTL 0x004ce740 */
/* ADDRESS: GOLDDETL 0x004bbee0 */
/* ADDRESS: GOLDDE 0x004cdb80 */
char gm_CheckCombatGearWear(ENTITY_SLOT* entity)
{
	char buf[0x800];
	char c;
	signed char c0;
	unsigned short idx;
	BUILDING_RECORD* e;
	WEAPON_SPEC* q;
	char* p;
	int r;

	c = 1;
	if (entity == 0) {
		return 0;
	}
	if ((entity->f_1c8.s32 & 0x20000000) == 0) {
		return 0;
	}
	c0 = entity->f_1c5;
	if (gm_RandomMod(10) < (unsigned short) (unsigned char) c0) {
		c = -c0;
		gm_RemoveSpecialTableItems((char*) entity);
		cm_BeginPacketFieldDelta((char*) entity, entity->entity_id.s32);
		cm_AppendPacketFieldValue(1, 1, ((char*) entity) - cm_AttrDeltaBase + 0x1c5, &c);
		cm_RequestChangeAttribute();
		e = entity->home_building.vp;
		if (e != 0) {
			idx = e->slot_index.u16;
			if (idx != 0xffff) {
				p = ((char*) &((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[idx]);
				if (*(char*) &((ENTITY_RECORD_VIEW*) p)->entity_type == 6 ||
					*(char*) &((ENTITY_RECORD_VIEW*) p)->entity_type == 7) {
					q = gm_GetEquippedCombatGear(entity);
					r = q->f_0;
					if (r != 0) {
						io_FormatTextBuffer(
							buf,
							0x1bca,
							r * 2 + 0x9a8,
							entity->entity_index.u16,
							entity->home_building.s32
						);
						he_PostEntityMessage(*&((ENTITY_RECORD_VIEW*) p)->entity_id, -1, buf, 0, 0x5f2, 0);
					}
				}
			}
		}
		return 1;
	}
	cm_BeginPacketFieldDelta((char*) entity, entity->entity_id.s32);
	cm_AppendPacketFieldValue(1, 1, ((char*) entity) - cm_AttrDeltaBase + 0x1c5, &c);
	cm_RequestChangeAttribute();
	cm_RequestChangeBits(entity->entity_id.s32, 0x1c8, 4, 0, 0x20000000);
	return 0;
}

/* ADDRESS: GOLDTL 0x004ce8b0 */
/* ADDRESS: GOLDDETL 0x004bc050 */
/* ADDRESS: GOLDDE 0x004cdcf0 */
float gm_CalcCombatStrength(char* e)
{
	float mult;
	float base;
	int* p;

	mult = 0.5f;
	base = gm_GetEntitySkill(e, 3);
	p = (int*) gm_GetEquippedCombatGear(e);
	if (p != 0) {
		switch (*p) {
		case 0x158:
			mult = 1.0f;
			break;
		case 0x154:
			mult = 0.5f;
			break;
		case 0x156:
		case 0x16e:
		case 0x172:
			mult = 0.8f;
			break;
		case 0x174:
		case 0x176:
			mult = 0.9f;
			break;
		case 0x15e:
		case 0x160:
			mult = 0.7f;
			break;
		default:
			mult = 0.3f;
			break;
		}
	}
	return gm_GetEntityHealthRatio(e) * base * mult;
}

/* ADDRESS: GOLDDETL 0x004bc180 */
/* ADDRESS: GOLDDE 0x004cde20 */
void ch_UpdateHeldObjectAttachment(char* entity)
{
	char buf[0x80];
	int* obj_rec;
	int obj_kind;
	char* name;

	obj_rec = (int*) gm_GetEquippedCombatGear(entity);
	if (obj_rec != 0 && *obj_rec != 0) {
		obj_kind = *obj_rec;
		name = lpObjektePROT + obj_kind * 0x40 + obj_kind;
		if (*(char**) (entity + 0x184) == 0) {
			return;
		}
		sprintf(buf, "ob_%s", strupr(name + 1));
		if (*(char**) (*(char**) (entity + 0x184) + 0x64) != 0 &&
			strcmpi(*(char**) (*(char**) (entity + 0x184) + 0x64), buf) == 0) {
			return;
		}
		if (*(char**) (*(char**) (entity + 0x184) + 0x64) != 0) {
			ch_SetBodyAttachment(*(char**) (entity + 0x184), 2, 0);
		}
		ch_SetBodyAttachment(*(char**) (entity + 0x184), 2, buf);
		return;
	}
	if (*(char**) (entity + 0x184) != 0 && *(char**) (*(char**) (entity + 0x184) + 0x64) != 0) {
		ch_SetBodyAttachment(*(char**) (entity + 0x184), 2, 0);
	}
}

/* ADDRESS: GOLDDETL 0x004bc260 */
/* ADDRESS: GOLDDE 0x004cdf00 */
CUT_ENTITY_SLOT* gm_FindOrCreateEntitySlot(int rec_addr, char* e)
{
	rec35c* rec;
	int i;

	rec = (rec35c*) rec_addr;
	for (i = 0; i < 16; i++) {
		if (rec->slots[i].id == *(int*) (e + 4)) {
			return (CUT_ENTITY_SLOT*) &rec->slots[i];
		}
	}
	for (i = 0; i < 16; i++) {
		if (rec->slots[i].id == -1) {
			memset(&rec->slots[i], 0, sizeof(ent2c));
			rec->slots[i].id = *(int*) (e + 4);
			rec->slots[i].f4 = 0;
			return (CUT_ENTITY_SLOT*) &rec->slots[i];
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004bc2e0 */
/* ADDRESS: GOLDDE 0x004cdf80 */
char* gm_FindEntitySlot(char* entity)
{
	int n;
	int i;
	int j;
	Player35c* p;

	n = *(unsigned char*) ((char*) cut_ActiveBattleContext + 0x30);
	for (i = 0; i < n; i++) {
		p = &((Player35c*) cutscene_Workspace.cut_ParticipantSlots)[i];
		for (j = 0; j < 16; j++) {
			if (p->slots[j].id == *(int*) (entity + 4)) {
				return (char*) &p->slots[j];
			}
		}
	}
	return 0;
}

/* ========================================================================
 * 0x4ceba0 gm_IsMapTileWalkable
 * ======================================================================== */
/* ADDRESS: GOLDDETL 0x004bc340 */
/* ADDRESS: GOLDDE 0x004cdfe0 */
int gm_IsMapTileWalkable(int x, int y)
{
	char* m;
	int n;
	int v;

	m = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	n = *(int*) (m + 0x20);
	if (x > n || x < 0 || y < 0 || y > n) {
		return 0;
	}
	if (x >= n || y >= n) {
		return 0;
	}
	v = *(int*) (*(char**) (m + 0x24) + (y * n + x) * 28);
	if (v == 0 || v == 0xd) {
		return 0;
	}
	return 1;
}

/* 0x4cec00 gm_FindNearestWalkableTile */
/* ADDRESS: GOLD 0x004ce040 */
/* ADDRESS: GOLDTL 0x004cec00 */
/* ADDRESS: GOLDDETL 0x004bc3a0 */
/* ADDRESS: GOLDDE 0x004ce040 */
int gm_FindNearestWalkableTile(int origin_x, int origin_y, int* out_x, int* out_y)
{
	int radius;
	char* scene_map;
	int first_row;
	int grid_size;
	int row_end;
	int candidate_row;
	int column_half_span;
	int column_end;
	int candidate_column;

	scene_map = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	radius = 0;
	first_row = origin_y;
	grid_size = *(int*) (scene_map + 0x20);
	for (; radius < 0x40; radius++, first_row--) {
		row_end = (grid_size - 1 < origin_y + radius) ? grid_size - 1 : origin_y + radius;
		for (candidate_row = (first_row < 0) ? 0 : first_row; candidate_row <= row_end; candidate_row++) {
			column_half_span = radius - abs(origin_y - candidate_row);
			column_end = (grid_size - 1 < origin_x + column_half_span) ? grid_size - 1 : origin_x + column_half_span;
			for (candidate_column = (origin_x - column_half_span < 0) ? 0 : origin_x - column_half_span;
				 candidate_column <= column_end;
				 candidate_column++) {
				if (gm_IsMapTileWalkable(candidate_column, candidate_row)) {
					*out_x = candidate_column;
					*out_y = candidate_row;
					return 1;
				}
			}
		}
	}
	return 0;
}

/* 0x4cecf0 d3_FindGridCellOutsideRadius */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004cecf0 */
unsigned int d3_FindGridCellOutsideRadius(char* originNode, int* outColumn, int* outRow, int selectFarthest)
{
	int found;
	char* m;
	float start[4];
	float hit[4];
	float d;
	float best1;
	float best2;
	int col;
	int row;
	float height;
	int x1;
	int y1;
	int x2;
	int y2;
	int i;
	int x;
	int y;
	int maxx;
	int maxy;
	int minx;
	int miny;
	int span;

	best1 = 1e8f;
	m = *(char**) ((char*) d3_ActiveScene + 0xb0);
	best2 = 0.0f;
	x1 = 0;
	y1 = 0;
	x2 = 0;
	y2 = 0;
	found = 0;
	i = 0;
	d3_TransformPoint(originNode, originNode + 0x4c, start);
	if (!d3sm_3D2SuperMap((float*) m, start, &col, &row, &height)) {
		return 0;
	}
	do {
		maxy = __min(*(int*) (m + 0x20) - 1, row + i);
		miny = __max(0, row - i);
		for (y = miny; y <= maxy; y++) {
			span = i - abs(row - y);
			maxx = __min(*(int*) (m + 0x20) - 1, span + col);
			minx = __max(0, col - span);
			for (x = minx; x <= maxx; x++) {
				if (!gm_IsMapTileWalkable(x, y)) {
					continue;
				}
				d3_GridPointToWorld(m, x, y, hit);
				hit[0] = start[0] - hit[0];
				hit[1] = start[1] - hit[1];
				hit[2] = start[2] - hit[2];
				d = sqrt(hit[2] * hit[2] + hit[1] * hit[1] + hit[0] * hit[0]);
				if (d < best1 && d > 30.0) {
					best1 = d;
					x1 = x;
					y1 = y;
					found = 1;
				}
				if (d > best2 && d > 30.0) {
					best2 = d;
					x2 = x;
					y2 = y;
					found = 1;
				}
			}
		}
		i++;
	} while (i < 0x40);
	if (!found) {
		return 0;
	}
	if (selectFarthest == 0) {
		*outColumn = x1;
		*outRow = y1;
		return 1;
	}
	*outColumn = x2;
	*outRow = y2;
	return 1;
}
#endif

/* 0x4cef30 gm_LookupEntityRecordIn32SlotTable */
/* ADDRESS: GOLDTL 0x004cef30 */
/* ADDRESS: GOLDDETL 0x004bc490 */
/* ADDRESS: GOLDDE 0x004ce130 */
int gm_LookupEntityRecordIn32SlotTable(int search_id)
{
	char* base_cursor;
	int i;
	i = 0;
	base_cursor = (char*) ((int) cut_combat_Globals.gm_SmallEntityTable + 4);
	while ((int) base_cursor < ((int) cut_combat_Globals.gm_SmallEntityTable + 0x4384)) {
		if (*(unsigned short*) (base_cursor - 4) != 0xFFFF) {
			if (*(int*) base_cursor == search_id) {
				return i * 0x21C + (int) cut_combat_Globals.gm_SmallEntityTable;
			}
		}
		base_cursor += 0x21C;
		i++;
	}
	return 0;
}

/* 0x4cef70..0x4cf070 cut_combat_metrics */
/* --- gm_GetEntityControlMask.c --- */
/* ADDRESS: GOLD 0x004ce170 */
/* ADDRESS: GOLDTL 0x004cef70 */
/* ADDRESS: GOLDDETL 0x004bc4d0 */
/* ADDRESS: GOLDDE 0x004ce170 */
int gm_GetEntityControlMask(int entityIndex, char* entityRecord)
{
	int r;

	r = 0;
	if (*(int*) (entityRecord + 0x16c) ==
		(int) (((char*) &((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[entityIndex]))) {
		r = 0x800;
	}
	if (*(int*) ((char*) &gm_AllEntitiesControllable) != 0) {
		r = 0x800;
	}
	return r;
}

/* --- gm_CalcEntityFlatDistance.c --- */
/* Flat distance between a2's position and the position reached from a1. */
/* ADDRESS: GOLDTL 0x004cefb0 */
/* ADDRESS: GOLDDETL 0x004bc510 */
/* ADDRESS: GOLD 0x004ce1b0 */
/* ADDRESS: GOLDDE 0x004ce1b0 */
float gm_CalcEntityFlatDistance(char* source, char* target)
{
	char* p;
	float a[2];
	struct {
		float z, x;
	} b;

	a[0] = *(float*) (target + 0x4c);
	a[1] = *(float*) (target + 0x54);
	p = *(char**) (*(char**) (source + 0x184) + 0x34);
	b.x = *(float*) (p + 0x4c);
	b.z = *(float*) (p + 0x54);
	a[0] -= b.x;
	return sqrt((a[1] - b.z) * (a[1] - b.z) + a[0] * a[0]);
}

/* --- gm_GetEntityGridDistance.c --- */
/* ADDRESS: GOLDTL 0x004cf000 */
/* ADDRESS: GOLDDETL 0x004bc560 */
/* ADDRESS: GOLDDE 0x004ce200 */
float gm_GetEntityGridDistance(void* entity, int gridX, int gridZ)
{
	float world_point[8];
	struct {
		float z, x;
	} entity_xz;
	char* scene_object;

	d3_GridPointToWorld((char*) *(int*) ((char*) d3_ActiveScene + 0xb0), gridX, gridZ, world_point);
	world_point[1] = 0.0f;
	scene_object = (char*) *(int*) ((char*) *(int*) ((char*) entity + 0x184) + 0x34);
	entity_xz.x = *(float*) (scene_object + 0x4c);
	entity_xz.z = *(float*) (scene_object + 0x54);
	world_point[4] = world_point[0] - entity_xz.x;
	return sqrt((world_point[2] - entity_xz.z) * (world_point[2] - entity_xz.z) + world_point[4] * world_point[4]);
}

/* --- d3_CalcGridPointDistance.c --- */
float d3_CalcGridPointDistance(int a, int b, int c, int d)
{
	float pointA[4];
	float pointB[4];
	float dx;
	float dy;
	float dz;
	int h;

	h = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	d3_GridPointToWorld((char*) h, a, b, pointA);
	d3_GridPointToWorld((char*) h, c, d, pointB);
	dx = pointA[0] - pointB[0];
	dy = pointA[1] - pointB[1];
	dz = pointA[2] - pointB[2];
	return sqrt(dz * dz + dy * dy + dx * dx);
}

/* 0x4cf0f0 gm_EntitiesDifferByOwnerPtr */
/* ADDRESS: GOLDTL 0x004cf0f0 */
/* ADDRESS: GOLDDETL 0x004bc5d0 */
/* ADDRESS: GOLDDE 0x004ce270 */
int gm_EntitiesDifferByOwnerPtr(char* a, char* b)
{
	return *(int*) (a + 0x16c) != *(int*) (b + 0x16c);
}

/* 0x4cf110..0x4cf6b0 cut_combat_bombs */
/* --- d3_SpawnBombObject.c --- */
/* ADDRESS: GOLDDETL 0x004bc5f0 */
/* ADDRESS: GOLDDE 0x004ce290 */
rec8* d3_SpawnBombObject(int pos)
{
	float v[3];
	int i;

	v[0] = 0;
	v[1] = 0;
	v[2] = 0;
	for (i = 0; i < 32; i++) {
		if (((rec8*) cut_combat_Globals.d3_ActiveBombs)[i].p == 0) {
			((rec8*) cut_combat_Globals.d3_ActiveBombs)[i].p =
				(int) d3_CreateSceneModelObject(0, (float*) pos, v, "ob_BOMBE");
			((rec8*) cut_combat_Globals.d3_ActiveBombs)[i].t = gm_GameTicks;
			return &((rec8*) cut_combat_Globals.d3_ActiveBombs)[i];
		}
	}
	return 0;
}

/* --- cut_UpdateActiveBombs.c --- */
/* ADDRESS: GOLDTL 0x004cf180 */
/* ADDRESS: GOLD 0x004ce300 */
/* ADDRESS: GOLDDETL 0x004bc660 */
/* ADDRESS: GOLDDE 0x004ce300 */
int cut_UpdateActiveBombs(void)
{
	WEAPON_SPEC* r;
	int count;
	int* p;
	int* q;
	int obj;
	int e;
	int m;
	int t;
	int d;
	float v[8];
	float dist;
	unsigned char color[4];

	e = 0;
	count = 0;
	r = (WEAPON_SPEC*) gm_LookupWeaponSpec(0x174);
	p = (int*) cut_combat_Globals.d3_ActiveBombs;
	do {
		if (*p != e) {
			count++;
			if ((unsigned int) gm_GameTicks > (unsigned int) (p[1] + 0x15e)) {
				v[0] = -243.0f;
				v[1] = -90.0f;
				v[2] = 190.0f;
				*(int*) &v[3] = e;
				v[4] = -50.0f;
				v[5] = 0.0f;
				v[6] = 38.0f;
				*(int*) &v[7] = e;
				sb_PlayVoice((char*) cut_BombSampleBank, "Explosion_s", 1, 0x3f, 0x7f, e, e);
				obj = *p;
				v[0] = *(float*) (obj + 0x4c);
				v[1] = *(float*) (obj + 0x50);
				v[2] = *(float*) (obj + 0x54);
				color[2] = 0xc0;
				color[1] = 0xc0;
				color[0] = 0xc0;
				color[3] = 0x3f;
				d3_CreateSmokeEmitter(
					e,
					v,
					0x1e,
					15.0f,
					50.0f,
					100.0f,
					150.0f,
					140.0f,
					35.0f,
					&v[4],
					0x190,
					6,
					*(int*) color
				);
				d3_SpawnRockDebrisEffect(e, v, 0x1e, 5.0f, 2.5f, 1.0f, 3.0f, -3.0f, 4.0f, 7.0f, 8.0f, *(int*) color);
				d3_CreateExplosionEmitter(e, v, 0x1e, 120.0f, 80.0f, 20.0f, 60.0f, 0x3c);
				for (q = (int*) hud_State.ch_ContextCharacters; (int) q < (int) &hud_State.ch_ContextCharacters[32];
					 q++) {
					if (*q != 0) {
						m = *(int*) (*q + 0x184);
						e = *q;
						if (*(char*) (e + 8) != 0) {
							obj = *p;
							v[0] = *(float*) (obj + 0x4c) - *(float*) (*(int*) (m + 0x34) + 0x4c);
							v[1] = *(float*) (obj + 0x50) - *(float*) (*(int*) (m + 0x34) + 0x50);
							v[2] = *(float*) (obj + 0x54) - *(float*) (*(int*) (m + 0x34) + 0x54);
							dist = sqrt(v[2] * v[2] + v[1] * v[1] + v[0] * v[0]);
							if (dist < 170.0f) {
								d =
									((double) (cut_RandMod((unsigned char) r->f_6.c - (unsigned char) r->f_5.c) +
											   (unsigned char) r->f_5.c) *
									 (*(float*) (e + 0x1c) * 0.01));
								t = ((double) d * (1.0 - dist * (1.0f / 170.0f)));
								*(int*) (*q + 0x24) -= t;
								if (*(int*) (*q + 0x16c) == *(int*) &cut_CombatDefenderEntity) {
									d3_ScheduleActionTimer((char*) *q, t, 1);
								}
								else {
									d3_ScheduleActionTimer((char*) *q, t, 2);
								}
								if (!cut_HandleUnitDefeat((char*) e)) {
									ch_QueuePlayAnimation((char*) m, "kampf/bauch_greifen", 1);
								}
							}
						}
					}
				}
				d3_DestroyObject((void*) *p);
				e = 0;
				*p = e;
			}
		}
		p += 2;
	} while ((int) p < (int) (cut_combat_Globals.d3_ActiveBombs + 0x100));
	return count;
}

/* --- cut_SpawnBombThrow.c --- */
#pragma optimize("y", off)
/* ADDRESS: GOLD 0x004ce5d0 */
/* ADDRESS: GOLDDE 0x004ce5d0 */
/* ADDRESS: GOLDDETL 0x004bc930 */
Slot4cf450* cut_SpawnBombThrow(float* pos, int x, int y)
{
	Ent4cf450 ents[4];
	float s[4];
	float p[4];
	float d[3];
	Flags4cf450 fl;
	float w[4];
	int map;
	int i;
	char* o;

	d[0] = 0.0f;
	d[1] = 0.0f;
	d[2] = 0.0f;
	map = ((Game4cf450*) d3_ActiveScene)->map;
	for (i = 0; i < 32; i++) {
		if (((Slot4cf450*) cut_combat_Globals.cut_BombThrowSlots)[i].obj == 0) {
			goto found;
		}
	}
	return 0;
found:
	p[0] = pos[0];
	p[1] = pos[1] + 60.0;
	p[2] = pos[2];
	o = d3_CreateSceneModelObject(0, p, d, "ob_BOMBE");
	((Slot4cf450*) cut_combat_Globals.cut_BombThrowSlots)[i].obj = o;
#ifdef REBREW_GOLD
	o[0x211] |= 4;
#else
	o[0x215] |= 1;
#endif
	d3_GridPointToWorld((char*) map, x, y, w);
	w[0] -= pos[0];
	w[1] -= pos[1];
	w[2] -= pos[2];
	memset(ents, 0, sizeof(ents));
	s[0] = w[0] * 0.5;
	s[1] = w[1] * 0.5;
	s[2] = w[2] * 0.5;
	s[1] += 50.0;
	{
		int dst;
		int n;

		n = 12;
		dst = (int) &fl;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (n);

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
	fl.a = 1;
	fl.b = 1;
	fl.e = 1;
	fl.c = 1;
	ents[1].pos[0] = s[0];
	ents[1].pos[1] = s[1];
	ents[1].pos[2] = s[2];
	w[1] -= 60.0;
	ents[1].rot[0] = 3.14159274f;
	ents[1].rot[1] = 3.14159274f;
	ents[1].rot[2] = 3.14159274f;
	ents[2].pos[0] = w[0];
	ents[2].pos[1] = w[1];
	ents[2].pos[2] = w[2];
	ents[2].rot[0] = 3.14159274f;
	ents[2].rot[1] = 3.14159274f;
	ents[2].rot[2] = 3.14159274f;
	ents[3].pos[0] = w[0];
	ents[3].pos[1] = w[1];
	ents[3].pos[2] = w[2];
	ents[3].rot[0] = 3.14159274f;
	ents[3].rot[1] = 3.14159274f;
	ents[3].rot[2] = 3.14159274f;
	ents[0].type = 0x12;
	ents[1].type = 0x12;
	ents[2].type = 1;
	((Slot4cf450*) cut_combat_Globals.cut_BombThrowSlots)[i].handle =
		d3_CreateObjectAnimation(((Slot4cf450*) cut_combat_Globals.cut_BombThrowSlots)[i].obj, fl, 4, ents);
	((Slot4cf450*) cut_combat_Globals.cut_BombThrowSlots)[i].a = x;
	((Slot4cf450*) cut_combat_Globals.cut_BombThrowSlots)[i].b = y;
	return &((Slot4cf450*) cut_combat_Globals.cut_BombThrowSlots)[i];
}
#pragma optimize("y", on)

/* --- d3_UpdateMineExplosions.c --- */
/* ADDRESS: GOLDTL 0x004cf6b0 */
/* ADDRESS: GOLD 0x004ce830 */
/* ADDRESS: GOLDDETL 0x004bcb90 */
/* ADDRESS: GOLDDE 0x004ce830 */
int d3_UpdateMineExplosions(void)
{
	unsigned char _mk_18 = 3;
	register int _dummy_reg_60 = 0;
	register int _dummy_reg_38 = 0;
	register int _dummy_reg_71 = 0;
	int count;
	int obj;
	float d;
	int dmg;
	int world;
	int dmg2;
	int n;
	int map;
	char* e;
	register int other;
	int i;
	int* q;
	float position[4];
	float direction[4];
	unsigned char color[4];

	world = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	count = count & 0;
	obj = (int) (gm_LookupWeaponSpec) (0x176);
	i = 0;
	do {
		int p0;
		p0 = ((D3_MINE_SLOT*) cut_combat_Globals.cut_BombThrowSlots)[i].o;
		if (p0 != 0) {
			++count;
			if (((*(unsigned char*) (((D3_MINE_SLOT*) cut_combat_Globals.cut_BombThrowSlots)[i].d + 0x2d)) & 0x20) !=
				0) {
				position[0] = -243.0f;
				position[1] = -90.0f;
				position[2] = 190.0f;
				*(int*) &position[3] = 0;
				direction[0] = -50.0f;
				direction[1] = 0.0f;
				direction[2] = 38.0f;
				*(int*) &direction[3] = 0;
				position[0] = *(float*) (p0 + 0x4c);
				color[2] = 0xc0;
				color[1] = 0xc0;
				color[0] = 0xc0;
				color[_mk_18] = 0x3f;
				position[1] = *(float*) (p0 + 0x50);
				position[2] = *(float*) (p0 + 0x54);
				d3_CreateSmokeEmitter(
					0,
					position,
					0x1e,
					15.0f,
					50.0f,
					100.0f,
					150.0f,
					140.0f,
					35.0f,
					direction,
					0x190,
					6,
					*(int*) color
				);
				d3_SpawnRockDebrisEffect(
					0,
					position,
					0x1e,
					5.0f,
					2.5f,
					1.0f,
					3.0f,
					-3.0f,
					4.0f,
					7.0f,
					8.0f,
					*(int*) color
				);
				d3_CreateExplosionEmitter(0, position, 0x1e, 70.0f, 50.0f, 20.0f, 60.0f, 0x3c);
				if (*(unsigned char*) (((D3_MINE_SLOT*) cut_combat_Globals.cut_BombThrowSlots)[i].x +
									   ((D3_MINE_SLOT*) cut_combat_Globals.cut_BombThrowSlots)[i].z *
										   *(int*) d3_CurrentFloor +
									   *(int*) (d3_CurrentFloor + 0x14)) != 0) {
					*(signed char*) (((D3_MINE_SLOT*) cut_combat_Globals.cut_BombThrowSlots)[i].x +
									 ((D3_MINE_SLOT*) cut_combat_Globals.cut_BombThrowSlots)[i].z *
										 *(int*) d3_CurrentFloor +
									 *(int*) (d3_CurrentFloor + 0x10)) -= 5;
					*(unsigned char*) (((D3_MINE_SLOT*) cut_combat_Globals.cut_BombThrowSlots)[i].x +
									   ((D3_MINE_SLOT*) cut_combat_Globals.cut_BombThrowSlots)[i].z *
										   *(int*) d3_CurrentFloor +
									   *(int*) (0x14 + d3_CurrentFloor)) = 0;
					d3_BuildFloorGeometry((int*) d3_CurrentFloor);
					d3_UpdateFloorLighting((char*) d3_CurrentFloor);
				}
				sb_PlayVoice((char*) cut_BombSampleBank, "Explosion_s", 1, 0x3f, 0x7f, 0, 0);
				q = (int*) hud_State.ch_ContextCharacters;
				do {
					e = (char*) *q;
					if (!!e) {
						other = *(int*) ((char*) *q + 0x184);
						e = (char*) *q;
						if (e[8] != 0) {
							d3_GridPointToWorld(
								(char*) world,
								((D3_MINE_SLOT*) cut_combat_Globals.cut_BombThrowSlots)[i].x,
								((D3_MINE_SLOT*) cut_combat_Globals.cut_BombThrowSlots)[i].z,
								position
							);
							position[0] -= *(float*) (*(int*) (other + 0x34) + 0x4c);
							position[1] -= *(float*) (*(int*) (other + 0x34) + 0x50);
							position[2] -= *(float*) (*(int*) (other + 0x34) + 0x54);
							if (0) {
							}
							d = sqrt(position[2] * position[2] + position[1] * position[1] + position[0] * position[0]);
							if (d < 100.0f) {
								dmg =
									((double) (cut_RandMod(
												   (unsigned char) ((char*) obj)[6] - (unsigned char) ((char*) obj)[5]
											   ) +
											   (unsigned char) ((char*) obj)[5]) *
									 (*(float*) (e + 0x1c) * 0.01));
								dmg2 = ((1.0 - d * 0.01f) * ((double) dmg));
								*(int*) (*(char**) q + 0x24) -= dmg2;
								if (*(int*) (*(char**) q + 0x16c) == (int) cut_CombatDefenderEntity) {
									d3_ScheduleActionTimer((char*) *q, dmg2, 1);
								}
								else {
									d3_ScheduleActionTimer((char*) *q, dmg2, 2);
								}
								if (!cut_HandleUnitDefeat(e)) {
									ch_QueuePlayAnimation((char*) other, "kampf/arm_greifen", 1);
								}
							}
						}
					}
					q++;
				} while ((int) q < (int) &hud_State.ch_ContextCharacters[32]);
				d3_DestroyObject((void*) ((D3_MINE_SLOT*) cut_combat_Globals.cut_BombThrowSlots)[i].o);
				((D3_MINE_SLOT*) cut_combat_Globals.cut_BombThrowSlots)[i].o = 0;
			}
		}
		i++;
	} while (i < 32);
	return count;
}

/* 0x4cf9f0 d3_GetObjectEntity */
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004ceb70 */
/* ADDRESS: GOLDDE 0x004ceb70 */
int d3_GetObjectEntity(char* param)
{
	int* ptr = (int*) (param + 0x200);
	return *ptr;
}
#else
/* ADDRESS: GOLDTL 0x004cf9f0 */
/* ADDRESS: GOLDDETL 0x004bced0 */
int d3_GetObjectEntity(char* p)
{
	return *(int*) (p + 0x204);
}
#endif

/* 0x4d4790 lives in this file because it calls d3_GetObjectEntity and keeps a value in edx across

/* 0x4cfa00..0x4d06d0 cut_combat_overlays */
#if defined(REBREW_GOLD)
#define D2_POPUP_WINDOW_VALUE_ADDRESS ((int) ((D2_WIN*) (&d2_FramePool.d2_Windows)) + 0x27c)
#define D2_POPUP_WINDOW_STRIDE 0x3c4
#define D2_POPUP_WINDOW_VALUE_TYPE short
#else
#define D2_POPUP_WINDOW_VALUE_ADDRESS ((int) ((D2_WIN*) (&d2_FramePool.d2_Windows)) + 0x28c)
#define D2_POPUP_WINDOW_STRIDE 0x3cc
#define D2_POPUP_WINDOW_VALUE_TYPE int
#endif
/* ADDRESS: GOLDDETL 0x004bcee0 */
/* ADDRESS: GOLDDE 0x004ceb80 */
void evt_WaitAndCancelScript(int id)
{
	int r;

	if (cut_SkipMode != 0) {
		return;
	}
	if (main_RunFrameLoop(0, 0x7d6c6) != 0) {
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || io_LastKeyCode != 0) {
				break;
			}
			if (evt_FindScriptById(id) == 0) {
				return;
			}
		} while (main_RunFrameLoop(0, 0x7d6c6) != 0);
	}
	r = evt_FindScriptById(id);
	if (r != 0) {
		evt_RequestScriptExit(r);
	}
	io_ClearInputState();
}

/* ADDRESS: GOLDDETL 0x004bcf60 */
/* ADDRESS: GOLDDE 0x004cec00 */
void d2_CloseAllEntityStatusPopups(void)
{
	int slot;
	int window;

	for (slot = (int) &cut_combat_Globals.d2_EntityStatusPopupWinIds;
		 slot < ((int) &cut_combat_Globals.d2_EntityStatusPopupWinIds + 0x80);
		 slot += 4) {
		window = *(int*) slot;
		if (window != -1) {
			d2_CloseWindow(window);
			*(int*) slot = -1;
		}
	}
}

/* ADDRESS: GOLDTL 0x004cfab0 */
/* ADDRESS: GOLDDETL 0x004bcf90 */
/* ADDRESS: GOLDDE 0x004cec30 */
void d2_OpenEntityStatusPopup(int owner, Ent21c_ovl* targetEntity)
{
	int rect[4];
	int w;
	int h;
	int x0;
	int y0;
	int slot;

	if (!d3_GetObjectScreenRect((void*) *(int*) (*(int*) ((int) targetEntity + 0x184) + 0x34), rect)) {
		return;
	}
	x0 = rect[0] - 0x10;
	y0 = rect[1] - 0x10;
	w = rect[2] - rect[0] + 0x20;
	if (w <= 0x6e) {
		w = 0x6e;
	}
	h = rect[3] - rect[1] + 0x20;
	for (slot = 0; slot < 0x20; slot++) {
		if (cut_combat_Globals.d2_EntityStatusPopupWinIds[slot] == -1) {
			int scaledValue;
			int rectValue;

			gm_FindOrCreateEntitySlot(owner, (char*) targetEntity);
			cut_combat_Globals.d2_EntityStatusPopupWinIds[slot] = d2_CreateWindow(x0, y0, w, h, 0x10);
			d2_AddElementToWindow(0, 0, 0x7b0, d2_CurrentWindowId);
			d2_AddElementToWindow(w - 0x18, 0, 0x7b1, d2_CurrentWindowId);
			*(D2_POPUP_WINDOW_VALUE_TYPE*) (D2_POPUP_WINDOW_VALUE_ADDRESS +
											d2_CurrentWindowId * D2_POPUP_WINDOW_STRIDE) = 0x54;
			d2_DrawSegmentedBar(4, 4, gm_GetScaledEntitySkill((char*) targetEntity, 3), 0x4df);
			scaledValue = (gm_GetEntityHealthRatio((char*) targetEntity) * 100.0);
			rectValue = d2_AddWindowValueGauge(0, 0xe, 0x40, 0, 0x64, 0x75, 0x442, d2_CurrentWindowId);
			d2_SetElementValue(rectValue, 0, 0x64, scaledValue);
			return;
		}
	}
}

/* ADDRESS: GOLDDETL 0x004bd0e0 */
/* ADDRESS: GOLDDE 0x004ced80 */
void d2_UpdateEntityOverlays(int context)
{
	Ent21c_ovl* entity;

	d2_CloseAllEntityStatusPopups();
	for (entity = (Ent21c_ovl*) cut_combat_Globals.gm_SmallEntityTable;
		 (int) entity < (int) ((Ent21c_ovl*) cut_combat_Globals.gm_SmallEntityTable + 32);
		 entity++) {
		if (entity->active != 0) {
			d2_OpenEntityStatusPopup(context, entity);
		}
	}
}

/* ADDRESS: GOLDDETL 0x004bd120 */
/* ADDRESS: GOLDDE 0x004cedc0 */
void d3_ScheduleActionTimer(char* owner, int duration, int arg)
{
	int i;

	for (i = 0; i < 16; i++) {
		if (((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].ticks == 0) {
			((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].ticks = (duration / (*(float*) (owner + 0x1c) * 0.01));
			((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].owner = owner;
			((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].speed = 64.0f;
			((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].arg = arg;
			return;
		}
	}
}

/* ADDRESS: GOLDTL 0x004cfca0 */
/* ADDRESS: GOLDDETL 0x004bd180 */
/* ADDRESS: GOLD 0x004cee20 */
/* ADDRESS: GOLDDE 0x004cee20 */
void d2_UpdateFloatingStatTexts(void)
{
	int r[4];
	char buf[64];
	int i;
	int px;
	int py;
	char* owner;

	for (i = 0; i < 16; i++) {
		if (((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].ticks == 0) {
			continue;
		}
		owner = ((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].owner;
		if (!d3_GetObjectScreenRect((void*) *(int*) (*(char**) (owner + 0x184) + 0x34), r)) {
			if (((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].handle != -1) {
				d2_SetSlotVisibility(((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].handle, 0);
			}
			return;
		}
		px = r[0] + 0x10;
		py = r[1] - 0x30;
		if (((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].handle == -1) {
			if (((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].arg == 1) {
				sprintf(buf, "%c-%i%c", 0x5c, ((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].ticks, 0x5d);
			}
			else if (((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].arg == 2) {
				sprintf(buf, "%c-%i%c", 0x5e, ((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].ticks, 0x5f);
			}
			else {
				sprintf(buf, "-%i", ((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].ticks);
			}
			((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].handle = d2_CreateShowTxtElement(
				px,
				((float) py + ((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].speed),
				buf
			);
		}
		else {
			d2_PositionControl(
				px,
				((float) py + ((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].speed),
				((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].handle
			);
		}
		if (((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].handle != -1) {
			d2_SetSlotVisibility(((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].handle, 1);
		}
		((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].speed =
			((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].speed - 0.5;
		if (((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].speed <= 0.0f) {
			d2_DestroyElement(((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].handle);
			((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].ticks = 0;
			((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].handle = -1;
			((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].owner = 0;
		}
	}
}

/* ADDRESS: GOLD 0x004cef80 */
/* ADDRESS: GOLDTL 0x004cfe00 */
/* ADDRESS: GOLDDETL 0x004bd2e0 */
/* ADDRESS: GOLDDE 0x004cef80 */
void d3_ResetActionTimers(void)
{
	int a;

	for (a = ((int) ((Timer14(*)[16])(&cut_combat_Globals.d3_ActionTimers)) + 0x4);
		 a < ((int) ((Timer14(*)[16])(&cut_combat_Globals.d3_ActionTimers)) + 0x144);
		 a += 0x14) {
		*(int*) (a + 4) = -1;
		*(int*) a = 0;
		*(int*) (a + 8) = 0;
	}
}

/* ADDRESS: GOLDDETL 0x004bd300 */
/* ADDRESS: GOLDDE 0x004cefa0 */
void d3_ClearActionTimers(void)
{
	int i;

	for (i = 0; i < 16; i++) {
		if (((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].handle != -1) {
			d2_DestroyElement(((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].handle);
		}
		((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].handle = -1;
		((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].ticks = 0;
		((Timer14*) cut_combat_Globals.d3_ActionTimers)[i].owner = 0;
	}
}

/* ADDRESS: GOLDTL 0x004cfe60 */
void d2_ShowCombatSlotStatus(int slotId, char* entity)
{
	char buf[0x100];
	CUT_ENTITY_SLOT* rec;
	char* gear;
	ENTITY_SLOT* opponent;
	int top;
	int sceneObj;
	int col;
	int row;
	int height;

	top = *(int*) (d3_ActiveScene + 0xb0);
	rec = gm_FindOrCreateEntitySlot(slotId, entity);
	gear = gm_GetEquippedCombatGear(entity);
	if (rec == 0) {
		return;
	}
	switch (rec->f_4) {
	case 1:
		io_FormatTextBuffer(buf, 0x1174, *(int*) (gear + 0x54), *(unsigned short*) entity);
		d2_ShowStatusBanner(buf);
		return;
	case 2:
		opponent = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(rec->f_10);
		sceneObj = *(int*) (opponent->character_instance.s32 + 0x34);
		if (d3sm_3D2SuperMap((float*) top, (float*) (sceneObj + 0x4c), &col, &row, (float*) &height)) {
			d3_SetObjectColorRgb((char*) sceneObj, 0xff, 0, 0);
		}
		{
			char* oppGear = gm_GetEquippedCombatGear((char*) opponent);
			io_FormatTextBuffer(
				buf,
				0x1177,
				*(int*) (gear + 0x54),
				*(unsigned short*) entity,
				*(int*) (oppGear + 0x54),
				opponent->entity_index.u16
			);
		}
		d2_ShowStatusBanner(buf);
		return;
	case 3:
		io_FormatTextBuffer(buf, 0x1175, *(int*) (gear + 0x54), *(unsigned short*) entity);
		d2_ShowStatusBanner(buf);
		return;
	case 4:
		io_FormatTextBuffer(buf, 0x117c, *(int*) (gear + 0x54), *(unsigned short*) entity);
		d2_ShowStatusBanner(buf);
		return;
	}
}

/* ADDRESS: GOLDTL 0x004cffe0 */
void d2_ShowCombatCommandForm(int unused, void* object)
{
	int info[4];
	int cx;
	int cy;

	if (d2_CombatCommandFormId != -1) {
		d2_DestroyForm(d2_CombatCommandFormId);
		d2_CombatCommandFormId = -1;
	}
	if (d3_GetObjectScreenRect((void*) *(int*) ((char*) *(int*) ((char*) object + 0x184) + 0x34), info) != 0) {
		cx = info[0] + 0x30;
		cy = info[1] - 0x1e;
		d2_CombatCommandFormId = d2_LoadForm(cx, cy, "Cutscenes\\combat_cmd");
	}
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004cefe0 */
/* ADDRESS: GOLDDE 0x004cefe0 */
void d2_DestroyHudForm(void)
{
	int h;
	h = d2_CombatCommandFormId;
	if (h != -1) {
		d2_DestroyForm(h);
		d2_CombatCommandFormId = -1;
	}
}
#else
/* ADDRESS: GOLDTL 0x004d0050 */
/* ADDRESS: GOLDDETL 0x004bd340 */
void d2_DestroyHudForm(void)
{
	if (*&d2_CombatCommandFormId != -1) {
		d2_DestroyForm(*&d2_CombatCommandFormId);
		*&d2_CombatCommandFormId = -1;
	}
}
#endif

/* Ages the effect timers of the 32 tracked records, then drives their
   proximity/visibility states against the current selection. */
/* ADDRESS: GOLDTL 0x004d0070 */
/* ADDRESS: GOLDDETL 0x004bd360 */
/* ADDRESS: GOLD 0x004cf000 */
/* ADDRESS: GOLDDE 0x004cf000 */
void cut_UpdateCombatEffects(void)
{
	V43a3f0 c;
	char** p;
	char** q;
	char* e;
	char* d;
	char* o;

	ENTITY_SLOT* g;
	char* s;
	unsigned int num;
	float v;
	float rot;
	float best;
	int found;
	int t;
	double dv;

	if (*(int*) ((char*) cut_ActivePlayerEntity + 4) == cut_CombatActive) {
		if ((unsigned int) gm_GameTicks % 350 == 0) {
			for (p = hud_State.ch_ContextCharacters; (int) p < (int) &hud_State.d3_DaylightCloudFactor; p++) {
				e = *p;
				if (e == 0) {
					continue;
				}

				if (*(unsigned char*) (e + 8) > 4 || *(unsigned char*) (e + 8) <= 0) {
					continue;
				}

				if (--*(unsigned char*) (e + 8) == 1) {
					*(unsigned char*) (e + 8) = 100;
					continue;
				}
				d = (char*) gm_LookupWeaponSpec(0x16e);
				t = (int) ((double) (cut_RandMod(((unsigned char) d[6] - (unsigned char) d[5])) +
									 (unsigned char) d[5]) *
						   *(float*) (e + 0x1c) * 0.01);
				cm_RequestFightPoisonDamage(*(int*) (e + 4), t, *(unsigned char*) (e + 8));
			}
		}
	}
	for (p = hud_State.ch_ContextCharacters; (int) p < (int) &hud_State.d3_DaylightCloudFactor; p++) {
		e = *p;
		if (e == 0) {
			continue;
		}
		s = gm_GetEquippedCombatGear(e);
		if (s != 0 && *(int*) s == 0x172) {
			t = 0;
			if (cut_ActivePlayerEntity != 0) {
				t = gm_GetEntityControlMask(*(unsigned short*) cut_ActivePlayerEntity, e);
			}
			if (t & 0x800) {
				*(unsigned int*) &c = 0;
				c.f1 = 0;
				c.r = 0x80;
				d3_SetSubtreeVisible((int) *(char**) (*(char**) (e + 0x184) + 0x34), 1);
				*(unsigned char*) (*(char**) (*(char**) (e + 0x184) + 0x34) + SCENE_TINT_OFF) &= ~SCENE_TINT_BIT;
				d3_ChangeObjectTransparency(
					*(char**) (*(char**) (e + 0x184) + 0x34),
					*(char**) (*(char**) (*(char**) (e + 0x184) + 0x34) + 0x1cc),
					c
				);
				*(unsigned char*) (*(char**) (*(char**) (e + 0x184) + 0x34) + SCENE_TINT_OFF) |= SCENE_TINT_BIT;
			}
			else {
				found = 0;
				best = 999999.0f;
				for (q = hud_State.ch_ContextCharacters; (int) q < (int) &hud_State.d3_DaylightCloudFactor; q++) {
					g = (ENTITY_SLOT*) *q;
					if (g == 0) {
						continue;
					}
					if (gm_EntitiesDifferByOwnerPtr(e, (char*) g) == 0) {
						continue;
					}
					if (g->health.c == 0) {
						continue;
					}
					v = gm_CalcEntityFlatDistance(e, *(char**) (*(char**) ((char*) g + 0x184) + 0x34));
					if (v < 100.0f) {
						found = 1;
						if (v < best) {
							best = v;
						}
					}
				}
				d3_SetSubtreeVisible((int) *(char**) (*(char**) (e + 0x184) + 0x34), found);
				if (found) {
					*(unsigned int*) &c = 0;
					c.f1 = 0;
					v = best * 0.01f;
					c.r = (unsigned char) (int) (255.0f - v * 255.0f);
					*(unsigned char*) (*(char**) (*(char**) (e + 0x184) + 0x34) + SCENE_TINT_OFF) &= ~SCENE_TINT_BIT;
					d3_ChangeObjectTransparency(
						*(char**) (*(char**) (e + 0x184) + 0x34),
						*(char**) (*(char**) (*(char**) (e + 0x184) + 0x34) + 0x1cc),
						c
					);
					*(unsigned char*) (*(char**) (*(char**) (e + 0x184) + 0x34) + SCENE_TINT_OFF) |= SCENE_TINT_BIT;
				}
			}
		}
		s = gm_FindEntitySlot(e);
		if (s != 0 && *(int*) (s + 4) == 2 && s[0x1d] != 0) {
			g = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(*(int*) (s + 0x10));
			if (g != 0) {
				if (CompareVector3WithinTolerance(
						(float*) (*(char**) (*(char**) (e + 0x184) + 0x34) + 0x4c),
						(float*) (*(char**) (*(char**) ((char*) g + 0x184) + 0x34) + 0x4c),
						10.0f
					) == 0) {
					v = d3_ComputeYawToTarget(
						*(char**) (*(char**) (e + 0x184) + 0x34),
						(float*) (*(char**) (*(char**) ((char*) g + 0x184) + 0x34) + 0x4c)
					);
					o = *(char**) (e + 0x184);
					s = (char*) *(int*) (o + 0x128);
					if (s == 0 || (s[9] != 0x2d && s[9] != 0x3a)) {
						if (0.08 < fabs(v)) {
							rot = v * 0.25;
							s = *(char**) (o + 0x34);
							d3_SetObjectEulerRotation(
								s,
								*(int*) (s + 0x84),
								rot + *(float*) (s + 0x88),
								*(int*) (s + 0x8c)
							);
						}
					}
				}
			}
		}
	}
	d2_UpdateFloatingStatTexts();
}

/* Draws the four direction arrows of the camera pad: each mode is 1 or 2
 * depending on whether the camera vector already sits at its limit. */
#if defined(REBREW_GOLD)
#define CAM(off) ((float*) (d3_ActiveCamera + (off)))
#define SAME(off) CompareVector3WithinTolerance(CAM(off), (float*) d3_ZeroVec4, 0.2f)
#define HALF_W ((*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) / 2)
#define HALF_H (d2_ViewportWidth / 2)

/* ADDRESS: GOLD 0x004cf370 */
/* ADDRESS: GOLDDE 0x004cf370 */
void d2_DrawCameraPanArrows(void)
{
	void* rec;
	int a;
	int b;
	int c;
	int d;
	int mode;

	a = 0;
	b = 0;
	c = 0;
	d = 0;
	rec = d2_GetResourceData(0x52c);
	mode = d2_CameraPanModeX;
	if (mode == -1) {
		a = 1;
		if (!SAME(0xfc)) {
			a = 2;
		}
	}
	else if (mode == 1) {
		b = 1;
		if (!SAME(0xe4)) {
			b = 2;
		}
	}
	else if (mode == 0) {
		if (!SAME(0xe4)) {
			b = 1;
		}
		if (!SAME(0xfc)) {
			a = 1;
		}
	}
	mode = d2_CameraPanModeY;
	if (mode == -1) {
		c = 1;
		if (!SAME(0xb4)) {
			c = 2;
		}
	}
	else if (mode == 1) {
		d = 1;
		if (!SAME(0xcc)) {
			d = 2;
		}
	}
	else if (mode == 0) {
		if (!SAME(0xb4)) {
			c = 1;
		}
		if (!SAME(0xcc)) {
			d = 1;
		}
	}
	d2_SetClipRect(0, 0, ((int*) d2_ScreenSurface)[1], ((int*) d2_ScreenSurface)[2]);
	if (c == 2) {
		d2_DrawSpriteFromSet(HALF_H - 0x14, (d2_UiCenterScale * 525.0f - 30.0f), d2_ScreenSurface, rec, 0);
	}
	else if (c == 1) {
		d2_DrawSpriteFromSet(HALF_H - 0x14, (d2_UiCenterScale * 525.0f - 30.0f), d2_ScreenSurface, rec, c);
	}
	if (b == 2) {
		d2_DrawSpriteFromSet(8, HALF_W + 0x14, d2_ScreenSurface, rec, b);
	}
	else if (b == 1) {
		d2_DrawSpriteFromSet(8, HALF_W + 0x14, d2_ScreenSurface, rec, 3);
	}
	if (a == 2) {
		d2_DrawSpriteFromSet(d2_ViewportWidth - 0x28, HALF_W + 0x14, d2_ScreenSurface, rec, 4);
	}
	else if (a == 1) {
		d2_DrawSpriteFromSet(d2_ViewportWidth - 0x28, HALF_W + 0x14, d2_ScreenSurface, rec, 5);
	}
	if (d == 2) {
		d2_DrawSpriteFromSet(HALF_H - 0x14, (d2_UiCenterScale * 75.0f), d2_ScreenSurface, rec, 6);
	}
	else if (d == 1) {
		d2_DrawSpriteFromSet(HALF_H - 0x14, (d2_UiCenterScale * 75.0f), d2_ScreenSurface, rec, 7);
	}
}
#else
/* ADDRESS: GOLDTL 0x004d03e0 */
/* ADDRESS: GOLDDETL 0x004bd6d0 */
void d2_DrawCameraPanArrows(void)
{
	int res;
	int left;
	int right;
	int up;
	int down;

	right = 0;
	left = 0;
	up = 0;
	down = 0;
	res = (int) d2_GetResourceData(0x52c);
	if (d3_CameraHorizontalIndex == -1) {
		right = 1;
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xfc), (float*) d3_ZeroVec4, 0.2f) == 0) {
			right = 2;
		}
	}
	else if (d3_CameraHorizontalIndex == 1) {
		left = 1;
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xe4), (float*) d3_ZeroVec4, 0.2f) == 0) {
			left = 2;
		}
	}
	else if (d3_CameraHorizontalIndex == 0) {
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xe4), (float*) d3_ZeroVec4, 0.2f) == 0) {
			left = 1;
		}
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xfc), (float*) d3_ZeroVec4, 0.2f) == 0) {
			right = 1;
		}
	}
	if (d3_CameraVerticalStep == -1) {
		up = 1;
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xb4), (float*) d3_ZeroVec4, 0.2f) == 0) {
			up = 2;
		}
	}
	else if (d3_CameraVerticalStep == 1) {
		down = 1;
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xcc), (float*) d3_ZeroVec4, 0.2f) == 0) {
			down = 2;
		}
	}
	else if (d3_CameraVerticalStep == 0) {
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xb4), (float*) d3_ZeroVec4, 0.2f) == 0) {
			up = 1;
		}
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xcc), (float*) d3_ZeroVec4, 0.2f) == 0) {
			down = 1;
		}
	}
	d2_SetClipRect(0, 0, *(int*) (d2_ScreenSurface + 4), *(int*) (d2_ScreenSurface + 8));
	if (up == 2) {
		d2_DrawSpriteFromSet(
			d2_ViewportWidth / 2 - 0x14,
			(525.0f * d2_UiCenterScale - 30.0f),
			d2_ScreenSurface,
			res,
			0
		);
	}
	else if (up == 1) {
		d2_DrawSpriteFromSet(
			d2_ViewportWidth / 2 - 0x14,
			(525.0f * d2_UiCenterScale - 30.0f),
			d2_ScreenSurface,
			res,
			1
		);
	}
	if (left == 2) {
		d2_DrawSpriteFromSet(
			8,
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) / 2 + 0x14,
			d2_ScreenSurface,
			res,
			2
		);
	}
	else if (left == 1) {
		d2_DrawSpriteFromSet(
			8,
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) / 2 + 0x14,
			d2_ScreenSurface,
			res,
			3
		);
	}
	if (right == 2) {
		d2_DrawSpriteFromSet(
			d2_ViewportWidth - 0x28,
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) / 2 + 0x14,
			d2_ScreenSurface,
			res,
			4
		);
	}
	else if (right == 1) {
		d2_DrawSpriteFromSet(
			d2_ViewportWidth - 0x28,
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) / 2 + 0x14,
			d2_ScreenSurface,
			res,
			5
		);
	}
	if (down == 2) {
		d2_DrawSpriteFromSet(d2_ViewportWidth / 2 - 0x14, (d2_UiCenterScale * 75.0f), d2_ScreenSurface, res, 6);
	}
	else if (down == 1) {
		d2_DrawSpriteFromSet(d2_ViewportWidth / 2 - 0x14, (d2_UiCenterScale * 75.0f), d2_ScreenSurface, res, 7);
	}
}
#endif

/* ADDRESS: GOLDTL 0x004d06d0 */
/* ADDRESS: GOLDDETL 0x004bd9c0 */
/* ADDRESS: GOLDDE 0x004cf670 */
void cut_UpdateCombatHoverTarget(void)
{
	float buf[4];
	char* obj;
	int* rec;
	int* meta;
	unsigned int sceneObj;
	int i;
	int count;
	int x;
	int y;
	int kind;
	int same;
	unsigned short code;

	sceneObj = *(unsigned int*) (*&d3_ActiveScene + 0xb0);
	code = 0x23;
	i = 0;
	*(int*) &d2_HoveredSceneObject = 0;
	d2_CursorStateId = 0;
	if (*&io_MouseTable.io_ActiveCursorX > 0 && *&io_MouseTable.io_ActiveCursorX < d2_ViewportWidth &&
		*&(*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)) > 0 &&
		*&(*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)) <
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) &&
		d2_CurrentElementId == -1) {
		*(int*) &d2_HoveredSceneObject = (int) d3_FindSceneObjectAtScreenPoint(
			*&io_MouseTable.io_ActiveCursorX,
			*&(*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)),
			0x40,
			1
		);
		if (*(int*) &d2_HoveredSceneObject == 0 && *(int*) ((int) &cut_CombatSelectedUnitCount) != 0) {
			/* NOLINTBEGIN(misc-redundant-expression): Native comparison preserves the measured match. */
			if ((d3sm_RaycastScreenPoint(
					 sceneObj,
					 *&io_MouseTable.io_ActiveCursorX + 0x1a,
					 *&(*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)) + 0x1a,
					 &x,
					 &y
				 ) &
				 0xff) != 0xffffffff) {
				/* NOLINTEND(misc-redundant-expression) */
				d3_GridPointToWorld((char*) sceneObj, x, y, buf);
				buf[1] += 10.0f;
				d2_CursorStateId = 0;
			}
		}
		else {
			same = *(int*) ((int) &cut_CombatMoveMarkerObject);
			if (same != 0) {
				d3_SetObjectVisible((char*) same, 0);
			}
		}
	}
	if (*(int*) &d2_HoveredSceneObject == 0) {
		*(int*) ((int) &cut_HoveredCombatObject) = 0;
		*(int*) &sv_HoveredCharacter = 0;
		return;
	}
	count = 0;
	for (rec = (int*) &hud_State.ch_ContextCharacters; (int) rec < (int) &hud_State.ch_ContextCharacters[31]; rec++) {
		i = *rec;
		if (i != 0 && *(char*) (i + 0x188) != 0) {
			if ((gm_GetEntityControlMask(*cut_ActivePlayerEntity, (char*) i) & 0x800) != 0 &&
				(*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x36)) == 0) {
				kind = 0;
				meta = (int*) gm_GetEquippedCombatGear((char*) i);
				if (meta != 0) {
					if (*meta == 0x160) {
						code = 0x18;
					}
					else if (*meta == 0x174) {
						code = 0x19;
					}
					else if (*meta == 0x16e) {
						code = 0x1e;
					}
					else if (*meta == 0x154) {
						code = 0x1a;
					}
					else if (*meta == 0x158) {
						code = 0x1f;
					}
					else if (*meta == 0x15e) {
						code = 0x21;
					}
					else if (*meta == 0x156) {
						code = 0x23;
					}
					else if (*meta == 0x176) {
						code = 0x25;
					}
				}
				count += 1;
			}
		}
	}
	if (count > 1) {
		code = 0x23;
	}
	if (*(int*) &d2_HoveredSceneObject == 0 || d2_CurrentElementId != -1) {
		d2_CursorStateId = 0;
		return;
	}
	obj = (char*) *(int*) &d2_HoveredSceneObject;
	if (strcmp(obj, "sp_ESCAPE") == 0 && count != 0) {
		d2_CursorStateId = 0x1c;
	}
	else if (strncmp((char*) *(int*) &d2_HoveredSceneObject, "sp_CONQUER", 10) == 0 && count != 0) {
		d2_CursorStateId = 0x1b;
	}
	else if (strncmp((char*) *(int*) &d2_HoveredSceneObject, "WARE", 4) == 0 && count != 0) {
		d2_CursorStateId = 0xe;
	}
	else if (((SCENE_OBJECT_VIEW*) *(int*) &d2_HoveredSceneObject)->scene_kind == 2 && count != 0) {
		if ((gm_GetEntityControlMask(
				 *cut_ActivePlayerEntity,
				 (char*) *(int*) (*(int*) &d2_HoveredSceneObject + SCENE_ENTITY_OFF)
			 ) &
			 0x800) == 0 ||
			(*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x36)) != 0) {
			d2_CursorStateId = code;
		}
	}
	else {
		d2_CursorStateId = 0;
	}
	sceneObj = *(unsigned int*) &d2_HoveredSceneObject;
	*(int*) ((int) &cut_HoveredCombatObject) = sceneObj;
}
#undef D2_POPUP_WINDOW_VALUE_ADDRESS
#undef D2_POPUP_WINDOW_STRIDE
#undef D2_POPUP_WINDOW_VALUE_TYPE
#undef CAM
#undef SAME
#undef HALF_W
#undef HALF_H

/* 0x4d0a20..0x4d1d20 cut_combat_hud */
/* --- d2_UpdateCombatUnitHud.c --- */
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004cf9c0 */
/* ADDRESS: GOLDDE 0x004cf9c0 */
void d2_UpdateCombatUnitHud(void)
{
	char buf[0x100];
	GUI_ENTRY* q;
	int* r;
	int val;
	int saved;
	char* item;
	int i;

	if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
		q = (GUI_ENTRY*) (((int) ((GUI_ENTRY(*)[6])(&cut_combat_Globals.d2_CombatUnitCards)) + 0xc0) - 0xc0);
		do {
			if (q->win != -1 && d2_CurrentElementId == q->icon) {
				if ((d2_GuiElementTable[q->icon].f28) != 0) {
					*(char*) ((int) q->unit + 0x188) = 1;
				}
				else {
					*(char*) ((int) q->unit + 0x188) = 0;
				}
			}
			q++;
		} while ((int) q < ((int) ((GUI_ENTRY(*)[6])(&cut_combat_Globals.d2_CombatUnitCards)) + 0xc0));
	}
	ResetDisplayCounters();
	cut_CombatSelectedUnitCount = 0;
	for (i = 0; i < 6; i++) {
		if (((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].win != -1) {
			if (*(int*) (*(int*) (*(int*) (((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].unit + 0x184) +
								  0x34) +
						 0x218) == 1) {
				d2_SetSlotVisibility(
					(
						(int*) d2_GoldWindowElementIdView
					)[((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].win * (0x3c4 / 4)],
					0
				);
				d2_SetSlotVisibility(
					(
						(int*) d2_GoldWindowElementIdView
					)[((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].frame * (0x3c4 / 4)],
					0
				);
			}
			else {
				if (*(char*) ((int) ((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].unit + 0x188) != 0) {
					d2_AddDisplayCounter(
						*(int*) (((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].unit + 0x18c),
						1
					);
					d2_SetElementValue(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].icon, 1);
					cut_CombatSelectedUnitCount += 1;
				}
				else {
					d2_SetElementValue(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].icon, 0);
				}
				io_FormatTextBuffer(
					buf,
					(int) "%1N1 %i%",
					*(unsigned short*) ((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].unit,
					(int) (gm_GetEntityHealthRatio(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].unit) *
						   100.0)
				);
				d2_SetLabelText(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].text, buf);
				r = gm_GetUnitWeaponSpec(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].unit);
				if (r != 0 && *r != 0) {
					if (((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].name != -1) {
						val = (d2_GuiElementTable[((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].name].f08);
						if (val != *r + 0xdf) {
							saved = ((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].name;
							if (saved != -1) {
								d2_DestroyElement(saved);
							}
							goto relabel;
						}
						goto have_label;
					}
				relabel:
					d2_CurrentWindowId = ((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].win;
					((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].name =
						d2_AddElementToWindow(0x54, 0xf, *r + 0xdf, d2_CurrentWindowId);
					d2_SetElementScale(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].name, -2);
				have_label:
					if (((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].label != -1) {
						val = r[0x16];
						if (val == 1 || val == 2) {
							item =
								gm_FindEntityActiveItem(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].unit);
							if (item != 0) {
								sprintf(buf, "%i", *(int*) (item + 0x20));
								d2_SetLabelText(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].label, buf);
							}
							else {
								saved = ((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].label;
								if (saved != -1) {
									d2_SetLabelText(saved, "");
								}
							}
						}
						else {
							saved = ((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].label;
							if (saved != -1) {
								d2_SetLabelText(saved, "");
							}
						}
					}
				}
			}
		}
	}
}
#else
/* ADDRESS: GOLDTL 0x004d0a20 */
/* ADDRESS: GOLDDETL 0x004bdd10 */
void d2_UpdateCombatUnitHud(void)
{
	char buf[0x100];
	GUI_ENTRY* q;
	int* r;
	int val;
	int saved;
	char* item;
	int i;

	if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
		q = ((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards);
		do {
			if (q->win != -1 && d2_CurrentElementId == q->icon) {
				if (((D2_CONTROL_VIEW*) d2_GuiElementTable)[q->icon].value_038 != 0) {
					*(char*) ((int) q->unit + 0x188) = 1;
				}
				else {
					*(char*) ((int) q->unit + 0x188) = 0;
				}
			}
			q++;
		} while ((int) q < (int) (((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards) + 6));
	}
	ResetDisplayCounters();
	cut_CombatSelectedUnitCount = 0;
	for (i = 0; i < 6; i++) {
		if (((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].win != -1) {
			if (*(int*) (*(int*) (*(int*) (((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].unit + 0x184) +
								  0x34) +
						 0x218) == 1) {
				d2_SetSlotVisibility(
					((int*) ((char*) d2_FramePool.d2_Windows +
							 0x27c))[((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].win * 243],
					0
				);
				d2_SetSlotVisibility(
					((int*) ((char*) d2_FramePool.d2_Windows +
							 0x27c))[((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].frame * 243],
					0
				);
			}
			else {
				if (((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].unit[0x188] != 0) {
					d2_AddDisplayCounter(
						*(int*) (((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].unit + 0x18c),
						1
					);
					d2_SetElementValue(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].icon, 1);
					cut_CombatSelectedUnitCount += 1;
				}
				else {
					d2_SetElementValue(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].icon, 0);
				}
				io_FormatTextBuffer(
					buf,
					(int) "%1N1 %i%",
					*(unsigned short*) ((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].unit,
					(int) (gm_GetEntityHealthRatio(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].unit) *
						   100.0)
				);
				d2_SetLabelText(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].text, buf);
				r = gm_GetUnitWeaponSpec(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].unit);
				if (r != 0 && *r != 0) {
					if (((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].name != -1) {
						val = ((D2_CONTROL_VIEW*)
								   d2_GuiElementTable)[((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].name]
								  .value_008;
						if (val != *r + 0xdf) {
							saved = ((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].name;
							if (saved != -1) {
								d2_DestroyElement(saved);
							}
							goto relabel;
						}
						goto have_label;
					}
				relabel:
					d2_CurrentWindowId = ((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].win;
					((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].name =
						d2_AddElementToWindow(0x54, 0xf, *r + 0xdf, d2_CurrentWindowId);
					d2_SetElementScale(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].name, -2);
				have_label:
					if (((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].label != -1) {
						val = r[0x16];
						if (val == 1 || val == 2) {
							item =
								gm_FindEntityActiveItem(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].unit);
							if (item != 0) {
								sprintf(buf, "%i", *(int*) (item + 0x20));
								d2_SetLabelText(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].label, buf);
							}
							else {
								saved = ((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].label;
								if (saved != -1) {
									d2_SetLabelText(saved, "");
								}
							}
						}
						else {
							saved = ((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].label;
							if (saved != -1) {
								d2_SetLabelText(saved, "");
							}
						}
					}
				}
			}
		}
	}
}
#endif

/* --- d2_InitCombatUnitCards.c --- */
/* ADDRESS: GOLDDETL 0x004bdf60 */
/* ADDRESS: GOLDDE 0x004cfc10 */
void d2_InitCombatUnitCards(void)
{
	char* unit;
	char** name;
	float length;
	int i;
	int k;

	for (i = 0; i < 6; i++) {
		((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].win = -1;
		((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].icon = -1;
		((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].unused0c = -1;
		((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].text = -1;
		((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].label = -1;
		((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].name = -1;
	}
	k = 0;
	for (i = 0; i < 0x1f; i++) {
		if (k >= 6) {
			break;
		}
		unit = hud_State.ch_ContextCharacters[i];
		if (unit != 0 && (gm_GetEntityControlMask(((Game*) cut_ActivePlayerEntity)->id, unit) & 0x800) != 0) {
			((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].frame =
				d2_CreateElement(k * 0x80 + 0x18, 0xf, 0x5da);
			((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].win =
				d2_CreateWindow(k * 0x80, 0, 0x80, 0x4b, 0x110);
			name = (char**) gm_GetEquippedCombatGear(unit);
			if (name != 0 && *name != 0) {
				((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].name =
					d2_AddElementToWindow(0x54, 0xf, (int) (*name + 0xdf), d2_CurrentWindowId);
				d2_SetElementScale(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].name, -2);
				((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].label =
					d2_ShowTxt(0x54, 0x26, "", d2_CurrentWindowId);
				((D2_CONTROL_TL*) d2_GuiElementTable)[((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].label]
					.font = 0x54;
				((D2_CONTROL_TL*) d2_GuiElementTable)[((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].label]
					.width = 0x18;
				((D2_CONTROL_TL*) d2_GuiElementTable)[((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].label]
					.value_06c = 1;
			}
			((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].unit = unit;
			D2_WIN_F1(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].win) = 0;
			D2_WIN_F2(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].win) = 0x54;
			((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].icon =
				d2_AddElementToWindow(0x28, 0x11, *(int*) (unit + 0x18c), d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_GuiElementTable)[((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].icon]
				.value_058 = 1;
			((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].text = d2_ShowTxt(0, 0, "", d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_GuiElementTable)[((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].text].font =
				0x54;
			((D2_CONTROL_TL*) d2_GuiElementTable)[((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].text].width =
				0x80;
			((D2_CONTROL_TL*) d2_GuiElementTable)[((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[k].text]
				.value_06c = 1;
			length = (gm_GetScaledEntitySkill(unit, 3));
			d2_DrawSegmentedBar(0x24, 0x41, length, 0x4df);
			k++;
		}
	}
	d2_UpdateCombatUnitHud();
}

/* --- d2_ClearCombatHudSlots.c --- */
/* ADDRESS: GOLD 0x004cfe70 */
/* ADDRESS: GOLDTL 0x004d0ec0 */
/* ADDRESS: GOLDDETL 0x004be1b0 */
/* ADDRESS: GOLDDE 0x004cfe70 */
void d2_ClearCombatHudSlots(void)
{
	int i;

	for (i = 0; i < 6; ++i) {
		if (((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].win != -1) {
			d2_CloseWindow(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].win);
			((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].win = -1;
			d2_DestroyElement(((GUI_ENTRY*) cut_combat_Globals.d2_CombatUnitCards)[i].frame);
		}
	}
}

/* --- d2_SelectClickedCombatWorker.c --- */

/* ADDRESS: GOLD 0x004cfeb0 */
/* ADDRESS: GOLDTL 0x004d0f00 */
/* ADDRESS: GOLDDETL 0x004be1f0 */
/* ADDRESS: GOLDDE 0x004cfeb0 */
void d2_SelectClickedCombatWorker(void)
{
	unsigned short* me;
	char* e;
	char* x;
	char* t;
	int i;

	me = cut_ActivePlayerEntity;
	sv_ClickedObjekt = 0;
	for (i = 0; i < 32; i++) {
		e = hud_State.ch_ContextCharacters[i];
		if (e != 0 && e[0x188] != 0 && (gm_GetEntityControlMask(*me, e) & 0x800) != 0 && *(int*) (e + 0x184) != 0 &&
			e[8] != 0) {
			break;
		}
	}
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc)) == 0 || d2_CurrentElementId != -1) {
		return;
	}
	x = d2_HoveredSceneObject;
	if (x != 0 && ((SCENE_OBJECT_VIEW*) x)->scene_kind == 2) {
		t = *(char**) (x + SCENE_ENTITY_OFF);
		if ((gm_GetEntityControlMask(*me, t) & 0x800) != 0 &&
			(*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x36)) == 0 &&
			(e == 0 || gm_EntitiesDifferByOwnerPtr(e, t) == 0)) {
			cut_ClearStatusOverlaySlots();
			t[0x188] = 1;
			if (*(int*) (t + 0x16c) == (*(int*) &cut_CombatDefenderEntity)) {
				d3snd_QueueSound(
					*(unsigned short*) t,
					cut_AttackerClickSampleBank,
					"_ARBEITER_KOMMENTARE_KLICK",
					-1,
					0
				);
			}
			else {
				d3snd_QueueSound(
					*(unsigned short*) t,
					cut_DefenderClickSampleBank,
					"_ARBEITER_KOMMENTARE_KLICK",
					-1,
					0
				);
			}
			x = d2_HoveredSceneObject;
		}
	}
	sv_ClickedObjekt = (int) x;
}

/* --- cut_AssignTargetOrder.c --- */
/* ADDRESS: GOLDTL 0x004d1020 */
/* ADDRESS: GOLDDETL 0x004be310 */
/* ADDRESS: GOLD 0x004cffd0 */
/* ADDRESS: GOLDDE 0x004cffd0 */
int cut_AssignTargetOrder(char* context, char* e, char* obj, int col, int row)
{
	Msg2c m;
	int kind;
	WEAPON_SPEC* x;
	char* map;
	char* node;
	char* rec;
	int v;
	float height;

	kind = *(int*) (d3_ActiveScene + 0xb0);
	if (e == 0) {
		goto fail;
	}
	x = (WEAPON_SPEC*) gm_GetEquippedCombatGear(e);
	if (obj == 0) {
		goto fail;
	}
	map = *(char**) (obj + 0x184);
	node = *(char**) (map + 0x34);
	if (node == 0) {
		goto fail;
	}
	if (d3sm_3D2SuperMap((float*) kind, (float*) (node + 0x4c), &col, &row, &height) == 0) {
		goto fail;
	}
	rec = (char*) gm_FindOrCreateEntitySlot((int) context, e);
	if (rec == 0) {
		goto fail;
	}
	*(unsigned char*) (rec + 0x1c) = 0;
	*(unsigned char*) (rec + 0xc) = 0;
	memcpy(&m, rec, 0x2c);
	if (x == 0) {
		goto plain;
	}
	v = x->f_0;
	if (v == 0x154 || v == 0x156 || v == 0x158 || v == 0x16e || v == 0x172 || v == 0) {
	plain:
		m.f0 = *(int*) (e + 4);
		m.f10 = *(int*) (obj + 4);
		m.f4 = 2;
	}
	else if (v == 0x15e || v == 0x160) {
		rec = gm_FindEntityActiveItem(e);
		if (rec != 0 && *(int*) (rec + 0x20) <= 0) {
			d2_ShowStatusBanner(txt_TextTable.txt_TextEntries[4537]);
			return -1;
		}
		m.f0 = *(int*) (e + 4);
		m.f10 = *(int*) (obj + 4);
		m.f14 = col;
		m.f18 = row;
		m.f4 = 2;
	}
	else if (v == 0x174) {
		rec = gm_FindEntityActiveItem(e);
		if (rec != 0 && *(int*) (rec + 0x20) <= 0) {
			d2_ShowStatusBanner(txt_TextTable.txt_TextEntries[4538]);
		fail:
			return -1;
		}
		m.f0 = *(int*) (e + 4);
		m.f10 = 0;
		m.f14 = col;
		m.f18 = row;
		m.f4 = 2;
	}
	else if (v == 0x176) { /* x */
		rec = gm_FindEntityActiveItem(e);
		if (rec != 0 && *(int*) (rec + 0x20) <= 0) {
			d2_ShowStatusBanner(txt_TextTable.txt_TextEntries[4539]);
			return -1;
		}
		m.f0 = *(int*) (e + 4);
		m.f10 = 0;
		m.f14 = col;
		m.f18 = row;
		m.f4 = 2;
	}
	if (*(unsigned char*) (e + 0x1c4) == 1 || *(unsigned char*) (e + 0x1c4) == 2 ||
		*(unsigned char*) (e + 0x1c4) == 3) {
		m.f1c = 1;
	}
	return cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), &m);
}

/* --- gm_IssueEscapeOrder.c --- */
/* ADDRESS: GOLDDETL 0x004be540 */
/* ADDRESS: GOLDDE 0x004d0200 */
int gm_IssueEscapeOrder(char* rec, char* e, char* obj)
{
	float v[4];
	ent2c l;
	ent2c* r;
	int h;
	int x;
	int y;
	int z;

	h = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	if (obj == 0 || e == 0 || rec == 0) {
		return -1;
	}
	d3_TransformPoint(obj, obj + 0x4c, v);
	if (d3sm_3D2SuperMap((float*) h, v, &x, &y, (float*) &z) == 0) {
		return -1;
	}
	r = (ent2c*) gm_FindOrCreateEntitySlot((int) rec, e);
	if (r == 0) {
		return -1;
	}
	r->fc = 0;
	l = *r;
	l.id = *(int*) (e + 4);
	l.f4 = 3;
	*(int*) l.name = x;
	*(int*) (l.name + 4) = y;
	return cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &l);
}

/* --- cut_AssignConquerTarget.c --- */
/* ADDRESS: GOLDDETL 0x004be610 */
/* ADDRESS: GOLDDE 0x004d02d0 */
int cut_AssignConquerTarget(char* rec, char* e, char* obj)
{
	float v[4];
	ent2c* r;
	int h;
	int a;
	int b;
	int c;

	h = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	gm_GetEquippedCombatGear(e);
	d3_TransformPoint(obj, obj + 0x4c, v);
	if (d3sm_3D2SuperMap((float*) h, v, &c, &a, (float*) &b) == 0) {
		return 0;
	}
	r = (ent2c*) gm_FindOrCreateEntitySlot((int) rec, e);
	r->fc = 0;
	strcpy(r->name, obj);
	r->id = *(int*) (e + 4);
	r->f4 = 4;
	r->f20 = c;
	r->f24 = a;
	return 1;
}

/* --- he_QueueTradeWareCommand.c --- */
/* ADDRESS: GOLDDETL 0x004be6c0 */
/* ADDRESS: GOLDDE 0x004d0380 */
int he_QueueTradeWareCommand(char* rec, char* e, char* obj)
{
	float v[4];
	ent2c l;
	ent2c* r;
	int h;
	int a;
	int b;
	int c;

	h = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	gm_GetEquippedCombatGear(e);
	d3_TransformPoint(obj, obj + 0x4c, v);
	if (d3sm_3D2SuperMap((float*) h, v, &c, &a, (float*) &b) == 0 || *(int*) (e + 0x1ac) != 0) {
		return -1;
	}
	r = (ent2c*) gm_FindOrCreateEntitySlot((int) rec, e);
	r->fc = 0;
	l = *r;
	l.id = *(int*) (e + 4);
	l.f4 = 6;
	strcpy(l.name, obj);
	*(char*) &l.f20 = c;
	*((char*) &l.f20 + 1) = a;
	return cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &l);
}

/* --- cut_AssignGuardOrder.c --- */
/* ADDRESS: GOLDDETL 0x004be7a0 */
/* ADDRESS: GOLDDE 0x004d0460 */
int cut_AssignGuardOrder(char* rec, char* e)
{
	int a;
	int b;
	ent2c l;
	ent2c* r;
	int c;
	int h;

	h = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	if (d3sm_3D2SuperMap(
			(float*) h,
			(float*) (*(char**) (((ENTITY_SLOT*) e)->character_instance.p + 0x34) + 0x4c),
			&c,
			&a,
			(float*) &b
		) != 0 &&
		gm_FindBestBalancedTile(e, c, a, 8, (unsigned int*) &c, (unsigned int*) &a) != 0) {
		r = (ent2c*) gm_FindOrCreateEntitySlot((int) rec, e);
		r->fc = 0;
		l = *r;
		l.id = ((ENTITY_SLOT*) e)->entity_id.s32;
		l.f4 = 7;
		*(int*) l.name = c;
		*(int*) (l.name + 4) = a;
		return cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &l);
	}
	return -1;
}

/* --- cut_SendExitSlotCommand.c --- */
/* ADDRESS: GOLDDETL 0x004be860 */
/* ADDRESS: GOLDDE 0x004d0520 */
void cut_SendExitSlotCommand(char* ctx, char* entity)
{
	CUT_ENTITY_SLOT_MSG* s;
	CUT_ENTITY_SLOT_MSG r;

	s = (CUT_ENTITY_SLOT_MSG*) gm_FindOrCreateEntitySlot((int) ctx, entity);
	s->flag = 0;
	r = *s;
	r.a = ((ENTITY_SLOT*) entity)->entity_id.s32;
	r.b = 8;
	cm_SendUpdateCutsceneEntitySlot(*(int*) (ctx + 0x10), &r);
}

/* --- cut_DispatchTacticalOrder.c --- */

/* ADDRESS: GOLDTL 0x004d15c0 */
/* ADDRESS: GOLDDETL 0x004be8b0 */
/* ADDRESS: GOLDDE 0x004d0570 */
char cut_DispatchTacticalOrder(char* context, char* targetEntity)
{
	TACTICAL_SLOT_PKT slot_update;
	TACTICAL_SLOT_PKT* entity_slot;
	int clicked_grid_x;
	int clicked_grid_y;
	int clicked_entity_or_map;
	char order_dispatched;

	order_dispatched = 0;
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc))) {
		if (sv_ClickedObjekt) {
			if (((D3_OBJECT*) sv_ClickedObjekt)->scene_kind == 2) {
				clicked_entity_or_map = *(int*) ((char*) sv_ClickedObjekt + SCENE_ENTITY_OFF);
				if (gm_EntitiesDifferByOwnerPtr(targetEntity, (char*) clicked_entity_or_map) != 0 ||
					(*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x36)) != 0) {
					if (cut_AssignTargetOrder(context, targetEntity, (char*) clicked_entity_or_map, 0, 0) != -1) {
						order_dispatched = 1;
						goto end;
					}
				}
			}
			else {
				if (strcmp((char*) sv_ClickedObjekt, "sp_ESCAPE") == 0) {
					gm_IssueEscapeOrder(context, targetEntity, (char*) sv_ClickedObjekt);
					order_dispatched = 1;
					goto end;
				}
				if (strncmp((char*) sv_ClickedObjekt, "sp_CONQUER", 10) == 0) {
					cut_AssignConquerTarget(context, targetEntity, (char*) sv_ClickedObjekt);
					order_dispatched = 1;
					goto end;
				}
				if (strncmp((char*) sv_ClickedObjekt, "WARE", 4) == 0) {
					he_QueueTradeWareCommand(context, targetEntity, (char*) sv_ClickedObjekt);
					order_dispatched = 1;
					goto end;
				}
			}
		}
		else {
			clicked_entity_or_map = *(int*) (d3_ActiveScene + 0xb0);
			if (d3sm_RaycastScreenPoint(
					clicked_entity_or_map,
					io_MouseTable.io_ActiveCursorX + 0x1a,
					(*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)) + 0x1a,
					&clicked_grid_x,
					&clicked_grid_y
				) != 0) {
				entity_slot = (TACTICAL_SLOT_PKT*) gm_FindOrCreateEntitySlot((int) context, targetEntity);
				entity_slot->fc = 0;
				slot_update = *entity_slot;
				slot_update.id = *(int*) (targetEntity + 4);
				slot_update.f4 = 1;
				slot_update.f10 = clicked_grid_x;
				slot_update.f14 = clicked_grid_y;
				cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), &slot_update);
				order_dispatched = 1;
				goto end;
			}
			d2_ShowStatusBanner(txt_TextTable.txt_TextEntries[4540]);
		}
	}
end:
	return order_dispatched;
}

/* --- cut_UpdateCombatSelectionBox.c --- */

/* ADDRESS: GOLDTL 0x004d1790 */
/* ADDRESS: GOLDDETL 0x004bea80 */
/* ADDRESS: GOLDDE 0x004d0740 */
void cut_UpdateCombatSelectionBox(int context)
{
	char** q;
	char* o;

	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x14)) == 0) {
		if (hud_State.d3_SelectionBoxActive != 0) {
			d3_ClearSelectionBox();
		}
	}
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x14)) != 0 &&
		(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x24)) == 0) {
		if (hud_State.d3_SelectionBoxActive == 0 && CursorOsBypass != 0 && d2_CurrentElementId == -1) {
			cut_ClearStatusOverlaySlots();
			d3_BeginSelectionBox();
		}
	}
	else {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc)) != 0) {
			for (q = hud_State.ch_ContextCharacters; (int) q < (int) &hud_State.d3_DaylightCloudFactor; q++) {
				o = *q;
				if (o == 0) {
					continue;
				}
				if (o[0x188] == 0) {
					continue;
				}
				if ((gm_GetEntityControlMask(*cut_ActivePlayerEntity, o) & 0x800) == 0) {
					continue;
				}
				if (*(int*) (o + 0x184) == 0) {
					continue;
				}
				if (o[8] == 0) {
					continue;
				}
				if (!cut_DispatchTacticalOrder((char*) context, o)) {
					continue;
				}
				if (cut_ActivePlayerEntity == cut_CombatDefenderEntity) {
					d3snd_PlaySoundEffect(
						*(unsigned short*) o,
						cut_AttackerOrderSampleBank,
						(int) "_K_C2C_BEFEHL_ERHALTEN",
						-1
					);
				}
				else {
					d3snd_PlaySoundEffect(
						*(unsigned short*) o,
						cut_DefenderOrderSampleBank,
						(int) "_K_C2C_BEFEHL_ERHALTEN",
						-1
					);
				}
				o[0x188] = 0;
			}
		}
	}
	{
		char** qq;
		char* ee;
		char* bb;
		char* pp;
		unsigned char mm;

		mm = SCENE_TINT_BIT;
		for (qq = hud_State.ch_ContextCharacters; (int) qq < (int) &hud_State.d3_DaylightCloudFactor; qq++) {
			ee = *qq;
			if (ee == 0) {
				continue;
			}
			bb = (char*) *(int*) (ee + 0x184);
			if (bb[0x8c] & 0x40) {
				continue;
			}
			if (ee[0x188] != 0) {
				pp = (char*) *(int*) (bb + 0x34);
				if ((mm & *(unsigned char*) (pp + SCENE_TINT_OFF)) == 0) {
					d3_SetObjectGreyTint((int) pp, 1);
				}
			}
			else {
				pp = (char*) *(int*) (bb + 0x34);
				if ((*(unsigned char*) (pp + SCENE_TINT_OFF) & mm) == mm) {
					d3_SetObjectGreyTint((int) pp, 0);
				}
			}
		}
	}
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
		cut_ClearStatusOverlaySlots();
	}
}

/* --- cut_ClearStatusOverlaySlots.c --- */

/* ADDRESS: GOLD 0x004d08c0 */
/* ADDRESS: GOLDTL 0x004d1910 */
/* ADDRESS: GOLDDETL 0x004bec00 */
/* ADDRESS: GOLDDE 0x004d08c0 */
void cut_ClearStatusOverlaySlots(void)
{
	int i;

	for (i = 0; i < 32; i++) {
		if (((struct CUT_STATUS_SLOT*) ((char*) cut_combat_Globals.gm_SmallEntityTable + 0x180))[i].flag != 0) {
			((struct CUT_STATUS_SLOT*) ((char*) cut_combat_Globals.gm_SmallEntityTable + 0x180))[i].flag = 0;
		}
		if (((struct CUT_STATUS_SLOT*) ((char*) cut_combat_Globals.gm_SmallEntityTable + 0x180))[i].obj != 0 &&
			(*(unsigned char*) (*(char**) (((struct CUT_STATUS_SLOT*) ((char*) cut_combat_Globals.gm_SmallEntityTable +
																	   0x180))[i]
											   .obj +
										   0x34) +
								SCENE_TINT_OFF) &
			 SCENE_TINT_BIT) == SCENE_TINT_BIT) {
			d3_SetObjectColorRgb(
				*(char**) (((struct CUT_STATUS_SLOT*) ((char*) cut_combat_Globals.gm_SmallEntityTable + 0x180))[i].obj +
						   0x34),
				0,
				0,
				0
			);
		}
	}
	ResetDisplayCounters();
	d2_CloseAllEntityStatusPopups();
	d2_DestroyHudForm();
}

/* --- cut_SpawnCombatActor.c --- */
/* ADDRESS: GOLD 0x004d0920 */
/* ADDRESS: GOLDTL 0x004d1970 */
/* ADDRESS: GOLDDETL 0x004bec60 */
/* ADDRESS: GOLDDE 0x004d0920 */
void* cut_SpawnCombatActor(int entityId, int dummyName)
{
	char* src;
	char* rec;
	char* obj;
	WEAPON_SPEC* gear;
	char* activeItem;
	int i;
	int nameBuf;
	EntityStruct* pool;
	EntityStruct* scan;

	src = (char*) gm_LookupEntityRecordById(entityId);
	i = 0;
	pool = (EntityStruct*) cut_combat_Globals.gm_SmallEntityTable;
	scan = pool;
	do {
		if (scan->entity_index == 0xffff) {
			goto found;
		}
		i++;
		scan++;
	} while ((int) scan < (int) (pool + 32));
	return 0;
found:
	rec = (char*) &pool[i];
	pool[i] = *(EntityStruct*) src;
	*(int*) ((char*) cut_combat_Globals.gm_SmallEntityTable + i * 0x21c + 0x1ac) = 0;
	*(int*) ((char*) cut_combat_Globals.gm_SmallEntityTable + i * 0x21c + 0x184) = 0;
	ch_SpawnEntityCharacter(rec, d3_CurrentContextIndex, 0, 0, 0, (int*) dummyName);
	obj = *(char**) ((char*) cut_combat_Globals.gm_SmallEntityTable + i * 0x21c + 0x184);
	*(unsigned char*) (obj + 0x240) = 4;
	obj = *(char**) ((char*) cut_combat_Globals.gm_SmallEntityTable + i * 0x21c + 0x184);
	*(unsigned char*) (obj + 0x8d) |= 0x80;
	ch_UpdateHeldObjectAttachment(rec);
	gear = (WEAPON_SPEC*) gm_GetEquippedCombatGear(src);
	obj = *(char**) ((char*) cut_combat_Globals.gm_SmallEntityTable + i * 0x21c + 0x184);
	*(float*) (obj + 0x1a0) = ((double) gear->f_9 * (2.0 / 7.0));
	obj = *(char**) ((char*) cut_combat_Globals.gm_SmallEntityTable + i * 0x21c + 0x184);
	nameBuf = *(int*) (obj + 0x34);
	sprintf((char*) nameBuf, "cmb_%i", *(int*) ((char*) cut_combat_Globals.gm_SmallEntityTable + i * 0x21c + 4));
	activeItem = gm_FindEntityActiveItem(src);
	if (activeItem != 0) {
		if (gear->f_58 == 2) {
			*(int*) (activeItem + 0x20) = 6;
		}
		else {
			*(int*) (activeItem + 0x20) = 0x0f;
		}
	}
	return rec;
}

/* --- cut_RefreshCombatContextCharacters.c --- */
/* ADDRESS: GOLDTL 0x004d1a80 */
/* ADDRESS: GOLDDETL 0x004bed70 */
/* ADDRESS: GOLD 0x004d0a30 */
/* ADDRESS: GOLDDE 0x004d0a30 */
void cut_RefreshCombatContextCharacters(void)
{
	int self;
	int n;
	int i;

	self = d3_ActiveScene;
	memset(((Ent21c**) hud_State.ch_ContextCharacters), 0, sizeof(Ent21c* [32]));
	n = 0;
	for (i = 0; i < 32; i++) {
		if (n >= 31) {
			break;
		}
		if (((Ent21c*) cut_combat_Globals.gm_SmallEntityTable)[i].ref != 0 &&
			*(int*) (((Ent21c*) cut_combat_Globals.gm_SmallEntityTable)[i].ref + 0x88) == self) {
			((Ent21c**) hud_State.ch_ContextCharacters)[n] = &((Ent21c*) cut_combat_Globals.gm_SmallEntityTable)[i];
			n++;
		}
	}
}

/* --- d3_SpawnCombatFlagObjects.c --- */
#ifdef REBREW_GOLD
#define FLAG_CONTEXT(o) (*(void**) ((o) + 0x1cc))
#define FLAG_SCENE_KIND(o) (*(int*) ((o) + 0x220))
#define FLAG_PICK_MASK(o) (*(int*) ((o) + 0x224))
#define FLAG_OWNER 0x200
#define FLAG_BITS 0x212
#define FLAG_BIT_CLEAR 0xf7
#define FLAG_BIT_SET 4
#define FLAG_BIT_ANIMATED 0x40
#else
#define FLAG_CONTEXT(o) (((D3_OBJECT_VIEW_TL*) (o))->kontext.vp)
#define FLAG_SCENE_KIND(o) (((D3_OBJECT*) (o))->scene_kind)
#define FLAG_PICK_MASK(o) (((D3_OBJECT*) (o))->pick_mask)
#define FLAG_OWNER 0x204
#define FLAG_BITS 0x216
#define FLAG_BIT_CLEAR 0xfd
#define FLAG_BIT_SET 1
#define FLAG_BIT_ANIMATED 0x10
#endif

/* ADDRESS: GOLDTL 0x004d1ad0 */
/* ADDRESS: GOLDDETL 0x004bedc0 */
/* ADDRESS: GOLD 0x004d0a80 */
/* ADDRESS: GOLDDE 0x004d0a80 */
char d3_SpawnCombatFlagObjects(char* dummy)
{
	float dir[3];
	float pos[4];
	char* obj;

	if (strstr(dummy, "dummy_sp_ESCAPE") != 0) {
		dir[0] = 0.0f;
		dir[1] = 0.0f;
		dir[2] = 0.0f;
		d3_TransformPoint(dummy, (char*) (dummy + 0x4c), pos);
		obj = d3_CreateSceneModelObject(0, pos, dir, "ub_FLUCHTFLAGGE");
		cut_combat_Globals.d3_CombatFlagObjects[cut_CombatUnitCount] = obj;
		strcpy(obj, "sp_ESCAPE");
		FLAG_SCENE_KIND(cut_combat_Globals.d3_CombatFlagObjects[cut_CombatUnitCount]) = 4;
		FLAG_PICK_MASK(cut_combat_Globals.d3_CombatFlagObjects[cut_CombatUnitCount]) = 1;
		*(unsigned char*) (cut_combat_Globals.d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_BITS) =
			(*(unsigned char*) (cut_combat_Globals.d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_BITS) &
			 FLAG_BIT_CLEAR) |
			FLAG_BIT_SET;
		*(unsigned char*) (cut_combat_Globals.d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_BITS) |=
			FLAG_BIT_ANIMATED;
		d3_ApplyObjectAnimation(
			cut_combat_Globals.d3_CombatFlagObjects[cut_CombatUnitCount],
			"sonstiges/anim_FLUCHTFLAGGE.baf",
			1
		);
		cut_CombatUnitCount++;
		return 1;
	}
	if (strstr(dummy, "dummy_CONQUER") != 0) {
		dir[0] = 0.0f;
		dir[1] = 0.0f;
		dir[2] = 0.0f;
		d3_TransformPoint(dummy, (char*) (dummy + 0x4c), pos);
		obj = d3_CreateSceneModelObject(0, pos, dir, "ub_CONQUER");
		cut_combat_Globals.d3_CombatFlagObjects[cut_CombatUnitCount] = obj;
		SelectTextureSet(obj, FLAG_CONTEXT(obj), 1, 1);
		sprintf(cut_combat_Globals.d3_CombatFlagObjects[cut_CombatUnitCount], "sp_CONQUER_%i", cut_CombatUnitCount);
		*(int*) (cut_combat_Globals.d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_OWNER) = 0;
		FLAG_SCENE_KIND(cut_combat_Globals.d3_CombatFlagObjects[cut_CombatUnitCount]) = 4;
		FLAG_PICK_MASK(cut_combat_Globals.d3_CombatFlagObjects[cut_CombatUnitCount]) = 1;
		*(unsigned char*) (cut_combat_Globals.d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_BITS) =
			(*(unsigned char*) (cut_combat_Globals.d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_BITS) &
			 FLAG_BIT_CLEAR) |
			FLAG_BIT_SET;
		cut_CombatUnitCount++;
	}
	return 1;
}

/* --- d3_CollectCombatArenaMarkers.c --- */
/* d3_CollectCombatArenaMarkers: start the worker with the fixed queue geometry. */
/* ADDRESS: GOLD 0x004d0ca0 */
/* ADDRESS: GOLDTL 0x004d1cf0 */
/* ADDRESS: GOLDDETL 0x004befe0 */
/* ADDRESS: GOLDDE 0x004d0ca0 */
void d3_CollectCombatArenaMarkers(void)
{
	int handle;

	handle = d3_ActiveScene;
	*&cut_CombatUnitCount = 0;
	d3_VisitSceneObjects((char*) handle, 0, 0x100, (void*) d3_SpawnCombatFlagObjects, 0);
}

/* --- gm_FindFirstFreeDuelistSlot.c --- */
/* gm_FindFirstFreeDuelistSlot: first index holding -1 in the 16-int array, else -1. */
/* ADDRESS: GOLD 0x004d0cd0 */
/* ADDRESS: GOLDTL 0x004d1d20 */
/* ADDRESS: GOLDDETL 0x004bf010 */
/* ADDRESS: GOLDDE 0x004d0cd0 */
int gm_FindFirstFreeDuelistSlot(int* slots)
{
	int i;
	for (i = 0; i < 0x10; i++) {
		if (slots[i] == -1) {
			return i;
		}
	}
	return -1;
}
#undef FLAG_CONTEXT
#undef FLAG_SCENE_KIND
#undef FLAG_PICK_MASK
#undef FLAG_OWNER
#undef FLAG_BITS
#undef FLAG_BIT_CLEAR
#undef FLAG_BIT_SET
#undef FLAG_BIT_ANIMATED

/* 0x4d1d40..0x4d2f70 cut_combat_arena (part 1) */
#if defined(REBREW_GOLD)
#define SCENE_CTX_STRIDE 0x3e0
#else
#define SCENE_CTX_STRIDE 0x3dc
#endif

/* v is a separate local: c2 homes it in the dead slot of mode, and mode
 * stays a register load (an &mode argument would force byte reloads). */
/* ADDRESS: GOLD 0x004d0cf0 */
/* ADDRESS: GOLDDETL 0x004bf030 */
/* ADDRESS: GOLDDE 0x004d0cf0 */
void gm_EquipDuelist(char* obj, unsigned char mode)
{
	int i;
	unsigned char v;

	if (mode != 0) {
		*(int*) (obj + 0x110) = mode;
	}
	if (mode == 1) {
		i = gm_FindFirstFreeDuelistSlot((int*) (obj + 0x80));
		*(int*) (obj + 0x80 + i * 4) = *(int*) (gm_DuelistEquippedItems[i] + 4);
		gm_RemoveSpecialTableItems(gm_DuelistEquippedItems[i]);
		cm_SendSellObjekt(*(int*) (gm_DuelistEquippedItems[i] + 4), -1, 0x156, 1, ((char) gm_ActiveTownIndex), 0);
		gm_ApplyEntityHealthDelta(
			*(unsigned short*) gm_DuelistEquippedItems[i],
			-*(int*) (gm_DuelistEquippedItems[i] + 0x24)
		);
		v = 0xa8;
		cm_BeginPacketFieldDelta(gm_DuelistEquippedItems[i], *(int*) (gm_DuelistEquippedItems[i] + 4));
		cm_AppendPacketFieldDelta(1, 1, (gm_DuelistEquippedItems[i] - cm_AttrDeltaBase + 0x83), &v);
		cm_RequestChangeAttribute();
		i = gm_FindFirstFreeDuelistSlot((int*) (obj + 0x80));
		*(int*) (obj + 0x80 + i * 4) = *(int*) (gm_DuelistEquippedItems[i] + 4);
		gm_RemoveSpecialTableItems(gm_DuelistEquippedItems[i]);
		cm_SendSellObjekt(*(int*) (gm_DuelistEquippedItems[i] + 4), -1, 0x156, 1, ((char) gm_ActiveTownIndex), 0);
		gm_ApplyEntityHealthDelta(
			*(unsigned short*) gm_DuelistEquippedItems[i],
			-*(int*) (gm_DuelistEquippedItems[i] + 0x24)
		);
		v = 0xa8;
		cm_BeginPacketFieldDelta(gm_DuelistEquippedItems[i], *(int*) (gm_DuelistEquippedItems[i] + 4));
		cm_AppendPacketFieldDelta(1, 1, (gm_DuelistEquippedItems[i] - cm_AttrDeltaBase + 0x83), &v);
		cm_RequestChangeAttribute();
	}
	else if (mode == 2 || mode == 3) {
		i = gm_FindFirstFreeDuelistSlot((int*) (obj + 0x80));
		*(int*) (obj + 0x80 + i * 4) = *(int*) (gm_DuelistEquippedItems[i] + 4);
		gm_RemoveSpecialTableItems(gm_DuelistEquippedItems[i]);
		cm_SendSellObjekt(*(int*) (gm_DuelistEquippedItems[i] + 4), -1, 0x158, 1, ((char) gm_ActiveTownIndex), 0);
		gm_ApplyEntityHealthDelta(
			*(unsigned short*) gm_DuelistEquippedItems[i],
			-*(int*) (gm_DuelistEquippedItems[i] + 0x24)
		);
		v = 0xd2;
		cm_BeginPacketFieldDelta(gm_DuelistEquippedItems[i], *(int*) (gm_DuelistEquippedItems[i] + 4));
		cm_AppendPacketFieldDelta(1, 1, (gm_DuelistEquippedItems[i] - cm_AttrDeltaBase + 0x83), &v);
		cm_RequestChangeAttribute();
		i = gm_FindFirstFreeDuelistSlot((int*) (obj + 0x80));
		*(int*) (obj + 0x80 + i * 4) = *(int*) (gm_DuelistEquippedItems[i] + 4);
		gm_RemoveSpecialTableItems(gm_DuelistEquippedItems[i]);
		cm_SendSellObjekt(*(int*) (gm_DuelistEquippedItems[i] + 4), -1, 0x160, 1, ((char) gm_ActiveTownIndex), 0);
		gm_ApplyEntityHealthDelta(
			*(unsigned short*) gm_DuelistEquippedItems[i],
			-*(int*) (gm_DuelistEquippedItems[i] + 0x24)
		);
		v = 0xd2;
		cm_BeginPacketFieldDelta(gm_DuelistEquippedItems[i], *(int*) (gm_DuelistEquippedItems[i] + 4));
		cm_AppendPacketFieldDelta(1, 1, (gm_DuelistEquippedItems[i] - cm_AttrDeltaBase + 0x83), &v);
		cm_RequestChangeAttribute();
	}
}

/* ADDRESS: GOLD 0x004d0f80 */
/* ADDRESS: GOLDTL 0x004d1fd0 */
/* ADDRESS: GOLDDETL 0x004bf2c0 */
/* ADDRESS: GOLDDE 0x004d0f80 */
char cut_ClearBuildingPickMask(char* scene_object)
{
	if (((D3_OBJECT*) scene_object)->scene_kind == 3) {
		((D3_OBJECT*) scene_object)->pick_mask = 0;
	}
	return 1;
}

/* ADDRESS: GOLD 0x004d0fa0 */
/* ADDRESS: GOLDDE 0x004d0fa0 */
/* ADDRESS: GOLDTL 0x004d1ff0 */
/* ADDRESS: GOLDDETL 0x004bf2e0 */
void cut_SetupBattleArena(COMBAT_CUTSCENE_DLG* arg)
{
	register int cur;
	BUILDING_PROTOTYPE* base;

	int i;

	int k;
	int state_defender, state_count, state_depth, state_next;
	int m;
	int ent;
	int e;
	int t;
	int* p;
	char* cp;

	int h;
	int taunt_sample_bank;
	int cargo_container_id;
	int pain_sample_bank;
	int cargo_container;
	int slots[3];
	char ids[12];
	unsigned char c;
	unsigned short* sp;
	int** pp;
	unsigned char cart_spawn_position[0x10];
	char buf[0x100];
	state_depth = 0xa;
	if ((((unsigned char*) arg)[0x7c] & 1) != 0) {
		if ((((unsigned char*) arg)[0x7c] & 8) != 0) {
			cut_StartSceneCutscene("Kampfszenario_STADT.ed3");
		}
		else {
			cut_StartSceneCutscene("Kampfszenario_BERGPASS.ed3");
		}
	}
	else {
		if ((((unsigned char*) arg)[0x7c] & 4) != 0) {
			cut_StartSceneCutscene("Kampfszenario_BERGPASS.ed3");
		}
		else {
			ent = (int) gm_StartFilteredEntitySearch(1, 1, *(int*) ((unsigned char*) arg + 0x14));
			if (gm_CheckEntityType((void*) ent) != 0) {
				base = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) ent];
				if (base->category == 0x10) {
					cut_StartSceneCutscene("Kampfszenario_RAEUBERLAGER.ed3");
					state_depth = 0xf;
				}
				else if (base->category == 0xc) {
					cut_StartSceneCutscene("Kampfszenario_STEINBRUCH.ed3");
				}
				else if (base->category == 0xb) {
					cut_StartSceneCutscene("Kampfszenario_WALDSTUECK.ed3");
				}
				else if (base->category == 0xd) {
					cut_StartSceneCutscene("Kampfszenario_MINE.ed3");
				}
			}
			else {
				base = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) ent];
				c = base->category;
				if (c == 4) {
					c = ((BUILDING_PROTOTYPE*) base)->level;
					if (c == 1) {
						cut_StartSceneCutscene("Kampfszenario_SCHMUGGLERLOCH.ed3");
					}
					else if (c == 2) {
						cut_StartSceneCutscene("Kampfszenario_UNTERSCHLUPF.ed3");
					}
					else if (c == 3) {
						cut_StartSceneCutscene("Kampfszenario_DIEBESGILDE.ed3");
					}
				}
				else if (c == 0x13) {
					c = ((BUILDING_PROTOTYPE*) base)->level;
					if (c == 1) {
						cut_StartSceneCutscene("Kampfszenario_STADTWACHE_KLEIN.ed3");
					}
					else if (c == 2) {
						cut_StartSceneCutscene("Kampfszenario_STADTWACHE_MITTEL.ed3");
					}
					else if (c == 3) {
						cut_StartSceneCutscene("Kampfszenario_STADTWACHE_GROSS.ed3");
					}
				}
			}
		}
	}
	cur = *(int*) (*&d3_ActiveScene + 0xb0);
	d3_UpdateSeasonTextures();
	if (*&d3_CurrentFloor != 0) {
		*(int*) (*&d3_CurrentContextIndex * SCENE_CTX_STRIDE + ((int) &d3_SceneCtxData.d3_Universes + 0xb8)) =
			*(int*) ((int) &d3_SceneCtxData.d3_Universes + 0xb8);
		d3_ActiveSky = *(int*) ((int) &d3_SceneCtxData.d3_Universes + 0xb8);
		d3_UpdateWeatherAndSkyBlend();
		d3_InvalidateSkyGrid((char*) d3_ActiveSky, 1);
	}
	for (p = (int*) ((int) cut_combat_Globals.d2_EntityStatusPopupWinIds), i = 0x20; i != 0; i--) {
		*p++ = -1;
	}
	for (p = (int*) ((int) ((Timer14(*)[16])(&cut_combat_Globals.d3_ActionTimers)) + 0x4);
		 (int) p < (int) ((int) ((Timer14(*)[16])(&cut_combat_Globals.d3_ActionTimers)) + 0x144);
		 p += 5) {
		p[1] = -1;
		p[0] = 0;
		p[2] = 0;
	}
	for (p = (int*) ((int) cut_combat_Globals.cut_ArenaResetBuffer), i = 0x400; i != 0; i--) {
		*p++ = 0;
	}
	for (p = (int*) &cut_combat_Globals.d3_ActiveBombs, i = 0x40; i != 0; i--) {
		*p++ = 0;
	}
	for (p = (int*) ((int) ((Slot4cf450*) cut_combat_Globals.cut_BombThrowSlots)), i = 0x80; i != 0; i--) {
		*p++ = 0;
	}
	for (p = (int*) ((int) cut_combat_Globals.gm_SmallEntityTable), i = 0x10e0; i != 0; i--) {
		*p++ = 0;
	}
	for (sp = (unsigned short*) ((int) cut_combat_Globals.gm_SmallEntityTable);
		 (int) sp < (int) ((int) &cut_combat_Globals.gm_SmallEntityTable + 0x4380);
		 sp += 0x10e) {
		*sp = 0xffff;
	}
	for (p = (int*) ((int) ((GUI_ENTRY(*)[6])(&cut_combat_Globals.d2_CombatUnitCards)) + 0x8);
		 (int) p < (int) ((int) ((GUI_ENTRY(*)[6])(&cut_combat_Globals.d2_CombatUnitCards)) + 0xc8);
		 p += 8) {
		*p = -1;
	}
	*(int*) ((int) &cut_CombatSampleBank) = sb_LoadSampleBank("kampf.sbf", 1);
	*(int*) ((int) &cut_CrossbowSampleBank) = sb_LoadSampleBank("kampf\\armbrust.sbf", 1);
	*&cut_BombSampleBank = sb_LoadSampleBank("kampf\\bombeundtopf.sbf", 1);
	*(int*) ((int) &cut_DaggerSampleBank) = sb_LoadSampleBank("kampf\\dolche.sbf", 1);
	*(int*) ((int) &cut_PistolSampleBank) = sb_LoadSampleBank("kampf\\pistole.sbf", 1);
	*(int*) ((int) &cut_SwordSampleBank) = sb_LoadSampleBank("kampf\\schwerter.sbf", 1);
	state_defender = (int) gm_StartFilteredEntitySearch(1, 1, *(int*) ((unsigned char*) arg + 0x10c));
	t = state_defender != 0
			? *(int*) ((int) &cut_AttackerCombatType) = cut_GetBuildingCombatType((void*) state_defender)
			: *(int*) ((int) &cut_AttackerCombatType);
	if (t == 2) {
		*(int*) ((int) &cut_AttackerClickSampleBank) =
			sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_DIEBE.sbf", 0);
		*(int*) ((int) &cut_AttackerAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_DIEBE.sbf", 0);
		*(int*) ((int) &cut_AttackerOrderSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_DIEBE.sbf", 0);
		*(int*) ((int) &cut_AttackerTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_DIEBE.sbf", 0);
		*(int*) ((int) &cut_AttackerPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_DIEBE.sbf", 0);
	}
	else if (t == 1) {
		*(int*) ((int) &cut_AttackerClickSampleBank) =
			sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_RAEUBER.sbf", 0);
		*(int*) ((int) &cut_AttackerAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_RAEUBER.sbf", 0);
		*(int*) ((int) &cut_AttackerOrderSampleBank) =
			sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_RAEUBER.sbf", 0);
		*(int*) ((int) &cut_AttackerTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_RAEUBER.sbf", 0);
		*(int*) ((int) &cut_AttackerPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_RAEUBER.sbf", 0);
	}
	else if (t == 0) {
		*(int*) ((int) &cut_AttackerClickSampleBank) =
			sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_SOELDNER.sbf", 0);
		*(int*) ((int) &cut_AttackerAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_SOELDNER.sbf", 0);
		*(int*) ((int) &cut_AttackerOrderSampleBank) =
			sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_SOELDNER.sbf", 0);
		*(int*) ((int) &cut_AttackerTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_SOELDNER.sbf", 0);
		*(int*) ((int) &cut_AttackerPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_SOELDNER.sbf", 0);
	}
	state_defender = (int) gm_StartFilteredEntitySearch(1, 1, *(int*) ((unsigned char*) arg + 0x14));
	t = state_defender != 0
			? *(int*) ((int) &cut_DefenderCombatType) = cut_GetBuildingCombatType((void*) state_defender)
			: *(int*) ((int) &cut_DefenderCombatType);
	if (t != *(int*) ((int) &cut_AttackerCombatType)) {
		if (t == 2) {
			*(int*) ((int) &cut_DefenderClickSampleBank) =
				sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_DIEBE.sbf", 0);
			*(int*) ((int) &cut_DefenderAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_DIEBE.sbf", 0);
			*(int*) ((int) &cut_DefenderOrderSampleBank) =
				sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_DIEBE.sbf", 0);
			*(int*) ((int) &cut_DefenderTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_DIEBE.sbf", 0);
			*(int*) ((int) &cut_DefenderPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_DIEBE.sbf", 0);
		}
		else if (t == 1) {
			*(int*) ((int) &cut_DefenderClickSampleBank) =
				sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_RAEUBER.sbf", 0);
			*(int*) ((int) &cut_DefenderAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_RAEUBER.sbf", 0);
			*(int*) ((int) &cut_DefenderOrderSampleBank) =
				sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_RAEUBER.sbf", 0);
			*(int*) ((int) &cut_DefenderTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_RAEUBER.sbf", 0);
			*(int*) ((int) &cut_DefenderPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_RAEUBER.sbf", 0);
		}
		else if (t == 0) {
			*(int*) ((int) &cut_DefenderClickSampleBank) =
				sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_SOELDNER.sbf", 0);
			*(int*) ((int) &cut_DefenderAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_SOELDNER.sbf", 0);
			*(int*) ((int) &cut_DefenderOrderSampleBank) =
				sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_SOELDNER.sbf", 0);
			*(int*) ((int) &cut_DefenderTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_SOELDNER.sbf", 0);
			*(int*) ((int) &cut_DefenderPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_SOELDNER.sbf", 0);
		}
	}
	else {
		t = *(int*) ((int) &cut_AttackerClickSampleBank);
		e = *(int*) ((int) &cut_AttackerAttackSampleBank);
		ent = *(int*) ((int) &cut_AttackerOrderSampleBank);
		*(int*) ((int) &cut_DefenderClickSampleBank) = t;
		taunt_sample_bank = *(int*) ((int) &cut_AttackerTauntSampleBank);
		*(int*) ((int) &cut_DefenderAttackSampleBank) = e;
		pain_sample_bank = *(int*) ((int) &cut_AttackerPainSampleBank);
		*(int*) ((int) &cut_DefenderOrderSampleBank) = ent;
		*(int*) ((int) &cut_DefenderTauntSampleBank) = taunt_sample_bank;
		*(int*) ((int) &cut_DefenderPainSampleBank) = pain_sample_bank;
	}
	*(int*) ((int) &cut_BootMarkerModel) = d3_AcquireModel("ub_STIEFEL", "ub_STIEFEL");
	if (cur == 0) {
		t = *&d3_CurrentFloor;
		cur = (int) d3sm_CreateMap((int*) t, *(int*) (*&d3_ActiveScene + 0xb4), 2);
		*(int*) (*&d3_ActiveScene + 0xb0) = cur;
		cur = *(int*) (*&d3_ActiveScene + 0xb0);
	}
	cut_combat_Globals.cut_BattleArenaScale = *(float*) (cur + 0x10) * 1.1;
	d3_CameraPanSpeedScale = 0.15f;
	cut_CameraUpdateEnabled[0] = 0;
	*(void**) ((int) &cut_ActiveBattleContext) = arg;
	d3_CollectCombatArenaMarkers();
	*(int*) &cut_CombatDefenderEntity = (int) gm_LookupEntityRecordById(*(int*) ((unsigned char*) arg + 0x34));
	*(int*) ((int) &cut_CombatAttackerEntity) = (int) gm_LookupEntityRecordById(*(int*) ((unsigned char*) arg + 0x38));
	if (((int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))[*&gm_LocalPlayerSlot * 135] == cut_CombatActive &&
		(((unsigned char*) arg)[0x7c] & 1) != 0) {
		cm_BeginCommandSync();
		for (i = 0; i < 3; i++) {
			if (((int*) ((unsigned char*) arg + 0x100))[i] != -1) {
				cm_SendSellObjekt(-2, -1, 0x154, 1, gm_ActiveTownIndex, 0);
			}
		}
		cm_EndCommandSync();
		while (cm_AreQueuedCommandsDone() == 0) {
			cm_StepCommandQueue();
		}
	}
	for (i = 0; i < 0x10; i++) {
		if (((int*) ((unsigned char*) arg + 0xc0))[i] != -1) {
			e = (int) cut_SpawnCombatActor(((int*) ((unsigned char*) arg + 0xc0))[i], (int) "dummy_OFFENSE_ENTRY");
			*(int*) (e + 0x16c) = (int) cut_CombatDefenderEntity;
			if (*(int*) (e + 0x184) != 0) {
				t = *(int*) (*(int*) (e + 0x184) + 0x34);
				SelectTextureSet((void*) t, (void*) *(int*) (t + 0x1cc), 5, 1);
			}
		}
	}
	for (i = 0; i < 0x10; i++) {
		if (((int*) ((unsigned char*) arg + 0x80))[i] != -1) {
			e = (int) cut_SpawnCombatActor(((int*) ((unsigned char*) arg + 0x80))[i], (int) "dummy_DEFENSE_ENTRY");
			*(int*) (e + 0x16c) = *(int*) ((int) &cut_CombatAttackerEntity);
			*(float*) (*(int*) (e + 0x184) + 0x1a0) = (*(float*) (*(int*) (e + 0x184) + 0x1a0) * 1.2);
			if (*(int*) (e + 0x184) != 0) {
				t = *(int*) (*(int*) (e + 0x184) + 0x34);
				SelectTextureSet((void*) t, (void*) *(int*) (t + 0x1cc), 4, 1);
			}
		}
	}
	d3_TraverseSceneObjects(*&d3_ActiveScene, 0, 0xc0, ((int) cut_ClearBuildingPickMask));
	base = (BUILDING_PROTOTYPE*) *&d3_ActiveScene;
	pp = (int**) &hud_State.ch_ContextCharacters;
	for (i = 0x20; i != 0; i--) {
		*pp++ = 0;
	}
	pp = (int**) &hud_State.ch_ContextCharacters;
	for (sp = (unsigned short*) ((int) cut_combat_Globals.gm_SmallEntityTable);
		 (int) sp < (int) ((int) &cut_combat_Globals.gm_SmallEntityTable + 0x4380);
		 sp += 0x10e) {
		if (*sp != 0xffff && *(int*) (sp + 0xc2) != 0 && *(int*) (*(int*) (sp + 0xc2) + 0x88) == (int) base) {
			*pp++ = (int*) sp;
		}
	}
	i = 0;
	do {
		sprintf(buf, "WARE_0%i", i + 1);
		h = (int) d3_FindSceneObject(0, 0x40, 0, buf);
		if (h != 0) {
			d3_SetObjectVisible((char*) h, 0);
		}
		i++;
	} while (i < 9);
	i = 0;
	p = (int*) ((unsigned char*) arg + 0x100);
	do {
		slots[0] = 0;
		slots[1] = 0;
		slots[2] = 0;
		gm_ShuffleBytes(9, (unsigned char*) ids);
		state_next = i + 1;
		sprintf(buf, "dummy_KARREN_0%i", state_next);
		h = (int) d3_FindSceneObject(0, 0x100, 0, buf);
		if (h != 0) {
			if (*p != -1) {
				ent = (int) gm_QueryEntities(0, 2, 7, 1, *p);
				if (ent == 0) {
					gm_FindRecordById(*p);
					*p = -1;
					i++;
					goto next_cart;
				}
				else {
					cargo_container = (int) gm_QueryEntities(*(int*) (ent + 0x14), 1, 0, 0x1dd);
					state_count = 0;
					m = (int) gm_QueryEntities(((OBJECT_INSTANCE*) cargo_container)->children, 1, 5);
					do {
						if (m == 0) {
							break;
						}
						slots[state_count] = m;
						state_count++;
						m = (int) gm_NextEntityQueryMatch();
					} while (state_count < 3);
					d3_TransformPoint((void*) h, (void*) (h + 0x4c), (float*) cart_spawn_position);
					if (*(short*) ent == 0x134) {
						sprintf(buf, "%s*ob_KARREN_KLEIN_KAMPF.ogr", d3_GroupsPath);
					}
					else if (*(short*) ent == 0x135) {
						sprintf(buf, "%s*ob_KARREN_MITTEL_KAMPF.ogr", d3_GroupsPath);
					}
					else if (*(short*) ent == 0x136) {
						sprintf(buf, "%s*ob_KARREN_GROSS_KAMPF.ogr", d3_GroupsPath);
					}
					e = d3_LoadObjectFile(buf, 0, 0);
					d3_SetNodePosition(e, cart_spawn_position);
					*(int*) (e + SCENE_ENTITY_OFF) = ent;
					k = 0;
					cp = ids;
					for (; k < 3; k++) {
						sprintf(buf, "WARE_0%i", *cp++ + 1);
						h = (int) d3_FindSceneObject(0, 0xc0, 0, buf);
						if (h != 0) {
							if (k > state_count - 1) {
								d3_SetObjectVisible((char*) h, 0);
							}
							else {
								*(int*) (h + SCENE_ENTITY_OFF) = slots[k];
								d3_SetObjectVisible((char*) h, 1);
								((SCENE_OBJECT_VIEW*) h)->SCENE_PICK_MASK = 1;
							}
						}
					}
				}
			}
			else {
				d3_SetSubtreeVisible(h, 0);
				i = state_next; /* no cart */
				goto next_cart;
			}
		}
		else {
		}
		i = state_next; /* advance */
	next_cart:
		p++;
	} while (i < 3);
	d3sm_Rebuild(*(int*) (*&d3_ActiveScene + 0xb0), *&d3_CurrentFloor);
	for (k = 0; k < state_depth; k++) {
		m = k;
		while (m < *(int*) (cur + 0x20)) {
			*(int*) (*(int*) (cur + 0x24) + ((*(int*) (cur + 0x20) - 1) * k + m) * 0x1c) = 0xd;
			*(int*) (*(int*) (cur + 0x24) + (((*(int*) (cur + 0x20) - k) - 1) * *(int*) (cur + 0x20) + m) * 0x1c) = 0xd;
			*(int*) (*(int*) (cur + 0x24) + (*(int*) (cur + 0x20) * m + k) * 0x1c) = 0xd;
			m++;
			*(int*) (*(int*) (cur + 0x24) + ((*(int*) (cur + 0x20) * m - k) - 1) * 0x1c) = 0xd;
		}
	}
	if (state_defender != 0) {
		*(float*) ((int) &cut_CombatDamageScale) = (float) gm_GetBuildingTechEffect(state_defender, 6, 1) + 1.4f;
	}
	else {
		*(float*) ((int) &cut_CombatDamageScale) = 1.0f;
	}
}

/* Release the client path/mode tables and reset the scene clock state. */
/* ADDRESS: GOLDTL 0x004d2a60 */
/* ADDRESS: GOLDDETL 0x004bfd50 */
/* ADDRESS: GOLDDE 0x004d1a10 */
void cut_CleanupCombatScene(int dlg)
{
	int i;
	int v;
	ENTITY_SLOT* p;
	int* q;

	cut_FadeToBlack();
	v = *(int*) &cut_CombatMoveMarkerObject;
	if (v) {
		d3_DestroyObject((D3_OBJECT*) v);
		*(int*) &cut_CombatMoveMarkerObject = 0;
	}
	sb_ReleaseSampleBank((char*) *(int*) &cut_CombatSampleBank);
	sb_ReleaseSampleBank((char*) *(int*) &cut_CrossbowSampleBank);
	sb_ReleaseSampleBank((char*) *&cut_BombSampleBank);
	sb_ReleaseSampleBank((char*) *(int*) &cut_DaggerSampleBank);
	sb_ReleaseSampleBank((char*) *(int*) &cut_PistolSampleBank);
	sb_ReleaseSampleBank((char*) *(int*) &cut_SwordSampleBank);
	sb_ReleaseSampleBank((char*) *&cut_AttackerClickSampleBank);
	sb_ReleaseSampleBank((char*) *&cut_AttackerAttackSampleBank);
	sb_ReleaseSampleBank((char*) *&cut_AttackerOrderSampleBank);
	sb_ReleaseSampleBank((char*) *(int*) &cut_AttackerTauntSampleBank);
	sb_ReleaseSampleBank((char*) *(int*) &cut_AttackerPainSampleBank);
	if (*(int*) &cut_AttackerCombatType != *(int*) &cut_DefenderCombatType) {
		sb_ReleaseSampleBank((char*) *&cut_DefenderClickSampleBank);
		sb_ReleaseSampleBank((char*) *&cut_DefenderAttackSampleBank);
		sb_ReleaseSampleBank((char*) *&cut_DefenderOrderSampleBank);
		sb_ReleaseSampleBank((char*) *(int*) &cut_DefenderTauntSampleBank);
		sb_ReleaseSampleBank((char*) *(int*) &cut_DefenderPainSampleBank);
	}
	for (i = 0; i < cut_CombatUnitCount; i++) {
		d3_DestroyObject((D3_OBJECT*) cut_combat_Globals.d3_CombatFlagObjects[i]);
	}
	v = *(int*) ((int) &cut_CombatUnitCount + 0x4);
	if (v) {
		d3_ReleaseModelIfUsed(v);
		*(int*) ((int) &cut_CombatUnitCount + 0x4) = 0;
	}
	q = (int*) ((char (*)[])((char*) cut_combat_Globals.gm_SmallEntityTable + 0x184));
	do {
		if (*(unsigned short*) ((char*) q - 0x184) != 0xffff && *q) {
			v = *(int*) (dlg + 0xc);
			if (v == *(int*) (gm_LocalPlayerSlot * 0x21c +
							  (int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))) ||
				nt_ClientSocket == -1) {
				p = gm_LookupEntityRecordById(*(int*) ((char*) q - 0x180));
				if (p->entity_state.c != 11) {
					gm_ApplyEntityHealthDelta(p->entity_index.u16, *(int*) ((char*) q - 0x160) - p->f_24);
				}
			}
			ch_DestroyCharacter((char*) *q);
			*q = 0;
		}
		q = (int*) ((char*) q + 0x21c);
	} while ((int) q < (int) ((char (*)[])((char*) cut_combat_Globals.gm_SmallEntityTable + 0x184)) + 32 * 0x21c);
	v = d3_CurrentFloor;
	*(float*) &d3_CameraPanSpeedScale = 1.0f;
	if (v) {
		i = d3_CurrentContextIndex;
		d3_ActiveSky = 0;
#if defined(REBREW_GOLD)
		*(int*) ((int) ((char (*)[])((char*) d3_SceneCtxData.d3_Universes + 0xb8)) + i * 0x3e0) = 0;
#else
		*(int*) ((int) ((char (*)[])((char*) d3_SceneCtxData.d3_Universes + 0xb8)) + i * 0x3dc) = 0;
#endif
	}
	cut_CleanupCutscene();
	msx_RestoreMusicVolume();
	*(char*) &cut_CameraUpdateEnabled = 1;
	d2_SetMouseTooltip("");
}

/* ADDRESS: GOLDTL 0x004d2c80 */
/* ADDRESS: GOLDDETL 0x004bff70 */
/* ADDRESS: GOLD 0x004d1c20 */
/* ADDRESS: GOLDDE 0x004d1c20 */
void cut_PlaceCombatTeamAtDummies(int* arr, int teamTag)
{
	char buf[0x100];
	float direction[3], position[4], height;
	void *floor, *dummy, *p;
	int actor, j, v, ok, col, row, x, y, special = 1, ordinary = 1;
	unsigned long* q;

	floor = *(void**) (d3_ActiveScene + 0xb0);
	for (j = 0; j < 0x10; j++) {
		v = arr[j];
		if (v == -1) {
			continue;
		}
		actor = gm_LookupEntityRecordIn32SlotTable(v);
		if (actor == 0) {
			continue;
		}
		p = gm_GetEquippedCombatGear((void*) actor);
		q = p;
		if (q != 0 && (*q == 0x174 || *q == 0x176 || *q == 0x15e || *q == 0x160)) {

			sprintf(buf, "dummy_%s_FERN_%02i", teamTag, special++);
		}
		else {
			sprintf(buf, "dummy_%s_NAHK_%02i", teamTag, ordinary++);
		}
		dummy = d3_FindSceneObject(0, 0x100, 0, buf);
		if (dummy == 0) {
			continue;
		}
		d3_TransformPoint(dummy, (char*) dummy + 0x4c, position);
		ok = d3sm_3D2SuperMap(floor, position, &col, &row, &height);
		if (!ok) {
			return;
		}
		p = (char*) *(void**) ((char*) ((ENTITY_SLOT*) actor)->character_instance.vp + 0x34) + 0x4c;
		ch_FindWalkableCell(floor, p, p, col, row, &x, &y, 2, 0);
		d3_GridPointToWorld(floor, x, y, position);
		ch_SetPosition(((ENTITY_SLOT*) actor)->character_instance.vp, position, 1);
		{
			float rotation[3];

			rotation[0] = 0.0f;
			rotation[1] = 0.0f;
			rotation[2] = 0.0f;
			d3_TransformDirection(dummy, d3_UnitAxisVectors, direction);
			rotation[1] = d3_SignedPlanarAngle(d3_UnitAxisVectors, direction);
			d3_SetObjectRotation(*(void**) ((char*) ((ENTITY_SLOT*) actor)->character_instance.vp + 0x34), rotation);
		}
	}
	return;
}

/* ADDRESS: GOLDDETL 0x004c0150 */
/* ADDRESS: GOLDDE 0x004d1e00 */
void cut_RunGfxCutscene(void)
{
	int r;
	char* p;

	d2_SuppressOverlay = 1;
	if (msx_MusicEnabled != 0) {
		r = gm_RandomMod(100);
		if (r < 20) {
			msx_OverrideMusicTrack("cd2\\Krieg.mp3");
		}
		else if (r < 40) {
			msx_OverrideMusicTrack("cd1\\RuestetEuch.mp3");
		}
		else if (r < 60) {
			msx_OverrideMusicTrack("cd1\\Flucht.mp3");
		}
		else if (r < 80) {
			msx_OverrideMusicTrack("cd2\\DerSeuchenzug.mp3");
		}
		else {
			msx_OverrideMusicTrack("cd2\\AmKuehlenGrabe.mp3");
		}
	}
	hud_State.main_LoopFlags = 0x7d6c6;
	d3_UpdateWeatherAndSkyBlend();
	d3_UpdateDaylightPhase(((char*) &gm_ClockTimestampNow));
	p = evt_LoadGfxScript("cutscenes\\kampf\\Kampf_Intro_Fluege.esc");
	if (p != 0) {
		evt_RunScript(p);
		evt_WaitAndCancelScript(*(int*) (p + 0x100));
	}
	d2_SuppressOverlay = 0;
}

/* ADDRESS: GOLDDETL 0x004c0200 */
/* ADDRESS: GOLDDE 0x004d1eb0 */
void cut_RunCombatFlightOutro(void)
{
	char* p;

	if (tp_cut_CombatAmbientTrack != 0) {
		msx_StopAmbientTrack(tp_cut_CombatAmbientTrack);
	}
	hud_State.main_LoopFlags = 0x7d6c6;
	d2_SuppressOverlay = 1;
	p = evt_LoadGfxScript("cutscenes\\kampf\\Kampf_outro_flug.esc");
	if (p != 0) {
		evt_RunScript(p);
		evt_WaitAndCancelScript(*(int*) (p + 0x100));
	}
	d2_SuppressOverlay = 0;
}

/* ADDRESS: GOLD 0x004d1f10 */
/* ADDRESS: GOLDTL 0x004d2f70 */
/* ADDRESS: GOLDDETL 0x004c0260 */
/* ADDRESS: GOLDDE 0x004d1f10 */
unsigned char* cut_FindCombatTarget(char* actor)
{
	float best;
	float d;
	unsigned char* e;
	unsigned char* result;
	int i;

	best = 1000000.0f;
	result = 0;
	/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
	if (*(int*) ((char*) gm_GetEquippedCombatGear(actor) + 0x58) != 2) {
		for (i = 0; i < 32; i++) {
			e = ((unsigned char**) hud_State.ch_ContextCharacters)[i];
			if (e != 0 && gm_EntitiesDifferByOwnerPtr(actor, (char*) e) != 0 && e[8] != 0) {
				d = gm_CalcEntityFlatDistance(actor, *(char**) (*(char**) (e + 0x184) + 0x34));
				if (d * gm_GetEntityHealthRatio((char*) e) < best) {
					best = d;
					result = ((unsigned char**) hud_State.ch_ContextCharacters)[i];
				}
			}
		}
	}
	else {
		for (i = 0; i < 32; i++) {
			e = ((unsigned char**) hud_State.ch_ContextCharacters)[i];
			if (e != 0 && gm_EntitiesDifferByOwnerPtr(actor, (char*) e) != 0 && e[8] != 0) {
				d = gm_CalcEntityFlatDistance(actor, *(char**) (*(char**) (e + 0x184) + 0x34));
				if (d * gm_GetEntityHealthRatio((char*) e) < best) {
					best = d;
					result = ((unsigned char**) hud_State.ch_ContextCharacters)[i];
				}
			}
		}
	}
	return result;
}

/* 0x4d3070 gm_ScorePositionBalance */
/* ADDRESS: GOLD 0x004d2010 */
/* ADDRESS: GOLDTL 0x004d3070 */
/* ADDRESS: GOLDDETL 0x004c0360 */
/* ADDRESS: GOLDDE 0x004d2010 */
float gm_ScorePositionBalance(char* self, int x, int z, float range)
{
	ENTITY_SLOT* e;
	void* g;
	float* p;
	float best;
	float pos[4];
	float dx;
	float dy;
	float dz;
	float d;
	int* listA;
	int* listB;
	int i;

	g = *(void**) ((char*) d3_ActiveScene + 0xb0);
	best = 0.0f;
	if (*(int*) (self + 0x16c) == (int) cut_CombatDefenderEntity) {
		listB = (int*) ((char*) cut_ActiveBattleContext + 0xc0);
		listA = (int*) ((char*) cut_ActiveBattleContext + 0x80);
	}
	else {
		listB = (int*) ((char*) cut_ActiveBattleContext + 0x80);
		listA = (int*) ((char*) cut_ActiveBattleContext + 0xc0);
	}
	d3_GridPointToWorld(g, x, z, pos);
	for (i = 0; i < 16; i++) {
		if (listA[i] == -1) {
			continue;
		}
		e = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(listA[i]);
		if (e == 0) {
			continue;
		}
		if (e->health.u8 <= 0) {
			continue;
		}
		p = (float*) (*(int*) (e->character_instance.s32 + 0x34));
		dx = pos[0] - p[0x13];
		dy = pos[1] - p[0x14];
		dz = pos[2] - p[0x15];
		d = sqrt(dz * dz + dy * dy + dx * dx);
		if (d <= range) {
			best += 70.0f / d;
		}
	}
	for (i = 0; i < 16; i++) {
		if (listB[i] != -1) {
			e = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(listB[i]);
			if (e != 0 && e->health.u8 > 0 && ((char*) e) != self) {
				p = (float*) (*(int*) (e->character_instance.s32 + 0x34));
				dx = pos[0] - p[0x13];
				dy = pos[1] - p[0x14];
				dz = pos[2] - p[0x15];
				d = sqrt(dz * dz + dy * dy + dx * dx);
				if (d <= range) {
					best -= 70.0f / d;
				}
			}
		}
	}
	return best;
}

/* 0x4d31d0..0x4d3330 cut_combat_arena (part 2) */

/* ADDRESS: GOLDTL 0x004d31d0 */
/* ADDRESS: GOLD 0x004d2170 */
/* ADDRESS: GOLDDETL 0x004c04c0 */
/* ADDRESS: GOLDDE 0x004d2170 */
int gm_FindBestBalancedTile(
	char* self,
	int centerColumn,
	int centerRow,
	int searchRadius,
	unsigned int* resultColumn,
	unsigned int* resultRow
)
{
	char* map;
	float best;
	float f;
	int i;
	int k = 0;
	int r;
	int c;
	int n;
	int d;
	int lo;
	int hi;
	int row_hi;

	map = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	i = 0;
	best = 1e9f;
	if (searchRadius > 0) {
		k = centerRow;
		do {
			row_hi = *(int*) (map + 0x20) - 1 < i + centerRow ? *(int*) (map + 0x20) - 1 : i + centerRow;
			lo = k < 0 ? 0 : k;
			r = lo;
			if (r <= row_hi) {
				n = centerRow - r;
				do {
					d = i - abs(n);
					hi = *(int*) (map + 0x20) - 1 < centerColumn + d ? *(int*) (map + 0x20) - 1 : centerColumn + d;
					lo = centerColumn - d;
					lo = lo < 0 ? 0 : lo;
					for (c = lo; c <= hi; c++) {
						int cell = *(int*) (*(char**) (map + 0x24) + (*(int*) (map + 0x20) * r + c) * 0x1c);
						if (cell != 0 && cell != 0xd) {
							f = gm_ScorePositionBalance(
								self,
								c,
								r,
								(float) searchRadius * *(float*) (map + 0x10) * 2.0f
							);
							if (f < best) {
								best = f;
								*resultColumn = c;
								*resultRow = r;
							}
						}
					}
					r++;
					n--;
				} while (r <= row_hi);
			}
			i++;
			k--;
		} while (i < searchRadius);
	}
	if (best != 1e9f) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004d3330 */
/* ADDRESS: GOLDDETL 0x004c0620 */
/* ADDRESS: GOLDDE 0x004d22d0 */
int gm_FindBestCombatCell(
	char* self,
	int centerCol,
	int centerRow,
	int searchRadius,
	unsigned int* outCol,
	unsigned int* outRow
)
{
	char* map;
	int* dimension;
	float* cell_scale;
	char** cells;
	float best;
	float f;
	int i;
	int r;
	int c;
	int d;
	int hi;
	int row_hi;
	int cell;

	map = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	dimension = (int*) (map + 0x20);
	cell_scale = (float*) (map + 0x10);
	cells = (char**) (map + 0x24);
	i = 0;
	best = 0.0f;
	for (; i < searchRadius; i++) {
		row_hi = __min(*dimension - 1, i + centerRow);
		for (r = __max(0, centerRow - i); r <= row_hi; r++) {
			d = i - abs(centerRow - r);
			hi = __min(*dimension - 1, centerCol + d);
			for (c = __max(0, centerCol - d); c <= hi; c++) {
				cell = *(int*) (*cells + (*dimension * r + c) * 0x1c);
				if (cell != 0 && cell != 0xd) {
					f = gm_ScorePositionBalance(self, c, r, (float) searchRadius * *cell_scale * 2.0f);
					if (f > best) {
						best = f;
						*outCol = c;
						*outRow = r;
					}
				}
			}
		}
	}
	if (best != 0.0f && best > 5.0f) {
		return 1;
	}
	return 0;
}
#undef SCENE_CTX_STRIDE

/* 0x4d34b0..0x4d36b0 d3_node_queries */
/* Entity of a scene object. */

/* --- d3_CollectEscapePointsCallback.c --- */
/* ADDRESS: GOLDDETL 0x004c07a0 */
/* ADDRESS: GOLDDE 0x004d2450 */
char d3_CollectEscapePointsCallback(char* name, char** arr)
{
	if (strcmpi(name, "sp_ESCAPE") == 0) {
		arr[d3_CollectedNodeCount] = name;
		d3_CollectedNodeCount++;
	}
	return 1;
}

/* --- d3_FindNearestEscapeNode.c --- */
/* ADDRESS: GOLDDETL 0x004c07e0 */
/* ADDRESS: GOLDDE 0x004d2490 */
char* d3_FindNearestEscapeNode(ENTITY_SLOT* e)
{
	float best;
	float pos[4];
	char* list[32];
	char* res;
	char* c;
	float dx;
	float dy;
	float dz;
	float d;
	int i;

	res = 0;
	best = 1000000.0f;
	d3_CollectedNodeCount = 0;
	d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 0xc0, d3_CollectEscapePointsCallback, list);
	c = *(char**) (e->character_instance.p + 0x34);
	d3_TransformPoint(c, c + 0x4c, pos);
	for (i = 0; i < d3_CollectedNodeCount; i++) {
		c = list[i];
		dx = pos[0] - *(float*) (c + 0x4c);
		dy = pos[1] - *(float*) (c + 0x50);
		dz = pos[2] - *(float*) (c + 0x54);
		d = sqrt(dz * dz + dy * dy + dx * dx);
		if (d < best) {
			best = d;
			res = c;
		}
	}
	return res;
}

/* --- d3_CollectEnemyWareNode.c --- */
/* ADDRESS: GOLD 0x004d2550 */
/* ADDRESS: GOLDDETL 0x004c08a0 */
/* ADDRESS: GOLDDE 0x004d2550 */
char d3_CollectEnemyWareNode(char* node, char* entity)
{
	unsigned short* w;

	w = *(unsigned short**) (entity + 0x16c);
	if (strncmp(node, "WARE_", 5) == 0 && *(int*) (*(char**) (node + SCENE_ENTITY_OFF) + 0xa) != *w) {
		cut_combat_Globals.d3_CollectedNodes[d3_CollectedNodeCount] = node;
		d3_CollectedNodeCount++;
	}
	return 1;
}

/* --- d3_FindNearestEnemyWare.c --- */
/* ADDRESS: GOLDDETL 0x004c08f0 */
/* ADDRESS: GOLDDE 0x004d25a0 */
char* d3_FindNearestEnemyWare(ENTITY_SLOT* e)
{
	float best;
	float pos[4];
	char* res;
	char* c;
	float dx;
	float dy;
	float dz;
	float d;
	int i;

	res = 0;
	best = 1000000.0f;
	d3_CollectedNodeCount = 0;
	d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 0x40, d3_CollectEnemyWareNode, e);
	c = *(char**) (e->character_instance.p + 0x34);
	d3_TransformPoint(c, c + 0x4c, pos);
	for (i = 0; i < d3_CollectedNodeCount; i++) {
		c = cut_combat_Globals.d3_CollectedNodes[i];
		dx = pos[0] - *(float*) (c + 0x4c);
		dy = pos[1] - *(float*) (c + 0x50);
		dz = pos[2] - *(float*) (c + 0x54);
		d = sqrt(dz * dz + dy * dy + dx * dx);
		if (d < best) {
			best = d;
			res = c;
		}
	}
	return res;
}

/* --- d3_CollectConquerNode.c --- */
/* d3_CollectConquerNode: register the game in the pending table unless it exists. */
/* ADDRESS: GOLD 0x004d2650 */
/* ADDRESS: GOLDTL 0x004d36b0 */
/* ADDRESS: GOLDDETL 0x004c09a0 */
/* ADDRESS: GOLDDE 0x004d2650 */
char d3_CollectConquerNode(int node)
{
	int index;

	if (strncmp((char*) node, "sp_CONQUER", 0xa) == 0) {
		index = *&d3_CollectedNodeCount;
		*(int*) ((int) &cut_combat_Globals.d3_CollectedNodes + index * 4) = node;
		*&d3_CollectedNodeCount = index + 1;
	}
	return 1;
}

/* 0x4d36e0 d3_FindNearestConquerNode */
/* ADDRESS: GOLDTL 0x004d36e0 */
/* ADDRESS: GOLDDETL 0x004c09d0 */
/* ADDRESS: GOLDDE 0x004d2680 */
char* d3_FindNearestConquerNode(char* e)
{
	float best;
	float pos[4];
	char* res;
	char* c;
	float dx;
	float dy;
	float dz;
	float d;
	int i;

	best = 1000000.0f;
	res = 0;
	i = 0;
	d3_CollectedNodeCount = 0;
	d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 0x40, d3_CollectConquerNode, e);
	c = *(char**) (((ENTITY_SLOT*) e)->character_instance.p + 0x34);
	d3_TransformPoint(c, c + 0x4c, pos);
	for (; i < d3_CollectedNodeCount; i++) {
		c = cut_combat_Globals.d3_CollectedNodes[i];
		dx = pos[0] - *(float*) (c + 0x4c);
		dy = pos[1] - *(float*) (c + 0x50);
		dz = pos[2] - *(float*) (c + 0x54);
		d = sqrt(dz * dz + dy * dy + dx * dx);
		if ((*(char**) ((c) + SCENE_ENTITY_OFF)) != 0 &&
			gm_EntitiesDifferByOwnerPtr(e, (*(char**) ((c) + SCENE_ENTITY_OFF)))) {
			d = d * 10.0;
		}
		else if (
			(*(char**) ((c) + SCENE_ENTITY_OFF)) != 0 &&
			!gm_EntitiesDifferByOwnerPtr(e, (*(char**) ((c) + SCENE_ENTITY_OFF))) &&
			(*(char**) ((c) + SCENE_ENTITY_OFF)) != e
		) {
			d = d * 15.0;
		}
		else if ((*(char**) ((c) + SCENE_ENTITY_OFF)) != 0) {
			d = d * 25.0;
		}
		if (d < best) {
			best = d;
			res = c;
		}
	}
	if ((*(char**) ((res) + SCENE_ENTITY_OFF)) == e) {
		res = 0;
	}
	return res;
}

/* 0x4d3800 cut_InitCombatActionWeights */
/* --- cut_InitCombatActionWeights.c --- */
/* Seed the 6x6 control-point lattice, run the cumulative edge interpolation
 * and clear the duplicate corners where the rows meet. */
/* ADDRESS: GOLDTL 0x004d3800 */
/* ADDRESS: GOLDDETL 0x004c0af0 */
/* ADDRESS: GOLDDE 0x004d27a0 */
/* ADDRESS: GOLD 0x004d27a0 */
void cut_InitCombatActionWeights(void)
{
	int i;
	int j;
	int k;
	int n;
	float (*g)[5][6];

	g = (float (*)[5][6]) cut_CombatActionWeights;
	memset(cut_CombatActionWeights, 0, 0x2d0);
	g[0][0][0] = 10.0f;
	g[0][0][1] = 10.0f;
	g[0][0][4] = 30.0f;
	g[0][0][5] = 50.0f;
	g[0][1][0] = 40.0f;
	g[0][1][1] = 20.0f;
	g[0][1][4] = 20.0f;
	g[0][1][5] = 20.0f;
	g[0][2][0] = 80.0f;
	g[0][2][1] = 20.0f;
	g[0][2][4] = 0.0f;
	g[0][2][5] = 0.0f;
	g[0][3][0] = 70.0f;
	g[0][3][1] = 30.0f;
	g[0][3][4] = 0.0f;
	g[0][3][5] = 0.0f;
	g[0][4][0] = 50.0f;
	g[0][4][1] = 50.0f;
	g[0][4][4] = 0.0f;
	g[0][4][5] = 0.0f;
	g[1][0][0] = 10.0f;
	g[1][0][1] = 10.0f;
	g[1][0][4] = 30.0f;
	g[1][0][5] = 50.0f;
	g[1][1][0] = 80.0f;
	g[1][1][1] = 20.0f;
	g[1][1][4] = 0.0f;
	g[1][1][5] = 0.0f;
	g[1][2][0] = 80.0f;
	g[1][2][1] = 20.0f;
	g[1][2][4] = 0.0f;
	g[1][2][5] = 0.0f;
	g[1][3][0] = 60.0f;
	g[1][3][1] = 40.0f;
	g[1][3][4] = 0.0f;
	g[1][3][5] = 0.0f;
	g[1][4][0] = 50.0f;
	g[1][4][1] = 50.0f;
	g[1][4][4] = 0.0f;
	g[1][4][5] = 0.0f;
	g[2][0][0] = 5.0f;
	g[2][0][2] = 5.0f;
	g[2][0][4] = 20.0f;
	g[2][0][5] = 70.0f;
	g[2][1][0] = 50.0f;
	g[2][1][2] = 10.0f;
	g[2][1][4] = 20.0f;
	g[2][1][5] = 20.0f;
	g[2][2][0] = 80.0f;
	g[2][2][2] = 20.0f;
	g[2][2][4] = 0.0f;
	g[2][2][5] = 0.0f;
	g[2][3][0] = 70.0f;
	g[2][3][2] = 30.0f;
	g[2][3][4] = 0.0f;
	g[2][3][5] = 0.0f;
	g[2][4][0] = 50.0f;
	g[2][4][2] = 50.0f;
	g[2][4][4] = 0.0f;
	g[2][4][5] = 0.0f;
	g[3][0][0] = 20.0f;
	g[3][0][2] = 80.0f;
	g[3][0][4] = 0.0f;
	g[3][0][5] = 0.0f;
	g[3][1][0] = 30.0f;
	g[3][1][2] = 70.0f;
	g[3][1][4] = 0.0f;
	g[3][1][5] = 0.0f;
	g[3][2][0] = 40.0f;
	g[3][2][2] = 60.0f;
	g[3][2][4] = 0.0f;
	g[3][2][5] = 0.0f;
	g[3][3][0] = 60.0f;
	g[3][3][2] = 40.0f;
	g[3][3][4] = 0.0f;
	g[3][3][5] = 0.0f;
	g[3][4][0] = 70.0f;
	g[3][4][2] = 30.0f;
	g[3][4][4] = 0.0f;
	g[3][4][5] = 0.0f;
	g[4][0][0] = 20.0f;
	g[4][0][2] = 0.0f;
	g[4][0][4] = 10.0f;
	g[4][0][5] = 70.0f;
	g[4][1][0] = 30.0f;
	g[4][1][2] = 0.0f;
	g[4][1][4] = 20.0f;
	g[4][1][5] = 50.0f;
	g[4][2][0] = 100.0f;
	g[4][2][2] = 0.0f;
	g[4][2][4] = 0.0f;
	g[4][2][5] = 0.0f;
	g[4][3][0] = 100.0f;
	g[4][3][2] = 0.0f;
	g[4][3][4] = 0.0f;
	g[4][3][5] = 0.0f;
	g[4][4][0] = 100.0f;
	g[4][4][2] = 0.0f;
	g[4][4][4] = 0.0f;
	g[4][4][5] = 0.0f;
	g[5][0][0] = 20.0f;
	g[5][0][2] = 0.0f;
	g[5][0][4] = 10.0f;
	g[5][0][5] = 70.0f;
	g[5][1][0] = 30.0f;
	g[5][1][2] = 0.0f;
	g[5][1][4] = 20.0f;
	g[5][1][5] = 50.0f;
	g[5][2][0] = 100.0f;
	g[5][2][2] = 0.0f;
	g[5][2][4] = 0.0f;
	g[5][2][5] = 0.0f;
	g[5][3][0] = 100.0f;
	g[5][3][2] = 0.0f;
	g[5][3][4] = 0.0f;
	g[5][3][5] = 0.0f;
	g[5][4][0] = 100.0f;
	g[5][4][2] = 0.0f;
	g[5][4][4] = 0.0f;
	g[5][4][5] = 0.0f;

	for (i = 0; i < 6; i++) {
		for (j = 0; j < 5; j++) {
			for (k = 0; k < 6; k++) {
				g[i][j][k] *= 0.01;
				if (k != 0) {
					g[i][j][k] += g[i][j][k - 1];
				}
			}
		}
	}
	for (i = 0; i < 6; i++) {
		for (j = 0; j < 5; j++) {
			for (k = 0; k < 6; k++) {
				for (n = k + 1; n < 6; n++) {
					if (g[i][j][n] == g[i][j][k]) {
						g[i][j][n] = 0.0f;
					}
				}
			}
		}
	}
}

/* 0x4d3c60 cut_GetCombatActionWeights */
/* ADDRESS: GOLD 0x004d2c00 */
/* ADDRESS: GOLDTL 0x004d3c60 */
/* ADDRESS: GOLDDETL 0x004c0f50 */
/* ADDRESS: GOLDDE 0x004d2c00 */
int cut_GetCombatActionWeights(int id)
{
	char* e;
	unsigned char flags;
	float sum_lo;
	float sum_hi;
	float ratio;
	float pos[4];
	int mode;
	int band;
	int i;
	int cnt;
	int ent;

	flags = *(unsigned char*) ((char*) cut_ActiveBattleContext + 0x7c);
	mode = 6;
	if ((flags & 1) != 0 && (int) cut_CombatDefenderEntity == id) {
		mode = 0;
	}
	else if ((flags & 1) != 0 && (int) cut_CombatAttackerEntity == id) {
		mode = 1;
	}
	else if ((flags & 2) != 0 && (int) cut_CombatDefenderEntity == id) {
		mode = 2;
	}
	else if ((flags & 2) != 0 && (int) cut_CombatAttackerEntity == id) {
		mode = 3;
	}
	else if ((flags & 4) != 0 && (int) cut_CombatDefenderEntity == id) {
		mode = 4;
	}
	else if ((flags & 4) != 0 && (int) cut_CombatAttackerEntity == id) {
		mode = 5;
	}
	sum_lo = 0.0f;
	for (i = 0x20; i < 0x30; i++) {
		ent = *(int*) ((char*) cut_ActiveBattleContext + i * 4);
		if (ent != -1) {
			e = (char*) gm_LookupEntityRecordIn32SlotTable(ent);
			if (e[8] != 0 && e[8] != 4) {
				sum_lo = (gm_CalcCombatStrength(e) + sum_lo);
			}
		}
	}
	sum_hi = 0.0f;
	for (i = 0x30; i < 0x40; i++) {
		ent = *(int*) ((char*) cut_ActiveBattleContext + i * 4);
		if (ent != -1) {
			e = (char*) gm_LookupEntityRecordIn32SlotTable(ent);
			if (e[8] != 0 && e[8] != 4) {
				sum_hi = (gm_CalcCombatStrength(e) + sum_hi);
			}
		}
	}
	cnt = 0;
	for (i = 0; i < cut_CombatUnitCount; i++) {
		if (strstr((char*) *(int*) ((char*) cut_combat_Globals.d3_CombatFlagObjects + i * 4), "sp_CONQUER")) {
			ent = *(int*) ((char*) cut_combat_Globals.d3_CombatFlagObjects + i * 4);
			d3_TransformPoint((char*) ent, (char*) (ent + 0x4c), pos);
			ent = *(int*) (*(int*) ((char*) cut_combat_Globals.d3_CombatFlagObjects + i * 4) + SCENE_ENTITY_OFF);
			if (ent != 0 && *(int*) (ent + 0x16c) == (int) cut_CombatDefenderEntity) {
				cnt++;
			}
		}
	}
	if (id == (int) cut_CombatDefenderEntity) {
		ratio = sum_hi / sum_lo;
	}
	else {
		ratio = sum_lo / sum_hi;
	}
	if (ratio >= 1.75f) {
		band = 4;
	}
	else if (ratio >= 1.25f) {
		band = 3;
	}
	else if (ratio >= 0.75f) {
		band = 2;
	}
	else if (ratio >= 0.5f) {
		band = 1;
	}
	else {
		band = 0;
	}
	if (id == (int) cut_CombatAttackerEntity) {
		if (cnt == 1) {
			band = cnt;
		}
		else {
			if (cnt == 2 || cnt == 3) {
				band = 0;
			}
		}
	}
	return (band + mode * 5) * 0x18 + (int) cut_CombatActionWeights;
}

/* 0x4d3e90..0x4d4700 cut_combat */
/* --- cut_ScoreCombatUnitMode.c --- */
/* ADDRESS: GOLDTL 0x004d3e90 */
/* ADDRESS: GOLDDETL 0x004c1180 */
/* ADDRESS: GOLDDE 0x004d2e30 */
/* ADDRESS: GOLD 0x004d2e30 */
float cut_ScoreCombatUnitMode(void* obj, unsigned int mode)
{
	float r;
	int n;

	r = 0.0f;
	switch (mode) {
	case 0: {
		float f;
		if (*((char*) obj + 0x1c4) == 0) {
			f = 1.0f;
		}
		else {
			f = 0.5f;
		}
		n = *(int*) ((char*) gm_GetEquippedCombatGear(obj) + 0x58);
		if ((n == 1 || n == 2) && *(int*) (gm_FindEntityActiveItem(obj) + 0x20) <= 0) {
			f = 0.2f;
		}
		return gm_CalcCombatStrength(obj) * f;
	}
	case 1: {
		float f;
		if (*((char*) obj + 0x1c4) == 1) {
			f = 1.0f;
		}
		else if (*((char*) obj + 0x1c4) == 0) {
			f = 0.4f;
		}
		else {
			f = 0.5f;
		}
		n = *(int*) ((char*) gm_GetEquippedCombatGear(obj) + 0x58);
		if ((n == 1 || n == 2) && *(int*) (gm_FindEntityActiveItem(obj) + 0x20) <= 0) {
			f = 1.0f;
		}
		return f / gm_CalcCombatStrength(obj);
	}
	case 2:
		if (*((char*) obj + 0x1c4) != 2) {
			return 0.5f;
		}
		r = 1.0f;
		break;
	case 4:
	case 5:
		if (*((char*) obj + 0x1c4) == 2) {
			return 0.2f;
		}
		return 1.0f / gm_GetEntityHealthRatio(obj);
	case 3:
		r = 1.0f;
		break;
	}
	return r;
}

/* --- cut_AssignCombatTeamOrders.c --- */
/* ADDRESS: GOLDTL 0x004d3fe0 */
/* ADDRESS: GOLDDETL 0x004c12d0 */
/* ADDRESS: GOLDDE 0x004d2f80 */
/* ADDRESS: GOLD 0x004d2f80 */
void cut_AssignCombatTeamOrders(char* teamActor)
{
	char* rec;
	char* base;
	char* e;
	float* w;
	float best;
	float rnd;
	int n;
	float f;
	char* ent[16];
	int i;
	int k;
	int auswahl;
	int chosen;

	chosen = 0;
	n = 0;
	auswahl = 0;
	rec = 0;
	w = (float*) cut_GetCombatActionWeights((int) teamActor);
	for (i = 0; i < ((unsigned char*) cut_ActiveBattleContext)[0x30]; i++) {
		if (*(int*) ((char*) cut_ActiveBattleContext + 0x34 + i * 4) == ((ENTITY_SLOT*) teamActor)->entity_id.s32) {
			rec = cutscene_Workspace.cut_ParticipantSlots + i * 0x35c;
			break;
		}
	}
	if (teamActor == (char*) cut_CombatDefenderEntity) {
		base = (char*) cut_ActiveBattleContext + 0xc0;
	}
	else {
		base = (char*) cut_ActiveBattleContext + 0x80;
	}
	for (i = 0; i < 16; i++) {
		if (*(int*) (base + i * 4) != -1) {
			ent[i] = (char*) gm_LookupEntityRecordIn32SlotTable(*(int*) (base + i * 4));
			n++;
		}
		else {
			ent[i] = 0;
		}
	}
	if (n > 0) {
		k = n;
		do {
			rnd = gm_RandomFloat01();
			for (i = 0; i < 6; i++) {
				if (rnd <= w[i]) {
					auswahl = i;
					break;
				}
			}
			best = -1.0f;
			for (i = 0; i < 16; i++) {
				if (ent[i] != 0) {
					f = cut_ScoreCombatUnitMode(ent[i], auswahl);
					if (f > best) {
						best = f;
						chosen = i;
					}
				}
			}
			e = ent[chosen];
			if (e[0x1c4] == 0 || cut_RandFloat() > 0.25) {
				e[0x1c4] = auswahl;
				ent[chosen] = 0;
			}
			k--;
		} while (k != 0);
	}
	for (i = 0; i < 16; i++) {
		if (*(int*) (base + i * 4) != -1) {
			cut_AssignCombatUnitOrder(rec, (char*) gm_LookupEntityRecordIn32SlotTable(*(int*) (base + i * 4)));
		}
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* --- cut_AssignIdleCombatOrders.c --- */
/* ADDRESS: GOLDTL 0x004d4180 */
void cut_AssignIdleCombatOrders(char* team)
{
	char* teamSlot;
	int* base;
	int i;
	char* unit;
	ent2c* unitSlot;

	teamSlot = 0;
	for (i = 0; i < ((unsigned char*) cut_ActiveBattleContext)[0x30]; i++) {
		if (*(int*) (((unsigned char*) cut_ActiveBattleContext) + 0x34 + i * 4) == *(int*) (team + 4)) {
			teamSlot = cutscene_Workspace.cut_ParticipantSlots + i * 0x35c;
			break;
		}
	}
	if (team == ((char*) cut_CombatDefenderEntity)) {
		base = (int*) (((unsigned char*) cut_ActiveBattleContext) + 0xc0);
	}
	else {
		base = (int*) (((unsigned char*) cut_ActiveBattleContext) + 0x80);
	}
	for (i = 0; i < 16; i++) {
		if (base[i] == -1) {
			continue;
		}
		unit = (char*) gm_LookupEntityRecordIn32SlotTable(base[i]);
		if (unit == 0) {
			continue;
		}
		unitSlot = (ent2c*) gm_FindOrCreateEntitySlot((int) teamSlot, unit);
		if (unitSlot->f8 == 1 || cm_GetCommandStatus(unitSlot->f8) != 0) {
			unitSlot->f8 = -1;
			if (unitSlot->f4 == 0 &&
				*(int*) (*(char**) (((ENTITY_SLOT*) unit)->character_instance.p + 0x34) + 0x218) != 1) {
				cut_AssignCombatUnitOrder(teamSlot, unit);
			}
		}
	}
}
#endif

/* --- cut_AssignCombatUnitOrder.c --- */
/* ADDRESS: GOLD 0x004d3120 */
/* ADDRESS: GOLDTL 0x004d4250 */
/* ADDRESS: GOLDDETL 0x004c1470 */
/* ADDRESS: GOLDDE 0x004d3120 */
void cut_AssignCombatUnitOrder(char* rec, char* e)
{
	char* obj;
	char* map;
	unsigned int grid_x;
	float sampled_height;
	unsigned int grid_z;
	if (!e || !((ENTITY_SLOT*) e)->character_instance.p ||
		(e[8] && *(int*) (*(char**) (((ENTITY_SLOT*) e)->character_instance.p + 0x34) + 0x218) != 1)) {
		switch (((ENTITY_SLOT*) e)->f_1c4) {
		case 0:
			obj = (char*) gm_GetEquippedCombatGear(e);
			if (*(int*) (obj + 0x58) == 1 || *(int*) (obj + 0x58) == 2) {
				if (*(int*) (gm_FindEntityActiveItem(e) + 0x20) <= 0) {
					break;
				}
			}
			if (*(int*) (obj + 0x58) == 2) {
				map = *(char**) ((char*) d3_ActiveScene + 0xb0);
				if (d3sm_3D2SuperMap(
						(float*) map,
						(float*) (*(char**) (((ENTITY_SLOT*) e)->character_instance.p + 0x34) + 0x4c),
						(int*) &grid_x,
						(int*) &grid_z,
						&sampled_height
					)) {
					obj = (char*)
						gm_FindBestCombatCell(e, grid_x, grid_z, (500.0f / *(float*) (map + 0x10)), &grid_x, &grid_z);
					if (obj != 0) {
						cut_AssignTargetOrder(rec, e, 0, grid_x, grid_z);
						return;
					}
				}
			}
			else {
				obj = (char*) cut_FindCombatTarget(e);
				if (obj != 0) {
					cut_AssignTargetOrder(rec, e, obj, 0, 0);
					return;
				}
			}
			break;
		case 5:
			obj = d3_FindNearestEscapeNode((ENTITY_SLOT*) e);
			if (obj != 0) {
				gm_IssueEscapeOrder(rec, e, obj);
				return;
			}
			break;
		case 1:
			obj = d3_FindNearestEnemyWare((ENTITY_SLOT*) e);
			if (obj != 0) {
				he_QueueTradeWareCommand(rec, e, obj);
				return;
			}
			break;
		case 2:
			obj = d3_FindNearestConquerNode(e);
			if (obj != 0) {
				cut_AssignConquerTarget(rec, e, obj);
				return;
			}
			break;
		case 4:
			cut_AssignGuardOrder(rec, e);
			return;
		case 3:
			cut_SendExitSlotCommand(rec, e);
			break;
		}
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* --- cut_UpdateCombatTeamOrders.c --- */
/* ADDRESS: GOLDTL 0x004d4430 */
void cut_UpdateCombatTeamOrders(COMBAT_TEAM* team)
{
	int i;
	int attack;
	int* members;
	char* unit;
	char* target;
	char* node;
	COMBAT_ORDER* order;
	int map;
	int col;
	int row;
	float height;
	float pos[4]; /* native frame has one more word than three floats */

	if (cut_DuelTurnCounter < 1) {
		return;
	}
	for (i = 0; i < 16; i++) {
		if (cut_DuelTurnCounter > 1) {
			if (team->orders[i].kind == 3 || team->orders[i].kind == 4) {
				continue;
			}
			if (team->orders[i].kind == 2) {
				if (((char*) gm_LookupEntityRecordIn32SlotTable(team->orders[i].target))[8] == 0) {
					team->orders[i].id = -1;
					team->orders[i].kind = 0;
				}
			}
			else {
				team->orders[i].id = -1;
				team->orders[i].kind = 0;
			}
		}
		else {
			team->orders[i].id = -1;
			team->orders[i].kind = 0;
		}
	}

	if (cut_ActivePlayerEntity == cut_CombatDefenderEntity) {
		members = (int*) ((char*) cut_ActiveBattleContext + 0xc0);
	}
	else {
		members = (int*) ((char*) cut_ActiveBattleContext + 0x80);
	}
	for (i = 0; i < 16; i++) {
		if (members[i] == -1) {
			continue;
		}
		unit = (char*) gm_LookupEntityRecordIn32SlotTable(members[i]);
		gm_FindOrCreateEntitySlot((int) team, unit);
		attack = 1;
		if ((int) (gm_GetEntityHealthRatio(unit) * 100.0) < 20 && (unsigned short) gm_RandomMod(100) > 30) {
			attack = 0;
		}
		if (attack) {
			target = cut_FindCombatTarget(unit);
			if (target != 0) {
				order = (COMBAT_ORDER*) gm_FindOrCreateEntitySlot((int) team, unit);
				order->id = ((ENTITY_SLOT*) unit)->entity_id.s32;
				order->kind = 2;
				order->target = *(int*) (target + 4);
			}
		}
		else {
			map = *(int*) (d3_ActiveScene + 0xb0);
			node = d3_FindNearestEscapeNode((ENTITY_SLOT*) unit);
			d3_TransformPoint(node, node + 0x4c, pos);
			if (d3sm_3D2SuperMap((float*) map, pos, &col, &row, &height) == 0) {
				order = (COMBAT_ORDER*) gm_FindOrCreateEntitySlot((int) team, unit);
				order->id = ((ENTITY_SLOT*) unit)->entity_id.s32;
				order->kind = 3;
				order->target = col;
				order->target_y = row;
			}
		}
	}
}

/* --- cut_RunCombatTickLoop.c --- */
/* ADDRESS: GOLDTL 0x004d45c0 */
void cut_RunCombatTickLoop(int dur)
{
	int start;

	start = cut_CurrentTick;
	if (main_RunFrameLoop((int) cut_RunCombatTickLoop, 0x7d6c6) != 0) {
		do {
			d3_UpdateCameraAtScreenEdges();
			cut_UpdateCombatHoverTarget();
			cut_UpdateActiveBombs();
			d3_UpdateMineExplosions();
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || cut_CurrentTick >= start + dur) {
				d2_DialogCloseRequested = 1;
			}
			cut_UpdateCombatEffects();
		} while (main_RunFrameLoop((int) cut_RunCombatTickLoop, 0x7d6c6) != 0);
	}
}

/* --- cut_RunBattleFrameLoop.c --- */
/* ADDRESS: GOLDTL 0x004d4640 */
void cut_RunBattleFrameLoop(char* context)
{
	struct BATTLE_UNIT_SLOT* s;
	ENTITY_SLOT* r;
	int busy;
	int i;

	while (cut_CombatCancelledEntity == 0 && main_RunFrameLoop((int) cut_RunBattleFrameLoop, 0x7d6c6) != 0) {
		d3_UpdateCameraAtScreenEdges();
		busy = 0;
		for (i = 0; i < 16; i++) {
			s = (struct BATTLE_UNIT_SLOT*) (context + 0x94) + i;
			if (s->active != 0 && s->id != -1) {
				r = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(s->id);
				if (r != 0 && r->character_instance.p != 0 && *(int*) (r->character_instance.p + 0x128) != 0) {
					busy = 1;
					break;
				}
			}
		}
		if (cut_UpdateActiveBombs() != 0) {
			busy = 1;
		}
		if (d3_UpdateMineExplosions() != 0) {
			busy = 1;
		}
		cut_UpdateCombatEffects();
		if (busy == 0) {
			d2_DialogCloseRequested = 1;
		}
	}
}
#endif

/* --- ch_RunDeathFallAction.c --- */
/* ADDRESS: GOLDTL 0x004d4700 */
/* ADDRESS: GOLDDETL 0x004c1650 */
/* ADDRESS: GOLDDE 0x004d3300 */
/* ADDRESS: GOLD 0x004d3300 */
int ch_RunDeathFallAction(char* e)
{
	float rot[3];
	int h;

	rot[0] = 0.0f;
	rot[1] = 0.0f;
	rot[2] = 0.0f;
	rot[1] = cut_RandMod(0x168) * 3.1415927f * 0.005555555555555556;
	sb_PlayVoice(0, "Koerperfaellt", 1, 63, 127, 0, 0);
	h = (int)
		d3_CreateSceneModelObject(0, (float*) (*(char**) (*(char**) (e + 0x14) + 0x34) + 0x4c), rot, "ub_Blutlache");
	return d3_ApplyObjectAnimation((char*) h, "sonstiges\\ub_Blutlache.baf", 0x12);
}

/* 0x4d4790 cut_HandleUnitDefeat */
/* ADDRESS: GOLD 0x004d3390 */
/* ADDRESS: GOLDTL 0x004d4790 */
/* ADDRESS: GOLDDETL 0x004c16e0 */
/* ADDRESS: GOLDDE 0x004d3390 */
int cut_HandleUnitDefeat(char* e)
{
	char buf[0x100];
	char* p;
	char* q;

	gm_GetEquippedCombatGear(e);
	if (gm_GetEntityHealthRatio(e) < 0.05) {
		d3_SpawnBlutEffect(
			*(int*) (*(char**) (e + 0x184) + 0x34),
			0x40,
			0x3e800000,
			0x3dcccccd,
			0x3e0f5c29,
			0x425c0000
		);
		ch_CancelActionQueue(*(char**) (e + 0x184));
		p = ch_CreateQueuedAction(*(char**) (e + 0x184), (int (*)(void)) ch_RunDeathFallAction, 0x14, 0x36, 1);
		strcpy(p + 0xf0, "kampf/todumfallen");
		e[8] = 0;
		(*(COMBAT_OBJECT_VIEW**) (*(char**) (e + 0x184) + 0x34))->scene_kind = 0;
		sb_PlayVoice(0, "Schmerzschrei", 1, 0x3f, 0x7f, 0, 0);
		if (cut_RandMod(100) > 50) {
			*(int*) (e + 0x24) = (-(int) *(float*) (e + 0x1c) - 20.0);
			io_FormatTextBuffer(buf, 0x1181, *(unsigned short*) e);
		}
		else {
			*(int*) (e + 0x24) = (10.0 - (int) *(float*) (e + 0x1c));
			io_FormatTextBuffer(buf, 0x1182, *(unsigned short*) e);
		}
		q = *(char**) (e + 0x1ac);
		if (q != 0) {
			d3_ApplyWorldTransformToObject(
				q,
				*(char**) (*(char**) (e + 0x184) + 0x34) + 0x4c,
				*(char**) (*(char**) (e + 0x184) + 0x34) + 0x18c
			);
			d3_SetObjectVisible(q, 1);
			*(char**) (e + 0x1ac) = 0;
			*(int*) (d3_GetObjectEntity(q) + 0xa) = *cut_CombatAttackerEntity;
		}
		d2_ShowStatusBanner(buf);
		return 1;
	}
	return 0;
}

/* 0x4d4950..0x4d4ec0 cut_combat */
/* --- gm_ResolveDuelHit.c --- */
/* ADDRESS: GOLDTL 0x004d4950 */
/* ADDRESS: GOLDDETL 0x004c18a0 */
/* ADDRESS: GOLDDE 0x004d3550 */
/* ADDRESS: GOLD 0x004d3550 */
void gm_ResolveDuelHit(int action_context)
{
	char* attacker;
	unsigned short* target;
	WEAPON_SPEC* attacker_weapon;
	WEAPON_SPEC* target_weapon;
	int weapon_in_range;
	int hit_timer;
	char animations[2][0x20] = {"kampf/arm_greifen", "kampf/bauch_greifen"};
	char message[0x100];
	int active_item;
	int animation_action;
	int sound_roll;

	attacker = *(char**) (action_context + 0x180);
	target = *(unsigned short**) (action_context + 0x17c);
	hit_timer = *(int*) (action_context + 0x184);
	weapon_in_range = 1;
	target_weapon = (WEAPON_SPEC*) gm_GetEquippedCombatGear((char*) target);
	attacker_weapon = (WEAPON_SPEC*) gm_GetEquippedCombatGear(attacker);
	d3sm_GetObjectSuperMap((char*) *(int*) ((char*) target + 0x184));
	if (!attacker_weapon ||
		attacker_weapon->f_c <
			gm_CalcEntityFlatDistance(attacker, (char*) *(unsigned int*) (*(int*) ((char*) target + 0x184) + 0x34))) {
		hit_timer = 0;
		weapon_in_range = 0;
	}
	if (*(int*) ((char*) cut_ActivePlayerEntity + 4) == cut_CombatActive &&
		(attacker_weapon->f_58 == 1 || attacker_weapon->f_58 == 2)) {
		active_item = (int) gm_FindEntityActiveItem(attacker);
		if (active_item) {
			int cleared_item_state;
			cleared_item_state = -1;
			cm_BeginPacketFieldDelta((char*) active_item, *(int*) (active_item + 2));
			cm_AppendPacketFieldValue(4, 1, (active_item - (int) cm_AttrDeltaBase) + 0x20, &cleared_item_state);
			cm_RequestChangeAttribute();
		}
	}
	if (hit_timer) {
		sound_roll = cut_RandMod(10);
		if (*(unsigned short**) ((char*) target + 0x16c) == *(unsigned short* volatile*) &cut_CombatDefenderEntity) {
			d3_ScheduleActionTimer((char*) target, hit_timer, 1);
		}
		else {
			d3_ScheduleActionTimer((char*) target, hit_timer, 2);
		}
		if (sound_roll > 8) {
			if (*(int*) (action_context + 0x188) != *(int*) ((int) cut_CombatDefenderEntity + 4)) {
				d3snd_QueueSound(*target, cut_AttackerPainSampleBank, "_K_C2C_SCHMERZ", -1, 500);
			}
			else {
				d3snd_QueueSound(*target, cut_DefenderPainSampleBank, "_K_C2C_SCHMERZ", -1, 500);
			}
		}
		else if (sound_roll > 5) {
			sb_PlayVoice((char*) 0, "Schmerzschrei", 1, 0x3f, 0x7f, 0, 0);
		}
	}
	if (!*((char*) target + 8)) {
		return;
	}
	if (!attacker[8]) {
		return;
	}
	if (!weapon_in_range) {
		return;
	}
	if (attacker_weapon->f_0 == 0x156 || attacker_weapon->f_0 == 0x158) {
		if (hit_timer) {
			sb_PlayVoice(0, "Treffer", 1, 0x3f, 0x7f, 0, 0);
		}
		else {
			sb_PlayVoice(*(char**) cut_SwordSampleBank, "Daneben_s", 1, 0x3f, 0x7f, 0, 0);
		}
	}
	else if (attacker_weapon->f_0 == 0x154 || attacker_weapon->f_0 == 0x16e || attacker_weapon->f_0 == 0x172) {
		if (hit_timer) {
			sb_PlayVoice(0, "Treffer", 1, 0x3f, 0x7f, 0, 0);
		}
		else {
			sb_PlayVoice(*(char**) cut_DaggerSampleBank, "Daneben_s", 1, 0x3f, 0x7f, 0, 0);
		}
	}
	else if (attacker_weapon->f_0 == 0x15e) {
		sb_PlayVoice(*(char**) cut_PistolSampleBank, "schuss_s", 1, 0x3f, 0x7f, 0, 0);
	}
	else {
		if (attacker_weapon->f_0 == 0x160) {
			if (!hit_timer) {
				goto draw;
			}
		}
		else if (attacker_weapon->f_0) {
			goto draw;
		}
		sb_PlayVoice(0, "Treffer", 1, 0x3f, 0x7f, 0, 0);
	}
draw:
	if (cut_HandleUnitDefeat((char*) target)) {
		return;
	}
	if (hit_timer) {
		d3_SpawnBlutEffect(
			*(unsigned int*) (*(int*) ((char*) target + 0x184) + 0x34),
			0x40,
			0x3e800000,
			0x3dcccccd,
			0x3e0f5c29,
			0x425c0000
		);
		animation_action = *(int*) (*(int*) ((char*) target + 0x184) + 0x128);
		if (!animation_action || *(char*) (animation_action + 9) == ';') {
			ch_CancelActionQueue((char*) *(int*) ((char*) target + 0x184));
			ch_NewAnimationAction(*(unsigned int*) ((char*) target + 0x184), animations[cut_RandMod(2)], 1, 1.4f);
		}
		if (attacker_weapon->f_0 == 0x16e) {
			*((char*) target + 8) = 4;
			io_FormatTextBuffer(message, 0x1188, target_weapon->f_54, *target);
			d2_ShowStatusBanner(message);
			return;
		}
	}
	else {
		animation_action = *(int*) (*(int*) ((char*) target + 0x184) + 0x128);
		if (!animation_action || *(char*) (animation_action + 9) == ';') {
			ch_CancelActionQueue((char*) *(int*) ((char*) target + 0x184));
			if (attacker_weapon->f_0 != 0x15e && attacker_weapon->f_0 != 0x160) {
				ch_NewAnimationAction(*(unsigned int*) ((char*) target + 0x184), "kampf/stich_abwehr", 1, 1.4f);
				return;
			}
			ch_NewAnimationAction(*(unsigned int*) ((char*) target + 0x184), "kampf/ausweichen_seite", 1, 1.4f);
			return;
		}
	}
}

/* --- cut_FinishBombThrow.c --- */
/* ADDRESS: GOLDTL 0x004d4d80 */
/* ADDRESS: GOLDDETL 0x004c1cd0 */
/* ADDRESS: GOLDDE 0x004d3980 */
/* ADDRESS: GOLD 0x004d3980 */
void cut_FinishBombThrow(char* action_context)
{
	char* obj;
	WEAPON_SPEC* rec;
	char* e;

	obj = *(char**) (action_context + 0x180);
	rec = (WEAPON_SPEC*) gm_GetEquippedCombatGear(obj);
	d3_SpawnBombObject(*(int*) (*(int*) (obj + 0x184) + 0x34) + 0x4c);
	sb_PlayVoice((void*) cut_BombSampleBank, "ZuendschnurBrennt_l_01", 3, 0x3f, 0x7f, 0, 0);
	if (*(int*) ((char*) cut_ActivePlayerEntity + 4) == cut_CombatActive) {
		if (rec->f_58 == 1 || rec->f_58 == 2) {
			e = gm_FindEntityActiveItem(obj);
			if (e != 0) {
				int v = -1;

				cm_BeginPacketFieldDelta(e, ((OBJECT_INSTANCE*) e)->entity_id.s32);
				cm_AppendPacketFieldValue(4, 1, (int) e - (int) cm_AttrDeltaBase + 0x20, &v);
				cm_RequestChangeAttribute();
			}
		}
	}
}

/* --- cut_FinishPotThrow.c --- */
/* ADDRESS: GOLD 0x004d3a30 */
/* ADDRESS: GOLDTL 0x004d4e30 */
/* ADDRESS: GOLDDETL 0x004c1d80 */
/* ADDRESS: GOLDDE 0x004d3a30 */
void cut_FinishPotThrow(char* e)
{
	char* o;
	char* q;

	o = *(char**) (e + 0x17c);
	if (*(int*) (((char*) cut_ActivePlayerEntity) + 4) == cut_CombatActive) {
		q = gm_FindEntityActiveItem(o);
		if (q != 0) {
			int v = -1;

			cm_BeginPacketFieldDelta(q, ((OBJECT_INSTANCE*) q)->entity_id.s32);
			cm_AppendPacketFieldValue(4, 1, q - cm_AttrDeltaBase + 0x20, &v);
			cm_RequestChangeAttribute();
		}
	}
	cut_SpawnBombThrow(
		(float*) (*(char**) (*(char**) (o + 0x184) + 0x34) + 0x4c),
		*(int*) (e + 0x180),
		*(int*) (e + 0x184)
	);
}

/* --- ch_HideAttachedCharacter.c --- */
/* ADDRESS: GOLD 0x004d3ac0 */
/* ADDRESS: GOLDTL 0x004d4ec0 */
/* ADDRESS: GOLDDETL 0x004c1e10 */
/* ADDRESS: GOLDDE 0x004d3ac0 */
void ch_HideAttachedCharacter(char* entity)
{
	ch_SetVisible(*(int*) (*(int*) (entity + 0x17c) + 0x184), 0);
}

/* 0x4d4ee0 cut_CollectGroundItem */

/* ADDRESS: GOLD 0x004d3ae0 */
/* ADDRESS: GOLDTL 0x004d4ee0 */
/* ADDRESS: GOLDDETL 0x004c1e30 */
/* ADDRESS: GOLDDE 0x004d3ae0 */
void cut_CollectGroundItem(char* e)
{
	char* q;
	char* o;
	char* r;

	q = *(char**) (e + 0x180);
	o = *(char**) (e + 0x17c);
	r = (char*) d3_GetObjectEntity(q);
	if (r != 0) {
		*(int*) (r + 0xa) = *cut_CombatDefenderEntity;
		*(char**) (o + 0x1ac) = q;
	}
	d3_SetSubtreeVisible((int) q, 0);
}

/* 0x4d4f30..0x4d9f20 cut_combat */
/* --- cut_ResolveCombatWinner.c --- */
typedef struct COMBAT_WORLD {
	char pad00[0x80];
	int listA[16]; /* +0x80 */
	int listB[16]; /* +0xc0 */
} COMBAT_WORLD;

typedef struct CUTSCENE_ENTITY_SLOT {
	int id;
	int f4;
	char pad8[0x24];
} CUTSCENE_ENTITY_SLOT; /* SIZE 0x2c */

/* ADDRESS: GOLDTL 0x004d4f30 */
/* ADDRESS: GOLDDETL 0x004c1e80 */
/* ADDRESS: GOLDDE 0x004d3b30 */
char* cut_ResolveCombatWinner(COMBAT_WORLD* world)
{
	int countA;
	int nB;
	int countB;
	int countC;
	char* result;
	int i;
	int n;
	int* p;
	char* rec;
	CUTSCENE_ENTITY_SLOT slot;
	CUTSCENE_ENTITY_SLOT* src;
	float out[4];

	result = 0;
	countC = 0;
	countB = 0;
	if (cut_CombatCancelledEntity != 0) {
		return (char*) cut_CombatCancelledEntity;
	}

	countA = 0;
	for (i = 0; i < 0x10; i++) {
		if (world->listA[i] != -1) {
			rec = (char*) gm_LookupEntityRecordIn32SlotTable(world->listA[i]);
			if (rec[8] != 0 && rec[8] != 4 && *(int*) (*(int*) (*(int*) (rec + 0x184) + 0x34) + 0x218) != 1) {
				countA++;
			}
		}
	}

	nB = 0;
	for (i = 0; i < 0x10; i++) {
		if (world->listB[i] != -1) {
			rec = (char*) gm_LookupEntityRecordIn32SlotTable(world->listB[i]);
			if (rec[8] != 0 && rec[8] != 4 && *(int*) (*(int*) (*(int*) (rec + 0x184) + 0x34) + 0x218) != 1) {
				nB++;
			}
		}
	}

	if (nB <= 0) {
		result = (char*) cut_CombatDefenderEntity;
	}
	else if (countA <= 0) {
		result = (char*) cut_CombatAttackerEntity;
	}

	i = 0;
	if (cut_CombatUnitCount > 0) {
		do {
			if (strstr(cut_combat_Globals.d3_CombatFlagObjects[i], "sp_CONQUER") != 0) {
				d3_TransformPoint(
					cut_combat_Globals.d3_CombatFlagObjects[i],
					cut_combat_Globals.d3_CombatFlagObjects[i] + 0x4c,
					out
				);
				countB++;
				rec = *(char**) (cut_combat_Globals.d3_CombatFlagObjects[i] + SCENE_ENTITY_OFF);
				if (rec != 0 && *(int*) (rec + 0x16c) == *(int*) &cut_CombatDefenderEntity) {
					countC++;
				}
			}
			i++;
		} while (i < cut_CombatUnitCount);
		if (countB != 0 && countC == countB) {
			result = (char*) cut_CombatAttackerEntity;
		}
	}

	if (result != 0) {
		i = 0;
		i = 0;
		n = *(unsigned char*) ((char*) cut_ActiveBattleContext + 0x30);
		if (n > 0) {
			p = (int*) ((char*) cut_ActiveBattleContext + 0x34);
			do {
				if (*p != -1) {
					break;
				}
				i++;
				p++;
			} while (i < n);
		}
		src = (CUTSCENE_ENTITY_SLOT*)
			gm_FindOrCreateEntitySlot((int) (cutscene_Workspace.cut_ParticipantSlots + i * 0x35c), result);
		slot = *src;
		slot.id = *(int*) (result + 4);
		slot.f4 = 5;
		cm_SendUpdateCutsceneEntitySlot(*(int*) (cutscene_Workspace.cut_ParticipantSlots + i * 0x35c + 0x10), &slot);
	}
	return result;
}

/* --- gm_TransferAndSellAssets.c --- */
/* ADDRESS: GOLD 0x004d3d10 */
/* ADDRESS: GOLDTL 0x004d5110 */
/* ADDRESS: GOLDDETL 0x004c2060 */
/* ADDRESS: GOLDDE 0x004d3d10 */
int gm_TransferAndSellAssets(char* bld1, char* bld2, char* entity, char* otherEntity)
{
	char* p1;
	OBJECT_INSTANCE* p2;
	OBJECT_INSTANCE* match;
	int v;
	int delay;

	p1 = (char*) gm_QueryEntities(*(int*) (bld2 + 0x5d), 2, 6, 0, 0x116);
	p2 = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (bld1 + 0x5d), 2, 6, 0, 0x2a);
	v = gm_AccumulateTyped2(otherEntity);
	v = v < 0 ? 0 : v;
	if (v >= 0x9c400) {
		v = 0x9c400;
	}
	v = (((double) cut_RandMod(0x32) * 0.001 + 0.07) * v);
	cm_RequestMoveCredits(*(int*) (entity + 4), *(int*) (otherEntity + 4), gm_ActiveTownIndex, v);
	if (p2 != 0 && p1 != 0) {
		match = (OBJECT_INSTANCE*) gm_QueryEntities(p2->children, 1, 5);
		while (match != 0) {
			delay = (((double) (cut_RandMod(0x14) + 0x50) * 0.01) * match->quantity);
			if (delay < 1) {
				delay = 1;
			}
			cm_SendSellObjekt(
				*(int*) (p1 + 2),
				p2->entity_id.s32,
				(unsigned int) (unsigned short) match->type.s16,
				delay,
				gm_ActiveTownIndex,
				0
			);
			v = (gm_GetSeasonPrice(match->type.u16, gm_ActiveTownIndex) * delay + v);
			match = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
		}
	}
	p1 = (char*) gm_GetEntityTableEntry(entity);
	if (p1 != 0) {
		*(int*) (p1 + 0x1c) += v;
	}
	return v;
}

/* --- cut_PlunderBuildingCarts.c --- */
/* Sums the price of the entities resolved from a building's three linked
 * entries and books the result on the player's record. */
/* ADDRESS: GOLD 0x004d3ea0 */
/* ADDRESS: GOLDTL 0x004d52a0 */
/* ADDRESS: GOLDDETL 0x004c21f0 */
/* ADDRESS: GOLDDE 0x004d3ea0 */
int cut_PlunderBuildingCarts(int* cutscene, char* building, int* attacker, int unusedDefender, float scale)
{
	int total;
	int i;
	int soldQty;
	float v;
	char* rec;
	char* ent;
	int* p;

	total = 0;
	if (cut_CombatDefenderEntity == 0 || cut_CombatAttackerEntity == 0) {
		return 0;
	}
	rec = (char*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x116);
	p = (int*) ((char*) cutscene + 0x100);
	for (i = 3; i != 0; i--) {
		if (*p != -1) {
			ent = (char*) gm_QueryEntities(0, 2, 7, 1, *p);
			ent = (char*) gm_QueryEntities(*(int*) (ent + 0x14), 1, 0, 0x1dd);
			ent = (char*) gm_QueryEntities(*(int*) (ent + 0x14), 1, 5);
			while (ent != 0) {
				gm_ResolveParentEntity((short*) ent);
				v = (float) *(int*) (ent + 0xe) * scale;
				if (1.0f > v) {
					v = 1.0f;
				}
				soldQty = v;
				if (rec != 0) {
					cm_SendSellObjekt(
						((OBJECT_INSTANCE*) rec)->entity_id.s32,
						*(int*) (ent + 6),
						*(unsigned short*) ent,
						soldQty,
						gm_ActiveTownIndex,
						0
					);
				}
				else {
					cm_SendSellObjekt(-1, *(int*) (ent + 6), *(unsigned short*) ent, soldQty, gm_ActiveTownIndex, 0);
				}
				total =
					(gm_GetSeasonPrice(*(unsigned short*) ent, gm_ActiveTownIndex) * (float) soldQty + (float) total);
				ent = (char*) gm_NextEntityQueryMatch();
			}
			if (rec == 0) {
				total = ((double) total * 0.5);
				cm_RequestMoveCredits(attacker[1], -1, gm_ActiveTownIndex, total);
			}
			ent = (char*) gm_GetEntityTableEntry((char*) cut_CombatDefenderEntity);
			if (ent != 0) {
				*(int*) (ent + 0x1c) += total;
			}
		}
		p++;
	}
	return total;
}

/* --- cut_GetBuildingCombatType.c --- */
typedef struct {
	char type;
	char pad[0x24c];
} Tile;
/* SIZE 0x24d */

/* ADDRESS: GOLDDETL 0x004c23a0 */
/* ADDRESS: GOLDDE 0x004d4050 */
int cut_GetBuildingCombatType(unsigned char* building)
{
	BUILDING_PROTOTYPE* tile;

	tile = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[building[0]];
	if (((char) tile->category) == 0x13) {
		return 0;
	}
	if (((char) tile->category) == 0x10) {
		return 1;
	}
	return ((char) tile->category) == 4 ? 2 : 0;
}

/* ========================================================================
 * Appended combat tail (GOLDTL 0x004d5490..0x004d9f20)
 * ======================================================================== */

typedef struct {
	int v[9];
} blk24;
/* SIZE 0x24 */

typedef struct COMBAT_CUTSCENE_DLG {
	char pad0[0xc];
	int rec;
	char pad10[4];
	int actor;
	char pad18[0x1c];
	int first;
	int second;
	char pad3c[0x40];
	unsigned char flags;
	char pad7d[3];
	int list_a[16];
	int list_b[16];
	int list_c[3];
	int owner;
} COMBAT_CUTSCENE_DLG;

/* Prototypes for tail functions not already declared in included headers */
void d2_DrawSegmentedBar(int, int, int, int);
void d2_SetElementScale(int, int);
void d2_CenterForm(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int cut_GetBuildingCombatType(unsigned char* building);
int gm_SearchTable67(int);
int gm_CalcEntityInventoryStats(char*, int*);
int d2_GetWindowListItem(int, int, int);
void d2_DestroyForm(int);
void gm_IncrementMissionActionCount(char*, int);
void cm_SendSetGebBesitzer(int, int, int);
int gm_MapEntityStatRange(int);
void cm_RequestCopyEntityData(int, int, int, int);
int gm_ConvertUnitsToAmount(int, unsigned char);
int gm_MapBuildingCatToGuildSlot(int);
int gm_CheckStatLevel(int, int);
void gm_AdjustGebaeudeCondition(char*, int);
void he_SendCmdMessage(char*, char*, char*, char*);
int cut_GetRandSeed(void);
void cut_SetRandSeed(int);
float gm_ApplyEntityHealthDelta(unsigned short, int);
void cut_SetupBattleArena(COMBAT_CUTSCENE_DLG*);
void d3_BlendSceneLightingPreset(int, int, float, int);
void cm_AppendCommandSyncField(int, int, int, int*);
unsigned int cut_RunCombatStartDialog(int dialogState);
void cut_RunTurnRound(unsigned char* cutscene, int id);
void d2_ShowCombatEndCutscene(COMBAT_CUTSCENE_DLG*);
int gm_TransferAndSellAssets(char* bld1, char* bld2, char* entity, char* otherEntity);
int cut_PlunderBuildingCarts(int* cutscene, char* building, int* attacker, int unusedDefender, float scale);
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, unsigned int text, unsigned int windowId);
float gm_GetEntityHealthRatio(char* ent);
void d3_TransformPoint(char* node, char* pt, float* out);

#pragma pack(push, 1)
typedef struct CombatStoreItem {
	unsigned short id;
	char pad2[0xa - 2];
	int owner;
	int count;
} CombatStoreItem;
#pragma pack(pop)

typedef struct CombatStoreGroup {
	char pad0[0x14];
	int first;
} CombatStoreGroup;

typedef struct CombatStoreParty {
	char pad0[0x100];
	int stores[3];
} CombatStoreParty;

/* ADDRESS: GOLDDETL 0x004c23e0 */
/* ADDRESS: GOLDDE 0x004d4090 */
int d2_DrawPartyStoreItems(int x, int y, int mode)
{
	int n;
	int total;
	int k;
	int tx;
	int lbl;
	char text[0x100];
	CombatStoreItem* e;
	int px;
	int py;

	n = 0;
	total = 0;
	for (k = 0; k < 3; k++) {
		if (((CombatStoreParty*) cut_ActiveBattleContext)->stores[k] == -1) {
			continue;
		}
		e = (CombatStoreItem*) gm_QueryEntities(0, 2, 7, 1, ((CombatStoreParty*) cut_ActiveBattleContext)->stores[k]);
		e = (CombatStoreItem*) gm_QueryEntities(((CombatStoreGroup*) e)->first, 1, 0, 0x1dd);
		e = (CombatStoreItem*) gm_QueryEntities(((CombatStoreGroup*) e)->first, 1, 5);
		for (; e != 0; e = (CombatStoreItem*) gm_NextEntityQueryMatch()) {
			if (mode != 0 && (mode != 1 || e->owner != gm_LocalPlayerSlot) &&
				(mode != 2 || e->owner == gm_LocalPlayerSlot)) {
				continue;
			}
			px = x + n % 5 * 0x78;
			py = y + n / 5 * 0x60;
			d2_AddElementToWindow(px, py, 0x525, d2_CurrentWindowId);
			d2_AddElementToWindow(px, py, e->id + 0xdf, d2_CurrentWindowId);
			tx = px - 0x10;
			lbl = d2_ShowTxt(tx, py - 0xf, "", d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_GuiElementTable)[lbl].font = 0x56;
			((D2_CONTROL_TL*) d2_GuiElementTable)[lbl].width = 0x50;
			((D2_CONTROL_TL*) d2_GuiElementTable)[lbl].value_06c = 1;
			sprintf(text, "%i ", e->count);
			strcat(text, txt_TextTable.txt_TextEntries[16360]);
			d2_SetLabelText(lbl, text);
			lbl = d2_ShowTxt(tx, py + 0x34, "", d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_GuiElementTable)[lbl].font = 0x56;
			((D2_CONTROL_TL*) d2_GuiElementTable)[lbl].width = 0x50;
			((D2_CONTROL_TL*) d2_GuiElementTable)[lbl].value_06c = 1;
			io_FormatTextBuffer(text, (int) "%T", (int) gm_GetSeasonPrice(e->id, gm_ActiveTownIndex) * e->count);
			d2_SetLabelText(lbl, text);
			total = (gm_GetSeasonPrice(e->id, gm_ActiveTownIndex) * e->count + total);
			n++;
		}
	}
	return total;
}

/* --- d2_DrawCombatParticipants.c --- */

#if defined(REBREW_GOLD)
typedef struct {
	char pad0[8];
	short f_c;
	char pada[6];
} CombatScreen;
#else
typedef struct {
	char pad0[0xc];
	int f_c;
} CombatScreen;
#endif
/* SIZE 0x10 */

/* ADDRESS: GOLDTL 0x004d5740 */
/* ADDRESS: GOLDDETL 0x004c2690 */
/* ADDRESS: GOLDDE 0x004d4340 */
void d2_DrawCombatParticipants(char* ids, int originX, int originY)
{
	char buf[0x100];
	int total;
	int i;
	int div;
	int id;
	int x;
	int y;
	int h;
	char* rec;
	int* p;
	float f;
	int v;

	total = 0;
	for (i = 0; i < 0x10; i++) {
		if (*(int*) (ids + i * 4) != -1) {
			total++;
		}
	}
	div = (((CombatScreen*) d2_CurrentWindow)->f_c - 0x30) / (total + 1);
	for (i = 0; i < 0x10; i++) {
		id = *(int*) (ids + i * 4);
		if (id == -1) {
			continue;
		}
		rec = (char*) gm_LookupEntityRecordIn32SlotTable(id);
		x = (i % 6 + 1) * div + originX;
		y = originY + (i / 6) * 100;
		d2_AddElementToWindow(x - 0x10, y, 0x5da, d2_CurrentWindowId);
		d2_AddElementToWindow(x - 4, y, ((ENTITY_SLOT*) rec)->target_id, d2_CurrentWindowId);
		f = gm_GetScaledEntitySkill(rec, 3);
		d2_DrawSegmentedBar(x, y + 0x3c, f, 0x4eb);
		h = d2_ShowTxt(x - 0x24, y - 0x11, "", d2_CurrentWindowId);
		((D2_CONTROL_TL*) (d2_GuiElementTable))[h].width = 0x78;
		((D2_CONTROL_TL*) (d2_GuiElementTable))[h].value_06c = 1;
		((D2_CONTROL_TL*) (d2_GuiElementTable))[h].font = 0x56;
		io_FormatTextBuffer(
			buf,
			(int) "%1N1 %i%",
			((ENTITY_SLOT*) rec)->entity_index.u16,
			(int) (gm_GetEntityHealthRatio(rec) * 100.0)
		);
		d2_SetLabelText(h, buf);
		p = (int*) gm_GetEquippedCombatGear(rec);
		if (p != 0 && *p != 0) {
			v = d2_AddElementToWindow(x + 0x28, y + 0xf, *p + 0xdf, d2_CurrentWindowId);
			d2_SetElementScale(v, -2);
		}
		if (rec[8] == 0) {
			v = -(((ENTITY_SLOT*) rec)->scale.f32);
			if (((ENTITY_SLOT*) rec)->f_24 == (float) v - 20.0) {
				d2_AddElementToWindow(x, y + 6, 0x3b, d2_CurrentWindowId);
			}
			else {
				d2_AddElementToWindow(x, y + 6, 0x37, d2_CurrentWindowId);
			}
		}
	}
}

/* --- cut_RunCombatStartDialog.c --- */

/* Record buffer filled by gm_CalcEntityInventoryStats: two counts, a per-entry value table,
 * the id table and the weight table. */
struct item_table {
	int count_a;
	int count_b;
	int values[16];
	unsigned short ids[16];
	int weights[16];
	int sum1;
	int sum2;
	int acc;
	int last;
};

/* Modal sub-dialog for picking the guard shift. The first block drives the
 * generic selection page, the second the concrete shift of one guard. */

/* ADDRESS: GOLDTL 0x004d5940 */
/* ADDRESS: GOLDDETL 0x004c2890 */
/* ADDRESS: GOLDDE 0x004d4540 */
unsigned int cut_RunCombatStartDialog(int dialogState)
{
	char str[1024];
	char text[1024];
	struct item_table items;
	int total;
	int t;
	int win;
	unsigned int answer;
	int count;
	float v;
	int sel;
	int id;
	int rec;
	int k;
	int r;
	int n;
	int t4;
	int clicked;
	int* p;
	int i;

	answer = 1;
	count = 0;
	sel = 0;
	win = d2_LoadForm(0, 0, "cutscenes\\combat_start");
	d2_CenterForm(win, 3);
	cut_CombatResolved = 0;
	id = (int) gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (dialogState + 0x14));
	rec = (int) gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (dialogState + 0x10c));
	k = cut_GetBuildingCombatType((unsigned char*) rec);
	d2_SetForm(win, 1);
	if (*((char*) cut_CombatDefenderEntity + 2) == 6) {
		if (*(unsigned char*) (dialogState + 0x7c) & 2) {
			io_AppendText((char*) (0x1138), k + 0x1125, rec, *cut_CombatAttackerEntity, id);
			d2_SetForm(win, 2);
			sel = io_AppendText((char*) (0x113a), *cut_CombatAttackerEntity, id);
		}
		else if (*(unsigned char*) (dialogState + 0x7c) & 1) {
			p = (int*) (dialogState + 0x100);
			i = 3;
			do {
				if (*p != -1) {
					count += 1;
				}
				p++;
				i--;
			} while (i);
			v = gm_GetEntitySkill((char*) cut_CombatDefenderEntity, 3);
			io_AppendText((char*) (0x112e), rec, *cut_CombatAttackerEntity);
			d2_SetForm(win, 2);
			io_AppendText((char*) (0x112f), count, 0xc10);
			if (v >= 0.5) {
				if (*(int*) (dialogState + 0x110)) {
					io_AppendText((char*) (0x1134));
				}
				else {
					io_AppendText((char*) (0x1135));
				}
			}
			if (v >= 0.75) {
				t = gm_GetScaledEntitySkill((char*) cut_CombatAttackerEntity, 3);
				t = ((float) t * 0.023809524f);
				if (t > 4) {
					t = 4;
				}
				io_AppendText((char*) (0x1131), (t < 0 ? 0 : t) + 0x1128);
			}
			if (!*((char*) cut_CombatAttackerEntity + 9)) {
				sel = io_AppendText((char*) (0x1133), 0x1136);
			}
			else {
				sel = io_AppendText((char*) (0x1133), 0x1137);
			}
		}
		else if (*(unsigned char*) (dialogState + 0x7c) & 4) {
			io_AppendText((char*) (0x113b), rec, *cut_CombatAttackerEntity);
			d2_SetForm(win, 2);
			sel = io_AppendText((char*) (0x113c), *cut_CombatAttackerEntity, id);
		}
		d2_SetForm(win, 1);
		io_AppendText((char*) (0x1132));
		d2_DrawCombatParticipants((char*) (dialogState + 0xc0), 0, 0xb4);
		d2_GetWindowListItem(win, 2, sel);
		d2_GetWindowListItem(win, 2, sel + 1);
		t = main_RunFrameLoop((int) cut_RunCombatStartDialog, 0x7d6c6);
		while (t) {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
				d2_DialogCloseRequested = 1;
				cut_CombatResolved = 1;
				answer = 0;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction == COMBAT_ACCEPT_ACTION) {
				answer = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				cut_CombatResolved = 1;
				answer = 0;
				d2_DialogCloseRequested = 1;
			}

			t = main_RunFrameLoop((int) cut_RunCombatStartDialog, 0x7d6c6);
		}
	}
	if ((*(unsigned char*) (dialogState + 0x7c) & 1) && *((char*) cut_CombatAttackerEntity + 2) == 6 &&
		!cut_CombatResolved) {

		items.count_a = 0;
		total = 0;
		p = &items.count_b;
		sel = 0x2d;
		while (sel) {
			*p = 0;
			p++;
			sel--;
		}
		p = (int*) (dialogState + 0x100);
		i = 3;
		do {
			if (*p != -1) {
				count += 1;
			}
			p++;
			i--;
		} while (i);
		sel = *(int*) ((int) gm_QueryEntities(0, 2, 7, 1, *(int*) (dialogState + 0x100)) + 0x24);
		d2_SetForm(win, 1);
		io_AppendText((char*) ((int) &str_dollar_C));
		if (sel) {
			sel = gm_SearchTable67(*(unsigned int*) (sel + 0xb4));
			r = 0;
			p = (int*) (dialogState + 0xc0);
			i = 0x10;
			do {
				if (*p != -1) {
					r += 1;
				}
				p++;
				i--;
			} while (i);
			if (sel) {
				io_AppendText((char*) (0x113d), count, 0xc10, sel, *cut_CombatDefenderEntity, r);
			}
		}
		t = gm_GetScaledEntitySkill((char*) cut_CombatAttackerEntity, 3);
		t = ((float) t * 0.023809524f);
		if (t > 4) {
			t = 4;
		}
		if (*(int*) (dialogState + 0x110)) {
			io_AppendText((char*) (0x113e), (t < 0 ? 0 : t) + 0x1128);
		}
		else {
			io_AppendText((char*) (0x113f));
		}
		d2_DrawPartyStoreItems(0x10, 0x96, 0);
		p = (int*) (dialogState + 0x100);
		i = 3;
		do {
			if (*p != -1) {
				sel = (int) gm_FindRecordById(*p);
				if (sel) {
					gm_CalcEntityInventoryStats((char*) sel, (int*) &items);
					sel = 0;
					if (0 < items.count_b) {
						do {
							total =
								(gm_GetSeasonPrice(items.ids[sel], gm_ActiveTownIndex) * (float) items.weights[sel] +
								 (float) total);
							sel++;
						} while (sel < items.count_b);
					}
				}
			}
			p++;
			i--;
		} while (i);
		d2_SetForm(win, 2);
		io_AppendText((char*) ((int) &str_dollar_C));
		t = io_AppendText((char*) (0x1141), (int) (total * 0.1), (int) (total * 0.5), (int) (total * 0.8));
		sel = d2_GetWindowListItem(win, 2, t);
		r = d2_GetWindowListItem(win, 2, t + 1);
		n = d2_GetWindowListItem(win, 2, t + 2);
		clicked = 0;
		p = (int*) (dialogState + 0x80);
		i = 0x10;
		do {
			if (*p != -1) {
				clicked += 1;
			}
			p++;
			i--;
		} while (i);
		t4 = d2_GetWindowListItem(win, 2, t + 3);
		if (!clicked) {
			d2_SetSlotVisibility(t4, 0);
		}
		t = main_RunFrameLoop((int) cut_RunCombatStartDialog, 0x7d6c6);
		while (t) {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
				d2_DialogCloseRequested = 1;
				answer = 0;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				clicked = d2_CurrentElementId;
				if (clicked == t4) {
					d2_DialogCloseRequested = 1;
					answer = 1;
				}
				else if (clicked == sel || clicked == r || clicked == n) {
					count = 0;
					if (clicked == sel) {
						count = 10;
					}
					else if (clicked == r) {
						count = 0x32;
					}
					else if (clicked == n) {
						count = 0x5a;
					}
					if ((gm_RandomMod(0x5a) & 0xffff) + 10 <= count) {
						rec = (int) gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (dialogState + 0x10c));
						io_FormatTextBuffer(text, 0x1142);
						d2_ShowMessageBox(text, 0);
						d2_DialogCloseRequested = 1;
						answer = 0;
						cut_CombatResolved = 1;
						cut_PlunderedAmount = cut_PlunderBuildingCarts(
							(int*) cut_ActiveBattleContext,
							(char*) rec,
							(int*) cut_CombatDefenderEntity,
							(int) cut_CombatAttackerEntity,
							(float) count * 0.01
						);
					}
					else {
						io_FormatTextBuffer(str, 0x1143);
						d2_ShowMessageBox(str, 0);
						d2_DialogCloseRequested = 1;
						answer = 1;
					}
				}
			}
			t = main_RunFrameLoop((int) cut_RunCombatStartDialog, 0x7d6c6);
		}
	}
	else if (
		(*(unsigned char*) (dialogState + 0x7c) & 1) && *((char*) cut_CombatAttackerEntity + 2) != 6 &&
		!cut_CombatResolved
	) {

		clicked = 0;
		p = (int*) (dialogState + 0x80);
		i = 0x10;
		do {
			if (*p != -1) {
				clicked += 1;
			}
			p++;
			i--;
		} while (i);
		if (!clicked || (gm_RandomMod(5) & 0xffff) > *(int*) (dialogState + 0x110)) {
			count = 0;
			t = gm_RandomMod(4) & 0xffff;
			if (t == 0) {
				count = 10;
			}
			else if (t == 1) {
				count = 0x5a;
			}
			else if (t >= 2) {
				count = 0x32;
			}
			if ((gm_RandomMod(0x5a) & 0xffff) + 10 <= count) {
				rec = (int) gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (dialogState + 0x10c));
				answer = 0;
				cut_CombatResolved = 1;
				cut_PlunderedAmount = cut_PlunderBuildingCarts(
					(int*) cut_ActiveBattleContext,
					(char*) rec,
					(int*) cut_CombatDefenderEntity,
					(int) cut_CombatAttackerEntity,
					(float) count * 0.01
				);
			}
			else {
				cut_PlunderedAmount = -1;
				answer = 1;
			}
		}
	}

	if (win != -1) {
		d2_DestroyForm(win);
	}
	return answer;
}

/* --- d2_ShowCombatEndCutscene.c --- */

/* ADDRESS: GOLD 0x004d4d70 */
/* ADDRESS: GOLDTL 0x004d6170 */
/* ADDRESS: GOLDDETL 0x004c30c0 */
/* ADDRESS: GOLDDE 0x004d4d70 */
void d2_ShowCombatEndCutscene(COMBAT_CUTSCENE_DLG* ctx)
{
	int mode;
	char* winner;
	char* side;
	OBJECT_INSTANCE* rec;
	int screen;
#ifdef small
#undef small
#endif
	char small[0x100];
	char text_buf[0x400];
	char text_teil[0x400];
	char nachricht[0x800];
	int* id;
	int n;
	int tally;
	char* entity;
	char* aktuell;
	unsigned char flags;
	unsigned char kind;
	char* zeile_rec;
	int beruf;
	int i;
	int bonus;
	int choice;
	int warten;
	BUILDING_PROTOTYPE* proto;
	char* looked;
	char looked_kind;
	char* self;

	self = (char*) ctx;
	rec = 0;
	mode = 0;
	d2_SetMouseTooltip("");
	d2_ShowStatusBanner("");
	if (*(int*) (self + 0x10c) != -1) {
		entity = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
		rec = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x116);
		if (rec == 0) {
			rec = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x2a);
		}
	}
	if (cut_CombatActive ==
		*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c)) {
		for (id = (int*) (self + 0x80), n = 16; n != 0; n--, id++) {
			if (*id != -1) {
				entity = (char*) gm_LookupEntityRecordById(*id);
				if (entity != 0) {
					gm_CheckCombatGearWear((ENTITY_SLOT*) entity);
				}
			}
		}
		for (id = (int*) (self + 0xc0), n = 16; n != 0; n--, id++) {
			if (*id != -1) {
				entity = (char*) gm_LookupEntityRecordById(*id);
				if (entity != 0) {
					gm_CheckCombatGearWear((ENTITY_SLOT*) entity);
				}
			}
		}
	}
	if (cut_CombatCancelledEntity == 0) {
		tally = 0;
		for (id = (int*) (self + 0x80), n = 16; n != 0; n--, id++) {
			if (*id != -1) {
				looked = (char*) gm_LookupEntityRecordIn32SlotTable(*id);
				looked_kind = looked[8];
				if (looked_kind != 0 && looked_kind != 4 &&
					*(int*) (*(int*) (((ENTITY_SLOT*) looked)->character_instance.s32 + 0x34) + 0x218) != 1) {
					tally++;
				}
			}
		}
		n = 0;
		for (id = (int*) (self + 0xc0), i = 16; i != 0; i--, id++) {
			if (*id != -1) {
				looked = (char*) gm_LookupEntityRecordIn32SlotTable(*id);
				looked_kind = looked[8];
				if (looked_kind != 0 && looked_kind != 4 &&
					*(int*) (*(int*) (((ENTITY_SLOT*) looked)->character_instance.s32 + 0x34) + 0x218) != 1) {
					n++;
				}
			}
		}
		if (n > tally) {
			winner = (char*) cut_CombatDefenderEntity;
		}
		else {
			winner = (char*) cut_CombatAttackerEntity;
		}
	}
	else {
		winner = (char*) (char*) cut_CombatCancelledEntity == (char*) cut_CombatDefenderEntity
					 ? (char*) cut_CombatAttackerEntity
					 : (char*) cut_CombatDefenderEntity;
	}
	side = winner;
	screen = d2_LoadForm(0, 0, "cutscenes\\combat_end");
	d2_CenterForm(screen, 3);
	d2_SetForm(screen, 2);
	io_AppendText((char*) (0x7d));
	d2_SetForm(screen, 1);
	if (*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c) ==
		*(int*) (side + 4)) {
		if (side == (char*) cut_CombatAttackerEntity) {
			if (self[0x7c] & 1) {
				io_AppendText(
					(char*) (0x1189),
					*cut_CombatAttackerEntity,
					*(unsigned short*) (char*) cut_CombatDefenderEntity
				);
				io_AppendText((char*) (0x118a));
			}
			else {
				io_AppendText(
					(char*) (0x1189),
					*cut_CombatAttackerEntity,
					*(unsigned short*) (char*) cut_CombatDefenderEntity
				);
			}
		}
		else {
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			if (self[0x7c] & 1) {
				io_AppendText(
					(char*) (0x118e),
					*(unsigned short*) (char*) cut_CombatDefenderEntity,
					*cut_CombatAttackerEntity
				);
			}
			else {
				io_AppendText(
					(char*) (0x118e),
					*(unsigned short*) (char*) cut_CombatDefenderEntity,
					*cut_CombatAttackerEntity
				);
			}
		}
	}
	else if (side == (char*) cut_CombatDefenderEntity) {
		io_AppendText((char*) (0x118c), *cut_CombatAttackerEntity, *(unsigned short*) (char*) cut_CombatDefenderEntity);
		if (self[0x7c] & 1) {
			entity = (char*) gm_QueryEntities(0, 2, 7, 1, *(int*) (self + 0x100));
			if (*(int*) (entity + 0x24) != 0 && gm_SearchTable67(*(int*) (*(int*) (entity + 0x24) + 0xb4)) != 0) {
				io_AppendText((char*) (0x118d));
			}
		}
	}
	else {
		io_AppendText((char*) (0x118f), *(unsigned short*) (char*) cut_CombatDefenderEntity, *cut_CombatAttackerEntity);
	}
	while (main_RunFrameLoop((int) d2_ShowCombatEndCutscene, 0x7d6c6) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) ||
			d2_MouseInputTables.d2_DialogButtonAction == COMBAT_ACCEPT_ACTION) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_SetForm(screen, 1);
	io_AppendText((char*) ((int) str_dollar_C));
	io_AppendText((char*) (0x1191));
	entity = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
	proto = (BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT + (unsigned char) *entity;
	kind = proto->category;
	if (kind == 0x13) {
		mode = 0;
	}
	else if (kind == 0x10) {
		mode = 1;
	}
	else if (kind == 4) {
		mode = 2;
	}
	io_AppendText((char*) (0x1193), *(unsigned short*) (char*) cut_CombatDefenderEntity, mode + 0x1125);
	d2_DrawCombatParticipants(self + 0xc0, 0, 0x64);
	entity = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x14));
	if (entity != 0 &&
		(proto = (BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT + (unsigned char) *entity)->category !=
			0x13) {
		if (proto->category == 0x10) {
			mode = 1;
		}
		else if (proto->category == 4) {
			mode = 2;
		}
	}
	else {
		mode = 0;
	}
	io_AppendText((char*) ((int) "$7A"));
	io_AppendText((char*) (0x1193), *cut_CombatAttackerEntity, mode + 0x1125);
	d2_DrawCombatParticipants(zeile_rec = self + 0x80, 0, 0x12c);
	while (main_RunFrameLoop((int) d2_ShowCombatEndCutscene, 0x7d6c6) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) ||
			d2_MouseInputTables.d2_DialogButtonAction == COMBAT_ACCEPT_ACTION) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_SetForm(screen, 1);
	io_AppendText((char*) ((int) str_dollar_C));
	io_AppendText((char*) (0x1197));
	warten = 0;
	flags = self[0x7c];
	if (flags & 1) {
		if (gm_LocalPlayerSlot == *cut_CombatAttackerEntity) {
			d2_DrawPartyStoreItems(0x24, 0x32, 2);
		}
		else if (gm_LocalPlayerSlot == *(unsigned short*) (char*) cut_CombatDefenderEntity) {
			if (side == (char*) cut_CombatDefenderEntity) {
				bonus = d2_DrawPartyStoreItems(0x24, 0x32, 0);
			}
			else {
				bonus = d2_DrawPartyStoreItems(0x24, 0x32, 1);
			}
			aktuell = (char*) gm_GetEntityTableEntry((char*) cut_CombatDefenderEntity);
			if (aktuell != 0) {
				*(int*) (aktuell + 0x1c) += bonus;
			}
			if (*(int*) (self + 0x10c) != -1) {
				entity = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
				*(int*) (entity + 0x4d) += bonus;
			}
		}
		for (id = (int*) (self + 0x100), i = 3; i != 0; i--, id++) {
			if (*id == -1) {
				continue;
			}
			aktuell = (char*) gm_QueryEntities(0, 2, 7, 1, *id);
			aktuell = (char*) gm_QueryEntities(*(int*) (aktuell + 0x14), 1, 0, 0x1dd);
			aktuell = (char*) gm_QueryEntities(*(int*) (aktuell + 0x14), 1, 5);
			while (aktuell != 0) {
				if (side == (char*) cut_CombatDefenderEntity) {
					*(int*) (aktuell + 0xa) = *(unsigned short*) (char*) cut_CombatDefenderEntity;
				}
				if (*(int*) (aktuell + 0xa) == *(unsigned short*) (char*) cut_CombatDefenderEntity) {
					if (rec != 0 && cut_CombatActive == *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
																 gm_LocalPlayerSlot * 0x21c)) {
						gm_ResolveParentEntity((short*) aktuell);
						cm_SendSellObjekt(
							rec->entity_id.s32,
							*(int*) (aktuell + 6),
							*(unsigned short*) aktuell,
							*(int*) (aktuell + 0xe),
							gm_ActiveTownIndex,
							0
						);
					}
					gm_GetSeasonPrice(*(unsigned short*) aktuell, gm_ActiveTownIndex);
				}
				aktuell = (char*) gm_NextEntityQueryMatch();
			}
		}
		warten = 1;
	}
	else if ((flags & 2) && side == (char*) cut_CombatDefenderEntity && *(unsigned short*) side == gm_LocalPlayerSlot) {
		entity = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x14));
		io_FormatTextBuffer(nachricht, 0x119f, entity, *(unsigned short*) (char*) cut_CombatDefenderEntity, entity);
		if ((unsigned char) *entity != 0x1e && (unsigned char) *entity != 0x20 && (unsigned char) *entity != 0x1f) {
			io_FormatTextBuffer(text_teil, 0x11a0, (int) (unsigned char) *entity * 14 + 0x48e);
			strcat(nachricht, text_teil);
		}
		io_FormatTextBuffer(text_teil, 0x11a1);
		strcat(nachricht, text_teil);
		io_FormatTextBuffer(text_teil, 0x11a2);
		strcat(nachricht, text_teil);
		io_FormatTextBuffer(text_teil, 0x11a3);
		strcat(nachricht, text_teil);
		choice = d2_ShowMessageBox(nachricht, 0x11);
		if ((unsigned char) *entity == 0x1e || (unsigned char) *entity == 0x20 || (unsigned char) *entity == 0x1f) {
			choice++;
		}
		if (choice == 1) {
			proto = (BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT + (unsigned char) *entity;
			if (proto->category == 4 || proto->category == 0x10) {
				gm_IncrementMissionActionCount((char*) cut_CombatDefenderEntity, 0x1c);
			}
			cm_SendSetGebBesitzer(
				*(int*) (entity + 1),
				*(int*) ((char*) cut_CombatDefenderEntity + 4),
				*(int*) ((char*) cut_CombatDefenderEntity + 4)
			);
			io_FormatTextBuffer(nachricht, 0x11a4, *(unsigned short*) (char*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(nachricht, 0);
		}
		else if (choice == 2) {
			char* item;
			int vermoegen;

			text_buf[0] = ""[0];
			memset(text_buf + 1, 0, 0x3ff);
			io_FormatTextBuffer(text_buf, 0x11a5, *(unsigned short*) (char*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(text_buf, 0);
			aktuell = (char*) gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x2a);
			if (aktuell == 0) {
				aktuell = (char*) gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x116);
			}
			vermoegen = gm_AccumulateTyped2((char*) cut_CombatAttackerEntity);
			if (vermoegen >= 0x9c400) {
				vermoegen = 0x9c400;
			}
			mode = (cut_RandMod(0x32) * 0.001 + 0.07) * (float) (vermoegen < 0 ? 0 : vermoegen);
			io_FormatTextBuffer(text_buf, (int) "$Z%T$A", mode);
			cm_RequestMoveCredits(
				*(int*) ((char*) cut_CombatDefenderEntity + 4),
				*(int*) ((char*) cut_CombatAttackerEntity + 4),
				gm_ActiveTownIndex,
				mode
			);
			if (aktuell != 0 && rec != 0) {
				item = (char*) gm_QueryEntities(*(int*) (aktuell + 0x14), 1, 5);
				while (item != 0) {
					n = *(int*) (item + 0xe) * ((cut_RandMod(0x14) + 0x50) * 0.01);
					if (n < 1) {
						n = 1;
					}
					sprintf(
						small,
						"%i %s$A",
						n,
						txt_TextTable.txt_TextEntries[TXT_OBJEKT_NAMES + *(unsigned short*) item * 2]
					);
					strcat(text_buf, small);
					if (*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c) ==
						cut_CombatActive) {
						cm_SendSellObjekt(
							rec->entity_id.s32,
							*(int*) (aktuell + 2),
							*(unsigned short*) item,
							n,
							gm_ActiveTownIndex,
							0
						);
					}
					mode = gm_GetSeasonPrice(*(unsigned short*) item, gm_ActiveTownIndex) * n + mode;
					item = (char*) gm_NextEntityQueryMatch();
				}
			}
			d2_SetForm(screen, 1);
			io_AppendText(text_buf);
			aktuell = (char*) gm_GetEntityTableEntry((char*) cut_CombatDefenderEntity);
			if (aktuell != 0) {
				*(int*) (aktuell + 0x1c) += mode;
			}
			if (*(int*) (self + 0x10c) != -1) {
				aktuell = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
				*(int*) (aktuell + 0x4d) += mode;
			}
			warten = 1;
		}
		else if (choice == 3) {
			goto reduce;
		}
		else if (choice == 0) {
			io_FormatTextBuffer(
				nachricht,
				0x11a7,
				*(unsigned short*) (char*) cut_CombatDefenderEntity,
				*(unsigned short*) (char*) cut_CombatDefenderEntity
			);
			d2_ShowMessageBox(nachricht, 0);
			for (i = 0; i < 768; i++) {
				ENTITY_SLOT* person;

				person = &((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i];
				if (person->entity_index.u16 != 0xffff && person->health.u8 != 0) {
					beruf = gm_MapEntityStatRange(person->occupation_code.u8);
					if (beruf == 0xa || beruf == 0xb || beruf == 0xc) {
						cm_RequestCopyEntityData(
							*(int*) ((char*) cut_CombatDefenderEntity + 4),
							person->entity_id.s32,
							6,
							1
						);
					}
				}
			}
		}
	}
	else if (flags & 4) {
		aktuell = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
		if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(unsigned char) *aktuell].category == 0x13) {
			int summe;
			int spalte;
			int line;

			summe = 0;
			for (id = (int*) zeile_rec, i = 0; i < 16; i++, id++) {
				if (*id != -1) {
					aktuell = (char*) gm_LookupEntityRecordIn32SlotTable(*id);
					spalte = (i % 4) * 80 + 0x30;
					line = (i / 4 + 1) * 100;
					d2_AddElementToWindow(spalte, line, 0x5db, d2_CurrentWindowId);
					d2_AddElementToWindow(spalte + 2, line, *(int*) (aktuell + 0x18c), d2_CurrentWindowId);
					d2_DrawSegmentedBar(spalte, line + 0x3c, *(unsigned char*) (aktuell + 0x83), 0x4eb);
					bonus = 0;
					if (aktuell[8] == 0) {
						bonus = (*(unsigned char*) (aktuell + 0x83) * (1.0f / 42.0f) + 1.0f);
						d2_AddElementToWindow(spalte + 6, line + 6, 0x3b, d2_CurrentWindowId);
						bonus = gm_ConvertUnitsToAmount(bonus * 40, gm_ActiveTownIndex);
					}
					if (side == (char*) cut_CombatDefenderEntity) {
						if (((unsigned char*) aktuell)[8] > 0) {
							int null_wert = 0;

							cm_BeginPacketFieldDelta(aktuell, *(int*) (aktuell + 4));
							cm_AppendCommandSyncField(4, 1, (int) aktuell - (int) cm_AttrDeltaBase + 0x16c, &null_wert);
							cm_RequestChangeAttribute();
						}
						io_FormatTextBuffer(small, (int) "%T", bonus);
						if (bonus != 0) {
							d2_ShowTxt(spalte, line + 0x50, small, d2_CurrentWindowId);
						}
						summe += bonus;
					}
				}
			}
			if (summe != 0) {
				cm_RequestMoveCredits(*(int*) ((char*) cut_CombatDefenderEntity + 4), -1, gm_ActiveTownIndex, summe);
			}
			else if (gm_LocalPlayerSlot == *(unsigned short*) (char*) cut_CombatDefenderEntity) {
				io_AppendText((char*) (0x11b6));
			}
			if (*(int*) (self + 0x10c) != -1) {
				aktuell = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
				*(int*) (aktuell + 0x4d) += summe;
			}
			warten = 1;
		}
	}
	else if (
		(flags & 2) && side == (char*) cut_CombatDefenderEntity && ((char*) cut_CombatDefenderEntity)[2] != 6 &&
		((char*) cut_CombatDefenderEntity)[2] != 7
	) {
		if ((gm_CheckStatLevel(
				 *(unsigned short*) (char*) cut_CombatDefenderEntity,
				 gm_MapBuildingCatToGuildSlot(proto->category)
			 ) != 0 &&
			 proto->category != 0xd && proto->category != 0xc && proto->category != 0xb) ||
			(choice = (gm_RandomMod(3) & 0xffff) + 1) == 0) {
			io_FormatTextBuffer(text_teil, 0x11a4, *(unsigned short*) (char*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(text_teil, 0);
		}
		else if (choice == 2) {
			char* lager;
			char* item;
			int vermoegen;
			int menge;

			text_buf[0] = ""[0];
			memset(text_buf + 1, 0, 0x3ff);
			io_FormatTextBuffer(text_buf, 0x11a5, *(unsigned short*) (char*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(text_buf, 0);
			lager = (char*) gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x2a);
			if (lager == 0) {
				lager = (char*) gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x116);
			}
			vermoegen = gm_AccumulateTyped2((char*) cut_CombatAttackerEntity);
			if (vermoegen >= 0x9c400) {
				vermoegen = 0x9c400;
			}
			mode = (cut_RandMod(0x32) * 0.001 + 0.07) * (float) (vermoegen < 0 ? 0 : vermoegen);
			io_FormatTextBuffer(text_buf, (int) "$Z%T$A", mode);
			cm_RequestMoveCredits(
				*(int*) ((char*) cut_CombatDefenderEntity + 4),
				*(int*) ((char*) cut_CombatAttackerEntity + 4),
				gm_ActiveTownIndex,
				mode
			);
			if (lager != 0 && rec != 0) {
				item = (char*) gm_QueryEntities(*(int*) (lager + 0x14), 1, 5);
				while (item != 0) {
					menge = *(int*) (item + 0xe) * ((cut_RandMod(0x14) + 0x50) * 0.01);
					if (menge < 1) {
						menge = 1;
					}
					sprintf(
						small,
						"%i %s$A",
						menge,
						txt_TextTable.txt_TextEntries[TXT_OBJEKT_NAMES + *(unsigned short*) item * 2]
					);
					strcat(text_buf, small);
					if (*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c) ==
						cut_CombatActive) {
						cm_SendSellObjekt(
							rec->entity_id.s32,
							*(int*) (lager + 2),
							*(unsigned short*) item,
							menge,
							gm_ActiveTownIndex,
							0
						);
					}
					mode += gm_GetSeasonPrice(*(unsigned short*) item, gm_ActiveTownIndex) * menge;
					item = (char*) gm_NextEntityQueryMatch();
				}
			}
			d2_SetForm(screen, 1);
			io_AppendText(text_buf);
			aktuell = (char*) gm_GetEntityTableEntry((char*) cut_CombatDefenderEntity);
			if (aktuell != 0) {
				*(int*) (aktuell + 0x1c) += mode;
			}
			if (*(int*) (self + 0x10c) != -1) {
				aktuell = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
				*(int*) (aktuell + 0x4d) += mode;
			}
			warten = 1;
		}
		else if (choice == 3) {
		reduce:
			text_buf[0] = ""[0];
			memset(text_buf + 1, 0, 0x3ff);
			io_FormatTextBuffer(text_buf, 0x11a6, *(unsigned short*) (char*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(text_buf, 0);
			if (*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + gm_LocalPlayerSlot * 0x21c) ==
				cut_CombatActive) {
				gm_AdjustGebaeudeCondition(entity, 0x14 - cut_RandMod(0x14));
			}
		}
		else if (choice == 1) {
			io_FormatTextBuffer(
				text_teil,
				0x11a7,
				*(unsigned short*) (char*) cut_CombatDefenderEntity,
				*(unsigned short*) (char*) cut_CombatDefenderEntity
			);
			d2_ShowMessageBox(text_teil, 0);
			for (i = 0; i < 768; i++) {
				ENTITY_SLOT* person;

				person = &((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i];
				if (person->entity_index.u16 != 0xffff && person->health.u8 != 0) {
					beruf = gm_MapEntityStatRange(person->occupation_code.u8);
					if (beruf == 0xa || beruf == 0xb || beruf == 0xc) {
						cm_RequestCopyEntityData(
							*(int*) ((char*) cut_CombatDefenderEntity + 4),
							person->entity_id.s32,
							6,
							1
						);
					}
				}
			}
		}
	}
	while (warten != 0 && main_RunFrameLoop((int) d2_ShowCombatEndCutscene, 0x7d6c6) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) ||
			d2_MouseInputTables.d2_DialogButtonAction == COMBAT_ACCEPT_ACTION) {
			d2_DialogCloseRequested = 1;
		}
	}
	io_ClearInputButtonFlags(0x10);
	d2_DestroyForm(screen);
}

/* --- cut_NotifyCombatCutscene.c --- */

typedef struct CombatStats {
	int slot_limit;
	int item_count;
	int capacities[16];
	unsigned short goods_ids[16];
	int quantities[16];
	int total_capacity;
	int total_quantity;
	int total_value;
	char* inventory;
} CombatStats;
/* SIZE 0xb8 */

/* ADDRESS: GOLDTL 0x004d74b0 */
/* ADDRESS: GOLDDETL 0x004c4400 */
/* ADDRESS: GOLDDE 0x004d60b0 */
int cut_NotifyCombatCutscene(char* event)
{
	int _t770;
	int next;
	int type;
	volatile int i;
	volatile int combatType;
	char* partyB;
	int targetObj;
	char buf[0x400];
	CombatStats st;
	volatile char* partyA;
	char* entry;
	int* targetIds;
	signed char flags;

	partyA = (volatile char*) gm_LookupEntityRecordById(*(int*) (event + 0x34));
	partyB = (char*) gm_LookupEntityRecordById(*(int*) (event + 0x38));
	if (partyA == 0 || partyB == 0 || partyA == partyB) {
		goto ret_false;
	}
	if (0x7c [event] & 1) {
		i = 0;
		targetIds = (int*) (event + 0x100);
		do {
			int id = *targetIds;
			if (id == -1) {
				targetIds++;
			}
			else {
				entry = (char*) gm_FindRecordById(id);
				if (entry == 0) {
				ret_false:
					return 0;
				}
				gm_CalcEntityInventoryStats(entry, (int*) &st);
				if (st.total_value <= 0) {
					return 0;
				}
				targetIds++;
			}
			next = i + 1;
			i = next;
		} while (next < 3);
	}
	targetObj = gm_SearchTable67(*(int*) (event + 0x14));
	if (!gm_StartFilteredEntitySearch(1, 1, *(int*) (event + 0x10c))) {
		return 0;
	}
	flags = event[0x7c];
	if (flags & 1) {
		io_FormatTextBuffer(buf, 0x11e0, ((ENTITY_SLOT*) partyB)->entity_index.u16);
		{
			strcat(buf, txt_TextTable.txt_TextEntries[4578]);
			he_SendCmdMessage((char*) partyA, event, buf, "");
		}
		io_FormatTextBuffer(buf, 0x11e1, ((ENTITY_SLOT*) partyA)->entity_index.u16);
		strcat(buf, txt_TextTable.txt_TextEntries[4578]);
		he_SendCmdMessage(partyB, event, buf, "");
	}
	else if (flags & 2) {
		_t770 = gm_SearchTable67(*(int*) (event + 0x10c));
		type = cut_GetBuildingCombatType((unsigned char*) _t770) + 0x1125;
		combatType = type;
		io_FormatTextBuffer(buf, 0x11e3, type, ((ENTITY_SLOT*) partyB)->entity_index.u16, targetObj);
		strcat(buf, txt_TextTable.txt_TextEntries[4581]);
		he_SendCmdMessage((char*) partyA, event, buf, "");
		io_FormatTextBuffer(buf, 0x11e4, ((ENTITY_SLOT*) partyA)->entity_index.u16, combatType, targetObj);
		strcat(buf, txt_TextTable.txt_TextEntries[4581]);
		he_SendCmdMessage(partyB, event, buf, "");
		return 1;
	}
	else if (flags & 4) {
		io_FormatTextBuffer(buf, 0x11e6, ((ENTITY_SLOT*) partyB)->entity_index.u16);
		strcat(buf, txt_TextTable.txt_TextEntries[4584]);
		he_SendCmdMessage((char*) partyA, event, buf, "");
		io_FormatTextBuffer(buf, 0x11e7, ((ENTITY_SLOT*) partyA)->entity_index.u16);
		strcat(buf, txt_TextTable.txt_TextEntries[4584]);
		he_SendCmdMessage(partyB, event, buf, "");
	}
	return 1;
}

/* --- cut_RunCombatCutscene.c --- */

#if defined(REBREW_GOLDDETL)
#define CUT_ATTACKER_FLAG_OFS 0x176c
#elif defined(REBREW_GOLD)
#define CUT_ATTACKER_FLAG_OFS 0x1764
#else
#define CUT_ATTACKER_FLAG_OFS 0x196c
#endif
typedef struct CutsceneEnt {
	unsigned short id;
	char pad2[6];
	unsigned char live;
} CutsceneEnt;

typedef struct CutsceneQuery {
	int count;
	int f4;
	char pad8[0xa8];
	int total;
	int fbc;
} CutsceneQuery;

/* ADDRESS: GOLDTL 0x004d77e0 */
/* ADDRESS: GOLDDETL 0x004c4730 */
/* ADDRESS: GOLD 0x004d63e0 */
/* ADDRESS: GOLDDE 0x004d63e0 */
void cut_RunCombatCutscene(char* event)
{
	COMBAT_CUTSCENE_DLG* p = (COMBAT_CUTSCENE_DLG*) event;
	int changed;
	int flag;
	int saved;
	int i;
	int e;
	int v;
	int w;
	int t;
	CutsceneEnt* ep;
	CutsceneQuery q;
	char buf[0x800];

	flag = 0;
	saved = cut_GetRandSeed();
	changed = 0;
	for (i = 0; i < 0x10; i++) {
		if (p->list_a[i] != -1 && (CutsceneEnt*) gm_LookupEntityRecordById(p->list_a[i]) == 0) {
			flag = 1;
			p->list_a[i] = -1;
		}
	}
	for (i = 0; i < 0x10; i++) {
		if (p->list_b[i] != -1) {
			if ((CutsceneEnt*) gm_LookupEntityRecordById(p->list_b[i]) == 0) {
				flag = 1;
				p->list_b[i] = -1;
			}
			else {
				changed++;
			}
		}
	}
	if (p->flags & 1) {
		for (i = 0; i < 3; i++) {
			if (p->list_c[i] != -1) {
				e = (int) gm_FindRecordById(p->list_c[i]);
				if (e == 0 || (gm_CalcEntityInventoryStats((char*) e, (int*) &q), q.total <= 0)) {
					flag = 2;
				}
			}
		}
	}
	if ((int) gm_StartFilteredEntitySearch(1, 1, p->owner) == 0 || flag == 2 || changed == 0) {
		return;
	}
	if (*&cut_SkipMode == 0) {
		cut_TurnDurationTicks = 0xc8;
		*&cut_CombatActive = p->rec;
		cut_SetupBattleArena(p);
		cut_RefreshCombatContextCharacters();
		cut_PlaceCombatTeamAtDummies(p->list_b, (int) "OFF");
		cut_PlaceCombatTeamAtDummies(p->list_a, (int) "DEF");
		((void (*)(COMBAT_CUTSCENE_DLG*)) cut_RunGfxCutscene)(p);
		if (*(int*) ((int) &cut_CombatAttackerEntity + CUT_ATTACKER_FLAG_OFS) != 0) {
			d3_BlendSceneLightingPreset(2, 0, 1.0f, 1);
		}
		else {
			d3_UpdateDaylightPhase((char*) &gm_ClockTimestampNow);
		}
		*&cut_CombatCancelledEntity = 0;
		*&cut_CombatResolved = 0;
		*&cut_PlunderedAmount = 0;
		cut_RunCombatStartDialog((int) p);
		cut_SetRandSeed(saved);
		cut_RefreshCombatContextCharacters();
		cut_RefreshCombatContextCharacters();
		cut_RunTurnRound((unsigned char*) p, 0);
		if (*&cut_CombatCancelledEntity == 0 && *&cut_CombatResolved == 0) {
			cut_RunTurnRound((unsigned char*) p, 0);
		}
		if (*&cut_CombatResolved == 0) {
			for (t = (int) ((char (*)[])((char*) cut_combat_Globals.d3_ActionTimers + 0x8));
				 t < ((int) ((char (*)[])((char*) cut_combat_Globals.d3_ActionTimers + 0x8)) + 0x140);
				 t += 0x14) {
				if (*(int*) t != -1) {
					d2_DestroyElement(*(int*) t);
				}
				*(int*) t = -1;
				*(int*) (t - 4) = 0;
				*(int*) (t + 4) = 0;
			}
			d2_ShowCombatEndCutscene(p);
			((void (*)(COMBAT_CUTSCENE_DLG*)) cut_RunCombatFlightOutro)(p);
		}
		else if (*&cut_PlunderedAmount != 0 && *(char*) (*(int*) &cut_CombatDefenderEntity + 2) == 6) {
			v = 0;
			w = (int)
				gm_StartFilteredEntitySearch(1, 1, *(int*) (*(int*) ((int) &cut_CombatAttackerEntity + 0x1c) + 0x10c));
			if (w != 0) {
				v = (int) gm_QueryEntities(*(int*) (w + 0x5d), 2, 6, 0, 0x116);
			}
			if (*&cut_PlunderedAmount > 0) {
				if (v == 0) {
					io_FormatTextBuffer(buf, 0x1144, *&cut_PlunderedAmount);
				}
				else {
					io_FormatTextBuffer(buf, 0x1145, *&cut_PlunderedAmount);
				}
			}
			else {
				io_FormatTextBuffer(buf, 0x1146);
			}
			d2_ShowMessageBox(buf, 0x10);
		}
		cut_CleanupCombatScene((int) p);
		return;
	}
	changed = 0;
	saved = 0;
	*(int*) &cut_CombatDefenderEntity = (int) (CutsceneEnt*) gm_LookupEntityRecordById(p->first);
	*(int*) &cut_CombatAttackerEntity = (int) (CutsceneEnt*) gm_LookupEntityRecordById(p->second);
	for (i = 0; i < 0x10; i++) {
		if (p->list_a[i] != -1) {
			ep = (CutsceneEnt*) gm_LookupEntityRecordById(p->list_a[i]);
			if (ep != 0 && ep->live != 0 && ep->live != 4) {
				changed = (gm_CalcCombatStrength((void*) ep) + changed);
				gm_ApplyEntityHealthDelta(ep->id, (unsigned short) gm_RandomMod(10) * -20);
			}
		}
	}
	for (i = 0; i < 0x10; i++) {
		if (p->list_b[i] != -1) {
			ep = (CutsceneEnt*) gm_LookupEntityRecordById(p->list_b[i]);
			if (ep != 0 && ep->live != 0 && ep->live != 4) {
				saved = (gm_CalcCombatStrength((void*) ep) + saved);
				gm_ApplyEntityHealthDelta(ep->id, (unsigned short) gm_RandomMod(10) * -20);
			}
		}
	}
	v = gm_RandomMod(0x1e) + saved;
	w = gm_RandomMod(0x1e) + changed;
	if (v > w) {
		changed = *(int*) &cut_CombatDefenderEntity;
	}
	else {
		changed = *(int*) &cut_CombatAttackerEntity;
	}
	for (i = 0; i < 0x10; i++) {
		if (p->list_a[i] != -1 && (ep = (CutsceneEnt*) gm_LookupEntityRecordById(p->list_a[i])) != 0) {
			gm_CheckCombatGearWear((ENTITY_SLOT*) ep);
		}
	}
	for (i = 0; i < 0x10; i++) {
		if (p->list_b[i] != -1 && (ep = (CutsceneEnt*) gm_LookupEntityRecordById(p->list_a[i])) != 0) {
			gm_CheckCombatGearWear((ENTITY_SLOT*) ep);
		}
	}
	if (p->flags & 2) {
		if (changed == *(int*) &cut_CombatDefenderEntity) {
			v = (int) gm_StartFilteredEntitySearch(1, 1, p->owner);
			w = (int) gm_StartFilteredEntitySearch(1, 1, p->actor);
			gm_TransferAndSellAssets(
				(char*) w,
				(char*) v,
				*(char**) &cut_CombatDefenderEntity,
				*(char**) &cut_CombatAttackerEntity
			);
		}
		return;
	}
	if (p->flags & 4) {
		return;
	}
	if (!(p->flags & 1)) {
		return;
	}
	if (changed == *(int*) &cut_CombatDefenderEntity) {
		v = (int) gm_StartFilteredEntitySearch(1, 1, p->owner);
		cut_PlunderBuildingCarts(
			(int*) p,
			(char*) v,
			*(int**) &cut_CombatDefenderEntity,
			*(int*) &cut_CombatAttackerEntity,
			100.0f
		);
	}
}

#undef CUT_ATTACKER_FLAG_OFS

/* --- cut_ResolveSimpleCombat.c --- */

/* ADDRESS: GOLD 0x004d6930 */
/* ADDRESS: GOLDTL 0x004d7d30 */
/* ADDRESS: GOLDDETL 0x004c4c80 */
/* ADDRESS: GOLDDE 0x004d6930 */
void cut_ResolveSimpleCombat(char* p)
{
	if (cut_CombatResolved != 0) {
		*(int*) (p + 0x354) = 0;
		*(int*) (p + 0x358) = cut_PlunderedAmount;
		return;
	}
	*(int*) (p + 0x354) = 1;
}

/* --- d2_UpdateCombatFrame.c --- */

/* ADDRESS: GOLDDETL 0x004c4cc0 */
/* ADDRESS: GOLDDE 0x004d6970 */
void d2_UpdateCombatFrame(char* rec)
{
	ent2c l;

	d2_SetElementValue(d2_CombatTurnTimerGaugeId, 0, cut_TurnDurationTicks, cut_ClockDeadline - cut_CurrentTick + 1);
	d3_UpdateCameraAtScreenEdges();
	d2_UpdateCombatUnitHud();
	cut_UpdateCombatHoverTarget();
	d2_SelectClickedCombatWorker();
	cut_UpdateCombatSelectionBox((int) rec);
	cut_UpdateCombatEffects();
	d2_UpdateEntityOverlays((int) rec);
	cut_UpdateActiveBombs();
	d3_UpdateMineExplosions();
	if (cut_ClockExpired != 0 || cut_CombatCancelledEntity != 0) {
		d2_DialogCloseRequested = 1;
		return;
	}
	if (d2_MouseInputTables.d2_DialogButtonAction == -1 || d2_CurrentElementId != d2_CombatSpecialActionBtnId) {
		return;
	}
	l = *(ent2c*) gm_FindOrCreateEntitySlot((int) rec, ((char*) cut_ActivePlayerEntity));
	l.id = *(int*) (((char*) cut_ActivePlayerEntity) + 4);
	l.f4 = 5;
	cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &l);
}

/* --- d2_InitCombatHud.c --- */

#if defined(REBREW_GOLD)
#define HUD_CTRL_STRIDE 0x2ec
#define HUD_WIN_STRIDE 0x3c4
#define HUD_WIN_CHILD_OFF 0x30c
#define HUD_CTRL_FLAG_A 0x5c
#define HUD_CTRL_GAUGE_OFF 0x74
#define HUD_CTRL_GAUGE_TYPE unsigned short
#define HUD_CTRL_FLAG_B 0x4c
#define HUD_WIN_WIDTH(p) (*(short*) ((p) + 8))
#define HUD_DIALOG_SLOT_OFF 0x342c
#else
#define HUD_CTRL_STRIDE 0x2f4
#define HUD_WIN_STRIDE 0x3cc
#define HUD_WIN_CHILD_OFF 0x31c
#define HUD_CTRL_FLAG_A 0x6c
#define HUD_CTRL_GAUGE_OFF 0x84
#define HUD_CTRL_GAUGE_TYPE unsigned int
#define HUD_CTRL_FLAG_B 0x5c
#define HUD_WIN_WIDTH(p) (*(int*) ((p) + 0xc))
#define HUD_DIALOG_SLOT_OFF 0xa00
#endif

/* ADDRESS: GOLD 0x004d6a50 */
/* ADDRESS: GOLDTL 0x004d7e50 */
/* ADDRESS: GOLDDETL 0x004c4da0 */
/* ADDRESS: GOLDDE 0x004d6a50 */
void d2_InitCombatHud(void)
{
	int dialog;

	dialog = d2_LoadForm(0, 0, "cutscenes\\combat");
	*(unsigned int*) ((int) &d2_CurrentWindowId + HUD_DIALOG_SLOT_OFF) = dialog;
	d2_CenterForm(dialog, 3);
	d2_SetForm(dialog, 0);
	*(unsigned int*) ((int) &d2_CombatTurnTimerGaugeId + 0x4) = d2_AddWindowTextButton(
		0x10,
		0xc,
		0xbf,
		*(unsigned int*) &txt_TextTable.txt_TextEntries[4541],
		*(unsigned int*) &d2_CurrentWindowId
	);
	*(unsigned int*) (*(unsigned int*) (int) &d2_GuiElementTable +
					  *(unsigned int*) ((int) &d2_CombatTurnTimerGaugeId + 0x4) * HUD_CTRL_STRIDE + HUD_CTRL_FLAG_A) =
		1;
	d2_CenterElement(*(unsigned int*) ((int) &d2_CombatTurnTimerGaugeId + 0x4));
	*(unsigned int*) &d2_CombatTurnTimerGaugeId = d2_AddWindowValueGauge(
		(HUD_WIN_WIDTH(*(unsigned int*) ((int) &d2_CurrentWindowId + 0x48)) - 0x190) / 2,
		0x37,
		0x190,
		0,
		cut_TurnDurationTicks,
		0x83,
		0x42,
		*(unsigned int*) &d2_CurrentWindowId
	);
	*(HUD_CTRL_GAUGE_TYPE*) (*(unsigned int*) (int) &d2_GuiElementTable +
							 *(unsigned int*) &d2_CombatTurnTimerGaugeId * HUD_CTRL_STRIDE + HUD_CTRL_GAUGE_OFF) = 0x54;
	*(unsigned int*) (*(unsigned int*) (int) &d2_GuiElementTable +
					  *(int*) (*(unsigned int*) &d2_CurrentWindowId * HUD_WIN_STRIDE +
							   ((int) &d2_GuiElementTable + HUD_WIN_CHILD_OFF)) *
						  HUD_CTRL_STRIDE +
					  HUD_CTRL_FLAG_B) = 1;
	d2_SetForm(cut_DuelHudFormId, 0);
	io_AppendText((char*) ((int) &str_dollar_C));
	d2_ClearCombatHudSlots();
	d2_InitCombatUnitCards();
}

#undef HUD_CTRL_STRIDE
#undef HUD_WIN_STRIDE
#undef HUD_WIN_CHILD_OFF
#undef HUD_CTRL_FLAG_A
#undef HUD_CTRL_GAUGE_OFF
#undef HUD_CTRL_GAUGE_TYPE
#undef HUD_CTRL_FLAG_B
#undef HUD_WIN_WIDTH
#undef HUD_DIALOG_SLOT_OFF

/* --- d2_DestroyCombatHud.c --- */

/* ADDRESS: GOLD 0x004d6b70 */
/* ADDRESS: GOLDTL 0x004d7f70 */
/* ADDRESS: GOLDDETL 0x004c4ec0 */
/* ADDRESS: GOLDDE 0x004d6b70 */
void d2_DestroyCombatHud(void)
{
	d2_DestroyForm(*(unsigned int*) &d2_CombatUnitCardFormId);
	*(unsigned int*) &d2_CombatUnitCardFormId = 0;
	cut_ClearStatusOverlaySlots();
	d2_ClearCombatHudSlots();
}

/* --- cut_UpdateCombatTeamAI.c --- */

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004d7fa0 */
void cut_UpdateCombatTeamAI(int ctx, int teamPtr)
{
	int rec;
	int level;
	int countC0;
	int count80;
	int i;
	char* base;
	char* list;
	char* s;
	CUT_ENTITY_SLOT* slotPtr;
	char* targetPtr;
	char* found;

	float point[4];
	int entityId;
	int status;
	double ratio;
	double val;

	level = cut_DuelTurnCounter;
	if (level < 1) {
		return;
	}
	list = (char*) cut_ActiveBattleContext;
	if (teamPtr == (int) cut_CombatDefenderEntity) {
		base = list + 0xc0;
	}
	else {
		base = list + 0x80;
	}
	count80 = 0;
	for (i = 0; i < 0x10; i++) {
		entityId = *(int*) (list + 0x80 + i * 4);
		if (entityId != -1) {
			s = (char*) gm_LookupEntityRecordIn32SlotTable(entityId);
			if (s[8] != 0 && s[8] != 4) {
				count80++;
			}
		}
	}
	countC0 = 0;
	for (i = 0; i < 0x10; i++) {
		entityId = *(int*) (list + 0xc0 + i * 4);
		if (entityId != -1) {
			s = (char*) gm_LookupEntityRecordIn32SlotTable(entityId);
			if (s[8] != 0 && s[8] != 4) {
				countC0++;
			}
		}
	}
	if (teamPtr == (int) cut_CombatDefenderEntity) {
		ratio = (double) countC0 / (double) count80;
	}
	else {
		ratio = (double) count80 / (double) countC0;
	}
	if (ratio <= 0.5 && (unsigned short) gm_RandomMod(0x64) > 0x14) {
		found = 0;
		i = 0;
		while (i < 0x10 && found == 0) {
			entityId = *(int*) (base + i * 4);
			if (entityId != -1) {
				found = (char*) gm_LookupEntityRecordIn32SlotTable(entityId);
			}
			i++;
		}
		if (found == 0) {
			return;
		}
		slotPtr = (CUT_ENTITY_SLOT*) gm_FindOrCreateEntitySlot((int) ctx, found);
		slotPtr->f_0 = ((ENTITY_SLOT*) found)->entity_id.s32;
		slotPtr->f_4 = 5;
		return;
	}
	rec = ctx;
	for (teamPtr = 0; teamPtr < 0x10; teamPtr++) {
		entityId = *(int*) (base + teamPtr * 4);
		if (entityId != -1) {
			CUT_ENTITY_SLOT tmp;
			s = (char*) gm_LookupEntityRecordIn32SlotTable(entityId);
			slotPtr = (CUT_ENTITY_SLOT*) gm_FindOrCreateEntitySlot((int) rec, s);
			tmp = *slotPtr;
			val = gm_GetEntityHealthRatio(s) * 100.0;
			status = val;
			if (status >= 0x14) {
				goto attack;
			}
			if ((unsigned short) gm_RandomMod(0x64) <= 0x1e) {
			attack:
				targetPtr = (char*) cut_FindCombatTarget(s);
				if (targetPtr == 0) {
					continue;
				}
				tmp.f_0 = ((ENTITY_SLOT*) s)->entity_id.s32;
				tmp.f_4 = 2;
				tmp.f_10 = *(int*) (targetPtr + 4);
				cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &tmp);
			}
			else {
				int scene;

				int map_y;
				float height;
				scene = *(int*) (d3_ActiveScene + 0xb0);
				targetPtr = d3_FindNearestEscapeNode((ENTITY_SLOT*) s);
				d3_TransformPoint(targetPtr, targetPtr + 0x4c, point);
				status = d3sm_3D2SuperMap((float*) scene, point, &ctx, &map_y, &height);
				if (status != 0) {
					continue;
				}
				tmp.f_0 = ((ENTITY_SLOT*) s)->entity_id.s32;
				tmp.f_10 = ctx;
				tmp.f_4 = 3;
				tmp.f_14 = map_y;
				cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &tmp);
			}
		}
	}
}
#endif

/* --- cut_StartCombatAttack.c --- */

/* Dispatches the message task of one order record: looks up the order and its
   entity, picks the dialog page by order kind and entity state, and creates the
   message task. */
/* ADDRESS: GOLDTL 0x004d8200 */
/* ADDRESS: GOLDDETL 0x004c4ef0 */
/* ADDRESS: GOLDDE 0x004d6ba0 */
void cut_StartCombatAttack(int* p)
{
	float height;
	int save;
	char* map;
	WEAPON_SPEC* r;
	char* q;
	char* c;
	CH_ACTION_RECORD* task;
	ENTITY_SLOT* rec;
	int i;
	int ext;
	ENTITY_SLOT* ent;

	map = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	if (p[1] == 0) {
		return;
	}
	if (p[0] == -1) {
		return;
	}
	rec = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(p[0]);
	r = (WEAPON_SPEC*) gm_GetEquippedCombatGear((char*) rec);
	save = rec->home_building.s32;
	ent = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(p[4]);
	if (ent != 0) {
		ent->f_24 = p[10];
	}
	if (r != 0) {
		if (r->f_0 == 0x174) {
			goto block_174;
		}
		if (r->f_0 == 0x176) {
			goto check_174;
		}
	}
	if (*((char*) p + 0x1d) != 0) {
		q = rec->character_instance.p;
		c = *(char**) (q + 0x128);
		if (c == 0 || c[9] == '-' || c[9] == ':') {
			goto make_task;
		}
	}
	goto check_174;
make_task:
	if ((unsigned short) gm_RandomMod(10) > 8) {
		if (*(int*) (save + 4) == *(int*) ((char*) cut_CombatDefenderEntity + 4)) {
			d3snd_QueueSound(rec->entity_index.u16, cut_AttackerAttackSampleBank, "_K_C2C_ANGRIFF", -1, 500);
		}
		else {
			d3snd_QueueSound(rec->entity_index.u16, cut_DefenderAttackSampleBank, "_K_C2C_ANGRIFF", -1, 500);
		}
	}
	i = p[8];
	ext = p[9];
	if (i != 0) {
		ent->f_24 -= ext;
	}
	if (r == 0) {
		ch_QueuePlayAnimation(rec->character_instance.p, "kampf/schlagen1", 1);
	}
	else {
		if (r->f_0 == 0) {
			if (i != 0) {
				task = (CH_ACTION_RECORD*)
					ch_CreateQueuedAction(rec->character_instance.p, (int (*)(void)) gm_ResolveDuelHit, 8, 0x2e, 1);
			}
			else {
				task = (CH_ACTION_RECORD*)
					ch_CreateQueuedAction(rec->character_instance.p, (int (*)(void)) gm_ResolveDuelHit, 2, 0x2e, 1);
			}
		}
		else if (i != 0) {
			task = (CH_ACTION_RECORD*)
				ch_CreateQueuedAction(rec->character_instance.p, (int (*)(void)) gm_ResolveDuelHit, 6, 0x2e, 1);
		}
		else {
			task = (CH_ACTION_RECORD*)
				ch_CreateQueuedAction(rec->character_instance.p, (int (*)(void)) gm_ResolveDuelHit, 2, 0x2e, 1);
		}
		task->unbekannt_178 = 1.4f;
		task->f_17c.ip = (int*) ent;
		task->f_180.u16p = (unsigned short*) rec;
		task->f_184 = ext;
		task->f_188 = *(int*) (save + 4);
		strcpy(((char*) task) + 0xf0, ((char*) r) + 0x11);
		if ((r->f_0 == 0x16e || r->f_0 == 0x172) && i != 0) {
			p[0] = -1;
			p[1] = 0;
		}
	}
	ch_CreateAction(rec->character_instance.p, 0x3b, cut_RandMod(0x1e) + 0x8c);
check_174:
	if (r->f_0 != 0x174) {
		goto check_pot_throw;
	}
block_174:
	if (p[8] == 0) {
		goto check_pot_throw;
	}
	task = (CH_ACTION_RECORD*)
		ch_CreateQueuedAction(rec->character_instance.p, (int (*)(void)) cut_FinishBombThrow, 6, 0x2e, 1);
	task->f_17c.ip = (int*) ent;
	task->f_180.u16p = (unsigned short*) rec;
	task->f_184 = p[5];
	task->f_188 = p[6];
	q = ((char*) task) + 0xf0;
	*(blk24*) q = *(blk24*) "spezial/einhaendig_vom_boden_nehmen";
	if (*(int*) (((char*) cut_ActivePlayerEntity) + 4) == cut_CombatActive) {
		unsigned int tileX;
		int tileY;
		if (!d3sm_3D2SuperMap(
				(float*) map,
				(float*) (*(int*) (rec->character_instance.p + 0x34) + 0x4c),
				&d2_CursorLayoutHoriz,
				&d2_CursorPtTop,
				&height
			)) {
			return;
		}
		gm_FindBestBalancedTile((char*) rec, d2_CursorLayoutHoriz, d2_CursorPtTop, 8, &tileX, (unsigned int*) &tileY);
		cm_RequestChTalkAction((char*) *(int*) (rec->character_instance.p + 0x34), (int) tileX, tileY, 0);
		p[0] = -1;
		p[1] = 0;
	}
check_pot_throw:
	if (r->f_0 != 0x176) {
		return;
	}
	if (*((char*) p + 0x1d) == 0) {
		return;
	}
	task = (CH_ACTION_RECORD*)
		ch_CreateQueuedAction(rec->character_instance.p, (int (*)(void)) cut_FinishPotThrow, 5, 0x2e, 1);
	task->f_17c.u16p = (unsigned short*) rec;
	task->f_180.s32 = p[5];
	task->f_184 = p[6];
	task->f_188 = *(int*) (save + 4);
	strcpy(((char*) task) + 0xf0, ((char*) r) + 0x11);
	ch_CreateAction(rec->character_instance.p, 0x3b, cut_RandMod(0x1e) + 0x8c);
	sb_PlayVoice((void*) cut_BombSampleBank, "topfwerfen_s", 1, 0x3f, 0x7f, 0, 0);
	p[0] = -1;
	p[1] = 0;
}

/* --- gm_CancelEntityActionQueue.c --- */

/* ADDRESS: GOLDTL 0x004d85c0 */
/* ADDRESS: GOLDDETL 0x004c52b0 */
/* ADDRESS: GOLDDE 0x004d6f60 */
void gm_CancelEntityActionQueue(int* request)
{
	ENTITY_SLOT* record;

	if (request[1] == 0) {
		return;
	}
	if (request[0] == -1) {
		return;
	}
	record = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(request[0]);
	if (record == 0) {
		return;
	}
	ch_CancelActionQueue((char*) record->character_instance.s32);
}

/* --- cut_QueueHideCharacter.c --- */

typedef struct {
	short v[7];
} stamp14;
/* SIZE 0xe */

/* ADDRESS: GOLDDETL 0x004c52e0 */
/* ADDRESS: GOLDDE 0x004d6f90 */
void cut_QueueHideCharacter(int* a)
{
	char* e;
	char* o;

	if (a[1] == 0 || a[0] == -1) {
		return;
	}
	e = (char*) gm_LookupEntityRecordIn32SlotTable(a[0]);
	o = (char*) ch_CreateQueuedAction(
		(char*) ((ENTITY_SLOT*) e)->character_instance.s32,
		(int (*)(void)) ch_HideAttachedCharacter,
		5,
		0x2e,
		1
	);
	((CH_ACTION_RECORD*) o)->f_17c.p = e;
	*(stamp14*) (o + 0xf0) = *(stamp14*) "gestik/jubeln";
}

/* --- gm_StartGroundCollectAction.c --- */

/* ADDRESS: GOLD 0x004d7000 */
/* ADDRESS: GOLDDETL 0x004c5350 */
/* ADDRESS: GOLDDE 0x004d7000 */
void gm_StartGroundCollectAction(int* args)
{
	ENTITY_SLOT* e;
	unsigned short* s;
	char* p;
	char* o;

	if (args[1] == 0 || args[0] == -1) {
		return;
	}
	e = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(args[0]);
	s = e->home_building.u16p;
	ch_CancelActionQueue((char*) e->character_instance.s32);
	p = d3_FindSceneObject(0, 0x40, 0, (char*) (args + 4));
	if (p == 0) {
		return;
	}
#ifdef REBREW_GOLD
	*(int*) (*(char**) (p + 0x200) + 0xa) = *s;
#else
	*(int*) (*(char**) (p + 0x204) + 0xa) = *s;
#endif
	o = (char*)
		ch_CreateQueuedAction((char*) e->character_instance.s32, (int (*)(void)) cut_CollectGroundItem, 5, 0x2e, 1);
	((CH_ACTION_RECORD*) o)->f_17c.p = (char*) e;
	((CH_ACTION_RECORD*) o)->f_180.p = p;
	*(blk24*) (o + 0xf0) = *(blk24*) "spezial/einhaendig_vom_boden_nehmen";
}

/* --- gm_StartGroundPickupAnimation.c --- */

/* ADDRESS: GOLDDETL 0x004c53f0 */
/* ADDRESS: GOLDDE 0x004d70a0 */
void gm_StartGroundPickupAnimation(int* a)
{
	ENTITY_SLOT* e;
	char* q;
	char* o;
	int h;

	if (a[1] == 0 || a[0] == -1) {
		return;
	}
	e = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(a[0]);
	ch_CancelActionQueue((char*) e->character_instance.s32);
	d3_FindSceneObject(0, 0x40, 0, (char*) (a + 4));
	h = e->f_1ac;
	if (h != 0) {
		q = *(char**) (e->character_instance.p + 0x34);
		d3_ApplyWorldTransformToObject((char*) h, q + 0x4c, q + 0x18c);
		d3_SetObjectVisible((char*) h, 1);
		e->f_1ac = 0;
	}
	o = ch_CreateAction((char*) e->character_instance.s32, 0x2e, 1);
	*(blk24*) (o + 0xf0) = *(blk24*) "spezial/einhaendig_vom_boden_nehmen";
}

/* --- cut_CancelActorActions.c --- */

/* ADDRESS: GOLDDETL 0x004c54a0 */
/* ADDRESS: GOLDDE 0x004d7150 */
void cut_CancelActorActions(void* request)
{
	char buf[0x100];

	cut_CombatCancelledEntity = (int) gm_LookupEntityRecordById(*(int*) request);
	io_FormatTextBuffer(buf, 0x11b7, *(unsigned short*) cut_CombatCancelledEntity);
	d2_ShowStatusBanner(buf);
}

/* --- d3_UpdateConquerFlag.c --- */

#if defined(REBREW_GOLD)
#define FLAG_OWNER_OFF 0x200
#define FLAG_OBJ_OFF 0x204
#define FLAG_BITS_OFF 0x212
#define FLAG_BITS_MASK 0xf7
#define FLAG_BITS_OR 0x44
#else
#define FLAG_OWNER_OFF 0x204
#define FLAG_OBJ_OFF 0x208
#define FLAG_BITS_OFF 0x216
#define FLAG_BITS_MASK 0xfd
#define FLAG_BITS_OR 0x11
#endif

/* ADDRESS: GOLDTL 0x004d87f0 */
/* ADDRESS: GOLDDETL 0x004c54e0 */
/* ADDRESS: GOLDDE 0x004d7190 */
void d3_UpdateConquerFlag(int* orderRecord)
{
	char buf[0x100];
	float rotation[3];
	float position[4];
	char* info;
	ENTITY_SLOT* ent = 0;
	char* obj;
	BUILDING_RECORD* mode;
	unsigned char lod;

	ent = 0;
	if (orderRecord[1] == 0) {
		return;
	}
	info = d3_FindSceneObject(0, 0x40, 0, (char*) orderRecord + 0x10);
	if (orderRecord[0] != -1) {
		ent = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(orderRecord[0]);
		*(unsigned short*) (ent->character_instance.s32 + 0x8c) |= 0x400;
		io_FormatTextBuffer(buf, 0x11b8, ent->entity_index.u16);
		d2_ShowStatusBanner(buf);
	}
	if (*(char**) (info + FLAG_OWNER_OFF) != ((char*) ent)) {
		if (*(int*) (info + FLAG_OBJ_OFF) != 0) {
			d3_DestroyObject(*(D3_OBJECT**) (info + FLAG_OBJ_OFF));
			*(int*) (info + FLAG_OBJ_OFF) = 0;
		}
		if (ent != 0) {
			rotation[0] = 0.0f;
			rotation[1] = 0.0f;
			rotation[2] = 0.0f;
			d3_TransformPoint(info, info + 0x4c, position);
			obj = (char*) d3_CreateSceneModelObject(0, position, rotation, "ub_FLUCHTFLAGGE");
			cut_combat_Globals.d3_CombatFlagObjects[cut_CombatUnitCount] =
				(char*) d3_CreateSceneModelObject(0, position, rotation, "");
			d3_ApplyObjectAnimation(obj, "sonstiges/anim_FLUCHTFLAGGE.baf", 1);
			mode = (BUILDING_RECORD*) ent->home_building.ip;
			if (mode != 0 && *(int*) ((char*) mode + 0x54) != 0 &&
				(*((char*) mode + 2) == 5 || *((char*) mode + 2) == 6 || *((char*) mode + 2) == 7)) {
				lod = mode->f_54 + 0x67;
			}
			else {
				lod = 0;
			}
			if (lod != 0) {
				SelectTextureSet(obj, *(void**) (obj + 0x1cc), lod, 1);
			}
			sprintf(obj, "CONQUER_FLAG");
			*(int*) (obj + FLAG_OWNER_OFF) = 0;
			((D3_OBJECT*) obj)->scene_kind = 4;
			((D3_OBJECT*) obj)->pick_mask = 1;
			*(unsigned char*) (obj + FLAG_BITS_OFF) =
				(*(unsigned char*) (obj + FLAG_BITS_OFF) & FLAG_BITS_MASK) | FLAG_BITS_OR;
			*(int*) (info + FLAG_OBJ_OFF) = (int) obj;
		}
		else {
			*(int*) (info + FLAG_OBJ_OFF) = 0;
		}
	}
	*(int*) (info + FLAG_OWNER_OFF) = (int) ent;
}

#undef FLAG_OWNER_OFF
#undef FLAG_OBJ_OFF
#undef FLAG_BITS_OFF
#undef FLAG_BITS_MASK
#undef FLAG_BITS_OR

/* --- cut_ExecuteCombatAttack.c --- */

#pragma intrinsic(memset)
/* SIZE 0x2c: event record passed to cm_SendCutCommand55 */
typedef struct {
	unsigned int ent;
	unsigned int kind;
	unsigned int p8;
	unsigned int pc;
	unsigned int target;
	unsigned int p14;
	unsigned int p18;
	unsigned char busy;
	unsigned char done;
	char p1e[2];
	int hit;
	int amount;
	unsigned int p28;
} Ev_4d89c0;

/* ADDRESS: GOLDTL 0x004d89c0 */
/* ADDRESS: GOLDDETL 0x004c56b0 */
/* ADDRESS: GOLDDE 0x004d7360 */
unsigned int cut_ExecuteCombatAttack(int ctx, unsigned int actor, int target)
{
	Ev_4d89c0 ev;
	int scene_supermap;
	WEAPON_SPEC* weapon;
	int item;

	scene_supermap = *(int*) (d3_ActiveScene + 0xb0);
	memset(&ev, 0, sizeof(ev));
	ev.ent = *(unsigned int*) (actor + 4);
	ev.kind = 2;
	ev.target = *(unsigned int*) (target + 4);
	if (*(char*) (actor + 0x1c4) == 1 || *(char*) (actor + 0x1c4) == 2 || *(char*) (actor + 0x1c4) == 3) {
		ev.busy = 1;
	}
	weapon = (WEAPON_SPEC*) gm_GetEquippedCombatGear((void*) actor);
	if ((weapon->f_58 != 1 && weapon->f_58 != 2) || (item = (int) gm_FindEntityActiveItem((void*) actor)) == 0 ||
		*(int*) (item + 0x20) > 0) {
		if ((weapon->f_0 != 0x154 && weapon->f_0 != 0x156 && weapon->f_0 != 0x158 && weapon->f_0 != 0x16e &&
			 weapon->f_0 != 0x172 && weapon->f_0 != 0 && weapon->f_0 != 0x176) ||
			!(gm_CalcEntityFlatDistance((char*) actor, *(char**) (*(int*) (target + 0x184) + 0x34)) > weapon->f_c)) {
			if (*(int*) (*(int*) (actor + 0x184) + 0x128) == 0) {
				int roll;
				int building;
				int chance;
				int hit;

				roll = gm_RandomMod(0xff);
				building = *(int*) (actor + 0x16c);
				chance = (weapon->f_4 * 0.01) * *(unsigned char*) (actor + 0x83);
				if (roll > 0xff - chance) {
					hit = 1;
				}
				else {
					hit = 0;
				}
				if (hit) {
					ev.amount = (unsigned int) (cut_RandMod(weapon->f_6.u8 - weapon->f_5.u8) + weapon->f_5.u8) *
								*(float*) (target + 0x1c) * 0.01;
				}
				else {
					ev.amount = 0;
				}
				if (building != 0 && gm_HasActiveSpecialObject((void*) building, 0x2b9)) {
					ev.amount = ev.amount * 1.25f;
				}
				ev.done = 1;
				ev.hit = hit;
				if (*(int*) ((char*) cut_ActivePlayerEntity + 4) == cut_CombatActive && weapon->f_58 == 0) {
					int found;
					int count;
					int slot;
					int i;

					found = 0;
					count = *(unsigned char*) ((char*) cut_ActiveBattleContext + 0x30);
					for (i = 0; i < count; i++) {
						if (*(int*) ((char*) cut_ActiveBattleContext + 0x34 + i * 4) != -1 &&
							ctx != (int) (cutscene_Workspace.cut_ParticipantSlots + i * 0x35c)) {
							found = (int) (cutscene_Workspace.cut_ParticipantSlots + i * 0x35c);
							break;
						}
					}
					slot = (int) gm_FindOrCreateEntitySlot(found, (char*) target);
					if (*(int*) (slot + 8) == -1 || cm_GetCommandStatus(*(int*) (slot + 8))) {
						*(int*) (slot + 8) = -1;
						if (*(int*) (slot + 4) == 0) {
							item = (int) gm_FindEntityActiveItem((void*) target);
							if (item != 0 && *(int*) (item + 0x20) > 0) {
								*(int*) (slot + 8) =
									cut_AssignTargetOrder((char*) found, (char*) target, (char*) actor, 0, 0);
							}
						}
					}
				}
				cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x20000000, 0);
				return cm_SendCutCommand55((void*) actor, 2, &ev);
			}
		}
		else {
			int spalte;
			int zeile;
			int hoehe;

			if (*(int*) (*(int*) (actor + 0x184) + 0x128) == 0 && !ev.busy &&
				d3sm_3D2SuperMap(
					(float*) scene_supermap,
					(float*) (*(int*) (*(int*) (target + 0x184) + 0x34) + 0x4c),
					&spalte,
					&zeile,
					(float*) &hoehe
				) != 0 &&
				gm_FindNearestWalkableTile(spalte, zeile, &spalte, &zeile) != 0) {
				return cm_RequestChTalkAction((char*) *(int*) (*(int*) (actor + 0x184) + 0x34), spalte, zeile, 0);
			}
		}
	}
	return 0xffffffff;
}

#pragma function(memset)

/* --- gm_UpdateTaskProgress.c --- */

typedef struct TaskRec {
	int type;  /* 0x00 */
	int state; /* 0x04 */
	int timer; /* 0x08 */
	char c0c;  /* 0x0c */
	char pad0d[3];
	int f10;  /* 0x10 */
	int f14;  /* 0x14 */
	int f18;  /* 0x18 */
	char c1c; /* 0x1c */
	char c1d; /* 0x1d */
	char pad1e[2];
	int f20;   /* 0x20 */
	int f24;   /* 0x24 */
	int pad28; /* 0x28 */
} TaskRec;

typedef struct MsgRec {
	int f[11];
} MsgRec;

#define ENTITY_OBJECT(e) (*(int*) (*(int*) ((e) + 0x184) + 0x34))

/* ADDRESS: GOLDTL 0x004d8d00 */
/* ADDRESS: GOLDDETL 0x004c59f0 */
/* ADDRESS: GOLDDE 0x004d76a0 */
void gm_UpdateTaskProgress(char* kontext)
{
	char talk_buf_b[0x30];
	char talk_buf_d[0x30];
	char talk_buf_c[0x30];
	char talk_buf_a[0x30];
	int ziel_entity_oder_null;
	int i;
	MsgRec nachricht;
	float welt_vec[4];
	float hoehe;
	int bereit;
	char* ziel;
	char* szenen_basis;
	WEAPON_SPEC* waffe;
	int begehbare_zeile;
	int begehbare_spalte;
	char* ziel_objekt;
	TaskRec* aufgabe;
	char* entity_zeiger;
	int anzahl;

	ziel_entity_oder_null = 0;
	szenen_basis = (char*) *(int*) (d3_ActiveScene + 0xb0);
	i = ziel_entity_oder_null;
	for (; i < 0x10; i++) {
		if (cut_CombatCancelledEntity) {
			return;
		}
		aufgabe = (TaskRec*) (kontext + 0x94) + i;
		if (aufgabe) {
			nachricht = *(MsgRec*) aufgabe;
		}
		if (aufgabe->state != 0 && aufgabe->type != -1) {
			ziel_objekt = (aufgabe->state == 5) ? (char*) gm_LookupEntityRecordById(aufgabe->type)
												: (char*) gm_LookupEntityRecordIn32SlotTable(aufgabe->type);
			waffe = (WEAPON_SPEC*) gm_GetEquippedCombatGear(ziel_objekt);
			if (!ziel_objekt || !*((unsigned char*) ziel_objekt + 8)) {
				if (waffe) {
					aufgabe->type = -1;
					aufgabe->state = 0;
					return;
				}
			}
			switch (aufgabe->state) {
			case 5:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				nachricht.f[0] = *(int*) (ziel_objekt + 4);
				nachricht.f[1] = 0;
				cm_SendCutCommand55(ziel_objekt, 7, nachricht.f);
				aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				break;
			case 1:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				if (!aufgabe->c0c) {
					if (!gm_FindNearestWalkableTile(aufgabe->f10, aufgabe->f14, &begehbare_spalte, &begehbare_zeile)) {
						break;
					}
					sprintf(talk_buf_a, "cmb_%i", *(int*) (ziel_objekt + 4));
					aufgabe->c0c = 1;
					cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
					aufgabe->timer = cm_RequestChTalkAction(talk_buf_a, begehbare_spalte, begehbare_zeile, 0);
				}
				else {
					d3_GridPointToWorld(szenen_basis, aufgabe->f10, aufgabe->f14, welt_vec);
					if (!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							30.0f
						)) {
						break;
					}
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				}
				break;
			case 2:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				ziel = (char*) gm_LookupEntityRecordIn32SlotTable(aufgabe->f10);
				if (ziel) {
					if (!*((unsigned char*) ziel + 8) ||
						*(int*) ((*(int*) (((ENTITY_SLOT*) ziel)->character_instance.s32 + 0x34)) + 0x218) == 1 ||
						ziel_objekt == 0 || *((unsigned char*) ziel_objekt + 8) == 0) {
						nachricht.f[0] = *(int*) (ziel_objekt + 4);
						nachricht.f[1] = 0;
						cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
						aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
						break;
					}
				}
				if (waffe->f_58 == 1 || waffe->f_58 == 2) {
					anzahl = (int) gm_FindEntityActiveItem(ziel_objekt);
					if (anzahl && *(int*) (anzahl + 0x20) <= 0) {
						nachricht.f[0] = *(int*) (ziel_objekt + 4);
						nachricht.f[1] = 0;
						aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
						break;
					}
				}
				bereit = 1;
				if (waffe->f_0 != 0x174) {
					if (waffe->f_0 == 0x176) {
						if (ziel) {
							int objekt = ENTITY_OBJECT(ziel);

							if (gm_CalcEntityFlatDistance(ziel_objekt, (char*) objekt) > waffe->f_c) {
								bereit = 0;
							}
							if (!aufgabe->c0c &&
								gm_CalcEntityFlatDistance(ziel_objekt, (char*) objekt) < waffe->f_c * 0.1) {
								bereit = 0;
							}
						}
						else {
							if (gm_GetEntityGridDistance(ziel_objekt, aufgabe->f14, aufgabe->f18) > waffe->f_c) {
								bereit = 0;
							}
							if (!aufgabe->c0c &&
								gm_GetEntityGridDistance(ziel_objekt, aufgabe->f14, aufgabe->f18) < waffe->f_c * 0.1) {
								bereit = 0;
							}
						}
					}
					else {
						if (ziel) {
							if (gm_CalcEntityFlatDistance(ziel_objekt, (char*) ENTITY_OBJECT(ziel)) > waffe->f_c) {
								bereit = 0;
							}
						}
						else {
							if (gm_GetEntityGridDistance(ziel_objekt, aufgabe->f14, aufgabe->f18) > waffe->f_c) {
								bereit = 0;
							}
						}
					}
				}
				else {
					bereit = 0;
					if (!aufgabe->c1d && !aufgabe->c0c) {
						if (gm_FindNearestWalkableTile(
								aufgabe->f14,
								aufgabe->f18,
								&begehbare_spalte,
								&begehbare_zeile
							)) {
							aufgabe->f14 = begehbare_spalte;
							aufgabe->f18 = begehbare_zeile;
							cm_RequestChTalkAction((char*) ENTITY_OBJECT(ziel_objekt), aufgabe->f14, aufgabe->f18, 0);
						}
						aufgabe->c0c = 1;
					}
					else if (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) == 0 && aufgabe->c0c) {
						d3_GridPointToWorld(szenen_basis, aufgabe->f14, aufgabe->f18, welt_vec);
						if (CompareVector3WithinTolerance(
								welt_vec,
								(float*) (ENTITY_OBJECT(ziel_objekt) + 0x4c),
								120.0f
							)) {
							bereit = 1;
						}
						else {
							bereit = 0;
						}
					}
				}
				if (bereit != *((unsigned char*) aufgabe + 0x1d) ||
					*(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) == 0) {
					*((unsigned char*) aufgabe + 0x1d) = bereit;
					if (bereit) {
						int treffer;

						if (waffe->f_58 == 2) {
							treffer = 1;
						}
						else {
							int trupp = *(int*) (ziel_objekt + 0x16c);
							int wurf = gm_RandomMod(0xff);
							int chance;

							if (trupp == (int) cut_CombatAttackerEntity) {
								chance = ((waffe->f_4 * 0.01) * *((unsigned char*) ziel_objekt + 0x83)) *
										 cut_CombatDamageScale;
							}
							else {
								chance = (waffe->f_4 * 0.01) * *((unsigned char*) ziel_objekt + 0x83);
							}
							if (wurf > 0xff - chance) {
								treffer = 1;
							}
							else {
								treffer = 0;
							}
						}
						if (treffer) {
							if (ziel) {
								aufgabe->f24 = (cut_RandMod(waffe->f_6.u8 - waffe->f_5.u8) + waffe->f_5.u8) *
											   ((ENTITY_SLOT*) ziel)->scale.f32 * 0.01;
							}
							else {
								aufgabe->f24 = (cut_RandMod(waffe->f_6.u8 - waffe->f_5.u8) + waffe->f_5.u8) * 9.0;
							}
						}
						else {
							aufgabe->f24 = 0;
						}
						aufgabe->f20 = treffer;
						if (treffer && *(int*) (ziel_objekt + 0x16c) &&
							gm_HasActiveSpecialObject((void*) *(int*) (ziel_objekt + 0x16c), 0x2b9)) {
							aufgabe->f24 = aufgabe->f24 * 1.25f;
						}
						if (*(int*) ((char*) cut_ActivePlayerEntity + 4) == cut_CombatActive && waffe->f_58 == 0 &&
							ziel) {
							char* kampf = (char*) cut_ActiveBattleContext;
							int anzahl = *((unsigned char*) kampf + 0x30);
							char* gegner = 0;
							char* platz;
							int k;

							for (k = 0; k < anzahl; k++) {
								if (((int*) (kampf + 0x34))[k] != -1 &&
									kontext != cutscene_Workspace.cut_ParticipantSlots + k * 0x35c) {
									gegner = cutscene_Workspace.cut_ParticipantSlots + k * 0x35c;
									break;
								}
							}
							platz = (char*) gm_FindOrCreateEntitySlot((int) gegner, ziel);
							if (*(int*) (platz + 8) == -1 || cm_GetCommandStatus(*(int*) (platz + 8))) {
								*(int*) (platz + 8) = -1;
								if (*(int*) (platz + 4) == 0) {
									char* gegenstand = (char*) gm_FindEntityActiveItem(ziel);

									if (gegenstand && *(int*) (gegenstand + 0x20) > 0) {
										cm_RequestChangeBits(*(int*) (ziel_objekt + 4), 0x1c8, 4, 0x20000000, 0);
										*(int*) (platz + 8) = cut_AssignTargetOrder(gegner, ziel, ziel_objekt, 0, 0);
									}
								}
							}
						}
					}
				}
				if (waffe->f_58 == 0) {
					if (!aufgabe->c1d && *(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) == 0 && !aufgabe->c1c) {
						if (!d3sm_3D2SuperMap(
								(float*) szenen_basis,
								(float*) (ENTITY_OBJECT(ziel) + 0x4c),
								&begehbare_spalte,
								&begehbare_zeile,
								&hoehe
							)) {
							break;
						}
						aufgabe->f14 = begehbare_spalte;
						aufgabe->f18 = begehbare_zeile;
						sprintf(talk_buf_d, "cmb_%i", *(int*) (ziel_objekt + 4));
						aufgabe->timer = cm_RequestChTalkAction(
							talk_buf_d,
							begehbare_spalte,
							begehbare_zeile,
							(char*) ENTITY_OBJECT(ziel)
						);
					}
				}
				else if (waffe->f_58 == 1 || waffe->f_0 == 0x176) {
					if (!aufgabe->c1d && *(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) == 0 && !aufgabe->c1c) {
						int spalte;
						int zeile;

						if (!d3sm_3D2SuperMap(
								(float*) szenen_basis,
								(float*) (ENTITY_OBJECT(ziel_objekt) + 0x4c),
								&spalte,
								&zeile,
								&hoehe
							)) {
							break;
						}
						if (ziel) {
							if (!d3sm_3D2SuperMap(
									(float*) szenen_basis,
									(float*) (ENTITY_OBJECT(ziel) + 0x4c),
									&aufgabe->f14,
									&aufgabe->f18,
									&hoehe
								)) {
								break;
							}
						}
						if (gm_FindBestBalancedTile(
								ziel_objekt,
								aufgabe->f14,
								aufgabe->f18,
								(waffe->f_c / *(float*) (szenen_basis + 0x10)) * 0.9,
								(unsigned int*) &begehbare_spalte,
								(unsigned int*) &begehbare_zeile
							)) {
							aufgabe->timer = cm_RequestChTalkAction(
								(char*) ENTITY_OBJECT(ziel_objekt),
								begehbare_spalte,
								begehbare_zeile,
								0
							);
						}
					}
				}
				if (aufgabe->c1d && *(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) == 0) {
					if (waffe->f_58 == 2 && aufgabe->f20) {
						cm_RequestChangeBits(*(int*) (ziel_objekt + 4), 0x1c8, 4, 0x20000000, 0);
						cm_SendCutCommand55(ziel_objekt, 2, aufgabe);
						nachricht.f[0] = *(int*) (ziel_objekt + 4);
						nachricht.f[1] = 0;
						if (!d3sm_3D2SuperMap(
								(float*) szenen_basis,
								(float*) (ENTITY_OBJECT(ziel_objekt) + 0x4c),
								&d2_CursorLayoutHoriz,
								&d2_CursorPtTop,
								&hoehe
							)) {
							break;
						}
						if (gm_FindBestBalancedTile(
								ziel_objekt,
								d2_CursorLayoutHoriz,
								d2_CursorPtTop,
								0xc,
								(unsigned int*) &begehbare_spalte,
								(unsigned int*) &begehbare_zeile
							)) {
							aufgabe->timer = cm_RequestChTalkAction(
								(char*) ENTITY_OBJECT(ziel_objekt),
								begehbare_spalte,
								begehbare_zeile,
								0
							);
						}
						aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
					}
					else {
						cm_RequestChangeBits(*(int*) (ziel_objekt + 4), 0x1c8, 4, 0x20000000, 0);
						aufgabe->timer = cm_SendCutCommand55(ziel_objekt, 2, aufgabe);
					}
				}
				if ((waffe->f_0 == 0x16e || waffe->f_0 == 0x172) && aufgabe->f20) {
					if (!d3sm_3D2SuperMap(
							(float*) szenen_basis,
							(float*) (ENTITY_OBJECT(ziel_objekt) + 0x4c),
							&d2_CursorLayoutHoriz,
							&d2_CursorPtTop,
							&hoehe
						)) {
						break;
					}
					if (gm_FindBestBalancedTile(
							ziel_objekt,
							d2_CursorLayoutHoriz,
							d2_CursorPtTop,
							0xc,
							(unsigned int*) &begehbare_spalte,
							(unsigned int*) &begehbare_zeile
						)) {
						aufgabe->timer = cm_RequestChTalkAction(
							(char*) ENTITY_OBJECT(ziel_objekt),
							begehbare_spalte,
							begehbare_zeile,
							0
						);
					}
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				}
				break;
			case 3:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				if (!aufgabe->c0c) {
					if (!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							50.0f
						)) {
						if (gm_FindNearestWalkableTile(
								aufgabe->f10,
								aufgabe->f14,
								&begehbare_spalte,
								&begehbare_zeile
							)) {
							sprintf(talk_buf_c, "cmb_%i", *(int*) (ziel_objekt + 4));
							aufgabe->c0c = 1;
							aufgabe->timer = cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
							aufgabe->timer = cm_RequestChTalkAction(talk_buf_c, begehbare_spalte, begehbare_zeile, 0);
						}
					}
				}
				d3_GridPointToWorld(szenen_basis, aufgabe->f10, aufgabe->f14, welt_vec);
				if (!CompareVector3WithinTolerance(
						welt_vec,
						(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
						50.0f
					)) {
					break;
				}
				cm_SendCutCommand55(ziel_objekt, 1, nachricht.f);
				nachricht.f[0] = *(int*) (ziel_objekt + 4);
				nachricht.f[1] = 0;
				aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				break;
			case 6:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				if (!d3_FindSceneObject(0, 0x40, 0, (char*) &aufgabe->f10)) {
					cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				}
				anzahl = *(int*) (*(int*) (ziel_objekt + 0x184) + 0x128);
				if (!*((unsigned char*) aufgabe + 0x22)) {
					if (!anzahl) {
						aufgabe->c0c = 1;
						cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
						if (!gm_FindNearestWalkableTile(
								*((unsigned char*) aufgabe + 0x20),
								*((unsigned char*) aufgabe + 0x21),
								&begehbare_spalte,
								&begehbare_zeile
							)) {
							break;
						}
						aufgabe->timer = cm_RequestChTalkAction(
							(char*) *(int*) (*(int*) (ziel_objekt + 0x184) + 0x34),
							begehbare_spalte,
							begehbare_zeile,
							0
						);
					}
					else {
						d3_GridPointToWorld(
							szenen_basis,
							*((unsigned char*) aufgabe + 0x20),
							*((unsigned char*) aufgabe + 0x21),
							welt_vec
						);
						if (!CompareVector3WithinTolerance(
								welt_vec,
								(float*) ((*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34)) + 0x4c),
								50.0f
							)) {
							break;
						}
						cm_SendCutCommand55(ziel_objekt, 4, nachricht.f);
						*((unsigned char*) nachricht.f + 0x22) = 1;
						aufgabe->timer = cm_SendCutCommand51(*(int*) (kontext + 0x10), nachricht.f);
					}
				}
				else if (*((unsigned char*) aufgabe + 0x22) == 1) {
					if (anzahl) {
						break;
					}
					if (*(int*) (ziel_objekt + 0x16c) == *(int*) ((int) &cut_CombatDefenderEntity)) {
						entity_zeiger = d3_FindSceneObject(0, 0x100, 0, "dummy_sp_OFF_WARENSAVE");
					}
					else {
						entity_zeiger = d3_FindSceneObject(0, 0x100, 0, "dummy_sp_DEF_WARENSAVE");
					}
					d3_TransformPoint(entity_zeiger, entity_zeiger + 0x4c, welt_vec);
					if (!d3sm_3D2SuperMap(
							(float*) szenen_basis,
							welt_vec,
							&begehbare_spalte,
							&begehbare_zeile,
							&hoehe
						)) {
						break;
					}
					if (!gm_FindNearestWalkableTile(
							begehbare_spalte,
							begehbare_zeile,
							&begehbare_spalte,
							&begehbare_zeile
						)) {
						break;
					}
					*((unsigned char*) nachricht.f + 0x20) = begehbare_spalte;
					*((unsigned char*) nachricht.f + 0x21) = begehbare_zeile;
					*((unsigned char*) nachricht.f + 0x22) = 2;
					cm_SendCutCommand51(*(int*) (kontext + 0x10), nachricht.f);
					aufgabe->timer = cm_RequestChTalkAction(
						(char*) *(int*) (*(int*) (ziel_objekt + 0x184) + 0x34),
						begehbare_spalte,
						begehbare_zeile,
						0
					);
				}
				else if (*((unsigned char*) aufgabe + 0x22) == 2) {
					d3_GridPointToWorld(
						szenen_basis,
						*((unsigned char*) aufgabe + 0x20),
						*((unsigned char*) aufgabe + 0x21),
						welt_vec
					);
					if (!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							50.0f
						)) {
						break;
					}
					cm_SendCutCommand55(ziel_objekt, 5, nachricht.f);
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				}
				break;
			case 4:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				entity_zeiger = d3_FindSceneObject(0, 0x40, 0, (char*) &aufgabe->f10);
				if (entity_zeiger) {
					ziel_entity_oder_null = *(int*) (entity_zeiger + SCENE_ENTITY_OFF);
					d3_TransformPoint(entity_zeiger, entity_zeiger + 0x4c, welt_vec);
				}
				if (entity_zeiger &&
					(!ziel_entity_oder_null ||
					 (gm_EntitiesDifferByOwnerPtr(ziel_objekt, (char*) ziel_entity_oder_null) &&
					  (*((unsigned char*) ziel_entity_oder_null + 8) == 0 ||
					   !CompareVector3WithinTolerance(
						   welt_vec,
						   (float*) ((*(int*) (*(int*) ((char*) ziel_entity_oder_null + 0x184) + 0x34)) + 0x4c),
						   49.5f
					   ))))) {
					if (!aufgabe->c0c) {
						if (!CompareVector3WithinTolerance(
								welt_vec,
								(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
								49.5f
							)) {
							if (gm_FindNearestWalkableTile(
									aufgabe->f20,
									aufgabe->f24,
									&begehbare_spalte,
									&begehbare_zeile
								)) {
								aufgabe->c0c = 1;
								aufgabe->f20 = begehbare_spalte;
								aufgabe->f24 = begehbare_zeile;
								cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
								aufgabe->timer = cm_RequestChTalkAction(
									(char*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34)),
									begehbare_spalte,
									begehbare_zeile,
									0
								);
								goto after2;
							}
						}
					}
					if (aufgabe->c0c == 1 && *(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) == 0 &&
						!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							49.5f
						)) {
						aufgabe->c0c = 0;
						goto after2;
					}
					if (!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							49.5f
						)) {
						break;
					}
					cm_SendCutCommand55(ziel_objekt, 3, nachricht.f);
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
					break;
				}
				else {
					d3_TransformPoint(entity_zeiger, entity_zeiger + 0x4c, welt_vec);
					if (gm_EntitiesDifferByOwnerPtr(ziel_objekt, (char*) *(int*) (entity_zeiger + SCENE_ENTITY_OFF))) {
						if (*((unsigned char*) ziel_entity_oder_null + 8) > 0) {
							if (CompareVector3WithinTolerance(
									welt_vec,
									(float*) (*(int*) (*(int*) (ziel_entity_oder_null + 0x184) + 0x34) + 0x4c),
									49.5f
								)) {
								aufgabe->timer = cut_ExecuteCombatAttack(
									(int) kontext,
									(unsigned int) ziel_objekt,
									*(int*) (entity_zeiger + SCENE_ENTITY_OFF)
								);
								goto after2;
							}
						}
						else {
							goto case4b_msg;
						}
					}
					if (*((unsigned char*) ziel_entity_oder_null + 8) > 0) {
						break;
					}
				case4b_msg:
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
					break;
				}
				break;
			case 7:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				if (!aufgabe->c0c) {
					if (!gm_FindNearestWalkableTile(aufgabe->f10, aufgabe->f14, &begehbare_spalte, &begehbare_zeile)) {
						break;
					}
					sprintf(talk_buf_b, "cmb_%i", *(int*) (ziel_objekt + 4));
					aufgabe->c0c = 1;
					cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
					aufgabe->timer = cm_RequestChTalkAction(talk_buf_b, begehbare_spalte, begehbare_zeile, 0);
				}
				else {
					d3_GridPointToWorld(szenen_basis, aufgabe->f10, aufgabe->f14, welt_vec);
					if (!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							30.0f
						)) {
						break;
					}
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				}
				break;
			case 8:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				if (aufgabe->c0c) {
					break;
				}
				aufgabe->c0c = 1;
				aufgabe->timer = cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
				break;
			after2:;
			}
			*(int*) ((int) &cutscene_Workspace.gm_TaskProgressCounter) += 0x1f;
		}
	}
}

#undef ENTITY_OBJECT

/* --- cut_RunTacticalCombat.c --- */

typedef struct TacticalEnt {
	unsigned short id;
	unsigned char kind;
} TacticalEnt;

typedef struct TacticalParty {
	char pad0[0x30];
	unsigned char count;
	char pad31[3];
	int ids[1];
} TacticalParty;

typedef struct TacticalObj {
	char pad0[0x88];
	int owner;
} TacticalObj;

typedef struct TacticalUnit {
	char pad0[0x184];
	TacticalObj* obj;
} TacticalUnit;

typedef struct TacticalSlot {
	char pad0[0x35c];
} TacticalSlot;
/* SIZE 0x35c */

typedef struct TacticalGame {
	int pad0;
	int player;
} TacticalGame;

/* ADDRESS: GOLD 0x004d88c0 */
/* ADDRESS: GOLDDETL 0x004c6c10 */
/* ADDRESS: GOLDDE 0x004d88c0 */
void cut_RunTacticalCombat(int arg)
{
	unsigned int last;
	int r;
	TacticalEnt* e;
	int id;
	int i;

	last = (unsigned int) tb_TimerTicks - 0x15e;
	r = gm_RandomMod(100);
	cut_RefreshCombatContextCharacters();
	((void (*)(int)) d2_InitCombatHud)(arg);
	tp_cut_CombatAmbientTrack = 0;
	if (r < 0x32) {
		tp_cut_CombatAmbientTrack = msx_StartAmbientTrack("Athmos\\Kampfathmo_1.mp3", 0xb);
	}
	else {
		tp_cut_CombatAmbientTrack = msx_StartAmbientTrack("Athmos\\Kampfathmo_2.mp3", 0xb);
	}
	cut_TacticalCombatPaused = 0;
	while (main_RunFrameLoop((int) cut_RunTacticalCombat, 0xfd6c6) != 0) {
		if (cut_CombatResolved != 0) {
			break;
		}
		if (((*(int*) &gm_ClientModeFlags) & 4) == 0 && io_LastKeyCode == 0x39) {
			cut_TacticalCombatPaused = cut_TacticalCombatPaused == 0;
			for (i = 0; i < 0x20; i++) {
				if (((TacticalUnit**) hud_State.ch_ContextCharacters)[i] != 0 &&
					((TacticalUnit**) hud_State.ch_ContextCharacters)[i]->obj->owner == d3_ActiveScene) {
					ch_SetAnimationPaused(
						((TacticalUnit**) hud_State.ch_ContextCharacters)[i]->obj,
						cut_TacticalCombatPaused
					);
				}
			}
			d2_ShowStatusBanner("");
		}
		if (cut_TacticalCombatPaused != 0) {
			d2_ShowStatusBanner(txt_TextTable.txt_TextEntries[4397]);
		}
		else {
			d2_UpdateCombatFrame((char*) arg);
		}
		if (cut_CombatCancelledEntity != 0 || cut_CombatResolved != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (cut_TacticalCombatPaused == 0) {
			if ((unsigned int) tb_TimerTicks > last + 0x1a4) {
				for (i = 0; i < ((TacticalParty*) cut_ActiveBattleContext)->count; i++) {
					id = ((TacticalParty*) cut_ActiveBattleContext)->ids[i];
					if (id != -1) {
						e = (TacticalEnt*) gm_LookupEntityRecordById(id);
						if (e != 0 && e->kind != 6 && e->kind != 7) {
							cut_AssignCombatTeamOrders((char*) e);
						}
					}
				}
				last = tb_TimerTicks;
			}
			if (((TacticalGame*) cut_ActivePlayerEntity)->player == cut_CombatActive) {
				cut_ResolveCombatWinner((struct COMBAT_WORLD*) ((TacticalParty*) cut_ActiveBattleContext));
				for (i = 0; i < ((TacticalParty*) cut_ActiveBattleContext)->count; i++) {
					if (((TacticalParty*) cut_ActiveBattleContext)->ids[i] != -1) {
						gm_UpdateTaskProgress((char*) &((TacticalSlot*) cutscene_Workspace.cut_ParticipantSlots)[i]);
					}
				}
			}
			if (cut_CombatCancelledEntity != 0 || cut_CombatResolved != 0) {
				d2_DialogCloseRequested = 1;
			}
		}
	}
	d2_DestroyCombatHud();
}
#endif /* !defined(REBREW_SERVER) */

#if !defined(REBREW_SERVER)
CUT_COMBAT_GLOBALS cut_combat_Globals;
#endif
