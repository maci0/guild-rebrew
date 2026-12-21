#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

extern char str_hund_HUND[];

#include "Develop/DieGildeAddOn/game/ch_motion.h"
void ch_CreateAction(char*, int, int);

/* ADDRESS: GOLDDETL 0x004aa1c0 */
/* ADDRESS: GOLDDE 0x004bbd60 */
void ch_SpawnAmbientDog(AMBIENT_ANIMAL_SLOT* s)
{
	float v[4];

	if (gm_PickRandomBuildingPoint(v) == 0) {
		return;
	}
	s->objekt = ch_CreateAtPosition(str_hund_HUND, v);
	if (s->objekt == 0) {
		return;
	}
	*(float*) (s->objekt + 0x1a0) = 1.0f;
	s->pos[0] = v[0];
	s->pos[1] = v[1];
	s->pos[2] = v[2];
	s->kind = 0;
	*(int*) (s->objekt + 4) = 2;
	(*(D3_OBJECT**) (s->objekt + 0x34))->pick_mask = 0;
	ch_CreateAction(s->objekt, 0x38, 1);
}
