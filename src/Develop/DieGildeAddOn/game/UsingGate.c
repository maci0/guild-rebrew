#include <stdio.h>
#include <string.h>

/* SIZE 0x3dc */
struct room_4066d0 {
	char* map;
	char pad[0x3d8];
};

extern char tp_ch_PathGrid[];
#include "Develop/DieGildeAddOn/game/game_data.h"

#if !defined(REBREW_GOLD)
int d3_GetContextIndex(int);
#endif
#include "Develop/DieGildeAddOn/game/ch_queue.h"
void d3_SelectSceneContext(int, int);
#if !defined(REBREW_GOLD)
char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
#endif
void d3_TransformPoint(char*, char*, float*);
#if !defined(REBREW_GOLD)
char d3sm_3D2SuperMap(char*, float*, int*, int*, float*);
#endif

#if defined(REBREW_GOLD)
/* Native405bb0..405bbd select the 992-byte Gold scene record. */
#define GATE_SCENE_MAP(room) (((char**) tp_ch_PathGrid)[(room) * 248])
int d3_GetContextIndex(char*);
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
char d3sm_3D2SuperMap(float*, float*, int*, int*, float*);
#define d3_GetContextIndex(object) d3_GetContextIndex((char*) (object))
#define d3sm_3D2SuperMap(map, pos, x, y, height) d3sm_3D2SuperMap((float*) (map), pos, x, y, height)
#else
#define GATE_SCENE_MAP(room) (((struct room_4066d0*) tp_ch_PathGrid)[room].map)
#endif

/* Steps a change-room event: puts the character's exit object into the new
 * room and queues the walk-in events. */
/* ADDRESS: GOLDTL 0x004066d0 */
/* ADDRESS: GOLDDETL 0x00405870 */
/* ADDRESS: GOLDDE 0x00405b30 */
void UsingGate(char* ev)
{
	char* obj;
	char* map;
	char* door;
	char* next;
	int room;
	int saved;
	int col;
	int row;
	float height;
	float pos[4];
	char msg[0x200];

	obj = *(char**) (ev + 0x14);
	if (*(int*) (ev + 0xc) != 0) {
		return;
	}
	saved = d3_CurrentContextIndex;
	room = d3_GetContextIndex(*(int*) (obj + 0x88));
	if (room == *(int*) (ev + 0x170)) {
		ch_RemoveQueueEntry(ev);
		return;
	}
	d3_SelectSceneContext(room, 1);
	door = d3_FindSceneObject(0, 0x120, 0, ev + 0x130);
	if (door != 0) {
		map = GATE_SCENE_MAP(room);
		d3_TransformPoint(door, door + 0x4c, pos);
		if (d3sm_3D2SuperMap(map, pos, &col, &row, &height)) {
			ch_InsertAction(obj, ev, 0x2d, col, row, room);
		}
		else {
			sprintf(msg, "UsingGate: d3sm_3D2SuperMap() failed... scene:%s   object:%s", *(int*) (obj + 0x88), door);
		}
	}
	d3_SelectSceneContext(saved, 1);
	if (*(int*) (*(char**) (obj + 0x34) + 0x218) != 1) {
		ch_InsertAction(obj, ev, 0x38, 0);
	}
	next = ch_InsertAction(obj, ev, 0x33, *(int*) (ev + 0x170), *(int*) (ev + 0x174), *(int*) (ev + 0x178));
	strcpy(next + 0xf0, ev + 0xf0);
	ch_InsertAction(obj, next, 0x38, 1);
	ch_RemoveQueueEntry(ev);
}
