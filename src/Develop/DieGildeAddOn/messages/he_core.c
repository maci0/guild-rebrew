/* clang-format off */
#include <math.h>
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/client_types.h"
#include "Develop/Units/d3/d3_object.h"
#include <string.h>
#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/client_placement.h"
#include <stdio.h>
#include "Develop/Units/d3/client_scene_loader.h"
#include <ctype.h>
#include <stdlib.h>

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_scene_visit.h"
#endif
#include "Develop/Units/d3/d3_scene_lookup.h"

#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#undef d3_VisitSceneObjects
#endif
/* clang-format on */

#if defined(REBREW_GOLD)
#define NEW_RESOURCE_DISMISS 0
#define BUILD_MESH_FLAG_OFFSET 0x213
#define BUILD_MESH_FLAG_MASK 4
#define BUILD_MESH_CLEAR_MASK 0xfb
/* 1-byte ret no-op handler pushed at +0x1a8; Gold and GoldDETL fold it into a shared no-op. */
#define HE_NOOP_RUN_HANDLER ((handler) d2_NoOp)
#elif defined(REBREW_GOLDDETL)
#define NEW_RESOURCE_DISMISS 2
#define BUILD_MESH_FLAG_OFFSET 0x217
#define BUILD_MESH_FLAG_MASK 1
#define BUILD_MESH_CLEAR_MASK 0xfe
#define HE_NOOP_RUN_HANDLER ((handler) vfs_ResourceShutdownNoop)
#else
#define NEW_RESOURCE_DISMISS 2
#define BUILD_MESH_FLAG_OFFSET 0x217
#define BUILD_MESH_FLAG_MASK 1
#define BUILD_MESH_CLEAR_MASK 0xfe
#define HE_NOOP_RUN_HANDLER he_RunAction0x4dNoop
#endif

#pragma pack(push, 2)
typedef struct {
	int a;
	int b;
	int c;
	short d;
} Cpy14;

#pragma pack(pop)
typedef struct Time Time;

#pragma pack(push, 2)
/* SIZE 0xe */
struct pos14 {
	int a;
	int b;
	int c;
	short d;
};

#pragma pack(pop)
#pragma pack(push, 1)
/* SIZE 0x41 */
struct rec {
	char pad0[0x22];
	unsigned int base;
	char pad26[0x1b];
};

#pragma pack(pop)
/* SIZE 0x21c */
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x174];
	char* who;
	char pad180[0x9c];
};

struct unit;

typedef struct rec_he_RunSuchen rec_he_RunSuchen;

#pragma pack(push, 1)
/* SIZE 0x41 */
struct rec_he_RunSuchen {
	char pad0[0x36];
	unsigned short level;
	char pad38[9];
};

#pragma pack(pop)
#pragma pack(push, 2)
typedef struct {
	int hour;
	int minute;
	int second;
	short extra;
} ACTION_CLOCK14;

#pragma pack(pop)
typedef struct {
	unsigned char kind;
	unsigned char rest[0x24c];
} BuildingProto572ff0;

typedef struct {
	char pad0[4];
	char kind;
	char pad5[3];
	int owner;
	int f0c;
	char pad10[0x18];
	pos14_7f4c00 when;
	char code;
	char pad37[0x21];
	int f58;
	int f5c;
	int f60;
	char pad64[0x3c];
	int fa0;
	char pada4[0x54];
} Msg572ff0;

typedef struct {
	float x;
	int y;
	int z;
} D3_VEC3_BUILD;

typedef struct ObjList {
	int handle;
	void* items[64];
	int count;
} ObjList;

struct list {
	int handle;
	char* e[0x40];
	int count;
};

struct modelent {
	int k[4];
	char name[0x40];
};

/* SIZE 0xc */
struct vec3 {
	float x;
	float y;
	float z;
};

#pragma pack(push, 1)
typedef struct {
	unsigned char unknown00[0x243];
	unsigned int period;
	unsigned char unknown247[6];
} CONSTRUCTION_PROTOTYPE_VIEW;

#pragma pack(pop)
typedef struct {
	int f0;
	int f4;
	int f8;
	char pad[0x14];
	char f20;
	char pad2[3];
} rec24;

/* SIZE 0x7c */
struct req {
	int who;
	char pad4[0x78];
};

typedef void (*handler)(char*);

char* he_StartHandlungSearch(int, ...);
char* he_fn_Handlung(void);
int gm_SearchTable67(int);
void gm_AddTime(void*, int, int, int);
void he_FreeAction(void*);
int gm_GetBuildingTechEffect(char*, int, int);
void cm_RequestCopyEntityData(int, int, int, int);
int gm_CalcElapsedWorkMinutes(Time* start, Time* end, char* building);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
int gm_CompareGameTime(void* first_time, void* second_time);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int gm_GetMsgField(char* objekt, char* eintrag);
char* gm_FindBuildingPrimarySlot(char* objekt);
char* gm_FindBuildingOwner(int objekt);
int gm_eval_SlotVoll(char* objekt, int ware, int menge);
char* gm_LookupEntityRecordById(int id);
int gm_HasActiveSpecialObject(char* objekt, int id);
int gm_HasActiveSpecialObjectOnEntity(char* objekt, int id);
int he_HasZigeunerAction0x9f(char* objekt);
int cm_SendProdObjekt(int objekt, int ware, int menge);
unsigned short gm_RandomMod(int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
void gm_CollectTradeItemsByKind(int);
void d2_CreateActionPopupSlot(char*, int, int, char*, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
OBJECT_INSTANCE* gm_FindRecordById(int);
int cm_SendCopyEntityData(char*);
int gm_CanTradeWithObject(char*, char*);
char* gm_FindCityItemHolder(int);
float gm_GetSeasonPrice(int, unsigned char);
int gm_GetStorageSlotCapacity(char*, int);
int gm_GetSeasonTreasury(char*, unsigned char);
char* cm_GetCommandResult(int);
int d3_CollectUnusedSceneObjects(char*, char*);
int d3_FindNearestSceneObject(char*, char*);
void d3_SelectSceneContext(int, int);
/* SIZE 0xc */
void d3_AnimateObjectTransform(char*, char*, D3_VEC3_BUILD*, int, int);

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, int callback, void* context);
#endif
void d3_SetSubtreeVisible(int, int);
void d3_RemoveSubTreeFromCellTree(int, int);
int d3_LoadObjectFile(char* path, void* stream, char* parent);
void d3_SetNodePosition(char*, struct vec3*);
void d3_SetObjectRotation(char*, float*);

#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
#endif
extern char d3_CurrentSeason;
int d3_InflateObjectTree(int);
int sb_PlayVoice(int, int, int, int, int, int, int);
int evt_FindScriptById(int);
int evt_LoadGfxScript(char*);
void evt_CallScriptFunction(int, int, ...);
int evt_RequestScriptExit(int);
void evt_RunGfxScript(int);
void d3_PopulateQuadtreeNode(int, int);
void d3_TransformPoint(char*, char*, float*);
int rd_ConnectBuildingToSupermap(int sceneObjectArg, int typeIdArg);
void cm_BeginPacketFieldDelta(char* base, int entity_id);
void cm_AppendPacketFieldDelta(int, int, int, void*);
int cm_RequestAllocRaum(unsigned char, int, int, int);
int cm_RequestMoveCredits(int, int, char, int);
void cm_RequestChangeAttribute();
void cm_RequestChangeBits(int, int, int, int, int);
void cm_RequestSysMessage(int, void*);
void sim_PriorityUpdate(void*, int);
int gm_GetSeason(int);
int gm_DebitCityTreasury(int);
void d3_ApplySeasonTextureSet(int);
void d3_CreateEntityFlagPennant(void*);
void d3_UpdateBuildStageMeshes(int);
int d3_CountBuildStageMeshes(char*);
int __ftol(void);
extern void d3_AnimateBuildStage(char* obj, char* buildAction);

#if defined(REBREW_GOLD)
#endif
extern signed char gm_SelectedMissionIndex;
int he_RegisterHandler(int, handler, handler);
extern void d2_NoOp(void);
void he_RunFreieArbeit(char*);
void he_StartGebaeudeBauen(char*);
void he_RunGebaeudeBauen(char*);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* 1-byte ret no-op handler pushed at +0x1a8; Gold and GoldDETL fold it into a shared no-op. */
void he_RunAction0x4dNoop(char*);
#endif

#if !defined(REBREW_GOLD)
void he_FreeActionHandlerThunk(void);
#endif

/* Models by building kind; a zero first kind ends the table. */
struct modelent he_BuildingSceneModels[37] = {
	{{8, 9, 10}, "*bau_BRUNNEN_a.ogr"},
	{{5}, "*bau_BUERGERHAUS_a.ogr"},
	{{17}, "*bau_GEFAENGNIS_a.ogr"},
	{{18, 19}, "*bau_GEFAENGNIS_b.ogr"},
	{{50, 51, 52}, "*bau_HANDWERK_b.ogr"},
	{{33, 34, 35}, "*bau_WIRTSHAUS_a.ogr"},
	{{14, 15, 16}, "*bau_WIRTSHAUS_a.ogr"},
	{{41, 42, 43}, "*bau_WIRTSHAUS_a.ogr"},
	{{26, 27, 28}, "*bau_HANDWERK_d.ogr"},
	{{4, 2}, "*bau_HAUS_a.ogr"},
	{{3, 1}, "*bau_HAUS_a.ogr"},
	{{22}, "*bau_KIRCHE_GROSS_a.ogr"},
	{{20}, "*bau_KIRCHE_KLEIN_a.ogr"},
	{{21}, "*bau_KIRCHE_MITTEL_a.ogr"},
	{{44}, "*bau_STADTWACHE_a.ogr"},
	{{45}, "*bau_STADTWACHE_b.ogr"},
	{{46}, "*bau_STADTWACHE_b.ogr"},
	{{11, 12, 13}, "*bau_STADTWACHE_b.ogr"},
	{{23, 24, 25}, "*bau_WIRTSHAUS_a.ogr"},
	{{47, 48, 49}, "*bau_WIRTSHAUS_a.ogr"},
	{{53, 54, 55}, "*bau_WIRTSHAUS_a.ogr"},
	{{6, 7}, "*bau_WOHNSITZ_GROSS_a.ogr"},
	{{57, 58, 56}, "*bau_ZUNFTHAUS_a.ogr"},
	{{60, 61, 59}, "*bau_ZUNFTHAUS_a.ogr"},
	{{63, 64, 62}, "*bau_ZUNFTHAUS_a.ogr"},
	{{66, 67, 65}, "*bau_ZUNFTHAUS_a.ogr"},
	{{75}, "*bau_DOMIZIL_LANDSITZ.ogr"},
	{{76}, "*bau_DOMIZIL_BURG.ogr"},
	{{77}, "*bau_DOMIZIL_SCHLOSS.ogr"},
	{{84, 85, 86}, "*bau_BRUNNEN_a.ogr"},
	{{81}, "*bau_HANDWERK_SCHNEIDER_a.ogr"},
	{{82, 83}, "*bau_HANDWERK_SCHNEIDER_b.ogr"},
	{{79, 78, 80}, "*bau_ZIGEUNER_ZIGEUNER_a.ogr"},
	{{72}, "*bau_FRIEDHOF_TOTENFELD.ogr"},
	{{73}, "*bau_FRIEDHOF_GOTTESACKER.ogr"},
	{{74}, "*bau_FRIEDHOF_FRIEDHOF.ogr"},
	{{0}, "*bau_HAUS_a.ogr"},
};

#if defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDDETL 0x00402da0 */
int he_ShutdownCoreActionHandlers(void)
{
	return 0;
}
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005710f0 */
int he_EventShutdownPreCoreNoop(void)
{
	return 0;
}

#endif
/* ADDRESS: GOLDDETL 0x005570b0 */
/* ADDRESS: GOLDDE 0x00568aa0 */
void he_CancelEntityActions0x23(char* a)
{
	char* u;

	for (u = he_StartHandlungSearch(1, 0, 0x23); u != 0; u = he_fn_Handlung()) {
		if ((u[0x78] & 3) && ((HE_ACTION_RECORD*) u)->f_b0 == *(int*) (a + 4)) {
			he_AbortActionIfFlag2(u);
		}
	}
}

/* ADDRESS: GOLDTL 0x00571140 */
/* ADDRESS: GOLDDETL 0x005570f0 */
/* ADDRESS: GOLDDE 0x00568ae0 */
/* ADDRESS: GOLD 0x00568d80 */
void he_StartAbbau(char* obj)
{
	int value;
	int id;
	Cpy14* dst;
	char* p;
	double scaled;
	char* table;
	unsigned int index;

	table = lpObjektePROT;
	index = *(unsigned short*) (obj + 0xac);
	value = *(int*) &((OBJECT_PROTOTYPE*) table)[index].value_022;
	*(int*) (obj + 0xb0) = value;
	dst = (Cpy14*) (obj + 0x52);
	*dst = *(Cpy14*) (obj + 0x44);
	*(Cpy14*) (obj + 0x60) = *(Cpy14*) (obj + 0x44);
	*(float*) (obj + 0xb4) = value;
	scaled = ((double (*)(int, int, void*)) gm_CalcAvgEntityFavor)(*(unsigned short*) (obj + 8), 8, obj + 0x8c) - 0.5;
	obj[0xc8] = 0;
	*(float*) (obj + 0xc4) = (scaled * 0.25);
	id = gm_SearchTable67(*(int*) (obj + 0xb8));
	for (p = (char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable));
		 (int) p < ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x65400);
		 p += 0x21c) {
		if (*(int*) (p + 0x17c) == (int) obj) {
			((void (*)(int, int, int, void*)) he_AssignActionSlot)(id, 0, *(unsigned short*) p, obj);
		}
	}
	gm_AddTime(dst, 0, 0, 1);
}

/* ADDRESS: GOLD 0x00568e80 */
/* ADDRESS: GOLDTL 0x00571240 */
/* ADDRESS: GOLDDETL 0x005571f0 */
/* ADDRESS: GOLDDE 0x00568be0 */
void he_RunAbbau(char* self)
{
	char* node;
	float total;
	float prev;
	char* o1;
	char* o2;
	char buf[0x100];
	ENTITY_SLOT* map;
	char* entry;
	OBJECT_INSTANCE* q;
	int i;
	int n;

	map = 0;
	gm_ResolveEntityById((void**) &node, 0, 0, ((HE_ACTION_RECORD*) self)->f_b8);
	if (node == 0) {
		for (i = 0; i < 768; i++) {
			if (*(char**) (((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]) + 0x17c) ==
				self) {
				he_AssignActionSlot(
					0,
					0,
					*(unsigned short*) (((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i])),
					0
				);
			}
		}
		he_FreeAction(self);
		return;
	}
	if (((BUILDING_RECORD*) node)->slot_index.u16 != 0xffff &&
		(char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) +
				((BUILDING_RECORD*) node)->slot_index.u16 * sizeof(ENTITY_RECORD) !=
			gm_CityEntity) {
		map = (ENTITY_SLOT*) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) +
							  ((BUILDING_RECORD*) node)->slot_index.u16 * sizeof(ENTITY_RECORD));
	}
	switch (((HE_ACTION_RECORD*) self)->action_state) {
	case 0:
		((HE_ACTION_RECORD*) self)->action_state += 1;
		return;
	case 1:
		if (((HE_ACTION_RECORD*) self)->f_14 == 0 && ((HE_ACTION_RECORD*) self)->f_18 == 0) {
			((HE_ACTION_RECORD*) self)->action_state = 2;
			return;
		}
		gm_ResolveEntityById((void**) &node, 0, 0, ((HE_ACTION_RECORD*) self)->f_b8);
		total = gm_GetBuildingTechEffect(node, 1, 1) * 0.01 + 1.0;
		if (((HE_ACTION_RECORD*) self)->f_c8.u8 >= 0x3c) {
			for (i = 0; i < 8; i++) {
				if (map == 0) {
					goto skip_map;
				}
				if (((int*) (self + 0x8c))[i] != -1) {
					n = ((BUILDING_RECORD*) node)->work_intensity_level;
					if (n != 2) {
						cm_RequestCopyEntityData(map->entity_id.s32, ((int*) (self + 0x8c))[i], 2 - n, 0);
					}
				}
			}
			((HE_ACTION_RECORD*) self)->f_c4.f32 =
				((((double (*)(int, int, char*)) gm_CalcAvgEntityFavor)(map->entity_index.u16, 8, self + 0x8c) - 0.5) *
				 0.25);
		skip_map:
			((HE_ACTION_RECORD*) self)->f_c8.u8 = 0;
		}
		n = ((int (*)(char*, char*, int)) gm_CalcElapsedWorkMinutes)(self + 0x60, ((char*) &gm_ClockTimestampNow), 0);
		if (n > 0) {
			((HE_ACTION_RECORD*) self)->f_c8.u8 += n;
		}
		total = total + ((HE_ACTION_RECORD*) self)->f_c4.f32;
		if (gm_CompareGameTime(self + 0x52, ((char*) &gm_ClockTimestampNow)) >= 0) {
			return;
		}
		do {
			entry = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[((HE_ACTION_RECORD*) self)->f_ac.u16]);
			prev = ((HE_ACTION_RECORD*) self)->f_b0;
			n = ((int (*)(char*, char*, int)) gm_CalcElapsedWorkMinutes)(self + 0x60, self + 0x52, 0) *
				(((HE_ACTION_RECORD*) self)->f_18 + ((HE_ACTION_RECORD*) self)->f_14 * 2);
			((HE_ACTION_RECORD*) self)->f_b0 = (prev - n * total);
			while (((HE_ACTION_RECORD*) self)->f_b0 <= 0) {
				gm_ResolveEntityById(0, (void**) &o1, 0, ((HE_ACTION_RECORD*) self)->f_bc);
				q = gm_QueryEntities(((OBJECT_INSTANCE*) o1)->children, 1, 0, ((HE_ACTION_RECORD*) self)->f_ac.u16);
				gm_ResolveEntityById(0, (void**) &o2, 0, ((HE_ACTION_RECORD*) self)->f_c0);
				if (q == 0) {
					io_FormatTextBuffer(buf, 0x1bb7, ((HE_ACTION_RECORD*) self)->f_ac.u16 * 2 + 0x9a8, node);
					he_MessageBoxQuickjump(
						*(int*) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) +
								 ((HE_ACTION_RECORD*) self)->house * sizeof(ENTITY_RECORD) + 4),
						-1,
						buf,
						0,
						0x5f1,
						((BUILDING_RECORD*) node)->entity_id.s32,
						-1,
						0,
						"_NACHRICHTEN_HS_07"
					);
					for (i = 0; i < 768; i++) {
						if (*(char**) (((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]) +
									   0x17c) == self) {
							((void (*)(char*, int, int, int)) he_AssignActionSlot)(
								node,
								0,
								*(unsigned short*) ((
									(char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]
								)),
								0
							);
						}
					}
					he_FreeAction(self);
					return;
				}
				n = ((OBJECT_PROTOTYPE*) entry)->value_036;
				if (n >= q->quantity) {
					n = q->quantity;
				}
				cm_SendSellObjekt(
					((HE_ACTION_RECORD*) self)->f_c0,
					((HE_ACTION_RECORD*) self)->f_bc,
					((HE_ACTION_RECORD*) self)->f_ac.u16,
					n,
					gm_ActiveTownIndex,
					0
				);
				((HE_ACTION_RECORD*) self)->f_b0 += *(int*) &((OBJECT_PROTOTYPE*) entry)->value_022;
				((HE_ACTION_RECORD*) self)->f_b4.f32 = ((HE_ACTION_RECORD*) self)->f_b0;
			}
			*(pos14_7f4c00*) (self + 0x60) = *(pos14_7f4c00*) (self + 0x52);
			gm_AddTime(self + 0x52, 0, 0, 5);
		} while (gm_CompareGameTime(self + 0x52, ((char*) &gm_ClockTimestampNow)) < 0);
		return;
	case 2:
		if (((HE_ACTION_RECORD*) self)->f_14 > 0 || ((HE_ACTION_RECORD*) self)->f_18 > 0) {
			((HE_ACTION_RECORD*) self)->action_state = 1;
			return;
		}
		gm_ResolveEntityById((void**) &node, 0, 0, ((HE_ACTION_RECORD*) self)->f_b8);
		if (node == 0) {
			((HE_ACTION_RECORD*) self)->action_state = -1;
			return;
		}
		for (i = 0; i < 768; i++) {
			if (*(char**) (((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]) + 0x17c) ==
				self) {
				((void (*)(char*, int, int, int)) he_AssignActionSlot)(
					node,
					0,
					*(unsigned short*) (((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i])),
					0
				);
			}
		}
		he_FreeAction(self);
		return;
	case -2:
	case -1:
		for (i = 0; i < 768; i++) {
			if (*(char**) (((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]) + 0x17c) ==
				self) {
				he_AssignActionSlot(
					0,
					0,
					*(unsigned short*) (((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i])),
					0
				);
			}
		}
		he_FreeAction(self);
		return;
	}
}

/* ADDRESS: GOLDDETL 0x005576d0 */
/* ADDRESS: GOLDDE 0x005690c0 */
void he_AllocProduktion(char* e)
{
	char buf[0x200];
	char* g;
	char* r;
	float v;
	int i;

	if (*(unsigned short*) (e + 8) == 0xffff) {
		g = (char*) gm_SearchTable67(*(int*) (e + 0xbc));
		if (g != 0) {
			io_FormatTextBuffer(buf, (int) "he_AllocProduktion(): geb:%G", g);
		}
	}
	r = (char*) gm_SearchTable67(*(int*) (e + 0xbc));
	v = ((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) (e + 0xac)].value_022;
	*(struct pos14*) (e + 0x52) = *(struct pos14*) (e + 0x44);
	*(struct pos14*) (e + 0x60) = *(struct pos14*) (e + 0x44);
	*(float*) (e + 0xb4) = v;
	*(float*) (e + 0xb8) = v;
	gm_AddTime((struct pos14*) (e + 0x52), 0, 0, 1);
	*(int*) (e + 0xc4) = -1;
	*(int*) (e + 0xc8) = 0;
	for (i = 0; i < 768; i++) {
		if ((*(char**) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].assigned_action) ==
			e) {
			((void (*)(char*, int, int, char*)) he_AssignActionSlot)(
				r,
				0,
				(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_index),
				e
			);
		}
	}
	*(float*) (e + 0xcc) = (gm_CalcAvgEntityFavor(*(unsigned short*) (e + 8), 8, (int*) (e + 0x8c)) - 0.5) * 0.25;
	*(float*) (e + 0xd4) = 1.0f;
}

/* Field offsets and names below are inferred from the complete native body.
 * The original event type and its complete allocation remain unresolved. */
/* ADDRESS: GOLD 0x005694b0 */
/* ADDRESS: GOLDDETL 0x00557820 */
/* ADDRESS: GOLDDE 0x00569210 */
/* ADDRESS: GOLDTL 0x00571870 */
void he_RunProduktion(char* action)
{
	BUILDING_RECORD* gebaeude;
	OBJECT_INSTANCE* lager;
	char* haus;
	char* haushalt;
	char* arbeiter;
	unsigned char* typ;
	unsigned short* eintrag;
	char* rezept;
	struct unit* nachricht;
	int anzahl;
	pos14_7f4c00* naechste_zeit;
	char bild[260];
	char text[1024];
	char debug[512];
	float leistung;
	float arbeitsleistung;
	float summe;
	float dauer;
	int i;
	int* arbeiter_id;
	int differenz;
	int produziert;
	int nachricht_typ;

	bild[0] = 0;
	if (((HE_ACTION_RECORD*) action)->house == 0xffff) {
		gebaeude = (BUILDING_RECORD*) gm_SearchTable67(((HE_ACTION_RECORD*) action)->f_bc);
		if (gebaeude != 0) {
			io_FormatTextBuffer(debug, (int) "he_RunProduktion(): geb:%G", gebaeude);
		}
	}
	else {
		switch (((HE_ACTION_RECORD*) action)->action_state) {
		case 1:
			if (((HE_ACTION_RECORD*) action)->f_14 <= 0 && ((HE_ACTION_RECORD*) action)->f_18 <= 0) {
				((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
				return;
			}
			if (((HE_ACTION_RECORD*) action)->f_c4.s32 != -1) {
				if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) action)->f_c4.s32)) {
					return;
				}
				gm_ResolveEntityById((void**) &gebaeude, 0, 0, ((HE_ACTION_RECORD*) action)->f_bc);
				if (gebaeude == 0) {
					((HE_ACTION_RECORD*) action)->action_state = -1;
					return;
				}
				typ = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[gebaeude->type.u8];
				if (cm_GetCommandStatus(((HE_ACTION_RECORD*) action)->f_c4.s32) == 2) {
					haushalt = 0;
					bild[0] = 0;
					haus = gm_FindBuildingOwner((int) gebaeude);
					for (arbeiter = ((char*) spiel_ActorSlots.gm_EntitySlotTable);
						 (int) arbeiter <
						 (int) ((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[768]);
						 arbeiter += sizeof(ENTITY_RECORD)) {
						if (*(char**) (arbeiter + 0x17c) == action) {
							haushalt = arbeiter;
						}
					}
					if (haushalt == 0 || (haus != 0 && (haus[0x1b4] & 1)) || ((HE_ACTION_RECORD*) action)->f_c8.s32) {
						goto warten;
					}
					gm_ResolveEntityById(0, (void**) &lager, 0, ((HE_ACTION_RECORD*) action)->f_c0);
					haushalt = gm_FindBuildingPrimarySlot((char*) gebaeude);
					if (gm_QueryEntities(lager->children, 1, 0, ((HE_ACTION_RECORD*) action)->f_ac.u16) != 0 &&
						!gm_eval_SlotVoll((char*) lager, ((HE_ACTION_RECORD*) action)->f_ac.u16, 1)) {
						io_FormatTextBuffer(text, 0x1bb3, gebaeude, ((HE_ACTION_RECORD*) action)->f_ac.u16 * 2 + 0x9a8);
						strcpy(bild, "_NACHRICHTEN_HS_04");
					}
					else if (!gm_eval_SlotVoll((char*) lager, ((HE_ACTION_RECORD*) action)->f_ac.u16, 1)) {
						io_FormatTextBuffer(text, 0x1bb4, gebaeude, ((HE_ACTION_RECORD*) action)->f_ac.u16 * 2 + 0x9a8);
						strcpy(bild, "_NACHRICHTEN_HS_05");
					}
					else {
						if (command_StatusBlock.cm_CommandStatusQueue[((HE_ACTION_RECORD*) action)->f_c4.s32].f1 != 8) {
							goto warten;
						}
						io_FormatTextBuffer(text, 0x1bb2, gebaeude, ((HE_ACTION_RECORD*) action)->f_ac.u16 * 2 + 0x9a8);
						if (*typ == 7) {
							strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_01");
						}
						else if (*typ == 8) {
							strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_03");
						}
						else if (*typ == 11) {
							strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_05");
						}
						else if (*typ == 12) {
							strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_07");
						}
						else if (*typ == 13) {
							strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_09");
						}
						else if (*typ == 14) {
							strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_11");
						}
						else if (*typ == 18) {
							strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_13");
						}
						else if (*typ == 20) {
							strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_15");
						}
						else if (*typ == 21) {
							strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_17");
						}
						else if (*typ == 22) {
							strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_19");
						}
						else if (*typ == 30) {
							strcpy(bild, "_NACHRICHTEN_DOMIZIL_02");
						}
						else if (*typ == 32 || *typ == 31 || *typ == 29) {
							strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_20");
						}
					}
					if (*(unsigned char*) ((char*) &(
											   (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
										   )[gebaeude->slot_index.u16] +
										   2) == 6 ||
						*(unsigned char*) ((char*) &(
											   (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
										   )[gebaeude->slot_index.u16] +
										   2) == 7) {
						nachricht_typ = 0x5f1;
						haus = gm_FindBuildingOwner((int) gebaeude);
						if (haus != 0 && (haus[0x1b4] & 1)) {
							nachricht_typ = 0x60d;
						}
						if (bild[0]) {
							he_MessageBoxQuickjump(
								*(int*) ((char*) &(
											 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
										 )[gebaeude->slot_index.u16] +
										 4),
								((HE_ACTION_RECORD*) action)->serial,
								text,
								0,
								nachricht_typ,
								gebaeude->entity_id.s32,
								*(int*) (haushalt + 2),
								0,
								bild
							);
						}
						else {
							he_MessageBoxQuickjump(
								*(int*) ((char*) &(
											 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
										 )[gebaeude->slot_index.u16] +
										 4),
								((HE_ACTION_RECORD*) action)->serial,
								text,
								0,
								nachricht_typ,
								gebaeude->entity_id.s32,
								*(int*) (haushalt + 2),
								0,
								0
							);
						}
					}
					if (gebaeude != 0 && gebaeude->smoke_script_id != -1) {
						cm_RequestUpdateBuildingSmoke(gebaeude->entity_id.s32);
					}
					((HE_ACTION_RECORD*) action)->f_c8.s32 = 1;
				warten:
					((HE_ACTION_RECORD*) action)->f_c4.s32 = -1;
					gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 5, 0);
					return;
				}
			}
			gm_ResolveEntityById((void**) &gebaeude, 0, 0, ((HE_ACTION_RECORD*) action)->f_bc);
			if (gebaeude == 0) {
				((HE_ACTION_RECORD*) action)->action_state = -1;
				return;
			}
			if (gebaeude->smoke_script_id == -1) {
				cm_RequestUpdateBuildingSmoke(gebaeude->entity_id.s32);
			}
			typ = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[gebaeude->type.u8];
			leistung = gm_GetBuildingTechEffect((unsigned char*) gebaeude, 1, 1) * 0.01 + 1.0;
			haus = gm_FindBuildingOwner((int) gebaeude);
			if (haus == 0) {
				haus =
					(char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gebaeude->slot_index.u16];
			}
			leistung = leistung + ((haus[2] == 6 || haus[2] == 7)
									   ? (float) (((ENTITY_SLOT*) haus)->slot_name.u8[1] * (1.0 / 1008.0))
									   : 0.0f);
			if ((gebaeude->state_flags.c[0] & 0x20) && gm_HasActiveSpecialObjectOnEntity((char*) gebaeude, 0x178)) {
				leistung *= 0.5;
			}
			if (((HE_ACTION_RECORD*) action)->f_d0.u8[0] >= 60) {
				anzahl = 0;
				summe = 0.0f;
				arbeiter_id = (int*) (action + 0x8c);
				for (i = 8; i != 0; --i, ++arbeiter_id) {
					if (*arbeiter_id != -1) {
						if (gebaeude->work_intensity_level != 2) {
							cm_RequestCopyEntityData(
								*(int*) ((char*) &(
											 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
										 )[gebaeude->slot_index.u16] +
										 4),
								*arbeiter_id,
								2 - gebaeude->work_intensity_level,
								0
							);
						}
						arbeiter = gm_LookupEntityRecordById(*arbeiter_id);
						if (arbeiter != 0) {
							arbeitsleistung = gm_GetEntityHealthRatio(arbeiter);
							if (arbeiter[0x165] == 27 || arbeiter[0x165] == 28) {
								dauer = gm_GetEntitySkill(arbeiter, 1);
								arbeitsleistung = (dauer + 0.5) * arbeitsleistung;
								if (arbeiter[0x1b4] & 1) {
									arbeitsleistung = 0.01f;
								}
							}
							if (arbeiter[0x1cc] & 4) {
								arbeitsleistung =
									ahm_CalcRecipeProductivityBonus(arbeiter, ((HE_ACTION_RECORD*) action)->f_ac.u16) *
									arbeitsleistung;
							}
							if (gm_HasActiveSpecialObject(
									(char*) &(
										(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
									)[gebaeude->slot_index.u16],
									0x2ba
								)) {
								arbeitsleistung *= 1.25f;
							}
							summe += arbeitsleistung;
						}
						++anzahl;
					}
				}
				if (anzahl != 0) {
					*(float*) (action + 0xd4) = summe / anzahl;
					if (he_HasZigeunerAction0x9f((char*) &(
							(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[gebaeude->slot_index.u16])) {
						*(float*) (action + 0xd4) *= 0.9f;
					}
				}
				gm_CountBuildingWorkers(action);
				((HE_ACTION_RECORD*) action)->f_cc.f32 =
					(gm_CalcAvgEntityFavor(gebaeude->slot_index.u16, 8, (int*) (action + 0x8c)) - 0.5) * 0.25;
				action[0xd0] = 0;
			}
			differenz = ((int (*)(pos14_7f4c00*, pos14_7f4c00*, int))
							 gm_CalcElapsedWorkMinutes)((pos14_7f4c00*) (action + 0x60), &gm_ClockTimestampNow, 0);
			if (differenz > 0) {
				action[0xd0] += differenz;
			}
			if (gebaeude->state_flags.c[1] & 0x10) {
				leistung += 0.1f;
			}
			leistung =
				(leistung + ((HE_ACTION_RECORD*) action)->f_cc.f32 + (gebaeude->work_intensity_level - 2) * 0.1) *
				*(float*) (action + 0xd4);
			if (!gm_ResolveEntityById(0, (void**) &lager, 0, ((HE_ACTION_RECORD*) action)->f_c0) ||
				(lager->type.s16 != 0x2a && lager->type.s16 != 0x116)) {
				break;
			}
			if (gm_QueryEntities(lager->children, 1, 0, ((HE_ACTION_RECORD*) action)->f_ac.u16) != 0 &&
				!gm_eval_SlotVoll((char*) lager, ((HE_ACTION_RECORD*) action)->f_ac.u16, 1)) {
				io_FormatTextBuffer(text, 0x1bb3, gebaeude, ((HE_ACTION_RECORD*) action)->f_ac.u16 * 2 + 0x9a8);
				strcpy(bild, "_NACHRICHTEN_HS_04");
			}
			else if (!gm_eval_SlotVoll((char*) lager, ((HE_ACTION_RECORD*) action)->f_ac.u16, 1)) {
				io_FormatTextBuffer(text, 0x1bb4, gebaeude, ((HE_ACTION_RECORD*) action)->f_ac.u16 * 2 + 0x9a8);
				strcpy(bild, "_NACHRICHTEN_HS_05");
			}
			else {
				rezept = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[((HE_ACTION_RECORD*) action)->f_ac.u16];
				for (i = 0; i < 4; ++i) {
					if (*(unsigned short*) (rezept + 0x2e + i * 2) != 0) {
						eintrag = (unsigned short*)
							gm_QueryEntities(lager->children, 1, 0, *(unsigned short*) (rezept + 0x2e + i * 2));
						if (eintrag == 0 || gm_GetMsgField((char*) lager, (char*) eintrag) <
												*(unsigned short*) (rezept + 0x26 + i * 2)) {
							io_FormatTextBuffer(
								text,
								0x1bb2,
								gebaeude,
								((HE_ACTION_RECORD*) action)->f_ac.u16 * 2 + 0x9a8
							);
							if (*typ == 7) {
								strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_01");
							}
							else if (*typ == 8) {
								strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_03");
							}
							else if (*typ == 11) {
								strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_05");
							}
							else if (*typ == 12) {
								strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_07");
							}
							else if (*typ == 13) {
								strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_09");
							}
							else if (*typ == 14) {
								strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_11");
							}
							else if (*typ == 18) {
								strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_13");
							}
							else if (*typ == 20) {
								strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_15");
							}
							else if (*typ == 21) {
								strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_17");
							}
							else if (*typ == 22) {
								strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_19");
							}
							else if (*typ == 32 || *typ == 31 || *typ == 29) {
								strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_20");
							}
							goto mangel;
						}
					}
				}
				if (((HE_ACTION_RECORD*) action)->f_c8.s32) {
					nachricht =
						(struct unit*) he_StartHandlungSearch(2, 0, 0x11, 3, ((HE_ACTION_RECORD*) action)->serial);
					if (nachricht != 0) {
						he_FreeAction(nachricht);
					}
					((HE_ACTION_RECORD*) action)->f_c8.s32 = 0;
					if (((HE_ACTION_RECORD*) action)->event_gfx_slot.ip != 0) {
						d3_FreeEventGfxSlot(((HE_ACTION_RECORD*) action)->event_gfx_slot.ip);
						((HE_ACTION_RECORD*) action)->event_gfx_slot.ip = 0;
					}
					*(pos14_7f4c00*) (action + 0x60) = *(pos14_7f4c00*) (action + 0x52);
				}
				naechste_zeit = (pos14_7f4c00*) (action + 0x52);
				if (gm_CompareGameTime(naechste_zeit, &gm_ClockTimestampNow) >= 0) {
					return;
				}
				do {
					rezept = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[((HE_ACTION_RECORD*) action)->f_ac.u16]);
					dauer = ((int (*)(pos14_7f4c00*, pos14_7f4c00*, int))
								 gm_CalcElapsedWorkMinutes)((pos14_7f4c00*) (action + 0x60), naechste_zeit, 0);
					produziert = 0;
					((HE_ACTION_RECORD*) action)->f_b4.f32 -=
						dauer * (((HE_ACTION_RECORD*) action)->f_14 * 1.3f + ((HE_ACTION_RECORD*) action)->f_18) *
						leistung;
					if (((HE_ACTION_RECORD*) action)->f_b4.f32 <= 0.0f) {
						do {
							++produziert;
							((HE_ACTION_RECORD*) action)->f_b4.f32 += ((OBJECT_PROTOTYPE*) rezept)->value_022;
							*(float*) (action + 0xb8) = ((HE_ACTION_RECORD*) action)->f_b4.f32;
						} while (((HE_ACTION_RECORD*) action)->f_b4.f32 <= 0.0f);
						if (produziert != 0) {
							((HE_ACTION_RECORD*) action)->f_c4.s32 = cm_SendProdObjekt(
								((HE_ACTION_RECORD*) action)->f_c0,
								((HE_ACTION_RECORD*) action)->f_ac.u16,
								produziert
							);
							goto lager_done;
						}
					}
					if (((HE_ACTION_RECORD*) action)->f_c4.s32 == -1 &&
						gm_QueryEntities(lager->children, 1, 0, ((HE_ACTION_RECORD*) action)->f_ac.u16) == 0) {
						((HE_ACTION_RECORD*) action)->f_c4.s32 = cm_SendSellObjekt(
							lager->entity_id.s32,
							-1,
							((HE_ACTION_RECORD*) action)->f_ac.u16,
							0,
							gm_ActiveTownIndex,
							0
						);
					}
				lager_done:
					*(pos14_7f4c00*) (action + 0x60) = *naechste_zeit;
					gm_AddTime(naechste_zeit, 0, 1, 0);
				} while (gm_CompareGameTime(naechste_zeit, &gm_ClockTimestampNow) < 0);
				return;
			}
		mangel:
			haushalt = gm_FindBuildingPrimarySlot((char*) gebaeude);
			if (!((HE_ACTION_RECORD*) action)->f_c8.s32 &&
				(*(unsigned char*) ((char*) &(
										(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
									)[gebaeude->slot_index.u16] +
									2) == 6 ||
				 *(unsigned char*) ((char*) &(
										(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
									)[gebaeude->slot_index.u16] +
									2) == 7)) {
				nachricht_typ = 0x5f1;
				haus = gm_FindBuildingOwner((int) gebaeude);
				if (haus != 0 && (haus[0x1b4] & 1)) {
					nachricht_typ = 0x60d;
				}
				if (haushalt != 0) {
					he_MessageBoxQuickjump(
						*(int*) ((char*) &(
									 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								 )[gebaeude->slot_index.u16] +
								 4),
						((HE_ACTION_RECORD*) action)->serial,
						text,
						0,
						nachricht_typ,
						gebaeude->entity_id.s32,
						*(int*) (haushalt + 2),
						0,
						bild
					);
				}
				else {
					he_MessageBoxQuickjump(
						*(int*) ((char*) &(
									 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								 )[gebaeude->slot_index.u16] +
								 4),
						((HE_ACTION_RECORD*) action)->serial,
						text,
						0,
						nachricht_typ,
						gebaeude->entity_id.s32,
						-1,
						0,
						bild
					);
				}
			}
			if (gebaeude != 0 && !((HE_ACTION_RECORD*) action)->f_c8.s32 && gebaeude->smoke_script_id != -1) {
				cm_RequestUpdateBuildingSmoke(gebaeude->entity_id.s32);
			}
			((HE_ACTION_RECORD*) action)->f_c8.s32 = 1;
			((HE_ACTION_RECORD*) action)->f_c4.s32 = -1;
			gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 5, 0);
			*(pos14_7f4c00*) (action + 0x60) = *(pos14_7f4c00*) (action + 0x52);
			return;
		case 0:
			((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
			return;
		case 2:
			if (((HE_ACTION_RECORD*) action)->f_14 > 0 || ((HE_ACTION_RECORD*) action)->f_18 > 0) {
				((HE_ACTION_RECORD*) action)->action_state = 1;
				return;
			}
			gm_ResolveEntityById((void**) &gebaeude, 0, 0, ((HE_ACTION_RECORD*) action)->f_bc);
			if (gebaeude == 0) {
				((HE_ACTION_RECORD*) action)->action_state = -1;
				return;
			}
			for (arbeiter = ((char*) spiel_ActorSlots.gm_EntitySlotTable);
				 (int) arbeiter <
				 (int) ((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[768]);
				 arbeiter += sizeof(ENTITY_RECORD)) {
				if (*(char**) (arbeiter + 0x17c) == action) {
					((void (*)(char* objekt, int a, int besitzer, char* ereignis))
						 he_AssignActionSlot)((char*) gebaeude, 0, *(unsigned short*) arbeiter, 0);
				}
			}
			if (gebaeude != 0) {
				cm_RequestUpdateBuildingSmoke(gebaeude->entity_id.s32);
			}
			he_FreeAction((struct unit*) action);
			return;
		case -2:
		case -1:
			gm_ResolveEntityById((void**) &gebaeude, 0, 0, ((HE_ACTION_RECORD*) action)->f_bc);
			if (gebaeude != 0) {
				cm_RequestUpdateBuildingSmoke(gebaeude->entity_id.s32);
			}
			for (arbeiter = ((char*) spiel_ActorSlots.gm_EntitySlotTable);
				 (int) arbeiter <
				 (int) ((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[768]);
				 arbeiter += sizeof(ENTITY_RECORD)) {
				if (*(char**) (arbeiter + 0x17c) == action) {
					he_AssignActionSlot(0, 0, *(unsigned short*) arbeiter, 0);
				}
			}
			break;
		default:
			return;
		}
	}
	he_FreeAction((struct unit*) action);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0000572760 */
void he_FreeActionThunk(void)
{
	((void (*)(void)) he_FreeAction)();
}
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00572770 */
void he_RunFreieArbeit(char* action)
{
}

#endif
/* ADDRESS: GOLDDETL 0x00558710 */
/* ADDRESS: GOLDDE 0x0056a100 */
void he_StartSuchen(char* o)
{
	*(pos14_7f4c00*) (o + 0x52) = *(pos14_7f4c00*) (o + 0x44);
	*(pos14_7f4c00*) (o + 0x60) = *(pos14_7f4c00*) (o + 0x44);
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 4, gm_RandomMod(0x3c), 0);
}

/* ADDRESS: GOLDDETL 0x00558780 */
/* ADDRESS: GOLDDE 0x0056a170 */
void he_RunSuchen(char* e)
{
	BUILDING_RECORD* r;
	char buf[0x200];
	OBJECT_PROTOTYPE* p;
	int amt;
	int i;

	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		((HE_ACTION_RECORD*) e)->action_state = ((HE_ACTION_RECORD*) e)->action_state + 1;
		return;
	case 1:
		if (((HE_ACTION_RECORD*) e)->f_14 == 0 && ((HE_ACTION_RECORD*) e)->f_18 == 0) {
			break;
		}
		if (gm_CompareGameTime((pos14_7f4c00*) (e + 0x52), &gm_ClockTimestampNow) >= 0) {
			return;
		}
		gm_ResolveEntityById((void**) (&r), 0, 0, ((HE_ACTION_RECORD*) e)->f_b0);
		if (r == 0) {
			((HE_ACTION_RECORD*) e)->action_state = -1;
			return;
		}
		p = &((OBJECT_PROTOTYPE*) lpObjektePROT)[((HE_ACTION_RECORD*) e)->f_ac.u16];
		amt = (((unsigned short (*)(unsigned short)) gm_RandomMod)((p->value_036 * 40)) + p->value_036 * 40) *
			  (((HE_ACTION_RECORD*) e)->f_18 + ((HE_ACTION_RECORD*) e)->f_14);
		cm_SendSellObjekt(
			((HE_ACTION_RECORD*) e)->f_b4.s32,
			-1,
			((HE_ACTION_RECORD*) e)->f_ac.u16,
			amt,
			gm_ActiveTownIndex,
			0
		);
		io_FormatTextBuffer(buf, 0x1bb8, ((HE_ACTION_RECORD*) e)->f_ac.u16 * 2 + 0x9a8, r, amt);
		he_MessageBoxQuickjump(
			(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r->slot_index.u16].entity_id),
			-1,
			buf,
			0,
			0x5f1,
			r->entity_id.s32,
			-1,
			0,
			"_NACHRICHTEN_HS_08"
		);
		for (i = 0; i < 768; i++) {
			if ((*(char**) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].assigned_action) ==
				e) {
				((void (*)(char*, int, int, int)) he_AssignActionSlot)(
					(char*) r,
					0,
					(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_index),
					0
				);
			}
		}
		he_FreeAction(e);
		return;
	case -2:
	case -1:
		for (i = 0; i < 768; i++) {
			if ((*(char**) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].assigned_action) ==
				e) {
				he_AssignActionSlot(
					0,
					0,
					(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_index),
					0
				);
			}
		}
		break;
	default:
		return;
	}
	he_FreeAction(e);
}

/* ADDRESS: GOLD 0x0056a600 */
/* ADDRESS: GOLDTL 0x005729e0 */
/* ADDRESS: GOLDDETL 0x00558970 */
/* ADDRESS: GOLDDE 0x0056a360 */
void he_StartResourceSuchen(char* p)
{
	*(ACTION_CLOCK14*) (p + 0x52) = *(ACTION_CLOCK14*) (p + 0x44);
	*(ACTION_CLOCK14*) (p + 0x60) = *(ACTION_CLOCK14*) (p + 0x44);
	gm_AddTime(p + 0x52, 7, (gm_RandomMod(0x1e) & 0xffff) + 0x1e, 0);
}

/* Advances a message action through its states, resolves the sender entity
 * and updates the message-table entry it belongs to. */
/* ADDRESS: GOLDTL 0x00572a50 */
/* ADDRESS: GOLDDETL 0x005589e0 */
/* ADDRESS: GOLDDE 0x0056a3d0 */
void he_RunResourceSuchen(char* obj)
{
	BUILDING_RECORD* ref1;
	OBJECT_INSTANCE* ref2;
	int count;
	char msg[0x200];
	OBJECT_INSTANCE* ent;
	char* rec;
	unsigned short* p;
	int off;
	int more;
	int n;
	int total;

	switch (((HE_ACTION_RECORD*) obj)->action_state) {
	case 0:
		((HE_ACTION_RECORD*) obj)->action_state = ((HE_ACTION_RECORD*) obj)->action_state + 1;
		return;
	case 1:
		if (((HE_ACTION_RECORD*) obj)->f_14 != 0 || ((HE_ACTION_RECORD*) obj)->f_18 != 0) {
			if (gm_CompareGameTime(obj + 0x52, &gm_ClockTimestampNow) >= 0) {
				return;
			}
			gm_ResolveEntityById((void**) &ref1, 0, 0, ((HE_ACTION_RECORD*) obj)->f_ac.s32);
			if (ref1 == 0) {
				((HE_ACTION_RECORD*) obj)->action_state = -1;
				return;
			}
			gm_ResolveEntityById(0, (void**) &ref2, 0, ((HE_ACTION_RECORD*) obj)->f_b0);
			ent = (OBJECT_INSTANCE*) gm_QueryEntities(ref2->children, 1, 4, 0x17);
			while (ent != 0) {
				if (ent->quantity == 1) {
					break;
				}
				ent = gm_NextEntityQueryMatch();
			}
			if (ent != 0) {
				cm_SendSellObjekt(ref2->entity_id.s32, -1, ent->type.u16, 1, gm_ActiveTownIndex, 0);
				gm_CollectTradeItemsByKind((int) ref1);
				for (count = 0; count < (int) gm_CollectedTradeItemCount; count++) {
					n = spiel_DiplomacyRecords.gm_CollectedTradeItemIds[count];
					rec = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[n]);
					if (*rec == 0x17) {
						continue;
					}
					more = 1;
					off = 0;
					p = ((OBJECT_PROTOTYPE*) rec)->ingredient_ids;
					do {
						if (off >= 4) {
							if (more) {
								cm_SendSellObjekt(
									ref2->entity_id.s32,
									-1,
									spiel_DiplomacyRecords.gm_CollectedTradeItemIds[count],
									3,
									gm_ActiveTownIndex,
									0
								);
							}
							break;
						}
						if (*p != 0 && *p != ent->type.u16) {
							rec = (char*) gm_QueryEntities(ref2->children, 1, 0, *p);
							if (rec == 0 || *(int*) (rec + 0xe) < 2) {
								more = 0;
							}
						}
						off++;
						p++;
					} while (more);
				}
				rec = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[ent->type.u16]);
				total =
					(((unsigned short (*)(unsigned short)) gm_RandomMod)(((OBJECT_PROTOTYPE*) rec)->value_036 * 0x1e) +
					 ((OBJECT_PROTOTYPE*) rec)->value_036 * 0x1e) *
					(((HE_ACTION_RECORD*) obj)->f_18 + ((HE_ACTION_RECORD*) obj)->f_14);
				cm_SendSellObjekt(((HE_ACTION_RECORD*) obj)->f_b4.s32, -1, ent->type.u16, total, gm_ActiveTownIndex, 0);
				io_FormatTextBuffer(msg, 0x1bb8, ent->type.u16 * 2 + 0x9a8, (int) ref1, total);
				he_MessageBoxQuickjump(
					*(int*) (((char*) &(
								 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							 )[ref1->slot_index.u16]) +
							 4),
					-1,
					msg,
					0,
					0x5f1,
					ref1->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_08"
				);
			}
			for (p = (unsigned short*) ((int) &gm_ClockTimestampNow + 0xa0);
				 (int) p < ((int) &gm_ClockTimestampNow + 0x654a0);
				 p += 0x10e) {
				if (*(int*) ((char*) p + 0x17c) == (int) obj) {
					((void (*)(int, int, int, int)) he_AssignActionSlot)((int) ref1, 0, *p, 0);
				}
			}
			he_FreeAction(obj);
			return;
		}
		break;
	case -2:
	case -1:
		for (p = (unsigned short*) ((int) &gm_ClockTimestampNow + 0xa0);
			 (int) p < ((int) &gm_ClockTimestampNow + 0x654a0);
			 p += 0x10e) {
			if (*(int*) ((char*) p + 0x17c) == (int) obj) {
				he_AssignActionSlot(0, 0, *p, 0);
			}
		}
		break;
	default:
		return;
	}
	he_FreeAction(obj);
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00572d90 */
void he_StartVorkommenGefundenMsg(void)
{
}

#endif
/* ADDRESS: GOLDDETL 0x00558d20 */
/* ADDRESS: GOLDDE 0x0056a710 */
void he_RunNeueVorkommenSuchen(char* e)
{
	int id;

	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		id = ((HE_ACTION_RECORD*) e)->f_ac.s32;
		d2_CreateActionPopupSlot(e, 0, 0, "Misc\\EventMessagebox", 0x5f2);
		d2_SetForm(*(int*) (*(char**) (e + 0x74) + 8), 0);
		io_AppendText("HE_NEUE_VORKOMMEN_SUCHEN_MSG: Ich bin ein Bug !!! %s gefunden!!", id * 2 + 0x9a8);
		((HE_ACTION_RECORD*) e)->action_state = ((HE_ACTION_RECORD*) e)->action_state + 1;
		return;
	case 1:
		if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (*(char**) (e + 0x74) + 8) ||
			d2_MouseInputTables.d2_DialogButtonAction == -1 ||
			d2_MouseInputTables.d2_DialogButtonAction != NEW_RESOURCE_DISMISS) {
			return;
		}
		/* fall through */
	case -2:
	case -1:
		d2_CloseActionPopup(e);
		he_FreeAction(e);
	}
}

/* ADDRESS: GOLD 0x0056aa50 */
/* ADDRESS: GOLDTL 0x00572e40 */
/* ADDRESS: GOLDDETL 0x00558dc0 */
/* ADDRESS: GOLDDE 0x0056a7b0 */
void he_StartHandelsrouteTrade(char* c)
{
	char buf[0xf8];
	HE_ACTION_RECORD* x;
	char* p44;
	char* p52;

	x = (HE_ACTION_RECORD*) he_StartHandlungSearch(2, 0, 0xb, 3, ((HE_ACTION_RECORD*) c)->f_10);
	if (x != 0) {
		do {
			if (x->f_ac.s32 == ((HE_ACTION_RECORD*) c)->f_ac.s32 && x->serial != ((HE_ACTION_RECORD*) c)->serial) {
				he_FreeAction(c);
				return;
			}
			x = (HE_ACTION_RECORD*) he_fn_Handlung();
		} while (x != 0);
	}
	p44 = c + 0x44;
	p52 = c + 0x52;
	memcpy(p52, p44, 0xe);
	memcpy(c + 0x60, c + 0x44, 0xe);
	((HE_ACTION_RECORD*) c)->f_e8 = -1;
	((HE_ACTION_RECORD*) c)->f_ec = -1;
	gm_AddTime(p52, 0, 1, 0);
	memset(buf, 0, 0xf8);
	buf[4] = 0xf;
	((HE_MESSAGE_HEADER*) buf)->f_8.s32 =
		*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + ((HE_ACTION_RECORD*) c)->house * 0x21c);
	memcpy(buf + 0x28, p44, 0xe);
	((HE_MESSAGE_HEADER*) buf)->f_c.s32 = -1;
	*(int*) (buf + 0x58) = ((HE_ACTION_RECORD*) c)->f_ac.s32;
	buf[0x36] = 2;
	*(int*) (buf + 0x5c) = ((HE_ACTION_RECORD*) c)->f_10;
	*(int*) (buf + 0x60) = ((HE_ACTION_RECORD*) c)->f_b0;
	*(int*) (buf + 0xa0) = ((HE_ACTION_RECORD*) c)->serial;
	if (gm_FindRecordById(((HE_ACTION_RECORD*) c)->f_ac.s32)) {
		if (c[0xf1]) {
			gm_AddTime(p52, 1, 0x1e, 0);
		}
		else {
			((HE_ACTION_RECORD*) c)->f_ec = cm_SendCopyEntityData(buf);
		}
	}
	else {
		he_FreeAction(c);
	}
	c[0xf0] = 0;
	if (gm_LookupEntityRecordById(((HE_ACTION_RECORD*) c)->f_b4.s32)) {
		c[0xf0] = 4;
	}
}

/* ADDRESS: GOLD 0x0056ac00 */
/* ADDRESS: GOLDTL 0x00572ff0 */
/* ADDRESS: GOLDDETL 0x00558f70 */
/* ADDRESS: GOLDDE 0x0056a960 */
void he_RunHandelsrouteTrade(char* a)
{
	Msg572ff0 msg;
	char buf[0x80];
	int m = 0;
	int left = 0;
	int flag = 0;
	char* pktA = 0;
	BUILDING_RECORD* pktB = 0;
	ENTITY_SLOT* itm = 0;
	char* ent;
	OBJECT_INSTANCE* q;
	char* e2;
	char* r;
	OBJECT_INSTANCE* r2;
	int i;
	int n;
	int found;
	int t;
	int d;
	int cand;
	int amt;

	if (((HE_ACTION_RECORD*) a)->action_state == -2) {
		((HE_ACTION_RECORD*) a)->action_state = 0;
		he_SetActionSubject(a, *(unsigned short*) gm_CityEntity);
	}
	if (((HE_ACTION_RECORD*) a)->f_e8 != -1) {
		if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) a)->f_e8)) {
			goto tm1;
		}
		((HE_ACTION_RECORD*) a)->f_e8 = -1;
	}
	if (((HE_ACTION_RECORD*) a)->f_ec != -1) {
		if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) a)->f_ec)) {
			goto tm1;
		}
		((HE_ACTION_RECORD*) a)->f_ec = -1;
	}
	gm_ResolveEntityById(0, (void**) &pktA, 0, ((HE_ACTION_RECORD*) a)->f_ac.s32);
	gm_ResolveEntityById((void**) &pktB, 0, 0, ((HE_ACTION_RECORD*) a)->f_b0);
	gm_ResolveEntityById(0, 0, (void**) &itm, ((HE_ACTION_RECORD*) a)->f_b4.s32);
	if (pktA == 0 || pktB == 0) {
		goto freeact;
	}
	ent = he_StartHandlungSearch(2, 0, 0xf, 2, ((HE_ACTION_RECORD*) a)->house);
	for (;;) {
		if (ent == 0) {
			break;
		}
		if (((HE_ACTION_RECORD*) ent)->f_ac.s32 == ((HE_ACTION_RECORD*) a)->f_ac.s32) {
			goto check2;
		}
		ent = he_fn_Handlung();
	}
	if (a[0xf1] == 0 && gm_CanTradeWithObject((char*) pktB, pktA) == 0) {
		gm_CanTradeWithObject((char*) pktB, pktA);
		he_FreeAction(a);
		return;
	}
	q = (OBJECT_INSTANCE*) gm_QueryEntities(((OBJECT_INSTANCE*) pktA)->children, 1, 0, 0x1dd);
	n = (unsigned char) q->f_1c.u8[0] < 3 ? (unsigned char) q->f_1c.u8[0] : 3;
	found = 0;
	for (i = 0; found == 0 && i < n; i++) {
		if (((unsigned short*) (a + 0xd0))[i] != 0 || ((unsigned short*) (a + 0xd6))[i] != 0) {
			found = 1;
		}
	}
	if (found == 0) {
		e2 = ((char* (*)(int, int, ...)) gm_QueryEntities)(pktB->object_list_head.s32, 2, 6, 0, 0x2a);
		if (e2 != 0) {
			r = ((char* (*)(int, int, ...)) gm_QueryEntities)(q->children, 1, 5);
			while (r != 0) {
				((HE_ACTION_RECORD*) a)->f_e8 = cm_SendSellObjekt(
					((OBJECT_INSTANCE*) e2)->entity_id.s32,
					q->entity_id.s32,
					((OBJECT_INSTANCE*) r)->type.u16,
					((OBJECT_INSTANCE*) r)->quantity,
					gm_ActiveTownIndex,
					0
				);
				r = (char*) gm_NextEntityQueryMatch();
			}
		}
		else {
			e2 = ((char* (*)(int, int, ...)) gm_QueryEntities)(pktB->object_list_head.s32, 2, 6, 0, 0x116);
			if (e2 != 0) {
				r = ((char* (*)(int, int, ...)) gm_QueryEntities)(q->children, 1, 5);
				while (r != 0) {
					((HE_ACTION_RECORD*) a)->f_e8 = cm_SendSellObjekt(
						((OBJECT_INSTANCE*) e2)->entity_id.s32,
						q->entity_id.s32,
						((OBJECT_INSTANCE*) r)->type.u16,
						((OBJECT_INSTANCE*) r)->quantity,
						gm_ActiveTownIndex,
						0
					);
					r = (char*) gm_NextEntityQueryMatch();
				}
			}
		}
		if (((HE_ACTION_RECORD*) a)->f_e8 != -1) {
			goto add5;
		}
	freeact:
		he_FreeAction(a);
		return;
	}
	found = 0;
	for (i = 0; found == 0 && i < n; i++) {
		if (((unsigned short*) (a + 0xd0))[i] != 0) {
			found = 1;
		}
	}
	if (found) {
		for (i = 0; i < n; i++) {
			if (((unsigned short*) (a + 0xd0))[i] == 0 || ((int*) (a + 0xb8))[i] != pktB->entity_id.s32) {
				continue;
			}
			r2 = (OBJECT_INSTANCE*) gm_QueryEntities(q->children, 1, 0, ((unsigned short*) (a + 0xd0))[i]);
			if (r2 == 0) {
				goto i1next;
			}
			if (((BUILDING_PROTOTYPE*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT))[pktB->type.u8].category == '\n') {
				e2 = gm_FindCityItemHolder(((unsigned short*) (a + 0xd0))[i]);
			}
			else {
				e2 = ((char* (*)(int, int, ...)) gm_QueryEntities)(pktB->object_list_head.s32, 2, 6, 0, 0x2a);
				if (e2 == 0) {
					e2 = ((char* (*)(int, int, ...)) gm_QueryEntities)(pktB->object_list_head.s32, 2, 6, 0, 0x116);
				}
			}
			if (e2 == 0) {
				goto i1next;
			}
			t = gm_GetMsgField((char*) q, (char*) r2);
			m = gm_eval_SlotVoll(e2, r2->type.u16, t);
			d = (gm_GetSeasonPrice(r2->type.u16, gm_ActiveTownIndex) * 0.9);
			if (t < m) {
				m = t;
			}
			cm_SendSellObjekt(
				((OBJECT_INSTANCE*) e2)->entity_id.s32,
				q->entity_id.s32,
				r2->type.u16,
				m,
				gm_ActiveTownIndex,
				d
			);
			if (itm != 0) {
				itm->ai_spending_budget = itm->ai_spending_budget + d * m;
			}
			t -= m;
			if (t != 0) {
				d = (gm_GetSeasonPrice(r2->type.u16, gm_ActiveTownIndex) * 0.8);
				((HE_ACTION_RECORD*) a)->f_e8 =
					cm_SendSellObjekt(-1, q->entity_id.s32, r2->type.u16, t, gm_ActiveTownIndex, d);
			}
		i1next:
			((unsigned short*) (a + 0xd0))[i] = 0;
			((int*) (a + 0xb8))[i] = -1;
		}
		goto done;
	}
	if (itm != 0 && itm->home_building.s32 != 0) {
		left = gm_GetSeasonTreasury(
			((char*) spiel_ActorSlots.gm_EntitySlotTable) + *(unsigned short*) (itm->home_building.s32 + 0x27) * 0x21c,
			gm_ActiveTownIndex
		);
		if (left >= itm->ai_spending_budget) {
			left = itm->ai_spending_budget;
		}
	}
	{
		for (i = 0; i < n; i++) {
			if (((unsigned short*) (a + 0xd6))[i] == 0 || ((int*) (a + 0xc4))[i] != pktB->entity_id.s32) {
				continue;
			}
			if (((BUILDING_PROTOTYPE*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT))[pktB->type.u8].category == '\n') {
				e2 = gm_FindCityItemHolder(((unsigned short*) (a + 0xd6))[i]);
			}
			else {
				e2 = ((char* (*)(int, int, ...)) gm_QueryEntities)(pktB->object_list_head.s32, 2, 6, 0, 0x2a);
				if (e2 == 0) {
					e2 = ((char* (*)(int, int, ...)) gm_QueryEntities)(pktB->object_list_head.s32, 2, 6, 0, 0x116);
				}
			}
			if (e2 == 0) {
				goto i2next;
			}
			r2 = (OBJECT_INSTANCE*)
				gm_QueryEntities(((OBJECT_INSTANCE*) e2)->children, 1, 0, ((unsigned short*) (a + 0xd6))[i]);
			if (r2 == 0) {
				continue;
			}
			if (((BUILDING_PROTOTYPE*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT))[pktB->type.u8].category == '\n') {
				amt = (gm_GetSeasonPrice(r2->type.u16, gm_ActiveTownIndex) * 1.1);
			}
			else {
				amt = (gm_GetSeasonPrice(r2->type.u16, gm_ActiveTownIndex) * pktB->trade_price_multiplier.f32);
			}
			cand = ((int*) (a + 0xdc))[i];
			m = (unsigned int) cand <
						gm_GetMsgField(e2, (char*) r2) -
							((unsigned int) (gm_GetStorageSlotCapacity(e2, r2->type.u16) * r2->f_1c.s32) >> 2)
					? cand
					: gm_GetMsgField(e2, (char*) r2) -
						  ((unsigned int) (gm_GetStorageSlotCapacity(e2, r2->type.u16) * r2->f_1c.s32) >> 2);
			m = m < left / amt ? m : left / amt;
			m = m < 0 ? 0 : m;
			if (m != 0) {
				((HE_ACTION_RECORD*) a)->f_e8 = cm_SendSellObjekt(
					q->entity_id.s32,
					((OBJECT_INSTANCE*) e2)->entity_id.s32,
					r2->type.u16,
					m,
					gm_ActiveTownIndex,
					amt
				);
			}
			if (itm != 0 && itm->home_building.s32 != 0) {
				sprintf(
					buf,
					"Meister %s (%s) kauft f\xfcr %li Credits (hat %li) %li Einheiten %s",
					((char*) itm) + 0x30,
					itm->home_building.s32 + 5,
					amt * m,
					left,
					m,
					(int) (((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[r2->type.u16]) + 1)
				);
			}
			left -= amt * m;
			if (itm != 0) {
				itm->ai_spending_budget -= amt * m;
			}
		i2next:
			if (m != 0 || a[0xf0] == 0) {
				((unsigned short*) (a + 0xd6))[i] = 0;
				((int*) (a + 0xc4))[i] = -1;
			}
			else {
				flag |= 1;
			}
		}
	}
done:
	if (a[0xf0] != 0 && flag != 0) {
		if ((unsigned short) gm_ClockTimestampNow.b < 0x14) {
			gm_AddTime(a + 0x52, 0, 0x1e, 0);
			a[0xf0] = (a[0xf0] - 1);
			return;
		}
		goto hour5;
	}
	((HE_ACTION_RECORD*) a)->f_b0 = -1;
	for (i = 0; ((HE_ACTION_RECORD*) a)->f_b0 == -1 && i < n; i++) {
		if (((unsigned short*) (a + 0xd0))[i] != 0) {
			((HE_ACTION_RECORD*) a)->f_b0 = ((int*) (a + 0xb8))[i];
		}
	}
	for (i = 0; ((HE_ACTION_RECORD*) a)->f_b0 == -1 && i < n; i++) {
		if (((unsigned short*) (a + 0xd6))[i] != 0) {
			((HE_ACTION_RECORD*) a)->f_b0 = ((int*) (a + 0xc4))[i];
		}
	}
	if (((HE_ACTION_RECORD*) a)->f_b0 == -1) {
		char* tmp;

		gm_ResolveEntityById((void**) &tmp, 0, 0, ((HE_ACTION_RECORD*) a)->f_10);
		((HE_ACTION_RECORD*) a)->f_b0 = *(int*) (tmp + 1);
	}
	if (a[0xf1] != 0) {
		gm_AddTime(a + 0x52, 1, 0x1e, 0);
		return;
	}
	memset(&msg, 0, sizeof(msg));
	msg.kind = 0x0f;
	msg.owner = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + ((HE_ACTION_RECORD*) a)->house * 0x21c + 4);
	msg.f0c = -1;
	msg.code = 2;
	msg.when = gm_ClockTimestampNow;
	msg.f58 = ((OBJECT_INSTANCE*) pktA)->entity_id.s32;
	msg.f5c = pktB->entity_id.s32;
	msg.f60 = ((HE_ACTION_RECORD*) a)->f_b0;
	msg.fa0 = ((HE_ACTION_RECORD*) a)->serial;
	if (msg.f5c == msg.f60) {
		gm_AddTime(a + 0x52, 0, 5, 0);
		return;
	}
	((HE_ACTION_RECORD*) a)->f_ec = cm_SendCopyEntityData((char*) &msg);
	gm_AddTime(a + 0x52, 0, 10, 0);
	return;
hour5:
	gm_AddTime(a + 0x52, 0, 5, 0);
	a[0xf0] = 0;
	return;
tm1:
	gm_AddTime(a + 0x52, 0, 1, 0);
	return;
check2:
	if (((HE_ACTION_RECORD*) ent)->f_b4.s32 != ((HE_ACTION_RECORD*) a)->f_b0) {
		goto freeact;
	}
add5:
	gm_AddTime(a + 0x52, 0, 5, 0);
	return;
}

/* ADDRESS: GOLDTL 0x00573a10 */
/* ADDRESS: GOLDDETL 0x00559990 */
/* ADDRESS: GOLDDE 0x0056b380 */
void he_StartAction0x0c(char* action)
{
	*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) (action + 0x44);
	*(pos14_7f4c00*) (action + 0x60) = *(pos14_7f4c00*) (action + 0x44);
	gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 1, 0);
	*(int*) (action + 0xbc) = 0;
	*(int*) (action + 0xc0) = 0;
	*(int*) (action + 0xc4) = 0;
}

/* ADDRESS: GOLDDETL 0x00559a00 */
/* ADDRESS: GOLDDE 0x0056b3f0 */
void he_RunAction0x0c(char* u)
{
	char* x;

	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		if (gm_CompareGameTime((pos14_7f4c00*) (u + 0x52), &gm_ClockTimestampNow) > 0) {
			break;
		}
		((HE_ACTION_RECORD*) u)->f_c8.s32 = cm_SendSellObjekt(
			((HE_ACTION_RECORD*) u)->f_ac.s32,
			-1,
			((HE_ACTION_RECORD*) u)->f_b4.s32,
			1,
			gm_ActiveTownIndex,
			0
		);
		(((HE_ACTION_RECORD*) u)->action_state)++;
		break;
	case 1:
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->f_c8.s32) == 0) {
			break;
		}
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->f_c8.s32) == 2) {
			goto kill;
		}
		x = cm_GetCommandResult(((HE_ACTION_RECORD*) u)->f_c8.s32);
		((HE_ACTION_RECORD*) u)->f_b8 = *(int*) (x + 2);
		((HE_ACTION_RECORD*) u)->f_c0 = 0x20;
		((HE_ACTION_RECORD*) u)->f_c4.s32 = 0;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
		(((HE_ACTION_RECORD*) u)->action_state)++;
		break;
	case 2:
		if (gm_CompareGameTime((pos14_7f4c00*) (u + 0x52), &gm_ClockTimestampNow) >= 0) {
			break;
		}
		do {
			gm_ResolveEntityById(0, (void**) (&x), 0, ((HE_ACTION_RECORD*) u)->f_b8);
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
			if (((HE_ACTION_RECORD*) u)->f_c4.s32 > ((HE_ACTION_RECORD*) u)->f_c0) {
				d3_BindEntitySceneObject((char*) *(int*) (x + 0x18), (unsigned char*) x, 1);
				he_FreeAction(u);
				break;
			}
		} while (gm_CompareGameTime((pos14_7f4c00*) (u + 0x52), &gm_ClockTimestampNow) < 0);
		break;
	case -2:
	case -1:
	kill:
		he_FreeAction(u);
		break;
	}
}

/* ADDRESS: GOLDDETL 0x00559b80 */
/* ADDRESS: GOLDDE 0x0056b570 */
void he_AllocGebaeudeBauen(char* u)
{
	char text[0x80];
	char list[0x400];
	char* e;
	int saved;
	int n;
	int i;

	for (e = he_StartHandlungSearch(1, 0, 0xd); e != 0; e = he_fn_Handlung()) {
		if (e != u && ((HE_ACTION_RECORD*) e)->action_state < 5) {
			he_FreeAction(u);
			return;
		}
	}
	*(struct pos14*) (u + 0x52) = *(struct pos14*) (u + 0x44);
	*(struct pos14*) (u + 0x60) = *(struct pos14*) (u + 0x44);
	gm_AddTime((struct pos14*) (u + 0x52), 0, 1, 0);
	((HE_ACTION_RECORD*) u)->f_c4.s32 = 0;
	((HE_ACTION_RECORD*) u)->f_c8.s32 = 0;
	if (lc_GetBauplatzPrefix(((HE_ACTION_RECORD*) u)->f_b0, text) == 0) {
		he_FreeAction(u);
		return;
	}
	saved = d3_CurrentContextIndex;
	memset(list, 0, sizeof(list));
	d3_SelectSceneContext(0, 1);
	n = d3_CollectUnusedSceneObjects(text, list);
	if (n == 0) {
		d3_SelectSceneContext(saved, 1);
		he_FreeAction(u);
		return;
	}
	for (i = 0; i < n; i++) {
		if (d3_FindNearestSceneObject(u + 0xd4, list) == 0) {
			he_FreeAction(u);
			d3_SelectSceneContext(saved, 1);
			return;
		}
	}
	io_FormatTextBuffer(text, (int) "he_AllocGebaeudeBauen: %1N1", ((HE_ACTION_RECORD*) u)->house);
	d3_SelectSceneContext(saved, 1);
	((HE_ACTION_RECORD*) u)->pending_command_id = -1;
}

/* ADDRESS: GOLDDETL 0x00559d10 */
/* ADDRESS: GOLDDE 0x0056b700 */
void d3_AnimateBuildStage(char* obj, char* buildAction)
{
	D3_VEC3_BUILD offset;

	offset.x = *(float*) (obj + 0x84) + 1.47;
	offset.y = *(int*) (obj + 0x88);
	offset.z = *(int*) (obj + 0x8c);
	d3_AnimateObjectTransform(obj, obj + 0x4c, &offset, 0x46, 0x20);
	buildAction[0xd0]--;
}

/* ADDRESS: GOLD 0x0056b9f0 */
/* ADDRESS: GOLDTL 0x00573de0 */
/* ADDRESS: GOLDDETL 0x00559d60 */
/* ADDRESS: GOLDDE 0x0056b750 */
char d3_CollectObjectCallback(int v, int* list)
{
	list[list[0x41] + 1] = v;
	return ++list[0x41] < 0x40;
}

#if defined(REBREW_GOLD)
/* Gold 0x449690 saves the sibling at +0x1f0. TL uses +0x1f4. */
#define d3_FindSceneObject(root, flags, ptr, name)                                                                     \
	d3_FindSceneObject((char*) (root), (flags), (char*) (ptr), (char*) (name))
/* Gold 0x438d40 follows children at +0x1fc and siblings at +0x1f0. */
#define d3_VisitSceneObjects(scene, node, flags, callback, context)                                                    \
	d3_VisitSceneObjects(                                                                                              \
		(char*) (scene),                                                                                               \
		(char*) (node),                                                                                                \
		(flags),                                                                                                       \
		(char (*)(char*, void*))(callback),                                                                            \
		(void*) (context)                                                                                              \
	)
#endif
/* Collects the scene objects matching the "he_<id>" name, forces them into
 * state 5 and clears their pending flag, or selects the object whose
 * underscore-separated numeric range contains the requested value. */
/* ADDRESS: GOLDTL 0x00573e10 */
/* ADDRESS: GOLDDETL 0x00559d90 */
/* ADDRESS: GOLDDE 0x0056b780 */
void d3_UpdateBuildStageMeshes(int action)
{
	ObjList list;
	char name[256];
	char buf[128];
	int range[8];
	unsigned char digits[16];
	unsigned char leader;
	int saved;
	int obj;
	int cur;
	int idx;
	int num;
	int slot;
	char* p;

	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	sprintf(name, "he_%i", *(int*) (action + 4));
	obj = (int) d3_FindSceneObject(0, 0x1c0, 0, name);
	cur = *(int*) (action + 0xc8);
	if (cur == -1 && obj != 0) {
		list.count = 0;
		list.handle = obj;
		d3_VisitSceneObjects(d3_ActiveScene, obj, 0x2c0, (int) d3_CollectObjectCallback, &list);
		idx = 0;
		while (idx < list.count) {
			slot = (int) list.items[idx];
			if (((D3_OBJECT*) slot)->scene_kind == 5 &&
				!(*(unsigned char*) (slot + BUILD_MESH_FLAG_OFFSET) & BUILD_MESH_FLAG_MASK)) {
				goto next_mark;
			}
			((D3_OBJECT*) slot)->scene_kind = 5;
			slot = (int) list.items[idx];
			if ((*(unsigned char*) (slot + BUILD_MESH_FLAG_OFFSET) & BUILD_MESH_FLAG_MASK) && d3_SceneCellTree != 0) {
				d3_RemoveSubTreeFromCellTree(slot, d3_SceneCellTree);
			}
			slot = (int) list.items[idx];
			*(unsigned char*) (slot + BUILD_MESH_FLAG_OFFSET) &= BUILD_MESH_CLEAR_MASK;
		next_mark:
			idx++;
		}
		d3_SetSubtreeVisible(obj, 0);
		goto done;
	}
	if (cur >= *(int*) (action + 0xc4) || obj == 0) {
		if (cur > *(int*) (action + 0xc4)) {
			goto release;
		}
		goto done;
	}
	list.count = 0;
	list.handle = obj;
	d3_VisitSceneObjects(d3_ActiveScene, obj, 0x2c0, (int) d3_CollectObjectCallback, &list);
	idx = 0;
	while (idx < list.count) {
		int item;

		item = (int) list.items[idx];
		if (((D3_OBJECT*) item)->scene_kind != 5 ||
			(*(unsigned char*) (item + BUILD_MESH_FLAG_OFFSET) & BUILD_MESH_FLAG_MASK)) {
			if ((*(unsigned char*) (item + BUILD_MESH_FLAG_OFFSET) & BUILD_MESH_FLAG_MASK) && d3_SceneCellTree != 0) {
				d3_RemoveSubTreeFromCellTree(item, d3_SceneCellTree);
			}
			item = (int) list.items[idx];
			((D3_OBJECT*) item)->scene_kind = 5;
			item = (int) list.items[idx];
			*(unsigned char*) (item + BUILD_MESH_FLAG_OFFSET) &= BUILD_MESH_CLEAR_MASK;
		}
		item = (int) list.items[idx];
		num = 0;
		((D3_OBJECT*) item)->pick_mask = 0;
		item = (int) list.items[idx];
		{
			char* src;
			char* dst;

			src = (char*) item;
			dst = buf;
			while ((*dst++ = *src++) != 0)
				;
		}
		p = strrchr(buf, '_');
		if (p != 0) {

			do {
				if (num >= 2) {
					break;
				}
				strncpy((char*) digits, p + 1, 2);
				digits[2] = 0;
				leader = 0;
				if (isdigit((signed char) digits[0])) {
					range[num++] = atoi((char*) digits);
				}
				*p = 0;
				p = strrchr(buf, '_');
			} while (p != 0);
			if (num == 1) {
				if (*(int*) (action + 0xc8) >= range[0]) {
					d3_SetSubtreeVisible((int) list.items[idx], 1);
				}
				else {
					d3_SetSubtreeVisible((int) list.items[idx], 0);
				}
			}
			else if (num == 2) {
				if (*(int*) (action + 0xc8) <= range[0] && *(int*) (action + 0xc8) >= range[1]) {
					d3_SetSubtreeVisible((int) list.items[idx], 1);
				}
				else {
					d3_SetSubtreeVisible((int) list.items[idx], 0);
				}
			}
		}
		idx++;
	}
	goto done;
release:
	slot = gm_SearchTable67(*(int*) (action + 0xb8));
	if (slot != 0 && *(int*) (slot + 0x61) != 0) {
		d3_SetSubtreeVisible(*(int*) (slot + 0x61), 1);
	}
	if (obj != 0) {
		if (d3_SceneCellTree != 0) {
			d3_RemoveSubTreeFromCellTree(obj, d3_SceneCellTree);
		}
		d3_DestroyObject((D3_OBJECT*) obj);
	}
done:
	d3_SelectSceneContext(saved, 1);
}
/* ADDRESS: GOLDDETL 0x0055a0d0 */
/* ADDRESS: GOLDDE 0x0056bac0 */
int d3_CountBuildStageMeshes(char* action)
{
	int best;
	int saved;
	char tmp[0x10];
	int vals[8];
	struct list l;
	char name[0x80];
	char buf[0x80];
	char* p;
	int i;
	int n;

	best = 0;
	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	sprintf(buf, "he_%i", ((HE_ACTION_RECORD*) action)->serial);
	l.handle = (int) d3_FindSceneObject(0, 0x1c0, 0, buf);
	l.count = 0;
	d3_VisitSceneObjects(d3_ActiveScene, l.handle, 0x2c0, (int) d3_CollectObjectCallback, &l);
	for (i = 1; i < l.count; i++) {
		n = 0;
		((D3_OBJECT*) l.e[i])->pick_mask = 0;
		strcpy(name, l.e[i]);
		p = strrchr(name, '_');
		if (p == 0) {
			continue;
		}
		while (p != 0 && n < 2) {
			strncpy(tmp, p + 1, 2);
			tmp[2] = 0;
			if (isdigit(tmp[0])) {
				vals[n] = atoi(tmp);
				n++;
			}
			*p = 0;
			p = strrchr(p, '_');
		}
		if (n != 0 && vals[0] > best) {
			best = vals[0];
		}
	}
	d3_SelectSceneContext(saved, 1);
	return best;
}
#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#undef d3_FindSceneObject
#endif

/* ADDRESS: GOLDDETL 0x0055a260 */
/* ADDRESS: GOLDDE 0x0056bc50 */
char* he_CreateGebaeudeSceneModel(float* rot, struct vec3* pos, unsigned char* kind, char* model, char* u)
{
	int saved;
	char name[0x100];
	char* h;
	int i;
	int j;
	int found;

	i = 0;
	found = 0;
	for (; he_BuildingSceneModels[i].k[0] != 0; i++) {
		if (found) {
			break;
		}
		for (j = 0; j < 4; j++) {
			if (*kind == he_BuildingSceneModels[i].k[j]) {
				strcpy(name, he_BuildingSceneModels[i].name);
				found = 1;
				break;
			}
		}
	}
	if (!found) {
		strcpy(name, he_BuildingSceneModels[i].name);
	}
	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	h = ((char* (*)(char* name, int a, int b)) d3_LoadObjectFile)(name, 0, 0);
	if (h == 0) {
		d3_SelectSceneContext(saved, 1);
		return 0;
	}
	d3_SetNodePosition(h, pos);
	d3_SetObjectRotation(h, rot);
#if defined(REBREW_GOLD)
	h[0x211] = (h[0x211] & 0xfb) | 2;
#else
	h[0x215] &= 0xfe;
	h[0x214] |= 0x80;
#endif
	sprintf(h, "he_%i", ((HE_ACTION_RECORD*) u)->serial);
	h = ((char* (*)(char* name, int a, int b)) d3_LoadObjectFile)(model, 0, 0);
	if (h == 0) {
		d3_SelectSceneContext(saved, 1);
		return 0;
	}
	d3_SetNodePosition(h, pos);
	d3_SetObjectRotation(h, rot);
	d3_ReparentFackelLights((int) h);
	d3_AlignObjectToTerrain(h, 1, 0);
	if (*(float*) (h + 0x50) < pos->y) {
		*(float*) (h + 0x4c) = pos->x;
		*(float*) (h + 0x50) = pos->y;
		*(float*) (h + 0x54) = pos->z;
	}
	d3_SetSubtreeVisible((int) h, 0);
#if defined(REBREW_GOLD)
	d3_UpdateObjectHierarchyLighting(h);
#endif
	((HE_ACTION_RECORD*) u)->f_bc = ((HE_ACTION_RECORD*) u)->f_c8.s32 = -1;
	d3_UpdateBuildStageMeshes((int) u);
	d3_BindEntitySceneObject(h, kind, 2);
	d3_SelectSceneContext(saved, 1);
	return h;
}

#if defined(REBREW_GOLD)
#define d3_VisitSceneObjects ((void (*)(int, int, int, int, void*)) d3_VisitSceneObjects)
#endif
/* ADDRESS: GOLDTL 0x005744c0 */
/* ADDRESS: GOLDDETL 0x0055a440 */
/* ADDRESS: GOLDDE 0x0056be30 */
void gm_HandleHausbau(char* action_record)
{
	int buildAction;
	int state_or_stage_result;
	unsigned char owner_kind_or_building_type;
	int stage_count_or_loop_cursor;
	int object_or_script_handle;
	int expanded_sphere_radius;
	int prototype_or_entity_id_cursor;
	unsigned char* neighbor_building_or_anchor;
	unsigned char* construction_building;
	float nearest_distance_or_sphere_radius;
	float candidate_distance;
	int command_id_or_scene_selection;
	int savedContext;
	float position_delta_or_sphere_center[4];
	int accumulated_work_minutes;
	char lot_geometry[0x54];
	int lot_scene_objects[33];
	char object_name_or_message_payload[128];
	char messageText[0x200];

	buildAction = (int) action_record;
	savedContext = d3_CurrentContextIndex;
	construction_building = 0;
	if (((HE_ACTION_RECORD*) buildAction)->pending_command_id != -1 &&
		!cm_GetCommandStatus(((HE_ACTION_RECORD*) buildAction)->pending_command_id)) {
		return;
	}
	((HE_ACTION_RECORD*) buildAction)->pending_command_id = -1;
	state_or_stage_result = ((HE_ACTION_RECORD*) buildAction)->action_state + 2;
	switch (state_or_stage_result) {
	case 2:
		if (gm_CompareGameTime((void*) (buildAction + 0x52), (void*) &gm_ClockTimestampNow) > 0 ||
			!(((HE_ACTION_RECORD*) buildAction)->flags.u8 & 2)) {
			break;
		}
		if (((HE_ACTION_RECORD*) buildAction)->f_ac.s32 != *(int*) ((int) gm_CityEntity + 4)) {
			state_or_stage_result = (int) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) buildAction)->f_ac.s32);
			if (state_or_stage_result) {
				((HE_ACTION_RECORD*) buildAction)->f_cc.s32 = cm_RequestMoveCredits(
					-1,
					((HE_ACTION_RECORD*) buildAction)->f_ac.s32,
					(state_or_stage_result & 0xffffff00) | gm_ActiveTownIndex,
					((HE_ACTION_RECORD*) buildAction)->f_b4.s32
				);
				state_or_stage_result = (int) gm_GetEntityTableEntry((char*) state_or_stage_result);
				if (state_or_stage_result) {
					*(int*) (state_or_stage_result + 0x54) =
						*(int*) (state_or_stage_result + 0x54) + ((HE_ACTION_RECORD*) buildAction)->f_b4.s32;
				}
			}
			else {
			LfailB:
				((HE_ACTION_RECORD*) buildAction)->pending_command_id = cm_SendSetHE(-1, (void*) buildAction);
				return;
			}
		}
		else {
			((HE_ACTION_RECORD*) buildAction)->f_cc.s32 =
				gm_DebitCityTreasury(((HE_ACTION_RECORD*) buildAction)->f_b4.s32);
		}
		((HE_ACTION_RECORD*) buildAction)->pending_command_id = ((
			int (*)(int, char*)
		) cm_SendSetHE)(((HE_ACTION_RECORD*) buildAction)->action_state + 1, (void*) buildAction);
		return;

	case 3:
		((HE_ACTION_RECORD*) buildAction)->pending_command_id = -1;
		if (((HE_ACTION_RECORD*) buildAction)->flags.u8 & 4) {
			break;
		}
		if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) buildAction)->f_cc.s32)) {
			break;
		}
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) buildAction)->f_cc.s32) == 2) {
			((HE_ACTION_RECORD*) buildAction)->pending_command_id = cm_SendSetHE(-1, (void*) buildAction);
			return;
		}
		((HE_ACTION_RECORD*) buildAction)->pending_command_id = ((
			int (*)(int, char*)
		) cm_SendSetHE)(((HE_ACTION_RECORD*) buildAction)->action_state + 1, (void*) buildAction);
		return;

	case 4:
		if (!(((HE_ACTION_RECORD*) buildAction)->flags.u8 & 2)) {
			break;
		}
		command_id_or_scene_selection = cm_RequestAllocRaum(
			(state_or_stage_result & 0xffffff00) | *(unsigned char*) (buildAction + 0xb0),
			((HE_ACTION_RECORD*) buildAction)->f_ac.s32,
			0,
			1
		);
		((HE_ACTION_RECORD*) buildAction)->f_cc.s32 = command_id_or_scene_selection;
		((HE_ACTION_RECORD*) buildAction)->pending_command_id = ((
			int (*)(int, char*)
		) cm_SendSetHE)(((HE_ACTION_RECORD*) buildAction)->action_state + 1, (void*) buildAction);
		return;

	case 5:
		((HE_ACTION_RECORD*) buildAction)->pending_command_id = -1;
		if (((HE_ACTION_RECORD*) buildAction)->flags.u8 & 4) {
			break;
		}
		if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) buildAction)->f_cc.s32)) {
			break;
		}
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) buildAction)->f_cc.s32) == 2) {
			goto LfailB;
		}
		construction_building = (unsigned char*) cm_GetCommandResult(((HE_ACTION_RECORD*) buildAction)->f_cc.s32);
		if (construction_building) {
			((HE_ACTION_RECORD*) buildAction)->f_b8 = ((BUILDING_RECORD*) construction_building)->entity_id.s32;
			((HE_ACTION_RECORD*) buildAction)->f_10 = ((BUILDING_RECORD*) construction_building)->entity_id.s32;
		}
		else {
			((HE_ACTION_RECORD*) buildAction)->pending_command_id = cm_SendSetHE(-1, (void*) buildAction);
			return;
		}
		((HE_ACTION_RECORD*) buildAction)->pending_command_id = ((
			int (*)(int, char*)
		) cm_SendSetHE)(((HE_ACTION_RECORD*) buildAction)->action_state + 1, (void*) buildAction);
		return;

	case 6:
		((HE_ACTION_RECORD*) buildAction)->pending_command_id = -1;
		gm_ResolveEntityById((void**) &construction_building, 0, 0, ((HE_ACTION_RECORD*) buildAction)->f_b8);
		if (!construction_building) {
			((HE_ACTION_RECORD*) buildAction)->action_state = -1;
			return;
		}
		state_or_stage_result = (int) he_CreateGebaeudeSceneModel(
			(void*) (buildAction + 0xe4),
			(void*) (buildAction + 0xd4),
			construction_building,
			(void*) (buildAction + 0xf0),
			(void*) buildAction
		);
		if (!state_or_stage_result) {
			((HE_ACTION_RECORD*) buildAction)->pending_command_id = cm_SendSetHE(-1, (void*) buildAction);
			d3_SelectSceneContext(savedContext, 1);
			return;
		}
		d3_BindEntitySceneObject(
			(char*) ((BUILDING_RECORD*) construction_building)->scene_object.s32,
			construction_building,
			2
		);
		state_or_stage_result = *construction_building;
		prototype_or_entity_id_cursor =
			(int) &((CONSTRUCTION_PROTOTYPE_VIEW*) gm_QueryBaseRegistry.lpGebaeudePROT)[state_or_stage_result];
		if (gm_AllEntitiesControllable) {
			((HE_ACTION_RECORD*) buildAction)->f_c4.s32 = d3_CountBuildStageMeshes((char*) buildAction);
			((HE_ACTION_RECORD*) buildAction)->f_c0 = 10;
		}
		else {
			stage_count_or_loop_cursor = d3_CountBuildStageMeshes((char*) buildAction);
			((HE_ACTION_RECORD*) buildAction)->f_c4.s32 = stage_count_or_loop_cursor;
			((HE_ACTION_RECORD*) buildAction)->f_c0 =
				((CONSTRUCTION_PROTOTYPE_VIEW*) prototype_or_entity_id_cursor)->period * 0x3fc /
				stage_count_or_loop_cursor;
		}
		((HE_ACTION_RECORD*) buildAction)->f_c8.s32 = 0;
		gm_AddTime((void*) (buildAction + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) buildAction)->action_state = ((HE_ACTION_RECORD*) buildAction)->action_state + 1;
		return;

	case 7:
		((HE_ACTION_RECORD*) buildAction)->pending_command_id = -1;
		d3_SelectSceneContext(0, 1);
		gm_ResolveEntityById((void**) &construction_building, 0, 0, ((HE_ACTION_RECORD*) buildAction)->f_b8);
		if (!construction_building ||
			!lc_GetGebaeudeBauplatz((LC_GEBAEUDE_BAUPLATZ*) lot_geometry, construction_building)) {
			((HE_ACTION_RECORD*) buildAction)->pending_command_id = cm_SendSetHE(-1, (void*) buildAction);
			d3_SelectSceneContext(savedContext, 1);
			return;
		}
		command_id_or_scene_selection = 0;
		nearest_distance_or_sphere_radius = 1e+35f;
		candidate_distance = 0.0f;
		stage_count_or_loop_cursor = 0;
		do {
			neighbor_building_or_anchor = &spiel_BuildingStateData.lpGebaeudeINST[stage_count_or_loop_cursor * 0xa9];
			if (neighbor_building_or_anchor != construction_building && *neighbor_building_or_anchor &&
				(object_or_script_handle = *(int*) (neighbor_building_or_anchor + 0x61)) != 0) {
				d3_TransformPoint(
					(char*) object_or_script_handle,
					(char*) (object_or_script_handle + 0x4c),
					position_delta_or_sphere_center
				);
				position_delta_or_sphere_center[0] =
					position_delta_or_sphere_center[0] - *(float*) (lot_geometry + 0x40);
				position_delta_or_sphere_center[1] =
					position_delta_or_sphere_center[1] - *(float*) (lot_geometry + 0x44);
				position_delta_or_sphere_center[2] =
					position_delta_or_sphere_center[2] - *(float*) (lot_geometry + 0x48);
				candidate_distance = sqrt(
					position_delta_or_sphere_center[2] * position_delta_or_sphere_center[2] +
					position_delta_or_sphere_center[1] * position_delta_or_sphere_center[1] +
					position_delta_or_sphere_center[0] * position_delta_or_sphere_center[0]
				);
				if (candidate_distance < nearest_distance_or_sphere_radius &&
					((int) d3_FindSceneObject(
						(char*) *(int*) (&spiel_BuildingStateData.lpGebaeudeINST[stage_count_or_loop_cursor * 0xa9] +
										 0x61),
						0x100,
						0,
						"dummy_TUER"
					))) {
					command_id_or_scene_selection =
						(int) &spiel_BuildingStateData.lpGebaeudeINST[stage_count_or_loop_cursor * 0xa9];
					nearest_distance_or_sphere_radius = candidate_distance;
				}
			}
			stage_count_or_loop_cursor++;
		} while (stage_count_or_loop_cursor < 0x100);
		if (!command_id_or_scene_selection) {
			((HE_ACTION_RECORD*) buildAction)->pending_command_id = cm_SendSetHE(-1, (void*) buildAction);
			d3_SelectSceneContext(savedContext, 1);
			return;
		}
		for (stage_count_or_loop_cursor = 0; stage_count_or_loop_cursor < 33; stage_count_or_loop_cursor++) {
			lot_scene_objects[stage_count_or_loop_cursor] = 0;
		}
		d3_VisitSceneObjects(
			d3_ActiveScene,
			*(int*) (lot_geometry + 0x50),
			0x2c0,
			((int) lc_CollectVegetationObjects),
			lot_scene_objects
		);
		((HE_ACTION_RECORD*) buildAction)->f_d0.u8[0] = 0;
		for (stage_count_or_loop_cursor = 0; stage_count_or_loop_cursor < lot_scene_objects[32];
			 stage_count_or_loop_cursor++) {
			state_or_stage_result = lot_scene_objects[stage_count_or_loop_cursor];
			neighbor_building_or_anchor = (unsigned char*)
				d3_FindSceneObject((char*) *(int*) (command_id_or_scene_selection + 0x61), 0x100, 0, "dummy_TUER");
			if (state_or_stage_result && *(int*) (state_or_stage_result + 0x218) != 1 && neighbor_building_or_anchor) {
				object_or_script_handle = evt_LoadGfxScript((char*) ((int) "SpecialEvents\\Hausbau.esc"));
				if (object_or_script_handle) {
					evt_CallScriptFunction(
						object_or_script_handle,
						4,
						neighbor_building_or_anchor,
						state_or_stage_result,
						((int) d3_AnimateBuildStage),
						buildAction
					);
					*(int*) (object_or_script_handle + 0x104) = 0;
					*(int*) (object_or_script_handle + 0xc8c) = 1;
					evt_RunGfxScript(object_or_script_handle);
				}
				((HE_ACTION_RECORD*) buildAction)->f_d0.u8[0] = ((HE_ACTION_RECORD*) buildAction)->f_d0.u8[0] + 1;
			}
		}
		*(pos14_7f4c00*) (buildAction + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((void*) (buildAction + 0x52), 0, 10, 0);
		((HE_ACTION_RECORD*) buildAction)->action_state = ((HE_ACTION_RECORD*) buildAction)->action_state + 1;
		d3_SelectSceneContext(savedContext, 1);
		return;

	case 8:
		((HE_ACTION_RECORD*) buildAction)->pending_command_id = -1;
		gm_AddTime((void*) (buildAction + 0x52), 0, 0x14, 0);
		if (((HE_ACTION_RECORD*) buildAction)->f_d0.u8[0]) {
			break;
		}
		d3_SelectSceneContext(0, 1);
		gm_ResolveEntityById((void**) &construction_building, 0, 0, ((HE_ACTION_RECORD*) buildAction)->f_b8);
		if (!lc_GetGebaeudeBauplatz((LC_GEBAEUDE_BAUPLATZ*) lot_geometry, construction_building)) {
			((HE_ACTION_RECORD*) buildAction)->pending_command_id = cm_SendSetHE(-1, (void*) buildAction);
			d3_SelectSceneContext(savedContext, 1);
			return;
		}
		command_id_or_scene_selection = *(int*) (lot_geometry + 0x50);
		for (stage_count_or_loop_cursor = 0; stage_count_or_loop_cursor < 33; stage_count_or_loop_cursor++) {
			lot_scene_objects[stage_count_or_loop_cursor] = 0;
		}
		d3_VisitSceneObjects(
			d3_ActiveScene,
			command_id_or_scene_selection,
			0x2c0,
			((int) lc_CollectVegetationObjects),
			lot_scene_objects
		);
		for (stage_count_or_loop_cursor = 0; stage_count_or_loop_cursor < lot_scene_objects[32];
			 stage_count_or_loop_cursor++) {
			if (d3_SceneCellTree) {
				d3_RemoveSubTreeFromCellTree(lot_scene_objects[stage_count_or_loop_cursor], d3_SceneCellTree);
			}
			d3_DestroyObject((D3_OBJECT*) lot_scene_objects[stage_count_or_loop_cursor]);
		}
		*(pos14_7f4c00*) (buildAction + 0x60) = gm_ClockTimestampNow;
		*(pos14_7f4c00*) (buildAction + 0x52) = gm_ClockTimestampNow;
		gm_AddTime((void*) (buildAction + 0x52), 0, 10, 0);
		((HE_ACTION_RECORD*) buildAction)->action_state = ((HE_ACTION_RECORD*) buildAction)->action_state + 1;
		((HE_ACTION_RECORD*) buildAction)->f_b4.s32 = 0;
		d3_SelectSceneContext(savedContext, 1);
		return;

	case 9:
		accumulated_work_minutes =
			gm_CalcWorkMinutesBetween((void*) (buildAction + 0x60), (void*) &gm_ClockTimestampNow);
		accumulated_work_minutes += ((HE_ACTION_RECORD*) buildAction)->f_b4.s32;
		if (accumulated_work_minutes < ((HE_ACTION_RECORD*) buildAction)->f_c0) {
			gm_AddTime((void*) (buildAction + 0x52), 0, 0x1e, 0);
			return;
		}
		*(pos14_7f4c00*) (buildAction + 0x60) = *(pos14_7f4c00*) (buildAction + 0x52);
		if (!construction_building) {
			gm_ResolveEntityById((void**) &construction_building, 0, 0, ((HE_ACTION_RECORD*) buildAction)->f_b8);
		}
		if (((HE_ACTION_RECORD*) buildAction)->f_bc == -1 && ((HE_ACTION_RECORD*) buildAction)->f_c8.s32 >= 2) {
			char world_position_or_game_time[16];

			d3_SelectSceneContext(0, 1);
			command_id_or_scene_selection = 0;
			sprintf(object_name_or_message_payload, (char*) ((int) "he_%i"), ((HE_ACTION_RECORD*) buildAction)->serial);
			state_or_stage_result = (int)
				d3_FindSceneObject((char*) command_id_or_scene_selection, 0x1c0, 0, object_name_or_message_payload);
			d3_TransformPoint(
				(char*) state_or_stage_result,
				(char*) (state_or_stage_result + 0x4c),
				(float*) world_position_or_game_time
			);
			nearest_distance_or_sphere_radius = 1e+35f;
			candidate_distance = 0.0f;
			stage_count_or_loop_cursor = 0;
			do {
				neighbor_building_or_anchor =
					&spiel_BuildingStateData.lpGebaeudeINST[stage_count_or_loop_cursor * 0xa9];
				if (neighbor_building_or_anchor != construction_building && *neighbor_building_or_anchor &&
					(object_or_script_handle = *(int*) (neighbor_building_or_anchor + 0x61)) != 0) {
					d3_TransformPoint(
						(char*) object_or_script_handle,
						(char*) (object_or_script_handle + 0x4c),
						position_delta_or_sphere_center
					);
					position_delta_or_sphere_center[0] =
						position_delta_or_sphere_center[0] - *(float*) (world_position_or_game_time + 0);
					position_delta_or_sphere_center[1] =
						position_delta_or_sphere_center[1] - *(float*) (world_position_or_game_time + 4);
					position_delta_or_sphere_center[2] =
						position_delta_or_sphere_center[2] - *(float*) (world_position_or_game_time + 8);
					candidate_distance = sqrt(
						position_delta_or_sphere_center[2] * position_delta_or_sphere_center[2] +
						position_delta_or_sphere_center[1] * position_delta_or_sphere_center[1] +
						position_delta_or_sphere_center[0] * position_delta_or_sphere_center[0]
					);
					if (candidate_distance < nearest_distance_or_sphere_radius &&
						(object_or_script_handle = (int) d3_FindSceneObject(
							 (
								 char*
							 ) *(int*) (&spiel_BuildingStateData.lpGebaeudeINST[stage_count_or_loop_cursor * 0xa9] +
										0x61),
							 0x100,
							 0,
							 "dummy_TUER"
						 )) != 0) {
						command_id_or_scene_selection = object_or_script_handle;
						nearest_distance_or_sphere_radius = candidate_distance;
					}
				}
				stage_count_or_loop_cursor++;
			} while (stage_count_or_loop_cursor < 0x100);
			if (command_id_or_scene_selection && state_or_stage_result &&
				(object_or_script_handle = evt_LoadGfxScript((char*) ((int) "SpecialEvents\\Hausbau_2.esc"))) != 0) {
				evt_CallScriptFunction(
					object_or_script_handle,
					3,
					state_or_stage_result,
					command_id_or_scene_selection,
					2
				);
				*(int*) (object_or_script_handle + 0xc8c) = 1;
				*(int*) (object_or_script_handle + 0x104) = 0;
				((HE_ACTION_RECORD*) buildAction)->f_bc = *(int*) (object_or_script_handle + 0x100);
				evt_RunGfxScript(object_or_script_handle);
			}
			d3_SelectSceneContext(savedContext, 1);
		}
		stage_count_or_loop_cursor = ((HE_ACTION_RECORD*) buildAction)->f_c0;
		((HE_ACTION_RECORD*) buildAction)->f_c8.s32 =
			((HE_ACTION_RECORD*) buildAction)->f_c8.s32 + accumulated_work_minutes / stage_count_or_loop_cursor;
		((HE_ACTION_RECORD*) buildAction)->f_b4.s32 = accumulated_work_minutes % stage_count_or_loop_cursor;
		gm_AddTime((void*) (buildAction + 0x52), 0, stage_count_or_loop_cursor, 0);
		if (d3_CurrentContextIndex == 0) {
			if (((HE_ACTION_RECORD*) buildAction)->f_c8.s32 <= ((HE_ACTION_RECORD*) buildAction)->f_c4.s32) {
				d3_UpdateBuildStageMeshes(buildAction);
			}
			if (((HE_ACTION_RECORD*) buildAction)->f_c8.s32 == 2 && (((HE_ACTION_RECORD*) buildAction)->flags.u8 & 2)) {
				for (stage_count_or_loop_cursor = 0; stage_count_or_loop_cursor < 31; stage_count_or_loop_cursor++) {
					((int*) object_name_or_message_payload)[stage_count_or_loop_cursor] = 0;
				}
				cm_RequestSysMessage(0xc, object_name_or_message_payload);
			}
		}
		if (((HE_ACTION_RECORD*) buildAction)->f_c8.s32 > ((HE_ACTION_RECORD*) buildAction)->f_c4.s32) {
			float sphere_radius;
			d3_SelectSceneContext(0, 1);
			if (((HE_ACTION_RECORD*) buildAction)->f_bc != -1) {
				state_or_stage_result = evt_FindScriptById(((HE_ACTION_RECORD*) buildAction)->f_bc);
				if (state_or_stage_result) {
					evt_RequestScriptExit(state_or_stage_result);
				}
				((HE_ACTION_RECORD*) buildAction)->f_bc = -1;
			}
			if (savedContext) {
				d3_InflateObjectTree(((BUILDING_RECORD*) construction_building)->scene_object.s32);
#if defined(REBREW_GOLD)
				*(unsigned char*) (((BUILDING_RECORD*) construction_building)->scene_object.s32 + 0x213) |= 4;
#else
				*(unsigned char*) (((BUILDING_RECORD*) construction_building)->scene_object.s32 + 0x217) |= 1;
#endif
			}
			d3_UpdateBuildStageMeshes(buildAction);
			if (((BUILDING_RECORD*) construction_building)->scene_object.s32) {
				state_or_stage_result = gm_GetSeason((int) &gm_ClockTimestampNow);
				if (state_or_stage_result == 1) { /* NOLINT(bugprone-branch-clone): keep native season branches. */
					d3_CurrentSeason = (char) state_or_stage_result;
				}
				else if (state_or_stage_result == 0) {
					d3_CurrentSeason = 0;
				}
				else if (state_or_stage_result == 2) {
					d3_CurrentSeason = (char) state_or_stage_result;
				}
				else if (state_or_stage_result == 3) {
					d3_CurrentSeason = (char) state_or_stage_result;
				}
				d3_ApplySeasonTextureSet(((BUILDING_RECORD*) construction_building)->scene_object.s32);
			}
			if (d3_SceneCellTree) {
				d3_PopulateQuadtreeNode(((BUILDING_RECORD*) construction_building)->scene_object.s32, d3_SceneCellTree);
			}
			state_or_stage_result = ((BUILDING_RECORD*) construction_building)->scene_object.s32;
			if (state_or_stage_result && *(int*) (state_or_stage_result + 0x218) == 1) {
				d3_SetSubtreeVisible(state_or_stage_result, 1);
			}
			owner_kind_or_building_type =
				((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
										0x2))[((BUILDING_RECORD*) construction_building)->slot_index.u16]
					.kind;
			if (owner_kind_or_building_type == 6 || owner_kind_or_building_type == 5 ||
				owner_kind_or_building_type == 7) {
				d3_CreateEntityFlagPennant(construction_building);
			}
			d3_ReleaseUnusedSceneObjects();
#if defined(REBREW_GOLD)
			if (*(int*) (((BUILDING_RECORD*) construction_building)->scene_object.s32 + 0x1cc) == 0) {
				d3_InflateObject((char*) ((BUILDING_RECORD*) construction_building)->scene_object.s32);
			}
#endif
			if (*(int*) (((BUILDING_RECORD*) construction_building)->scene_object.s32 + 0x1ec)) {
				if (d3_ComputeObjectBoundingSphere(
						(char*) ((BUILDING_RECORD*) construction_building)->scene_object.s32,
						(char*) d3_ActiveCamera,
						position_delta_or_sphere_center,
						&sphere_radius
					)) {
					expanded_sphere_radius = (sphere_radius * 1.8);
					state_or_stage_result = evt_LoadGfxScript((char*) ((int) "Effekte/geb_bauen.esc"));
					if (state_or_stage_result) {
						evt_CallScriptFunction(
							state_or_stage_result,
							6,
							(int) position_delta_or_sphere_center[0],
							(int) position_delta_or_sphere_center[1],
							(int) position_delta_or_sphere_center[2],
							(int) sphere_radius,
							expanded_sphere_radius,
							((BUILDING_RECORD*) construction_building)->scene_object.s32
						);
						*(int*) (state_or_stage_result + 0x104) = 0;
					}
				}
			}
			rd_ConnectBuildingToSupermap(
				((BUILDING_RECORD*) construction_building)->scene_object.s32,
				*construction_building
			);
			if (((HE_ACTION_RECORD*) buildAction)->flags.u8 & 2) {
				cm_RequestChangeBits(((BUILDING_RECORD*) construction_building)->entity_id.s32, 0x5a, 2, 0, 1);
				if (*construction_building >= 4 && *construction_building <= 7) {
					pos14_7f4c00 completion_time;

					completion_time = gm_ClockTimestampNow;
					cm_BeginPacketFieldDelta(
						construction_building,
						((BUILDING_RECORD*) construction_building)->entity_id.s32
					);
					cm_AppendPacketFieldDelta(1, 0xe, 0x69, &completion_time);
					cm_RequestChangeAttribute();
				}
				if (((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
											0x2))[((BUILDING_RECORD*) construction_building)->slot_index.u16]
						.kind == 6) {
					if (*construction_building >= 4 && *construction_building <= 7) {
						io_FormatTextBuffer(messageText, 0x1c2f, construction_building);
						he_MessageBoxQuickjump(
							(
								(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							)[((BUILDING_RECORD*) construction_building)->slot_index.u16]
								.entity_id,
							((HE_ACTION_RECORD*) buildAction)->f_10,
							messageText,
							1,
							0x5f6,
							((BUILDING_RECORD*) construction_building)->entity_id.s32,
							-1,
							0,
							(char*) ((int) "_NACHRICHTEN_HS_49")
						);
					}
					else {
						io_FormatTextBuffer(messageText, 0x1c27, construction_building);
						he_MessageBoxQuickjump(
							(
								(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							)[((BUILDING_RECORD*) construction_building)->slot_index.u16]
								.entity_id,
							((HE_ACTION_RECORD*) buildAction)->f_10,
							messageText,
							0,
							0x5f6,
							((BUILDING_RECORD*) construction_building)->entity_id.s32,
							-1,
							0,
							(char*) ((int) "_NACHRICHTEN_HS_49")
						);
					}
					sb_PlayVoice((int) d3snd_SystemSampleBank, ((int) "NeuesGebaeude_s"), 1, 0x3f, 0x7f, 0, 0);
				}
				owner_kind_or_building_type =
					((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
											0x2))[((BUILDING_RECORD*) construction_building)->slot_index.u16]
						.kind;
				if (owner_kind_or_building_type == 6 || owner_kind_or_building_type == 5) {
					prototype_or_entity_id_cursor =
						(int) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))->entity_id;
					do {
						if ((*(char*) (prototype_or_entity_id_cursor - 2) == 6 ||
							 *(char*) (prototype_or_entity_id_cursor - 2) == 7) &&
							*(int*) prototype_or_entity_id_cursor !=
								((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))
									[((BUILDING_RECORD*) construction_building)->slot_index.u16]
										.entity_id) {
							io_FormatTextBuffer(
								messageText,
								0x1c30,
								((BUILDING_RECORD*) construction_building)->slot_index.u16,
								(void*) (*construction_building * 0xe + 0x48e)
							);
							he_MessageBoxQuickjump(
								*(int*) prototype_or_entity_id_cursor,
								-1,
								messageText,
								0,
								0x607,
								((BUILDING_RECORD*) construction_building)->entity_id.s32,
								-1,
								0,
								(char*) ((int) "_NACHRICHTEN_HS_50")
							);
						}
						prototype_or_entity_id_cursor += sizeof(ENTITY_RECORD);
					} while (prototype_or_entity_id_cursor <
							 (int) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[768].entity_id);
				}
				for (stage_count_or_loop_cursor = 0; stage_count_or_loop_cursor < 31; stage_count_or_loop_cursor++) {
					((int*) object_name_or_message_payload)[stage_count_or_loop_cursor] = 0;
				}
				cm_RequestSysMessage(0xc, object_name_or_message_payload);
			}
			owner_kind_or_building_type = *construction_building;
			if (owner_kind_or_building_type >= 4 && owner_kind_or_building_type <= 7) {
				if (!(
						 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[((BUILDING_RECORD*) construction_building)->slot_index.u16]
						 .current_building_ptr ||
					*(unsigned char*) ((ENTITY_RECORD*) ((
															 char*
					) spiel_ActorSlots.gm_EntitySlotTable))[((BUILDING_RECORD*) construction_building)->slot_index.u16]
							.current_building_ptr <= owner_kind_or_building_type) {
					((ENTITY_RECORD*) ((
										   char*
					) spiel_ActorSlots.gm_EntitySlotTable))[((BUILDING_RECORD*) construction_building)->slot_index.u16]
						.current_building_ptr = (char*) construction_building;
				}
			}
			sim_PriorityUpdate(
				(void*) ((int) &(
					(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
				)[((BUILDING_RECORD*) construction_building)->slot_index.u16]),
				(int) construction_building
			);
			d3_SelectSceneContext(savedContext, 1);
			*(int*) (buildAction + 0x7c) = 0;
			he_FreeAction((void*) buildAction);
			return;
		}
		break;

	case 0:
	case 1:
		gm_ResolveEntityById((void**) &construction_building, 0, 0, ((HE_ACTION_RECORD*) buildAction)->f_b8);
		d3_SelectSceneContext(0, 1);
		if (((HE_ACTION_RECORD*) buildAction)->f_bc != -1) {
			state_or_stage_result = evt_FindScriptById(((HE_ACTION_RECORD*) buildAction)->f_bc);
			if (state_or_stage_result) {
				evt_RequestScriptExit(state_or_stage_result);
			}
			((HE_ACTION_RECORD*) buildAction)->f_bc = -1;
		}
		((HE_ACTION_RECORD*) buildAction)->f_c8.s32 = ((HE_ACTION_RECORD*) buildAction)->f_c4.s32 + 1;
		d3_UpdateBuildStageMeshes(buildAction);
		if ((((HE_ACTION_RECORD*) buildAction)->flags.u8 & 2) && construction_building) {
			cm_RequestDestroyBuilding(((BUILDING_RECORD*) construction_building)->entity_id.s32);
			for (stage_count_or_loop_cursor = 0; stage_count_or_loop_cursor < 31; stage_count_or_loop_cursor++) {
				((int*) object_name_or_message_payload)[stage_count_or_loop_cursor] = 0;
			}
			cm_RequestSysMessage(0xc, object_name_or_message_payload);
		}
		d3_SelectSceneContext(savedContext, 1);
		he_FreeAction((void*) buildAction);
		return;
	}
	return;
}
#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00575450 */
void he_StartGebaeudeBauen(char* action)
{
}

/* ADDRESS: GOLDTL 0x00575460 */
void he_RunGebaeudeBauen(char* action)
{
}

#endif
/* ADDRESS: GOLD 0x0056d070 */
/* ADDRESS: GOLDTL 0x00575470 */
/* ADDRESS: GOLDDETL 0x0055b3d0 */
/* ADDRESS: GOLDDE 0x0056cdd0 */
void he_StartMissionCheck(char* o)
{
	*(pos14_7f4c00*) (o + 0x52) = *(pos14_7f4c00*) (o + 0x44);
	*(int*) (o + 0x70) = 0;
	*(pos14_7f4c00*) (o + 0x60) = *(pos14_7f4c00*) (o + 0x44);
	*(int*) (o + 0xac) = -1;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 0xa, 0);
}

/* ADDRESS: GOLDDETL 0x0055b440 */
/* ADDRESS: GOLDDE 0x0056ce40 */
void he_RunMissionCheck(char* u)
{
	struct req q;
	int i;
	int r;

	if ((*(char*) &gm_SelectedMissionIndex) <= -1) {
		he_FreeAction(u);
		return;
	}
	for (i = 0; i < 128; i++) {
		if (((rec24*) gm_mission_Storage.gm_MissionJobs)[i].f0 != 0 &&
			((rec24*) gm_mission_Storage.gm_MissionJobs)[i].f4 ==
				((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house]
					.entity_id) {
			break;
		}
	}
	if (i >= 128) {
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 0x1e, 0);
		return;
	}
	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		if (((rec24*) gm_mission_Storage.gm_MissionJobs)[i].f20 == 0 &&
			(unsigned short) gm_ClockTimestampNow.b < 0x16 &&
			gm_CheckMissionCondition((struct Cmd*) &((rec24*) gm_mission_Storage.gm_MissionJobs)[i]) != 0) {
			((rec24*) gm_mission_Storage.gm_MissionJobs)[i].f20 = 1;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
			((HE_ACTION_RECORD*) u)->action_state = 1;
			return;
		}
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 10, 0);
		return;
	case 1:
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
		if (((rec24*) gm_mission_Storage.gm_MissionJobs)[i].f20 == 1 &&
			(unsigned short) gm_ClockTimestampNow.b < 0x16 && gm_ActiveMissionEntityId == -1) {
			q.who = ((rec24*) gm_mission_Storage.gm_MissionJobs)[i].f4;
			((HE_ACTION_RECORD*) u)->f_ac.s32 = ((int (*)(int, struct req*)) cm_RequestSysMessage)(8, &q);
			((HE_ACTION_RECORD*) u)->action_state = 2;
			return;
		}
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 1, 0, 0);
		((HE_ACTION_RECORD*) u)->action_state = 1;
		return;
	case 2:
		r = cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->f_ac.s32);
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
		if (r == 0) {
			return;
		}
		if (r == 1) {
			((HE_ACTION_RECORD*) u)->action_state = 0;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0x18, 0, 0);
			return;
		}
		((HE_ACTION_RECORD*) u)->action_state = 1;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 0x1e, 0);
		return;
	case -2:
	case -1:
		he_FreeAction(u);
		break;
	}
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00005756f0 */
/* ADDRESS: GOLDDETL 0x0055b650 */
void he_FreeActionHandlerThunk(void)
{
	((void (*)(void)) he_FreeAction)();
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00575700 */
void he_RunAction0x4dNoop(char* action)
{
}

#endif
/* ADDRESS: GOLDDETL 0x0055b660 */
/* ADDRESS: GOLDDE 0x0056d050 */
int he_RegisterCoreActionHandlers(void)
{
	if (he_RegisterHandler(3, he_StartAbbau, he_RunAbbau) != 0) {
		return 1;
	}
	he_RegisterActionMeta(3, "Abbau", 1, 0x501, 0xac);
	if (he_RegisterHandler(4, he_AllocProduktion, he_RunProduktion) != 0) {
		return 1;
	}
	he_RegisterActionMeta(4, "Produktion", 1, 0x4ff, 0xac);
#if defined(REBREW_GOLD)
	if (he_RegisterHandler(5, he_RunFreeAction, (handler) d2_NoOp) != 0) {
		return 1;
	}
#elif defined(REBREW_GOLDDETL)
	if (he_RegisterHandler(5, (handler) he_FreeActionHandlerThunk, he_RunFreieArbeit) != 0) {
		return 1;
	}
#else
	if (he_RegisterHandler(5, (handler) he_FreeActionThunk, he_RunFreieArbeit) != 0) {
		return 1;
	}
#endif
	if (he_RegisterHandler(8, he_StartSuchen, he_RunSuchen) != 0) {
		return 1;
	}
	he_RegisterActionMeta(8, "Suchen", 1, 0x500, 0xac);
	if (he_RegisterHandler(9, he_StartResourceSuchen, he_RunResourceSuchen) != 0) {
		return 1;
	}
	he_RegisterActionMeta(9, "Suchen", 1, 0x500, -1);
#if defined(REBREW_GOLD)
	if (he_RegisterHandler(0xa, (handler) d2_NoOp, he_RunNeueVorkommenSuchen) != 0) {
		return 1;
	}
#else
	if (he_RegisterHandler(0xa, (handler) he_StartVorkommenGefundenMsg, he_RunNeueVorkommenSuchen) != 0) {
		return 1;
	}
#endif
	if (he_RegisterHandler(0xb, he_StartHandelsrouteTrade, he_RunHandelsrouteTrade) != 0) {
		return 1;
	}
	if (he_RegisterHandler(0xc, he_StartAction0x0c, he_RunAction0x0c) != 0) {
		return 1;
	}
	if (he_RegisterHandler(0xd, he_AllocGebaeudeBauen, gm_HandleHausbau) != 0) {
		return 1;
	}
#if defined(REBREW_GOLD)
	if (he_RegisterHandler(0xe, (handler) d2_NoOp, (handler) d2_NoOp) != 0) {
		return 1;
	}
#else
	if (he_RegisterHandler(0xe, he_StartGebaeudeBauen, he_RunGebaeudeBauen) != 0) {
		return 1;
	}
#endif
	if (he_RegisterHandler(0x4c, he_StartMissionCheck, he_RunMissionCheck) != 0) {
		return 1;
	}
#if defined(REBREW_GOLD)
	return he_RegisterHandler(0x4d, he_RunFreeAction, HE_NOOP_RUN_HANDLER) != 0;
#else
	return he_RegisterHandler(0x4d, (handler) he_FreeActionHandlerThunk, HE_NOOP_RUN_HANDLER) != 0;
#endif
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x005758e0 */
int he_ShutdownCoreActionHandlers(void)
{
	return 0;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005758f0 */
void gm_PlayerActionCleanupNoop(void)
{
}

#endif
