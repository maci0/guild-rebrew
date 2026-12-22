#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdlib.h>
#include <string.h>

/* SIZE 0xc4 */
typedef struct {
	int list[0x20];
	int count;
	char name[0x40];
} Query;

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, void (*cb)(void), Query* context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"
void d3_CollectMatchingSubObjects(void);

/* ADDRESS: GOLDDETL 0x0040d460 */
/* ADDRESS: GOLDDE 0x0040d730 */
int GetRndObjectHandle(char** name)
{
	Query q;

	memset(&q, 0, sizeof(q));
	strcpy(q.name, *name);
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x140, d3_CollectMatchingSubObjects, &q);
	if (q.count == 0) {
		return 0;
	}
	return q.list[rand() % q.count];
}
