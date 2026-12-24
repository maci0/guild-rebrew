#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

#ifdef REBREW_GOLD
#define OFF_LIST_NEXT 0x1fc
#define OFF_OBJ_NEXT 0x1f0
#else
#define OFF_LIST_NEXT 0x200
#define OFF_OBJ_NEXT 0x1f4
#endif

/* SIZE 0x84 */
struct FACKEL_OBJ_LIST {
	char* a[32];
	int n;
};

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, struct FACKEL_OBJ_LIST* context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"

char d3_CollectFackelObjects(char*, struct FACKEL_OBJ_LIST*);

/* ADDRESS: GOLDDETL 0x004ff7f0 */
/* ADDRESS: GOLD 0x00511630 */
/* ADDRESS: GOLDDE 0x00511600 */
void d3_ReparentFackelLights(int x)
{
	struct FACKEL_OBJ_LIST l;
	char* o;
	char* next;
	int i;

	l.n = 0;
	d3_VisitSceneObjects(d3_ActiveScene, x, 0x2c0, (void*) d3_CollectFackelObjects, &l);
	for (i = 0; i < l.n; i++) {
		for (o = *(char**) (l.a[i] + OFF_LIST_NEXT); o != 0; o = next) {
			next = *(char**) (o + OFF_OBJ_NEXT);
			if (*(int*) (o + 0x218) >= 5 && strstr(o, "rLicht") != 0) {
				d3_ReparentObject((struct Ent*) o, (struct Ent*) x);
			}
		}
		d3_DestroyObject((D3_OBJECT*) (l.a[i]));
	}
}
