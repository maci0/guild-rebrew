#include "Develop/DieGildeAddOn/game/building_record.h"
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int);
unsigned char* __cdecl gm_AddObjekt(void);
BUILDING_RECORD* __cdecl gm_FindNextFilteredEntity(void);
int __cdecl gm_CheckEntityType(unsigned char*);
int __cdecl gm_IsWarehouse(unsigned char*);
unsigned short __cdecl gm_RandomMod(unsigned short);
void __cdecl d3_TransformPoint(int, int, void*);
#include "Develop/Units/d3/client_scene_transform.h"
#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"

struct D3_AMBIENT_POINT {
	float x;
	float y;
	float z;
	float w;
};
// SIZE 0x10


/* ADDRESS: GOLDTL 0x004bc090 */
/* ADDRESS: GOLDDE 0x004a9fe0 */
void __cdecl gm_InitAmbientBirds(AMBIENT_ANIMAL_SLOT* result)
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

	if (result->unk_08 != -1)
		return;
	n = 0;
	for (it = gm_StartFilteredEntitySearch(1, 6); it != 0; it = gm_FindNextFilteredEntity()) {
		if (gm_CheckEntityType(it) == 0 && gm_IsWarehouse(it) == 0 && ((BUILDING_RECORD*) it)->f_61.s32 != 0)
			ents[n++] = it;
	}
	chosen = ents[gm_RandomMod(n)];
	d3_TransformPoint(*(int*) (chosen + 0x61), *(int*) (chosen + 0x61) + 0x4c, &pa);
	cnt = 0;
	for (i = 0; i < n; i++) {
		if (cnt >= 0x10)
			break;
		b = ents[i];
		d3_TransformPoint(*(int*) (b + 0x61), *(int*) (b + 0x61) + 0x4c, &pb);
		if (b != chosen && CompareVector3WithinTolerance((float*) &pa, (float*) &pb, 6000.0f) != 0) {
			pts[cnt++].x = pb.x;
			pts[cnt++].y = pb.y;
			pts[cnt++].z = pb.z;
		}
	}
	result->unk_08 = cnt;
}
