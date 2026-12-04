#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"
#include "Develop/Units/d3/d3_object.h"


extern char str_dummy_COW[];
extern char str_kuh_KUH[];

void __cdecl d3_TransformPoint(char*, char*, float*);
#include "Develop/DieGildeAddOn/game/ch_motion.h"
void __cdecl ch_CreateAction(char*, int, int);

/* ADDRESS: GOLDDE 0x004aa2d0 */
void __cdecl ch_SpawnAmbientCow(AMBIENT_ANIMAL_SLOT* s)
{
	float v[4];
	char* o;

	o = d3_PickRandomSceneObjectByName(str_dummy_COW);
	if (o == 0)
		return;
	d3_TransformPoint(o, o + 0x4c, v);
	s->objekt = ch_CreateAtPosition(str_kuh_KUH, v);
	if (s->objekt == 0)
		return;
	*(float*) (s->objekt + 0x1a0) = 1.5f;
	s->pos[0] = v[0];
	s->pos[1] = v[1];
	s->pos[2] = v[2];
	s->kind = 3;
	*(int*) (s->objekt + 4) = 2;
	*(int*) (*(char**) (s->objekt + 0x34) + 0x224) = 0;
	ch_CreateAction(s->objekt, 0x38, 1);
}
