#include "scene_event_entry.h"

int strcmpi(const char* a, const char* b);

/* ADDRESS: GOLD 0x0043e6c0 */
/* ADDRESS: GOLDTL 0x0043b500 */
/* ADDRESS: GOLDDETL 0x004342b0 */
/* ADDRESS: GOLDDE 0x0043e6c0 */
int d3_FindSceneEventId(const char* name)
{
	unsigned int i;

	for (i = 0; i < 8; i++) {
		if (strcmpi(name, d3_SceneEvents[i].name) == 0) {
			return d3_SceneEvents[i].value;
		}
	}
	return 0;
}
