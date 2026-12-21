#include "Develop/DieGildeAddOn/game/game_data.h"

void d3_VisitSceneObjectsUntilStopped(int scene, char* node, int flags, void* callback, void* context);
char d3_FindSceneObjectMatchCallback(char*, void*);

/* ADDRESS: GOLD 0x00449770 */
/* ADDRESS: GOLDDE 0x00449770 */
char* d3_FindSceneObjectI(char* o, int flags, char* ptr, char* name)
{
	char* st[3];
	int saved;

	if (ptr == 0 && name == 0) {
		return 0;
	}
	st[1] = ptr;
	st[0] = name;
	st[2] = 0;
	if (o != 0) {
		saved = *(int*) (o + 0x1f0);
		*(int*) (o + 0x1f0) = 0;
	}
	d3_VisitSceneObjectsUntilStopped((int) d3_ActiveScene, o, flags | 0x200, d3_FindSceneObjectMatchCallback, st);
	if (o != 0) {
		*(int*) (o + 0x1f0) = saved;
	}
	return st[2];
}
