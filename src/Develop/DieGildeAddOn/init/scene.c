/* clang-format off */
#define GetModuleFileNameA GetModuleFileNameA_in_header
#define WritePrivateProfileStringA WritePrivateProfileStringA_in_header
#define timeGetTime timeGetTime_in_header
#include <stdlib.h>
#include <windows.h>
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/auxillary/bk_box.h"
#include "Develop/DieGildeAddOn/game/client_table_names.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include <string.h>
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/txt_text_ids.h"

#if !defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_tl.h"
#endif
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/object_kinds.h"

#if !defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/client_timer.h"
#endif
#include <stdio.h>
#include "Develop/Units/d2.v1/d2_gui.h"

#if !defined(REBREW_GOLD)
#include "Develop/Units/m_alloc/m_alloc.h"
#endif
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/DieGildeAddOn/game/ch_ground.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/net/nt_connection.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
#include "Develop/Units/d3/d3_gold_scene_visit.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/d3_d3d.h"
#undef GetModuleFileNameA
#undef WritePrivateProfileStringA
#undef timeGetTime

#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif
/* clang-format on */

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#define ADDR_868354 ((int) gm_TownTable + 0x2f4)
#endif
#define ADDR_868C30 ((int) &gm_TownTable + 0xbd0)

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define ADDR_868354 ((int) &gm_TownTable + 0x2f4)
#endif
#define OBJ_SCENE_CHARACTER_END ((int) (ch_CharacterSlots + 0x300))
#define ADDR_538060 ((int) gm_AdvanceGameClock)
#define ADDR_5105A0 ((int) d3_ResolveSceneObjectProtoId)
#define ADDR_510BD0 ((int) d3_InitBuildingSceneAnimRates)
#define ADDR_14D0020 ((int) ch_CharacterSlots)
#define ADDR_14D0C20 ((int) ch_CharacterSlots + 0xc00)

#if !defined(REBREW_GOLD)
#define ADDR_1043695 ((int) d3_Universes + 0x3d5)
#define ADDR_526BF0 ((int) d2_UpdateProgressOverlay)
#endif
#define ENTITY_SLOTS_END_ID ((int) (gm_EntitySlotTable + 0x65402))

#if defined(REBREW_GOLD)
#define D3_OBJ_PARENT_OFF 0x1f8
#define D3_OBJ_CHILD_OFF 0x1fc
#define D3_OBJ_NEXT_OFF 0x1f0
#endif

#if !defined(REBREW_GOLD)
#define D3_OBJ_PARENT_OFF 0x1fc
#define D3_OBJ_CHILD_OFF 0x200
#define D3_OBJ_NEXT_OFF 0x1f4
#endif

#if defined(REBREW_GOLD)
#define OFF_LIST_NEXT 0x1fc
#define OFF_OBJ_NEXT 0x1f0
#endif

#if !defined(REBREW_GOLD)
#define OFF_LIST_NEXT 0x200
#define OFF_OBJ_NEXT 0x1f4
#endif

#if defined(REBREW_GOLD)
/* Two flags of a building object: both are set for the prototype 0x1f, only the first for all others. */
#define OBJECT_BUILDING_FLAGS_OFF 0x212
#define OBJECT_BUILDING_FLAG 4
#define OBJECT_BUILDING_GATE_FLAG 8
#endif

#if !defined(REBREW_GOLD)
/* Two flags of a building object: both are set for the prototype 0x1f, only the first for all others. */
#define OBJECT_BUILDING_FLAGS_OFF 0x216
#define OBJECT_BUILDING_FLAG 1
#define OBJECT_BUILDING_GATE_FLAG 2
#endif

#if defined(REBREW_GOLD)
#define WORLD_OBJ_FLAGS_OFF 0x212
#define WORLD_OBJ_FLAGS_MASK 0xf7
#define WORLD_OBJ_FLAGS_OR 4
#endif

#if !defined(REBREW_GOLD)
#define WORLD_OBJ_FLAGS_OFF 0x216
#define WORLD_OBJ_FLAGS_MASK 0xfd
#define WORLD_OBJ_FLAGS_OR 1
#endif
#define BUILDING_NAME_FORMAT "Building name too long: %s"

#if defined(REBREW_GOLD)
#define D3_UNIVERSE_VIEW_init_AllocateGebaeudeSceneSlot D3_UNIVERSE_VIEW
#endif

#if !defined(REBREW_GOLD)
#define SLOT_ITEM f_204
#endif

#if defined(REBREW_GOLD)
/* Flag byte and flag that a gate clears. */
#define OBJECT_GATE_FLAGS_OFF 0x211
#define OBJECT_GATE_FLAG 0x01
#endif

#if !defined(REBREW_GOLD)
/* Flag byte and flag that a gate clears. */
#define OBJECT_GATE_FLAGS_OFF 0x214
#define OBJECT_GATE_FLAG 0x40
#endif

#if defined(REBREW_GOLD)
/* SIZE 0x3e0 */
struct GOLD_SCENE_CONTEXT_SLOT {
	int p;
	char pad[0x3dc];
};

#endif

#if !defined(REBREW_GOLD)
/* SIZE 0x3dc */
struct SCENE_CONTEXT_SLOT {
	int p;
	char pad[0x3d8];
};

#endif

#if defined(REBREW_GOLD)
typedef struct ObjektPrototype65 {
	char bytes[65];
} ObjektPrototype65;

#endif
/* lpGebaeudePROT row (0x24d bytes); only the leading type byte is read here. */
typedef struct {
	unsigned char type;
	char pad1[0x24c];
} GebProt_5110d0;

/* SIZE 0x8 */
typedef struct {
	char pad0[4];
	int owner;
} Figure;

typedef struct {
	char pad0[4];
	int id;
	char pad8[0x78];
	unsigned char skills[5];
} Figure_cm_DistributeStartingWares;

typedef struct {
	unsigned char id;
	char pad1[3];
	int x4;
	unsigned char type;
	char pad9[3];
	int xc;
	unsigned char x10;
	char pad11[7];
} OfficeSlot;

typedef struct {
	int f0;
	int office_group;
	int role_level;
	int base_pay_units;
	int f10;
	int f14;
} OfficeRole;

#pragma pack(push, 1)
/* SIZE 0x69 */
typedef struct {
	char pad0[0x5d];
	int home;
	char pad61[4];
	int variant;
} Estate;

/* SIZE 0x6 */
typedef struct {
	char pad0[2];
	int id;
} Shop;

#pragma pack(pop)
/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x2ac];
	unsigned short buy[16];
	unsigned short sell[16];
	char pad2ec[8];
} Variant;

#pragma pack(push, 1)
/* 0x868050 */
typedef struct init_Betrieb_Item {
	char type;                /* +0x00 */
	char pad1[0x25];          /* +0x01 */
	unsigned short weight[4]; /* +0x26 */
	unsigned short child[4];  /* +0x2e */
	unsigned short div;       /* +0x36 */
	int cache;                /* +0x38 */
	char pad3c[5];            /* +0x3c */
} init_Betrieb_Item;

/* SIZE 0x29 */
typedef struct {
	unsigned char office;
	int id;
	char pad5[0x22];
	unsigned short slot;
} Player;

/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad1[0x22f];
	unsigned char level;
	char pad231[0x1c];
} Office;

/* SIZE 0x6 */
typedef struct {
	char pad0[2];
	int id;
} Site;

#pragma pack(pop)
/* SIZE 0x8 */
typedef struct {
	char pad0[4];
	int id;
} Handle;

#pragma pack(push, 1)
/* SIZE 0xa9 */
typedef struct {
	unsigned char office;
	int id;
	char pad5[0x20];
	unsigned short unk_25;
	unsigned short slot;
	char pad29[0x33];
	char condition;
	char pad5d[0x4c];
} Player_gm_InitStartingEntitiesAndRelations;

/* SIZE 0xa9: the same record with the union-typed fields other files use */
typedef struct {
	unsigned char office;
	union {
		int s32;
		char* p;
	} id;
	char pad5[0x20];
	unsigned short unk_25;
	unsigned short slot;
	char pad29[0x33];
	union {
		char c;
		unsigned char u8;
	} condition;
	char pad5d[0x4c];
} Gebaeude;

/* SIZE 0x21c */
typedef struct {
	unsigned short slot;
	unsigned char type;
	char pad3;
	int id;
	char pad8[0x15c];
	unsigned char kind;
	char pad165[0xb7];
} Entity;

/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad1[0x222];
	unsigned char slots[6];
	char pad229[6];
	unsigned char f22f;
	unsigned char f230;
	char pad231[0x1c];
} Office_gm_InitStartingEntitiesAndRelations;

/* SIZE 0xf8 */
typedef struct {
	int f0;
	unsigned char b4;
	char pad5[3];
	int f8;
	int fc;
	int f10;
	int f14;
	char pad18[0x10];
	pos14_7f4c00 pos;
	unsigned char b36;
	char pad37[0x21];
	int f58;
	int f5c;
	char pad60[0x98];
} Msg;

#pragma pack(pop)
typedef struct BoxVtx {
	float p[3];
	char padc[0x44];
} BoxVtx;

typedef BoxVtx* (*BoxFn)(char* name, char* obj, float* m);

typedef struct Query {
	int count;
	char* list[0x200];
	char path[0x80];
} Query;

/* SIZE 0x2f4 */
typedef struct {
	char name[0x54];
	short used;
	char pad56[0x2f4 - 0x56];
} Variant_gm_LoadCityMap;

/* SIZE 0x40 */
typedef struct {
	unsigned short slot;
	char pad2[2];
	int id;
	char pad8[0x28];
	char name[0x10];
} Figure_gm_LoadCityMap;

/* SIZE 0xb4 */
typedef struct {
	char pad0[0xb0];
	int view;
} Scene;

/* SIZE 0x4 */
typedef struct {
	int kind;
} Device;

/* SIZE 0x7c */
typedef struct {
	int who;
	char pad4[0x7c - 4];
} Msg_ls_LoadNetworkGame;

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x48];
	signed char count;
	char pad49[0x2f4 - 0x49];
} Variant_gm_InitCityAndTradeState;

#pragma pack(push, 1)
/* SIZE 0x6 */
typedef struct {
	char pad0[2];
	int id;
} Unit;

/* SIZE 0x61 */
typedef struct {
	char pad0[0x5d];
	int home;
} Player_gm_InitCityAndTradeState;

#pragma pack(pop)
typedef struct {
	unsigned int items[0x20];
	int count;
} FACKEL_LIST;

/* SIZE 0x84 */
struct FACKEL_OBJ_LIST {
	char* a[32];
	int n;
};

typedef struct {
	char* name;
	char* unknown04;
	char* alias[12];
} BUILDING_NAME_ROW;

/* SIZE 0x2f4 */
typedef struct {
	char name[0x2f4];
} Variant_init_LocalData;

#pragma pack(push, 1)
/* SIZE 0xa9 */
typedef struct {
	unsigned char office;
	int id;
	char pad5[0xa4];
} Player_gm_InitStartingBuildingsAndWorkers;

/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad1[0x222];
	unsigned char level;
	char pad224[0x29];
} Office_gm_InitStartingBuildingsAndWorkers;

#pragma pack(pop)
/* Inferred byte view: native stride and flag, without a string-capacity claim. */
typedef struct D3_UNIVERSE_VIEW {
	char unbekannt_000[0x3d5];
	unsigned char verwendet;
#ifdef REBREW_GOLD
	char unbekannt_3d6[10];
#else
	char unbekannt_3d6[6];
#endif
} D3_UNIVERSE_VIEW;

#if defined(REBREW_GOLD)
/* SIZE 0x3e0 */
struct s_fd7ba0 {
	char name[0x3d5];
	char used;
	char pad[0xa];
};

#endif

#if !defined(REBREW_GOLD)
typedef struct D3_UNIVERSE_VIEW_init_AllocateGebaeudeSceneSlot {
	char name[0x3d5];
	unsigned char verwendet;
	char unbekannt_3d6[6];
} D3_UNIVERSE_VIEW_init_AllocateGebaeudeSceneSlot;

typedef D3_OBJECT_VIEW_TL SLOT_RECORD_VIEW;

#endif
typedef struct VFS_FILE VFS_FILE;

typedef struct VFS_DIR VFS_DIR;

typedef struct Player_evt_StartShopIntroScript Player_evt_StartShopIntroScript;

#if defined(REBREW_GOLD)
typedef D3_FLOOR_GOLD FLOOR_TEXTURE_VIEW;

#endif

#if !defined(REBREW_GOLD)
typedef D3_FLOOR_TL FLOOR_TEXTURE_VIEW;

#endif
/* SIZE 0x21c */
typedef struct {
	char pad0[0x16c];
	unsigned char* home;
	char pad170[0x184 - 0x170];
	char* view;
	char pad188[0x21c - 0x188];
} Obj;

typedef struct {
	unsigned char kind, unknown01[0x24c];
} BuildingProto5167c0;

#pragma pack(push, 1)
/* SIZE 0x61 */
typedef struct {
	unsigned char office;
	char pad1[0x26];
	unsigned short slot;
	char pad29[0x34];
	int home;
} Player_d3_SetupInteriorScene;

/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad1[0x24c];
} Office_d3_SetupInteriorScene;

#pragma pack(pop)
/* SIZE 0x228 */
typedef struct {
	char pad0[0x224];
	int shown;
} Contact;

/* SIZE 0x230 */
typedef struct Obj_d3_ResetWorldSceneState {
	char pad0[0x2c];
	int owner;
	char pad30[4];
	struct Obj_d3_ResetWorldSceneState* body;
	char pad38[0x50];
	int model;
	char pad8c[0x140];
	int visible;
	char pad1d0[0x5c];
	struct Obj_d3_ResetWorldSceneState* rider;
} Obj_d3_ResetWorldSceneState;

/* SIZE 0x21c */
typedef struct {
	char pad0[0x184];
	Obj_d3_ResetWorldSceneState* obj;
	char pad188[0x94];
} Entity_d3_ResetWorldSceneState;

/* SIZE 0xa4 */
typedef struct {
	char pad0[0x88];
	float zoom;
	char pos[0x14];
	int angle;
} View;

/* SIZE 0x8c */
typedef struct {
	char pad0[0x84];
	char pos[4];
	int angle;
} Camera;

typedef void (*Notify)(void*, int, void*, int);

/* SIZE 0x218 */
typedef struct {
	char pad0[0x210];
	Notify notify;
	char arg[4];
} Hook;

/* SIZE 0x3cc */
typedef struct {
	char pad0[0x3c8];
	Hook* hook;
} Scene_d3_ResetWorldSceneState;

/* d3_DetachEntitySceneSubtree -- notify the helper while a global handle is live. */
void d3_RemoveSubTreeFromCellTree(int, int);
void d3_SetSubtreeVisible(char*, int);

#if defined(REBREW_GOLD)
extern struct GOLD_SCENE_CONTEXT_SLOT g_fd7c50[64];
#endif
void d3_SelectSceneContext(int, int);

#if defined(REBREW_GOLD)
void d3_FreeQuadtreeNode(int);
#endif

#if !defined(REBREW_GOLD)
extern char tp_ch_PathGrid[];
#endif
int gm_AllocGebaeude(int geb_type, int owner);
void d3_TraverseSceneObjects(int, int, int, void (*)(void));

#if defined(REBREW_GOLD)
extern int g_633444;
extern char* g_91aaf0;
extern char g_6f25ac;
extern int g_6f22bc;
extern short g_fb9070;
extern short g_fb9072;
extern unsigned int g_760638;
extern unsigned char g_6f23f8;
extern signed char g_76faa0[];
extern char g_fd7ba0[];
extern float g_5ebba4[];
extern int g_633738;
int main_RunFrameLoop(int, int);
unsigned char* d2_StartScreenFade(int, int, int, int, int, int, int);
int tb_IsCallbackPaused(int);
void tb_SetCallbackPaused(int, int);
#endif
void d3sm_Rebuild(char*, int);
void d3_TransformPoint(char*, float*, float*);
void ch_SetPosition(char*, float*, int);
extern char d3_Universes[];

#if !defined(REBREW_GOLD)
int main_RunFrameLoop(void*, int);
char* d2_StartScreenFade(int left, int top, int width, int height, int textureName, int duration_ticks, int fade_flags);
#endif
int init_GetGebaeudeSceneName(int idx, char* out);
void d3_UpdateSceneDetailLevel(char* scene, unsigned char force);
unsigned short gm_RandomMod(int);
int gm_ConvertUnitsToAmount(int, char);
void cm_AppendPacketFieldValue(int, int, int, void*);
void cm_RequestChangeAttribute(void);
int cm_RequestAllocSpieler(int, int, int, short, int, char, int, int);
void cm_PollCommandQueue(void);
int cm_ExecCommand(void);
Figure* cm_GetCommandResult(int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_StepCommandQueue(void);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
extern int cm_StartingBonusChoices[];
void cm_RequestMoveCredits(int, int, char, int);
int cm_AppendCommandSyncField(unsigned char, unsigned char, short, char*);
void amt_FindOfficeSlotByKey(char, char*);
float gm_RandomFloat01(void);
int cm_RequestChangeBits(int, int, int, int, int);
int cm_RequestCopyEntityData(int, int, int, int);
int amt_GetRoleTemplate(int i, void* out);
int amt_FindOfficeSlotByType(int i, void* out);
int amt_AssignOfficeHolder(unsigned char a, void* p, int b);
void gm_SetEntityAge(void* p, unsigned short h);
int gm_GetRangeStatId(int, int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
unsigned char* gm_AddObjekt(void);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int);
Estate* gm_FindNextFilteredEntity(void);
extern char* g_entity_type_table;
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
float eval_ObjektPreis2Credits(int id, int a1);
int gm_GetStorageSlotCapacity(char* slot, int unused);
int gv_AssignGraveyardField(Player*);
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind);
int gm_CheckEntityType(Player*);
Site* gm_FindBuildingPrimarySlot(Player*);
extern unsigned char* lpGebaeudeINST;
extern unsigned char* gm_CityEntity;
extern pos14_7f4c00 gm_GameTime;
extern signed char gm_SelectedMissionIndex;
void cm_SendCopyEntityData(int packet);
int cm_SendSetGebBesitzer(int, int, int);
int cm_RequestCreateGeb(int entity_id, int building_kind, char* position, float* rotation);
void gm_UpdateEconomyStats(void);
int gm_FindNearestEligibleEntity(unsigned char*, int);
int gm_CalculateGebaeudeValue(unsigned char*, int);
int lc_GetBauplatzPrefix(int, char*);
int d3_CollectUnusedSceneObjects(char*, char**);
void d3_ComputeObjectYawToTarget(float*, int);

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, int (*callback)(), Query* context);
#endif
void d3_RegisterSceneObject(char* o);
void d3_SetNodePosition(char* o, float* pos);
void d3_SetObjectRotation(char* o, float* rot);
char d3_LoadCityScene(char*);
void srv_InitBuildingTypeTable(void);
void gm_BindBuildingSceneObjects(int sceneObject);
void cm_RequestAllocRaum(int, int, int, int);
void gm_AssignBuildingOwner(void*, int, int);

#if defined(REBREW_GOLD)
int d3sm_CreateMap(Device*, int, int);
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern char d2_PlayerFirstName[];
extern char d2_PlayerFamilyName[];
extern int d2_PlayerCoatOfArms;
extern char d2_PlayerGender;
extern char d2_PlayerFaith;
extern char d2_PlayerProfession;
void d2_ShowChooseProfessionDialog(int);
#endif
extern int d2_LoadingScreenFormId;
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
extern unsigned char gm_PlayerCount;
__declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void* module, char* name, unsigned long size);
__declspec(dllimport) int __stdcall WritePrivateProfileStringA(
	const char* sec,
	const char* key,
	const char* value,
	const char* file
);
__declspec(dllimport) unsigned long __stdcall timeGetTime(void);
void gm_RestockTownMarket(int town_index);
int ls_WaitAndLoadNetSave(void);
void main_PumpWindowMessages(void);
void sv_WaitForNetworkSync(int id);
void cm_SendRandomMarktSlotDelta(int i);
int d2_SetFormVisibility(int form_id, int visible);
int d2_ClearSurface(int surface);
void cm_RequestSysMessage(char id, char* args);
void cm_SetGameSpeedSetting(int speed);
extern char d2_MenuPlayerSetup[];
Player_gm_InitCityAndTradeState* gm_GetGuildHall(int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
int d3_BuildSceneQuadtree(int, int, int, int);
void gm_UpdateBuildingSmokeEffect(char*);
extern char str_empty[];
extern char* gm_DuelistEquippedItems[];
char* gm_FindCityItemHolder(int id);
void init_LoadObjektScene(int object_type);
extern char* g_7f3b24;

#if defined(REBREW_GOLD)
extern char d3_CurrentSeason;
extern int gm_GetEntityUiFlags(int a, char* table, char* record, int mode);
#endif
extern void* evt_LoadGfxScript(char* name);

#if defined(REBREW_GOLD)
extern int evt_CallScriptFunction(void* handle, int a, ...);
#endif
extern void SelectTextureSet(char* record, int target, char mode, int flag);

#if !defined(REBREW_GOLD)
extern unsigned char d3_CurrentSeason;
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
extern int evt_CallScriptFunction(char* handle, int a, ...);
#endif
extern void* vfs_RootDir;
int gm_FindBuildingOwner(void*);
VFS_FILE* vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);
int evt_LoadScript(char*);
int evt_FindScriptById(int);
void evt_RequestScriptExit(int);
void* sb_PrepareVoice(int, char*);
int d3snd_AttachSoundSource(void*, void*, int, float);
int d3snd_PlaySource(int, int, int, int);

#if defined(REBREW_GOLD)
void d3snd_StopSourceVoiceSafe(int a);
#endif

#if !defined(REBREW_GOLD)
void d3snd_StopSourceVoiceSafe(int);
#endif
int sb_PlayVoice(int, int, int, int, int, int, int);
void gm_GetSeason(char*);
void sb_StopVoice(int, int);
int d3_ResolveTexturePath(char*);
void ch_PreloadCharacterMotions(char* view, int n, ...);
extern char g_85a224[];
extern unsigned char d3_GfxDetails;
void d3_ShowPflanzenMapEntries(int);
void gm_UpdateResidenceOwnerDecor(char*);
int d3_GetContextIndex(int);
void ch_SetVisible(char*, int);
void d3_UpdateEntityTextureVariant(char*);
void ch_AssignHeadIcon(char*);
void ch_UpdateAttachedModelPosition(char*, int);
void d3_UpdateBuildingSlotVisibility();
void d3_SetObjectVisible(Contact*, int);

#if defined(REBREW_GOLD)
extern unsigned char g_633751;
#endif
int gm_InitCityAndTradeState(int variant);

#if !defined(REBREW_GOLD)
int init_AllocateGebaeudeSceneSlot(unsigned char* e);
void d3snd_StopSceneObjectSfxVoice(int record);
#endif

char d3_FloorDetailStep = 2;
float d3snd_AmbientVolumeScale = 0.7f;
int evt_ShopIntroScriptId = -1;
/* ADDRESS: GOLDTL 0x00699b18 */
/* ADDRESS: GOLD 0x0061ade8 */
/* ADDRESS: GOLDDETL 0x00644098 */
BuildingMotionSet ch_BuildingMotionSets[19] = {
	{20,
	 {"bewegung/dreh_90_links",
	  "bewegung/dreh_90_rechts",
	  "bewegung/gehen",
	  "gestik/kinn_kratzen",
	  "gestik/kopf_kratzen",
	  "gestik/bein_kratzen",
	  "arbeit/mist_schaufeln",
	  "arbeit/neufegen2",
	  "arbeit/schweissab",
	  "arbeit/schmieden",
	  "",
	  "",
	  "spezial/runterbeug_such",
	  "spezial/einhand_vom_tisch",
	  "spezial/einhand_vom_tisch",
	  "gestik/herranwinken",
	  "gestik/gespraech1",
	  "gestik/gespraech5",
	  "gestik/gespraech6",
	  "gestik/manipulieren_stehend",
	  "gestik/zeigen",
	  "gestik/kopf_nicken",
	  "gestik/steh_noise7",
	  "gestik/kopf_schuetteln",
	  "gestik/durch_haar_fahr",
	  "spezial/auf_tisch_legen",
	  "spezial/meckern"}},
	{5,
	 {"bewegung/dreh_90_links",
	  "bewegung/dreh_90_rechts",
	  "bewegung/gehen",
	  "gestik/gespraech1",
	  "gestik/kopf_nicken",
	  "gestik/steh_noise7",
	  "gestik/kopf_schuetteln",
	  "gestik/durch_haar_fahr",
	  "gestik/kinn_kratzen",
	  "gestik/kopf_kratzen",
	  "gestik/haende_reiben",
	  "arbeit/schreiben"}},
	{7,
	 {"bewegung/dreh_90_links",
	  "bewegung/dreh_90_rechts",
	  "bewegung/gehen",
	  "sitzend/hinsetzen",
	  "sitzend/aufstehen",
	  "gestik/manipulieren_stehend",
	  "gestik/kopf_schuetteln",
	  "gestik/durch_haar_fahr",
	  "gestik/bein_kratzen",
	  "gestik/zeigen",
	  "spezial/runterbeug_such",
	  "spezial/einhand_vom_tisch",
	  "arbeit/neufegen2",
	  "",
	  "",
	  "gestik/gespraech1",
	  "gestik/kopf_nicken",
	  "gestik/steh_noise7"}},
	{6,
	 {"bewegung/dreh_90_links",
	  "bewegung/dreh_90_rechts",
	  "bewegung/gehen",
	  "sitzend/sitz_noise2",
	  "sitzend/sitz_noise3",
	  "sitzend/sitz_noise4",
	  "sitzend/sitz_noise5",
	  "sitzend/aufstehen",
	  "sitzend/hinsetzen",
	  "sitzend/wuerfeln",
	  "spezial/meckern"}},
	{8, {"bewegung/dreh_90_links",      "bewegung/dreh_90_rechts", "bewegung/gehen",
		 "gestik/manipulieren_sitzend", "spezial/runterbeug_such", "spezial/einhand_vom_tisch",
		 "spezial/auf_tisch_legen",     "spezial/meckern",         "",
		 "sitzend/hinsetzen",           "sitzend/aufstehen",       "sitzend/sitz_noise3",
		 "sitzend/sitz_noise4",         "sitzend/sitz_noise5",     "sitzend/sitzgespraech3",
		 "gestik/gespraech1",           "gestik/kopf_nicken",      "gestik/steh_noise7",
		 "gestik/kopf_schuetteln",      "gestik/durch_haar_fahr",  "gestik/kinn_kratzen",
		 "gestik/kopf_kratzen",         "gestik/bein_kratzen",     "gestik/herranwinken",
		 "gestik/gespraech5",           "gestik/gespraech6",       "gestik/zeigen"}},
	{14, {"bewegung/dreh_90_links",  "bewegung/dreh_90_rechts",   "bewegung/gehen",
		  "sitzend/hinsetzen",       "sitzend/aufstehen",         "sitzend/sitz_noise3",
		  "spezial/meckern",         "spezial/runterbeug_such",   "spezial/einhand_vom_tisch",
		  "spezial/auf_tisch_legen", "arbeit/umruehren_auftisch", "",
		  "sitzend/sitz_noise4",     "sitzend/sitz_noise5",       "gestik/zeigen",
		  "gestik/kinn_kratzen",     "gestik/kopf_kratzen",       "gestik/bein_kratzen",
		  "gestik/herranwinken",     "gestik/gespraech1",         "gestik/gespraech5",
		  "gestik/gespraech6",       "gestik/kopf_nicken",        "gestik/steh_noise7",
		  "gestik/kopf_schuetteln",  "gestik/durch_haar_fahr",    "gestik/manipulieren_stehend"}},
	{15,
	 {"bewegung/dreh_90_links",
	  "bewegung/dreh_90_rechts",
	  "bewegung/gehen",
	  "gestik/steh_noise9",
	  "gestik/durch_haar_fahr",
	  "spezial/einhand_vom_tisch",
	  "arbeit/neufegen2",
	  "arbeit/schweissab",
	  "",
	  "sitzend/hinsetzen",
	  "sitzend/aufstehen",
	  "sitzend/sitz_noise2",
	  "sitzend/sitz_noise3",
	  "sitzend/sitz_noise4",
	  "sitzend/sitz_noise5",
	  "gestik/bein_kratzen",
	  "gestik/steh_noise7",
	  "gestik/steh_noise8"}},
	{16,
	 {"bewegung/dreh_90_links",
	  "bewegung/dreh_90_rechts",
	  "bewegung/gehen",
	  "gestik/kopf_kratzen",
	  "gestik/bein_kratzen",
	  "arbeit/schoepfen"}},
	{18,
	 {"sitzend/sitz_noise4",
	  "sitzend/sitz_noise5",
	  "gestik/gespraech1",
	  "gestik/kopf_nicken",
	  "gestik/steh_noise7",
	  "gestik/kopf_schuetteln",
	  "gestik/durch_haar_fahr",
	  "gestik/zeigen",
	  "gestik/kinn_kratzen",
	  "gestik/kopf_kratzen",
	  "gestik/bein_kratzen",
	  "gestik/herranwinken",
	  "gestik/gespraech5",
	  "gestik/gespraech6",
	  "gestik/manipulieren_hockend",
	  "bewegung/dreh_90_links",
	  "bewegung/dreh_90_rechts",
	  "bewegung/gehen",
	  "spezial/auf_tisch_legen",
	  "spezial/in_andere_hand_geben",
	  "spezial/runterbeug_such",
	  "spezial/einhaendig_vom_boden_nehmen",
	  "arbeit/schweissab",
	  "arbeit/schmieden",
	  "arbeit/schoepfen",
	  "arbeit/metall_erhitzen",
	  "arbeit/neufegen2",
	  "gestik/manipulieren_stehend",
	  "spezial/meckern",
	  "spezial/einhand_vom_tisch",
	  "sitzend/hinsetzen",
	  "sitzend/aufstehen",
	  "sitzend/sitz_noise3"}},
	{19, {"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",         "sitzend/hinsetzen",
		  "sitzend/aufstehen",      "sitzend/sitz_noise2",     "sitzend/sitz_noise3",    "sitzend/sitz_noise4",
		  "sitzend/sitz_noise5",    "sitzend/sitzgespraech1",  "sitzend/sitzgespraech2", "sitzend/sitzgespraech3",
		  "sitzend/sitzgespraech4", "sitzend/sitzgespraech5",  "sitzend/sitzgespraech6", "sitzend/sitzgespraech7",
		  "gestik/steh_noise7",     "gestik/steh_noise8",      "gestik/steh_noise9",     "gestik/gespraech1",
		  "gestik/kopf_nicken",     "gestik/kopf_schuetteln",  "gestik/durch_haar_fahr", "gestik/gespraech5"}},
	{9,
	 {"bewegung/dreh_90_links",
	  "bewegung/dreh_90_rechts",
	  "bewegung/gehen",
	  "spezial/runterbeug_such",
	  "spezial/einhand_vom_tisch",
	  "spezial/auf_tisch_legen",
	  "gestik/zeigen",
	  "gestik/gespraech1",
	  "gestik/kopf_nicken",
	  "gestik/steh_noise7",
	  "gestik/kopf_schuetteln",
	  "gestik/durch_haar_fahr"}},
	{13,
	 {"bewegung/dreh_90_links",
	  "bewegung/dreh_90_rechts",
	  "bewegung/gehen",
	  "arbeit/schreiben",
	  "arbeit/schoepfen",
	  "",
	  "gestik/zeigen",
	  "kampf/stechen",
	  "kampf/streich"}},
	{21,
	 {"bewegung/dreh_90_links",
	  "bewegung/dreh_90_rechts",
	  "bewegung/gehen",
	  "spezial/einhand_vom_tisch",
	  "spezial/runterbeug_such",
	  "arbeit/schweissab",
	  "arbeit/schmieden",
	  "arbeit/saegen",
	  "arbeit/hobeln",
	  "arbeit/neufegen2",
	  "",
	  "",
	  "sitzend/sitz_noise3",
	  "sitzend/sitz_noise4",
	  "sitzend/sitz_noise5",
	  "gestik/kinn_kratzen",
	  "gestik/kopf_kratzen",
	  "gestik/zeigen",
	  "gestik/kopf_nicken",
	  "gestik/bein_kratzen",
	  "gestik/herranwinken",
	  "gestik/gespraech1",
	  "gestik/gespraech5",
	  "gestik/gespraech6",
	  "gestik/steh_noise7",
	  "gestik/kopf_schuetteln",
	  "gestik/durch_haar_fahr",
	  "gestik/manipulieren_hockend",
	  "spezial/meckern",
	  "spezial/auf_tisch_legen"}},
	{11,
	 {"bewegung/dreh_90_links",
	  "bewegung/dreh_90_rechts",
	  "bewegung/gehen",
	  "spezial/einhand_vom_tisch",
	  "arbeit/schreiben",
	  "arbeit/schoepfen",
	  "arbeit/schmieden",
	  "arbeit/schweissab",
	  "arbeit/baumfaellen",
	  "gestik/kinn_kratzen",
	  "gestik/kopf_kratzen",
	  "gestik/bein_kratzen",
	  "gestik/herranwinken",
	  "gestik/gespraech1",
	  "gestik/gespraech5",
	  "gestik/gespraech6",
	  "gestik/jubeln",
	  "spezial/meckern"}},
	{22, {"bewegung/dreh_90_links",    "bewegung/dreh_90_rechts", "bewegung/gehen",         "gestik/bein_kratzen",
		  "gestik/herranwinken",       "gestik/zeigen",           "spezial/meckern",        "spezial/runterbeug_such",
		  "spezial/einhand_vom_tisch", "spezial/auf_tisch_legen", "arbeit/zapfen",          "arbeit/umruehren_auftisch",
		  "sitzend/hinsetzen",         "sitzend/aufstehen",       "sitzend/sitz_noise2",    "sitzend/sitz_noise3",
		  "sitzend/sitz_noise4",       "sitzend/sitz_noise5",     "sitzend/sitzgespraech1", "sitzend/sitzgespraech2",
		  "sitzend/sitzgespraech3",    "sitzend/sitzgespraech4",  "sitzend/sitzgespraech5", "sitzend/sitzgespraech6",
		  "sitzend/sitzgespraech7",    "gestik/steh_noise7",      "gestik/steh_noise8",     "gestik/steh_noise9",
		  "gestik/gespraech1",         "gestik/gespraech5",       "gestik/gespraech6",      "gestik/kopf_nicken",
		  "gestik/kopf_schuetteln",    "gestik/durch_haar_fahr",  "gestik/kinn_kratzen",    "gestik/kopf_kratzen"}},
	{1,
	 {"bewegung/dreh_90_links",
	  "bewegung/dreh_90_rechts",
	  "bewegung/gehen",
	  "sitzend/hinsetzen",
	  "sitzend/aufstehen",
	  "sitzend/sitz_noise2",
	  "sitzend/sitz_noise3",
	  "sitzend/sitz_noise4",
	  "sitzend/sitz_noise5",
	  "gestik/steh_noise7",
	  "gestik/steh_noise8",
	  "gestik/steh_noise9",
	  "gestik/gespraech1",
	  "gestik/kopf_nicken",
	  "gestik/kopf_schuetteln",
	  "gestik/durch_haar_fahr",
	  "gestik/gespraech5",
	  "gestik/haende_reiben"}},
	{4, {"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen"}},
	{12,
	 {"bewegung/dreh_90_links",
	  "bewegung/dreh_90_rechts",
	  "bewegung/gehen",
	  "spezial/runterbeug_such",
	  "spezial/einhand_vom_tisch",
	  "arbeit/hacken",
	  "arbeit/mist_schaufeln",
	  "arbeit/schweissab",
	  "",
	  "gestik/manipulieren_stehend",
	  "gestik/bein_kratzen",
	  "gestik/manipulieren_hockend"}},
	{0, {"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen"}},
};
char* gm_RichterKatholisch = 0;
char* gm_RichterEvangelisch = 0;
char* gm_DuelistEquippedItems[8] = {0};

#if defined(REBREW_GOLD)
char d3_CurrentSeason = 0;
#endif

#if !defined(REBREW_GOLD)
unsigned char d3_CurrentSeason = 0;
#endif
int d3_SceneCellTree = 0;
int d3_FloorGeometryDirty = 0;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int d3_FackelSlotCount = 0;
#endif
int d3snd_ActiveAmbientVoiceCount = 0;
signed char d3_BuildingCategorySceneIndices[36];
char* g_7f3b24;

#if defined(REBREW_GOLD)
signed char g_76faa0[736];
#endif

#if !defined(REBREW_GOLD)
char init_SceneContextIndices[736];
#endif
int d3snd_ActiveAmbientVoices[16];

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
char* d3_FackelSlots[32];
#endif
char* d3_ViewedBuildingRecord;

/* ADDRESS: GOLDDETL 0x004fb270 */
/* ADDRESS: GOLDDE 0x0050d100 */
int d3_ResolveSceneObjectProtoId(char* obj)
{
	char tail[128];
	char base[256];
	char type[256];
	char* p;
	int i;

	strcpy(base, obj);
	p = strchr(base, '_');
	if (p == 0) {
		return 0;
	}
	strcpy(type, p + 1);
	*p = 0;
	p = strrchr(type, '_');
	if (p != 0) {
		strcpy(tail, p);
		if (strcmp(tail, "_A") == 0 || strcmp(tail, "_B") == 0 || strcmp(tail, "_C") == 0 || strcmp(tail, "_D") == 0 ||
			strcmp(tail, "_E") == 0 || strcmp(tail, "_F") == 0 || strcmp(tail, "_G") == 0 || strcmp(tail, "_H") == 0) {
			*p = 0;
		}
	}
	if (strcmpi(base, "ob") == 0 || strcmpi(base + 1, "ob") == 0) {
		for (i = 0; i < 732; i++) {
			if (strcmpi(type, ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[i]) + 1) == 0) {
				*(int*) (obj + 0x48) = i | 0x1000000;
				return 1;
			}
		}
		return 0;
	}
	if (strcmpi(base, "gb") != 0) {
		return 0;
	}
	for (i = 0; i < 88; i++) {
		if (strcmpi(type, ((char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[i] + 1)) == 0) {
			*(int*) (obj + 0x48) = i | 0x2000000;
			return 1;
		}
	}
	if (strstr(type, "KONTOR") == 0) {
		return 0;
	}
	*(int*) (obj + 0x48) = 0x2000047;
	return 1;
}

/* ADDRESS: GOLDTL 0x005107f0 */
/* ADDRESS: GOLDDETL 0x004fb4c0 */
/* ADDRESS: GOLDDE 0x0050d350 */
void d3_DetachEntitySceneSubtree(int sceneSlotId)
{
	int handle;

	d3_ReleaseSceneSlotById(sceneSlotId);
	handle = *&d3_SceneCellTree;
	if (handle != 0) {
		d3_RemoveSubTreeFromCellTree(sceneSlotId, handle);
	}
}

/* ADDRESS: GOLD 0x0050d380 */
/* ADDRESS: GOLDDETL 0x004fb4f0 */
/* ADDRESS: GOLDDE 0x0050d380 */
void d3_BindEntitySceneObject(char* obj, unsigned char* ent, int kind)
{
	unsigned char* t;
	void** p;

	switch (kind) {
	case 2:
		t = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*ent];
		sprintf(obj, "gb_%s", t + 1);
		*(char**) (ent + 0x61) = obj;
		if ((((BUILDING_PROTOTYPE*) t)->category) != 10) {
			((D3_OBJECT*) obj)->scene_kind = 3;
			if (*(int*) (obj + 0x218) == d3_OBJECT_HIDDEN && (ent[0x5a] & 1) == 0) {
				d3_SetSubtreeVisible(obj, 1);
			}
		}
		else {
			((D3_OBJECT*) obj)->scene_kind = 0;
			((D3_OBJECT*) obj)->pick_mask = 0;
		}
		break;
	case 1:
		sprintf(obj, "ob_%s", ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) ent]) + 1);
		((D3_OBJECT*) obj)->scene_kind = 4;
		break;
	}
	d3_ResolveSceneObjectProtoId(obj);
	*(unsigned char**) ((D3_OBJECT*) obj)->unbekannt_nach_kinder = ent;
	p = *(void***) (obj + 0x1ec);
	if (p != 0) {
		*p = (void*) d3_DetachEntitySceneSubtree;
	}
}

/* ADDRESS: GOLD 0x0050d460 */
/* ADDRESS: GOLDTL 0x00510900 */
/* ADDRESS: GOLDDETL 0x004fb5d0 */
/* ADDRESS: GOLDDE 0x0050d460 */
char d3_ResetSceneContextIndices(void)
{
	int i;

	for (i = 0; i < 0xb7; i++) {
		((int*) init_SceneContextIndices)[i] = -1;
	}
	for (i = 0; i < 17; i++) {
		((short*) d3_BuildingCategorySceneIndices)[i] = -1;
	}
	return 0;
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define init_SceneContextIndices (*(signed char (*)[1]) init_SceneContextIndices)
#endif
#if !defined(REBREW_GOLD)
#define d3_FreeQuadtreeNode ((void (*)(int)) d3_FreeQuadtreeNode)
#endif
/* ADDRESS: GOLD 0x0050d490 */
/* ADDRESS: GOLDDE 0x0050d490 */
void d3_ClearAllSceneContexts(void)
{
	int i;

	d3_SelectSceneContext(0, 0);
	if (d3_SceneCellTree != 0) {
		d3_FreeQuadtreeNode(d3_SceneCellTree);
		d3_SceneCellTree = 0;
	}
	d3_ClearSceneState();
	for (i = 0; i < 0x2dc; i++) {
		if (init_SceneContextIndices[i] > 0) {
			d3_SelectSceneContext(init_SceneContextIndices[i], 0);
			d3_ClearSceneState();
			init_SceneContextIndices[i] = -1;
		}
	}
	for (i = 0; i < 0x22; i++) {
		if (d3_BuildingCategorySceneIndices[i] > 0) {
			d3_SelectSceneContext(d3_BuildingCategorySceneIndices[i], 0);
			d3_ClearSceneState();
			d3_BuildingCategorySceneIndices[i] = -1;
		}
	}
	for (i = 0; i < 64; i++) {
		if (g_fd7c50[i].p != 0) {
			d3sm_Destroy((char*) g_fd7c50[i].p);
			g_fd7c50[i].p = 0;
		}
	}
}
#if !defined(REBREW_GOLD)
#undef d3_FreeQuadtreeNode
#endif
#if defined(REBREW_GOLD)
#undef init_SceneContextIndices
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define init_SceneContextIndices (*(signed char (*)[1]) init_SceneContextIndices)
#endif
#if !defined(REBREW_GOLD)
#define d3_FreeQuadtreeNode ((void (*)(int)) d3_FreeQuadtreeNode)
#endif
/* ADDRESS: GOLDDETL 0x004fb600 */
void d3_ClearAllSceneContexts(void)
{
	int i;

	d3_SelectSceneContext(0, 0);
	if (d3_SceneCellTree != 0) {
		d3_FreeQuadtreeNode(d3_SceneCellTree);
		d3_SceneCellTree = 0;
	}
	d3_ClearSceneState();
	for (i = 0; i < 0x2dc; i++) {
		if (((signed char*) init_SceneContextIndices)[i] > 0) {
			d3_SelectSceneContext(((signed char*) init_SceneContextIndices)[i], 0);
			d3_ClearSceneState();
			((signed char*) init_SceneContextIndices)[i] = -1;
		}
	}
	for (i = 0; i < 0x22; i++) {
		if (d3_BuildingCategorySceneIndices[i] > 0) {
			d3_SelectSceneContext(d3_BuildingCategorySceneIndices[i], 0);
			d3_ClearSceneState();
			d3_BuildingCategorySceneIndices[i] = -1;
		}
	}
	for (i = 0; i < 64; i++) {
		if (((struct SCENE_CONTEXT_SLOT*) tp_ch_PathGrid)[i].p != 0) {
			d3sm_Destroy((char*) ((struct SCENE_CONTEXT_SLOT*) tp_ch_PathGrid)[i].p);
			((struct SCENE_CONTEXT_SLOT*) tp_ch_PathGrid)[i].p = 0;
		}
	}
}
#if !defined(REBREW_GOLD)
#undef d3_FreeQuadtreeNode
#endif
#if defined(REBREW_GOLD)
#undef init_SceneContextIndices
#endif

#endif
/* ADDRESS: GOLD 0x0050d550 */
/* ADDRESS: GOLDTL 0x005109f0 */
/* ADDRESS: GOLDDETL 0x004fb6c0 */
/* ADDRESS: GOLDDE 0x0050d550 */
void gm_BindBuildingSceneObjects(int sceneObject)
{
	char name[128];
	char buf[256];
	int id;
	int v;
	int i;
	char* p;
	int kind;

	if (d3_ResolveSceneObjectProtoId(sceneObject) == 0) {
		return;
	}
	kind = 0;
	if (*(int*) (sceneObject + 0x48) != -1) {
		kind = *(char*) (sceneObject + 0x4b);
		id = *(int*) (sceneObject + 0x48) & 0xffffff;
	}
	{
		if (kind == 2) {
			if (*(int*) (sceneObject + 0x218) != 0) {
				if (id == 0x47) {
					v = gm_AllocGebaeude(0x47, 0xffff);
					strcpy(name, strrchr(sceneObject, 0x5f) + 1);
					i = 1;
					p = (char*) ADDR_868354;
					do {
						if (*p == 0) {
							break;
						}
						if (strcmpi(name, p) == 0) {
							((BUILDING_RECORD*) v)->f_65.s32 = i;
							strcpy((char*) (v + 5), (gm_TownTable + i * 0x2f4));
							break;
						}
						p += 0x2f4;
						i++;
					} while ((int) p < ADDR_868C30);
				}
				else {
					v = gm_AllocGebaeude(id, 0xffff);
				}
				if (v != 0) {
					sprintf(
						buf,
						"f3_init:Geb\xe4ude des Typs %s allokiert",
						*(int*) (((char*) &txt_TextEntries[TXT_BUILDING_NAMES]) + id * 56)
					);
					((BUILDING_RECORD*) v)->scene_object.s32 = sceneObject;
					*(int*) ((D3_OBJECT*) sceneObject)->unbekannt_nach_kinder = v;
				}
			}
		}
	}
	if (*(int*) (sceneObject + 0x218) == 0 && ((D3_OBJECT*) sceneObject)->eltern != 0) {
		*(int*) ((D3_OBJECT*) sceneObject)->unbekannt_nach_kinder =
			*(int*) ((D3_OBJECT*) ((D3_OBJECT*) sceneObject)->eltern)->unbekannt_nach_kinder;
	}
}

/* ADDRESS: GOLD 0x0050d6a0 */
/* ADDRESS: GOLDTL 0x00510b40 */
/* ADDRESS: GOLDDETL 0x004fb810 */
/* ADDRESS: GOLDDE 0x0050d6a0 */
void d3_InheritSceneNodeData(D3_OBJECT* n)
{
	D3_OBJECT* cur;

	cur = n->eltern;
	while (*(void**) n->unbekannt_nach_kinder == 0 && cur != 0) {
		*(void**) n->unbekannt_nach_kinder = *(void**) cur->unbekannt_nach_kinder;
		cur = cur->eltern;
	}
}

/* ADDRESS: GOLDDETL 0x004fb840 */
/* ADDRESS: GOLD 0x0050d6d0 */
/* ADDRESS: GOLDDE 0x0050d6d0 */
char d3_LoadCityScene(const char* name)
{
	char path[256];

	sprintf(path, "scenes/*stadt_%s.ed3", name);
	if (!d3_LoadScene(path, 0, 0)) {
		return 0;
	}
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void (*)(void)) d3_InitBuildingSceneAnimRates);
	return 1;
}

/* ADDRESS: GOLDTL 0x00510bd0 */
/* ADDRESS: GOLDDETL 0x004fb8a0 */
/* ADDRESS: GOLDDE 0x0050d730 */
void d3_InitBuildingSceneAnimRates(char* o)
{
	int i;

	if (*(int*) (o + 0x218) == 6) {
		for (i = 0; i < 7; i++) {
			if (*(float*) (*(char**) (o + 0x1e8) + i * 0x38 + 0x20) == 0.0f) {
				*(float*) (*(char**) (o + 0x1e8) + i * 0x38 + 0x20) =
					(*(float*) (*(char**) (o + 0x1e8) + i * 0x38 + 0x1c) +
					 *(float*) (*(char**) (o + 0x1e8) + i * 0x38 + 0x18)) *
					0.05f;
				*(float*) (*(char**) (o + 0x1e8) + i * 0x38 + 0x1c) =
					*(float*) (*(char**) (o + 0x1e8) + i * 0x38 + 0x1c) * 0.8f;
				*(float*) (*(char**) (o + 0x1e8) + i * 0x38 + 0x24) =
					*(float*) (*(char**) (o + 0x1e8) + i * 0x38 + 0x24) * 0.5f;
			}
		}
		if (*(float*) (o + 0x64) == 0.0f) {
			*(float*) (o + 0x64) = (*(float*) (o + 0x5c) + *(float*) (o + 0x60)) * 0.05f;
			*(float*) (o + 0x60) = *(float*) (o + 0x60) * 0.8f;
			*(float*) (o + 0x94) = *(float*) (o + 0x94) * 0.5f;
		}
	}
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_ActiveScene (*(char**) &d3_ActiveScene)
#endif
#if defined(REBREW_GOLD)
#define d2_ReleaseOverlaySprite ((void (*)(unsigned char*)) d2_ReleaseOverlaySprite)
#endif
#if defined(REBREW_GOLD)
#define d3_LoadScene ((char (*)(char*, int, int)) d3_LoadScene)
#endif
#if defined(REBREW_GOLD)
#define d3_TraverseSceneObjects ((char (*)(char*, int, int, int)) d3_TraverseSceneObjects)
#endif
#if defined(REBREW_GOLD)
#define ch_PlaceOnGround ((void (*)(char*, int)) ch_PlaceOnGround)
#endif
#if !defined(REBREW_GOLD)
#define d3_TraverseSceneObjects ((char (*)(int, void*, int, void*)) d3_TraverseSceneObjects)
#endif
/* ADDRESS: GOLD 0x0050d7f0 */
/* ADDRESS: GOLDDE 0x0050d7f0 */
void init_LoadObjektScene(int objectTypeIndex)
{
	char path[0x100];
	char placementPosition[0x10];
	int savedContext;
	int progressCallback;
	int clockPausedHere;
	int contextIndex;
	char* name;
	char* character;
	char* placementNode;
	void** characterSlot;

	savedContext = g_633444;
	name = (char*) &((ObjektPrototype65*) g_91aaf0)[objectTypeIndex];
	progressCallback = 0;
	clockPausedHere = 0;
	if (g_6f25ac && g_6f22bc <= 0) {
		unsigned int flags;
		unsigned char* fadeSprite;

		flags = (g_760638 & 0xfffffff7) | 0x100080;
		fadeSprite = d2_StartScreenFade(0, 0, g_fb9072, g_fb9070, ((int) "BLACK"), 0x32, 1);
		while ((*fadeSprite & 4) == 0) {
			main_RunFrameLoop(0, flags);
		}
		d2_ReleaseOverlaySprite(fadeSprite);
		d2_ClearScreen();
		progressCallback = (int) d2_UpdateProgressOverlay;
	}
	if ((g_6f23f8 & 8) && !tb_IsCallbackPaused((int) gm_AdvanceGameClock)) {
		tb_SetCallbackPaused((int) gm_AdvanceGameClock, 1);
		clockPausedHere = 1;
	}
	if (g_76faa0[objectTypeIndex] == -1) {
		contextIndex = d3_FindFreeSceneContext();
		if (contextIndex == -1) {
			ReportMessage("init_LoadObjektScene:Could not find a free universe...");
		}
		d3_SelectSceneContext(contextIndex, 0);
		sprintf(path, "scenes/*ob_%s.ed3", name + 1);
		strupr(path);
		if (d3_LoadScene(path, 0, progressCallback)) {
			d3_SelectSceneContext(g_633444, 0);
			d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1e0, (int) d3_ResolveSceneObjectProtoId);
			d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (int) d3_InitBuildingSceneAnimRates);
			g_76faa0[objectTypeIndex] = (signed char) contextIndex;
			d3_SelectSceneContext(savedContext, 0);
		}
		if ((g_6f23f8 & 8) != 0 && clockPausedHere != 0) {
			tb_SetCallbackPaused((int) gm_AdvanceGameClock, 0);
		}
		return;
	}
	else {
		if (g_fd7ba0[(signed char) g_76faa0[objectTypeIndex] * 0xf8 * 4 + 0x3d5] != 0) {
			contextIndex = (signed char) g_76faa0[objectTypeIndex];
			d3_SelectSceneContext(contextIndex, 0);
			sprintf(path, "scenes/*ob_%s.ed3", name + 1);
			strupr(path);
			if (d3_LoadScene(path, 0, progressCallback)) {
				d3_SelectSceneContext(g_633444, 0);
				d3sm_Destroy(*(char**) (d3_ActiveScene + 0xb0));
				*(int*) (d3_ActiveScene + 0xb0) = 0;
				d3sm_GetSceneSuperMap(d3_ActiveScene);
				d3sm_Rebuild((char*) *(int*) (d3_ActiveScene + 0xb0), g_633738);
				d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1e0, (int) d3_ResolveSceneObjectProtoId);
				d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (int) d3_InitBuildingSceneAnimRates);
				characterSlot = ch_CharacterSlots;
				do {
					character = *characterSlot;
					if (character != 0 && *(int*) (character + 0x88) == (int) (g_fd7ba0 + contextIndex * 0xf8 * 4)) {
						if (CompareVector3WithinTolerance((float*) (character + 0x38), g_5ebba4, 0.5f) != 0) {
							if ((*(int*) (character + 0x124) != 0 &&
								 (placementNode = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER")) != 0) ||
								(placementNode = ch_SelectRandomDummy()) != 0 ||
								((placementNode = d3_FindSceneObject(0, 0x100, 0, "dummy_EINGANG")) != 0 ||
								 (placementNode = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER_ENTRY")) != 0)) {
								{
									float* dst;
									float* src;

									dst = (float*) placementPosition;
									src = (float*) (placementNode + 0x4c);
									d3_TransformPoint(placementNode, src, dst);
								}
								ch_SetPosition(character, (float*) placementPosition, 1);
							}
						}
						else {
							ch_SetPosition(character, (float*) (character + 0x38), 1);
							ch_PlaceOnGround(character, 1);
						}
					}
					characterSlot++;
				} while ((int) characterSlot < OBJ_SCENE_CHARACTER_END);
				contextIndex = (signed char) g_76faa0[objectTypeIndex];
				g_fd7ba0[contextIndex * 0xf8 * 4 + 0x3d5] = 0;
				d3_SelectSceneContext(savedContext, 0);
			}
		}
	}
	if ((g_6f23f8 & 8) != 0 && clockPausedHere != 0) {
		tb_SetCallbackPaused((int) gm_AdvanceGameClock, 0);
	}
}
#if !defined(REBREW_GOLD)
#undef d3_TraverseSceneObjects
#endif
#if defined(REBREW_GOLD)
#undef ch_PlaceOnGround
#endif
#if defined(REBREW_GOLD)
#undef d3_TraverseSceneObjects
#endif
#if defined(REBREW_GOLD)
#undef d3_LoadScene
#endif
#if defined(REBREW_GOLD)
#undef d2_ReleaseOverlaySprite
#endif
#if defined(REBREW_GOLD)
#undef d3_ActiveScene
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_ActiveScene (*(char**) &d3_ActiveScene)
#endif
#if defined(REBREW_GOLD)
#define d2_ReleaseOverlaySprite ((void (*)(unsigned char*)) d2_ReleaseOverlaySprite)
#endif
#if defined(REBREW_GOLD)
#define d3_LoadScene ((char (*)(char*, int, int)) d3_LoadScene)
#endif
#if defined(REBREW_GOLD)
#define d3_TraverseSceneObjects ((char (*)(char*, int, int, int)) d3_TraverseSceneObjects)
#endif
#if defined(REBREW_GOLD)
#define ch_PlaceOnGround ((void (*)(char*, int)) ch_PlaceOnGround)
#endif
#if !defined(REBREW_GOLD)
#define d3_TraverseSceneObjects ((char (*)(int, void*, int, void*)) d3_TraverseSceneObjects)
#endif
/* ADDRESS: GOLDTL 0x00510c90 */
/* ADDRESS: GOLDDETL 0x004fb960 */
void init_LoadObjektScene(int objectTypeIndex)
{
	char path[0x100];
	char placementPosition[0x10];
	int savedContext;
	int progressCallback;
	int clockPausedHere;
	int contextIndex;
	char* name;
	char* character;
	char* placementNode;
	void** characterSlot;

	savedContext = d3_CurrentContextIndex;
	name = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[objectTypeIndex]);
	progressCallback = 0;
	clockPausedHere = 0;
	if (gm_InWorldHud && d2_SceneOverlayModalCount <= 0) {
		unsigned int flags;
		unsigned char* fadeSprite;

		flags = (main_LoopFlags & 0xfffffff7) | 0x100080;
		fadeSprite =
			(unsigned char*) d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) "BLACK", 0x32, 1);
		while ((*fadeSprite & 4) == 0) {
			main_RunFrameLoop(0, flags);
		}
		d2_ReleaseOverlaySprite((char*) fadeSprite);
		progressCallback = (int) d2_UpdateProgressOverlay;
	}
	if ((gm_ClientModeFlags & 8) && !tb_IsCallbackPaused((TIMER_CALLBACK) gm_AdvanceGameClock)) {
		tb_SetCallbackPaused((TIMER_CALLBACK) gm_AdvanceGameClock, 1);
		clockPausedHere = 1;
	}
	if (init_SceneContextIndices[objectTypeIndex] == -1) {
		contextIndex = d3_FindFreeSceneContext();
		if (contextIndex == -1) {
			ReportMessage("init_LoadObjektScene:Could not find a free universe...");
		}
		d3_SelectSceneContext(contextIndex, 0);
		sprintf(path, "scenes/*ob_%s.ed3", name + 1);
		strupr(path);
		if (d3_LoadScene(path, 0, (SCENE_PROGRESS) progressCallback)) {
			d3_SelectSceneContext(d3_CurrentContextIndex, 0);
			d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1e0, (void (*)(void)) d3_ResolveSceneObjectProtoId);
			d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void (*)(void)) d3_InitBuildingSceneAnimRates);
			init_SceneContextIndices[objectTypeIndex] = contextIndex;
			d3_SelectSceneContext(savedContext, 0);
		}
		if ((gm_ClientModeFlags & 8) != 0 && clockPausedHere != 0) {
			tb_SetCallbackPaused((TIMER_CALLBACK) gm_AdvanceGameClock, 0);
		}
		return;
	}
	else {
		if (d3_Universes[(signed char) init_SceneContextIndices[objectTypeIndex] * 0xf7 * 4 + 0x3d5] != 0) {
			contextIndex = (signed char) init_SceneContextIndices[objectTypeIndex];
			d3_SelectSceneContext(contextIndex, 0);
			sprintf(path, "scenes/*ob_%s.ed3", name + 1);
			strupr(path);
			if (d3_LoadScene(path, 0, (SCENE_PROGRESS) progressCallback)) {
				d3_SelectSceneContext(d3_CurrentContextIndex, 0);
				d3sm_Destroy(*(char**) (d3_ActiveScene + 0xb0));
				*(int*) (d3_ActiveScene + 0xb0) = 0;
				d3sm_GetSceneSuperMap((char*) d3_ActiveScene);
				d3sm_Rebuild((char*) *(int*) (d3_ActiveScene + 0xb0), d3_CurrentFloor);
				d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1e0, (void (*)(void)) d3_ResolveSceneObjectProtoId);
				d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void (*)(void)) d3_InitBuildingSceneAnimRates);
				characterSlot = ch_CharacterSlots;
				do {
					character = *characterSlot;
					if (character != 0 &&
						*(int*) (character + 0x88) == (int) (d3_Universes + contextIndex * 0xf7 * 4)) {
						if (CompareVector3WithinTolerance((float*) (character + 0x38), d3_ZeroVec4, 0.5f) != 0) {
							if ((*(int*) (character + 0x124) != 0 &&
								 (placementNode = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER")) != 0) ||
								(placementNode = ch_SelectRandomDummy()) != 0 ||
								((placementNode = d3_FindSceneObject(0, 0x100, 0, "dummy_EINGANG")) != 0 ||
								 (placementNode = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER_ENTRY")) != 0)) {
								{
									float* dst;
									float* src;

									dst = (float*) placementPosition;
									src = (float*) (placementNode + 0x4c);
									d3_TransformPoint(placementNode, src, dst);
								}
								ch_SetPosition(character, (float*) placementPosition, 1);
							}
						}
						else {
							ch_SetPosition(character, (float*) (character + 0x38), 1);
							ch_PlaceOnGround(character, 1);
						}
					}
					characterSlot++;
				} while ((int) characterSlot < OBJ_SCENE_CHARACTER_END);
				contextIndex = (signed char) init_SceneContextIndices[objectTypeIndex];
				d3_Universes[contextIndex * 0xf7 * 4 + 0x3d5] = 0;
				d3_SelectSceneContext(savedContext, 0);
			}
		}
	}
	if ((gm_ClientModeFlags & 8) != 0 && clockPausedHere != 0) {
		tb_SetCallbackPaused((TIMER_CALLBACK) gm_AdvanceGameClock, 0);
	}
}
#if !defined(REBREW_GOLD)
#undef d3_TraverseSceneObjects
#endif
#if defined(REBREW_GOLD)
#undef ch_PlaceOnGround
#endif
#if defined(REBREW_GOLD)
#undef d3_TraverseSceneObjects
#endif
#if defined(REBREW_GOLD)
#undef d3_LoadScene
#endif
#if defined(REBREW_GOLD)
#undef d2_ReleaseOverlaySprite
#endif
#if defined(REBREW_GOLD)
#undef d3_ActiveScene
#endif

#endif
/* ADDRESS: GOLDDETL 0x004fbd10 */
/* ADDRESS: GOLDDE 0x0050dba0 */
int init_GetGebaeudeSceneName(int idx, char* out)
{
	unsigned char* t;

	t = ((unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[idx]);
	if (*t == 0x1d) {
		strcpy(out, "FRIEDHOF");
		return 1;
	}
	if (*t == 0x1f) {
		strcpy(out, "ZIGEUNERLAGER");
		return 1;
	}
	strcpy(out, (char*) t + 1);
	return 1;
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_CurrentFloor (*(char**) &d3_CurrentFloor)
#endif
#if defined(REBREW_GOLD)
#define tb_IsCallbackPaused ((int (*)(void*)) tb_IsCallbackPaused)
#endif
#if defined(REBREW_GOLD)
#define tb_SetCallbackPaused ((int (*)(void*, int)) tb_SetCallbackPaused)
#endif
#if defined(REBREW_GOLD)
#define d2_StartScreenFade ((unsigned char* (*)(int, int, int, int, char*, int, int) ) d2_StartScreenFade)
#endif
#if defined(REBREW_GOLD)
#define d3_LoadScene ((char (*)(char*, void*, int)) d3_LoadScene)
#endif
#if defined(REBREW_GOLD)
#define d3sm_Rebuild ((void (*)(int, int)) d3sm_Rebuild)
#endif
#if defined(REBREW_GOLD)
#define d3_TraverseSceneObjects ((void (*)(int, int, int, void*)) d3_TraverseSceneObjects)
#endif
#if defined(REBREW_GOLD)
#define d3_TransformPoint ((void (*)(char*, char*, float*)) d3_TransformPoint)
#endif
#if defined(REBREW_GOLD)
#define ch_SetPosition ((void (*)(int, void*, int)) ch_SetPosition)
#endif
#if defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(void*, int)) main_RunFrameLoop)
#endif
#if !defined(REBREW_GOLD)
#define d3_CurrentFloor (*(char**) &d3_CurrentFloor)
#endif
#if !defined(REBREW_GOLD)
#define tb_IsCallbackPaused ((int (*)(void*)) tb_IsCallbackPaused)
#endif
#if !defined(REBREW_GOLD)
#define tb_SetCallbackPaused ((int (*)(void*, int)) tb_SetCallbackPaused)
#endif
#if !defined(REBREW_GOLD)
#define d2_StartScreenFade ((unsigned char* (*)(int, int, int, int, char*, int, int) ) d2_StartScreenFade)
#endif
#if !defined(REBREW_GOLD)
#define d3_LoadScene ((char (*)(char*, void*, int)) d3_LoadScene)
#endif
#if !defined(REBREW_GOLD)
#define d3sm_Rebuild ((void (*)(int, int)) d3sm_Rebuild)
#endif
#if !defined(REBREW_GOLD)
#define d3_TraverseSceneObjects ((void (*)(int, int, int, void*)) d3_TraverseSceneObjects)
#endif
#if !defined(REBREW_GOLD)
#define d3_TransformPoint ((void (*)(char*, char*, float*)) d3_TransformPoint)
#endif
#if !defined(REBREW_GOLD)
#define ch_SetPosition ((void (*)(int, void*, int)) ch_SetPosition)
#endif
#if defined(REBREW_GOLD)
#define ch_CharacterSlots (*(char (*)[1]) ch_CharacterSlots)
#endif
/* ADDRESS: GOLD 0x0050dc30 */
/* ADDRESS: GOLDDE 0x0050dc30 */
void init_LoadGebaeudeScene(int prototypeIndex)
{
	char name[260];
	char scene[128];
	char pos[16];
	char tmp[512];
	char* p;
	unsigned char* mode;
	int v;
	int obj;
	int saved;
	int restore;
	int progress;
	int flags;

	saved = d3_CurrentContextIndex;
	progress = 0;
	restore = 0;
	if ((gm_ClientModeFlags & 8) != 0 && !tb_IsCallbackPaused((void*) ADDR_538060)) {
		tb_SetCallbackPaused((void*) ADDR_538060, 1);
		restore = 1;
	}
	p = (char*) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[prototypeIndex].category + d3_BuildingCategorySceneIndices);
	if (*p == (char) 0xff) {
		if (gm_InWorldHud != 0 && (d2_SceneOverlayModalCount <= 0 || d2_InsideBuildingActive != 0)) {
			flags = (main_LoopFlags & 0xfffffff7) | 0x80;
			mode = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x32, 1);
			while (!(*mode & 4)) {
				main_RunFrameLoop(0, flags);
			}
			d2_ClearScreen();
			d2_ReleaseOverlaySprite(mode);
			progress = ((int) d2_UpdateProgressOverlay);
		}
		v = d3_FindFreeSceneContext();
		if (v == -1) {
			ReportMessage("init_LoadGebaeudeScene:Could not find a free universe...");
		}
		d3_SelectSceneContext(v, 0);
		init_GetGebaeudeSceneName(prototypeIndex, tmp);
		sprintf(name, "scenes/*gb_%s.ed3", tmp);
		strupr(name);
		sprintf(tmp, "init_LoadGebaeudeScene: %s", name);
		if (!d3_LoadScene(name, 0, progress)) {
			d3_SelectSceneContext(saved, 0);
			if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
				tb_SetCallbackPaused((void*) ADDR_538060, 0);
			}
			return;
		}
		d3_SelectSceneContext(v, 0);
		if (d3_CurrentFloor != 0) {
			d3_UpdateSceneDetailLevel(d3_CurrentFloor, 1);
		}
		d3_SelectSceneContext(d3_CurrentContextIndex, 0);
		d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x160, (void*) ADDR_5105A0);
		d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void*) ADDR_510BD0);
		*p = v;
		d3_SelectSceneContext(saved, 0);
		if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
			tb_SetCallbackPaused((void*) ADDR_538060, 0);
		}
		return;
	}
	if (!d3_Universes[*p * 0x3e0 + 0x3d5]) {
		if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
			tb_SetCallbackPaused((void*) ADDR_538060, 0);
		}
		return;
	}
	if (gm_InWorldHud != 0 && d2_SceneOverlayModalCount <= 0) {
		flags = (main_LoopFlags & 0xfffffff7) | 0x80;
		mode = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x32, 1);
		while (!(*mode & 4)) {
			main_RunFrameLoop(0, flags);
		}
		d2_ClearScreen();
		d2_ReleaseOverlaySprite(mode);
		progress = ((int) d2_UpdateProgressOverlay);
	}
	obj = *p;
	d3_SelectSceneContext(obj, 0);
	init_GetGebaeudeSceneName(prototypeIndex, scene);
	sprintf(name, "scenes/*gb_%s.ed3", scene);
	strupr(name);
	if (!d3_LoadScene(name, 0, progress)) {
		d3_SelectSceneContext(saved, 0);
		if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
			tb_SetCallbackPaused((void*) ADDR_538060, 0);
		}
		return;
	}
	if (d3_CurrentFloor != 0) {
		d3_UpdateSceneDetailLevel(d3_CurrentFloor, 1);
	}
	d3_SelectSceneContext(d3_CurrentContextIndex, 0);
	d3sm_Destroy(*(char**) (d3_ActiveScene + 0xb0));
	*(int*) (d3_ActiveScene + 0xb0) = 0;
	d3sm_GetSceneSuperMap((char*) d3_ActiveScene);
	d3sm_Rebuild(*(int*) (d3_ActiveScene + 0xb0), (int) d3_CurrentFloor);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x160, (void*) ADDR_5105A0);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void*) ADDR_510BD0);
	for (v = ADDR_14D0020; v < ADDR_14D0C20; v += 4) {
		char* e = *(char**) v;

		if (e != 0 && *(int*) (e + 0x88) == obj * 0x3e0 + (int) d3_Universes) {
			if (CompareVector3WithinTolerance((float*) (e + 0x38), (float*) d3_ZeroVec4, 0.5f)) {
				char* d;

				if ((*(int*) (e + 0x124) == 0 || (d = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER")) == 0) &&
					(d = ch_SelectRandomDummy()) == 0 && (d = d3_FindSceneObject(0, 0x100, 0, "dummy_EINGANG")) == 0 &&
					(d = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER_ENTRY")) == 0) {
					continue;
				}
				d3_TransformPoint(d, d + 0x4c, (float*) pos);
				ch_SetPosition((int) e, pos, 1);
			}
			else {
				ch_SetPosition((int) e, e + 0x38, 1);
			}
		}
	}
	d3_Universes[*p * 0x3e0 + 0x3d5] = 0;
	d3_SelectSceneContext(saved, 0);
	if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
		tb_SetCallbackPaused((void*) ADDR_538060, 0);
	}
}
#if defined(REBREW_GOLD)
#undef ch_CharacterSlots
#endif
#if !defined(REBREW_GOLD)
#undef ch_SetPosition
#endif
#if !defined(REBREW_GOLD)
#undef d3_TransformPoint
#endif
#if !defined(REBREW_GOLD)
#undef d3_TraverseSceneObjects
#endif
#if !defined(REBREW_GOLD)
#undef d3sm_Rebuild
#endif
#if !defined(REBREW_GOLD)
#undef d3_LoadScene
#endif
#if !defined(REBREW_GOLD)
#undef d2_StartScreenFade
#endif
#if !defined(REBREW_GOLD)
#undef tb_SetCallbackPaused
#endif
#if !defined(REBREW_GOLD)
#undef tb_IsCallbackPaused
#endif
#if !defined(REBREW_GOLD)
#undef d3_CurrentFloor
#endif
#if defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if defined(REBREW_GOLD)
#undef ch_SetPosition
#endif
#if defined(REBREW_GOLD)
#undef d3_TransformPoint
#endif
#if defined(REBREW_GOLD)
#undef d3_TraverseSceneObjects
#endif
#if defined(REBREW_GOLD)
#undef d3sm_Rebuild
#endif
#if defined(REBREW_GOLD)
#undef d3_LoadScene
#endif
#if defined(REBREW_GOLD)
#undef d2_StartScreenFade
#endif
#if defined(REBREW_GOLD)
#undef tb_SetCallbackPaused
#endif
#if defined(REBREW_GOLD)
#undef tb_IsCallbackPaused
#endif
#if defined(REBREW_GOLD)
#undef d3_CurrentFloor
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_CurrentFloor (*(char**) &d3_CurrentFloor)
#endif
#if defined(REBREW_GOLD)
#define tb_IsCallbackPaused ((int (*)(void*)) tb_IsCallbackPaused)
#endif
#if defined(REBREW_GOLD)
#define tb_SetCallbackPaused ((int (*)(void*, int)) tb_SetCallbackPaused)
#endif
#if defined(REBREW_GOLD)
#define d2_StartScreenFade ((unsigned char* (*)(int, int, int, int, char*, int, int) ) d2_StartScreenFade)
#endif
#if defined(REBREW_GOLD)
#define d3_LoadScene ((char (*)(char*, void*, int)) d3_LoadScene)
#endif
#if defined(REBREW_GOLD)
#define d3sm_Rebuild ((void (*)(int, int)) d3sm_Rebuild)
#endif
#if defined(REBREW_GOLD)
#define d3_TraverseSceneObjects ((void (*)(int, int, int, void*)) d3_TraverseSceneObjects)
#endif
#if defined(REBREW_GOLD)
#define d3_TransformPoint ((void (*)(char*, char*, float*)) d3_TransformPoint)
#endif
#if defined(REBREW_GOLD)
#define ch_SetPosition ((void (*)(int, void*, int)) ch_SetPosition)
#endif
#if defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(void*, int)) main_RunFrameLoop)
#endif
#if !defined(REBREW_GOLD)
#define d3_CurrentFloor (*(char**) &d3_CurrentFloor)
#endif
#if !defined(REBREW_GOLD)
#define tb_IsCallbackPaused ((int (*)(void*)) tb_IsCallbackPaused)
#endif
#if !defined(REBREW_GOLD)
#define tb_SetCallbackPaused ((int (*)(void*, int)) tb_SetCallbackPaused)
#endif
#if !defined(REBREW_GOLD)
#define d2_StartScreenFade ((unsigned char* (*)(int, int, int, int, char*, int, int) ) d2_StartScreenFade)
#endif
#if !defined(REBREW_GOLD)
#define d3_LoadScene ((char (*)(char*, void*, int)) d3_LoadScene)
#endif
#if !defined(REBREW_GOLD)
#define d3sm_Rebuild ((void (*)(int, int)) d3sm_Rebuild)
#endif
#if !defined(REBREW_GOLD)
#define d3_TraverseSceneObjects ((void (*)(int, int, int, void*)) d3_TraverseSceneObjects)
#endif
#if !defined(REBREW_GOLD)
#define d3_TransformPoint ((void (*)(char*, char*, float*)) d3_TransformPoint)
#endif
#if !defined(REBREW_GOLD)
#define ch_SetPosition ((void (*)(int, void*, int)) ch_SetPosition)
#endif
#if !defined(REBREW_GOLD)
#define ch_CharacterSlots (*(char (*)[1]) ch_CharacterSlots)
#endif
/* ADDRESS: GOLDTL 0x005110d0 */
/* ADDRESS: GOLDDETL 0x004fbda0 */
void init_LoadGebaeudeScene(int prototypeIndex)
{
	char name[260];
	char scene[128];
	char pos[16];
	char tmp[512];
	char* p;
	unsigned char* mode;
	int v;
	int obj;
	int saved;
	int restore;
	int progress;
	int flags;

	saved = d3_CurrentContextIndex;
	progress = 0;
	restore = 0;
	if ((gm_ClientModeFlags & 8) != 0 && !tb_IsCallbackPaused((void*) ADDR_538060)) {
		tb_SetCallbackPaused((void*) ADDR_538060, 1);
		restore = 1;
	}
	p = (char*) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[prototypeIndex].category + d3_BuildingCategorySceneIndices);
	if (*p == (char) 0xff) {
		if (gm_InWorldHud != 0 && (d2_SceneOverlayModalCount <= 0 || d2_InsideBuildingActive != 0)) {
			flags = (main_LoopFlags & 0xfffffff7) | 0x80;
			mode = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x32, 1);
			while (!(*mode & 4)) {
				main_RunFrameLoop(0, flags);
			}
			d2_ReleaseOverlaySprite(mode);
			progress = ADDR_526BF0;
		}
		v = d3_FindFreeSceneContext();
		if (v == -1) {
			ReportMessage("init_LoadGebaeudeScene:Could not find a free universe...");
		}
		d3_SelectSceneContext(v, 0);
		init_GetGebaeudeSceneName(prototypeIndex, tmp);
		sprintf(name, "scenes/*gb_%s.ed3", tmp);
		strupr(name);
		sprintf(tmp, "init_LoadGebaeudeScene: %s", name);
		if (!d3_LoadScene(name, 0, progress)) {
			d3_SelectSceneContext(saved, 0);
			if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
				tb_SetCallbackPaused((void*) ADDR_538060, 0);
			}
			return;
		}
		d3_SelectSceneContext(v, 0);
		if (d3_CurrentFloor != 0) {
			d3_UpdateSceneDetailLevel(d3_CurrentFloor, 1);
		}
		d3_SelectSceneContext(d3_CurrentContextIndex, 0);
		d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x160, (void*) ADDR_5105A0);
		d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void*) ADDR_510BD0);
		*p = v;
		d3_SelectSceneContext(saved, 0);
		if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
			tb_SetCallbackPaused((void*) ADDR_538060, 0);
		}
		return;
	}
	if (!d3_Universes[*p * 0x3dc + 0x3d5]) {
		if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
			tb_SetCallbackPaused((void*) ADDR_538060, 0);
		}
		return;
	}
	if (gm_InWorldHud != 0 && d2_SceneOverlayModalCount <= 0) {
		flags = (main_LoopFlags & 0xfffffff7) | 0x80;
		mode = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x32, 1);
		while (!(*mode & 4)) {
			main_RunFrameLoop(0, flags);
		}
		d2_ReleaseOverlaySprite(mode);
		progress = ADDR_526BF0;
	}
	obj = *p;
	d3_SelectSceneContext(obj, 0);
	init_GetGebaeudeSceneName(prototypeIndex, scene);
	sprintf(name, "scenes/*gb_%s.ed3", scene);
	strupr(name);
	if (!d3_LoadScene(name, 0, progress)) {
		d3_SelectSceneContext(saved, 0);
		if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
			tb_SetCallbackPaused((void*) ADDR_538060, 0);
		}
		return;
	}
	if (d3_CurrentFloor != 0) {
		d3_UpdateSceneDetailLevel(d3_CurrentFloor, 1);
	}
	d3_SelectSceneContext(d3_CurrentContextIndex, 0);
	d3sm_Destroy(*(char**) (d3_ActiveScene + 0xb0));
	*(int*) (d3_ActiveScene + 0xb0) = 0;
	d3sm_GetSceneSuperMap((char*) d3_ActiveScene);
	d3sm_Rebuild(*(int*) (d3_ActiveScene + 0xb0), (int) d3_CurrentFloor);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x160, (void*) ADDR_5105A0);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void*) ADDR_510BD0);
	for (v = ADDR_14D0020; v < ADDR_14D0C20; v += 4) {
		char* e = *(char**) v;

		if (e != 0 && *(int*) (e + 0x88) == obj * 0x3dc + (int) d3_Universes) {
			if (CompareVector3WithinTolerance((float*) (e + 0x38), (float*) d3_ZeroVec4, 0.5f)) {
				char* d;

				if ((*(int*) (e + 0x124) == 0 || (d = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER")) == 0) &&
					(d = ch_SelectRandomDummy()) == 0 && (d = d3_FindSceneObject(0, 0x100, 0, "dummy_EINGANG")) == 0 &&
					(d = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER_ENTRY")) == 0) {
					continue;
				}
				d3_TransformPoint(d, d + 0x4c, (float*) pos);
				ch_SetPosition((int) e, pos, 1);
			}
			else {
				ch_SetPosition((int) e, e + 0x38, 1);
			}
		}
	}
	d3_Universes[*p * 0x3dc + 0x3d5] = 0;
	d3_SelectSceneContext(saved, 0);
	if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
		tb_SetCallbackPaused((void*) ADDR_538060, 0);
	}
}
#if !defined(REBREW_GOLD)
#undef ch_CharacterSlots
#endif
#if !defined(REBREW_GOLD)
#undef ch_SetPosition
#endif
#if !defined(REBREW_GOLD)
#undef d3_TransformPoint
#endif
#if !defined(REBREW_GOLD)
#undef d3_TraverseSceneObjects
#endif
#if !defined(REBREW_GOLD)
#undef d3sm_Rebuild
#endif
#if !defined(REBREW_GOLD)
#undef d3_LoadScene
#endif
#if !defined(REBREW_GOLD)
#undef d2_StartScreenFade
#endif
#if !defined(REBREW_GOLD)
#undef tb_SetCallbackPaused
#endif
#if !defined(REBREW_GOLD)
#undef tb_IsCallbackPaused
#endif
#if !defined(REBREW_GOLD)
#undef d3_CurrentFloor
#endif
#if defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if defined(REBREW_GOLD)
#undef ch_SetPosition
#endif
#if defined(REBREW_GOLD)
#undef d3_TransformPoint
#endif
#if defined(REBREW_GOLD)
#undef d3_TraverseSceneObjects
#endif
#if defined(REBREW_GOLD)
#undef d3sm_Rebuild
#endif
#if defined(REBREW_GOLD)
#undef d3_LoadScene
#endif
#if defined(REBREW_GOLD)
#undef d2_StartScreenFade
#endif
#if defined(REBREW_GOLD)
#undef tb_SetCallbackPaused
#endif
#if defined(REBREW_GOLD)
#undef tb_IsCallbackPaused
#endif
#if defined(REBREW_GOLD)
#undef d3_CurrentFloor
#endif

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00511570 */
void init_FinalizeBuildingSceneLoadNoop(void)
{
}

#endif
/* ADDRESS: GOLDDETL 0x004fc240 */
/* ADDRESS: GOLDDE 0x0050e0d0 */
void gm_InitCityOfficialsAndCitizens(void)
{
	int flag;
	int money;
	int figures[16];
	int i;
	int catholic_judge_cmd;
	int evang_judge_cmd;

	rand();
	for (i = 0; i < 16; i++) {
		if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_index != 0xffff &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type < 5) {
			money = gm_ConvertUnitsToAmount(gm_RandomMod(0x122) + 10, (*(char*) &gm_ActiveTownIndex));
			cm_BeginPacketFieldDelta(
				(char*) ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]),
				((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id
			);
			cm_AppendPacketFieldValue(4, 1, 0x1ac, &money);
			cm_RequestChangeAttribute();
		}
	}
	cm_BeginCommandSync();
	catholic_judge_cmd = cm_RequestAllocSpieler(0xc, -1, -1, 0x12, -1, 0, 0, 0);
	evang_judge_cmd = cm_RequestAllocSpieler(0xc, -1, -1, 0x12, -1, 0, 0, 0);
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		cm_ExecCommand();
	}
	gm_RichterKatholisch = (char*) cm_GetCommandResult(catholic_judge_cmd);
	gm_RichterEvangelisch = (char*) cm_GetCommandResult(evang_judge_cmd);
	cm_BeginCommandSync();
	flag = 0;
	cm_BeginPacketFieldDelta(gm_RichterKatholisch, ((Figure*) gm_RichterKatholisch)->owner);
	cm_AppendPacketFieldDelta(1, 1, gm_RichterKatholisch - cm_PacketDeltaBase + 0xc, &flag);
	cm_RequestChangeAttribute();
	flag = 1;
	cm_BeginPacketFieldDelta(gm_RichterEvangelisch, ((Figure*) gm_RichterEvangelisch)->owner);
	cm_AppendPacketFieldDelta(1, 1, gm_RichterEvangelisch - cm_PacketDeltaBase + 0xc, &flag);
	cm_RequestChangeAttribute();
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		cm_ExecCommand();
	}
	cm_BeginCommandSync();
	for (i = 0; i < 8; i++) {
		figures[i] = cm_RequestAllocSpieler(0, -1, -1, gm_RandomMod(8) + 0x10, -1, (gm_RandomMod(3) + 4), 0, 0);
	}
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_StepCommandQueue();
	}
	cm_BeginCommandSync();
	for (i = 0; i < 8; i++) {
		figures[i] = cm_RequestAllocSpieler(0xb, -1, -1, gm_RandomMod(8) + 0x10, -1, 0, 0x13, 0);
		cm_SendSellObjekt(-2, -1, 0x154, 1, (*(char*) &gm_ActiveTownIndex), 0);
	}
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_StepCommandQueue();
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void gm_CreateReligiousJudges(void)
{
	int a;
	int b;
	int v;

	cm_BeginCommandSync();
	a = ((int (*)(int, int, int, int, int, int, int, int)) cm_RequestAllocSpieler)(0xc, -1, -1, 0x12, -1, 0, 0, 0);
	b = ((int (*)(int, int, int, int, int, int, int, int)) cm_RequestAllocSpieler)(0xc, -1, -1, 0x12, -1, 0, 0, 0);
	cm_EndCommandSync();
	while (!cm_AreQueuedCommandsDone()) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		cm_ExecCommand();
	}
	gm_RichterKatholisch = (char*) cm_GetCommandResult(a);
	gm_RichterEvangelisch = (char*) cm_GetCommandResult(b);
	cm_BeginCommandSync();
	v = 0;
	cm_BeginPacketFieldDelta(gm_RichterKatholisch, *(int*) (gm_RichterKatholisch + 4));
	cm_AppendPacketFieldDelta(1, 1, gm_RichterKatholisch - cm_PacketDeltaBase + 0xc, &v);
	cm_RequestChangeAttribute();
	v = 1;
	cm_BeginPacketFieldDelta(gm_RichterEvangelisch, *(int*) (gm_RichterEvangelisch + 4));
	cm_AppendPacketFieldDelta(1, 1, gm_RichterEvangelisch - cm_PacketDeltaBase + 0xc, &v);
	cm_RequestChangeAttribute();
	cm_EndCommandSync();
	while (!cm_AreQueuedCommandsDone()) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		cm_ExecCommand();
	}
}

#endif
/* ADDRESS: GOLD 0x0050e330 */
/* ADDRESS: GOLDTL 0x00511900 */
/* ADDRESS: GOLDDETL 0x004fc4a0 */
/* ADDRESS: GOLDDE 0x0050e330 */
void cm_DistributeStartingWares(int count, int size, int* faces)
{
	int face;
	int price[5];
	int bonus[5];
	int ids[8];
	int start;
	int step;
	int i;
	int j;
	int k;
	Figure_cm_DistributeStartingWares* p;
	float v;
	int n;

	face = 0;
	start = gm_RandomMod(size);
	step = gm_RandomMod(2) != 0 ? 1 : 3;
	price[0] = 500;
	price[1] = 750;
	price[2] = 1000;
	price[3] = 20000;
	price[4] = 40000;
	bonus[0] = -31;
	bonus[1] = -21;
	bonus[2] = 0;
	bonus[3] = 42;
	bonus[4] = 84;
	cm_BeginCommandSync();
	for (i = 0; i < count; i++) {
		k = size;
		while (k != 0) {
			if (faces[start] != 0) {
				face = faces[start];
				faces[start] = 0;
				break;
			}
			k--;
			start = (step + start) % size;
		}
		ids[i] = ((int (*)(int, int, int, short, int, int, int, int))
					  cm_RequestAllocSpieler)(5, -1, -1, 0x10, -1, face, 0, 2);
		cm_RequestMoveCredits(
			-2,
			-1,
			(*(char*) &gm_ActiveTownIndex),
			gm_ConvertUnitsToAmount(price[cm_StartingBonusChoices[i]], (*(char*) &gm_ActiveTownIndex))
		);
		if (gm_BonusStartEnabled != 0) {
			cm_RequestMoveCredits(
				-2,
				-1,
				(*(char*) &gm_ActiveTownIndex),
				gm_ConvertUnitsToAmount(gm_RandomMod(5000) + 5000, (*(char*) &gm_ActiveTownIndex))
			);
		}
	}
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		cm_ExecCommand();
	}
	cm_BeginCommandSync();
	for (i = 0; i < count; i++) {
		p = (Figure_cm_DistributeStartingWares*) cm_GetCommandResult(ids[i]);
		if (cm_StartingBonusChoices[i] != 2) {
			cm_BeginPacketFieldDelta((char*) p, p->id);
			for (j = 0; j < 5; j++) {
				unsigned char b;

				v = (p->skills[j] + bonus[cm_StartingBonusChoices[i]]);
				n = (252.0f < v ? 252.0f : v);
				b = n < 0 ? 0 : n;
				cm_AppendCommandSyncField(1, 1, (short) ((char*) &p->skills[j] - cm_PacketDeltaBase), &b);
			}
			cm_SendSetAttribute();
		}
	}
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		cm_ExecCommand();
	}
}

/* ADDRESS: GOLDDETL 0x004fc710 */
/* ADDRESS: GOLDDE 0x0050e5a0 */
void amt_CalcOfficeHolderAges(int n, int* dst, int* src)
{
	char buf[0x18];
	int t[15];
	int j;
	int i;

	t[0] = 0x18;
	t[1] = 0x27;
	t[2] = 0x33;
	t[3] = 0x3f;
	t[4] = 0x45;
	t[5] = 0x12;
	t[6] = 0x39;
	t[7] = 6;
	t[8] = 0xc;
	t[9] = 0x1e;
	t[10] = 0x4b;
	t[11] = 0x5e;
	t[12] = 0x58;
	t[13] = 0x51;
	t[14] = 0x2d;
	j = gm_RandomMod(15);
	for (i = 0; i < n; i++) {
		amt_FindOfficeSlotByKey(src[i], buf);
		dst[i] = t[j] - amt_GetRoleLevel((unsigned char) buf[8]) / 2;
		j = (j + 1) % 15;
	}
}

/* ADDRESS: GOLDTL 0x00511c60 */
/* ADDRESS: GOLDDETL 0x004fc800 */
/* ADDRESS: GOLDDE 0x0050e690 */
int amt_InitOfficeHolders(void)
{
	int age_rank_credit_defaults[30];
	int rank_seeds[10];
	int rank_credits[10];
	OfficeRole role_template;
	OfficeSlot office_type_37_slot;
	OfficeSlot office_type_35_slot;
	int shuffledIds[30];
	OfficeSlot office_type_36_slot;
	OfficeSlot office_slot_record;
	int office_holder_slots[30];
	int generated_holder_ages[30];
	int spawned;
	int found;
	int i;
	int m;
	int n;
	int k;
	char* p;

	spawned = 0;
	age_rank_credit_defaults[0] = 0x10;
	age_rank_credit_defaults[1] = 0x12;
	age_rank_credit_defaults[2] = 0x14;
	age_rank_credit_defaults[3] = 0x18;
	age_rank_credit_defaults[4] = 0x10;
	age_rank_credit_defaults[5] = 0x12;
	age_rank_credit_defaults[6] = 0x14;
	age_rank_credit_defaults[7] = 0x18;
	age_rank_credit_defaults[8] = 0x10;
	age_rank_credit_defaults[9] = 0x12;
	age_rank_credit_defaults[10] = 0x14;
	age_rank_credit_defaults[11] = 0x18;
	age_rank_credit_defaults[12] = 0x16;
	age_rank_credit_defaults[13] = 0x18;
	age_rank_credit_defaults[14] = 0x19;
	age_rank_credit_defaults[15] = 0x1b;
	age_rank_credit_defaults[16] = 0x1d;
	age_rank_credit_defaults[17] = 0x1d;
	age_rank_credit_defaults[18] = 0x16;
	age_rank_credit_defaults[19] = 0x18;
	age_rank_credit_defaults[20] = 0x19;
	age_rank_credit_defaults[21] = 0x1b;
	age_rank_credit_defaults[22] = 0x1d;
	age_rank_credit_defaults[23] = 0x1d;
	age_rank_credit_defaults[24] = 0x19;
	age_rank_credit_defaults[25] = 0x1b;
	age_rank_credit_defaults[26] = 0x1d;
	age_rank_credit_defaults[27] = 0x20;
	age_rank_credit_defaults[28] = 0x22;
	age_rank_credit_defaults[29] = 0x25;
	gm_RandomizeIntArray(4, &age_rank_credit_defaults[0]);
	gm_RandomizeIntArray(4, &age_rank_credit_defaults[4]);
	gm_RandomizeIntArray(4, &age_rank_credit_defaults[8]);
	gm_RandomizeIntArray(6, &age_rank_credit_defaults[12]);
	gm_RandomizeIntArray(6, &age_rank_credit_defaults[18]);
	gm_RandomizeIntArray(6, &age_rank_credit_defaults[24]);
	for (i = 0; i < 0x1e; i++) {
		office_holder_slots[i] = 0;
	}
	for (i = 0; i < 0x78; i += 4) {
		*(int*) ((char*) age_rank_credit_defaults + i) += ((unsigned short (*)(unsigned short)) gm_RandomMod)(3);
	}
	found = 0;
	p = gm_EntitySlotTable;
	while ((int) p < (int) (gm_EntitySlotTable + 0x65400)) {
		if (found >= 0x1e) {
			break;
		}
		if (found >= 0xc) {
			break;
		}
		if (gm_IsNpcEntityState(p) != 0) {
			if (((ENTITY_SLOT*) p)->entity_state.u8 != 5) {
				office_holder_slots[found] = (int) p;
				found++;
			}
		}
		p += 0x21c;
	}
	for (i = 0; i < 0x1e; i++) {
		shuffledIds[i] = i;
	}
	gm_RandomizeIntArray(4, &shuffledIds[0]);
	gm_RandomizeIntArray(4, &shuffledIds[4]);
	gm_RandomizeIntArray(4, &shuffledIds[8]);
	gm_RandomizeIntArray(6, &shuffledIds[12]);
	gm_RandomizeIntArray(6, &shuffledIds[18]);
	gm_RandomizeIntArray(6, &shuffledIds[24]);
	amt_CalcOfficeHolderAges(0x1e - found, &generated_holder_ages[found], (unsigned char*) &shuffledIds[found]);
	i = found;
	while (i < 0x1e) {
		cm_BeginCommandSync();
		if (spawned < 3 && i > 0xc && ((unsigned short (*)(unsigned short)) gm_RandomMod)(4) == 0) {
			k = ((int (*)(char, int, int, short, int, char, char, char))
					 cm_RequestAllocSpieler)(0x10, -1, -1, 0x10, -1, 0, 0, 0);
			spawned++;
		}
		else {
			k = ((int (*)(char, int, int, short, int, char, char, char))
					 cm_RequestAllocSpieler)(3, -1, -1, 0x10, -1, (unsigned char) generated_holder_ages[i], 0, 2);
		}
		cm_EndCommandSync();
		while (cm_AreQueuedCommandsDone() == 0) {
			cm_FlushCommandQueue();
			cm_PollCommandQueue();
			cm_ExecCommand();
		}
		office_holder_slots[i] = (int) cm_GetCommandResult(k);
		i++;
	}
	rank_seeds[0] = 1;
	rank_seeds[1] = 3;
	rank_seeds[2] = 3;
	rank_seeds[3] = 4;
	rank_seeds[4] = 4;
	rank_seeds[5] = 5;
	rank_seeds[6] = 6;
	rank_seeds[7] = 7;
	rank_seeds[8] = 7;
	rank_seeds[9] = 7;
	rank_credits[0] = 1000;
	rank_credits[1] = 10000;
	rank_credits[2] = 10000;
	rank_credits[3] = 20000;
	rank_credits[4] = 20000;
	rank_credits[5] = 40000;
	rank_credits[6] = 50000;
	rank_credits[7] = 60000;
	rank_credits[8] = 80000;
	rank_credits[9] = 100000;
	for (i = 0; i < 0x1e; i++) {
		int active_flag;
		char last_level_seed;
		int starting_credits;
		int base;
		unsigned short age;

		active_flag = 2;
		amt_FindOfficeSlotByKey(shuffledIds[i], &office_slot_record);
		amt_GetRoleTemplate(office_slot_record.type, &role_template);
		age = age_rank_credit_defaults[i];
		last_level_seed = (int) ((float) ((unsigned short (*)(unsigned short)) gm_RandomMod)(0x2a) +
								 (float) ((role_template.role_level & 0xff) / 3 + 1) * 21.0f);
		active_flag = ((unsigned short (*)(unsigned short)) gm_RandomMod)(2) +
					  rank_seeds[(unsigned char) role_template.role_level];
		base = rank_credits[role_template.role_level & 0xff];

		starting_credits =
			gm_ConvertUnitsToAmount(base - (int) (gm_RandomFloat01() * base * -0.5f), gm_ActiveTownIndex);
		p = (char*) office_holder_slots[i];
		cm_RequestMoveCredits(((ENTITY_SLOT*) p)->entity_id.s32, -1, gm_ActiveTownIndex, starting_credits);
		cm_BeginPacketFieldDelta(p, ((ENTITY_SLOT*) p)->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0xd, &active_flag);
		if (((ENTITY_SLOT*) p)->entity_state.u8 == 3) {
			cm_AppendPacketFieldDelta(1, 1, 0x84, &last_level_seed);
			if (((unsigned short (*)(unsigned short)) gm_RandomMod)(2) != 0) {
				float credit_scale;
				int percent;
				int credit_value;

				credit_scale = gm_RandomFloat01() + 1.0f;
				percent = ((unsigned short (*)(unsigned short)) gm_RandomMod)(8) + 1;
				credit_scale = percent * credit_scale;
				credit_value = credit_scale * (starting_credits * 0.01f);
				cm_AppendPacketFieldDelta(4, 1, 0x1ac, &credit_value);
			}
		}
		cm_RequestChangeAttribute();
		gm_SetEntityAge(p, age);
		k = amt_AssignOfficeHolder((unsigned char) shuffledIds[i], p, 0xff);
		if (k != -1) {
			while (1) {
				if (cm_GetCommandStatus(k) != 0) {
					break;
				}
				cm_StepCommandQueue();
			}
		}
		if (((ENTITY_SLOT*) p)->f_166.u8 == 0x18 || ((ENTITY_SLOT*) p)->f_166.u8 == 0x1a ||
			((ENTITY_SLOT*) p)->f_166.u8 == 0x1b) {
			k = cm_RequestChangeBits(((ENTITY_SLOT*) p)->entity_id.s32, 0x1cc, 4, 0x80, 0);
		}
		else if (
			((ENTITY_SLOT*) p)->f_166.u8 == 0x16 || ((ENTITY_SLOT*) p)->f_166.u8 == 0x17 ||
			((ENTITY_SLOT*) p)->f_166.u8 == 0x19
		) {
			k = cm_RequestChangeBits(((ENTITY_SLOT*) p)->entity_id.s32, 0x1cc, 4, 0x40, 0);
		}
		else {
			k = -1;
		}
		if (k != -1) {
			while (1) {
				if (cm_GetCommandStatus(k) != 0) {
					break;
				}
				cm_StepCommandQueue();
			}
		}
		if (((ENTITY_SLOT*) p)->f_166.u8 == 0x1b) {
			amt_FindOfficeSlotByType(0x25, &office_type_37_slot);
			amt_AssignOfficeHolder(office_type_37_slot.id, p, 0xff);
		}
		else if (((ENTITY_SLOT*) p)->f_166.u8 == 0x1a) {
			amt_FindOfficeSlotByType(0x24, &office_type_36_slot);
			amt_AssignOfficeHolder(office_type_36_slot.id, p, 0xff);
		}
		else if (((ENTITY_SLOT*) p)->f_166.u8 == 0x19) {
			amt_FindOfficeSlotByType(0x23, &office_type_35_slot);
			amt_AssignOfficeHolder(office_type_35_slot.id, p, 0xff);
		}
	}
	do {
		int child_age;

		n = 0;
		m = 0;
		for (i = 0; i < 0x1e; i++) {
			if (m != 0 && n != 0) {
				break;
			}
			p = (char*) office_holder_slots[i];
			if (((ENTITY_SLOT*) p)->profession_type >= 0x17) {
				if (m == 0 && ((ENTITY_SLOT*) p)->gender.u8 == 0 && ((ENTITY_SLOT*) p)->spouse_entity_id == -1) {
					m = (int) p;
				}
				else if (n == 0 && ((ENTITY_SLOT*) p)->gender.u8 == 1 && ((ENTITY_SLOT*) p)->spouse_entity_id == -1) {
					n = (int) p;
				}
			}
		}
		if (m != 0 && n != 0) {
			child_age = *(unsigned short*) (n + 0xa) - 0x12;
			cm_BeginPacketFieldDelta((char*) m, *(int*) (m + 4));
			cm_AppendPacketFieldDelta(4, 1, 0x5c, (char*) (n + 4));
			cm_RequestChangeAttribute();
			cm_BeginPacketFieldDelta((char*) n, *(int*) (n + 4));
			cm_AppendPacketFieldDelta(4, 1, 0x5c, (char*) (m + 4));
			cm_RequestChangeAttribute();
			if (child_age > 5) {
				int child_active;

				if (((unsigned short (*)(unsigned short)) gm_RandomMod)(2) != 0) {
					k = *(unsigned char*) (m + 0x164);
				}
				else {
					k = *(unsigned char*) (n + 0x164);
				}
				k = gm_GetRangeStatId(gm_MapEntityStatRange(k), 1);
				child_active = 2;
				k = ((int (*)(char, int, int, short, int, char, char, char))
						 cm_RequestAllocSpieler)(8, *(int*) (m + 4), *(int*) (n + 4), child_age, -1, k, 0, 2);
				if (k != -1) {
					while (1) {
						if (cm_GetCommandStatus(k) != 0) {
							break;
						}
						cm_StepCommandQueue();
					}
				}
				p = cm_GetCommandResult(k);
				k = ((unsigned short (*)(unsigned short)) gm_RandomMod)(0x400);
				cm_RequestMoveCredits(
					((ENTITY_SLOT*) p)->entity_id.s32,
					-1,
					gm_ActiveTownIndex,
					((k & 0xffff) + 0x200) << 5
				);
				cm_BeginPacketFieldDelta(p, ((ENTITY_SLOT*) p)->entity_id.s32);
				cm_AppendPacketFieldDelta(1, 1, 0xd, &child_active);
				cm_RequestChangeAttribute();
			}
			cm_RequestCopyEntityData(
				*(int*) (m + 4),
				*(int*) (n + 4),
				(((unsigned short (*)(unsigned short)) gm_RandomMod)(0x20) & 0xffff) + 0x60,
				0
			);
			k = cm_RequestCopyEntityData(
				*(int*) (n + 4),
				*(int*) (m + 4),
				(((unsigned short (*)(unsigned short)) gm_RandomMod)(0x20) & 0xffff) + 0x60,
				0
			);
			if (k != -1) {
				while (1) {
					if (cm_GetCommandStatus(k) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
		}
	} while (m != 0 && n != 0);
	i = 8;
	do {
		int active_flag;
		int wealth_percent_or_packet_value;

		active_flag = 2;
		wealth_percent_or_packet_value = (((unsigned short (*)(unsigned short)) gm_RandomMod)(9) & 0xffff) + 1;
		k = ((int (*)(char, int, int, short, int, char, char, char)) cm_RequestAllocSpieler)(
			3,
			-1,
			-1,
			((unsigned short (*)(unsigned short)) gm_RandomMod)(4) + 0xf,
			-1,
			gm_GetRangeStatId(
				(((unsigned short (*)(unsigned short)) gm_RandomMod)(0xc) & 0xffff) + 1,
				(((unsigned short (*)(unsigned short)) gm_RandomMod)(2) & 0xffff) + 1
			),
			0,
			0
		);
		if (k != -1) {
			while (1) {
				if (cm_GetCommandStatus(k) != 0) {
					break;
				}
				cm_StepCommandQueue();
			}
		}
		p = cm_GetCommandResult(k);
		k = ((unsigned short (*)(unsigned short)) gm_RandomMod)(0x400);
		cm_RequestMoveCredits(((ENTITY_SLOT*) p)->entity_id.s32, -1, gm_ActiveTownIndex, ((k & 0xffff) + 0x200) << 5);
		cm_BeginPacketFieldDelta(p, ((ENTITY_SLOT*) p)->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0xd, &active_flag);
		cm_AppendPacketFieldDelta(1, 1, 0x167, &wealth_percent_or_packet_value);
		cm_RequestChangeAttribute();
		k = ((int (*)(char, int, int, short, int, char, char, char)) cm_RequestAllocSpieler)(
			3,
			-1,
			-1,
			((unsigned short (*)(unsigned short)) gm_RandomMod)(4) + 0xe,
			-1,
			gm_GetRangeStatId(
				(((unsigned short (*)(unsigned short)) gm_RandomMod)(0xc) & 0xffff) + 1,
				(((unsigned short (*)(unsigned short)) gm_RandomMod)(2) & 0xffff) + 1
			),
			0,
			1
		);
		if (k != -1) {
			while (1) {
				if (cm_GetCommandStatus(k) != 0) {
					break;
				}
				cm_StepCommandQueue();
			}
		}
		p = cm_GetCommandResult(k);
		k = ((unsigned short (*)(unsigned short)) gm_RandomMod)(0x400);
		cm_RequestMoveCredits(((ENTITY_SLOT*) p)->entity_id.s32, -1, gm_ActiveTownIndex, ((k & 0xffff) + 0x200) << 5);
		cm_BeginPacketFieldDelta(p, ((ENTITY_SLOT*) p)->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0xd, &active_flag);
		cm_AppendPacketFieldDelta(1, 1, 0x167, &wealth_percent_or_packet_value);
		cm_RequestChangeAttribute();
		i--;
	} while (i != 0);
	amt_SpawnHistoricalOfficeHolders();
	return 1;
}

/* ADDRESS: GOLDDETL 0x004fd220 */
/* ADDRESS: GOLDDE 0x0050f0b0 */
void gm_InitChurchAndGuildStocks(void)
{
	int kinds[4];
	int ids[8];
	int* p;
	int kind;
	BUILDING_RECORD* s;
	OBJECT_INSTANCE* a;
	OBJECT_INSTANCE* b;
	int v;
	int i;

	kinds[0] = 0x20;
	kind = 0x20;
	kinds[1] = 0x1f;
	kinds[2] = 0x1e;
	kinds[3] = 0;
	p = kinds;
	do {
		for (s = gm_StartFilteredEntitySearch(1, 0, kind); s != 0; s = (BUILDING_RECORD*) gm_FindNextFilteredEntity()) {
			a = gm_QueryEntities(s->object_list_head.s32, 1, 0, 0xff);
			b = gm_QueryEntities(s->object_list_head.s32, 1, 0, 0xfe);
			if (a == 0) {
				a = gm_AllocObjekt(s->entity_id.s32, 0xff, 1);
			}
			if (b == 0) {
				b = gm_AllocObjekt(s->entity_id.s32, 0xfe, 1);
			}
			memset(ids, 0, sizeof(ids));
			switch (kind) {
			case 0x1e:
				ids[0] = 0x1b7;
				ids[1] = 0x1b8;
				ids[2] = 0x1b9;
				break;
			case 0x1f:
				ids[0] = 0x1ba;
				ids[1] = 0x1bb;
				ids[2] = 0x1bc;
				break;
			case 0x20:
				ids[0] = 0x1bd;
				ids[1] = 0x1bf;
				ids[2] = 0x1be;
				ids[3] = 0x1c0;
				break;
			}
			for (i = 0; i < 8; i++) {
				if (ids[i] == 0) {
					continue;
				}
				if (s->type.u8 == 0x1e) {
					cm_SendSellObjekt(a->entity_id.s32, -1, ids[i], 2, (*(char*) &gm_ActiveTownIndex), 0);
				}
				else {
					cm_SendSellObjekt(a->entity_id.s32, -1, ids[i], 2 - (i != 0), (*(char*) &gm_ActiveTownIndex), 0);
					if (i == 0) {
						cm_SendSellObjekt(
							b->entity_id.s32,
							-1,
							ids[0],
							gm_RandomMod(0x14) + 0x14,
							(*(char*) &gm_ActiveTownIndex),
							0
						);
					}
				}
				switch (ids[i]) {
				case 0x1bd:
					v = 0x1d0;
					break;
				case 0x1bf:
					v = 0x1d2;
					break;
				case 0x1be:
					v = 0x1d1;
					break;
				case 0x1c0:
					v = 0x1d3;
					break;
				case 0x1b7:
					v = 0x1ca;
					break;
				case 0x1b8:
					v = 0x1cb;
					break;
				case 0x1b9:
					v = 0x1cc;
					break;
				case 0x1bb:
					v = 0x1ce;
					break;
				case 0x1bc:
					v = 0x1cf;
					break;
				default:
					continue;
				}
				cm_SendSellObjekt(a->entity_id.s32, -1, v, 2 - (i != 0), (*(char*) &gm_ActiveTownIndex), 0);
			}
		}
	} while ((kind = *++p) != 0);
}

/* ADDRESS: GOLDDETL 0x004fd4b0 */
/* ADDRESS: GOLDDE 0x0050f340 */
void gm_InitializeShopInventory(void)
{
	Estate* s;
	int count;
	int kind;
	Shop* w;
	unsigned short* p;
	int i;

	s = gm_StartFilteredEntitySearch(1, 0, 0x47);
	if (s == 0) {
		return;
	}
	do {
		kind = s->variant;
		w = ((Shop * (*)(int, int, int, int, int) ) gm_QueryEntities)(s->home, 2, 0, 0x1db, 6);
		if (w != 0) {
			count = 0;
			for (i = 0; i < 16; i++) {
				if (((Variant*) gm_TownTable)[kind].buy[i] != 0) {
					count++;
				}
			}
			cm_BeginPacketFieldDelta((char*) w, w->id);
			cm_AppendPacketFieldDelta(1, 1, (char*) w - cm_PacketDeltaBase + 0x1c, &count);
			count = 4;
			cm_AppendPacketFieldDelta(4, 1, (char*) w - cm_PacketDeltaBase + 0xe, &count);
			cm_RequestChangeAttribute();
			p = ((Variant*) gm_TownTable)[kind].buy;
			for (i = 16; i != 0; i--) {
				if (*p != 0) {
					cm_SendSellObjekt(w->id, -1, *p, 1, (*(char*) &gm_ActiveTownIndex), 0);
					cm_SendSellObjekt(-1, w->id, *p, 1, (*(char*) &gm_ActiveTownIndex), 0);
				}
				p++;
			}
		}
		w = ((Shop * (*)(int, int, int, int, int) ) gm_QueryEntities)(s->home, 2, 0, 0x1dc, 6);
		if (w != 0) {
			count = 0;
			for (i = 0; i < 16; i++) {
				if (((Variant*) gm_TownTable)[kind].sell[i] != 0) {
					count++;
				}
			}
			cm_BeginPacketFieldDelta((char*) w, w->id);
			cm_AppendPacketFieldDelta(1, 1, (char*) w - cm_PacketDeltaBase + 0x1c, &count);
			count = 4;
			cm_AppendPacketFieldDelta(4, 1, (char*) w - cm_PacketDeltaBase + 0xe, &count);
			cm_RequestChangeAttribute();
			p = ((Variant*) gm_TownTable)[kind].sell;
			for (i = 16; i != 0; i--) {
				if (*p != 0) {
					cm_SendSellObjekt(w->id, -1, *p, 1, (*(char*) &gm_ActiveTownIndex), 0);
					cm_SendSellObjekt(-1, w->id, *p, 1, (*(char*) &gm_ActiveTownIndex), 0);
				}
				p++;
			}
		}
		s = gm_FindNextFilteredEntity();
	} while (s != 0);
}

/* ADDRESS: GOLDTL 0x00512b40 */
/* ADDRESS: GOLDDETL 0x004fd6e0 */
/* ADDRESS: GOLDDE 0x0050f570 */
void init_Betrieb(unsigned char* building)
{
	char* geb;
	init_Betrieb_Item* item;
	OBJECT_INSTANCE* obj;
	OBJECT_INSTANCE* ent;
	int category;
	int total;
	int limit;
	int i;
	int qty;

	category = gm_GetBuildingTypeCategory(*building);
	geb = g_entity_type_table + *building * 0x24d;
	if (category != 1 && category != 4) {
		return;
	}
	ent = gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, 0xff);
	if (ent == 0) {
		return;
	}
	obj = ((OBJECT_INSTANCE * (*)(int, int, int, ...)) gm_QueryEntities)(ent->children, 1, 5);
	while (obj != 0) {
		if (((init_Betrieb_Item*) g_item_def_table)[obj->type.u16].type != '%') {
			break;
		}
		obj = gm_NextEntityQueryMatch();
	}
	if (obj == 0) {
		return;
	}
	item = &((init_Betrieb_Item*) g_item_def_table)[obj->type.u16];
	total = 0;
	for (i = 0; i < 4; i++) {
		if (item->child[i] == 0) {
			break;
		}
		if (item->child[i] != 0xffff) {
			total += (int) (eval_ObjektPreis2Credits(item->child[i], 100) * item->weight[i]);
		}
	}
	if (total != 0) {
		if (*geb == 0x15) {
			limit = (24000.0f / total);
		}
		else {
			limit = 16000 / total;
		}
		if (limit <= 1) {
			limit = 1;
		}
		obj = gm_QueryEntities(*(int*) (building + 0x5d), 1, 4, 5);
		if (obj == 0) {
			return;
		}
		i = 0;
		do {
			if (item->child[i] == 0) {
				return;
			}
			if (item->child[i] != 0xffff) {
				qty = item->weight[i];
				if (qty * limit < gm_GetStorageSlotCapacity((char*) obj, item->child[i])) {
					limit = qty * limit;
				}
				else {
					limit = gm_GetStorageSlotCapacity((char*) obj, item->child[i]);
				}
				cm_SendSellObjekt(obj->entity_id.s32, -1, item->child[i], limit, gm_ActiveTownIndex, 0);
			}
			i++;
		} while (i < 4);
	}
	else {
		ReportMessage("init_Betrieb(): costs are zero");
	}
}

/* ADDRESS: GOLDDETL 0x004fd8c0 */
/* ADDRESS: GOLDDE 0x0050f750 */
void init_SetupBetriebWorkers(Player* p)
{
	BUILDING_PROTOTYPE* o;
	int h;
	Handle* q;
	Site* s;

	gm_GetBuildingTypeCategory(p->office);
	o = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->office];
	if (o->category == 9) {
		cm_SendSellObjekt(p->id, -1, 0x136, 1, (*(char*) &gm_ActiveTownIndex), 0);
		cm_RequestMoveCredits(
			((ENTITY_RECORD*) gm_EntitySlotTable)[p->slot].entity_id,
			-1,
			(*(char*) &gm_ActiveTownIndex),
			gm_ConvertUnitsToAmount(0x1f4, (*(char*) &gm_ActiveTownIndex))
		);
	}
	else if (o->category != 4 && o->category != 0x10 && o->category != 0x13) {
		cm_SendSellObjekt(p->id, -1, 0x134, 1, (*(char*) &gm_ActiveTownIndex), 0);
	}
	if (o->category != 9) {
		if (o->category == 4 || o->category == 0x10 || o->category == 0x13 || o->category == 0x1d) {
			if (o->category == 0x1d) {
				h = gv_AssignGraveyardField(p);
			}
			else {
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[p->slot].entity_state != 6 &&
					((ENTITY_RECORD*) gm_EntitySlotTable)[p->slot].entity_state != 7) {
					cm_RequestAssignWorker(p, 0, o->role_230, 0);
				}
				h = cm_RequestAssignWorker(p, 0, o->role_230, 0);
			}
		}
		else {
			h = cm_RequestAssignWorker(p, 0, o->role_230, 0);
		}
		while (cm_GetCommandStatus(h) == 0) {
			cm_StepCommandQueue();
		}
		q = cm_GetCommandResult(h);
		if (gm_CheckEntityType(p) == 0) {
			s = gm_FindBuildingPrimarySlot(p);
			if (s != 0) {
				cm_RequestChrMoveToUniverse(q->id, p->id, s->id, "dummy_EINGANG");
			}
		}
		else {
			cm_RequestChrMoveToUniverse(q->id, p->id, -1, "dummy_EINGANG");
		}
	}
	init_Betrieb(p);
}

/* ADDRESS: GOLDTL 0x00512ee0 */
/* ADDRESS: GOLDDETL 0x004fda80 */
/* ADDRESS: GOLDDE 0x0050f910 */
void gm_InitStartingEntitiesAndRelations(void)
{
	int i;
	int gesamt = 0;
	char kategorie_modus[34] = {0, 0, 3, 0, 1, 1, 0, 1, 1, 1, 0, 2, 2, 2, 1, 0, 2,
								1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 3, 3, 1, 0, 1, 1, 0};
	char* entity_zeiger;
	char* favor_zeiger;
	Player_gm_InitStartingEntitiesAndRelations* player_building;
	BUILDING_PROTOTYPE* building_prototype;
	int j;
	int k;
	int h;
	int q;
	int res;
	int done;
	int outer;
	int building_instance_offset;
	int worker_kind;
	unsigned int building_kind;
	unsigned short resident_slot;
	{
		int building_counts_by_category[34];
		int initial_entity_records[8];
		int debug_created_worker_records[16];
		char path[16];
		char building_lot_prefix[96];
		int scene_object_candidates[128];
		float building_rotation[3];

		memset(building_counts_by_category, 0, sizeof(building_counts_by_category));
		memset(initial_entity_records, 0, sizeof(initial_entity_records));
		memset(debug_created_worker_records, 0, sizeof(debug_created_worker_records));
		entity_zeiger = gm_EntitySlotTable + 2;
		do {
			if (gesamt >= 8) {
				break;
			}
			if (*(unsigned short*) (entity_zeiger - 2) != 0xffff &&
				(*entity_zeiger == 6 || *entity_zeiger == 7 || *entity_zeiger == 5)) {
				initial_entity_records[gesamt] = (int) (entity_zeiger - 2);
				gesamt++;
			}
			entity_zeiger += sizeof(ENTITY_RECORD);
		} while ((int) entity_zeiger < ENTITY_SLOTS_END_ID);
		for (i = 0; i < gesamt; i++) {
			entity_zeiger = (char*) initial_entity_records[i];
			if (entity_zeiger == 0) {
				continue;
			}
			if (!(*(unsigned char*) (entity_zeiger + 2) == 6 || *(unsigned char*) (entity_zeiger + 2) == 7 ||
				  *(unsigned char*) (entity_zeiger + 2) == 5)) {
				continue;
			}
			done = 0;
			building_instance_offset = 0;
			do {
				if (done) {
					break;
				}
				player_building =
					(Player_gm_InitStartingEntitiesAndRelations*) (lpGebaeudeINST + building_instance_offset);
				if (player_building->office != 0 && player_building->slot == 0xffff) {
					building_prototype = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[player_building->office];
					for (j = 0; j < 6; j++) {
						if (building_prototype->worker_kind[j] != 0 &&
							building_prototype->worker_kind[j] == *(unsigned char*) (entity_zeiger + 0x164)) {
							done = cm_SendSetGebBesitzer(
								player_building->id,
								*(int*) (entity_zeiger + 4),
								*(int*) (entity_zeiger + 4)
							);
							while (cm_GetCommandStatus(done) == 0) {
								cm_StepCommandQueue();
							}
							init_SetupBetriebWorkers((unsigned char*) player_building);
							done = 1;
							building_counts_by_category[building_prototype->category]++;
							break;
						}
					}
				}
				building_instance_offset += 0xa9;
			} while (building_instance_offset < 0xa900);
			if (!done) {
				building_kind = gm_JobToBuildingType(*(unsigned char*) (entity_zeiger + 0x164));
				if (lc_GetBauplatzPrefix(building_kind, building_lot_prefix) &&
					(res = d3_CollectUnusedSceneObjects(building_lot_prefix, (char**) scene_object_candidates)) != 0) {
					j = 0;
					while (j < res) {
						if (scene_object_candidates[j]) {
							break;
						}
						j++;
					}
					d3_TransformPoint(
						(char*) scene_object_candidates[j],
						(char*) (scene_object_candidates[j] + 0x4c),
						path
					);
					d3_ComputeObjectYawToTarget(building_rotation, scene_object_candidates[j]);
					h = cm_RequestCreateGeb(*(int*) (entity_zeiger + 4), building_kind, path, building_rotation);
					while (h != -1 && cm_GetCommandStatus(h) == 0) {
						cm_StepCommandQueue();
					}
					h = cm_GetCommandResult(h);
					if (h) {
						init_SetupBetriebWorkers((unsigned char*) h);
					}
				}
			}
		}

		d2_SetProgressPercent(0, 0x55);
		for (i = 0; i < gesamt; i++) {
			entity_zeiger = (char*) initial_entity_records[i];
			if (entity_zeiger == 0) {
				continue;
			}
			h = (int) gm_StartFilteredEntitySearch(1, 4, *(unsigned short*) entity_zeiger);
			if (h && gm_CheckEntityType((unsigned char*) h)) {
				h = 0;
			}
			if (*(unsigned char*) (entity_zeiger + 2) != 5 && *(unsigned char*) (entity_zeiger + 2) != 4) {
				if (h) {
					q = gm_FindNearestEligibleEntity((unsigned char*) h, 4);
					if (!q) {
						q = gm_FindNearestEligibleEntity((unsigned char*) h, 5);
						if (!q) {
							break;
						}
					}
				}
				else {
					q = (int) ((unsigned short* (*)(int, ...)) gm_StartFilteredEntitySearch)(2, 0, 4, 4, 0xffff);
					if (!q) {
						q = (int) ((unsigned short* (*)(int, ...)) gm_StartFilteredEntitySearch)(2, 0, 5, 4, 0xffff);
						if (!q) {
							break;
						}
					}
				}
			}
			else if (h) {
				q = gm_FindNearestEligibleEntity((unsigned char*) h, 5);
				if (!q) {
					q = gm_FindNearestEligibleEntity((unsigned char*) h, 4);
					if (!q) {
						break;
					}
				}
			}
			else {
				q = (int) ((unsigned short* (*)(int, ...)) gm_StartFilteredEntitySearch)(2, 0, 5, 4, 0xffff);
				if (!q) {
					q = (int) ((unsigned short* (*)(int, ...)) gm_StartFilteredEntitySearch)(2, 0, 4, 4, 0xffff);
					if (!q) {
						break;
					}
				}
			}
			cm_RequestSetWohnsitz(*(int*) (entity_zeiger + 4), *(int*) (q + 1));
			h = cm_SendSetGebBesitzer(*(int*) (q + 1), *(int*) (entity_zeiger + 4), *(int*) (entity_zeiger + 4));
			while (cm_GetCommandStatus(h) == 0) {
				cm_StepCommandQueue();
			}
		}

		d2_SetProgressPercent(0, 0x5a);
		for (k = 0xb; k <= 0xd; k++) {
			int building_value;

			entity_zeiger = (char*) ((unsigned short* (*)(int, ...)) gm_StartFilteredEntitySearch)(2, 4, 0xffff, 5, k);
			if (entity_zeiger == 0) {
				continue;
			}
			building_value = gm_CalculateGebaeudeValue((unsigned char*) entity_zeiger, 100);
			cm_BeginPacketFieldDelta(entity_zeiger, *(int*) (entity_zeiger + 1));
			((int (*)(unsigned char, unsigned char, unsigned short, char*))
				 cm_AppendPacketFieldDelta)(4, 1, 0x65, (char*) &building_value);
			building_value = building_value * 2;
			((int (*)(unsigned char, unsigned char, unsigned short, char*))
				 cm_AppendPacketFieldDelta)(4, 1, 0x69, (char*) &building_value);
			cm_RequestChangeAttribute();
			building_prototype = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity_zeiger];
			cm_SendSetGebBesitzer(
				*(int*) (entity_zeiger + 1),
				*(int*) (gm_CityEntity + 4),
				*(int*) (gm_CityEntity + 4)
			);
			cm_RequestAssignWorker(
				(int) entity_zeiger,
				1,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity_zeiger].role_230,
				building_prototype->worker_kind[0]
			);
			cm_RequestAssignWorker(
				(int) entity_zeiger,
				0,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity_zeiger].role_22f,
				0
			);
			cm_RequestAssignWorker(
				(int) entity_zeiger,
				0,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity_zeiger].role_22f,
				0
			);
			((int (*)(int, int, short, int, char, int))
				 cm_SendSellObjekt)(*(int*) (entity_zeiger + 1), -1, 0x135, 1, gm_ActiveTownIndex, 0);
			building_counts_by_category[k]++;
		}

		d2_SetProgressPercent(0, 0x5f);
		entity_zeiger = (char*) ((unsigned short* (*)(int, ...)) gm_StartFilteredEntitySearch)(2, 4, 0xffff, 5, 0x10);
		if (entity_zeiger) {
			h = cm_RequestAssignWorker(
				(int) entity_zeiger,
				2,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity_zeiger].role_230,
				0x2d
			);
			while (cm_GetCommandStatus(h) == 0) {
				cm_StepCommandQueue();
			}
			h = *(int*) (((int) cm_GetCommandResult(h)) + 4);
			cm_SendSetGebBesitzer(*(int*) (entity_zeiger + 1), h, h);
			cm_RequestAssignWorker(
				(int) entity_zeiger,
				0,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity_zeiger].role_22f,
				0
			);
			cm_RequestAssignWorker(
				(int) entity_zeiger,
				0,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity_zeiger].role_230,
				0
			);
			((int (*)(int, int, short, int, char, int))
				 cm_SendSellObjekt)(*(int*) (entity_zeiger + 1), -1, 0x135, 1, gm_ActiveTownIndex, 0);
			building_counts_by_category[0x10]++;
		}

		if (gm_DebugSetupLogFlag) {
			BUILDING_PROTOTYPE* building_prototype;

			i = 0;
			for (k = 0; k < 0x100; k++) {
				player_building = &((Player_gm_InitStartingEntitiesAndRelations*) lpGebaeudeINST)[k];
				if (player_building->office == 0 || player_building->slot != 0xffff) {
					continue;
				}
				building_prototype = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[player_building->office];
				building_kind = building_prototype->category;
				if (kategorie_modus[building_kind] != 1 || building_counts_by_category[building_kind] >= 2) {
					continue;
				}
				favor_zeiger = (char*) &building_counts_by_category[building_kind];
				worker_kind = 0;
				cm_BeginCommandSync();
				{
					int s;

					for (s = 5; s >= 0; s--) {
						if (building_prototype->worker_kind[s] != 0) {
							worker_kind = building_prototype->worker_kind[s];
							break;
						}
					}
				}
				h = cm_RequestAssignWorker(
					(int) player_building,
					2,
					((BUILDING_PROTOTYPE*) lpGebaeudePROT)[player_building->office].role_230,
					worker_kind
				);
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				q = cm_GetCommandResult(h);
				cm_SendSetGebBesitzer(player_building->id, *(int*) (q + 4), *(int*) (q + 4));
				cm_RequestMoveCredits(
					*(int*) (q + 4),
					-1,
					gm_ActiveTownIndex,
					gm_ConvertUnitsToAmount(3000, gm_ActiveTownIndex)
				);
				if (i < 0x10) {
					debug_created_worker_records[i] = q;
					i++;
				}
				if (building_prototype->category != 9 && building_prototype->category != 5) {
					if (building_prototype->category != 4 && building_prototype->category != 0x10 &&
						building_prototype->category != 0x13) {
						cm_RequestAssignWorker((int) player_building, 0, building_prototype->role_22f, 0);
					}
					else {
						cm_RequestAssignWorker((int) player_building, 0, building_prototype->role_22f, 0);
						cm_RequestAssignWorker((int) player_building, 0, building_prototype->role_230, 0);
					}
				}
				((int (*)(int, int, short, int, char, int))
					 cm_SendSellObjekt)(player_building->id, -1, 0x135, 1, gm_ActiveTownIndex, 0);
				if (building_prototype->category == 5) {
					cm_RequestMoveCredits(
						*(int*) (q + 4),
						-1,
						gm_ActiveTownIndex,
						gm_ConvertUnitsToAmount(6000, gm_ActiveTownIndex)
					);
				}
				init_Betrieb((unsigned char*) player_building);
				cm_EndCommandSync();
				(*(int*) favor_zeiger)++;
			}
			while (cm_AreQueuedCommandsDone() == 0) {
				cm_FlushCommandQueue();
				cm_PollCommandQueue();
				cm_ExecCommand();
			}
			for (outer = 0; outer < i; outer++) {
				entity_zeiger = (char*) debug_created_worker_records[outer];
				if (entity_zeiger == 0) {
					continue;
				}
				h = (int) gm_StartFilteredEntitySearch(1, 4, *(unsigned short*) entity_zeiger);
				if (h == 0 || gm_CheckEntityType((unsigned char*) h) != 0) {
					q = (int) ((unsigned short* (*)(int, ...)) gm_StartFilteredEntitySearch)(2, 0, 5, 4, 0xffff);
					if (!q) {
						q = (int) ((unsigned short* (*)(int, ...)) gm_StartFilteredEntitySearch)(2, 0, 4, 4, 0xffff);
						if (!q) {
							goto release_handles;
						}
					}
				}
				else {
					q = gm_FindNearestEligibleEntity((unsigned char*) h, 5);
					if (!q) {
						q = gm_FindNearestEligibleEntity((unsigned char*) h, 4);
						if (!q) {
							goto release_handles;
						}
					}
				}
				cm_RequestSetWohnsitz(*(int*) (entity_zeiger + 4), *(int*) (q + 1));
				h = cm_SendSetGebBesitzer(*(int*) (q + 1), *(int*) (entity_zeiger + 4), *(int*) (entity_zeiger + 4));
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
			}
			goto handles_done;
		release_handles:
			for (; outer < i; outer++) {
				entity_zeiger = (char*) debug_created_worker_records[outer];
				if (entity_zeiger) {
					cm_RequestMoveCredits(
						*(int*) (entity_zeiger + 4),
						-1,
						gm_ActiveTownIndex,
						gm_GetTypeProductValue(4)
					);
				}
			}
		handles_done:;
		}
	}
	{
		Gebaeude* gebaeude;
		int n;

		cm_BeginCommandSync();
		for (gesamt = 0; gesamt < 0xa900; gesamt += 0xa9) {
			player_building = (Player_gm_InitStartingEntitiesAndRelations*) (lpGebaeudeINST + gesamt);
			building_prototype = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[player_building->office];
			resident_slot = player_building->slot;
			if (resident_slot != 0xffff) {
				if (kategorie_modus[building_prototype->category] == 2 ||
					kategorie_modus[building_prototype->category] == 1) {
					if (((ENTITY_RECORD*) gm_EntitySlotTable)[resident_slot].entity_state == 5 ||
						((ENTITY_RECORD*) gm_EntitySlotTable)[resident_slot].entity_state == 4) {
						if (gm_DebugSetupLogFlag) {
							if (building_prototype->category != 9 && building_prototype->category != 5) {
								if (building_prototype->category != 4 && building_prototype->category != 0x10 &&
									building_prototype->category != 0x13) {
									cm_RequestAssignWorker((int) player_building, 0, building_prototype->role_22f, 0);
								}
								else {
									cm_RequestAssignWorker((int) player_building, 0, building_prototype->role_22f, 0);
									cm_RequestAssignWorker((int) player_building, 0, building_prototype->role_230, 0);
								}
							}
							cm_RequestAssignWorker(
								(int) player_building,
								1,
								((BUILDING_PROTOTYPE*) lpGebaeudePROT)[player_building->office].role_230,
								((BUILDING_PROTOTYPE*) lpGebaeudePROT)[player_building->office].worker_kind[0]
							);
							((int (*)(int, int, short, int, char, int))
								 cm_SendSellObjekt)(player_building->id, -1, 0x135, 1, gm_ActiveTownIndex, 0);
							init_Betrieb((unsigned char*) player_building);
						}
						continue;
					}
				}
			}
			if (kategorie_modus[building_prototype->category] == 0 && resident_slot == 0xffff) {
				cm_SendSetGebBesitzer(player_building->id, *(int*) (gm_CityEntity + 4), *(int*) (gm_CityEntity + 4));
			}
		}
		cm_EndCommandSync();
		while (cm_AreQueuedCommandsDone() == 0) {
			cm_FlushCommandQueue();
			cm_PollCommandQueue();
			cm_ExecCommand();
		}
		((void (*)(int)) amt_InitOfficeHolders)(0);
		gm_UpdateEconomyStats();
		gebaeude = (Gebaeude*) ((unsigned short* (*)(int, ...)) gm_StartFilteredEntitySearch)(1, 6);
		while (gebaeude) {
			if (gebaeude->unk_25 == 0xffff && gebaeude->office != 'E' && gebaeude->office != 'D' &&
				gebaeude->office != 'F') {
				char msg[0xf8];

				msg[4] = 0x1b;
				*(int*) (msg + 8) = *(int*) (gm_CityEntity + 4);
				*(int*) (msg + 0xc) = -1;
				msg[0x36] = 2;
				*(int*) (msg + 0x58) = gebaeude->id.s32;
				*(int*) (msg + 0x5c) = gm_CalculateGebaeudeValue((unsigned char*) gebaeude, gebaeude->condition.c);
				cm_SendSetGebBesitzer(gebaeude->id.s32, *(int*) (gm_CityEntity + 4), *(int*) (gm_CityEntity + 4));
				cm_SendCopyEntityData((int) msg);
			}
			gebaeude = (Gebaeude*) gm_FindNextFilteredEntity();
		}
		if (gm_SelectedMissionIndex == 5) {
			char msg[0xf8];

			k = 0;
			entity_zeiger = gm_EntitySlotTable + 2;
			do {
				if (*entity_zeiger == 6) {
					break;
				}
				entity_zeiger += sizeof(ENTITY_RECORD);
				k++;
			} while ((int) entity_zeiger < ENTITY_SLOTS_END_ID);
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x4c;
			*(int*) (msg + 8) = *(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[k].entity_id);
			*(int*) (msg + 0xc) = *(int*) (msg + 8);
			*(int*) (msg + 0x10) = 0;
			*(int*) (msg + 0x14) = 0;
			*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
			msg[0x36] = 1;
			cm_SendCopyEntityData((int) msg);
		}
		he_EnsureAction0x6d();
		he_EnsureAction0x6b();
		he_EnsureAction0x7a();
		he_EnsureCityBuilding0x2bActions();
		for (i = 0; i < 0x2ff; i++) {
			entity_zeiger = gm_EntitySlotTable + i * sizeof(ENTITY_RECORD) + 2;
			if (*entity_zeiger == 6 || *entity_zeiger == 7 || *entity_zeiger == 5 || *entity_zeiger == 3 ||
				*entity_zeiger == 4 || *entity_zeiger == 2) {
				gesamt = 0;
				for (j = i + 1; j < 0x300; j++) {
					favor_zeiger = gm_EntitySlotTable + j * sizeof(ENTITY_RECORD) + 2;
					{
						if (*favor_zeiger == 6 || *favor_zeiger == 7 || *favor_zeiger == 5 || *favor_zeiger == 3 ||
							*favor_zeiger == 4 || *favor_zeiger == 2) {
							cm_RequestCopyEntityData(
								*(int*) (entity_zeiger + 2),
								*(int*) (favor_zeiger + 2),
								(((int (*)(int)) gm_RandomMod)(0x40) & 0xffff) - 0x20,
								0
							);
							res = cm_RequestCopyEntityData(
								*(int*) (favor_zeiger + 2),
								*(int*) (entity_zeiger + 2),
								(((int (*)(int)) gm_RandomMod)(0x40) & 0xffff) - 0x20,
								0
							);
							gesamt += 2;
							while (res != -1 && gesamt % 10 == 0 && cm_GetCommandStatus(res) == 0) {
								cm_StepCommandQueue();
							}
						}
					}
				}
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x004fe8a0 */
/* ADDRESS: GOLDDE 0x00510730 */
int d3_CollectMatchingSceneObjects(char* name, int* list)
{
	if (strstr(name, (char*) list + 0x804)) {
		list[list[0] + 1] = (int) name;
		list[0]++;
	}
	return list[0] < 0x200;
}

/* ADDRESS: GOLDTL 0x00513d40 */
/* ADDRESS: GOLDDETL 0x004fe8e0 */
/* ADDRESS: GOLDDE 0x00510770 */
void d3_PlaceBuildingProxyBoxes(char* name)
{
	char* c;
	char* next;
	char* e;
	char* oo;
	char* o;
	BoxVtx* v;
	int i;
	int j;
	Query q;
	float m[16];

	memset(&q, 0, sizeof(q));
	strcpy(q.path, name);
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x1c0, d3_CollectMatchingSceneObjects, &q);
	if (q.count == 0) {
		return;
	}
	o = q.list[0];
	if (strnicmp(name, "bk_", 3) == 0 || strnicmp(name, "!bk_", 4) == 0) {
		for (i = 0; i < g_aux_entity_count; i++) {
			if (strcmpi(name, g_aux_entity_buffer[i].name) == 0) {
				break;
			}
		}
		if (i >= g_aux_entity_count) {
#if defined(REBREW_GOLD)
			d3_SetIdentityMatrix4x4(m);
			v = (*(BoxFn*) (*(char**) (*(char**) (o + 0x1cc) + 0x10) + 0x1f4))(o, *(char**) (o + 0x1cc), m);
#else
			m[1] = m[2] = m[3] = m[4] = m[6] = m[7] = m[8] = m[9] = m[11] = m[12] = m[13] = m[14] = 0.0f;
			m[0] = m[5] = m[10] = m[15] = 1.0f;
			v = (*(BoxFn*) (*(char**) (*(char**) (o + 0x1cc) + 0x318) + 0x1f0))(o, *(char**) (o + 0x1cc), m);
#endif
			g_aux_entity_buffer = realloc(g_aux_entity_buffer, (1 + g_aux_entity_count) * sizeof(BK_BOX));
			strcpy(g_aux_entity_buffer[g_aux_entity_count].name, name);
			g_aux_entity_buffer[g_aux_entity_count].lo[0] = v->p[0];
			g_aux_entity_buffer[g_aux_entity_count].lo[1] = v->p[1];
			g_aux_entity_buffer[g_aux_entity_count].lo[2] = v->p[2];
			g_aux_entity_buffer[g_aux_entity_count].hi[0] = v->p[0];
			g_aux_entity_buffer[g_aux_entity_count].hi[1] = v->p[1];
			g_aux_entity_buffer[g_aux_entity_count].hi[2] = v->p[2];
			for (i = 1; i < 8; i++) {
				g_aux_entity_buffer[g_aux_entity_count].lo[0] =
					(double) v[i].p[0] < (double) g_aux_entity_buffer[g_aux_entity_count].lo[0]
						? v[i].p[0]
						: g_aux_entity_buffer[g_aux_entity_count].lo[0];
				g_aux_entity_buffer[g_aux_entity_count].lo[1] =
					(double) v[i].p[1] < (double) g_aux_entity_buffer[g_aux_entity_count].lo[1]
						? v[i].p[1]
						: g_aux_entity_buffer[g_aux_entity_count].lo[1];
				g_aux_entity_buffer[g_aux_entity_count].lo[2] =
					(double) v[i].p[2] < (double) g_aux_entity_buffer[g_aux_entity_count].lo[2]
						? v[i].p[2]
						: g_aux_entity_buffer[g_aux_entity_count].lo[2];
				g_aux_entity_buffer[g_aux_entity_count].hi[0] =
					(double) v[i].p[0] > (double) g_aux_entity_buffer[g_aux_entity_count].hi[0]
						? v[i].p[0]
						: g_aux_entity_buffer[g_aux_entity_count].hi[0];
				g_aux_entity_buffer[g_aux_entity_count].hi[1] =
					(double) v[i].p[1] > (double) g_aux_entity_buffer[g_aux_entity_count].hi[1]
						? v[i].p[1]
						: g_aux_entity_buffer[g_aux_entity_count].hi[1];
				g_aux_entity_buffer[g_aux_entity_count].hi[2] =
					(double) v[i].p[2] > (double) g_aux_entity_buffer[g_aux_entity_count].hi[2]
						? (*(2 + v[i].p))
						: (*(2 + g_aux_entity_buffer[g_aux_entity_count].hi));
			}
			g_aux_entity_count++;
		}
	}
	for (j = 0; j < q.count; j++) {
		oo = q.list[j];
		e = d3_SpawnObject(2, name);
		d3_RegisterSceneObject(e);
		d3_ReparentObject((struct Ent*) e, *(struct Ent**) (oo + D3_OBJ_PARENT_OFF));
		d3_SetNodePosition(e, (float*) (oo + 0x4c));
		d3_SetObjectRotation(e, (float*) (oo + 0x84));
		c = *(char**) (oo + D3_OBJ_CHILD_OFF);
		while (c != 0) {
			next = *(char**) (c + D3_OBJ_NEXT_OFF);
			d3_ReparentObject((struct Ent*) c, (struct Ent*) e);
			c = next;
		}
		d3_DestroyObject((D3_OBJECT*) oo);
	}
}

#if defined(REBREW_GOLD)
/* Gold 0x449690 saves the sibling at +0x1f0. TL uses +0x1f4. */
#define d3_FindSceneObject(root, flags, ptr, name)                                                                     \
	d3_FindSceneObject((char*) (root), (flags), (char*) (ptr), (char*) (name))
#endif
#if !defined(REBREW_GOLD)
#define d3sm_CreateMap ((int (*)(Device*, int, int)) d3sm_CreateMap)
#endif
/* ADDRESS: GOLDDETL 0x004fecc0 */
/* ADDRESS: GOLDDE 0x00510ad0 */
int gm_LoadCityMap(char* map)
{
	void* folder;
	int h;
	int i;
	void* s;

	gm_NextEntityId = 1;
	gm_LoadCityIniData(map, 0);
	d3_SelectSceneContext(0, 0);
	if (d3_LoadCityScene(map) == 0) {
		return 1;
	}
	srv_InitBuildingTypeTable();
	cm_InitCrimeRecords();
#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLDDE)
	/* The German build removes no language folder from the city scene. */
	if (main_GetLanguage() != 0) {
		folder = d3_FindSceneObject(0, 0x100, 0, "ordner_CITIES_GER");
	}
	else {
		folder = d3_FindSceneObject(0, 0x100, 0, "ordner_CITIES_INT");
	}
	if (folder != 0) {
		d3_DestroyObject((folder));
	}
#endif
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x140, gm_BindBuildingSceneObjects);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x40, d3_ResolveSceneObjectProtoId);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x20, d3_InheritSceneNodeData);
	d3_PlaceBuildingProxyBoxes("bk_BRUNNEN");
	d3_PlaceBuildingProxyBoxes("bk_GEFAENGNIS");
	d3_PlaceBuildingProxyBoxes("bk_HANDWERK");
	d3_PlaceBuildingProxyBoxes("bk_KIRCHE_KL");
	d3_PlaceBuildingProxyBoxes("bk_KIRCHE_MT");
	d3_PlaceBuildingProxyBoxes("bk_KIRCHE_GR");
	d3_PlaceBuildingProxyBoxes("bk_RATHAUS");
	d3_PlaceBuildingProxyBoxes("bk_STADTWACHE");
	d3_PlaceBuildingProxyBoxes("bk_WIRTSHAUS_KL");
	d3_PlaceBuildingProxyBoxes("bk_WIRTSHAUS_GR");
	d3_PlaceBuildingProxyBoxes("bk_WOHNSITZ_KL");
	d3_PlaceBuildingProxyBoxes("bk_WOHNSITZ_GR");
	d3_PlaceBuildingProxyBoxes("bk_ZUNFTHAUS");
	d3_PlaceBuildingProxyBoxes("bk_RAUBRITTERFESTE");
	d3_PlaceBuildingProxyBoxes("bk_DOMIZIL");
	d3_PlaceBuildingProxyBoxes("bk_STATUEN");
	cm_BeginCommandSync();
	cm_RequestAllocRaum(0x44, -1, 0, 0);
	cm_RequestAllocRaum(0x45, -1, 0, 0);
	h = cm_RequestAllocSpieler(0xa, -1, -1, 0x12, -1, 0, 0, 1);
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		cm_ExecCommand();
	}
	cm_BeginCommandSync();
	(*(Figure_gm_LoadCityMap**) &gm_CityEntity) = cm_GetCommandResult(h);
	strcpy((*(Figure_gm_LoadCityMap**) &gm_CityEntity)->name, "STADT");
	cm_RequestMoveCredits(
		(*(Figure_gm_LoadCityMap**) &gm_CityEntity)->id,
		-1,
		(*(char*) &gm_ActiveTownIndex),
		200000000
	);
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		cm_ExecCommand();
	}
	cm_EndCommandSync();
	for (i = 1; i < 4; i++) {
		if (((Variant_gm_LoadCityMap*) gm_TownTable)[i].used != 0) {
			cm_RequestMoveCredits((*(Figure_gm_LoadCityMap**) &gm_CityEntity)->id, -1, i, 200000000);
		}
	}
	gm_InitChurchAndGuildStocks();
	cm_BeginCommandSync();
	gm_InitializeShopInventory();
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_StepCommandQueue();
	}
	for (s = gm_StartFilteredEntitySearch(1, 5, 0x1c); s != 0; s = gm_FindNextFilteredEntity()) {
		gm_AssignBuildingOwner(
			s,
			(*(Figure_gm_LoadCityMap**) &gm_CityEntity)->slot,
			(*(Figure_gm_LoadCityMap**) &gm_CityEntity)->slot
		);
	}
	gm_UpdateAllTownSeasonPrices();
	for (i = 0; i < 4; i++) {
		if (((Variant_gm_LoadCityMap*) gm_TownTable)[i].name[0] == 0) {
			break;
		}
		gm_InitTownGoodsTable(i);
	}
	cm_BeginCommandSync();
	gm_UpdateMarketStockSlots((unsigned char) (*(char*) &gm_ActiveTownIndex));
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_StepCommandQueue();
	}
	d3_SelectSceneContext(1, 0);
	d3_SelectSceneContext(0, 0);
	if (((Device*) d3_CurrentFloor)->kind == 0x80) {
		((Scene*) d3_ActiveScene)->view = d3sm_CreateMap(((Device*) d3_CurrentFloor), 0x100, 2);
		return 0;
	}
	if (((Device*) d3_CurrentFloor)->kind == 0x40) {
		((Scene*) d3_ActiveScene)->view = d3sm_CreateMap(((Device*) d3_CurrentFloor), 0x80, 2);
	}
	else {
		((Scene*) d3_ActiveScene)->view = d3sm_CreateMap(((Device*) d3_CurrentFloor), 0x100, 2);
	}
	return 0;
}
#if !defined(REBREW_GOLD)
#undef d3sm_CreateMap
#endif
#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int d2_RunCreatePlayerWizard(char* p, char* s)
{
	strcpy(d2_PlayerFirstName, p + 0x30);
	strcpy(d2_PlayerFamilyName, s);
	strcpy(d2_SelectedPlayerName, "Eurer Stadt");
	d2_RunChoosePlayerDialog(0xc6, 1);
	d2_ShowChooseProfessionDialog(0xc6);
	strcpy(p + 0x30, d2_PlayerFirstName);
	strcpy(s, d2_PlayerFamilyName);
	*(short*) (p + 0xa) = 0x12;
	*(int*) (p + 0x54) = d2_PlayerCoatOfArms;
	p[9] = d2_PlayerGender;
	p[0xc] = d2_PlayerFaith;
	p[0x164] = d2_PlayerProfession;
	return 1;
}

#endif
/* ADDRESS: GOLD 0x00510e50 */
/* ADDRESS: GOLDTL 0x00514570 */
/* ADDRESS: GOLDDETL 0x004ff010 */
/* ADDRESS: GOLDDE 0x00510e20 */
void d2_ShowNetworkLoadStatus(unsigned int message)
{
	d2_SetForm(*&d2_LoadingScreenFormId, 2);
	io_AppendText((char*) ((int) &str_dollar_C));
	io_AppendText((char*) (message));
	d2_RenderAndPresentFrame();
}

/* ADDRESS: GOLD 0x00510e80 */
/* ADDRESS: GOLDTL 0x005145a0 */
/* ADDRESS: GOLDDETL 0x004ff040 */
/* ADDRESS: GOLDDE 0x00510e50 */
int ls_StartNetworkGame(char* path)
{
	char text[512];
	char file[260];
	int msg[31];
	int is_host;
	int session;
	int player_entity_record;
	int mission_seed;
	int previous_scene_context_index;
	int town_index;
	char* p;

	sprintf(text, txt_TextEntries[7352], *&gm_PlayerCount);
	d2_ShowNetworkLoadStatus((unsigned int) text);
	*&nt_NetSyncFlags = 0;
	do {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	} while (*&nt_NetSyncFlags == 0);
	if (*&nt_NetSyncFlags & 1) {
		if (*path == 0) {
			sprintf(path, "%s/AUGSBURG.NET", main_CitiesDataPath);
		}
		d2_ShowNetworkLoadStatus((unsigned int) txt_TextEntries[7348]);
		if (ls_SendGame(path) == 0) {
			return 1;
		}
	}
	is_host = *&nt_NetSyncFlags & 1;
	d2_ShowNetworkLoadStatus((unsigned int) txt_TextEntries[7349]);
	if (ls_WaitAndLoadNetSave() == 0) {
		return 2;
	}
	GetModuleFileNameA(*(void**) main_AppInstance, file, 0x104);
	p = strrchr(file, '\\');
	*(int*) p = *(int*) "\\game.INI";
	*(int*) (p + 4) = *(int*) ((char*) "\\game.INI" + 4);
	*(short*) (p + 8) = *(short*) ((char*) "\\game.INI" + 8);
	previous_scene_context_index = d3_CurrentContextIndex;
	d2_SuppressOverlay = 0;
	session = d3_FindFreeSceneContext();
	d3_SelectSceneContext(session, 0);
	((int (*)(char*, int, int)) d3_LoadScene)("scenes/*network.ed3", 0, 0);
	d2_SetFormVisibility(d2_LoadingScreenFormId, 0);
	d2_SuppressOverlay = 1;
	d3_ClearSceneState();
	d3_SelectSceneContext(previous_scene_context_index, 0);
	d2_SetFormVisibility(d2_LoadingScreenFormId, 1);
	WritePrivateProfileStringA("Network", "Name", d2_MenuPlayerSetup + 0x0a, file);
	WritePrivateProfileStringA("Network", "Familienname", d2_MenuPlayerSetup + 0x2a, file);
	d2_ClearSurface(*&d2_ScreenSurface);
	d2_SetBackdropResource(((unsigned short) ((int (*)(unsigned short)) gm_RandomMod)(2) != 1) ? 0x791 : 0x78e);
	d2_RenderAndPresentFrame();
	if (*&nt_NetSyncFlags & 1) {
		msg[0] = *&gm_PlayerCount;
		cm_RequestSysMessage(6, (char*) msg);
	}
	session = cm_SendAllocClientSpieler(
		0xffff,
		0xffff,
		*(unsigned char*) (d2_MenuPlayerSetup + 2),
		*(unsigned char*) (d2_MenuPlayerSetup + 3),
		*(int*) (d2_MenuPlayerSetup + 4) + 0x59a,
		*(unsigned char*) (d2_MenuPlayerSetup + 8),
		*(unsigned char*) (d2_MenuPlayerSetup + 9),
		d2_MenuPlayerSetup + 0x0a,
		d2_MenuPlayerSetup + 0x2a
	);
	while (session == -1) {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
		session = cm_SendAllocClientSpieler(
			0xffff,
			0xffff,
			*(unsigned char*) (d2_MenuPlayerSetup + 2),
			*(unsigned char*) (d2_MenuPlayerSetup + 3),
			*(int*) (d2_MenuPlayerSetup + 4) + 0x59a,
			*(unsigned char*) (d2_MenuPlayerSetup + 8),
			*(unsigned char*) (d2_MenuPlayerSetup + 9),
			d2_MenuPlayerSetup + 0x0a,
			d2_MenuPlayerSetup + 0x2a
		);
	}
	while (cm_GetCommandStatus(session) == 0) {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	}
	player_entity_record = cm_GetCommandResult(session);
	if (*&nt_NetSyncFlags & 1) {
		*(unsigned char*) &gm_SelectedMissionIndex = 0xff;
		msg[0] = -1;
		mission_seed = timeGetTime();
		gm_RandomSeed = mission_seed;
		msg[1] = mission_seed;
		cm_RequestSysMessage(9, (char*) msg);
	}
	while (*(unsigned char*) &gm_SelectedMissionIndex == 0xfe) {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	}
	if (*(unsigned char*) &gm_SelectedMissionIndex != 0xff) {
		if (*(unsigned char*) &gm_SelectedMissionIndex != 5) {
			gm_RandomSeed = timeGetTime();
		}
		gm_AllocRandomMissionJob(*(int*) (player_entity_record + 4), *&gm_SelectedMissionIndex, 1);
	}
	if (main_PostInitMenuFlag != 0) {
		cm_RequestMoveCredits(
			*(int*) (player_entity_record + 4),
			-1,
			*&gm_ActiveTownIndex,
			gm_ConvertUnitsToAmount(500000, *&gm_ActiveTownIndex)
		);
	}
	else {
		cm_RequestMoveCredits(
			*(int*) (player_entity_record + 4),
			-1,
			*&gm_ActiveTownIndex,
			gm_ConvertUnitsToAmount(2000, *&gm_ActiveTownIndex)
		);
	}
	while ((*&nt_NetSyncFlags & 4) == 0) {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	}
	if (is_host != 0) {
		d2_ShowNetworkLoadStatus((unsigned int) txt_TextEntries[7350]);
		gm_InitCityAndTradeState(*&gm_ActiveTownIndex);
	}
	sv_WaitForNetworkSync(0x24087);
	d2_ShowNetworkLoadStatus((unsigned int) txt_TextEntries[7351]);
	init_LocalData();
	sv_WaitForNetworkSync(0x24087);
	if (is_host != 0) {
		gm_RestockTownMarket(*&gm_ActiveTownIndex);
		town_index = 0;
		p = (char*) &gm_TownTable;
		do {
			if (*p == 0) {
				break;
			}
			gm_UpdateMarketStockSlots(town_index);
			cm_SendRandomMarktSlotDelta(town_index);
			p += 0x2f4;
			town_index++;
		} while ((int) p < (int) (gm_TownTable + 0xbd0));
		cm_SetGameSpeedSetting(2);
	}
	d2_SuppressOverlay = 0;
	if (*&gm_SelectedMissionIndex > -1 && *&gm_SelectedMissionIndex <= 5) {
		previous_scene_context_index = d3_CurrentContextIndex;
		session = d3_FindFreeSceneContext();
		d3_SelectSceneContext(session, 0);
		((int (*)(char*, int, int)) d3_LoadScene)("scenes/*network.ed3", 0, 0);
		d2_ShowMissionForEntity(*(int*) (player_entity_record + 4));
		d3_ClearSceneState();
		d3_SelectSceneContext(previous_scene_context_index, 0);
	}
	return 0;
}

/* ADDRESS: GOLD 0x00511300 */
/* ADDRESS: GOLDTL 0x00514a20 */
/* ADDRESS: GOLDDETL 0x004ff4c0 */
/* ADDRESS: GOLDDE 0x005112d0 */
int ls_LoadNetworkGame(char* name)
{
	Msg_ls_LoadNetworkGame msg;
	char save[260];
	char path[260];
	char text[512];

	sprintf(path, "gamedata/network/%s.SAV", name);
	sprintf(text, txt_TextEntries[7352], gm_PlayerCount);
	d2_ShowNetworkLoadStatus((unsigned int) text);
	nt_NetSyncFlags = 0;
	do {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	} while (nt_NetSyncFlags == 0);
	if (nt_NetSyncFlags & 1) {
		sprintf(save, "gamedata/network/%s.SRV", name);
		d2_ShowNetworkLoadStatus((unsigned int) txt_TextEntries[7348]);
		if (ls_SendGame(save) == 0) {
			return 1;
		}
		if (nt_NetSyncFlags & 1) {
			msg.who = gm_PlayerCount;
			((void (*)(int, Msg_ls_LoadNetworkGame*)) cm_RequestSysMessage)(6, &msg);
		}
	}
	while (!(nt_NetSyncFlags & 4)) {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	}
	((int (*)(char*, int)) ls_LoadSavegame)(path, 5);
	sv_WaitForNetworkSync(0x24087);
	d2_ShowNetworkLoadStatus((unsigned int) txt_TextEntries[7351]);
	init_LocalData();
	d2_SuppressOverlay = 0;
	return 0;
}

/* ADDRESS: GOLDDETL 0x004ff5f0 */
/* ADDRESS: GOLDDE 0x00511400 */
int gm_InitCityAndTradeState(int variant)
{
	int wares[8];
	int* p;
	int i;
	int j;
	int k;
	Player_gm_InitCityAndTradeState* pl;
	Unit* u;

	if (nt_ClientSocket == -1) {
		srand(timeGetTime());
	}
	((void (*)(int)) gm_InitCityOfficialsAndCitizens)(0);
	if (gm_TradeRouteInitGateFlag != 0) {
		for (i = 0; i < 768; i++) {
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 6) {
				gm_InitCivicBuildings(i);
				break;
			}
		}
	}
	k = variant;
	if (((Variant_gm_InitCityAndTradeState*) gm_TownTable)[k].count - gm_PlayerCount > 0) {
		wares[0] = 0x18;
		wares[1] = 0x27;
		wares[2] = 0x33;
		wares[3] = 0x3f;
		wares[4] = 0x45;
		wares[5] = 0x4b;
		wares[6] = 0x12;
		wares[7] = 6;
		if ((*(signed char*) &gm_ClientModeFlags) & 0x80) {
			p = wares;
			variant = sizeof(wares);
			/*
			 * The reference zero-fills with the hand-written block-fill
			 * prelude no msvc6 C spelling emits (docs/codegen-walls.md 6b).
			 */
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (p);
				int fill_len_ = (int) (variant);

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
				mov edi, p           ; edi = destination
				mov ebx, variant     ; ebx = byte count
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
			wares[0] = 0x12;
		}
		else {
			for (i = 0; i < 768; i++) {
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 6 ||
					((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 7) {
					for (j = 0; j < 8; j++) {
						if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].stat_category == wares[j]) {
							wares[j] = 0;
							break;
						}
					}
				}
			}
		}
		cm_DistributeStartingWares(
			((Variant_gm_InitCityAndTradeState*) gm_TownTable)[k].count - gm_PlayerCount,
			8,
			wares
		);
	}
	gm_InitStartingEntitiesAndRelations();
	pl = gm_GetGuildHall(1);
	if (pl != 0) {
		u = ((Unit * (*)(int, int, int, int, int) ) gm_QueryEntities)(pl->home, 2, 6, 0, 0x115);
		if (u != 0) {
			cm_RequestTransferCurrencyNoKill(u->id, -1, (*(char*) &gm_ActiveTownIndex), 0x75300);
		}
	}
	return 1;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_RegisterFackelSlot(char* nodeName)
{
	if (strstr(nodeName, "ub_FACKEL_") != 0 && d3_FackelSlotCount < 0x20) {
		d3_FackelSlots[d3_FackelSlotCount++] = nodeName;
	}
}

#endif
/* ADDRESS: GOLDTL 0x00514d30 */
/* ADDRESS: GOLDDETL 0x004ff7a0 */
/* ADDRESS: GOLD 0x005115e0 */
/* ADDRESS: GOLDDE 0x005115b0 */
char d3_CollectFackelObjects(char* name, FACKEL_LIST* list)
{
	if (strstr(name, "ub_FACKEL_") != 0) {
		list->items[list->count] = (unsigned int) name;
		list->count = list->count + 1;
	}
	return list->count < 0x20;
}

#if !defined(REBREW_GOLD)
#define d3_VisitSceneObjects ((void (*)(int, int, int, void*, struct FACKEL_OBJ_LIST*)) d3_VisitSceneObjects)
#endif
/* ADDRESS: GOLDDETL 0x004ff7f0 */
/* ADDRESS: GOLD 0x00511630 */
/* ADDRESS: GOLDDE 0x00511600 */
void d3_ReparentFackelLights(int x)
{
	struct FACKEL_OBJ_LIST l;
	char* o;
	char* next;
	int i;

	l.n = 0;
	d3_VisitSceneObjects(d3_ActiveScene, x, 0x2c0, (void*) d3_CollectFackelObjects, &l);
	for (i = 0; i < l.n; i++) {
		for (o = *(char**) (l.a[i] + OFF_LIST_NEXT); o != 0; o = next) {
			next = *(char**) (o + OFF_OBJ_NEXT);
			if (*(int*) (o + 0x218) >= 5 && strstr(o, "rLicht") != 0) {
				d3_ReparentObject((struct Ent*) o, (struct Ent*) x);
			}
		}
		d3_DestroyObject((D3_OBJECT*) (l.a[i]));
	}
}
#if !defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif

#if !defined(REBREW_GOLD)
#define d3_FreeQuadtreeNode ((void (*)(int)) d3_FreeQuadtreeNode)
#endif
/* ADDRESS: GOLDDETL 0x004ff8a0 */
/* ADDRESS: GOLD 0x005116e0 */
/* ADDRESS: GOLDDE 0x005116b0 */
void d3_RebuildSceneQuadtreeAndLighting(void)
{
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0xc0, (void (*)(void)) d3_ReparentFackelLights);
	if (d3_SceneCellTree) {
		d3_FreeQuadtreeNode(d3_SceneCellTree);
		d3_SceneCellTree = d3_BuildSceneQuadtree(0, 0x40, 8, 7);
	}
	UpdateSceneLighting(1);
}
#if !defined(REBREW_GOLD)
#undef d3_FreeQuadtreeNode
#endif

/* ADDRESS: GOLDDETL 0x004ff8f0 */
/* ADDRESS: GOLDDE 0x00511700 */
char d3_ClassifyBuildingSceneObject(char* o)
{
	unsigned char* t;

	if (strncmp(o, "gb_", 3) == 0) {
		t = 0;
		if (o[0x4b] == 2) {
			t = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(*(int*) (o + 0x48) & 0xffffff)];
		}
		if (t == 0) {
			if (strstr(o, "_TOR_") == 0) {
				o[OBJECT_BUILDING_FLAGS_OFF] =
					(o[OBJECT_BUILDING_FLAGS_OFF] & ~OBJECT_BUILDING_GATE_FLAG) | OBJECT_BUILDING_FLAG;
				return 1;
			}
		}
		else if ((((BUILDING_PROTOTYPE*) t)->category) != 0x1f) {
			o[OBJECT_BUILDING_FLAGS_OFF] =
				(o[OBJECT_BUILDING_FLAGS_OFF] & ~OBJECT_BUILDING_GATE_FLAG) | OBJECT_BUILDING_FLAG;
			return 1;
		}
		else {
			o[OBJECT_BUILDING_FLAGS_OFF] |= OBJECT_BUILDING_FLAG | OBJECT_BUILDING_GATE_FLAG;
		}
	}
	return 1;
}

#if !defined(REBREW_GOLD)
#define d3_VisitSceneObjects ((void (*)(char*, int, int, void*, void*)) d3_VisitSceneObjects)
#endif
/* ADDRESS: GOLDDETL 0x004ff980 */
/* ADDRESS: GOLDDE 0x00511790 */
void d3_RebuildWorldScene(void)
{
	char* e;
	char* o;

	for (e = ((char* (*)(int, int) ) gm_StartFilteredEntitySearch)(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		o = ((BUILDING_RECORD*) e)->scene_object.p;
		if (o != 0) {
			o[WORLD_OBJ_FLAGS_OFF] = (o[WORLD_OBJ_FLAGS_OFF] & WORLD_OBJ_FLAGS_MASK) | WORLD_OBJ_FLAGS_OR;
			gm_UpdateBuildingSmokeEffect(e);
		}
	}
	d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 0x40, (void*) d3_ClassifyBuildingSceneObject, 0);
	d3_RebuildSceneQuadtreeAndLighting();
	d3_ReleaseUnusedSceneObjects();
	d3sm_Rebuild(*(int*) (((char*) d3_ActiveScene) + 0xb0), d3_CurrentFloor);
}
#if !defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif

/* Mark eligible scene objects for the edition's quadtree update. */
/* ADDRESS: GOLDTL 0x00514f90 */
/* ADDRESS: GOLDDETL 0x004ffa00 */
/* ADDRESS: GOLDDE 0x00511810 */
void d3_MarkSceneObjectForQuadtree(char* a)
{
	int t;
	t = ((D3_OBJECT*) a)->scene_kind;
	if (t == 3 || t == 4 || t == 1 || t == 0) {
#if defined(REBREW_GOLD)
		a[0x213] |= 4;
#else
		a[0x217] |= 1;
#endif
	}
}

#if !defined(REBREW_GOLD)
#define d3_FreeQuadtreeNode ((void (*)(int)) d3_FreeQuadtreeNode)
#endif
/* ADDRESS: GOLDDETL 0x004ffa30 */
/* ADDRESS: GOLD 0x00511870 */
/* ADDRESS: GOLDTL 0x00514fc0 */
/* ADDRESS: GOLDDE 0x00511840 */
void d3_RebuildSceneQuadtree(void)
{
	if (d3_SceneCellTree) {
		d3_FreeQuadtreeNode(d3_SceneCellTree);
		d3_SceneCellTree = 0;
	}
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x40, d3_MarkSceneObjectForQuadtree);
	d3_SceneCellTree = d3_BuildSceneQuadtree(0, 0x40, 8, 7);
}
#if !defined(REBREW_GOLD)
#undef d3_FreeQuadtreeNode
#endif

/* ADDRESS: GOLDTL 0x00515010 */
/* ADDRESS: GOLDDETL 0x004ffa80 */
/* ADDRESS: GOLDDE 0x00511890 */
void init_AssignBuildingNames(void)
{
	char tmp[0x200];
	char tbl[12][0x40];
	char msg[0x200];
	unsigned char* e;
	int i;
	int j;
	int cnt;

	for (e = ((unsigned char* (*)(int, ...)) gm_StartFilteredEntitySearch)(1, 6); e; e = gm_FindNextFilteredEntity()) {
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category != 0x1c) {
			e[5] = str_empty[0];
		}
	}
	for (e = ((unsigned char* (*)(int, ...)) gm_StartFilteredEntitySearch)(1, 6); e; e = gm_FindNextFilteredEntity()) {
		char line[0x100];

		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category == 0x1c) {
			continue;
		}
		e[5] = str_empty[0];
		cnt = 0;
		for (i = 0; i < 12; i++) {
			if (*((BUILDING_NAME_ROW*) &txt_TextEntries[1166])[*e].alias[i] == 0) {
				continue;
			}
			strcpy(line, ((BUILDING_NAME_ROW*) &txt_TextEntries[1166])[*e].alias[i]);
			for (j = 0; j < 0x100; j++) {
				if (lpGebaeudeINST[j * 0xa9] != 0 && strcmp((char*) &lpGebaeudeINST[j * 0xa9] + 5, line) == 0) {
					break;
				}
			}
			if (j < 0x100) {
				continue;
			}
			if (strlen(line) < 0x20) {
				strcpy(tbl[cnt++], line);
			}
			else {
				sprintf(msg, BUILDING_NAME_FORMAT, line);
			}
		}
		if (cnt) {
			char* q;

			q = tbl[((unsigned short (*)(unsigned short)) gm_RandomMod)((unsigned char) cnt)];
			if (strlen(q) < 0x20) {
				strcpy((char*) (e + 5), q);
			}
			else {
				sprintf(tmp, BUILDING_NAME_FORMAT, q);
				ReportMessage(tmp);
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x004ffcc0 */
/* ADDRESS: GOLDDE 0x00511ad0 */
void init_LocalData(void)
{
	ENTITY_RECORD** p;
	int i;
	int n;

	d3_SelectSceneContext(0, 0);
	if ((gm_ClientModeFlags & 0x40) == 0) {
		gm_UpdateAllTownSeasonPrices();
		for (i = 0; i < 4; i++) {
			if (((Variant_init_LocalData*) gm_TownTable)[i].name[0] == 0) {
				break;
			}
			gm_InitTownGoodsTable(i);
		}
	}
	n = 2;
	for (i = 1; i < 768; i++) {
		if (n == 0) {
			break;
		}
		if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 0xc) {
			if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].side == 0) {
				(*(ENTITY_RECORD**) &gm_RichterKatholisch) =
					((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
				n--;
			}
			else if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].side == 1) {
				(*(ENTITY_RECORD**) &gm_RichterEvangelisch) =
					((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
				n--;
			}
		}
	}
	p = ((ENTITY_RECORD**) gm_DuelistEquippedItems);
	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 0xb) {
			*p++ = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
		}
	}
	if ((*(ENTITY_RECORD**) &gm_RichterKatholisch) == 0) {
		ReportMessage("init_LocalData(): gm_RichterKatholisch==NULL");
	}
	if ((*(ENTITY_RECORD**) &gm_RichterEvangelisch) == 0) {
		ReportMessage("init_LocalData(): gm_RichterEvangelisch==NULL");
	}
	if ((gm_ClientModeFlags & 0x44) == 0) {
		init_AssignBuildingNames();
	}
	gm_ResetWarehouseStock();
}

/* ADDRESS: GOLDTL 0x00515340 */
/* ADDRESS: GOLDDETL 0x004ffdb0 */
/* ADDRESS: GOLDDE 0x00511bc0 */
/* ADDRESS: GOLD 0x00511bf0 */
void gm_RestockTownMarket(int idx)
{
	char* rec;
	char* p;
	int i;
	int h;

	rec = (char*) &gm_MarketStockTable + idx * 0x2a90;
	i = 0x55;
	do {
		p = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) rec]);
		h = (int) gm_FindCityItemHolder(*(unsigned short*) rec);
		if (h != 0) {
			if (*(unsigned char*) p == 0x17 || *(unsigned char*) p == 0x25) {
				((void (*)(int, int, int, int)) cm_SendSellObjekt)(
					((OBJECT_INSTANCE*) h)->entity_id.s32,
					-1,
					*(unsigned short*) rec,
					((((double (*)(char, int)) gm_RandomFloat01)(gm_ActiveTownIndex, 0) + 0.5) * *(float*) (rec + 0x20))
				);
			}
			else {
				((void (*)(int, int, int, int)) cm_SendSellObjekt)(
					((OBJECT_INSTANCE*) h)->entity_id.s32,
					-1,
					*(unsigned short*) rec,
					((((double (*)(char, int)) gm_RandomFloat01)(gm_ActiveTownIndex, 0) + 0.2) * *(float*) (rec + 0x20))
				);
			}
		}
		rec += 0x80;
		i--;
	} while (i != 0);
}

/* ADDRESS: GOLDDETL 0x004ffe60 */
/* ADDRESS: GOLDDE 0x00511c70 */
void gm_InitStartingBuildingsAndWorkers(void)
{
	int i;
	ENTITY_RECORD* ent;
	Player_gm_InitStartingBuildingsAndWorkers* inst;

	ent = ((ENTITY_RECORD*) gm_EntitySlotTable);
	for (i = 0; i < 0x300; i++) {
		if (ent->entity_state == 6) {
			break;
		}
		ent++;
	}
	for (inst = ((Player_gm_InitStartingBuildingsAndWorkers*) lpGebaeudeINST);; inst++) {
		if (inst->office == 0) {
			continue;
		}
		if (gm_GetBuildingTypeCategory(inst->office) == 1 || gm_GetBuildingTypeCategory(inst->office) == 4 ||
			gm_GetBuildingTypeCategory(inst->office) == 2 ||
			((BUILDING_PROTOTYPE*) lpGebaeudePROT)[inst->office].category == 0x13 ||
			((BUILDING_PROTOTYPE*) lpGebaeudePROT)[inst->office].category == 4 ||
			((BUILDING_PROTOTYPE*) lpGebaeudePROT)[inst->office].category == 0x10 ||
			((BUILDING_PROTOTYPE*) lpGebaeudePROT)[inst->office].category == 5 ||
			((BUILDING_PROTOTYPE*) lpGebaeudePROT)[inst->office].category == 9) {
			if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[inst->office].category != 0xb) {
				int value = 0xfa00;

				cm_BeginPacketFieldDelta((char*) inst, inst->id);
				cm_AppendPacketFieldDelta(4, 1, (char*) inst - cm_PacketDeltaBase + 0x39, &value);
				cm_RequestChangeAttribute();
				cm_SendSetGebBesitzer(inst->id, ent->entity_id, ent->entity_id);
				cm_RequestAssignWorker(inst, 1, 0, ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[inst->office].worker_kind[0]);
				cm_SendSellObjekt(inst->id, -1, 0x135, 1, (*(char*) &gm_ActiveTownIndex), 0);
			}
		}
	}
}

/* ADDRESS: GOLDTL 0x00515540 */
/* ADDRESS: GOLDDETL 0x004fffb0 */
/* ADDRESS: GOLDDE 0x00511dc0 */
int init_EnsureObjektSceneContext(char* object)
{
	int index;

	if (((signed char*) init_SceneContextIndices)[*(unsigned short*) object] == -1) {
		if (object == sv_SelectedBuilding) {
			init_LoadObjektScene(*(unsigned short*) object);
		}
		else {
			index = d3_FindFreeSceneContext();
			if (index == -1) {
				return index;
			}
			((signed char*) init_SceneContextIndices)[*(unsigned short*) object] = index;
			((D3_UNIVERSE_VIEW*) d3_Universes)[index].verwendet = 1;
			strcpy(
				(char*) &((D3_UNIVERSE_VIEW*) d3_Universes)[index],
				g_item_def_table + *(unsigned short*) object * 0x41 + 1
			);
		}
	}
	return ((signed char*) init_SceneContextIndices)[*(unsigned short*) object];
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_Universes (*(struct s_fd7ba0(*)[1]) d3_Universes)
#endif
/* Twin of GOLDTL 0x5155e0; the GOLD slot records are 0x3e0 bytes, not 0x3dc. */
/* ADDRESS: GOLD 0x00511e90 */
/* ADDRESS: GOLDDE 0x00511e60 */
int init_AllocateGebaeudeSceneSlot(unsigned char* e)
{
	int k;
	int r;

	k = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category;
	if ((d3_BuildingCategorySceneIndices)[k] == -1) {
		if (e == d2_InteriorBuilding || *e == 0x1e) {
			init_LoadGebaeudeScene(*e);
		}
		else {
			r = d3_FindFreeSceneContext();
			if (r == -1) {
				return r;
			}
			(d3_BuildingCategorySceneIndices)[k] = r;
			d3_Universes[r].used = 1;
			strcpy((char*) &d3_Universes[r], (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e] + 1);
		}
	}
	return (d3_BuildingCategorySceneIndices)[k];
}
#if defined(REBREW_GOLD)
#undef d3_Universes
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_Universes (*(struct s_fd7ba0(*)[1]) d3_Universes)
#endif
/* ADDRESS: GOLDTL 0x005155e0 */
/* ADDRESS: GOLDDETL 0x00500050 */
int init_AllocateGebaeudeSceneSlot(unsigned char* e)
{
	int k;
	int r;

	k = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category;
	if ((d3_BuildingCategorySceneIndices)[k] == -1) {
		if (e == d2_InteriorBuilding || *e == 0x1e) {
			init_LoadGebaeudeScene(*e);
		}
		else {
			r = d3_FindFreeSceneContext();
			if (r == -1) {
				return r;
			}
			(d3_BuildingCategorySceneIndices)[k] = r;
			((D3_UNIVERSE_VIEW_init_AllocateGebaeudeSceneSlot*) d3_Universes)[r].verwendet = 1;
			strcpy(
				(char*) &((D3_UNIVERSE_VIEW_init_AllocateGebaeudeSceneSlot*) d3_Universes)[r],
				(char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e] + 1
			);
		}
	}
	return (d3_BuildingCategorySceneIndices)[k];
}
#if defined(REBREW_GOLD)
#undef d3_Universes
#endif

#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define lpGebaeudePROT (*(char**) &lpGebaeudePROT)
#endif
#if defined(REBREW_GOLD)
#define d2_InteriorBuilding (*(char**) &d2_InteriorBuilding)
#endif
#if defined(REBREW_GOLD)
#define gm_QueryEntities ((void* (*)(int, int, int, ...)) gm_QueryEntities)
#endif
#if defined(REBREW_GOLD)
#define gm_NextEntityQueryMatch ((void* (*)(void) ) gm_NextEntityQueryMatch)
#endif
#if !defined(REBREW_GOLD)
#define gm_QueryEntities ((void* (*)(int, int, int, ...)) gm_QueryEntities)
#endif
#if !defined(REBREW_GOLD)
#define gm_NextEntityQueryMatch ((void* (*)(void) ) gm_NextEntityQueryMatch)
#endif
/* ADDRESS: GOLD 0x00511f50 */
void d3_UpdateBuildingSlotVisibility(char* record)
{
	char* list;
	unsigned char* entry;
	unsigned char* proto;
	char* slot;
	unsigned short* item;
	char* table;
	unsigned int id;
	int k0;
	unsigned int id2;
	char k1;
	int idx;
	float buf[4];

	slot = 0;
	id = *(unsigned int*) (record + 0x48) & 0xffffff;
	k0 = record[0x4b];
	if (g_7f3b24 != 0) {
		list = (char*) *(int*) (g_7f3b24 + 0x14);
	}
	else {
		list = (char*) *(int*) (d3_ViewedBuildingRecord + 0x5d);
	}
	if (k0 == 1) {
		entry = (unsigned char*) (lpObjektePROT + id * 65);
		if (*entry != 2 && *entry != 0x1d && *entry != 0x21 && *entry != 6 &&
			(slot = gm_QueryEntities((int) list, 1, 0, id)) != 0) {
			*(unsigned int*) (slot + 0x18) = 0;
			table = *(char**) (record + 0x1f8);
			if (table != 0) {
				id2 = *(unsigned int*) (table + 0x48) & 0xffffff;
				k1 = table[0x4b];
				if (k1 == 1) {
					unsigned short* other;

					other = gm_QueryEntities((int) list, 1, 0, id2);
					if (other != 0) {
						d3_SetSubtreeVisible(record, 1);
						*(char**) (record + 0x200) = slot;
						*(unsigned int*) (record + 0x224) = 0;
						*(char**) (slot + 0x18) = record;
						if (gm_IsRawItem(*(unsigned short*) slot) != 0) {
							item = gm_QueryEntities((int) list, 1, 4, *entry);
							while (item != 0) {
								unsigned short itemId;
								unsigned short slotId;

								itemId = *item;
								slotId = *(unsigned short*) slot;
								if (itemId != slotId) {
									unsigned char* row;
									int best;
									int second;
									int i;

									best = -1;
									second = -1;
									row = (unsigned char*) (lpGebaeudePROT +
															*(unsigned char*) d3_ViewedBuildingRecord * 0x24d);
									for (i = 0; i < row[0x22]; i++) {
										if ((((unsigned short*) (row + 0x23))[i] & 0x7fff) != 0) {
											if (itemId == (((unsigned short*) (row + 0x23))[i] & 0x7fff)) {
												best = i;
											}
											else if (slotId == (((unsigned short*) (row + 0x23))[i] & 0x7fff)) {
												second = i;
											}
										}
									}
									if (best != -1 && best > second) {
										d3_SetSubtreeVisible(record, 0);
									}
								}
								item = gm_NextEntityQueryMatch();
							}
						}
						proto = (unsigned char*) (lpObjektePROT + *other * 65);
						if (gm_IsRawItem(*(unsigned short*) slot) != 0) {
							item = gm_QueryEntities((int) list, 1, 4, *proto);
							while (item != 0) {
								if (*item > *other) {
									d3_SetSubtreeVisible(record, 0);
								}
								item = gm_NextEntityQueryMatch();
							}
						}
					}
					else {
						d3_SetSubtreeVisible(record, 0);
						*(unsigned int*) (record + 0x200) = 0;
					}
				}
				else {
					d3_SetSubtreeVisible(record, 1);
					*(char**) (record + 0x200) = slot;
					*(unsigned int*) (record + 0x224) = 0;
					*(char**) (slot + 0x18) = record;
					if (gm_IsRawItem(*(unsigned short*) slot) != 0) {
						item = gm_QueryEntities((int) list, 1, 4, *entry);
						while (item != 0) {
							if (*item > *(unsigned short*) slot) {
								d3_SetSubtreeVisible(record, 0);
							}
							item = gm_NextEntityQueryMatch();
						}
					}
				}
			}
			else {
				unsigned short* item;

				proto = (unsigned char*) (lpObjektePROT + id * 65);
				d3_SetSubtreeVisible(record, 1);
				*(char**) (record + 0x200) = slot;
				if (*proto != 0x1d) {
					*(unsigned int*) (record + 0x224) = 0;
				}
				*(char**) (slot + 0x18) = record;
				if (gm_IsRawItem(*(unsigned short*) slot) != 0) {
					item = gm_QueryEntities((int) list, 1, 4, *proto);
					while (item != 0) {
						if (*item > *(unsigned short*) slot) {
							d3_SetSubtreeVisible(record, 0);
						}
						item = gm_NextEntityQueryMatch();
					}
				}
			}
		}
		else if (
			*entry != 0x1d && (slot = gm_QueryEntities(*(int*) (d3_ViewedBuildingRecord + 0x5d), 2, 6, 0, id)) != 0
		) {
			{
				d3_SetSubtreeVisible(record, 1);
				*(char**) (record + 0x200) = slot;
				if ((*entry == 6 || *entry == 2) && d2_InteriorBuilding != 0) {
					if (gm_GetEntityUiFlags(gm_LocalPlayerSlot, d3_ViewedBuildingRecord, slot, 0) & 0x4000) {
						*(unsigned int*) (record + 0x224) = 1;
					}
				}
				else {
					*(unsigned int*) (record + 0x224) = 0;
				}
				*(char**) (slot + 0x18) = record;
			}
		}
		else if (lpObjektePROT[id * 65] != 0x1d && lpObjektePROT[id * 65] != 0x21) {
			*(unsigned int*) (record + 0x200) = 0;
			do {
				if (*(int*) (record + 0x218) == 1) {
					break;
				}
				d3_SetSubtreeVisible(record, 0);
			} while (0);
		}
	label_5aab:
		if (slot != 0 && (*(unsigned char*) (slot + 0x13) & 0xa0) != 0) {
			if (*(int*) (record + 0x1cc) == 0) {
				d3_InflateObject(record);
			}
			if (*(int*) (record + 0x1ec) != 0) {
				float value;
				int scaled;
				void* handle;

				do {
					if (!d3_ComputeObjectBoundingSphere(record, d3_ActiveCamera, buf, &value)) {
						break;
					}
					scaled = (value * 1.5);
					handle = evt_LoadGfxScript("Effekte/upgrade2.esc");
					if (handle != 0) {
						evt_CallScriptFunction(
							handle,
							6,
							(int) buf[0],
							(int) buf[1],
							(int) buf[2],
							(int) value,
							scaled,
							record
						);
					}
				} while (0);
			}
			*(unsigned char*) (slot + 0x13) &= 0x5f;
		}
	}
	if (strncmp(record, "no_", 3) == 0) {
		idx = gm_FindObjektPrototypeByName(record + 6);
		if (idx != -1) {
			if (lpObjektePROT[idx * 65] == 2) {
				if (gm_QueryEntities(*(int*) (d3_ViewedBuildingRecord + 0x5d), 1, 0, idx) != 0) {
					d3_SetSubtreeVisible(record, 0);
				}
				else {
					d3_SetSubtreeVisible(record, 1);
				}
			}
			else {
				if (gm_QueryEntities((int) list, 1, 0, idx) != 0) {
					d3_SetSubtreeVisible(record, 0);
				}
				else {
					d3_SetSubtreeVisible(record, 1);
				}
			}
		}
	}
	else if (strncmp(record, "pfl_", 4) == 0 || strncmp(record, "vg_", 3) == 0) {
		if (*(int*) (record + 0x1cc) != 0) {
			SelectTextureSet(record, *(int*) (record + 0x1cc), d3_CurrentSeason, 1);
			return;
		}
		SelectTextureSet(record, *(int*) (record + 0x1ec) + 0xf4, d3_CurrentSeason, 1);
	}
}
#if !defined(REBREW_GOLD)
#undef gm_NextEntityQueryMatch
#endif
#if !defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif
#if defined(REBREW_GOLD)
#undef gm_NextEntityQueryMatch
#endif
#if defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif
#if defined(REBREW_GOLD)
#undef d2_InteriorBuilding
#endif
#if defined(REBREW_GOLD)
#undef lpGebaeudePROT
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define lpGebaeudePROT (*(char**) &lpGebaeudePROT)
#endif
#if defined(REBREW_GOLD)
#define d2_InteriorBuilding (*(char**) &d2_InteriorBuilding)
#endif
#if defined(REBREW_GOLD)
#define gm_QueryEntities ((void* (*)(int, int, int, ...)) gm_QueryEntities)
#endif
#if defined(REBREW_GOLD)
#define gm_NextEntityQueryMatch ((void* (*)(void) ) gm_NextEntityQueryMatch)
#endif
#if !defined(REBREW_GOLD)
#define gm_QueryEntities ((void* (*)(int, int, int, ...)) gm_QueryEntities)
#endif
#if !defined(REBREW_GOLD)
#define gm_NextEntityQueryMatch ((void* (*)(void) ) gm_NextEntityQueryMatch)
#endif
/* ADDRESS: GOLDTL 0x005156a0 */
/* ADDRESS: GOLDDE 0x00511f20 */
/* ADDRESS: GOLDDETL 0x00500110 */
void d3_UpdateBuildingSlotVisibility(char* record)
{
	char* list;
	unsigned char* entry;
	unsigned char* proto;
	OBJECT_INSTANCE* slot;
	unsigned short* item;
	char* table;
	unsigned int id;
	int k0;
	unsigned int id2;
	char k1;
	int idx;
	float buf[4];

	slot = 0;
	id = ((SLOT_RECORD_VIEW*) record)->f_48.u32 & 0xffffff;
	k0 = record[0x4b];
	if (g_7f3b24 != 0) {
		list = (char*) *(int*) (g_7f3b24 + 0x14);
	}
	else {
		list = (char*) *(int*) (d3_ViewedBuildingRecord + 0x5d);
	}
	if (k0 == 1) {
		entry = (unsigned char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id];
		if (*entry == 2) {
			goto query_slot_entity;
		}
		if (*entry == 0x1d) {
			goto hide_unoccupied_slot;
		}
		if (*entry == 0x21 || *entry == 6) {
			goto query_slot_entity;
		}
		slot = gm_QueryEntities((int) list, 1, 0, id);
		if (slot == 0) {
			goto query_slot_entity;
		}
		slot->f_18.u32 = 0;
		table = ((SLOT_RECORD_VIEW*) record)->eltern.p;
		if (table != 0) {
			id2 = ((SLOT_RECORD_VIEW*) table)->f_48.u32 & 0xffffff;
			k1 = table[0x4b];
			if (k1 == 1) {
				unsigned short* other;

				other = gm_QueryEntities((int) list, 1, 0, id2);
				if (other != 0) {
					d3_SetSubtreeVisible(record, 1);
					((SLOT_RECORD_VIEW*) record)->SLOT_ITEM.p = (char*) slot;
					((SLOT_RECORD_VIEW*) record)->pick_mask.u32 = 0;
					slot->f_18.p = record;
					if (gm_IsRawItem(slot->type.u16) != 0) {
						item = gm_QueryEntities((int) list, 1, 4, *entry);
						while (item != 0) {
							unsigned short itemId;
							unsigned short slotId;

							itemId = *item;
							slotId = slot->type.u16;
							if (itemId != slotId) {
								BUILDING_PROTOTYPE* row;
								int best;
								int second;
								int i;

								best = -1;
								second = -1;
								row =
									&((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) d3_ViewedBuildingRecord];
								for (i = 0; i < row->component_count; i++) {
									if ((row->components[i] & 0x7fff) != 0) {
										if (itemId == (row->components[i] & 0x7fff)) {
											best = i;
										}
										else if (slotId == (row->components[i] & 0x7fff)) {
											second = i;
										}
									}
								}
								if (best != -1 && best > second) {
									d3_SetSubtreeVisible(record, 0);
								}
							}
							item = gm_NextEntityQueryMatch();
						}
					}
					proto = (unsigned char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*other];
					if (gm_IsRawItem(slot->type.u16) != 0) {
						item = gm_QueryEntities((int) list, 1, 4, *proto);
						while (item != 0) {
							if (*item > *other) {
								d3_SetSubtreeVisible(record, 0);
							}
							item = gm_NextEntityQueryMatch();
						}
					}
				}
				else {
					d3_SetSubtreeVisible(record, 0);
					((SLOT_RECORD_VIEW*) record)->SLOT_ITEM.u32 = 0;
				}
			}
			else {
				d3_SetSubtreeVisible(record, 1);
				((SLOT_RECORD_VIEW*) record)->SLOT_ITEM.p = (char*) slot;
				((SLOT_RECORD_VIEW*) record)->pick_mask.u32 = 0;
				slot->f_18.p = record;
				if (gm_IsRawItem(slot->type.u16) != 0) {
					item = gm_QueryEntities((int) list, 1, 4, *entry);
					while (item != 0) {
						if (*item > slot->type.u16) {
							d3_SetSubtreeVisible(record, 0);
						}
						item = gm_NextEntityQueryMatch();
					}
				}
			}
		}
		else {
			proto = (unsigned char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id];
			d3_SetSubtreeVisible(record, 1);
			((SLOT_RECORD_VIEW*) record)->SLOT_ITEM.p = (char*) slot;
			if (*proto != 0x1d) {
				((SLOT_RECORD_VIEW*) record)->pick_mask.u32 = 0;
			}
			slot->f_18.p = record;
			if (gm_IsRawItem(slot->type.u16) != 0) {
				item = gm_QueryEntities((int) list, 1, 4, *proto);
				while (item != 0) {
					if (*item > slot->type.u16) {
						d3_SetSubtreeVisible(record, 0);
					}
					item = gm_NextEntityQueryMatch();
				}
			}
		}
		goto play_slot_upgrade_effect;
	query_slot_entity:
		if (*entry != 0x1d) {
			slot = gm_QueryEntities((int) *(void**) (d3_ViewedBuildingRecord + 0x5d), 2, 6, 0, id);
			if (slot != 0) {
				d3_SetSubtreeVisible(record, 1);
				((SLOT_RECORD_VIEW*) record)->SLOT_ITEM.p = (char*) slot;
				if ((*entry == 6 || *entry == 2) && d2_InteriorBuilding != 0) {
					if (((int (*)(int a, void* table, void* record, int mode))
							 gm_GetEntityUiFlags)(gm_LocalPlayerSlot, d3_ViewedBuildingRecord, slot, 0) &
						0x4000) {
						((SLOT_RECORD_VIEW*) record)->pick_mask.u32 = 1;
						slot->f_18.p = record;
						goto play_slot_upgrade_effect;
					}
				}
				else {
					((SLOT_RECORD_VIEW*) record)->pick_mask.u32 = 0;
				}
				slot->f_18.p = record;
				goto play_slot_upgrade_effect;
			}
		}
	hide_unoccupied_slot:
		if (((OBJECT_PROTOTYPE*) lpObjektePROT)[id].kind != 0x1d &&
			((OBJECT_PROTOTYPE*) lpObjektePROT)[id].kind != 0x21) {
			((SLOT_RECORD_VIEW*) record)->SLOT_ITEM.u32 = 0;
			if (((SLOT_RECORD_VIEW*) record)->flags2.s32 != 1) {
				d3_SetSubtreeVisible(record, 0);
			}
		}
	play_slot_upgrade_effect:
		if (slot != 0 && (slot->f_13.u8 & 0xa0) != 0) {
#ifdef REBREW_GOLD
			if (((SLOT_RECORD_VIEW*) record)->kontext.s32 == 0) {
				d3_InflateObject(record);
			}
#endif
			if (((SLOT_RECORD_VIEW*) record)->zeichendaten.s32 != 0) {
				float value;
				int scaled;
				char* handle;

				if (d3_ComputeObjectBoundingSphere(record, d3_ActiveCamera, buf, &value)) {
					scaled = (value * 1.5);
					handle = evt_LoadGfxScript("Effekte/upgrade2.esc");
					if (handle != 0) {
						evt_CallScriptFunction(
							handle,
							6,
							(int) buf[0],
							(int) buf[1],
							(int) buf[2],
							(int) value,
							scaled,
							record
						);
					}
				}
			}
			slot->f_13.u8 &= 0x5f;
		}
	}
	if (strncmp(record, "no_", 3) == 0) {
		idx = gm_FindObjektPrototypeByName(record + 6);
		if (idx != -1) {
			if (((OBJECT_PROTOTYPE*) lpObjektePROT)[idx].kind == 2) {
				if (gm_QueryEntities(*(int*) (d3_ViewedBuildingRecord + 0x5d), 1, 0, idx) != 0) {
					d3_SetSubtreeVisible(record, 0);
				}
				else {
					d3_SetSubtreeVisible(record, 1);
				}
			}
			else {
				if (gm_QueryEntities((int) list, 1, 0, idx) != 0) {
					d3_SetSubtreeVisible(record, 0);
				}
				else {
					d3_SetSubtreeVisible(record, 1);
				}
			}
		}
	}
	else if (strncmp(record, "pfl_", 4) == 0 || strncmp(record, "vg_", 3) == 0) {
		if (((SLOT_RECORD_VIEW*) record)->kontext.s32 != 0) {
			SelectTextureSet(record, ((SLOT_RECORD_VIEW*) record)->kontext.s32, d3_CurrentSeason, 1);
			return;
		}
		SelectTextureSet(record, ((SLOT_RECORD_VIEW*) record)->zeichendaten.s32 + 0xf4, d3_CurrentSeason, 1);
	}
}
#if !defined(REBREW_GOLD)
#undef gm_NextEntityQueryMatch
#endif
#if !defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif
#if defined(REBREW_GOLD)
#undef gm_NextEntityQueryMatch
#endif
#if defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif
#if defined(REBREW_GOLD)
#undef d2_InteriorBuilding
#endif
#if defined(REBREW_GOLD)
#undef lpGebaeudePROT
#endif

#endif
/* ADDRESS: GOLDDETL 0x005006b0 */
/* ADDRESS: GOLDDE 0x005124d0 */
void init_AllocateKind0bSceneSlot(void)
{
	int r;
	r = gm_StartFilteredEntitySearch(1, 5, 0xb);
	if (r != 0) {
		init_AllocateGebaeudeSceneSlot(r);
	}
}

/* ADDRESS: GOLD 0x00512520 */
/* ADDRESS: GOLDTL 0x00515c60 */
/* ADDRESS: GOLDDETL 0x005006d0 */
/* ADDRESS: GOLDDE 0x005124f0 */
void evt_StartShopIntroScript(Player_evt_StartShopIntroScript* building, OBJECT_INSTANCE* visitor)
{
	int zv[2];
	char owner_scene_name[48];
	char path[260];
	int matched_owner;
	int context_character;
	int owner_prototype_or_script;
	int* character_cursor;
	int script_file_or_instance;

	zv[0] = 0;
	matched_owner = 0;
	context_character = 0;
	owner_prototype_or_script = gm_FindBuildingOwner(building);
	character_cursor = (int*) ch_ContextCharacters;
loop:
	if (matched_owner) {
		goto found;
	}
	context_character = *character_cursor;
	if (context_character && context_character == owner_prototype_or_script) {
		matched_owner = context_character;
	}
	character_cursor++;
	if ((int) character_cursor < (int) (ch_ContextCharacters + 32)) {
		goto loop;
	}
	if (!matched_owner) {
		return;
	}
found:
	if (*(unsigned char*) (matched_owner + 8) <= 1) {
		return;
	}
	if (visitor && *(int*) (*(int*) (matched_owner + 0x184) + 0x30) != visitor->entity_id.s32) {
		return;
	}
	if (gm_CheckEntityType(building)) {
		owner_prototype_or_script = (int) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) building];
		goto fmt;
	}
	else {
		owner_prototype_or_script = (int) ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[visitor->type.u16]);
		if (!owner_prototype_or_script) {
			owner_prototype_or_script = zv[0];
		fmt:
			owner_prototype_or_script++;
			sprintf(
				path,
				"%slocations\\%s\\Einkauf_%s.esc",
				evt_ScriptPath,
				owner_prototype_or_script,
				owner_prototype_or_script
			);
		}
		else {
			owner_prototype_or_script++;
			sprintf(
				path,
				"%slocations\\%s\\Einkauf_%s.esc",
				evt_ScriptPath,
				owner_prototype_or_script,
				owner_prototype_or_script
			);
		}
	}
	script_file_or_instance = (int) vfs_LookupPath(path, vfs_RootDir, (VFS_DIR**) &zv[1]);
	if (!script_file_or_instance) {
		return;
	}
	sprintf(owner_scene_name, "sp_%i", *(int*) (context_character + 4));
	script_file_or_instance = evt_LoadScript(path);
	if (script_file_or_instance) {
		owner_prototype_or_script = *(int*) (*(int*) (context_character + 0x184) + 0x28);
		if (owner_prototype_or_script != -1) {
			owner_prototype_or_script = evt_FindScriptById(owner_prototype_or_script);
			if (owner_prototype_or_script) {
				evt_RequestScriptExit(owner_prototype_or_script);
			}
		}
		evt_CallScriptFunction(
			script_file_or_instance,
			2,
			*(int*) (context_character + 0x184),
			(int) d3snd_PlayShopFavorGreeting
		);
		*(int*) (script_file_or_instance + 0xc94) = *(int*) (context_character + 0x184);
		*(int*) (*(int*) (context_character + 0x184) + 0x28) = *(int*) (script_file_or_instance + 0x100);
		evt_ShopIntroScriptId = *(int*) (script_file_or_instance + 0x100);
	}
	else {
		evt_ShopIntroScriptId = -1;
	}
}

/* ADDRESS: GOLD 0x005126d0 */
/* ADDRESS: GOLDTL 0x00515e10 */
/* ADDRESS: GOLDDETL 0x00500880 */
/* ADDRESS: GOLDDE 0x005126a0 */
void d3snd_PlayNamedSceneSound(char* scene_object)
{
	char sample_name[0x100];
	void* voice;
	int loop;
	int repeat_interval;
	int range;
	int source;

	if (strncmp(scene_object, "sfx_", 4) != 0) {
		return;
	}
	strcpy(sample_name, scene_object + 4);
	loop = strstr(sample_name, "_l") == 0;
	if (strstr(sample_name, "_r") != 0) {
		repeat_interval = 2000;
		loop = 0;
	}
	else {
		repeat_interval = 0;
	}
	if (d3snd_SoundEnabled != 0) {
		voice = sb_PrepareVoice(0, sample_name);
		if (voice != 0) {
			range = (int) *(float*) (scene_object + 0x68);
			source = d3snd_AttachSoundSource(voice, scene_object, 0x7f, range + 50);
			if (source != 0) {
				d3snd_PlaySource(source, 0, loop, repeat_interval);
			}
		}
	}
	((D3_OBJECT*) scene_object)->pick_mask = 0;
}

/* ADDRESS: GOLD 0x005127b0 */
/* ADDRESS: GOLDDETL 0x00500960 */
/* ADDRESS: GOLDDE 0x00512780 */
void d3_InitGateNodeFlags(char* e)
{
	if (strstr(e, "gate")) {
		e[OBJECT_GATE_FLAGS_OFF] &= ~OBJECT_GATE_FLAG;
		((D3_OBJECT*) e)->pick_mask = 1;
	}
	else {
		((D3_OBJECT*) e)->pick_mask = 0;
	}
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x005127f0 */
/* ADDRESS: GOLDDE 0x005127c0 */
void d3snd_StopSceneObjectSfxVoice(char* s)
{
	int p;

	if (strncmp(s, "sfx_", 4) == 0) {
		p = *(int*) (s + 0x20c);
		if (p != 0) {
			d3snd_StopSourceVoiceSafe(p);
		}
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00515f30 */
/* ADDRESS: GOLDDETL 0x005009a0 */
void d3snd_StopSceneObjectSfxVoice(int record)
{
	if (strncmp(record, (int) "sfx_", 4) != 0) {
		return;
	}
	if (*(int*) (record + 0x210) == 0) {
		return;
	}
	d3snd_StopSourceVoiceSafe(*(int*) (record + 0x210));
}

#endif
/* ADDRESS: GOLDDETL 0x005009d0 */
/* ADDRESS: GOLDDE 0x005127f0 */
void d3snd_PlayAmbientVoice(int soundName, int volume, int pitch)
{
	int voice_handle;

	voice_handle = sb_PlayVoice(0, soundName, 0, 0x3f, (volume * d3snd_AmbientVolumeScale), 1, pitch);
	if (d3snd_ActiveAmbientVoiceCount < 0x10) {
		d3snd_ActiveAmbientVoices[d3snd_ActiveAmbientVoiceCount] = voice_handle;
		d3snd_ActiveAmbientVoiceCount++;
	}
}

/* ADDRESS: GOLDDETL 0x00500a20 */
/* ADDRESS: GOLDDE 0x00512840 */
void d3snd_PlayBuildingAmbient(unsigned char* building_entity)
{
	gm_GetSeason(((char*) &gm_GameTime));
	if (building_entity != 0 && gm_CheckEntityType(building_entity) && *(short*) (building_entity + 0x29) == 0xfd &&
		*building_entity == 0x1e) {
		d3snd_PlayAmbientVoice("AesteKnacken_s", 0x50, 0x1f40);
	}
}

/* ADDRESS: GOLDDETL 0x00500a70 */
/* ADDRESS: GOLDDE 0x00512890 */
void d3snd_StopAllAmbientVoices(void)
{
	int voice_index;

	for (voice_index = 0; voice_index < d3snd_ActiveAmbientVoiceCount; voice_index++) {
		sb_StopVoice(d3snd_ActiveAmbientVoices[voice_index], 1);
		d3snd_ActiveAmbientVoices[voice_index] = 0;
	}
	d3snd_ActiveAmbientVoiceCount = 0;
}

/* ADDRESS: GOLDTL 0x00516040 */
/* ADDRESS: GOLDDETL 0x00500ab0 */
/* ADDRESS: GOLDDE 0x005128d0 */
void d3_UpdateTerrainSeasonTextures(void)
{
	char buf[0x80];
	char name[0x80];
	int mode;
	int found;
	int i;
	char* p;
	char* q;
	char* s;
	unsigned int offset;
	char byte;

	mode = ((int (*)(char*)) gm_GetSeason)(((char*) &gm_GameTime));
	if (d3_CurrentFloor == 0) {
		return;
	}
	if (mode == 3) {
		found = 0;
		for (i = 0; !found && i < 8; i++) {
			if (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames[i * 0x40] != 0 &&
				strstr((((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40), "_SNOW") != 0) {
				found = 1;
			}
		}
		if (found) {
			return;
		}
		for (i = 0; i < 8; i++) {
			p = (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40);
			if (*p == 0) {
				continue;
			}
			s = p;
			offset = (unsigned int) buf - (unsigned int) s;
			do {
				byte = *s;
				*(char*) ((unsigned int) s + offset) = byte;
				s++;
			} while (byte != 0);
			q = strstr(buf, "_FRUEHLING");
			if (q == 0) {
				q = strstr(buf, "_HERBST");
				if (q == 0) {
					q = strstr(buf, "_SNOW");
				}
			}
			if (q != 0) {
				*q = 0;
			}
			sprintf(name, "%s_SNOW", buf);
			if (d3_ResolveTexturePath(name) != 0) {
				d3_ReloadFloorTextureSlot((char*) d3_CurrentFloor, (int) name, i);
			}
			else {
				d3_ReloadFloorTextureSlot((char*) d3_CurrentFloor, (int) buf, i);
			}
		}
		return;
	}
	if (mode == 2) {
		found = 0;
		for (i = 0; !found && i < 8; i++) {
			if (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames[i * 0x40] != 0 &&
				strstr((((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40), "_HERBST") != 0) {
				found = 1;
			}
		}
		if (found) {
			return;
		}
		for (i = 0; i < 8; i++) {
			p = (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40);
			if (*p == 0) {
				continue;
			}
			s = p;
			offset = (unsigned int) buf - (unsigned int) s;
			do {
				byte = *s;
				*(char*) ((unsigned int) s + offset) = byte;
				s++;
			} while (byte != 0);
			q = strstr(buf, "_FRUEHLING");
			if (q == 0) {
				q = strstr(buf, "_HERBST");
				if (q == 0) {
					q = strstr(buf, "_SNOW");
				}
			}
			if (q != 0) {
				*q = 0;
			}
			sprintf(name, "%s_HERBST", buf);
			if (d3_ResolveTexturePath(name) != 0) {
				d3_ReloadFloorTextureSlot((char*) d3_CurrentFloor, (int) name, i);
			}
			else {
				d3_ReloadFloorTextureSlot((char*) d3_CurrentFloor, (int) buf, i);
			}
		}
		return;
	}
	if (mode == 0) {
		found = 0;
		for (i = 0; !found && i < 8; i++) {
			if (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames[i * 0x40] != 0 &&
				strstr((((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40), "_FRUEHLING") != 0) {
				found = 1;
			}
		}
		if (found) {
			return;
		}
		for (i = 0; i < 8; i++) {
			p = (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40);
			if (*p == 0) {
				continue;
			}
			s = p;
			offset = (unsigned int) buf - (unsigned int) s;
			do {
				byte = *s;
				*(char*) ((unsigned int) s + offset) = byte;
				s++;
			} while (byte != 0);
			q = strstr(buf, "_FRUEHLING");
			if (q == 0) {
				q = strstr(buf, "_HERBST");
				if (q == 0) {
					q = strstr(buf, "_SNOW");
				}
			}
			if (q != 0) {
				*q = 0;
			}
			sprintf(name, "%s_FRUEHLING", buf);
			if (d3_ResolveTexturePath(name) != 0) {
				d3_ReloadFloorTextureSlot((char*) d3_CurrentFloor, (int) name, i);
			}
			else {
				d3_ReloadFloorTextureSlot((char*) d3_CurrentFloor, (int) buf, i);
			}
		}
		return;
	}
	if (mode == 1) {
		found = 0;
		for (i = 0; !found && i < 8; i++) {
			if (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames[i * 0x40] != 0 &&
				(strstr((((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40), "_FRUEHLING") != 0 ||
				 strstr((((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40), "_HERBST") != 0 ||
				 strstr((((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40), "_SNOW") != 0)) {
				found = 1;
			}
		}
		if (found == 0) {
			return;
		}
		for (i = 0; i < 8; i++) {
			p = (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40);
			if (*p == 0) {
				continue;
			}
			s = p;
			offset = (unsigned int) buf - (unsigned int) s;
			do {
				byte = *s;
				*(char*) ((unsigned int) s + offset) = byte;
				s++;
			} while (byte != 0);
			q = strstr(buf, "_FRUEHLING");
			if (q == 0) {
				q = strstr(buf, "_HERBST");
				if (q == 0) {
					q = strstr(buf, "_SNOW");
				}
			}
			if (q != 0) {
				*q = 0;
				if (d3_ResolveTexturePath(buf) != 0) {
					d3_ReloadFloorTextureSlot((char*) d3_CurrentFloor, (int) buf, i);
				}
			}
		}
	}
}

#if !defined(REBREW_GOLD)
#define d3_CurrentSeason (*(char*) &d3_CurrentSeason)
#endif
/* ADDRESS: GOLDDETL 0x00500fc0 */
/* ADDRESS: GOLDDE 0x00512de0 */
void d3_ApplyVegetationTextureSet(char* obj)
{
	if (!strncmp(obj, "pfl_", 4) || !strncmp(obj, "vg_", 3) || strncmp(obj, "!vg_", 4) == 0) {
		SelectTextureSet(obj, *(int*) (obj + 0x1cc), d3_CurrentSeason, 1);
	}
}
#if !defined(REBREW_GOLD)
#undef d3_CurrentSeason
#endif

#if !defined(REBREW_GOLD)
#define d3_CurrentSeason (*(char*) &d3_CurrentSeason)
#endif
/* ADDRESS: GOLDDETL 0x00501020 */
/* ADDRESS: GOLDDE 0x00512e40 */
char d3_ApplySeasonTextureSet(char* obj)
{
	int scene_kind;

	scene_kind = ((D3_OBJECT*) obj)->scene_kind;
	if (scene_kind != 2 && scene_kind != 4) {
		if (scene_kind == 3) { /* NOLINT(bugprone-branch-clone): Both branches preserve the measured native layout. */
			SelectTextureSet(obj, *(int*) (obj + 0x1ec) + 0xf4, d3_CurrentSeason, 1);
		}
		else {
			SelectTextureSet(obj, *(int*) (obj + 0x1ec) + 0xf4, d3_CurrentSeason, 1);
		}
	}
	return 1;
}
#if !defined(REBREW_GOLD)
#undef d3_CurrentSeason
#endif

/* ADDRESS: GOLDDETL 0x00501060 */
/* ADDRESS: GOLDDE 0x00512e80 */
char d3_ApplyBuildingTextureSet(char* obj, unsigned char* ent)
{
	BUILDING_PROTOTYPE* proto;
	int max_level;
	int state;
	int i;

	proto = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*ent];
	max_level = proto->level - 1;
	if (proto->category == 2) {
		max_level++;
	}
	state = ((D3_OBJECT*) obj)->scene_kind;
	if (state == 2 || state == 4 || state == 3) {
		return 1;
	}
	if (strncmp(obj, "pfl_", 4) != 0 && strncmp(obj, "vg_", 3) != 0 && strncmp(obj, "!vg_", 4) != 0) {
		for (i = 0; i <= max_level; i++) {
			((void (*)(char*, int, int, int)) SelectTextureSet)(obj, *(int*) (obj + 0x1cc), i, 1);
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00501110 */
/* ADDRESS: GOLDDE 0x00512f30 */
void ch_PreloadBuildingMotions(unsigned char* home)
{
	BuildingMotionSet* s;
	int k;
	unsigned char* rec;
	int i;

	rec = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*home];
	for (k = 0; ch_BuildingMotionSets[k].key != 0; k++) {
		if (ch_BuildingMotionSets[k].key == (((BUILDING_PROTOTYPE*) rec)->category)) {
			break;
		}
	}
	s = &ch_BuildingMotionSets[k];
	ch_CollectContextCharacters(home);
	for (i = 0; i < 768; i++) {
		if ((*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_184) != 0 &&
			((*(unsigned char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_16c) == home ||
			 *(int*) ((*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_184) + 0x2c) ==
				 *(int*) (home + 1))) {
			ch_PreloadCharacterMotions(
				(*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_184),
				0x10,
				s->names[0],
				s->names[1],
				s->names[2],
				s->names[3],
				s->names[4],
				s->names[5],
				s->names[6],
				s->names[7],
				s->names[8],
				s->names[9],
				s->names[10],
				s->names[11],
				s->names[12],
				s->names[13],
				s->names[14],
				s->names[15]
			);
		}
	}
}

#if defined(REBREW_GOLD)
/* Gold 0x449690 saves the sibling at +0x1f0. TL uses +0x1f4. */
#define d3_FindSceneObject(root, flags, ptr, name)                                                                     \
	d3_FindSceneObject((char*) (root), (flags), (char*) (ptr), (char*) (name))
#endif
#if !defined(REBREW_GOLD)
#define d3_CurrentSeason (*(char*) &d3_CurrentSeason)
#endif
/* ADDRESS: GOLD 0x00513080 */
/* ADDRESS: GOLDTL 0x005167c0 */
/* ADDRESS: GOLDDETL 0x00501230 */
/* ADDRESS: GOLDDE 0x00513050 */
void d3_UpdateBuildingView(unsigned char* building, int queryId)
{
	int mode;
	int type;
	int count;
	int i;
	BUILDING_PROTOTYPE* rec;
	OBJECT_INSTANCE* entity;
	unsigned char* obj;
	unsigned char** p;

	mode = ((int (*)(char*)) gm_GetSeason)(&(*(char*) &gm_GameTime));
	gm_GetBuildingTypeCategory(*building);
	rec = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building];
	entity = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, queryId);
	if (entity != 0 && entity->type.u16 != 0xfd) {
		type = ((signed char*) init_SceneContextIndices)[entity->type.u16];
		g_7f3b24 = (char*) entity;
		d3_SetInteriorLightingDefaults();
	}
	else {
		type = d3_BuildingCategorySceneIndices[((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building].category];
		g_7f3b24 = 0;
		d3_SetExteriorLightingDefaults();
	}
	if (d3_CurrentContextIndex != type ||
		(d2_VisitedBuilding != 0 && (unsigned char*) d2_VisitedBuilding != building) ||
		(d2_InteriorBuilding != 0 && (unsigned char*) d2_InteriorBuilding != building)) {
		return;
	}
	obj = (unsigned char*) d3_FindSceneObject(0, 0x180, 0, "ordner_DETAILS");
	if (obj != 0) {
		if (!d3_GfxDetails) {
			((char (*)(int, unsigned char)) d3_SetSubtreeVisible)((int) obj, 0);
		}
		else {
			((char (*)(int, unsigned char)) d3_SetSubtreeVisible)((int) obj, 1);
		}
	}
	ch_RenderSceneId = *(int*) (building + 1);
	if (sv_SelectedBuilding != 0) {
		evt_ActiveContextId = *(int*) (sv_SelectedBuilding + 2);
	}
	else {
		evt_ActiveContextId = *(int*) (building + 1);
	}
	if (mode == 1) {
		d3_CurrentSeason = 1;
	}
	else if (mode == 0) {
		d3_CurrentSeason = 0;
	}
	else if (mode == 2) {
		d3_CurrentSeason = 2;
	}
	else if (mode == 3) {
		d3_CurrentSeason = 3;
	}
	d3_FloorFogClampEnabled = 0;
	d3_FogDistanceScale = 1.0f;
	d3_MaxLightingUpdateVerts = 0x800;
	if (gm_CheckEntityType((char*) building)) {
		d3_TraverseSceneObjects(d3_ActiveScene, 0, 0xc0, d3_ApplyVegetationTextureSet);
		d3_TraverseSceneObjects(d3_ActiveScene, 0, 0xc0, d3_ApplySeasonTextureSet);
	}
	if (*building == 0x1e && queryId == 0xfd) {
		d3_ShowPflanzenMapEntries(*(int*) (building + 0x71));
	}
	d3_ViewedBuildingRecord = (char*) building;
	ch_CollectContextCharacters((char*) building);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1e0, d3_UpdateBuildingSlotVisibility);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x20, d3_InitGateNodeFlags);
	gm_UpdateResidenceOwnerDecor((char*) building);
	i = 0;
	if (rec->category == 0x16) {
		count = 8;
	}
	else {
		count = (rec->category == 1) ? 4 : 8;
	}
	p = (unsigned char**) ch_CharacterSlots;
	do {
		obj = *p;
		if (obj != 0 && d3_GetContextIndex(*(int*) (obj + 0x88)) == type) {
			if (*(int*) (obj + 0x2c) != *(int*) (building + 1) && *(int*) (obj + 0x30) != entity->entity_id.s32) {
				ch_SetVisible((char*) obj, 0);
			}
			else {
				ch_SetVisible((char*) obj, 1);
				ch_PlaceOnGround((char*) obj, 0);
			}
		}
		p++;
	} while ((int) p < ((int) &ch_CharacterSlots + 0xc00));
	p = (unsigned char**) (gm_EntitySlotTable + 0x184);
	do {
		obj = *p;
		if (obj != 0 && d3_GetContextIndex(*(int*) (obj + 0x88)) == type) {
			obj = *p;
			if ((*(int*) (obj + 0x2c) == *(int*) (building + 1) || *(int*) (obj + 0x30) == entity->entity_id.s32) &&
				i < count) {
				ch_SetVisible((char*) obj, 1);
				ch_PlaceOnGround((char*) *p, 0);
				d3_UpdateEntityTextureVariant((char*) p - 0x184);
				ch_AssignHeadIcon((char*) p - 0x184);
				i++;
			}
			else {
				ch_SetVisible((char*) obj, 0);
			}
		}
		p = (unsigned char**) ((char*) p + 0x21c);
	} while ((int) p < (int) &g_85a224);
	p = (unsigned char**) ((unsigned short* (*)(int, int, ...)) gm_QueryEntities)(0, 2, 7, 4, 0x1d);
	while (p != 0) {
		obj = ((OBJECT_INSTANCE*) p)->scene_object;
		if (*(int*) (obj + 0x88) == d3_ActiveScene && *(int*) (obj + 0x2c) == *(int*) (building + 1)) {
			ch_SetVisible((char*) obj, 1);
			ch_PlaceOnGround((char*) obj, 0);
			ch_UpdateAttachedModelPosition((char*) obj, 1);
		}
		else if (*(int*) (obj + 0x88) == d3_ActiveScene) {
			ch_SetVisible((char*) obj, 0);
		}
		p = gm_NextEntityQueryMatch();
	}
}
#if !defined(REBREW_GOLD)
#undef d3_CurrentSeason
#endif
#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00516b70 */
/* ADDRESS: GOLDDETL 0x005015e0 */
void d3_SetInteriorLightingDefaults(void)
{
	d3_DefaultMaterialDiffuseR = 1.0f;
	d3_DefaultMaterialDiffuseG = 0.9f;
	d3_DefaultMaterialDiffuseB = 1.0f;
	d3_LightAtten0Base = 0.0f;
	d3_LightAtten1Base = 0.001f;
	d3_LightAtten2Base = 1.0f;
	d3_LightAtten0Scale = 0.001f;
	d3_LightAtten1Scale = 0.001f;
	d3_LightAtten2Scale = 1.0f;
	d3_DirLightPowerScale = 1.2e-05f;
	d3_PointLightPowerScale = 0.064963f;
}

/* ADDRESS: GOLDTL 0x00516be0 */
/* ADDRESS: GOLDDETL 0x00501650 */
void d3_SetExteriorLightingDefaults(void)
{
	d3_DefaultMaterialDiffuseR = 1.0f;
	d3_DefaultMaterialDiffuseG = 1.0f;
	d3_DefaultMaterialDiffuseB = 1.0f;
	d3_LightAtten0Base = 0.0f;
	d3_LightAtten1Base = 0.001f;
	d3_LightAtten2Base = 1.0f;
	d3_LightAtten0Scale = 0.001f;
	d3_LightAtten1Scale = 0.001f;
	d3_LightAtten2Scale = 1.0f;
	d3_DirLightPowerScale = 1.1e-05f;
	d3_PointLightPowerScale = 0.008f;
}

#endif
#if defined(REBREW_GOLD)
/* Gold 0x449690 saves the sibling at +0x1f0. TL uses +0x1f4. */
#define d3_FindSceneObject(root, flags, ptr, name)                                                                     \
	d3_FindSceneObject((char*) (root), (flags), (char*) (ptr), (char*) (name))
#endif
#if !defined(REBREW_GOLD)
#define d3_VisitSceneObjects ((void (*)(int, int, int, void*, Player_d3_SetupInteriorScene*)) d3_VisitSceneObjects)
#endif
/* ADDRESS: GOLDDETL 0x005016c0 */
/* ADDRESS: GOLDDE 0x00513400 */
void d3_SetupInteriorScene(Player_d3_SetupInteriorScene* p, void* unit)
{
	Office_d3_SetupInteriorScene* o;
	Contact* c;

	o = &((Office_d3_SetupInteriorScene*) lpGebaeudePROT)[p->office];
	if (unit == 0) {
		unit = ((void* (*)(int, int, int, ...)) gm_QueryEntities)(p->home, 2, 6, 0, 0xfd);
	}
	c = (Contact*) d3_FindSceneObject(0, 0xa0, 0, "contact_EINKAUF");
	if (c == 0) {
		c = (Contact*) d3_FindSceneObject(0, 0xa0, 0, "contact_EINKAUF_METALL");
	}
	if (c == 0) {
		c = (Contact*) d3_FindSceneObject(0, 0xa0, 0, "contact_EINKAUF_SKRIPTE");
	}
	if (c == 0) {
		c = (Contact*) d3_FindSceneObject(0, 0xa0, 0, "contact_EINKAUF_HOLZ");
	}
	if (c == 0) {
		c = (Contact*) d3_FindSceneObject(0, 0xa0, 0, "contact_EINKAUF_STEIN");
	}
	if (c != 0) {
		if (p->slot == gm_LocalPlayerSlot) {
			d3_SetObjectVisible(c, 0);
		}
		else {
			d3_SetObjectVisible(c, 1);
			evt_StartShopIntroScript(p, unit);
		}
		c->shown = 1;
	}
	else if (o->kind == 5 && p->slot != gm_LocalPlayerSlot) {
		evt_StartShopIntroScript(p, unit);
	}
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x20, d3snd_PlayNamedSceneSound);
	d3snd_PlayBuildingAmbient(p);
	if (gm_CheckEntityType(p) == 0) {
		d3_VisitSceneObjects(d3_ActiveScene, 0, 0xc0, d3_ApplyBuildingTextureSet, p);
	}
	d3_UpdateSceneDetailLevel(d3_CurrentFloor, 0);
	d3_UpdateTerrainSeasonTextures();
	d3_PrecacheAllSceneTextures(0);
	d3_ApplySceneLightingPreset();
}
#if !defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif
#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif

#if defined(REBREW_GOLD)
/* Gold also selects the floor tile texture resolution: 0x80 at detail step 4, else 0x40. */
/* ADDRESS: GOLD 0x005135c0 */
/* ADDRESS: GOLDDE 0x00513590 */
void d3_UpdateSceneDetailLevel(char* scene, unsigned char force)
{
	unsigned char al;
	int oldmode;
	int unit;
	unsigned int resolution;
	unsigned int current;

	resolution = 0;
	unit = 0;
	if (scene == 0) {
		return;
	}
	al = ((D3_FLOOR_GOLD*) scene)->renderFlags.u8;
	oldmode = (al >> 2) & 7;
	current = d3_FloorTileTexResolution << g_633751;
	if (d3_CurrentContextIndex == 0) {
		if (*(int*) scene == 0x40) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_GOLD*) scene)->renderFlags.u8 = al;
			d3_FloorDetailStep = 1;
			unit = 1;
			resolution = 0x40;
		}
		else if (d2_CityMapWidth >= 0x780) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_GOLD*) scene)->renderFlags.u8 = al;
			d3_FloorDetailStep = 1;
			unit = 1;
			resolution = 0x40;
		}
		else if (d3_TerrainDetailSetting == 0) {
			al = ((al & 0xf3) | 0x10);
			((D3_FLOOR_GOLD*) scene)->renderFlags.u8 = al;
			d3_FloorDetailStep = 4;
			unit = 4;
			resolution = 0x80;
		}
		else if (d3_TerrainDetailSetting == 1) {
			al = ((al & 0xeb) | 8);
			((D3_FLOOR_GOLD*) scene)->renderFlags.u8 = al;
			d3_FloorDetailStep = 2;
			unit = 2;
			resolution = 0x40;
		}
		else if (d3_TerrainDetailSetting == 2) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_GOLD*) scene)->renderFlags.u8 = al;
			d3_FloorDetailStep = 1;
			unit = 1;
			resolution = 0x40;
		}
	}
	else {
		if (d3_TerrainDetailSetting == 2) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_GOLD*) scene)->renderFlags.u8 = al;
			unit = 1;
		}
		else {
			al = ((al & 0xeb) | 8);
			((D3_FLOOR_GOLD*) scene)->renderFlags.u8 = al;
			unit = 2;
		}
		resolution = 0x40;
	}
	if (resolution != current || force != 0) {
		d3_SetFloorTextureResolution(resolution);
	}
	if (oldmode != ((((D3_FLOOR_GOLD*) scene)->renderFlags.u8 >> 2) & 7) || force != 0) {
		d3_SetFloorRenderMode((int) scene, (unsigned char) (unit >> 1), 1);
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00516de0 */
/* ADDRESS: GOLDDETL 0x00501850 */
void d3_UpdateSceneDetailLevel(char* scene, unsigned char force)
{
	unsigned char al;
	int oldmode;
	int unit;

	unit = 0;
	if (scene == 0) {
		return;
	}
	al = ((D3_FLOOR_TL*) scene)->renderFlags;
	oldmode = (al >> 2) & 7;
	if (d3_CurrentContextIndex == 0) {
		if (*(int*) scene == 0x40) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_TL*) scene)->renderFlags = al;
			d3_FloorDetailStep = 1;
			unit = 1;
		}
		else if (d2_CityMapWidth >= 0x780) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_TL*) scene)->renderFlags = al;
			d3_FloorDetailStep = 1;
			unit = 1;
		}
		else if (d3_TerrainDetailSetting == 0) {
			al = ((al & 0xf3) | 0x10);
			((D3_FLOOR_TL*) scene)->renderFlags = al;
			d3_FloorDetailStep = 4;
			unit = 4;
		}
		else if (d3_TerrainDetailSetting == 1) {
			al = ((al & 0xeb) | 8);
			((D3_FLOOR_TL*) scene)->renderFlags = al;
			d3_FloorDetailStep = 2;
			unit = 2;
		}
		else if (d3_TerrainDetailSetting == 2) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_TL*) scene)->renderFlags = al;
			d3_FloorDetailStep = 1;
			unit = 1;
		}
	}
	else {
		if (d3_TerrainDetailSetting == 2) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_TL*) scene)->renderFlags = al;
			unit = 1;
		}
		else {
			al = ((al & 0xeb) | 8);
			((D3_FLOOR_TL*) scene)->renderFlags = al;
			unit = 2;
		}
	}
	if (oldmode != ((((D3_FLOOR_TL*) scene)->renderFlags >> 2) & 7) || force != 0) {
		d3_SetFloorDetailLevel(scene, (unit >> 1), 1);
	}
}

#endif
/* ADDRESS: GOLD 0x5136e0 */
/* ADDRESS: GOLDDETL 0x00501940 */
/* ADDRESS: GOLD 0x005136e0 */
/* ADDRESS: GOLDDE 0x005136b0 */
void d3_CleanupBuildingScene(void)
{
	char* p;

	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0xa0, (void*) d3snd_StopSceneObjectSfxVoice);
	d3snd_StopAllAmbientVoices();
	d3_MaxLightingUpdateVerts = 0x400;
	d3_MaxGeometryUpdateVerts = 0x40;
	if (evt_ShopIntroScriptId != -1) {
		p = evt_FindScriptById(evt_ShopIntroScriptId);
		if (p != 0) {
			evt_RequestScriptExit(p);
			evt_WaitForScriptExit(*(int*) (p + 0x100));
			evt_ShopIntroScriptId = -1;
		}
	}
	ch_ClearSceneActionFinishCallbacks(d3_ActiveScene);
	ch_RenderSceneId = -1;
}

#if !defined(REBREW_GOLD)
#define d3_CurrentSeason (*(char*) &d3_CurrentSeason)
#endif
/* ADDRESS: GOLDDETL 0x005019d0 */
/* ADDRESS: GOLDDE 0x00513740 */
void d3_ResetWorldSceneState(void)
{
	int mode;
	View* view;
	int i;

	mode = ((int (*)(char*)) gm_GetSeason)(&(*(char*) &gm_GameTime));
	if (d3_CurrentContextIndex != 0) {
		return;
	}
	view = (View*) gm_GetEntityTableEntry(
		(char*) (&((Entity_d3_ResetWorldSceneState*) gm_EntitySlotTable)[gm_LocalPlayerSlot])
	);
	if (view != 0 && view->zoom != -1.0f) {
		d3_SetNodePosition(((Camera*) d3_ActiveCamera), view->pos);
		d3_SetCameraHeightFraction(view->zoom);
		((Camera*) d3_ActiveCamera)->angle = view->angle;
		d3_SetObjectRotation(((Camera*) d3_ActiveCamera), ((Camera*) d3_ActiveCamera)->pos);
	}
	else {
		d3_SetCameraHeightFraction(0.33f);
	}
	for (i = 0; i < 768; i++) {
		if (((Entity_d3_ResetWorldSceneState*) gm_EntitySlotTable)[i].obj != 0 &&
			d3_GetContextIndex(((Entity_d3_ResetWorldSceneState*) gm_EntitySlotTable)[i].obj->model) == 0 &&
			((Entity_d3_ResetWorldSceneState*) gm_EntitySlotTable)[i].obj->owner == -1) {
			if (((Entity_d3_ResetWorldSceneState*) gm_EntitySlotTable)[i].obj->body->visible == 0 ||
				(((Entity_d3_ResetWorldSceneState*) gm_EntitySlotTable)[i].obj->rider != 0 &&
				 ((Entity_d3_ResetWorldSceneState*) gm_EntitySlotTable)[i].obj->rider->visible == 0)) {
				ch_EnsureCharacterMeshes((char*) ((Entity_d3_ResetWorldSceneState*) gm_EntitySlotTable)[i].obj);
			}
			ch_SetVisible(((Entity_d3_ResetWorldSceneState*) gm_EntitySlotTable)[i].obj, 1);
			d3_UpdateEntityTextureVariant(&((Entity_d3_ResetWorldSceneState*) gm_EntitySlotTable)[i]);
		}
	}
	if (mode == 1) {
		d3_CurrentSeason = 1;
	}
	else if (mode == 0) {
		d3_CurrentSeason = 0;
	}
	else if (mode == 2) {
		d3_CurrentSeason = 2;
	}
	else if (mode == 3) {
		d3_CurrentSeason = 3;
	}
	d3_TraverseSceneObjects(
		(*(Scene_d3_ResetWorldSceneState**) &d3_ActiveScene),
		0,
		0xe0,
		d3_ApplyVegetationTextureSet
	);
	d3_TraverseSceneObjects((*(Scene_d3_ResetWorldSceneState**) &d3_ActiveScene), 0, 0xc0, d3_ApplySeasonTextureSet);
#if !defined(REBREW_GOLD)
	d3_SetExteriorLightingDefaults();
#endif
	if ((*(Scene_d3_ResetWorldSceneState**) &d3_ActiveScene) != 0 &&
		(*(Scene_d3_ResetWorldSceneState**) &d3_ActiveScene)->hook != 0 &&
		(*(Scene_d3_ResetWorldSceneState**) &d3_ActiveScene)->hook->notify != 0) {
		(*(Scene_d3_ResetWorldSceneState**) &d3_ActiveScene)
			->hook->notify(
				(*(Scene_d3_ResetWorldSceneState**) &d3_ActiveScene),
				4,
				(*(Scene_d3_ResetWorldSceneState**) &d3_ActiveScene)->hook->arg,
				0
			);
	}
	d3_UpdateTerrainSeasonTextures();
	((void (*)(int, int)) d3_UpdateSceneDetailLevel)(d3_CurrentFloor, 0);
	d3_FloorFogClampEnabled = 1;
	evt_ActiveContextId = 0;
	d3_FogDistanceScale = 1.0f - (unsigned char) d3_FogDensitySetting * 0.01f;
	d3_UpdateDaylightPhase(&(*(char*) &gm_GameTime));
	if (d3_SceneContextSwitched != 0) {
		d3_PrecacheAllSceneTextures(0);
	}
	else {
		d3_PrecacheAllSceneTextures(1);
	}
}
#if !defined(REBREW_GOLD)
#undef d3_CurrentSeason
#endif
