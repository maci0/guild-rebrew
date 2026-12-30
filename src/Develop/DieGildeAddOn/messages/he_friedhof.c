/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity.h"
#include <math.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/client_game_tables.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/gv_slot_entry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
/* clang-format on */

/* Unreferenced 64-bit building category mask kept for .rdata layout parity across clients. */
const unsigned int he_FriedhofBuildingCategoryMask[2] = {0x807c4116U, 1U};

#if defined(REBREW_GOLD)
#define BUTTON_ACCEPT_OR_REFUSE 0
#else
#define BUTTON_ACCEPT_OR_REFUSE 2
#endif

typedef struct EntityRec {
	unsigned short idx;
	char pad_02[0x16a];
	void* home;
	char pad_170[0x14];
	void* f_184;
} EntityRec;

typedef struct BuildingRec {
	unsigned char type;
	char pad_01[0x5b];
	signed char f_5c;
} BuildingRec;

typedef struct CrimeProto {
	char pad_00[0x247];
	unsigned char f_247;
	char pad_248[5];
} CrimeProto;

/* one bit per building category */
typedef struct {
	int low;
	int high;
} CATEGORY_MASK;

typedef struct Req578 {
	int a;
	int b;
	int c;
	int d;
} Req578;

typedef struct Msg578 {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int f08;
	int f0c;
	int f10;
	int f14;
	char pad18[0x10];
	int f28;
	int f2c;
	int f30;
	unsigned short f34;
	unsigned char f36;
	char pad37[0x21];
	int f58;
	int f5c;
	int f60;
	int f64;
	char pad68[0xf8 - 0x68];
} Msg578;

struct house {
	char pad0[0x1cc];
	unsigned char flags;
	char pad1cd[0x4f];
};

typedef struct BuildingRow5797 {
	unsigned char kind;
	char fields[0x24c];
} BuildingRow5797;

typedef struct {
	short w[7];
} Time5797;

typedef struct HE_FRIEDHOF_PLACE_CTX {
	char pad0[8];
	unsigned short idx; /* 0x08 */
	char padA[2];
	int xc;  /* 0x0c */
	int x10; /* 0x10 */
	char pad14[0x52 - 0x14];
	GM_CLOCK_TIMESTAMP pos52; /* 0x52 */
	char pad60[0x70 - 0x60];
	int status; /* 0x70 */
	char pad74[0x8c - 0x74];
	int x8c; /* 0x8c */
	char pad90[0xac - 0x90];
	float add;         /* 0xac */
	int xb0;           /* 0xb0 */
	unsigned char xb4; /* 0xb4 */
	char padb5[0xb8 - 0xb5];
	int xb8;                  /* 0xb8 */
	GM_CLOCK_TIMESTAMP posBC; /* 0xbc */
} HE_FRIEDHOF_PLACE_CTX;

typedef struct house_he_RunUpgraden house_he_RunUpgraden;

struct house_he_RunUpgraden {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x214];
};

typedef struct Time Time;

struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	GM_CLOCK_TIMESTAMP when;
	unsigned char code;
	char pad37[0x21];
	int who;
	int other;
	int value;
	char pad64[0x94];
};

/* SIZE 0x58 */
typedef struct {
	char pad0[0x4c];
	float x;
	float y;
	float z;
} HE_FRIEDHOF_POS_VIEW;

#pragma pack(push, 1)
/* SIZE 0xa9 */
typedef struct {
	unsigned char office;
	char pad1[0x26];
	unsigned short owner;
	char pad29[0x38];
	HE_FRIEDHOF_POS_VIEW* pos;
	char pad65[0x44];
} HE_FRIEDHOF_BLD_VIEW;

/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad1[0x24c];
} Office57aa;

#pragma pack(pop)
/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char type;
	char pad3;
	int owner;
	char pad8[0x164];
	HE_FRIEDHOF_BLD_VIEW* home;
	HE_FRIEDHOF_BLD_VIEW* work;
	char pad174[0xa8];
} HE_FRIEDHOF_UNIT_VIEW;

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} HE_FRIEDHOF_VEC3;

typedef struct Bld57aa_he_RunAction0x90 Bld57aa_he_RunAction0x90;

/* SIZE 0x21c */
struct HE_GRAVEYARD_ENTITY_VIEW {
	char pad[2];
	char kind;
	char pad2[0x219];
};

#pragma pack(push, 1)
/* SIZE 0x24d */
struct good {
	unsigned char kind;
	char pad[0x24c];
};

#pragma pack(pop)
typedef struct {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	GAME_TIMESTAMP at;
	unsigned char code;
	char pad37[0x21];
	unsigned char who;
	char pad59[3];
	int other;
	char pad60[0x98];
} Msg5;

int he_Register(int, void (*)(char*), void (*)(char*));
void he_RunHeimsuchung(char* obj);
void he_RunRohstoffsuchen(char* event);
void he_StartDeathPact(char* action);
void he_RunDeathPact(char* event);
void he_RunDeathPactCollection();
void he_RunAction0x93(char* e);

#if defined(REBREW_GOLD)
void he_ResetActionEndTime(char*);
#endif
void cm_RequestChangeFloat(int, int, float);
void* he_ff_Handlung(int, ...);
void* he_fn_Handlung(void);
void he_FreeHandlungsEinheit(char*);
void gm_AddTime(void*, int, int, int);
void gm_ModifyHealth(int, int);
int ch_StartMovement(unsigned int, unsigned int, int, int, int, char*);
void* gm_StartFilteredEntitySearch(int, int, int);
void* gm_LookupEntityRecordById(int);
double gm_RandomFloat01(void);
int gm_RandomMod(unsigned short n);
void he_NotifyFriedhof12(char* recipient);
void he_NotifyFriedhof13(char* recipient);
void he_NotifyHauchDesVerfalls(char* recipient, char* entity, char* id, int includeDetails);
void he_ShowFriedhofMessage(char* recipient, char* entity, char* other_entity);
int ai_CollectMatchingBuildings(unsigned short*, int, CATEGORY_MASK, float, float, int, int*);
extern int gm_CalcScaledWealthValue(char*);
extern int gm_AmountToUnits(int, unsigned char);
extern void cm_SendCopyEntityData(void*);
void cm_RequestChangeBits(int, int, int, int, int);
int gm_VergleicheDatum(void* first_time, void* second_time);
int he_OpenForm(char*, int, int, char*, int);
void snd_SpeechQueued(int, int, char*, int, int);
void* gm_ff_Objekt(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
extern int gm_time_GetRealSeason(int* p);
extern int gm_time_DeltaTime(void* p, void* v);
extern int gm_GetBuildingTechEffect(void* p, int a, int b);
extern char* gm_FindBuildingOwner(void* p);
extern int gm_eval_SlotVoll(int a, int b, int c);
extern void cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, char marketId, int flags);
char* gm_SearchTable67(int);
GV_SLOT_ENTRY* gv_GetSlotEntry(int a, int b, unsigned char c);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
int gm_CalcElapsedWorkMinutes(Time* start, Time* end, char* building);
char* gm_SetupEntityQuery(char*);
int gm_GetKindRecord(int type, int* out);
int he_InflictAffliction(ENTITY_SLOT* off, float chance, int kind, float* out);
EVT_SCRIPT_RECORD* evt_FindById(int);
EVT_SCRIPT_RECORD* evt_OpenScript(const char* name);
void d3_SelectUniverse(int, int);
void d3r_World(char*, char*, float*);
void evt_RunScriptWithCommandline(char* o, int n, ...);
void evt_ExitScript(char*);
void gv_SendExtendProductionTime(char*, unsigned char*, int, int, short, int);
void gv_SendSetGraveOwner(int, unsigned char*, int, int);
char* gm_FindNextFilteredEntity(void);
int gm_GetEntityRelation(int a, int b);
char* gm_FindBuildingPrimarySlot(char*);
char* gm_fn_Objekt(void);
void he_StartAction0x88(char* u);
void he_RunHauchDesVerfalls(char* event);
void he_StartDeathPactPrompt(char* event);
void he_AcceptDeathPactPayment(void* recipient, void* entity);
void he_DeclineDeathPactPayment(void* recipient, void* entity);
void he_StartRohstoffsuchen(char* event);
void he_StartAction0x8e(char* action);
int he_StartUpgraden(char* p);
void he_UpdateNecromancerFog(char* u);

#if !defined(REBREW_GOLD) || defined(REBREW_GOLDDE)
void he_StartMeisterpruefung(char* obj);
#endif

/* ADDRESS: GOLDDETL 0x0055df80 */
/* ADDRESS: GOLDDE 0x0056f980 */
int he_RegisterFriedhofHandlers(void)
{
	if (he_Register(0x88, (void (*)(char*)) he_StartAction0x88, (void (*)(char*)) he_RunHeimsuchung) ||
		he_Register(0x89, (void (*)(char*)) he_StartHauchDesVerfalls, (void (*)(char*)) he_RunHauchDesVerfalls) ||
		he_Register(0x8c, (void (*)(char*)) he_StartRohstoffsuchen, (void (*)(char*)) he_RunRohstoffsuchen) ||
		he_Register(0x8d, (void (*)(char*)) he_StartGrabpflege, (void (*)(char*)) he_RunGrabpflege) ||
		he_Register(0x8a, (void (*)(char*)) he_StartDeathPact, (void (*)(char*)) he_RunDeathPact) ||
#if defined(REBREW_GOLDDETL)
		he_Register(
			0x8b,
			(void (*)(char*))(void (*)(void)) he_StartMeisterpruefung,
			(void (*)(char*)) he_HandleDeathPactPrompt
		) ||
#else
		he_Register(
			0x8b,
			(void (*)(char*))(void (*)(void)) he_StartDeathPactPrompt,
			(void (*)(char*)) he_HandleDeathPactPrompt
		) ||
#endif
		he_Register(0x8d, (void (*)(char*)) he_StartGrabpflege, (void (*)(char*)) he_RunGrabpflege) ||
		he_Register(0x8e, (void (*)(char*)) he_StartAction0x8e, (void (*)(char*)) he_RunDeathPactCollection) ||
		he_Register(0x8f, (void (*)(char*)) he_StartUpgraden, (void (*)(char*)) he_RunUpgraden) ||
		he_Register(0x90, (void (*)(char*)) he_StartAction0x90, (void (*)(char*)) he_RunAction0x90) ||
		he_Register(0x91, (void (*)(char*)) he_StartNecromancerFog, (void (*)(char*)) he_UpdateNecromancerFog) ||
		he_Register(0x93, (void (*)(char*)) he_StartAction0x93, (void (*)(char*)) he_RunAction0x93) ||
#if defined(REBREW_GOLD)
		he_Register(0x94, (void (*)(char*)) he_ResetActionEndTime, (void (*)(char*)) he_RunFriedhofStealAction) ||
		he_Register(
			0x92,
			(void (*)(char*))(void (*)(void)) he_StartDeathPactPrompt,
			(void (*)(char*)) he_RunMeisterpruefung
		)) {
#else
		he_Register(0x94, (void (*)(char*)) he_StartFriedhofStealAction, (void (*)(char*)) he_RunFriedhofStealAction) ||
		he_Register(
			0x92,
			(void (*)(char*))(void (*)(void)) he_StartMeisterpruefung,
			(void (*)(char*)) he_RunMeisterpruefung
		)) {
#endif
		return 1;
	}
	he_RegisterActionMeta(0x8d, "grabpflege", 1, 0x513, -1);
	he_RegisterActionMeta(0x8c, "Rohstoffsuchen", 1, 0x500, 0xac);
	he_RegisterActionMeta(0x8f, "Upgraden", 0, 0x512, -1);
	he_RegisterActionMeta(0x8a, 0, 0, 0x514, -1);
	he_RegisterActionMeta(0x88, 0, 0, 0x511, -1);
	return 0;
}

/* ADDRESS: GOLDDETL 0x0055e1c0 */
/* ADDRESS: GOLDDE 0x0056fbc0 */
void gm_IncreaseEntityStat(ENTITY_SLOT* entity, int steps)
{
	float f;
	float x;
	float s;
	float t;
	int n;

	if (entity != 0) {
		f = (steps & 0xffff);
		if (f <= entity->rotation.f32) {
			cm_RequestChangeFloat(entity->entity_id.s32, 0x1c, entity->pos_z.f32 - entity->scale.f32);
		}
		else {
			x = entity->pos_z.f32;
			s = entity->pos_y;
			for (n = (f - entity->rotation.f32); n > 0; n--) {
				t = s / x;
				x = x - s + t;
			}
			cm_RequestChangeFloat(entity->entity_id.s32, 0x1c, x - entity->scale.f32);
		}
	}
}

/* ADDRESS: GOLDDETL 0x0055e250 */
/* ADDRESS: GOLDDE 0x0056fc50 */
void he_StartAction0x88(char* u)
{
	char text[0x400];
	HE_ACTION_RECORD* o;

	if (u[0x78] & 4) {
		return;
	}
	for (o = he_ff_Handlung(1, 0, 0x88); o != 0; o = he_fn_Handlung()) {
		if (((char*) o) != u && o->house == ((HE_ACTION_RECORD*) u)->house &&
			o->f_b0 == ((HE_ACTION_RECORD*) u)->f_b0) {
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
			io_sprintf(text, 0x4096, ((HE_ACTION_RECORD*) u)->f_b0);
			he_PostEntityMessage(
				(&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house])
					->entity_id,
				-1,
				text,
				0,
				0x5fa,
				0
			);
			return;
		}
	}
	*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 1, 0);
	if (((HE_ACTION_RECORD*) u)->f_b4.s32 == -1) {
		((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
		return;
	}
	((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(0, u);
	gm_ModifyHealth(
		(&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house])
			->entity_id,
		-((HE_ACTION_RECORD*) u)->f_b8
	);
}

/* Runs the plague-heimsuchung action message through its states and updates
 * the action duration it reports back to the caller. */
/* ADDRESS: GOLD 0x00570030 */
/* ADDRESS: GOLDTL 0x005784d0 */
/* ADDRESS: GOLDDETL 0x0055e3a0 */
/* ADDRESS: GOLDDE 0x0056fda0 */
void he_RunHeimsuchung(char* obj)
{
	ENTITY_SLOT* lager;
	int state;
	int h;
	BUILDING_RECORD* res;

	lager = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) obj)->f_b4.s32);
	if (lager == 0) {
		he_FreeHandlungsEinheit(obj);
		return;
	}
	state = ((HE_ACTION_RECORD*) obj)->action_state;
	if (state == -1 || state == -2) {
		he_AssignActionSlot(0, 0, lager->entity_index.u16, (unsigned char*) obj);
		he_FreeHandlungsEinheit(obj);
		return;
	}
	if (((HE_ACTION_RECORD*) obj)->flags.u8 & 4) {
		return;
	}
	h = ((HE_ACTION_RECORD*) obj)->pending_command_id;
	if (h != -1 && cm_GetCommandStatus(h) == 0) {
		return;
	}
	state = ((HE_ACTION_RECORD*) obj)->action_state;
	((HE_ACTION_RECORD*) obj)->pending_command_id = -1;
	switch (state) {
	case 0:
		if (cm_GetCommandStatus(-1) == 0) {
			return;
		}
		he_AssignActionSlot(0, 0, lager->entity_index.u16, (unsigned char*) obj);
		res = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) obj)->f_ac.s32);
		if (res == 0) {
			*(GM_CLOCK_TIMESTAMP*) (obj + 0x52) = gm_ClockTimestampNow;
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
			return;
		}
		((HE_ACTION_RECORD*) obj)->f_bc =
			ch_StartMovement(lager->entity_id.u32, res->entity_id.u32, -1, 0, 1, "HEIMSUCHUNG");
		cm_SendSetHE(2, obj);
		return;
	case 2:
		((HE_ACTION_RECORD*) obj)->f_bc = -1;
		if (*(int*) (lager->character_instance.s32 + 0x128) != 0) {
			*(GM_CLOCK_TIMESTAMP*) (obj + 0x52) = gm_ClockTimestampNow;
			gm_AddTime(obj + 0x52, 0, 4, 0);
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(2, obj);
			return;
		}
		if (gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) obj)->f_ac.s32) != 0) {
			*(GM_CLOCK_TIMESTAMP*) (obj + 0x52) = gm_ClockTimestampNow;
			h = (int) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) obj)->f_b0);
			if (h != 0) {
				gm_AddTime(obj + 0x52, 0x18, 0, 0);
				he_NotifyHeimsuchung(
					((char*) &(
						(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[((HE_ACTION_RECORD*) obj)->house]),
					(char*) h,
					obj + 0x52
				);
			}
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(3, obj);
			return;
		}
		*(GM_CLOCK_TIMESTAMP*) (obj + 0x52) = gm_ClockTimestampNow;
		((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
		return;
	case 3:
		if (lager->home_building.s32 == 0) {
			*(GM_CLOCK_TIMESTAMP*) (obj + 0x52) = gm_ClockTimestampNow;
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
			return;
		}
		((HE_ACTION_RECORD*) obj)->f_bc = ch_StartMovement(
			lager->entity_id.u32,
			*(unsigned int*) (lager->home_building.s32 + 1),
			-1,
			0,
			0,
			"HEIMSUCHUNG"
		);
		((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(4, obj);
		return;
	case 4:
		if (lager->home_building.s32 == 0) {
			*(GM_CLOCK_TIMESTAMP*) (obj + 0x52) = gm_ClockTimestampNow;
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
			return;
		}
		if (*(int*) (lager->character_instance.s32 + 0x128) != 0) {
			*(GM_CLOCK_TIMESTAMP*) (obj + 0x52) = gm_ClockTimestampNow;
			gm_AddTime(obj + 0x52, 0, 4, 0);
			return;
		}
		*(GM_CLOCK_TIMESTAMP*) (obj + 0x52) = gm_ClockTimestampNow;
		he_AssignActionSlot(0, 0, lager->entity_index.u16, 0);
		((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(5, obj);
		h = ((HE_ACTION_RECORD*) obj)->f_b8 >> 1;
		if (h < 1) {
			h = 1;
		}
		((HE_ACTION_RECORD*) obj)->due_year = ((HE_ACTION_RECORD*) obj)->due_year + h + 1;
		return;
	case 5:
		((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
		return;
	}
}

/* ADDRESS: GOLDDETL 0x0055e730 */
/* ADDRESS: GOLDDE 0x00570130 */
void he_StartHauchDesVerfalls(char* e)
{
	char buf[0x400];
	ENTITY_SLOT* p;
	HE_ACTION_RECORD* o;

	if ((e[0x78] & 4) != 0) {
		return;
	}
	p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
	for (o = he_ff_Handlung(1, 0, 0x89); o != 0; o = he_fn_Handlung()) {
		if (((char*) o) != e && o->house == ((HE_ACTION_RECORD*) e)->house &&
			o->f_b0 == ((HE_ACTION_RECORD*) e)->f_b0) {
			if (p != 0) {
				io_sprintf(buf, 0x40a2, p->entity_index.u16);
				he_PostEntityMessage(
					(&(
						 (ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					 )[((HE_ACTION_RECORD*) e)->house])
						->entity_id,
					-1,
					buf,
					0,
					0x5fa,
					0
				);
			}
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			he_FreeHandlungsEinheit(e);
			return;
		}
	}
	if (gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b4.s32) == 0) {
		he_FreeHandlungsEinheit(e);
		return;
	}
	((HE_ACTION_RECORD*) e)->f_bc = 0;
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 1, 0);
	gm_ModifyHealth(
		(&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) e)->house])
			->entity_id,
		-((HE_ACTION_RECORD*) e)->f_b8
	);
	((HE_ACTION_RECORD*) e)->action_state = 0;
	gm_TryRecordCrime(
		0x1b,
		1,
		(&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) e)->house])
			->entity_id,
		p != 0 ? p->entity_id.s32 : -1,
		p != 0 && p->current_building.p != 0 ? *(int*) (p->current_building.p + 1) : -1
	);
}

/* ADDRESS: GOLDTL 0x00578a10 */
/* ADDRESS: GOLDDE 0x005702e0 */
/* ADDRESS: GOLD 0x00570570 */
/* ADDRESS: GOLDDETL 0x0055e8e0 */
void he_RunHauchDesVerfalls(char* event)
{
	char* p;
	char* q;
	char* r;
	char* o;
	char* m;
	char* n;
	char* tbl;
	float t;
	int s;
	int inc;
	int who;
	int key;

	p = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
	s = -1;
	if (((HE_ACTION_RECORD*) event)->action_state == s || ((HE_ACTION_RECORD*) event)->action_state == -2) {
		goto tail1;
	}
	if (p == 0) {
		goto tail2;
	}
	switch (((HE_ACTION_RECORD*) event)->action_state) {
	case 0:
		he_AssignActionSlot(0, 0, ((EntityRec*) p)->idx, (unsigned char*) event);
		((HE_ACTION_RECORD*) event)->pending_command_id = s;
		((HE_ACTION_RECORD*) event)->action_state = ((HE_ACTION_RECORD*) event)->action_state + 1;
		return;
	case 1:
		q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_ac.s32);
		if (q == 0) {
			((HE_ACTION_RECORD*) event)->action_state = s;
			break;
		}
		ch_StartMovement(
			who,
			key,
			s,
			(int) (key = *(int*) (q + 1), who = ((HE_ACTION_RECORD*) event)->f_b4.s32, 0),
			1,
			"HAUCH DES VERFALLS"
		);
		((HE_ACTION_RECORD*) event)->action_state = ((HE_ACTION_RECORD*) event)->action_state + 1;
		return;
	case 2:
		gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_ac.s32);
		p = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
		if (p == 0) {
			((HE_ACTION_RECORD*) event)->action_state = s;
			return;
		}
		r = (char*) ((EntityRec*) p)->f_184;
		if (*(int*) (r + 0x128) != 0) {
			*(GM_CLOCK_TIMESTAMP*) &((HE_ACTION_RECORD*) event)->due_year = gm_ClockTimestampNow;
			gm_AddTime((void*) (event + 0x52), 0, 4, 0);
			return;
		}
		*(GM_CLOCK_TIMESTAMP*) &((HE_ACTION_RECORD*) event)->due_year = gm_ClockTimestampNow;
		gm_AddTime((void*) (event + 0x52), 1, 0, 0);
		n = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b0);
		m = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
		t = gm_CalcSkillDuelScore(m, n, 2);
		if (n != 0) {
			if (t + gm_RandomFloat01() > 1.0) {
				o = (char*) ((EntityRec*) m)->home;
				tbl = (char*) &((CrimeProto*) gm_QueryBaseRegistry.lpGebaeudePROT)[((BuildingRec*) o)->type];
				((HE_ACTION_RECORD*) event)->f_bc = 1;
				s = (unsigned short) gm_RandomMod(3) + ((CrimeProto*) tbl)->f_247 * 2 + ((BuildingRec*) o)->f_5c / 50;
				gm_IncreaseEntityStat((ENTITY_SLOT*) n, s);
				he_NotifyFriedhof12(n);
				((HE_ACTION_RECORD*) event)->action_state = ((HE_ACTION_RECORD*) event)->action_state + 1;
				return;
			}
			he_NotifyFriedhof13(n);
			((HE_ACTION_RECORD*) event)->f_bc = 0;
		}
		((HE_ACTION_RECORD*) event)->action_state = ((HE_ACTION_RECORD*) event)->action_state + 1;
		return;
	case 3:
		m = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
		if (m != 0 && (q = (char*) ((EntityRec*) m)->home) != 0) {
			ch_StartMovement(
				who,
				key,
				s,
				(int) (key = *(int*) (q + 1), who = ((HE_ACTION_RECORD*) event)->f_b4.s32, 0),
				0,
				"HAUCH DES VERFALLS"
			);
			((HE_ACTION_RECORD*) event)->action_state = ((HE_ACTION_RECORD*) event)->action_state + 1;
			return;
		}
		((HE_ACTION_RECORD*) event)->action_state = s;
		return;
	case 4:
		m = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
		if (m == 0 || (q = (char*) ((EntityRec*) m)->home) == 0) {
			((HE_ACTION_RECORD*) event)->action_state = s;
			return;
		}
		r = (char*) ((EntityRec*) m)->f_184;
		if (*(int*) (r + 0x128) != 0) {
			*(GM_CLOCK_TIMESTAMP*) &((HE_ACTION_RECORD*) event)->due_year = gm_ClockTimestampNow;
			gm_AddTime((void*) (event + 0x52), 0, 4, 0);
			return;
		}
		gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_ac.s32);
		n = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b0);
		tbl = (char*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + ((HE_ACTION_RECORD*) event)->house * 540);
		m = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
		if (n != 0 && tbl != 0 && m != 0) {
			if (((HE_ACTION_RECORD*) event)->f_bc != 0) {
				t = 1.0f - gm_GetEntitySkill(m, 1);
				if (!(t + gm_RandomFloat01() > 1.0)) {
					inc = 1;
				}
				else {
					inc = 0;
				}
				he_NotifyHauchDesVerfalls(tbl, m, n, inc);
			}
			else {
				he_ShowFriedhofMessage(tbl, m, n);
			}
		}
		((HE_ACTION_RECORD*) event)->action_state = -1;
		return;
	}
	return;
tail1:
	if (p != 0) {
		he_AssignActionSlot(0, 0, ((EntityRec*) p)->idx, 0);
	}
tail2:
	he_FreeHandlungsEinheit(event);
	return;
}

/* ADDRESS: GOLDTL 0x00578e10 */
/* ADDRESS: GOLDDETL 0x0055ece0 */
/* ADDRESS: GOLDDE 0x005706e0 */
void he_StartDeathPact(char* action)
{
	CATEGORY_MASK categories;
	int count;

	if (((HE_ACTION_RECORD*) action)->flags.u8 & 4) {
		return;
	}
	categories.low = 4;
	categories.high = 0;
	count = ai_CollectMatchingBuildings(
		(unsigned short*) &(
			(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
		)[((HE_ACTION_RECORD*) action)->house],
		5,
		categories,
		0.0f,
		0.0f,
		5,
		(int*) (action + 0xb4)
	);
	if (count == 0) {
		he_FreeHandlungsEinheit(action);
		return;
	}
	if (count < 5) {
		((int*) (action + 0xb4))[count] = 0;
	}
	((HE_ACTION_RECORD*) action)->f_b0 = 0;
	*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
	gm_AddTime(action + 0x52, 0, 1, 0);
	((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(0, (unsigned char*) action);
}

/* ADDRESS: GOLDTL 0x00578ed0 */
/* ADDRESS: GOLDDETL 0x0055eda0 */
/* ADDRESS: GOLDDE 0x005707a0 */
/* ADDRESS: GOLD 0x00570a30 */
void he_RunDeathPact(char* event)
{
	Msg578 msg;
	Req578 req;
	ENTITY_SLOT* ent;
	char* e;
	unsigned int found;
	int ref;
	int k;

	ent = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_ac.s32);
	if (((HE_ACTION_RECORD*) event)->action_state != -1 && ((HE_ACTION_RECORD*) event)->action_state != -2) {
		if (ent == 0) {
			he_FreeHandlungsEinheit(event);
			return;
		}
		if (ent->health.u8 != 0) {
			switch (((HE_ACTION_RECORD*) event)->action_state) {
			case 0:
				he_AssignActionSlot(0, 0, ent->entity_index.u16, (unsigned char*) event);
				((HE_ACTION_RECORD*) event)->pending_command_id = -1;
				((HE_ACTION_RECORD*) event)->action_state += 1;
				return;
			case 1:
				e = gm_StartFilteredEntitySearch(1, 1, *(int*) (event + 0xb4 + ((HE_ACTION_RECORD*) event)->f_b0 * 4));
				if (e == 0) {
					((HE_ACTION_RECORD*) event)->action_state = -1;
					break;
				}
				ch_StartMovement(((HE_ACTION_RECORD*) event)->f_ac.s32, *(int*) (e + 1), -1, 0, 1, "PAKT MIT DEM TOD");
				((HE_ACTION_RECORD*) event)->action_state += 1;
				return;
			case 2:
				e = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_ac.s32);
				if (e == 0) {
					((HE_ACTION_RECORD*) event)->action_state = -1;
					return;
				}
				if (*(int*) (*(int*) (e + 0x184) + 0x128) != 0) {
					*(GM_CLOCK_TIMESTAMP*) (event + 0x52) = gm_ClockTimestampNow;
					gm_AddTime(event + 0x52, 0, 10, 0);
					return;
				}
				if (((int (*)(char*, int, int, char*, int, int, unsigned int*)) amt_SelectPlayerFiltered)(
						(char*) ((((HE_ACTION_RECORD*) event)->house) * 0x21c +
								 (unsigned long) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable))),
						0x700408,
						4,
						event + 0xc8,
						0,
						0x42c80000,
						&found
					) == 0) {
					goto fail_state;
				}
				ref = gm_CalcScaledWealthValue(
					(char*) ((found & 0xffff) * 0x21c +
							 (unsigned long) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)))
				);
				k = gm_AmountToUnits(gm_CalcPersonWealth(found), gm_ActiveTownIndex);
				*(unsigned short*) (event + 0xc8 + ((HE_ACTION_RECORD*) event)->f_b0 * 2) = (unsigned short) found;
				if (k > ref && (*(unsigned char*) ((found & 0xffff) * 0x21c +
												   ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x1cc)) &
								1) == 0) {
					if (*(unsigned char*) ((found & 0xffff) * 0x21c +
										   (unsigned long) ((GM_SLOT_TABLE_KIND(*)[768])(
											   (char*) &spiel_ActorSlots.gm_EntitySlotTable + 0x2
										   ))) == 6 ||
						*(unsigned char*) ((found & 0xffff) * 0x21c +
										   (unsigned long) ((GM_SLOT_TABLE_KIND(*)[768])(
											   (char*) &spiel_ActorSlots.gm_EntitySlotTable + 0x2
										   ))) == 7) {
						msg.kind = 0x8b;
						msg.f08 =
							*(int*) ((found & 0xffff) * 0x21c + (unsigned long) ((char (*)[])(
																	(char*) &spiel_ActorSlots.gm_EntitySlotTable + 0x4
																)));
						msg.f0c = msg.f08;
						msg.f10 = 0;
						msg.f14 = 0;
						*(GM_CLOCK_TIMESTAMP*) &msg.f28 = gm_ClockTimestampNow;
						msg.f36 = 9;
						msg.f58 = ((HE_ACTION_RECORD*) event)->owner;
						msg.f5c = ((HE_ACTION_RECORD*) event)->f_ac.s32;
						msg.f60 = msg.f08;
						msg.f64 = ref;
						cm_SendCopyEntityData((char*) &msg);
					}
					else {
						req.a = ((HE_ACTION_RECORD*) event)->owner;
						req.b = ((HE_ACTION_RECORD*) event)->f_ac.s32;
						req.c =
							*(int*) ((found & 0xffff) * 0x21c + (unsigned long) ((char (*)[])(
																	(char*) &spiel_ActorSlots.gm_EntitySlotTable + 0x4
																)));
						req.d = ref;
						if ((unsigned short) gm_RandomMod(2) != 0) {
							he_AcceptDeathPactPayment(
								(char*) &req,
								(char*) ((found & 0xffff) * 0x21c +
										 (unsigned long) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)))
							);
						}
						else {
							he_DeclineDeathPactPayment(
								(char*) &req,
								(char*) ((found & 0xffff) * 0x21c +
										 (unsigned long) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)))
							);
						}
					}
				}
				((HE_ACTION_RECORD*) event)->f_b0 += 1;
				if (((HE_ACTION_RECORD*) event)->f_b0 < 5 &&
					*(int*) (event + 0xb4 + ((HE_ACTION_RECORD*) event)->f_b0 * 4) != 0) {
					((HE_ACTION_RECORD*) event)->action_state -= 1;
					return;
				}
				((HE_ACTION_RECORD*) event)->action_state += 1;
				return;
			case 3:
				e = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_ac.s32);
				if (e == 0 || *(int*) (e + 0x16c) == 0) {
					goto fail_state;
				}
				e = (char*) *(int*) (e + 0x16c);
				ch_StartMovement(((HE_ACTION_RECORD*) event)->f_ac.s32, *(int*) (e + 1), -1, 0, 0, "PAKT MIT DEM TOD");
				((HE_ACTION_RECORD*) event)->action_state += 1;
				return;
			case 4:
				e = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_ac.s32);
				if (e == 0 || *(int*) (e + 0x16c) == 0 || *(int*) (*(int*) (e + 0x184) + 0x128) == 0) {
					goto fail_state;
				}
				*(GM_CLOCK_TIMESTAMP*) (event + 0x52) = gm_ClockTimestampNow;
				gm_AddTime(event + 0x52, 0, 4, 0);
				return;
			default:
				return;
			}
			return;
		}
	}
	if (ent != 0) {
		he_AssignActionSlot(0, 0, ent->entity_index.u16, 0);
	}
	he_FreeHandlungsEinheit(event);
	return;

fail_state:
	((HE_ACTION_RECORD*) event)->action_state = -1;
	return;
}

/* Timed action 0x8B (grave debt) START: due is now; late in the day (hour >= 0x17) the
 * action is rescheduled to 0xc with the longer delay, otherwise the short one. */
/* ADDRESS: GOLDTL 0x00579320 */
/* ADDRESS: GOLD 0x00570e80 */
void he_StartDeathPactPrompt(char* event)
{
	*(GM_CLOCK_TIMESTAMP*) (event + 0x52) = gm_ClockTimestampNow;
	if (*(unsigned short*) (event + 0x56) >= 0x17) {
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (event + 0x52), 0x18, 0, 0);
		*(unsigned short*) (event + 0x56) = 0xc;
		*(int*) (event + 0x70) = 0;
		return;
	}
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (event + 0x52), 6, 0, 0);
	*(int*) (event + 0x70) = 0;
}

/* ADDRESS: GOLDDETL 0x0055f1f0 */
/* ADDRESS: GOLDDE 0x00570bf0 */
void he_AcceptDeathPactPayment(void* recipient, void* entity)
{
	char buf[0x400];

	cm_RequestTransferCurrencyNoKill(
		*(int*) recipient,
		*(int*) ((char*) entity + 4),
		gm_ActiveTownIndex,
		*(int*) ((char*) recipient + 0xc)
	);
	cm_RequestChangeBits(*(int*) ((char*) entity + 4), 0x1cc, 4, 1, 0);
	io_sprintf(buf, 0x40fe, *(unsigned short*) entity, *(int*) ((char*) recipient + 0xc));
	he_PostEntityMessage(*(int*) recipient, -1, buf, 1, 0x5f4, 0);
}

/* ADDRESS: GOLDDETL 0x0055f270 */
/* ADDRESS: GOLDDE 0x00570c70 */
void he_DeclineDeathPactPayment(void* recipient, void* entity)
{
	char buf[0x400];

	io_sprintf(buf, 0x40ff, *(unsigned short*) entity);
	he_PostEntityMessage(*(int*) recipient, -1, buf, 1, 0x5f4, 0);
}

/* ADDRESS: GOLDDETL 0x0055f2c0 */
/* ADDRESS: GOLDDE 0x00570cc0 */
void he_HandleDeathPactPrompt(char* u)
{
	ENTITY_SLOT* h;
	char* p;

	p = u + 0xac;
	h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (h == 0 ||
		(((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house].flags & 1) !=
			0) {
		((HE_ACTION_RECORD*) u)->action_state = -2;
	}
	if (((HE_ACTION_RECORD*) u)->action_state == -2) {
		if (*(char**) (u + 0x74) != 0) {
			he_CloseForm(u);
		}
		he_FreeHandlungsEinheit(u);
		return;
	}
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
		io_Text((char*) (0x40fd), h->entity_index.u16, ((HE_ACTION_RECORD*) u)->f_b8);
		snd_SpeechQueued(-7, 0, "_NACHRICHTEN_FRIEDHOF_09", -1, 0);
		((HE_ACTION_RECORD*) u)->action_state = 1;
		break;
	case 1:
		if (gm_VergleicheDatum(&gm_ClockTimestampNow, u + 0x52) > 0) {
			he_DeclineDeathPactPayment(
				p,
				&((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
			);
			he_CloseForm(u);
			he_FreeHandlungsEinheit(u);
			break;
		}
		if (*(char**) (u + 0x74) == 0) {
			((HE_ACTION_RECORD*) u)->action_state = 0;
			return;
		}
		if (d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (*(char**) (u + 0x74) + 8) ||
			d2_MouseInputTables.d2_DialogButtonAction == -1) {
			return;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == BUTTON_ACCEPT_OR_REFUSE) {
			he_AcceptDeathPactPayment(
				p,
				&((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
			);
			he_CloseForm(u);
			he_FreeHandlungsEinheit(u);
			return;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
			he_DeclineDeathPactPayment(
				p,
				&((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
			);
			he_CloseForm(u);
			he_FreeHandlungsEinheit(u);
		}
		break;
	}
}

/* ADDRESS: GOLDDETL 0x0055f4a0 */
/* ADDRESS: GOLDDE 0x00570ea0 */
int he_HasNoActiveAction0x88(ENTITY_SLOT* a, char* b)
{
	HE_ACTION_RECORD* u;

	for (u = he_ff_Handlung(1, 0, 0x88); u != 0; u = he_fn_Handlung()) {
		if (*(int*) (b + 4) == u->house && u->f_b0 == a->entity_id.s32) {
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x00579690 */
/* ADDRESS: GOLDDETL 0x0055f4f0 */
/* ADDRESS: GOLDDE 0x00570ef0 */
/* ADDRESS: GOLD 0x005711f0 */
void he_StartRohstoffsuchen(char* event)
{
	void* h;
	ENTITY_SLOT* q;
	int obj;
	int found;
	int i;
	int* p;

	found = 0;
	obj = (int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->target_entity_id);
	h = gm_ff_Objekt(((BUILDING_RECORD*) obj)->object_list_head.s32, 2, found, 0xfd, 6);
	p = (int*) (event + 0x8c);
	for (i = 4; i != 0; i--) {
		q = gm_LookupEntityRecordById(*p);
		if (q != 0) {
			found++;
			((void (*)(int a, int b, int c, void* d)) he_AssignActionSlot)(obj, (int) h, q->entity_index.u16, event);
		}
		p++;
	}
	if (found == 0) {
		he_FreeHandlungsEinheit(event);
		return;
	}
	((HE_ACTION_RECORD*) event)->f_b0 = 0;
	*(GM_CLOCK_TIMESTAMP*) (event + 0xb8) = gm_ClockTimestampNow;
	((HE_ACTION_RECORD*) event)->f_b4.s32 = 0x168;
	*(GM_CLOCK_TIMESTAMP*) (event + 0x52) = gm_ClockTimestampNow;
	((HE_ACTION_RECORD*) event)->action_state = 0;
	gm_AddTime(event + 0x52, 0, 5, 0);
}

/* ADDRESS: GOLDTL 0x005797a0 */
/* ADDRESS: GOLDDETL 0x0055f600 */
/* ADDRESS: GOLDDE 0x00571000 */
/* ADDRESS: GOLD 0x00571300 */
void he_RunRohstoffsuchen(char* event)
{
	int has_yield_contributors;
	int no_matching_inventory_item;
	char text[1024];
	char name[152];
	char line[512];
	unsigned int* p8c;
	ENTITY_SLOT* entity;
	OBJECT_INSTANCE* param;
	BUILDING_RECORD* search;
	int yield_contributor_count;
	int count;
	char* row;
	int minutes;
	int handle;
	int mode;
	int i;
	float fvalue;
	float increment;
	float accumulated_search_yield;
	handle = gm_time_GetRealSeason(((int*) &gm_ClockTimestampNow));
	search = 0;
	param = 0;
	fvalue = (float) (0xffff & (*(int*) ((char*) &gm_ClockTimestampNow + 0x4)));
	yield_contributor_count = 0;
	row = 0;
	if ((gm_BuildingCloseHours[handle] <= fvalue || fvalue < gm_BuildingOpenHours[handle]) &&
		((HE_ACTION_RECORD*) event)->action_state != -1 && ((HE_ACTION_RECORD*) event)->action_state != -2) {
		gm_AddTime(event + 0x52, 0, 5, 0);
		return;
	}
	if (((HE_ACTION_RECORD*) event)->house == 0xffff || ((HE_ACTION_RECORD*) event)->owner == -1) {
		he_FreeHandlungsEinheit(event);
		return;
	}
	else {
		count = 0;
		p8c = (unsigned int*) (event + 0x8c);
		mode = 4;
		do {
			entity = gm_LookupEntityRecordById(*p8c);
			if (entity != 0) {
				count++;
				++yield_contributor_count;
				if ((entity->role_id.c == 0x1b || entity->role_id.c == 0x1c) && (entity->f_1b4.u8 & 1) != 0) {
					yield_contributor_count--;
				}
			}
			p8c++;
		} while (--mode);
		if (count == 0) {
			*(unsigned int*) (event + 0x70) = 0xffffffff;
		}
		search = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (event + 0x10));
		if (search != 0) {
			row = (char*) &((BUILDING_PROTOTYPE*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT))[search->type.u8];
			param = gm_ff_Objekt(search->object_list_head.u32, 2, 6, 0, 0x2a);
			no_matching_inventory_item = (param == 0);
			if (no_matching_inventory_item) {
				*(unsigned int*) (event + 0x70) = 0xffffffff;
			}
		}
		else {
			*(unsigned int*) (event + 0x70) = 0xffffffff;
		}
		if (((HE_ACTION_RECORD*) event)->action_state == 0) {
			int elapsed;
			p8c = (unsigned int*) (event + 0xb8);
			elapsed = gm_time_DeltaTime((char*) p8c, &gm_ClockTimestampNow);
			if (((char) ((BUILDING_PROTOTYPE*) row)->category) == 0x1d) {
				fvalue = (float) gm_GetBuildingTechEffect(search, 0x12, 1) * 0.01f;
			}
			else {
				fvalue = (float) gm_GetBuildingTechEffect(search, 0x1e, 1) * 0.01f;
				if (handle == 3 && (0x20 & search->state_flags.u8[1]) == 0) {
					fvalue = fvalue - 0.5f;
				}
			}
			increment = (float) elapsed * (fvalue + 1.0f) * 0.01667f;
			has_yield_contributors = (yield_contributor_count > 0);
			if (has_yield_contributors) {
				accumulated_search_yield = *(float*) (event + 0xb0);
				do {
					accumulated_search_yield = accumulated_search_yield + increment;
				} while (--yield_contributor_count);
				*(float*) (event + 0xb0) = accumulated_search_yield;
			}
			((HE_ACTION_RECORD*) event)->f_b4.s32 = ((HE_ACTION_RECORD*) event)->f_b4.s32 - elapsed;
			p8c[0] = (*(int*) &gm_ClockTimestampNow);
			p8c[1] = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
			p8c[2] = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
			*(short*) (p8c + 3) = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
			*(Time5797*) (event + 0x52) = *(Time5797*) &gm_ClockTimestampNow;
			gm_AddTime(event + 0x52, 0, 5, 0);
			if (((HE_ACTION_RECORD*) event)->f_b4.s32 < 0) {
				*(unsigned int*) (event + 0x70) = 0xffffffff;
			}
		}
		count = ((HE_ACTION_RECORD*) event)->action_state;
		if (count != -2 && count != -1) {
			return;
		}
		if ((int) *(float*) (event + 0xb0) > 1) {
			minutes = (int) *(float*) (event + 0xb0);
		}
		else {
			minutes = 1;
		}
		if (count == -1) {
			if (he_CountActionActors(event) <= 0) {
				minutes = count;
			}
		}
		if (search != 0 && param != 0 && minutes > 0) {
			yield_contributor_count = (int) gm_FindBuildingOwner(search);
			minutes = gm_eval_SlotVoll((int) param, ((HE_ACTION_RECORD*) event)->f_ac.u16, minutes);
			if (minutes != 0) {
				cm_SendSellObjekt(
					param->entity_id.s32,
					-1,
					((HE_ACTION_RECORD*) event)->f_ac.u16,
					minutes,
					gm_ActiveTownIndex,
					0
				);
				if (((char) ((BUILDING_PROTOTYPE*) row)->category) == 0x1f) {
					io_sprintf(text, 0x4222, 0x421e, 0x22c, (void*) search);
					strcpy(name, "_NACHRICHTEN_ZIGEUNER_03");
					if (minutes == 1) {
						io_sprintf(line, 0x4223, ((HE_ACTION_RECORD*) event)->f_ac.u16 * 2 + 0x9a8);
					}
					else {
						io_sprintf(line, 0x4224, minutes, ((HE_ACTION_RECORD*) event)->f_ac.u16 * 2 + 0x9a8);
					}
				}
				else {
					io_sprintf(text, 0x412c, 0x4128, 0x228, (void*) search);
					strcpy(name, "_NACHRICHTEN_FRIEDHOF_01");
					if (minutes == 1) {
						io_sprintf(line, 0x412d, ((HE_ACTION_RECORD*) event)->f_ac.u16 * 2 + 0x9a8);
					}
					else {
						io_sprintf(line, 0x412e, minutes, ((HE_ACTION_RECORD*) event)->f_ac.u16 * 2 + 0x9a8);
					}
				}
				strcat(text, line);
				i = ((HE_ACTION_RECORD*) event)->house * 0x21c;
				row = (char*) ((int*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2))) + i;
				if ((*row == 6 || *row == 7) &&
					(yield_contributor_count == 0 || (*(unsigned char*) (yield_contributor_count + 0x1b4) & 1) == 0)) {
					he_MessageBoxQuickjump(
						*(int*) ((char*) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + i),
						-1,
						text,
						0,
						0x5ec,
						search->entity_id.s32,
						-1,
						0,
						name
					);
				}
			}
			else {
				if (*(char*) row == 0x1f) {
					io_sprintf(text, 0x4225, 0x421e, 0x22c, (void*) search);
					strcpy(name, "_NACHRICHTEN_ZIGEUNER_03");
				}
				else {
					io_sprintf(text, 0x412f, 0x4128, 0x228, (void*) search);
					strcpy(name, "_NACHRICHTEN_FRIEDHOF_01");
				}
				i = ((HE_ACTION_RECORD*) event)->house * 0x21c;
				row = (char*) ((int*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2))) + i;
				if ((*row == 6 || *row == 7) &&
					(yield_contributor_count == 0 || (*(unsigned char*) (yield_contributor_count + 0x1b4) & 1) == 0)) {
					he_MessageBoxQuickjump(
						*(int*) ((char*) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + i),
						-1,
						text,
						0,
						0x5ec,
						search->entity_id.s32,
						-1,
						0,
						name
					);
				}
			}
		}
		p8c = (unsigned int*) (event + 0x8c);
		for (i = 0; i < 4; i++, p8c++) {
			entity = gm_LookupEntityRecordById(*p8c);
			if (entity != 0) {
				he_AssignActionSlot(0, 0, entity->entity_index.u16, 0);
			}
		}
		he_FreeHandlungsEinheit(event);
	}
}

/* ADDRESS: GOLDDETL 0x0055fb50 */
/* ADDRESS: GOLDDE 0x00571550 */
void he_StartGrabpflege(char* o)
{
	unsigned short* x;
	char* r;
	char* q;

	x = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->first_actor_entity_id);
	if (x != 0) {
		r = gm_SearchTable67(((HE_ACTION_RECORD*) o)->target_entity_id);
		if (r != 0) {
			q = ((char* (*)(int, int, int, int) )
					 gm_ff_Objekt)(((BUILDING_RECORD*) r)->object_list_head.s32, 1, 0, 0xfd);
			((void (*)(char*, char*, int, char*)) he_AssignActionSlot)(r, q, *x, o);
			((HE_ACTION_RECORD*) o)->f_ac.s32 = 0;
			((HE_ACTION_RECORD*) o)->f_b8 = 0x1fe;
			*(GM_CLOCK_TIMESTAMP*) (o + 0xbc) = gm_ClockTimestampNow;
			*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
			((HE_ACTION_RECORD*) o)->action_state = 0;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 0, 5, 0);
			return;
		}
	}
	he_FreeHandlungsEinheit(o);
}

/* Placement step for the transport/warehouse action: validates the current
   map cell, advances the hauled amount along the way, places the icon and
   reports the action text. */
/* ADDRESS: GOLD 0x00571940 */
/* ADDRESS: GOLDTL 0x00579de0 */
/* ADDRESS: GOLDDETL 0x0055fc40 */
/* ADDRESS: GOLDDE 0x00571640 */
void he_RunGrabpflege(char* action)
{
	HE_FRIEDHOF_PLACE_CTX* place;
	char text[1024];
	ENTITY_SLOT* entity;
	GV_SLOT_ENTRY* slot;
	char* fig;
	char* rec;
	int win;
	int value;
	int v;
	int row;
	float f;

	win = gm_time_GetRealSeason((int*) &gm_ClockTimestampNow);
	value = *&gm_ClockTimestampNow.b & 0xffff;
	if (((float) value >= gm_BuildingCloseHours[win] || (float) value < gm_BuildingOpenHours[win]) &&
		((HE_FRIEDHOF_PLACE_CTX*) action)->status != -1 && ((HE_FRIEDHOF_PLACE_CTX*) action)->status != -2) {
		((HE_FRIEDHOF_PLACE_CTX*) action)->posBC = gm_ClockTimestampNow;
		gm_AddTime(&((HE_FRIEDHOF_PLACE_CTX*) action)->pos52, 0, 5, 0);
		return;
	}
	place = (HE_FRIEDHOF_PLACE_CTX*) action;
	if (place->idx == 0xffff || place->xc == -1) {
		goto end;
	}
	entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(place->x8c);
	if (entity) {
		((void (*)(int a, int b, int id, int d)) he_AssignActionSlot)(0, 0, entity->entity_index.u16, (int) place);
	}
	else {
		place->status = -1;
	}
	rec = gm_StartFilteredEntitySearch(1, 1, place->x10);
	if (!rec) {
		place->status = -1;
	}
	slot = (GV_SLOT_ENTRY*) gv_GetSlotEntry(((BUILDING_RECORD*) rec)->f_65.s32, place->xb0, place->xb4);
	if (!slot) {
		place->status = -1;
	}
	if (place->status == 0) {
		v = gm_time_DeltaTime(&place->posBC, &gm_ClockTimestampNow);
		f = (float) v * (4 - slot->slot_type) * 0.1f;
		if ((entity->role_id.c == 0x1b || entity->role_id.c == 0x1c) && (entity->f_1b4.u8 & 1)) {
			f *= 0.25f;
		}
		place->add += f;
		place->pos52 = gm_ClockTimestampNow;
		gm_AddTime(&place->pos52, 0, 5, 0);
		place->xb8 -= v;

		place->posBC = gm_ClockTimestampNow;
		if (place->xb8 <= 0) {
			place->status = -1;
		}
		if ((int) (slot->care_level) + (int) place->add >= 0xff) {
			place->status = -1;
		}
	}
	if (place->status < -2) {
		return;
	}
	if (place->status >= 0) {
		return;
	}
	v = place->add;
	if (slot != 0 && v > 0) {
		gv_RequestUpdateProductionProgress((int) rec, place->xb0, place->xb4, v);
		if (!entity) {
			he_FreeHandlungsEinheit(action);
			return;
		}
		fig = gm_FindBuildingOwner(rec);
		io_sprintf(text, 0x4126, 0x411e, entity->entity_index.u16, rec);
		row = (int) (((HE_ACTION_RECORD*) action)->house) * 0x21c;
		if ((((char*) spiel_ActorSlots.gm_EntitySlotTable)[row + 2] == 6 ||
			 ((char*) spiel_ActorSlots.gm_EntitySlotTable)[row + 2] == 7) &&
			(!fig || !(((ENTITY_SLOT*) fig)->f_1b4.u8 & 1))) {
			he_MessageBoxQuickjump(
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + row + 4),
				-1,
				text,
				0,
				0x5ec,
				((BUILDING_RECORD*) rec)->entity_id.s32,
				-1,
				0,
				"_NACHRICHTEN_FRIEDHOF_02"
			);
		}
	}
	if (entity) {
		he_AssignActionSlot(0, 0, entity->entity_index.u16, 0);
	}
end:
	he_FreeHandlungsEinheit(action);
}

/* ADDRESS: GOLDDETL 0x0055ff90 */
/* ADDRESS: GOLDDE 0x00571990 */
void he_StartAction0x8e(char* action)
{
	*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = (*&gm_ClockTimestampNow);
	*(int*) (action + 0x70) = 0;
	gm_AddTime(action + 0x52, 0x48, 0, 0);
}

/* ADDRESS: GOLDDETL 0x0055ffe0 */
/* ADDRESS: GOLDDE 0x005719e0 */
/* ADDRESS: GOLDTL 0x0057a180 */
/* ADDRESS: GOLD 0x00571ce0 */
void he_RunDeathPactCollection(char* action)
{
	int* p;
	int i;
	int found;
	int count;
	char* sound;

	if (*(int*) (action + 0x70) < -2) {
		return;
	}
	if (*(int*) (action + 0x70) > 0) {
		return;
	}
	{
		char* entity;
		entity = gm_LookupEntityRecordById(*(int*) (action + 0xc));
		if (entity != 0) {
			count = gm_GetSeasonTreasury((short*) entity, gm_ActiveTownIndex);
			if (count > *(int*) (action + 0xac)) {
				cm_RequestMoveCredits(-1, *(int*) (entity + 4), gm_ActiveTownIndex, *(int*) (action + 0xac));
			}
			else {
				found = 0;
				p = (int*) (entity + 0x68);
				for (i = 0; i < 5; i++) {
					if (*p != -1) {
						sound = gm_LookupEntityRecordById(*p);
						if (sound != 0) {
							gm_ApplyEntityHealthDelta(*(unsigned short*) sound, -1001);
							found = 1;
						}
					}
					p++;
				}
				if (found == 0) {
					gm_ApplyEntityHealthDelta(*(unsigned short*) entity, -1001);
				}
				he_FreeHandlungsEinheit(action);
			}
		}
		he_FreeHandlungsEinheit(action);
	}
}

/* ADDRESS: GOLDTL 0x0057a260 */
/* ADDRESS: GOLD 0x00571dc0 */
/* ADDRESS: GOLDDETL 0x005600c0 */
/* ADDRESS: GOLDDE 0x00571ac0 */
int he_StartUpgraden(char* p)
{
	int v;
	ENTITY_SLOT* s;
	char* e;

	v = 0;
	s = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) p)->f_ac.s32);
	if (s != 0 && (s->assigned_action.p == 0 || *(unsigned char*) s->assigned_action.p != 0x8f) &&
		(e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) p)->target_entity_id)) != 0) {
		if (((HE_ACTION_RECORD*) p)->f_b4.s32 != -1) {
			v = (int)
				gm_ff_Objekt(((BUILDING_RECORD*) e)->object_list_head.s32, 2, 6, 1, ((HE_ACTION_RECORD*) p)->f_b4.s32);
		}
		*(GM_CLOCK_TIMESTAMP*) (p + 0x52) = gm_ClockTimestampNow;
		*(GM_CLOCK_TIMESTAMP*) (p + 0x44) = gm_ClockTimestampNow;
		if (v) {
			((int (*)(char*, int, int, char*)) he_AssignActionSlot)(e, v, s->entity_index.u16, p);
		}
		else {
			((int (*)(char*, int, int, char*)) he_AssignActionSlot)(e, 0, s->entity_index.u16, p);
		}
		*(GM_CLOCK_TIMESTAMP*) (p + 0x60) = gm_ClockTimestampNow;
		gm_AddTime(p + 0x52, 0, 0x1e, 0);
		*(GM_CLOCK_TIMESTAMP*) (p + 0xb8) = *(GM_CLOCK_TIMESTAMP*) (p + 0x52);
		return ((int (*)(char*, int, int, int)) gm_AddTime)(p + 0xb8, 3, 0, 0);
	}
	return ((int (*)(char*)) he_FreeHandlungsEinheit)(p);
}

/* ADDRESS: GOLDDETL 0x00560230 */
/* ADDRESS: GOLD 0x00571f30 */
/* ADDRESS: GOLDDE 0x00571c30 */
void he_RunUpgraden(char* e)
{
	char* who;
	char* q;
	char* r;
	char* s;
	unsigned char* p;
	char buf[0x200];

	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		who = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (who != 0 && (unsigned char) who[((HE_ACTION_RECORD*) e)->f_b0 + 0x80] < 252.0f &&
			gm_VergleicheDatum(&gm_ClockTimestampNow, (GM_CLOCK_TIMESTAMP*) (e + 0xb8)) < 0) {
			unsigned char add;
			float skill;
			double months;
			q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->target_entity_id);
			if (q == 0) {
				break;
			}
			skill = gm_GetBuildingTechEffect(q, 0xc, 1);
			months = ((int (*)(GM_CLOCK_TIMESTAMP*, GM_CLOCK_TIMESTAMP*, char*))
						  gm_CalcElapsedWorkMinutes)((GM_CLOCK_TIMESTAMP*) (e + 0x60), &gm_ClockTimestampNow, q) *
					 (1.0 / 30.0);
			add = ((months * 8.0) * (skill * 0.01 + 1.0));
			p = (unsigned char*) &who[((HE_ACTION_RECORD*) e)->f_b0 + 0x80];
			add = (add / (*p * (1.0f / 252.0f) + 1.0));
			if (add + *p > 252.0f) {
				add = (252.0f - *p);
			}
			cm_BeginPacketFieldDelta(who, ((ENTITY_SLOT*) who)->entity_id.s32);
			((
				void (*)(int, int, short, unsigned char*)
			) cm_AppendPacketFieldValue)(1, 1, (who - cm_AttrDeltaBase + ((HE_ACTION_RECORD*) e)->f_b0 + 0x80), &add);
			cm_RequestChangeAttribute();
			*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = gm_ClockTimestampNow;
			*(GM_CLOCK_TIMESTAMP*) (e + 0x60) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (e + 0x52), 0, 0x1e, 0);
			return;
		}
		who = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
		q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->target_entity_id);
		if (q == 0 || who == 0) {
			break;
		}
		r = gm_FindBuildingOwner(q);
		if (r == 0 || !(r[0x1b4] & 1)) {
			s = ((
				char* (*)(int, int, int, int)
			) gm_ff_Objekt)(((BUILDING_RECORD*) q)->object_list_head.s32, 1, 1, ((HE_ACTION_RECORD*) e)->f_b4.s32);
			if (s == 0) {
				s = gm_SetupEntityQuery(q);
			}
			if (s != 0) {
				io_sprintf(buf, 0x1bc8, ((ENTITY_SLOT*) who)->entity_index.u16, q);
				he_MessageBoxQuickjump(
					(
						(struct house_he_RunUpgraden*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[((HE_ACTION_RECORD*) e)->house]
						.handle,
					((HE_ACTION_RECORD*) e)->target_entity_id,
					buf,
					0,
					0x5f2,
					((BUILDING_RECORD*) q)->entity_id.s32,
					*(int*) (s + 2),
					"",
					"_NACHRICHTEN_HS_81"
				);
			}
		}
		((void (*)(char*, int, int, int)) he_AssignActionSlot)(q, 0, ((ENTITY_SLOT*) who)->entity_index.u16, 0);
		he_FreeHandlungsEinheit(e);
		return;
	case -2:
	case -1:
		break;
	default:
		return;
	}
	he_FreeHandlungsEinheit(e);
}

/* ADDRESS: GOLDDETL 0x00560560 */
/* ADDRESS: GOLDDE 0x00571f60 */
void he_StartAction0x90(char* u)
{
	struct msg m;
	char* o;

	((HE_ACTION_RECORD*) u)->action_state = 0;
	if (u[0x78] & 4) {
		return;
	}
	*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
	for (o = he_ff_Handlung(2, 0, 0x90, 3, ((HE_ACTION_RECORD*) u)->target_entity_id); o != 0; o = he_fn_Handlung()) {
		if (o != u) {
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
			return;
		}
	}
	memset(&m, 0, sizeof(m));
	m.owner = ((HE_ACTION_RECORD*) u)->owner;
	m.target = ((HE_ACTION_RECORD*) u)->f_ac.s32;
	m.when = gm_ClockTimestampNow;
	m.kind = 0x91;
	m.code = 0xa;
	m.who = ((HE_ACTION_RECORD*) u)->serial;
	m.other = -1;
	m.value = ((HE_ACTION_RECORD*) u)->f_b0;
	cm_SendCopyEntityData(&m);
	((HE_ACTION_RECORD*) u)->f_b8 = 0;
	if (((HE_ACTION_RECORD*) u)->f_b4.s32 > 2) {
		((HE_ACTION_RECORD*) u)->f_b4.s32 = 2;
	}
	if (((HE_ACTION_RECORD*) u)->f_b0 > 2) {
		((HE_ACTION_RECORD*) u)->f_b0 = 2;
	}
	gm_ModifyHealth(
		((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((HE_ACTION_RECORD*) u)->house].entity_id,
		-((((HE_ACTION_RECORD*) u)->f_b4.s32 + 2) * (((HE_ACTION_RECORD*) u)->f_b0 + 2))
	);
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0, 5, 0);
	cm_SendSetHE(0, u);
}

/* ADDRESS: GOLDTL 0x0057a890 */
/* ADDRESS: GOLD 0x005723f0 */
/* ADDRESS: GOLDDETL 0x005606f0 */
/* ADDRESS: GOLDDE 0x005720f0 */
int he_InflictAffliction(ENTITY_SLOT* off, float chance, int kind, float* out)
{
	int type;
	int other;
	int result;
	int flags;
	int value;
	struct {
		int unknown00;
		float damage;
		int count;
	} rec;
	int x;
	int damage;
	float f;

	type = 0;
	other = 0;
	if (!(((float (*)(void)) gm_RandomFloat01)() >= chance)) {
		if (kind == 2) {
			if ((off->affliction_flags.s32 & 0xf0) == 0) {
				type = 2;
			}
			if ((off->affliction_flags.s32 & 0xf00) == 0) {
				other = 3;
			}
		}
		else if (kind == 1) {
			if ((off->affliction_flags.s32 & 0x3000) == 0) {
				type = 4;
			}
			if ((off->affliction_flags.s32 & 0x1c000) == 0) {
				other = 5;
			}
		}
		else {
			if ((off->affliction_flags.s32 & 0xe0000) == 0) {
				type = 6;
			}
			other = ((unsigned short (*)(int)) gm_RandomMod)(2) ? 7 : 8;
			if ((off->affliction_flags.s32 & 0x1800000) != 0 && other == 8) {
				other = 0;
			}
			if ((off->affliction_flags.s32 & 0x700000) != 0 && other == 7) {
				other = 0;
			}
		}
		if (type != 0) {
			if (other != 0) {
				result = ((unsigned short (*)(int)) gm_RandomMod)(2) ? type : other;
			}
			else {
				result = type;
			}
		}
		else if (other != 0) {
			result = other;
		}
		else {
			return 0;
		}
		flags = off->affliction_flags.s32;
		if (!gm_GetKindRecord(result, (int*) &rec)) {
			return result;
		}
		x = ((unsigned short (*)(int)) gm_RandomMod)(rec.count);
		damage = rec.damage * x;
		if (x == 0) {
			return result;
		}
		if (result == 2) {
			flags ^= ((x << 4) ^ flags) & 0xf0;
		}
		else if (result == 3) {
			flags ^= ((x << 8) ^ flags) & 0xf00;
		}
		else if (result == 4) {
			flags ^= ((x << 12) ^ flags) & 0x3000;
		}
		else if (result == 5) {
			flags ^= ((x << 14) ^ flags) & 0x1c000;
		}
		else if (result == 6) {
			flags ^= ((x << 17) ^ flags) & 0xe0000;
		}
		else if (result == 7) {
			flags ^= ((x << 20) ^ flags) & 0x700000;
		}
		else if (result == 8) {
			flags ^= ((x << 23) ^ flags) & 0x1800000;
		}
		else if (result == 9) {
			flags ^= ((x << 25) ^ flags) & 0x1e000000;
		}
		value = flags;
		cm_BeginPacketFieldDelta((char*) off, off->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x2c, &value);
		cm_RequestChangeAttribute();
		f = gm_ApplyEntityHealthDelta(off->entity_index.u16, -damage);
		if (out != 0) {
			*out = f;
		}
		return result;
	}
	return 0;
}

__inline static void v3set(HE_FRIEDHOF_VEC3* d, float x, float y, float z)
{
	d->x = x;
	d->y = y;
	d->z = z;
}

__inline static float v3len(HE_FRIEDHOF_VEC3* v)
{
	float l;

	l = sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
	return l;
}

/* ADDRESS: GOLDTL 0x0057aab0 */
/* ADDRESS: GOLDDETL 0x00560910 */
/* ADDRESS: GOLDDE 0x00572310 */
void he_ApplyBuildingAura(HE_FRIEDHOF_BLD_VIEW* self, int mode, int who, int side)
{
	float range;
	float d;
	HE_FRIEDHOF_UNIT_VIEW* house;
	int i;
	int tmp;
	HE_FRIEDHOF_VEC3 p;
	HE_FRIEDHOF_VEC3 q;
	HE_FRIEDHOF_VEC3 dv;
	char buf[0x800];
	HE_FRIEDHOF_BLD_VIEW* b;
	HE_FRIEDHOF_POS_VIEW* bp;
	unsigned int lo;
	unsigned int hi;
	BUILDING_PROTOTYPE* o;
	int role;
	int v;
	int j;
	HE_FRIEDHOF_UNIT_VIEW* u;

	if (self->pos == 0) {
		return;
	}
	if (mode == 2) {
		range = 1500.0f;
	}
	else if (mode == 1) {
		range = 800.0f;
	}
	else {
		range = 400.0f;
	}
	v3set(&p, self->pos->x, self->pos->y, self->pos->z);
	for (i = 0; i < 0x100; i++) {
		lo = 0;
		b = &((HE_FRIEDHOF_BLD_VIEW*) spiel_BuildingStateData.lpGebaeudeINST)[i];
		o = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[b->office];
		hi = 0;
		if (o->category > 0x1f) {
			hi = 1 << (o->category - 0x20);
		}
		else {
			lo = 1 << o->category;
		}
		if (b->owner == 0xffff || b->owner == *((unsigned short*) gm_CityEntity)) {
			continue;
		}
		bp = b->pos;
		if (bp == 0) {
			continue;
		}
		if (!(lo & 0x807c4116) && !(hi & 1)) {
			continue;
		}
		v3set(&q, bp->x, bp->y, bp->z);
		dv.x = p.x - q.x;
		dv.y = p.y - q.y;
		dv.z = p.z - q.z;
		house =
			((HE_FRIEDHOF_UNIT_VIEW*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[b->owner]);
		if ((d = v3len(&dv)) > range) {
			continue;
		}
		for (j = 0; j < 768; j++) {
			u = ((HE_FRIEDHOF_UNIT_VIEW*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j]);
			if (u->id == 0xffff || u->type >= 10 || (u->owner & 3) != side) {
				continue;
			}
			if (u->home != 0 && u->home == b) {
				role = 3;
			}
			else if (u->work != 0 && u->work == b) {
				role = 2;
			}
			else if (house == u) {
				role = 1;
			}
			else {
				continue;
			}
			v = he_InflictAffliction((ENTITY_SLOT*) u, (1.0f - d / range) * 0.5f + 0.25f, who, (float*) &tmp);
			if (v == 0) {
				continue;
			}
			if (role == 3) {
				((void (*)(int, HE_FRIEDHOF_UNIT_VIEW*, HE_FRIEDHOF_UNIT_VIEW*, HE_FRIEDHOF_BLD_VIEW*, int, int))
					 he_ResolveAccidentOutcome)(0, u, house, b, v, tmp);
			}
			else if (role == 1 && (u->type == 6 || u->type == 7)) {
				io_sprintf(buf, 0x163c, v + 0x1632);
				he_PostEntityMessage(u->owner, -1, buf, 0, 0x5f7, "");
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x00560bb0 */
/* ADDRESS: GOLDDE 0x005725b0 */
void he_RunAction0x90(char* o)
{
	GM_CLOCK_TIMESTAMP* p;
	char* e;

	if (((HE_ACTION_RECORD*) o)->action_state == -2 || ((HE_ACTION_RECORD*) o)->action_state == -1) {
		he_FreeHandlungsEinheit(o);
	}
	if (o[0x78] & 4) {
		return;
	}
	p = (GM_CLOCK_TIMESTAMP*) (o + 0x52);
	*p = gm_ClockTimestampNow;
	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32);
	if (e == 0) {
		cm_SendSetHE(-1, o);
		return;
	}
	if (((HE_ACTION_RECORD*) o)->action_state != 0) {
		return;
	}
	if (((HE_ACTION_RECORD*) o)->f_b8 < 4) {
		he_ApplyBuildingAura(
			(HE_FRIEDHOF_BLD_VIEW*) e,
			((HE_ACTION_RECORD*) o)->f_b0,
			((HE_ACTION_RECORD*) o)->f_b4.s32,
			((HE_ACTION_RECORD*) o)->f_b8
		);
		gm_AddTime(p, 0, 0x1e, 0);
		(((HE_ACTION_RECORD*) o)->f_b8)++;
		cm_SendSetHE(0, o);
	}
	else {
		((HE_ACTION_RECORD*) o)->action_state = -1;
		gm_AddTime(p, 0x16, 0, 0);
		cm_SendSetHE(-1, o);
	}
}

/* ADDRESS: GOLDTL 0x0057ae40 */
/* ADDRESS: GOLDDETL 0x00560ca0 */
/* ADDRESS: GOLD 0x005729a0 */
/* ADDRESS: GOLDDE 0x005726a0 */
void he_StartNecromancerFog(char* p)
{
	*(int*) (p + 0x70) = 0;
}

/* ADDRESS: GOLDDETL 0x00560cb0 */
/* ADDRESS: GOLDDE 0x005726b0 */
void he_UpdateNecromancerFog(char* u)
{
	float pos[4];
	HE_ACTION_RECORD* q;
	BUILDING_RECORD* e;
	EVT_SCRIPT_RECORD* o;
	int saved;

	q = he_ff_Handlung(1, 1, ((HE_ACTION_RECORD*) u)->f_ac.s32);
	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) u)->target_entity_id);
	if (e == 0 || e->scene_object.p == 0 || q == 0 || q->action_state == -2 || q->action_state == -1) {
		o = evt_FindById(((HE_ACTION_RECORD*) u)->f_b0);
		if (o != 0 && o->f_0 == 0x66675073 && o->f_4 == ((HE_ACTION_RECORD*) u)->target_entity_id) {
			saved = d3_CurrentContextIndex;
			d3_SelectUniverse(0, 1);
			evt_ExitScript((char*) o);
			d3_SelectUniverse(saved, 1);
		}
		he_FreeHandlungsEinheit(u);
		return;
	}
	if (((HE_ACTION_RECORD*) u)->f_b0 != -1) {
		o = evt_FindById(((HE_ACTION_RECORD*) u)->f_b0);
		if (o != 0) {
			if (o->f_0 == 0x66675073 && o->f_4 == ((HE_ACTION_RECORD*) u)->target_entity_id) {
				return;
			}
			((HE_ACTION_RECORD*) u)->f_b0 = -1;
		}
	}
	if (((HE_ACTION_RECORD*) u)->f_b4.s32 == 2) {
		o = evt_OpenScript("LOCATIONS\\NEKROMANTENTURM\\NEBEL_DES_GRAUENS_GROSS.esc");
	}
	else if (((HE_ACTION_RECORD*) u)->f_b4.s32 == 1) {
		o = evt_OpenScript("LOCATIONS\\NEKROMANTENTURM\\NEBEL_DES_GRAUENS_MITTEL.esc");
	}
	else {
		o = evt_OpenScript("LOCATIONS\\NEKROMANTENTURM\\NEBEL_DES_GRAUENS_KLEIN.esc");
	}
	if (o == 0) {
		return;
	}
	o->f_0 = 0x66675073;
	o->f_4 = ((HE_ACTION_RECORD*) u)->target_entity_id;
	saved = d3_CurrentContextIndex;
	d3_SelectUniverse(0, 1);
	d3r_World(e->scene_object.p, e->scene_object.p + 0x4c, pos);
	pos[1] += 500.0f;
	evt_RunScriptWithCommandline((char*) o, 3, (int) pos[0], (int) pos[1], (int) pos[2]);
	o->context = 0;
	d3_SelectUniverse(saved, 1);
	((HE_ACTION_RECORD*) u)->f_b0 = o->id;
}

#if !defined(REBREW_GOLD) || defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x0057b000 */
/* ADDRESS: GOLDDETL 0x00560e60 */
/* ADDRESS: GOLDDE 0x00572860 */
void he_StartMeisterpruefung(char* obj)
{
	*(GM_CLOCK_TIMESTAMP*) (obj + 0x52) = gm_ClockTimestampNow;
	if (*(unsigned short*) (obj + 0x56) >= 0x17) {
		gm_AddTime(obj + 0x52, 0x18, 0, 0);
		*(unsigned short*) (obj + 0x56) = 0xc;
		*(int*) (obj + 0x70) = 0;
	}
	else {
		gm_AddTime(obj + 0x52, 6, 0, 0);
		*(int*) (obj + 0x70) = 0;
	}
}

#endif
/* ADDRESS: GOLDDETL 0x00560ed0 */
/* ADDRESS: GOLDDE 0x005728d0 */
void he_ApplyAction0x92Favor(char* o)
{
	BUILDING_RECORD* e;
	char* x;
	struct HE_GRAVEYARD_ENTITY_VIEW* r;
	int a;
	int b;

	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32);
	if (e != 0 && ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[e->type.u8].category == 0x1d) {
		x = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->owner);
		if (x != 0) {
			gv_SendExtendProductionTime(
				x,
				(unsigned char*) e,
				((HE_ACTION_RECORD*) o)->f_b0,
				((HE_ACTION_RECORD*) o)->f_b4.u8,
				*(short*) (o + 0xbc),
				((HE_ACTION_RECORD*) o)->f_b8
			);
			r = &((struct HE_GRAVEYARD_ENTITY_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[e->slot_index.u16];
			if (x != (char*) r &&
				(((struct HE_GRAVEYARD_ENTITY_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[e->slot_index.u16]
						 .kind == 6 ||
				 ((struct HE_GRAVEYARD_ENTITY_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[e->slot_index.u16]
						 .kind == 7)) {
				a = ((HE_ACTION_RECORD*) o)->f_b0;
				b = ((HE_ACTION_RECORD*) o)->f_b8;
				he_NotifyFriedhofEvent0x414f(r, x, (int) e, a, b, (int) (b * gv_GraveOwnerShare[a]));
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x00560fc0 */
/* ADDRESS: GOLDDE 0x005729c0 */
void he_RemoveAction0x92Favor(char* u)
{
	unsigned char* e;
	char* h;

	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (e != 0 && ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*e].category == 0x1d) {
		gv_SendSetGraveOwner(0, e, ((HE_ACTION_RECORD*) u)->f_b0, ((HE_ACTION_RECORD*) u)->f_b4.u8);
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->owner);
		if (h != 0) {
			he_NotifyStorageTransfer(
				((ENTITY_RECORD*) &(
					(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
				)[((BUILDING_RECORD*) e)->slot_index.u16]),
				h,
				(int) e,
				((HE_ACTION_RECORD*) u)->f_b0
			);
		}
	}
}

/* ADDRESS: GOLDTL 0x0057b1f0 */
/* ADDRESS: GOLDDETL 0x00561050 */
/* ADDRESS: GOLD 0x00572ce0 */
/* ADDRESS: GOLDDE 0x00572a50 */
void he_RunMeisterpruefung(char* a)
{
	int state;

	state = ((HE_ACTION_RECORD*) a)->action_state;
	if (state == -2) {
		if (*(int*) (a + 0x74) != 0) {
			he_CloseForm(a);
		}
		he_FreeHandlungsEinheit(a);
		return;
	}
	switch (state) {
	case 1:
		if (gm_VergleicheDatum((void*) &gm_ClockTimestampNow, a + 0x52) > 0) {
			goto activate;
		}
		if (*(int*) (a + 0x74) == 0) {
			((HE_ACTION_RECORD*) a)->action_state = 0;
			return;
		}
		if (*&d2_mouse_TailRegistry.he_ActivePromptActorId != *(int*) (*(int*) (a + 0x74) + 8)) {
			return;
		}
		if (*&d2_MouseInputTables.d2_DialogButtonAction == -1) {
			return;
		}
		if (*&d2_MouseInputTables.d2_DialogButtonAction == BUTTON_ACCEPT_OR_REFUSE) {
			he_ApplyAction0x92Favor(a);
			he_CloseForm(a);
			he_FreeHandlungsEinheit(a);
			return;
		}
		if (*&d2_MouseInputTables.d2_DialogButtonAction != 1) {
			return;
		}
	activate:
		he_RemoveAction0x92Favor(a);
		he_CloseForm(a);
		he_FreeHandlungsEinheit(a);
		return;
	case 0:
		if (*(int*) (a + 0x74) == 0) {
			he_OpenForm(a, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
		}
		if (*(int*) (a + 0x74) == 0) {
			he_FreeHandlungsEinheit(a);
			return;
		}
		d2_CenterDialogWindows(*(int*) (*(int*) (a + 0x74) + 8));
		d2_SetForm(*(int*) (*(int*) (a + 0x74) + 8), 0);
		io_Text((char*) ((int) &str_dollar_C));
		io_Text((char*) (0x411c), ((HE_ACTION_RECORD*) a)->f_b8);
		snd_SpeechQueued(-7, 0, "_NACHRICHTEN_FRIEDHOF_07", -1, 0);
		((HE_ACTION_RECORD*) a)->action_state = 1;
	}
}

/* ADDRESS: GOLDDETL 0x00561190 */
/* ADDRESS: GOLDDE 0x00572b90 */
void he_StartAction0x93(char* e)
{
	*(GM_CLOCK_TIMESTAMP*) (e + 0x52) = (*&gm_ClockTimestampNow);
	((void (*)(char*, int, int, int)) gm_SetTime)(e + 0x52, 6, 0, 0);
	*(GM_CLOCK_TIMESTAMP*) (e + 0x60) = *(GM_CLOCK_TIMESTAMP*) (e + 0x52);
}

/* ADDRESS: GOLD 0x00572e80 */
/* ADDRESS: GOLDTL 0x0057b390 */
/* ADDRESS: GOLDDETL 0x005611f0 */
/* ADDRESS: GOLDDE 0x00572bf0 */
void he_RunAction0x93(char* e)
{
	int count;
	float lim;
	char* list[0x20];
	char* u;
	char* cur;
	char* s;
	int p;
	int k;
	int d;
	float r;

	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		u = gm_StartFilteredEntitySearch(1, 5, 0x1d);
		while (u != 0) {
			if (((BUILDING_RECORD*) u)->slot_index.u16 != 0xffff) {
				lim = (float) gm_GetBuildingTechEffect(u, 0x15, 1) * 0.0025f;
				count = 0;
				for (p = (int) ((char*) spiel_ActorSlots.gm_EntitySlotTable);
					 p < (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x65400);
					 p += 0x21c) {
					if (*(unsigned short*) p != 0xffff && *(int*) (p + 0x16c) == (int) u) {
						list[count++] = (char*) p;
					}
				}
				for (k = 0; k < count; k++) {
					Msg5 m;
					r = gm_RandomFloat01();
					if (r > lim + 0.75f) {
						s = list[k];
						if (!(*(unsigned char*) (s + 0x1b4) & 1) &&
							(*(unsigned char*) (s + 0x180) == 4 || *(unsigned char*) (s + 0x180) == 0x8c ||
							 *(unsigned char*) (s + 0x180) == 0x8d)) {
							he_SetEntityScriptFlag(s, 1);
						}
					}
					else if (r > 0.5) {
						s = list[k];
						if (*(int*) (s + 0x17c) == 0) {
							d = gm_GetEntityRelation(((BUILDING_RECORD*) u)->slot_index.u16, *(unsigned short*) s);
							if (-((unsigned short (*)(unsigned short)) gm_RandomMod)(0x4a) < d) {
								memset(&m, 0, sizeof(m));
								m.owner = ((HE_ACTION_RECORD*) e)->house;
								m.target = ((BUILDING_RECORD*) u)->entity_id.s32;
								m.kind = 0x94;
								m.at = *(GAME_TIMESTAMP*) &gm_ClockTimestampNow;
								m.code = 1;
								*(int*) &m.who = *(int*) (s + 4);
								cm_SendCopyEntityData(&m);
							}
						}
					}
				}
				u = gm_FindNextFilteredEntity();
			}
		}
		break;
	case 1:
		u = gm_StartFilteredEntitySearch(1, 5, 0x1d);
		while (u != 0) {
			count = 0;
			cur = gm_FindBuildingOwner(u);
			for (p = (int) ((char*) spiel_ActorSlots.gm_EntitySlotTable);
				 p < (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x65400);
				 p += 0x21c) {
				if (*(unsigned short*) p != 0xffff && *(int*) (p + 0x16c) == (int) u) {
					list[count++] = (char*) p;
				}
			}
			gm_GetBuildingTechEffect(u, 0x15, 1);
			for (k = 0; k < count; k++) {
				s = list[k];
				if ((*(unsigned char*) (s + 0x1b4) & 1) &&
					(*(unsigned char*) (s + 0x180) == 4 || *(unsigned char*) (s + 0x180) == 0x8c ||
					 *(unsigned char*) (s + 0x180) == 0x8d || *(unsigned char*) (s + 0x180) == 0) &&
					(cur == 0 || cur != s)) {
					if (((float (*)(void)) gm_RandomFloat01)() > 0.75f ||
						(cur != 0 && (((ENTITY_SLOT*) cur)->f_1b4.u8 & 1) && *(int*) (s + 0x184) != 0)) {
						he_SetEntityScriptFlag(s, 0);
					}
				}
			}
			u = gm_FindNextFilteredEntity();
		}
		break;
	case 2:
		*(GAME_TIMESTAMP*) (e + 0x52) = *(GAME_TIMESTAMP*) &gm_ClockTimestampNow;
		gm_AddTime((GAME_TIMESTAMP*) (e + 0x52), 0, 0x1e, 0);
		((HE_ACTION_RECORD*) e)->action_state += 1;
		return;
	case 3:
		*(GAME_TIMESTAMP*) (e + 0x52) = *(GAME_TIMESTAMP*) &gm_ClockTimestampNow;
		gm_AddTime((GAME_TIMESTAMP*) (e + 0x52), 0, 0x1e, 0);
		((HE_ACTION_RECORD*) e)->action_state = 0;
		return;
	case -1:
	case -2:
		he_FreeHandlungsEinheit(e);
		return;
	default:
		return;
	}
	*(GAME_TIMESTAMP*) (e + 0x52) = *(GAME_TIMESTAMP*) &gm_ClockTimestampNow;
	gm_AddTime((GAME_TIMESTAMP*) (e + 0x52), 0, ((unsigned short (*)(unsigned short)) gm_RandomMod)(0x14) + 0x14, 0);
	((HE_ACTION_RECORD*) e)->action_state += 1;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0057b770 */
/* ADDRESS: GOLDDETL 0x005615d0 */
void he_StartFriedhofStealAction(char* object)
{
	*(GM_CLOCK_TIMESTAMP*) (object + 0x52) = *(GM_CLOCK_TIMESTAMP*) (object + 0x44);
}

#endif
/* ADDRESS: GOLDDETL 0x00561600 */
/* ADDRESS: GOLDDE 0x00572fd0 */
void he_RunFriedhofStealAction(char* action_record)
{
	char* building_primary_object;
	ENTITY_SLOT* target_entity;
	char* inventory_items[32];
	char message[0x400];
	BUILDING_RECORD* target_home_building;
	char* inventory_container;
	char* inventory_item;
	char* selected_item;
	int inventory_item_count;

	switch (((HE_ACTION_RECORD*) action_record)->action_state) {
	case -2:
	case -1:
		he_FreeHandlungsEinheit(action_record);
		return;
	case 0:
		break;
	default:
		return;
	}
	target_entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action_record)->f_ac.s32);
	if (target_entity == 0 || (target_home_building = (BUILDING_RECORD*) target_entity->home_building.p) == 0 ||
		gm_GetEntityRelation(target_home_building->slot_index.u16, target_entity->entity_index.u16) > -26) {
		he_FreeHandlungsEinheit(action_record);
		return;
	}
	inventory_container = gm_ff_Objekt(target_home_building->object_list_head.s32, 2, 6, 0, 0x2a);
	if (inventory_container == 0) {
		inventory_container =
			gm_ff_Objekt(target_home_building->object_list_head.s32, 2, 6, (int) inventory_container, 0x116);
	}
	building_primary_object = gm_FindBuildingPrimarySlot((char*) target_home_building);
	if (inventory_container != 0) {
		inventory_item_count = 0;
		memset(inventory_items, 0, sizeof(inventory_items));
		for (inventory_item = ((char* (*)()) gm_ff_Objekt)(((OBJECT_INSTANCE*) inventory_container)->children, 1, 5);
			 inventory_item != 0;
			 inventory_item = gm_fn_Objekt()) {
			inventory_items[inventory_item_count++] = inventory_item;
		}
		if (inventory_item_count != 0) {
			selected_item = inventory_items[((unsigned short (*)(int)) gm_RandomMod)(inventory_item_count)];
			if (selected_item != 0) {
				gm_GetSeasonPrice(*(unsigned short*) selected_item, gm_ActiveTownIndex);
				cm_SendSellObjekt(
					-1,
					((OBJECT_INSTANCE*) inventory_container)->entity_id.s32,
					*(unsigned short*) selected_item,
					1,
					gm_ActiveTownIndex,
					0
				);
				switch (main_GetLanguage()) {
				case 0:
				case 2:
					io_sprintf(
						message,
						0x414b,
						0x229,
						target_entity->home_building.s32,
						*(unsigned short*) selected_item * 2 + 0x9a8
					);
					break;
				case 1:
					io_sprintf(
						message,
						0x414b,
						0x229,
						*(unsigned short*) selected_item * 2 + 0x9a8,
						target_entity->home_building.s32
					);
					break;
				}
				he_MessageBoxQuickjump(
					(
						(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					)[((HE_ACTION_RECORD*) action_record)->house]
						.entity_id,
					-1,
					message,
					0,
					0x5f2,
					target_home_building->entity_id.s32,
					((OBJECT_INSTANCE*) building_primary_object)->entity_id.s32,
					0,
					"_NACHRICHTEN_FRIEDHOF_06"
				);
			}
		}
	}
	he_FreeHandlungsEinheit(action_record);
}

/* ADDRESS: GOLDDETL 0x00561830 */
/* ADDRESS: GOLDDE 0x00573200 */
int he_HasActiveGrabpflege(char* p, int a, int b)
{
	HE_ACTION_RECORD* r;

	for (r = he_ff_Handlung(2, 3, *(int*) (p + 1), 0, 0x8d); r != 0; r = he_fn_Handlung()) {
		if (r->f_b0 == a && r->f_b4.u8 == b) {
			return 1;
		}
	}
	return 0;
}
