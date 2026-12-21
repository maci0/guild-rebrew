#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLDDETL 0x004bb6e0 */
/* ADDRESS: GOLDDE 0x004cd380 */
char* d3_LookupSceneEntry(int id)
{
	int i;
	int address;

	if (id == 0) {
		return 0;
	}
	for (i = 0, address = (int) d3_SceneEntries; address < (int) (d3_SceneEntries + 0x2b8); address += 0x57, i++) {
		if (*(int*) address == id) {
			return d3_SceneEntries + i * 87;
		}
	}
	return d3_FindFreeSceneEntry();
}
