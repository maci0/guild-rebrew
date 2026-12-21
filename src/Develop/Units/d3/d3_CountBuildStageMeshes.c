#include "Develop/Units/d3/d3_object.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* SIZE 0x108 */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct list {
	int handle;
	char* e[0x40];
	int count;
};

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_loader.h"

void d3_SelectSceneContext(int, int);
int d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, struct list* context);
#ifdef REBREW_GOLD
#include "d3_gold_scene_visit.h"
#endif

/* ADDRESS: GOLDDETL 0x0055a0d0 */
/* ADDRESS: GOLDDE 0x0056bac0 */
int d3_CountBuildStageMeshes(char* action)
{
	int best;
	int saved;
	char tmp[0x10];
	int vals[8];
	struct list l;
	char name[0x80];
	char buf[0x80];
	char* p;
	int i;
	int n;

	best = 0;
	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	sprintf(buf, "he_%i", ((HE_ACTION_RECORD*) action)->serial);
	l.handle = (int) d3_FindSceneObject(0, 0x1c0, 0, buf);
	l.count = 0;
	d3_VisitSceneObjects(d3_ActiveScene, l.handle, 0x2c0, d3_CollectObjectCallback, &l);
	for (i = 1; i < l.count; i++) {
		n = 0;
		((D3_OBJECT*) l.e[i])->pick_mask = 0;
		strcpy(name, l.e[i]);
		p = strrchr(name, '_');
		if (p == 0) {
			continue;
		}
		while (p != 0 && n < 2) {
			strncpy(tmp, p + 1, 2);
			tmp[2] = 0;
			if (isdigit(tmp[0])) {
				vals[n] = atoi(tmp);
				n++;
			}
			*p = 0;
			p = strrchr(p, '_');
		}
		if (n != 0 && vals[0] > best) {
			best = vals[0];
		}
	}
	d3_SelectSceneContext(saved, 1);
	return best;
}
