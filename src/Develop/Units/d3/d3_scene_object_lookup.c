#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

void d3_VisitSceneObjects(int scene, char* node, int flags, void* callback, void* context);

/* ADDRESS: GOLD 0x004495f0 */
/* ADDRESS: GOLDTL 0x00445560 */
/* ADDRESS: GOLDDETL 0x0043d2f0 */
/* ADDRESS: GOLDDE 0x004495f0 */
int d3_MatchSceneObjectCallback(char* obj, char** state)
{
	char* trimmedName;

	if (state[0] != 0) {
		trimmedName = obj[0] == '!' ? obj + 1 : obj;
		if (state[1] != 0) {
			if (strcmp(trimmedName, state[0]) == 0 && state[1] == obj) {
				state[2] = obj;
			}
		}
		else if (strcmp(trimmedName, state[0]) == 0) {
			state[2] = obj;
		}
	}
	else if (state[1] == obj) {
		state[2] = obj;
	}
	return state[2] != obj;
}

/* Offset of the link to the next object */
#ifdef REBREW_GOLD
#define OBJECT_NEXT 0x1f0
#else
#define OBJECT_NEXT 0x1f4
#endif

/* ADDRESS: GOLDTL 0x00445600 */
/* ADDRESS: GOLDDETL 0x0043d390 */
/* ADDRESS: GOLD 0x00449690 */
/* ADDRESS: GOLDDE 0x00449690 */
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName)
{
	char* state[3];
	int saved;

	if (matchPtr == 0 && matchName == 0) {
		return 0;
	}
	state[1] = matchPtr;
	state[0] = matchName;
	state[2] = 0;
	if (rootObj != 0) {
		saved = *(int*) (rootObj + OBJECT_NEXT);
		*(int*) (rootObj + OBJECT_NEXT) = 0;
	}
	d3_VisitSceneObjects(d3_ActiveScene, rootObj, flags | 0x200, d3_MatchSceneObjectCallback, state);
	if (rootObj != 0) {
		*(int*) (rootObj + OBJECT_NEXT) = saved;
	}
	return state[2];
}
