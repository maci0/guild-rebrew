#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d3/d3_object.h"
extern char str_he_TransportStadtStadt_character_action_not_atta[90];
extern int main_FrameHandlerStack[];
#define VISITED_BUILDING_ADDRESS ((int) &d2_VisitedBuilding)
#define SELECTED_BUILDING_ADDRESS ((int) &sv_SelectedBuilding)
#if defined(REBREW_GOLD)
int d2_RunTradeTransportPanel(void);
#define TRADE_FRAME_HANDLER_ADDRESS ((int) d2_RunTradeTransportPanel)
#define BUILDING_SCENE_NAME_TABLE_ADDRESS 0x143b3f8
#else
int d2_RunTradeInventoryPanel(int, int);
#define TRADE_FRAME_HANDLER_ADDRESS ((int) d2_RunTradeInventoryPanel)
#define BUILDING_SCENE_NAME_TABLE_ADDRESS 0x14a6558
#endif

#include <stdio.h>

extern unsigned short* gm_StartFilteredEntitySearch(int, ...);
extern void* gm_FindRecordById(int);
extern int gm_IsWarehouse(unsigned char*);
extern void* gm_QueryEntities(int, int, ...);
extern char* d3sm_GetObjectSuperMap(char*);
extern char d3sm_3D2SuperMap(char*, float*, int*, int*, float*);
extern void d3_SelectSceneContext(int, int);
extern void d3_TransformPoint(char*, char*, float*);
extern void cm_SendCreateAction0x38(int, int);
extern void cm_RequestWalkOnPath(int, int, int, int);
extern int cm_RequestMoveObjekt(int, int, int);
extern void cm_RequestChangeBits(int, int, int, int, int);
extern int cm_SendSetHE(int, char*);
extern char* gm_FindBuildingPrimarySlot(unsigned char*);
extern void io_FormatTextBuffer(char*, int, ...);
extern void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, int);

/* ADDRESS: GOLDTL 0x0055df80 */
/* ADDRESS: GOLDDETL 0x00544190 */
void he_TransportStadtStadt(char* transportEvent)
{
	BUILDING_RECORD* transit_building;
	char* source_building_or_transporter;
	BUILDING_RECORD* destination_building;
	char* dummy_or_transporter_or_scene_object;
	char* source_dummy_or_scene_action_or_jump_slot;
	int supermap_or_arrival_position;
	int transport_scene_object;
	int saved_context_index;
	int path_cell_x;
	int path_cell_y;
	float map_height;
	float secondary_world_position[3];
	float destination_world_position[3];
	char arrival_message[1024];
	char diagnostic_message[1032];
	unsigned short selected_building_type;

	transit_building = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x44);
	gm_StartFilteredEntitySearch(1, 0, 0x45);
	source_building_or_transporter =
		(char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_b0);
	destination_building =
		(BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_b4.s32);
	if (((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 == *(int*) (source_building_or_transporter + 1) &&
		!transportEvent[0xd0]) {
		saved_context_index = d3_CurrentContextIndex;
		d3_SelectSceneContext(0, 1);
		dummy_or_transporter_or_scene_object = he_PickRandomTransporterDummy(destination_building->scene_object.p);
		dummy_or_transporter_or_scene_object = dummy_or_transporter_or_scene_object
												   ? dummy_or_transporter_or_scene_object
												   : destination_building->scene_object.p;
		d3_TransformPoint(
			dummy_or_transporter_or_scene_object,
			dummy_or_transporter_or_scene_object + 0x4c,
			destination_world_position
		);
		if (gm_IsWarehouse((unsigned char*) source_building_or_transporter)) {
			dummy_or_transporter_or_scene_object = gm_QueryEntities(
				transit_building->object_list_head.s32,
				1,
				1,
				((HE_ACTION_RECORD*) transportEvent)->f_ac.s32
			);
		}
		else {
			dummy_or_transporter_or_scene_object = gm_QueryEntities(
				*(int*) (source_building_or_transporter + 0x5d),
				1,
				1,
				((HE_ACTION_RECORD*) transportEvent)->f_ac.s32
			);
		}
		if (!dummy_or_transporter_or_scene_object) {
			dummy_or_transporter_or_scene_object = gm_FindRecordById(((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
		}
		if (!dummy_or_transporter_or_scene_object) {
			goto L_query_fallback;
		}
		{
			transport_scene_object = *(int*) (dummy_or_transporter_or_scene_object + 0x3b);
			he_ApplyTransportSpeedModifiers(transportEvent, dummy_or_transporter_or_scene_object);
			supermap_or_arrival_position = (int) d3sm_GetObjectSuperMap((char*) transport_scene_object);
			transportEvent[0xd0] = 1;
			d3sm_3D2SuperMap(
				(char*) supermap_or_arrival_position,
				destination_world_position,
				&path_cell_x,
				&path_cell_y,
				&map_height
			);
			((HE_ACTION_RECORD*) transportEvent)->f_d8 = *(int*) &destination_world_position[0];
			((HE_ACTION_RECORD*) transportEvent)->f_dc.s32 = *(int*) &destination_world_position[1];
			((HE_ACTION_RECORD*) transportEvent)->f_e0 = *(int*) &destination_world_position[2];
			if (!gm_IsWarehouse((unsigned char*) source_building_or_transporter)) {
				if (*(int*) (source_building_or_transporter + 0x61)) {
					source_dummy_or_scene_action_or_jump_slot =
						he_PickRandomTransporterDummy(*(char**) (source_building_or_transporter + 0x61));
					if (source_dummy_or_scene_action_or_jump_slot) {
						d3_TransformPoint(
							source_dummy_or_scene_action_or_jump_slot,
							source_dummy_or_scene_action_or_jump_slot + 0x4c,
							secondary_world_position
						);
					}
					else {
						source_dummy_or_scene_action_or_jump_slot = destination_building->scene_object.p;
						*(int*) &secondary_world_position[0] =
							*(int*) (source_dummy_or_scene_action_or_jump_slot + 0x4c);
						*(int*) &secondary_world_position[1] =
							*(int*) (source_dummy_or_scene_action_or_jump_slot + 0x50);
						*(int*) &secondary_world_position[2] =
							*(int*) (source_dummy_or_scene_action_or_jump_slot + 0x54);
					}
				}
				cm_SendCreateAction0x38(*(int*) (dummy_or_transporter_or_scene_object + 2), 1);
			}
			cm_RequestWalkOnPath(*(int*) (dummy_or_transporter_or_scene_object + 2), path_cell_x, path_cell_y, 0);
			if (!gm_IsWarehouse((unsigned char*) source_building_or_transporter)) {
				((HE_ACTION_RECORD*) transportEvent)->f_ec = cm_RequestMoveObjekt(
					transit_building->entity_id.s32,
					((HE_ACTION_RECORD*) transportEvent)->f_b0,
					((HE_ACTION_RECORD*) transportEvent)->f_ac.s32
				);
			}
		}
	L_query_fallback:
		if (!dummy_or_transporter_or_scene_object) {
			gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
		}
		d3_SelectSceneContext(saved_context_index, 1);
		((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 = transit_building->entity_id.s32;
		return;
	}
	if (((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 != transit_building->entity_id.s32) {
		return;
	}
	source_building_or_transporter =
		gm_QueryEntities(transit_building->object_list_head.s32, 1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
	if (!source_building_or_transporter) {
		source_building_or_transporter = gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
	}
	if (source_building_or_transporter) {
		dummy_or_transporter_or_scene_object = *(char**) (source_building_or_transporter + 0x3b);
		he_ApplyTransportSpeedModifiers(transportEvent, source_building_or_transporter);
		source_dummy_or_scene_action_or_jump_slot = *(char**) (dummy_or_transporter_or_scene_object + 0x128);
		if (source_dummy_or_scene_action_or_jump_slot && source_dummy_or_scene_action_or_jump_slot[9] == '-') {
			((HE_ACTION_RECORD*) transportEvent)->f_d8 = *(int*) (source_dummy_or_scene_action_or_jump_slot + 0x134);
			((HE_ACTION_RECORD*) transportEvent)->f_dc.s32 =
				*(int*) (source_dummy_or_scene_action_or_jump_slot + 0x138);
			((HE_ACTION_RECORD*) transportEvent)->f_e0 = *(int*) (source_dummy_or_scene_action_or_jump_slot + 0x13c);
		}
		if (*(int*) (dummy_or_transporter_or_scene_object + 0x128)) {
			return;
		}
		supermap_or_arrival_position = (int) (transportEvent + 0xd8);
		if (!CompareVector3WithinTolerance(
				(float*) (*(int*) (dummy_or_transporter_or_scene_object + 0x34) + 0x4c),
				(float*) supermap_or_arrival_position,
				300.0f
			) &&
			((HE_ACTION_RECORD*) transportEvent)->f_d4 <= 6) {
			return;
		}
		cm_RequestChangeBits(*(int*) (source_building_or_transporter + 2), 0x13, 1, 0, 0x40);
		if (!gm_IsWarehouse((unsigned char*) destination_building)) {
			cm_SendCreateAction0x38(*(int*) (source_building_or_transporter + 2), 0);
			((HE_ACTION_RECORD*) transportEvent)->f_ec = cm_RequestMoveObjekt(
				destination_building->entity_id.s32,
				transit_building->entity_id.s32,
				((HE_ACTION_RECORD*) transportEvent)->f_ac.s32
			);
		}
		if (gm_IsWarehouse((unsigned char*) destination_building)) {
			io_FormatTextBuffer(arrival_message, 0x1c43);
		}
		else {
			io_FormatTextBuffer(arrival_message, 0x1c44, destination_building);
		}
		if ((main_FrameHandlerStack[main_FrameLoopDepth * 2] != TRADE_FRAME_HANDLER_ADDRESS ||
			 (*(int*) VISITED_BUILDING_ADDRESS != (int) destination_building &&
			  (!gm_IsWarehouse((unsigned char*) destination_building) || !*(int*) SELECTED_BUILDING_ADDRESS ||
			   (*(int*) VISITED_BUILDING_ADDRESS != (int) destination_building &&
				(!gm_IsWarehouse((unsigned char*) destination_building) ||
				 ((selected_building_type = *(unsigned short*) *(int*) SELECTED_BUILDING_ADDRESS,
				   (selected_building_type < 0x92 || selected_building_type > 0x97) &&
					   selected_building_type != 0x2db))))))) &&
			!(*(unsigned char*) (source_building_or_transporter + 0x20) & 1) && !transportEvent[0xf2]) {
			source_dummy_or_scene_action_or_jump_slot =
				gm_FindBuildingPrimarySlot((unsigned char*) destination_building);
			if (source_dummy_or_scene_action_or_jump_slot) {
				he_MessageBoxQuickjump(
					((int*) &gm_EntityIdField)[((HE_ACTION_RECORD*) transportEvent)->house * 0x87],
					*(int*) (source_building_or_transporter + 2),
					arrival_message,
					0,
					0x608,
					destination_building->entity_id.s32,
					*(int*) (source_dummy_or_scene_action_or_jump_slot + 2),
					0,
					0
				);
			}
			else {
				he_MessageBoxQuickjump(
					((int*) &gm_EntityIdField)[((HE_ACTION_RECORD*) transportEvent)->house * 0x87],
					*(int*) (source_building_or_transporter + 2),
					arrival_message,
					0,
					0x608,
					destination_building->entity_id.s32,
					-1,
					0,
					0
				);
			}
		}
		((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 = ((HE_ACTION_RECORD*) transportEvent)->f_b4.s32;
		((HE_ACTION_RECORD*) transportEvent)->pending_command_id = cm_SendSetHE(3, transportEvent);
		if (!*(int*) (dummy_or_transporter_or_scene_object + 0x128) && ((HE_ACTION_RECORD*) transportEvent)->f_d4 > 6 &&
			!CompareVector3WithinTolerance(
				(float*) (*(int*) (dummy_or_transporter_or_scene_object + 0x34) + 0x4c),
				(float*) supermap_or_arrival_position,
				100.0f
			)) {
			sprintf(
				diagnostic_message,
				str_he_TransportStadtStadt_character_action_not_atta,
				*(int*) (BUILDING_SCENE_NAME_TABLE_ADDRESS + destination_building->type.u8 * 0x38)
			);
		}
	}
	else {
		;
		gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
	}
}
