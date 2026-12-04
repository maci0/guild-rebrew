#include <math.h>
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern float flt_1_0;
extern float flt_0_0;

void* __cdecl gm_StartFilteredEntitySearch(int, ...);
unsigned char* __cdecl gm_FindNearestBuildingByKind(unsigned char*, int);
void __cdecl he_FreeAction(char*);
void __cdecl d3_TransformPoint(char*, float*, float*);

/* ADDRESS: GOLDTL 0x0056ce70 */
/* ADDRESS: GOLDDE 0x00552e70 */
void __cdecl he_StartHausbrand(char* obj)
{
	float posA[4];
	float posB[4];
	double d;
	pos14_7f4c00* p;
	int i;
	char* a;
	char* b;
	unsigned char* e;
	unsigned char* target;

	for (i = 0; i < 0x10; i++) {
		*(int*) (obj + 0xb8 + i * 4) = -1;
	}
	p = (pos14_7f4c00*) (obj + 0x52);
	*p = gm_GameTime;


	p = (pos14_7f4c00*) (obj + 0x60);
	*p = gm_GameTime;


	obj[0xb4] = 0;
	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) obj)->f_ac.s32);
	if (e == 0) {
		he_FreeAction(obj);
		return;
	}
	target = gm_FindNearestBuildingByKind(e, 3);
	if (target != 0) {
		a = ((BUILDING_RECORD*) e)->f_61.p;
		d3_TransformPoint(a, (float*) (a + 0x4c), posA);
		b = *(char**) (target + 0x61);
		d3_TransformPoint(b, (float*) (b + 0x4c), posB);
		d = sqrt(((posA[2] - posB[2]) * (posA[2] - posB[2])
			+ (posA[1] - posB[1]) * (posA[1] - posB[1])
			+ (posA[0] - posB[0]) * (posA[0] - posB[0]))) * 0.001;
	} else {
		d = flt_1_0;
	}
	if (d > dbl_1_5) {
		d = dbl_1_5;
	}
	d *= ((HE_ACTION_RECORD*) obj)->f_b0;
	((HE_ACTION_RECORD*) obj)->f_84 = -1;
	((HE_ACTION_RECORD*) obj)->f_b0 = d;
}
