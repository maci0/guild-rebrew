#include "Develop/DieGildeAddOn/game/building_record.h"
#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_object_view_gold.h"
#define FIRST_CHILD 0x1f8
#define NEXT_OBJECT(object) (((D3_OBJECT_VIEW_GOLD*) (object))->f_1f0.p)
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
#define FIRST_CHILD 0x1fc
#define NEXT_OBJECT(object) (((D3_OBJECT_VIEW_TL*) (object))->naechstes.p)
#endif

#include <string.h>
void d3_TransformPoint(char* src, char* pos, float* out);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int);
char* gm_AddObjekt(void);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
#include "Develop/DieGildeAddOn/game/client_placement.h"
#include "Develop/Units/d3/client_scene_transform.h"

/* ADDRESS: GOLDTL 0x005983d0 */
/* ADDRESS: GOLDDETL 0x0057db80 */
/* ADDRESS: GOLD 0x0058fb00 */
/* ADDRESS: GOLDDE 0x0058fa20 */
void lc_UpdateBuildingVegetation(char* e)
{
	float pa[4];
	float pb[4];
	int ok;
	char* o;
	char* s;
	BUILDING_RECORD* p;
	char* q;

	ok = 1;
	o = *(char**) (e + FIRST_CHILD);
	if (o != 0) {
		d3_TransformPoint(o, o + 0x4c, pa);
		p = gm_StartFilteredEntitySearch(1, 6);
		while (p != 0) {
			q = p->scene_object.p;
			if (q != 0) {
				d3_TransformPoint(q, q + 0x4c, pb);
				if (CompareVector3WithinTolerance(pb, pa, 100.0f)) {
					ok = 0;
					break;
				}
			}
			p = gm_FindNextFilteredEntity();
		}
	}
	for (s = *(char**) (e + FIRST_CHILD + 4); s != 0; s = NEXT_OBJECT(s)) {
		if (strncmp(s, "bk_", 3) == 0 || strncmp(s, "!bk_", 4) == 0) {
			d3_TransformPoint(s, s + 0x4c, pa);
			p = gm_StartFilteredEntitySearch(1, 6);
			while (p != 0) {
				q = p->scene_object.p;
				if (q != 0) {
					d3_TransformPoint(q, q + 0x4c, pb);
					if (CompareVector3WithinTolerance(pb, pa, 100.0f)) {
						ok = 0;
						goto done;
					}
				}
				p = gm_FindNextFilteredEntity();
			}
		}
	}
done:
	lc_SetVegetationVisible(e, ok);
}
