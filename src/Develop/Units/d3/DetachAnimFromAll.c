#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

#include <string.h>

/* SIZE 0xcc */
struct query_40f400 {
	char name[0x40];
	char found[0x80];
	int count;
	int result;
	char flag;
};

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(char* scene, int node, int flags, char (*callback)(int, int), struct query_40f400* context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"

/* Script command: runs the name query callback over every object of the
 * current room. */
/* ADDRESS: GOLD 0x0040e4f0 */
/* ADDRESS: GOLDTL 0x0040f400 */
/* ADDRESS: GOLDDETL 0x0040e200 */
/* ADDRESS: GOLDDE 0x0040e4f0 */
int DetachAnimFromAll(char** args)
{
	struct query_40f400 q;

	strcpy(q.name, *args);
	strcpy(q.found, "");
	q.count = 0;
	q.result = 0;
	if (q.name[0] != 0) {
		d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 0xc0, d3_RemoveAnimationIfNameContains, &q);
	}
	return 0;
}
