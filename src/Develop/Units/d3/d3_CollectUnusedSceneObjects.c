#include <string.h>

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/d3/d3_object.h"
extern int d3_PrefixObjectCount;
extern char** d3_PrefixObjectList;
extern int d3_PrefixObjectCount;
extern char** d3_PrefixObjectList;
extern int d3_ActiveScene;
#include "Develop/DieGildeAddOn/game/game_data.h"

void __cdecl d3_VisitSceneObjectsUntilStopped(int, int, int, void*, int);
void __cdecl d3_TransformPoint(char* src, char* pos, float* out);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int);
BUILDING_RECORD* __cdecl gm_FindNextFilteredEntity(void);
void __cdecl d3_VisitSceneObjects(int, int, int, void*, int);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int);
char* __cdecl gm_AddObjekt(void);
BUILDING_RECORD* __cdecl gm_FindNextFilteredEntity(void);
#include "Develop/Units/d3/client_scene_transform.h"

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0058f880 */
void __cdecl d3_CollectUnusedSceneObjects(int a1, char** list)
{
	float pa[4];
	float pb[4];
	int i;
	char* e;
	char* o;
	BUILDING_RECORD* p;
	char* q;

	d3_PrefixObjectCount = 0;
	d3_PrefixObjectList = list;
	d3_VisitSceneObjectsUntilStopped((int) d3_ActiveScene, 0, 0x180, (void*) d3_CollectPrefixSceneObjects, a1);
	for (i = 0; i < d3_PrefixObjectCount; i++) {
		e = d3_PrefixObjectList[i];
		if (e == 0) {
			continue;
		}
		o = *(char**) (e + 0x1f8);
		if (o != 0) {
			d3_TransformPoint(o, o + 0x4c, pa);
			p = gm_StartFilteredEntitySearch(1, 6);
			while (p != 0) {
				q = p->f_61.p;
				if (q != 0) {
					d3_TransformPoint(q, q + 0x4c, pb);
					if (CompareVector3WithinTolerance(pb, pa, 100.0f)) {
						d3_PrefixObjectList[i] = 0;
						break;
					}
				}
				p = gm_FindNextFilteredEntity();
			}
		}
		for (e = *(char**) (e + 0x1fc); e != 0; e = *(char**) (e + 0x1f0)) {
			if (strncmp(e, "bk_", 3) == 0) {
				d3_TransformPoint(e, e + 0x4c, pa);
				p = gm_StartFilteredEntitySearch(1, 6);
				while (p != 0) {
					q = p->f_61.p;
					if (q != 0) {
						d3_TransformPoint(q, q + 0x4c, pb);
						if (CompareVector3WithinTolerance(pb, pa, 100.0f)) {
							d3_PrefixObjectList[i] = 0;
							goto next;
						}
					}
					p = gm_FindNextFilteredEntity();
				}
			}
		}
	next:;
	}
}
#else
/* ADDRESS: GOLDTL 0x00598150 */
/* ADDRESS: GOLDDE 0x0057d900 */
void __cdecl d3_CollectUnusedSceneObjects(int a1, char** list)
{
	float pa[4];
	float pb[4];
	int i;
	char* e;
	char* o;
	BUILDING_RECORD* p;
	char* q;

	d3_PrefixObjectCount = 0;
	d3_PrefixObjectList = list;
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x180, (void*) d3_CollectPrefixSceneObjects, a1);
	for (i = 0; i < d3_PrefixObjectCount; i++) {
		e = d3_PrefixObjectList[i];
		if (e == 0) {
			continue;
		}
		o = *(char**) (e + 0x1fc);
		if (o != 0) {
			d3_TransformPoint(o, o + 0x4c, pa);
			p = gm_StartFilteredEntitySearch(1, 6);
			while (p != 0) {
				q = p->f_61.p;
				if (q != 0) {
					d3_TransformPoint(q, q + 0x4c, pb);
					if (CompareVector3WithinTolerance(pb, pa, 100.0f)) {
						d3_PrefixObjectList[i] = 0;
						break;
					}
				}
				p = gm_FindNextFilteredEntity();
			}
		}
		for (e = *(char**) (e + 0x200); e != 0; e = *(char**) (e + 0x1f4)) {
			if (strncmp(e, "bk_", 3) == 0) {
				d3_TransformPoint(e, e + 0x4c, pa);
				p = gm_StartFilteredEntitySearch(1, 6);
				while (p != 0) {
					q = p->f_61.p;
					if (q != 0) {
						d3_TransformPoint(q, q + 0x4c, pb);
						if (CompareVector3WithinTolerance(pb, pa, 100.0f)) {
							d3_PrefixObjectList[i] = 0;
							goto next;
						}
					}
					p = gm_FindNextFilteredEntity();
				}
			}
		}
	next:;
	}
}
#endif
