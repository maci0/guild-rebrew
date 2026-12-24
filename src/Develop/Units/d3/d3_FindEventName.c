/* clang-format off */
#include "scene_event_entry.h"
/* clang-format on */
SCENE_EVENT_ENTRY d3_SceneEvents[8] = {
	{"NONE", 0},
	{"TEST", 1},
	{"ZOOM_IN_OBJECT", 2},
	{"ZOOM_OUT_OBJECT", 3},
	{"TEST", 1},
	{"SCENE_ENTER", 4},
	{"SCENE_EXIT", 5},
	{"SCENE_SUPERVISOR", 6},
};

/* ADDRESS: GOLD 0x0043e710 */
/* ADDRESS: GOLDTL 0x0043b550 */
/* ADDRESS: GOLDDETL 0x00434300 */
/* ADDRESS: GOLDDE 0x0043e710 */
char* d3_FindEventName(int eventId)
{
	int i;
	unsigned off;

	i = 0;
	for (off = 0; off < 0x120; off += 0x24, i++) {
		if (eventId == *(int*) ((char*) d3_SceneEvents + 0x20 + off)) {
			return (char*) d3_SceneEvents + i * 0x24;
		}
	}
	return (char*) d3_SceneEvents + 0x124;
}
