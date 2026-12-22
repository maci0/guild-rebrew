#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_animation.h"

#include <string.h>

/* SIZE 0xcc */
typedef struct {
	char name[0x40];
	char name2[0x80];
	int a;
	int b;
	int found;
} Query;

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, void (*cb)(void), Query* context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"

/* ADDRESS: GOLDDETL 0x0040e140 */
/* ADDRESS: GOLDDE 0x0040e430 */
int AttachAnimLoopedToAll(char** name, char** name2, int* a, int* b)
{
	Query q;

	strcpy(q.name, *name);
	strcpy(q.name2, *name2);
	q.a = *a;
	q.b = *b;
	if (q.name[0] != 0) {
		d3_VisitSceneObjects(d3_ActiveScene, 0, 0x40, d3_AttachMatchingAnimation, &q);
	}
	return 0;
}
