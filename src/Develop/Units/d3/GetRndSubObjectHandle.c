#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdlib.h>
#include <string.h>

/* SIZE 0xc4 */
typedef struct {
	int list[0x20];
	int count;
	char name[0x40];
} Query;

#include "Develop/Units/m_alloc/m_alloc_checks.h"
#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, void (*cb)(void), Query* context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"
void d3_CollectMatchingSubObjects(void);

/* ADDRESS: GOLD 0x0040d7b0 */
/* ADDRESS: GOLDTL 0x0040e6e0 */
/* ADDRESS: GOLDDETL 0x0040d4e0 */
/* ADDRESS: GOLDDE 0x0040d7b0 */
int GetRndSubObjectHandle(int* a, char** name)
{
	Query q;

	if (*a == 0) {
		return 0;
	}
	if (!m_is_tracked((void*) *a)) {
		return 0;
	}
	memset(&q, 0, sizeof(q));
	strcpy(q.name, *name);
	d3_VisitSceneObjects(d3_ActiveScene, *a, 0x340, d3_CollectMatchingSubObjects, &q);
	if (q.count == 0) {
		return 0;
	}
	return q.list[rand() % q.count];
}
