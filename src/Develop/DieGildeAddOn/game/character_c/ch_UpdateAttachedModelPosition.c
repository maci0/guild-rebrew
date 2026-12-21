/* clang-format off */
#include "Develop/Units/vfs/vfs.h"
#include "Develop/Units/d3/d3sm_map_record.h"
/* clang-format on */
#ifndef REBREW_SERVER
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_script.h"
/* clang-format on */
#endif
void d3_SetNodePosition(char*, int*);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_ground.h"
/* clang-format on */
#ifdef REBREW_GOLD
void d3_UpdateObjectLighting(char*);
#endif
/* clang-format off */
#include <stdio.h>
#include <string.h>
#include "../ch_motion.h"

#include "../../../Units/d3/d3_object.h"
/* clang-format on */

#ifdef REBREW_GOLD
#define d3_GetContextIndex d3_GetSceneContextIndex
#define ch_EnsureCharacterMeshes ch_EnsureCharacterMeshes
#define ch_RunAnimationScript ch_RunAnimationScript
#endif

int d3_GetContextIndex(void*);
void ch_EnsureCharacterMeshes(char*);
char* ch_CreateQueuedAction(char*, void (*)(), unsigned char, int, ...);
void evt_LogScriptError(char*, int, const char*);

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <math.h>
/* clang-format on */

char* d3sm_GetObjectSuperMap(char*);
/* clang-format off */
#include "Develop/Units/d3/client_scene_transform.h"
/* clang-format on */
void d3_SetObjectRotation(char*, float*);
char d3sm_3D2SuperMap(char*, float*, int*, int*, float*);
void d3_GetFloorHeight(char*, float*, int, int*, int*, float*);
/* clang-format off */
#include "../../../Units/d3/d3_animation.h"

#include "../../../Units/d3/d3_camera.h"
/* clang-format on */

char d3_SetObjectVisible(char*, char);

int d3_RemoveObjectAnim(char*);

D3_OBJECT* d3_CreateSceneModelObject(D3_OBJECT*, float*, float*, char*);
void d3_InvalidateSubTreeFlags(char*, int);
void ch_PreloadCharacterMotions(char*, int, ...);

/* clang-format off */
#include <stdarg.h>
#include "../ch_queue.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/client_scene_loader.h"
/* clang-format on */

#ifdef REBREW_GOLD
#define ch_UNIVERSE_STRIDE 0x3e0
#else
#define ch_UNIVERSE_STRIDE 0x3dc
#endif

#undef ch_UNIVERSE_STRIDE
/* ADDRESS: GOLDDETL 0x00403350 */
/* ADDRESS: GOLDDE 0x00403620 */
void ch_UpdateAttachedModelPosition(char* obj, unsigned char force)
{
	char* model;
	char* attachment;
	char* map;
	float position[4];
	float relative[4];
	float rotation[3];
	float dx, dy, dz;
	float distance;
	float scale;
	float angle;
	float height;
	float overlay_height;
	int col, row;
	int cell;

	model = *(char**) (obj + 0x34);
	map = d3sm_GetObjectSuperMap(obj);
	if (*(char**) (obj + 0x124) == 0) {
		return;
	}
	attachment = **(char***) (obj + 0x124);
	if (CompareVector3WithinTolerance((float*) (model + 0x4c), (float*) (*(char**) (obj + 0x124) + 4), 0.01f) &&
		!force) {
		return;
	}
	position[0] = *(float*) (*(char**) (obj + 0x34) + 0x78) + *(float*) (*(char**) (obj + 0x34) + 0x4c);
	position[1] = *(float*) (*(char**) (obj + 0x34) + 0x7c) + *(float*) (*(char**) (obj + 0x34) + 0x50);
	position[2] = *(float*) (*(char**) (obj + 0x34) + 0x80) + *(float*) (*(char**) (obj + 0x34) + 0x54);
	dx = position[0] - *(float*) (*(char**) (obj + 0x124) + 4);
	dy = position[1] - *(float*) (*(char**) (obj + 0x124) + 8);
	dz = position[2] - *(float*) (*(char**) (obj + 0x124) + 12);
	distance = sqrt(dz * dz + dy * dy + dx * dx);
	position[0] = (*(float*) (attachment + 0x19c) + *(float*) (attachment + 0x18c)) * flt_0_0 +
				  distance * *(float*) (attachment + 0x1ac);
	position[1] = (*(float*) (attachment + 0x1a0) + *(float*) (attachment + 0x190)) * flt_0_0 +
				  distance * *(float*) (attachment + 0x1b0);
	position[2] = (*(float*) (attachment + 0x1a4) + *(float*) (attachment + 0x194)) * flt_0_0 +
				  distance * *(float*) (attachment + 0x1b4);
	relative[0] = position[0] + *(float*) (attachment + 0x4c);
	relative[1] = position[1] + *(float*) (attachment + 0x50);
	relative[2] = position[2] + *(float*) (attachment + 0x54);
	position[0] = *(float*) (model + 0x4c) - relative[0];
	position[1] = *(float*) (model + 0x50) - relative[1];
	position[2] = *(float*) (model + 0x54) - relative[2];
	scale = 70.0f / (float) sqrt(position[2] * position[2] + position[1] * position[1] + position[0] * position[0]);
	relative[0] = position[0] * scale;
	relative[1] = position[1] * scale;
	relative[2] = position[2] * scale;
	position[0] = *(float*) (model + 0x4c) - relative[0];
	position[1] = *(float*) (model + 0x50) - relative[1];
	position[2] = *(float*) (model + 0x54) - relative[2];
	d3_SetNodePosition(attachment, (int*) position);
	angle = -(6.2831855f - d3_ComputeYawToTarget(attachment, (float*) (model + 0x4c)));
	*(int*) &rotation[0] = *(int*) (attachment + 0x84);
	*(int*) &rotation[1] = *(int*) (attachment + 0x88);
	*(int*) &rotation[2] = *(int*) (attachment + 0x8c);
	rotation[1] += angle;
	d3_SetObjectRotation(attachment, rotation);
	if (d3sm_3D2SuperMap(map, (float*) (attachment + 0x4c), &col, &row, &height)) {
		cell = *(int*) (((D3SM_MAP_RECORD*) map)->f_24.p + (((D3SM_MAP_RECORD*) map)->f_20 * row + col) * 0x1c);
		if ((cell == 0 || cell == 13) && *(char**) (*(char**) (obj + 0x88) + 0xac) == 0) {
			goto cache_position;
		}
		if (*(char**) (*(char**) (obj + 0x88) + 0xac) != 0) {
			d3_GetFloorHeight(
				*(char**) (*(char**) (obj + 0x88) + 0xac),
				(float*) (attachment + 0x4c),
				1,
				&col,
				&row,
				&overlay_height
			);
		}
		if (cell == 0 || cell == 13 || !(overlay_height - height < -5.0)) {
			height = overlay_height;
		}
		if (!d3_GetContextIndex(*(char**) (obj + 0x88))) {
			height += 3.0f;
		}
		if (force) {
			*(float*) (attachment + 0x50) = height;
		}
		else {
			*(float*) (attachment + 0x50) += (height - *(float*) (attachment + 0x50)) * 0.25f;
		}
	}
	d3_SetNodePosition(attachment, (int*) (attachment + 0x4c));
cache_position:
	*(int*) (*(char**) (obj + 0x124) + 4) = *(int*) (model + 0x4c);
	*(int*) (*(char**) (obj + 0x124) + 8) = *(int*) (model + 0x50);
	*(int*) (*(char**) (obj + 0x124) + 12) = *(int*) (model + 0x54);
}
