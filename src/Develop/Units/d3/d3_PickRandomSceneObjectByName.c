#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

typedef struct {
	char name[0x20];
	char* list[0x20];
	int n;
} pickctx;
/* SIZE 0xa4 */

int d3_CollectSceneObjectsByName(char*, pickctx*);
#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, int (*callback)(char*, pickctx*), pickctx* context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"
unsigned short gm_RandomMod(int);

/* ADDRESS: GOLDDETL 0x004aa980 */
/* ADDRESS: GOLDDE 0x004bc520 */
char* d3_PickRandomSceneObjectByName(char* name)
{
	pickctx c;

	c.n = 0;
	strcpy(c.name, name);
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x380, d3_CollectSceneObjectsByName, &c);
	if (c.n == 0) {
		return 0;
	}
	return c.list[gm_RandomMod(c.n)];
}
