extern char d3_Universes[];
extern int ch_UpdateTime;
extern char flt_64_0[];
extern char d3_ActiveScene[];
static const float flt_30_0 = 30.0f;
static const float flt_15_0_alt = 15.0f;
static const double dbl_3_0 = 3.0;
static const float flt_50_0 = 50.0f;
extern float g_662918;
extern char ch_SceneDebugSwitch;
extern float ch_WalkPathWorldOffset[3];
static const float flt_24_0 = 24.0f;
extern float g_662924;
static const float flt_45_0 = 45.0f;
static const float flt_75_0 = 75.0f;
#include <math.h>
#include <string.h>

extern void ch_FinishAni(void*);
/* Keep the native declaration order. */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/DieGildeAddOn/game/ch_ground.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern void d3_SetNodePosition(int, void*);
extern float d3_ComputeYawToTarget(int, float*);
int CompareVector3WithinTolerance(float* a, float* b, float eps);
extern char d3_GridPointToWorld(void*, int, int, float*);

/* ADDRESS: GOLDTL 0x00409c90 */
/* ADDRESS: GOLDDETL 0x00408b90 */
/* ADDRESS: GOLDDE 0x00408e60 */
unsigned int ch_UpdateWalkOnPath(int walk_action, int supermap)
{
	char* eventEntry;
	char* supermap_or_scene_object;
	char* character;
	char buffer[64];
	int nearby_count_or_replan_result_or_scene_object;
	int path_point_index;
	float delay_or_x_delta_or_distance;
	float ct;
	float delay_or_y_delta_or_world_offset;
	float z_delta;
	float* waypoint_world_position;

	eventEntry = (char*) walk_action;
	supermap_or_scene_object = (char*) supermap;
	character = *(char**) (eventEntry + 0x14);
	if (*(unsigned char*) (character + 0x8e) >= 1) {
		goto Lafter;
	}
	if (!(*(unsigned char*) (character + 4) & 1)) {
		goto Lafter;
	}
	if (*(int*) (character + 0x70) != 0 && (*(unsigned char*) (*(int*) (character + 0x70) + 0x74) & 8)) {
		goto Lafter;
	}
	if (*(int*) &d3_ActiveScene != *(int*) (character + 0x88) && *(int*) (character + 0x88) != (int) &d3_Universes) {
		goto Lafter;
	}
	nearby_count_or_replan_result_or_scene_object = ch_FindNearbyWalkers(character, (char**) buffer);
	if (!nearby_count_or_replan_result_or_scene_object) {
		goto Lafter;
	}
	nearby_count_or_replan_result_or_scene_object =
		ch_ReplanBlockedPath((int) character, nearby_count_or_replan_result_or_scene_object, (int*) buffer);
	if (nearby_count_or_replan_result_or_scene_object > 0) {
		if (!*(int*) (character + 0x70)) {
			goto Lafter;
		}
		if (*(int*) (character + 4) & 8) { /* NOLINT(bugprone-branch-clone): preserve the measured two-branch layout. */
			delay_or_x_delta_or_distance = *&flt_30_0;
		}
		else if (*(int*) (character + 4) & 0x10) {
			delay_or_x_delta_or_distance = *&flt_30_0;
		}
		else {
			delay_or_x_delta_or_distance = *&flt_15_0_alt;
		}
		if (*(int*) (*(int*) (character + 0x88) + 0xac)) {
			delay_or_x_delta_or_distance = (delay_or_x_delta_or_distance * *&dbl_3_0);
		}
		delay_or_y_delta_or_world_offset = *&flt_50_0 / *(float*) (supermap_or_scene_object + 0x10);
		ct = *&g_662918;
		if (ct < delay_or_y_delta_or_world_offset) {
			delay_or_y_delta_or_world_offset = delay_or_x_delta_or_distance;
		}
		*(float*) (*(int*) (character + 0x70) + 0x5c) = delay_or_y_delta_or_world_offset + delay_or_x_delta_or_distance;
		*(unsigned char*) (*(int*) (character + 0x70) + 0x74) =
			*(unsigned char*) (*(int*) (character + 0x70) + 0x74) | 2;
		*(unsigned char*) (*(int*) (character + 0x70) + 0x74) =
			*(unsigned char*) (*(int*) (character + 0x70) + 0x74) & 0xf7;
		*(unsigned char*) (*(int*) (character + 0x70) + 0x74) =
			*(unsigned char*) (*(int*) (character + 0x70) + 0x74) | 4;
		*(unsigned char*) (*(int*) (character + 0x70) + 0x6d) =
			*(unsigned char*) (*(int*) (character + 0x70) + 0x6d) & 0xdf;
		nearby_count_or_replan_result_or_scene_object = *(int*) (*(int*) (eventEntry + 0x14) + 0x34);
		delay_or_x_delta_or_distance =
			*(float*) (nearby_count_or_replan_result_or_scene_object + 0x4c) - *(float*) (eventEntry + 0x124);
		delay_or_y_delta_or_world_offset =
			*(float*) (nearby_count_or_replan_result_or_scene_object + 0x50) - *(float*) (eventEntry + 0x128);
		z_delta = *(float*) (nearby_count_or_replan_result_or_scene_object + 0x54) - *(float*) (eventEntry + 0x12c);
		delay_or_x_delta_or_distance = sqrt(
			delay_or_x_delta_or_distance * delay_or_x_delta_or_distance +
			delay_or_y_delta_or_world_offset * delay_or_y_delta_or_world_offset + z_delta * z_delta
		);
		*(float*) (eventEntry + 0x10c) = delay_or_x_delta_or_distance;
	}
	else if (nearby_count_or_replan_result_or_scene_object == -1) {
		if (*(int*) (character + 0x70)) {
			*(int*) (*(int*) (character + 0x70) + 0x60) = 0x3c23d70a;
		}
		*(int*) (eventEntry + 0x154) = *(int*) &ch_UpdateTime;
		return 0;
	}
	else if (nearby_count_or_replan_result_or_scene_object == -2) {
		ch_FinishAni(character);
		if (ch_SceneDebugSwitch) {
			*(unsigned char*) (*(int*) (eventEntry + 0x14) + 0x8c) |= 8;
		}
		if (*(int*) (eventEntry + 0xf4)) {
			m_FreeTracked(*(void**) (eventEntry + 0xf4));
			*(int*) (eventEntry + 0xf4) = 0;
		}
		ch_RemoveQueueEntry(eventEntry);
		return 0;
	}
Lafter:
	if (*(int*) (eventEntry + 0xf8) &&
		(!*(int*) (character + 0x70) || !(*(unsigned char*) (*(int*) (character + 0x70) + 0x74) & 8))) {
		return 1;
	}
	if (*(unsigned char*) (eventEntry + 0x160) & 8) {
		if (*(int*) (eventEntry + 0xf8) % 4 == 0) {
			if (!CompareVector3WithinTolerance(
					(void*) (eventEntry + 0x134),
					(void*) (*(int*) (*(int*) (eventEntry + 0x110) + 0x34) + 0x4c),
					70.0f
				)) {
				ch_BuildWalkPathBuffer((int) eventEntry);
			}
		}
	}
	++*(int*) (eventEntry + 0xf8);
	if (*(unsigned char*) (character + 0x8e) > 0) {
		if (--*(unsigned char*) (character + 0x8e) == 0) {
			memset((character + 0x90), 0, 0x80);
		}
	}
	path_point_index = *(int*) (eventEntry + 0xf8);
	if (path_point_index >= *(int*) (eventEntry + 0xf0)) {
		if (*(int*) (eventEntry + 0xf4)) {
			m_FreeTracked(*(void**) (eventEntry + 0xf4));
			*(int*) (eventEntry + 0xf4) = 0;
		}
		if (*(unsigned int*) (eventEntry + 0x160) & 0x10) {
			if (*(int*) (character + 0x88) == (int) &d3_Universes && *(unsigned char*) (eventEntry + 0x158) > 4) {
				*(unsigned int*) (eventEntry + 0x160) = *(unsigned int*) (eventEntry + 0x160) & 0xffffffef;
			}
			if (!CompareVector3WithinTolerance(
					(void*) (*(int*) (character + 0x34) + 0x4c),
					(void*) (eventEntry + 0x144),
					5.0f
				)) {
				delay_or_x_delta_or_distance = *(float*) (eventEntry + 0x144);
				*(float*) (eventEntry + 0x124) = delay_or_x_delta_or_distance;
				*(int*) (eventEntry + 0x128) = *(int*) (eventEntry + 0x148);
				*(int*) (eventEntry + 0x12c) = *(int*) (eventEntry + 0x14c);
				*(float*) (*(int*) (character + 0x70) + 0x4c) = delay_or_x_delta_or_distance;
				*(int*) (*(int*) (character + 0x70) + 0x50) = *(int*) (eventEntry + 0x128);
				*(int*) (*(int*) (character + 0x70) + 0x54) = *(int*) (eventEntry + 0x12c);
				supermap_or_scene_object = *(char**) (*(int*) (eventEntry + 0x14) + 0x34);
				delay_or_x_delta_or_distance =
					*(float*) (supermap_or_scene_object + 0x4c) - *(float*) (eventEntry + 0x124);
				delay_or_y_delta_or_world_offset =
					*(float*) (supermap_or_scene_object + 0x50) - *(float*) (eventEntry + 0x128);
				z_delta = *(float*) (supermap_or_scene_object + 0x54) - *(float*) (eventEntry + 0x12c);
				*(int*) (eventEntry + 0x108) = 0xbf800000;
				delay_or_x_delta_or_distance = sqrt(
					delay_or_x_delta_or_distance * delay_or_x_delta_or_distance +
					delay_or_y_delta_or_world_offset * delay_or_y_delta_or_world_offset + z_delta * z_delta
				);
				*(float*) (eventEntry + 0x10c) = delay_or_x_delta_or_distance;
				*(int*) (*(int*) (character + 0x70) + 0x5c) = 0x40a00000;
				*(unsigned char*) (*(int*) (character + 0x70) + 0x74) =
					*(unsigned char*) (*(int*) (character + 0x70) + 0x74) | 2;
				*(unsigned char*) (*(int*) (character + 0x70) + 0x74) =
					*(unsigned char*) (*(int*) (character + 0x70) + 0x74) & 0xf7;
				*(unsigned char*) (*(int*) (character + 0x70) + 0x6d) =
					*(unsigned char*) (*(int*) (character + 0x70) + 0x6d) & 0xdf;
				++*(unsigned char*) (eventEntry + 0x158);
				return 0;
			}
			d3_SetNodePosition(*(int*) (character + 0x34), (eventEntry + 0x144));
			ch_PlaceOnGround(character, 1);
		}
		ch_FinishAni(character);
		if (ch_SceneDebugSwitch) {
			*(unsigned char*) (*(int*) (eventEntry + 0x14) + 0x8c) |= 8;
		}
		ch_RemoveQueueEntry(eventEntry);
		return 0;
	}
	waypoint_world_position = (float*) (eventEntry + 0x124);
	d3_GridPointToWorld(
		supermap_or_scene_object,
		*(unsigned char*) (*(int*) (eventEntry + 0xf4) + path_point_index * 2),
		*(unsigned char*) (*(int*) (eventEntry + 0xf4) + 1 + path_point_index * 2),
		waypoint_world_position
	);
	delay_or_y_delta_or_world_offset = *(float*) &ch_WalkPathWorldOffset;
	*waypoint_world_position = delay_or_y_delta_or_world_offset + *waypoint_world_position;
	delay_or_y_delta_or_world_offset = *(float*) ((int) &ch_WalkPathWorldOffset + 0x4);
	*(float*) (eventEntry + 0x128) = delay_or_y_delta_or_world_offset + *(float*) (eventEntry + 0x128);
	delay_or_y_delta_or_world_offset = *(float*) ((int) &ch_WalkPathWorldOffset + 0x8);
	*(float*) (eventEntry + 0x12c) = delay_or_y_delta_or_world_offset + *(float*) (eventEntry + 0x12c);
	*(float*) (eventEntry + 0x108) = d3_ComputeYawToTarget(*(int*) (character + 0x34), waypoint_world_position);
	nearby_count_or_replan_result_or_scene_object = *(int*) (*(int*) (eventEntry + 0x14) + 0x34);
	delay_or_x_delta_or_distance =
		*(float*) (nearby_count_or_replan_result_or_scene_object + 0x4c) - *waypoint_world_position;
	delay_or_y_delta_or_world_offset =
		*(float*) (nearby_count_or_replan_result_or_scene_object + 0x50) - *(float*) (eventEntry + 0x128);
	z_delta = *(float*) (nearby_count_or_replan_result_or_scene_object + 0x54) - *(float*) (eventEntry + 0x12c);
	delay_or_x_delta_or_distance = sqrt(
		delay_or_x_delta_or_distance * delay_or_x_delta_or_distance +
		delay_or_y_delta_or_world_offset * delay_or_y_delta_or_world_offset + z_delta * z_delta
	);
	*(float*) (eventEntry + 0x10c) = delay_or_x_delta_or_distance;
	if (*(int*) (character + 0x70)) {
		if (*(int*) (eventEntry + 0xf8) >= *(int*) (eventEntry + 0xf0) - 1 && *(int*) (eventEntry + 0xf0) > 1) {
			if (*(int*) (character + 4) & 8) {
				delay_or_x_delta_or_distance = *&flt_24_0;
			}
			else if (*(int*) (character + 4) & 0x10) {
				delay_or_x_delta_or_distance = *(float*) &flt_64_0;
			}
			else {
				delay_or_x_delta_or_distance = *&g_662924;
			}
		}
		else if (*(int*) (character + 4) & 8) {
			delay_or_x_delta_or_distance = *&flt_45_0;
		}
		else if (*(int*) (character + 4) & 0x10) {
			delay_or_x_delta_or_distance = *&flt_75_0;
		}
		else {
			delay_or_x_delta_or_distance = *&flt_15_0_alt;
		}
		if (*(int*) (*(int*) (character + 0x88) + 0xac)) {
			delay_or_x_delta_or_distance = (delay_or_x_delta_or_distance * *&dbl_3_0);
		}
		*(int*) (*(int*) (character + 0x70) + 0x4c) = *(int*) waypoint_world_position;
		*(int*) (*(int*) (character + 0x70) + 0x50) = *(int*) (eventEntry + 0x128);
		*(int*) (*(int*) (character + 0x70) + 0x54) = *(int*) (eventEntry + 0x12c);
		*(float*) (*(int*) (character + 0x70) + 0x5c) = delay_or_x_delta_or_distance;
		*(unsigned char*) (*(int*) (character + 0x70) + 0x74) =
			*(unsigned char*) (*(int*) (character + 0x70) + 0x74) | 2;
		*(unsigned char*) (*(int*) (character + 0x70) + 0x74) =
			*(unsigned char*) (*(int*) (character + 0x70) + 0x74) & 0xf7;
		*(unsigned char*) (*(int*) (character + 0x70) + 0x6d) =
			*(unsigned char*) (*(int*) (character + 0x70) + 0x6d) & 0xdf;
	}
	return 1;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Generated by the text lead pass. */
#pragma data_seg(".text")
