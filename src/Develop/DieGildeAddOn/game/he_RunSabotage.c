/* Sabotage of a building: hire the saboteur, walk to the building, duel the owner, blow it up and leave. */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"

/* The time is copied as one record; it stands unaligned at +0x52 of the action. */
extern pos14_7f4c00 gm_GameTime;
#define ACTION_TIME(action) ((pos14_7f4c00*) &(action)->f_52)
/* Number of explosions so far; the byte at +0xc2 of the action. */
#define EXPLOSIONS(action) (((unsigned char*) &(action)->f_c0)[2])
#define ENTITIES ((ENTITY_SLOT*) gm_EntitySlotTable)

/* Search block of he_DetectNearbyPatrolAction. */
typedef struct {
	BUILDING_RECORD* building; /* +0x00 */
	float range;               /* +0x04 */
	HE_ACTION_RECORD* action;  /* +0x08 */
	HE_ACTION_RECORD* found;   /* +0x0c */
} PATROL_SEARCH;

/* Copy command sent to the server. */
typedef struct {
	int f_0;             /* +0x00 */
	unsigned char type;  /* +0x04 */
	char pad_5[3];       /* +0x05 */
	int owner_entity_id; /* +0x08 */
	int f_c;             /* +0x0c */
	char pad_10[0x18];   /* +0x10 */
	pos14_7f4c00 time;   /* +0x28 */
	unsigned char f_36;  /* +0x36 */
	char pad_37[0x21];   /* +0x37 */
	int f_58;            /* +0x58 */
	int f_5c;            /* +0x5c */
	char pad_60[0x50];   /* +0x60 */
	unsigned char f_b0;  /* +0xb0 */
	char pad_b1[0x47];   /* +0xb1 */
} COPY_MESSAGE;          /* SIZE 0xf8 */

/* Colour of a particle effect, passed by value. */
typedef struct {
	unsigned char r; /* +0x00 */
	unsigned char g; /* +0x01 */
	unsigned char b; /* +0x02 */
	unsigned char a; /* +0x03 */
} EFFECT_COLOR;      /* SIZE 0x4 */

extern unsigned char gm_ActiveTownIndex;
extern int d3_CurrentContextIndex;
extern char gm_EntitySlotTable[];
extern unsigned char* lpGebaeudePROT;
extern char ch_PickupAnimName[];

unsigned short* cm_GetCommandResult(int);
ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(ENTITY_SLOT*);
void he_AssignActionSlot(BUILDING_RECORD*, char*, int, HE_ACTION_RECORD*);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
int ch_StartMovement(int, int, int, int, int, char*);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int he_DetectNearbyPatrolAction(PATROL_SEARCH*);
int gm_TryRecordCrime(int, int, int, int, int);
int gm_CompareGameTime(pos14_7f4c00*, pos14_7f4c00*);
float gm_CalcSkillDuelScore(ENTITY_SLOT*, ENTITY_SLOT*, int);
float gm_RandomFloat01(void);
int gm_HasActiveSpecialObject(ENTITY_SLOT*, int);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
void cm_RequestCopyEntityData(int, int, int, int);
void gm_ModifyHealth(int, int);
void he_PostEntityMessage(int, int, char*, int, int, char*);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
void he_FreeAction(HE_ACTION_RECORD*);
void d3_SelectSceneContext(int, int);
int sb_PrepareVoice(int, char*);
void d3snd_PlayObjectSound(int, char*, int, float);
char* d3_FindSceneObject(char*, int, int, char*);
void d3_TransformPoint(char*, char*, float*);
void cm_SendCopyEntityData(COPY_MESSAGE*);
unsigned short gm_RandomMod(unsigned short);
void d3_CreateSmokeEmitter(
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
	EFFECT_COLOR color
);
void d3_SpawnRockDebrisEffect(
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
	EFFECT_COLOR packed_particle_color
);
void d3_CreateExplosionEmitter(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	float radial_extent,
	float vertical_extent,
	float third_shape_parameter,
	float base_particle_scale,
	int duration_ticks
);

/* ADDRESS: GOLDTL 0x00561380 */
/* ADDRESS: GOLDDETL 0x00547550 */
/* ADDRESS: GOLD 0x00559160 */
/* ADDRESS: GOLDDE 0x00558f10 */
void he_RunSabotage(HE_ACTION_RECORD* action)
{
	BUILDING_RECORD* building;
	ENTITY_SLOT* saboteur;
	ENTITY_SLOT* sender;
	ENTITY_SLOT* owner;
	HE_ACTION_RECORD* patrol;
	char text[0x400];
	int i;

	if (action->f_c8.s32 != -1 && !cm_GetCommandStatus(action->f_c8.s32)) {
		return;
	}
	switch (action->action_state) {
	case 0: {
		unsigned short* result;
		ENTITY_TABLE_ENTRY* entry;

		if (action->f_c8.s32 != -1 && !cm_GetCommandStatus(action->f_c8.s32)) {
			break;
		}
		result = cm_GetCommandResult(action->f_c8.s32);
		if (result != 0) {
			entry = gm_GetEntityTableEntry(&ENTITIES[action->house]);
			if (entry != 0) {
				entry->f_28 += action->f_d0.s32;
			}
			action->f_c4.s32 = *(int*) (result + 2);
			he_AssignActionSlot(0, 0, *result, action);
			cm_RequestTransferCurrencyNoKill(
				-1,
				ENTITIES[action->house].entity_id.s32,
				gm_ActiveTownIndex,
				action->f_d0.s32
			);
			action->f_c8.s32 = -1;
			action->action_state++;
			break;
		}
		action->f_c4.s32 = -1;
		action->action_state = -1;
		return; /* not break: the other failure exits are merged into this one */
	}
	case 1:
		building = gm_StartFilteredEntitySearch(1, 1, action->f_ac.s32);
		if (building == 0) {
			action->action_state = -1;
			break;
		}
		action->f_c8.s32 = ch_StartMovement(action->f_c4.s32, building->entity_id.s32, -1, 0, 1, "Sabotage");
		action->action_state++;
		break;
	case 2:
		action->f_c8.s32 = -1;
		saboteur = gm_LookupEntityRecordById(action->f_c4.s32);
		if (saboteur == 0) {
			action->action_state = -1;
			break;
		}
		if (*(int*) (saboteur->character_instance.p + 0x128) != 0) {
			*ACTION_TIME(action) = gm_GameTime;
			gm_AddTime(ACTION_TIME(action), 0, 4, 0);
			action->action_state = 2;
			break;
		}
		action->action_state++;
		break;
	case 3: {
		PATROL_SEARCH search;

		building = gm_StartFilteredEntitySearch(1, 1, action->f_ac.s32);
		if (building == 0 || building->slot_index.u16 == 0xffff) {
			action->action_state = -1;
			break;
		}
		search.building = building;
		search.range = 4000.0f;
		search.action = action;
		search.found = 0;
		if (he_DetectNearbyPatrolAction(&search)) {
			action->f_c8.s32 = gm_TryRecordCrime(
				0x18,
				1,
				ENTITIES[action->house].entity_id.s32,
				ENTITIES[building->slot_index.u16].entity_id.s32,
				action->f_ac.s32
			);
			action->f_cc.s32 = search.found->serial;
			action->action_state = 7;
			*ACTION_TIME(action) = gm_GameTime;
			break;
		}
		cm_RequestPlayAnimation(action->f_c4.s32, (int) ch_PickupAnimName, 1);
		ch_StartMovement(action->f_c4.s32, action->f_10, -1, 0, 1, "Sabotage");
		action->action_state++;
		break;
	}
	case 7: {
		int* result;

		if (action->f_c8.s32 != -1 && !cm_GetCommandStatus(action->f_c8.s32)) {
			break;
		}
		building = gm_StartFilteredEntitySearch(1, 1, action->f_ac.s32);
		patrol = he_StartHandlungSearch(1, 1, action->f_cc.s32);
		if (building == 0 || patrol == 0 || patrol->f_d4 != action->serial || action->f_c8.s32 == -1) {
			action->action_state = -1;
			break;
		}
		saboteur = gm_LookupEntityRecordById(action->f_cc.s32);
		result = (int*) cm_GetCommandResult(action->f_c8.s32);
		if (result != 0 && saboteur != 0) {
			cm_RequestLinkEvidence(*result, saboteur->entity_id.s32);
		}
		action->action_state = 8;
		gm_AddTime(ACTION_TIME(action), 0, 10, 0);
		break;
	}
	case 8:
		patrol = he_StartHandlungSearch(1, 1, action->f_cc.s32);
		if (patrol == 0) {
			action->action_state = -1;
			break;
		}
		if (patrol->f_d4 == action->serial) {
			gm_AddTime(ACTION_TIME(action), 0, 6, 0);
			break;
		}
		ch_StartMovement(action->f_c4.s32, action->f_10, -1, 0, 1, "Sabotage");
		*ACTION_TIME(action) = gm_GameTime;
		gm_AddTime(ACTION_TIME(action), 0, 4, 0);
		action->action_state = 6;
		break;
	case 4: {
		pos14_7f4c00* time;
		float score;
		int worked;

		time = ACTION_TIME(action);
		if (gm_CompareGameTime(time, &gm_GameTime) >= 0) {
			break;
		}
		EXPLOSIONS(action) = 0;
		building = gm_StartFilteredEntitySearch(1, 1, action->f_ac.s32);
		if (building == 0 || building->slot_index.u16 == 0xffff) {
			action->action_state = -1;
			break;
		}
		owner = &ENTITIES[building->slot_index.u16];
		sender = &ENTITIES[action->house];
		score = gm_CalcSkillDuelScore(sender, owner, 2);
		worked = gm_RandomFloat01() + score >= 1.0f && !gm_HasActiveSpecialObject(owner, 0x2c0);
		if (worked) {
			io_FormatTextBuffer(text, 0x1735, owner->entity_index.u16, building);
			he_MessageBoxQuickjump(sender->entity_id.s32, -1, text, 0, 0x5f0, building->entity_id.s32, -1, 0, 0);
			if (building->slot_index.u16 != 0xffff) {
				if (owner->entity_state.u8 != 6 && owner->entity_state.u8 != 7) {
					cm_RequestCopyEntityData(sender->entity_id.s32, owner->entity_id.s32, -25, 1);
				}
				else {
					io_FormatTextBuffer(text, 0x1736, building);
					he_MessageBoxQuickjump(
						owner->entity_id.s32,
						-1,
						text,
						0,
						0x5f0,
						building->entity_id.s32,
						-1,
						0,
						"_NACHRICHTEN_HS_18"
					);
				}
				gm_TryRecordCrime(
					0x18,
					1,
					ENTITIES[action->house].entity_id.s32,
					ENTITIES[building->slot_index.u16].entity_id.s32,
					building->entity_id.s32
				);
			}
			for (i = 0; i < 0x300; i++) {
				if ((ENTITIES[i].entity_state.u8 == 6 || ENTITIES[i].entity_state.u8 == 7) &&
					ENTITIES[i].entity_id.s32 != owner->entity_id.s32 &&
					ENTITIES[i].entity_id.s32 != sender->entity_id.s32) {
					io_FormatTextBuffer(text, 0x1737, owner->entity_index.u16, building);
					he_MessageBoxQuickjump(
						ENTITIES[i].entity_id.s32,
						-1,
						text,
						0,
						0x5f0,
						building->entity_id.s32,
						-1,
						0,
						0
					);
				}
			}
		}
		else {
			owner = &ENTITIES[building->slot_index.u16];
			sender = &ENTITIES[action->house];
			if (gm_HasActiveSpecialObject(owner, 0x2c0)) {
				gm_ModifyHealth(sender->entity_id.s32, -1);
				if (sender->entity_state.u8 == 6 || sender->entity_state.u8 == 7) {
					io_FormatTextBuffer(text, 0x1013, owner->entity_index.u16, building);
					he_PostEntityMessage(sender->entity_id.s32, -1, text, 0, 0x5fa, 0);
				}
				if (owner->entity_state.u8 == 6 || owner->entity_state.u8 == 7) {
					io_FormatTextBuffer(text, 0x1011, building);
					he_PostEntityMessage(owner->entity_id.s32, -1, text, 0, 0x5fb, "_NACHRICHTEN_HS_17");
				}
				action->action_state++;
			}
			else {
				io_FormatTextBuffer(text, 0x1738, building->slot_index.u16, building);
				he_MessageBoxQuickjump(sender->entity_id.s32, -1, text, 0, 0x5f0, building->entity_id.s32, -1, 0, 0);
				if (building->slot_index.u16 != 0xffff) {
					io_FormatTextBuffer(text, 0x1739, building);
					he_MessageBoxQuickjump(owner->entity_id.s32, -1, text, 0, 0x5f0, building->entity_id.s32, -1, 0, 0);
					gm_TryRecordCrime(
						0x18,
						1,
						ENTITIES[action->house].entity_id.s32,
						ENTITIES[building->slot_index.u16].entity_id.s32,
						building->entity_id.s32
					);
					action->action_state = -1;
					break; /* native keeps this exit apart from the one below */
				}
				action->action_state = -1;
			}
		}
		if (worked) {
			action->action_state++;
			*time = gm_GameTime;
			gm_AddTime(time, 0, 10, 0);
		}
		break;
	}
	case 5:
		if (EXPLOSIONS(action) < 1) {
			float position[4] = {-243.0f, -90.0f, 190.0f};
			float direction[4] = {-50.0f, 0.0f, 38.0f};
			char names[3][64] = {"dummy_TUER", "dummy_FAHNE", "dummy_RAUCH_0"};
			int context;
			float scale;
			int voice;
			char* object;
			BUILDING_PROTOTYPE* prototype;
			EFFECT_COLOR color;

			scale = 1.0f;
			context = d3_CurrentContextIndex;
			building = gm_StartFilteredEntitySearch(1, 1, action->f_ac.s32);
			if (building == 0) {
				action->action_state = -1;
				break;
			}
			if (EXPLOSIONS(action) == 0 && d3_CurrentContextIndex == 0) {
				voice = sb_PrepareVoice(0, "Explosion");
				if (voice != 0) {
					d3snd_PlayObjectSound(voice, building->scene_object.p, 0x6b, 12200.0f);
				}
				scale = 3.0f;
			}
			d3_SelectSceneContext(0, 1);
			object = building->scene_object.p;
			if (object != 0) {
				if (EXPLOSIONS(action) == 0) {
					COPY_MESSAGE message;

					prototype = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[building->type.u8];
					message.type = 0x4f;
					message.f_c = -1;
					message.f_36 = 2;
					message.f_b0 = 0;
					message.owner_entity_id = ENTITIES[action->house].entity_id.s32;
					message.time = gm_GameTime;
					message.f_58 = building->entity_id.s32;
					message.f_5c = gm_RandomMod(16) - prototype->level * 3 + 20;
					cm_SendCopyEntityData(&message);
				}
				else {
					object = d3_FindSceneObject(building->scene_object.p, 0x100, 0, names[gm_RandomMod(3)]);
					if (object != 0) {
						d3_TransformPoint(object, object + 0x4c, position);
					}
					else {
						object = d3_FindSceneObject(building->scene_object.p, 0x100, 0, "dummy_TUER");
					}
				}
				if (object != 0 && context == 0) {
					d3_TransformPoint(object, object + 0x4c, position);
					position[0] = gm_RandomMod(64) + position[0] - 32.0f;
					position[1] = gm_RandomMod(64) + position[1];
					position[2] = gm_RandomMod(64) + position[2] - 32.0f;
					color.a = 0x3f;
					color.b = 0xc0;
					color.g = 0xc0;
					color.r = 0xc0;
					d3_CreateSmokeEmitter(
						context,
						position,
						30,
						15.0f,
						50.0f,
						100.0f,
						150.0f,
						140.0f,
						35.0f,
						direction,
						400,
						6,
						color
					);
					d3_SpawnRockDebrisEffect(
						context,
						position,
						30,
						5.0f,
						2.5f,
						1.0f,
						3.0f,
						-3.0f,
						4.0f,
						7.0f,
						8.0f,
						color
					);
					d3_CreateExplosionEmitter(
						context,
						position,
						scale * 40.0f,
						scale * 140.0f,
						scale * 100.0f,
						20.0f,
						60.0f,
						80
					);
				}
			}
			*ACTION_TIME(action) = gm_GameTime;
			gm_AddTime(ACTION_TIME(action), 0, gm_RandomMod(2), 0);
			EXPLOSIONS(action)++;
			d3_SelectSceneContext(context, 1);
			break;
		}
		action->action_state = 6;
		break;
	case 6:
		saboteur = gm_LookupEntityRecordById(action->f_c4.s32);
		if (saboteur == 0) {
			action->action_state = -1;
			break;
		}
		if (*(int*) (saboteur->character_instance.p + 0x128) != 0) {
			*ACTION_TIME(action) = gm_GameTime;
			gm_AddTime(ACTION_TIME(action), 0, 4, 0);
			action->action_state = 6;
			break;
		}
		action->action_state = -1;
		break;
	case -2:
	case -1:
		if (action->f_c4.s32 != -1) {
			cm_RequestKillSpieler(action->f_c4.s32, 1);
		}
		he_FreeAction(action);
		return;
	}
}
unsigned char _dpad_6f2578[517488];
