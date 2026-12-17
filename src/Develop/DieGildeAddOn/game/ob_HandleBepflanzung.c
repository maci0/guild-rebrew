#include "Develop/Units/d3/d3_object_view_tl.h"

#include <string.h>
extern char* d3_CurrentFloor;
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
extern int d2_InfoPanelFormId;
extern int d2_CurrentWindowId;
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern short io_ActiveCursorX;
extern short io_ActiveCursorY;
extern char* d3_ActiveCamera;
extern int io_LeftButtonClicked;
extern int io_RightButtonReleased;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_CurrentElementId;
#include "game_player.h"
extern char gm_ActiveTownIndex;
extern char io_LastKeyScancode;

unsigned short* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2);
unsigned short* gm_NextEntityQueryMatch(void);
int d2_LoadForm(int a, int b, char* name);
void d2_SetFormVisibility(int a, int b);
void d2_SetForm(int a, int b);
int d2_AddElementToWindow(int a, int b, int c, int d);
void d2_AddToRadioGroup(int a, int b);
int d2_CreateRadioGroup(int a, ...);
int d3_PickFloorPoint(char* a, int b, int c, float d, float* out);
#if defined(REBREW_GOLD)
void d3_TransposeMatrix4x4(int* src, int* dst);
#else
/* The stock archive exports the public entry. The native dispatch body is c_D3DXMatrixTranspose. */
float* __stdcall D3DXMatrixTranspose(float* out, const float* in);
#endif
void d3_SetNodePosition(int h, float* p);
int plt_CheckZoneAvailability(int a, int b, int c, unsigned int d);
void d3_SetSubtreeColor(int a, int b, int c, int d);
int cm_SendChainRecordLookup(
	int entity_id,
	int grid_x,
	int grid_y,
	int plant_type_id,
	int lookup_mode,
	int action_serial
);
int cm_GetCommandStatus(int a);
int main_RunFrameLoop(void* handler_fn, int flags);
int cm_GetCommandResult(int a);
float eval_ObjektPreis2Credits(int, int);

void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, unsigned char slot_kind, int amount);
int init_SetPflanzenMap(int a, int b);
void d3_AnimateObjectTransform(int a, float* p, int b, int c, int d);
void d2_SelectRadioGroup(int a, int b);
int plt_FindPlantInfo(int a);
void d3_DestroyObject(int a);
int d3_LoadObjectFile(char* path, void* stream, char* parent);
void d3_VisitObjectAttachments(int a, int p);
void ReportClientMessage(char* a);
void d2_ClearRadioGroup(int a);
void d2_DestroyForm(int a);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x28];
	int value_038;
	int value_03c;
	char pad30[0x2ec - 0x30];
} D2_CONTROL_TL;
#endif
extern int d2_RadioGroupItems[1];
extern char gm_EntityIdField[];
extern char d3_GroupsPath[256];
/* ADDRESS: GOLDTL 0x005c5310 */
/* ADDRESS: GOLDDETL 0x005a7590 */
void ob_HandleBepflanzung(char* building)
{
	int can_plant_here;

	int preview_object;
	int plant_count_or_control_id;
	int v17;
	unsigned int texture_index_or_floor_pick;
	unsigned int plant_lookup_command_id;
	int selected_plant_index;
	int plant_radio_group_id;
	int plant_type_count;
	unsigned short* selected_plant_info;
	int texture_name_address_or_planting_fee;

	int previous_plant_index;
	unsigned int plant_grid_x;
	int radio_group_word_index;
	unsigned int plantable_texture_index;
	int plant_grid_y;
	int plant_bar_form_id;
	unsigned int plant_value_in_credits;
	unsigned short* query_item_or_plant_info;
	unsigned int building_plant_zone_table;

	unsigned int plant_type_ids[8];
	int plant_control_ids[8];
	float world[4];
	float pick[4];
	float matrix[16];
	float place[4];
	unsigned char color[4];

	char preview_object_path[256];
	char load_error_message[256];

	building_plant_zone_table = *(unsigned int*) (building + 0x71);
	previous_plant_index = -1;
	plant_radio_group_id = -1;
	v17 = 0;
	preview_object = 0;
	plant_count_or_control_id = 0;
	pick[0] = 0.0f;
	pick[1] = 0.0f;
	pick[2] = 0.0f;
	pick[3] = 0.0f;
	can_plant_here = 1;
	plant_grid_x = 0;
	plant_grid_y = 0;
	plantable_texture_index = 0;
	selected_plant_index = 0;
	selected_plant_info = 0;
	plant_type_count = 0;
	if (!d3_CurrentFloor) {
		return;
	}
	texture_index_or_floor_pick = 0;
	do {
		texture_name_address_or_planting_fee = v17 + 0x7e24 + (int) d3_CurrentFloor;
		if (strstr((char*) texture_name_address_or_planting_fee, "PFLANZBAR")) {
			plantable_texture_index = texture_index_or_floor_pick;
		}
		v17 += 0x40;
		texture_index_or_floor_pick += 1;
	} while (v17 < 0x200);
	v17 = (int) gm_QueryEntities(*(unsigned int*) (building + 0x5d), 1, 0, 0xff);
	if (!v17) {
		return;
	}
	query_item_or_plant_info = gm_QueryEntities(*(unsigned int*) ((char*) v17 + 0x14), 1, 4, 0x17);
	if (query_item_or_plant_info) {
		do {
			plant_type_ids[plant_count_or_control_id] = *query_item_or_plant_info;
			plant_count_or_control_id += 1;
			query_item_or_plant_info = gm_NextEntityQueryMatch();
		} while (query_item_or_plant_info);
		plant_type_count = plant_count_or_control_id;
	}
	plant_bar_form_id = d2_LoadForm(d2_ViewportWidth - 0x5f, 0x10a, "Misc\\PlantBar");
	if (plant_bar_form_id == -1) {
		return;
	}
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 0);
	}
	d2_SetForm(plant_bar_form_id, 1);
	v17 = 0;
	if (plant_count_or_control_id > 0) {
		do {
			plant_count_or_control_id =
				d2_AddElementToWindow(0x1a, v17 * 0x32, plant_type_ids[v17] + 0xdf, d2_CurrentWindowId);
			plant_control_ids[v17] = plant_count_or_control_id;
			if (plant_radio_group_id == -1) {
				plant_radio_group_id = d2_CreateRadioGroup(1, plant_count_or_control_id);
				*(unsigned int*) (&((D2_CONTROL_TL*) (d2_Controls))[plant_count_or_control_id].value_038) = 1;
				*(unsigned int*) (&((D2_CONTROL_TL*) (d2_Controls))[plant_count_or_control_id].value_03c) = 1;
			}
			else {
				d2_AddToRadioGroup(plant_radio_group_id, plant_count_or_control_id);
			}
			v17 += 1;
		} while (v17 < plant_type_count);
		plant_count_or_control_id = plant_type_count;
	}
	radio_group_word_index = plant_radio_group_id * 0x23;
	for (;;) {
		texture_index_or_floor_pick =
			d3_PickFloorPoint(d3_CurrentFloor, io_ActiveCursorX, io_ActiveCursorY, 30.0f, pick);
		if (texture_index_or_floor_pick != 0xffffffff && preview_object) {
			plant_grid_x = texture_index_or_floor_pick & 0xffff;
			plant_grid_y = (int) texture_index_or_floor_pick >> 0x10;
#if defined(REBREW_GOLD)
			d3_TransposeMatrix4x4((int*) (d3_ActiveCamera + 0x18c), (int*) matrix);
#else
			D3DXMatrixTranspose(matrix, (float*) (d3_ActiveCamera + 0x18c));
#endif
			world[0] = matrix[0] * pick[0] + (matrix[4] * pick[1] + matrix[8] * pick[2]);
			world[1] = matrix[9] * pick[2] + matrix[5] * pick[1] + matrix[1] * pick[0];
			world[2] = matrix[10] * pick[2] + matrix[6] * pick[1] + matrix[2] * pick[0];
			world[0] += *(float*) (d3_ActiveCamera + 0x4c);
			world[1] += *(float*) (d3_ActiveCamera + 0x50);
			world[2] += *(float*) (d3_ActiveCamera + 0x54);
			d3_SetNodePosition(preview_object, world);
			if (*(unsigned char*) (*(int*) d3_CurrentFloor * plant_grid_y + *(int*) (d3_CurrentFloor + 0x14) +
								   plant_grid_x) == plantable_texture_index &&
				plt_CheckZoneAvailability(
					building_plant_zone_table,
					plant_grid_x,
					plant_grid_y,
					(unsigned char) ((char*) selected_plant_info)[0x42]
				) != 0) {
				plant_count_or_control_id = plant_type_count;
				can_plant_here = 1;
				d3_SetSubtreeColor(preview_object, 0, 0, 0);
			}
			else {
				plant_count_or_control_id = plant_type_count;
				can_plant_here = 0;
				d3_SetSubtreeColor(preview_object, 0xc0, 0x40, 0x40);
			}
		}
		else {
			if (can_plant_here) {
				d3_SetSubtreeColor(preview_object, 0, 0, 0);
			}
			else {
				d3_SetSubtreeColor(preview_object, 0xc0, 0x40, 0x40);
			}
		}
		query_item_or_plant_info = selected_plant_info;
		if (io_LeftButtonClicked && texture_index_or_floor_pick != 0xffffffff && can_plant_here) {
			plant_lookup_command_id = cm_SendChainRecordLookup(
				*(unsigned int*) (building + 1),
				plant_grid_x,
				plant_grid_y,
				*selected_plant_info,
				0,
				0xffffffff
			);
			v17 = cm_GetCommandStatus(plant_lookup_command_id);
			while (!v17) {
				main_RunFrameLoop(0, 0x677c7);
				v17 = cm_GetCommandStatus(plant_lookup_command_id);
			}
			v17 = cm_GetCommandResult(plant_lookup_command_id);
			if (v17) {
				plant_value_in_credits = (int) eval_ObjektPreis2Credits(*query_item_or_plant_info, 100);
				texture_name_address_or_planting_fee = ((int) plant_value_in_credits * 0.5);
				if (texture_name_address_or_planting_fee <= 0x400) {
					texture_name_address_or_planting_fee = 0x400;
				}
				cm_RequestMoveCredits(
					0xffffffff,
					*(unsigned int*) (gm_LocalPlayerSlot * 0x21c + gm_EntityIdField),
					gm_ActiveTownIndex,
					texture_name_address_or_planting_fee
				);
				init_SetPflanzenMap(v17, 0);
				v17 = *(int*) ((char*) v17 + 0x14);
				if (v17) {
					place[0] = world[0];
					place[1] = world[1] - 60.0;
					place[2] = world[2];
					d3_SetNodePosition(v17, place);
					d3_AnimateObjectTransform(v17, world, v17 + 0x84, 0x32, 0x20);
				}
			}
		}
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonClicked) {
			v17 = 0;
			if (plant_count_or_control_id > 0) {
				do {
					if (d2_CurrentElementId == plant_control_ids[v17]) {
						selected_plant_index = *(int*) (radio_group_word_index * 4 + (char*) d2_RadioGroupItems);
						break;
					}
					v17 += 1;
				} while (v17 < plant_count_or_control_id);
			}
		}
		if (io_LastKeyScancode == 'N') {
			selected_plant_index += 1;
			if (selected_plant_index > plant_count_or_control_id - 1) {
				selected_plant_index = 0;
			}
			d2_SelectRadioGroup(plant_radio_group_id, selected_plant_index);
		}
		else if (io_LastKeyScancode == 'J') {
			selected_plant_index -= 1;
			if (selected_plant_index < 0) {
				selected_plant_index = plant_count_or_control_id - 1;
			}
			d2_SelectRadioGroup(plant_radio_group_id, selected_plant_index);
		}
		selected_plant_index = *(int*) (radio_group_word_index * 4 + (char*) d2_RadioGroupItems);
		if (selected_plant_index != previous_plant_index) {
			query_item_or_plant_info = (unsigned short*) plt_FindPlantInfo(plant_type_ids[selected_plant_index]);
			selected_plant_info = query_item_or_plant_info;
			if (preview_object) {
				d3_DestroyObject(preview_object);
			}
			sprintf(preview_object_path, "%svegetation/*pfl_%s_04.ogr", d3_GroupsPath, &query_item_or_plant_info[1]);
			preview_object = ((int (*)(char* a, int b, int c)) d3_LoadObjectFile)(preview_object_path, 0, 0);
			if (!preview_object) {
				sprintf(
					load_error_message,
					"ob_HandleBepflanzung(): Could not load 3D-Objekt-roup '%s'...",
					preview_object_path
				);
				ReportClientMessage(load_error_message);
				d2_DialogCloseRequested = 1;
			}
			else {
				memset(color, 0, 4);
				color[2] = 1;
				color[0] = 0xdc;
				((D3_OBJECT_VIEW_TL*) preview_object)->zusatz_flag.u8 =
					((D3_OBJECT_VIEW_TL*) preview_object)->zusatz_flag.u8 & 0x7f;
				d3_VisitObjectAttachments(preview_object, (int) color);
				((D3_OBJECT_VIEW_TL*) preview_object)->zusatz_flag.u8 =
					((D3_OBJECT_VIEW_TL*) preview_object)->zusatz_flag.u8 | 0x80;
			}
			previous_plant_index = selected_plant_index;
		}
		if (!main_RunFrameLoop((void*) ob_HandleBepflanzung, 0x677cf)) {
			if (preview_object) {
				d3_DestroyObject(preview_object);
			}
			d2_ClearRadioGroup(plant_radio_group_id);
			if (d2_InfoPanelFormId != -1) {
				d2_SetFormVisibility(d2_InfoPanelFormId, 1);
			}
			d2_DestroyForm(plant_bar_form_id);
			return;
		}
	}
}
