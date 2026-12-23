#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern unsigned char gm_ActiveTownIndex;
extern int d3_CurrentContextIndex;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;

extern int lpGebaeudePROT;
extern char str_Sabotage[];
extern char str_NACHRICHTEN_HS_18[];
extern char str_NACHRICHTEN_HS_17[];
extern char ch_PickupAnimName[];
extern char str_Explosion[];
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
int cm_GetCommandResult(int);
ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(void*);
#include "Develop/DieGildeAddOn/game/he_action.h"
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
int ch_StartMovement(int, int, int, int, int, char*);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void gm_AddTime(void*, int, int, int);
int he_DetectNearbyPatrolAction(void*);
int gm_TryRecordCrime(int, int, int, int, int);
int gm_CompareGameTime(void* first_time, int* second_time);
float gm_CalcSkillDuelScore(void*, void*, int);
float gm_RandomFloat01(void);
int gm_HasActiveSpecialObject(void*, int);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
void cm_RequestCopyEntityData(int, int, int, int);
void gm_ModifyHealth(int, int);
void he_PostEntityMessage(int, int, char*, int, int, char*);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
void he_FreeAction(void*);
void d3_SelectSceneContext(int, int);
int sb_PrepareVoice(int, char*);
void d3snd_PlayObjectSound(int, int, int, int);
void* d3_FindSceneObject(void* rootObj, int flags, int matchPtr, char* matchName);
void d3_TransformPoint(char*, char*, float*);
void cm_SendCopyEntityData(void*);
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
	int color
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
	int packed_particle_color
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
unsigned short gm_RandomMod(unsigned short);
#include "Develop/DieGildeAddOn/game/entity_record.h"
#pragma pack(push, 1)
typedef struct {
	int field_00;
	int field_04;
	int field_08;
	unsigned short field_0c;
} SABOTAGE_GAME_TIME;
#pragma pack(pop)

#define ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#define ADDR_7F4CA4 ((int) (gm_EntitySlotTable + 4))
#define ADDR_85A0A4 ((int) (gm_EntitySlotTable + 0x65404))
/* ADDRESS: GOLDTL 0x00561380 */
/* ADDRESS: GOLDDETL 0x00547550 */
/* ADDRESS: GOLD 0x00559160 */
/* ADDRESS: GOLDDE 0x00558f10 */
void he_RunSabotage(void* action)
{
	unsigned char* action_record;
	char text_buf[0x400];
	unsigned char msg[0xf8];
	float patrol_oder_effekt[8];

	action_record = action;
	if (((HE_ACTION_RECORD*) action_record)->f_c8.s32 != -1 &&
		!cm_GetCommandStatus(((HE_ACTION_RECORD*) action_record)->f_c8.s32)) {
		return;
	}
	switch (((HE_ACTION_RECORD*) action_record)->action_state) {
	case 0: {
		unsigned char* command_result;
		unsigned char* action_house_entry;

		if (((HE_ACTION_RECORD*) action_record)->f_c8.s32 != -1 &&
			!cm_GetCommandStatus(((HE_ACTION_RECORD*) action_record)->f_c8.s32)) {
			return;
		}
		command_result = (unsigned char*) cm_GetCommandResult(((HE_ACTION_RECORD*) action_record)->f_c8.s32);
		if (command_result != 0) {
			action_house_entry = (unsigned char*) gm_GetEntityTableEntry(
				(unsigned char*) &((ENTITY_RECORD*) ADDR_7F4CA0)[((HE_ACTION_RECORD*) action_record)->house]
			);
			if (action_house_entry != 0) {
				*(int*) (action_house_entry + 0x28) =
					*(int*) (action_house_entry + 0x28) + ((HE_ACTION_RECORD*) action_record)->f_d0.s32;
			}
			((HE_ACTION_RECORD*) action_record)->f_c4.s32 = *(int*) (command_result + 4);
			((void (*)(int, int, int, void*))
				 he_AssignActionSlot)(0, 0, *(unsigned short*) command_result, action_record);
			cm_RequestTransferCurrencyNoKill(
				-1,
				*(int*) ((unsigned char*) &((ENTITY_RECORD*) ADDR_7F4CA0)[((HE_ACTION_RECORD*) action_record)->house] +
						 4),
				gm_ActiveTownIndex,
				((HE_ACTION_RECORD*) action_record)->f_d0.s32
			);
			((HE_ACTION_RECORD*) action_record)->f_c8.s32 = -1;
			((HE_ACTION_RECORD*) action_record)->action_state = ((HE_ACTION_RECORD*) action_record)->action_state + 1;
			return;
		}
		((HE_ACTION_RECORD*) action_record)->f_c4.s32 = -1;
	}
	cancel_sabotage:
		((HE_ACTION_RECORD*) action_record)->action_state = -1;
		return;
	case 1: {
		unsigned char* target_building;

		target_building =
			(unsigned char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_ac.s32);
		if (target_building == 0) {
			((HE_ACTION_RECORD*) action_record)->action_state = -1;
			return;
		}
		((HE_ACTION_RECORD*) action_record)->f_c8.s32 = ch_StartMovement(
			((HE_ACTION_RECORD*) action_record)->f_c4.s32,
			*(int*) (target_building + 1),
			-1,
			0,
			1,
			str_Sabotage
		);
		((HE_ACTION_RECORD*) action_record)->action_state = ((HE_ACTION_RECORD*) action_record)->action_state + 1;
		return;
	}
	case 2: {
		unsigned char* saboteur_entity;

		((HE_ACTION_RECORD*) action_record)->f_c8.s32 = -1;
		saboteur_entity = (unsigned char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action_record)->f_c4.s32);
		if (saboteur_entity == 0) {
			((HE_ACTION_RECORD*) action_record)->action_state = -1;
			return;
		}
		if (*(int*) (*(int*) (saboteur_entity + 0x184) + 0x128) == 0) {
			goto advance_action_state;
		}
		*(SABOTAGE_GAME_TIME*) (action_record + 0x52) = *(SABOTAGE_GAME_TIME*) &gm_GameTime;
		gm_AddTime((action_record + 0x52), 0, 4, 0);
		((HE_ACTION_RECORD*) action_record)->action_state = 2;
		return;
	}
	case 3: {
		unsigned char* target_building;

		target_building =
			(unsigned char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_ac.s32);
		if (target_building == 0 || *(unsigned short*) (target_building + 0x27) == 0xffff) {
			goto cancel_sabotage;
		}
		*(void**) patrol_oder_effekt = target_building;
		patrol_oder_effekt[1] = 4000.0f;
		*(void**) (patrol_oder_effekt + 2) = action_record;
		patrol_oder_effekt[3] = 0.0f;
		if (he_DetectNearbyPatrolAction(patrol_oder_effekt) != 0) {
			((HE_ACTION_RECORD*) action_record)->f_c8.s32 = gm_TryRecordCrime(
				0x18,
				1,
				*(int*) ((unsigned char*) &((ENTITY_RECORD*) ADDR_7F4CA0)[((HE_ACTION_RECORD*) action_record)->house] +
						 4),
				*(int*) ((unsigned char*) &((ENTITY_RECORD*) ADDR_7F4CA0)[*(unsigned short*) (target_building + 0x27)] +
						 4),
				((HE_ACTION_RECORD*) action_record)->f_ac.s32
			);
			*(int*) (action_record + 0x52 + 0x7a) = *(int*) (*(unsigned char**) (patrol_oder_effekt + 3) + 4);
			*(int*) (action_record + 0x52 + 0x1e) = 7;
			*(SABOTAGE_GAME_TIME*) (action_record + 0x52) = *(SABOTAGE_GAME_TIME*) &gm_GameTime;
			return;
		}
		cm_RequestPlayAnimation(((HE_ACTION_RECORD*) action_record)->f_c4.s32, (int) ch_PickupAnimName, 1);
		ch_StartMovement(
			((HE_ACTION_RECORD*) action_record)->f_c4.s32,
			((HE_ACTION_RECORD*) action_record)->f_10,
			-1,
			0,
			1,
			str_Sabotage
		);
		((HE_ACTION_RECORD*) action_record)->action_state = ((HE_ACTION_RECORD*) action_record)->action_state + 1;
		return;
	}
	case 7: {
		unsigned char* target_building;
		unsigned char* patrol_action;
		unsigned char* command_result;
		unsigned char* patrol_entity;

		if (((HE_ACTION_RECORD*) action_record)->f_c8.s32 != -1 &&
			!cm_GetCommandStatus(((HE_ACTION_RECORD*) action_record)->f_c8.s32)) {
			return;
		}
		target_building =
			(unsigned char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_ac.s32);
		patrol_action = (unsigned char*) he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_cc.s32);
		if (target_building == 0 || patrol_action == 0 ||
			*(int*) (patrol_action + 0xd4) != ((HE_ACTION_RECORD*) action_record)->serial ||
			((HE_ACTION_RECORD*) action_record)->f_c8.s32 == -1) {
			goto cancel_sabotage;
		}
		patrol_entity = (unsigned char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action_record)->f_cc.s32);
		command_result = (unsigned char*) cm_GetCommandResult(((HE_ACTION_RECORD*) action_record)->f_c8.s32);
		if (command_result != 0 && patrol_entity != 0) {
			cm_RequestLinkEvidence(*(int*) command_result, *(int*) (patrol_entity + 4));
		}
		((HE_ACTION_RECORD*) action_record)->action_state = 8;
		gm_AddTime((action_record + 0x52), 0, 10, 0);
		return;
	}
	case 8: {
		unsigned char* patrol_action;

		patrol_action = (unsigned char*) he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_cc.s32);
		if (patrol_action == 0) {
			((HE_ACTION_RECORD*) action_record)->action_state = -1;
			return;
		}
		if (*(int*) (patrol_action + 0xd4) == ((HE_ACTION_RECORD*) action_record)->serial) {
			gm_AddTime((action_record + 0x52), 0, 6, 0);
			return;
		}
		ch_StartMovement(
			((HE_ACTION_RECORD*) action_record)->f_c4.s32,
			((HE_ACTION_RECORD*) action_record)->f_10,
			-1,
			0,
			1,
			str_Sabotage
		);
		*(SABOTAGE_GAME_TIME*) (action_record + 0x52) = *(SABOTAGE_GAME_TIME*) &gm_GameTime;
		gm_AddTime((action_record + 0x52), 0, 4, 0);
		((HE_ACTION_RECORD*) action_record)->action_state = 6;
		return;
	}
	case 4: {
		unsigned char* actionTime;
		float duell_wertung;
		ENTITY_SLOT* action_house_entity;
		ENTITY_SLOT* target_entity;
		unsigned char* target_building;
		unsigned char* recipientEntityIdField;

		actionTime = (action_record + 0x52);
		if (gm_CompareGameTime(actionTime, &gm_GameTime) >= 0) {
			return;
		}
		action_record[0xc2] = 0;
		target_building =
			(unsigned char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_ac.s32);
		if (target_building == 0 || *(unsigned short*) (target_building + 0x27) == 0xffff) {
			goto cancel_sabotage;
		}
		target_entity = (ENTITY_SLOT*) &((ENTITY_RECORD*) ADDR_7F4CA0)[*(unsigned short*) (target_building + 0x27)];
		action_house_entity =
			(ENTITY_SLOT*) &((ENTITY_RECORD*) ADDR_7F4CA0)[((HE_ACTION_RECORD*) action_record)->house];
		duell_wertung = gm_CalcSkillDuelScore(action_house_entity, target_entity, 2);
		if (!(gm_RandomFloat01() + duell_wertung >= 1.0f)) {
			goto resolve_failed_duel;
		}
		if (gm_HasActiveSpecialObject(target_entity, 0x2c0) == 0) {
			io_FormatTextBuffer(text_buf, 0x1735, target_entity->entity_index.u16, target_building);
			he_MessageBoxQuickjump(
				action_house_entity->entity_id.s32,
				-1,
				text_buf,
				0,
				0x5f0,
				*(int*) (target_building + 1),
				-1,
				0,
				0
			);
			if (*(unsigned short*) (target_building + 0x27) != 0xffff) {
				if (target_entity->entity_state.u8 != 6 && target_entity->entity_state.u8 != 7) {
					cm_RequestCopyEntityData(
						action_house_entity->entity_id.s32,
						target_entity->entity_id.s32,
						-0x19,
						1
					);
				}
				else {
					io_FormatTextBuffer(text_buf, 0x1736, target_building);
					he_MessageBoxQuickjump(
						target_entity->entity_id.s32,
						-1,
						text_buf,
						0,
						0x5f0,
						*(int*) (target_building + 1),
						-1,
						0,
						str_NACHRICHTEN_HS_18
					);
				}
				gm_TryRecordCrime(
					0x18,
					1,
					*(int*) ((unsigned char*) &((ENTITY_RECORD*)
													ADDR_7F4CA0)[((HE_ACTION_RECORD*) action_record)->house] +
							 4),
					*(int*) ((unsigned char*) &((ENTITY_RECORD*)
													ADDR_7F4CA0)[*(unsigned short*) (target_building + 0x27)] +
							 4),
					*(int*) (target_building + 1)
				);
			}
			recipientEntityIdField = (unsigned char*) ADDR_7F4CA4;
			do {
				if ((*(recipientEntityIdField - 2) == 6 || *(recipientEntityIdField - 2) == 7) &&
					*(int*) recipientEntityIdField != target_entity->entity_id.s32 &&
					*(int*) recipientEntityIdField != action_house_entity->entity_id.s32) {
					io_FormatTextBuffer(text_buf, 0x1737, target_entity->entity_index.u16, target_building);
					he_MessageBoxQuickjump(
						*(int*) recipientEntityIdField,
						-1,
						text_buf,
						0,
						0x5f0,
						*(int*) (target_building + 1),
						-1,
						0,
						0
					);
				}
				recipientEntityIdField = recipientEntityIdField + 0x87 * 4;
			} while ((int) recipientEntityIdField < (int) ADDR_85A0A4);
			((HE_ACTION_RECORD*) action_record)->action_state = ((HE_ACTION_RECORD*) action_record)->action_state + 1;
			*(SABOTAGE_GAME_TIME*) actionTime = *(SABOTAGE_GAME_TIME*) &gm_GameTime;
			gm_AddTime(actionTime, 0, 10, 0);
			return;
		}
	resolve_failed_duel:
		target_entity = (ENTITY_SLOT*) &((ENTITY_RECORD*) ADDR_7F4CA0)[*(unsigned short*) (target_building + 0x27)];
		action_house_entity =
			(ENTITY_SLOT*) &((ENTITY_RECORD*) ADDR_7F4CA0)[((HE_ACTION_RECORD*) action_record)->house];
		if (gm_HasActiveSpecialObject(target_entity, 0x2c0)) {
			gm_ModifyHealth(action_house_entity->entity_id.s32, -1);
			if (action_house_entity->entity_state.u8 == 6 || action_house_entity->entity_state.u8 == 7) {
				io_FormatTextBuffer(text_buf, 0x1013, target_entity->entity_index.u16, target_building);
				he_PostEntityMessage(action_house_entity->entity_id.s32, -1, text_buf, 0, 0x5fa, 0);
			}
			if (target_entity->entity_state.u8 == 6 || target_entity->entity_state.u8 == 7) {
				io_FormatTextBuffer(text_buf, 0x1011, target_building);
				he_PostEntityMessage(target_entity->entity_id.s32, -1, text_buf, 0, 0x5fb, str_NACHRICHTEN_HS_17);
			}
		advance_action_state:
			((HE_ACTION_RECORD*) action_record)->action_state = ((HE_ACTION_RECORD*) action_record)->action_state + 1;
			return;
		}
		io_FormatTextBuffer(text_buf, 0x1738, *(unsigned short*) (target_building + 0x27), target_building);
		he_MessageBoxQuickjump(
			action_house_entity->entity_id.s32,
			-1,
			text_buf,
			0,
			0x5f0,
			*(int*) (target_building + 1),
			-1,
			0,
			0
		);
		if (*(unsigned short*) (target_building + 0x27) != 0xffff) {
			io_FormatTextBuffer(text_buf, 0x1739, target_building);
			he_MessageBoxQuickjump(
				target_entity->entity_id.s32,
				-1,
				text_buf,
				0,
				0x5f0,
				*(int*) (target_building + 1),
				-1,
				0,
				0
			);
			gm_TryRecordCrime(
				0x18,
				1,
				*(int*) ((unsigned char*) &((ENTITY_RECORD*) ADDR_7F4CA0)[((HE_ACTION_RECORD*) action_record)->house] +
						 4),
				*(int*) ((unsigned char*) &((ENTITY_RECORD*) ADDR_7F4CA0)[*(unsigned short*) (target_building + 0x27)] +
						 4),
				*(int*) (target_building + 1)
			);
			((HE_ACTION_RECORD*) action_record)->action_state = -1;
			return;
		}
		((HE_ACTION_RECORD*) action_record)->action_state = -1;
		return;
	}
	case 5: {
		int savedSceneContext;
		float explosionScale;

		if (action_record[0xc2] >= 1) {
			goto wait_for_saboteur;
		}

		{
			char names[3][64] = {"dummy_TUER", "dummy_FAHNE", "dummy_RAUCH_0"};
			unsigned char* target_building;
			unsigned char* model;
			unsigned char* building_prototype;
			unsigned char color[4];
			int n;

			patrol_oder_effekt[0] = -243.0f;
			patrol_oder_effekt[1] = -90.0f;
			patrol_oder_effekt[2] = 190.0f;
			patrol_oder_effekt[3] = 0.0f;
			patrol_oder_effekt[4] = -50.0f;
			*(int*) (patrol_oder_effekt + 5) = 0;
			patrol_oder_effekt[6] = 38.0f;
			*(int*) (patrol_oder_effekt + 7) = 0;
			explosionScale = 1.0f;
			savedSceneContext = d3_CurrentContextIndex;
			target_building =
				(unsigned char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_ac.s32);
			if (target_building == 0) {
				((HE_ACTION_RECORD*) action_record)->action_state = -1;
				return;
			}
			if (action_record[0xc2] == 0 && d3_CurrentContextIndex == 0) {
				n = sb_PrepareVoice(0, str_Explosion);
				if (n != 0) {
					d3snd_PlayObjectSound(n, *(int*) (target_building + 0x61), 0x6b, 0x463ea000);
				}
				explosionScale = 3.0f;
			}
			d3_SelectSceneContext(0, 1);
			model = (unsigned char*) *(int*) (target_building + 0x61);
			if (model == 0) {
				goto reschedule_effects;
			}
			if (action_record[0xc2] == 0) {
				building_prototype = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*target_building];
				msg[4] = 0x4f;
				((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
				msg[0x36] = 2;
				msg[0xb0] = 0;
				((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) ((unsigned char*) &(
																   (ENTITY_RECORD*) ADDR_7F4CA0
															   )[((HE_ACTION_RECORD*) action_record)->house] +
															   4);
				((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime;
				((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTimeHour;
				((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
				((HE_MESSAGE_HEADER*) msg)->game_time_tail.u16 = gm_GameTimeTailWord;
				*(int*) (msg + 0x58) = *(int*) (target_building + 1);
				*(int*) (msg + 0x5c) = (gm_RandomMod(0x10) & 0xffff) - building_prototype[0x247] * 3 + 0x14;
				cm_SendCopyEntityData(msg);
			}
			else {
				n = gm_RandomMod(3) & 0xffff;
				model = d3_FindSceneObject((void*) *(int*) (target_building + 0x61), 0x100, 0, &names[n][0]);
				if (model != 0) {
					d3_TransformPoint((char*) model, (char*) model + 0x4c, patrol_oder_effekt);
				}
				else {
					model = d3_FindSceneObject((void*) *(int*) (target_building + 0x61), 0x100, 0, "dummy_TUER");
				}
			}
			if (model == 0 || savedSceneContext != 0) {
				goto reschedule_effects;
			}
			d3_TransformPoint((char*) model, (char*) model + 0x4c, patrol_oder_effekt);
			patrol_oder_effekt[0] = (float) (gm_RandomMod(0x40) & 0xffff) + patrol_oder_effekt[0] - 32.0f;
			patrol_oder_effekt[1] = (float) (gm_RandomMod(0x40) & 0xffff) + patrol_oder_effekt[1];
			patrol_oder_effekt[2] = (float) (gm_RandomMod(0x40) & 0xffff) + patrol_oder_effekt[2] - 32.0f;
			color[3] = 0x3f;
			color[2] = 0xc0;
			color[1] = 0xc0;
			color[0] = 0xc0;
			d3_CreateSmokeEmitter(
				savedSceneContext,
				patrol_oder_effekt,
				0x1e,
				15.0f,
				50.0f,
				100.0f,
				150.0f,
				140.0f,
				35.0f,
				patrol_oder_effekt + 4,
				400,
				6,
				*(int*) color
			);
			d3_SpawnRockDebrisEffect(
				savedSceneContext,
				patrol_oder_effekt,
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
			d3_CreateExplosionEmitter(
				savedSceneContext,
				patrol_oder_effekt,
				(explosionScale * 40.0f),
				explosionScale * 140.0f,
				explosionScale * 100.0f,
				20.0f,
				60.0f,
				0x50
			);
		reschedule_effects:
			*(SABOTAGE_GAME_TIME*) (action_record + 0x52) = *(SABOTAGE_GAME_TIME*) &gm_GameTime;
			gm_AddTime((action_record + 0x52), 0, gm_RandomMod(2) & 0xffff, 0);
			action_record[0xc2] = action_record[0xc2] + 1;
			d3_SelectSceneContext(savedSceneContext, 1);
			return;
		}
	}
	case 6: {
		unsigned char* saboteur_entity;

		saboteur_entity = (unsigned char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action_record)->f_c4.s32);
		if (saboteur_entity == 0) {
			((HE_ACTION_RECORD*) action_record)->action_state = -1;
			return;
		}
		if (*(int*) (*(int*) (saboteur_entity + 0x184) + 0x128) != 0) {
			*(SABOTAGE_GAME_TIME*) (action_record + 0x52) = *(SABOTAGE_GAME_TIME*) &gm_GameTime;
			gm_AddTime((action_record + 0x52), 0, 4, 0);
			goto wait_for_saboteur;
		}
		((HE_ACTION_RECORD*) action_record)->action_state = -1;
		return;
	}
	case -2:
	case -1:
		if (((HE_ACTION_RECORD*) action_record)->f_c4.s32 != -1) {
			cm_RequestKillSpieler(((HE_ACTION_RECORD*) action_record)->f_c4.s32, 1);
		}
		he_FreeAction(action_record);
		return;
	default:
		return;
	}
wait_for_saboteur:
	((HE_ACTION_RECORD*) action_record)->action_state = 6;
	return;
}
unsigned char _dpad_6f2578[517488];
