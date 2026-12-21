#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"
#include "Develop/Units/d3/d3_object.h"

extern char str_dummy_COW[];
extern char str_kuh_KUH[];

void d3_TransformPoint(char*, char*, float*);
#include "Develop/DieGildeAddOn/game/ch_motion.h"
void ch_CreateAction(char*, int, int);

/* ADDRESS: GOLDDETL 0x004aa2d0 */
/* ADDRESS: GOLDDE 0x004bbe70 */
void ch_SpawnAmbientCow(AMBIENT_ANIMAL_SLOT* s)
{
	float v[4];
	char* o;

	o = d3_PickRandomSceneObjectByName(str_dummy_COW);
	if (o == 0) {
		return;
	}
	d3_TransformPoint(o, o + 0x4c, v);
	s->objekt = ch_CreateAtPosition(str_kuh_KUH, v);
	if (s->objekt == 0) {
		return;
	}
	*(float*) (s->objekt + 0x1a0) = 1.5f;
	s->pos[0] = v[0];
	s->pos[1] = v[1];
	s->pos[2] = v[2];
	s->kind = 3;
	*(int*) (s->objekt + 4) = 2;
	(*(D3_OBJECT**) (s->objekt + 0x34))->pick_mask = 0;
	ch_CreateAction(s->objekt, 0x38, 1);
}
