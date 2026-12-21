#include "Develop/DieGildeAddOn/game/building_record.h"
unsigned char* gm_StartFilteredEntitySearch(int, int);
unsigned char* gm_AddObjekt(void);
unsigned char* gm_FindNextFilteredEntity(void);
int gm_CheckEntityType(unsigned char*);
int gm_IsWarehouse(unsigned char*);
unsigned short gm_RandomMod(unsigned short);
void d3_TransformPoint(int, int, void*);
#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"
#include "Develop/Units/d3/client_scene_transform.h"

struct D3_AMBIENT_POINT {
	float x;
	float y;
	float z;
	float w;
};
/* SIZE 0x10 */

/* ADDRESS: GOLDTL 0x004bc090 */
/* ADDRESS: GOLDDETL 0x004a9fe0 */
/* ADDRESS: GOLDDE 0x004bbb80 */
void gm_InitAmbientBirds(AMBIENT_ANIMAL_SLOT* result)
{
	unsigned char* chosen;
	struct D3_AMBIENT_POINT pb;
	struct D3_AMBIENT_POINT pa;
	struct D3_AMBIENT_POINT pts[16];
	unsigned char* ents[256];
	unsigned char* it;
	unsigned char* b;
	unsigned short n;
	unsigned short cnt;
	int i;

	if (result->bird_count != -1) {
		return;
	}
	n = 0;
	for (it = gm_StartFilteredEntitySearch(1, 6); it != 0; it = gm_FindNextFilteredEntity()) {
		if (gm_CheckEntityType(it) == 0 && gm_IsWarehouse(it) == 0 && ((BUILDING_RECORD*) it)->scene_object.s32 != 0) {
			ents[n++] = it;
		}
	}
	chosen = ents[gm_RandomMod(n)];
	d3_TransformPoint(*(int*) (chosen + 0x61), *(int*) (chosen + 0x61) + 0x4c, &pa);
	cnt = 0;
	for (i = 0; i < n; i++) {
		if (cnt >= 0x10) {
			break;
		}
		b = ents[i];
		d3_TransformPoint(*(int*) (b + 0x61), *(int*) (b + 0x61) + 0x4c, &pb);
		if (b != chosen && CompareVector3WithinTolerance((float*) &pa, (float*) &pb, 6000.0f) != 0) {
			pts[cnt++].x = pb.x;
			pts[cnt++].y = pb.y;
			pts[cnt++].z = pb.z;
		}
	}
	result->bird_count = cnt;
}
