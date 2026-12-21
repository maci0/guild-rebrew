/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/ch_action_record.h"
/* clang-format on */
char* d3sm_GetObjectSuperMap(char*);
int d3_GetContextIndex(int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_queue.h"
/* clang-format on */
void d3_SelectSceneContext(int, int);
void d3_TransformPoint(char*, char*, float*);
char d3sm_3D2SuperMap(char*, float*, int*, int*, float*);

/* Steps a walk-to-exit event: queues a walk to the room's exit cell. */
/* ADDRESS: GOLD 0x0040a9c0 */
/* ADDRESS: GOLDTL 0x0040b7f0 */
/* ADDRESS: GOLDDETL 0x0040a6f0 */
/* ADDRESS: GOLDDE 0x0040a9c0 */
void ch_RunWalkToRandomDummy(char* ev)
{
	char* map;
	char* door;
	CH_ACTION_RECORD* walk;
	int saved;
	int room;
	int col;
	int row;
	float height;
	float pos[4];

	if (*(int*) (ev + 0xc) != 0) {
		return;
	}
	map = d3sm_GetObjectSuperMap(*(char**) (ev + 0x14));
	saved = d3_CurrentContextIndex;
	room = d3_GetContextIndex(*(int*) (*(char**) (ev + 0x14) + 0x88));
	if (room != *(int*) (ev + 0x30)) {
		ch_RemoveQueueEntry(ev);
		return;
	}
	d3_SelectSceneContext(room, 1);
	door = ch_SelectRandomDummy();
	if (door != 0 && map != 0) {
		d3_TransformPoint(door, door + 0x4c, pos);
		if (d3sm_3D2SuperMap(map, pos, &col, &row, &height)) {
			walk = (CH_ACTION_RECORD*) ch_InsertAction(*(char**) (ev + 0x14), ev, 0x2d, col, row, room);
			walk->f_160 |= 0x10;
			walk->f_144 = pos[0];
			walk->f_148 = pos[1];
			walk->f_14c = pos[2];
			strcpy(((char*) walk) + 0x70, "Walk2RndDummy");
		}
	}
	ch_RemoveQueueEntry(ev);
	d3_SelectSceneContext(saved, 1);
}
