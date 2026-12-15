#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d3/d3_object.h"
extern char str_he_TransportStadtStadt_character_action_not_atta[90];
extern int main_FrameHandlerStack[];
#define TRANSPORT_ADDR_7746C4 ((int) &d2_VisitedBuilding)
#define TRANSPORT_ADDR_7746CC ((int) &sv_SelectedBuilding)
#if defined(REBREW_GOLD)
int d2_RunTradeTransportPanel(void);
#define TRANSPORT_ADDR_5BA910 ((int) d2_RunTradeTransportPanel)
#define TRANSPORT_ADDR_14A6558 0x143b3f8
#else
int d2_RunTradeInventoryPanel(int, int);
#define TRANSPORT_ADDR_5BA910 ((int) d2_RunTradeInventoryPanel)
#define TRANSPORT_ADDR_14A6558 0x14a6558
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
/* ADDRESS: GOLDDE 0x00544190 */
void he_TransportStadtStadt(char* transportEvent)
{
	BUILDING_RECORD* transit_building;
	char* v4;
	BUILDING_RECORD* destination_building;
	char* v6;
	char* v8;
	int v7;
	int v10;
	int transport_scene_object;
	int saved_context_index;
	int path_cell_x;
	int path_cell_y;
	float map_height;
	float secondary_world_position[3];
	float destination_world_position[3];
	char arrival_message[1024];
	char diagnostic_message[1032];
	unsigned short v1;

	transit_building = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x44);
	gm_StartFilteredEntitySearch(1, 0, 0x45);
	v4 = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_b0);
	destination_building =
		(BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_b4.s32);
	if (((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 == *(int*) (v4 + 1) && !transportEvent[0xd0]) {
		saved_context_index = d3_CurrentContextIndex;
		d3_SelectSceneContext(0, 1);
		v6 = he_PickRandomTransporterDummy(destination_building->scene_object.p);
		v6 = v6 ? v6 : destination_building->scene_object.p;
		d3_TransformPoint(v6, v6 + 0x4c, destination_world_position);
		if (gm_IsWarehouse((unsigned char*) v4)) {
			v6 = gm_QueryEntities(
				transit_building->object_list_head.s32,
				1,
				1,
				((HE_ACTION_RECORD*) transportEvent)->f_ac.s32
			);
		}
		else {
			v6 = gm_QueryEntities(*(int*) (v4 + 0x5d), 1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
		}
		if (!v6) {
			v6 = gm_FindRecordById(((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
		}
		if (!v6) {
			goto L_query_fallback;
		}
		{
			transport_scene_object = *(int*) (v6 + 0x3b);
			he_ApplyTransportSpeedModifiers(transportEvent, v6);
			v7 = (int) d3sm_GetObjectSuperMap((char*) transport_scene_object);
			transportEvent[0xd0] = 1;
			d3sm_3D2SuperMap((char*) v7, destination_world_position, &path_cell_x, &path_cell_y, &map_height);
			((HE_ACTION_RECORD*) transportEvent)->f_d8 = *(int*) &destination_world_position[0];
			((HE_ACTION_RECORD*) transportEvent)->f_dc.s32 = *(int*) &destination_world_position[1];
			((HE_ACTION_RECORD*) transportEvent)->f_e0 = *(int*) &destination_world_position[2];
			if (!gm_IsWarehouse((unsigned char*) v4)) {
				if (*(int*) (v4 + 0x61)) {
					v8 = he_PickRandomTransporterDummy(*(char**) (v4 + 0x61));
					if (v8) {
						d3_TransformPoint(v8, v8 + 0x4c, secondary_world_position);
					}
					else {
						v8 = destination_building->scene_object.p;
						*(int*) &secondary_world_position[0] = *(int*) (v8 + 0x4c);
						*(int*) &secondary_world_position[1] = *(int*) (v8 + 0x50);
						*(int*) &secondary_world_position[2] = *(int*) (v8 + 0x54);
					}
				}
				cm_SendCreateAction0x38(*(int*) (v6 + 2), 1);
			}
			cm_RequestWalkOnPath(*(int*) (v6 + 2), path_cell_x, path_cell_y, 0);
			if (!gm_IsWarehouse((unsigned char*) v4)) {
				((HE_ACTION_RECORD*) transportEvent)->f_ec = cm_RequestMoveObjekt(
					transit_building->entity_id.s32,
					((HE_ACTION_RECORD*) transportEvent)->f_b0,
					((HE_ACTION_RECORD*) transportEvent)->f_ac.s32
				);
			}
		}
	L_query_fallback:
		if (!v6) {
			gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
		}
		d3_SelectSceneContext(saved_context_index, 1);
		((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 = transit_building->entity_id.s32;
		return;
	}
	if (((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 != transit_building->entity_id.s32) {
		return;
	}
	v4 = gm_QueryEntities(transit_building->object_list_head.s32, 1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
	if (!v4) {
		v4 = gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
	}
	if (v4) {
		v6 = *(char**) (v4 + 0x3b);
		he_ApplyTransportSpeedModifiers(transportEvent, v4);
		v8 = *(char**) (v6 + 0x128);
		if (v8 && v8[9] == '-') {
			((HE_ACTION_RECORD*) transportEvent)->f_d8 = *(int*) (v8 + 0x134);
			((HE_ACTION_RECORD*) transportEvent)->f_dc.s32 = *(int*) (v8 + 0x138);
			((HE_ACTION_RECORD*) transportEvent)->f_e0 = *(int*) (v8 + 0x13c);
		}
		if (*(int*) (v6 + 0x128)) {
			return;
		}
		v7 = (int) (transportEvent + 0xd8);
		if (!CompareVector3WithinTolerance((float*) (*(int*) (v6 + 0x34) + 0x4c), (float*) v7, 300.0f) &&
			((HE_ACTION_RECORD*) transportEvent)->f_d4 <= 6) {
			return;
		}
		cm_RequestChangeBits(*(int*) (v4 + 2), 0x13, 1, 0, 0x40);
		if (!gm_IsWarehouse((unsigned char*) destination_building)) {
			cm_SendCreateAction0x38(*(int*) (v4 + 2), 0);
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
		if ((main_FrameHandlerStack[main_FrameLoopDepth * 2] != TRANSPORT_ADDR_5BA910 ||
			 (*(int*) TRANSPORT_ADDR_7746C4 != (int) destination_building &&
			  (!gm_IsWarehouse((unsigned char*) destination_building) || !*(int*) TRANSPORT_ADDR_7746CC ||
			   (*(int*) TRANSPORT_ADDR_7746C4 != (int) destination_building &&
				(!gm_IsWarehouse((unsigned char*) destination_building) ||
				 ((v1 = *(unsigned short*) *(int*) TRANSPORT_ADDR_7746CC,
				   (v1 < 0x92 || v1 > 0x97) && v1 != 0x2db))))))) &&
			!(*(unsigned char*) (v4 + 0x20) & 1) && !transportEvent[0xf2]) {
			v8 = gm_FindBuildingPrimarySlot((unsigned char*) destination_building);
			if (v8) {
				he_MessageBoxQuickjump(
					((int*) &gm_EntityIdField)[((HE_ACTION_RECORD*) transportEvent)->house * 0x87],
					*(int*) (v4 + 2),
					arrival_message,
					0,
					0x608,
					destination_building->entity_id.s32,
					*(int*) (v8 + 2),
					0,
					0
				);
			}
			else {
				he_MessageBoxQuickjump(
					((int*) &gm_EntityIdField)[((HE_ACTION_RECORD*) transportEvent)->house * 0x87],
					*(int*) (v4 + 2),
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
		if (!*(int*) (v6 + 0x128) && ((HE_ACTION_RECORD*) transportEvent)->f_d4 > 6 &&
			!CompareVector3WithinTolerance((float*) (*(int*) (v6 + 0x34) + 0x4c), (float*) v7, 100.0f)) {
			sprintf(
				diagnostic_message,
				str_he_TransportStadtStadt_character_action_not_atta,
				*(int*) (TRANSPORT_ADDR_14A6558 + destination_building->type.u8 * 0x38)
			);
		}
	}
	else {
		;
		gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
	}
}
