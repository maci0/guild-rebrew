#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>

char d3_GetObjectBoundingSphere(char*, char*, float*, float*);

#define D3_OBJECT_PICK_MASK_OFFSET 0x224
#define PICK_CONTEXT_REQUIRED_MASK_OFFSET 0x4c

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00448540 */
char d3_PickClosestObjectCallback(char* scene_object, char* pick_context)
{
	float view_center[4];
	float projected_radius;
	float inverse_depth;
	float screen_delta_x;
	float screen_delta_y;
	float distance_squared;
	char* draw_data;
	float* closest_hit_slot;

	if (*(int*) (pick_context + PICK_CONTEXT_REQUIRED_MASK_OFFSET) != 0 &&
		(*(int*) (scene_object + D3_OBJECT_PICK_MASK_OFFSET) &
		 *(int*) (pick_context + PICK_CONTEXT_REQUIRED_MASK_OFFSET)) == 0) {
		return 1;
	}
	draw_data = *(char**) (scene_object + 0x1ec);
	if (draw_data != 0 && (draw_data[0x96d] & 0x40) != 0 && *(int*) (draw_data + 4) == *(int*) (pick_context + 0x48)) {
		return 1;
	}
	if (*(int*) (scene_object + 0x218) == 4 && draw_data == 0) {
		return 1;
	}
	if (d3_GetObjectBoundingSphere(scene_object, *(char**) (pick_context + 0x48), view_center, &projected_radius)) {
		inverse_depth = 1.0f / view_center[2];
		closest_hit_slot = (float*) (pick_context + *(int*) (scene_object + 0x218) * 8);
		projected_radius = d3_ProjectionDist * inverse_depth * projected_radius;
		screen_delta_x = d3_ProjectionDist * view_center[0] * inverse_depth + *(float*) (pick_context + 0x50);
		screen_delta_y = d3_ProjectionScaleY * view_center[1] * inverse_depth + *(float*) (pick_context + 0x54);
		distance_squared = screen_delta_x * screen_delta_x + screen_delta_y * screen_delta_y;
		if (distance_squared < closest_hit_slot[1] && (float) sqrt(distance_squared) < projected_radius) {
			closest_hit_slot[1] = distance_squared;
			*(char**) closest_hit_slot = scene_object;
		}
	}
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x00443b00 */
/* ADDRESS: GOLDDE 0x0043bf50 */
char d3_PickClosestObjectCallback(char* scene_object, char* pick_context)
{
	float view_center[4];
	float projected_radius;
	float inverse_depth;
	float screen_delta_x;
	float screen_delta_y;
	float distance_squared;
	char* draw_data;
	float* closest_hit_slot;

	if (*(int*) (pick_context + PICK_CONTEXT_REQUIRED_MASK_OFFSET) != 0 &&
		(*(int*) (scene_object + D3_OBJECT_PICK_MASK_OFFSET) &
		 *(int*) (pick_context + PICK_CONTEXT_REQUIRED_MASK_OFFSET)) == 0) {
		return 1;
	}
	draw_data = *(char**) (scene_object + 0x1ec);
	if (draw_data != 0 && (draw_data[0x163d] & 0x40) != 0 &&
		*(char**) (draw_data + 4) == *(char**) (pick_context + 0x48)) {
		return 1;
	}
	if (*(int*) (scene_object + 0x218) == 4 && draw_data == 0) {
		return 1;
	}
	if (d3_GetObjectBoundingSphere(scene_object, *(char**) (pick_context + 0x48), view_center, &projected_radius)) {
		inverse_depth = 1.0f / view_center[2];
		closest_hit_slot = (float*) (pick_context + *(int*) (scene_object + 0x218) * 8);
		projected_radius = d3_ProjectionDist * inverse_depth * projected_radius;
		screen_delta_x = d3_ProjectionDist * view_center[0] * inverse_depth + *(float*) (pick_context + 0x50);
		screen_delta_y = d3_ProjectionScaleY * view_center[1] * inverse_depth + *(float*) (pick_context + 0x54);
		distance_squared = screen_delta_x * screen_delta_x + screen_delta_y * screen_delta_y;
		if (distance_squared < closest_hit_slot[1] && (float) sqrt(distance_squared) < projected_radius) {
			closest_hit_slot[1] = distance_squared;
			*(char**) closest_hit_slot = scene_object;
		}
	}
	return 1;
}
#endif
