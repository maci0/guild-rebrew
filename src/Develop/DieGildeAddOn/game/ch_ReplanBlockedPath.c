/* Reconstructed from native disassembly; frame slots follow the decompiler map. */
#include "Develop/DieGildeAddOn/game/ch_action.h"

#include <math.h>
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
#define ch_PathGridMap (*(void**) 0x63108c)
#define flt_50_0 (*(float*) 0x5eb7f4)
#define flt_0_5 (*(float*) 0x5eb7ac)
#define flt_1_0 flt_1
#define CH_PATH_CONTEXT_STRIDE 0x3e0
#define CH_PATH_RESULT 0x14696e0
#define CH_PATH_STORAGE 0x14686e0
#define CH_PATH_OFFSET_X 0x631068
#define CH_PATH_OFFSET_Y 0x63106c
#define CH_PATH_OFFSET_Z 0x631070
#elif defined(REBREW_GOLDDE)
#define CH_PATH_CONTEXT_STRIDE 0x3dc
#define ch_PathGridMap (*(void**) 0x0065ef7c)
#define flt_1_0 (*(float*) 0x006157c0)
#define CH_PATH_RESULT 0x01475b20
#define CH_PATH_STORAGE 0x01474b20
#define CH_PATH_OFFSET_X 0x0065ef58
#define CH_PATH_OFFSET_Y 0x0065ef5c
#define CH_PATH_OFFSET_Z 0x0065ef60
#else
#define CH_PATH_CONTEXT_STRIDE 0x3dc
#define CH_PATH_RESULT 0x014d0c20
#define CH_PATH_STORAGE 0x014cfc20
#define CH_PATH_OFFSET_X 0x006b5c38
#define CH_PATH_OFFSET_Y 0x006b5c3c
#define CH_PATH_OFFSET_Z 0x006b5c40
#endif

/* ADDRESS: GOLDTL 0x00408540 */
/* ADDRESS: GOLDDE 0x004076e0 */
int ch_ReplanBlockedPath(int character, int blocker_count, int* blockers)
{
	float* path_end_position;
	int v10;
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
	int v27;
	int v28;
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
	int v6;
	unsigned char* blocker_flag_cursor;
	unsigned int grid_or_blocker_value;
	unsigned char* path_point_cursor;
	v27 = character;
	blocker_flags_or_supermap = 0;
	v28 = *(int*) (character + 0x128);
	v6 = d3_GetContextIndex(*(unsigned int*) (character + 0x88));
	scene_context_index = v6;
	if (*(char*) (v28 + 9) != '-') {
		return -1;
	}
	scene_supermap = d3sm_GetObjectSuperMap(v27);
	ch_CopyMapBounds(((int) ch_PathGridMap), scene_supermap);
	grid_search_radius = (0.5 + (flt_50_0 / *(float*) (scene_supermap + 0x10)));
	if (grid_search_radius > 10) {
		grid_search_radius = 10;
	}
	v10 = *(int*) (v28 + 0xf8);
	if (*(int*) (d3_ActiveScene + 0xac + v6 * CH_PATH_CONTEXT_STRIDE)) {
		*(unsigned int*) (((int) ch_PathGridMap) + 0x10) = 0x42700000;
	}
	else {
		*(unsigned int*) (((int) ch_PathGridMap) + 0x10) = 0x42700000;
	}
	path_point_cursor = (unsigned char*) (*(int*) (v28 + 0xf4) + v10 * 2);
	ch_ConvertGridPointToCharacterGrid(
		scene_supermap,
		*path_point_cursor,
		path_point_cursor[1],
		((int) ch_PathGridMap),
		(int) &path_grid_x_or_destination_y,
		(int) &path_grid_y_or_walkable_x
	);
	v28 = ((int) ch_PathGridMap);
	if (*(int**) (v27 + 0x124)) {
		ch_WorldToGridCoordinates(
			(float*) v28,
			(float*) (**(int**) (v27 + 0x124) + 0x4c),
			&linked_grid_x,
			&linked_grid_y_or_path_count
		);
	}
	ch_WorldToGridCoordinates(
		(float*) v28,
		(float*) (*(int*) (v27 + 0x34) + 0x4c),
		&character_grid_x,
		&character_grid_y
	);
	blocker_index_or_walkable_y = 0;
	if (blocker_count <= 0) {
		goto label_ret0;
	}
	for (blocker_cursor_or_destination_x = blockers; (int) blocker_index_or_walkable_y < blocker_count;) {
		if (blocker_flags_or_supermap & 1) {
			goto label_40892d;
		}
		{
			v10 = 0;
			blocker_flag_cursor = (unsigned char*) (v27 + 0x94);
			v28 = *blocker_cursor_or_destination_x;
			v6 = *(int*) (v28 + 0x128);
			do {
				if ((*(int*) &blocker_flag_cursor[-4] == v28) && (*blocker_flag_cursor & 1)) {
					break;
				}
				v10 += 1;
				blocker_flag_cursor = &blocker_flag_cursor[8];
			} while (v10 < 0x10);
			ch_CollectCharacterOccupiedCells(scene_supermap, v28, occupied_cells);
			cell_blocker_or_splice_index = 0;
			occupied_cell_or_blocker_cursor = occupied_cells;
			do {
				grid_or_blocker_value = occupied_cell_or_blocker_cursor[2];
				if (!grid_or_blocker_value) {
					goto label_40890a;
				}
				if (grid_or_blocker_value & 2) {
					if (*occupied_cell_or_blocker_cursor == path_grid_x_or_destination_y &&
						(int*) occupied_cell_or_blocker_cursor[1] == path_grid_y_or_walkable_x) {
						goto label_408905;
					}
				}
				else {
					if (grid_or_blocker_value & 1) {
						grid_or_blocker_value = *occupied_cell_or_blocker_cursor;
						if ((grid_or_blocker_value != character_grid_x) ||
							(occupied_cell_or_blocker_cursor[1] != character_grid_y)) {
							if ((grid_or_blocker_value != path_grid_x_or_destination_y) ||
								((int*) occupied_cell_or_blocker_cursor[1] != path_grid_y_or_walkable_x)) {
								if (((!v6) || (*(char*) (v6 + 9) != '-')) || (*(int*) (v6 + 0x154) != -1)) {
									goto label_40874a;
								}
								goto label_40875f;
							}
							if (((v6) && (*(char*) (v6 + 9) == '-')) && (*(int*) (v6 + 0x154) == -1)) {
								v28 = 0x90;
								goto label_408870;
							}
						}
					label_4088fe:
						blocker_flags_or_supermap = 5;
						goto label_40890a;
					}
					if (grid_or_blocker_value & 8) {
						grid_or_blocker_value = *occupied_cell_or_blocker_cursor;
						if ((grid_or_blocker_value != path_grid_x_or_destination_y) ||
							((int*) occupied_cell_or_blocker_cursor[1] != path_grid_y_or_walkable_x)) {
						label_40874a:
							if (grid_or_blocker_value == linked_grid_x &&
								linked_grid_y_or_path_count == occupied_cell_or_blocker_cursor[1]) {
								goto label_408905;
							}
						}
						else {
							if (((!v6) || (*(char*) (v6 + 9) != '-')) || (*(int*) (v6 + 0x154) != -1)) {
								goto label_4088fe;
							}
							v10 = 0x90;
							do {
								if (!*(int*) (v10 + v27)) {
									break;
								}
								if ((*(int*) (*blocker_cursor_or_destination_x + v10) == v27) &&
									(*(unsigned char*) (*blocker_cursor_or_destination_x + 4 + v10) & 2)) {
									blocker_flags_or_supermap = 1;
									goto label_40875f;
								}
								v10 += 8;
							} while (v10 < 0x110);
							v10 = *(int*) (v27 + 0x34);
							distance_work = *(float*) (v10 + 0x4c) -
											*(float*) (**(int**) (*blocker_cursor_or_destination_x + 0x124) + 0x4c);
							delta_y = *(float*) (v10 + 0x50) -
									  *(float*) (**(int**) (*blocker_cursor_or_destination_x + 0x124) + 0x50);
							delta_z = *(float*) (v10 + 0x54) -
									  *(float*) (**(int**) (*blocker_cursor_or_destination_x + 0x124) + 0x54);
							distance_work = sqrt(distance_work * distance_work + delta_y * delta_y + delta_z * delta_z);
							distance_work *= 0.01f;
							distance_work *= flt_0_5;
							*(float*) (v27 + 0x1a4) = distance_work;
							if (flt_1_0 < distance_work) {
								distance_work = flt_1_0;
							}
							*(float*) (v27 + 0x1a4) = distance_work;
							blocker_flags_or_supermap = 2;
						}
					}
				}
			label_40875f:
				cell_blocker_or_splice_index += 1;
				occupied_cell_or_blocker_cursor = &occupied_cell_or_blocker_cursor[3];
			} while (cell_blocker_or_splice_index < 0x20);
			goto label_40890a;
		}
		while (1) {
			if ((*(int*) (*blocker_cursor_or_destination_x + v28) == v27) &&
				(*(unsigned char*) (*blocker_cursor_or_destination_x + 4 + v28) & 2)) {
				goto label_408905;
			}
			v28 += 8;
			if (0x110 <= v28) {
				break;
			}
		label_408870:
			if (!*(int*) (v28 + v27)) {
				break;
			}
		}
		v28 = *(int*) (v27 + 0x34);
		distance_work = *(float*) (v28 + 0x4c) - *(float*) (*(int*) (*blocker_cursor_or_destination_x + 0x34) + 0x4c);
		delta_y = *(float*) (v28 + 0x50) - *(float*) (*(int*) (*blocker_cursor_or_destination_x + 0x34) + 0x50);
		delta_z = *(float*) (v28 + 0x54) - *(float*) (*(int*) (*blocker_cursor_or_destination_x + 0x34) + 0x54);
		distance_work = sqrt(distance_work * distance_work + delta_y * delta_y + delta_z * delta_z);
		distance_work *= 0.01f;
		distance_work *= flt_0_5;
		*(float*) (v27 + 0x1a4) = distance_work;
		if (flt_1_0 < distance_work) {
			distance_work = flt_1_0;
		}
		*(float*) (v27 + 0x1a4) = distance_work;
		blocker_flags_or_supermap = 2;
	label_40890a:
		blocker_index_or_walkable_y += 1;
		blocker_cursor_or_destination_x = &blocker_cursor_or_destination_x[1];
	}
	goto label_40892d;
label_408905:
	blocker_flags_or_supermap = 1;
	goto label_40890a;
label_40892d:
	if (!blocker_flags_or_supermap) {
		goto label_ret0;
	}
	v6 = blocker_count;
	blocker_cache_words = (unsigned int*) (v27 + 0x90);
	for (v28 = 0; v28 < 0x20; v28 += 1) {
		blocker_cache_words[v28] = 0;
	}
	cell_blocker_or_splice_index = 0;
	occupied_cell_or_blocker_cursor = (unsigned int*) (v27 + 0x94);
	do {
		grid_or_blocker_value = blockers[cell_blocker_or_splice_index];
		*occupied_cell_or_blocker_cursor = blocker_flags_or_supermap;
		occupied_cell_or_blocker_cursor[-1] = grid_or_blocker_value;
		cell_blocker_or_splice_index += 1;
		occupied_cell_or_blocker_cursor = &occupied_cell_or_blocker_cursor[2];
	} while (cell_blocker_or_splice_index < v6);
	if (!(blocker_flags_or_supermap & 1)) {
		goto label_ret0;
	}
	if (*(float*) (v27 + 0x1a4) < 0.5) {
		*(unsigned int*) (v27 + 0x1a4) = 0x3f000000;
	}
	blocker_index_or_walkable_y = 0;
	do {
		v28 = *(int*) (blockers[blocker_index_or_walkable_y] + 0x128);
		if (((v28) && (*(char*) (v28 + 9) == '-')) && ((*(int*) (v28 + 0xf4) && (*(int*) (v28 + 0x154) == -1)))) {
			v27 = grid_search_radius;
			if (v27 > 3) {
				v27 = 3;
			}
			if (*(int*) (blockers[blocker_index_or_walkable_y] + 0x124)) {
				v6 = *(int*) (v28 + 0xf8) - 2;
			}
			else {
				v6 = *(int*) (v28 + 0xf8);
			}
			if (v6 < 1) {
				v6 = 1;
			}
			v10 = v6 + 2;
			while (v6 < v10) {
				if (!(v6 < *(int*) (v28 + 0xf0))) {
					break;
				}
				grid_value_or_path_address = *(unsigned char*) (*(int*) (v28 + 0xf4) + v6 * 2);
				sampled_grid_x = (int*) grid_value_or_path_address;
				sampled_grid_y = *(unsigned char*) (*(int*) (v28 + 0xf4) + 1 + v6 * 2);
				if (v6 == *(int*) (v28 + 0xf0) - 1) {
					ch_MarkGridDiamond(sampled_grid_x, sampled_grid_y, scene_context_index, 0xd, v27);
				}
				else {
					ch_MarkGridDiamond(sampled_grid_x, sampled_grid_y, scene_context_index, 1, v27);
				}
				v6 = v6 + 1;
			}
		}
		blocker_index_or_walkable_y += 1;
	} while ((int) blocker_index_or_walkable_y < blocker_count);
	v28 = 0;
	do {
		blocker_flags_or_supermap = scene_supermap;
		v27 = blockers[v28];
		v6 = *(int*) (v27 + 0x128);
		if ((((v6) && (*(char*) (v6 + 9) == '-')) && (*(int*) (v6 + 0xf4))) && (*(int*) (v6 + 0x154) == -1)) {
			coordinate_found = d3sm_3D2SuperMap(
				scene_supermap,
				*(int*) (v27 + 0x34) + 0x4c,
				&sampled_grid_x,
				&sampled_grid_y,
				sampled_height_bytes
			);
			if (coordinate_found) {
				ch_MarkGridDiamond(sampled_grid_x, sampled_grid_y, scene_context_index, 0, grid_search_radius);
			}
			if ((*(int**) (blockers[v28] + 0x124)) && (coordinate_found = d3sm_3D2SuperMap(
														   scene_supermap,
														   **(int**) (blockers[v28] + 0x124) + 0x4c,
														   &sampled_grid_x,
														   &sampled_grid_y,
														   sampled_height_bytes
													   ),
													   coordinate_found)) {
				grid_value_or_path_address = 0;
				v27 = grid_search_radius;
				ch_MarkGridDiamond(
					sampled_grid_x,
					sampled_grid_y,
					scene_context_index,
					grid_value_or_path_address,
					v27 * 2
				);
			}
		}
		else {
			coordinate_found = d3sm_3D2SuperMap(
				scene_supermap,
				*(int*) (v27 + 0x34) + 0x4c,
				&sampled_grid_x,
				&sampled_grid_y,
				sampled_height_bytes
			);
			v27 = grid_search_radius;
			if (coordinate_found) {
				v10 = grid_search_radius;
				if (v10 > 9) {
					v10 = 9;
				}
				if ((v6) && (*(int*) (v6 + 0x154) != -1)) {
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
					v10
				);
			}
			if ((*(int**) (blockers[v28] + 0x124)) && (v6 = **(int**) (blockers[v28] + 0x124),
													   d3sm_3D2SuperMap(
														   blocker_flags_or_supermap,
														   v6 + 0x4c,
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
					v27 * 2
				);
			}
		}
		v28 += 1;
		if (blocker_count <= v28) {
			v28 = *(int*) (character + 0x128);
			coordinate_found = d3sm_3D2SuperMap(
				scene_supermap,
				*(int*) (*(int*) (v28 + 0x14) + 0x34) + 0x4c,
				&blocker_cursor_or_destination_x,
				&path_grid_x_or_destination_y,
				sampled_height_bytes
			);
			if (!coordinate_found) {
				goto label_ret0;
			}
			cell_blocker_or_splice_index = *(int*) (v28 + 0xf0) + -1;
			v6 = *(int*) (v28 + 0xf8) + 0x10;
			if (v6 < cell_blocker_or_splice_index) {
				cell_blocker_or_splice_index = v6;
			}
			v6 = cell_blocker_or_splice_index + 1;
			v10 = 0;
			if (v6 < *(int*) (v28 + 0xf0)) {
				path_point_cursor = (unsigned char*) (*(int*) (v28 + 0xf4) + v6 * 2);
				path_tail_write_cursor = &preserved_path_tail[1];
				do {
					v10 += 1;
					path_tail_write_cursor[-1] = *path_point_cursor;
					path_tail_write_cursor[0] = path_point_cursor[1];
					path_point_cursor = &path_point_cursor[2];
					path_tail_write_cursor = &path_tail_write_cursor[2];
					v6 += 1;
				} while (v6 < *(int*) (v28 + 0xf0));
			}
			grid_value_or_path_address = *(unsigned char*) (*(int*) (v28 + 0xf4) + cell_blocker_or_splice_index * 2);
			sampled_grid_x = (int*) grid_value_or_path_address;
			sampled_grid_y = *(unsigned char*) (*(int*) (v28 + 0xf4) + 1 + cell_blocker_or_splice_index * 2);
			if ((*(int*) (character + 0x88) == (int) d3_Universes) || (v27 = 2, d3_CurrentFloor)) {
				v27 = 5;
			}
			coordinate_found = ch_FindWalkableCell(
				(char*) scene_supermap,
				(float*) (*(int*) (character + 0x34) + 0x4c),
				(float*) (v28 + 0x144),
				(int) sampled_grid_x,
				sampled_grid_y,
				(int*) &path_grid_y_or_walkable_x,
				&blocker_index_or_walkable_y,
				grid_search_radius * v27,
				*(unsigned int*) (v28 + 0x160) | 1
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
				if ((*(int*) (character + 0x88) == (int) d3_Universes) || (v27 = 2, d3_CurrentFloor)) {
					v27 = 5;
				}
				coordinate_found = ch_FindWalkableCell(
					(char*) scene_supermap,
					(float*) (*(int*) (character + 0x34) + 0x4c),
					(float*) (v28 + 0x144),
					(int) blocker_cursor_or_destination_x,
					path_grid_x_or_destination_y,
					(int*) &path_grid_y_or_walkable_x,
					&blocker_index_or_walkable_y,
					grid_search_radius * v27,
					*(unsigned int*) (v28 + 0x160) | 1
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
			v27 = (*(int*) CH_PATH_RESULT);
			if (path_search_status == -1) {
				ch_RestoreGridRegion(blocker_flags_or_supermap);
				return -1;
			}
			if (*(int*) (v28 + 0xf4)) {
				m_FreeTracked(*(int*) (v28 + 0xf4));
				*(unsigned int*) (v28 + 0xf4) = 0;
			}
			grid_value_or_path_address = m_alloc((v27 + v10) * 2, str_ch_GetNewPath);
			*(unsigned int*) (v28 + 0xf4) = grid_value_or_path_address;
			linked_grid_y_or_path_count =
				ch_DownsamplePath(character, CH_PATH_RESULT, grid_value_or_path_address, blocker_flags_or_supermap);
			v27 = 0;
			v6 = linked_grid_y_or_path_count * 2;
			while (v27 < v10) {
				*(char*) (v6 + *(int*) (v28 + 0xf4)) = preserved_path_tail[v27 * 2];
				v27 += 1;
				*(char*) (*(int*) (v28 + 0xf4) + 1 + v6) = preserved_path_tail[v27 * 2 - 1];
				v6 += 2;
			}
			*(unsigned int*) (v28 + 0xf0) = linked_grid_y_or_path_count + v10;
			*(unsigned int*) (v28 + 0xf8) = 0;
			*(unsigned int*) (v28 + 0xfc) = 0xffffffff;
			grid_value_or_path_address =
				*(unsigned char*) (*(int*) (v28 + 0xf4) + -2 + (linked_grid_y_or_path_count + v10) * 2);
			sampled_grid_x = (int*) grid_value_or_path_address;
			sampled_grid_y = *(unsigned char*) (*(int*) (v28 + 0xf4) + -1 + *(int*) (v28 + 0xf0) * 2);
			path_end_position = (float*) (v28 + 0x124);
			d3_GridPointToWorld(blocker_flags_or_supermap, sampled_grid_x, sampled_grid_y, path_end_position);
			v27 = *(int*) (v28 + 0xf0);
			*path_end_position = (*(float*) CH_PATH_OFFSET_X) + *path_end_position;
			*(float*) (v28 + 0x128) = (*(float*) CH_PATH_OFFSET_Y) + *(float*) (v28 + 0x128);
			*(float*) (v28 + 300) = (*(float*) CH_PATH_OFFSET_Z) + *(float*) (v28 + 300);
			if (((2 <= v27) &&
				 (v6 = *(int*) (v28 + 0xf4), *(char*) (v6 + -2 + v27 * 2) == *(char*) (v6 + -4 + v27 * 2))) &&
				(*(char*) (v6 + -1 + v27 * 2) == *(char*) (v6 + -3 + v27 * 2))) {
				*(int*) (v28 + 0xf0) = v27 + -1;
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
