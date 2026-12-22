/* Reconstructed from native disassembly; frame slots follow the decompiler map. */
#include "Develop/DieGildeAddOn/game/ch_action.h"

#include <math.h>
extern char ch_WalkPathCells[];
extern float ch_WalkPathWorldOffset[3];
extern char str_ch_GetNewPath[14];
extern char d3_Universes[];
extern void* ch_PathGridMap;
extern int d3_ActiveScene;
extern char* d3_CurrentFloor;
extern float flt_50_0;
extern float flt_0_5;
extern const float flt_1_0;
extern float flt_1;
int d3sm_GetObjectSuperMap();
int ch_RestoreGridRegion();
int ch_MarkGridDiamond();
int ch_DownsamplePath();
int ch_CopyMapBounds();
int ch_CollectCharacterOccupiedCells();
int d3_GetContextIndex();
int FindPath();
int d3_GridPointToWorld();
char d3sm_3D2SuperMap();

#if defined(REBREW_GOLD)
/* Native Gold uses scene stride992 and its own grid/path-buffer views. */
#include "Develop/Units/m_alloc/m_alloc.h"
int d3_GetSceneContextIndex(char*);
char d3_SampleHeightmap(float*, float*, int*, int*, float*);
#define d3_GetContextIndex(object) d3_GetSceneContextIndex((char*) (object))
#define d3sm_3D2SuperMap(map, pos, x, y, height)                                                                       \
	d3_SampleHeightmap((float*) (map), (float*) (pos), (int*) (x), (int*) (y), (float*) (height))
#define m_alloc(size, tag) ((unsigned int) m_alloc(size, tag))
#define m_FreeTracked(ptr) m_FreeTracked((void*) (ptr))
#define flt_1_0 flt_1
#define CH_PATH_CONTEXT_STRIDE 0x3e0
#define CH_PATH_RESULT 0x14696e0
#define CH_PATH_STORAGE 0x14686e0
#define CH_PATH_OFFSET_X ((int) ch_WalkPathWorldOffset)
#define CH_PATH_OFFSET_Y ((int) ch_WalkPathWorldOffset + 0x4)
#define CH_PATH_OFFSET_Z ((int) ch_WalkPathWorldOffset + 0x8)
#elif defined(REBREW_GOLDDETL)
#define CH_PATH_CONTEXT_STRIDE 0x3dc
#define CH_PATH_RESULT 0x01475b20
#define CH_PATH_STORAGE 0x01474b20
#define CH_PATH_OFFSET_X ((int) ch_WalkPathWorldOffset)
#define CH_PATH_OFFSET_Y ((int) ch_WalkPathWorldOffset + 0x4)
#define CH_PATH_OFFSET_Z ((int) ch_WalkPathWorldOffset + 0x8)
#else
#define CH_PATH_CONTEXT_STRIDE 0x3dc
#define CH_PATH_RESULT 0x014d0c20
#define CH_PATH_STORAGE ((int) ch_WalkPathCells)
#define CH_PATH_OFFSET_X ((int) ch_WalkPathWorldOffset)
#define CH_PATH_OFFSET_Y ((int) ch_WalkPathWorldOffset + 0x4)
#define CH_PATH_OFFSET_Z ((int) ch_WalkPathWorldOffset + 0x8)
#endif

/* ADDRESS: GOLDTL 0x00408540 */
/* ADDRESS: GOLDDETL 0x004076e0 */
/* ADDRESS: GOLDDE 0x004079b0 */
int ch_ReplanBlockedPath(int character, int blocker_count, int* blockers)
{
	float* path_end_position;
	int index_or_path_work;
	unsigned int* occupied_cell_or_blocker_cursor;
	char* path_tail_write_cursor;
	unsigned int blocker_flags_or_supermap;
	unsigned int path_grid_x_or_destination_y;
	int* path_grid_y_or_walkable_x;
	unsigned int linked_grid_y_or_path_count;
	unsigned int linked_grid_x;
	unsigned int character_grid_y;
	unsigned int character_grid_x;
	int cell_blocker_or_splice_index;
	unsigned int occupied_cells[95];
	char sampled_height_bytes[4];
	int* sampled_grid_x;
	unsigned int sampled_grid_y;
	int* blocker_cursor_or_destination_x;
	char preserved_path_tail[2048];
	unsigned int blocker_index_or_walkable_y;
	int character_radius_or_path_count;
	int action_map_or_blocker_cursor;
	unsigned int* blocker_cache_words;

	float distance_work;
	float delta_y;
	float delta_z;
	unsigned int grid_value_or_path_address;
	unsigned int scene_supermap;
	int grid_search_radius;
	int scene_context_index;
	char coordinate_found;
	short path_search_status;
	int context_action_or_path_work;
	unsigned char* blocker_flag_cursor;
	unsigned int grid_or_blocker_value;
	unsigned char* path_point_cursor;
	character_radius_or_path_count = character;
	blocker_flags_or_supermap = 0;
	action_map_or_blocker_cursor = *(int*) (character + 0x128);
	context_action_or_path_work = d3_GetContextIndex(*(unsigned int*) (character + 0x88));
	scene_context_index = context_action_or_path_work;
	if (*(char*) (action_map_or_blocker_cursor + 9) != '-') {
		return -1;
	}
	scene_supermap = d3sm_GetObjectSuperMap(character_radius_or_path_count);
	ch_CopyMapBounds(((int) ch_PathGridMap), scene_supermap);
	grid_search_radius = (0.5 + (flt_50_0 / *(float*) (scene_supermap + 0x10)));
	if (grid_search_radius > 10) {
		grid_search_radius = 10;
	}
	index_or_path_work = *(int*) (action_map_or_blocker_cursor + 0xf8);
	/* NOLINTNEXTLINE(bugprone-branch-clone): preserve the native scene test and both grid writes. */
	if (*(int*) (d3_ActiveScene + 0xac + context_action_or_path_work * CH_PATH_CONTEXT_STRIDE)) {
		*(unsigned int*) (((int) ch_PathGridMap) + 0x10) = 0x42700000;
	}
	else {
		*(unsigned int*) (((int) ch_PathGridMap) + 0x10) = 0x42700000;
	}
	path_point_cursor = (unsigned char*) (*(int*) (action_map_or_blocker_cursor + 0xf4) + index_or_path_work * 2);
	ch_ConvertGridPointToCharacterGrid(
		scene_supermap,
		*path_point_cursor,
		path_point_cursor[1],
		((int) ch_PathGridMap),
		(int) &path_grid_x_or_destination_y,
		(int) &path_grid_y_or_walkable_x
	);
	action_map_or_blocker_cursor = ((int) ch_PathGridMap);
	if (*(int**) (character_radius_or_path_count + 0x124)) {
		ch_WorldToGridCoordinates(
			(float*) action_map_or_blocker_cursor,
			(float*) (**(int**) (character_radius_or_path_count + 0x124) + 0x4c),
			&linked_grid_x,
			&linked_grid_y_or_path_count
		);
	}
	ch_WorldToGridCoordinates(
		(float*) action_map_or_blocker_cursor,
		(float*) (*(int*) (character_radius_or_path_count + 0x34) + 0x4c),
		&character_grid_x,
		&character_grid_y
	);
	blocker_index_or_walkable_y = 0;
	if (blocker_count <= 0) {
		goto label_ret0;
	}
	for (blocker_cursor_or_destination_x = blockers; (int) blocker_index_or_walkable_y < blocker_count;) {
		if (blocker_flags_or_supermap & 1) {
			goto check_blocker_scan_result;
		}
		{
			index_or_path_work = 0;
			blocker_flag_cursor = (unsigned char*) (character_radius_or_path_count + 0x94);
			action_map_or_blocker_cursor = *blocker_cursor_or_destination_x;
			context_action_or_path_work = *(int*) (action_map_or_blocker_cursor + 0x128);
			do {
				if ((*(int*) &blocker_flag_cursor[-4] == action_map_or_blocker_cursor) && (*blocker_flag_cursor & 1)) {
					break;
				}
				index_or_path_work += 1;
				blocker_flag_cursor = &blocker_flag_cursor[8];
			} while (index_or_path_work < 0x10);
			ch_CollectCharacterOccupiedCells(scene_supermap, action_map_or_blocker_cursor, occupied_cells);
			cell_blocker_or_splice_index = 0;
			occupied_cell_or_blocker_cursor = occupied_cells;
			do {
				grid_or_blocker_value = occupied_cell_or_blocker_cursor[2];
				if (!grid_or_blocker_value) {
					goto advance_blocker;
				}
				if (grid_or_blocker_value & 2) {
					if (path_grid_x_or_destination_y == *occupied_cell_or_blocker_cursor &&
						(int*) occupied_cell_or_blocker_cursor[1] == path_grid_y_or_walkable_x) {
						goto mark_matching_blocker;
					}
				}
				else {
					if (grid_or_blocker_value & 1) {
						grid_or_blocker_value = *occupied_cell_or_blocker_cursor;
						if ((grid_or_blocker_value != character_grid_x) ||
							(occupied_cell_or_blocker_cursor[1] != character_grid_y)) {
							if ((grid_or_blocker_value != path_grid_x_or_destination_y) ||
								((int*) occupied_cell_or_blocker_cursor[1] != path_grid_y_or_walkable_x)) {
								if (((!context_action_or_path_work) ||
									 (*(char*) (context_action_or_path_work + 9) != '-')) ||
									(*(int*) (context_action_or_path_work + 0x154) != -1)) {
									goto check_linked_grid_cell;
								}
								goto advance_occupied_cell;
							}
							if (((context_action_or_path_work) &&
								 (*(char*) (context_action_or_path_work + 9) == '-')) &&
								(*(int*) (context_action_or_path_work + 0x154) == -1)) {
								action_map_or_blocker_cursor = 0x90;
								goto check_blocker_cache_entry;
							}
						}
					mark_blocker_flags_five:
						blocker_flags_or_supermap = 5;
						goto advance_blocker;
					}
					if (grid_or_blocker_value & 8) {
						grid_or_blocker_value = *occupied_cell_or_blocker_cursor;
						if ((grid_or_blocker_value != path_grid_x_or_destination_y) ||
							((int*) occupied_cell_or_blocker_cursor[1] != path_grid_y_or_walkable_x)) {
						check_linked_grid_cell:
							if (grid_or_blocker_value == linked_grid_x &&
								occupied_cell_or_blocker_cursor[1] == linked_grid_y_or_path_count) {
								goto mark_matching_blocker;
							}
						}
						else {
							if (((!context_action_or_path_work) ||
								 (*(char*) (context_action_or_path_work + 9) != '-')) ||
								(*(int*) (context_action_or_path_work + 0x154) != -1)) {
								goto mark_blocker_flags_five;
							}
							index_or_path_work = 0x90;
							do {
								if (!*(int*) (index_or_path_work + character_radius_or_path_count)) {
									break;
								}
								if ((*(int*) (*blocker_cursor_or_destination_x + index_or_path_work) ==
									 character_radius_or_path_count) &&
									(*(unsigned char*) (*blocker_cursor_or_destination_x + 4 + index_or_path_work) &
									 2)) {
									blocker_flags_or_supermap = 1;
									goto advance_occupied_cell;
								}
								index_or_path_work += 8;
							} while (index_or_path_work < 0x110);
							index_or_path_work = *(int*) (character_radius_or_path_count + 0x34);
							distance_work = *(float*) (index_or_path_work + 0x4c) -
											*(float*) (**(int**) (*blocker_cursor_or_destination_x + 0x124) + 0x4c);
							delta_y = *(float*) (index_or_path_work + 0x50) -
									  *(float*) (**(int**) (*blocker_cursor_or_destination_x + 0x124) + 0x50);
							delta_z = *(float*) (index_or_path_work + 0x54) -
									  *(float*) (**(int**) (*blocker_cursor_or_destination_x + 0x124) + 0x54);
							distance_work = sqrt(distance_work * distance_work + delta_y * delta_y + delta_z * delta_z);
							distance_work *= 0.01f;
							distance_work *= flt_0_5;
							*(float*) (character_radius_or_path_count + 0x1a4) = distance_work;
							if (flt_1_0 < distance_work) {
								distance_work = flt_1_0;
							}
							*(float*) (character_radius_or_path_count + 0x1a4) = distance_work;
							blocker_flags_or_supermap = 2;
						}
					}
				}
			advance_occupied_cell:
				cell_blocker_or_splice_index += 1;
				occupied_cell_or_blocker_cursor = &occupied_cell_or_blocker_cursor[3];
			} while (cell_blocker_or_splice_index < 0x20);
			goto advance_blocker;
		}
		while (1) {
			if ((*(int*) (*blocker_cursor_or_destination_x + action_map_or_blocker_cursor) ==
				 character_radius_or_path_count) &&
				(*(unsigned char*) (*blocker_cursor_or_destination_x + 4 + action_map_or_blocker_cursor) & 2)) {
				goto mark_matching_blocker;
			}
			action_map_or_blocker_cursor += 8;
			if (0x110 <= action_map_or_blocker_cursor) {
				break;
			}
		check_blocker_cache_entry:
			if (!*(int*) (action_map_or_blocker_cursor + character_radius_or_path_count)) {
				break;
			}
		}
		action_map_or_blocker_cursor = *(int*) (character_radius_or_path_count + 0x34);
		distance_work = *(float*) (action_map_or_blocker_cursor + 0x4c) -
						*(float*) (*(int*) (*blocker_cursor_or_destination_x + 0x34) + 0x4c);
		delta_y = *(float*) (action_map_or_blocker_cursor + 0x50) -
				  *(float*) (*(int*) (*blocker_cursor_or_destination_x + 0x34) + 0x50);
		delta_z = *(float*) (action_map_or_blocker_cursor + 0x54) -
				  *(float*) (*(int*) (*blocker_cursor_or_destination_x + 0x34) + 0x54);
		distance_work = sqrt(distance_work * distance_work + delta_y * delta_y + delta_z * delta_z);
		distance_work *= 0.01f;
		distance_work *= flt_0_5;
		*(float*) (character_radius_or_path_count + 0x1a4) = distance_work;
		if (flt_1_0 < distance_work) {
			distance_work = flt_1_0;
		}
		*(float*) (character_radius_or_path_count + 0x1a4) = distance_work;
		blocker_flags_or_supermap = 2;
	advance_blocker:
		blocker_index_or_walkable_y += 1;
		blocker_cursor_or_destination_x = &blocker_cursor_or_destination_x[1];
	}
	goto check_blocker_scan_result;
mark_matching_blocker:
	blocker_flags_or_supermap = 1;
	goto advance_blocker;
check_blocker_scan_result:
	if (!blocker_flags_or_supermap) {
		goto label_ret0;
	}
	context_action_or_path_work = blocker_count;
	blocker_cache_words = (unsigned int*) (character_radius_or_path_count + 0x90);
	for (action_map_or_blocker_cursor = 0; action_map_or_blocker_cursor < 0x20; action_map_or_blocker_cursor += 1) {
		blocker_cache_words[action_map_or_blocker_cursor] = 0;
	}
	cell_blocker_or_splice_index = 0;
	occupied_cell_or_blocker_cursor = (unsigned int*) (character_radius_or_path_count + 0x94);
	do {
		grid_or_blocker_value = blockers[cell_blocker_or_splice_index];
		*occupied_cell_or_blocker_cursor = blocker_flags_or_supermap;
		occupied_cell_or_blocker_cursor[-1] = grid_or_blocker_value;
		cell_blocker_or_splice_index += 1;
		occupied_cell_or_blocker_cursor = &occupied_cell_or_blocker_cursor[2];
	} while (cell_blocker_or_splice_index < context_action_or_path_work);
	if (!(blocker_flags_or_supermap & 1)) {
		goto label_ret0;
	}
	if (*(float*) (character_radius_or_path_count + 0x1a4) < 0.5) {
		*(unsigned int*) (character_radius_or_path_count + 0x1a4) = 0x3f000000;
	}
	blocker_index_or_walkable_y = 0;
	do {
		action_map_or_blocker_cursor = *(int*) (blockers[blocker_index_or_walkable_y] + 0x128);
		if (((action_map_or_blocker_cursor) && (*(char*) (action_map_or_blocker_cursor + 9) == '-')) &&
			((*(int*) (action_map_or_blocker_cursor + 0xf4) &&
			  (*(int*) (action_map_or_blocker_cursor + 0x154) == -1)))) {
			character_radius_or_path_count = grid_search_radius;
			if (character_radius_or_path_count > 3) {
				character_radius_or_path_count = 3;
			}
			if (*(int*) (blockers[blocker_index_or_walkable_y] + 0x124)) {
				context_action_or_path_work = *(int*) (action_map_or_blocker_cursor + 0xf8) - 2;
			}
			else {
				context_action_or_path_work = *(int*) (action_map_or_blocker_cursor + 0xf8);
			}
			if (context_action_or_path_work < 1) {
				context_action_or_path_work = 1;
			}
			index_or_path_work = context_action_or_path_work + 2;
			while (context_action_or_path_work < index_or_path_work) {
				if (!(context_action_or_path_work < *(int*) (action_map_or_blocker_cursor + 0xf0))) {
					break;
				}
				grid_value_or_path_address =
					*(unsigned char*) (*(int*) (action_map_or_blocker_cursor + 0xf4) + context_action_or_path_work * 2);
				sampled_grid_x = (int*) grid_value_or_path_address;
				sampled_grid_y = *(unsigned char*) (*(int*) (action_map_or_blocker_cursor + 0xf4) + 1 +
													context_action_or_path_work * 2);
				if (context_action_or_path_work == *(int*) (action_map_or_blocker_cursor + 0xf0) - 1) {
					ch_MarkGridDiamond(
						sampled_grid_x,
						sampled_grid_y,
						scene_context_index,
						0xd,
						character_radius_or_path_count
					);
				}
				else {
					ch_MarkGridDiamond(
						sampled_grid_x,
						sampled_grid_y,
						scene_context_index,
						1,
						character_radius_or_path_count
					);
				}
				context_action_or_path_work = context_action_or_path_work + 1;
			}
		}
		blocker_index_or_walkable_y += 1;
	} while ((int) blocker_index_or_walkable_y < blocker_count);
	action_map_or_blocker_cursor = 0;
	do {
		blocker_flags_or_supermap = scene_supermap;
		character_radius_or_path_count = blockers[action_map_or_blocker_cursor];
		context_action_or_path_work = *(int*) (character_radius_or_path_count + 0x128);
		if ((((context_action_or_path_work) && (*(char*) (context_action_or_path_work + 9) == '-')) &&
			 (*(int*) (context_action_or_path_work + 0xf4))) &&
			(*(int*) (context_action_or_path_work + 0x154) == -1)) {
			coordinate_found = d3sm_3D2SuperMap(
				scene_supermap,
				*(int*) (character_radius_or_path_count + 0x34) + 0x4c,
				&sampled_grid_x,
				&sampled_grid_y,
				sampled_height_bytes
			);
			if (coordinate_found) {
				ch_MarkGridDiamond(sampled_grid_x, sampled_grid_y, scene_context_index, 0, grid_search_radius);
			}
			if ((*(int**) (blockers[action_map_or_blocker_cursor] + 0x124)) &&
				(coordinate_found = d3sm_3D2SuperMap(
					 scene_supermap,
					 **(int**) (blockers[action_map_or_blocker_cursor] + 0x124) + 0x4c,
					 &sampled_grid_x,
					 &sampled_grid_y,
					 sampled_height_bytes
				 ),
				 coordinate_found)) {
				grid_value_or_path_address = 0;
				character_radius_or_path_count = grid_search_radius;
				ch_MarkGridDiamond(
					sampled_grid_x,
					sampled_grid_y,
					scene_context_index,
					grid_value_or_path_address,
					character_radius_or_path_count * 2
				);
			}
		}
		else {
			coordinate_found = d3sm_3D2SuperMap(
				scene_supermap,
				*(int*) (character_radius_or_path_count + 0x34) + 0x4c,
				&sampled_grid_x,
				&sampled_grid_y,
				sampled_height_bytes
			);
			character_radius_or_path_count = grid_search_radius;
			if (coordinate_found) {
				index_or_path_work = grid_search_radius;
				if (index_or_path_work > 9) {
					index_or_path_work = 9;
				}
				if ((context_action_or_path_work) && (*(int*) (context_action_or_path_work + 0x154) != -1)) {
					grid_value_or_path_address = 0;
				}
				else {
					grid_value_or_path_address = 0xd;
				}
				ch_MarkGridDiamond(
					sampled_grid_x,
					sampled_grid_y,
					scene_context_index,
					grid_value_or_path_address,
					index_or_path_work
				);
			}
			if ((*(int**) (blockers[action_map_or_blocker_cursor] + 0x124)) &&
				(context_action_or_path_work = **(int**) (blockers[action_map_or_blocker_cursor] + 0x124),
				 d3sm_3D2SuperMap(
					 blocker_flags_or_supermap,
					 context_action_or_path_work + 0x4c,
					 &sampled_grid_x,
					 &sampled_grid_y,
					 sampled_height_bytes
				 ))) {
				grid_value_or_path_address = 0xd;
				ch_MarkGridDiamond(
					sampled_grid_x,
					sampled_grid_y,
					scene_context_index,
					grid_value_or_path_address,
					character_radius_or_path_count * 2
				);
			}
		}
		action_map_or_blocker_cursor += 1;
		if (blocker_count <= action_map_or_blocker_cursor) {
			action_map_or_blocker_cursor = *(int*) (character + 0x128);
			coordinate_found = d3sm_3D2SuperMap(
				scene_supermap,
				*(int*) (*(int*) (action_map_or_blocker_cursor + 0x14) + 0x34) + 0x4c,
				&blocker_cursor_or_destination_x,
				&path_grid_x_or_destination_y,
				sampled_height_bytes
			);
			if (!coordinate_found) {
				goto label_ret0;
			}
			cell_blocker_or_splice_index = *(int*) (action_map_or_blocker_cursor + 0xf0) + -1;
			context_action_or_path_work = *(int*) (action_map_or_blocker_cursor + 0xf8) + 0x10;
			if (context_action_or_path_work < cell_blocker_or_splice_index) {
				cell_blocker_or_splice_index = context_action_or_path_work;
			}
			context_action_or_path_work = cell_blocker_or_splice_index + 1;
			index_or_path_work = 0;
			if (context_action_or_path_work < *(int*) (action_map_or_blocker_cursor + 0xf0)) {
				path_point_cursor =
					(unsigned char*) (*(int*) (action_map_or_blocker_cursor + 0xf4) + context_action_or_path_work * 2);
				path_tail_write_cursor = &preserved_path_tail[1];
				do {
					index_or_path_work += 1;
					path_tail_write_cursor[-1] = *path_point_cursor;
					path_tail_write_cursor[0] = path_point_cursor[1];
					path_point_cursor = &path_point_cursor[2];
					path_tail_write_cursor = &path_tail_write_cursor[2];
					context_action_or_path_work += 1;
				} while (context_action_or_path_work < *(int*) (action_map_or_blocker_cursor + 0xf0));
			}
			grid_value_or_path_address =
				*(unsigned char*) (*(int*) (action_map_or_blocker_cursor + 0xf4) + cell_blocker_or_splice_index * 2);
			sampled_grid_x = (int*) grid_value_or_path_address;
			sampled_grid_y = *(unsigned char*) (*(int*) (action_map_or_blocker_cursor + 0xf4) + 1 +
												cell_blocker_or_splice_index * 2);
			if ((*(int*) (character + 0x88) == (int) d3_Universes) ||
				(character_radius_or_path_count = 2, d3_CurrentFloor)) {
				character_radius_or_path_count = 5;
			}
			coordinate_found = ch_FindWalkableCell(
				(char*) scene_supermap,
				(float*) (*(int*) (character + 0x34) + 0x4c),
				(float*) (action_map_or_blocker_cursor + 0x144),
				(int) sampled_grid_x,
				sampled_grid_y,
				(int*) &path_grid_y_or_walkable_x,
				&blocker_index_or_walkable_y,
				grid_search_radius * character_radius_or_path_count,
				*(unsigned int*) (action_map_or_blocker_cursor + 0x160) | 1
			);
			blocker_flags_or_supermap = scene_supermap;
			if (!coordinate_found) {
				ch_RestoreGridRegion(scene_supermap);
				return -1;
			}
			sampled_grid_x = path_grid_y_or_walkable_x;
			sampled_grid_y = blocker_index_or_walkable_y;
			(*(int*) (CH_PATH_RESULT + 8)) = CH_PATH_STORAGE;
			(*(int*) (CH_PATH_RESULT + 4)) = 0x200;
			if (*(int*) (*(int*) (scene_supermap + 0x24) +
						 (int) (*(int*) (scene_supermap + 0x20) * path_grid_x_or_destination_y +
								(int) blocker_cursor_or_destination_x) *
							 0x1c) == 0xd) {
				if ((*(int*) (character + 0x88) == (int) d3_Universes) ||
					(character_radius_or_path_count = 2, d3_CurrentFloor)) {
					character_radius_or_path_count = 5;
				}
				coordinate_found = ch_FindWalkableCell(
					(char*) scene_supermap,
					(float*) (*(int*) (character + 0x34) + 0x4c),
					(float*) (action_map_or_blocker_cursor + 0x144),
					(int) blocker_cursor_or_destination_x,
					path_grid_x_or_destination_y,
					(int*) &path_grid_y_or_walkable_x,
					&blocker_index_or_walkable_y,
					grid_search_radius * character_radius_or_path_count,
					*(unsigned int*) (action_map_or_blocker_cursor + 0x160) | 1
				);
				if (coordinate_found) {
					blocker_cursor_or_destination_x = path_grid_y_or_walkable_x;
					path_grid_x_or_destination_y = blocker_index_or_walkable_y;
				}
			}
			grid_or_blocker_value = *(unsigned char*) (character + 0x240);
			path_search_status = FindPath(
				CH_PATH_RESULT,
				blocker_flags_or_supermap,
				blocker_cursor_or_destination_x,
				path_grid_x_or_destination_y,
				sampled_grid_x,
				sampled_grid_y,
				grid_or_blocker_value
			);
			character_radius_or_path_count = (*(int*) CH_PATH_RESULT);
			if (path_search_status == -1) {
				ch_RestoreGridRegion(blocker_flags_or_supermap);
				return -1;
			}
			if (*(int*) (action_map_or_blocker_cursor + 0xf4)) {
				m_FreeTracked(*(int*) (action_map_or_blocker_cursor + 0xf4));
				*(unsigned int*) (action_map_or_blocker_cursor + 0xf4) = 0;
			}
			grid_value_or_path_address =
				m_alloc((character_radius_or_path_count + index_or_path_work) * 2, str_ch_GetNewPath);
			*(unsigned int*) (action_map_or_blocker_cursor + 0xf4) = grid_value_or_path_address;
			linked_grid_y_or_path_count =
				ch_DownsamplePath(character, CH_PATH_RESULT, grid_value_or_path_address, blocker_flags_or_supermap);
			character_radius_or_path_count = 0;
			context_action_or_path_work = linked_grid_y_or_path_count * 2;
			while (character_radius_or_path_count < index_or_path_work) {
				*(char*) (context_action_or_path_work + *(int*) (action_map_or_blocker_cursor + 0xf4)) =
					preserved_path_tail[character_radius_or_path_count * 2];
				character_radius_or_path_count += 1;
				*(char*) (*(int*) (action_map_or_blocker_cursor + 0xf4) + 1 + context_action_or_path_work) =
					preserved_path_tail[character_radius_or_path_count * 2 - 1];
				context_action_or_path_work += 2;
			}
			*(unsigned int*) (action_map_or_blocker_cursor + 0xf0) = linked_grid_y_or_path_count + index_or_path_work;
			*(unsigned int*) (action_map_or_blocker_cursor + 0xf8) = 0;
			*(unsigned int*) (action_map_or_blocker_cursor + 0xfc) = 0xffffffff;
			grid_value_or_path_address = *(unsigned char*) (*(int*) (action_map_or_blocker_cursor + 0xf4) + -2 +
															(linked_grid_y_or_path_count + index_or_path_work) * 2);
			sampled_grid_x = (int*) grid_value_or_path_address;
			sampled_grid_y = *(unsigned char*) (*(int*) (action_map_or_blocker_cursor + 0xf4) + -1 +
												*(int*) (action_map_or_blocker_cursor + 0xf0) * 2);
			path_end_position = (float*) (action_map_or_blocker_cursor + 0x124);
			d3_GridPointToWorld(blocker_flags_or_supermap, sampled_grid_x, sampled_grid_y, path_end_position);
			character_radius_or_path_count = *(int*) (action_map_or_blocker_cursor + 0xf0);
			*path_end_position = (*(float*) CH_PATH_OFFSET_X) + *path_end_position;
			*(float*) (action_map_or_blocker_cursor + 0x128) =
				(*(float*) CH_PATH_OFFSET_Y) + *(float*) (action_map_or_blocker_cursor + 0x128);
			*(float*) (action_map_or_blocker_cursor + 300) =
				(*(float*) CH_PATH_OFFSET_Z) + *(float*) (action_map_or_blocker_cursor + 300);
			if (((2 <= character_radius_or_path_count) &&
				 (context_action_or_path_work = *(int*) (action_map_or_blocker_cursor + 0xf4),
				  *(char*) (context_action_or_path_work + -2 + character_radius_or_path_count * 2) ==
					  *(char*) (context_action_or_path_work + -4 + character_radius_or_path_count * 2))) &&
				(*(char*) (context_action_or_path_work + -1 + character_radius_or_path_count * 2) ==
				 *(char*) (context_action_or_path_work + -3 + character_radius_or_path_count * 2))) {
				*(int*) (action_map_or_blocker_cursor + 0xf0) = character_radius_or_path_count + -1;
			}
			ch_RestoreGridRegion(blocker_flags_or_supermap);
			*(char*) (character + 0x8e) = 4;
			if ((blocker_cursor_or_destination_x == sampled_grid_x) &&
				(path_grid_x_or_destination_y == sampled_grid_y)) {
				return -2;
			}
			return linked_grid_y_or_path_count;
		}
	} while (1);
label_ret0:
	return 0;
}
