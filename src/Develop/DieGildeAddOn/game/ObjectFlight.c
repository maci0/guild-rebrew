#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_ObjectFlight_Could_not_find_object[];
int evt_LogScriptError(void*, int, char*);
int d3_FindSceneObject(int rootObj, int flags, int matchPtr, int matchName);
void d3_CreateFlightAnimation(int, int, int, int*);

#if defined(REBREW_GOLD)
char* d3_FindSceneObjectGold(char* rootObj, int flags, char* matchPtr, char* matchName);
#define str_ObjectFlight_Could_not_find_object ((char*) 0x5f28d8)
#define OBJECT_FLIGHT_TASK 0x21f8
#define OBJECT_FLIGHT_SCRIPT 0x21d4
#define d3_FindSceneObject(a, b, c, d) ((int) d3_FindSceneObjectGold((char*) (a), (b), (char*) (c), (char*) (d)))
#else
#define OBJECT_FLIGHT_TASK 0x2200
#define OBJECT_FLIGHT_SCRIPT 0x21dc
#endif

/* ADDRESS: GOLDTL 0x0040f7c0 */
/* ADDRESS: GOLDDETL 0x0040e5c0 */
int ObjectFlight(
	int* animated_object,
	int* script_duration,
	int* waypoint_name_1,
	int* waypoint_name_2,
	int* waypoint_name_3,
	int* waypoint_name_4,
	int* waypoint_name_5
)
{
	int waypoint_objects[5];
	int waypoint_index;
	int waypoint_count = 0;
	int waiting_script_task;
	int flight_handler;
	int* current_script;

	waiting_script_task = *(int*) ((int) &d3_CameraAnimating + OBJECT_FLIGHT_TASK);
	flight_handler = (int) ObjectFlight;
	if (waiting_script_task != 0 && *(int*) (waiting_script_task + 0x44) == flight_handler) {
		if (*(int*) &*(int*) &d3_CameraAnimating == 0 && *(int*) ((int) &d3_CameraAnimating + 0x4) == 0) {
			return 0;
		}
		*(int*) (*(int*) ((int) &d3_CameraAnimating + OBJECT_FLIGHT_SCRIPT) + 0xc60) = flight_handler;
		return 0;
	}
	current_script = *(int**) ((int) &d3_CameraAnimating + OBJECT_FLIGHT_SCRIPT);
	if (*(int*) ((int) current_script + 0xc84) == 1) {
		*(int*) ((int) current_script + 0xc60) = flight_handler;
		current_script = *(int**) ((int) &d3_CameraAnimating + OBJECT_FLIGHT_SCRIPT);
	}
	if (*animated_object == 0) {
		evt_LogScriptError(
			current_script,
			*(int*) ((int) current_script + 0x118),
			(char*) str_ObjectFlight_Could_not_find_object
		);
		return 0;
	}
	waypoint_objects[0] = d3_FindSceneObject(0, 0x140, 0, *waypoint_name_1);
	waypoint_objects[1] = d3_FindSceneObject(0, 0x140, 0, *waypoint_name_2);
	waypoint_objects[2] = d3_FindSceneObject(0, 0x140, 0, *waypoint_name_3);
	waypoint_objects[3] = d3_FindSceneObject(0, 0x140, 0, *waypoint_name_4);
	waypoint_objects[4] = d3_FindSceneObject(0, 0x140, 0, *waypoint_name_5);
	for (waypoint_index = 0; waypoint_index < 5; waypoint_index++) {
		if (waypoint_objects[waypoint_index] != 0) {
			waypoint_count++;
		}
	}
	d3_CreateFlightAnimation(*animated_object, *script_duration / 0xe, waypoint_count, waypoint_objects);
	return 1;
}
