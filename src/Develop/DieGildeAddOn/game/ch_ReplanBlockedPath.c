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
	unsigned int* v11;
	char* path_tail_write_cursor;
	unsigned int v13;
	unsigned int v15;
	int* v14;
	unsigned int v16;
	unsigned int v17;
	unsigned int v18;
	unsigned int v19;
	int v2;
	unsigned int occupied_cells[95];
	char sampled_height_bytes[4];
	int* v23;
	unsigned int v22;
	int* v24;
	char preserved_path_tail[2048];
	unsigned int v26;
	int v27;
	int v28;
	unsigned int* v29;

	float distance_work;
	float delta_y;
	float delta_z;
	unsigned int v34;
	unsigned int scene_supermap;
	int grid_search_radius;
	int scene_context_index;
	char coordinate_found;
	short path_search_status;
	int v6;
	unsigned char* blocker_flag_cursor;
	unsigned int v8;
	unsigned char* path_point_cursor;
	v27 = character;
	v13 = 0;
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
		(int) &v15,
		(int) &v14
	);
	v28 = ((int) ch_PathGridMap);
	if (*(int**) (v27 + 0x124)) {
		ch_WorldToGridCoordinates((float*) v28, (float*) (**(int**) (v27 + 0x124) + 0x4c), &v17, &v16);
	}
	ch_WorldToGridCoordinates((float*) v28, (float*) (*(int*) (v27 + 0x34) + 0x4c), &v19, &v18);
	v26 = 0;
	if (blocker_count <= 0) {
		goto label_ret0;
	}
	for (v24 = blockers; (int) v26 < blocker_count;) {
		if (v13 & 1) {
			goto label_40892d;
		}
		{
			v10 = 0;
			blocker_flag_cursor = (unsigned char*) (v27 + 0x94);
			v28 = *v24;
			v6 = *(int*) (v28 + 0x128);
			do {
				if ((*(int*) &blocker_flag_cursor[-4] == v28) && (*blocker_flag_cursor & 1)) {
					break;
				}
				v10 += 1;
				blocker_flag_cursor = &blocker_flag_cursor[8];
			} while (v10 < 0x10);
			ch_CollectCharacterOccupiedCells(scene_supermap, v28, occupied_cells);
			v2 = 0;
			v11 = occupied_cells;
			do {
				v8 = v11[2];
				if (!v8) {
					goto label_40890a;
				}
				if (v8 & 2) {
					if (*v11 == v15 && (int*) v11[1] == v14) {
						goto label_408905;
					}
				}
				else {
					if (v8 & 1) {
						v8 = *v11;
						if ((v8 != v19) || (v11[1] != v18)) {
							if ((v8 != v15) || ((int*) v11[1] != v14)) {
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
						v13 = 5;
						goto label_40890a;
					}
					if (v8 & 8) {
						v8 = *v11;
						if ((v8 != v15) || ((int*) v11[1] != v14)) {
						label_40874a:
							if (v8 == v17 && v16 == v11[1]) {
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
								if ((*(int*) (*v24 + v10) == v27) && (*(unsigned char*) (*v24 + 4 + v10) & 2)) {
									v13 = 1;
									goto label_40875f;
								}
								v10 += 8;
							} while (v10 < 0x110);
							v10 = *(int*) (v27 + 0x34);
							distance_work = *(float*) (v10 + 0x4c) - *(float*) (**(int**) (*v24 + 0x124) + 0x4c);
							delta_y = *(float*) (v10 + 0x50) - *(float*) (**(int**) (*v24 + 0x124) + 0x50);
							delta_z = *(float*) (v10 + 0x54) - *(float*) (**(int**) (*v24 + 0x124) + 0x54);
							distance_work = sqrt(distance_work * distance_work + delta_y * delta_y + delta_z * delta_z);
							distance_work *= 0.01f;
							distance_work *= flt_0_5;
							*(float*) (v27 + 0x1a4) = distance_work;
							if (flt_1_0 < distance_work) {
								distance_work = flt_1_0;
							}
							*(float*) (v27 + 0x1a4) = distance_work;
							v13 = 2;
						}
					}
				}
			label_40875f:
				v2 += 1;
				v11 = &v11[3];
			} while (v2 < 0x20);
			goto label_40890a;
		}
		while (1) {
			if ((*(int*) (*v24 + v28) == v27) && (*(unsigned char*) (*v24 + 4 + v28) & 2)) {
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
		distance_work = *(float*) (v28 + 0x4c) - *(float*) (*(int*) (*v24 + 0x34) + 0x4c);
		delta_y = *(float*) (v28 + 0x50) - *(float*) (*(int*) (*v24 + 0x34) + 0x50);
		delta_z = *(float*) (v28 + 0x54) - *(float*) (*(int*) (*v24 + 0x34) + 0x54);
		distance_work = sqrt(distance_work * distance_work + delta_y * delta_y + delta_z * delta_z);
		distance_work *= 0.01f;
		distance_work *= flt_0_5;
		*(float*) (v27 + 0x1a4) = distance_work;
		if (flt_1_0 < distance_work) {
			distance_work = flt_1_0;
		}
		*(float*) (v27 + 0x1a4) = distance_work;
		v13 = 2;
	label_40890a:
		v26 += 1;
		v24 = &v24[1];
	}
	goto label_40892d;
label_408905:
	v13 = 1;
	goto label_40890a;
label_40892d:
	if (!v13) {
		goto label_ret0;
	}
	v6 = blocker_count;
	v29 = (unsigned int*) (v27 + 0x90);
	for (v28 = 0; v28 < 0x20; v28 += 1) {
		v29[v28] = 0;
	}
	v2 = 0;
	v11 = (unsigned int*) (v27 + 0x94);
	do {
		v8 = blockers[v2];
		*v11 = v13;
		v11[-1] = v8;
		v2 += 1;
		v11 = &v11[2];
	} while (v2 < v6);
	if (!(v13 & 1)) {
		goto label_ret0;
	}
	if (*(float*) (v27 + 0x1a4) < 0.5) {
		*(unsigned int*) (v27 + 0x1a4) = 0x3f000000;
	}
	v26 = 0;
	do {
		v28 = *(int*) (blockers[v26] + 0x128);
		if (((v28) && (*(char*) (v28 + 9) == '-')) && ((*(int*) (v28 + 0xf4) && (*(int*) (v28 + 0x154) == -1)))) {
			v27 = grid_search_radius;
			if (v27 > 3) {
				v27 = 3;
			}
			if (*(int*) (blockers[v26] + 0x124)) {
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
				v34 = *(unsigned char*) (*(int*) (v28 + 0xf4) + v6 * 2);
				v23 = (int*) v34;
				v22 = *(unsigned char*) (*(int*) (v28 + 0xf4) + 1 + v6 * 2);
				if (v6 == *(int*) (v28 + 0xf0) - 1) {
					ch_MarkGridDiamond(v23, v22, scene_context_index, 0xd, v27);
				}
				else {
					ch_MarkGridDiamond(v23, v22, scene_context_index, 1, v27);
				}
				v6 = v6 + 1;
			}
		}
		v26 += 1;
	} while ((int) v26 < blocker_count);
	v28 = 0;
	do {
		v13 = scene_supermap;
		v27 = blockers[v28];
		v6 = *(int*) (v27 + 0x128);
		if ((((v6) && (*(char*) (v6 + 9) == '-')) && (*(int*) (v6 + 0xf4))) && (*(int*) (v6 + 0x154) == -1)) {
			coordinate_found =
				d3sm_3D2SuperMap(scene_supermap, *(int*) (v27 + 0x34) + 0x4c, &v23, &v22, sampled_height_bytes);
			if (coordinate_found) {
				ch_MarkGridDiamond(v23, v22, scene_context_index, 0, grid_search_radius);
			}
			if ((*(int**) (blockers[v28] + 0x124)) && (coordinate_found = d3sm_3D2SuperMap(
														   scene_supermap,
														   **(int**) (blockers[v28] + 0x124) + 0x4c,
														   &v23,
														   &v22,
														   sampled_height_bytes
													   ),
													   coordinate_found)) {
				v34 = 0;
				v27 = grid_search_radius;
				ch_MarkGridDiamond(v23, v22, scene_context_index, v34, v27 * 2);
			}
		}
		else {
			coordinate_found =
				d3sm_3D2SuperMap(scene_supermap, *(int*) (v27 + 0x34) + 0x4c, &v23, &v22, sampled_height_bytes);
			v27 = grid_search_radius;
			if (coordinate_found) {
				v10 = grid_search_radius;
				if (v10 > 9) {
					v10 = 9;
				}
				if ((v6) && (*(int*) (v6 + 0x154) != -1)) {
					v34 = 0;
				}
				else {
					v34 = 0xd;
				}
				ch_MarkGridDiamond(v23, v22, scene_context_index, v34, v10);
			}
			if ((*(int**) (blockers[v28] + 0x124)) &&
				(v6 = **(int**) (blockers[v28] + 0x124),
				 d3sm_3D2SuperMap(v13, v6 + 0x4c, &v23, &v22, sampled_height_bytes))) {
				v34 = 0xd;
				ch_MarkGridDiamond(v23, v22, scene_context_index, v34, v27 * 2);
			}
		}
		v28 += 1;
		if (blocker_count <= v28) {
			v28 = *(int*) (character + 0x128);
			coordinate_found = d3sm_3D2SuperMap(
				scene_supermap,
				*(int*) (*(int*) (v28 + 0x14) + 0x34) + 0x4c,
				&v24,
				&v15,
				sampled_height_bytes
			);
			if (!coordinate_found) {
				goto label_ret0;
			}
			v2 = *(int*) (v28 + 0xf0) + -1;
			v6 = *(int*) (v28 + 0xf8) + 0x10;
			if (v6 < v2) {
				v2 = v6;
			}
			v6 = v2 + 1;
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
			v34 = *(unsigned char*) (*(int*) (v28 + 0xf4) + v2 * 2);
			v23 = (int*) v34;
			v22 = *(unsigned char*) (*(int*) (v28 + 0xf4) + 1 + v2 * 2);
			if ((*(int*) (character + 0x88) == (int) d3_Universes) || (v27 = 2, d3_CurrentFloor)) {
				v27 = 5;
			}
			coordinate_found = ch_FindWalkableCell(
				(char*) scene_supermap,
				(float*) (*(int*) (character + 0x34) + 0x4c),
				(float*) (v28 + 0x144),
				(int) v23,
				v22,
				(int*) &v14,
				&v26,
				grid_search_radius * v27,
				*(unsigned int*) (v28 + 0x160) | 1
			);
			v13 = scene_supermap;
			if (!coordinate_found) {
				ch_RestoreGridRegion(scene_supermap);
				return -1;
			}
			v23 = v14;
			v22 = v26;
			(*(int*) (CH_PATH_RESULT + 8)) = CH_PATH_STORAGE;
			(*(int*) (CH_PATH_RESULT + 4)) = 0x200;
			if (*(int*) (*(int*) (scene_supermap + 0x24) +
						 (int) (*(int*) (scene_supermap + 0x20) * v15 + (int) v24) * 0x1c) == 0xd) {
				if ((*(int*) (character + 0x88) == (int) d3_Universes) || (v27 = 2, d3_CurrentFloor)) {
					v27 = 5;
				}
				coordinate_found = ch_FindWalkableCell(
					(char*) scene_supermap,
					(float*) (*(int*) (character + 0x34) + 0x4c),
					(float*) (v28 + 0x144),
					(int) v24,
					v15,
					(int*) &v14,
					&v26,
					grid_search_radius * v27,
					*(unsigned int*) (v28 + 0x160) | 1
				);
				if (coordinate_found) {
					v24 = v14;
					v15 = v26;
				}
			}
			v8 = *(unsigned char*) (character + 0x240);
			path_search_status = FindPath(CH_PATH_RESULT, v13, v24, v15, v23, v22, v8);
			v27 = (*(int*) CH_PATH_RESULT);
			if (path_search_status == -1) {
				ch_RestoreGridRegion(v13);
				return -1;
			}
			if (*(int*) (v28 + 0xf4)) {
				m_FreeTracked(*(int*) (v28 + 0xf4));
				*(unsigned int*) (v28 + 0xf4) = 0;
			}
			v34 = m_alloc((v27 + v10) * 2, str_ch_GetNewPath);
			*(unsigned int*) (v28 + 0xf4) = v34;
			v16 = ch_DownsamplePath(character, CH_PATH_RESULT, v34, v13);
			v27 = 0;
			v6 = v16 * 2;
			while (v27 < v10) {
				*(char*) (v6 + *(int*) (v28 + 0xf4)) = preserved_path_tail[v27 * 2];
				v27 += 1;
				*(char*) (*(int*) (v28 + 0xf4) + 1 + v6) = preserved_path_tail[v27 * 2 - 1];
				v6 += 2;
			}
			*(unsigned int*) (v28 + 0xf0) = v16 + v10;
			*(unsigned int*) (v28 + 0xf8) = 0;
			*(unsigned int*) (v28 + 0xfc) = 0xffffffff;
			v34 = *(unsigned char*) (*(int*) (v28 + 0xf4) + -2 + (v16 + v10) * 2);
			v23 = (int*) v34;
			v22 = *(unsigned char*) (*(int*) (v28 + 0xf4) + -1 + *(int*) (v28 + 0xf0) * 2);
			path_end_position = (float*) (v28 + 0x124);
			d3_GridPointToWorld(v13, v23, v22, path_end_position);
			v27 = *(int*) (v28 + 0xf0);
			*path_end_position = (*(float*) CH_PATH_OFFSET_X) + *path_end_position;
			*(float*) (v28 + 0x128) = (*(float*) CH_PATH_OFFSET_Y) + *(float*) (v28 + 0x128);
			*(float*) (v28 + 300) = (*(float*) CH_PATH_OFFSET_Z) + *(float*) (v28 + 300);
			if (((2 <= v27) &&
				 (v6 = *(int*) (v28 + 0xf4), *(char*) (v6 + -2 + v27 * 2) == *(char*) (v6 + -4 + v27 * 2))) &&
				(*(char*) (v6 + -1 + v27 * 2) == *(char*) (v6 + -3 + v27 * 2))) {
				*(int*) (v28 + 0xf0) = v27 + -1;
			}
			ch_RestoreGridRegion(v13);
			*(char*) (character + 0x8e) = 4;
			if ((v24 == v23) && (v15 == v22)) {
				return -2;
			}
			return v16;
		}
	} while (1);
label_ret0:
	return 0;
}
