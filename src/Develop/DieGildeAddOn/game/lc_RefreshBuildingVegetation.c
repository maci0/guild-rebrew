#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object_view_gold.h"

#include <string.h>
void d3_TransformPoint(char* src, char* pos, float* out);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
#include "Develop/Units/d3/client_scene_transform.h"

/* ADDRESS: GOLDDE 0x0058fa20 */
void lc_RefreshBuildingVegetation(char* sceneNode)
{
	float pa[4];
	float pb[4];
	int ok;
	char* o;
	char* s;
	BUILDING_RECORD* p;
	char* q;

	ok = 1;
	o = *(char**) (sceneNode + 0x1f8);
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
	for (s = *(char**) (sceneNode + 0x1fc); s != 0; s = ((D3_OBJECT_VIEW_GOLD*) s)->f_1f0.p) {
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
	lc_SetVegetationVisible(sceneNode, ok);
}
