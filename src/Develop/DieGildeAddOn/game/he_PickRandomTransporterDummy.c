#include "Develop/DieGildeAddOn/game/game_data.h"

/* SIZE 0x84 */
struct list_55d630 {
	char* a[32];
	int n;
};

#include <string.h>

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, char* node, int flags, void* callback, struct list_55d630* context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"
char he_CollectTransporterDummies(char*, struct list_55d630*);
unsigned short gm_RandomMod(int);

#ifdef REBREW_GOLD
#define TRANSP_FLAGS_OFF 0x210
#define TRANSP_FILTER_OFF 0x1f0
#else
#define TRANSP_FLAGS_OFF 0x214
#define TRANSP_FILTER_OFF 0x1f4
#endif

/* ADDRESS: GOLDDETL 0x00543840 */
/* ADDRESS: GOLDDE 0x00555210 */
char* he_PickRandomTransporterDummy(char* o)
{
	struct list_55d630 l;
	int saved;

	memset(&l, 0, sizeof(l));
	l.n = 0;
	if (o != 0 && (o[TRANSP_FLAGS_OFF] & 1) == 0) {
		saved = *(int*) (o + TRANSP_FILTER_OFF);
		*(int*) (o + TRANSP_FILTER_OFF) = 0;
		d3_VisitSceneObjects(d3_ActiveScene, o, 0x100, (void*) he_CollectTransporterDummies, &l);
		*(int*) (o + TRANSP_FILTER_OFF) = saved;
	}
	else {
		d3_VisitSceneObjects(d3_ActiveScene, o, 0x100, (void*) he_CollectTransporterDummies, &l);
	}
	if (l.n == 0) {
		return 0;
	}
	return l.a[gm_RandomMod(l.n)];
}
