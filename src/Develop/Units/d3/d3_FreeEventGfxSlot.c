#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/Units/d3/d3_object.h"

void d3_SelectSceneContext(int, int);
int d3_FindSceneObject(int rootObj, int flags, char* matchPtr, int matchName);
#include "Develop/Units/d3/d3_gold_scene_lookup.h"

/* ADDRESS: GOLDDETL 0x0052ce60 */
/* ADDRESS: GOLDDE 0x0053e840 */
void d3_FreeEventGfxSlot(int* s)
{
	char* h;
	int save;

	h = (char*) s[2];
	if (s[3] != 0) {
		save = d3_CurrentContextIndex;
		s[2] = 0;
		d3_SelectSceneContext(0, 1);
		if (h != 0 && (int) d3_FindSceneObject(0, 0x1c0, h, 0) != 0) {
			he_ArrangeEntityMarkers(h);
		}
		d3_DestroyObject((D3_OBJECT*) ((char*) s[3]));
		s[3] = 0;
		d3_SelectSceneContext(save, 1);
	}
	s[1] = 0;
	s[0] = -1;
}
