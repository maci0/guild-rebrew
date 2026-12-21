void d3_TransformPoint(char*, char*, float*);
float d3_ComputeYawToTarget(void*, float*);
void d3_WrapEulerAnglesPi(float*, float*, float*, float*);

#include "Develop/DieGildeAddOn/game/ch_queue.h"

/* Starts a turn-towards event: queues a turn by the angle between the
 * character and the event's target object. */
/* ADDRESS: GOLD 0x00406210 */
/* ADDRESS: GOLDTL 0x00406db0 */
/* ADDRESS: GOLDDETL 0x00405f50 */
/* ADDRESS: GOLDDE 0x00406210 */
void ch_ExecTurnTowards(char* ev)
{
	char* actor;
	char* target;
	float yaw_radians;
	float turn_angles[3];
	float wrapped_rotation[3];
	float wrapped_turn[3];
	float target_position[4];

	target = *(char**) (ev + 0x30);
	actor = *(char**) (ev + 0x14);
	d3_TransformPoint(target, target + 0x4c, target_position);
	yaw_radians = d3_ComputeYawToTarget(*(void**) (actor + 0x34), target_position);
	turn_angles[1] = yaw_radians;
	turn_angles[0] = 0.0f;
	turn_angles[2] = 0.0f;
	d3_WrapEulerAnglesPi(turn_angles, (float*) (*(char**) (actor + 0x34) + 0x84), wrapped_turn, wrapped_rotation);
	turn_angles[0] += *(float*) (*(char**) (actor + 0x34) + 0x84);
	turn_angles[1] += *(float*) (*(char**) (actor + 0x34) + 0x88);
	turn_angles[2] += *(float*) (*(char**) (actor + 0x34) + 0x8c);
	ch_InsertAction(actor, ev, 7, (int) (yaw_radians * 57.2957763671875f), 0);
	ch_RemoveQueueEntry(ev);
}
