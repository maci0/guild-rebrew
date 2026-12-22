#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d3/d3_object.h"
extern char str_he_TransportStadtStadt_character_action_not_atta[90];
#define VISITED_BUILDING_ADDRESS ((int) &d2_VisitedBuilding)
#define SELECTED_BUILDING_ADDRESS ((int) &sv_SelectedBuilding)
#if defined(REBREW_GOLD)
extern char* txt_TextEntries[]; /* game_data.h declares it for the other editions */
int d2_RunTradeTransportPanel(void);
#define TRADE_FRAME_HANDLER_ADDRESS ((int) d2_RunTradeTransportPanel)
#else
int d2_RunTradeInventoryPanel(int, int);
#define TRADE_FRAME_HANDLER_ADDRESS ((int) d2_RunTradeInventoryPanel)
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
/* ADDRESS: GOLD 0x00555db0 */
/* ADDRESS: GOLDDETL 0x00544190 */
/* ADDRESS: GOLDDE 0x00555b60 */
void he_TransportStadtStadt(char* transportEvent)
{
	BUILDING_RECORD* transit_building;
	char* source_building;
	BUILDING_RECORD* destination_building;
	char* transporter;
	char* scene_object;
	char* dummy;
	int saved_context_index;
	int arrival_position;
	int path_cell_x;
	int path_cell_y;
	struct {
		int scene_object;
		float destination[4];
		float height;
		float secondary[4];
	} loc;
	char arrival_message[1024];
	char diagnostic_message[1024];
	unsigned short selected_building_type;

	transit_building = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x44);
	gm_StartFilteredEntitySearch(1, 0, 0x45);
	source_building = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_b0);
	destination_building =
		(BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_b4.s32);
	if (((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 == *(int*) (source_building + 1) && !transportEvent[0xd0]) {
		saved_context_index = d3_CurrentContextIndex;
		d3_SelectSceneContext(0, 1);
		dummy = he_PickRandomTransporterDummy(destination_building->scene_object.p);
		if (dummy) {
			d3_TransformPoint(dummy, dummy + 0x4c, loc.destination);
		}
		else {
			d3_TransformPoint(
				destination_building->scene_object.p,
				destination_building->scene_object.p + 0x4c,
				loc.destination
			);
		}
		if (gm_IsWarehouse((unsigned char*) source_building)) {
			transporter = gm_QueryEntities(
				transit_building->object_list_head.s32,
				1,
				1,
				((HE_ACTION_RECORD*) transportEvent)->f_ac.s32
			);
		}
		else {
			transporter = gm_QueryEntities(
				*(int*) (source_building + 0x5d),
				1,
				1,
				((HE_ACTION_RECORD*) transportEvent)->f_ac.s32
			);
		}
		if (!transporter) {
			transporter = gm_FindRecordById(((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
		}
		if (transporter) {
			loc.scene_object = *(int*) (transporter + 0x3b);
			he_ApplyTransportSpeedModifiers(transportEvent, transporter);
			scene_object = d3sm_GetObjectSuperMap((char*) loc.scene_object);
			transportEvent[0xd0] = 1;
			d3sm_3D2SuperMap(scene_object, loc.destination, &path_cell_x, &path_cell_y, &loc.height);
			((HE_ACTION_RECORD*) transportEvent)->f_d8 = *(int*) &loc.destination[0];
			((HE_ACTION_RECORD*) transportEvent)->f_dc.s32 = *(int*) &loc.destination[1];
			((HE_ACTION_RECORD*) transportEvent)->f_e0 = *(int*) &loc.destination[2];
			if (!gm_IsWarehouse((unsigned char*) source_building)) {
				if (*(int*) (source_building + 0x61)) {
					dummy = he_PickRandomTransporterDummy(*(char**) (source_building + 0x61));
					if (dummy) {
						d3_TransformPoint(dummy, dummy + 0x4c, loc.secondary);
					}
					else {
						dummy = destination_building->scene_object.p;
						*(int*) &loc.secondary[0] = *(int*) (dummy + 0x4c);
						*(int*) &loc.secondary[1] = *(int*) (dummy + 0x50);
						*(int*) &loc.secondary[2] = *(int*) (dummy + 0x54);
					}
				}
				cm_SendCreateAction0x38(*(int*) (transporter + 2), 1);
			}
			cm_RequestWalkOnPath(*(int*) (transporter + 2), path_cell_x, path_cell_y, 0);
			if (!gm_IsWarehouse((unsigned char*) source_building)) {
				((HE_ACTION_RECORD*) transportEvent)->f_ec = cm_RequestMoveObjekt(
					transit_building->entity_id.s32,
					((HE_ACTION_RECORD*) transportEvent)->f_b0,
					((HE_ACTION_RECORD*) transportEvent)->f_ac.s32
				);
			}
		}
		else {
			gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
		}
		d3_SelectSceneContext(saved_context_index, 1);
		((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 = transit_building->entity_id.s32;
		return;
	}
	if (((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 != transit_building->entity_id.s32) {
		return;
	}
	transporter =
		gm_QueryEntities(transit_building->object_list_head.s32, 1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
	if (!transporter) {
		transporter = gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
	}
	if (transporter) {
		scene_object = *(char**) (transporter + 0x3b);
		he_ApplyTransportSpeedModifiers(transportEvent, transporter);
		dummy = *(char**) (scene_object + 0x128);
		if (dummy && dummy[9] == '-') {
			((HE_ACTION_RECORD*) transportEvent)->f_d8 = *(int*) (dummy + 0x134);
			((HE_ACTION_RECORD*) transportEvent)->f_dc.s32 = *(int*) (dummy + 0x138);
			((HE_ACTION_RECORD*) transportEvent)->f_e0 = *(int*) (dummy + 0x13c);
		}
		if (*(int*) (scene_object + 0x128)) {
			return;
		}
		arrival_position = (int) (transportEvent + 0xd8);
		if (!CompareVector3WithinTolerance(
				(float*) (*(int*) (scene_object + 0x34) + 0x4c),
				(float*) arrival_position,
				300.0f
			) &&
			((HE_ACTION_RECORD*) transportEvent)->f_d4 <= 6) {
			return;
		}
		cm_RequestChangeBits(*(int*) (transporter + 2), 0x13, 1, 0, 0x40);
		if (!gm_IsWarehouse((unsigned char*) destination_building)) {
			cm_SendCreateAction0x38(*(int*) (transporter + 2), 0);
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
			!(*(unsigned char*) (transporter + 0x20) & 1) && !transportEvent[0xf2]) {
			dummy = gm_FindBuildingPrimarySlot((unsigned char*) destination_building);
			if (dummy) {
				he_MessageBoxQuickjump(
					((int*) &gm_EntityIdField)[((HE_ACTION_RECORD*) transportEvent)->house * 0x87],
					*(int*) (transporter + 2),
					arrival_message,
					0,
					0x608,
					destination_building->entity_id.s32,
					*(int*) (dummy + 2),
					0,
					0
				);
			}
			else {
				he_MessageBoxQuickjump(
					((int*) &gm_EntityIdField)[((HE_ACTION_RECORD*) transportEvent)->house * 0x87],
					*(int*) (transporter + 2),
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
		if (!*(int*) (scene_object + 0x128) && ((HE_ACTION_RECORD*) transportEvent)->f_d4 > 6 &&
			!CompareVector3WithinTolerance(
				(float*) (*(int*) (scene_object + 0x34) + 0x4c),
				(float*) arrival_position,
				100.0f
			)) {
			sprintf(
				diagnostic_message,
				str_he_TransportStadtStadt_character_action_not_atta,
				txt_TextEntries[1166 + destination_building->type.u8 * 14]
			);
		}
	}
	else {
#ifdef NOASM
		{
			__declspec(dllimport) void __stdcall DebugBreak(void);

			DebugBreak();
		}
#else
		/* Debugger breakpoint when no transporter is found; no registers used. Asm
		 * because MSVC 6 has no breakpoint intrinsic. */
		/* clang-format off */
		__asm {
			int 3 ; breakpoint trap
		}
		/* clang-format on */
#endif
		gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
	}
}
