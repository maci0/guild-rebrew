

#include <string.h>

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
void __cdecl d3_TransformPoint(char* src, char* pos, float* out);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int);
char* __cdecl gm_AddObjekt(void);
BUILDING_RECORD* __cdecl gm_FindNextFilteredEntity(void);
#include "Develop/Units/d3/client_scene_transform.h"
#include "Develop/DieGildeAddOn/game/client_placement.h"

/* ADDRESS: GOLDDE 0x0057db80 */
void __cdecl lc_UpdateBuildingVegetation(char* e)
{
	float pa[4];
	float pb[4];
	int ok;
	char* o;
	char* s;
	BUILDING_RECORD* p;
	char* q;

	ok = 1;
	o = *(char**) (e + 0x1fc);
	if (o != 0) {
		d3_TransformPoint(o, o + 0x4c, pa);
		p = gm_StartFilteredEntitySearch(1, 6);
		while (p != 0) {
			q = p->f_61.p;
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
	for (s = *(char**) (e + 0x200); s != 0; s = ((D3_OBJECT_VIEW_TL*) s)->naechstes.p) {
		if (strncmp(s, "bk_", 3) == 0 || strncmp(s, "!bk_", 4) == 0) {
			d3_TransformPoint(s, s + 0x4c, pa);
			p = gm_StartFilteredEntitySearch(1, 6);
			while (p != 0) {
				q = p->f_61.p;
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
